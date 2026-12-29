// Minigames de cartas: Mu Rummy, Jewel Bingo, bombas e bolas (NumericBaseBall), e o inventário de evento de 8 x 4 casas.
// Fontes: MuRummyMng.cpp, JewelBingoMng.cpp, BombGameMng.cpp, BaseBallMng.cpp e CGEventItemGetRequest (protocol.cpp). Números: Events/MiniGames.
import fs from 'node:fs'; import path from 'node:path';
const id = (g, i) => g * 512 + i, attrs = s => Object.fromEntries([...s.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
// NOSSO: diz onde achar o que não vai para a mochila comum.
export const POCKET = 'Está no Inventário de evento: clique em Event, no alto à esquerda.';
export const PIECE = id(14, 215), DECK = id(14, 216), SPECIAL = id(14, 277), HAND = 250; // HAND: casa de passagem de quem usa um item de evento
export const RUMMY = 7, BOMB = 8, BINGO = 9, BALL = 11; // tipos do aviso (AlarmFrame)
const EVENT = 11, WIDE = 8, TALL = 4, SLOTS = WIDE * TALL, NONE = 255, GC = 17;
// Pilha cheia destes vira outro item; os demais só se juntam.
const MADE = new Map([[PIECE, DECK], [id(14, 278), id(14, 244)], [id(14, 444), id(14, 445)]]), HEAP = new Set([SPECIAL, id(14, 504), id(14, 100), id(14, 365), ...[88, 89, 90, 346, 347, 348, 349, 350].map(i => id(14, i))]);

// ---- inventário de evento: é para lá que vão todos os itens de ItemKindA 11
export function loadPocket(items) {
  const def = i => items.defs.get(i), is = i => def(i)?.ka === EVENT, of = c => c.pocket ??= {};
  function room(c, it) {
    const l = of(c), used = new Set(), d = def(it.id); for (const [k, o] of Object.entries(l)) { const q = def(o.id); for (let y = 0; y < q.h; y++) for (let x = 0; x < q.w; x++) used.add(+k + y * WIDE + x); }
    for (let k = 0; k < SLOTS; k++) { let ok = k % WIDE + d.w <= WIDE && (k / WIDE | 0) + d.h <= TALL; for (let y = 0; ok && y < d.h; y++) for (let x = 0; x < d.w; x++) if (used.has(k + y * WIDE + x)) ok = false; if (ok) return k; } return -1;
  }
  function put(c, it) {
    const l = of(c), max = def(it.id).stack, plain = !it.lv && it.until === undefined; let left = it.dur;
    if (max > 1 && plain && MADE.has(it.id)) for (let n = 0; n < SLOTS; n++) {
      const k = Object.keys(l).find(k => l[k].id === it.id && !l[k].lv && l[k].dur < max); if (k === undefined) break; l[k].dur += left; if (l[k].dur < max) return +k;
      left = l[k].dur - max; const made = { id: MADE.get(it.id), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; delete l[k]; const at = room(c, made); l[at] = made; if (left <= 0) return at;
    } else if (max > 1 && plain && HEAP.has(it.id)) { const k = Object.keys(l).find(k => l[k].id === it.id && !l[k].lv && l[k].dur + left <= max); if (k !== undefined) { l[k].dur += left; return +k; } }
    const at = room(c, it); if (at >= 0) l[at] = { ...it, dur: left }; return at;
  }
  const find = (c, i) => Object.keys(of(c)).map(Number).sort((a, b) => a - b).find(k => of(c)[k].id === i) ?? -1, view = c => Object.fromEntries(Object.entries(of(c)).map(([k, it]) => [k, items.view(it)]));
  function move(c, a, b) { const l = of(c), it = l[a]; if (!it || !(b >= 0 && b < SLOTS) || a === b) return false; delete l[a]; const d = def(it.id), probe = { ...l }; let ok = b % WIDE + d.w <= WIDE && (b / WIDE | 0) + d.h <= TALL; for (const [k, o] of Object.entries(probe)) { const q = def(o.id), x = k % WIDE, y = k / WIDE | 0, u = b % WIDE, v = b / WIDE | 0; if (u < x + q.w && x < u + d.w && v < y + q.h && y < v + d.h) ok = false; } l[ok ? b : a] = it; return ok; }
  return { is, of, put, room, find, view, move };
}

export function loadMinigames(dataDir, h) {
  const { items, pocket } = h, roll = h.roll ?? (n => Math.floor(Math.random() * n)), dir = path.join(dataDir, 'Events/MiniGames'), read = f => fs.readFileSync(path.join(dir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, '');
  const ini = f => { const t = read(f); return k => { const m = new RegExp(`^\\s*${k}\\s*=\\s*(-?\\d+)`, 'm').exec(t); if (!m) throw new Error(`Falta em ${f}: ${k}`); return +m[1]; }; };
  const shuffle = l => { for (let i = l.length - 1; i > 0; i--) { const j = roll(i + 1); [l[i], l[j]] = [l[j], l[i]]; } return l; }, plain = i => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 });
  const send = (p, d) => h.send(p, { k: 'mini', ...d }), pack = p => send(p, { g: 'pocket', l: pocket.view(p.char) }), game = p => p.mini ??= {}, prize = (p, i) => { h.gremory(p, GC, [plain(i)]); h.tell(p, `${items.defs.get(i).name} foi para a caixa da Gremory.`); };
  // Paga com um baralho. Falso sem ele.
  function pay(p, n = 1) { const l = pocket.of(p.char), at = Object.keys(l).filter(k => l[k].id === DECK); if (at.length < n) return false; for (const k of at.slice(0, n)) delete l[k]; pack(p); return true; }

  // ---- Mu Rummy. Carta: [cor, número, estado, casa]; estados 0 no monte, 1 à mostra, 2 descartada, 3 combinada.
  const ru = ini('MuRummy.ini'), SECOND = ru('RewardScore_Second'), THIRD = ru('RewardScore_Third'), SHOW = 5, FULL = 8, NUMBER = 4, FUNCTION = 5, BOXES = [id(14, 367), id(14, 368), id(14, 369)];
  const isX3 = r => r.type >= 2, isSpecial = r => r.type % 2 === 1, specials = c => Object.values(pocket.of(c)).filter(it => it.id === SPECIAL).reduce((n, it) => n + it.dur, 0);
  const face = (r, s) => { const k = s < FULL ? r.at[s] : r.sat[s - FULL], c = k === NONE ? null : (s < FULL ? r.deck : r.spec)[k]; return c ? (c[0] - 1) * 9 + c[1] : 0; }, left = r => [r.deck.filter(c => !c[2]).length, r.spec.filter(c => !c[2]).length];
  const table = p => { const r = p.char.rummy; return r ? { on: true, type: r.type, x3: isX3(r), special: isSpecial(r), score: r.score, left: left(r), l: Array.from({ length: 10 }, (_, s) => face(r, s)) } : { on: false, specials: specials(p.char) > 0 }; };
  const deal = (p, more = {}) => send(p, { g: 'rummy', ...table(p), ...more }), done = p => { h.save(); deal(p); };
  function rummyStart(p, type) {
    const c = p.char; if (c.rummy) return deal(p); if (!(type >= 0 && type <= 3)) return; const n = type >= 2 ? 3 : 1, special = type % 2 === 1; if (special && !specials(c)) return deal(p, { m: 12 }); if (Object.values(pocket.of(c)).filter(it => it.id === DECK).length < n) return deal(p, { m: 0 });
    let spec = []; if (special) { let q = Math.min(3, specials(c)); const l = pocket.of(c); spec = shuffle([0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10]).slice(0, q).map(i => i < 9 ? [NUMBER, i + 1, 0, -1] : [FUNCTION, i - 8, 0, -1]); for (const k of Object.keys(l)) if (l[k].id === SPECIAL && q > 0) { const took = Math.min(q, l[k].dur); q -= took; if ((l[k].dur -= took) <= 0) delete l[k]; } }
    pay(p, n); c.rummy = { type, score: 0, deck: shuffle(Array.from({ length: 24 }, (_, i) => [1 + (i / 8 | 0), 1 + i % 8, 0, -1])), spec, at: Array(FULL).fill(NONE), sat: [NONE, NONE] }; h.save(); deal(p, { m: 1, begin: true });
  }
  // Vira cartas até encher as cinco casas (e a da especial).
  function reveal(p, r) {
    const [a, b] = left(r), open = r.at.slice(0, SHOW).some(k => k === NONE), sopen = r.sat[0] === NONE; if (r.at.slice(SHOW).some(k => k !== NONE) || r.sat[1] !== NONE) return deal(p, { m: 3 }); if (!(a && open) && !(b && sopen)) return deal(p, { m: 2 });
    for (let s = 0; s < SHOW; s++) if (r.at[s] === NONE) { const k = r.deck.findIndex(c => !c[2]); if (k < 0) break; r.at[s] = k; r.deck[k][2] = 1; r.deck[k][3] = s; } if (sopen) { const k = r.spec.findIndex(c => !c[2]); if (k >= 0) { r.sat[0] = k; r.spec[k][2] = 1; r.spec[k][3] = FULL; } } done(p);
  }
  function shift(p, r, a, b) { const card = a < FULL, l = card ? r.at : r.sat, o = card ? 0 : FULL; if (!(a >= 0 && a < 10 && b >= 0 && b < 10) || (b < FULL) !== card || l[a - o] === NONE || l[b - o] !== NONE) return deal(p); const k = l[a - o]; l[b - o] = k; l[a - o] = NONE; (card ? r.deck : r.spec)[k][3] = b; h.save(); deal(p, { move: [a, b] }); }
  function away(p, r, s) { const card = s < FULL, l = card ? r.at : r.sat, o = card ? 0 : FULL; if (!(s >= 0 && s < 10) || l[s - o] === NONE) return; const c = (card ? r.deck : r.spec)[l[s - o]]; c[2] = 2; c[3] = -1; l[s - o] = NONE; h.save(); deal(p, { m: 4 }); }
  // 4: todos iguais; 3: em sequência (e ordena); 0: nada.
  const order = l => { if (l.every(c => c[1] === l[0][1])) return 4; l.sort((a, b) => a[1] - b[1]); return l.every((c, i) => !i || c[1] - l[i - 1][1] === 1) ? 3 : 0; }, same = l => l.every(c => c[0] === l[0][0]);
  const worth = (l, hue, a, b, c) => { const n = order(l); return n === 3 ? 10 * (l[0][1] + (hue ? c : a)) : n === 4 && !hue ? 10 * (l[0][1] + b) : 0; };
  function points(l, s) {
    if (!s) return worth([...l], same(l), 0, 1, 4);
    if (s[0] === FUNCTION) { const n = worth([...l], s[1] === 2 && order([...l]) === 3 || same(l), 0, 1, 4); return s[1] === 1 ? 2 * n : n; }
    let best = 0; for (let i = 0; i < 3; i++) { const t = [...l], two = l.filter((_, k) => k !== i); t[i] = s; const n = worth(t, same(two), 0, 1, 4); if (n) best = Math.max(best, n + 10); } best = Math.max(best, worth([...l], same(l), 0, 1, 4));
    const n = order([...l, s]), low = Math.min(...l.map(c => c[1])), hue = same(l); return Math.max(best, n === 3 ? 10 * (low + (hue ? 6 : 2)) : n === 4 && !hue ? 10 * (low + 3) : 0);
  }
  function match(p, r, four) {
    const l = r.at.slice(SHOW), s = r.sat[1]; if (l.some(k => k === NONE) || four && s === NONE) return; const n = points(l.map(k => r.deck[k]), four ? r.spec[s] : null);
    if (n) { for (const k of l) { r.deck[k][2] = 3; r.deck[k][3] = -1; } r.at.fill(NONE, SHOW); if (four) { r.spec[s][2] = 3; r.spec[s][3] = -1; r.sat[1] = NONE; } r.score += n; h.save(); return deal(p, { m: 5, won: n }); }
    for (const k of l) { const free = r.at.indexOf(NONE); if (free < 0 || free >= SHOW) break; r.at[free] = k; r.deck[k][3] = free; r.at[r.at.lastIndexOf(k)] = NONE; } if (four && r.sat[0] === NONE) { r.sat[0] = s; r.spec[s][3] = FULL; r.sat[1] = NONE; } h.save(); deal(p, { m: 6 });
  }
  function rummyEnd(p, r) {
    const c = p.char, box = BOXES[r.score < SECOND ? 0 : r.score < THIRD ? 1 : 2], n = isX3(r) ? 3 : 1, put = []; for (let i = 0; i < n; i++) { const at = items.put(c, plain(box)); if (at < 0) { for (const k of put) delete c.items[k]; return deal(p, { m: 7 }); } put.push(at); }
    const score = r.score; delete c.rummy; h.save(); h.purse(p); deal(p, { m: 9, item: items.defs.get(box).name, total: score });
  }
  function rummy(p, d) { const r = p.char.rummy, n = k => Number.isInteger(d[k]) ? d[k] : -1; if (d.op === 'start') return rummyStart(p, n('t')); if (!r) return deal(p); if (d.op === 'reveal') return reveal(p, r); if (d.op === 'move') return shift(p, r, n('a'), n('b')); if (d.op === 'drop') return away(p, r, n('a')); if (d.op === 'match') return match(p, r, d.t === 1); if (d.op === 'end') return rummyEnd(p, r); }

  // ---- Bombas. Casa: { v: vizinhas (9 = bomba), open, mark }.
  const bx = read('BombGame.xml'), bs = attrs(/<GameBoard [^>]*>/.exec(bx)[0]), bp = attrs(/<PointPer [^>]*>/.exec(bx)[0]), COLS = +bs.SizeX, ROWS = +bs.SizeY, BOMBS = +bs.BombsCount, IS = 9, scale = [...bx.matchAll(/<Score ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return { lo: +a.MinPoint, hi: a.MaxPoint === 'MAX' ? Infinity : +a.MaxPoint, id: id(+a.ItemCat, +a.ItemIndex) }; });
  const near = i => { const x = i % COLS, y = i / COLS | 0, l = []; for (const [b, a] of [[-1, 0], [1, 0], [0, 1], [0, -1], [-1, 1], [-1, -1], [1, 1], [1, -1]]) if (x + a >= 0 && y + b >= 0 && x + a < COLS && y + b < ROWS) l.push((y + b) * COLS + x + a); return l; };
  const swept = b => b.cells.filter(c => !c.open).every(c => c.v === IS && c.mark) && b.cells.filter(c => c.mark).length === BOMBS;
  const field = (p, more = {}) => { const b = game(p).bomb; send(p, { g: 'bomb', cols: COLS, rows: ROWS, bombs: BOMBS, state: b?.state ?? 1, left: b ? b.left : BOMBS, score: b ? b.n * +bp.NumberMatch : 0, l: b ? b.cells.flatMap((c, i) => b.end ? c.mark ? [[i, 1, 0, c.v === IS]] : c.open ? [[i, 2, c.v === IS ? 0 : c.v]] : [] : c.mark ? [[i, 1, 0, true]] : c.open ? [[i, 2, c.v]] : []) : [], end: b?.end, boom: b?.boom ?? -1, clear: !!b?.clear, ...more }); };
  function plant(b, safe) { for (let n = BOMBS; n > 0;) { const i = roll(COLS * ROWS), c = b.cells[i]; if (c.v === IS || i === safe) continue; c.v = IS; n--; for (const k of near(i)) if (b.cells[k].v !== IS) b.cells[k].v++; } }
  function dig(b, i) { const c = b.cells[i]; if (!c || c.open || c.mark) return -1; c.open = true; if (c.v === IS) return 2; b.n += c.v; if (swept(b)) return 1; if (!c.v) for (const k of near(i)) if (b.cells[k].v !== IS && dig(b, k) === 1) return 1; return 0; }
  function finish(p, b, boom = -1) {
    const right = b.cells.filter(c => c.mark && c.v === IS).length, wrong = b.cells.filter(c => c.mark && c.v !== IS).length, clear = swept(b), s = [b.n * +bp.NumberMatch, right * +bp.CorrectBombCard, wrong * +bp.BombCardFailure, boom >= 0 ? +bp.StepOnBomb : 0, clear ? +bp.Clear : 0];
    b.state = 3; b.boom = boom; b.clear = clear; b.end = [...s, Math.max(0, s[0] + s[1] - s[2] - s[3] + s[4])]; field(p, { over: true });
  }
  function bomb(p, d) {
    const m = game(p), i = Number.isInteger(d.i) ? d.i : -1; let b = m.bomb;
    if (d.op === 'start') { if (b) return field(p); if (!pay(p)) return field(p, { m: 0 }); m.bomb = { state: 2, first: true, n: 0, left: BOMBS, cells: Array.from({ length: COLS * ROWS }, () => ({ v: 0, open: false, mark: false })) }; h.save(); return field(p, { begin: true }); }
    if (!b) return field(p); if (d.op === 'prize') { if (b.state !== 3) return; const r = scale.find(r => b.end[5] >= r.lo && b.end[5] <= r.hi); delete m.bomb; if (r) prize(p, r.id); h.save(); return field(p); }
    if (b.state !== 2 || !b.cells[i]) return; if (d.op === 'open') { if (b.first) plant(b, i); b.first = false; const r = dig(b, i); return r < 0 ? undefined : r === 2 ? finish(p, b, i) : r === 1 ? finish(p, b) : field(p); }
    if (d.op === 'mark') { const c = b.cells[i]; if (b.first || c.open) return; if (c.mark) { c.mark = false; b.left++; } else if (b.left > 0) { c.mark = true; b.left--; } else return; return swept(b) ? finish(p, b) : field(p); }
  }

  // ---- Jewel Bingo. Estados da tela: 0 nada, 2 pôr as joias, 3 escolher a caixa, 4 jogo, 5 prêmio.
  const bi = ini('JewelBingo.ini'), CELLS = 25, MID = 12, HIT = 0x10, DRAWS = 14, LUCKY = new Set([2, 7, 10, 11]), lines = Array.from({ length: 12 }, (_, n) => Array.from({ length: 5 }, (_, i) => n < 5 ? n + i * 5 : n < 10 ? (n - 5) * 5 + i : n === 10 ? i * 6 : 4 + i * 4));
  const bingoAt = { jewel: 45, line: 240, lucky: 312, prize: ['Second', 'Third', 'Fourth'].map(k => bi('RewardScore_' + k)) }, SETS = [[0, 1, 2, 3, 4, 5], [5, 4, 3, 2, 1, 0], [1, 3, 5, 0, 2, 4]].map(l => l.flatMap(j => [j, j, j, j])); // CJewelBingoMng: pontos e jogos de joias; a 24ª joia nunca sai
  const board = (p, more = {}) => { const b = game(p).bingo; send(p, { g: 'bingo', state: b?.state ?? 0, ...(b && { cells: b.cells, left: b.left, line: b.line, set: b.set, next: b.draws ? b.seq[b.draws - 1] : NONE, draws: b.draws, points: [b.lucky, b.lined, b.jewel] }), ...more }); };
  function bingo(p, d) {
    const m = game(p), n = k => Number.isInteger(d[k]) ? d[k] : -1, b = m.bingo; if (d.op === 'start') { if (b) return board(p); if (!pay(p)) return board(p, { m: 0 }); m.bingo = { state: 2, cells: Array.from({ length: CELLS }, (_, i) => i === MID ? HIT : NONE), left: Array(6).fill(4), line: Array(12).fill(0), set: 0, seq: [], draws: 0, lucky: 0, lined: 0, jewel: 0 }; h.save(); return board(p, { begin: true }); }
    if (!b) return board(p); const kind = n('j'), i = n('i');
    if (d.op === 'place' && b.state === 2) {
      if (d.auto) { const rest = shuffle(b.left.flatMap((q, j) => Array(q).fill(j))); b.cells.forEach((v, c) => { if (v === NONE) b.cells[c] = rest.pop(); }); b.left.fill(0); }
      else if (kind >= 0 && kind < 6 && i >= 0 && i < CELLS && b.cells[i] === NONE && b.left[kind]) { b.cells[i] = kind; b.left[kind]--; } else return board(p, { bad: true });
      if (!b.cells.includes(NONE)) b.state = 3; return board(p, { placed: true });
    }
    if (d.op === 'box' && b.state === 3 && n('n') >= 0 && n('n') < 3) { b.set = n('n'); b.seq = shuffle(SETS[b.set].slice(0, 23)).slice(0, DRAWS); b.draws = DRAWS; b.state = 4; return board(p); }
    if (d.op === 'hit' && b.state === 4) {
      if (kind < 0 || kind > 5 || kind !== b.seq[b.draws - 1] || b.cells[i] !== kind) return board(p, { bad: true }); b.cells[i] |= HIT; b.jewel += bingoAt.jewel; b.draws--;
      lines.forEach((l, k) => { if (b.line[k] || !l.every(c => b.cells[c] !== NONE && b.cells[c] & HIT)) return; b.line[k] = 1; if (LUCKY.has(k)) b.lucky += bingoAt.lucky; else b.lined += bingoAt.line; }); if (!b.draws) b.state = 5; return board(p);
    }
    if (d.op === 'prize' && b.state === 5) { const s = b.lucky + b.lined + b.jewel, k = bingoAt.prize.filter(v => s >= v).length; delete m.bingo; prize(p, id(14, 408 + k)); h.save(); return board(p); }
  }

  // ---- Bolas: três algarismos diferentes, cinco tentativas.
  const ba = ini('NumericBaseBall.ini'), B1 = ba('RewardScore_Second'), B2 = ba('RewardScore_Third'), HOME = [600, 500, 400, 320, 285];
  const mound = (p, more = {}) => { const b = game(p).ball; send(p, { g: 'ball', state: b ? 1 : 0, ...(b && { l: b.l, hits: b.hits, balls: b.balls, score: b.score }), ...more }); };
  function ball(p, d) {
    const m = game(p); let b = m.ball; if (d.op === 'start') { if (b) return mound(p); if (!pay(p)) return mound(p, { m: 0 }); m.ball = { key: shuffle([0, 1, 2, 3, 4, 5, 6, 7, 8, 9]).slice(0, 3), l: Array(15).fill(NONE), hits: Array(5).fill(NONE), balls: Array(5).fill(NONE), score: 0 }; h.save(); return mound(p, { begin: true }); }
    if (!b || d.op !== 'pick' || !(Number.isInteger(d.n) && d.n >= 0 && d.n <= 9)) return mound(p); const at = b.l.indexOf(NONE), row = at / 3 | 0, l = b.l.slice(row * 3, row * 3 + 3); if (l.includes(d.n)) return mound(p); b.l[at] = d.n; l[at % 3] = d.n; let state = 1;
    if (at % 3 === 2) { const hit = l.filter((n, i) => n === b.key[i]).length, near = l.filter((n, i) => n !== b.key[i] && b.key.includes(n)).length; b.hits[row] = hit; b.balls[row] = near; if (hit === 3) { b.score += HOME[row]; state = 3; } else { b.score += 10 * (near + 4 * hit); if (at === 14) state = 2; } }
    if (state === 1) return mound(p); mound(p, { state, key: b.key }); delete m.ball; prize(p, id(14, b.score < B1 ? 423 : b.score > B2 ? 425 : 424)); h.save();
  }

  const GAMES = { rummy, bomb, bingo, ball }, SHOWN = { [RUMMY]: deal, [BOMB]: field, [BINGO]: board, [BALL]: mound };
  const on = { [RUMMY]: ru('Enable') === 1, [BOMB]: /<BombGame [^>]*Enable="1"/.test(bx), [BINGO]: bi('EventEnable') === 1, [BALL]: ba('EventEnable') === 1 }, open = Object.keys(on).map(Number).filter(t => on[t]);
  const off = () => h.live?.('minigames') === false;
  function message(p, d) {
    if (d.k !== 'mini') return false; if (p.dead) return true; if (d.g === 'pocket') { const l = pocket.of(p.char), i = Number.isInteger(d.i) ? d.i : -1; if (d.op === 'move') { pocket.move(p.char, i, d.b); h.save(); pack(p); } else if ((d.op === 'use' || d.op === 'drop') && l[i]) { // o item passa pela casa HAND: usar e largar são os mesmos da mochila
      const c = p.char; c.items[HAND] = l[i]; try { if (d.op === 'use' && !h.box?.(c.items[HAND])) h.use(p, HAND); /* NOSSO: caixa que se abre no chão também abre com o botão direito, sem arrastar */ else { const why = h.lose(p, HAND); if (why) h.tell(p, why); } } finally { if (!c.items[HAND]) delete l[i]; delete c.items[HAND]; } h.save(); h.purse(p); } else pack(p); return true; }
    if (d.op === 'enter') { enter(p); return true; } if (off()) { h.tell(p, 'Os minigames estão desligados no momento.'); if (d.op === 'window') send(p, { g: 'pocket', open: true, l: pocket.view(p.char) }); return true; } // o ícone Event ainda abre o inventário de evento
    if (h.busy(p)) { h.tell(p, 'Não dá para abrir a janela do evento. Feche a outra janela.'); return true; } // texto 4189
    if (d.op === 'window') { if (open.includes(d.t)) { pack(p); SHOWN[d.t](p, { open: true }); } return true; } const t = { rummy: RUMMY, bomb: BOMB, bingo: BINGO, ball: BALL }[d.g]; if (on[t]) GAMES[d.g](p, d); return true;
  }
  // Depois de cada mudança na mochila: só manda se o inventário de evento mudou.
  const enter = p => { send(p, { g: 'banner', l: off() ? open.slice(0, 1) : open, off: off() }); pack(p); }; // na entrada e quando a página fica pronta
  const sync = p => { const k = JSON.stringify(p.char.pocket ?? {}); if (p.pocketed !== k) { p.pocketed = k; pack(p); } };
  return { message, pack, sync, open, points, game, enter, rows: ROWS, cols: COLS, bombs: BOMBS, lines };
}
