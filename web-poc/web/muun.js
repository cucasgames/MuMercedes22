// Inventário de MUUN (tela PetInventoryFrame) e a troca da Monica (MuunExchange). As regras são todas do servidor; aqui só se pede.
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const CELL = 26, PAGE = 20, WORN = 3, PAGES = 5, DEALS = 3, MAIN = 'mcPetInventoryFrame', EQUIP = ['mcSlotFrame.slot_main_pet', 'mcSlotFrame.slot_sub_pet', 'mcHeroSlotFrame.slot_hero_pet'], HERO = 5;
export function muuns({ cli, S, system, bag, popup, store, changed }) {
  let list = {}, on = [], ride = -1, face = 0, page = 1, tip = null, goods = null, held = null, hand = null, offers = [], turn = 1; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'mu', ...o })), (p, n) => cli.m._poc_send(p, n));
  const win = screen({ S, file: 'PetInventoryFrame', id: null, z: 968, ready(w) {
    w.send('SetText', { Title: 'Inventário de MUUN', MainMuun: 'Principal', SubMuun: 'Secundário', HeroMuun: 'Herói', Sorting: '', PetBook: '' }); w.send('LockSubEquipSlot', false); w.send('SetOwningHeroMuun', heroic()); w.send('InitFrameState'); w.send('SetAppearType', face ? 1 : 0); goods = S.blank(w.at(MAIN), 'itens', 5000); goods.o.hitTestDisable = true;
  } });
  const heroic = () => Object.values(list).some(it => it.kind === HERO); // SetOwningHeroMuun, 0x009686C6: a casa do herói só aparece para quem tem um
  const deal = screen({ S, file: 'MuunExchange', id: null, z: 969, ready() {} });
  const hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.it, bag.who, bag.classes) : null, e?.r, goods); };
  // Onde fica cada casa, medida no próprio filme.
  function area(at) { const c = win.at(`${MAIN}.${at < WORN ? EQUIP[at] : 'psSlot' + (at - WORN) % PAGE}.isSlot`), h = goods.world(); if (!c) return null; const m = c.world(); return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], CELL * m[0] / h[0], CELL * m[3] / h[3]]; }
  const shownAt = () => [0, 1, ...(heroic() ? [2] : []), ...Array.from({ length: PAGE }, (_, i) => WORN + (page - 1) * PAGE + i)];
  const under = () => { const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return shownAt().find(p => { const r = area(p); return r && x >= r[0] && y >= r[1] && x < r[0] + r[2] && y < r[1] + r[3]; }) ?? null; };
  function paint() {
    if (!win.on) return; const keep = new Set(); for (const p of shownAt()) {
      const it = list[p], r = it && held !== p && area(p); if (!r) continue; const key = [p, it.id, ...r.map(Math.round)].join(); keep.add(key); let e = icons.get(key); if (!e) icons.set(key, e = bag.make(goods, 'm' + key, p + 1, { ...it, dur: 1 }, r)); e.it = it; e.at = p; e.r = r; // o tamanho do modelo não muda com a casa: só o ponto em que ele pisa (0x014C2726)
    } for (const [k, e] of icons) if (!keep.has(k)) { if (tip === e) hint(null); e.node.drop(); icons.delete(k); }
  }
  const turnTo = n => { page = Math.max(1, Math.min(PAGES, n)); hint(null); win.send('SetCurrentPage', page); paint(); };
  function drop() { hand?.node.drop(); hand = null; held = null; paint(); }
  function lift(p) { const it = list[p]; if (!it) return; hint(null); held = p; const [, , w, h] = area(p); hand = bag.make(goods, 'mao', 900, { ...it, dur: 1 }, [0, 0, w, h]); hand.w = w; hand.h = h; paint(); follow(); }
  function follow() { if (!hand) return; const h = goods.world(), n = hand.node; n.x = (S.mouse[0] - h[4]) / h[0] - hand.w / 2; n.y = (S.mouse[1] - h[5]) / h[3] - hand.h / 2; n.fit(); }
  // Juntar gasta o item: a tela pergunta antes. Mover não.
  function put(to) { const a = held; if (a === null) return; drop(); if (to === null || to === a) return; if (!list[to]) return ask({ op: 'move', a, b: to }); question(popup(), 'MUUN', `${list[a].name} vai ser gasto<BR>em ${list[to].name}. Continuar?`, yes => { if (yes) ask({ op: 'move', a, b: to }); }); }
  function click(right) { const p = under(); if (bag.held) { const a = bag.held.from; bag.release(); if (p !== null && list[p]) ask({ op: 'life', a, b: p }); else system('Solte uma Jewel of Life em cima de um MUUN.'); return; } if (held !== null) return right ? drop() : put(p); if (p === null || !list[p]) return; if (right) { hint(null); ask({ op: 'flip', a: p }); } else lift(p); }
  function deals() { const l = offers.slice((turn - 1) * DEALS, turn * DEALS); deal.send('SetCurrentPage', turn, l.length, l.map(([need, n, out, evo]) => `${need} x${n};${evo ? `Pedra: ${evo}` : out}`).join(';')); }
  const shut = () => { if (!win.on) return false; drop(); hint(null); win.show(false); return true; }, away = () => { if (!deal.on) return false; deal.show(false); return true; };
  const toggle = () => shut() || win.open().then(() => { win.send('SetOwningHeroMuun', heroic()); turnTo(page); bag.toggle(true); }).catch(e => { console.error(e); system('A tela não abriu.'); });
  return {
    win, deal, toggle, close: () => away() || shut(), hide() { away(); shut(); list = {}; on = []; }, area, get list() { return list; }, get on() { return on; }, get ride() { return ride; }, mount: a => ask({ op: 'ride', a }), get page() { return page; }, get held() { return held; },
    sink: () => win.on && win.inside() ? { inside: () => true, sell: () => click(false) } : null,
    packet(d) {
      if (d.k === 'muun') { list = d.l; on = d.on; ride = d.ride ?? -1; face = d.face ?? 0; if (win.on) win.send('SetOwningHeroMuun', heroic()); changed(); if (held !== null && !list[held]) drop(); for (const e of icons.values()) if (tip === e) hint(null); paint(); return true; }
      if (d.k === 'monica') { offers = d.l; turn = 1; deal.open().then(() => { deal.send('Init', 'Vendor Monica', 'Troco Wizardry Stones por pedras de evolução.', Math.ceil(offers.length / DEALS), 'Você entrega', 'Você recebe', 'Trocar'); deals(); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return win.born(a[0]) || deal.born(a[0]);
      if (deal.on && deal.inside()) { const step = name === 'onClickprevBtn' ? -1 : name === 'onClicknextBtn' ? 1 : 0; if (step) { turn = Math.max(1, Math.min(Math.ceil(offers.length / DEALS), turn + step)); deals(); return true; } if (name === 'onClickExchangeBtn') { const n = (turn - 1) * DEALS + Number(a[0]), o = offers[n]; if (o) question(popup(), 'Vendor Monica', `Trocar ${o[1]} ${o[0]} <BR>por ${o[2]}${o[3] ? ` (${o[3]})` : ""}?`, yes => { if (yes && deal.on) ask({ op: 'trade', n }); }); return true; } if (name === 'CloseWindow') return away(); }
      if (held !== null && store()?.inside() && name === 'requestItemSlotClick') { const a = held; drop(); question(popup(), 'Vender', list[a].sell ? `Vender ${list[a].name}<BR>por ${list[a].sell.toLocaleString('pt-BR')} zen?` : `Vender ${list[a].name}?`, yes => { if (yes) ask({ op: 'sell', a }); }); return true; }
      if (name === 'OnChangedAppearType') { const n = Number(a[0]) === 1 ? 2 : 0; if (n !== face) ask({ op: 'face', a: n }); return true; } // qual MUUN acompanha: 0 o principal, 1 o herói (0x00968806)
      if (!win.on || !win.inside()) return false; if (name === 'onClickprevBtn' || name === 'onClicknextBtn') { turnTo(page + (name === 'onClicknextBtn' ? 1 : -1)); return true; } if (name === 'CloseWindow') { shut(); return true; } if (/^(EQUIP)?SlotInfo$/i.test(name)) return true;
      const m = /requestItemSlot(\w+)$/.exec(name); if (!m) return false; if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') hint(held !== null || bag.held ? null : [...icons.values()].find(e => e.at === under()) ?? null); else if (m[1] === 'Click') click(false); else if (m[1] === 'ClickR') click(true); return true;
    },
    tick() { if (deal.on) deal.fit(); if (!win.on) return; if (win.fit()) paint(); follow(); },
  };
}
