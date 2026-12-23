// Árvore da 5ª classe: cartas de habilidade. Regras de AbilityCard.cpp; dados de MuServer/Data/Items/AbilityTree5th, do ItemList.xml e do bloco AbilityTree do FormulaData.xml.
// Uma carta é { id, lv, o, x, n }: item, nível 0 a 5, opção, opção extra (255 = sem) e quantas iguais estão guardadas além dela.
// c.deck: { casa: carta }. Casas 0 a 49 são o tabuleiro; de 50 a 529, as guardadas.
import fs from 'node:fs';
import path from 'node:path';
import { isBag, total } from '../web/rules.js';
const int = Math.trunc, id = (g, i) => g * 512 + i;
export const BOARD = 50, SIZE = 530, TOP = 5, MANY = 1000, NONE = 255, STONE = id(20, 239), PIECE = id(20, 238), OLD = id(20, 164);
const SLOTS = ['DW', 'DK', 'ELF', 'MG', 'DL', 'SU', 'RF', 'GL', 'RW', 'SLA', 'GC', 'LW', 'LM', 'IK', 'AC', 'CR'], RATE = new Set([49, 50, 52, 53, 54, 55, 57, 58, 59, 60, 63, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79]);
// Nomes do OptionList do AbilityCardOption.xml, traduzidos.
const TEXT = ['Defesa', 'Defesa com escudo', 'Defesa da asa da 5ª classe', 'Defesa contra golpe extra', 'Defesa elemental', 'Defesa contra fogo', 'Defesa contra água', 'Defesa contra terra', 'Defesa contra vento', 'Defesa contra trevas', 'Defesa do pentagrama', 'Acerto', 'Esquiva', 'Acerto elemental', 'Esquiva elemental', 'Força', 'Agilidade', 'Vitalidade', 'Energia', 'Ataque mínimo', 'Magia mínima', 'Maldição mínima', 'Ataque máximo', 'Magia máxima', 'Maldição máxima', 'Ataque de mestre', 'Magia de mestre', 'Maldição de mestre', 'Ataque a cada 20 níveis', 'Força do Nuke', 'Força do Bolt', 'Força do golpe em área', 'Ataque extra', 'Dano crítico', 'Dano excelente', 'Dano dobrado', 'Ataque da asa da 5ª classe', 'Dano de sangramento', 'Dano de sangramento forte', 'Dano de veneno forte', 'Dano de veneno', 'Ataque das magias', 'Ataque de fogo', 'Ataque de água', 'Ataque de terra', 'Ataque de vento', 'Ataque de trevas', 'Ataque do pentagrama', 'Ataque elemental', 'Chance de crítico no golpe extra', 'Chance de crítico', 'Ataque da magia da casa 1', 'Chance de recuperar toda a vida', 'Chance de dano duplo', 'Chance de excelente no golpe extra', 'Chance de excelente', 'Ataque da magia da casa 2', 'Chance de recuperar toda a mana', 'Chance de ignorar a defesa', 'Chance de dano duplo no golpe extra', 'Chance de dano triplo', 'Ataque da magia da casa 3', 'Recuperação de AG', 'Chance de repetir o dano nas magias da 4ª e da 5ª classe', 'Resistência a choque', 'Vida', 'Mana', 'AG', 'Chance de crítico do Nuke', 'Chance de crítico do Bolt', 'Chance de crítico em área', 'Chance de excelente do Nuke', 'Chance de excelente do Bolt', 'Chance de excelente em área', 'Chance de dano duplo do Nuke', 'Chance de dano duplo do Bolt', 'Chance de dano duplo em área', 'Chance de dano triplo do Nuke', 'Chance de dano triplo do Bolt', 'Chance de dano triplo em área', 'Golpe extra: Nuke', 'Golpe extra: Bolt', 'Golpe extra: área', 'Magia da asa da 5ª classe', 'Maldição da asa da 5ª classe', 'Magia a cada 20 níveis', 'Maldição a cada 20 níveis'];
const STATIC = { 1: 'velocidade de ataque', 2: 'alcance', 3: 'chance de atingir em volta' };
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));

