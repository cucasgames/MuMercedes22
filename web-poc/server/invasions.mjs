// Invasões que andam pelos mapas comuns e os portões de Kalima.
// Horários de Events/InvasionManager.xml; o que acontece em cada uma, de DragonEvent.cpp, AttackEvent.cpp, RingAttackEvent.cpp, MonsterHerd.cpp e KalimaGate.cpp.
import fs from 'node:fs';
import path from 'node:path';
import { isBag } from '../web/rules.js';
const rand = n => Math.floor(Math.random() * n), pick = l => l[rand(l.length)], id = (g, i) => g * 512 + i, SEC = 1000, MIN = 60 * SEC;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2].trim()) ? +m[2] : m[2]]));
export const DRAGON = 0, KING = 1, WIZARD = 3; // InvasionManager.xml; 2 é a Dourada (events.mjs) e 4, a do Papai Noel, desligada em XMasAttackEvent.xml

// ---- tabelas do código do servidor
const RED = 44, RED_MAPS = [[0, [[135, 61, 146, 70], [120, 204, 126, 219], [67, 116, 77, 131]]], [2, [[155, 16, 169, 55], [193, 110, 232, 126]]], [3, [[198, 161, 223, 175], [136, 50, 164, 59]]]], RED_TIME = 300 * SEC;
const WIZ_MAPS = [[0, [66, 44, 191, 197]], [2, [111, 14, 232, 125]], [3, [136, 53, 223, 181]]], WIZ_TIME = 30 * MIN, BLESS = id(14, 13), RING = id(13, 20);
export const WHOLE = { [id(14, 29)]: id(14, 28), [id(14, 101)]: id(14, 102), [id(14, 110)]: id(14, 111), [id(13, 145)]: id(13, 146) }, LOST = id(14, 28), MARK = id(14, 29), PASS = id(13, 48);
const FLOORS = [[40, 130], [131, 180], [181, 230], [231, 280], [281, 330], [331, 349], [350]], FLOORS_B = [[20, 110], [111, 160], [161, 210], [211, 260], [261, 310], [311, 349], [350]], KALIMA = [24, 25, 26, 27, 28, 29, 36], DOORS = [88, 89, 90, 91, 92, 93, 116];
const GUARDS = new Set([161, 181, 189, 197, 267]), EARLY = new Set([3, 4, 6, 7]); // Magic Gladiator, Dark Lord, Rage Fighter e Grow Lancer entram antes
const STAY = 180 * SEC, SEATS = 5;

