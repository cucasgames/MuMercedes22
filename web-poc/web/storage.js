// Baú e troca: as telas GFx originais StorageInven e Trade. Textos e ordem lidos do main.exe em 0x009A3300 (baú) e 0x009A9500 (troca).
import { call, get, lift, path } from './avm1.js';
import { field, shut } from './field.js';
import { describe } from './inventory.js';
import { clash } from './rules.js';
const COLS = 8, VACANT = 1, HELD = 3, CELL = 26, ALIGN_RIGHT = 11, commas = n => n.toLocaleString('en-US');

export async function storage({ cli, S, system, bag, play, me }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  // Uma tela com uma ou duas grades de itens. halves: quantas grades; rows: linhas de cada uma.
  function board(file, clipName, uid, z, halves, rows) {
    const win = S.blank(S.root, 'tela-' + file, z), born = {}, icons = new Map(), cells = []; born.wait = new Promise(r => { born.go = r; }); let loading = null, frame = null, home = null, goods = null, size = '', lit = null, on = false, all = [{}, {}];
    const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift)), key = (h, at) => h * 1000 + at;
    const load = () => loading ??= (async () => { await S.load(file, win, null); await born.wait; const clip = (n, name) => { const o = path(name, n.o); if (!o) throw new Error('tela sem ' + name); return [...S.live].find(c => c.o === o); }; frame = clip(win, uid); S.root.o[uid] = frame.o; home = clip(frame, clipName); send('SetAlign', ALIGN_RIGHT); goods = S.blank(home, 'itens', 5000); goods.o.hitTestDisable = true; win.o._visible = false; b.ready?.(); })();
    const spot = h => cells[h] ??= (o => o ? { x: o._x, y: o._y, k: get(o, '_width') } : { x: 0, y: 0, k: CELL })(path('isSlot' + h * COLS * rows, home.o)), area = (h, at, it) => { const c = spot(h); return [c.x + at % COLS * c.k, c.y + Math.floor(at / COLS) * c.k, it.w * c.k, it.h * c.k]; };
    const under = (h, i) => Object.entries(all[h]).find(([at, it]) => clash(i % COLS, Math.floor(i / COLS), 1, 1, at % COLS, Math.floor(at / COLS), it.w, it.h));
    const light = (h, e) => { const k = e ? key(h, e[0]) : null; if (k === lit) return; const was = icons.get(lit); if (was?.kind >= 0) bag.paint(was); lit = k; bag.tip(e ? describe(e[1], bag.who, bag.classes) : null, e && area(h, +e[0], e[1]), home); };
    function draw(l) { // l: conteúdo de cada grade
      all = l; const keep = new Set(); l.forEach((map, h) => { const state = Array(COLS * rows).fill(VACANT); for (const [at, it] of Object.entries(map)) { const k = key(h, +at), r = area(h, +at, it), sign = [it.id, it.lv, it.dur, it.exc, it.set].join(); keep.add(k); if (icons.get(k)?.sign !== sign) { icons.get(k)?.node.drop(); icons.set(k, Object.assign(bag.make(goods, 'b' + k, k + 1, it, r), { sign })); } for (let y = 0; y < it.h; y++) for (let x = 0; x < it.w; x++) state[+at + y * COLS + x] = HELD; } send('SetSlotStateAll', h, state.join()); });
      for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); } if (lit !== null && !icons.has(lit)) light(0, null);
    }
    const local = () => { const m = home.world(); return [(S.mouse[0] - m[4]) / m[0], (S.mouse[1] - m[5]) / m[3]]; };
    // Casa que centraliza no ponteiro um item de w por h.
    const aim = (h, it) => { const c = spot(h), [x, y] = local(), at = (v, g, n, max) => Math.max(0, Math.min(max - n, Math.round((v - g) / c.k - n / 2))); return at(y, c.y, it.h, rows) * COLS + at(x, c.x, it.w, COLS); };
    const b = {
      load, send, draw, under, light, aim, area, born, uid, icons, get on() { return on; }, get frame() { return frame; }, get home() { return home; }, get all() { return all; }, half: () => { if (halves < 2) return 0; const [, y] = local(), a = spot(0), c = spot(1), mid = (Math.min(a.y, c.y) + rows * a.k + Math.max(a.y, c.y)) / 2; return (y > mid) === (a.y > c.y) ? 0 : 1; }, spot,
      inside: () => on && S.inside(win, win.world(), ...S.mouse),
      show(v) { if (on === v) return; on = v; if (v) { size = ''; bag.toggle(true); win.o._visible = true; send('SetVisible', true); b.fit(); S.move(...S.mouse); } else { light(0, null); draw([{}, {}].slice(0, halves)); win.o._visible = false; send('SetVisible', false); } },
      fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); win.x = -bag.width(); win.fit(); for (const e of icons.values()) if (e.kind >= 0) bag.paint(e); },
      tick(now) { if (!on) return; b.fit(); const e = icons.get(lit); if (e?.kind >= 0) bag.paint(e, now * .2 % 360); },
      rect: (h, i) => { const m = home.world(), c = spot(h); return [(m[4] + (c.x + (i % COLS + .5) * c.k) * m[0]) * S.fit, (m[5] + (c.y + (Math.floor(i / COLS) + .5) * c.k) * m[3]) * S.fit]; },
    }; return b;
  }
  const chest = board('StorageInven', 'mcStorageInven', 'g_mcStorageInven', 986, 1, 15), deal = board('Trade', 'mcTrade', 'g_mcTrade', 987, 2, 4); let safe = null, trade = null, mine = 1, theirs = 0, carry = null;
  chest.ready = () => { chest.send('InitTitle', 'Baú'); chest.send('InitText', 'Zen guardado', 'Taxa'); chest.send('InitButton', 'Guardar', 'Sacar', 'Travar', 'Ampliar'); chest.send('SetExtendButtonDisable', true); chest.send('SetExtend', false); };
  deal.ready = () => { deal.send('InitTitle', 'Troca'); deal.send('InitTrade', 'Com', 'Guilda', 'Nível', 'Atenção', 'Confira os itens antes de confirmar. Se algo mudar, as duas confirmações caem.', 'Nome', 'OK'); deal.send('InitBtnTitle', 'OK', 'Zen', 'Trocar'); deal.send('InitZenAlertBtn'); const o = path('mcMyInvenBG', deal.home.o), y = o?._y ?? 0, d = h => Math.abs(deal.spot(h).y - y); mine = d(0) < d(1) ? 0 : 1; theirs = 1 - mine; };
  const zen = (title, done) => field({ title, label: 'Quantidade de zen', digits: true, max: 10 }, v => done(+v));

  // Item do baú na mão: clique pega, o próximo clique solta no baú ou na mochila.
  function grip(at) { const it = safe.items[at]; if (it) carry = { at, it }; if (it) system(`${it.name}: clique onde quer pôr.`); }
  function settle() { const c = carry; carry = null; if (chest.inside()) { const to = chest.aim(0, c.it); if (to !== +c.at) ask({ k: 'vmove', at: +c.at, to }); return true; } const to = bag.aim(c.it); if (to !== null) { ask({ k: 'vout', at: +c.at, to }); return true; } return false; }
  function lock() {
    if (safe.shut) return field({ title: 'O baú está travado.', label: 'Senha do baú', type: 'password', digits: true, max: 4 }, pin => ask({ k: 'vopen', pin })); const account = { label: 'Senha da conta', type: 'password' };
    if (safe.pin) return field({ title: 'Tirar a senha do baú?', ...account }, pass => ask({ k: 'vpin', on: false, pass })); field({ title: 'Criar uma senha para o baú (4 números).', label: 'Senha nova do baú', type: 'password', digits: true, max: 4, also: [account] }, (pin, pass) => ask({ k: 'vpin', on: true, pin, pass }));
  }
  const send = from => { if (chest.on) { const it = bag.bag[from]; if (!it) return; const spots = Array.from({ length: 120 }, (_, i) => i).find(i => i % COLS + it.w <= COLS && Math.floor(i / COLS) + it.h <= 15 && !Object.entries(safe.items).some(([k, o]) => clash(i % COLS, Math.floor(i / COLS), it.w, it.h, k % COLS, Math.floor(k / COLS), o.w, o.h))); if (spots === undefined) return system('Não há espaço no baú.'); ask({ k: 'vin', from, at: spots }); } else ask({ k: 'tin', from }); };
  function drop() { const { from, it } = bag.held; bag.release(); if (chest.inside()) ask({ k: 'vin', from, at: chest.aim(0, it) }); else if (deal.half() === mine) ask({ k: 'tin', from, at: deal.aim(mine, it) }); }
  function close(tell = true) { carry = null; if (chest.on) { shut(); chest.show(false); safe = null; if (tell) ask({ k: 'vbye' }); bag.toggle(false); return true; } if (deal.on) { shut(); if (tell) { ask({ k: 'tbye' }); return true; } deal.show(false); trade = null; bag.lend([]); bag.toggle(false); return true; } return false; }
  const opened = b => b.load().then(() => { b.show(true); }).catch(e => { console.error(e); system('Esta tela não abriu.'); });
  return {
    chest, deal, close, get safe() { return safe; }, get trade() { return trade; }, get mine() { return mine; }, get carry() { return carry; }, hide: () => close(false), sink: () => chest.on || deal.on ? { inside: () => chest.inside() || deal.inside(), sell: drop, grab: send } : null,
    packet(d) {
      if (d.k === 'vault') { safe = d; opened(chest).then(() => { if (!safe) return; chest.draw([d.items]); chest.send('SetKeepZen', commas(d.zen)); chest.send('SetCharge', commas(d.fee)); chest.send('SetLockButton', d.shut ? 'Destravar' : d.pin ? 'Tirar senha' : 'Travar'); }); return true; } if (d.k === 'vaultbye') { close(false); return true; }
      if (d.k === 'trade') { const first = !trade; trade = d; opened(deal).then(() => { if (!trade) return; if (first) deal.send('SetTradeValue', d.you.name, d.you.guild || '-', String(d.you.level), me() ?? ''); const l = []; l[mine] = d.me.items; l[theirs] = d.you.items; deal.draw(l); deal.send('SetMyTradeZen', commas(d.me.zen)); deal.send('SetOtherTradeZen', commas(d.you.zen)); deal.send('ReceiveMyOk', d.me.ok); deal.send('ReceiveOtherOk', d.you.ok); bag.lend(Object.values(d.me.items).map(i => i.from)); }); return true; }
      if (d.k === 'tradebye') { if (d.good) play?.('eMix'); close(false); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') { const b = [chest, deal].find(b => b.uid === a[0]); if (!b) return false; b.born.go(); return true; } const m = /^requestItemSlot(\w+)$/.exec(name);
      if (carry && m && (m[1] === 'Click' || m[1] === 'ClickR')) { if (m[1] === 'Click') settle(); else carry = null; return true; }
      const b = chest.inside() ? chest : deal.inside() ? deal : null; if (!b) return false; if (name === 'CloseWindow') { close(); return true; }
      if (b === chest) { if (name === 'onClickbtnDeposit') { zen('Guardar zen no baú', n => ask({ k: 'vzen', n })); return true; } if (name === 'onClickbtnWithDraw') { zen(`Sacar zen do baú (taxa de ${commas(safe.fee)})`, n => ask({ k: 'vzen', n, out: true })); return true; } if (name === 'onClickbtnLift') { lock(); return true; } if (name === 'onClickbtnExtend') { system('A expansão do baú ainda não existe na versão web.'); return true; } }
      if (b === deal) { if (name === 'onClickbtnInputZen') { zen('Zen oferecido na troca', n => ask({ k: 'tzen', n })); return true; } if (name === 'onClickbtnTrade') { ask({ k: 'tok', ok: !trade.me.ok }); return true; } }
      if (!m) return /^on(Over|Click)|^On\w+Release/.test(name); const n = a[0], h = b === deal ? Math.floor(n / 32) : 0, e = b.under(h, b === deal ? n % 32 : n);
      if (m[1] === 'Over') { if (!bag.held) b.light(h, e ?? null); } else if (m[1] === 'Out') b.light(0, null); else if (m[1] === 'Click') { if (bag.held) drop(); else if (e && b === chest) grip(+e[0]); else if (e && h === mine) ask({ k: 'tout', at: +e[0] }); } else if (m[1] === 'ClickR') { if (bag.held) bag.release(); else if (e && b === chest) ask({ k: 'vout', at: +e[0] }); else if (e && h === mine) ask({ k: 'tout', at: +e[0] }); } return true;
    },
    // Fechar a mochila fecha a tela ao lado.
    tick(now) { if ((chest.on || deal.on) && !bag.open) return close(); chest.tick(now); deal.tick(now); },
  };
}