const loaded = new Map(); export const loadCards = dir => loaded.get(dir) ?? (loaded.set(dir, build(dir)), loaded.get(dir));
function build(dataDir) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), tree = f => read('Items/AbilityTree5th/AbilityCard' + f + '.xml'), rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag} ([^>]*?)/?>`, 'g'))].map(m => attrs(m[1]));
  const forms = new Map([.../<AbilityTree>([\s\S]*?)<\/AbilityTree>/.exec(read('FormulaData.xml'))[1].matchAll(/ID="(\d+)" Data="([^"]+)"/g)].map(m => { if (/[^\d+\-*/().%d^\s]/.test(m[2])) throw new Error('Fórmula de carta não entendida: ' + m[1]); return [+m[1], new Function('n', `return ${m[2].replace(/%d/g, 'n').replace(/\^/g, '**')};`)]; })), form = (n, lv) => { const f = forms.get(n); if (!f) throw new Error('Falta a fórmula de carta ' + n); return Math.fround(f(lv)); };
  const kinds = new Map([.../<Section Index="20"[^>]*>([\s\S]*?)<\/Section>/.exec(read('Items/ItemList.xml'))[1].matchAll(/<Item ([^>]*)\/>/g)].map(m => attrs(m[1])).filter(a => +a.KindA >= 36 && +a.KindA <= 43).map(a => [id(20, +a.Index), { a: +a.KindA, b: +a.KindB, name: a.Name, skill: +a.SkillIndex }]));
  const book = rows(tree('Book'), 'Item').map(a => ({ id: id(+a.Cat, +a.Index), o: +a.OptionIndex & 255, x: +a.AddOptionIndex & 255, cls: SLOTS.map(s => a[s] === '1') })), options = new Map(rows(tree('Option'), 'Option').filter(a => a.FormulaID).map(a => [id(+a.ItemCat, +a.ItemIndex) * 256 + +a.Index, +a.FormulaID]));
  const extras = rows(tree('AddOption'), 'Option').filter(a => a.Rate).map(a => ({ i: +a.Index, form: +a.FormulaID, rate: +a.Rate })), skills = [...tree('Skill').matchAll(/<Class ID="(\d+)">([\s\S]*?)<\/Class>/g)].map(m => rows(m[2], 'Skill').map(a => ({ cls: +m[1], n: +a.ID, type: +a.Type, id: id(+a.ItemCat, +a.ItemIndex), skill: +a.SkillIndex, need: +a.ReqSkill, stat: +a.StaticOptionIndex, plus: +a.StaticOptionValue, form: +a.FormulaID }))).flat();
  const steps = [...tree('LevelUp').matchAll(/<Card Type="(\d)">([\s\S]*?)<\/Card>/g)].map(m => rows(m[2], 'Upgrade').map(a => ({ cards: +a.ReqCardCount, zen: +a.ReqMoney, stones: +a.ReqItemCount }))), cuts = rows(tree('Reduction'), 'Card').map(a => ({ stones: +a.RewardItemCount, zen: +a.ReqMoney }));
  if (kinds.size !== 45 || skills.length !== 24 || steps.length !== 3 || steps.some(l => l.length !== TOP) || cuts.length !== 3) throw new Error('Cartas da 5ª classe incompletas');
  // 0 habilidade, 1 opção, 2 elite; -1 as de golpe extra, que não sobem de nível.
  const sort = i => { const a = kinds.get(i)?.a; return a === 36 ? 0 : a >= 37 && a <= 39 ? 1 : a >= 40 && a <= 42 ? 2 : -1; }, is = i => kinds.has(i), ours = (c, k) => book.some(b => b.id === k.id && b.cls[c.cls] && b.o === k.o && b.x === k.x), art = (c, i) => skills.find(s => s.cls === c.cls && s.id === i);
  const row = (c, n) => [0, 1, 2, 3, 4].every(i => c.deck?.[n + i]);
  // CanPlaceCard. Devolve o motivo da recusa, ou ''.
  function fits(c, i, at) {
    const k = kinds.get(i); if (!k) return 'Isto não é uma carta.'; if (at >= BOARD && at < SIZE) return ''; const lv = total(c), min = (a, n, b) => k.a !== a || b !== undefined && k.b !== b ? 'Esta carta não vai nesta casa.' : lv < n ? `Esta casa abre no nível ${n}.` : '', full = (a, n) => k.a !== a ? 'Esta carta não vai nesta casa.' : row(c, n) ? '' : 'Preencha antes as cinco casas desta fileira.';
    if (at >= 0 && at < 3) return min(36, 1200 + at * 100); if (at === 3) return min(43, 0); if (at >= 5 && at < 35) { const r = int(at / 5) - 1; return min(37 + int(r / 2), 1200 + r * 50, 109 + at % 5); } if (at >= 35 && at <= 40) return full(40 + int((at - 35) / 2), (at - 34) * 5); return 'Esta casa não é usada.';
  }
  // ---- o que as cartas do tabuleiro somam: CalcOption.
  const memo = new WeakMap(), board = c => { const l = []; for (let i = 0; i <= 40; i++) if (c.deck?.[i]) l.push([i, c.deck[i]]); return l; };
  function sum(c) {
    if (!c.deck) return null; const l = board(c); if (!l.length) return null; const key = JSON.stringify([c.cls, total(c), l]), old = memo.get(c.deck); if (old?.key === key) return old.t; const v = new Array(TEXT.length).fill(0), t = { v, extra: -1, skills: [] }, power = {};
    for (const [at, k] of l) {
      if (fits(c, k.id, at) || !ours(c, k)) continue; const a = kinds.get(k.id).a; if (a === 43) { t.extra = k.o - 80; continue; } const f = options.get(k.id * 256 + k.o), x = extras.find(e => e.i === k.x); if (f !== undefined) v[k.o] += form(f, k.lv); if (x) v[k.x] += form(x.form, k.lv);
      if (a === 36) { const s = art(c, k.id); if (s) { t.skills.push({ ...s, at }); power[s.skill] = [int(form(s.form, k.lv)), at]; } }
    }
    for (const n in power) power[n] = int(power[n][0] + v[[51, 56, 61][power[n][1]]]); t.power = power; memo.set(c.deck, { key, t }); return t;
  }
  // As somas com os nomes usados por combat.mjs e status.mjs: CAbilityCard::CalcCharacter.
  function gifts(c) {
    const t = sum(c); if (!t) return null; const v = t.v, L = total(c), a = int(v[25] + L * v[28] / 20), m = int(v[26] + L * v[85] / 20), k = int(v[27] + L * v[86] / 20);
    return { min: int(v[19]) + a, max: int(v[22]) + a, magMin: int(v[20]) + m, magMax: int(v[23]) + m, hexMin: int(v[21]) + k, hexMax: int(v[24]) + k, str: int(v[15]), agi: int(v[16]), vit: int(v[17]), ene: int(v[18]), guard: int(v[0]), shieldGuard: v[1], wing5Def: v[2], wing5Atk: int(v[36]), wing5Mag: int(v[83]), wing5Hex: int(v[84]),
      critDmg: int(v[33]), excDmg: int(v[34]), doubled: v[35], crit: int(v[50]), exc: int(v[55]), life: int(v[65]), mana: int(v[66]), ag: int(v[67]), agBack: int(v[62]), rate: int(v[11]), block: int(v[12]), skill: int(v[41]), double: v[53], triple: v[60], ignore: v[58], fullLife: v[52], fullMana: v[57], again: v[63], ail: [v[40], v[39], v[37], v[38]] };
  }
  // ---- guardar, mover e trocar
  const deck = c => c.deck ??= {};
  function add(c, k) { const d = deck(c); for (const i in d) { const o = d[i]; if (o.id !== k.id || o.o !== k.o || o.x !== k.x) continue; const n = o.n + (k.n || 1); if (n > MANY) break; o.n = n; return +i; } for (let i = BOARD; i < SIZE; i++) if (!d[i]) { d[i] = { ...k }; return i; } return -1; }
  function move(c, a, b) { const d = deck(c); if (!d[a] || a === b || b < 0 || b >= SIZE) return 'Movimento inválido.'; if (d[b]) return 'Esta casa já está ocupada.'; const why = fits(c, d[a].id, b); if (why) return why; d[b] = d[a]; delete d[a]; return ''; }
  // hold(i): quantos itens i há na mochila; spend(i, n) gasta.
  const levels = (k, to) => steps[sort(k.id)].slice(k.lv, to).reduce((t, s) => ({ cards: t.cards + s.cards, zen: t.zen + s.zen, stones: t.stones + s.stones }), { cards: 0, zen: 0, stones: 0 });
  function raise(c, at, to, { hold, spend }) {
    const k = deck(c)[at]; if (!k || sort(k.id) < 0) return 'Esta carta não sobe de nível.'; if (k.lv >= TOP || to <= k.lv || to > TOP) return 'Nível inválido.'; const p = levels(k, to);
    if (k.n < p.cards) return `Faltam cartas iguais: são ${p.cards} e há ${k.n}.`; if (hold(STONE) < p.stones) return `Faltam cristais: são ${p.stones} Ability Enhancement Stone.`; if (c.zen < p.zen) return 'Zen insuficiente.'; k.n -= p.cards; c.zen -= p.zen; spend(STONE, p.stones); k.lv = to; return '';
  }
  function cut(c, at, n, { gain }) { const k = deck(c)[at], r = k && cuts[sort(k.id)]; if (!r) return 'Esta carta não pode ser trocada.'; if (!(n > 0) || n > k.n) return `Só se trocam as cartas a mais: há ${k.n}.`; if (c.zen < n * r.zen) return 'Zen insuficiente.'; c.zen -= n * r.zen; k.n -= n; gain(STONE, n * r.stones); return ''; }
  const worth = k => { let n = k.n + 1; for (let i = 0; i < k.lv; i++) n += steps[0][i].cards; return { cards: n, pieces: int(form(284, n)), zen: int(form(285, n)) }; }, other = (c, k) => { const s = art(c, k.id); return s ? skills.filter(o => o.cls === c.cls && o.type !== s.type) : []; };
  function turn(c, at, to, { hold, spend }) {
    const k = deck(c)[at], t = k && other(c, k).find(s => s.n === to); if (!t) return 'Esta carta não pode virar outra.'; const w = worth(k), a = hold(PIECE); if (a < w.pieces && a + hold(OLD) < w.pieces) return `Faltam fragmentos: são ${w.pieces} Ability Crystal.`; if (c.zen < w.zen) return 'Zen insuficiente.';
    const use = Math.min(a, w.pieces); spend(PIECE, use); spend(OLD, w.pieces - use); c.zen -= w.zen; const { o, x } = k; delete c.deck[at]; for (let i = BOARD; i < SIZE; i++) { const e = c.deck[i]; if (e?.id === t.id && e.x === x && e.n + w.cards <= MANY) { e.n += w.cards; return ''; } } add(c, { id: t.id, lv: 0, o, x, n: w.cards - 1 }); return '';
  }
  // ---- sorteios
  const roll = n => Math.floor(Math.random() * n), pull = l => { const b = l[roll(l.length)]; return b ? { id: b.id, lv: 0, o: b.o, x: b.x, n: 0 } : null; }, mine = c => book.filter(b => b.cls[c.cls]);
  const draw = { kind: (c, b) => pull(mine(c).filter(e => kinds.get(e.id).b === b)), elite: (c, a) => pull(mine(c).filter(e => kinds.get(e.id).a === a)), skill: c => { let r = roll(1000000); const x = extras.find(e => (r -= e.rate) < 0); return x ? pull(mine(c).filter(e => e.x === x.i && kinds.get(e.id).a === 36)) : null; }, option: (c, i) => pull(mine(c).filter(e => e.id === i)) };
  // ---- magias
  const known = (c, has) => sum(c)?.skills.filter(s => has(s.need)) ?? [], power = (c, n) => sum(c)?.power[n] ?? 0, extra = c => sum(c)?.extra ?? -1, value = (c, i) => sum(c)?.v[i] ?? 0, spell = (cls, n) => skills.find(s => s.cls === cls && s.skill === n);
  // ---- para a tela
  const list = c => ({ k: 'deck', l: Object.entries(c.deck ?? {}).map(([i, k]) => [+i, k.id, k.lv, k.o, k.x, k.n]), open: Array.from({ length: 41 }, (_, i) => i === 4 ? '' : at0(c, i)) });
  const at0 = (c, i) => { const lv = total(c); if (i < 3) return lv < 1200 + i * 100 ? `Abre no nível ${1200 + i * 100}.` : ''; if (i === 3) return ''; if (i < 35) { const n = 1200 + (int(i / 5) - 1) * 50; return lv < n ? `Abre no nível ${n}.` : ''; } return row(c, (i - 34) * 5) ? '' : 'Abre com a fileira cheia.'; };
  const guide = (c, nameOf) => ({ k: 'deckbook', cls: c.cls, cards: [...new Set(mine(c).map(b => b.id))].map(i => { const k = kinds.get(i), s = art(c, i); return [i, k.a, k.b, k.name, s ? [s.n, s.skill, nameOf(s.skill), nameOf(s.need), STATIC[s.stat], s.plus, [0, 1, 2, 3, 4, 5].map(l => int(form(s.form, l)))] : 0]; }), all: mine(c).map(b => { const f = options.get(b.id * 256 + b.o), x = extras.find(e => e.i === b.x)?.form, l = f ?? x, i = f !== undefined ? b.o : b.x; return [b.id, b.o, b.x, TEXT[i], RATE.has(i) ? 1 : 0, l === undefined ? [] : [0, 1, 2, 3, 4, 5].map(n => +form(l, n).toFixed(2))]; }), steps, cuts });
  return { is, sort, kinds, ours, art, fits, sum, gifts, add, move, raise, cut, turn, worth, levels, draw, known, power, extra, value, spell, list, guide, skills, book, steps, cuts, form, others: other };
}
// Itens da mochila usados nas trocas.
export const purseOf = (c, items) => ({
  hold: i => Object.entries(c.items).reduce((t, [k, it]) => t + (isBag(+k) && it.id === i ? Math.max(1, it.dur) : 0), 0),
  spend(i, n) { for (const [k, it] of Object.entries(c.items)) { if (n <= 0) return; if (!isBag(+k) || it.id !== i) continue; const q = Math.max(1, it.dur), took = Math.min(q, n); n -= took; if (took === q) delete c.items[k]; else it.dur = q - took; } },
  gain(i, n) { const size = items.defs.get(i).stack || 1, rest = []; while (n > 0) { const dur = Math.min(size, n); n -= dur; const it = { id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur }; if (items.put(c, it) < 0) rest.push(it); } return rest; },
});
