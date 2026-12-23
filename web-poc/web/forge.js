// Harmonia (tela HarmonyMix) e encaixes (tela SocketMix) do cliente. Materiais, chance, zen e resultado vêm sempre do servidor.
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const CELL = 26, SLOT = 53, RED = '#FF3319', head = t => `<FONT color='#ffaa00' size='12'>${t}</FONT><BR>`, soft = t => `<FONT color='#d2d2d2'>${t}</FONT><BR>`, money = n => n.toLocaleString('en-US');
// Ordem das abas: HARMONY_MIX_TYPE_* e UI_STATE_* das próprias telas. [receita, nome, itens principais, título de cima, título de baixo, explicação, pergunta antes de fazer]
const HARMONY = [
  ['dar', 'Dar opção de harmonia', 1, 'Item e pedra de harmonia', '', ''],
  ['tirar', 'Retirar a harmonia', 1, 'Item e pedra de refino', 'Resultado', 'Tira todas as opções de harmonia do item. Usa 1 pedra de refino maior e 200.000 de zen por opção.', 'As opções de harmonia vão sumir. Continuar?'],
  ['refinar', 'Criar pedra de refino', 4, 'Itens +4 ou mais (até 4)', 'Resultado', 'Transforma armas e armaduras em pedra de refino. Item excelente: 50% de chance da maior. Os outros: 20% de chance da menor.', 'Os itens serão destruídos. Continuar?'],
  ['purificar', 'Purificar a pedra bruta', 4, 'Pedras brutas (até 4 pilhas)', 'Resultado', 'Cada pedra bruta tem 80% de chance de virar uma pedra de harmonia. Custa 50.000 de zen por pedra.'],
], SOCKET = [
  ['melhorar', 'Melhorar item com encaixe', 1, 'Item com encaixe', 'Materiais', '', 'Se falhar, os materiais são perdidos. Continuar?'],
  ['semente', 'Extrair semente', 2, 'Item de conjunto e item excelente', 'Materiais', '', 'Os dois itens serão destruídos. Continuar?'],
  ['esfera', 'Criar esfera', 1, 'Semente', 'Materiais'], ['por', 'Encaixar esfera', 2, 'Item e esfera', 'Materiais'], ['tirarEsfera', 'Tirar esfera', 1, 'Item com esfera', 'Materiais'],
  ['subir', 'Melhorar esfera', 2, 'Duas esferas do mesmo nível', 'Materiais', '', 'Se falhar, as duas esferas são perdidas. Continuar?'], ['apagar', 'Reduzir encaixes', 1, 'Item com mais de 3 encaixes vazios', 'Materiais', '', 'O item vai ficar com três encaixes vazios. Continuar?'],
];
export function forge({ cli, S, system, bag, play, popup }) {
  let side = 0, tab = -1, at = [], slot = -1, quote = null, brewed = null, busy = false, goods = [], tip = null, veil = false; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const text = h => ({ Title: 'Pedra de harmonia', MixListTitle: 'Combinações', ...h }), layer = (w, i) => { goods[i] = S.blank(w.at(i ? 'mcSocketMix' : 'mcHarmonyMix'), 'itens', 5000); goods[i].o.hitTestDisable = true; };
  const win = [
    screen({ S, file: 'HarmonyMix', id: null, z: 976, ready(w) {
      w.send('SetText', text({ ChangeOptionTitle: 'Dar opção', ChangeOptionDesc: 'Item +9 ou mais, excelente, de conjunto ou com encaixe. Sorteia de 1 a 3 opções; você escolhe se fica com elas.', RemoveOptionTitle: 'Retirar opção', RemoveOptionDesc: 'Limpa as opções de harmonia do item.', RefiningStoneTitle: 'Pedra de refino', RefiningStoneDesc: 'Largue a pedra de refino em cima de um item com três opções altas para reforçá-las.', ChanceInfo: 'A chance aparece antes de combinar.' }));
      layer(w, 0); w.send('CreateTab', HARMONY.map(([, Name], Index) => ({ Index, Name }))); w.send('ChangeTab', -1);
    } }),
    screen({ S, file: 'SocketMix', id: null, z: 977, ready(w) {
      w.send('initFixedTextObj', { DefaultPageText: head('Encaixes') + soft('Escolha uma combinação na lista ao lado.<BR><BR>Ao pôr o item principal, os outros materiais são tirados da mochila sozinhos.'), WindowTitle: 'Encaixes', MixListTitle: 'Combinações', ExpectedResultTitle: 'Resultado', MixStartBtn: 'Combinar', SocketInfoTitle: 'Encaixes do item', ConfirmBtn: 'Confirmar', SocketInfoBtn: 'Escolher encaixe' });
      w.send('initSrcBlockTextObj', Object.fromEntries(SOCKET.flatMap(([, , , a, b], i) => [['mainSrcTitle' + i, a], ['subSrcTitle' + i, b]]))); w.send('addMixList', SOCKET.map(r => r[1])); w.send('SetChanceInfoText', 'A chance aparece antes de combinar.'); w.send('SetVisibleBackground2', true); layer(w, 1); w.send('setUIState', -1);
    } }),
  ];
  const row = () => (side ? SOCKET : HARMONY)[tab], w = () => win[side], on = () => win[0].on || win[1].on, wipe = () => { for (const e of icons.values()) e.node.drop(); icons.clear(); }, lend = () => bag.lend(on() ? at : []);
  const hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods[side]); };
  const consult = more => ask({ k: 'forge', mix: row()[0], at, ...(slot >= 0 && { slot }), ...more });
  const page = () => 'mcHarmonyMix.' + (tab ? 'mcMixPage' : 'mcOptionProvidePage'), spots = () => side ? { main: i => 'mcSocketMix.mcMainSrcBlock.SrcSlot' + i, sub: i => 'mcSocketMix.mcSubSrcBlock.SrcSlot' + i, out: () => 'mcSocketMix.mcResultBlock.ResultSlot' } : { main: i => `${page()}.mcSourceBlock.mcSlot${i}`, sub: i => `${page()}.mcSourceBlock.mcSlot${row()[2] + i}`, out: i => tab ? `${page()}.mcResultBlock.mcSlot${i}` : null };
  function area(name) { const c = name && w().at(name); if (!c) return null; const m = c.world(), h = goods[side].world(); return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], SLOT, SLOT]; }

  function clear() { at = []; slot = -1; quote = null; brewed = null; busy = false; veil = false; lend(); hint(null); lay(); }
  function choose(i) { tab = i; if (side) w().send('setUIState', i); else { w().send('ChangeTab', i); if (i < 0) { at = []; quote = null; wipe(); return lend(); } } clear(); }
  // Página vazia: casas, títulos e explicação da receita.
  function lay() {
    const r = row(); wipe(); if (!r) return; const sub = quote?.sub ?? [], n = r[2];
    if (side) { w().send('setMainSrcSlotPos', n); w().send('setSubSrcSlotPos', sub.length); w().send('setRequireZen', '', true); w().send('setSuccessRate', '', 0); }
    else w().send('InitPage', { PageType: tab, MainSlotCount: n, SubSlotCount: tab < 2 ? 1 : 0, SlotTitle: r[3], MainSlotQuantity: `0 / 1`, SubSlotInfoList: [{ Icon: 1, Quantity: '' }], CurrentOptionTitle: 'Opções de agora', NewOptionTitle: 'Opções novas', MixButtonLabel: tab ? 'Combinar' : 'Aceitar', ProvideButtonLabel: 'Sortear', DescTitle: r[1], Desc: r[5], IsHTMLDesc: false, ResultSlotCount: 1, ResultSlotTitle: r[4] });
    buttons(); draw();
  }
  const ready = () => !!quote && !quote.why && !quote.wait && !quote.short && bag.zen >= quote.zen && !busy;
  function buttons() { if (side) return; w().send('SetEnableMixButton', tab, tab ? ready() : !!brewed && !busy); if (!tab) w().send('UpdateProvideButtonState', ready(), 0); }
  const lines = l => Array.from({ length: 3 }, (_, i) => l[i] ? { OptionType: l[i][0], OptionValue: '', OptionMaxValue: l[i][1] === '' ? '' : `máx. ${l[i][1]}` } : { OptionType: '', OptionValue: '', OptionMaxValue: '' });
  function draw() {
    const r = row(); if (!on() || !r) return; const q = quote && !quote.wait ? quote : null, sub = q?.sub ?? [], P = spots(), zen = q ? `Zen: ${money(q.zen)}` : '', rate = q ? `Chance: ${q.rate || '20 a 50'}%` : '', paid = !q || bag.zen >= q.zen, count = k => at[k] === undefined ? '0 / 1' : bag.bag[at[k]]?.stack ? String(bag.bag[at[k]].dur) : '1 / 1';
    if (side) {
      w().send('setMainSrcSlotPos', r[2]); w().send('setSubSrcSlotPos', sub.length); for (let i = 0; i < r[2]; i++) w().send('setSrcSlotText', 0, i, at[i] === undefined ? 0 : 1, 1); sub.forEach((s, i) => w().send('setSubSrcSlotText', i, s.have, s.need)); w().send('setRequireZen', zen, paid); w().send('setSuccessRate', rate, 1);
    } else {
      const info = Array.from({ length: r[2] }, (_, k) => ({ MainSlotQuantity: count(k) })); w().send('SetMainItems', { PageType: tab, MainSlotInfoList: info }); if (tab < 2) w().send('SetSubItems', { PageType: tab, MainSlotCount: r[2], SubSlotCount: 1, SubSlotInfoList: [sub[0] ? { Icon: 1, Quantity: `<font color='${sub[0].have >= sub[0].need ? '#FFFFFF' : RED}'>${sub[0].have} / ${sub[0].need}</font>` } : { Icon: 1, Quantity: '' }] });
      const cost = `<font color='${paid ? '#FFFFFF' : RED}'>${zen}</font>`, odds = `<font color='#FFCC19'>${rate}</font>`; if (tab) w().send('SetResultItems', { PageType: tab, ResultSlotCount: Math.max(1, q?.result.length ?? 1), ResultSlotInfoList: [{ Icon: 1 }, { Icon: 1 }], ResultDesc0: cost, ResultDesc1: odds }); else { w().send('SetResultDesc1', 0, cost); w().send('SetResultDesc2', 0, q && !q.sub.length ? '' : odds); }
      if (!tab && q && !brewed) w().send('SetCurrentOptionInfo', { PageType: 0, OptionInfoList: lines(q.now ?? []) }); buttons();
    }
    const list = [...at.map((k, i) => [P.main(i), bag.bag[k]]), ...(veil ? [] : sub.map((s, i) => [P.sub(i), s.view])), ...(q?.result ?? []).map((it, i) => [P.out(i), it])], keep = new Set();
    for (const [name, it] of list) { const a = it && area(name); if (!a) continue; const key = [name, it.id, it.lv, it.exc, it.set].join(); keep.add(key); let e = icons.get(key); if (!e) icons.set(key, e = bag.make(goods[side], 'f' + key, icons.size + 1, { ...it, dur: 1 }, [0, 0, it.w * CELL, it.h * CELL])); e.shown = it; e.r = a; e.main = name.startsWith(P.main('')) ? +name.at(-1) : -1; const k = Math.min(1.25, (SLOT - 6) / Math.max(it.w, it.h) / CELL), n = e.node; n.sx = n.sy = k; n.x = a[0] + (SLOT - it.w * CELL * k) / 2; n.y = a[1] + (SLOT - it.h * CELL * k) / 2; n.fit(); }
    for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); }
  }
  // Casa debaixo do cursor, pelo desenho das peças.
  function under() { const h = goods[side].world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return [...icons.values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null; }
  function grab(from) { const it = bag.bag[from]; if (!it || busy) return; hint(null); if (!row()) return system('Escolha uma combinação na lista.'); if (at.includes(from)) return; at = at.length < row()[2] ? [...at, from] : [from]; brewed = null; if (at.length === 1) slot = -1; lend(); consult(); }
  function start() {
    if (busy || !quote) return; if (quote.wait) return system('Falta um item.'); if (quote.short) return system('Faltam materiais.'); if (bag.zen < quote.zen) return system('Zen insuficiente.'); const go = () => { busy = true; buttons(); consult({ go: true }); }, warn = row()[6]; if (!warn) return go(); question(popup(), row()[1], warn, yes => { if (yes && on()) go(); });
  }
  function close(tell = true) { if (!on()) return false; win[0].show(false); win[1].show(false); wipe(); hint(null); at = []; quote = null; brewed = null; busy = false; tab = -1; lend(); if (tell) bag.toggle(false); return true; }
  return {
    win, get side() { return side; }, get tab() { return tab; }, get at() { return at; }, get quote() { return quote; }, get brewed() { return brewed; }, get icons() { return icons; }, get open() { return on(); }, choose, grab, start, close, hide: () => close(false),
    keep() { if (brewed && !busy) { busy = true; buttons(); consult({ keep: true }); } }, pickSlot(i) { if (i !== slot && at.length) { slot = i; consult(); } },
    sink: () => on() ? { inside: () => w().inside(), sell() { const p = bag.held?.from; bag.release(); if (p >= 12 && p < 76) grab(p); else system('Guarde o item na mochila primeiro.'); }, grab } : null,
    packet(d) {
      if (d.k === 'anvil') { close(false); side = d.side; win[side].open().then(() => { bag.toggle(true); choose(d.pick ? HARMONY.findIndex(r => r[0] === d.pick) : -1); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; } if (d.k === 'anvilbye') { close(); return true; }
      if (d.k === 'forge') { if (!on() || d.mix !== row()?.[0]) return true; if (d.why) { system(d.why); at = d.at ?? []; quote = null; lend(); if (at.length) consult(); else lay(); return true; } const first = !quote; at = d.at; quote = d; slot = d.slot ?? -1; if (side && d.holes) { if (first) w().send('setSocketInfoPopup', d.holes.map((t, i) => `Encaixe ${i + 1}: ${t}`)); w().send('setRadioDiable', d.holes.map(t => (t === 'vazio') === d.full)); } draw(); return true; }
      if (d.k === 'brew') { busy = false; brewed = d; w().send('SetCurrentOptionInfo', { PageType: 0, OptionInfoList: lines(d.now) }); w().send('SetNewOptionInfo', { PageType: 0, OptionInfoList: lines(d.next) }); play('eMix'); consult(); return true; }
      if (d.k === 'forged') { play(d.good ? 'eMix' : 'eBreak'); system(d.text); if (side) w().send('clearSocketInfo'); clear(); return true; } return false;
    },
    changed() { if (on() && at.some(k => !bag.bag[k])) clear(); else if (on() && quote) draw(); },
    external(name, ...a) {
      if (name === 'UIInit') return win.some(w => w.born(a[0])); if (!on()) return false;
      if (name === 'OnSelectedTab') { choose(a[0]); return true; } if (name === 'OnClickRetry') { start(); return true; } if (name === 'OnClickMixStart' && !side) { if (tab) start(); else this.keep(); return true; } if (/^OnCompleteLoad(MixPage|OptionProvidePage)$/.test(name)) return true;
      if (side) { if (name === 'mixScrollingListChange') { if (a[0] !== tab && a[0] >= 0) choose(a[0]); return true; } if (name === 'ClickBtnMixStart') { start(); return true; } if (name === 'IsRenderSubBlock') { veil = !a[0]; draw(); return true; } if (name === 'SelectedSocketIdx') { if (a[0] >= 0) this.pickSlot(a[0]); return true; } if (/^(SetSlotSize|SetSrcSlotPos|SetResultSlotPos|SocketInfoOpened)$/.test(name)) return true; }
      if (/SetSlotUIInfo$/.test(name)) return !side; const m = /requestItemSlot(\w+)$/.exec(name); if (m && w().inside()) { if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') hint(bag.held ? null : under()); else if (bag.held) { const p = bag.held.from; bag.release(); if (p >= 12 && p < 76) grab(p); } else if (m[1] === 'ClickR' && !busy) { const e = under(); if (e?.main >= 0) { at = at.filter((_, i) => i !== e.main); quote = null; brewed = null; lend(); if (at.length) consult(); else clear(); } } return true; }
      if (name === 'CloseWindow' && w().inside()) { close(); return true; } return false;
    },
    tick() { if (!on()) return; if (!bag.open) return close(false); if (w().fit()) draw(); },
  };
}
