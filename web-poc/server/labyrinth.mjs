// Labirinto das Dimensões: mapa 115, uma sala de cada vez, cada sala um pedaço de outro mapa.
// Regras de Labyrinth.cpp (GameServer), números de Events/LabyrinthOfDimension/*.xml; o cliente monta a sala em 0x00BB03F8.
import fs from 'node:fs'; import path from 'node:path'; import { total, evoOf, isBag } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc, rand = n => Math.floor(Math.random() * n), SEC = 1000;
export const MAP = 115, PORTAL = 758, ENTRY = id(14, 430), BOXES = [id(14, 403), id(14, 404), id(14, 405)], GATE = 533, GOBLIN = 757;
const X0 = 22, Y0 = 13, DIR0 = 3, MAX_FLOOR = 41, MAIN_COUNT = 5, TRAITS = 6, GC_LABYRINTH = 18, TIME_LIMIT = 60 * SEC; // LABYRINTH_POS_X/Y, MAX_LAB_MAIN_MISSION, MAX_LAB_MISSION_TRAIT, 77:17
const NONE = 0, ENTRANCE = 1, NORMAL = 2, TRAP = 3, MAIN = 4, CLOSED = 0, OPEN = 1, AFTER = 2; // tipos de área e de portão
const KILL = 1, TIMED = 2, DAMAGE = 3, HELPER = 4, NO_HP = 5, NO_MP = 6, EXP = 7, ING = 1, DONE = 3; // tipos e estados das missões (LAB_MISSION_SUCCESS = 3)
const HP_POTIONS = new Set([id(14, 0), id(14, 1), id(14, 2), id(14, 3), id(14, 70), id(14, 94)]), MP_POTIONS = new Set([id(14, 4), id(14, 5), id(14, 6), id(14, 71)]); // protocol.cpp, CGUseItemRecv
const MAGE = new Set([0, 5, 8, 11, 12]), ARMS = new Set([1, 2, 3, 4, 6, 7, 9, 10]), PAIR = new Set([1, 3, 4, 6, 10]); // CheckLabyrinthUserAbility: as outras classes ficam com 1
// Portões: o cliente não mostra onde ficam (o pedido 77:05 sai de código protegido). ESTIMADO: o meio de cada lado da sala andável (14..29 x 7..18 em 115_Labyrinth.att).
export const DOORS = [[20, 7, 23, 7], [20, 18, 23, 18], [14, 11, 14, 14], [29, 11, 29, 14]], DOOR_AT = [[21, 7], [21, 18], [14, 12], [29, 12]];
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?[\d.]+$/.test(m[2]) ? +m[2] : m[2]]));
const rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s[^>]*>`, 'g'))].map(m => attrs(m[0]));

export function loadLabyrinth(dataDir, file, h) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Events', 'LabyrinthOfDimension', f), 'utf8').replace(/<!--[\s\S]*?-->/g, '');
  const X = read('LabyrinthOfDimension.xml'), L = read('LabyrinthOfDimension_League.xml'), P = read('LabyrinthOfDimension_Path.xml');
  const rooms = new Map(rows(/<EventMaps>([\s\S]*?)<\/EventMaps>/.exec(X)[1], 'Map').map(a => [a.ID, { map: a.Index, sx: a.StartX, sy: a.StartY, ex: a.EndX, ey: a.EndY, name: a.Name }]));
  const goblin = rows(X, 'GoblinMonster')[0], floors = new Map(rows(X, 'Event').map(a => [a.Floor, a]));
  const traits = new Map(rows(X, 'Mission').map(a => [`${a.AreaType}:${a.AreaIndex}`, { type: a.AreaType, l: Array.from({ length: TRAITS }, (_, i) => ({ type: a[`Type${i + 1}`], value: a[`Value${i + 1}`] })), gen: [1, 2, 3].map(i => [a[`MonsterIndex${i}`], a[`MonsterCount${i}`]]).filter(([n, k]) => n > 0 && k > 0) }]));
  const paths = [...P.matchAll(/<Path ([^>]*)>([\s\S]*?)<\/Path>/g)].map(m => { const a = attrs(m[1]), z = []; for (const r of rows(m[2], 'Move')) z[r.Column + r.Row * a.Columns] = { row: r.Row, col: r.Column, room: r.MapID, type: r.AreaType, index: r.AreaIndex, gates: [r.Top, r.Bottom, r.Left, r.Right] }; return { rows: a.Rows, cols: a.Columns, z }; });
  const days = []; for (const w of L.matchAll(/<Week Number="(\d+)">([\s\S]*?)<\/Week>/g)) for (const d of rows(w[2], 'Day')) days[d.Number] = { week: +w[1], type: d.Type };
  const win = rows(L, 'WinningPoint')[0], points = new Map(rows(/<WinningPoint[\s\S]*?<\/WinningPoint>/.exec(L)[0], 'Event').map(a => [a.Floor, a]));
  const rates = new Map(rows(/<FloorClear>([\s\S]*?)<\/FloorClear>/.exec(L)[1], 'Event').map(a => [a.Floor, [a.ProbabilityRate1, a.ProbabilityRate2, a.ProbabilityRate3]]));
  const saved = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file)) : {}, save = () => fs.writeFileSync(file, JSON.stringify(saved));
  const runs = new Map(); let serial = 0;

  // Calendário da liga pelo dia do mês (IsPlayLimitTime): o dia 0 de cada semana abre a liga e o dia 2 dá os prêmios; nesses não se joga.
  const dayOf = (now = Date.now()) => days[new Date(now).getDate()] ?? { week: 0, type: 1 }, closed = now => { const d = dayOf(now); return d.week !== 0 && (d.type === 0 || d.type === 2); };
  const leagueKey = (now = Date.now()) => { const d = new Date(now); return `${d.getFullYear()}-${d.getMonth() + 1}`; }, today = (now = Date.now()) => new Date(now).toDateString();
  function left(now = Date.now()) { const n = new Date(now); for (let d = n.getDate() + 1; d < days.length; d++) { const s = days[d]; if (s && s.week && (s.type === 0 || s.type === 2)) return new Date(n.getFullYear(), n.getMonth(), d) - now; } return 0; } // GetLeftLeagueSeconds
  const book = c => { const k = leagueKey(), b = c.lab ??= {}; if (b.league !== k) Object.assign(b, { league: k, flags: [], points: 0 }); if (b.day !== today()) Object.assign(b, { day: today(), clears: 0 }); return b; };
  const board = () => Object.entries(saved[leagueKey()] ?? {}).sort((a, b) => b[1].points - a[1].points);

  // Força do jogador para equilibrar os monstros (CheckLabyrinthUserAbility): dano mágico dos magos, das armas para os outros, defesa vezes dois.
  function ability(p) {
    const s = h.able(p), cls = p.char.cls, hands = s.hands ?? [], spell = s.spell ?? [0, 0]; let min = 0, max = 0;
    if (MAGE.has(cls)) [min, max] = spell;
    else if (ARMS.has(cls)) { const top = hands.reduce((a, b) => b[1] > a[1] ? b : a, [0, 0]); if (cls === 3 && hands.every(x => x[1] <= spell[1])) [min, max] = spell; else if (PAIR.has(cls) && hands.length === 2) [min, max] = [hands[0][0] + hands[1][0], hands[0][1] + hands[1][1]]; else [min, max] = top; }
    return { min: Math.max(1, int(min)), max: Math.max(1, int(max)), def: Math.max(1, 2 * int(s.defense ?? 0)) };
  }
  // ReBalanceMonster: vida, dano e defesa pelo nível e pela força de quem entrou, vezes os números do andar.
  function rebalance(R, m) {
    const k = floors.get(R.floor) ?? { HP: 1, DamageMin: 1, DamageMax: 1, Defense: 1 }, A = R.power, lv = R.level, half = int(lv / 2), d20 = int(A.def / 20), a = m.attack, life = m.base || m.max;
    m.max = m.hp = Math.max(1, int((int(A.min / 2) * life + lv * life) * k.HP)); m.base = 0;
    m.attack = { ...a, min: int((d20 * a.min + half) * k.DamageMin), max: int((d20 * a.max + half) * k.DamageMax), defense: int(((a.defense > 0 ? int(A.max / a.defense) : 0) + half) * k.Defense) };
  }

  // ---- percurso e missões (AddLabyrinthMissionDataSet)
  const traitOf = (type, index) => traits.get(`${type}:${index}`);
  function missions(R) {
    const P = paths[R.cfg], max = total(R.p.char) >= R.top; R.subs = new Map(); R.main = [];
    const swap = (zone, m) => { if (!max || m.type !== EXP) return m; if (zone.type === TRAP) { for (;;) { const t = [...traits.values()][rand(traits.size)]; if (t.type === TRAP && t.l[0].type !== 4) return { ...t.l[0] }; } } const t = traitOf(MAIN, zone.index); for (;;) { const o = t.l[rand(TRAITS)]; if (o.type !== EXP && o.type > 0) return { ...o }; } }; // ChangeExpMission
    P.z.forEach((zone, n) => {
      if (!zone) return; const t = traitOf(zone.type, zone.index);
      if (zone.type === TRAP && t) R.subs.set(n, { ...swap(zone, { ...t.l[0] }), zone: n, state: 0, score: 0 });
      if (zone.type === MAIN && t) { let prev = -1; for (let o = 0; o < MAIN_COUNT; o++) { let r = rand(TRAITS); while (r === prev || t.l[r].type <= 0) r = rand(TRAITS); prev = r; R.main.push({ ...swap(zone, { ...t.l[r] }), zone: n, order: o, state: 0, score: 0 }); } } // sem repetir a anterior; vazias são sorteadas de novo (correção das fontes)
    });
  }
  const zoneAt = (R, n) => paths[R.cfg].z[n], find = (R, type) => paths[R.cfg].z.findIndex(z => z?.type === type);
  const mainDone = R => R.main.every(m => m.state === DONE), current = R => { const z = zoneAt(R, R.zone); return z.type === MAIN ? R.main.find(m => m.state === ING) : z.type === TRAP ? (R.subs.get(R.zone)?.state === ING ? R.subs.get(R.zone) : null) : null; };
  const gateOf = (R, n, g) => { const z = zoneAt(R, n), s = z.gates[g]; return s === OPEN || (s === AFTER && (z.type === MAIN ? mainDone(R) : z.type === TRAP && R.subs.get(n)?.state === DONE)); }, gateOpen = (R, g) => gateOf(R, R.zone, g);
  const middle = R => R.path.filter(n => [NORMAL, TRAP].includes(zoneAt(R, n)?.type)).length;

  // ---- salas: cada uma é uma zona nova do mapa 115; a anterior some com os monstros e os itens (MoveLabyrinthZone)
  function room(R, n) {
    const zone = zoneAt(R, n), r = rooms.get(zone.room), z = h.open(MAP, `lab:${R.p.id}:${++serial}`); z.room = { map: r.map, sx: r.sx, sy: r.sy, ex: r.ex, ey: r.ey }; z.event = R; R.zones.add(z);
    if (!R.path.includes(n)) R.path.push(n); R.zone = n; R.moving = false;
    const t = (zone.type === TRAP || zone.type === MAIN) && traitOf(zone.type, zone.index), add = k => { const at = z.mobs.free(14, 7, 16, 12) ?? [X0, Y0], m = z.mobs.spawn(k, at[0], at[1], -1, 0, { range: 15 }); rebalance(R, m); m.felt = (p, took, dmg) => dmg && tick(R, DAMAGE, dmg); h.born(z, m); return m; };
    if (t) for (const [k, c] of t.gen) for (let i = 0; i < c; i++) add(k);
    if (zone.type === MAIN && middle(R) <= goblin.MaxZoneOpen && rand(10000) + 1 <= goblin.AppearanceRate) add(goblin.Type);
    return { map: MAP, x: X0, y: Y0, dir: DIR0, zone: z };
  }
  function drop(R, z) { R.zones.delete(z); for (const m of z.mobs.wipe()) h.gone(z, m); h.sweep(z); h.shut(z); }
  function go(R, n) { R.moving = true; h.set(R.p, room(R, n)); } // a sala anterior some quando o jogador chega à nova

  // O que a página precisa: o mapa pequeno (77:01, SendZonePath), as missões (77:03, 77:06) e os portões abertos.
  function show(R) {
    const p = R.p, P = paths[R.cfg], z = zoneAt(R, R.zone), main = z.type === MAIN, sub = R.subs.get(R.zone);
    if (main) { if (R.main.every(m => !m.state)) R.main[0].state = ING; else if (!mainDone(R)) { const m = R.main.find(m => m.state !== DONE); m.state = ING; } } // SendMainMissionInfo
    if (z.type === TRAP && sub && !sub.state) sub.state = ING;
    const gates = z.gates.map((s, g) => s === CLOSED ? 0 : gateOpen(R, g) ? 1 : 2);
    // Mapa pequeno: os campos que LabyrinthMinimap.SetVisitedZone lê.
    const zones = R.path.map(n => { const [N, S, W, E] = [0, 1, 2, 3].map(g => +gateOf(R, n, g)); return { Index: n, Type: zoneAt(R, n).type, NorthGate: N, SouthGate: S, WestGate: W, EastGate: E, Current: n === R.zone }; });
    h.send(p, { k: 'lab', floor: R.floor, rows: P.rows, cols: P.cols, zone: R.zone, type: z.type, name: h.maps.about(rooms.get(z.room).map).name, visited: R.path, gates, zones, sub: z.type === TRAP && sub ? pack(sub) : null, main: main || R.main.some(m => m.state) ? R.main.map(pack) : null });
    marks(R);
    if (z.type === TRAP && sub?.type === TIMED && sub.state !== DONE) { sub.start = Date.now(); h.send(p, { k: 'timer', title: 'Tempo da missão', ms: TIME_LIMIT }); } else h.send(p, { k: 'over' }); // 77:17: 60 segundos
  }
  const pack = m => ({ order: m.order ?? 0, state: m.state, type: m.type, score: m.score, value: m.value });
  const marks = R => { const z = zoneAt(R, R.zone), l = z.gates.flatMap((s, g) => s !== CLOSED && gateOpen(R, g) ? [[...DOOR_AT[g], .5, 600000, 1]] : []); if (l.length) h.send(R.p, { k: 'marks', l }); };

  // CheckPlayMission: a missão em curso da sala recebe o que aconteceu; falhar leva de volta à entrada (77:16).
  function tick(R, type, n = 1) {
    const m = R.playing && current(R); if (!m) return; let changed = false, fail = false;
    if (m.type === type) { if ([KILL, DAMAGE, HELPER, EXP].includes(type)) { m.score += n; changed = true; } else if (type === TIMED) { if (m.state !== DONE && m.start && Date.now() - m.start >= TIME_LIMIT) { m.score = 0; fail = true; } } else if (type === NO_HP || type === NO_MP) { if (m.state !== DONE) { m.score = 0; fail = true; } } }
    else if ([TIMED, NO_HP, NO_MP].includes(m.type) && type === KILL) { m.score += n; changed = true; }
    if (changed && m.score >= m.value) { m.score = m.value; m.state = DONE; }
    if (!changed && !fail) return; const z = zoneAt(R, R.zone);
    if (z.type === TRAP) h.send(R.p, { k: 'labsub', sub: pack(m) });
    else if (z.type === MAIN) { if (m.state === DONE && m.order === 0) R.box = draw(R.floor); h.send(R.p, { k: 'labmain', m: pack(m) }); if (m.state === DONE && !mainDone(R)) { R.main.find(o => o.state !== DONE).state = ING; h.send(R.p, { k: 'labmain', m: pack(current(R)) }); } if (mainDone(R)) clear(R); }
    if (m.state === DONE) { marks(R); if (m.type === TIMED) h.send(R.p, { k: 'over' }); if (z.type === TRAP) show(R); }
    if (fail) { const e = find(R, ENTRANCE); if (e >= 0) { go(R, e); h.send(R.p, { k: 'labfail' }); } }
  }
  // DrawRewardBox: caixa menor, média ou maior pelas chances do andar. Só a da primeira missão principal vai ao baú (GiveRewardItem).
  function draw(floor) { const r = rates.get(floor) ?? [10000, 0, 0], sum = r.reduce((a, b) => a + b, 0); let x = rand(sum); for (let i = 0; i < 3; i++) { if (x < r[i]) return BOXES[i]; x -= r[i]; } return BOXES[0]; }

  // ClearLabyrinth: pontos do andar (primeira vez ou repetido), rapidez, primeira do dia e duende.
  function clear(R) {
    if (R.cleared) return; R.cleared = true; const p = R.p, b = book(p.char), f = R.floor, w = points.get(f) ?? { First: 0, Repeat: 0 }, secs = int((Date.now() - R.enter) / SEC), o = { floor: f, exp: R.gained, kills: R.kills, box: R.box ?? 0, floorPoint: 0, fast: 0, secs: 0, first: 0, goblin: 0 };
    if (b.flags.includes(f)) o.floorPoint = w.Repeat; else { b.flags.push(f); o.floorPoint = w.First; }
    if (win.FastFinishMaxTime > 0 && secs < win.FastFinishMaxTime) { o.secs = secs; o.fast = win.FastFinish - int(win.FastFinish * int(100 * secs / win.FastFinishMaxTime) / 100); }
    if (!b.clears) { o.first = win.FirstPlay; o.fast = 0; o.secs = 0; }
    if (R.goblin) { o.goblin = win.KillGoblin; o.first = 0; o.fast = 0; o.secs = 0; }
    b.clears = (b.clears ?? 0) + 1; const sum = o.floorPoint + o.fast + o.first + o.goblin; b.points += sum; b.best = Math.max(b.best ?? 0, f);
    const L = saved[leagueKey()] ??= {}; L[p.name] = { points: b.points, cls: p.char.cls }; save();
    if (o.box) h.gremory(p, GC_LABYRINTH, [{ id: o.box, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }]);
    h.save(); h.send(p, { k: 'labclear', ...o, name: o.box ? h.items.defs.get(o.box)?.name ?? '' : '', total: sum, all: b.points });
  }

  // ---- entrada: o Portal das Dimensões (NPC 758) em Labyrinth Entrance (mapa 114)
  function refuse(p) { if (h.live?.('labirinto') === false) return 'O Labirinto das Dimensões está desligado no momento.'; const c = p.char; if (total(c) < 400 || evoOf(c) < 3) return 'Só quem chegou ao nível mestre pode entrar.'; if (closed()) return 'A liga do Labirinto das Dimensões não está acontecendo hoje.'; return ''; } // CGReqGetLabyrinthLeagueInfo, textos 5056 e 5357
  function talk(p, n) {
    if (n.type - 256 !== PORTAL) return false; const why = refuse(p); if (why) { h.tell(p, why); return true; }
    const b = book(p.char), top = board().slice(0, 10).map(([name, v], i) => ({ name, points: v.points, cls: v.cls, rank: i + 1 }));
    h.send(p, { k: 'labwin', floor: Math.min(MAX_FLOOR, (b.best ?? 0) + 1), max: MAX_FLOOR, cleared: b.flags, week: dayOf().week, top, points: b.points, left: left(), letter: !!letter(p.char), need: h.items.view({ id: ENTRY, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }), gift: h.items.view({ id: BOXES[0], lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }) }); return true;
  }
  const letter = c => Object.entries(c.items ?? {}).find(([k, it]) => isBag(+k) && it.id === ENTRY && it.dur >= 1);
  // CGReqEnterLabyrinth: gasta um uso da Carta de Elena, sorteia um dos 30 percursos e começa na entrada.
  function enter(p, floor) {
    floor = int(floor); if (p.zone.n !== 114 || p.dead || p.travel) return; const why = refuse(p); if (why) return h.tell(p, why); if (p.stall) return h.tell(p, 'Feche a loja antes de entrar.');
    if (!(floor >= 1 && floor <= MAX_FLOOR)) return; const l = letter(p.char); if (!l) return h.tell(p, 'É preciso ter a Carta de Elena para entrar.');
    if (--l[1].dur < 1) delete p.char.items[l[0]]; h.purse(p);
    const R = { p, floor, cfg: rand(paths.length), path: [], zones: new Set(), level: total(p.char), top: h.top ?? Infinity, power: ability(p), enter: Date.now(), gained: 0, kills: 0, playing: true, kinds: [754, 755, 756, GOBLIN], people: new Map(), areas: new Map(), phase: 'play' };
    Object.assign(R, { slain: (q, m) => { tick(R, KILL); R.kills++; if (m.type - 256 === goblin.Type) { R.goblin = true; h.send(q, { k: 'info', text: 'Você ganhou pontos do Labirinto por derrotar o Duende do Labirinto.' }); } }, earned: (q, n) => n > 0 && (R.gained += n, tick(R, EXP, n)), drank: (q, it) => HP_POTIONS.has(it) ? tick(R, NO_HP) : MP_POTIONS.has(it) && tick(R, NO_MP), walk: q => door(R, q), away: (q, goal) => goal?.event === R || end(R), goal: () => { for (const z of [...R.zones]) if (z !== p.zone) drop(R, z); show(R); }, out: () => ({ spot: room(R, find(R, ENTRANCE)) }) });
    missions(R); runs.set(p.id, R); h.save(); R.beat = setInterval(() => { if (!h.players.has(p.id)) return end(R); if (p.zone.event !== R || p.travel) return; tick(R, TIMED); if (p.bot) tick(R, HELPER); }, SEC); R.beat.unref?.();
    const main = find(R, MAIN); if (main >= 0 && !R.path.includes(main)) R.path.push(main); // o mapa pequeno já mostra a sala principal
    R.moving = true; h.set(p, room(R, find(R, ENTRANCE)));
  }
  // Andou até um portão aberto: vai à sala vizinha (CGReqMoveLabyrinthZone).
  function door(R, p) {
    if (!R.playing || p.dead) return false; const g = DOORS.findIndex(([a, b, c, d]) => p.x >= a && p.x <= c && p.y >= b && p.y <= d); if (g < 0) return false;
    const z = zoneAt(R, R.zone); if (z.gates[g] === CLOSED) return false; if (!gateOpen(R, g)) { h.tell(p, 'Termine a missão desta sala para abrir o portão.'); return false; }
    const P = paths[R.cfg]; let row = int(R.zone / P.cols), col = R.zone % P.cols; [() => row--, () => row++, () => col--, () => col++][g](); if (row < 0 || row >= P.rows || col < 0 || col >= P.cols) return false;
    const n = col + row * P.cols; if (!zoneAt(R, n) || zoneAt(R, n).type === NONE) return false; go(R, n); return true;
  }
  function end(R) { if (!R.playing && !R.zones.size) return; R.playing = false; clearInterval(R.beat); runs.delete(R.p.id); for (const z of [...R.zones]) drop(R, z); if (h.players.has(R.p.id)) h.send(R.p, { k: 'labend' }); }
  // Saída depois de cumprir as missões principais: volta ao portão 533 (CGReqLeaveLabyrinth).
  function exit(p) { const R = runs.get(p.id); if (R && mainDone(R)) h.travel(p, GATE); }
  // GM: cumpre a missão da sala (/labtestclear), sem pontos de andar.
  function cheat(p) { const R = runs.get(p.id), m = R && current(R); if (!m) return 'Não há missão em curso nesta sala.'; tick(R, m.type === TIMED || m.type === NO_HP || m.type === NO_MP ? KILL : m.type, m.value - m.score); return ''; }
  function message(p, d) { if (d.k === 'labenter') enter(p, d.floor); else if (d.k === 'labexit') exit(p); else return false; return true; }
  // Quem saiu pelo jogo ou caiu volta ao portão 533.
  const home = n => n === MAP ? GATE : 0;
  return { talk, message, home, enter, exit, cheat, runs, rooms, paths, traits, floors, points, rates, closed, dayOf, book, ability, rebalance, draw, kinds: n => n === 114 ? [PORTAL] : [] };
}
