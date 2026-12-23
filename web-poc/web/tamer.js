// Treinador de bichos: a tela GuardianMix do cliente. Materiais, chances e resultados vêm sempre do servidor.
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const CELL = 26, RED = '#FF3319', money = n => n.toLocaleString('en-US'), MAIN = 'mcGuardianMix.mcMainSrcBlock.mcSrcSlot', OUT = 'mcGuardianMix.mcResultBlock.mcResultSlot', sub = i => `mcGuardianMix.mcSubSrcBlock.mcSrcSlot${i}`;
export function tamer({ cli, S, system, bag, play, popup }) {
  let list = [], tab = -1, at = -1, quote = null, busy = false, tip = null, goods = null; const icons = new Map(), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const mix = screen({ S, file: 'GuardianMix', id: null, z: 977.7, ready(w) {
    w.send('SetText', { Title: 'Treinador de bichos', MixListTitle: 'Misturas', ResultTitle: 'Resultado', MixButtonLabel: 'Misturar', Description: 'Escolha uma mistura na lista.<BR><BR>Depois clique com o botão direito no bicho, no espírito ou no selo que está na mochila. Os outros materiais entram sozinhos.' });
    w.send('SetChanceInfoText', 'A chance aparece antes de misturar.'); w.send('SetVisibleBackground2', true); goods = S.blank(w.at('mcGuardianMix'), 'itens', 5000); goods.o.hitTestDisable = true;
  } });
  const row = () => list[tab], lend = () => bag.lend(mix.on && at >= 0 ? [at] : []), wipe = () => { for (const e of icons.values()) e.node.drop(); icons.clear(); }, hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods); };
  function area(name) { const c = mix.at(name), h = goods.world(); if (!c) return null; const m = c.world(), n = 46 * m[0] / h[0]; return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], n, n]; }
  function paint(entries) {
    const keep = new Set(); for (const [name, it, tag] of entries) {
      const a = it && area(name); if (!a) continue; const key = [name, it.id, it.lv].join(); keep.add(key); let e = icons.get(key); if (!e) icons.set(key, e = bag.make(goods, 'e' + key, icons.size + 1, { ...it, dur: 1 }, [0, 0, it.w * CELL, it.h * CELL])); e.shown = it; e.r = a; e.tag = tag;
      const k = Math.min(1.25, (a[2] - 4) / Math.max(it.w, it.h) / CELL), n = e.node; n.sx = n.sy = k; n.x = a[0] + (a[2] - it.w * CELL * k) / 2; n.y = a[1] + (a[2] - it.h * CELL * k) / 2; n.fit();
    } for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); }
  }
  const under = () => { const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return [...icons.values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null; };
  function draw() {
    if (!mix.on || !row()) return; const q = quote, n = q?.sub.length ?? 0, text = s => `<font color='${s.have >= s.need ? '#FFFFFF' : RED}'>${s.have} / ${s.need}</font>`;
    mix.send('InitSlot', { MainSlotTitle: 'Item principal', SubSlotTitle: 'Materiais', MainSlotQuantity: '', SubSlotCount: Math.max(1, n), SubSlotQuantity: '' });
    if (q) mix.send('SetSlot', { MainSlotIcon: 0, MainSlotQuantity: '1 / 1', SubSlotCount: Math.max(1, n), SubSlotInfoList: q.sub.map(s => ({ Icon: 0, Quantity: text(s) })), RequireZen: `<font color='${bag.zen >= q.zen ? '#FFFFFF' : RED}'>Zen: ${money(q.zen)}</font>`, SuccessRate: `<font color='#FFCC19'>Chance: ${q.rate}%</font>`, ResultSlotIcon: 1 });
    paint(q ? [[MAIN, bag.bag[at], 'main'], ...q.sub.map((s, i) => [sub(i), s.view]), [OUT, q.out]] : []);
  }
  function clear() { at = -1; quote = null; busy = false; hint(null); lend(); draw(); }
  function choose(i) { tab = i; if (i < 0) { wipe(); at = -1; quote = null; return lend(); } clear(); if (row()[2]) system(row()[2]); }
  function grab(from) { if (!bag.bag[from] || busy) return; hint(null); if (!row()) return system('Escolha uma mistura na lista.'); at = from; quote = null; lend(); ask({ k: 'tame', mix: row()[0], at }); }
  function start() { if (busy) return; if (!quote) return system('Coloque o item principal.'); if (quote.short) return system('Faltam materiais.'); if (bag.zen < quote.zen) return system('Zen insuficiente.'); const go = () => { busy = true; ask({ k: 'tame', mix: row()[0], at, go: true }); }; if (!row()[2]) return go(); question(popup(), row()[1], `${row()[2]} Continuar?`, yes => { if (yes && mix.on) go(); }); }
  function close(tell = true) { if (!mix.on) return false; mix.show(false); wipe(); hint(null); at = -1; quote = null; busy = false; tab = -1; bag.lend([]); if (tell) bag.toggle(false); return true; }
  return {
    get open() { return mix.on; }, mix, get tab() { return tab; }, get at() { return at; }, get quote() { return quote; }, get icons() { return icons; }, choose, grab, start, close: () => close(), hide() { close(false); },
    sink: () => mix.on ? { inside: () => mix.inside(), sell() { const p = bag.held?.from; bag.release(); if (p >= 12 && p < 236) grab(p); else system('Guarde o item na mochila primeiro.'); }, grab } : null,
    packet(d) {
      if (d.k === 'tamer') { list = d.list; mix.open().then(() => { bag.toggle(true); mix.send('SetMinMaxTab', 0, list.length); mix.send('CreateTab', list.map((r, i) => ({ Index: i, Name: r[1] }))); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; } if (d.k === 'tamerbye') { close(); return true; }
      if (d.k === 'tame') { if (!mix.on || d.mix !== row()?.[0]) return true; busy = false; if (d.why) { system(d.why); clear(); return true; } at = d.at; quote = d; draw(); return true; }
      if (d.k === 'tamed') { play(d.good ? 'eMix' : 'eBreak'); system(d.text); if (mix.on) { clear(); if (d.at >= 0 && d.mix === 'nivel') setTimeout(() => mix.on && bag.bag[d.at] && grab(d.at), 200); } return true; } return false;
    },
    changed() { if (mix.on && at >= 0 && !bag.bag[at]) clear(); else if (mix.on && quote) draw(); },
    external(name, ...a) {
      if (name === 'UIInit') return mix.born(a[0]); if (!mix.on) return false; if (name === 'OnSelectedTab') { if (Number(a[0]) !== tab) choose(Number(a[0])); return true; } if (name === 'OnClickMixStart') { start(); return true; } if (/^Set(MainSlot|SubSlot|ResultSlot)UIInfo$/.test(name)) return true;
      const m = /_?requestItemSlot(\w+)$/.exec(name); if (m && mix.inside()) { if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') hint(bag.held ? null : under()); else if (bag.held) { const p = bag.held.from; bag.release(); if (p >= 12) grab(p); } else if (m[1] === 'ClickR' && !busy && under()?.tag === 'main') clear(); return true; }
      if (name === 'CloseWindow' && mix.inside()) { close(); return true; } return false;
    },
    tick() { if (mix.on) { if (!bag.open) close(false); else if (mix.fit()) draw(); } },
  };
}
