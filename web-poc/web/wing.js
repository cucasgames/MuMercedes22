// Núcleo da asa da 5ª classe: a tela SlottedWingInfo do cliente. Só mostra a asa que está na mochila; o servidor decide se o núcleo entra ou sai (textos 6301 a 6409).
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const CELL = 26, C = { a: '#7FB2FF', s: '#19FF7F', o: '#8C8C8C', y: '#FFCC19', r: '#CC7FFF' }, html = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
export const isWing5 = it => it?.kb === 106, isCore = it => !!it && it.id >= 13 * 512 + 182 && it.id <= 13 * 512 + 191;
export function wing5({ cli, S, system, bag, popup, busy }) {
  let look = null, goods = null, tip = null; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const w = screen({ S, file: 'SlottedWingInfo', id: null, z: 977.5, ready(w) { w.send('SetFixedText', { tfTitle: 'Asa da 5ª classe', tfOptionTitle: 'Informações do núcleo' }); goods = S.blank(w.at('mcSlottedWingInfo'), 'itens', 5000); goods.o.hitTestDisable = true; } });
  const seen = () => look === null ? null : bag.bag[look], hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods); };
  const wipe = () => { for (const e of icons.values()) e.node.drop(); icons.clear(); };
  function cells() {
    const it = seen(); if (!w.on || !it) return; const keep = new Set(); for (const [name, o] of [['wingSlot', it], ['coreSlot0', it.core?.view]]) {
      const c = o && w.at('mcSlottedWingInfo.' + name); if (!c) continue; const m = c.world(), h = goods.world(), a = [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], CELL * m[0] / h[0], CELL * m[3] / h[3]], key = [name, o.id, o.lv].join(); keep.add(key);
      let e = icons.get(key); if (!e) icons.set(key, e = bag.make(goods, 'n' + key, icons.size + 1, { ...o, dur: 1 }, [0, 0, o.w * CELL, o.h * CELL])); const k = Math.min(1.25, (a[2] - 6) / Math.max(o.w, o.h) / CELL), n = e.node; Object.assign(e, { shown: o, r: a, name }); n.sx = n.sy = k; n.x = a[0] + (a[2] - o.w * CELL * k) / 2; n.y = a[1] + (a[3] - o.h * CELL * k) / 2; n.fit();
    } for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); }
  }
  function show() { const it = seen(); if (!isWing5(it)) return hide(); const v = it.core?.view; w.send('SetSlotState', 0, v ? 1 : 0); w.send('SetOptionText', v ? `<font color='#FFCC19'>${html(v.name)} +${v.lv}</font><br>` + (it.core.lines ?? []).map(([c, t]) => `<font color='${C[c] ?? '#FFFFFF'}'>${html(t)}</font><br>`).join('') + `<br><font color='${C.o}'>Clique com o botão direito no núcleo para tirar.</font>` : `<font color='${C.o}'>A casa está vazia. Arraste um núcleo da mochila para cá.</font>`); cells(); }
  function hide() { if (!w.on) return false; hint(null); w.show(false); wipe(); look = null; return true; }
  const blocked = () => busy() ? (system('Não se mexe no núcleo com o Goblin, a loja, a troca ou o baú abertos.'), true) : false;
  function insert(from, to) { if (blocked()) return; cli.m._poc_item(from, to); }
  function remove() { if (blocked()) return; const at = look; question(popup(), 'Tirar núcleo', 'Tirar o núcleo desta asa?', yes => { if (yes) ask({ k: 'core', at }); }); }
  return {
    w, icons, insert, remove, get seeing() { return look; }, close: hide, hide, async view(p) { if (!isWing5(bag.bag[p])) return; look = p; await w.open(); bag.toggle(true); show(); }, changed() { if (w.on) show(); },
    external(name, ...a) {
      if (name === 'UIInit') return w.born(a[0]); if (!w.on || !w.inside()) return false; if (name === 'CloseWindow') return hide();
      const m = /requestItemSlot(\w+)$/.exec(name); if (!m) return false; const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3], e = [...icons.values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null;
      if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') hint(bag.held ? null : e); else if (bag.held) { const p = bag.held.from; bag.release(); if (isCore(bag.bag[p])) insert(p, look); } else if (m[1] === 'ClickR' && e?.name === 'coreSlot0') remove(); return true;
    },
    tick() { if (!w.on) return; if (!bag.open) hide(); else if (w.fit()) cells(); },
  };
}
