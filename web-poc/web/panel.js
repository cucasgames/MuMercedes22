// Painel de comandos (F1), distribuir pontos e ranking: UICommandWindow, UIAddStats e UIRankingPanelV2 da IGC.dll, com as figuras de Data/Custom/Interface/UI. Quem decide é server/ladder.mjs.
import { tga } from './images.js'; import { NAMES } from './rules.js';
const GOLD = 'rgb(198,157,0)', TAN = 'rgb(183,130,45)', num = n => n.toLocaleString('pt-BR'), make = (tag, props) => Object.assign(document.createElement(tag), props);

// Uma janela desenhada em canvas a partir de uma figura só, no tamanho original, reduzida se a tela for menor. paint(w) desenha; w.button cria as áreas de clique.
function pane({ cli, chat, sheet, W, H, close: X, paint, place = () => {}, wheel, keys = () => false }) {
  const box = make('div', { className: 'painel', hidden: true }), c = make('canvas', { tabIndex: -1 }), g = c.getContext('2d'); box.append(c); document.body.append(box); let art = null, on = false, spots = [], hover = null, down = false, dirty = false;
  for (const t of ['keyup', 'pointerdown', 'pointermove', 'pointerup', 'wheel', 'contextmenu']) box.addEventListener(t, e => { e.stopPropagation(); if (t === 'contextmenu') e.preventDefault(); });
  const over = ([x, y, w, h]) => hover && hover[0] >= x && hover[1] >= y && hover[0] < x + w && hover[1] < y + h;
  const w = {
    box, canvas: c, cut: (u, v, a, b, x, y, dw = a, dh = b) => g.drawImage(art, u, v, a, b, x, y, dw, dh), fill(color, x, y, a, b) { g.fillStyle = color; g.fillRect(x, y, a, b); },
    text(t, x, y, a, b, { color = '#fff', size = 13, left = false, bold = false } = {}) { t = String(t); g.font = `${bold ? 'bold ' : ''}${size}px Tahoma, sans-serif`; g.fillStyle = color; g.textAlign = left ? 'left' : 'center'; g.textBaseline = 'middle'; while (t.length > 1 && g.measureText(t).width > a - 2) t = t.slice(0, -2).trimEnd() + '…'; g.fillText(t, left ? x + 3 : x + a / 2, y + b / 2); },
    button([idle, lit], a, b, x, y, run, label = '', o = {}) { const [u, v] = over([x, y, a, b]) ? lit : idle; w.cut(u, v, a, b, x, y + (down && over([x, y, a, b]) ? 1 : 0)); if (label) w.text(label, x, y, a, b, { size: 12, ...o }); spots.push({ r: [x, y, a, b], run, label }); },
    spots: () => spots, get open() { return on; }, dirty() { dirty = true; }, show, close, toggle: () => on ? close() : show(), hide() { on = false; box.hidden = true; }, tick() { if (on && dirty) draw(); },
  };
  function draw() { dirty = false; if (!on || !art) return; const r = devicePixelRatio || 1, k = Math.min(1, innerWidth / W, innerHeight / H) * r, a = Math.round(W * k), b = Math.round(H * k); if (c.width !== a || c.height !== b) { c.width = a; c.height = b; } box.style.width = a / r + 'px'; box.style.height = b / r + 'px'; box.style.fontSize = 13 * k / r + 'px'; g.setTransform(k, 0, 0, k, 0, 0); g.imageSmoothingQuality = 'high'; g.clearRect(0, 0, W, H); spots = []; paint(w); if (X) w.button(X.uv, X.s, X.s, X.x, X.y, close, ''); place(w, (el, x, y, p, q) => Object.assign(el.style, { left: x / W * 100 + '%', top: y / H * 100 + '%', width: p / W * 100 + '%', height: q / H * 100 + '%' })); c.style.cursor = spots.some(s => over(s.r)) ? 'pointer' : ''; }
  async function show() { on = true; try { if (!art) { const r = await cli.load(`/assets/Custom/Interface/UI/${sheet}.ozt`), t = tga(new Uint8Array(r.bytes, 4)), im = new OffscreenCanvas(t.w, t.h); im.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(t.o), t.w, t.h), 0, 0); art = im; } } catch (e) { console.error(e); on = false; return chat('A janela não abriu.'); } if (!on) return; box.hidden = false; draw(); c.focus(); }
  function close() { if (!on) return false; on = false; box.hidden = true; document.activeElement?.blur?.(); return true; }
  const at = e => { const r = c.getBoundingClientRect(); return [(e.clientX - r.left) / r.width * W, (e.clientY - r.top) / r.height * H]; };
  c.onpointermove = e => { hover = at(e); dirty = true; }; c.onpointerleave = () => { hover = null; dirty = true; }; c.onpointerdown = e => { hover = at(e); down = true; dirty = true; c.focus(); }; c.onpointerup = e => { hover = at(e); down = false; dirty = true; if (e.button === 0) [...spots].reverse().find(s => over(s.r))?.run(); };
  if (wheel) c.addEventListener('wheel', e => { e.preventDefault(); wheel(Math.sign(e.deltaY)); dirty = true; }, { passive: false });
  box.addEventListener('keydown', e => { e.stopPropagation(); if (e.key === 'Escape' || e.key === 'F1') { e.preventDefault(); close(); } else if (keys(e)) dirty = true; }); addEventListener('resize', () => { dirty = true; }); return w;
}

