// Núcleo das asas da 5ª classe: WingCoreOption.xml e WingCoreSystem.cpp. A asa (ItemKindB 106) tem uma casa; o núcleo (13,182 a 13,191) entra e sai com o nível e as opções dele.
// No item: a asa guarda core { id, lv, o } e o núcleo solto guarda o (até duas opções extras). Só vale na asa vestida.
import fs from 'node:fs';
import path from 'node:path';
const id = (g, i) => g * 512 + i, W = (...l) => l.map(i => id(12, i)), WING = 7;
// IsCoreCompatible: em que asas cada núcleo serve.
const FITS = new Map([[182, W(180, 191, 192, 193)], [183, [...W(181, 186, 190), id(21, 5)]], [184, W(182, 188)], [185, W(183, 184, 191)], [186, [...W(185, 187, 189), id(21, 5)]], [187, W(182, 188, 198)], [188, W(185, 187, 189)], [189, W(181, 183, 186, 190, 193)], [190, W(180, 184, 192, 193)], [191, W(188, 198)]].map(([k, l]) => [id(13, k), new Set(l)]));
export const TEXT = { 11: 'Ataque elemental +', 12: 'Defesa elemental +', 13: 'Acerto elemental +', 14: 'Esquiva elemental +', 15: 'Ataque elemental (II) +', 16: 'Defesa elemental (II) +', 17: 'Acerto elemental (II) +', 18: 'Esquiva elemental (II) +', 19: 'Dano extra Nuke +', 20: 'Dano extra Bolt +', 21: 'Dano extra de área +', 22: 'Dano extra recebido -', 23: 'Dano, magia e maldição da asa +' };
export function loadCores(dataDir, { items, formula }) {
  const text = fs.readFileSync(path.join(dataDir, 'Items/WingCoreOption.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), rows = tag => [...text.matchAll(new RegExp(`<${tag} ([^>]*)>`, 'g'))].map(m => Object.fromEntries([...m[1].matchAll(/(\w+)="([^"]*)"/g)].map(a => [a[1], a[2]])));
  const counts = rows('Option').filter(o => o.Count).map(o => [+o.Count, +o.Rate]), list = rows('Core').map(c => id(+c.ItemCat, +c.ItemIndex)), rules = new Map(rows('Core').map(c => [id(+c.ItemCat, +c.ItemIndex), { n: +c.OptionIndex, formula: +c.FormulaID }])), options = rows('Option').filter(o => o.CoreType === '1').map(o => ({ n: +o.Index, v: +o.Value, rate: +o.Rate })), value = new Map(options.map(o => [o.n, o.v]));
  const steps = rows('Upgrade').map(u => ({ zen: +u.ReqMoney, item: id(+u.ReqItemCat, +u.ReqItemIndex), n: +u.ReqItemCount, rate: +u.SuccessRate })), roll = n => Math.floor(Math.random() * n), int = Math.trunc;
  if (list.some(i => !FITS.has(i) || !items.defs.has(i)) || steps.length !== 15) throw new Error('WingCoreOption.xml fora do esperado');
  const isCore = it => !!it && rules.has(it.id), isWing = it => !!it && items.defs.get(it.id)?.kb === 106;
  // RollCoreOptions: quantas, depois cada uma pela taxa dela, na ordem do arquivo, sem repetir.
  function extras() { let r = roll(1e6) + 1, n = 0; for (const [k, rate] of counts) { if (r <= rate) { n = k; break; } r -= rate; } const out = []; for (let k = 0; k < n; k++) for (let t = 0; t < 1000; t++) { const o = options.find(o => roll(1e6) + 1 <= o.rate && out[0] !== o.n); if (o) { out.push(o.n); break; } } return out; }
  const birth = (i = list[roll(list.length)]) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, o: extras() });
  const wingUp = (i, lv) => int(formula('WingCore', rules.get(i).formula, lv)), worn = c => { const w = c.items?.[WING]; return isWing(w) && w.dur > 0 ? w : null; };
  // Soma de cada opção do núcleo da asa vestida: GetOption.
  function sum(c) { const w = worn(c)?.core, out = {}; if (!w) return out; out[rules.get(w.id).n] = wingUp(w.id, w.lv); for (const n of w.o) out[n] = (out[n] ?? 0) + (value.get(n) ?? 0); return out; }
  const lines = (i, lv, o) => [['a', TEXT[rules.get(i).n] + wingUp(i, lv)], ...o.map(n => ['r', TEXT[n] + value.get(n)])];
  const tips = it => isCore(it) ? lines(it.id, it.lv, it.o ?? []) : isWing(it) ? it.core ? [['y', `${items.defs.get(it.core.id).name} +${it.core.lv}`], ...lines(it.core.id, it.core.lv, it.core.o)] : [['o', 'Casa do núcleo: vazia']] : [];
  const refuse = (core, wing, at) => at === WING ? 'O núcleo só entra e sai com a asa na mochila. Tire a asa do corpo primeiro.' : !isCore(core) || !isWing(wing) ? 'Este núcleo não serve neste item.' : wing.core ? 'Esta asa já tem um núcleo.' : !FITS.get(core.id).has(wing.id) ? 'Este núcleo não serve nesta asa. Confira qual asa da 5ª classe o aceita.' : '';
  return {
    list, steps, options, isCore, isWing, birth, sum, tips, refuse, worn, fix: c => worn(c) ? int(formula('WingCore', 1, worn(c).lv)) : 0,
    put(p, from, to) { const l = p.char.items, why = refuse(l[from], l[to], to); if (why) return why; const { id: i, lv, o = [] } = l[from]; l[to].core = { id: i, lv, o }; delete l[from]; return ''; },
    pull(p, at) { const l = p.char.items, w = l[at]; if (at === WING) return refuse(null, w, at); if (!w?.core) return 'Esta asa não tem núcleo.'; const { id: i, lv, o } = w.core; if (items.put(p.char, { id: i, lv, skill: 0, luck: 0, opt: 0, dur: 1, o }) < 0) return 'Não há espaço na mochila para o núcleo.'; delete w.core; return ''; },
  };
}
