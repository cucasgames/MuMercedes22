// Loja do Moss: a tela MBoxShop do cliente. Textos de Text.bmd 5207 a 5215; preço, chance e prêmio são do servidor.
import { describe } from './inventory.js'; import { screen } from './screen.js';
const CELL = 26, money = n => n.toLocaleString('pt-BR');
export function mossShop({ cli, S, system, bag }) {
  let list = [], cur = 0, prize = null, goods = null, tip = null, sum = ''; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const win = screen({ S, file: 'MBoxShop', id: null, z: 977.7, align: 0, ready(w) { w.send('initFixedTextObj', { WindowTitle: 'Loja das Caixas Milagrosas', BoxListTitle: 'Escolha a caixa', SourceTitle: 'Preço', ExpectationTitle: 'Conteúdo (4 principais)', ResultTitle: 'Item ganho', StartButton: 'Abrir caixa', NeedZenLabel: 'Preço de cada', HaveZenLabel: 'Você tem' }); w.send('SetDescText', { Desc1: '*Podem sair itens além destes.', Desc2: '' }); goods = S.blank(w.at('mcMBoxShop'), 'itens', 5000); goods.o.hitTestDisable = true; } });
  const hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods); }, wipe = () => { hint(null); for (const e of icons.values()) e.node.drop(); icons.clear(); };
  const have = i => Object.entries(bag.items ?? {}).reduce((s, [k, it]) => s + (+k >= 12 && it.id === i ? it.stack > 1 ? Math.max(1, it.dur) : 1 : 0), 0);
  function put(key, at, it, n) {
    const c = win.at(`mcMBoxShop.${at}`); if (!c || !it) return; const m = c.world(), h = goods.world(), o = c.o, a = [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], o._width * m[0] / h[0] / (o._xscale / 100 || 1), o._height * m[3] / h[3] / (o._yscale / 100 || 1)];
    const e = bag.make(goods, key, n, it, [0, 0, it.w * CELL, it.h * CELL]), k = Math.min(1.25, (a[2] - 6) / it.w / CELL, (a[3] - 6) / it.h / CELL), d = e.node; e.shown = it; e.r = a; d.sx = d.sy = k; d.x = a[0] + (a[2] - it.w * CELL * k) / 2; d.y = a[1] + (a[3] - it.h * CELL * k) / 2; d.fit(); icons.set(key, e);
  }
  function draw() { if (!win.on || !list[cur]) return; wipe(); const b = list[cur]; sum = ''; b.need.forEach((o, i) => put('s' + i, `SourceSlot${i}`, o.it, i + 1)); b.show.forEach((it, i) => put('e' + i, `ExpectationSlot${i}`, it, i + 5)); put('r', 'ResultSlot', prize, 9); prices(); }
  function prices() { const b = list[cur], now = b.zen ? `${bag.zen}` : b.need.map(o => have(o.id)).join(); if (now === sum) return; sum = now; if (b.zen) win.send('SetZenText', `${money(b.zen)} zen`, `${money(bag.zen)} zen`); else b.need.forEach((o, i) => win.send('SetSourceSlotText', `${have(o.id)} / ${o.n}`, i)); }
  function close(tell = true) { if (!win.on) return false; wipe(); win.send('ClosingProcess'); win.show(false); if (tell) ask({ k: 'mossbye' }); return true; }
  const under = () => { const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return [...icons.values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null; };
  return {
    win, icons, get open() { return win.on; }, get list() { return list; }, get cur() { return cur; }, get prize() { return prize; }, close: () => close(), hide: () => close(false), buy: () => { if (list[cur]) ask({ k: 'moss', n: list[cur].n }); },
    packet(d) {
      if (d.k === 'moss') { list = d.l; cur = 0; prize = null; win.open().then(() => { bag.toggle(true); win.send('OpeningProcess', list.map((b, i) => ({ Name: b.name, BoxType: i, SourceDataCount: b.zen ? 1 : b.need.length, arrSourceType: [0, 1, 2].map(k => ({ SourceType: b.zen ? k ? -2 : -1 : b.need[k]?.id ?? -2 })) }))); draw(); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; }
      if (d.k === 'mossgot') { if (d.ok) prize = d.it; if (win.on) { win.send('ReceivePacket', d.ok); draw(); } return true; } if (d.k === 'mossbye') { close(false); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return win.born(a[0]); if (name === 'SetSlotSize' || name === 'SetSlotPos') return win.on; if (!win.on) return false;
      if (name === 'BoxScrollListChange') { cur = Number(a[0]); prize = null; draw(); return true; } if (name === 'ClickStart') { this.buy(); return true; } if (name === 'CloseWindow' && win.inside()) { close(); return true; } return false;
    },
    tick() { if (!win.on) return; if (win.fit()) draw(); else if (list[cur]) prices(); hint(bag.held ? null : under()); },
  };
}
