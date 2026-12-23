// Contas e personagens da versão web, em um banco SQLite próprio (contas.db), fora do Git. Não lê nem grava os bancos do servidor de verdade.
// As regras de criação e de exclusão vêm dos arquivos do servidor.
import { createHash, randomBytes, scrypt, timingSafeEqual } from 'node:crypto';
import { backup, DatabaseSync } from 'node:sqlite';
import fs from 'node:fs';
import path from 'node:path';
import { promisify } from 'node:util';
import { total } from '../web/rules.js';
const slow = promisify(scrypt); let busy = 0; const line = [];
// A conta da senha é pesada de propósito: no máximo quatro ao mesmo tempo, para uma enxurrada de logins não parar o jogo.
async function derive(...a) { if (busy >= 4) { if (line.length >= 100) throw new Error('muitos logins ao mesmo tempo'); await new Promise(ok => line.push(ok)); } else busy++; try { return await slow(...a); } finally { const next = line.shift(); if (next) next(); else busy--; } }
export const PASSWORD = [8, 20]; // tamanho da senha: escolha nossa
const SWEEP = 300; // contas conferidas por gravação, além das que estão em uso
const print = s => createHash('sha1').update(s).digest('base64');
export const MAX_SLOTS = 10; // DS_MAX_CHARACTER_SLOT
const NAME_MIN = 4;          // NÃO CONFERIDO no cliente; o máximo de 10 é MAX_CHARNAME_LEN

// Ordem de g_Config.CreateMinLevel, a partir da classe 3.
const MIN_KEYS = ['MagicGladiator', 'DarkLord', 'Summoner', 'RageFighter', 'GrowLancer', 'RuneWizard', 'Slayer', 'GunCrusher', 'LightWizard', 'LemuriaMage', 'IllusionKnight', 'Alchemist', 'Crusader'];

