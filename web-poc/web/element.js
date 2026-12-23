// Pentagrama e errtels: a tela ElementalMix (misturas do Adniel) e a tela Pentagram (encaixes e números) do cliente. Materiais, chances e resultados vêm sempre do servidor.
// Tabela dos cinco elementos: 0x00956C6C. Confirmações e recusas: 0x009544AB.
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const CELL = 26, SLOT = 53, RED = '#FF3319', LUCKY = 14 * 512 + 189, CHAOS = 14 * 512 + 190, SCROLL = 14 * 512 + 316, BODY = 236, KINDS = ['Anger', 'Blessing', 'Integrity', 'Divinity', 'Radiance'];
const head = t => `<FONT color='#ffaa00' size='12'>${t}</FONT><BR>`, soft = t => `<FONT color='#d2d2d2'>${t}</FONT><BR>`, money = n => n.toLocaleString('en-US'), html = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
const NORMAL = 0, RANKUP = 1, ELEMENT = 2, OPTION = 3, SUBS = 4; // CHARMSPACE_STATE_*
export function elemental({ cli, S, system, bag, play, popup }) {
  let list = [], tab = -1, at = [], slot = -1, charm = 0, el = 0, quote = null, busy = false, tip = null, veil = false, goods = [], look = null, book = null; const icons = [new Map(), new Map()], ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const M = 'mcElementalMix.', layer = (w, i, name) => { goods[i] = S.blank(w.at(name), 'itens', 5000); goods[i].o.hitTestDisable = true; };
  const mix = screen({ S, file: 'ElementalMix', id: null, z: 978, ready(w) {
    w.send('InitFixedTextObj', { WindowTitle: 'Mistura elemental', MixListTitle: 'Combinações', SourceSpaceTitle: 'Materiais', CharmSpaceTitle: 'Talismã elemental', MixStartBtnName: 'Combinar', MixResultSpaceTitle: 'Resultado', RankUpGuide: 'O errtel ganha um posto novo com opção sorteada e volta ao nível 0. O segundo errtel é consumido.', RankUpGuideTitle: 'Subir o posto', ElementalChangeGuide: 'Escolha o elemento novo.', ElementalChangeTitle: 'Trocar o elemento' });
    w.send('SetDefaultPageText', head('Mistura elemental') + soft('Escolha uma combinação na lista ao lado.<BR><BR>Ao pôr o item principal, os outros materiais são tirados da mochila sozinhos.<BR><BR>O talismã entra com o botão direito.')); w.send('SetChanceInfoText', 'A chance aparece antes de combinar.'); w.send('SetVisibleBackground2', true); w.send('SetElementalOptionTitle', 'Opção elemental'); w.send('SetElementalOptionText', 'Escolha a opção no botão ao lado.'); layer(w, 0, 'mcElementalMix');
  } });
  const pent = screen({ S, file: 'Pentagram', id: null, z: 979, ready(w) { w.send('InitText', 'Pentagrama', 'Informações', 'Elementos', 'Fraco', 'Igual', 'Forte', 'Tirar um errtel pode destruí-lo.'); w.send('InitAttributeText', 'Fogo', 'Água', 'Terra', 'Vento', 'Trevas'); layer(w, 1, 'mcPentagram'); } });
  const row = () => list[tab], wipe = i => { for (const e of icons[i].values()) e.node.drop(); icons[i].clear(); }, lend = () => bag.lend(mix.on ? at : []), aid = () => charm ? [LUCKY, CHAOS][charm - 1] : 0;
  const hint = (e, i = 0) => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.shown, bag.who, bag.classes) : null, e?.r, goods[i]); }, consult = more => ask({ k: 'meld', mix: row()[0], at, slot, charm, el, ...more });
  function area(w, i, name) { const c = w.at(name); if (!c) return null; const m = c.world(), h = goods[i].world(), n = i ? CELL * m[0] / h[0] : SLOT; return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], n, n]; }
  function paint(w, i, entries) {
    const keep = new Set(), all = icons[i]; for (const [name, it, tag] of entries) {
      const a = it && area(w, i, name); if (!a) continue; const key = [name, it.id, it.lv, it.el].join(); keep.add(key); let e = all.get(key); if (!e) all.set(key, e = bag.make(goods[i], 'e' + key, all.size + 1, { ...it, dur: 1 }, [0, 0, it.w * CELL, it.h * CELL])); e.shown = it; e.r = a; e.tag = tag; const k = Math.min(1.25, (a[2] - 6) / Math.max(it.w, it.h) / CELL), n = e.node; n.sx = n.sy = k; n.x = a[0] + (a[2] - it.w * CELL * k) / 2; n.y = a[1] + (a[2] - it.h * CELL * k) / 2; n.fit();
    } for (const [k, e] of all) if (!keep.has(k)) { e.node.drop(); all.delete(k); }
  }
  const under = i => { const h = goods[i].world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; return [...icons[i].values()].find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null; };

  // ---- misturas
  const state = subs => { const k = row()[0]; return subs > 4 ? SUBS : k === 'posto' ? RANKUP : k === 'elemento' ? ELEMENT : k === 'opcaoNivel' || k === 'opcaoTirar' ? OPTION : row()[4] ? NORMAL : SUBS; };
  function clear() { at = []; slot = -1; charm = 0; el = 0; quote = null; busy = false; veil = false; lend(); hint(null); if (tab >= 0) { mix.send('SetUIState', 1); mix.send('ClearRadioButton'); mix.send('ClearNumTextAll'); mix.send('SetCharmSpaceState', state(0)); mix.send('SetRankUpGuideMessage', state(0) === RANKUP); if (state(0) !== NORMAL && state(0) !== RANKUP) mix.send('SetCharmSpaceState', state(0)); mix.send('InitElementalSelectBtn', 255); } draw(); }
  function choose(i) { tab = i; if (i < 0) { mix.send('SetUIState', 0); wipe(0); at = []; quote = null; return lend(); } clear(); if (row()[2]) system(row()[2]); }
  const ready = () => !!quote && !quote.why && !quote.wait && !quote.short && bag.zen >= quote.zen && !busy && (row()[0] !== 'elemento' || el > 0);
  function draw() {
    if (!mix.on || !row()) return; const q = quote && !quote.wait && !quote.why ? quote : null, sub = q?.sub ?? [], n = row()[3], cells = n + sub.length, first = Math.min(4, cells), more = Math.max(0, cells - 4), place = i => i < 4 ? `${M}SourceSlot${i}` : `${M}SubSourceSlot${more === 1 ? 0 : i - 4 + (more === 2 ? 1 : 0)}`;
    mix.send('SetSourceSlotPosByNumber', first); mix.send('SetSubSourceSlot', more); for (let i = 0; i < 4; i++) { const s = sub[i - n]; mix.send('SetSourceSlotText', i, i < n ? `${at[i] === undefined ? 0 : 1} / 1` : s ? `<font color='${s.have >= s.need ? '#FFFFFF' : RED}'>${s.have} / ${s.need}</font>` : ''); } sub.slice(4 - n).forEach((s, i) => mix.send('SetSourceSlotText', 7 + (more === 1 ? 0 : i + (more === 2 ? 1 : 0)), `<font color='${s.have >= s.need ? '#FFFFFF' : RED}'>${s.have} / ${s.need}</font>`));
    mix.send('SetNeedZenAndRate', q ? `<font color='${bag.zen >= q.zen ? '#FFFFFF' : RED}'>Zen: ${money(q.zen)}</font>` : '', q ? `<font color='#FFCC19'>Chance: ${q.rate}%</font>` : ''); mix.send('SetbtnMixStartState', !ready()); const lucky = q && charm ? q.charms.find(c => c.id === aid()) : null;
    paint(mix, 0, [...at.map((k, i) => [place(i), bag.bag[k], ['main', i]]), ...(veil ? [] : sub.map((s, i) => [place(n + i), s.view])), ...(lucky ? [[M + 'SlotChaosCharm', lucky.view, ['charm']]] : []), ...(q?.result ?? []).slice(0, 1).map(it => [M + 'SlotResult', it])]);
  }
  function grab(from) {
    const it = bag.bag[from]; if (!it || busy) return; hint(null); if (!row()) return system('Escolha uma combinação na lista.'); if (it.id === LUCKY || it.id === CHAOS) { const n = it.id === LUCKY ? 1 : 2; if (n > row()[4]) return system('Esta combinação não usa este talismã.'); if (!at.length) return system('Coloque o item principal primeiro.'); charm = charm === n ? 0 : n; return consult(); }
    if (at.includes(from)) return; at = at.length < row()[3] ? [...at, from] : [from]; if (at.length === 1) { slot = -1; el = 0; } lend(); consult();
  }
  function start() { if (busy || !quote) return; if (quote.wait) return system('Falta um item.'); if (quote.short) return system('Faltam materiais.'); if (bag.zen < quote.zen) return system('Zen insuficiente.'); if (row()[0] === 'elemento' && !el) return system('Escolha o elemento novo.'); const go = () => { busy = true; draw(); consult({ go: true }); }; if (!row()[2]) return go(); question(popup(), row()[1], `${row()[2]} Continuar?`, yes => { if (yes && mix.on) go(); }); }
  function close(tell = true) { if (!mix.on) return false; mix.show(false); wipe(0); hint(null); at = []; quote = null; busy = false; tab = -1; lend(); if (tell) bag.toggle(false); return true; }

  // ---- janela do pentagrama
  const seen = () => look === null ? null : bag.bag[look];
  async function view(p) { if (!bag.bag[p]?.pent) return; look = p; book = null; await pent.open(); bag.toggle(true); show(); }
  function hide() { if (!pent.on) return false; pent.show(false); wipe(1); hint(null, 1); look = null; book = null; return true; }
  function show() {
    const it = seen(); if (!it?.pent) return hide(); ask({ k: 'errtel', at: look, view: 1 }); const rank = e => e?.ert ? e.ert.filter(Boolean).length : 0; pent.send('SetSlotInfo', [...it.pent.map(e => e === -1 ? 0 : 1), ...it.pent.map(rank)].join()); pent.send('setBackSlotEnable', { slot0: false, slot1: false, slot2: false, slot3: false, slot4: it.pent[4] === -1 });
    const C = { a: '#7FB2FF', s: '#19FF7F', o: '#8C8C8C', y: '#FFCC19', r: '#CC7FFF' }, rows = l => l.map(([c, t]) => `<font color='${C[c]}'>${html(t)}</font><br>`).join(''), cut = it.tips ?? []; pent.send('SetPentagramInfoText', `<font color='#FFCC19'>${html(it.name)}${it.lv ? ' +' + it.lv : ''}</font><br><font color='#FFFFFF'>Dano elemental: ${it.dmg[0]} ~ ${it.dmg[1]}<br>Defesa elemental: ${it.def}</font><br>` + rows(cut.filter(([, t]) => /^(Elemento|Ataque contra|Defesa contra)/.test(t)))); pent.send('SetElementalInfoText', rows(cut.filter(([, t]) => !/^(Elemento|Ataque contra|Defesa contra)/.test(t)))); cells();
  }
  const cells = () => { const it = seen(); if (pent.on && it) paint(pent, 1, [...it.pent.map((e, k) => [`mcPentagram.mcSlotCtrl${k}.isSlot`, e?.view, ['cell', k]]), ['mcPentagram.isPentagramSlot', it, ['self']]]); };
  // Encaixa: pergunta antes, como no cliente (texto 3720).
  function insert(from, to) {
    const e = bag.bag[from], it = bag.bag[to]; if (!it?.pent) return; if (mix.on) return system('Não se mexe nos errtels durante a mistura.'); if (to === BODY) return system('Só se mexe nos errtels com o pentagrama na mochila. Tire-o do corpo primeiro.'); if (e.ert && e.el !== it.el) return system('O errtel e o pentagrama são de elementos diferentes.');
    question(popup(), e.ert ? 'Encaixar errtel' : 'Abrir a casa', e.ert ? 'Encaixar o errtel escolhido no pentagrama?' : 'Abrir a casa de Radiance deste pentagrama?', yes => { if (yes) cli.m._poc_item(from, to); });
  }
  function remove(k) { if (look === BODY) return system('Só se mexe nos errtels com o pentagrama na mochila. Tire-o do corpo primeiro.'); ask({ k: 'errtel', at: look, slot: k, odds: 1 }); }
  return {
    get open() { return mix.on; }, get seeing() { return look; }, mix, pent, get tab() { return tab; }, get at() { return at; }, get quote() { return quote; }, get icons() { return icons; }, get book() { return book; }, choose, grab, start, close: () => close() || hide(), hide() { close(false); hide(); }, view, insert, remove, SCROLL,
    sink: () => mix.on ? { inside: () => mix.inside(), sell() { const p = bag.held?.from; bag.release(); if (p >= 12 && p < 76) grab(p); else system('Guarde o item na mochila primeiro.'); }, grab } : null,
    packet(d) {
      if (d.k === 'altar') { hide(); list = d.list; mix.open().then(() => { bag.toggle(true); mix.send('AddMixList', list.map(r => r[1])); mix.send('SetMixScrollingListSelectedIndex', -1); choose(-1); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; } if (d.k === 'altarbye') { close(); return true; }
      if (d.k === 'meld') { if (!mix.on || d.mix !== row()?.[0]) return true; if (d.why) { system(d.why); at = d.at ?? []; quote = null; charm = 0; lend(); if (at.length) consult(); else draw(); return true; } const first = !quote || quote.wait; at = d.at; quote = d; slot = d.slot ?? -1; if (d.holes && first) mix.send('setSocketInfoPopup', d.holes.map((t, i) => ({ label: `Opção ${i + 1}: ${t || 'vazia'}`, disabled: !t }))); if (d.holes && slot >= 0) mix.send('SetElementalOptionText', d.holes[slot]); if (d.was && first) mix.send('InitElementalSelectBtn', d.was); draw(); return true; }
      if (d.k === 'melded') { play(d.good ? 'eMix' : 'eBreak'); system(d.text); if (mix.on) clear(); return true; }
      if (d.k === 'penta') { if (d.at === look && pent.on) { book = d; d.rows.forEach(([e, a, b, c], i) => pent.send('SetAttributeInfo', i, e, a, b, c)); } return true; }
      if (d.k === 'odds') { const it = bag.bag[d.at]?.pent?.[d.slot]; if (!it) return true; const go = bless => ask({ k: 'errtel', at: d.at, slot: d.slot, bless }); if (d.rate >= 100) question(popup(), 'Tirar errtel', 'O errtel pode ser tirado com segurança. Tirar?', yes => yes && go(false)); else if (d.bless) question(popup(), 'Tirar errtel', `Usar 1 Blessing of Spirit para tirar com segurança? (tem ${d.bless})`, yes => yes ? go(true) : question(popup(), 'Tirar errtel', `Sem ela a chance é de ${d.rate}%. Na falha o errtel é destruído. Tirar assim mesmo?`, ok => ok && go(false))); else question(popup(), 'Tirar errtel', `A chance é de ${d.rate}%. Na falha o errtel é destruído. Tirar?`, yes => yes && go(false)); return true; }
      if (d.k === 'fitted') { system(d.text ?? 'Errtel encaixado.'); play(d.ok ? 'eMix' : 'eBreak'); return true; } return false;
    },
    changed() { if (mix.on && at.some(k => !bag.bag[k])) clear(); else if (mix.on && quote) draw(); if (pent.on) show(); },
    external(name, ...a) {
      if (name === 'UIInit') return mix.born(a[0]) || pent.born(a[0]);
      if (mix.on) {
        if (name === 'MixScrollListChange') { if (a[0] !== tab && a[0] >= 0) choose(a[0]); return true; } if (name === 'ClickBtnMixStart') { start(); return true; } if (name === 'OnClickElementalBtn') { el = Number(a[0]); draw(); return true; } if (name === 'SelectedSocketIdx') { if (a[0] !== slot && at.length) { slot = Number(a[0]); consult(); } return true; } if (name === 'IsRenderSubBlock') { veil = !a[0]; draw(); return true; }
        const m = /requestItemSlot(\w+)$/.exec(name); if (m && mix.inside()) { if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') hint(bag.held ? null : under(0)); else if (bag.held) { const p = bag.held.from; bag.release(); if (p >= 12 && p < 76) grab(p); } else if (m[1] === 'ClickR' && !busy) { const e = under(0); if (e?.tag?.[0] === 'charm') { charm = 0; consult(); } else if (e?.tag?.[0] === 'main') { at = at.filter((_, i) => i !== e.tag[1]); quote = null; charm = 0; lend(); if (at.length) consult(); else clear(); } } return true; }
        if (name === 'CloseWindow' && mix.inside()) { close(); return true; }
      }
      if (/^Set(SlotSize|CashCharmPos|ChaosCharmPos|ResultPos|SubSlotPos|SourceSlotPos)$/.test(name)) return true; if (!pent.on) return false;
      if (name === 'BackSlotClick') { const p = Object.entries(bag.bag).find(([, it]) => it.id === SCROLL); if (!p) system('Falta o pergaminho de expansão da casa de Radiance.'); else insert(+p[0], look); return true; }
      if (/^onClickbtnToggleInfoTap|^onOverbtnAtrribute/.test(name)) return true; const m = /requestItemSlot(\w+)$/.exec(name);
      if (m && pent.inside()) { if (m[1] === 'Out') hint(null, 1); else if (m[1] === 'Over') hint(bag.held ? null : under(1), 1); else if (bag.held) { const p = bag.held.from; bag.release(); if (bag.bag[p]?.ert || bag.bag[p]?.id === SCROLL) insert(p, look); } else if (m[1] === 'ClickR') { const e = under(1); if (e?.tag?.[0] === 'cell') remove(e.tag[1]); } return true; }
      if (name === 'CloseWindow' && pent.inside()) { hide(); return true; } return false;
    },
    tick() { if (mix.on) { if (!bag.open) close(false); else if (mix.fit()) draw(); } if (pent.on) { if (!bag.open) hide(); else if (pent.fit()) cells(); } },
  };
}
