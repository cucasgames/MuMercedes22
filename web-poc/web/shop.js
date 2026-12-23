// Janela da loja: a tela GFx original NpcShop. Chamadas do main.exe em 0x0094F625 (títulos) e regras de compra e venda no servidor.
import { call, get, lift, path } from './avm1.js';
import { describe } from './inventory.js';
const COLS = 8, ROWS = 15, SIZE = COLS * ROWS, VACANT = 1, HELD = 3, ALIGN_RIGHT = 11, ID = 'g_mcNpcShop';

export async function shop({ cli, S, system, bag, popup }) {
  const win = S.blank(S.root, 'loja', 999), born = {}; born.wait = new Promise(r => { born.go = r; });
  let loading = false, frame = null, home = null, goods = null, data = null, tab = 0, size = '', cell = null, lit = null; const icons = new Map();
  const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift)), ask = (...b) => cli.withBytes(new Uint8Array(b), (p, n) => cli.m._poc_send(p, n));
  const inside = () => { if (!data || !cell) return false; const m = home.world(), x = (S.mouse[0] - m[4]) / m[0], y = (S.mouse[1] - m[5]) / m[3]; return x >= 0 && y >= 0 && x < cell.w && y < cell.h; };
  const area = s => [cell.x + s.place % COLS * cell.k, cell.y + Math.floor(s.place / COLS) * cell.k, s.w * cell.k, s.h * cell.k];
  const under = i => data.tabs[tab].find(s => { const x = i % COLS - s.place % COLS, y = Math.floor(i / COLS) - Math.floor(s.place / COLS); return x >= 0 && y >= 0 && x < s.w && y < s.h; });
  const light = s => { if (s === lit) return; const e = icons.get(lit?.place); if (e?.kind >= 0) bag.paint(e); lit = s; bag.tip(s ? describe(s, data.who, data.classes, s.buy === null ? 'Este item ainda não pode ser comprado na versão web' : `Preço de compra: ${s.buy.toLocaleString('en-US')} zen`) : null, s && area(s), home); };
  function fill() { // aba atual
    light(null); for (const e of icons.values()) e.node.drop(); icons.clear(); if (!data) return; const state = Array(SIZE).fill(VACANT);
    for (const s of data.tabs[tab]) { icons.set(s.place, bag.make(goods, 's' + s.place, s.place, s, area(s))); for (let y = 0; y < s.h; y++) for (let x = 0; x < s.w; x++) state[s.place + y * COLS + x] = HELD; }
    send('SetCurrentTab', tab + 1); send('SetSlotStateAll', 0, state.join());
  }
  function buy(i) { const s = under(i); if (!s) return; if (s.buy === null) return system('Este item ainda não pode ser comprado na versão web.'); ask(6, tab, s.place); }
  function sell() { const it = bag.held?.it, from = bag.held?.from; if (!it) return; bag.release(); if (from < 12 || from > 75) return system('Guarde o item na mochila antes de vender.'); ask(7, from); }
  // Consertar tudo: mostra o total antes.
  function all() { const n = bag.total; if (!n) return system('Não há nada para consertar.'); call(get(popup(), 'addPopup'), popup(), lift({ type: 'YesNo', datas: { title: 'Consertar tudo', msg: `Custo: ${n.toLocaleString('en-US')} zen` }, callbackFunName: 'answer', callbackMovie: { answer: d => { if (get(d, 'result') === 'Yes' && data) bag.tellFix(); } } })); }
  const slot = { Over: i => bag.held || light(under(i) ?? null), Out: () => light(null), Click: i => bag.held ? sell() : buy(i), ClickR: i => bag.held ? bag.release() : buy(i) };
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); win.x = -bag.width(); win.fit(); for (const e of icons.values()) if (e.kind >= 0) bag.paint(e); }
  function close(tell = true) { if (!data) return; light(null); data = null; bag.mend(false); for (const e of icons.values()) e.node.drop(); icons.clear(); win.o._visible = false; send('SetVisible', false); if (tell) ask(8); }
  return {
    inside, close, sell, get open() { return !!data; }, get data() { return data; }, get smith() { return !!data?.fix; }, get tab() { return tab; },
    async start() {
      loading = true; await S.load('NpcShop', win, null); await born.wait; const clip = (n, name) => { const o = path(name, n.o); if (!o) throw new Error('loja sem ' + name); return [...S.live].find(c => c.o === o); };
      frame = clip(win, ID); home = clip(frame, 'mcNPCShop'); send('SetAlign', ALIGN_RIGHT); send('InitTax', ''); send('InitBtnTitle', 'Consertar', 'Tudo', 'Recomprar'); send('SetZenStatic', 'Zen'); send('SetVisibleRepair', false); goods = S.blank(home, 'itens', 5000); goods.o.hitTestDisable = true; win.o._visible = false; loading = false;
    },
    external(name, ...a) {
      if (name === 'UIInit' && a[0] === ID) { born.go(); return true; } if (name === 'requestSlotInfo' && loading) { cell ??= { x: a[0], y: a[1], k: a[2] }; return true; } if (!data) return false;
      if (name === 'onClickBtnTab') { if (a[0] >= 1 && a[0] <= data.tabs.length && a[0] - 1 !== tab) { tab = a[0] - 1; fill(); } return true; }
      if (name === 'onClickbtnRebuy') { system('Recompra: ainda não existe na versão web.'); return true; } if (/^onClickbtnRepair/.test(name) && a[0] === ID) { if (name === 'onClickbtnRepair') bag.mend(); else all(); return true; }
      if (!inside()) return false; if (name === 'CloseWindow') { close(); return true; } const m = /^requestItemSlot(\w+)$/.exec(name); if (!m) return false; slot[m[1]]?.(a[0]); return true;
    },
    // Resposta do servidor: a loja de um NPC, ou null quando o personagem se afastou.
    show(d, info) {
      if (!d) return close(false); data = { ...d, who: info.who, classes: info.classes }; tab = 0; bag.toggle(true); const m = home.o; cell.w = get(m, '_width') / (get(m, '_xscale') / 100); cell.h = get(m, '_height') / (get(m, '_yscale') / 100);
      win.o._visible = true; send('SetVisible', true); send('InitTitle', d.name); send('SetVisibleRepair', !!d.fix); send('SetAvailableTabs', d.tabs.length); size = ''; fit(); fill(); S.move(...S.mouse);
    },
    tick(now) { if (!data) return; if (!bag.open) return close(); fit(); const e = icons.get(lit?.place); if (e?.kind >= 0) bag.paint(e, now * .2 % 360); },
    rect: i => { const m = home.world(); return [(m[4] + (cell.x + (i % COLS + .5) * cell.k) * m[0]) * S.fit, (m[5] + (cell.y + (Math.floor(i / COLS) + .5) * cell.k) * m[3]) * S.fit]; },
  };
}