export function panel({ cli, system: chat, bank, name }) {
  const send = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), say = t => cli.withBytes(new TextEncoder().encode('\x03' + t), (p, n) => cli.m._poc_send(p, n));

  // ---- painel de comandos. NOSSO: a moldura é mais curta que a original, porque há menos botões (treino offline, loja offline e prêmio diário estão desligados no servidor).
  const BUTTON = [[653, 76], [653, 113]], LIT = [[780, 76], [780, 113]]; let sure = false, reset = null, redo = false;
  const main = pane({ cli, chat, sheet: 'CommandWindowFrame', W: 325, H: 385, close: { uv: [[1000, 0], [1000, 20]], s: 20, x: 270, y: 45 }, paint(w) {
    w.cut(653, 0, 325, 78, 0, 0, 325, 73); w.cut(327, 0, 323, 180, 0, 73); w.cut(1, 250, 323, 132, 0, 253); w.text('Comandos', 25, 41, 272, 28, { size: 14, bold: true });
    if (sure) { w.text('Apagar tudo o que está na mochila?', 20, 130, 283, 24); w.text('Os itens não voltam.', 20, 154, 283, 24, { color: '#f99' }); w.button(BUTTON, 123, 33, 95, 196, () => { sure = false; send({ k: 'clearbag' }); w.close(); }, 'Sim, apagar', { color: '#f0e6cc' }); w.button(LIT, 123, 33, 95, 234, () => { sure = false; w.dirty(); }, 'Não', { color: '#f0e6cc' }); return; }
    if (redo && reset?.on) {
      [`Fazer o reset nº ${reset.n + 1}?`, `Você volta ao nível 1 e paga ${reset.cost.toLocaleString('pt-BR')} de zen.`, ...(reset.mode === 'pontos' ? [`Atributos zeram e você ganha ${num(reset.points)} pontos.`, 'Ficam: classe, magias e nível master.'] : ['Atributos e pontos livres ficam.', 'Ficam também: classe, magias e master.']), 'Tire antes os equipamentos do corpo.'].forEach((t, i) => w.text(t, 20, 88 + i * 23, 283, 23, { size: 12, bold: !i, color: i === 1 ? '#f99' : '#fff' }));
      w.button(BUTTON, 123, 33, 95, 216, () => { redo = false; send({ k: 'reset', go: true }); w.close(); }, 'Sim, resetar', { color: '#f0e6cc' }); w.button(LIT, 123, 33, 95, 254, () => { redo = false; w.dirty(); }, 'Não', { color: '#f0e6cc' }); return;
    }
    [['Limpar a mochila', () => { sure = true; w.dirty(); }], ['Próximos eventos', () => { say('/eventinfo'); w.close(); }], ['Distribuir pontos', () => { w.close(); stats.show(); send({ k: 'stats' }); }], ['Ranking', () => { w.close(); tops.show(); pick(tab, lv[TABS[tab].t]); }], ['Banco de itens', () => { w.close(); bank().toggle(); }], ...(reset?.on ? [['Resetar', () => send({ k: 'reset' })]] : [])].forEach(([t, run], i) => w.button(BUTTON, 123, 33, 95, 100 + i * 42, run, t, { color: '#f0e6cc', bold: true }));
  } });

  // ---- distribuir pontos
  const STATS = ['Força', 'Agilidade', 'Vitalidade', 'Energia', 'Comando'], fields = STATS.map(t => make('input', { inputMode: 'numeric', maxLength: 5, autocomplete: 'off', ariaLabel: t, placeholder: 'Quantos?', hidden: true })); let mine = null;
  const move = (s, back) => { const n = Math.trunc(+fields[s].value || 0); if (n < 1) { fields[s].focus(); return chat('Escreva quantos pontos.'); } send({ k: 'stats', s, n, back }); };
  const stats = pane({ cli, chat, sheet: 'cutoff-add-stat', W: 594, H: 495, close: { uv: [[930, 7], [930, 37]], s: 30, x: 520, y: 33 }, paint(w) {
    w.cut(0, 0, 594, 75, 0, 0); w.cut(0, 76, 594, 420, 0, 75); w.text('Distribuir pontos', 29, 29, 536, 37, { size: 16, bold: true, color: GOLD }); w.cut(604, 184, 338, 33, 129, 95); w.text(mine ? `Pontos livres: ${num(mine.points)}` : '', 129, 95, 338, 33, { color: TAN });
    mine?.l.forEach(([s, v], i) => { const y = 155 + i * 45; w.cut(604, 235, 333, 34, 59, y); w.cut(601, 282, 178, 34, 59, y); w.text(STATS[s], 59, y, 106, 34, { color: TAN }); w.text(num(v), 165, y, 69, 34); w.button([[605, 12], [678, 12]], 65, 38, 396, y - 2, () => move(s, false), '', {}); w.button([[752, 13], [827, 13]], 65, 38, 464, y - 2, () => move(s, true), '', {}); });
    w.text('+ põe os pontos escritos; − devolve aos pontos livres.', 59, 385, 476, 24, { color: '#aaa', size: 12 }); w.button([[606, 125], [745, 125]], 134, 36, 226, 439, () => w.close(), 'Fechar');
  }, place(w, put) { fields.forEach((f, s) => { const i = mine?.l.findIndex(r => r[0] === s) ?? -1; f.hidden = i < 0; if (i >= 0) put(f, 238, 159 + i * 45, 150, 26); }); } });
  stats.box.append(...fields); fields.forEach((f, s) => f.addEventListener('keydown', e => { if (e.key === 'Enter') move(s, false); }));

  // ---- ranking
  const steps = (n, t) => Array.from({ length: n }, (_, i) => [i + 1, `${t} ${i + 1}`]), TABS = [
    { t: 'all', name: 'Personagens', levels: [[-1, 'Todas as classes'], ...NAMES.map((l, i) => [i, l[0]])], cols: [['Nº', 67], ['Nome', 146], ['Classe', 146], ['Nível', 100], ['Mapa', 141]] },
    { t: 'arca', name: 'Arca Battle', cols: [['Nome', 130], ['Guilda', 120], ['Classe', 150], ['Abates', 100], ['Mortes', 100]] }, { t: 'bc', name: 'Blood Castle', levels: steps(8, 'Castelo'), cols: [['Nome', 151], ['Classe', 151], ['Partidas', 149], ['Pontos', 149]] },
    { t: 'csk', name: 'Cerco: abates', cols: [['Nome', 130], ['Guilda', 120], ['Classe', 150], ['Abates', 100], ['Mortes', 100]] }, { t: 'cst', name: 'Cerco: coroa', cols: [['Nome', 130], ['Guilda', 110], ['Classe', 140], ['Coroa (s)', 110], ['Interruptor (s)', 110]] },
    { t: 'cc', name: 'Chaos Castle', levels: steps(7, 'Castelo'), cols: [['Nome', 140], ['Classe', 140], ['Pessoas', 76], ['Monstros', 76], ['Experiência', 92], ['Vitórias', 76]] }, { t: 'ds', name: 'Devil Square', levels: steps(7, 'Praça'), cols: [['Nome', 200], ['Classe', 200], ['Pontos', 200]] },
    { t: 'it', name: 'Illusion Temple', levels: steps(5, 'Templo'), cols: [['Nome', 105], ['Classe', 105], ['Vitórias', 58], ['Pontos', 52], ['Abates', 52], ['Relíq.', 52], ['Pedras', 56], ['Neutras', 60], ['Partidas', 60]] }];
  let tab = 0, top = null, from = 0; const lv = { all: -1 }, SHOWN = 22, list = make('select', { ariaLabel: 'Classe ou nível' }), move2 = d => { from = Math.max(0, Math.min((top?.l.length ?? 0) - SHOWN, from + d * 2)); from = Math.max(0, from); };
  function pick(i, l) { tab = i; const o = TABS[i]; lv[o.t] = l ?? o.levels?.[0][0] ?? 0; top = null; from = 0; list.replaceChildren(...(o.levels ?? []).map(([v, t]) => make('option', { value: v, textContent: t, selected: v === lv[o.t] }))); send({ k: 'top', t: o.t, lv: lv[o.t] }); tops.dirty(); }
  list.onchange = () => pick(tab, +list.value);
  const cells = r => { const o = TABS[tab], cls = NAMES[r[1]]?.[r[2] - 1] ?? ''; return o.t === 'all' ? [r[0], cls, num(r[3]), r[4]] : o.cols[1][0] === 'Guilda' ? [r[0], r[3] || '-', cls, ...r.slice(4).map(num)] : [r[0], cls, ...r.slice(3).map(num)]; };
  const tops = pane({ cli, chat, sheet: 'rank_uiv2', W: 827, H: 807, close: { uv: [[859, 191], [859, 221]], s: 30, x: 737, y: 37 }, wheel: move2, keys: e => { const d = { ArrowDown: 1, ArrowUp: -1, PageDown: 10, PageUp: -10 }[e.key]; if (d && e.target !== list) { e.preventDefault(); move2(d); return true; } return false; }, paint(w) {
    w.cut(0, 0, 827, 82, 0, 0); w.cut(0, 83, 827, 725, 0, 82); w.text('Ranking', 33, 32, 765, 39, { size: 16, bold: true, color: GOLD }); w.text(TABS[tab].name, 200, 85, 617, 48, { color: GOLD, size: 15 });
    TABS.forEach((t, i) => w.button(i === tab ? [[828, 20], [828, 20]] : [[828, 63], [828, 105]], 160, 35, 22, 153 + i * 35, () => pick(i), t.name, { color: i === tab ? '#fff' : '#ccc' }));
    let x = 208; w.cut(7, 820, 600, 25, 208, 150, 600, 30); for (const [t, a] of TABS[tab].cols) { w.text(t, x, 150, a, 30, { bold: true, size: 12 }); x += a; }
    if (!top) return w.text('Buscando…', 208, 300, 600, 40); if (!top.l.length) return w.text('Ainda não há ninguém nesta lista.', 208, 300, 600, 40);
    top.l.slice(from, from + SHOWN).forEach((r, i) => { const n = from + i, y = 180 + i * 25, color = r[0] === name() ? 'rgb(71,220,71)' : ['rgb(255,215,0)', '#fff', 'rgb(205,127,50)'][n] ?? '#ccc'; w.cut(7, n % 2 ? 867 : 895, 600, 20, 208, y, 600, 25); let x = 208; (TABS[tab].t === 'all' ? [n + 1, ...cells(r)] : cells(r)).forEach((t, j) => { const a = TABS[tab].cols[j][1]; w.text(t, x, y, a, 25, { color, size: 12 }); x += a; }); });
    if (top.l.length > SHOWN) w.text(`${from + 1} a ${Math.min(top.l.length, from + SHOWN)} de ${top.l.length} (role para ver mais)`, 208, 745, 600, 24, { color: '#999', size: 12 });
  }, place(w, put) { list.hidden = !TABS[tab].levels; put(list, 15, 97, 176, 25); } });
  tops.box.append(list);

  const all = [main, stats, tops];
  return {
    main, stats, tops, fields, list, get data() { return { mine, top, tab, reset, redo }; }, pick, toggle() { sure = redo = false; if (all.slice(1).some(w => w.close())) return; main.toggle(); }, tick() { for (const w of all) w.tick(); }, close: () => all.some(w => w.close()), hide() { for (const w of all) w.hide(); mine = top = reset = null; redo = false; }, external: () => false,
    packet(d) { if (d.k === 'reset') { reset = d; redo = !!d.ask; sure = false; if (d.ask && !main.open) main.show(); main.dirty(); return true; } if (d.k === 'stats') { mine = d; stats.dirty(); return true; } if (d.k === 'top') { if (d.t === TABS[tab].t && d.lv === (lv[d.t] ?? 0)) { top = d; tops.dirty(); } return true; } return false; },
  };
}
