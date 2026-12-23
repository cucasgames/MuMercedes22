// O que os itens vestidos somam à ficha além dos números próprios: opções excelentes, conjuntos, harmonia, itens 380, encaixes, asas e anéis.
// Origem: CalcCharacter (ObjCalCharacter.cpp) e, na ordem dela, SetItemOption, HarmonyOptionRenewal, ItemSocketOptionSystem, ItemSystemFor380,
// ItemOptionTypeMng, MasteryItem, LegendaryItem e WingGradedOption. Os valores vêm todos dos XML de MuServer/Data/Items.
// Marcas de um item: exc (bits: opção n é 32 >> n), ext (opções de 6 em diante), set (1, 2, 16 ou 32 dizem qual conjunto; 4 ou 8, o atributo),
// harm { o, v, b } (opções, valores e reforço), up (opção 380), sock (encaixes: -1 vazio ou o número da esfera), sb (bônus dos encaixes),
// grade [[opção, grau]] das asas, more (opção extra de maestria ou lendária) e arms (opções da arma lendária).
import fs from 'node:fs';
import path from 'node:path';
import { evoOf, fitsClass, lacks, total } from '../web/rules.js';
const int = Math.trunc, id = (g, i) => g * 512 + i, KEYS = ['str', 'agi', 'vit', 'ene', 'cmd'];
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]]));
export const PHYSICAL = 0, MAGICAL = 1, DEFENSIVE = 2, BOOK = 3;
const HARMONY = new Map([[PHYSICAL, [1, 2, 3, 4, 5, 6, 7, 8, 9, 75, 81, 123]], [MAGICAL, [12, 13, 78, 84, 89, 90, 114, 115, 124]], [DEFENSIVE, [15, 16, 17, 18, 19, 20]], [BOOK, [14]]].flatMap(([t, l]) => l.map(k => [k, t])));
const MAGIC_ARM = new Set([12, 13, 30, 78, 84, 89, 90, 114, 115]), LEGEND_ARM = new Set([...MAGIC_ARM, 124]); // armas de magia: a máscara 0x403000001841 de ApplyWeaponOption dá os mesmos tipos, mais 124
const SET_STAT = new Set([15, 18, 14, 27, 33, 55, 45, 46, 47, 48, 49, 56]), MASTERY = new Set([14, 15, 18, 27, 33, 55]), LEGEND_SHIELD = new Set([47, 48, 49, 56]);
export const isLegend = d => d.ka === 45 || d.ka === 46 || LEGEND_SHIELD.has(d.ka);
export const SOCKET = 2, slotsOf = d => d.id === id(0, 20) || d.id >= id(20, 39) && d.id <= id(20, 42) ? 3 : 5;
// Onde vai a opção (+4 por ponto) de cada asa: 80 dano, 81 magia, 83 defesa, 85 recuperação de vida, 113 maldição. Muda com as marcas 16 e 32 da asa: CItem::ConvertAdditionalOption.
const G12 = (...l) => l.map(i => id(12, i)), WINGS = [
  [G12(0, 132, 266), () => 85], [G12(1, 133, 41, 131, 155), () => 81], [[...G12(2, 134, 173, 130, 426, 480), id(21, 0), id(13, 30)], () => 80], [G12(3, 424), m => m & 32 ? 85 : 80], [G12(4, 422, 156, 157), m => m & 32 ? 81 : 85], [G12(5, 423), m => m & 32 ? 80 : 85], [G12(6, 425), m => m & 32 ? 80 : 81], [G12(42, 427), m => m & 32 ? 81 : 113], [G12(264, 281), m => m & 16 ? 81 : 85], [G12(268), m => m & 32 ? 113 : m & 16 ? 80 : 85],
  [G12(49, 428, 269, 429, 174, 175), m => m & 32 ? 80 : 85], [G12(27, 28, 37, 430, 152, 158, 159, 160, 180, 191, 192, 194, 195, 196, 198, 414, 348, 467, 468, 469, 489, 490, 496, 188, 190), m => m & 32 ? 83 : m & 16 ? 81 : 85],
  [[...G12(36, 431, 415, 181, 38, 432, 416, 182, 40, 434, 418, 184, 50, 436, 420, 186, 270, 437, 421, 187, 472, 473, 474, 189, 176, 177, 178, 193), id(21, 1), id(21, 2), id(21, 3), id(21, 5)], m => m & 32 ? 83 : m & 16 ? 80 : 85], [G12(39, 433, 417, 183), m => m & 32 ? 81 : m & 16 ? 80 : 85], [G12(43, 435, 419, 185), m => m & 16 ? 81 : m & 32 ? 113 : 85], [G12(262, 279, 263, 280, 265, 282), m => m & 16 ? 80 : 85],
], WING = new Map(WINGS.flatMap(([l, f]) => l.map(i => [i, f])));
export const wingOption = it => WING.get(it.id)?.(it.wing ?? 0) ?? 0;
export const seedOf = n => n % 50, sphereLevel = n => int(n / 50) + 1;
// Efeito de cada opção da harmonia, pela tabela de cada tipo (índice da opção -> efeito).
const EFFECT = { [PHYSICAL]: [-1, 0, 1, 3, 4, 5, 6, 7, 8, 9, 10, 11], [MAGICAL]: [-1, 0, 1, 3, 4, 12, 6, 7, 8, 9, 10, 13], [DEFENSIVE]: [-1, 2, 14, -1, 15, 16, 17, 18, 19, 20, 9, 21, -1, 22], [BOOK]: [-1, 0, 1, 3, 4, 23, 6, 7, 8, 9, 10, 24] };