export function loadRules(repo) {
  const ini = fs.readFileSync(path.join(repo, 'MuServer/1. DataServer/config.ini'), 'latin1');
  const num = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(ini); if (!m) throw new Error('Falta no config.ini: ' + k); return +m[1]; };
  // DefaultClassType: só o primeiro bloco (MuOnline). Força, agilidade, vitalidade, energia, comando, vida e mana.
  const sql = fs.readFileSync(path.join(repo, 'Database/08_Seed_DefaultData.sql'), 'utf8'), from = sql.indexOf('INSERT INTO @Classes VALUES');
  const classes = [...sql.slice(from, sql.indexOf('INSERT INTO dbo', from)).matchAll(/\(([\d., ]+)\)[,;]\s*\/\*\s*(.+?)\s*\*\//g)].map(m => {
    const v = m[1].split(',').map(Number);
    return { id: v[0] >> 4, name: m[2], str: v[1], agi: v[2], vit: v[3], ene: v[4], cmd: v[5], life: v[6], mana: v[7], gate: v[15] };
  });
  if (classes.length !== 16 || classes.some((c, i) => c.id !== i)) throw new Error('DefaultClassType: esperava 16 classes');
  for (const c of classes) c.minLevel = c.id < 3 ? 0 : num(MIN_KEYS[c.id - 3] + 'CreateMinLevel');
  const xml = f => fs.readFileSync(path.join(repo, 'MuServer/Data', f), 'utf8').replace(/<!--[\s\S]*?-->/g, '');
  const attr = (t, k) => new RegExp(`\\b${k}="([^"]*)"`).exec(t)?.[1];
  const unescape = s => s.replace(/&(quot|apos|lt|gt|amp);/g, (_, e) => ({ quot: '"', apos: "'", lt: '<', gt: '>', amp: '&' })[e]);
  const symbols = new Set([...xml('ProhibitedSymbols.xml').matchAll(/<Restrict\b[^>]*>/g)].filter(m => attr(m[0], 'CharName') === '1').map(m => unescape(attr(m[0], 'Symbol'))));
  const words = [...xml('ProhibitedWords.xml').matchAll(/<Restrict\b[^>]*>/g)].map(m => unescape(attr(m[0], 'Word') ?? '').toLowerCase()).filter(Boolean);
  const servers = [...fs.readFileSync(path.join(repo, 'MuServer/2. ConnectServer/ServerList.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Server\b[^>]*>/g)]
    .filter(m => attr(m[0], 'Visible') === '1').map(m => ({ code: +attr(m[0], 'Code'), name: attr(m[0], 'Name') }));
  return { classes, symbols, words, servers, perDay: num('CharacterCreateLimitPerDay'), deleteMax: num('CharacterDeleteMaxLevel') };
}

export class Accounts {
  // O arquivo .json das versões antigas é lido uma vez, para encher o banco, e fica como estava.
  constructor(file, rules) {
    this.file = file; this.rules = rules; this.data = Object.create(null); this.prints = new Map(); this.touched = new Set(); this.live = () => []; this.turn = 0; this.timer = null; fs.mkdirSync(path.dirname(file), { recursive: true });
    this.bank = file.replace(/\.json$/, '') + '.db'; const db = this.db = new DatabaseSync(this.bank); db.exec('PRAGMA locking_mode=EXCLUSIVE; PRAGMA journal_mode=WAL; PRAGMA synchronous=FULL; CREATE TABLE IF NOT EXISTS contas (chave TEXT PRIMARY KEY, corpo TEXT NOT NULL) WITHOUT ROWID;'); this.put = db.prepare('INSERT INTO contas VALUES (?, ?) ON CONFLICT(chave) DO UPDATE SET corpo = excluded.corpo');
    for (const r of db.prepare('SELECT chave, corpo FROM contas').iterate()) { this.data[r.chave] = JSON.parse(r.corpo); this.prints.set(r.chave, print(r.corpo)); }
    if (!this.prints.size && fs.existsSync(file)) { Object.assign(this.data, JSON.parse(fs.readFileSync(file, 'utf8'))); this.flush(true); }
    this.nobody = { salt: randomBytes(16).toString('hex'), hash: '00'.repeat(32), chars: [] }; }
  // Grava em até um segundo, tudo de uma vez: uma troca entre duas pessoas entra inteira ou não entra. Só vai ao disco a conta que mudou.
  save() { if (this.db && !this.timer) this.timer = setTimeout(() => { try { this.flush(); } catch (e) { console.error('Não gravou as contas:', e); this.save(); } }, 1000); }
  flush(all = false) {
    clearTimeout(this.timer); this.timer = null; if (!this.db) return 0; let keys = Object.keys(this.data); if (!all && keys.length > SWEEP) { const part = Array.from({ length: SWEEP }, (_, i) => keys[(this.turn + i) % keys.length]); this.turn = (this.turn + SWEEP) % keys.length; keys = [...new Set([...this.touched, ...[...this.live()].map(a => a.name.toLowerCase()), ...part])]; }
    const rows = []; for (const k of keys) { const s = JSON.stringify(this.data[k]), p = print(s); if (p !== this.prints.get(k)) rows.push([k, s, p]); }
    if (rows.length) { this.db.exec('BEGIN'); try { for (const [k, s] of rows) this.put.run(k, s); this.db.exec('COMMIT'); } catch (e) { this.db.exec('ROLLBACK'); throw e; } for (const [k, , p] of rows) this.prints.set(k, p); } this.touched.clear(); return rows.length;
  }
  close() { if (!this.db) return; this.flush(true); this.db.close(); this.db = null; }
  // Quem não está no jogo também muda (presentes, vendas): pedir a conta por aqui garante a gravação dela.
  of(name) { const k = String(name).toLowerCase(), a = this.data[k]; if (a) this.touched.add(k); return a; }
  owner(char) { const n = String(char).toLowerCase(), a = Object.values(this.data).find(a => a.chars.some(c => c.name.toLowerCase() === n)); if (a) this.touched.add(a.name.toLowerCase()); return a; }
  async copy(to) { this.flush(true); await backup(this.db, to); }
  async password(a, password) { const salt = randomBytes(16).toString('hex'), hash = (await derive(password, salt, 32)).toString('hex'); Object.assign(a, { salt, hash }); this.of(a.name); this.save(); }
  banned(a, now = Date.now()) { return a.ban && (!a.ban.until || a.ban.until > now) ? a.ban : null; }
  async add(name, password) {
    if (!/^[A-Za-z0-9]{4,10}$/.test(name)) throw new Error('conta: 4 a 10 letras ou números');
    if (this.data[name.toLowerCase()]) throw new Error('a conta já existe');
    const salt = randomBytes(16).toString('hex');
    const hash = (await derive(password, salt, 32)).toString('hex'); if (this.data[name.toLowerCase()]) throw new Error('a conta já existe'); // outra pessoa pode ter criado enquanto a senha era preparada
    const a = this.data[name.toLowerCase()] = { name, salt, hash, chars: [], day: '', created: 0 }; this.of(name); this.save(); return a;
  }
  // Conta inexistente gasta o mesmo tempo e dá a mesma resposta.
  async check(name, password) {
    const a = this.data[String(name).toLowerCase()], t = a ?? this.nobody;
    const same = timingSafeEqual(await derive(String(password), t.salt, 32), Buffer.from(t.hash, 'hex'));
    return a && same ? a : null;
  }
  // JGPGetCharList: sem personagem, só as classes de nível mínimo 0; depois, vale o maior nível da conta.
  allowed(a) { const top = Math.max(0, ...a.chars.map(total)); return this.rules.classes.filter(c => c.minLevel <= top || a.cards?.includes(c.id)).map(c => c.id); }
  create(a, name, cls) {
    const r = this.rules, today = new Date().toISOString().slice(0, 10);
    if (typeof name !== 'string' || !/^[\x21-\x7e]+$/.test(name) || [...name].some(c => r.symbols.has(c))) return 'O nome só pode ter letras e números, sem espaço nem símbolo.';
    if (name.length < NAME_MIN || name.length > 10) return `O nome deve ter de ${NAME_MIN} a 10 caracteres.`;
    if (r.words.some(w => name.toLowerCase().includes(w))) return 'Esse nome não é permitido.';
    if (!Number.isInteger(cls) || !r.classes[cls]) return 'Classe inválida.';
    if (!this.allowed(a).includes(cls)) return `${r.classes[cls].name}: é preciso ter um personagem de nível ${r.classes[cls].minLevel} na conta.`;
    if (a.chars.length >= MAX_SLOTS) return 'A conta já tem 10 personagens.';
    if (a.day !== today) { a.day = today; a.created = 0; }
    if (a.created >= r.perDay) return `Limite de ${r.perDay} personagens criados por dia.`;
    if (Object.values(this.data).some(o => o.chars.some(c => c.name.toLowerCase() === name.toLowerCase()))) return 'Esse nome já está em uso.';
    const { str, agi, vit, ene, cmd, life, mana } = r.classes[cls];
    a.chars.push({ name, cls, level: 1, str, agi, vit, ene, cmd, life, mana }); a.created++; this.save(); return null;
  }
  async remove(a, name, password) {
    const c = a.chars.find(c => c.name === name); if (!c) return 'Personagem não encontrado.';
    if (c.level > this.rules.deleteMax) return `Só é possível apagar personagens até o nível ${this.rules.deleteMax}.`;
    if (!await this.check(a.name, password)) return 'Senha incorreta.';
    a.chars = a.chars.filter(x => x !== c); this.save(); return null;
  }
}

// Primeira execução: cria a conta "teste" com senha sorteada e a anota ao lado do arquivo de contas.
export async function ensureTestAccount(acc) {
  if (Object.keys(acc.data).length) return null;
  const password = randomBytes(6).toString('base64url').replace(/[-_]/g, 'x'), note = path.join(path.dirname(acc.file), 'conta-de-teste.txt');
  await acc.add('teste', password); fs.writeFileSync(note, `Conta de teste da versão web (só neste computador)\r\nConta: teste\r\nSenha: ${password}\r\n`); return note;
}
