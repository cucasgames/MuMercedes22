// Baú e troca: as telas GFx originais StorageInven e Trade. Textos e ordem lidos do main.exe em 0x009A3300 (baú) e 0x009A9500 (troca).
import { call, get, lift, path } from './avm1.js';
import { field, shut } from './field.js';
import { describe } from './inventory.js';
import { clash } from './rules.js';
const COLS = 8, VACANT = 1, FITS = 2, HELD = 3, UNDER = 4, BLOCKED = 5, CELL = 26, ALIGN_RIGHT = 11, commas = n => n.toLocaleString('en-US');

export async function storage({ cli, S, system, bag, play, me }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  // Uma tela com uma ou duas grades de itens. halves: quantas grades; rows: linhas de cada uma.
  function board(file, clipName, uid, z, halves, rows, { shift = () => 0, prefix = '', global = true, gone = () => false } = {}) {
    const win = S.blank(S.root, 'tela-' + file, z), born = {}, icons = new Map(), cells = []; born.wait = new Promise(r => { born.go = r; }); let loading = null, frame = null, home = null, goods = null, size = '', lit = null, on = false, all = [{}, {}], base = [], shown = [];
    const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift)), key = (h, at) => h * 1000 + at;
    const load = () => loading ??= (async () => { await S.load(file, win, null); await born.wait; born.done = true; const clip = (n, name) => { const o = path(name, n.o); if (!o) throw new Error('tela sem ' + name); return [...S.live].find(c => c.o === o); }; frame = clip(win, uid); if (global) S.root.o[uid] = frame.o; if (prefix) { const l = get(frame.o, 'm_aSlot'); for (let i = 0; i < halves * COLS * rows; i++) { const s = l && get(l, i); if (s) call(get(s, 'SetSlotTypeName'), s, prefix); } } home = clip(frame, clipName); send('SetAlign', ALIGN_RIGHT); goods = S.blank(home, 'itens', 5000); goods.o.hitTestDisable = true; win.o._visible = false; b.ready?.(); })();
    const spot = h => cells[h] ??= (o => o ? { x: o._x, y: o._y, k: get(o, '_width') } : { x: 0, y: 0, k: CELL })(path('isSlot' + h * COLS * rows, home.o)), area = (h, at, it) => { const c = spot(h); return [c.x + at % COLS * c.k, c.y + Math.floor(at / COLS) * c.k, it.w * c.k, it.h * c.k]; };
    const under = (h, i) => Object.entries(all[h]).find(([at, it]) => clash(i % COLS, Math.floor(i / COLS), 1, 1, at % COLS, Math.floor(at / COLS), it.w, it.h));
    const light = (h, e) => { const k = e ? key(h, e[0]) : null; if (k === lit) return; const was = icons.get(lit); if (was?.kind >= 0) bag.paint(was); lit = k; bag.tip(e ? describe(e[1], bag.who, bag.classes) : null, e && area(h, +e[0], e[1]), home); };
    function draw(l) { // l: conteúdo de cada grade
      all = l; const keep = new Set(); l.forEach((map, h) => { const state = Array(COLS * rows).fill(VACANT); for (const [at, it] of Object.entries(map)) { if (gone(+at)) continue; const k = key(h, +at), r = area(h, +at, it), sign = [it.id, it.lv, it.dur, it.exc, it.set].join(); keep.add(k); if (icons.get(k)?.sign !== sign) { icons.get(k)?.node.drop(); icons.set(k, Object.assign(bag.make(goods, 'b' + k, k + 1, it, r), { sign })); } for (let y = 0; y < it.h; y++) for (let x = 0; x < it.w; x++) state[+at + y * COLS + x] = HELD; } base[h] = state; shown[h] = ''; });
      for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); } if (lit !== null && !icons.has(lit)) light(0, null); mark(null);
    }
    // Cores das casas, com as que o item levado ocuparia se fosse solto agora.
    function mark(it, h0 = 0, trade = false) { const at = it ? trade ? over(h0, it) : aim(h0, it) : -1; base.forEach((state, h) => { let out = state; if (it && h === h0) { out = [...state]; const l = []; for (let y = 0; y < it.h; y++) for (let x = 0; x < it.w; x++) l.push(at + y * COLS + x); const clear = trade && hits(h, at, it).length === 1 || l.every(i => state[i] === VACANT); for (const i of l) out[i] = clear ? FITS : state[i] === HELD ? UNDER : BLOCKED; } const text = out.join(); if (shown[h] !== text) { shown[h] = text; send('SetSlotStateAll', h, text); } }); }
    const local = () => { const m = home.world(); return [(S.mouse[0] - m[4]) / m[0], (S.mouse[1] - m[5]) / m[3]]; };
    // Casa que centraliza no ponteiro um item de w por h.
    const aim = (h, it) => { const c = spot(h), [x, y] = local(), at = (v, g, n, max) => Math.max(0, Math.min(max - n, Math.round((v - g) / c.k - n / 2))); return at(y, c.y, it.h, rows) * COLS + at(x, c.x, it.w, COLS); };
    const hits = (h, at, it) => Object.entries(all[h]).filter(([k, o]) => !gone(+k) && clash(at % COLS, Math.floor(at / COLS), it.w, it.h, k % COLS, Math.floor(k / COLS), o.w, o.h));
    // Lugar do item que está sob o ponteiro, se o levado puder trocar com ele; senão, a casa que o centraliza.
    const over = (h, it) => { const to = aim(h, it); if (!hits(h, to, it).length) return to; const c = spot(h), [x, y] = local(), e = under(h, Math.floor((y - c.y) / c.k) * COLS + Math.floor((x - c.x) / c.k)), p = e && !gone(+e[0]) ? +e[0] : to; return p % COLS + it.w <= COLS && Math.floor(p / COLS) + it.h <= rows && hits(h, p, it).length === 1 ? p : to; };
    const b = {
      load, send, draw, mark, get marks() { return shown; }, under, light, aim, over, area, born, uid, icons, prefix, waiting: () => !!loading && !born.done, get on() { return on; }, get frame() { return frame; }, get home() { return home; }, get all() { return all; }, half: () => { if (halves < 2) return 0; const [, y] = local(), a = spot(0), c = spot(1), mid = (Math.min(a.y, c.y) + rows * a.k + Math.max(a.y, c.y)) / 2; return (y > mid) === (a.y > c.y) ? 0 : 1; }, spot,
      inside: () => on && S.inside(win, win.world(), ...S.mouse),
      show(v) { if (on === v) return; on = v; if (v) { size = ''; bag.toggle(true); win.o._visible = true; send('SetVisible', true); b.fit(); S.move(...S.mouse); } else { light(0, null); draw([{}, {}].slice(0, halves)); win.o._visible = false; send('SetVisible', false); } },
      fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); win.x = -bag.width() - shift(); win.fit(); for (const e of icons.values()) if (e.kind >= 0) bag.paint(e); },
      tick(now) { if (!on) return; b.fit(); const e = icons.get(lit); if (e?.kind >= 0) bag.paint(e, now * .2 % 360); },
      rect: (h, i) => { const m = home.world(), c = spot(h); return [(m[4] + (c.x + (i % COLS + .5) * c.k) * m[0]) * S.fit, (m[5] + (c.y + (Math.floor(i / COLS) + .5) * c.k) * m[3]) * S.fit]; },
    }; return b;
  }
  let carry = null; const away = off => at => !!carry && carry.tab === safe?.tab && at + off === +carry.at;
  const chest = board('StorageInven', 'mcStorageInven', 'g_mcStorageInven', 986, 1, 15, { gone: away(0) }), wide = () => chest.home ? S.w - bag.width() - chest.home.world()[4] : 0;
  // Segunda página do baú (expansão 14,163): outra cópia da mesma tela, sem os botões de zen (SetExtend), à esquerda do baú. Casas 120 a 239.
  const more = board('StorageInven', 'mcStorageInven', 'g_mcStorageInven', 985.5, 1, 15, { shift: wide, prefix: 'EXT', global: false, gone: away(120) }), PAGE = 120, deal = board('Trade', 'mcTrade', 'g_mcTrade', 987, 2, 4); let safe = null, trade = null, mine = 1, theirs = 0;
  more.ready = () => { more.send('InitTitle', 'Baú expandido'); more.send('SetExtend', true); };
  const pages = items => [Object.fromEntries(Object.entries(items).filter(([k]) => +k < PAGE)), Object.fromEntries(Object.entries(items).filter(([k]) => +k >= PAGE).map(([k, o]) => [+k - PAGE, o]))];
  function widen(v = !more.on) { if (!safe) return; if (v && !safe.ext) return system('Use a expansão do baú (Expansão do Baú, na loja) antes.'); if (!v) return more.show(false); more.load().then(() => { if (!safe || !chest.on) return; more.show(true); more.draw([pages(safe.items)[1]]); }).catch(e => { console.error(e); system('Esta tela não abriu.'); }); }
  chest.ready = () => { chest.send('InitTitle', 'Baú'); chest.send('InitText', 'Zen guardado', 'Taxa'); chest.send('InitButton', 'Guardar', 'Sacar', 'Travar', 'Ampliar'); chest.send('SetExtendButtonDisable', false); chest.send('SetExtend', false); };
  deal.ready = () => { deal.send('InitTitle', 'Troca'); deal.send('InitTrade', 'Com', 'Guilda', 'Nível', 'Atenção', 'Confira os itens antes de confirmar. Se algo mudar, as duas confirmações caem.', 'Nome', 'OK'); deal.send('InitBtnTitle', 'OK', 'Zen', 'Trocar'); deal.send('InitZenAlertBtn'); const o = path('mcMyInvenBG', deal.home.o), y = o?._y ?? 0, d = h => Math.abs(deal.spot(h).y - y); mine = d(0) < d(1) ? 0 : 1; theirs = 1 - mine; };
  // Abas do baú (NOSSO: no original a troca é pelo comando /ware, com o baú fechado): botões ao lado da grade. Apagado, só com VIP; quem está com um item na mão troca de aba e o solta lá.
  const strip = Object.assign(document.createElement('div'), { id: 'abas-bau', hidden: true }), knobs = Array.from({ length: 10 }, (_, n) => { const b = Object.assign(document.createElement('button'), { type: 'button', textContent: n + 1, onclick: () => ask({ k: 'vtab', n }) }); strip.append(b); return b; }); document.body.append(strip); let spotted = '';
  strip.addEventListener('pointerdown', e => e.stopPropagation()); const label = () => knobs.forEach((b, n) => { const [open, count] = safe.tabs[n]; b.className = open ? '' : 'presa'; b.ariaPressed = n === safe.tab; b.title = `Aba ${n + 1}: ${open ? count ? `${count} ${count === 1 ? 'item' : 'itens'}` : 'vazia' : count ? `${count} ${count === 1 ? 'item' : 'itens'}, só para tirar` : 'com VIP'}`; });
  function rail() { const show = chest.on && !!safe; if (strip.hidden === show) strip.hidden = !show; if (!show) return; const m = chest.home.world(), c = chest.spot(0), k = c.k * m[0] * S.fit, x = (m[4] + (c.x + COLS * c.k) * m[0]) * S.fit + k * .22, y = (m[5] + c.y * m[3]) * S.fit, key = [x, y, k].map(v => v.toFixed(1)).join(); if (key === spotted) return; spotted = key; Object.assign(strip.style, { left: x + 'px', top: y + 'px', width: k * 1.15 + 'px', fontSize: Math.max(10, k * .55) + 'px' }); for (const b of knobs) b.style.height = k * 1.3 + 'px'; }
  const zen = (title, done) => field({ title, label: 'Quantidade de zen', digits: true, max: 10 }, v => done(+v));

  // Item do baú na mão: clique pega, o próximo clique solta no baú ou na mochila.
  // Enquanto está na mão, a imagem segue o ponteiro e as casas em que ele cairia ficam marcadas, no baú e na mochila.
  const redraw = () => { if (!safe || !chest.on) return; const [a, b] = pages(safe.items); chest.draw([a]); if (more.on) more.draw([b]); };
  function grip(at) { const it = safe.items[at]; if (!it) return; chest.light(0, null); more.light(0, null); carry = { at, it, tab: safe.tab }; bag.host(it); redraw(); }
  function loose() { if (!carry) return false; carry = null; bag.host(null); redraw(); return true; }
  function hints() { const it = carry?.it ?? bag.held?.it ?? null, box = !it ? null : more.inside() ? more : chest.inside() ? chest : deal.inside() ? deal : null; for (const b of [chest, more]) if (b.on) b.mark(b === box ? it : null, 0, !!carry && carry.tab === safe.tab); if (deal.on) { const h = deal.half(); deal.mark(box === deal && h === mine ? it : null, mine); } }
  function settle() { const c = carry, box = more.inside() ? more : chest.inside() ? chest : null, to0 = box && (c.tab === safe.tab ? box.over : box.aim)(0, c.it) + (box === more ? PAGE : 0); loose(); if (box) { const to = to0; if (to !== +c.at || c.tab !== safe.tab) ask({ k: 'vmove', at: +c.at, to, tab: c.tab }); return true; } const to = bag.aim(c.it); if (to !== null) { ask({ k: 'vout', at: +c.at, to, tab: c.tab }); return true; } return false; }
  function lock() {
    if (safe.shut) return field({ title: 'O baú está travado.', label: 'Senha do baú', type: 'password', digits: true, max: 4 }, pin => ask({ k: 'vopen', pin })); const account = { label: 'Senha da conta', type: 'password' };
    if (safe.pin) return field({ title: 'Tirar a senha do baú?', ...account }, pass => ask({ k: 'vpin', on: false, pass })); field({ title: 'Criar uma senha para o baú (4 números).', label: 'Senha nova do baú', type: 'password', digits: true, max: 4, also: [account] }, (pin, pass) => ask({ k: 'vpin', on: true, pin, pass }));
  }
  const send = from => { if (chest.on) { const it = bag.bag[from]; if (!it) return; const spots = Array.from({ length: PAGE * (safe.ext ? 2 : 1) }, (_, i) => i).find(i => i % COLS + it.w <= COLS && Math.floor(i / COLS) % 15 + it.h <= 15 && !Object.entries(safe.items).some(([k, o]) => clash(i % COLS, Math.floor(i / COLS), it.w, it.h, k % COLS, Math.floor(k / COLS), o.w, o.h))); if (spots === undefined) return system('Não há espaço no baú.'); ask({ k: 'vin', from, at: spots }); } else ask({ k: 'tin', from }); };
  function drop() { const { from, it } = bag.held; bag.release(); if (more.inside()) ask({ k: 'vin', from, at: more.aim(0, it) + PAGE }); else if (chest.inside()) ask({ k: 'vin', from, at: chest.aim(0, it) }); else if (deal.half() === mine) ask({ k: 'tin', from, at: deal.aim(mine, it) }); }
  function close(tell = true) { loose(); if (chest.on) { shut(); more.show(false); chest.show(false); safe = null; if (tell) ask({ k: 'vbye' }); bag.toggle(false); return true; } if (deal.on) { shut(); if (tell) { ask({ k: 'tbye' }); return true; } deal.show(false); trade = null; bag.lend([]); bag.toggle(false); return true; } return false; }
  const opened = b => b.load().then(() => { b.show(true); }).catch(e => { console.error(e); system('Esta tela não abriu.'); });
  return {
    chest, more, deal, close, loose, get safe() { return safe; }, get trade() { return trade; }, get mine() { return mine; }, get carry() { return carry; }, hide: () => close(false), sink: () => chest.on || deal.on ? { inside: () => chest.inside() || more.inside() || deal.inside(), sell: drop, grab: send } : null,
    packet(d) {
      if (d.k === 'vault') { safe = d; if (carry && carry.tab === d.tab && d.items[carry.at]?.id !== carry.it.id) loose(); opened(chest).then(() => { if (!safe) return; label(); const [a, b] = pages(d.items); chest.draw([a]); chest.send('InitTitle', d.tab ? `Baú ${d.tab + 1}` : 'Baú'); if (more.on) { if (d.ext) more.draw([b]); else more.show(false); } chest.send('SetKeepZen', commas(d.zen)); chest.send('SetCharge', commas(d.fee)); chest.send('SetLockButton', d.shut ? 'Destravar' : d.pin ? 'Tirar senha' : 'Travar'); if (d.hand !== undefined && !carry && d.items[d.hand]) { play('pGetItem'); grip(d.hand); } }); return true; } if (d.k === 'vaultbye') { close(false); return true; }
      if (d.k === 'trade') { const first = !trade; trade = d; opened(deal).then(() => { if (!trade) return; if (first) deal.send('SetTradeValue', d.you.name, d.you.guild || '-', String(d.you.level), me() ?? ''); const l = []; l[mine] = d.me.items; l[theirs] = d.you.items; deal.draw(l); deal.send('SetMyTradeZen', commas(d.me.zen)); deal.send('SetOtherTradeZen', commas(d.you.zen)); deal.send('ReceiveMyOk', d.me.ok); deal.send('ReceiveOtherOk', d.you.ok); bag.lend(Object.values(d.me.items).map(i => i.from)); }); return true; }
      if (d.k === 'tradebye') { if (d.good) play?.('eMix'); close(false); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') { const b = [chest, more, deal].find(b => b.uid === a[0] && b.waiting()); if (!b) return false; b.born.go(); return true; } const m = /^(EXT)?requestItemSlot(\w+)$/.exec(name), slot = m?.[2]; if (m?.[1] === 'EXT' && !more.on) return false;
      if (carry && m && (slot === 'Click' || slot === 'ClickR')) { if (slot === 'Click') settle(); else loose(); return true; }
      const b = m?.[1] === 'EXT' || more.inside() ? more : chest.inside() ? chest : deal.inside() ? deal : null; if (!b) return false; if (name === 'CloseWindow') { if (b === more) widen(false); else close(); return true; }
      if (b === chest) { if (name === 'onClickbtnDeposit') { zen('Guardar zen no baú', n => ask({ k: 'vzen', n })); return true; } if (name === 'onClickbtnWithDraw') { zen(`Sacar zen do baú (taxa de ${commas(safe.fee)})`, n => ask({ k: 'vzen', n, out: true })); return true; } if (name === 'onClickbtnLift') { lock(); return true; } if (name === 'onClickbtnExtend') { widen(); return true; } }
      if (b === deal) { if (name === 'onClickbtnInputZen') { zen('Zen oferecido na troca', n => ask({ k: 'tzen', n })); return true; } if (name === 'onClickbtnTrade') { ask({ k: 'tok', ok: !trade.me.ok }); return true; } }
      if (!m) return /^on(Over|Click)|^On\w+Release/.test(name); const n = a[0], h = b === deal ? Math.floor(n / 32) : 0, e0 = b.under(h, b === deal ? n % 32 : n), e = e0 && b === more ? [String(+e0[0] + PAGE), e0[1]] : e0;
      if (slot === 'Over') { if (!bag.held && !carry) b.light(h, e0 ?? null); } else if (slot === 'Out') b.light(0, null); else if (slot === 'Click') { if (bag.held) drop(); else if (e && b !== deal) grip(+e[0]); else if (e && h === mine) ask({ k: 'tout', at: +e[0] }); } else if (slot === 'ClickR') { if (bag.held) bag.release(); else if (e && b !== deal) ask({ k: 'vout', at: +e[0] }); else if (e && h === mine) ask({ k: 'tout', at: +e[0] }); } return true;
    },
    // Fechar a mochila fecha a tela ao lado.
    tick(now) { rail(); if ((chest.on || deal.on) && !bag.open) return close(); chest.tick(now); more.tick(now); deal.tick(now); hints(); },
  };
}
