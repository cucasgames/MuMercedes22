// Loja pessoal e baú de Gremory: as telas GFx originais PersonalShop (procura, tecla P), PersonalShopProductList (ofertas), PersonalShopRegister (pôr à venda),
// PersonalShopPurchase (comprar), PersonalShopCaution (conferir o preço) e GremoryCase (tecla K). Quem manda é o servidor.
import { call, get, lift } from './avm1.js';
import { describe } from './inventory.js';
import { field } from './field.js';
import { question, screen } from './screen.js';
const OFFERS = 20, SLOTS = 5, commas = n => Number(n).toLocaleString('en-US'), NEW = 0, MODIFY = 1, SINGLE = 0, BUNDLE = 1, TABS = { 1: 'account', 2: 'char', 3: 'mobile', 4: 'store' }, ROOM = { account: 50, char: 50, mobile: 50, store: 150 };
const plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;'), tax = (v, k) => v > 0 ? v - Math.min([1999999999, 50, 50][k], Math.floor(v * [.01, .03, .03][k] + .5)) : 0; // só para mostrar: quem cobra é o servidor
const label = it => it.name + (it.lv && !it.stack ? ` +${it.lv}` : ''), amount = it => it.stack ? it.dur || 1 : 1;

export async function market({ cli, S, system, bag, popup, whisper, letter }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  let mine = null, other = null, asked = '', at = -1, state = NEW, type = SINGLE, picked = [], deal = null, price = null, shops = [], wares = [], tab = 0, sort = '', flip = false, goods = [], page = 4, title = null;
  const trays = new Map(); // ícones desenhados nas casas de cada janela
  const head = { ItemName: 'Item', ProductType: 'Tipo', ItemCount: 'Qtd.', Price: 'Preço' }, talk = { Whisper: 'Sussurrar', Letter: 'Carta' };
  const list = screen({ S, file: 'PersonalShopProductList', id: 'g_mcPersonalShopProductList', z: 988, ready: w => { w.send('SetText', { Title: 'Loja pessoal', ShopTitle: 'Nome', ...head, OpenShop: 'Abrir', CloseShop: 'Fechar' }); w.send('SetMaxShopTitle', 44); } });
  const form = screen({ S, file: 'PersonalShopRegister', id: 'g_mcPersonalShopRegister', z: 989, ready: w => w.send('SetText', { SingleItem: 'Um item', Bundle: 'Pacote', Desc: 'Botão direito no item da mochila', Confirm: 'Defina o preço e confirme.', OkButton: 'OK', CancelButton: 'Cancelar' }) });
  const buyer = screen({ S, file: 'PersonalShopPurchase', id: 'g_mcPersonalShopPurchase', z: 990, ready: w => w.send('SetText', { Confirm: 'Aperte OK para comprar.', OkButton: 'OK', CancelButton: 'Cancelar' }) });
  const care = screen({ S, file: 'PersonalShopCaution', id: 'g_mcPersonalShopCaution', z: 991, ready: w => w.send('SetText', { PriceMent: 'Preço de venda', FinalPriceMent: 'Você recebe', PriceConfirmMent: 'Confirma este preço?', OK: 'OK', Cancel: 'Cancelar' }) });
  const board = screen({ S, file: 'PersonalShop', id: 'g_mcPersonalShop', z: 992, ready: w => { w.send('SetText', { Title: 'Lojas pessoais', TitleList: 'Lojas', ItemList: 'Itens', AllShopList: 'Todas as lojas' }); w.send('SetShopListText', { Title: 'Nome da loja', CharacterName: 'Personagem', ...talk }); w.send('SetItemListText', { ...head, ...talk }); w.send('SetSearchItemText', { SearchItemLabel: 'Nome do item', SearchItemButton: 'Procurar' }); } });
  const box = screen({ S, file: 'GremoryCase', id: 'g_mcGremoryCase', z: 993, align: 11, ready: w => { w.send('Initialize', { Title: 'Baú de Gremory', TabName1: 'Personagem', TabName2: 'Conta', TabName3: 'Celular', TabName4: 'Loja' }); w.send('SetDescText', 'Clique no item para passar à mochila. O que passa do prazo se perde.'); } });
  const all = [box, board, care, buyer, form, list], fail = e => { console.error(e); system('A janela da loja não abriu.'); };

  // Casas dos itens: quem dá o lugar é a própria tela, em SetSlotCount.
  function lay(w, root, slots, its) {
    for (const e of trays.get(w) ?? []) e.node.drop(); const home = w.frame && its.length ? w.at(root) : null; if (!home) { trays.set(w, []); return; } const cells = slots(home.o), layer = home.crate ??= S.blank(home, 'itens', 5000); layer.o.hitTestDisable = true;
    trays.set(w, its.slice(0, SLOTS).map((it, i) => { const c = cells(i), W = c._width, H = c._height, k = Math.min(W / it.w, H / it.h), r = [c._x + (W - it.w * k) / 2, c._y + (H - it.h * k) / 2, it.w * k, it.h * k]; return Object.assign(bag.make(layer, 'v' + i, i + 1, it, r), { r, home, cell: [c._x, c._y, W, H] }); }));
  }
  const block = o => { const l = get(o, 'ItemSlotList'); return i => l[i]; }, rows = o => i => get(o, 'isItem' + i);
  const slots = (w, its) => { if (its.length) w.send('SetSlotCount', its.length); lay(w, 'mcSlotBlock', block, its); };
  const row = (o, i) => o ? { bItemRegistered: true, ProductID: i, ItemName: plain(label(o.items[0])) + (o.items.length > 1 ? ` e mais ${o.items.length - 1}` : ''), ProductType: o.items.length > 1 ? 'Pacote' : 'Um item', ItemCount: String(o.items.length > 1 ? o.items.length : amount(o.items[0])), PriceBless: commas(o.bless), PriceSoul: commas(o.soul), PriceZen: commas(o.zen) } : { bItemRegistered: false, ProductID: i, Desc: other ? '' : 'Clique para pôr um item à venda' };
  function draw() {
    if (!list.frame) return; const d = other ?? mine; if (!d) return; list.send('SetText', { Title: other ? `Loja de ${other.name}` : 'Minha loja', ShopTitle: 'Nome', ...head, OpenShop: 'Abrir', CloseShop: 'Fechar' }); list.send('SetOpenType', other ? 1 : 0); if (!other) list.send('SetState', mine.open ? 1 : 0);
    if (title === null || other) list.send('SetShopTitle', d.title ?? ''); const l = other ? Object.keys(other.offers).map(Number) : Array.from({ length: OFFERS }, (_, i) => i); list.send('SetProductInfoList', l.map(i => row(d.offers[i], i)));
  }
  function done(keep = false) { form.show(false); care.show(false); buyer.show(false); for (const w of [form, care, buyer]) lay(w, 'mcSlotBlock', block, []); picked = []; at = -1; deal = price = null; bag.lend([]); if (!keep) tip(null); }
  function mineToo(on = !(list.on && !other)) { if (!on) return shut(); other = null; title = null; ask({ k: 'stall' }); list.open().then(() => { draw(); bag.toggle(true); list.win.x = 0; }).catch(fail); }
  function shut() { done(); if (list.on) { list.show(false); other = null; return true; } return false; }

  // Pôr à venda e mudar o preço
  function register(i) { const o = mine?.offers[i]; if (!mine) return; if (mine.open) return system('Feche a loja antes de mudar as ofertas.'); done(true); at = i; state = o ? MODIFY : NEW; type = o?.items.length > 1 ? BUNDLE : SINGLE; form.open().then(() => { form.send('ClearProducts'); form.send('SetState', { State: state, CancelLabel: o ? 'Retirar' : 'Cancelar' }); form.send('SetProductType', type); form.send('SetJewelPriceEnabled', { EnabledPriceBless: true, EnabledPriceSoul: true }); if (o) form.send('SetPurchasePrice', { Zen: o.zen, Bless: o.bless, Soul: o.soul }); fill(); }).catch(fail); }
  const fill = () => { const its = state === MODIFY ? mine.offers[at]?.items ?? [] : picked.map(p => bag.bag[p]).filter(Boolean); if (!its.length) form.send('SetSlotCount', type === BUNDLE ? SLOTS : 1); slots(form, its); bag.lend(picked); };
  function pick(p) { if (state === MODIFY || at < 0) return system('Escolha uma linha vazia da loja primeiro.'); if (picked.includes(p)) picked = picked.filter(q => q !== p); else if (type === SINGLE) picked = [p]; else if (picked.length >= SLOTS) return system('O pacote leva até 5 itens.'); else picked.push(p); fill(); }
  function confirm(z, b, s) {
    if (state === NEW && !picked.length) return system('Escolha o item na mochila primeiro.'); if (state === NEW && type === BUNDLE && picked.length < 2) return system('O pacote precisa de 2 itens ou mais.'); if (!(z || b || s)) return system('O preço não foi definido.'); price = { z, b, s };
    const its = state === MODIFY ? mine.offers[at].items : picked.map(p => bag.bag[p]); care.open().then(() => { care.send('SetProductInfo', { SlotCount: its.length, PriceZen: commas(z), PriceBless: commas(b), PriceSoul: commas(s), FinalPriceZen: commas(tax(z, 0)), FinalPriceBless: commas(tax(b, 1)), FinalPriceSoul: commas(tax(s, 2)) }); lay(care, 'mcPriceConfirm.mcItemSlots', rows, its); form.show(false); }).catch(fail);
  }
  function settle() { if (state === MODIFY) ask({ k: 'sedit', i: at, ...price }); else ask({ k: 'sadd', i: at, l: picked, ...price }); done(); }
  const withdraw = () => { const i = at; question(popup(), 'Retirar', 'A oferta sai da loja e o item vai para o baú de Gremory. Retirar?', ok => { if (ok) { ask({ k: 'sback', i }); done(); } }); };

  // Comprar
  const visit = name => { asked = name; ask({ k: 'sview', name }); };
  function want(i) { const o = other.offers[i]; if (!o) return; done(true); deal = { name: other.name, i, sign: o.sign }; buyer.open().then(() => { buyer.send('SetPurchasePrice', { Zen: commas(o.zen), Bless: commas(o.bless), Soul: commas(o.soul) }); slots(buyer, o.items); }).catch(fail); }
  const pay = () => { ask({ k: 'sbuy', ...deal }); done(); };

  // Lojas abertas e procura por item
  const order = (l, key) => { const f = { 0: o => o.title, 1: o => o.name, 2: o => o.item, 3: o => o.n > 1, 4: o => o.qty, 5: o => o.zen }[key]; return f ? l.sort((a, b) => (f(a) < f(b) ? -1 : f(a) > f(b) ? 1 : 0) * (flip ? -1 : 1)) : l; };
  const table = () => { board.send('SetShopList', order(shops, sort).map(o => ({ ShopTitle: o.title, CharacterName: o.name }))); board.send('SetItemList', order(wares, sort).map(o => ({ ItemName: plain(o.item + (o.lv ? ` +${o.lv}` : '')) + (o.n > 1 ? ` e mais ${o.n - 1}` : ''), ProductType: o.n > 1 ? 'Pacote' : 'Um item', ItemCount: String(o.n > 1 ? o.n : o.qty), PriceZen: commas(o.zen), PriceBless: commas(o.bless), PriceSoul: commas(o.soul) }))); };
  const look = () => ask(tab ? { k: 'swares', q: '' } : { k: 'shops' }), search = q => { tab = 1; ask({ k: 'swares', q: String(q ?? '').slice(0, 40) }); }, rowOf = i => (tab ? wares : shops)[i];
  function toggle(on = !board.on) { if (!on) return board.show(false); sort = ''; board.open().then(() => board.send('SelectTab', tab, true)).catch(fail); }

  // Baú de Gremory
  const until = t => { const m = Math.max(0, Math.floor((t - Date.now()) / 60000)), d = Math.floor(m / 1440), h = Math.floor(m % 1440 / 60); return d ? `${d} d ${h} h` : h ? `${h} h ${m % 60} min` : `${m} min`; }, shown = () => goods.filter(e => e.kind === TABS[page]);
  const store = () => { if (!box.frame) return; box.send('SetMaxItemCount', ROOM[TABS[page]]); box.send('RefreshList', shown().map(e => ({ RewardType: e.kind === 'store' ? ['Compra na loja', 'Venda na loja', 'Retirado da loja'][e.why] : 'Prêmio', ItemName: e.zen ? `${commas(e.zen)} de zen` : plain(label(e.it)) + (e.it.stack ? ` x${e.it.dur}` : ''), ExpireDateText: until(e.until), ReceiveType: 'Receber', Enabled: true }))); };
  function gremory(on = !box.on) { if (!on) { tip(null); return box.show(false); } if (list.on) return system('Feche a janela da loja primeiro.'); ask({ k: 'case' }); if (goods.length && !shown().length) page = goods[0].kind === 'store' ? 4 : 2; box.open().then(() => { box.send('SelectTab', page); store(); bag.toggle(true); box.win.x = -bag.width(); box.win.fit(); }).catch(fail); }

  let lit = null; function tip(it, r, node) { if (!it) { if (lit) bag.tip(null); lit = null; return; } lit = it; bag.tip(describe(it, bag.who, bag.classes), r, node); }
  // Dica do item sob o ponteiro nas casas das janelas.
  S.listeners.Mouse.add({ onMouseMove() { let hit = null; for (const [w, l] of trays) if (w.on) for (const e of l) { const m = e.home.world(), x = (S.mouse[0] - m[4]) / m[0], y = (S.mouse[1] - m[5]) / m[3], c = e.cell; if (x >= c[0] && y >= c[1] && x < c[0] + c[2] && y < c[1] + c[3]) hit = e; } if (hit ? lit !== hit.it : lit?.tray) tip(hit?.it, hit?.cell, hit?.home); if (hit) hit.it.tray = true; } });
  const under = () => all.find(w => w.inside());
  function close() { const w = all.find(w => w.on); if (!w) return false; if (w === list) shut(); else if (w === form || w === buyer) done(); else if (w === care) { care.show(false); lay(care, 'mcPriceConfirm.mcItemSlots', rows, []); form.show(true); } else { tip(null); w.show(false); } return true; }
  return {
    list, form, buyer, care, board, box, mine: mineToo, visit, toggle, gremory, close, register, pick, get data() { return { mine, other, shops, wares, goods, picked, at }; },
    sink: () => form.on ? { inside: () => form.inside(), sell() { const p = bag.held?.from; bag.release(); if (p >= 12) pick(p); }, grab: pick } : null,
    hide() { done(); for (const w of all) w.show(false); mine = other = null; goods = []; shops = []; wares = []; title = null; }, tick() { for (const w of all) if (w.on) w.fit(); for (const l of trays.values()) for (const e of l) if (e.kind >= 0 && !e.done) { e.done = true; bag.paint(e); } },
    packet(d) {
      if (d.k === 'stall') { mine = d; if (!other) { if (d.open) title = null; draw(); if (at >= 0 && state === MODIFY && !d.offers[at]) done(); } return true; }
      if (d.k === 'sview') { if (!d.offers) { if (other?.name === d.name) shut(); return true; } if (other?.name !== d.name && asked !== d.name) return true; asked = ''; done(); other = d; list.open().then(draw).catch(fail); return true; }
      if (d.k === 'shops') { shops = d.l; if (d.open) { tab = 0; toggle(true); } if (board.on) table(); return true; } if (d.k === 'swares') { wares = d.l; if (board.on) { table(); board.send('SetCompleteReceiveList', true); if (d.q && !d.l.length) system('Nenhuma loja aberta vende esse item.'); } return true; }
      if (d.k === 'case') { goods = d.l; store(); return true; } return d.k === 'sold';
    },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0])); const w = under(), i = Number(a[0]);
      if (name === 'OnShopTitleChanged') { title = String(a[0] ?? ''); return true; } if (name === 'OnClickProduct') { if (other) want(i); else register(i); return true; }
      if (name === 'OnClickOpenShop') { const t = String(title ?? mine?.title ?? '').trim(), go = v => { let s = v.slice(0, 44); title = null; ask({ k: 'sopen', title: s }); }; if (t) go(t); else field({ title: 'Nome da loja', label: 'Nome', max: 44 }, go); return true; } if (name === 'OnClickCloseShop') { ask({ k: 'sshut' }); return true; }
      if (name === 'OnClickProductType') { if (state === NEW && at >= 0) { type = i; picked = picked.slice(0, type === SINGLE ? 1 : SLOTS); fill(); } return true; }
      if (name === 'OnClickOk') { if (care.on) settle(); else if (buyer.on) pay(); else if (form.on) confirm(Number(a[0]) || 0, Number(a[1]) || 0, Number(a[2]) || 0); else return false; return true; }
      if (name === 'OnClickCancel') { if (care.on) close(); else if (buyer.on) done(); else if (form.on) { if (state === MODIFY) withdraw(); else done(); } else return false; return true; }
      if (name === 'OnClickSearchTab') { tab = i; sort = ''; if (a[1]) look(); return true; } if (name === 'OnClickAllShopList') { tab = 0; board.send('SelectTab', 0, false); look(); return true; } if (name === 'OnClickSearchItem') { const q = a[0]; if (!tab) { tab = 1; board.send('SelectTab', 1, false); } search(q); return true; }
      if (name === 'OnClickSortList') { flip = sort === i ? !flip : false; sort = i; table(); return true; } if (name === 'OnClickList') { const o = rowOf(i); if (o) { bag.toggle(true); visit(o.name); } return true; } if (name === 'OnClickWhisper' && board.on) { const o = rowOf(i); if (o) whisper(o.name); return true; } if (name === 'OnClickLetter' && board.on) { const o = rowOf(i); if (o) letter(o.name); return true; }
      if (name === 'OnTabSelected' && box.frame) { page = i; tip(null); store(); return true; } if (name === 'onClickList' && box.on) { const e = shown()[i]; if (e) { tip(null); ask({ k: 'cget', i: e.id }); box.send('UnSelectTile'); } return true; } if (name === 'onOverList' && box.on) { const e = shown()[i], n = box.at('mcGremoryCase') ?? box.frame; if (e?.it) tip(e.it, a.slice(1, 5).map(Number), n); else tip(null); return true; }
      if (name === 'CloseWindow' && w) { if (w === list) shut(); else if (w === form || w === buyer) done(); else if (w === care) close(); else { tip(null); w.show(false); } return true; }
      return /^(OnComplete\w+|OnOverList|OnOverProduct|SetSlotUIInfo|OnSearchItemTextChanged|OnClickSearchItem(List|TextInput)|onClickTextInput)$/.test(name) && all.some(w => w.on);
    },
  };
}
