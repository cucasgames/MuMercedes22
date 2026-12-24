// Castle Siege em Loren (mapa 30) e a zona de caça da dona do castelo (mapa 31).
// Números e lugares de Events/CastleSiege.xml. Regras de CastleSiege.cpp, NpcTalk.cpp, protocol.cpp, LifeStone.cpp, Mercenary.cpp, CannonTower.cpp, GuardianStatue.cpp, Weapon.cpp e CastleSiegeSync.cpp.
import fs from 'node:fs';
import path from 'node:path';
import { ASSISTANT, BATTLE, MASTER } from './guild.mjs';
export const LOREN = 30, TRIALS = 31, GATE = 277, STATUE = 283, TOWER = 288, SHIELD = 215, CROWN = 216, SWITCHES = [217, 218], LEVER = 219, KEEPER = 220, SLING = [221, 222], SENIOR = 223, GUARDSMAN = 224, STONE = 278, HIRED = [286, 287];
const id = (g, i) => g * 512 + i, BLESS = id(14, 13), SOUL = id(14, 14), CHAOS = id(12, 15), GUARDIAN = id(14, 31), SIGN = id(14, 21), POTION = id(14, 7), ORDER = id(13, 11), CONTRACT = id(13, 7);
const SEC = 1000, MIN = 60 * SEC, DAY = 24 * 60 * MIN, HOLD = 60 * SEC, int = Math.trunc, rand = n => Math.floor(Math.random() * n), num = n => int(n).toLocaleString('pt-BR'), key = s => String(s).toLowerCase();
export const JOIN = 1, SIGNS = 3, NOTICE = 5, READY = 6, FIGHT = 7, END = 8, CYCLE = 9;
const HUNT_MAX = 300000, HUNT_STEP = 10000, TAX_MAX = 3, SIGN_ZEN = 3000, MIXES = 1000000000, LEASE = 100; // taxas: passos do porteiro e limites de protocol.cpp; LEASE: soldados contratados
const WAY = { warp: 94, tower: 97, attack: 100, defend: 105, hunt: 95, back: 109 }; // portões do mapa
const FLIGHT = 2760; // a pedra cai no 69º passo de 1/25 s do cliente, que é quem avisa a queda (0x00C5C03F)
const SPOTS = { 221: [[62, 103, 72, 112, 'Portão do castelo 1'], [88, 104, 124, 111, 'Portão do castelo 2'], [116, 105, 124, 112, 'Portão do castelo 3'], [73, 86, 105, 103, 'Pátio da frente']], 222: [[61, 88, 93, 108, 'Pátio da frente 1'], [92, 89, 127, 111, 'Pátio da frente 2'], [84, 52, 102, 66, 'Ponte']] };
const ARMY = { 1: 'Defesa', 2: 'Ataque 1', 3: 'Ataque 2', 4: 'Ataque 3' };

