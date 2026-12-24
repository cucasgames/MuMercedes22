// Janela do inventário e dica do item: as telas GFx originais InventoryFrame e InfoPopup, com os itens desenhados em 3D por cima.
// Chamadas e alinhamento lidos do main.exe: janela em 0x008EB39B e dica em 0x00CA4B01.
import { call, get, lift, path } from './avm1.js';
import { isCore, isWing5 } from './wing.js';
import { font } from './gfx.js';
import { groupOf } from './hotkeys.js';
import { tga } from './images.js';
import { BAG, BAG_END, BODY, COLS, fitsClass, isBag, lacks, mark, NAMES, refusal, ROWS, typeOf } from './rules.js';

const CELL = 26, GRID = [24.75, 370], PAD = 14, ALIGN_RIGHT = 11, ID = [1, 0, 0, 1, 0, 0];
const TEXT = { Title: 'Inventário', Zen: '0', Ruud: '0', PrivateStore: 'Loja', ExtensionBag: 'Expandir', Repair: 'Consertar', Disassemble: 'Desmontar', Divide: 'Dividir', Bundle: 'Juntar', Artifact: 'Artefato' };
const NOT_YET = { onClickbtnExtensionBag: 'Expansão do inventário', onClickbtnDisassemble: 'Desmontar itens', onClickbtnDivide: 'Dividir itens', onClickbtnBundle: 'Juntar itens', onClickArtifact: 'Artefatos' };
// Casas do corpo: a tela numera pentagrama e brincos de 12 a 14; o servidor, de 236 a 238.
const EQUIP = { 12: 236, 13: 237, 14: 238 }, toPlace = i => EQUIP[i] ?? i, toSlot = p => p >= 236 ? p - 224 : p;
const VACANT = 1, FITS = 2, HELD = 3, UNDER = 4, BLOCKED = 5; // quadros de cada casa
const WHY = { classe: 'Sua classe não pode usar este item.', requisito: 'Você ainda não atende aos requisitos deste item.', 'duas mãos': 'Uma arma de duas mãos precisa das duas mãos livres.', 'só um': 'Só é possível usar um destes por vez.' };

// CursorRepair.OZT vira o ponteiro da página, uma vez.
let hammered = false; async function hammer({ load }) { if (hammered) return; hammered = true; try { const t = tga(new Uint8Array((await load('/assets/Interface/CursorRepair.OZT')).bytes, 4)), c = new OffscreenCanvas(t.w, t.h); c.getContext('2d').putImageData(new ImageData(t.o, t.w, t.h), 0, 0); document.documentElement.style.setProperty('--martelo', `url(${URL.createObjectURL(await c.convertToBlob())}) 4 4, pointer`); } catch (e) { console.warn('ponteiro do conserto', e); } }