export function loadInvasions(dataDir, h) { // h: o mesmo que os eventos recebem, com refuse e party
  const { maps, items, players } = h, read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, '');
  const times = new Map([...read('Events/InvasionManager.xml').matchAll(/<Invasion ([^>]*)>([\s\S]*?)<\/Invasion>/g)].map(m => [attrs(m[1]).Type, [...m[2].matchAll(/<Start [^>]*>/g)].map(s => attrs(s[0])).map(a => a.Hour * 60 + a.Minute).sort((a, b) => a - b)]));
  const GATE_TIME = +/^\s*GateAppearanceTime\s*=\s*(\d+)/m.exec(read('Common.ini'))[1] * SEC;
  function next(type, now = Date.now()) { const d = new Date(now); d.setHours(0, 0, 0, 0); for (let k = 0; k < 2; k++) { for (const m of times.get(type) ?? []) { const v = new Date(d); v.setMinutes(m); if (+v > now) return +v; } d.setDate(d.getDate() + 1); } return Infinity; }
  const all = t => { for (const p of players.values()) h.send(p, { k: 'info', text: t }); }, mapName = n => maps.about(n).name;

  // ---- quem está marcado para nascer. O mapa pode nem estar aberto: o corpo aparece quando alguém entra.
  let plan = [];
  const post = q => plan.push({ dead: false, body: null, ...q }), drop = type => { for (const q of plan) if (q.type === type && q.body && !q.body.dead) h.vanish(q.body.zone, q.body); plan = plan.filter(q => q.type !== type); };
  const near = (z, x, y, r) => z.mobs.free(x - r, y - r, 2 * r + 1, 2 * r + 1);
  function fill(z) { for (const q of plan) if (q.map === z.n && !q.dead && q.body?.zone !== z) { const s = q.at(z); if (!s) continue; q.body = z.mobs.spawn(q.n, ...s, -1, q.dist, { once: true, gold: q, ...q.more }); if (q.band) { q.body.band = q.band; q.band.list.add(q.body); } h.born(z, q.body); } }
  const fillAll = () => { for (const z of h.normal()) fill(z); }, area = ([a, b, c, d]) => z => z.mobs.free(a, b, c - a + 1, d - b + 1);
  const kinds = n => plan.filter(q => q.map === n && !q.dead).map(q => q.n);

  // ---- Dragão Vermelho: dois, em um mapa sorteado, por cinco minutos
  let red = 0;
  function dragon() { drop(DRAGON); const [map, areas] = pick(RED_MAPS); all(`${mapName(map)}: invasão dos dragões!`); red = Date.now() + RED_TIME; h.later(3 * SEC, () => { for (let i = 0; i < 2; i++) post({ type: DRAGON, n: RED, map, dist: 30, at: area(pick(areas)) }); fillAll(); }); return map; }

  // ---- Rei Esqueleto: Titã Dourado e dois soldados em Devias; Rei da Morte e dois ossos em Lorencia ou Noria. Ficam até alguém os vencer.
  function king() { drop(KING); for (const [lead, foot, map] of [[53, 54, 2], [55, 56, pick([0, 3])]]) { const boss = { type: KING, n: lead, map, dist: 30, at: area([10, 10, 240, 240]) }; post(boss); const q = plan.at(-1); for (let i = 0; i < 2; i++) post({ type: KING, n: foot, map, dist: 30, at: z => q.body?.zone === z ? near(z, q.body.x0, q.body.y0, 4) : null }); } fillAll(); }

  // ---- Mago Branco: um bando em cada um dos três mapas, que anda junto por meia hora
  let wizardEnd = 0, bands = [], step = 0;
  function wizard() {
    drop(WIZARD); bands = []; wizardEnd = Date.now() + WIZ_TIME; all('O Mago Branco e seus ogros nos invadiram!');
    for (const [map, box] of WIZ_MAPS) {
      const w = maps.world(map); let x, y; do { x = box[0] + rand(box[2] - box[0]); y = box[1] + rand(box[3] - box[1]); } while (w.attr(x, y) & 13); const band = { map, x, y, r: 3 + rand(4), list: new Set() }; bands.push(band);
      const at = z => near(z, band.x, band.y, band.r), one = (n, more) => post({ type: WIZARD, n, map, dist: band.r, at, band, more, loot }); one(135); for (let i = 0; i < 15; i++) { one(136, { tame: true }); one(137); }
    }
    fillAll();
  }
  const plain = (i, more) => ({ it: { id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more } });
  function loot(p, m, top) { if (m.type - 256 !== 135) return [rand(10000) < 3000 ? plain(RING, { dur: 30 }) : { zen: 10000 }]; all(`${p.name} venceu a tropa do Mago Branco em ${mapName(m.zone.n)}!`); return [{ ...plain(BLESS), owner: top }]; }
  // O bando segue o seu centro; quem ficou longe volta para perto.
  function roam() {
    for (const b of bands) {
      if (rand(10) === 0) for (let i = 0; i < 100; i++) { const x = b.x + rand(31) - 15, y = b.y + rand(31) - 15; if (x < 0 || y < 0 || x > 255 || y > 255 || maps.world(b.map).attr(x, y) & 13) continue; b.x = x; b.y = y; break; }
      for (const m of b.list) { if (m.dead) { b.list.delete(m); continue; } [m.x0, m.y0] = [b.x, b.y]; if (!m.prey && !m.path.length && Math.hypot(m.x - b.x, m.y - b.y) > b.r) { const s = near(m.zone, b.x, b.y, b.r); if (s) m.zone.mobs.stroll(m, ...s); } }
    }
  }
  // O chefe atacado ou atacando chama 90% do bando: MonsterHerd::OrderAttack.
  function rally(m, p) { if (m.type - 256 !== 135 || !m.band || m.band.prey === p && m.band.called > Date.now() - 5 * SEC) return; Object.assign(m.band, { prey: p, called: Date.now() }); for (const o of m.band.list) if (o !== m && !o.dead && rand(100) < 90) { o.prey = p; o.count = 30; } }

  // ---- Kalima
  const gates = new Set(), floorOf = c => (EARLY.has(c.cls) ? FLOORS_B : FLOORS).findIndex(([a, b = Infinity]) => c.level >= a && c.level <= b);
  function shut(g) { if (!gates.delete(g)) return; if (g.owner.kalima === g) g.owner.kalima = null; h.vanish(g.m.zone, g.m); }
  function raise(p, z, n, x, y, floor, ms, strict) {
    if (z.world.attr(x, y)) { let s = null; for (let i = 0; i < 100 && !s; i++) { const a = x + rand(11) - 5, b = y + rand(11) - 5; if (a >= 0 && b >= 0 && a < 256 && b < 256 && !z.world.attr(a, b)) s = [a, b]; } if (!s) return false; [x, y] = s; }
    const m = z.mobs.spawn(n, x, y, 1, 0, { still: true, shut: true, once: true, foe: false, gold: { map: z.n } }), g = { m, owner: p, floor, until: Date.now() + ms, seats: SEATS, strict }; p.kalima = g; gates.add(g); h.born(z, m); return true;
  }
  // O Mapa Perdido largado no chão, ou o ingresso, abre o portão do andar. Devolve o motivo da recusa ou ''.
  function open(p, lv, x, y) {
    const floor = lv - 1, own = floorOf(p.char), z = p.zone; if (floor < 0 || own < floor) return `O seu nível não alcança o Kalima ${Math.max(1, lv)}.`; if (z.event || z.n === 10 || KALIMA.includes(z.n)) return 'O portão de Kalima não abre neste mapa.'; if (z.world.attr(p.x, p.y) & 1) return 'O portão de Kalima não abre em área segura.';
    if (p.kalima) return 'Você já tem um portão de Kalima aberto.'; return raise(p, z, 152 + floor, x, y, floor, STAY, true) ? '' : 'Não há espaço para o portão aqui.';
  }
  const lost = lv => ({ id: LOST, lv, skill: 0, luck: 0, opt: 0, dur: 1 });
  // Ingresso de Kalima (13,48): abre o andar do próprio nível.
  function pass(p) { return open(p, floorOf(p.char) + 1, p.x + rand(6) - 2, p.y + rand(6) - 2); }
  // Símbolo de Kundun do chão: soma na pilha do mesmo nível; cinco viram um Mapa Perdido, que cai aos pés. Devolve quanto sobra no chão, ou -1 se a pessoa ainda não tem pilha.
  // Pedaços que viram outro item ao completar a pilha: o símbolo de Kundun, a ordem de Gaion, o espelho das dimensões e o mapa de Acheron (ItemGetCombineStack, protocol.cpp).
  function gather(p, it) {
    const [k, o] = Object.entries(p.char.items).find(([k, o]) => isBag(+k) && o.id === it.id && o.lv === it.lv) ?? []; if (!o) return -1; const full = items.defs.get(it.id).stack; o.dur += it.dur; if (o.dur < full) return 0; const left = o.dur - full; delete p.char.items[k]; h.toss(p.zone, p.x, p.y, { it: it.id === MARK ? lost(it.lv) : { id: WHOLE[it.id], lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } }, p.char); return left;
  }
  // Quem vence o guardião de um andar abre a passagem para o seguinte.
  function slain(p, m) { const n = m.zone.n; if (GUARDS.has(m.type - 256) && n >= 24 && n <= 28) { if (p.kalima) return h.tell(p, 'Você já tem um portão de Kalima aberto.'); raise(p, m.zone, n + 129, m.x, m.y, n - 23, GATE_TIME, false); } }
  function serve(now) {
    for (const g of [...gates]) {
      if (!players.has(g.owner.id) || g.owner.dead || now > g.until) { shut(g); continue; }
      for (const p of g.m.zone.ground.players()) { if (p.dead || p.travel || Math.abs(p.x - g.m.x) > 1 || Math.abs(p.y - g.m.y) > 1 || p !== g.owner && !(p.party && p.party === g.owner.party) || g.strict && floorOf(p.char) < g.floor) continue; const why = h.refuse(p, DOORS[g.floor]); if (why) { if (p.barredBy !== g) h.tell(p, why); p.barredBy = g; continue; } h.travel(p, DOORS[g.floor]); if (--g.seats <= 0) { shut(g); break; } }
    }
  }

  const clocks = new Map([[DRAGON, dragon], [KING, king], [WIZARD, wizard]].map(([t, f]) => [t, { at: next(t), f }])); let last = 0;
  function tick(now) {
    if (now >= last && now - last < 250) return; last = now; for (const [t, c] of clocks) if (now >= c.at) { c.at = next(t, now); if (h.live?.({ [DRAGON]: 'dragao', [KING]: 'rei', [WIZARD]: 'mago' }[t]) ?? true) c.f(); }
    if (red && now >= red) { red = 0; drop(DRAGON); } if (wizardEnd && now >= wizardEnd) { wizardEnd = 0; bands = []; drop(WIZARD); all('O Mago Branco recuou!'); }
    if (now - step >= SEC) { step = now; roam(); } serve(now);
  }
  return { when: () => ({ dragao: clocks.get(DRAGON).at, rei: clocks.get(KING).at, mago: clocks.get(WIZARD).at }), tick, fill, kinds, next, dragon, king, wizard, rally, open, pass, gather, slain, lost, floorOf, gates, bands: () => bands, plan: () => plan, end: t => { if (t === DRAGON) red = 1; else wizardEnd = 1; } };
}
