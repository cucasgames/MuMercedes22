// Árvores de habilidade da 3ª e da 4ª classe. Regras de MasterLevelSkillTreeSystem.cpp e SkillTree4th.cpp; dados de SkillTreeData_3rd.xml, SkillTreeData_4th.xml,
// SkillTreeSideOption_4th.xml, SkillList.xml e do bloco SkillTree do FormulaData.xml.
import fs from 'node:fs';
import path from 'node:path';
import { evoOf } from '../web/rules.js';
import { loadCards } from './cards.mjs';
const int = Math.trunc;
const BIT = [1, 0, 2, 4, 5, 3, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15]; // classe do jogo: posição do bit na árvore da 3ª classe
const FOUR = [1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16]; // a da 4ª usa número próprio
export const STATS4 = new Set([1138, 1143, 1241, 1242]); // opções laterais que dão pontos de atributo
// Tipo da arma: CItem::GetDetailItemType.
const kind = v => !v ? '' : v.kb === 1 || v.kb === 2 ? v.two ? 'sword2' : 'sword' : v.kb === 12 ? v.two ? 'staff2' : 'staff' : { 3: 'claw', 5: 'mace', 6: 'scepter', 7: 'spear', 8: 'bow', 9: 'crossbow', 13: 'stick', 14: 'tome', 15: 'shield', 78: 'rune', 81: 'short', 84: 'gun', 89: 'book', 90: 'orb', 114: 'elixir', 115: 'wand', 123: 'hammer', 124: 'staff' }[v.kb] ?? '';
// Passivas da 3ª árvore: CalcPassiveSkillData diz o campo; aqui, um nome curto por campo.
const PASSIVE = {
  rate: [325, 599], pvpRate: [347, 603], pvpBlock: [301, 579], block: [313, 591, 556], def: [309, 587], life: [334, 600, 743], mana: [338, 601], ag: [341, 602], sd: [302, 580], ene: [317, 814, 595], vit: [318, 815, 596], agi: [319, 816, 597], str: [320, 817, 598], cmd: [506],
  healLife: [307, 585], healMana: [303, 581], healAg: [310, 588], healSd: [306, 584], killLife: [359, 606], killMana: [362, 608], killSd: [358, 605], thrift: [357, 604], min: [361, 607, 442], max: [364, 609, 443], magMin: [405], magMax: [407], suit: [315, 593], revenge: [316, 594],
  crit: [366, 610], exc: [369, 613], double: [370, 614, 571], ignore: [371, 615, 354], triple: [373, 617], fullMana: [367, 611], fullLife: [368, 612], fullSd: [372, 616], flat: [335, 485, 513, 557, 689, 789, 421], mag: [386, 488, 845, 850, 902, 641], magCurse: [457], magCurseMin: [471], magCurseMax: [473], curse: [660],
  steel: [626, 637, 646, 656, 666, 673, 680, 716, 759, 790, 839, 842, 889, 899], drainLife: [628, 639, 648, 658, 668, 675, 682, 718, 761], drainSd: [629, 640, 649, 659, 669, 676, 683, 719, 762], close: [630], far: [650], retaliation: [711], rage: [712], combo: [345], vitDef: [574],
  protect: [634, 643, 663, 670, 713, 756], stopWeapon: [664, 791, 888], stopShield: [636, 645, 665, 672, 715, 758], wingAbsorb: [321, 374, 409, 445, 475, 504, 548, 684], wingDef: [322, 375, 410, 446, 476, 505, 549, 685, 754, 785, 818, 837, 840, 890, 897, 917], wingAtk: [324, 377, 412, 447, 478, 507, 550, 686, 755, 786, 819, 838, 841, 891, 898, 918],
  wearGear: [300, 578], wearWing: [312, 590], wearRing: [305, 583], petLife: [415], petDef: [419], petAtk: [428], elemental: [746], horse: [510], ravenCrit: [530], ravenExc: [534], ravenDouble: [538], cmdAtk: [533],
};
// Passivas que só valem com uma arma: [tipo, o que soma, mão]. d dano, p dano contra jogador, m magia, c maldição, s velocidade, g defesa, b esquiva, x dano duplo, i ignorar defesa.
const ARMED = { 348: ['sword2', 'd'], 349: ['sword', 'd'], 350: ['mace', 'd'], 351: ['spear', 'd'], 352: ['sword2', 'p'], 353: ['sword', 's', 0], 355: ['spear', 'x'], 397: ['staff', 'm'], 398: ['staff2', 'm'], 399: ['shield', 'g'], 400: ['staff', 's'], 401: ['staff2', 'p'], 402: ['shield', 'b'], 435: ['bow', 'd'], 436: ['crossbow', 'd'], 437: ['shield', 'g'], 438: ['bow', 's'], 439: ['crossbow', 'p'], 440: ['shield', 'b'], 465: ['stick', 'm'], 466: ['tome', 'c'], 467: ['stick', 'p'], 468: ['tome', 's'], 527: ['scepter', 'd'], 528: ['shield', 'g'], 531: ['scepter', 'p'], 532: ['shield', 'b'], 568: ['claw', 'd'], 702: ['spear', 'd', 0], 705: ['spear', 'x', 0], 752: ['rune', 'm'], 753: ['rune', 'x'], 783: ['short', 'd'], 784: ['short', 's'], 831: ['gun', 'm'], 832: ['gun', 'x'], 859: ['book', 's'], 860: ['book', 'x'], 864: ['orb', 'm'], 871: ['sword2', 'd'], 872: ['staff2', 'm'], 873: ['sword2', 'x', 0], 874: ['staff2', 'x', 0], 875: ['orb', 's'], 892: ['sword', 'd'], 893: ['sword', 'x'], 907: ['wand', 'm', 0], 909: ['elixir', 's', 0], 910: ['elixir', 'x', 1], 926: ['hammer', 'd', 0], 927: ['hammer', 'x', 0] };
const FIELD = new Map(Object.entries(PASSIVE).flatMap(([k, l]) => l.map(n => [n, k])));