// ---- dica do item. Cores: tabela em 0x007FF19A; a do nome, em 0x00CA46CC.
const WHITE = '#FFFFFF', BLUE = '#7FB2FF', RED = '#FF3319', GOLD = '#FFCC19', GREEN = '#19FF7F', plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;'), line = (t, color = WHITE, bold = false) => { const s = `<font color='${color}'>${plain(t)}</font>`; return (bold ? `<b>${s}</b>` : s) + '<br>'; };
const NEED = { str: 'Força', agi: 'Agilidade', vit: 'Vitalidade', ene: 'Energia', cmd: 'Comando' };
const TIP = { a: BLUE, s: GREEN, o: '#8C8C8C', y: GOLD, r: '#CC7FFF' }; // cores das linhas que o servidor manda: opções, conjunto, encaixes e harmonia
export function describe(it, who, classes, price = '') {
  const g = it.id >> 9, wing = [23, 24, 25, 26, 27, 28].includes(it.kb), gap = '<br>', full = it.exc ? 'Excellent ' + it.name : it.name, out = [line(it.lv ? `${full} +${it.lv}` : full, it.exc || it.set ? GREEN : it.lv >= 7 ? GOLD : it.luck || it.opt ? BLUE : WHITE, true), gap];
  if (price) out.push(line(price, GOLD), gap);
  if (it.dmg[1] && it.ka !== 19) out.push(line(`${it.two ? 'Dano com duas mãos' : 'Dano com uma mão'}: ${it.dmg[0]} ~ ${it.dmg[1]}`)); if (it.def && it.ka !== 19) out.push(line(`Defesa: ${it.def}`)); if (it.block) out.push(line(`Taxa de defesa: ${it.block}`)); if (it.speed) out.push(line(`Velocidade de ataque: ${it.speed}`));
  if (it.stack > 0) out.push(line(`Quantidade: ${it.dur}`)); else if (it.max > 1) out.push(line(`Durabilidade: [${it.dur}/${it.max}]`));
  const miss = lacks(it, who); if (it.req.level) out.push(line(`Nível mínimo: ${it.req.level}`, miss.level ? RED : WHITE)); if (miss.level) out.push(line(`(faltam ${miss.level})`, RED));
  for (const k in NEED) if (it.req[k]) { out.push(line(`${NEED[k]}: ${it.req[k]}`, miss[k] ? RED : WHITE)); if (miss[k]) out.push(line(`(faltam ${miss[k]})`, RED)); }
  if (it.part >= 0 && it.classes.some(c => !c)) { out.push(gap); it.classes.forEach((c, i) => { if (c) out.push(line(`Pode ser usado por ${c > 1 && c <= 5 ? NAMES[i][c - 1] : classes[i]}`, i === who.cls && !fitsClass(it, who) ? RED : WHITE)); }); if (!it.classes[who.cls]) out.push(line('Sua classe não pode usar', RED)); }
  if (it.luck || it.opt) out.push(gap);
  if (it.tips?.length) { out.push(gap); for (const [k, t] of it.tips) out.push(line(t, TIP[k])); }
  if (it.luck) out.push(line('Sorte (Jewel of Soul: +25% de chance)', BLUE), line('Sorte (dano crítico: +5%)', BLUE));
  if (it.opt) out.push(line(wing ? `Opção adicional: nível ${it.opt}` : g < 6 ? `Dano adicional +${it.opt * 4}` : g === 6 ? `Taxa de defesa adicional +${it.opt * 5}` : g < 12 ? `Defesa adicional +${it.opt * 4}` : `Recuperação automática de vida ${it.opt}%`, BLUE));
  return out.join('');
}

