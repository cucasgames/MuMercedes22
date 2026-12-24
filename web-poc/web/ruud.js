// Loja de Ruud: a tela RuudShopFrame do cliente, quatro ofertas por página. A lista e a compra são do servidor.
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const PAGE = 4, CELL = 26, money = n => n.toLocaleString('pt-BR');
// O nome do item ocupa as duas linhas da oferta quando não cabe em uma.
const halves = s => { if (s.length <= 24) return ['', s]; const w = s.split(' '); let a = w.shift(); while (w.length > 1 && (a + ' ' + w[0]).length <= 18) a += ' ' + w.shift(); return [a, w.join(' ')]; };
export function ruudShop({ cli, S, system, bag, popup }) {
  let list = [], page = 0, tip = null, goods = null; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  // Título e texto: Text.bmd 4660 e 4661.
  const win = screen({ S, file: 'RuudShopFrame', id: null, z: 977.8, ready(w) { w.send('Initialize', 'Loja de Ruud', 'Comprar', 'Use Ruud para comprar itens dos conjuntos de maestria selados.', 1); goods = S.blank(w.at('mcRuudShopFrame'), 'itens', 5000); goods.o.hitTestDisable = true; } });
  const pages = () => Math.max(1, Math.ceil(list.length / PAGE)), hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods); };
  function area(i) { const c = win.at(`mcRuudShopFrame.mcShopList${i}.btnItemImage`); if (!c) return null; const m = c.world(), h = goods.world(), o = c.o; return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], o._width * m[0] / h[0] / (o._xscale / 100 || 1), o._height * m[3] / h[3] / (o._yscale / 100 || 1)]; }
  function wipe() { hint(null); for (const e of icons.values()) e.node.drop(); icons.clear(); }
  function draw() {
    if (!win.on) return; wipe(); win.send('SetMaxPage', pages()); win.send('SetCurrentPage', page);
    for (let i = 0; i < PAGE; i++) {
      const o = list[page * PAGE + i]; win.send('SetSaleList', i, ...halves(o?.name ?? ''), o ? o.ok ? money(o.price) : 'Em breve' : '', !!o); const a = o && area(i); if (!a) continue;
      const it = o.it, e = bag.make(goods, 'r' + o.key, i + 1, it, [0, 0, it.w * CELL, it.h * CELL]), k = Math.min(1.25, (a[2] - 6) / it.w / CELL, (a[3] - 6) / it.h / CELL), n = e.node; e.shown = it; e.r = a; n.sx = n.sy = k; n.x = a[0] + (a[2] - it.w * CELL * k) / 2; n.y = a[1] + (a[3] - it.h * CELL * k) / 2; n.fit(); icons.set(i, e);
    }
  }
  function flip(n) { const to = Math.max(0, Math.min(pages() - 1, page + n)); if (to !== page) { page = to; draw(); } }
  function buy(i) { const o = list[page * PAGE + i]; if (!o) return; if (!o.ok) return system('Ainda não funciona na versão web.'); if (bag.ruud < o.price) return system('Você não tem Ruud suficiente.'); question(popup(), 'Loja de Ruud', `${halves(o.name).filter(Boolean).join('\n')}\nComprar por ${money(o.price)} de Ruud?`, yes => { if (yes && win.on) ask({ k: 'ruudbuy', key: o.key }); }); }
  function close(tell = true) { if (!win.on) return false; wipe(); win.show(false); if (tell) ask({ k: 'ruudbye' }); return true; }
  const under = () => { const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return [...icons.values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null; };
  return {
    win, icons, flip, buy, get open() { return win.on; }, get page() { return page; }, get list() { return list; }, close: () => close(), hide: () => close(false),
    packet(d) { if (d.k === 'ruud') { list = d.l; page = 0; win.open().then(() => { bag.toggle(true); draw(); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; } if (d.k === 'ruudbye') { close(false); return true; } return false; },
    external(name, ...a) {
      if (name === 'UIInit') return win.born(a[0]); if (name === 'SetItem2DImagePos') return true; if (!win.on) return false;
      if (name === 'onClickbtnBuy') { buy(Number(a[0])); return true; } if (name === 'onOverItemImage') return true; if (/^onClick_?prev/i.test(name)) { flip(-1); return true; } if (/^onClick_?next/i.test(name)) { flip(1); return true; } if (name === 'CloseWindow' && win.inside()) { close(); return true; } return false;
    },
    tick() { if (!win.on) return; if (win.fit()) draw(); hint(bag.held ? null : under()); },
  };
}
