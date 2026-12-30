// Artefatos (Spider Artifact): ArtifactSystem.cpp do GameServer, Items/Artifacts/ArtifactSystem.xml, ArtifactOption.xml e os mapas
// Items/Artifacts/Maps/Spider_Slot.mab (casas do tabuleiro) e Spider_Artifact.mapack (formato de cada tipo), lidos como o servidor lê.
// O artefato sai do inventário para o tabuleiro e, enquanto está lá, soma as três opções (com o nível pela FormulaData ArtifactOption).
// Tabuleiro cheio: soma a opção FullSetOptionIndex. Casa do tabuleiro (pos): pos % 10 é a linha, pos / 10 a coluna; é o mesmo índice
// y * 10 + x da tela ArtifactFrame do cliente (m_iSlotWidth 10, m_iSlotHeight 11).
import fs from 'node:fs';
import path from 'node:path';
import { isBag, refusal } from '../web/rules.js';

const ROWS = 10, COLS = 11, CELLS = 110, TYPES = 7, GRADES = 10, MAX_LEVEL = 15, KIND_A = 28, NONE = 255;
const KEY = [0xFC, 0xCF, 0xAB], SLOT_KEY = 59338, SHAPE_KEY = 46845;
const id = (g, i) => g * 512 + i;

// Conferência dos 110 bytes cifrados (dump 14029F9A0).
function checksum(d, key) {
  let r = (key << 9) >>> 0;
  for (let i = 0; i <= 106; i += 4) {
    const v = d.readUInt32LE(i);
    r = (((i >> 2) + key) & 1) !== 0 ? (r + v) >>> 0 : (r ^ v) >>> 0;
    if ((i & 0xF) === 0) r = (r ^ (((r + key) >>> 0) >>> (((i >> 2) & 7) + 1))) >>> 0;
  }
  return r;
}
// XOR com a chave de 3 bytes; as linhas vêm de baixo para cima.
function decode(d) {
  const plain = Array.from({ length: CELLS }, (_, i) => d[i] ^ KEY[i % 3]), g = [];
  for (let r = 0; r < ROWS; r++) g.push(...plain.slice((ROWS - 1 - r) * COLS, (ROWS - r) * COLS));
  return g;
}
function readMap(file, shapes) {
  const b = fs.readFileSync(file); let o = 4, count = 1;
  if (shapes) { count = b.readUInt32LE(8); o = 12; } else if (b.readUInt32LE(0) !== 2) throw new Error('versão do mapa de artefatos: ' + file);
  const out = [];
  for (let n = 0; n < count; n++) {
    const d = b.subarray(o, o + CELLS); if (checksum(d, shapes ? SHAPE_KEY : SLOT_KEY) !== b.readUInt32LE(o + CELLS)) throw new Error('mapa de artefatos com a conferência errada: ' + file);
    out.push(decode(d)); o += CELLS + (shapes ? 8 : 4);
  }
  return out;
}
// Linha e coluna da grade contra as coordenadas axiais (dump 14029FA00 / 14029FA20).
const axial = (row, col) => [row - (col & ~1) / 2, col], offset = (x, y) => [x + (y & ~1) / 2, y];
const cellOf = pos => Math.trunc(pos / 10) + COLS * (ROWS - 1 - pos % 10), posOf = cell => (cell % COLS) * 10 + (ROWS - 1 - Math.trunc(cell / COLS));