// Preço do conserto na dica: no ferreiro, ou pela mochila, que custa mais.
const fee = (it, own) => it.mend ? `Conserto: ${it.mend[own ? 1 : 0].toLocaleString('en-US')} zen` : it.max > 1 && it.dur >= it.max ? 'Está inteiro' : 'Este item não pode ser consertado';
export async function inventory({ cli, S, system, store, stall, use, changed, infuse, inspect }) {
  const layer = (parent, name, depth) => S.blank(parent, name, depth), dead = n => { n.o.hitTestDisable = true; return n; }, win = layer(S.root, 'janelas', 1000), carry = dead(layer(S.root, 'levado', 1001)), tips = dead(layer(S.root, 'dicas', 1002));
  const rects = new Map(); let ready = 0, wake; const born = new Promise(r => { wake = r; });
  let bag = {}, who = null, classes = [], open = false, held = null, lent = new Set(), over = null, size = '', frame = null, home = null, tip = null, goods = null, waiting = null, moved = false, ruud = 0, from = [0, 0], zen = 0;
  const send = (o, f, ...a) => call(get(o, f), o, ...a.map(lift)), rect = p => isBag(p) ? [GRID[0] + (p - BAG) % COLS * CELL, GRID[1] + Math.floor((p - BAG) / COLS) * CELL, CELL, CELL] : rects.get(p);
  // Retângulo que o item ocupa: na mochila, as casas dele; no corpo, a casa inteira.
  const area = (p, it) => { const r = rect(p); return r && (isBag(p) ? [r[0], r[1], it.w * CELL, it.h * CELL] : r); };
  const holder = i => { for (const [k, it] of Object.entries(bag)) { const p = +k; if (!isBag(p)) continue; const c = (i - BAG) % COLS - (p - BAG) % COLS, r = Math.floor((i - BAG) / COLS) - Math.floor((p - BAG) / COLS); if (c >= 0 && r >= 0 && c < it.w && r < it.h) return p; } return -1; };

  // ---- itens em 3D
  const icons = new Map();
  const zoom = () => S.scale * (frame ? frame.o._xscale / 100 : 1);
  function paint(e, turn = null) {
    const { it, w, h } = e, k = Math.max(.5, zoom()), img = cli.icon(e.kind, it, w, h, PAD, k, turn); if (!e.im || e.im.w !== img.width || e.im.h !== img.height) e.im = { src: new OffscreenCanvas(img.width, img.height), x: 0, y: 0, w: img.width, h: img.height };
    const g = e.im.src.getContext('2d'); g.putImageData(img, 0, 0);
    if (it.stack > 0 && it.dur > 1) { g.font = font({ size: 10 * k }); g.textAlign = 'right'; g.lineWidth = 2 * k; g.strokeStyle = '#000'; g.fillStyle = '#fff'; const at = [String(it.dur), (PAD + w - 2) * k, (PAD + 10) * k]; g.strokeText(...at); g.fillText(...at); }
    const x0 = -PAD, y0 = -PAD, x1 = x0 + img.width / k, y1 = y0 + img.height / k; e.k = k; e.turn = turn;
    e.node.art = [{ fill: { bitmap: e.im, m: [1 / k, 0, 0, 1 / k, x0, y0], scaled: true }, paths: [[[x0, y0, x1, y0], [x1, y0, x1, y1], [x1, y1, x0, y1], [x0, y1, x0, y0]]] }]; S.dirty = true;
  }
  // O brilho dos itens +3 em diante se mexe: redesenha um por quadro, em rodízio.
  let round = 0; const shimmer = skip => { const l = [...icons.values()].filter(e => e !== skip && e.kind >= 0 && cli.step(mark(e.it))); if (l.length) paint(l[round++ % l.length]); };
  const make = (parent, name, depth, it, r) => {
    const e = { it, w: r[2], h: r[3], kind: -1, node: layer(parent, name, depth), key: [it.id, mark(it), it.dur, r].join() }; e.node.x = r[0]; e.node.y = r[1]; e.node.fit();
    cli.good(it, typeOf(who)).then(k => { e.kind = k; if (!e.node.dead) paint(e); }).catch(() => {}); return e;
  };
  function sync() { changed(); // deixa as imagens iguais ao conteúdo da mochila
    for (const [p, e] of icons) { const it = held?.from === p || lent.has(p) ? null : bag[p], r = it && area(p, it); if (!r || e.key !== [it.id, mark(it), it.dur, r].join()) { e.node.drop(); icons.delete(p); } }
    if (open) for (const [k, it] of Object.entries(bag)) { const p = +k, r = area(p, it); if (r && !icons.has(p) && held?.from !== p && !lent.has(p)) icons.set(p, make(goods, 'i' + p, p, it, r)); }
    states();
  }
  // ---- cores das casas
  const painted = new Map();
  function states() {
    if (!open) return; const grid = Array(COLS * ROWS).fill(VACANT); for (let i = 0; i < grid.length; i++) { const p = holder(i + BAG); if (p >= 0 && p !== held?.from) grid[i] = HELD; }
    const aim = held && over !== null ? target() : null, ok = aim !== null && !refusal(bag, held.from, aim, who);
    if (aim !== null && isBag(aim)) for (let y = 0; y < held.it.h; y++) for (let x = 0; x < held.it.w; x++) { const c = (aim - BAG) % COLS + x, r = Math.floor((aim - BAG) / COLS) + y; if (c < COLS && r < ROWS) grid[r * COLS + c] = ok || aim === held.from ? FITS : grid[r * COLS + c] === HELD ? UNDER : BLOCKED; }
    const text = grid.join(); if (painted.get('bag') !== text) { painted.set('bag', text); send(frame.o, 'SetSlotStateAll', 0, text); }
    for (const p of rects.keys()) { const v = p === aim ? ok || p === held.from ? FITS : BLOCKED : VACANT; if (painted.get(p) !== v) { painted.set(p, v); send(frame.o, 'SetEquipSlotState', toSlot(p), v); } }
  }
  // Casa em que o item levado cairia: na mochila, a que centraliza o item no ponteiro.
  function target() {
    if (!isBag(over)) return over; const [x, y] = local(...S.mouse), at = (v, g, n, max) => Math.max(0, Math.min(max - n, Math.round((v - g) / CELL - n / 2))); return BAG + at(y, GRID[1], held.it.h, ROWS) * COLS + at(x, GRID[0], held.it.w, COLS);
  }
  const local = (x, y) => { const m = home.world(); return [(x - m[4]) / m[0], (y - m[5]) / m[3]]; };

  // Casa sob o ponteiro. Com o botão apertado a tela não avisa por qual casa ele passa.
  function locate() { const [x, y] = local(...S.mouse), c = Math.floor((x - GRID[0]) / CELL), r = Math.floor((y - GRID[1]) / CELL); if (c >= 0 && r >= 0 && c < COLS && r < ROWS) return BAG + r * COLS + c; for (const [p, [a, b, w, h]] of rects) if (x >= a && y >= b && x < a + w && y < b + h) return p; return null; }

  // ---- pegar e soltar
  const hint = p => { const it = p === null ? null : bag[p]; if (!it || held) return send(tip.o, 'SetInfoPopupClose'); const r = area(p, it), m = home.world(); send(tip.o, 'SetInfoPopup', m[4] + r[0] * m[0], m[5] + r[1] * m[3], r[2] * m[0], r[3] * m[3], describe(it, who, classes, mending ? fee(it, !smith()) : !store()?.open || !isBag(p) ? '' : it.sell === null ? 'Este item não pode ser vendido aqui' : `Preço de venda: ${it.sell.toLocaleString('en-US')} zen`)); };
  const under = p => isBag(p) ? (h => h < 0 ? null : h)(holder(p)) : bag[p] ? p : null;
  let lit = null; const light = p => { if (p === lit) return; const e = icons.get(lit); if (e && e.kind >= 0 && e.turn !== null) paint(e); lit = p; hint(p); };
  function lift_(p) { const it = bag[p], r = isBag(p) ? area(p, it) : [0, 0, it.w * CELL, it.h * CELL]; light(null); held = { from: p, it, icon: make(carry, 'item', 1, it, [0, 0, r[2], r[3]]) }; held.w = r[2]; held.h = r[3]; moved = false; from = [...S.mouse]; follow(); sync(); }
  function follow() { const k = home.world()[0], n = held.icon.node; n.sx = n.sy = k; n.x = S.mouse[0] - held.w * k / 2; n.y = S.mouse[1] - held.h * k / 2; n.fit(); }
  function release() { if (!held) return false; held.icon.node.drop(); held = null; sync(); return true; }
  function put(a, b) { // muda na hora; o servidor confirma ou desfaz
    const why = refusal(bag, a, b, who); if (why) { if (WHY[why]) system(WHY[why]); return false; }
    bag[b] = bag[a]; delete bag[a]; waiting = [a, b]; cli.m._poc_item(a, b); return true;
  }
  // Joia em cima de um item, ou pilha em cima de pilha igual: o servidor resolve e manda a mochila de volta.
  const JEWELS = [14 * 512 + 13, 14 * 512 + 14, 14 * 512 + 16];
  function apply() { const a = held?.from, p = over === null ? null : under(over), it = p === null ? null : bag[p]; if (!it || p === a || !isBag(a) || lent.has(p)) return false; if (it.pent && (held.it.ert || held.it.id === 14 * 512 + 316) || isWing5(it) && isCore(held.it)) { release(); infuse(a, p); return true; } if (!JEWELS.includes(held.it.id) && !(held.it.stack > 1 && it.id === held.it.id && it.lv === held.it.lv && isBag(p))) return false; release(); cli.m._poc_item(a, p); return true; }
  function drop() { if (waiting || apply()) return; const to = over === null ? null : target(); if (to === null || waiting) return; if (to === held.from) { release(); return; } const a = held.from; if (put(a, to)) release(); }
  function click(p) { if (mending) { const at = under(p); if (at !== null) tellFix(at); return; } if (held) return drop(); const at = under(p); if (at !== null && !waiting && !lent.has(at)) lift_(at); }
  // Modo de conserto: cada clique conserta um item. O ponteiro vira o martelo do cliente.
  let mending = false; const smith = () => !!store()?.smith, tellFix = at => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'fix', ...(at !== undefined && { at }) })), (p, n) => cli.m._poc_send(p, n));
  function mend(on = !mending) { if (on === mending) return false; mending = on; if (on) release(); document.body.classList.toggle('conserto', on); hammer(cli); if (on) system('Conserto: clique no item. Clique de novo no botão para parar.'); return true; }
  // Botão direito: veste o que está na mochila ou guarda o que está no corpo.
  function quick(p) {
    if (mending) return void mend(false);
    if (held) return void release(); const a = under(p); if (a === null || waiting || lent.has(a)) return; if (store()?.grab) { if (isBag(a)) store().grab(a); return; } if (isBag(a) && (groupOf(bag[a].id) || bag[a].kb === 71 || bag[a].kb === 72)) return use(a); light(null); if (isBag(a) && (bag[a].pent || isWing5(bag[a]))) return inspect(a); // pentagrama: abre a janela dele; arrastar é que veste
    const list = isBag(a) ? [...BODY] : Array.from({ length: BAG_END - BAG }, (_, i) => BAG + i), to = list.find(b => !refusal(bag, a, b, who)); if (to !== undefined) { put(a, to); return sync(); }
    if (isBag(a) && bag[a].part >= 0) { const why = list.map(b => refusal(bag, a, b, who)).find(w => WHY[w]); system(WHY[why] ?? 'O lugar deste item já está ocupado.'); }
  }
  S.listeners.Mouse.add({ onMouseMove() { if (held) { moved ||= Math.hypot(S.mouse[0] - from[0], S.mouse[1] - from[1]) > 8; over = locate(); follow(); states(); } }, onMouseUp() { if (held && moved && store()?.inside()) return store().sell(); if (held && moved && (over = locate()) !== null && target() !== held.from) drop(); } }); // arrastar também vale

  // ---- chamadas da tela
  const slot = { Over: p => { over = p; if (held) states(); else light(under(p)); }, Out: p => { if (over !== p) return; over = null; if (held) states(); else light(null); }, Click: (p) => click(p), ClickR: p => quick(p) };
  const external = (name, ...a) => {
    const m = /^(EQUIP)?requestItemSlot(\w+)$/.exec(name); if (m) { const f = slot[m[2]]; if (f && open) f(m[1] ? toPlace(a[0]) : a[0] + BAG); return true; }
    if (name === 'EQUIPrequestSlotInfo') rects.set(toPlace(a[4]), a.slice(0, 4)); else if (name === 'UIInit') { if (++ready === 2) wake(); }
    else if (name === 'CloseWindow') toggle(false); else if (name === 'onClickbtnRepair') mend(); else if (name === 'onClickbtnPrivateStore') stall(); else if (NOT_YET[name]) system(`${NOT_YET[name]}: ainda não existe na versão web.`);
    else return /^(TweenTimeSet|request|Appear|Leave|RollO|On|on(Over|Click)Coin|OffDrag)/.test(name); return true;
  };
  const start = async () => {
    await Promise.all([S.load('InventoryFrame', win, null), S.load('InfoPopup', tips, null)]); await born;
    const clip = (n, name) => { const o = path(name, n.o); if (!o) throw new Error('tela sem ' + name); return [...S.live].find(c => c.o === o); }; frame = clip(win, 'g_mcInventory'); home = clip(frame, 'mcInventoryFrame'); tip = clip(tips, 'g_mcInfoPopup');
    send(frame.o, 'InitText', TEXT); send(frame.o, 'SetAlign', ALIGN_RIGHT); goods = dead(layer(home, 'itens', 5000)); win.o._visible = false; send(tip.o, 'SetVisible', true); send(tip.o, 'SetInfoPopupClose'); path('mcInfoPopupEx3', tip.o)._visible = false; // quadro de comparação, que a própria tela não esconde
  };
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send(frame.o, 'SetScale', S.h < 768 ? 83 : 100); send(frame.o, 'SetWindowSize', S.w, S.h); send(tip.o, 'SetWindowSize', S.w, S.h); for (const e of icons.values()) if (e.kind >= 0) paint(e); }
  function toggle(on = !open) {
    if (on === open || (on && !who)) return; if (!on) { mend(false); light(null); release(); over = null; } open = on; win.o._visible = on; send(frame.o, 'SetVisible', on); painted.clear(); if (on) { size = ''; fit(); } sync(); S.move(...S.mouse);
  }
  return {
    external, start, toggle, release, get open() { return open; }, get held() { return held; }, get pointed() { return open && !held && lit !== null && isBag(lit) && bag[lit] ? lit : null; }, get bag() { return bag; }, rect: p => { const r = rect(p), m = home.world(); return [(m[4] + (r[0] + r[2] / 2) * m[0]) * S.fit, (m[5] + (r[1] + r[3] / 2) * m[3]) * S.fit]; },
    // Usados pela janela da loja.
    mend, tellFix, get mending() { return mending; }, get total() { return Object.values(bag).reduce((t, it) => t + (it.mend?.[smith() ? 0 : 1] ?? 0), 0); },
    // Casa da mochila em que um item vindo de fora cairia, ou nulo fora dela.
    aim(it) { if (!open) return null; const [x, y] = local(...S.mouse); if (x < GRID[0] || y < GRID[1] || x > GRID[0] + COLS * CELL || y > GRID[1] + ROWS * CELL) return null; const at = (v, g, n, max) => Math.max(0, Math.min(max - n, Math.round((v - g) / CELL - n / 2))); return BAG + at(y, GRID[1], it.h, ROWS) * COLS + at(x, GRID[0], it.w, COLS); },
    make, paint, width: () => S.w - home.world()[4], tip(html, r, node) { if (!html) return send(tip.o, 'SetInfoPopupClose'); const m = node.world(); send(tip.o, 'SetInfoPopup', m[4] + r[0] * m[0], m[5] + r[1] * m[3], r[2] * m[0], r[3] * m[3], html); },
    get zen() { return zen; }, get ruud() { return ruud; }, get who() { return who; }, get classes() { return classes; }, lend(l) { const n = new Set(l); if (n.size === lent.size && [...n].every(p => lent.has(p))) return; lent = n; if (who) sync(); }, // itens que estão na máquina do Chaos
    show(data) { bag = { ...data.items }; who = data.who; classes = data.classes; waiting = null; send(frame.o, 'SetZenText', (zen = data.zen).toLocaleString('en-US')); send(frame.o, 'SetRuudText', (ruud = data.ruud).toLocaleString('en-US')); send(frame.o, 'SetRageFighter', who.cls === 6); send(frame.o, 'SetMagicGladiator', who.cls === 3); send(frame.o, 'SetGhostKnight', who.cls === 13); },
    // Conteúdo novo mandado pelo servidor.
    refresh(data) {
      bag = { ...data.items }; if (waiting && bag[waiting[0]] && !bag[waiting[1]]) { bag[waiting[1]] = bag[waiting[0]]; delete bag[waiting[0]]; } else waiting = null; // a troca pedida ainda não chegou lá
      if (held) { if (bag[held.from]?.id === held.it.id) held.it = bag[held.from]; else release(); } send(frame.o, 'SetZenText', (zen = data.zen).toLocaleString('en-US')); send(frame.o, 'SetRuudText', (ruud = data.ruud ?? ruud).toLocaleString('en-US')); sync(); },
    hide() { toggle(false); bag = {}; who = null; sync(); },
    // Resposta do servidor a uma troca: [recusado, de, para].
    answer(no, a, b) { if (!waiting) return; waiting = null; if (!no) return; bag[a] = bag[b]; delete bag[b]; system('O servidor recusou a troca de lugar.'); release(); sync(); },
    // Fora da janela: larga no chão, na casa sob o ponteiro. O servidor decide e manda a mochila de volta.
    outside(tile) { if (!held) return false; const p = held.from; release(); if (tile >= 0) cli.withBytes(new Uint8Array([11, p, tile & 255, tile >> 8]), (q, n) => cli.m._poc_send(q, n)); return true; },
    tick(now) { if (!open) return; fit(); const e = held ? null : icons.get(lit); if (e && e.kind >= 0) paint(e, now * .2 % 360); shimmer(e); },
  };
}