const loaded = new Map();
// Uma só cópia por pasta de dados: combate, medidores e magias usam a mesma.
export const loadTree = dir => loaded.get(dir) ?? (loaded.set(dir, build(dir)), loaded.get(dir));
function build(dataDir) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2].replace(/&apos;/g, "'")]));
  const list = new Map([...read('Skills/SkillList.xml').matchAll(/<Skill ([^>]*)\/>/g)].map(m => { const a = attrs(m[1]); return [a.Index, a]; }));
  const forms = new Map([.../<SkillTree>([\s\S]*?)<\/SkillTree>/.exec(read('FormulaData.xml'))[1].matchAll(/ID="(\d+)" Data="([^"]*)"/g)].map(m => { if (/[^\d+\-*/().%d^\s]/.test(m[2])) throw new Error('Fórmula da árvore não entendida: ' + m[1]); return [+m[1], new Function('n', `return ${m[2].replace(/%d/g, 'n').replace(/\^/g, '**')};`)]; }));
  const form = (id, n) => { const f = forms.get(id); if (!f) throw new Error('Falta a fórmula ' + id + ' da árvore'); return n > 0 ? Math.fround(f(n)) : 0; };
  // 3ª árvore: por classe, na ordem do arquivo. Fileira = (casa - 1) / 4 dentro de cada árvore de 36 casas, a mesma numeração do cliente.
  const three = Array.from({ length: 16 }, () => new Map()), text3 = read('Skills/SkillTreeData_3rd.xml'); for (const c of text3.matchAll(/<Class ID="(\d+)">([\s\S]*?)<\/Class>/g)) for (const t of c[2].matchAll(/<Tree Type="(\d)">([\s\S]*?)<\/Tree>/g)) for (const s of t[2].matchAll(/<Skill ([^>]*)\/>/g)) {
    const a = attrs(s[1]), d = list.get(a.MagicNumber); if (!d) throw new Error('Árvore: falta a habilidade ' + a.MagicNumber); three[BIT.indexOf(Math.log2(+c[1]))].set(a.MagicNumber, { id: a.MagicNumber, slot: a.Index, tree: +t[1], rank: d.Rank, cost: a.ReqMinPoint, max: a.MaxPoint, parents: [a.ParentSkill1, a.ParentSkill2].filter(n => n > 0), type: a.ValueType, name: d.Name, icon: d.IconNumber, active: d.UseType === 4, brand: d.UseType === 4 ? d.Brand : 0, form: d.Damage, group: d.Group, def: d });
  }
  const four = Array.from({ length: 16 }, () => []), text4 = read('Skills/SkillTreeData_4th.xml'); for (const c of text4.matchAll(/<Class ID="(\d+)"[^>]*>([\s\S]*?)<\/Class>/g)) { const cls = FOUR.indexOf(+c[1]); for (const s of c[2].matchAll(/<Skill ([^>]*)\/>/g)) { const a = attrs(s[1]), d = list.get(a.Index); if (a.Index < 0) continue; if (!d) throw new Error('4ª árvore: falta a habilidade ' + a.Index); four[cls].push({ id: a.Index, line: a.Line, group: a.Group, ui: a.UIGroup, type: a.Type, form: a.FormulaID, links: [1, 2, 3, 4, 5].map(i => a['LinkSlot' + i]).filter(n => n >= 0), cost: a.ReqMinPoint, max: a.MaxPoint, open: a.ActivateNextSlotPoint, parents: [1, 2, 3].map(i => [a['ParentSkill' + i], a['NeedPoint' + i]]).filter(([n]) => n > 0), name: d.Name, icon: d.IconNumber, use: d.UseType, brand: d.UseType === 8 ? d.Brand : 0, def: d }); } }
  const sides = Array.from({ length: 16 }, () => []); for (const c of read('Skills/SkillTreeSideOption_4th.xml').matchAll(/<Class ID="(\d+)"[^>]*>([\s\S]*?)<\/Class>/g)) for (const s of c[2].matchAll(/<Skill ([^>]*)\/>/g)) { const a = attrs(s[1]), d = list.get(a.SkillIndex); sides[FOUR.indexOf(+c[1])].push({ id: a.SkillIndex, table: a.TableCondition, slot: a.SlotNumber, need: [a.PointCondition1, a.PointCondition2, a.PointCondition3], cost: [a.NeedPoint1, a.NeedPoint2, a.NeedPoint3], max: [a.MaxPoint1, a.MaxPoint2, a.MaxPoint3], ends: [a.EndPoint1, a.EndPoint2], forms: [a.FormulaID1, a.FormulaID2], name: d?.Name ?? '', icon: d?.IconNumber ?? 0 }); }
  if (three.some(m => !m.size) || four.some(l => !l.length) || sides.some(l => l.length !== 8)) throw new Error('Árvores de habilidade incompletas');

  const lv3 = (c, n) => c.m3?.[n] ?? 0, lv4 = (c, g, line) => c.m4?.[g + ':' + line] ?? 0, side = (c, t, s) => c.m4s?.[t + ':' + s] ?? 0, node3 = (c, n) => three[c.cls].get(n);
  const val = (c, n) => { const d = node3(c, n), l = lv3(c, n); return d && l ? form(d.form, l) : 0; };
  const sideValue = (s, l) => form(l <= s.ends[0] || l > s.ends[1] ? s.forms[0] : s.forms[1], l);
  const master = c => evoOf(c) >= 3 && c.level >= 400;
  // Conhece a magia de base? A de nascença, a da arma ou a aprendida valem; have é a lista de skills.known.
  function check3(c, n, have) {
    const d = node3(c, n); if (!master(c)) return 'Só para quem é mestre: 3ª classe e nível 400.'; if (!d) return 'Esta habilidade não é da sua classe.'; const to = lv3(c, n) + d.cost; if (to > d.max) return 'Esta habilidade já está no máximo.'; if ((c.tree3 ?? 0) < d.cost) return d.cost > 1 ? `Faltam pontos mestres: são ${d.cost}.` : 'Você não tem pontos mestres.';
    if (to !== 1 && lv3(c, n)) return ''; if (d.brand && !lv3(c, d.brand) && !have.includes(d.brand)) return `É preciso ter ${node3(c, d.brand)?.name ?? list.get(d.brand)?.Name ?? 'a magia de base'}.`;
    const weak = d.parents.find(p => lv3(c, p) < 10); if (weak) return `É preciso ter ${node3(c, weak)?.name ?? weak} no nível 10.`;
    if (d.rank > 1 && ![...three[c.cls].values()].some(o => o.tree === d.tree && o.rank === d.rank - 1 && lv3(c, o.id) >= 10)) return `É preciso ter uma habilidade da ${d.rank - 1}ª fileira no nível 10.`; return '';
  }
  function learn3(c, n, have) { const e = check3(c, n, have); if (e) return e; const d = node3(c, n); (c.m3 ??= {})[n] = lv3(c, n) + d.cost; c.tree3 -= d.cost; return ''; }
  // 4ª árvore.
  const at4 = (c, g, line) => four[c.cls].find(d => d.group === g && d.line === line), has4 = (c, n) => Math.max(0, ...four[c.cls].filter(d => d.id === n).map(d => lv4(c, d.group, d.line)));
  const spent = (c, t) => four[c.cls].reduce((s, d) => s + ((t ? d.type > 2 : d.type < 3) ? lv4(c, d.group, d.line) : 0), 0), tier = (c, s) => { const n = spent(c, s.table); return s.need.findLastIndex(v => n >= v); };
  function check4(c, g, line) {
    const d = at4(c, g, line); if (!master(c) || evoOf(c) < 4) return 'Só para quem tem a 4ª classe.'; if (!d) return 'Esta habilidade não é da sua classe.'; const was = lv4(c, g, line); if (was + d.cost > d.max) return 'Esta habilidade já está no máximo.'; if ((c.tree4 ?? 0) < d.cost) return `Faltam pontos: são ${d.cost}.`; if (was) return '';
    if (d.use !== 7 && d.use !== 9) { const p = d.parents.find(([n, need]) => { const l = lv3(c, n) || has4(c, n) || ((c.skills ?? []).includes(n) ? 1 : 0); return !l || l < need; }); if (p) return `É preciso ter ${list.get(p[0])?.Name ?? p[0]}${p[1] > 1 ? ` no nível ${p[1]}` : ''}.`; }
    // As casas de tipo 4 pedem o mal da mesma magia no nível 10: está nas duas tabelas, mas no original só o cliente confere.
    if (d.type === 4) { const p = d.parents.find(([n, need]) => { const o = four[c.cls].find(v => v.group === g && v.id === n); return !o || lv4(c, g, o.line) < need; }); if (p) return `É preciso ter ${list.get(p[0])?.Name ?? p[0]} no nível ${p[1]}.`; }
    if (d.type !== 4 && d.type !== 1 && d.ui !== 1) { const up = four[c.cls].find(o => o.group === g && o.links.includes(line)); if (!up || lv4(c, g, up.line) < up.open) return up ? `É preciso ter ${up.name} no nível ${up.open}.` : 'Casa fechada.'; }
    if (d.type === 3 && four[c.cls].some(o => o.type === 3 && o.group === g && lv4(c, g, o.line))) return 'Só se escolhe uma destas por magia.'; return '';
  }
  function learn4(c, g, line) { const e = check4(c, g, line); if (e) return e; const d = at4(c, g, line); (c.m4 ??= {})[g + ':' + line] = lv4(c, g, line) + d.cost; c.tree4 -= d.cost; return ''; }
  function checkSide(c, t, slot) { const s = sides[c.cls].find(o => o.table === t && o.slot === slot); if (!master(c) || evoOf(c) < 4 || !s) return 'Só para quem tem a 4ª classe.'; const i = tier(c, s); if (i < 0) return `Abre com ${s.need[0]} pontos usados neste lado.`; if (side(c, t, slot) + s.cost[i] > s.max[i]) return i < 2 ? `O próximo nível abre com ${s.need[i + 1]} pontos usados neste lado.` : 'Esta opção já está no máximo.'; return (c.tree4 ?? 0) < s.cost[i] ? 'Você não tem pontos.' : ''; }
  function learnSide(c, t, slot) { const e = checkSide(c, t, slot); if (e) return e; const s = sides[c.cls].find(o => o.table === t && o.slot === slot), i = tier(c, s); (c.m4s ??= {})[t + ':' + slot] = side(c, t, slot) + s.cost[i]; c.tree4 -= s.cost[i]; return ''; }
  // Pontos de atributo dados pelas opções laterais e ainda não distribuídos.
  const free4 = c => sides[c.cls].reduce((n, s) => n + (STATS4.has(s.id) ? int(sideValue(s, side(c, s.table, s.slot))) : 0), 0) - Object.values(c.m4p ?? {}).reduce((a, b) => a + b, 0);
  const KEYS = ['str', 'agi', 'vit', 'ene', 'cmd']; function spread(c, l) { const n = l.map(v => Math.max(0, int(v) || 0)), sum = n.reduce((a, b) => a + b, 0); if (!sum || n.length > 5 || (n[4] && c.cls !== 4)) return 'Distribuição inválida.'; if (sum > free4(c)) return 'Não há tantos pontos.'; c.m4p ??= {}; n.forEach((v, i) => { if (v) c.m4p[KEYS[i]] = (c.m4p[KEYS[i]] ?? 0) + v; }); return ''; }

  // Soma de tudo o que não depende da arma. A conta fica guardada até a ficha mudar.
  const memo = new WeakMap(), cards = loadCards(dataDir);
  const both = new WeakMap(), rode = new WeakMap(), sum = c => { const a = worn(c), b = api.muuns ? api.muuns.join(api.mounts?.sum(c) ?? null, c) : api.mounts?.sum(c); if (!b) return a; if (!a) return b; const old = rode.get(b); if (old?.a === a) return old.t; const t = { ...a }; for (const k in b) t[k] = Array.isArray(b[k]) && Array.isArray(t[k]) ? [...t[k], ...b[k]] : typeof b[k] === 'number' ? (t[k] ?? 0) + b[k] : b[k]; rode.set(b, { a, t }); return t; }, worn = c => { const a = own(c), b = api.gear?.sum(c, a); if (!b) return a; if (!a) return b; const old = both.get(b); if (old?.a === a) return old.t; const t = { ...a }; for (const k in b) t[k] = typeof b[k] === 'number' ? (t[k] ?? 0) + b[k] : b[k]; both.set(b, { a, t }); return t; }; // árvores, cartas e itens (gear.mjs)
  function own(c) {
    const five = cards.gifts(c); if (!c.m3 && !c.m4s && !five) return null; const key = JSON.stringify([c.cls, c.m3, c.m4s, c.m4p, five]), ref = c.m3 ?? c.m4s ?? c.deck, old = memo.get(ref); if (old?.key === key) return old.t;
    const t = { armed: [] }, add = (k, v) => { t[k] = (t[k] ?? 0) + v; }; for (const n in c.m3 ?? {}) { const d = node3(c, +n); if (!d || d.active) continue; const v = form(d.form, c.m3[n]); if (ARMED[n]) t.armed.push([...ARMED[n], v]); else if (FIELD.has(+n)) add(FIELD.get(+n), v); }
    for (const s of sides[c.cls]) { const l = side(c, s.table, s.slot); if (!l || STATS4.has(s.id)) continue; const v = int(sideValue(s, l)); if (s.id === 1137) add('life4', v); else if (s.id === 1139) add('perfect', v); else if (s.id === 1140) add('wing4Def', v); else if (s.id === 1141) add('flat', v); else if (s.id === 1142) add('magMin', v), add('magMax', v); else if (s.id === 1146) add('min', v), add('max', v), add('magMin', v), add('magMax', v); else if (s.id === 1157) add('magMin', v), add('magMax', v), add('curse', v); else if (s.id === 1145 || s.id >= 1193 && s.id <= 1195) add('wing4Atk', v); else if (s.id === 1144) add('skill', v); else throw new Error('Opção lateral sem conta: ' + s.id); }
    for (const k in c.m4p ?? {}) add(k, c.m4p[k]); for (const k in five ?? {}) if (k === 'ail') t.ail = five.ail; else if (five[k]) add(k, five[k]); memo.set(ref, { key, t }); return t;
  }
  // Atributos com o que as árvores somam.
  const grown = c => { if (c.risen) return c; const t = sum(c); return t && KEYS.some(k => t[k]) ? { ...c, risen: true, ...Object.fromEntries(KEYS.map(k => [k, (c[k] ?? 0) + int(t[k] ?? 0)])) } : c; };
  // Vida e mana máximas com as árvores, sem as ajudas. gift: vida e mana que cada ponto de atributo dá, por classe (posto por combat.mjs).
  const api = { gift: null, gear: null }, top = c => { const t = sum(c), g = api.gift[c.cls]; return t ? { life: c.life + int((t.life ?? 0) + (t.life4 ?? 0) + int(t.vit ?? 0) * g.perVit), mana: c.mana + int((t.mana ?? 0) + int(t.ene ?? 0) * g.perEne) } : { life: c.life, mana: c.mana }; };
  // Bônus das armas vestidas. worn: itens das duas mãos já conferidos.
  function hands(c, right, left) { const t = sum(c), o = { d: [0, 0], p: 0, m: 0, c: 0, s: 0, g: 0, b: 0, x: 0 }; if (!t) return o; const k = [kind(right), kind(left)]; for (const [w, f, hand, v] of (t.armed ?? []).map(a => a.length === 4 ? a : [a[0], a[1], undefined, a[2]])) for (const i of f === 'd' ? [0, 1] : [k.indexOf(w)]) { if (i < 0 || k[i] !== w || (hand !== undefined && hand !== i)) continue; if (f === 'd') o.d[i] += w === 'short' && i ? v * .5 : v; else o[f] += v; } return o; }

  // Magia melhorada: a mais forte aprendida da cadeia de cada magia de base. chain: do fim para o começo.
  const chains = three.map((m, cls) => { const root = n => { let d = m.get(n); while (d?.brand && m.has(d.brand)) d = m.get(d.brand); return d?.brand || d?.id; }, out = new Map(); for (const d of m.values()) if (d.active) { const r = root(d.id); out.has(r) || out.set(r, []); out.get(r).push(d); } for (const d of four[cls]) if (d.use === 8 && d.brand) { const r = m.has(d.brand) ? root(d.brand) : d.brand; out.has(r) || out.set(r, []); out.get(r).push(d); } return out; });
  function best(c, base) {
    const l = chains[c.cls].get(base); if (!l || (!c.m3 && !c.m4)) return null; let top = null, first = null, magic4 = null; const depth = d => { let n = 0, x = d; while (x?.brand && node3(c, x.brand)) { x = node3(c, x.brand); n++; } return n; };
    for (const d of l) if (d.group !== undefined && d.line !== undefined) { if (lv4(c, d.group, d.line)) magic4 = d; } else if (lv3(c, d.id)) { if (!top || depth(d) > depth(top)) top = d; if (!first || depth(d) < depth(first)) first = d; }
    return top || magic4 ? { top: magic4 ?? top, three: top, first, four: magic4 } : null;
  }
  const gain4 = (c, g, n) => { const d = four[c.cls].find(o => o.group === g && o.id === n && lv4(c, g, o.line)); return d ? form(d.form, lv4(c, g, d.line)) : 0; };
  // Magia da 5ª classe: usa as melhorias da magia da 4ª que a carta exige. value(n): força da melhoria n.
  function fifth(c, base) { const s = cards.spell(c.cls, base), f = s && four[c.cls].find(d => d.id === s.need && lv4(c, d.group, d.line)); return f ? { ...s, four: f, value: n => gain4(c, f.group, n), add: cards.power(c, base) } : null; }
  const SILENT = new Set([520, 339, 564, 690]);
  // O que as árvores somam a uma magia: dano, % de dano, tempo de recarga e as melhorias da 4ª.
  function boost(c, base) {
    const b = best(c, base); if (!b) return null; const { three: t, first, four: f } = b, g = n => f ? gain4(c, f.group, n) : 0; let pay = null; for (let d = t, i = 0; d && i < 3 && !pay; d = node3(c, d.brand), i++) if (d.type > 0 && !SILENT.has(d.id)) pay = d; // GetSkillAttackDamage: a primeira que tem valor, da mais nova para a base
    return { ...b, id: b.top.id, name: b.top.name, icon: b.top.icon, add: (pay ? form(pay.form, lv3(c, pay.id)) : 0) + (f ? form(f.form, lv4(c, f.group, f.line)) : 0), pct: g(1020) + g(1021), curse: g(1156), flat: g(1001), value: g, more: g(1002) ? 1 : g(1003) ? 2 : g(1004) ? 3 : 0 };
  }
  // Magias que nascem na própria árvore: a da 3ª classe já aprendida e as três da 4ª.
  const born = c => c.m3 || c.m4 ? [...three[c.cls].values()].filter(d => d.active && !d.brand && lv3(c, d.id)).map(d => d.id).concat([1125, 1126, 1127].filter(n => has4(c, n)), cards.known(c, n => has4(c, n)).map(s => s.skill)) : [], isBorn = (c, n) => three[c.cls].get(n)?.active && !three[c.cls].get(n).brand;
  // Dados para as telas.
  const card = (c, have) => ({ k: 'tree', n: 3, points: c.tree3 ?? 0, l: [...three[c.cls].values()].map(d => { const l = lv3(c, d.id); return [d.slot, d.id, l, d.max, d.cost, l ? +form(d.form, l).toFixed(2) : 0, l + d.cost <= d.max ? +form(d.form, l + d.cost).toFixed(2) : 0, check3(c, d.id, have)]; }) });
  const card4 = c => ({ k: 'tree', n: 4, points: c.tree4 ?? 0, free: free4(c), given: KEYS.map(k => c.m4p?.[k] ?? 0), used: [spent(c, 0), spent(c, 1)], l: four[c.cls].map(d => { const l = lv4(c, d.group, d.line); return [d.group, d.line, d.id, l, d.max, d.cost, l ? +form(d.form, l).toFixed(2) : 0, l + d.cost <= d.max ? +form(d.form, l + d.cost).toFixed(2) : 0, check4(c, d.group, d.line)]; }), s: sides[c.cls].map(s => { const l = side(c, s.table, s.slot), i = Math.max(0, tier(c, s)); return [s.table, s.slot, s.id, l, s.max[i], s.cost[i], l ? +sideValue(s, l).toFixed(2) : 0, +sideValue(s, l + s.cost[i]).toFixed(2), checkSide(c, s.table, s.slot)]; }) });
  // Devolve os pontos: ResetMasterSkill (MasterLevelSkillTreeSystem.cpp:5810) e ResetTree (SkillTree4th.cpp:281). part: 0 é a 3ª árvore inteira; 1 a 3, só uma das três partes dela.
  const used = (c, n, part = 0) => n === 3 ? Object.keys(c.m3 ?? {}).filter(k => c.m3[k] > 0 && (!part || three[c.cls].get(+k)?.tree === part - 1)) : [...Object.keys(c.m4 ?? {}).filter(k => c.m4[k] > 0), ...Object.keys(c.m4s ?? {}).filter(k => c.m4s[k] > 0)];
  function reset(c, n, part = 0) { if (n === 3) { for (const k of used(c, 3, part)) { c.tree3 = (c.tree3 ?? 0) + c.m3[k]; delete c.m3[k]; } } else { c.tree4 = (c.tree4 ?? 0) + Object.values(c.m4 ?? {}).reduce((a, b) => a + b, 0) + Object.values(c.m4s ?? {}).reduce((a, b) => a + b, 0); c.m4 = {}; c.m4s = {}; c.m4p = {}; } }
  // O que a tela precisa saber uma vez por classe: casas, nomes, ícones, setas e textos traduzidos do cliente (tools/tree.mjs).
  const words = JSON.parse(fs.readFileSync(new URL('./tree-text.json', import.meta.url), 'utf8')), wide = n => { const d = list.get(n); return d?.Name ?? ''; };
  const pages = c => ({ k: 'treebook', cls: c.cls, arrows: words.arrows[c.cls], three: [...three[c.cls].values()].map(d => [d.slot, d.id, d.name, d.icon, words.three[d.id] ?? '', d.rank, d.tree, d.parents.map(wide), d.brand ? wide(d.brand) : '']), four: four[c.cls].map(d => [d.group, d.line, d.id, d.name, d.icon, words.four[d.id] ?? '', d.ui, d.type, d.links, d.open]), sides: sides[c.cls].map(s => [s.table, s.slot, s.id, s.name, words.four[s.id] ?? '', s.need, s.max, STATS4.has(s.id) ? 1 : 0]) });
  // Opção lateral de atributos: na tela do cliente a pessoa aprende os níveis e distribui os pontos de uma vez. Ou vale tudo, ou nada.
  function learnStat(c, t, slot, l) {
    const s = sides[c.cls].find(o => o.table === t && o.slot === slot), n = Array.isArray(l) ? l.map(v => Math.max(0, int(v) || 0)) : [], sum = n.reduce((a, b) => a + b, 0); if (!s || !STATS4.has(s.id) || !sum) return 'Distribuição inválida.'; const was = structuredClone([c.m4s ?? {}, c.m4p ?? {}, c.tree4 ?? 0]); let e = '';
    for (let i = 0; i < 40 && !e && free4(c) < sum; i++) e = learnSide(c, t, slot); e ||= spread(c, n); if (e) [c.m4s, c.m4p, c.tree4] = was; return e;
  }
  return Object.assign(api, { cards, fifth, pages, learnStat, top, three, four, sides, list, learn3, learn4, learnSide, spread, free4, sum, grown, hands, best, boost, born, isBorn, val, gain4, has4, card, card4, used, reset, master, form, kind });
}
