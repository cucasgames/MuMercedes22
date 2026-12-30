// Kit do personagem novo, montado no painel da administração. Desligado, começa sem itens e sem zen, como no servidor original (StarterInventory.xml com Enable="0"; mochila vazia no DefaultClassType). O painel e as listas são NOSSOS.
// ajustes.json: kit = { on, zen, lists: { '-1': para todas as classes, 0..15: só para a classe } }; cada item é { id, lv, opt, luck, skill, n }.
import { BAG, bagEnd, fitsClass, refusal } from '../web/rules.js';
const id = (g, i) => g * 512 + i, whole = (n, a, b) => Number.isInteger(n) && n >= a && n <= b;
export const MOST = 20, ANY = -1;
// O que o painel oferece: equipamentos, asas, acessórios, poções, joias, orbes e pergaminhos. Itens de evento, pentagramas, muuns e núcleos ficam de fora, porque precisam de dados próprios.
const GOODS = new Set([...Array.from({ length: 11 }, (_, i) => id(14, i)), ...[13, 14, 16, 22, 31, 35, 36, 37, 38, 39, 40, 41, 42, 43, 44].map(i => id(14, i)), id(12, 15)]), MOUNTS = new Set([0, 1, 2, 3].map(i => id(13, i)));
export function loadStarter(site, items) {
  const { defs } = items, offered = d => !!d && (d.id < id(12, 0) ? d.part >= 0 && d.part <= 6 : d.part === 7 && d.id >> 9 === 12 || d.id >> 9 === 13 && [9, 10].includes(d.part) || MOUNTS.has(d.id) || GOODS.has(d.id) || !!items.teaches?.(d.id));
  const conf = () => ({ on: false, zen: 0, lists: {}, ...site.set.kit }), about = d => ({ id: d.id, name: d.name, lesson: items.lesson?.({ id: d.id, lv: 0 }) || undefined, code: `${d.id >> 9},${d.id & 511}`, held: !d.keep && !d.dump, gear: d.part >= 0 && !MOUNTS.has(d.id), art: d.skill > 0 && d.id < id(12, 0), pile: d.stack });
  const list = cls => (conf().lists[cls] ?? []).filter(o => offered(defs.get(o.id))).map(o => ({ ...o, ...about(defs.get(o.id)) }));
  // Procura pelo nome; com a classe escolhida, só o que ela pode usar.
  function find(q, cls) { q = q.toLowerCase(); const at = d => { const k = d.name.toLowerCase().indexOf(q); return k < 0 ? 99 : k; }; if (q.length < 2) return []; return [...defs.values()].filter(d => offered(d) && (items.named ? items.named(d, q) : d.name.toLowerCase().includes(q)) && (cls === ANY || !d.classes.some(c => c) || d.classes[cls] > 0)).sort((a, b) => at(a) - at(b) || a.id - b.id).slice(0, 40).map(about); }
  // Devolve a lista limpa, ou o motivo da recusa.
  function check(l) {
    if (!Array.isArray(l) || l.length > MOST) return `Até ${MOST} itens por lista.`; const out = [];
    for (const o of l) { const d = defs.get(o?.id); if (!offered(d)) return 'Este item não pode entrar no kit.'; const a = about(d); if (!whole(o.lv, 0, 15) || !whole(o.opt, 0, 7) || !whole(o.n, 1, 255)) return `${d.name}: nível de 0 a 15, opção de 0 a 28 e quantidade de 1 a 255.`; if (!a.pile && o.n > 10) return `${d.name}: até 10 por linha.`; out.push({ id: d.id, lv: a.gear ? o.lv : 0, opt: a.gear ? o.opt : 0, luck: a.gear && o.luck === true ? 1 : 0, skill: a.art && o.skill === true ? 1 : 0, n: o.n }); }
    return out;
  }
  // Veste o que a classe pode usar, sem conferir nível e atributos; o resto vai para a mochila, e o que não cabe não entra.
  function dress(c) {
    const k = conf(); c.items = {}; c.zen = k.on ? k.zen : 0; c.ruud = 0; if (!k.on) return; const strong = { ...c, str: 65535, agi: 65535, vit: 65535, ene: 65535, cmd: 65535, level: 400, ml: 1400 };
    for (const o of [...list(c.cls), ...list(ANY)]) { const d = defs.get(o.id), pile = d.stack > 1; for (let left = o.n; left > 0;) {
      const dur = pile ? Math.min(left, d.stack) : items.durability(d, o.lv), it = { id: o.id, lv: o.lv, skill: o.skill, luck: o.luck, opt: o.opt, dur }; left -= pile ? dur : 1; strong.items = c.items; const seen = items.bag(strong); seen[-1] = items.view(it);
      const at = d.part >= 0 && fitsClass(d, c) ? Array.from({ length: 12 }, (_, p) => p).find(p => !c.items[p] && !refusal(seen, -1, p, strong)) : undefined; if (at !== undefined) c.items[at] = it; else items.put(c, it);
    } }
  }
  return { offered, conf, list, find, check, dress };
}
