// Eventos e instâncias: Blood Castle, Devil Square, Chaos Castle, Imperial Guardian e Invasão Dourada.
// Números e horários vêm de MuServer/Data/Events; a ordem dos acontecimentos, de BloodCastle.cpp, DevilSquare.cpp, ChaosCastle.cpp, ImperialGuardian.cpp e AttackEvent.cpp.
// Cada sala é uma zona própria, com cópia do terreno: abrir a ponte de uma não mexe na outra.
import { KEY } from './switches.mjs';
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, isBag, total as levelOfChar } from '../web/rules.js';
import { EV } from './missions.mjs';
import { DG, loadDouble, LUGARD } from './double.mjs';
import { IT as TEMPLE, loadTemple } from './temple.mjs';
import { PASS as EXTRA, TOGETHER, loadTogether } from './together.mjs';
import { loadTormented } from './tormented.mjs'; import { loadCups } from './cups.mjs';
import { M, tally as pass } from './season.mjs'; // tally, aqui, é a conta de entradas do dia
const int = Math.trunc, rand = n => Math.floor(Math.random() * n), id = (g, i) => g * 512 + i, SEC = 1000, MIN = 60 * SEC;
const attrs = t => { const o = Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2].trim()])); for (const k in o) if (/^-?\d+(\.\d+)?$/.test(o[k])) o[k] = +o[k]; return o; };
export const CC = 0, BC = 1, DS = 2, IG = 5; // posição de cada um na janela de eventos do cliente (0x00854C47)
const NAMES = { [CC]: 'Chaos Castle', [BC]: 'Blood Castle', [DS]: 'Devil Square', [IG]: 'Fortaleza Imperial', [DG]: 'Doppelganger', [TEMPLE]: 'Illusion Temple', [TOGETHER]: 'Chefe em grupo' };
const WEAPON = id(13, 19), STAFF = 132, GUARDIAN = 232, GATE = 131;
export const HOSTS = new Map([[719, BC], [237, DS], [720, DS], [LUGARD, DG], [723, DG], [522, IG], [385, TEMPLE], [722, TEMPLE]]); // NPCs de entrada: NpcTalk.cpp. As Mirage (user.cpp:4112) não têm conversa no código que temos: ESTIMADO pelo evento delas

// ---- tabelas do código do servidor
const BC_EXP = [[20000, 20000, 5000, 160], [50000, 50000, 10000, 180], [80000, 80000, 15000, 200], [90000, 90000, 20000, 220], [100000, 100000, 25000, 240], [110000, 110000, 30000, 260], [120000, 120000, 35000, 280]];
const BC_ZEN = [[20000, 10000], [50000, 25000], [100000, 50000], [150000, 80000], [200000, 100000], [250000, 120000], [300000, 140000]];
const DOOR = [[13, 76, 15, 79], [11, 80, 25, 89], [8, 80, 10, 83]], BRIDGE = [13, 70, 15, 75], ENTRY = [13, 15, 15, 23];
const DS_BONUS = [[0, 0, 0, 170, 170, 170, 170], [20, 90, 120, 400, 400, 400, 400], [10, 10, 10, 200, 200, 200, 200]]; // %, por classe e praça
const CC_COST = [25000, 80000, 150000, 250000, 400000, 650000, 850000], CC_EXP = [[500, 1000], [1000, 1500], [1500, 2000], [2000, 2500], [2500, 3000], [3000, 3500], [4000, 4500]], CC_JEWELS = [[1, 2], [1, 3], [1, 3], [2, 2], [2, 3], [2, 3], [2, 4]];
const CC_ALL = [23, 75, 44, 108], CC_PITS = [[32, 84, 35, 87], [32, 96, 35, 99]]; // buracos do meio, sempre abertos
const CC_RINGS = [[[23, 75, 44, 76], [43, 77, 44, 108], [23, 107, 42, 108], [23, 77, 24, 106]], [[25, 77, 42, 78], [41, 79, 42, 106], [25, 105, 40, 106], [25, 79, 26, 104]], [[27, 79, 40, 80], [39, 81, 40, 104], [27, 103, 38, 104], [27, 81, 28, 102]]];
const CC_SAFE = [[23, 75, 44, 108], [25, 77, 42, 106], [27, 79, 40, 104], [29, 81, 38, 102]], BLOW = [[3, 4], [3, 4], [2, 3], [0, 1]], BLOW_DMG = [15, 15, 10, 5];
const IG_MAP = [72, 69, 70, 71, 69, 70, 71], IG_GATE = [[322, 307, 312, 317, 307, 312, 317], [324, 309, 314, 319, 309, 314, 319], [326, 311, 316, 321, 311, 316, 321], [328]];
const LIMIT = { [CC]: 4, [BC]: 4, [DS]: 4, [IG]: 4, [DG]: 4, [TEMPLE]: 1, [TOGETHER]: 1 }, GATES = { [BC]: [66, 67, 68, 69, 70, 71, 80], [DS]: [58, 59, 60, 61, 111, 112, 270], [CC]: [82, 83, 84, 85, 86, 87, 272] };
const TICKET = { [BC]: [[id(13, 18)], [id(13, 47), 1]], [DS]: [[id(14, 19)], [id(13, 46), 1]], [CC]: [[id(13, 29)], [id(13, 121), 1]], [IG]: [[id(20, 108), 1], [id(14, 102)], [id(13, 126), 1]], [DG]: [[id(14, 111)], [id(13, 125), 1]], [TEMPLE]: [], [TOGETHER]: [[id(20, 109), 1]] }; // o 1 marca os que gastam um uso por vez
const EMPTY = { [BC]: 'É preciso ter uma Capa da Invisibilidade ou um ingresso do Blood Castle.', [DS]: 'É preciso ter um Convite do Diabo ou um ingresso da Devil Square.', [CC]: 'É preciso ter uma Armadura do Guarda ou um ingresso do Chaos Castle.', [IG]: 'É preciso ter um ingresso da Fortaleza Imperial.', [DG]: 'É preciso ter um Espelho das Dimensões ou um ingresso do Doppelganger.', [TOGETHER]: 'É preciso ter o ingresso do Chefe em grupo.' };
const OUT = { die: { [BC]: 503, [DS]: 503, [CC]: 503, [IG]: 680 }, end: { [BC]: 22, [DS]: 503, [CC]: 22, [IG]: 680 } };
const inside = (x, y, [a, b, c, d]) => x >= a && x <= c && y >= b && y <= d;