export function loadArtifacts(dataDir, { items, tell, purse, save, send, formula, total, roll = n => Math.floor(Math.random() * n) }) {
  const dir = path.join(dataDir, 'Items', 'Artifacts'), strip = t => t.replace(/<!--[\s\S]*?-->/g, '');
  const rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag}\\s([^>]*?)/>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="\s*([^"]*?)\s*"/g)].map(a => [a[1], /^-?\d+$/.test(a[2]) ? +a[2] : a[2]])));
  const sys = strip(fs.readFileSync(path.join(dir, 'ArtifactSystem.xml'), 'utf8')), opt = strip(fs.readFileSync(path.join(dir, 'ArtifactOption.xml'), 'utf8'));
  const block = (t, tag) => new RegExp(`<${tag}[ >][\\s\\S]*?</${tag}>`).exec(t)?.[0] ?? '';
  // Só o mapa 0 existe no XML; é o único que o servidor usa (GetMap(0)).
  const M = rows(block(sys, 'ArtifactMap'), 'Map')[0], slot = readMap(path.join(dir, 'Maps', M.MapSlotFile + '.mab'), false)[0], shape = readMap(path.join(dir, 'Maps', M.MapItemFile + '.mapack'), true);
  const MAP = { full: M.FullSetOptionIndex, fragment: id(M.FragmentCat, M.FragmentIndex), slots: slot.filter(Boolean).length, sizes: shape.map(s => s.filter(Boolean).length) };
  const KINDS = new Map(); for (const a of rows(block(sys, 'ArtifactItem'), 'Item')) if (!KINDS.has(id(a.Cat, a.Index))) KINDS.set(id(a.Cat, a.Index), { map: a.MapID, type: a.Type, rate: a.Rate });
  const SELECT = rows(block(sys, 'OptionSelect'), 'Select').map(a => ({ type: a.ArtifactType, sets: [a.OptionSetID1, a.OptionSetID2, a.OptionSetID3], rate: a.Rate }));
  const mixes = (tag, row, req) => rows(block(sys, tag), row).map(a => ({ req: a[req], rate: a.SuccessRate, zen: a.ReqMoney, item: a.ItemCat1 < 0 ? -1 : id(a.ItemCat1, a.ItemIndex1), n: a.ItemCount1 }));
  const ENHANCE = mixes('EnhancementMix', 'Enhance', 'ReqLevel'), GRADE = mixes('GradeUpgradeMix', 'Upgrade', 'ReqGrade'), GRADE_ON = /<GradeUpgradeMix\s+Enable="1"/.test(sys);
  const SETS = new Map(rows(block(opt, 'OptionBaseValue'), 'OptionSet').map(a => [a.Index, { type: a.OptionType, name: a.Name, formula: a.FormulaID ?? 0,
    values: Array.from({ length: GRADES }, (_, i) => { const v = a['Value' + (i + 1)] ?? 0; return v > 255 || v < 0 ? NONE : v; }), rates: Array.from({ length: GRADES }, (_, i) => parseInt(a['Rate' + (i + 1)] ?? 0, 10) || 0) }]));
  // Os nomes do ArtifactOption.xml em português, na ordem do Type.
  const PT = ['', 'Defesa', 'Taxa de defesa bem-sucedida', 'Defesa básica', 'Redução de dano', 'Força', 'Agilidade', 'Vitalidade', 'Energia', 'Comando', 'Vida máxima', 'Mana máxima', 'AG máximo', 'SD máximo', 'Dano excelente', 'Dano crítico', 'Velocidade de ataque', 'Dano de habilidade', 'Defesa elemental', 'Ataque elemental', 'Taxa de defesa elemental', 'Taxa de acerto elemental', 'Ataque e magia máximos', 'Ataque e magia mínimos', 'Ataque e magia', 'Maldição máxima', 'Maldição mínima', 'Maldição', 'Todos os atributos'];
  const NAMES = new Map(rows(block(opt, 'OptionsList'), 'Option').map(a => [a.Type, PT[a.Type] ?? a.Name]));
  const def = i => items.defs.get(i), is = it => !!it && def(it.id)?.ka === KIND_A, kindOf = it => it && KINDS.get(it.id);

  // ---- opções. art: [conjunto 1, valor 1, conjunto 2, valor 2, conjunto 3, valor 3], 255 = sem opção.
  function value(set) { const s = SETS.get(set); if (!s) return 0; const r = roll(1000000) + 1; let t = 0; for (let i = 0; i < GRADES; i++) { t += s.rates[i]; if (r <= t) return s.values[i]; } return 0; }
  const grade = (set, v) => { const s = SETS.get(set); if (!s) return 0; const i = s.values.indexOf(v); return i < 0 ? 0 : i + 1; };
  // RollItemOption: um conjunto do OptionSelect do tipo, pelo Rate (de 1 em 1.000.000).
  function rollOptions(itemId) {
    const k = KINDS.get(itemId), art = [NONE, NONE, NONE, NONE, NONE, NONE]; if (!k) return art;
    const r = roll(1000000) + 1; let t = 0;
    for (const s of SELECT) { if (s.type !== k.type) continue; t += s.rate; if (r > t) continue; s.sets.forEach((set, i) => { if (set) { art[i * 2] = set; art[i * 2 + 1] = value(set); } }); return art; }
    return art;
  }
  // MakeScriptOption: as opções que o arquivo pede. -1 nada, -2 sorteio, ou pares conjunto;grau, sem repetir o conjunto.
  function script(itemId, exc) {
    if (exc === -2) return rollOptions(itemId); const art = [NONE, NONE, NONE, NONE, NONE, NONE], l = String(exc ?? -1).split(';').map(Number); if (l[0] === -1) return art; let n = 0;
    for (let i = 0; i < 3 && i * 2 + 1 < l.length; i++) { const s = SETS.get(l[i * 2]), g = l[i * 2 + 1] - 1; if (!s || [0, 2, 4].some(k => art[k] === l[i * 2])) continue; art[n * 2] = l[i * 2]; art[n * 2 + 1] = s.values[g < 0 || g >= GRADES ? GRADES - 1 : g]; n++; } return art;
  }
  // GetMixResultItem: um dos artefatos do ArtifactItem pelo Rate.
  function pick() { const l = [...KINDS], all = l.reduce((t, [, k]) => t + k.rate, 0); let r = roll(all); for (const [i, k] of l) if ((r -= k.rate) < 0) return i; return l[0][0]; }
  const make = (i = pick()) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: items.durability(def(i), 0, { id: i }) || 1, art: rollOptions(i) });

  // ---- tabuleiro. c.arts: { [tipo 0..6]: { pos, lv, art, ser } }.
  const own = c => c.arts ??= {};
  // PlaceShape: a peça se ancora na casa mais à direita (a primeira linha no empate) e anda na grade hexagonal até a posição.
  function cells(type, pos, board) {
    const s = shape[type]; if (!s || pos < 0 || pos >= CELLS) return null; let ar = -1, ac = -1;
    for (let r = 0; r < ROWS; r++) for (let c = 0; c < COLS; c++) if (s[r * COLS + c] && c > ac) { ac = c; ar = r; }
    if (ac < 0) return null; const [px, py] = axial(pos % 10, Math.trunc(pos / 10)), [ax, ay] = axial(ROWS - 1 - ar, ac), dx = px - ax, dy = py - ay, out = [];
    for (let r = 0; r < ROWS; r++) for (let c = 0; c < COLS; c++) {
      if (!s[r * COLS + c]) continue; const [x, y] = axial(ROWS - 1 - r, c), [row, col] = offset(dx + x, dy + y);
      if (row < 0 || row >= ROWS || col < 0 || col >= COLS) return null; const cell = col + COLS * (ROWS - 1 - row);
      if (!slot[cell] || board[cell]) return null; out.push(cell);
    }
    return out;
  }
  function board(c, skip = -1) { const b = Array(CELLS).fill(0); for (const [t, a] of Object.entries(own(c))) { if (+t === skip) continue; for (const k of cells(+t, a.pos, b) ?? []) b[k] = +t + 1; } return b; }
  const full = c => Object.keys(own(c)).reduce((n, t) => n + MAP.sizes[t], 0) === MAP.slots;
  // Ficha que a página desenha: casas do tabuleiro (no índice da tela), peças com as casas que cobrem e as opções.
  const SLOTS = slot.map((v, cell) => v ? posOf(cell) : -1).filter(v => v >= 0).sort((a, b) => a - b);
  function view(c) {
    const b = board(c), l = Object.entries(own(c)).map(([t, a]) => { const i = itemOf(+t + 1), it = { id: i, lv: a.lv, skill: 0, luck: 0, opt: 0, dur: items.durability(def(i), a.lv, { id: i }) || 1, art: a.art }; return { type: +t + 1, pos: a.pos, lv: a.lv, id: i, art: a.art, it: items.face(it, c), cells: b.map((v, k) => v === +t + 1 ? posOf(k) : -1).filter(v => v >= 0), lines: lines(a.art, a.lv) }; });
    return { k: 'arts', slots: SLOTS, l, full: full(c), bonus: full(c) ? fullLine() : '', fullText: fullLine(), types: TYPES_OF, shapes: SHAPES, owned: owned(c) };
  }
  // Formato de cada tipo em cada casa, com o tabuleiro vazio: a página desenha a prévia e confere as casas já cobertas.
  const SHAPES = Object.fromEntries(Array.from({ length: TYPES }, (_, t) => [t + 1, Object.fromEntries(SLOTS.map(q => [q, cells(t, q, Array(CELLS).fill(0))?.map(posOf)]).filter(([, v]) => v))]));
  const TYPES_OF = Object.fromEntries([...KINDS].map(([i, k]) => [i, k.type]));
  // Lista da tela aberta (ArtifactFrame SetOptionListData): os artefatos da mochila por tipo, com o grau e o valor da primeira opção.
  function owned(c) {
    const nodes = Array.from({ length: TYPES }, (_, t) => ({ label: `[Tipo ${t + 1}]`, type: 1, nodeType: 1, form: t + 1, nodes: [] }));
    for (const it of Object.values(c.items ?? {})) { const k = kindOf(it); if (!k) continue; const set = it.art?.[0], s = SETS.get(set); const label = s ? `[Grau ${grade(set, it.art[1])}] ${NAMES.get(s.type) ?? s.name}    <font color='#b99a46'>+${worth(set, it.art[1], it.lv)}</font><BR>` : def(it.id).name; const row = nodes[k.type - 1].nodes.find(n => n.label === label); if (row) row.n++; else nodes[k.type - 1].nodes.push({ label, n: 1 }); }
    for (const n of nodes) { for (const r of n.nodes) r.count = 'X' + r.n; if (!n.nodes.length) delete n.nodes; }
    return { label: 'Spider Artifact', nodeType: 0, nodes };
  }
  const itemOf = type => [...KINDS].find(([, k]) => k.map === 0 && k.type === type)?.[0] ?? -1;
  const shapeOf = type => { const c = cells(type - 1, 99, Array(CELLS).fill(0)); return c; };

  // ---- valores com o nível: FormulaData ArtifactOption, argumentos valor, nível, valor, nível (CalcArtifact).
  function worth(set, v, lv) { const s = SETS.get(set); if (!s) return 0; if (lv !== 0 && s.formula >= 0) { const r = formula?.('ArtifactOption', s.formula, v, lv, v, lv); if (Number.isFinite(r)) return Math.trunc(r); } return v; }
  function lines(art, lv) { const out = []; for (let n = 0; n < 3; n++) { const set = art?.[n * 2], s = SETS.get(set); if (!s) continue; out.push(`${NAMES.get(s.type) ?? s.name} +${worth(set, art[n * 2 + 1], lv)} [grau ${grade(set, art[n * 2 + 1])}]`); } return out; }
  const fullLine = () => { const s = SETS.get(MAP.full); return s ? `${NAMES.get(s.type) ?? s.name} +${s.values[0]}` : ''; };

  // ApplyOption: o campo do original e o nome da soma na versão web.
  const ADD = { 1: ['def'], 2: ['block'], 3: ['def'], 4: ['minus'], 5: ['str'], 6: ['agi'], 7: ['vit'], 8: ['ene'], 9: ['cmd'], 10: ['life'], 11: ['mana'], 12: ['ag'], 13: ['sd'],
    14: ['excDmg'], 15: ['critDmg'], 16: ['pace'], 17: ['skill'], 18: ['elementGuard'], 19: ['elementHit'], 20: ['elementBlock'], 21: ['elementRate'], 22: ['max', 'magMax'], 23: ['min', 'magMin'],
    24: ['min', 'max', 'magMin', 'magMax'], 25: ['magCurseMax'], 26: ['magCurseMin'], 27: ['magCurseMin', 'magCurseMax'] };
  const memo = new WeakMap();
  function sum(c) {
    const a = c.arts; if (!a || !Object.keys(a).length) return null; const key = JSON.stringify([a, c.cls]), old = memo.get(a); if (old?.key === key) return old.t;
    const t = {}, add = (type, v) => { const ks = type === 28 ? ['str', 'agi', 'vit', 'ene', ...(c.cls === 4 ? ['cmd'] : [])] : ADD[type] ?? []; for (const k of ks) t[k] = (t[k] ?? 0) + v; };
    for (const s of Object.values(a)) for (let n = 0; n < 3; n++) { const set = SETS.get(s.art?.[n * 2]); if (!set || set.type < 1 || set.type > 254) continue; add(set.type, worth(s.art[n * 2], s.art[n * 2 + 1], s.lv)); }
    if (full(c)) { const s = SETS.get(MAP.full); if (s) add(s.type, s.values[0]); }
    memo.set(a, { key, t }); return t;
  }
  const tips = it => is(it) ? [...lines(it.art, it.lv).map(l => ['b', l]), ['a', 'Coloque no tabuleiro de artefatos (botão Artefato do inventário).']] : [];

  // ---- pedidos da página (CGReqPlace, CGReqMove, CGReqMoveToInventory).
  const busy = p => p.trade || p.shop || p.store;
  const able = (p, i) => { if (total(p.char) < (def(i)?.req?.level ?? 0)) { tell(p, 'Nível insuficiente para usar este artefato.'); return false; } return true; };
  const done = (p, msg) => { if (msg) tell(p, msg); save(); purse(p); send(p, view(p.char)); return true; };
  function place(p, at, pos) {
    const c = p.char, it = c.items?.[at], k = kindOf(it); if (busy(p) || !it || !k || k.map !== 0 || pos < 0 || pos >= CELLS) return tell(p, 'Não foi possível colocar o artefato.'), false;
    if (!able(p, it.id)) return false; const t = k.type - 1; if (own(c)[t]) return tell(p, 'Já há um artefato deste tipo no tabuleiro.'), false;
    if (!cells(t, pos, board(c))) return tell(p, 'Não cabe aí: confira o formato do artefato e das casas.'), false;
    own(c)[t] = { pos, lv: it.lv, art: [...(it.art ?? [NONE, NONE, NONE, NONE, NONE, NONE])], ser: it.ser ?? 0 }; delete c.items[at]; return done(p);
  }
  function move(p, type, pos) {
    const c = p.char, t = type - 1, a = own(c)[t]; if (busy(p) || !a || pos < 0 || pos >= CELLS || !able(p, itemOf(type))) return tell(p, 'Não foi possível mover o artefato.'), false;
    if (Object.values(own(c)).some(o => o.pos === pos)) return tell(p, 'Não foi possível mover o artefato.'), false;
    if (!cells(t, pos, board(c, t))) return tell(p, 'Não cabe aí: confira o formato do artefato e das casas.'), false; a.pos = pos; return done(p);
  }
  function take(p, type, at) {
    const c = p.char, t = type - 1, a = own(c)[t], i = itemOf(type); if (busy(p) || !a || i < 0 || !able(p, i)) return tell(p, 'Não foi possível tirar o artefato.'), false;
    const it = { id: i, lv: a.lv, skill: 0, luck: 0, opt: 0, dur: items.durability(def(i), a.lv, { id: i }) || 1, art: [...a.art], ...(a.ser ? { ser: a.ser } : {}) };
    const free = Number.isInteger(at) && isBag(at) && !c.items[at] && !refusal({ ...Object.fromEntries(Object.entries(c.items).map(([q, o]) => [q, items.view(o)])), [-1]: items.view(it) }, -1, at, c), k = free ? at : -1, where = k >= 0 ? (c.items[k] = it, k) : items.put(c, it);
    if (where < 0) return tell(p, 'Não há espaço no inventário.'), false; delete own(c)[t]; return done(p);
  }

  // ---- melhorias (UpgradeLevel e UpgradeGrade): as receitas entram na tela do Goblin do Chaos.
  const enhance = it => is(it) ? ENHANCE.find(m => m.req === it.lv) ?? null : null;
  const upgrade = it => is(it) && GRADE_ON ? GRADE.find(m => m.req === grade(it.art?.[0], it.art?.[1])) ?? null : null;
  const same = (a, b) => a !== b && a.id === b.id && JSON.stringify(a.art ?? []) === JSON.stringify(b.art ?? []);
  function raise(it) { for (let n = 0; n < 3; n++) { const set = it.art?.[n * 2], s = SETS.get(set); if (!s) continue; const g = Math.min(GRADES - 1, grade(set, it.art[n * 2 + 1])); it.art[n * 2 + 1] = s.values[g]; } }
  const levelUp = it => { it.lv = Math.min(MAX_LEVEL, it.lv + 1); }, levelDown = it => { it.lv = Math.max(0, it.lv - 1); };

  function message(p, d) {
    if (d?.k !== 'art') return false;
    if (d.a === 'open') send(p, view(p.char)); else if (d.a === 'place') place(p, +d.at, +d.pos); else if (d.a === 'move') move(p, +d.t, +d.pos); else if (d.a === 'take') take(p, +d.t, d.at === undefined ? undefined : +d.at);
    return true;
  }
  return { is, make, script, rollOptions, pick, value, grade, cells, board, full, view, sum, tips, lines, place, move, take, message, enhance, upgrade, same, raise, levelUp, levelDown, itemOf, shapeOf,
    SETS, KINDS, SELECT, ENHANCE, GRADE, MAP, SLOTS, posOf, cellOf, NONE, MAX_LEVEL };
}
