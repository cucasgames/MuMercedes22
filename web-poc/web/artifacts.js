// Artefatos: a tela ArtifactFrame do cliente (tabuleiro hexagonal, botão Artefato do inventário). Casas, formatos, opções e regras vêm
// do servidor (server/artifacts.mjs, a partir do ArtifactSystem.cpp). A tela avisa onde fica cada casa (SetSlotInfo) e os cliques no tabuleiro
// (OnClickSlotBoard, OnClickRSlotBoard); o resto é da página: desenho das peças, prévia do formato e as dicas.
import { describe } from './inventory.js';
import { screen } from './screen.js';
const NONE = 0, ENABLED = 1, DISABLED = 2, FULLSET = 3; // ARTIFACT_STATE_*
const head = t => `<FONT color='#ffaa00' size='12'>${t}</FONT><BR>`, soft = t => `<FONT color='#d2d2d2'>${t}</FONT><BR>`, gold = t => `<FONT color='#b99a46'>${t}</FONT><BR>`;
export function relics({ cli, S, system, bag }) {
  let data = null, goods = null, lit = -1, chosen = 0, painted = '', loading = false, tip = null, right = false; const rects = new Map(), icons = new Map();
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const w = screen({ S, file: 'ArtifactFrame', id: 'g_mcArtifactFrame', z: 984, ready(w) {
    w.send('InitText', { Title: 'Artefato', OptionListTitle: 'Artefatos na mochila' }); w.send('SetName', 'Spider Artifact'); w.send('SetCurrentPage', 0, 1);
    goods = S.blank(w.at('mcArtifactFrame'), 'itens', 5000); goods.o.hitTestDisable = true;
  } });
  // O botão solto vem antes do clique da tela: o direito devolve a peça à mochila (OnClickRSlotBoard).
  S.listeners.Mouse.add({ onMouseUp(button) { right = button === 1; } });
  const takeAt = () => { const e = pieceAt(lit); if (e) { chosen = 0; hint(null); ask({ k: 'art', a: 'take', t: e.type }); } };
  const typeOf = it => it && it.ka === 28 && data ? data.types?.[it.id] ?? 0 : 0;
  const pieceAt = q => data?.l.find(e => e.cells.includes(q)) ?? null;
  // Casa sob o ponteiro: a de centro mais perto entre as que o contêm.
  function slotUnder() {
    if (!goods || !w.on) return -1; const m = goods.world(), x = (S.mouse[0] - m[4]) / m[0], y = (S.mouse[1] - m[5]) / m[3]; let best = -1, d = Infinity;
    for (const q of data?.slots ?? []) { const r = rects.get(q); if (!r) continue; const [rx, ry, rw, rh] = r; if (x < rx || y < ry || x > rx + rw || y > ry + rh) continue; const k = Math.hypot(x - rx - rw / 2, y - ry - rh / 2); if (k < d) { d = k; best = q; } }
    return best;
  }
  const box = cells => { const l = cells.map(q => rects.get(q)).filter(Boolean); if (!l.length) return null; const x = Math.min(...l.map(r => r[0])), y = Math.min(...l.map(r => r[1])); return [x, y, Math.max(...l.map(r => r[0] + r[2])) - x, Math.max(...l.map(r => r[1] + r[3])) - y]; };
  // Peças no tabuleiro: o desenho do item sobre as casas que ele cobre.
  function draw() {
    if (!w.on || !goods || !data) return; const keep = new Set();
    for (const e of data.l) { const r = box(e.cells); if (!r) continue; const side = Math.min(r[2], r[3], 60), at = [r[0] + (r[2] - side) / 2, r[1] + (r[3] - side) / 2, side, side], key = [e.type, e.lv, e.pos, at.join()].join(); keep.add(e.type); const o = icons.get(e.type);
      if (o?.key === key) continue; o?.node.drop(); icons.set(e.type, Object.assign(bag.make(goods, 'a' + e.type, e.type, { ...e.it, w: 1, h: 1 }, at), { key, e })); }
    for (const [t, o] of icons) if (!keep.has(t)) { o.node.drop(); icons.delete(t); }
    const shown = data.slots.join(); if (shown !== w.slotsShown) { w.slotsShown = shown; w.send('SetSlotData', data.slots.map(Index => ({ Index }))); painted = ''; }
    w.send('SetFullsetEffect', !!data.full); w.send('SetOptionText', text()); paint(true);
  }
  function text() {
    if (!data.l.length) return head('Artefatos') + soft('Leve um artefato da mochila até o tabuleiro. Clique numa peça para mudá-la de lugar; o botão direito a devolve à mochila.');
    let s = ''; for (const e of [...data.l].sort((a, b) => a.type - b.type)) s += head(`${e.it.name} +${e.lv}`) + e.lines.map(soft).join('');
    return s + (data.full ? head('Tabuleiro completo') + gold(data.bonus) : soft('Com todas as casas cobertas, o tabuleiro dá: ' + data.fullText));
  }
  // Estado de cada casa: as cobertas e a prévia do formato sob o ponteiro.
  function paint(force = false) {
    if (!w.on || !data) return; const base = data.full ? FULLSET : NONE, state = new Map(data.slots.map(q => [q, base])); for (const e of data.l) for (const q of e.cells) state.set(q, e.type === chosen ? DISABLED : ENABLED);
    const held = bag.held, t = chosen || typeOf(held?.it);
    if (t && lit >= 0) { const cells = data.shapes[t]?.[lit], busy = new Set(data.l.filter(e => e.type !== t).flatMap(e => e.cells)), ok = cells && !cells.some(q => busy.has(q)) && (chosen || !data.l.some(e => e.type === t)); for (const q of cells ?? [lit]) state.set(q, ok ? ENABLED : DISABLED); }
    const list = [...state].map(([Index, State]) => ({ Index, State })), key = JSON.stringify(list); if (!force && key === painted) return; painted = key; w.send('UpdateBG', list);
  }
  const hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.it, bag.who, bag.classes) : null, e && box(e.cells), goods); };
  function place(p) { if (lit < 0) return system('Solte o artefato numa casa do tabuleiro.'); if (!typeOf(bag.bag[p])) return system('Só artefatos vão para o tabuleiro.'); ask({ k: 'art', a: 'place', at: p, pos: lit }); }
  function click() {
    if (lit < 0) return; const held = bag.held; if (held) { const p = held.from; bag.release(); return place(p); }
    if (chosen) { const t = chosen; chosen = 0; if (pieceAt(lit)?.type !== t) ask({ k: 'art', a: 'move', t, pos: lit }); return paint(); }
    const e = pieceAt(lit); if (e) { chosen = e.type; hint(null); paint(); }
  }
  function hide() { if (!w.on) return; chosen = 0; lit = -1; hint(null); w.show(false); }
  async function toggle(v = !w.on) {
    if (!v) return hide(); loading = true; try { await w.open(); } catch (e) { console.error(e); return system('A tela não abriu.'); } finally { loading = false; }
    if (bag.extOpen) bag.extend(false); bag.toggle(true); ask({ k: 'art', a: 'open' }); w.show(true); place2(); draw();
  }
  const place2 = () => { if (w.on) w.left = -bag.width(); };
  return {
    get open() { return w.on; }, get data() { return data; }, get lit() { return lit; }, get chosen() { return chosen; }, rects, icons, w, toggle, hide, close: hide,
    rect(q) { const r = rects.get(q), m = goods?.world(); return r && m ? [(m[4] + (r[0] + r[2] / 2) * m[0]) * S.fit, (m[5] + (r[1] + r[3] / 2) * m[3]) * S.fit] : null; },
    sink: () => w.on ? { inside: () => w.inside(), sell() { const p = bag.held?.from; bag.release(); if (p >= 12) place(p); } } : null,
    packet(d) { if (d.k !== 'arts') return false; data = d; if (chosen && !data.l.some(e => e.type === chosen)) chosen = 0; draw(); return true; },
    changed() { if (w.on) paint(); },
    external(name, ...a) {
      if (name === 'UIInit') return w.born(a[0]); if (!w.on && !loading) return false;
      if (name === 'SetSlotInfo') { const [x, y, wd, ht] = a.slice(1).map(Number); rects.set(Number(a[0]), [x - wd / 2, y - ht / 2, wd, ht]); return true; } // a casa tem o ponto no centro
      if (name === 'OnInitHexSlotCompleted' || name === 'SetSlotBoardInfo' || name === 'OnClickPrevPage' || name === 'OnClickNextPage' || name === 'OnClickExpand' || name === 'OnClickContract' || name === 'OnExpandContractNode') { if (name === 'OnClickExpand' && data) w.send('SetOptionListData', data.owned); return true; }
      if (name === 'OnOverSlotBoard' || name === 'OnOutSlotBoard') { if (name === 'OnOutSlotBoard') { lit = -1; hint(null); paint(); } return true; }
      if (name === 'OnClickSlotBoard') { if (right) takeAt(); else click(); return true; }
      if (name === 'OnClickRSlotBoard') { if (!right) takeAt(); return true; }
      if (name === 'CloseWindow' && w.inside()) { hide(); return true; } return false;
    },
    tick() {
      if (!w.on) return; if (!bag.open) return hide(); if (w.fit()) { place2(); draw(); } else place2();
      const q = w.inside() ? slotUnder() : -1; if (q !== lit) { lit = q; paint(); } const e = !bag.held && !chosen && lit >= 0 ? pieceAt(lit) : null; hint(e);
    },
  };
}