export function loadEvents(dataDir, h) { // h: o que o servidor oferece (zonas, viagem, avisos, prêmios)
  const { maps, items, drops, players } = h, read = f => fs.readFileSync(path.join(dataDir, 'Events', f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), tags = (x, t) => [...x.matchAll(new RegExp(`<${t}\\s[^>]*>`, 'g'))].map(m => attrs(m[0]));
  const part = (x, t) => new RegExp(`<${t}[\\s>][\\s\\S]*?</${t}>`).exec(x)?.[0] ?? '', levels = (x, t) => tags(part(x, 'EntryLevel'), t).map(a => [a.MinLevel, a.MaxLevel === 'MAX' ? Infinity : a.MaxLevel]);
  const hours = x => tags(part(x, 'Schedule'), 'Start').map(a => a.Hour * 60 + a.Minute).sort((a, b) => a - b), one = (x, t) => tags(x, t)[0];
  const B = read('BloodCastle/BloodCastle.xml'), BM = read('BloodCastle/BloodCastle_Monster.xml'), D = read('DevilSquare/DevilSquare_Classic.xml'), DM = read('DevilSquare/DevilSquare_Classic_Monsters.xml'), C = read('ChaosCastle/ChaosCastle.xml'), CM = read('ChaosCastle/ChaosCastle_Monster.xml'), I = read('ImperialGuardian/ImperialGuardian.xml'), IM = read('ImperialGuardian/ImperialGuardian_Monster_Spawn.xml');
  const blocks = (x, t, key) => new Map([...x.matchAll(new RegExp(`<${t}\\s([^>]*)>([\\s\\S]*?)</${t}>`, 'g'))].map(m => [attrs(m[1])[key], { ...attrs(m[1]), body: m[2] }]));
  const DT = one(D, 'Time'), BT = one(B, 'Time'), CT = one(C, 'Time'), IT = one(I, 'Time');
  const cast = blocks(BM, 'Castle', 'Level'), square = blocks(DM, 'Monster', 'EventLevel'), chaos = blocks(CM, 'Castle', 'Level'), days = blocks(IM, 'Map', 'Day');
  const conf = {
    [BC]: { times: hours(B), levels: levels(B, 'Castle'), open: BT.ToOpen, max: 10, hp: tags(part(B, 'EventSettings'), 'Castle'), kills: attrs(/<BloodCastle [^>]*>/.exec(B)[0]).MonsterKillReqPerPlayer },
    [DS]: { times: hours(D), levels: levels(D, 'Square'), open: DT.ToOpen, max: attrs(/<DevilSquare_Classic [^>]*>/.exec(D)[0]).MaxPlayerPerRoom, turns: tags(part(D, 'MonsterAppearanceSettings'), 'Square'), bosses: tags(part(D, 'BossAppearanceSettings'), 'Square'), ranks: tags(part(D, 'RankingBonusSettings'), 'Square') },
    [CC]: { times: hours(C), levels: levels(C, 'Castle'), open: CT.StartIn, max: 70 },
    [IG]: { times: null, levels: [[one(I, 'Event').ReqLevel, Infinity]], open: 0, max: 1, loot: attrs(/<ImperialGuardian [^>]*>/.exec(I)[0]).LootTime },
  };
  const igScale = one(read('ImperialGuardian/ImperialGuardian_Monster_Info.xml'), 'Monster');
  const live = ev => h.live?.(KEY[ev] ?? (ev === IG ? 'ig' : 'grupo')) ?? true; // chaves do painel
  const forced = {}; // só na PoC: início pedido pelo comando de teste
  // Próximo começo, contando do relógio deste computador.
  function next(ev, now = Date.now()) { if (forced[ev] > now) return forced[ev]; const t = conf[ev].times; if (!t || !live(ev)) return null; const d = new Date(now); d.setHours(0, 0, 0, 0); for (let k = 0; k < 2; k++) { for (const m of t) { const v = new Date(d); v.setMinutes(m); if (+v > now) return +v; } d.setDate(d.getDate() + 1); } return null; }
  const isOpen = (ev, now = Date.now()) => { if (ev === IG) return live(IG) || forced[IG] !== undefined; const t = next(ev, now); return t !== null && t - now <= conf[ev].open * MIN; };
  const levelOf = (ev, lv) => conf[ev].levels.findIndex(([a, b]) => lv >= a && lv <= b);
  const today = () => { const d = new Date(); return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`; }, tally = c => { if (c.visits?.day !== today()) c.visits = { day: today() }; return c.visits; };
  const count = (p, ev) => { const v = tally(p.char); v[ev] = (v[ev] ?? 0) + 1; h.save(); };
  const ticket = (c, ev) => { for (const [n, uses] of TICKET[ev]) for (const [pos, it] of Object.entries(c.items)) if (isBag(+pos) && it.id === n && (uses ? it.dur > 0 : !it.lv)) return { pos: +pos, it, uses }; return null; };
  const spend = (p, t) => { if (!t.uses || --t.it.dur <= 0) delete p.char.items[t.pos]; };

  // ---- sala
  const rooms = new Set(), roomOf = p => p.zone.event ?? null;
  function room(ev, lv, map, start, kinds, mask) {
    const z = h.open(map, `e${ev}:${lv}:${h.nextId()}`, mask), r = { ev, lv, z, start, phase: 'wait', end: start, people: new Map(), areas: new Map(), kinds: [...new Set(kinds)], beat: 0, said: {}, noLoss: ev !== IG, half: ev === BC };
    r.living = () => [...r.people.values()].filter(e => players.has(e.p.id) && e.p.zone === z && !e.p.dead); r.send = o => { for (const e of r.people.values()) if (e.p.zone === z) h.send(e.p, o); }; r.tell = t => r.send({ k: 'info', text: t });
    // Liga ou desliga um bit em uma área do terreno, aqui e na tela de quem está na sala.
    r.area = (list, bit, on) => { const l = list.map(a => [...a, bit, on ? 1 : 0]); for (const [a, b, c, d] of list) for (let y = b; y <= d; y++) for (let x = a; x <= c; x++) { const i = 3 + y * 256 + x; on ? z.world.att[i] |= bit : z.world.att[i] &= ~bit; } for (const a of l) { const k = a.slice(0, 5).join(); r.areas.delete(k); r.areas.set(k, a); } r.send({ k: 'areas', l }); };
    r.timer = (title, ms) => { r.clock = { title, until: Date.now() + ms }; r.send({ k: 'timer', title, ms }); };
    r.add = (n, x, y, dir, dist, more) => { const m = z.mobs.spawn(n, x, y, dir, dist, more); h.born(z, m); return m; };
    r.clean = () => { for (const m of z.mobs.wipe()) h.gone(z, m); h.sweep(z); };
    z.event = r; rooms.add(r); return r;
  }
  function close(r) { rooms.delete(r); r.clean(); h.shut(r.z); }
  const put = (r, p) => { r.people.set(p.id, { p, name: p.name, score: 0, kills: 0, beaten: 0, exp: 0, zen: 0, state: 0 }); };
  const evict = (r, gate) => { for (const e of [...r.people.values()]) if (players.has(e.p.id) && e.p.zone === r.z && !e.p.dead) h.travel(e.p, gate); };
  // Prêmio: no original vai para a mochila, o chão ou o baú de Gremory, que não existe na web. Aqui vai para a mochila e, sem espaço, para o chão.
  function prize(p, file) { const got = drops.bag(file, p.char, p.zone.n), names = []; for (const o of got) { if (o.zen) { p.char.zen = Math.min(items.MAX_ZEN, p.char.zen + o.zen); names.push(`${o.zen.toLocaleString('pt-BR')} de zen`); } else if (o.ruud) { p.char.ruud = (p.char.ruud ?? 0) + o.ruud; names.push(`${o.ruud} ruud`); } else { const d = items.defs.get(o.it.id); names.push(d.name + (o.it.lv ? ' +' + o.it.lv : '')); if (items.put(p.char, o.it) < 0) h.toss(p.zone, p.x, p.y, o, p.char); } } h.purse(p); h.save(); return names; }
  const pay = (p, exp, zen) => { p.char.zen = Math.min(items.MAX_ZEN, p.char.zen + zen); h.exp(p, exp); h.purse(p); };
  // Janela de resultado: linhas de texto; o cliente mostra na própria tela do evento.
  const result = (r, p, title, lines) => h.send(p, { k: 'result', title, lines });

  // ---- Blood Castle
  const mobs = body => tags(body, 'Monster').map(a => ({ n: a.Index, x: a.StartX, y: a.StartY, dir: a.Dir ?? 0, dist: a.Distance ?? 0 }));
  function bloodCastle(lv, start) {
    const src = cast.get(lv), all = mobs(part(src.body, 'General')), bosses = mobs(part(src.body, 'Bosses')), hp = conf[BC].hp[lv], arch = one(src.body, 'Archangel'), r = room(BC, lv, arch.MapNumber, start, [GUARDIAN, GATE, STAFF, 133, 134, ...all.map(m => m.n), ...bosses.map(m => m.n)]);
    r.area([ENTRY], 4, true); r.area([BRIDGE], 8, true); r.area(DOOR, 4, true); r.add(GUARDIAN, arch.StartX, arch.StartY, arch.Dir, 0);
    let stage = 0, killed = 0, need = 0, door = null, by = {}, warned = false; const quiet = new Set(bosses.map(b => b.n)), N = lv + 1;
    const goal = () => r.send({ k: 'goal', text: ['Elimine os monstros', 'Destrua o portão do castelo', 'Elimine os lacaios de Kundun', 'Destrua a estátua de cristal', 'Leve a arma ao Arcanjo', 'Missão cumprida'][stage], now: stage === 0 || stage === 2 ? Math.min(killed, need) : null, of: need }); r.goal = goal;
    const finish = (win, who) => {
      r.phase = 'end'; const left = Math.max(0, int((r.end - Date.now()) / 1000)); r.end = Date.now() + BT.ToClose * MIN; stage = win ? 5 : stage; r.clean(); for (const e of r.people.values()) disarm(e.p);
      if (win) r.add(GUARDIAN, arch.StartX, arch.StartY, arch.Dir, 0); r.tell(win ? `Missão do Blood Castle cumprida por ${who.name}!` : 'A invasão ao Blood Castle fracassou!'); r.timer('O castelo fecha em', BT.ToClose * MIN);
      for (const e of r.people.values()) { if (!players.has(e.p.id) || e.p.zone !== r.z) continue; const p = e.p, team = o => !!o && (o === p || !!o.party && o.party === p.party), mine = win && team(who), [g, s, d, t] = BC_EXP[lv]; if (mine) h.mission(p, EV.bcWin); if (!win) { h.ladder?.('bc', p, { plays: 1, score: -300 }, lv + 1); result(r, p, 'Blood Castle ' + N, ['Fracasso', 'Pontos: -300']); continue; }
        const exp = (team(by.gate) ? g : 0) + (team(by.statue) ? s : 0) + (mine ? d : 0) + left * t, zen = BC_ZEN[lv][mine ? 0 : 1]; pay(p, exp, zen); h.ladder?.('bc', p, { plays: 1, score: mine ? 1000 : p.dead ? 300 : 600 }, lv + 1); const got = mine ? prize(p, `Event_BloodCastle(${N})_Reward`) : []; result(r, p, 'Blood Castle ' + N, [mine ? 'Vitória' : 'Castelo vencido', `Experiência: ${exp.toLocaleString('pt-BR')}`, `Zen: ${zen.toLocaleString('pt-BR')}`, `Pontos: ${mine ? 1000 : p.dead ? 300 : 600}`, ...got.map(n => 'Prêmio: ' + n)]); }
      r.send({ k: 'goal' });
    };
    r.tick = now => {
      if (r.phase === 'wait') { if (now < start) return; r.phase = 'count'; r.end = start + MIN; for (const e of r.living()) count(e.p, BC); r.tell(`A missão ${N} do Blood Castle começa em 60 segundos.`); return r.timer('A missão começa em', r.end - now); }
      if (r.phase === 'count') { if (now < r.end) return; r.phase = 'play'; r.end = now + BT.PlayDuration * MIN; r.area([ENTRY], 4, false); const g = one(src.body, 'Gate'); door = r.add(GATE, g.StartX, g.StartY, 1 /* BloodCastle.cpp:1635 ignora o Dir do XML */, 0, { hp: hp.StatueHP /* DestroyCastleDoor: o servidor dá ao portão a vida da estátua, e não o GateHP */, still: true, shut: true, once: true }); for (const m of all) r.add(m.n, m.x, m.y, m.dir, m.dist); need = conf[BC].kills * r.living().length; for (const e of r.living()) pass(e.p, M.blood); r.tell(`A missão ${N} do Blood Castle começou!`); r.timer('Tempo restante', r.end - now); return goal(); }
      if (now >= r.end) { if (r.phase === 'play') return finish(false); evict(r, OUT.end[BC]); return close(r); }
      if (r.phase === 'play' && !r.living().length) return finish(false);
      if (r.phase === 'play' && !warned && r.end - now <= 30 * SEC) { warned = true; r.send({ k: 'count', title: 'Fim da missão em', n: int((r.end - now) / 1000) }); }
    };
    r.slain = (p, m) => {
      const n = m.type - 256; if (r.phase !== 'play') return;
      if (stage === 0 && !quiet.has(n) && n !== GATE && ++killed >= need) { stage = 1; r.tell('Monstros eliminados! Destrua o portão do castelo!'); goal(); r.send({ k: 'bridge' }); r.area([BRIDGE], 8, false); h.later(3000, () => { if (rooms.has(r) && r.phase === 'play') door.shut = false; }); }
      else if (n === GATE) { r.send({ k: 'break' }); by.gate = p; for (const e of r.people.values()) if (players.has(e.p.id) && e.p.zone === r.z && (e.p === p || e.p.party && e.p.party === p.party)) h.mission(e.p, EV.bcDoor); stage = 2; killed = 0; need = Math.min(10, 2 * r.living().length); r.area(DOOR, 4, false); r.tell(`${p.name} destruiu o portão do castelo!`); for (const b of bosses) r.add(b.n, b.x, b.y, b.dir, b.dist); goal(); }
      else if (stage === 2 && quiet.has(n) && ++killed >= need) { stage = 3; const s = one(src.body, 'Statue'); r.relic = STAFF + rand(3); r.add(r.relic, s.StartX, s.StartY, 1 /* BloodCastle.cpp:1789 */, 0, { hp: hp.StatueHP, still: true, once: true }); r.tell('Os lacaios de Kundun foram vencidos! Destrua a estátua de cristal!'); goal(); }
      else if (n >= STAFF && n <= 134) { r.send({ k: 'break' }); by.statue = p; stage = 4; r.tell(`${p.name} destruiu a estátua de cristal!`); drop(m.x, m.y, n - STAFF); goal(); } else if (stage === 0 || stage === 2) goal();
    };
    const drop = (x, y, kind) => { r.kind = kind; const l = h.toss(r.z, x, y, { it: { id: WEAPON, lv: kind, skill: 0, luck: 0, opt: 0, dur: 1 } }); if (l) l.until = Infinity; };
    const disarm = p => { const k = Object.keys(p.char.items).find(k => p.char.items[k].id === WEAPON); if (k === undefined) return false; delete p.char.items[k]; if (p.ws.readyState === 1) h.purse(p); return true; };
    r.taken = (p, l) => { if (l.it?.id === WEAPON && r.phase === 'play') r.tell(`${p.name} pegou ${['o Cajado Divino', 'a Espada Divina', 'a Besta Divina'][l.it.lv]} do Arcanjo.`); };
    r.lost = p => { if (disarm(p) && r.phase === 'play') drop(p.x, p.y, r.kind); };
    r.talk = (p, n) => { if (n !== GUARDIAN) return false; if (r.phase !== 'play') h.tell(p, stage === 5 ? 'Arcanjo: a missão já foi cumprida. Obrigado!' : 'Arcanjo: aguarde o começo da missão.'); else if (disarm(p)) { h.tell(p, 'Arcanjo: você trouxe a minha arma! Receba a minha gratidão.'); finish(true, p); } else h.tell(p, 'Arcanjo: traga de volta a minha arma divina.'); return true; };
    r.canTake = l => l.it?.id === WEAPON; return r;
  }

  // ---- Devil Square
  function devilSquare(lv, start) {
    const src = square.get(lv), spots = tags(src.body, 'Spawn'), turns = conf[DS].turns.filter(t => t.Level === lv), bosses = conf[DS].bosses.filter(b => b.Level === lv), r = room(DS, lv, src.MapNumber, start, [...spots.map(s => s.Index), ...turns.map(t => t.MonsterIndex), ...bosses.map(b => b.MonsterIndex)]);
    const N = lv + 1, place = s => r.z.mobs.free(s.StartX, s.StartY, Math.max(1, s.EndX - s.StartX), Math.max(1, s.EndY - s.StartY)); let boss = false, warned = false, five = 4;
    // Quem renasce volta em outra casa da praça, com um tipo sorteado entre os daquele minuto.
    const turn = s => m => { const t = (Date.now() - start) / MIN, l = turns.filter(v => t >= v.SpawnStartTime && t < v.SpawnEndTime); if (l.length) r.z.mobs.mold(m, l[rand(l.length)].MonsterIndex); const q = place(s); if (q) [m.x0, m.y0] = q; };
    const rank = () => [...r.people.values()].filter(e => players.has(e.p.id) && e.p.zone === r.z).sort((a, b) => b.score - a.score), total = e => e.score + int(e.score * (DS_BONUS[e.p.char.cls]?.[lv] ?? 0) / 100);
    const board = () => r.send({ k: 'goal', text: 'Pontos', list: rank().slice(0, 5).map(e => [e.name, e.score]) }); r.goal = board;
    r.tick = now => {
      if (r.phase === 'wait') { if (now < start) return; r.phase = 'play'; r.end = start + DT.PlayDuration * MIN; for (const e of r.living()) { count(e.p, DS); pass(e.p, M.devil); } for (const s of spots) for (let i = 0; i < s.Count; i++) { const q = place(s); if (q) r.add(s.Index, ...q, -1, s.Distance, { regen: SEC, turn: turn(s) }); } r.tell('A Devil Square começou!'); r.timer('Tempo restante', r.end - now); return board(); }
      if (now >= r.end) { const l = rank(); for (const e of l) e.score = total(e); l.sort((a, b) => b.score - a.score); l.forEach((e, i) => { const n = l.length, k = n <= 6 ? Math.min(i, 3) : i === 0 ? 0 : i + 1 <= n * .3 ? 1 : i + 1 <= n * .5 ? 2 : 3, a = conf[DS].ranks.find(x => x.Level === lv && x.RankingPlace === k); if (e.p.dead) return; if (e.score > 0) h.ladder?.('ds', e.p, { score: e.score }, lv + 1); h.mission(e.p, EV.dsWin); pay(e.p, a.ExpBonus, a.ZenBonus); const got = prize(e.p, `Event_DevilSquare_Rank(${Math.min(5, i + 1)})_Reward`); result(r, e.p, 'Devil Square ' + N, [`${i + 1}º lugar`, `Pontos: ${e.score.toLocaleString('pt-BR')}`, `Experiência: ${a.ExpBonus.toLocaleString('pt-BR')}`, `Zen: ${a.ZenBonus.toLocaleString('pt-BR')}`, ...got.map(g => 'Prêmio: ' + g)]); }); evict(r, OUT.end[DS]); return close(r); }
      if (!boss && now - start >= bosses[0]?.SpawnTime * MIN) { boss = true; for (const b of bosses) { const q = place(b); if (q) r.add(b.MonsterIndex, ...q, -1, 30, { once: true }); } r.tell('Os chefes da praça chegaram!'); }
      const left = r.end - now; if (Math.ceil(left / MIN) <= five * 5 - 5 && five > 1) { five--; r.tell(`Devil Square: faltam ${five * 5} minutos.`); } if (!warned && left <= 30 * SEC) { warned = true; r.send({ k: 'count', title: 'Fim em', n: int(left / 1000) }); }
    };
    r.slain = (p, m, hurt) => { for (const [n, dmg] of hurt) { const e = r.people.get(n); if (e) { const s = int(dmg / m.max * m.level * N); e.score += s; h.mission(e.p, EV.dsScore, s); } } board(); };
    // DevilSquare.cpp, gObjMonsterExpSingle. O zen não cai no chão.
    r.exp = (p, m, share) => { let e = int((m.level + 25) * m.level / 3); const own = levelOfChar(p.char); if (m.level + 10 < own) e = int(e * (m.level + 10) / own); if (m.level >= 65) e += (m.level - 64) * int(m.level / 4); return int((e + rand(Math.max(1, int(e / 2)))) * share); };
    r.noZen = true; r.died = p => { const e = r.people.get(p.id); if (!e) return; const s = p.char.cls === 1 ? total(e) : e.score; h.tell(p, `Você foi derrotado. Pontos: ${s.toLocaleString('pt-BR')}. Tente de novo na próxima vez.`); e.score = 0; }; return r;
  }

  // ---- Chaos Castle
  // O chão do castelo, igual no Chaos Castle e no Survival: buracos, beiradas que caem conforme restam menos de pé e a explosão dos monstros.
  function floor(r) {
    let ring = 0; const all = [CC_ALL], foes = () => r.z.mobs.list.filter(m => m.foe && !m.dead), pit = e => r.z.world.attr(e.x, e.y) & 8; r.area(CC_PITS, 8, true); r.area(all, 1, true);
    const shrink = to => { while (ring < to) { const l = CC_RINGS[ring++], [a, b, c, d] = CC_SAFE[ring], pull = e => { if (!l.some(q => inside(e.x, e.y, q))) return; let x = Math.min(c, Math.max(a, e.x)), y = Math.min(d, Math.max(b, e.y)); if (r.z.world.attr(x, y) & 8) [x, y] = r.z.mobs.free(a, b, c - a, d - b) ?? [x, y]; h.shove(e, x, y); }; for (const e of r.living()) pull(e.p); foes().forEach(pull); r.area(l, 8, true); h.sweep(r.z, o => !inside(o.x, o.y, [a, b, c, d])); r.tell('O chão do castelo está desabando!'); } };
    // Metade dos monstros explode ao morrer e lança quem está perto; quem cai em um buraco morre.
    const blast = m => { for (const { p } of r.living()) { const dx = p.x - m.x, dy = p.y - m.y, d = int(Math.hypot(dx, dy)); if (Math.abs(dx) > 3 || Math.abs(dy) > 3 || d > 3) continue; const [lo, hi] = BLOW[d]; let x = p.x, y = p.y, fell = false;
      for (let i = 0; i < 5; i++) { const sign = v => v ? Math.sign(v) : rand(2) ? 1 : -1; let far = [lo + rand(hi - lo + 1), lo + rand(hi - lo + 1)]; far[rand(2)] = Math.max(0, lo - rand(2)); const X = p.x + sign(dx) * far[0], Y = p.y + sign(dy) * far[1], a = r.z.world.attr(X, Y); if (a & 6) continue; x = X; y = Y; fell = !!(a & 8); break; }
      h.hurt(p, BLOW_DMG[d], m); if (p.dead) continue; if (x !== p.x || y !== p.y) h.shove(p, x, y); if (fell) h.later(400, () => { if (players.has(p.id) && !p.dead && p.zone === r.z) h.slay(p, 'Você foi lançado para fora do castelo.'); }); } };
    const fall = () => { for (const e of r.living()) if (pit(e.p)) h.slay(e.p, 'Você caiu do castelo.'); for (const m of foes()) if (pit(m)) h.vanish(r.z, m); };
    return { all, foes, pit, shrink, blast, fall };
  }
  function chaosCastle(lv, start) {
    const list = mobs(chaos.get(lv).body), r = room(CC, lv, one(chaos.get(lv).body, 'Monster').MapNumber, start, list.map(m => m.n)), N = lv + 1; let second = 0, warned = false; const carry = new Map();
    const { foes, shrink, blast, fall } = floor(r);
    const crowd = () => { for (const q of list.slice(0, 100 - r.people.size)) { const w = r.z.world.attr(q.x, q.y) & 8 ? r.z.mobs.free(25, 77, 17, 29) : [q.x, q.y]; if (w) r.add(q.n, ...w, q.dir === 0 ? -1 : q.dir, q.dist, { once: true }); } const l = foes().sort(() => Math.random() - .5); CC_JEWELS[lv].forEach((n, i) => { for (let k = 0; k < n; k++) carry.set(l.pop(), id(14, 13 + i)); }); };
    const goal = () => r.send({ k: 'goal', text: 'Restam no castelo', now: r.living().length + (r.phase === 'play' ? foes().length : 0), of: null }); r.goal = goal;
    const finish = win => {
      r.phase = 'end'; r.end = Date.now() + CT.TownSpawn * MIN; r.clean(); r.timer('O castelo fecha em', CT.TownSpawn * MIN); r.send({ k: 'goal' });
      for (const e of r.living()) grade(e, e === win);
    };
    const grade = (e, won) => { h.mission(e.p, EV.ccWin); /* conta também para quem perde, como em ChaosCastle.cpp:1734 */ const exp = e.kills * CC_EXP[lv][1] + e.beaten * CC_EXP[lv][0]; pay(e.p, exp, 0); h.ladder?.('cc', e.p, { pvp: e.beaten, pve: e.kills, exp, wins: +won }, lv + 1); const got = won ? prize(e.p, `Event_ChaosCastle(${N})_Reward`) : []; result(r, e.p, 'Chaos Castle ' + N, [won ? 'Vitória! Os espíritos dos guardas foram libertos.' : 'Você não completou a missão. Tente de novo.', `Monstros vencidos: ${e.kills}`, `Pessoas vencidas: ${e.beaten}`, `Experiência: ${exp.toLocaleString('pt-BR')}`, ...got.map(g => 'Prêmio: ' + g)]); };
    r.tick = now => {
      if (r.phase === 'wait') { if (now < start) return; r.phase = 'count'; r.end = start + MIN; r.tell(`Chaos Castle ${N}: a batalha começa em 60 segundos.`); return r.timer('A batalha começa em', r.end - now); }
      if (r.phase === 'count') { if (now < r.end) return; r.phase = 'play'; r.end = now + CT.Duration * MIN; r.area([CC_ALL], 1, false); for (const e of r.living()) { count(e.p, CC); pass(e.p, M.chaos); } crowd(); r.tell(`O Chaos Castle ${N} começou!`); r.timer('Tempo restante', r.end - now); return goal(); }
      if (r.phase === 'end') { if (now < r.end) return; evict(r, OUT.end[CC]); return close(r); }
      if (now >= second && now - second < SEC) return; second = now; fall();
      const l = r.living(), left = foes().length, n = l.length + left; if (!l.length) return finish(null); if (l.length === 1 && !left) return finish(l[0]); if (now >= r.end) return finish(left ? null : l.reduce((a, b) => b.beaten + b.kills * 2 > a.beaten + a.kills * 2 ? b : a));
      shrink(n > 40 ? 0 : n > 30 ? 1 : n > 20 ? 2 : 3); goal(); if (!warned && r.end - now <= 30 * SEC) { warned = true; r.send({ k: 'count', title: 'Fim em', n: int((r.end - now) / 1000) }); }
    };
    r.slain = (p, m, hurt) => { if (rand(2)) blast(m); const top = r.people.get(hurt.reduce((a, b) => b[1] > a[1] ? b : a)[0]); if (top) { top.kills++; h.mission(top.p, EV.ccMonster); } const n = carry.get(m); if (n) h.toss(r.z, m.x, m.y, { it: { id: n, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, top?.p.char); goal(); };
    r.beat = p => { const e = r.people.get(p.id); if (e && r.phase === 'play') { e.beaten++; h.mission(p, EV.ccUser); } };
    r.noDrop = true; r.died = p => { const e = r.people.get(p.id); if (e && r.phase === 'play') grade(e, false); }; return r;
  }

  // ---- Fortaleza Imperial (Imperial Guardian): uma instância por pessoa
  function imperial(day) {
    const spots = tags(days.get(day).body, 'Spawn'), map = IG_MAP[day], r = room(IG, day, map, Date.now(), spots.map(s => s.Index), 28), last = Math.max(...spots.map(s => s.Zone)); let zone = 0, able = false, warned = false;
    const box = m => ({ 1: [m.x - 2, m.y, m.x + 2, m.y + 3], 3: [m.x - 3, m.y - 2, m.x, m.y + 2], 7: [m.x, m.y - 2, m.x + 3, m.y + 2] })[m.dir];
    const setup = () => { r.clean(); able = warned = false; for (const s of spots.filter(s => s.Zone === zone && s.Index >= 524)) { const m = r.add(s.Index, s.StartX, s.StartY, s.Dir, 0, { still: true, shut: true, once: true }); m.dir = s.Dir; if (s.Index !== 526 && box(m)) r.area([box(m)], 16, true); } r.phase = 'count'; r.end = Date.now() + IT.StandBy * SEC; r.timer('Prepare-se', IT.StandBy * SEC); r.tell(`Fortaleza Imperial: ${zone + 1}ª zona de ${last + 1}.`); };
    const alive = () => r.z.mobs.list.filter(m => m.foe && !m.still && !m.dead), free = l => { for (const m of r.z.mobs.list) if (l.includes(m.type - 256)) m.shut = false; };
    const goal = () => r.send({ k: 'goal', text: able ? 'Siga para a próxima zona' : `Zona ${zone + 1}: monstros`, now: able ? null : alive().length, of: null }); r.goal = goal; r.begin = setup;
    const wave = () => { for (const s of spots.filter(s => s.Zone === zone && s.Index < 524)) { const m = r.add(s.Index, s.StartX, s.StartY, s.Dir, 15, { once: true }); if (!m.foe) continue; const a = m.attack, k = igScale; m.max = m.hp = m.max * k.HealthPoint; m.attack = { ...a, level: a.level * k.Level, min: a.min * k.DamageMin, max: a.max * k.DamageMax, defense: a.defense * k.Defense, rate: a.rate * k.AttackRate, block: a.block * k.SuccessfulBlocking }; m.level *= k.Level; } };
    r.tick = now => {
      if (!r.people.size || ![...r.people.values()].some(e => players.has(e.p.id) && e.p.zone === r.z)) return close(r);
      if (r.phase === 'count') { if (now < r.end) return; r.phase = 'play'; r.end = now + IT.RoundDuration * SEC; free([525, 528]); wave(); r.timer('Tempo restante', r.end - now); return goal(); }
      if (r.phase === 'play') {
        if (!warned && r.end - now <= 30 * SEC) { warned = true; r.send({ k: 'count', title: 'Fim em', n: int((r.end - now) / 1000) }); }
        if (!alive().length) { r.phase = 'loot'; r.end = now + conf[IG].loot * SEC; able = zone < last; free([524, 526, 527]); goal(); r.timer(able ? 'O portal fecha em' : 'Saída em', conf[IG].loot * SEC); if (able) return r.tell('O portal foi criado! Use-o para ir à próxima zona.'); r.send({ k: 'goal' }); r.tell('Fortaleza Imperial conquistada!'); for (const { p } of r.living()) pass(p, M.varca); for (const { p } of r.living()) result(r, p, 'Fortaleza Imperial', ['Missão cumprida', ...[...prize(p, 'Event_ImperialGuardian(1)_Reward'), ...prize(p, 'Event_ImperialGuardian_Level(1)_Additional_Reward')].map(g => 'Prêmio: ' + g)]); return; }
      }
      if (now >= r.end) { const won = r.phase === 'loot' && !able; if (!won) for (const e of r.people.values()) result(r, e.p, 'Fortaleza Imperial', ['Missão fracassada', 'O tempo acabou.']); evict(r, OUT.end[IG]); return close(r); }
    };
    r.slain = (p, m) => { if (m.still) { if (box(m)) r.area([box(m)], 16, false); for (const o of alive()) if (!o.prey || rand(100) < 30) { o.prey = p; o.count = 50; } } goal(); };
    // Portões pisados entre as zonas: 308, 310, 313, 315, 318, 320, 323, 325 e 327.
    r.step = (p, g) => { if (![308, 310, 313, 315, 318, 320, 323, 325, 327].includes(g.index)) return false; if (!able) { h.tell(p, 'O portal ainda não está pronto.'); return false; } zone++; setup(); h.warp(p, maps.land(maps.gates.get(IG_GATE[zone][day]))); return true; }; return r;
  }

  // ---- pontos de evento (EventMapPoint.xml): só quem está na classe mestre junta, e a vitória troca os pontos por caixas.
  const EP = fs.readFileSync(path.join(dataDir, 'EventMapPoint.xml'), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), worths = new Map(tags(part(EP, 'PointsReward'), 'Event').map(a => [a.Type === 5 ? TEMPLE : a.Type === 6 ? DG : -1, a])), boxes = tags(part(EP, 'RewardCondition'), 'Point'), counts = tags(part(EP, 'RewardItemCount'), 'Event');
  const worth = (ev, what) => worths.get(ev)?.[what] ?? 0, scorer = p => evoOf(p.char) >= 3 && levelOfChar(p.char) >= 400, gain = (p, ev, what) => { if (scorer(p)) p.points = (p.points ?? 0) + worth(ev, what); };
  const grant = (p, o) => { const it = { lv: 0, skill: 0, luck: 0, opt: 0, ...o }; if (items.put(p.char, it) < 0) h.toss(p.zone, p.x, p.y, { it }, p.char); h.purse(p); return items.defs.get(it.id).name; };
  const reward = (p, ev, lv, col) => { if (!scorer(p)) return []; gain(p, ev, 'Winning'); const n = p.points, b = boxes.find(b => n >= b.Min && (b.Max === 'MAX' || n <= b.Max)), many = b ? counts.find(c => c.Level === lv)?.[col] ?? 0 : 0; p.points = 0; return Array.from({ length: Math.max(0, many) }, () => grant(p, { id: id(b.ItemCat, b.ItemIndex), dur: 1 })); };
  const kit = { dataDir, read, tags, attrs, part, room, floor, close, put, evict, result, prize, ticket, spend, count, rooms, next, forced, levelOf, gain, reward, worth, grant, used: (p, ev) => (tally(p.char)[ev] ?? 0) >= LIMIT[ev] }, double = loadDouble(h, kit), temple = loadTemple(h, kit); conf[DG] = double.conf; conf[TEMPLE] = temple.conf; const together = loadTogether(h, kit); conf[TOGETHER] = together.conf; const tormented = loadTormented(h, kit), cups = loadCups(h, kit);

  // ---- entrada. Devolve o motivo da recusa ou ''.
  const names = ev => NAMES[ev];
  function enter(p, ev, now = Date.now()) {
    if (!conf[ev]) return 'Este evento ainda não existe na versão web.'; if (p.dead || p.travel) return 'Agora não é possível entrar.'; if (roomOf(p)) return 'Você já está em um evento.'; if (p.shop) return 'Feche a loja antes de entrar.';
    if (next(ev, now) === null && !isOpen(ev, now)) return `${names(ev)}: este evento está desligado no momento.`; const c = p.char, lv = levelOf(ev, levelOfChar(c)); if (lv < 0) return `${names(ev)}: é preciso ter nível ${conf[ev].levels[0][0]} ou mais.`; if ((tally(c)[ev] ?? 0) >= LIMIT[ev] && !(ev === TOGETHER && Object.values(c.items).some(it => it.id === EXTRA && it.dur > 0))) return `${names(ev)}: você já entrou ${LIMIT[ev]} vezes hoje.`;
    const t = ticket(c, ev); if (!t && EMPTY[ev]) return EMPTY[ev]; if (!isOpen(ev, now)) return `${names(ev)}: a entrada abre ${conf[ev].open} minuto${conf[ev].open > 1 ? 's' : ''} antes do começo, em ${wait(next(ev, now) - conf[ev].open * MIN - now)}.`;
    if (ev === DG) return double.enter(p, now); if (ev === TEMPLE) return temple.enter(p, now); if (ev === TOGETHER) return together.enter(p, now);
    if (ev === CC && !(p.zone.world.attr(p.x, p.y) & 1)) return 'Só é possível entrar no Chaos Castle a partir de uma área segura.'; if (ev === CC && c.zen < CC_COST[lv]) return `Entrar no Chaos Castle custa ${CC_COST[lv].toLocaleString('pt-BR')} de zen.`;
    if (ev === IG) { spend(p, t); h.purse(p); count(p, IG); const day = forced[IG] ?? rand(7), r = imperial(day); put(r, p); h.travel(p, IG_GATE[0][day], r.z); r.begin(); return ''; }
    const start = next(ev, now); let r = [...rooms].find(r => r.ev === ev && r.lv === lv && r.start === start); if (r && r.people.size >= conf[ev].max) return `${names(ev)}: a sala está cheia.`;
    r ??= { [BC]: bloodCastle, [DS]: devilSquare, [CC]: chaosCastle }[ev](lv, start); spend(p, t); if (ev === CC) c.zen -= CC_COST[lv]; h.purse(p); h.save(); put(r, p); h.travel(p, GATES[ev][lv], r.z); if (!r.clock) r.clock = { title: 'O evento começa em', until: start }; return '';
  }
  const wait = ms => { const m = Math.max(1, Math.ceil(ms / MIN)); return m >= 60 ? `${int(m / 60)} h ${m % 60} min` : `${m} min`; };
  // Tudo que a janela de eventos mostra.
  const face = n => items.view({ id: n, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }), BAGS = { [BC]: n => `Event_BloodCastle(${n})_Reward`, [CC]: n => `Event_ChaosCastle(${n})_Reward`, [DS]: () => 'Event_DevilSquare_Rank(1)_Reward', [IG]: () => 'Event_ImperialGuardian(1)_Reward', [DG]: () => 'Event_DoppelGanger_FinalChest_1', [TEMPLE]: n => `Event_IllusionTemple_Renewal_${n}` };
  const info = p => { const now = Date.now(), c = p.char; return Object.keys(conf).map(Number).map(ev => { const lv = levelOf(ev, levelOfChar(c)), s = next(ev, now); return { ev, name: NAMES[ev], off: s === null && !isOpen(ev, now), level: lv, levels: conf[ev].levels.map(([a, b]) => [a, b === Infinity ? 0 : b]), left: s && s - now, open: isOpen(ev, now), before: conf[ev].open, used: tally(c)[ev] ?? 0, limit: LIMIT[ev], ticket: ticket(c, ev)?.it.id ?? null, need: TICKET[ev].length ? face(ticket(c, ev)?.it.id ?? TICKET[ev][0][0]) : null, prizes: (BAGS[ev] ? drops.inside(BAGS[ev](Math.max(0, lv) + 1), c) : [id(20, 78), id(20, 110)]).slice(0, 4).map(face), times: (conf[ev].times ?? []).map(m => `${String(int(m / 60)).padStart(2, '0')}:${String(m % 60).padStart(2, '0')}`), cost: ev === CC && lv >= 0 ? CC_COST[lv] : 0 }; }); };
  // A página carregou a sala: recebe o estado do terreno, o relógio e o placar.
  function arrive(p) { const r = roomOf(p); if (!r) return; if (r.areas.size) h.send(p, { k: 'areas', l: [...r.areas.values()] }); if (r.clock?.until > Date.now()) h.send(p, { k: 'timer', title: r.clock.title, ms: r.clock.until - Date.now() }); if (r.phase === 'play' || r.phase === 'loot') r.goal?.(); }
  // Saiu, viajou, morreu ou caiu a conexão.
  function leave(p, r = roomOf(p)) { if (!r?.people.has(p.id)) return; r.lost?.(p); r.people.delete(p.id); r.left?.(p); if (p.ws.readyState === 1) h.send(p, { k: 'over' }); if (r.phase === 'wait' && !r.people.size) close(r); }

  // ---- Invasão Dourada: os monstros aparecem nos horários do InvasionManager.xml e ficam até alguém os derrotar ou a próxima invasão.
  const gold = tags(read('GoldenInvasion.xml'), 'Spawn'), goldAt = [...read('InvasionManager.xml').matchAll(/<Invasion ([^>]*)>([\s\S]*?)<\/Invasion>/g)].filter(m => attrs(m[1]).Type === 2).flatMap(m => tags(m[2], 'Start')).map(a => a.Hour * 60 + a.Minute).sort((a, b) => a - b);
  const bagFiles = fs.readdirSync(path.join(dataDir, 'ItemBags')), goldBag = n => bagFiles.find(f => f.startsWith(`Monster_(${n})_`))?.slice(0, -4); let goldNext = 0, plan = [], goldFirst = true; const FOLLOW = { 54: 53, 81: 80, 83: 82 };
  function goldTime(now) { const d = new Date(now); d.setHours(0, 0, 0, 0); for (let k = 0; k < 2; k++) { for (const m of goldAt) { const v = new Date(d); v.setMinutes(m); if (+v > now) return +v; } d.setDate(d.getDate() + 1); } }
  function invade() { for (const m of plan) if (m.body && !m.body.dead) h.vanish(m.body.zone, m.body); plan = []; for (const g of gold) { const l = [1, 2, 3, 4].map(i => g['MapNumber' + i]).filter(m => m >= 0 && maps.has(m)); if (!l.length) continue; for (let i = 0; i < g.Count; i++) plan.push({ n: g.Index, map: l[rand(l.length)], g, body: null, dead: false }); } for (const z of h.normal()) golden(z); for (const p of players.values()) if (!roomOf(p)) h.send(p, { k: 'info', text: 'A Invasão Dourada começou!' }); }
  function golden(z) { for (const q of plan) if (q.map === z.n && !q.dead && (!q.body || q.body.zone !== z)) { const lead = plan.find(o => o.n === FOLLOW[q.n] && o.map === z.n && o.body?.zone === z)?.body, s = lead ? z.mobs.free(lead.x0 - 4, lead.y0 - 4, 8, 8) : z.mobs.free(q.g.StartX, q.g.StartY, q.g.EndX - q.g.StartX, q.g.EndY - q.g.StartY); if (!s) continue; q.body = z.mobs.spawn(q.n, ...s, -1, q.g.Distance, { once: true, gold: q }); h.born(z, q.body); } }
  const goldKinds = n => plan.filter(q => q.map === n && !q.dead).map(q => q.n);

  let last = 0;
  function tick(now) { if (now >= last && now - last < 250) return; last = now; if (now >= goldNext) { goldNext = goldTime(now); if (!goldFirst && (h.live?.('ouro') ?? true)) invade(); goldFirst = false; } for (const r of [...rooms]) r.tick(now); tormented.tick(now); cups.tick(now); }
  return { conf, forced, next, gold: () => goldNext, isOpen, levelOf, enter, info, arrive, leave, tick, rooms, invade, golden, goldKinds, goldBag, roomOf, purge: c => { for (const k in c.items) if (c.items[k].id === WEAPON) delete c.items[k]; }, double, temple, together, tormented, cups, out: (r, p) => { const o = typeof r.out === 'function' ? r.out(p) : r.out ?? OUT.die[r.ev]; return typeof o === 'object' ? o : { gate: o }; }, room, close, put, evict, isRoom: n => (n >= 11 && n <= 17) || n === 9 || n === 32 || (n >= 18 && n <= 23) || n === 53 || (n >= 69 && n <= 72) || n === 121 || n === 139 || (n >= 45 && n <= 49) || (n >= 82 && n <= 88) || (n >= 102 && n <= 106) || n === 97, home: n => n >= 45 && n <= 49 || n >= 102 && n <= 106 || n === 97 ? 333 : n >= 82 && n <= 88 ? 503 : n === 121 ? 537 : n >= 69 && n <= 72 ? 680 : n === 9 || n === 32 ? 503 : 22, TICKET };
}
