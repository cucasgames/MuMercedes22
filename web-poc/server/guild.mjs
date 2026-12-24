// Guilda: criação com emblema, convite, cargos, saída e aviso. Regras de protocol.cpp (CGGuildRequestRecv em diante), user.cpp (gObjGuildMasterCapacityTest) e Common.ini [Guilds].
import fs from 'node:fs';
import path from 'node:path';
export const MASTER = 128, ASSISTANT = 64, BATTLE = 32, MEMBER = 0, KEEPER = 241; // KEEPER: NPC mestre das guildas
const RANKS = { [MASTER]: 'Mestre', [ASSISTANT]: 'Assistente', [BATTLE]: 'Mestre de batalha', [MEMBER]: 'Membro' };

// h: players, tell, send, ask, mark(p), all; symbols e words de accounts.
export function loadGuilds(dataDir, file, h) {
  const ini = fs.readFileSync(path.join(dataDir, 'Common.ini'), 'latin1'), part = ini.slice(ini.indexOf('[Guilds]')), get = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(part); if (!m) throw new Error('Falta no Common.ini: ' + k); return +m[1]; };
  const conf = { level: get('GuildCreateLevel'), create: get('GuildCreate'), destroy: get('GuildDestroy'), max: get('MaxGuildMember') };
  const data = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}, save = () => { fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(data, null, 1)); fs.renameSync(file + '.novo', file); };
  const of = p => Object.values(data).find(g => Object.hasOwn(g.members, p.name)) ?? null, rank = p => of(p)?.members[p.name], here = name => [...h.players.values()].find(p => p.name === name), online = g => Object.keys(g.members).map(here).filter(Boolean);
  // Vagas: um décimo do nível de quem lidera; Dark Lord soma um décimo do comando. O nível fica guardado para quando está fora do jogo.
  const seats = g => { const m = here(g.master); if (m) g.seats = Math.trunc(m.char.level / 10) + (m.char.cls === 4 ? Math.trunc((m.char.cmd ?? 0) / 10) : 0); return Math.min(conf.max, g.seats ?? conf.max); };
  const view = g => ({ name: g.name, mark: g.mark, master: g.master, score: g.score ?? 0, notice: g.notice ?? '', seats: seats(g), members: Object.entries(g.members).sort((a, b) => b[1] - a[1] || a[0].localeCompare(b[0])).map(([name, r]) => ({ name, rank: r, on: !!here(name) })), ...h.more?.(g) });
  const show = p => { const g = of(p); h.send(p, { k: 'guild', g: g && view(g), rank: g?.members[p.name] ?? null }); }, refresh = g => online(g).forEach(show);
  // Quem pode criar: nível, uma guilda por vez.
  const barred = p => h.frozen?.() ? h.frozen() : !conf.create ? 'A criação de guildas está fechada.' : of(p) ? 'Você já pertence a uma guilda.' : p.char.level < conf.level ? `Para criar uma guilda é preciso ter nível ${conf.level} ou mais.` : h.gens && !h.gens(p) ? 'Para criar uma guilda é preciso fazer parte de um Gens.' : '';
  const talk = p => { const why = barred(p); if (why) return h.tell(p, 'Mestre das guildas: ' + why); h.send(p, { k: 'guildnew' }); };
  function named(name) {
    if (typeof name !== 'string' || !/^[\x21-\x7e]+$/.test(name) || /["']/.test(name) || [...name].some(c => h.rules.symbols.has(c))) return 'O nome da guilda não pode ter espaço nem símbolo.'; if (name.length < 3 || name.length > 8) return 'O nome da guilda deve ter de 3 a 8 letras.';
    if (h.rules.words.some(w => name.toLowerCase().includes(w))) return 'Esse nome não é permitido.'; return Object.hasOwn(data, name.toLowerCase()) ? 'Já existe uma guilda com esse nome.' : '';
  }
  // mark: 64 algarismos hexadecimais, um por quadrado do emblema 8 x 8; 0 é vazio.
  function create(p, name, mark, final) {
    const why = barred(p) || named(name) || (/^[0-9a-f]{64}$/i.test(mark ?? '') && /[^0]/.test(mark) ? '' : 'Desenhe o emblema da guilda.'); if (why) { h.tell(p, why); return h.send(p, { k: 'guildcheck', ok: false }); } if (!final) return h.send(p, { k: 'guildcheck', ok: true });
    data[name.toLowerCase()] = { name, mark: mark.toLowerCase(), master: p.name, members: { [p.name]: MASTER }, score: 0, notice: '', born: new Date().toISOString().slice(0, 10) }; save(); h.tell(p, `Guilda ${name} criada!`); h.send(p, { k: 'guildmade' }); h.mark(p); show(p);
  }
  // O pedido parte de quem quer entrar e vai para quem lidera ou assiste.
  function refuse(p, t) {
    if (h.frozen?.()) return h.frozen(); if (!t || t === p) return 'Escolha quem lidera a guilda em que você quer entrar.'; if (of(p)) return 'Você já pertence a uma guilda.'; if (p.char.level < 6) return 'Para entrar em uma guilda é preciso ter nível 6 ou mais.'; const g = of(t);
    if (!g || g.members[t.name] < ASSISTANT) return `${t.name} não lidera uma guilda.`; if (h.gens) { const a = h.gens(p), b = h.gens(t); if (!b) return 'Quem lidera a guilda não faz parte de um Gens.'; if (a !== b) return 'Para entrar na guilda é preciso ser do mesmo Gens de quem a lidera.'; } if (p.duel || t.duel) return 'Não durante um duelo.'; if (p.asked || t.asked || p.waiting || t.waiting || t.shop || t.mixing) return `${t.name} está ocupado agora.`; return Object.keys(g.members).length >= seats(g) ? 'A guilda está cheia.' : '';
  }
  function join(p, t) { const why = refuse(p, t); if (why) return h.tell(p, why); h.ask(p, t, 'guild', 'Guilda', `${p.name} quer entrar na sua guilda.`); h.tell(p, `Pedido enviado a ${t.name}.`); }
  function answer(p, t, ok) { if (!ok) return h.tell(p, `${t.name} recusou o seu pedido.`); if (h.frozen?.()) return h.tell(p, h.frozen()); const g = of(t); if (!g || of(p) || g.members[t.name] < ASSISTANT || Object.keys(g.members).length >= seats(g)) return h.tell(p, 'Não foi possível entrar na guilda.'); g.members[p.name] = MEMBER; save(); for (const o of online(g)) h.tell(o, `${p.name} entrou na guilda ${g.name}.`); h.mark(p); refresh(g); }
  function gone(name, g) { delete g.members[name]; const p = here(name); if (p) { h.mark(p); h.send(p, { k: 'guild', g: null, rank: null }); } }
  // Sai da guilda; quem lidera desfaz a guilda inteira.
  function leave(p) {
    const g = of(p); if (!g) return; if (h.frozen?.()) return h.tell(p, h.frozen()); if (g.master !== p.name) { gone(p.name, g); save(); h.tell(p, `Você saiu da guilda ${g.name}.`); for (const o of online(g)) h.tell(o, `${p.name} saiu da guilda.`); return refresh(g); }
    if (!conf.destroy) return h.tell(p, 'Não é permitido desfazer guildas.'); const tied = h.dissolve?.(g); if (tied) return h.tell(p, tied); const l = Object.keys(g.members); delete data[g.name.toLowerCase()]; for (const n of l) { const o = here(n); if (o) h.tell(o, `A guilda ${g.name} foi desfeita.`); gone(n, g); } save();
  }
  const own = (p, name) => { const g = of(p); return !g || g.master !== p.name ? 'Só quem lidera a guilda pode fazer isso.' : !Object.hasOwn(g.members, name) ? 'Escolha um membro da lista.' : name === p.name ? 'Escolha outra pessoa.' : ''; };
  function fire(p, name) { const why = h.frozen?.() || own(p, name); if (why) return h.tell(p, why); const g = of(p), t = here(name); if (t) h.tell(t, `Você foi retirado da guilda ${g.name}.`); gone(name, g); save(); refresh(g); h.tell(p, `${name} foi retirado da guilda.`); }
  // Um assistente e tantos mestres de batalha quanto o nível de quem lidera dividido por 200, mais um.
  function promote(p, name, r) {
    const why = own(p, name) || (![ASSISTANT, BATTLE, MEMBER].includes(r) ? 'Cargo inválido.' : ''); if (why) return h.tell(p, why); const g = of(p), n = Object.entries(g.members).filter(([k, v]) => v === r && k !== name).length;
    if (r === ASSISTANT && n >= 1) return h.tell(p, 'A guilda já tem um assistente.'); if (r === BATTLE && n >= Math.trunc(p.char.level / 200) + 1) return h.tell(p, 'A guilda já tem todos os mestres de batalha permitidos.'); g.members[name] = r; save(); for (const o of online(g)) h.tell(o, `${name} agora é ${RANKS[r].toLowerCase()} da guilda.`); refresh(g);
  }
  function notice(p, t) { const g = of(p); if (!g || g.master !== p.name) return h.tell(p, 'Só quem lidera a guilda escreve o aviso.'); g.notice = t.slice(0, 60); save(); for (const o of online(g)) { h.send(o, { k: 'guildnotice', text: g.notice }); show(o); } }
  const enter = p => { const g = of(p); if (!g) return; if (g.master === p.name) seats(g); show(p); refresh(g); if (g.notice) h.send(p, { k: 'guildnotice', text: g.notice }); };
  return { conf, data, save, of, rank, talk, create, join, answer, leave, fire, promote, notice, show, enter, online, refresh, erase: name => { const g = Object.values(data).find(g => Object.hasOwn(g.members, name)); if (!g) return; delete g.members[name]; save(); }, leads: name => Object.values(data).some(g => g.master === name) };
}
