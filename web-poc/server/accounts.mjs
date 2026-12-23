// Contas e personagens de TESTE, em arquivo local fora do Git. Não lê nem grava os bancos do servidor de verdade.
// As regras de criação e de exclusão vêm dos arquivos do servidor.
import { randomBytes, scrypt, timingSafeEqual } from 'node:crypto';
import fs from 'node:fs';
import path from 'node:path';
import { promisify } from 'node:util';
import { total } from '../web/rules.js';
const derive = promisify(scrypt);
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
  constructor(file, rules) { this.file = file; this.rules = rules; this.data = Object.assign(Object.create(null), fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}); this.nobody = { salt: randomBytes(16).toString('hex'), hash: '00'.repeat(32), chars: [] }; }
  save() { fs.mkdirSync(path.dirname(this.file), { recursive: true }); fs.writeFileSync(this.file + '.novo', JSON.stringify(this.data, null, 1)); fs.renameSync(this.file + '.novo', this.file); }
  async add(name, password) {
    if (!/^[A-Za-z0-9]{4,10}$/.test(name)) throw new Error('conta: 4 a 10 letras ou números');
    if (this.data[name.toLowerCase()]) throw new Error('a conta já existe');
    const salt = randomBytes(16).toString('hex');
    this.data[name.toLowerCase()] = { name, salt, hash: (await derive(password, salt, 32)).toString('hex'), chars: [], day: '', created: 0 }; this.save();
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
