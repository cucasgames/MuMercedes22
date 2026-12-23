// Brincos: EarringAttribute.xml e EarringAttribute.cpp. Casas 237 (link 2) e 238 (link 1). Cada brinco tem de 1 a 5 opções da lista dele; os dois da mesma edição somam mais.
// No item: ear [[opção, posição na tabela da edição]]. Subir de nível: EarringLevelUp de PentagramMixNeedSource.xml.
import fs from 'node:fs';
import path from 'node:path';
import { fitsClass, total } from '../web/rules.js';
const id = (g, i) => g * 512 + i, int = Math.trunc;
export const STONE = id(13, 510), EARS = [237, 238];
const TEXT = { 9: 'Velocidade de ataque +', 11: 'Vida máxima +', 12: 'Mana máxima +', 14: 'Recuperação de AG +', 15: 'Chance de dano crítico, em %: +', 16: 'Dano crítico +', 17: 'Chance de dano excelente, em %: +', 18: 'Dano excelente +', 19: 'Dano das magias +', 20: 'Chance de dano dobrado, em %: +', 21: 'Chance de ignorar a defesa, em %: +', 23: 'Dano +', 24: 'Todos os atributos +', 28: 'Dano e magia +', 29: 'Dano excelente +', 30: 'Dano crítico +', 31: 'Dano +' };
export const GIVES = { 9: 'pace', 11: 'life', 12: 'mana', 14: 'agBack', 15: 'crit', 16: 'critDmg', 17: 'exc', 18: 'excDmg', 19: 'skill', 20: 'double', 21: 'ignore', 29: 'excDmg', 30: 'critDmg' };
export function loadEarrings(dataDir, { items, formula }) {
  const read = f => fs.readFileSync(path.join(dataDir, 'Items', f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), rows = (t, tag) => [...t.matchAll(new RegExp(`<${tag} ([^>]*)>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], +a[2]])));
  const x = read('EarringAttribute.xml'), rates = new Map(rows(x, 'Edition').map(e => [e.ID, [1, 2, 3, 4, 5].map(i => e['OptionRate' + i])])), kinds = new Map(rows(x, 'Option').filter(o => o.LinkID).map(o => [id(o.ItemCat, o.ItemIndex), { link: o.LinkID, edition: o.Edition, list: [1, 2, 3, 4, 5].map(i => [o['Index' + i], o['ValueIdx' + i], o['Rate' + i]]).filter(o => o[0] !== -1 && o[1] !== -1 && o[2] > 0) }]));
  const pairs = rows(x, 'Link').map(l => ({ a: l.ID1, b: l.ID2, list: [1, 2, 3].map(i => [l['OptIdx' + i], l['OptValIdx' + i]]).filter(o => o[0] >= 0 && o[1] >= 0) })), table = new Map(rows(x, 'OptionSet').map(o => [o.Edition + ':' + o.Index, o.Value]));
  const up = /<EarringLevelUp>([\s\S]*?)<\/EarringLevelUp>/.exec(read('Pentagrams/PentagramMixNeedSource.xml'))[1], steps = rows(up, 'Mix').map(m => ({ lv: m.ReqLevel, item: id(m.ItemCat1, m.ItemIndex1), n: m.ItemCount1, rate: m.SuccessRate / 10000, zen: m.ReqMoney }));
  if (steps.length !== 15 || steps.some((s, i) => s.lv !== i) || [...kinds].some(([i, k]) => !items.defs.has(i) || !rates.has(k.edition) || k.list.some(o => !TEXT[o[0]]))) throw new Error('EarringAttribute.xml fora do esperado');
  const is = it => !!it && kinds.has(it.id), value = (o, i, lv, ed) => { const v = table.get(ed + ':' + i) ?? 0; return o >= 28 && o <= 31 ? int(formula('Earrings', v, lv)) : v; };
  // AddOptions e MakeRandomOptions: quantas pela tabela da edição, sem repetir.
  function draw(i, roll, n) { const k = kinds.get(i); if (n === undefined) { const r = roll(100) + 1; let s = 0; n = rates.get(k.edition).findIndex(v => r <= (s += v)) + 1; } const out = []; n = Math.min(n, k.list.length); for (let t = 0; t < 1e5 && out.length < n; t++) { const o = k.list[roll(k.list.length)]; if (out.includes(o) || roll(10000) + 1 >= o[2]) continue; out.push(o); } return out.map(o => [o[0], o[1]]); }
  const upgrade = (i, roll, had, top) => had < 3 || top <= 0 ? draw(i, roll) : draw(i, roll, 2 + roll(Math.max(2, top) - 1));
  const own = it => { const k = kinds.get(it.id); return (it.ear ?? []).filter(o => k.list.some(l => l[0] === o[0] && l[1] === o[1])).map(([o, i]) => [o, value(o, i, it.lv, k.edition)]).filter(o => o[1] > 0); };
  const worn = c => EARS.map(p => { const it = c.items?.[p]; return is(it) && it.dur > 0 && fitsClass(items.defs.get(it.id), c) && total(c) >= items.base(it).req.level ? it : null; });
  // O par soma pela casa 238 (ID1) e pela 237 (ID2). As opções por fórmula usam o nível dos dois.
  function pair(c) { const [a, b] = EARS.map(p => c.items?.[p]); if (!is(a) || !is(b)) return []; const ka = kinds.get(a.id), kb = kinds.get(b.id), l = pairs.find(l => l.a === kb.link && l.b === ka.link); return l ? l.list.map(([o, i]) => [o, value(o, i, a.lv, ka.edition) + (o >= 28 && o <= 31 ? value(o, i, b.lv, ka.edition) : 0)]) : []; }
  const lines = c => [...worn(c).flatMap(it => it ? own(it) : []), ...pair(c)];
  const tips = (it, c) => { if (!is(it)) return []; const d = items.base(it).def, on = c && EARS.some(p => c.items?.[p] === it) ? pair(c) : []; return [['a', `Defesa elemental +${d}`], ...own(it).map(([o, v]) => ['a', TEXT[o] + v]), ...(on.length ? [['s', 'Par de brincos'], ...on.map(([o, v]) => ['a', TEXT[o] + v])] : [])]; };
  return { kinds, steps, is, draw, upgrade, own, worn, pair, lines, tips, value, guard: c => worn(c).reduce((n, it) => n + (it ? items.base(it).def : 0), 0) };
}
