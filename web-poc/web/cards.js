// Cartas da 5ª classe, com as telas GFx originais: SkillTree5th (tabuleiro), SkillTree5thItemViewer (livro), SkillTree5thSlotClickPopup (escolha da carta) e SkillTree5thLevelUpPopup (subir, trocar e converter).
// As cartas são os modelos 3D do cliente (SkillAbility_A, OptionAbility_A01…). Quem manda é o servidor.
import { get } from './avm1.js';
import { tga } from './images.js';
import { screen } from './screen.js';
const BOARD = 41, STASH = 50, SIZE = 530, PAGE = 20, COLS = 4, ROWS = 5, PLACES = [1, 2, 3, 6, 8, 10, 12, 14], ASIDE = 5, STONE = 20 * 512 + 239, PIECES = [20 * 512 + 238, 20 * 512 + 164], commas = n => Number(n).toLocaleString('en-US'), int = Math.trunc;
// Ordem e nomes do livro: textos 6415 a 6434 do cliente. [kindA, kindB, nome, cor da moldura, filtro]
const COLOR = ['Azul', 'Verde', 'Roxa'], GROUPS = [[43, 0, 'Golpe extra', 1, 1], [36, 0, 'Habilidade', 1, 8], ...COLOR.flatMap((c, i) => [1, 2, 3, 4, 5].map(n => [37 + i, 108 + n, `${c}, tipo ${n}`, 2 + i, 1 + n])), ...COLOR.map((c, i) => [40 + i, 0, `Elite ${c.toLowerCase()}`, 2 + i, 7])];
const FILTERS = ['Ver todas', 'Golpe extra', 'Opção tipo 1', 'Opção tipo 2', 'Opção tipo 3', 'Opção tipo 4', 'Opção tipo 5', 'Elite', 'Habilidade'];
const POPUP = { title: 'Subir nível e trocar', skillCardTitle: 'Subir nível, trocar e converter', btnOk: 'OK', btnCancel: 'Cancelar', btnLevelUp: 'Subir', btnReturn: 'Trocar', btnChange: 'Converter', tfRequireCount: 'Cartas iguais:', tfRequireZen: 'Zen:', tfRequireUpgradeStoneCount: 'Cristais:', tfCanReturnItemCount: 'Vai receber:', tfRequiredCrystalCount: 'Ability Crystal:', tfChangeExplain: 'A opção extra da carta não muda.', strChangeResultItemListLabel: 'Escolha a habilidade' };
const want = at => at < 3 ? [36, 0] : at === 3 ? [43, 0] : at < 35 ? [37 + int((int(at / 5) - 1) / 2), 109 + at % 5] : [40 + int((at - 35) / 2), 0], hue = at => at < 5 ? 1 : at < 35 ? 2 + int((at - 5) / 10) : 2 + int((at - 35) / 2);