// h: zone, born, vanish, players, items, drops, tell, send, all, purse, save, travel(p, portão), maps, claw, hurt, vital, tops, buffs, guilds, unions, market, mark, flash, resee, book.
export function loadSiege(dataDir, file, h) {
  const X = fs.readFileSync(path.join(dataDir, 'Events/CastleSiege.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2].trim()) ? +m[2] : m[2]])), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0])), cut = (t, n) => new RegExp(`<${n}(?:\\s[^>]*)?>([\\s\\S]*?)</${n}>`).exec(t)[1];
  const main = rows(X, 'CastleSiegeEvent')[0], spare = rows(X, 'DamageReduction')[0], shots = rows(X, 'WeaponDamage')[0], days = rows(X, 'CycleSettings')[0].Days, stages = rows(X, 'Cycle').map(a => ({ n: a.Stage, at: a.Day * DAY + (a.Hour * 60 + a.Minute) * MIN })), posts = rows(X, 'NPC');
  const table = (part, kind, row) => rows(cut(cut(X, part), kind), row), COST = { [GATE]: { def: table('DefenseUpgrade', 'Gates', 'Defense'), max: table('HealthUpgrade', 'Gates', 'Health') }, [STATUE]: { def: table('DefenseUpgrade', 'Statues', 'Defense'), max: table('HealthUpgrade', 'Statues', 'Health'), rec: rows(cut(X, 'StatueHealthRecoveryUpgrade'), 'Recovery') } }, ARMOR = { [GATE]: table('DefenseSettings', 'Gates', 'Defense').map(a => a.Value), [STATUE]: table('DefenseSettings', 'Statues', 'Defense').map(a => a.Value) };
  const { players, items, guilds, tell } = h, unions = () => h.unions();

  // ---- o que fica guardado: dona, cofre, taxas, inscrições, marcas, lados e o estado de portões e estátuas
  const saved = posts.filter(a => a.DBSave), midnight = () => new Date().setHours(0, 0, 0, 0), fresh = () => ({ owner: '', money: 0, tax: { chaos: 0, shop: 0, hunt: 0 }, open: false, begin: midnight(), stage: 0, regs: {}, seq: 0, sides: {}, works: {}, mixed: '' });
  const S = Object.assign(fresh(), fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}), save = () => { fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(S, null, 1)); fs.renameSync(file + '.novo', file); };
  for (const a of saved) S.works[`${a.Index}:${a.Number}`] ??= { hp: a.MaxHP, max: a.MaxHP, def: 0, rec: 0, up: true };
  const C = { zone: null, bodies: new Map(), slings: new Map(), stones: [], hired: [], hold: {}, crown: null, middle: '', forced: 0, warned: 0, told: '', shots: [], begun: 0 };
  const find = n => guilds.data[key(n)] ?? null, guild = p => guilds.of(p), rank = p => guild(p)?.members[p.name] ?? -1, fighting = () => S.stage === FIGHT, here = () => [...players.values()].filter(p => p.zone.n === LOREN && !p.zone.event), side = p => fighting() && p?.ws ? S.sides[key(guild(p)?.name ?? '')] ?? 0 : 0;
  const kin = p => { const g = guild(p), o = S.owner && find(S.owner); return !!g && !!o && unions().pact(o).includes(g); }, lord = (p, least = ASSISTANT) => !!S.owner && key(guild(p)?.name ?? '') === key(S.owner) && rank(p) >= least, near = (p, m, d = 3) => Math.abs(p.x - m.x) <= d && Math.abs(p.y - m.y) <= d;
  const say = t => { for (const p of here()) h.send(p, { k: 'info', text: t }); }, all = t => { for (const p of players.values()) h.send(p, { k: 'info', text: t }); }, body = (n, i) => C.bodies.get(`${n}:${i}`), work = (n, i) => S.works[`${n}:${i}`], statues = () => saved.filter(a => a.Index === STATUE && work(STATUE, a.Number).up).length;

  // ---- o castelo no mapa. O mapa vazio é esquecido pelo servidor; quando volta, o castelo é montado de novo.
  const put = (n, x, y, dir, more = {}) => { const m = C.zone.mobs.spawn(n, x, y, dir, 0, { once: true, still: true, castle: true, near: 2, ...more }); h.born(C.zone, m); return m; };
  const cells = a => { const l = []; for (let y = a.StartY; y <= a.StartY + 2; y++) for (let x = a.StartX - 2; x <= a.StartX + 3; x++) l.push([x, y]); return l; }, gates = saved.filter(a => a.Index === GATE), original = new Map();
  // Portão fechado impede a passagem (SetGateBlockState). A casa que já era parede não muda.
  function block(a, on) { const w = C.zone.world, l = []; for (const [x, y] of cells(a)) { const k = 3 + y * 256 + x; if (!original.has(k)) original.set(k, w.att[k]); if (original.get(k) & 12) continue; w.att[k] = on ? w.att[k] | 8 : w.att[k] & ~8; l.push([x, y, x, y, 4, on ? 1 : 0]); } return l; }
  const ground = (l, to = here()) => { for (const p of to) for (let i = 0; i < l.length; i += 60) h.send(p, { k: 'areas', l: l.slice(i, i + 60) }); }, shutNow = a => !!body(GATE, a.Number) && !body(GATE, a.Number).open, sheet = (n, i) => { const w = work(n, i); return { hp: w.hp, max: w.max, def: ARMOR[n][w.def] }; };
  // A página troca a pose do portão aberto e esconde as estátuas fora do cerco, como o cliente original.
  const poses = (to = here()) => { const l = [...gates.map(a => body(GATE, a.Number)).filter(Boolean).map(m => [m.id, m.open ? 2 : -1]), ...posts.filter(a => a.Index === STATUE).map(a => body(STATUE, a.Number)).filter(Boolean).map(m => [m.id, fighting() ? -1 : -2])]; if (l.length) for (const p of to) h.send(p, { k: 'poses', l }); };
  function raise(a) {
    const w = work(a.Index, a.Number); if (!w.up || body(a.Index, a.Number)) return; const m = put(a.Index, a.StartX, a.StartY, a.Dir, { hp: w.max, side: 1, post: a.Number }); m.hp = w.hp; m.attack = { ...m.attack, defense: ARMOR[a.Index][w.def], magic: ARMOR[a.Index][w.def] }; C.bodies.set(`${a.Index}:${a.Number}`, m);
    if (a.Index === GATE) { m.open = !fighting(); ground(block(a, !m.open)); C.bodies.set(`${LEVER}:${a.Number}`, put(LEVER, a.StartX, a.StartY + 4, a.Dir, { post: a.Number })); }
  }
  const lower = (n, i) => { const m = body(n, i); C.bodies.delete(`${n}:${i}`); if (m && !m.dead) h.vanish(C.zone, m); }, wreck = i => { lower(LEVER, i); ground(block(gates.find(a => a.Number === i), false)); };
  function build() {
    const z = h.zone(LOREN); if (C.zone === z) return z; C.zone = z; C.bodies.clear(); C.slings.clear(); C.stones = []; C.hired = []; for (const m of z.mobs.list) if ([CROWN, ...SWITCHES, KEEPER, SENIOR, GUARDSMAN].includes(m.type - 256)) m.near = 2; for (const a of gates) block(a, false); for (const a of saved) raise(a); if (fighting()) arm(); return z;
  }
  // As torres, a barreira e as máquinas só existem durante o cerco.
  const extra = posts.filter(a => !a.DBSave); let at = 0;
  function arm() { for (const a of extra) { if (body(a.Index, a.Number) || a.Index === SHIELD && !statues()) continue; const m = put(a.Index, a.StartX, a.StartY, a.Dir, { side: a.Side, post: a.Number, ...(a.Index === TOWER && { hp: a.MaxHP, act: () => true }) }); C.bodies.set(`${a.Index}:${a.Number}`, m); } }
  function disarm() { for (const a of extra) lower(a.Index, a.Number); for (const m of C.stones.splice(0)) if (!m.dead) h.vanish(C.zone, m); for (const m of C.hired.splice(0)) if (!m.dead) h.vanish(C.zone, m); }
  const keep = m => { const w = work(m.type - 256, m.post); if (w) w.hp = Math.max(0, m.hp); }, door = (m, open) => { m.open = open; poses(); ground(block(gates.find(a => a.Number === m.post), !open)); };

  // ---- o ciclo de catorze dias
  const due = now => { let n = JOIN; for (const s of stages) if (now >= S.begin + s.at) n = s.n; return n; }, when = n => S.begin + stages.find(s => s.n === n).at, rest = now => (C.forced || when(END)) - now, date = t => new Date(t).toLocaleString('pt-BR', { day: '2-digit', month: '2-digit', hour: '2-digit', minute: '2-digit' });
  const NAMES = { 1: 'Inscrição das guildas', 2: 'Intervalo', 3: 'Entrega das marcas do senhor', 4: 'Intervalo', 5: 'Guildas escolhidas', 6: 'Preparação', 7: 'Cerco', 8: 'Trégua' };
  const score = r => { const g = find(r.name); if (!g) return -1; const m = Object.values(guilds.data).includes(g) ? h.level(g.master) : 0; return r.marks * 5 + Object.keys(g.members).length + int(m / 4); }, ranking = () => Object.values(S.regs).filter(r => find(r.name)).map(r => ({ ...r, score: score(r) })).sort((a, b) => b.score - a.score || a.seq - b.seq);
  // As três melhores inscritas viram os lados 2, 3 e 4, cada uma com a sua aliança.
  function pick() { S.sides = {}; S.heads = {}; ranking().slice(0, 3).forEach((r, i) => { S.heads[i + 2] = r.name; for (const g of unions().pact(find(r.name))) S.sides[key(g.name)] = i + 2; }); if (Object.keys(S.sides).length) all('As guildas que vão atacar o castelo foram escolhidas.'); }
  function go(n, now) {
    const was = S.stage; if (n === was) return; S.stage = n; if (n === JOIN) { S.regs = {}; S.sides = {}; S.heads = {}; S.seq = 0; } if (n === NOTICE) pick(); if (n === READY) all('Começou a preparação do cerco ao castelo de Loren.'); if (n === FIGHT) start(now); if (was === FIGHT) finish(); save(); for (const p of here()) dress(p);
  }
  function start(now) {
    if (!Object.values(S.sides).some(v => v > 1)) { S.stage = END; C.middle = ''; return all(S.owner ? `Ninguém atacou: a guilda ${S.owner} segue dona do castelo.` : 'O castelo de Loren segue sem dona.'); }
    const o = S.owner && find(S.owner); if (o) for (const g of unions().pact(o)) S.sides[key(g.name)] = 1; Object.assign(C, { middle: '', hold: {}, crown: null, begun: now, warned: now }); build(); arm(); for (const a of gates) { const m = body(GATE, a.Number); if (m) door(m, false); } for (const p of players.values()) { p.crown = 0; p.kc = 0; } poses(); scatter(true); all('O cerco ao castelo de Loren começou!'); clock(now);
  }
  // Cada lado volta para a sua área. No começo vão todos; na troca de donos, só quem ataca (ReSpawnEnemyUser).
  const AREA = { home: [74, 144, 115, 154], field: [35, 17, 144, 48] }, scatter = everybody => { for (const p of here()) if (!p.dead && !p.travel && (everybody || side(p) !== 1)) { const [x0, y0, x1, y1] = side(p) === 1 ? AREA.home : AREA.field, at = C.zone.mobs.free(x0, y0, x1 - x0 + 1, y1 - y0 + 1); if (at) h.set(p, { map: LOREN, x: at[0], y: at[1], dir: 1 }); } };
  const prize = (g, bag) => { const p = g && [...players.values()].find(p => p.name === g.master); if (!p) return; const l = h.drops.bag(`Event_CastleSiege_${bag}_GuildMaster_Reward`, p.char, LOREN).filter(o => o.it).map(o => o.it); if (l.length && !h.market().prize(p, 17, l)) for (const it of l) if (items.put(p.char, it) < 0) tell(p, 'Não havia espaço para o prêmio do cerco.'); h.purse(p); };
  function finish() {
    const old = S.owner, won = C.middle && key(C.middle) !== key(old) ? C.middle : ''; if (won) { S.owner = won; S.tax = { chaos: 0, shop: 0, hunt: 0 }; S.open = false; all(`A guilda ${won} é a nova senhora do castelo de Loren!`); } else all(old ? `A guilda ${old} defendeu o castelo de Loren!` : 'O cerco terminou e o castelo de Loren segue sem dona.');
    all('O cerco ao castelo de Loren terminou.'); if (S.owner) { const o = find(S.owner), heads = new Set([key(S.owner)]); prize(o, 'Winner_Main'); for (const g of o ? unions().pact(o) : []) if (g !== o) { heads.add(key(g.name)); prize(g, 'Winner_Alliance'); } for (const k in S.sides) { const g = find(k); if (!g || heads.has(k)) continue; prize(g, Object.values(S.heads ?? {}).some(n => key(n) === k) || key(old) === k ? 'Loser_Main' : 'Loser_Alliance'); } }
    S.regs = {}; S.sides = {}; S.heads = {}; C.crown = null; C.hold = {}; C.middle = ''; if (C.zone) { disarm(); for (const a of gates) { const m = body(GATE, a.Number); if (m) { keep(m); door(m, true); } } poses(); } for (const p of players.values()) { h.buffs().drop(p, 14, 15, 16, 17, 18); h.send(p, { k: 'siege', on: false }); }
  }
  // Uma pessoa concluiu o registro da coroa: a guilda dela passa a defender e quem defendia passa a atacar (ChangeWinnerGuild).
  function seize(p) {
    const s = side(p), g = unions().pact(guild(p)).find(o => unions().head(o)) ?? guild(p); C.middle = g.name; for (const k in S.sides) S.sides[k] = S.sides[k] === s ? 1 : S.sides[k] === 1 ? s : S.sides[k]; C.crown = null; C.hold = {}; for (const o of players.values()) o.crown = 0; for (const m of C.stones.splice(0)) if (!m.dead) h.vanish(C.zone, m);
    h.send(p, { k: 'crown', state: 1 }); all(`A guilda ${g.name} registrou a coroa e tomou o castelo!`); for (const o of here()) dress(o); scatter(false); clock(Date.now()); save();
  }
  const clock = now => { const ms = Math.max(0, rest(now)); for (const p of here()) h.send(p, { k: 'siege', on: true, ms, side: side(p), name: ARMY[side(p)] ?? 'Sem lado', lord: C.middle || S.owner, dead: p.kc ?? 0 }); };
  // O ícone do lado e a marca no nome.
  function dress(p) { const s = side(p), b = h.buffs(), k = s ? 13 + s : 0; b.drop(p, ...[14, 15, 16, 17].filter(n => n !== k)); if (k && p.zone.n === LOREN && !p.buffs[k]) b.give(p, k, -1); h.mark(p); h.book(p); }

  // ---- coroa e interruptores
  const free = n => { const s = C.hold[n], p = s && players.get(s.p.id); return !p || p !== s.p || p.dead || p.travel || p.zone !== C.zone || !near(p, s.m); }, pair = () => { const [a, b] = SWITCHES.map(n => C.hold[n]?.p); return a && b && side(a) === side(b) && side(a) > 1 ? side(a) : 0; };
  function press(p, n) {
    const k = n.type - 256; if (!fighting() || side(p) < 2) return tell(p, 'Só quem ataca usa o interruptor da coroa, durante o cerco.'); if (!near(p, n)) return; if (statues()) return tell(p, 'As estátuas da guardiã ainda protegem o interruptor.'); if ([MASTER, ASSISTANT, BATTLE, 0][main.CrownSwitchMinGuildPosition] > rank(p)) return tell(p, 'Seu cargo na guilda não permite usar o interruptor.');
    if (!free(k)) return tell(p, C.hold[k].p === p ? 'Você já segura este interruptor.' : `O interruptor está com ${C.hold[k].p.name}, da guilda ${guild(C.hold[k].p)?.name ?? '-'}.`); if (SWITCHES.some(o => o !== k && !free(o) && C.hold[o].p === p)) return tell(p, 'Você já segura o outro interruptor.'); C.hold[k] = { p, m: n, at: Date.now() }; tell(p, 'Você segura o interruptor. Fique perto dele.'); if (pair()) say(`A guilda ${guild(p).name} abriu a coroa.`);
  }
  function register(p, n) {
    if (!fighting() || side(p) < 2) return tell(p, 'Só quem ataca registra a coroa, durante o cerco.'); if (!near(p, n)) return; const g = guild(p); if ([MASTER, ASSISTANT, BATTLE, 0][main.CrownMinGuildPos] > rank(p) || g.union && !unions().head(g)) return tell(p, 'Só quem lidera a aliança registra a coroa.'); if (pair() !== side(p)) return tell(p, 'Os dois interruptores precisam estar com o seu lado.');
    if (C.crown) return tell(p, C.crown.p === p ? 'O registro já está em andamento.' : 'Outra pessoa está registrando a coroa.'); C.crown = { p, x: p.x, y: p.y, at: Date.now() }; h.send(p, { k: 'crown', state: 0, ms: Math.max(0, HOLD - (p.crown ?? 0)) }); say(`${p.name}, da guilda ${g.name}, começou a registrar a coroa!`);
  }
  function vigil(now) {
    for (const n of SWITCHES) if (C.hold[n] && free(n)) { h.ladder?.('cst', C.hold[n].p, { press: (now - C.hold[n].at) / 1000 }); tell(C.hold[n].p, 'Você soltou o interruptor.'); delete C.hold[n]; } const c = C.crown; if (!c) return; const { p } = c, spent = now - c.at + (p.crown ?? 0);
    if (players.get(p.id) !== p || p.dead || p.travel || p.zone !== C.zone || p.x !== c.x || p.y !== c.y || pair() !== side(p)) { C.crown = null; h.ladder?.('cst', p, { crown: (now - c.at) / 1000 }); p.crown = main.ResetAccumulatedTimeAfterMove && !p.dead || main.ResetAccumulatedTimeAfterKill && p.dead ? 0 : spent; if (players.get(p.id) === p) h.send(p, { k: 'crown', state: 2 }); return say('O registro da coroa foi interrompido.'); } if (spent >= HOLD) { h.ladder?.('cst', p, { crown: (now - c.at) / 1000 }); seize(p); }
  }

  // ---- portões, máquinas, inscrição, castelo e porteiro: as conversas. A página só mostra o texto e as opções; quem guarda o que cada uma faz é o servidor.
  const page = (p, n, title, t, l) => { p.desk = { m: n, l: l.map(o => o[1]) }; h.send(p, { k: 'castle', title, text: t, l: l.map(o => o[0]) }); }, bye = p => { p.desk = null; h.send(p, { k: 'castle', shut: true }); }, count = (p, i, lv) => Object.values(p.char.items).reduce((t, it) => t + (it.id === i && (lv === undefined || it.lv === lv) ? items.defs.get(i).stack ? it.dur : 1 : 0), 0);
  function spend(p, i, n, lv) { for (const k in p.char.items) { const it = p.char.items[k]; if (!n || +k < 12 || it.id !== i || lv !== undefined && it.lv !== lv) continue; const q = items.defs.get(i).stack ? it.dur : 1, use = Math.min(q, n); n -= use; if (q > use) it.dur -= use; else delete p.char.items[k]; } }
  function lever(p, n) {
    const a = gates.find(a => a.Number === n.post), m = body(GATE, n.post); if (!m) return tell(p, 'O portão foi destruído.'); if (fighting() ? side(p) !== 1 : !kin(p)) return tell(p, 'Só quem defende o castelo mexe no portão.'); page(p, n, 'Alavanca do portão', `Portão ${a.Number}: ${m.open ? 'aberto' : 'fechado'}. Durabilidade ${num(m.hp)} de ${num(m.max)}.`, [[m.open ? 'Fechar o portão' : 'Abrir o portão', () => { if (body(GATE, n.post) !== m) return; door(m, !m.open); say(`O portão ${a.Number} foi ${m.open ? 'aberto' : 'fechado'}.`); bye(p); }]]);
  }
  function sling(p, n) {
    const k = n.type - 256, s = side(p), u = C.slings.get(n); if (!fighting() || (k === 221 ? s < 2 : s !== 1)) return tell(p, 'Esta máquina é do outro lado.'); if (u && u !== p && players.get(u.id) === u && u.desk?.m === n) return tell(p, `${u.name} está usando a máquina.`); C.slings.set(n, p);
    page(p, n, k === 221 ? 'Máquina de ataque' : 'Máquina de defesa', 'Escolha onde a pedra vai cair.', SPOTS[k].map(([x0, y0, x1, y1, t]) => [t, () => { const now = Date.now(); if (now < (n.loaded ?? 0)) return tell(p, 'A máquina está sendo carregada.'); n.loaded = now + 5 * SEC; const to = { x: x0 + rand(x1 - x0), y: y0 + rand(y1 - y0) }; for (const o of here()) h.send(o, { k: 'sling', id: n.id, t: k === 221 ? 1 : 2, x: n.x, y: n.y, tx: to.x, ty: to.y }); C.shots.push({ at: now + FLIGHT, to, by: p, n, dmg: k === 221 ? shots.AttackTeam : shots.DefenseTeam }); for (const o of here()) if (Math.abs(o.x - to.x) <= 6 && Math.abs(o.y - to.y) <= 6) tell(o, 'Uma pedra está caindo perto de você!'); tell(p, 'A pedra foi lançada.'); }]));
  }
  function guardsman(p, n) {
    if (fighting()) return tell(p, 'Não é possível agora: o cerco está em andamento.'); const g = guild(p), r = g && S.regs[key(g.name)], chief = g && rank(p) === MASTER && (!g.union || unions().head(g)), now = Date.now(), next = stages.find(s => S.begin + s.at > now), l = []; let t = `${NAMES[S.stage] ?? 'Intervalo'}. ${S.owner ? `Dona do castelo: ${S.owner}.` : 'O castelo está sem dona.'}`;
    if (next && NAMES[next.n]) t += ` Depois: ${NAMES[next.n].toLowerCase()}, em ${date(S.begin + next.at)}.`; t += ` Cerco: ${date(when(FIGHT))}.`; if (r) t += ` A sua guilda está inscrita, com ${r.marks} marcas do senhor.`;
    if (S.stage === JOIN && !r) l.push(['Inscrever a guilda no cerco', () => { if (S.stage !== JOIN) return tell(p, 'O prazo de inscrição terminou.'); if (!chief) return tell(p, 'Só quem lidera a aliança inscreve a guilda.'); if (key(S.owner) === key(g.name)) return tell(p, 'A sua guilda já é dona do castelo.'); if (kin(p)) return tell(p, 'A sua guilda é aliada da dona do castelo.'); S.regs[key(g.name)] = { name: g.name, marks: 0, seq: ++S.seq }; save(); tell(p, `A guilda ${g.name} foi inscrita no cerco.`); guardsman(p, n); }]);
    if (r && S.stage <= SIGNS) l.push(['Desistir do cerco', () => { if (!chief) return tell(p, 'Só quem lidera a aliança pode desistir.'); if (!S.regs[key(g.name)] || S.stage > SIGNS) return; const back = r.marks * SIGN_ZEN; p.char.zen = Math.min(items.MAX_ZEN, p.char.zen + back); delete S.regs[key(g.name)]; save(); h.save(); h.purse(p); tell(p, `A guilda desistiu do cerco.${back ? ` ${num(back)} de zen devolvidos pelas marcas.` : ''}`); guardsman(p, n); }]);
    if (r && S.stage === SIGNS) { const many = () => count(p, SIGN, 3), give = v => { v = Math.min(v, many()); if (!v || S.stage !== SIGNS || !S.regs[key(g.name)]) return tell(p, 'Você não tem marcas do senhor na mochila.'); spend(p, SIGN, v, 3); r.marks += v; save(); h.save(); h.purse(p); tell(p, `${v} marcas entregues.`); guardsman(p, n); }; l.push(['Entregar uma marca', () => give(1)], [`Entregar todas as marcas (${many()})`, () => give(Infinity)]); }
    l.push(['Ver as guildas inscritas', () => { const list = ranking(); page(p, n, 'Guildas inscritas', list.length ? list.slice(0, 8).map((o, i) => `${i + 1}. ${o.name}: ${o.score} pontos, ${o.marks} marcas`).join('\n') : 'Nenhuma guilda se inscreveu.', [['Voltar', () => guardsman(p, n)]]); }]); page(p, n, 'Guarda do castelo', t, l);
  }
  // Preço do conserto: ApplyDamage de protocol.cpp: metade do que falta no portão, 30% na estátua, mais um milhão por melhoria.
  const mend = (n, w) => n === GATE ? int((w.max - w.hp) * .5) + w.def * 1000000 : int((w.max - w.hp) * .3) + (w.def + w.rec) * 1000000, PRICE = n => mend(n, { max: posts.find(a => a.Index === n).MaxHP, hp: 0, def: 0, rec: 0 });
  function senior(p, n) {
    if (fighting()) return tell(p, 'Agora não: o cerco está em andamento.'); if (!lord(p)) return tell(p, 'Só atendo quem governa o castelo.'); const back = ['Voltar', () => senior(p, n)], guard = f => () => { if (!lord(p) || fighting()) return bye(p); f(); };
    const pay = (jewels, zen, f) => { if (count(p, GUARDIAN) < jewels || p.char.zen < zen) return tell(p, `É preciso ter ${jewels ? `${jewels} Jewels of Guardian e ` : ''}${num(zen)} de zen.`); spend(p, GUARDIAN, jewels); p.char.zen -= zen; f(); save(); h.save(); h.purse(p); };
    const one = a => guard(() => {
      const kind = a.Index, w = work(kind, a.Number), name = `${kind === GATE ? 'Portão' : 'Estátua'} ${a.Number}`, again = one(a), l = [], refresh = () => { const m = body(kind, a.Number); if (m) { m.max = w.max; m.hp = w.hp; m.attack.defense = m.attack.magic = ARMOR[kind][w.def]; } };
      if (!w.up) l.push([`Reconstruir (${num(PRICE(kind))} de zen)`, guard(() => pay(0, PRICE(kind), () => { if (w.up) return; Object.assign(w, { up: true, max: a.MaxHP, hp: a.MaxHP, def: 0, rec: 0 }); if (C.zone) raise(a); again(); }))]);
      else { if (w.hp < w.max) l.push([`Consertar (${num(mend(kind, w))} de zen)`, guard(() => pay(0, mend(kind, w), () => { w.hp = w.max; refresh(); again(); }))]); const lv = { def: w.def, rec: w.rec, max: COST[kind].max.filter(c => c.Value <= w.max).length }; for (const [k, t] of [['def', 'Defesa'], ['max', 'Durabilidade'], ['rec', 'Recuperação']]) { const c = COST[kind][k]?.[lv[k]]; if (c) l.push([`${t}: nível ${lv[k] + 1} (${c.ReqJewelOfGuardian} Jewels of Guardian e ${num(c.ReqZen)} de zen)`, guard(() => pay(c.ReqJewelOfGuardian, c.ReqZen, () => { if (k === 'max') { w.max = c.Value; w.hp = c.Value; } else w[k]++; refresh(); again(); }))]); } }
      page(p, n, name, w.up ? `Durabilidade ${num(w.hp)} de ${num(w.max)}. Defesa nível ${w.def} (${ARMOR[kind][w.def]}).${kind === STATUE ? ` Recuperação nível ${w.rec}.` : ''}` : 'Está em ruínas.', [...l, ['Voltar', list(kind)]]);
    });
    const list = kind => guard(() => page(p, n, kind === GATE ? 'Portões' : 'Estátuas da guardiã', 'Qual deles?', [...saved.filter(a => a.Index === kind).map(a => { const w = work(kind, a.Number); return [`${kind === GATE ? 'Portão' : 'Estátua'} ${a.Number}: ${w.up ? `${int(w.hp * 100 / w.max)}%` : 'em ruínas'}`, one(a)]; }), back]));
    const taxes = guard(() => { const set = (k, d) => guard(() => { if (!lord(p, MASTER)) return tell(p, 'Só quem lidera a guilda muda os impostos.'); S.tax[k] = Math.max(0, Math.min(TAX_MAX, S.tax[k] + d)); save(); taxes(); }); page(p, n, 'Impostos', `Máquina do Chaos: ${S.tax.chaos}%. Lojas: ${S.tax.shop}%. O limite é ${TAX_MAX}%. A dona do castelo e as aliadas não pagam.`, [['Chaos: aumentar 1%', set('chaos', 1)], ['Chaos: diminuir 1%', set('chaos', -1)], ['Lojas: aumentar 1%', set('shop', 1)], ['Lojas: diminuir 1%', set('shop', -1)], back]); });
    const safe = guard(() => { const draw = v => guard(() => { if (!lord(p, MASTER)) return tell(p, 'Só quem lidera a guilda retira o tributo.'); v = Math.min(v, S.money, items.MAX_ZEN - p.char.zen); if (v < 1) return tell(p, 'Não há o que retirar.'); S.money -= v; p.char.zen += v; save(); h.save(); h.purse(p); tell(p, `${num(v)} de zen retirados do cofre.`); safe(); }); page(p, n, 'Cofre do castelo', `Tributo guardado: ${num(S.money)} de zen.`, [['Retirar 1.000.000', draw(1e6)], ['Retirar 10.000.000', draw(1e7)], ['Retirar tudo', draw(Infinity)], back]); });
    page(p, n, 'Administração do castelo', `Bem-vinda a guilda ${S.owner}. Tributo no cofre: ${num(S.money)} de zen.`, [['Portões', list(GATE)], ['Estátuas da guardiã', list(STATUE)], ['Impostos', taxes], ['Cofre', safe], ['Combinação do senhor', guard(() => blend(p, n))]]);
  }
  // CastleSpecialItemMix: 30 de cada joia e um bilhão de zen, uma vez por dia. O prêmio sai da bolsa Mix_Senior_Reward.
  function blend(p, n) {
    const need = [[BLESS, 30], [SOUL, 30], [GUARDIAN, 30]], today = new Date().toDateString(), can = () => !lord(p, [0, BATTLE, ASSISTANT, MASTER][main.LordMixMinGuildPosition]) ? 'Só quem lidera a guilda dona do castelo faz esta combinação.' : S.mixed === today ? 'A combinação de hoje já foi feita.' : need.some(([i, v]) => count(p, i) < v) || p.char.zen < MIXES ? 'Faltam joias ou zen.' : '';
    page(p, n, 'Combinação do senhor', `Pede ${need.map(([i, v]) => `${v} ${items.defs.get(i).name}`).join(', ')} e ${num(MIXES)} de zen. Uma vez por dia.`, [['Combinar', () => { const why = can(); if (why) return tell(p, why); const l = h.drops.bag('Mix_Senior_Reward', p.char, LOREN).filter(o => o.it); if (!l.length || !h.room(p.char, l[0].it)) return tell(p, 'Não há espaço no inventário.'); for (const [i, v] of need) spend(p, i, v); p.char.zen -= MIXES; S.mixed = today; items.put(p.char, l[0].it); save(); h.save(); h.purse(p); tell(p, `Você ganhou: ${items.defs.get(l[0].it.id).name}.`); bye(p); }], ['Voltar', () => senior(p, n)]]);
  }
  const fare = p => kin(p) ? 0 : S.tax.hunt, keeper = p => h.send(p, { k: 'gatekeeper', who: lord(p, MASTER) ? 3 : kin(p) ? 2 : 1, open: S.open, fee: S.tax.hunt, max: HUNT_MAX, step: HUNT_STEP });
  // Porteiro da zona de caça: quem lidera a dona abre a todos e põe o preço.
  function keep2(p, d) {
    const n = C.zone?.mobs.list.find(m => m.type - 256 === KEEPER); if (!n || p.zone !== C.zone || !near(p, n, 5)) return; if (d.set) { if (!lord(p, MASTER)) return tell(p, 'Só quem lidera a dona do castelo muda a entrada.'); if (Number.isInteger(d.fee)) S.tax.hunt = Math.max(0, Math.min(HUNT_MAX, int(d.fee / HUNT_STEP) * HUNT_STEP)); if (typeof d.open === 'boolean') S.open = d.open; save(); tell(p, 'A entrada da zona de caça foi atualizada.'); return keeper(p); }
    if (!d.enter) return; if (!kin(p) && !S.open) return tell(p, 'A zona de caça está fechada para quem não é da dona do castelo.'); const v = fare(p); if (p.char.zen < v) return tell(p, 'Zen insuficiente.'); const why = h.refuse(p, WAY.hunt); if (why) return tell(p, why); p.char.zen -= v; S.money = Math.min(items.MAX_ZEN, S.money + v); save(); h.save(); h.purse(p); h.send(p, { k: 'gatekeeper', shut: true }); h.travel(p, WAY.hunt);
  }
  function talk(p, n) {
    const k = n.type - 256; if (p.zone.n !== LOREN || p.zone.event) return false; if (k === LEVER) lever(p, n); else if (SLING.includes(k)) sling(p, n); else if (k === GUARDSMAN) guardsman(p, n); else if (k === SENIOR) senior(p, n); else if (k === KEEPER) keeper(p); else if (k === CROWN) register(p, n); else if (SWITCHES.includes(k)) press(p, n); else return k === SHIELD; return true;
  }
  function ask(p, d) { if (d.k === 'gatekeeper') return keep2(p, d); const s = p.desk; if (!s) return; if (d.bye || p.zone !== C.zone || !near(p, s.m, 5) || s.m.dead) { if (C.slings.get(s.m) === p) C.slings.delete(s.m); return bye(p); } s.l[d.o]?.(); }

  // ---- pedra da vida e soldados, largados no chão. undefined: não é o caso; '' feito; texto: recusa.
  function place(p, it, x, y) {
    const stone = it.id === ORDER && it.lv === 1; if (!stone && it.id !== CONTRACT) return undefined; if (!fighting()) return 'Só pode ser usado durante o cerco.'; if (p.zone.n !== LOREN) return 'Só pode ser usado no vale de Loren.'; if (p.zone.world.attr(x, y) & 13 || !near(p, { x, y })) ({ x, y } = p); const s = side(p), g = guild(p);
    if (stone) {
      if (s < 2 || rank(p) !== MASTER) return 'Só quem lidera uma guilda que ataca põe a pedra da vida.'; if (C.stones.some(m => m.guild === key(g.name) && !m.dead)) return 'A sua guilda já tem uma pedra da vida.'; if (x > 150 && x < 210 && y > 175 && y < 230) return 'Não é possível pôr a pedra da vida aqui.';
      C.stones.push(put(STONE, x, y, 1, { side: s, guild: key(g.name), born: Date.now(), act: () => true })); tell(p, 'A pedra da vida está sendo criada. Leva um minuto.'); return '';
    }
    if (s !== 1) return 'Só quem defende o castelo chama soldados.'; if (rank(p) < ASSISTANT) return 'Só quem lidera ou assiste a guilda chama soldados.'; if (C.hired.filter(m => !m.dead).length >= LEASE) return `Já há ${LEASE} soldados no castelo.`; if (it.lv > 1) return 'Este contrato não vale aqui.'; C.hired.push(put(HIRED[it.lv], x, y, 1, { side: 1, still: false, spare: o => side(o) < 2 })); tell(p, 'O soldado foi chamado.'); return '';
  }
  // Poções do cerco: um minuto (gObjUseBlessAndSoulPotion).
  function drink(p, it) { if (it.id !== POTION) return false; h.buffs().give(p, it.lv ? 11 : 10, 60, it.lv ? { speed: 20 } : {}); tell(p, it.lv ? 'Poção de Soul: velocidade de ataque +20 e o AG volta mais rápido, por 60 segundos.' : 'Poção de Bless: ataque +20% contra portões e estátuas, por 60 segundos.'); return true; }

  // ---- combate
  // O golpe em portão e estátua: sem poção vale 5% e gasta a arma; com a de Bless, 20% a mais. Quem defende não fere o próprio castelo.
  function soften(p, m, dmg) {
    const n = m.type - 256; if (!m.castle || !dmg) return dmg; if (!fighting() || side(p) === m.side) return 0; if (n !== GATE && n !== STATUE) return dmg; if (p.buffs[10]) return dmg + int(dmg * 20 / 100); if (p.buffs[11]) return dmg; p.blunt = (p.blunt ?? 0) + dmg; if (p.blunt > 100) { p.blunt = 0; h.blunt(p); } return int(dmg * 5 / 100);
  }
  function slain(p, m) {
    if (!m.castle) return; const n = m.type - 256; if (work(n, m.post)) { const w = work(n, m.post); w.up = false; w.hp = 0; C.bodies.delete(`${n}:${m.post}`); if (n === GATE) { wreck(m.post); say(`O portão ${m.post} foi destruído!`); for (const p of here()) h.send(p, { k: 'break', what: 'portao', x: m.x, y: m.y, dir: m.dir }); } else { say(`Uma estátua da guardiã caiu. Restam ${statues()}.`); for (const p of here()) h.send(p, { k: 'break', what: 'estatua', x: m.x, y: m.y, dir: m.dir, s: 'battlecastle/oGuardStoneDis' }); if (!statues()) { lower(SHIELD, 1); say('As estátuas caíram: o caminho da torre está aberto.'); } } save(); } else if (n === TOWER) C.bodies.delete(`${n}:${m.post}`);
  }
  const both = (a, b) => fighting() && a.zone.n === LOREN && b.zone === a.zone && !a.zone.event, foes = (a, b) => both(a, b) && (side(a) !== side(b) || main.FriendlyFire) ? 1 : 0, scale = (a, b) => !both(a, b) ? 100 : side(a) && side(a) === side(b) ? spare.SelfTeam : side(a) && side(b) ? spare.OppositeTeam : 100;
  const free2 = p => fighting() && p.zone.n === LOREN && !p.zone.event, killed = (p, t) => { t.kc = 0; if (free2(p)) { h.ladder?.('csk', p, { kills: 1 }); h.ladder?.('csk', t, { deaths: 1 }); p.kc = Math.min(255, (p.kc ?? 0) + 1); h.send(p, { k: 'siege', dead: p.kc }); h.book(p); } };
  // Quem volta à vida no cerco: na pedra da própria guilda, ou na área do seu lado.
  function home(p) { if (!free2(p)) return null; const g = key(guild(p)?.name ?? ''), s = C.stones.find(m => m.ready && !m.dead && m.guild === g); if (s) { const at = C.zone.mobs.free(s.x - 2, s.y - 2, 5, 5); if (at) return { map: LOREN, x: at[0], y: at[1], dir: 1 }; } return h.maps.land(h.maps.gates.get(side(p) === 1 ? WAY.defend : WAY.attack)); }
  // Passagem do chão: a torre pede as estátuas caídas; fora do cerco é só da dona. A zona de caça só pelo porteiro.
  function refuse(p, t, g) {
    if (g?.index === 96 || t?.index === WAY.tower) { if (!fighting()) return kin(p) ? '' : 'Só a dona do castelo e as aliadas entram na torre.'; if (!side(p)) return 'Só quem participa do cerco entra na torre.'; return side(p) !== 1 && statues() ? 'As estátuas da guardiã ainda protegem a torre.' : ''; } return t?.map === TRIALS && p.zone.n !== TRIALS ? 'A entrada é com o porteiro, em Loren.' : '';
  }

  // ---- magias do cerco: só nos mapas 30 e 31, por cargo e por mortes (SkillList.xml). A página recebe a lista do servidor.
  const SKILLS = { 67: [4, r => r === BATTLE], 68: [2, r => r === BATTLE], 69: [4, r => r === BATTLE], 70: [5, r => r >= ASSISTANT], 71: [2, r => r >= ASSISTANT], 72: [8, r => r === MASTER] }, stage = p => p.zone.n === LOREN && fighting() || p.zone.n === TRIALS, owner = c => { for (const p of players.values()) if (p.char === c) return p; return null; };
  const lent = c => { const p = owner(c); if (!p || !stage(p)) return []; const r = rank(p); return Object.keys(SKILLS).map(Number).filter(n => SKILLS[n][1](r) && !(c.cls === 6 || c.cls === 7 || c.cls === 10) && (n !== 72 || c.cls === 4)); };
  const others = (p, d) => [...players.values()].filter(o => o.zone === p.zone && !o.dead && !o.travel && Math.hypot(o.x - p.x, o.y - p.y) < d), mate = (p, o) => o === p || (side(p) ? side(p) === side(o) : !!guild(p) && guild(p) === guild(o));
  const DIR = [[-1, -1], [0, -1], [1, -1], [1, 0], [1, 1], [0, 1], [-1, 1], [-1, 0]], ahead = (p, o) => { const [a, b] = DIR[p.dir] ?? [0, 1], x = o.x - p.x, y = o.y - p.y, d = Math.hypot(x, y); return d > 0 && d < 5 && (x * a + y * b) / (d * Math.hypot(a, b)) > .7; };
  const arts = Object.fromEntries(Object.entries({
    67: p => { for (const o of others(p, 5)) if (!mate(p, o) && ahead(p, o)) h.buffs().give(o, 61, 10, {}, { hold: true }); for (const m of p.zone.mobs.list) if (m.foe && !m.dead && !m.gone && ahead(p, m) && ![GATE, STATUE, TOWER, STONE].includes(m.type - 256) && (!m.castle || m.side !== side(p))) h.buffs().give(m, 61, 10, {}, { hold: true }); },
    68: p => { for (const o of others(p, 6)) if (mate(p, o)) h.buffs().drop(o, 61); }, 69: p => { for (const o of others(p, 5)) if (mate(p, o)) h.buffs().give(o, 9, 60, { pool: int(h.mana(o) / 2) }); }, 70: (p, d, t) => { const o = t?.ws && mate(p, t) ? t : p; h.buffs().give(o, 18, 60); veil(o); }, 71: p => { for (const o of others(p, 5)) if (h.buffs().drop(o, 18)) veil(o); }, 72: p => { for (const o of others(p, 5)) if (!mate(p, o)) { h.buffs().clear(o); dress(o); veil(o); h.vital(o); } },
  }).map(([n, use]) => [n, { check: p => !stage(p) ? 'Esta magia só funciona no cerco e na zona de caça do castelo.' : !lent(p.char).includes(+n) ? 'Seu cargo na guilda não permite esta magia.' : (p.kc ?? 0) < SKILLS[n][0] ? `Esta magia pede ${SKILLS[n][0]} adversários vencidos. Você tem ${p.kc ?? 0}.` : '', use: (p, d, t, at) => { p.kc = 0; use(p, d, t, at); h.send(p, { k: 'siege', dead: 0 }); } }]));
  // Invisível: só o próprio lado vê. Cai ao atacar.
  const hidden = (p, e) => !!e.ws && e !== p && !!e.buffs?.[18] && !mate(e, p), veil = p => { p.veiled = !!p.buffs[18]; h.resee(p); }, reveal = p => { if (p.buffs[18] && h.buffs().drop(p, 18)) veil(p); };

  // ---- imposto sobre lojas e Chaos: soma no preço e vai para o cofre
  const levy = (p, kind, zen) => S.owner && S.tax[kind] && !kin(p) ? int(zen * S.tax[kind] / 100) : 0, rate = (p, kind) => S.owner && !kin(p) ? S.tax[kind] : 0, collect = v => { if (v) { S.money = Math.max(0, Math.min(items.MAX_ZEN, S.money + v)); save(); } };

  function arrive(p) { p.desk = null; if (p.zone.n === LOREN && !p.zone.event) { build(); poses([p]); ground(gates.flatMap(a => cells(a).filter(([x, y]) => !(original.get(3 + y * 256 + x) & 12)).map(([x, y]) => [x, y, x, y, 4, shutNow(a) ? 1 : 0])), [p]); dress(p); if (fighting()) clock(Date.now()); } else { if ([14, 15, 16, 17, 18].some(n => p.buffs[n])) { h.buffs().drop(p, 14, 15, 16, 17, 18); veil(p); } h.send(p, { k: 'siege', on: false }); if (p.zone.n === TRIALS) h.book(p); } }
  let last = 0, second = 0, volley = 0;
  function tick(now) {
    if (now >= last && now - last < 100) return; last = now; const on = fighting() || (h.live?.('cerco') ?? true); if (C.forced ? now >= C.forced : true) { if (C.forced) { C.forced = 0; S.begin = now - stages.find(s => s.n === END).at; } if (now >= S.begin + days * DAY) { S.begin += int((now - S.begin) / (days * DAY)) * days * DAY; if (on) go(JOIN, now); } const n = on ? due(now) : END; if (n !== S.stage && !(S.stage === END && n === FIGHT)) { /* sem atacantes o cerco acaba na hora e não recomeça */ if (n > NOTICE && n <= FIGHT && S.stage < NOTICE) pick(); go(n === CYCLE ? END : n, now); } }
    if (C.zone && (fighting() || here().length)) build(); for (const s of [...C.shots]) if (now >= s.at) { C.shots.splice(C.shots.indexOf(s), 1); for (const p of here()) if (!p.dead && Math.abs(p.x - s.to.x) <= 3 && Math.abs(p.y - s.to.y) <= 3) h.hurt(p, h.shelter(p, s.dmg), s.by.zone === C.zone && players.get(s.by.id) === s.by ? s.by : s.n); }
    if (now >= second && now - second < SEC) { if (fighting()) vigil(now); return; } second = now; for (const p of players.values()) { if (!!p.buffs[18] !== !!p.veiled) veil(p); if (p.buffs[11]) p.ag = Math.min(h.tops(p).ag ?? Infinity, p.ag + 8); if (p.desk && !p.desk.own && (p.zone !== C.zone || !near(p, p.desk.m, 5))) ask(p, { bye: true }); } if (!fighting()) return; C.zone.used = now; vigil(now);
    const left = rest(now), every = left <= 3 * MIN ? MIN : 3 * MIN; if (now - C.warned >= every) { C.warned = now; clock(now); all(`O cerco termina em ${Math.max(1, Math.round(left / MIN))} minutos.`); } const l = here().filter(p => !p.dead && !p.travel);
    const heal = (p, n) => { const t = h.tops(p); if (p.hp >= t.life && p.mp >= t.mana && p.ag >= t.ag) return; p.hp = Math.min(t.life, p.hp + int(t.life * n / 100)); p.mp = Math.min(t.mana, p.mp + int(t.mana * n / 100)); p.ag = Math.min(t.ag, p.ag + int(t.ag * n / 100)); h.vital(p); };
    for (const a of saved) if (a.Index === STATUE) { const m = body(STATUE, a.Number); if (m) for (const p of l) if (side(p) === 1 && near(p, m)) heal(p, work(STATUE, a.Number).rec + 1); } for (const m of C.bodies.values()) if (m.post && !m.dead) keep(m);
    for (const m of C.stones) if (!m.dead) { if (!m.ready && now - m.born >= MIN) { m.ready = true; for (const p of l) if (key(guild(p)?.name ?? '') === m.guild) tell(p, 'A pedra da vida da sua guilda está pronta.'); } if (m.ready) for (const p of l) if (side(p) === m.side && near(p, m)) heal(p, 1); }
    if (now - volley >= 2 * SEC) { volley = now; for (const a of extra) if (a.Index === TOWER) { const m = body(TOWER, a.Number); if (!m || m.dead || rand(2)) continue; for (const p of l) if (side(p) > 1 && Math.hypot(p.x - m.x, p.y - m.y) < 7) { h.flash(m, 50, p); h.claw(m, p); } } }
  }
  // Só para testes: põe a guilda como dona, ou começa e termina o cerco agora.
  function rehearse(p, what, secs = 1800) {
    const now = Date.now(), g = guild(p), to = n => { S.begin = now - stages.find(s => s.n === n).at; C.forced = 0; go(n, now); }; if (what === 'dona') { if (!g) return 'Teste: entre em uma guilda antes.'; S.owner = g.name; save(); for (const o of here()) dress(o); return `Teste: a guilda ${g.name} é dona do castelo.`; }
    if (what === 'inscricao') { to(JOIN); return 'Teste: inscrição aberta.'; } if (what === 'marcas') { to(SIGNS); return 'Teste: entrega de marcas aberta.'; } if (what === 'fim') { if (!fighting()) return 'Teste: não há cerco.'; C.forced = 0; to(END); return 'Teste: cerco encerrado.'; }
    if (what === 'cerco') { if (g && !S.regs[key(g.name)] && !kin(p)) S.regs[key(g.name)] = { name: g.name, marks: 0, seq: ++S.seq }; pick(); S.begin = now - stages.find(s => s.n === FIGHT).at; C.forced = now + secs * SEC; go(FIGHT, now); return fighting() ? 'Teste: o cerco começou.' : 'Teste: nenhuma guilda ataca.'; } return 'Teste: use /castelo dona, inscricao, marcas, cerco ou fim.';
  }
  const kinds = n => n === LOREN ? [GATE, STATUE, LEVER, ...(fighting() ? [TOWER, SHIELD, ...SLING, STONE, ...HIRED] : [])] : [];
  const erase = g => { delete S.regs[key(g)]; if (key(S.owner) === key(g)) { S.owner = ''; S.tax = { chaos: 0, shop: 0, hunt: 0 }; } save(); };
  return { S, C, conf: { main, spare, shots, stages, days, posts }, side, kin, lord, talk, ask, place, drink, soften, slain, foes, scale, free: free2, killed, home, refuse, lent, arts, hidden, reveal, levy, rate, collect, arrive, tick, go, build, rehearse, kinds, erase, fighting, statues, ranking, count, spend, mark: p => side(p) ? { cs: side(p) } : kin(p) ? { cs: 1 } : {}, owner: () => S.owner || null, frozen: () => fighting() ? 'As alianças não mudam durante o cerco.' : '' };
}