export function loadGear(dataDir, items, formula, growth) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Items', f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), block = (x, t) => new RegExp(`<${t}[ >][\\s\\S]*?</${t}>`).exec(x)?.[0] ?? '', rows = (x, t = 'Option') => [...x.matchAll(new RegExp(`<${t} ([^>]*?)/?>`, 'g'))].map(m => attrs(m[1]));
  const list = (a, k, n) => Array.from({ length: n }, (_, i) => a[k + (i + 1)] ?? -1), ini = fs.readFileSync(path.join(dataDir, 'CalcCharacter.ini'), 'latin1'), CAP = k => +new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(ini)[1];
  const top = { minus: CAP('MaxDamageDecreaseRate'), reflect: CAP('MaxDamageReflectRate'), shield: CAP('MaxShieldProtectionIncreaseRate'), double: CAP('MaxDoubleDamageRate'), triple: CAP('MaxTripleDamageRate') };
  // Opções excelentes: a lista e o que cada uma faz.
  const ex = read('ExcellentOptions.xml'), effects = t => new Map(rows(block(ex, t)).map(a => [a.ID, a])), did = effects('CommonOptionEffect'), wid = effects('WingOptionEffect');
  const common = rows(/<Common>[\s\S]*?<\/Common>/.exec(ex)[0]).map(a => ({ n: a.Number, op: a.Operator, value: a.Value, form: a.FormulaID, kinds: new Set(list(a, 'ItemKindA_', 9).filter(v => v >= 0)), rate: a.Rate, text: a.Name, does: did.get(a.ID) }));
  const wings = rows(block(ex, 'Wings')).map(a => ({ n: a.Number, op: a.Operator, value: a.Value, form: a.FormulaID, ka: a.ItemKindA, kb: a.ItemKindB, rate: a.Rate, text: a.Name, does: wid.get(a.ID) }));
  // KindA 100: armas abençoadas do Arcanjo; 101: todas menos elas (IsExcOptionKind).
  const kindOk = (o, d) => !(d.type === 8 && o.kinds.has(101)) && (o.kinds.has(d.ka) || d.type === 8 && o.kinds.has(100));
  const excOf = d => d.ka === 6 ? wings.filter(o => o.kb === d.kb) : common.filter(o => kindOk(o, d)).filter(o => !(o.n >= 6 && d.type === SOCKET)), owns = (it, n) => n < 6 ? !!((d => d.ka === 6 ? it.wing : it.exc)(items.defs.get(it.id)) & 32 >> n) : !!it.ext?.includes(n);
  const level = c => c.level + (c.ml ?? 0), amount = (o, base, it, c) => o.op === 1 ? o.value : o.op === 2 ? int(o.value * base / 100) : o.op === 3 ? int(o.value * level(c) / 20) : o.op === 6 ? o.value + 5 * it.lv : o.op === 100 ? (o.form < 0 ? o.value : int(formula('ExcellentOption', o.form, items.defs.get(it.id).drop, level(c)))) : 0;
  // Conjuntos: qual conjunto cada item pode ser e as opções de cada um.
  const tiers = new Map(); for (const [, g, body] of read('Ancient/ItemSetType.xml').matchAll(/<Section Index="(\d+)"[^>/]*>([\s\S]*?)<\/Section>/g)) for (const a of rows(body, 'Item')) tiers.set(id(+g, a.Index), [a.TierI, a.TierII, a.TierIII, a.TierIV]);
  const pairs = (a, k, v, n) => { const o = list(a, k, n), w = list(a, v, n); return o.map((x, i) => [x, w[i]]).filter(([x]) => x !== -1); };
  const sets = new Map(rows(read('Ancient/ItemSetOption.xml'), 'SetItem').map(a => {
    const o = [1, 2, 3, 4, 5, 6].map(i => [[a['OptIdx1_' + i], a['OptVal1_' + i]], [a['OptIdx2_' + i], a['OptVal2_' + i]]].filter(([x]) => x !== undefined && x !== -1)), special = pairs(a, 'SpecialOptIdx', 'SpecialOptVal', 2);
    return [a.Index, { id: a.Index, name: a.Name.replace(/&apos;/g, "'"), steps: o, special, count: o.filter(l => l.length).length + special.length, full: pairs(a, 'FullOptIdx', 'FullOptVal', 10), legend: pairs(a, 'LegendaryOptIdx', 'LegendaryOptVal', 10) }];
  }));
  const tier = n => ({ 1: 0, 2: 1, 16: 2, 32: 3 })[n & 51] ?? 0, setOf = it => it.set ? tiers.get(it.id)?.[tier(it.set)] || 0 : 0;
  const couples = new Map(rows(read('Legendary/LegendaryItemSetType.xml'), 'Item').map(a => [a.SetOptionID, [1, 2, 3, 4].filter(i => a['Cat' + i] >= 0).map(i => id(a['Cat' + i], a['Index' + i]))]));
  // Harmonia, 380, encaixes, graus das asas, maestria e lendários.
  const hx = read('Harmony/HarmonyOptionRenewal.xml'), harmony = [...hx.matchAll(/<Type ID="(\d)"[^>]*>([\s\S]*?)<\/Type>/g)].reduce((o, m) => (o[m[1]] = rows(m[2]), o), []), harmonyBonus = rows(block(hx, 'Bonus')), harmonyType = d => HARMONY.get(d.kb) ?? -1;
  const x380 = read('Item380Option.xml'), guard = new Map(rows(x380, 'Item').map(a => [id(a.Cat, a.Index), [[a.Option1, a.Value1], [a.Option2, a.Value2]]])), mix380 = { ...rows(x380, 'Mix')[0], ...rows(x380, 'SuccessRate')[0] };
  const sx = read('Sockets/SocketOption.xml'), seeds = new Map(rows(block(sx, 'SocketItemOptionSettings')).map(a => [a.Index, { id: a.Index, kind: a.ElementType, lv: a.Level, type: a.BonusType, values: list(a, 'BonusValue', 20), pool: a.PoolValue, text: a.Name }]));
  const bkinds = new Map(rows(block(sx, 'SocketBonusItemType')).map(a => [a.Index, list(a, 'KindB_', 18).filter(v => v >= 0)])), bonuses = rows(block(sx, 'SocketBonusSettings')).map(a => ({ id: a.Index, type: a.BonusType, value: a.BonusValue, rate: a.BonusRate, order: list(a, 'ElementType', 5).filter(v => v > 0), kinds: bkinds.get(a.Index) ?? [], effect: [4, 18, 4, 18, 11, 22][a.Index % 6], text: a.Name }));
  const full = rows(block(sx, 'SpecialOptionSettings')).map(a => ({ id: a.Index, value: a.BonusValue, need: ['Fire', 'Water', 'Ice', 'Wind', 'Light', 'Earth'].map(k => a['SeedCount' + k]), effect: a.Index === 0 ? 44 : 45, text: a.Name }));
  const gx = read('ItemGradeOption.xml'), graded = new Map([...block(gx, 'List').matchAll(/<ItemKind B="(\d+)">([\s\S]*?)<\/ItemKind>/g)].map(m => [+m[1], new Map(rows(m[2]).map(a => [a.Index, { id: a.Index, values: Array.from({ length: 10 }, (_, i) => a[`Grade${i}Val`]), rate: a.Rate, text: a.Name }]))]));
  const extra = rows(block(read('Mastery/MasteryItemBonusOption.xml'), 'OptionList')).map(a => ({ n: a.Number, id: a.Index, value: a.Value, kinds: list(a, 'ItemKindA_', 6) })), lx = read('Legendary/LegendaryItemBonusOption.xml'), gifts = t => new Map(rows(block(lx, t), 'OptionSet').map(a => [a.Index, [1, 2, 3, 4].map(i => [a['OptionNumber' + i], a['FormulaID' + i]]).filter(([n]) => n > 0)])), arm = gifts('WeaponOptionValue'), body = gifts('ArmorOptionValue');
  const wx = read('Legendary/LegendaryWeaponSetOption.xml'), plate = Object.fromEntries([['Weapon', [45]], ['Shield', [47, 56]], ['FairyShield', [48]], ['LancerShield', [49]]].flatMap(([t, l]) => { const o = rows(block(wx, t)).map(a => [a.Number, a.FormulaID]); return l.map(k => [k, o]); }));
  const accessory = new Map(rows(read('AccessoryItem.xml'), 'Item').map(a => [id(a.Cat, a.Index), Array.from({ length: 16 }, (_, i) => a['OptValue' + i])]));

  // Valor de uma esfera. base: o número que ela aumenta, nas que valem por porcentagem ou por nível.
  const worth = (type, v, base = 0) => !v ? 0 : type === 1 ? v : type === 2 ? int(base * v / 100) : type === 3 ? int(int(base / 20) / 10) + int(base / 20) + int(base / 200) * (v - 10) - 3 : int(base / v);
  // Itens que valem: com durabilidade, da classe e com os atributos pedidos (m_IsValidItem).
  const usable = (c, who) => Array.from({ length: 12 }, (_, p) => { const it = c.items?.[p]; if (!it || !(it.dur > 0)) return null; const v = items.view(it); return fitsClass(v, c) && !Object.keys(lacks(v, who)).length ? it : null; });
  // Conjuntos vestidos: número -> peças. A segunda arma e o segundo anel iguais não contam, nem as armas lendárias.
  function worn(l) {
    const n = new Map(); let legend = false; l.forEach((it, p) => {
      const s = it && setOf(it); if (!s) return; if (p === 1 && l[0]?.set && setOf(l[0]) === s && hand(l[0]) === hand(it)) return; if (p === 11 && l[10]?.set && l[10].id === it.id) return;
      if (isLegend(items.defs.get(it.id))) { legend = true; if (p < 2) return; } n.set(s, (n.get(s) ?? 0) + 1);
    }); return { n, legend };
  }
  const hand = it => it.id <= id(5, 0) ? 1 : it.id <= id(6, 0) ? 2 : 0;
  // Opções dos conjuntos em uso: [opção, valor]. De 120 a 151 o valor é uma fórmula pelo nível de cada peça do conjunto.
  function setLines(l) {
    const { n, legend } = worn(l), out = []; let whole = false;
    for (const [s, count] of n) {
      const e = sets.get(s); if (!e || count < 2) continue; const sum = f => l.reduce((t, it, p) => it && !(p < 2 && isLegend(items.defs.get(it.id))) && setOf(it) === s ? t + int(formula('SetOption', f, it.lv)) : t, 0), put = (list, f = sum) => { for (const [o, v] of list) out.push([o, o >= 120 && o <= 151 ? f(v) : v]); };
      for (let i = 0; i < Math.min(count - 1, e.count); i++) put(i < 6 ? e.steps[i] : e.special[i - 6] ? [e.special[i - 6]] : []); if (e.count < count) { whole = true; put(e.full); }
      if (legend && whole && couples.has(s) && [couples.get(s)].every(need => { const have = [0, 1].map(p => l[p]?.set ? l[p].id : -1); return need.every(i => have.includes(i)); })) put(e.legend, f => int(formula('SetOption', f, l[0]?.lv ?? 0)));
    } return out;
  }

  const mend = [1, 2, 3, 4, 5, 6, 7], memos = [new WeakMap(), new WeakMap()]; // com e sem os atributos já somados
  // who: ficha com os pontos das árvores. Devolve as somas, com os mesmos nomes de tree.sum, ou null se nada soma.
  function sum(c, tree) {
    if (!c.items) return null; const wear = []; for (let p = 0; p < 12; p++) wear.push(c.items[p] ?? 0); if (!wear.some(Boolean)) return null;
    const plus = tree ? KEYS.map(k => int(tree[k] ?? 0)) : [0, 0, 0, 0, 0], key = JSON.stringify([c.cls, evoOf(c), total(c), c.str, c.agi, c.vit, c.ene, c.cmd, c.life, c.mana, plus, wear]), memo = memos[+!!c.risen], old = memo.get(c.items); if (old?.key === key) return old.t; const t = work(c, plus); memo.set(c.items, { key, t }); return t;
  }
  function work(c, plus) {
    const base = {}; KEYS.forEach((k, i) => { base[k] = (c[k] ?? 0) + (c.risen ? 0 : plus[i]); }); let l, s, who = null;
    // Um item sem requisito deixa de somar atributo, e isso pode derrubar outro: repete até não mudar.
    if (c.risen) { l = usable(c, c); s = stat(l, base); } else for (let i = 0, was = ''; i < 13; i++) { l = usable(c, who ?? { ...c, ...Object.fromEntries(KEYS.map(k => [k, 1e6])) }); const now = l.map(Boolean).join(); if (now === was) break; was = now; s = stat(l, base); who = { ...c }; KEYS.forEach(k => { who[k] = base[k] + s[k]; }); }
    const t = {}, add = (k, v) => { if (v) t[k] = (t[k] ?? 0) + v; }, boost = (to, o) => (t.boosts ??= []).push([to, o]); KEYS.forEach(k => add(k, s[k])); const g = growth?.()[c.cls] ?? { perVit: 0, perEne: 0 }, life = c.life + int((s.vit + plus[2]) * g.perVit), mana = c.mana + int((s.ene + plus[3]) * g.perEne), lv = total(c);
    // Colar e anéis: a opção soma recuperação de vida; anéis de resistência.
    const guardians = { 171: 'perfect', 172: 'sd', 173: 'double', 174: 'stun', 175: 'exc', 176: 'crit' }; for (const p of [9, 10, 11]) { const it = l[p], v = it && accessory.get(it.id), k = it && guardians[it.id - id(13, 0)]; if (!v || !k) continue; const r = t.resist ??= {}; r[k] = (r[k] ?? 0) + v[it.lv] + (it.exc ? k === 'stun' && !it.lv ? 1 : 2 : 0); }
    // A opção de anéis, colares e de algumas asas devolve vida: 1% por ponto (GetLifeRecoveryOption).
    for (const p of [9, 10, 11, 7]) { const it = l[p]; if (it?.opt && (p === 7 ? wingOption(it) === 85 : it.id !== id(13, 24) && it.id !== id(13, 28))) add('healLife', mend[it.opt - 1] ?? 0); }
    if (l[9]?.id === id(13, 28)) add('agPct', l[9].opt ?? 0); for (const p of [10, 11]) if (l[p]?.id === id(13, 24)) add('mana', int(mana * (l[p].opt ?? 0) / 100));
    // 380: acerto e defesa contra pessoas, dano contra pessoas, defesa, vida e SD.
    for (const it of l) if (it?.up) for (const [o, v] of guard.get(it.id) ?? []) if (o === 7 || o === 8) add('healSd', o === 8 ? v : 0); else add({ 1: 'pvpRate', 2: 'versus', 3: 'pvpBlock', 4: 'defense', 5: 'life', 6: 'sd' }[o], v);
    // Harmonia.
    for (const it of l) { const h = it?.harm; if (!h) continue; const map = EFFECT[harmonyType(items.defs.get(it.id))]; h.o.forEach((o, i) => { const v = h.v[i], e = map[o];
      if (e === 4) add('rate', v); else if (e === 5 || e === 11) boost('phys', { add: v }); else if (e === 6) add('critDmg', v); else if (e === 7) add('excDmg', v); else if (e === 8) add('skill', v); else if (e === 10) add('sdCut', v); else if (e === 12 || e === 13) boost('mag', { add: v }); else if (e === 14) add('guard', v); else if (e === 15) add('ag', v); else if (e === 16) add('life', v); else if (e === 17) add('mana', v); else if (e === 18) add('restLife', v); else if (e === 19) add('restMana', v); else if (e === 20) add('minus', v); else if (e === 21) add('sdKeep', v); else if (e === 22) add('life', v); else if (e === 23 || e === 24) boost('hex', { add: v });
      if (e === 11 || e === 13 || e === 24) add('mana', -int(mana * 5 / 100)); if (e === 22) add('mana', -int(mana * 10 / 100)); }); }
    // Encaixes: cada esfera, o bônus do item e o do conjunto de esferas.
    const kinds = [0, 0, 0, 0, 0, 0], sphere = (n, type, v) => {
      const w = b => worth(type, v, b); if (n === 0) { const x = w(lv); boost('phys', { add: x }); boost('mag', { add: x }); } else if (n === 1) add('pace', v); else if (n === 2) { boost('phys', { add: v, end: 1 }); boost('mag', { add: v, end: 1 }); } else if (n === 3) { boost('phys', { add: v, end: 0 }); boost('mag', { add: v, end: 0 }); } else if (n === 4) { boost('phys', { add: v }); boost('mag', { add: v }); }
      else if (n === 5) t.agCut = Math.min(100, (t.agCut ?? 0) + v); else if (n === 10) (t.blockPct ??= []).push(v); else if (n === 11) add('defense', v); else if (n === 12) add('shieldPct', v); else if (n === 13) add('minus', v); else if (n === 14) add('reflect', v); else if (n === 16) add('killLifeFlat', v); else if (n === 17) add('killManaFlat', v); else if (n === 18) add('skill', v); else if (n === 19) add('rate', v); else if (n === 21) add('restLife', v); else if (n === 22) add('life', v); else if (n === 23) add('mana', v); else if (n === 24) add('restMana', v); else if (n === 25) add('ag', v); else if (n === 26) add('agBack', v); else if (n === 27) add('zenMore', v); else if (n === 29) add('excDmg', v); else if (n === 30) add('exc', v); else if (n === 31) add('critDmg', v); else if (n === 32) add('crit', v); else if (n === 44) add('double', v); else if (n === 45) add('ignore', v);
    }; for (const it of l) for (const n of it?.sock ?? []) { const o = n < 0 ? null : seeds.get(seedOf(n)); if (!o) continue; kinds[o.kind - 1]++; sphere(o.id, o.type, o.values[sphereLevel(n) - 1]); } if (kinds.some(Boolean)) { for (const it of l) { const b = it?.sock && bonuses[it.sb]; if (b) sphere(b.effect, b.type, b.value); } for (const f of full) if (f.need.every((n, i) => n <= kinds[i])) sphere(f.effect, 1, f.value); }
    // Opções excelentes e das asas.
    const effect = (o, it, d) => { const e = o.does, v = b => amount(o, b, it, c); if (!e) return; const rate = o.value;
      if (e.Etc === 1) add('zenMore', v(o.value)); if (e.Etc === 2) t.obsidian = v(o.value); if (e.Rate === 1) add('exc', rate); else if (e.Rate === 2) add('crit', rate); else if (e.Rate >= 4) (t.wing ??= {})[{ 4: 'ignore', 5: 'fullLife', 6: 'fullMana', 7: 'revenge', 8: 'double' }[e.Rate]] = rate;
      if (e.Attack === 1) boost(MAGIC_ARM.has(d.kb) ? 'mag' : d.kb === 14 ? 'hex' : 'phys', o.op === 2 ? { pct: o.value } : { add: v(0) }); else if (e.Attack === 2) add('pace', v(0)); else if (e.Attack === 3) add('reflect', rate);
      if (e.Defense === 1) add('minus', rate); else if (e.Defense === 2) (t.blockPct ??= []).push(o.value); else if (e.Defense === 3) add('less', v(1)); else if (e.Defense === 4) add('perfect', v(1)); else if (e.Defense === 5) add('elementGuardPct', v(1));
      if (e.Life === 1) add('killLifePart', 1); else if (e.Life === 2) add('life', v(life)); else if (e.Life === 3) add('life', v(1)); if (e.Mana === 1) add('killManaPart', 1); else if (e.Mana === 2) add('mana', v(mana)); else if (e.Mana === 3) add('mana', v(1)); if (e.Skill === 1) add('ag', rate); };
    l.forEach((it, p) => { if (!it || !(it.exc || it.ext) || p === 7) return; const d = items.defs.get(it.id); for (const o of excOf(d)) if (owns(it, o.n)) effect(o, it, d); });
    // Maestria e lendários.
    for (const it of l) { if (!it) continue; const d = items.defs.get(it.id); if (MASTERY.has(d.ka) && it.more) { const o = extra.find(o => o.id === it.more && o.kinds.includes(d.ka)); if (o?.n === 1) add('less', o.value); }
      if (isLegend(d) && it.more) for (const [n, f] of (d.ka === 45 ? arm : body).get(it.more) ?? []) { const v = int(formula('ExcellentOption', f, it.lv)); if (n === 1) add('defense', v); else if (n === 2) add('finalGuard', v); else if (n > 3) (t.finalHit ??= [0, 0, 0])[n - 4] += v; } }
    if (l[7]?.wing) { const d = items.defs.get(l[7].id); for (const o of excOf(d)) if (owns(l[7], o.n)) effect(o, l[7], d); }
    // Conjuntos: SetItemApply.
    const SET = { 9: 'rate', 10: 'guard', 11: 'life', 125: 'life', 12: 'mana', 13: 'ag', 14: 'agBack', 15: 'crit', 16: 'critDmg', 124: 'critDmg', 17: 'exc', 18: 'excDmg', 123: 'excDmg', 19: 'skill', 126: 'skill', 20: 'double', 21: 'ignore', 22: 'shieldPct', 23: 'grip', 25: 'perfect', 122: 'perfect', 8: 'doubled', 120: 'doubled', 28: 'moreAtk', 29: 'moreDef', 30: 'moreBless', 31: 'triple', 132: 'less', 133: 'elementGuard', 34: 'solidAtk', 142: 'solidAtk', 35: 'solidLife', 36: 'solidDef', 143: 'elementHelp', 145: 'moreHeal', 146: 'partyHeal', 147: 'finalAll', 148: 'finalGuard', 134: 'skill4', 141: 'skill5' }, STATS = new Set([0, 1, 2, 3, 4, 24, 127, 128, 129, 130]), lines = setLines(l), of = (...k) => lines.filter(([o]) => k.includes(o)).reduce((n, [, v]) => n + v, 0);
    for (const [o, v] of lines) if (SET[o]) add(SET[o], v); else if (o >= 137 && o <= 140) add(['finalCrit', 'finalExc', 'finalDouble', 'finalMore'][o - 137], int(v / 100)); else if (!STATS.has(o) && ![5, 6, 7, 26, 27, 33, 121, 131].includes(o)) throw new Error('Opção de conjunto sem conta: ' + o);
    { const flat = of(26), lo = of(5) + flat, hi = of(6) + flat, pct = of(7), both = of(33, 131), mag = of(27, 121) + both; if (lo) boost('phys', { add: lo, end: 0 }); if (hi) boost('phys', { add: hi, end: 1 }); if (pct) boost('mag', { pct }); if (mag) boost('mag', { add: mag }); if (both) boost('hex', { add: both }); }
    if (t.grip && !([0, 1].some(p => c.items[p]) && [0, 1].every(p => !c.items[p] || items.defs.get(c.items[p].id).two))) delete t.grip; if (t.shieldPct) t.shieldPct = Math.min(t.shieldPct, top.shield);
    // Armas lendárias: a opção fixa e as duas escolhidas.
    for (const it of l) { const d = it && items.defs.get(it.id), o = d && it.set && plate[d.ka]; if (!o) continue; for (const [n, f] of o) if (n === 255 || it.arms?.includes(n)) { const v = int(formula('ExcellentOption', f, d.drop, lv));
      if (d.ka === 45) { if (n === 255) add('exc', v); else if (n === 0) add('pace', v); else if (n === 1) add('killLifePart', 1); else if (n === 2) add('killManaPart', 1); else boost(LEGEND_ARM.has(d.kb) ? 'mag' : d.kb === 14 ? 'hex' : 'phys', { add: v }); }
      else if (n === 255) add(d.ka === 48 ? 'elementGuardPct' : 'perfect', v); else if (n === 0) add('reflect', v); else if (n === 1) (t.blockPct ??= []).push(v); else if (n === 2) add('life', v); else if (n === 3) add('mana', v); else if (d.ka === 49) t.obsidian = v; else add('less', v); } }
    // Asas da 4ª e da 5ª classe: opções com grau. As de encher, devolver e ignorar substituem as da asa comum.
    if (l[7]?.grade) { const g = graded.get(items.defs.get(l[7].id).kb); for (const [n, r] of l[7].grade) { const v = g?.get(n)?.values[r] ?? 0; if (n === 4) add('pace', v); else if (n === 5) add('exc', v); else if (n === 6) add('double', v); else if (n < 4) (t.wing ??= {})[['fullMana', 'fullLife', 'revenge', 'ignore'][n]] = v; } }
    for (const k in t.wing ?? {}) add(k, t.wing[k]); delete t.wing; if (t.minus) t.minus = Math.min(t.minus, top.minus); if (t.reflect) t.reflect = Math.min(t.reflect, top.reflect); return Object.keys(t).length ? t : null;
  }
  // Atributos que os itens somam, na ordem do servidor: asas, maestria, lendários, harmonia, conjuntos e encaixes de terra.
  function stat(l, base) {
    const s = { str: 0, agi: 0, vit: 0, ene: 0, cmd: 0 }, all = v => { for (const k of KEYS) if (k !== 'cmd' || base.cmd) s[k] += v; };
    if (l[7]?.grade) { const g = graded.get(items.defs.get(l[7].id).kb); for (const [n, r] of l[7].grade) if (n > 6) s[['str', 'vit', 'ene', 'agi'][n - 7]] += g?.get(n)?.values[r] ?? 0; }
    for (const it of l) { if (!it) continue; const d = items.defs.get(it.id); if (it.more && MASTERY.has(d.ka)) { const o = extra.find(o => o.id === it.more && o.kinds.includes(d.ka)); if (o?.n === 2) all(o.value); } if (it.more && d.ka === 45) for (const [n, f] of arm.get(it.more) ?? []) if (n === 3) all(int(formula('ExcellentOption', f, it.lv)));
      const h = it.harm; if (h) h.o.forEach((o, i) => { const e = EFFECT[harmonyType(d)][o]; if (e >= 0 && e < 4) s[['str', 'agi', 'vit', 'ene'][e]] += h.v[i]; }); const v = setStat(it, d); if (v) { if (d.gives === 6) all(v); else s[['str', 'agi', 'ene', 'vit', 'cmd'][d.gives - 1]] += v; } }
    for (const [o, v] of setLines(l)) if (o < 5) s[['str', 'agi', 'ene', 'vit', 'cmd'][o]] += v; else if (o >= 127 && o <= 129) s[['str', 'agi', 'ene'][o - 127]] += v; else if (o === 24 || o === 130) all(v);
    for (const it of l) for (const n of it?.sock ?? []) { const o = n < 0 ? null : seeds.get(seedOf(n)); if (o?.kind === 6) { const k = ['str', 'agi', 'vit', 'ene'][o.id - 34]; if (k) s[k] += worth(o.type, o.values[sphereLevel(n) - 1], base[k] + s[k]); } } return s;
  }
  // Atributo próprio de um item de conjunto: 5 ou 10; nos de maestria e lendários, pelo nível de queda do item.
  function setStat(it, d = items.defs.get(it.id)) { const n = it.set >> 2 & 3; if (!n || !d.gives) return 0; if (!SET_STAT.has(d.ka)) return n * 5; if (n > 2) return 0; return int(formula('SetAddStatOption', d.gives === 6 ? (isLegend(d) ? 12 : 10) + n - 1 : (d.gives - 1) * 2 + n - 1, d.drop)) & 255; }
  // ---- nascimento: sorteio das marcas de um item. roll(n): de 0 a n - 1.
  const COUNT = ['Zero', 'One', 'Two', 'Three', 'Four', 'Five', 'Six', 'Seven', 'Eight', 'Nine'], many = tag => new Map([...block(block(ex, 'OptionDropRate'), tag).matchAll(/<Kind ([^>]*)\/>/g)].map(m => attrs(m[1])).map(a => [tag === 'Wing' ? a.B : a.A, COUNT.map(k => a[k] ?? 0)])), amounts = { common: many('Common'), wing: many('Wing') };
  const holesOf = new Map([...rows(read('Sockets/SocketSystem.xml'), 'Socket').map(a => [a.CatID, a]), ['two', rows(read('Sockets/SocketSystem.xml'), 'TwoHandWeapons')[0]]].map(([k, a]) => [k, [1, 2, 3, 4, 5].map(i => a['Count' + i])])), draw = (l, r) => l.findIndex(v => (r -= v) < 0);
  // Opções excelentes (ou da asa): count fixa a quantidade; sem ele, vale o sorteio do tipo do item. Devolve as marcas.
  function excellent(d, roll, count) {
    const wing = d.ka === 6, open = excOf(d).filter((o, i, l) => o.rate && l.findIndex(q => q.n === o.n) === i); if (d.type === SOCKET && d.ka !== 2 || !open.length) return {}; let n = count;
    if (n === undefined) { const t = (wing ? amounts.wing.get(d.kb) : amounts.common.get(d.ka)); if (!t) return {}; let r = roll(10001); n = t.findIndex((v, i) => (wing || i) && (r -= v) <= 0); if (n <= 0) return {}; }
    let bits = 0; const ext = []; n = Math.min(n, open.length); while (n > 0) { const i = roll(open.length), o = open[i]; if (roll(10000) + 1 > o.rate) continue; if (o.n < 6) bits |= 32 >> o.n; else ext.push(o.n); open.splice(i, 1); n--; }
    return { ...(bits && { [wing ? 'wing' : 'exc']: bits }), ...(ext.length && { ext }) };
  }
  // Marca de conjunto: um dos que o item pode ser e o atributo menor (80%; 95% nos de maestria e lendários) ou maior.
  function ancient(d, roll) { const l = (tiers.get(d.id) ?? []).flatMap((v, i) => v ? [[1, 2, 16, 32][i]] : []); return l.length ? { set: l[roll(l.length)] | (roll(100) < (SET_STAT.has(d.ka) ? 95 : 80) ? 4 : 8) } : {}; }
  // Casas de encaixe: n é o máximo; -2 usa o peso de cada quantidade.
  function holes(d, roll, n) { if (d.type !== SOCKET || !n) return {}; const w = d.two && d.id >> 9 !== 4 ? holesOf.get('two') : holesOf.get(d.id >> 9); if (n < 0 && !w) return {}; const k = Math.min(slotsOf(d), n < 0 ? draw(w, roll(w.reduce((a, b) => a + b))) + 1 : 1 + roll(n)); return { sock: Array(k).fill(-1) }; }
  // Bônus dos encaixes: as três primeiras casas na ordem certa, 30% de chance. Os seis primeiros valem em qualquer nível; os outros, por faixa de nível das esferas.
  function link(it, roll) {
    const kinds = [0, 1, 2, 3, 4].map(i => it.sock[i] >= 0 ? seeds.get(seedOf(it.sock[i]))?.kind ?? 0 : 0), lv = [0, 1, 2].map(i => it.sock[i] >= 0 ? sphereLevel(it.sock[i]) : 0), t = [[3, 6], [7, 9], [10, 14], [15, 19]].findIndex(([a, b]) => lv.every(v => v >= a && v <= b)), kb = items.defs.get(it.id).kb; delete it.sb;
    for (const b of [...bonuses.slice(0, 6), ...(t < 0 ? [] : bonuses.slice((t + 1) * 6, (t + 2) * 6))]) if (b.order.length && b.kinds.includes(kb) && b.order.every((k, i) => k === kinds[i]) && roll(100) < b.rate) { it.sb = b.id; return true; } return false;
  }
  function grades(d, roll) { // graus: um sorteio por opção, sem repetir
    const g = graded.get(d.kb), a = rows(block(gx, 'OptionMixCount'), 'OptionCount').find(a => a.ItemKindB === d.kb); if (!g || !a) return {}; const open = [...g.values()], rate = new Map(rows(new RegExp(`<ItemKind B="${d.kb}">[\\s\\S]*?</ItemKind>`).exec(block(gx, 'GradeRate'))[0]).map(r => [r.Index, Array.from({ length: 10 }, (_, i) => r[`Grade${i}Rate`])])), out = []; let n = draw([1, 2, 3, 4].map(i => a['Rate' + i] ?? 0), roll(10000)) + 1;
    while (n > 0 && open.length) { const i = roll(open.length), o = open[i]; if (roll(10000) + 1 > o.rate) continue; out.push([o.id, draw(rate.get(o.id), roll(1000000))]); open.splice(i, 1); n--; } return { grade: out };
  }
  // ---- dica do item, em português: [cor, texto]. a azul, s verde, o apagado, y dourado, r roxo. Os números saem das mesmas tabelas das contas.
  const STAT = ['Força', 'Agilidade', 'Energia', 'Vitalidade', 'Comando'], TEXT = {
    0: v => `Força +${v}`, 1: v => `Agilidade +${v}`, 2: v => `Energia +${v}`, 3: v => `Vitalidade +${v}`, 4: v => `Comando +${v}`, 5: v => `Dano mínimo +${v}`, 6: v => `Dano máximo +${v}`, 7: v => `Dano mágico +${v}%`, 8: v => `Dano +${v}`, 9: v => `Taxa de ataque +${v}`, 10: v => `Defesa +${v}`, 11: v => `Vida máxima +${v}`, 12: v => `Mana máxima +${v}`, 13: v => `AG máximo +${v}`, 14: v => `Recuperação de AG +${v}`, 15: v => `Chance de dano crítico +${v}%`, 16: v => `Dano crítico +${v}`, 17: v => `Chance de dano excelente +${v}%`, 18: v => `Dano excelente +${v}`, 19: v => `Dano das magias +${v}`, 20: v => `Chance de dano dobrado +${v}%`, 21: v => `Chance de ignorar a defesa +${v}%`, 22: v => `Defesa do escudo +${v}%`, 23: v => `Dano com arma de duas mãos +${v}%`, 24: v => `Todos os atributos +${v}`, 25: v => `Defesa básica +${v}`, 26: v => `Dano de ataque +${v}`, 27: v => `Dano mágico +${v}`, 28: v => `Ajuda de ataque +${v}`, 29: v => `Ajuda de defesa +${v}`, 30: v => `Ajuda Bless +${v}`, 31: v => `Chance de dano triplo +${v}%`, 33: v => `Magia e maldição +${v}`, 34: v => `Proteção sólida: ataque +${v}`, 35: v => `Proteção sólida: vida +${v}%`, 36: v => `Proteção sólida: defesa +${v}`, 132: v => `Dano recebido -${v}`, 133: v => `Defesa elemental +${v}`, 134: v => `Dano das magias da 4ª classe +${v}`, 137: v => `Golpe extra: chance de crítico +${int(v / 100)}%`, 138: v => `Golpe extra: chance de excelente +${int(v / 100)}%`, 139: v => `Golpe extra: chance de dobrar +${int(v / 100)}%`, 140: v => `Golpe extra: segundo golpe +${int(v / 100)}%`, 141: v => `Dano das magias da 5ª classe +${v}`, 143: v => `Ajuda elemental +${v}`, 145: v => `Cura +${v}`, 146: v => `Cura do grupo +${v}`, 147: v => `Dano do golpe extra +${v}`, 148: v => `Defesa contra golpe extra +${v}` };
  Object.entries({ 120: 8, 121: 27, 122: 25, 123: 18, 124: 16, 125: 11, 126: 19, 127: 0, 128: 1, 129: 2, 130: 24, 131: 33, 142: 34 }).forEach(([a, b]) => { TEXT[a] = TEXT[b]; });
  const EXC = { 0: 'Chance de dano excelente +%%', 1: 'Dano +% a cada 20 níveis', 2: 'Dano +%%', 3: 'Velocidade de ataque +%', 4: 'Vida recuperada ao matar: vida/8', 5: 'Mana recuperada ao matar: mana/8', 6: 'Dano +% pelo nível', 7: 'Dano +%' }, EXD = ['Vida máxima +%%', 'Mana máxima +%%', 'Dano recebido -%%', 'Reflete %% do dano', 'Taxa de defesa +%%', 'Zen dos monstros +%%', 'Vida máxima +%', 'Mana máxima +%', 'Dano recebido -%', 'Zen dos monstros +%%', 'Defesa básica +%', 'Defesa elemental +%', 'Efeito obsidiana +%'];
  const wingText = e => e.Attack === 2 ? 'Velocidade de ataque +%' : e.Skill === 1 ? 'AG máximo +%' : e.Skill === 2 ? 'Comando +%' : e.Rate === 4 ? 'Chance de ignorar a defesa +%%' : e.Rate === 5 ? 'Chance de recuperar toda a vida +%%' : e.Rate === 6 ? 'Chance de recuperar toda a mana +%%' : e.Rate === 7 ? 'Chance de devolver o dano +%%' : e.Rate === 8 ? 'Chance de dano dobrado +%%' : e.Life ? 'Vida máxima +%' : 'Mana máxima +%', put = (t, v) => t.replace('%', v);
  const HARM = ['Força +', 'Agilidade +', 'Vitalidade +', 'Energia +', 'Taxa de ataque +', 'Dano +', 'Dano crítico +', 'Dano excelente +', 'Dano das magias +', 'Durabilidade +', 'SD do alvo que é ignorado: %', 'Dano + (a mana máxima cai 5%): ', 'Magia +', 'Magia + (a mana máxima cai 5%): ', 'Defesa +', 'AG máximo +', 'Vida máxima +', 'Mana máxima +', 'Recuperação de vida +', 'Recuperação de mana +', 'Dano recebido, em %: -', 'SD que absorve o golpe, em %: +', 'Vida + (a mana máxima cai 10%): ', 'Maldição +', 'Maldição + (a mana máxima cai 5%): '];
  const SEED = { 0: 'Dano e magia pelo nível +', 1: 'Velocidade de ataque +', 2: 'Dano e magia máximos +', 3: 'Dano e magia mínimos +', 4: 'Dano e magia +', 5: 'Custo de AG, em %: -', 10: 'Taxa de defesa, em %: +', 11: 'Defesa +', 12: 'Defesa do escudo, em %: +', 13: 'Dano recebido, em %: -', 14: 'Dano refletido, em %: +', 16: 'Vida ao matar +', 17: 'Mana ao matar +', 18: 'Dano das magias +', 19: 'Taxa de ataque +', 20: 'Durabilidade, em %: +', 21: 'Recuperação de vida +', 22: 'Vida máxima +', 23: 'Mana máxima +', 24: 'Recuperação de mana +', 25: 'AG máximo +', 26: 'Recuperação de AG +', 29: 'Dano excelente +', 30: 'Chance de dano excelente, em %: +', 31: 'Dano crítico +', 32: 'Chance de dano crítico, em %: +', 34: 'Força +', 35: 'Agilidade +', 36: 'Vitalidade +', 37: 'Energia +', 44: 'Chance de dano dobrado, em %: +', 45: 'Chance de ignorar a defesa, em %: +' }, KIND = ['', 'Fogo', 'Água', 'Gelo', 'Vento', 'Raio', 'Terra'], TOP = { 1: 'Taxa de ataque contra jogadores +', 2: 'Dano contra jogadores +', 3: 'Taxa de defesa contra jogadores +', 4: 'Defesa +', 5: 'Vida máxima +', 6: 'SD máximo +', 7: 'O SD se recupera sozinho', 8: 'Recuperação de SD +' };
  const GRADE = ['Chance de recuperar toda a mana +%%', 'Chance de recuperar toda a vida +%%', 'Chance de devolver o dano +%%', 'Chance de ignorar a defesa +%%', 'Velocidade de ataque +%', 'Chance de dano excelente +%%', 'Chance de dano dobrado +%%', 'Força +%', 'Vitalidade +%', 'Energia +%', 'Agilidade +%'], MARK = ['Básica', 'Fina', 'Rara', 'Lendária'], stone = n => { const s = seeds.get(seedOf(n)); return s ? `${KIND[s.kind]} nv ${sphereLevel(n)}: ${SEED[s.id]}${s.values[sphereLevel(n) - 1]}` : 'Esfera desconhecida'; };
  function tips(it, c) {
    const d = items.defs.get(it.id), out = [], who = c ?? { level: 400 }, live = (it.exc || it.ext || it.wing) && excOf(d);
    for (const o of live || []) if (owns(it, o.n)) out.push(['a', put(d.ka === 6 ? wingText(o.does) : [3, 4, 15, 18, 27, 33, 46, 55, 56].includes(d.ka) || o.kinds.has(3) ? EXD[o.n] : EXC[o.n], o.op === 3 ? o.value : o.op === 100 || o.op === 6 ? amount(o, 0, it, who) : o.value)]);
    if (it.up) for (const [o, v] of guard.get(it.id) ?? []) out.push(['r', TOP[o] + (o === 7 ? '' : v)]); if (it.harm) { const t = harmonyType(d); it.harm.o.forEach((o, i) => out.push(['y', HARM[EFFECT[t][o]] + it.harm.v[i]])); if (it.harm.b) out.push(['y', `Harmonia reforçada: nível ${it.harm.b}`]); }
    if (it.sock) { out.push(['r', 'Encaixes']); it.sock.forEach((n, i) => out.push(n < 0 ? ['o', `Encaixe ${i + 1}: vazio`] : ['a', `Encaixe ${i + 1}: ${stone(n)}`])); const b = bonuses[it.sb]; if (b) out.push(['a', 'Bônus: ' + SEED[b.effect] + b.value]); } if (it.grade) for (const [n, r] of it.grade) out.push(['r', `[${MARK[r] ?? r}] ` + put(GRADE[n], graded.get(d.kb)?.get(n)?.values[r])]);
    const v = it.set ? setStat(it, d) : 0; if (v) out.push(['a', d.gives === 6 ? `Todos os atributos +${v}` : `${STAT[d.gives - 1]} +${v}`]);
    const s = sets.get(setOf(it)); if (s) { const l = c?.items ? usable(c, c.risen ? c : { ...c, ...Object.fromEntries(KEYS.map(k => [k, 1e6])) }) : [], n = worn(l).n.get(s.id) ?? 0, row = (o, on) => { for (const [k, x] of o) out.push([on ? 'a' : 'o', TEXT[k]?.(k >= 120 && k <= 151 ? int(formula('SetOption', x, it.lv)) : x) ?? `Opção ${k}: ${x}`]); }; out.push(['s', `Conjunto ${s.name}${n ? ` (${n} em uso)` : ''}`]); for (let i = 0; i < s.count; i++) { const o = i < 6 ? s.steps[i] : [s.special[i - 6]]; if (o?.length && o[0]) { out.push(['o', `${i + 2} peças:`]); row(o, n >= i + 2); } } if (s.full.length) { out.push(['o', 'Conjunto completo:']); row(s.full, n > s.count); } }
    return out;
  }
  items.tips = tips; items.title = it => { const s = it.set && sets.get(setOf(it)); return s ? s.name : ''; };
  return { grades, tips, stone, excellent, ancient, holes, link, sum, excOf, owns, amount, setOf, sets, tiers, setLines, usable, worn, setStat, harmony, harmonyBonus, harmonyType, guard, mix380, seeds, bonuses, full, graded, extra, arm, body, plate, worth, isLegend, mastery: d => MASTERY.has(d.ka), top };
}