export function cards({ cli, S, system, bag, info }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), tip = Object.assign(document.createElement('div'), { className: 'magia-dica arvore', hidden: true }); document.body.append(tip);
  let book = null, deck = new Map(), open = [], dirty = false, page = 1, pages = [], shown = [], only = false, ready = false, filter = new Set([0]), list = false, pick = null, choice = [], job = null, over = null, labels = null;
  const later = () => { dirty = true; }, board = screen({ S, file: 'SkillTree5th', id: null, z: 984, align: 9, ready: w => { w.send('SetText', { title: 'Cartas da 5ª classe' }); for (const c of S.live) if (/^Slot(Deco|Eff)\d/.test(String(c.o._name))) c.o.hitTestDisable = true; later(); } }), viewer = screen({ S, file: 'SkillTree5thItemViewer', id: 'g_mc5thTreeItemViewer', z: 995, align: 9, ready: w => { w.send('SetText', { title: 'Livro de cartas', btnSetting: 'Filtro', ...Object.fromEntries(FILTERS.map((t, i) => ['cbSetView' + i, t])), cbMyItemView: 'Só as que tenho', CanLevelUpView: 'Que podem subir' }); w.send('SetCheckBox', 0, true); later(); } }), chooser = screen({ S, file: 'SkillTree5thSlotClickPopup', id: 'g_SkillTree5thSlotClickPopup', z: 996, align: 9, ready: w => w.send('GetSlotInfo') }), works = screen({ S, file: 'SkillTree5thLevelUpPopup', id: null, z: 996.5, align: 9, ready: w => { w.send('SetText', POPUP); w.send('Init'); } });
  const all = [board, viewer, chooser, works], pics = new Map();
  // ---- cartas
  const info5 = i => book?.cards.find(k => k[0] === i), text = (i, o, x) => book?.all.find(b => b[0] === i && b[1] === o && b[2] === x), entry = k => text(k.id, k.o, k.x), same = (k, b) => k.id === b[0] && k.o === b[1] && k.x === b[2], sort = i => { const a = info5(i)?.[1]; return a === 36 ? 0 : a < 40 ? 1 : a < 43 ? 2 : -1; };
  const owned = b => { for (const [at, k] of deck) if (same(k, b)) return { at, ...k }; return null; }, next = k => sort(k.id) < 0 ? null : book.steps[sort(k.id)][k.lv], hold = (...l) => Object.values(bag.bag).reduce((t, it) => t + (l.includes(it.id) ? Math.max(1, it.dur) : 0), 0), can = k => { const s = next(k); return !!s && k.n >= s.cards && bag.zen >= s.zen && hold(STONE) >= s.stones; };
  const num = v => String(v).replace('.', ','), worth = (b, lv) => b[5].length ? `${b[3]}: +${num(b[5][lv])}${b[4] ? '%' : ''}` : b[3];
  function words(b, k) {
    const c = info5(b[0]), s = c[4], lv = k?.lv ?? 0, l = [c[3]]; if (sort(b[0]) >= 0) l.push(k ? `Nível ${lv}/5` : 'Você ainda não tem esta carta.'); if (s) l.push(s[2], `Dano da magia: +${s[6][lv]}`, `Bônus: +${s[5]}${s[4].startsWith('chance') ? '%' : ''} de ${s[4]}`, `Pede: ${s[3]}`); l.push(worth(b, lv)); if (k && next(k) && b[5].length) l.push(`Próximo nível: ${worth(b, lv + 1)}`);
    if (k) l.push(`Cartas iguais guardadas: ${k.n}`); if (k && next(k)) { const n = next(k); l.push(`Para subir: ${n.cards} cartas, ${n.stones} cristais e ${commas(n.zen)} de zen`); } return l.join('\n');
  }
  const hint = t => { tip.hidden = !t; if (!t) return; tip.textContent = t; const [x, y] = S.mouse.map((v, i) => v * S.fit - S.pan[i]); Object.assign(tip.style, { bottom: 'auto', left: Math.min(x + 14, innerWidth - 300) + 'px', top: Math.min(y + 14, innerHeight - tip.offsetHeight - 6) + 'px' }); };
  // ---- imagens
  const node = o => o && [...S.live].find(c => c.o === o), dig = (o, ...l) => l.reduce((v, k) => v && get(v, k), o), root = w => w.id && w.frame;
  cli.load('/assets/Interface/5th_Skill_Iv.OZT').then(r => { const t = tga(new Uint8Array(r.bytes, 4)); labels = new OffscreenCanvas(t.w, t.h); labels.getContext('2d').putImageData(new ImageData(t.o, t.w, t.h), 0, 0); later(); }).catch(e => console.error('5th_Skill_Iv', e));
  // Uma carta desenhada por cima de uma casa. dim: quem joga não tem a carta.
  function put(key, slot, e5, { dim = false, lv = -1 } = {}) {
    const home = node(slot)?.parent, base = e5 && info5(e5[0])?.[5], view = base && { ...base, cell: e5[6], ...(dim && { gray: 1 }) }; if (!home || !view) return; const x = slot._x, y = slot._y, w = slot._width, h = slot._height, sign = [e5[0], e5[6], dim, x, y, w, h].join(); let e = pics.get(key); if (e && (e.sign !== sign || e.home !== home || e.icon.node.dead)) { drop(key); e = null; }
    if (!e) { const icon = bag.make(home, 'carta' + key, 6000 + pics.size, view, [x, y, w, h]); icon.node.o.hitTestDisable = true; pics.set(key, e = { icon, home, sign, slot }); }
    if (lv >= 0 && labels) { if (!e.tag) { e.tag = S.blank(home, 'nivel' + key, 7000 + pics.size); e.tag.o.hitTestDisable = true; } if (e.lv !== lv) { e.lv = lv; const k = Math.min(1, w / 34), x0 = x + (w - 27 * k) / 2, y1 = y + h - 2, y0 = y1 - 15 * k, x1 = x0 + 38 * k; e.tag.art = [{ fill: { bitmap: { src: labels, x: 0, y: lv * 15, w: 38, h: 15 }, m: [k, 0, 0, k, x0, y0], scaled: true }, paths: [[[x0, y0, x1, y0], [x1, y0, x1, y1], [x1, y1, x0, y1], [x0, y1, x0, y0]]] }]; S.dirty = true; } } else if (e.tag) { if (!e.tag.dead) e.tag.drop(); e.tag = null; e.lv = undefined; }
  }
  function drop(key) { const e = pics.get(key); if (!e) return; if (!e.icon.node.dead) e.icon.node.drop(); if (e.tag && !e.tag.dead) e.tag.drop(); pics.delete(key); }
  const keep = (mark, l) => { for (const k of [...pics.keys()]) if (k[0] === mark && !l.has(k)) drop(k); };
  // ---- tabuleiro
  const slotOf = at => dig(board.frame?.o, 'm_mcMovie', 'Slot' + at) ?? dig(board.frame?.o, 'Slot' + at);
  function draw() {
    if (!root(board)) return; const used = new Set(), count = [0, 0, 0]; for (const at of deck.keys()) if (at >= 5 && at < 35) count[int((at - 5) / 10)]++;
    for (let at = 0; at < BOARD; at++) { if (at === 4) continue; const k = deck.get(at); board.send('SetSlotState', at, 1); board.send('SetSlotDecoEffect', at, open[at] && !k ? 0 : 1); if (at >= 5 && at < 35) board.send('SetSlotActiveEffect', at, k ? 1 : 0, count[int((at - 5) / 10)]); if (k) { used.add('t' + at); put('t' + at, slotOf(at), entry(k), { lv: at === 3 ? -1 : k.lv }); } } keep('t', used);
  }
  // ---- livro: cada tipo começa numa fileira nova
  function lay() {
    const rows = []; for (const [a, b, name, color, f] of GROUPS) { if (!filter.has(0) && !filter.has(f)) continue; const l = book.all.filter(e => { const c = info5(e[0]); if (c[1] !== a || b && c[2] !== b) return false; const k = owned(e); return (!only || k) && (!ready || k && can(k)); }); for (let i = 0; i < l.length; i += COLS) rows.push({ name, color, l: l.slice(i, i + COLS), first: i === 0 }); }
    pages = []; for (let i = 0; i < rows.length; i += ROWS) pages.push(rows.slice(i, i + ROWS)); if (!pages.length) pages.push([]); page = Math.max(1, Math.min(page, pages.length));
  }
  const cell = i => dig(viewer.frame?.o, 'mc5thTreeItemViewer', list ? 'mcViewTypeList' : 'mcViewTypeBook', list ? 'cardList' + i : 'Slot' + i, ...(list ? ['CardInfo'] : []), 'MUSlot');
  // Em lista: título e cartas em sequência, vinte linhas por página.
  const lines = () => pages.flat().flatMap(r => [...(r.first ? [{ title: r.name, color: r.color }] : []), ...r.l.map(e => ({ e, color: r.color }))]);
  function read() {
    if (!root(viewer) || !book) return; lay(); viewer.send('SetViewTypeToggleButtonSelected', list); viewer.send('SetViewTypeButtonText', list ? 'Ver em cartas' : 'Ver em lista'); const used = new Set(); shown = [];
    if (list) { const l = lines(), n = Math.max(1, Math.ceil(l.length / PAGE)); page = Math.min(page, n); l.slice((page - 1) * PAGE, page * PAGE).forEach((r, i) => { if (r.title) return void viewer.send('SetCardInfo_ListView', 0, r.color, i, false, '', '', '', r.title); const k = owned(r.e), s = k && next(k); shown[i] = r.e; viewer.send('SetCardInfo_ListView', 1, k ? r.color : 5, i, !!k && k.at < BOARD, k && sort(k.id) >= 0 ? `Lv ${k.lv}` : '', info5(r.e[0])[4]?.[2] ?? worth(r.e, k?.lv ?? 0), k ? s ? `${k.n}/${s.cards}` : String(k.n) : '', ''); }); for (let i = l.length - (page - 1) * PAGE; i < PAGE; i++) viewer.send('InitSlotDatas_ListView', Math.max(0, i)); viewer.send('SetPageSelectText', `${page} / ${n}`); viewer.pages = n; keep('l', used); return; }
    viewer.send('InitAbilityTypeTitleInfo'); for (let i = 0; i < PAGE; i++) viewer.send('InitSlotDatas', i);
    pages[page - 1].forEach((r, y) => r.l.forEach((e, x) => { const i = y * COLS + x, k = owned(e), s = k && next(k); shown[i] = e; viewer.send('SetItemSlotGroupType', i, r.color); if (!x && (r.first || !y)) viewer.send('SetAbilityTypeTitleInfoAndVisible', i, y, r.name); if (k) { if (s) viewer.send('SetSlotItemCountAndBarUpdate', i, Math.min(k.n, s.cards), s.cards, `${k.n}/${s.cards}`); viewer.send('SetVisibleSlotEffect', i, k.at < BOARD, can(k)); } used.add('l' + i); put('l' + i, cell(i), e, { dim: !k, lv: k && sort(k.id) >= 0 ? k.lv : -1 }); }));
    keep('l', used); viewer.send('SetMaxPage', viewer.pages = pages.length); viewer.send('SetCurrentPage', page);
  }
  // ---- escolha da carta de uma casa: aparecem todas as que servem nela
  function choose(at) {
    if (open[at]) return system(open[at]); const [a, b] = want(at); choice = book.all.filter(e => { const c = info5(e[0]); return c[1] === a && (!b || c[2] === b); }).slice(0, 14).sort((p, q) => !!owned(q) - !!owned(p)); const kind = PLACES.findIndex(n => n >= choice.length); if (kind < 0 || !choice.length) return; pick = at;
    chooser.open().then(() => { chooser.send('SetSlot', kind, hue(at), ASIDE); chooser.kind = kind; place(); show(); later(); }).catch(() => system('Não foi possível abrir as cartas.'));
  }
  const show = () => { const used = new Set(); if (chooser.on && pick !== null) choice.forEach((e, i) => { used.add('e' + i); put('e' + i, dig(chooser.frame.o, 'mcSlot' + chooser.kind, 'MUSlot' + i), e, { dim: !owned(e), lv: owned(e) && sort(e[0]) >= 0 ? owned(e).lv : -1 }); }); keep('e', used); };
  function place() { // ao lado da casa clicada, sem sair da tela
    if (!chooser.on || pick === null) return; const s = node(slotOf(pick)), b = s?.bounds(s.world(), null); if (!b) return; const w = chooser.win, me = chooser.frame, k = S.h < 768 ? .83 : 1, tall = (chooser.kind > 2 ? 180 : 114) * k; w.x = b[2] + 14 - me.x; w.y = Math.max(4, Math.min(S.h - tall - 4, (b[1] + b[3]) / 2 - tall / 2)) - me.y; w.fit();
  }
  const free = () => { for (let i = STASH; i < SIZE; i++) if (!deck.has(i)) return i; return -1; };
  function equip(at, e) { const k = owned(e); if (!k) return system('Você não tem esta carta.'); if (k.at === at) return; if (k.at < BOARD) return system('Esta carta já está em outra casa.'); if (deck.has(at)) ask({ k: 'dmove', a: at, b: free() }); ask({ k: 'dmove', a: k.at, b: at }); chooser.show(false); pick = null; keep('e', new Set()); }
  const strip = at => { if (deck.has(at)) ask({ k: 'dmove', a: at, b: free() }); };
  // Com o botão direito no livro, a carta vai para a primeira casa livre que serve.
  function auto(e) { const k = owned(e); if (!k) return system('Você não tem esta carta.'); if (k.at < BOARD) return strip(k.at); const [, a, b] = info5(e[0]); for (let at = 0; at < BOARD; at++) { if (at === 4 || deck.has(at) || open[at]) continue; const [x, y] = want(at); if (x === a && (!y || y === b)) return void ask({ k: 'dmove', a: k.at, b: at }); } system('Não há casa livre para esta carta.'); }
  // ---- subir de nível, trocar as que sobram e converter
  function work(e) {
    const k = owned(e), t = k && sort(k.id); if (!k) return system('Você não tem esta carta.'); if (t < 0) return system('Esta carta não sobe de nível.'); const s = info5(k.id)[4], other = t === 0 ? book.cards.find(c => c[4] && c[0] !== k.id) : null; job = { e, tab: 0, lv: Math.min(5, k.lv + 1), n: k.n ? 1 : 0, other: s && other }; chooser.show(false); pick = null;
    works.open().then(() => { works.send('Init'); works.send('SetSlotType', t); works.send('TabBtnsActivate'); works.send('SetChangeResultItemList', job.other ? [job.other[4][2]] : []); const w = works.win, k5 = S.h < 768 ? .83 : 1; w.x = (S.w - 262 * k5) / 2; w.y = (S.h - 385 * k5) / 2; w.fit(); later(); }).catch(() => system('Não foi possível abrir a janela.'));
  }
  const bill = k => book.steps[sort(k.id)].slice(k.lv, job.lv).reduce((t, s) => ({ cards: t.cards + s.cards, zen: t.zen + s.zen, stones: t.stones + s.stones }), { cards: 0, zen: 0, stones: 0 }), toll = k => { let n = k.n + 1; for (let i = 0; i < k.lv; i++) n += book.steps[0][i].cards; return n; };
  function price() {
    const used = new Set(); if (!works.on || !job) return keep('w', used); const k = owned(job.e); if (!k) { job = null; works.show(false); return keep('w', used); } job.lv = Math.max(Math.min(5, k.lv + 1), Math.min(5, job.lv)); job.n = Math.max(k.n ? 1 : 0, Math.min(k.n, job.n)); const up = bill(k), cut = book.cuts[sort(k.id)], n = toll(k), have = (a, b) => `${commas(a)} / ${commas(b)}`;
    works.send('SetLevelUp_TextField', k.lv >= 5 ? 'Nível 5' : `${k.lv} > ${job.lv}`); works.send('SetRequireAbilityCardCount', up.cards, have(k.n, up.cards)); works.send('SetRequireAbilityUpgradeStoneCount', up.stones, have(hold(STONE), up.stones)); works.send('SetLevelUpRequireZen', up.zen, commas(up.zen)); works.send('SetReturn_TextField', String(job.n)); works.send('SetReturnAbilityCardCount', job.n * cut.stones, commas(job.n * cut.stones)); works.send('SetReturnRequireZen', job.n * cut.zen, commas(job.n * cut.zen)); works.send('SetChangeRequireCountText', have(hold(...PIECES), n * book.turn[0]), commas(n * book.turn[1]));
    ['mcLevelUp', 'mcReturn', 'mcChange'].forEach((p, i) => { if (i !== job.tab) return; const slot = dig(works.frame.o, 'm_mcMovie', p, 'MUSlot') ?? dig(works.frame.o, p, 'MUSlot'); used.add('w' + i); put('w' + i, slot, job.e, { lv: k.lv }); }); keep('w', used);
  }
  function accept(tab) { const k = job && owned(job.e); if (!k) return; if (tab === 0) { if (k.lv >= 5) return system('Esta carta já está no nível máximo.'); ask({ k: 'dup', at: k.at, lv: job.lv }); } else if (tab === 1) { if (!job.n) return system('Não há cartas iguais guardadas para trocar.'); ask({ k: 'dcut', at: k.at, n: job.n }); } else { if (!job.other) return system('Esta carta não pode ser convertida.'); ask({ k: 'dturn', at: k.at, to: job.other[4][0] }); } }
  // ---- abrir e fechar
  function side() { if (!viewer.frame) return; const k = S.h < 768 ? .83 : 1; board.left = 0; viewer.left = Math.min(S.w - 532 * k, (636 - 206) * k); }
  const shut = () => { for (const w of all) w.show(false); pick = job = over = null; hint(''); for (const k of [...pics.keys()]) drop(k); };
  function toggle() { if (board.on || viewer.on) return shut(); if ((info().who.evo ?? 1) < 5) return system('As cartas são de quem tem a 5ª classe.'); ask({ k: 'deck', ...(book?.cls !== info().who.cls && { book: 1 }) }); Promise.all([board.open(), viewer.open()]).then(() => { side(); later(); }).catch(() => system('Não foi possível abrir as cartas.')); }
  const where = i => [chooser, works, viewer, board].find(w => w.inside());
  return {
    toggle, ask, board, viewer, chooser, works, get open() { return all.some(w => w.on); }, get busy() { return dirty; }, get deck() { return deck; }, get book() { return book; }, get shown() { return shown; }, get choice() { return choice; }, spot(key) { const e = pics.get(key), n = e && node(e.slot), b = n && n.bounds(n.world(), null); return b && [(b[0] + b[2]) / 2 * S.fit, (b[1] + b[3]) / 2 * S.fit]; }, place(at) { const n = node(slotOf(at)), b = n?.bounds(n.world(), null); return b && [(b[0] + b[2]) / 2 * S.fit, (b[1] + b[3]) / 2 * S.fit]; },
    packet(o) { if (o.k === 'deckbook') { book = o; for (const k of [...pics.keys()]) drop(k); later(); return true; } if (o.k !== 'deck') return false; deck = new Map(o.l.map(([at, id, lv, o2, x, n]) => [at, { id, lv, o: o2, x, n }])); open = o.open; later(); return true; }, changed: () => { if (viewer.on || works.on) later(); },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0])); if (!this.open) return false; const w = where(), i = Number(a[0]);
      if (name === 'CloseWindow') { if (!w) return false; if (w === works) { job = null; works.show(false); keep('w', new Set()); } else shut(); return true; }
      if (name === 'SetSlotRenderInfo') return true; if (!w && !/^(onChangeSelectedItem|SetView|SetVisible)/.test(name)) return false;
      if (name === 'requestItemSlotOver') { over = [w, i]; return true; } if (name === 'requestItemSlotOut') { over = null; hint(''); return true; } if (name === 'requestItemSlotDragBegin') return true;
      if (name === 'requestItemSlotClick' || name === 'requestItemSlotClickR') { const right = name.endsWith('R'); over = null; hint(''); if (w === board) { if (right) strip(i); else if (pick === i && chooser.on) { chooser.show(false); pick = null; keep('e', new Set()); } else choose(i); } else if (w === chooser) { if (choice[i]) equip(pick, choice[i]); } else if (w === viewer && shown[i]) { if (right) auto(shown[i]); else work(shown[i]); } return true; }
      if (name === 'onClickprevBtn' || name === 'onClicknextBtn') { if (w !== viewer) return false; page = Math.max(1, Math.min(viewer.pages ?? 1, page + (name === 'onClicknextBtn' ? 1 : -1))); over = null; hint(''); later(); return true; }
      if (name === 'onClickViewTypeToggle') { list = !list; page = 1; later(); return true; } if (name === 'SetVisibleOnlyMyItem') { only = !!a[0]; page = 1; later(); return true; } if (name === 'SetVisibleItemCanLevelUp') { ready = !!a[0]; page = 1; later(); return true; }
      if (name === 'SetViewType') { if (i === 0) filter = new Set([0]); else { filter.delete(0); if (a[1]) filter.add(i); else filter.delete(i); if (!filter.size) filter.add(0); } for (let k = 0; k < FILTERS.length; k++) viewer.send('SetCheckBox', k, filter.has(k)); page = 1; later(); return true; }
      if (!job) return false; const tab = { onClickbtnLevelUp: 0, onClickbtnReturn: 1, onClickbtnChange: 2 }[name]; if (tab !== undefined) { job.tab = tab; later(); return true; } if (name === 'onClickbtnOk') { accept(job.tab); return true; } if (name === 'onClickbtnCancel') { job = null; works.show(false); keep('w', new Set()); return true; }
      const by = { onClickbtnLevelUp_PrevPage: ['lv', -1], onClickbtnLevelUp_NextPage: ['lv', 1], onClickbtnReturn_PrevPage: ['n', -1], onClickbtnReturn_NextPage: ['n', 1] }[name]; if (by) { job[by[0]] += by[1]; later(); return true; } return name === 'onChangeSelectedItem';
    },
    tick() {
      if (!this.open) return; let moved = false; for (const w of all) if (w.on && w.fit()) moved = true; if (moved) { side(); place(); later(); } if (dirty && book) { dirty = false; draw(); read(); show(); price(); }
      if (over) { const [w, i] = over, e = w === viewer ? shown[i] : w === chooser ? choice[i] : w === board && deck.get(i) ? entry(deck.get(i)) : null; if (!w.on || !w.inside()) { over = null; hint(''); } else if (e) hint(words(e, owned(e)) + (w === viewer && owned(e) ? '\nClique: subir nível. Botão direito: usar ou tirar.' : w === board ? '\nBotão direito: tirar.' : '')); else hint(w === board && open[i] ? open[i] : w === board && i < 35 ? 'Clique para escolher uma carta.' : ''); }
    },
    hide() { shut(); book = null; deck.clear(); open = []; }, shut,
  };
}
