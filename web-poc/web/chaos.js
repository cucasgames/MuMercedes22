// Goblin do Chaos: as telas GFx originais MixGoblinSel (escolha), MUMix (melhoria e asas) e MixInventoryFrame (combinação comum).
// Categorias, títulos e ordem lidos do main.exe (0x00A9F700, 0x00AA7400 a 0x00AA8900). Chance, zen e materiais vêm sempre do servidor.
import { call, get, lift, path } from './avm1.js';
import { describe } from './inventory.js';
const IDS = { menu: 'g_mcMixGoblinSel', mix: 'g_mcMUMix', box: 'g_mcMixInven' }, FILES = { menu: 'MixGoblinSel', mix: 'MUMix', box: 'MixInventoryFrame' }, NONE = 9, CELL = 26, COLS = 8, ROWS = 4, SIZE = COLS * ROWS, VACANT = 1, HELD = 3;
const MAIN = 0, SUB = 1, EXTRA = 2, RESULT = 3, CHARM = 14 * 512 + 53, AMULETS = [14 * 512 + 96, 20 * 512 + 157], CHARMS = 10, LUCKY = 14 * 512 + 189;
const MENU = [['Equipamentos', 'mix'], ['Comum', 'box']]; // as outras três do original (pedra mágica, pedra lapidária e nível 380) ainda não existem
const head = t => `<FONT color='#ffaa00' size='12'>${t}</FONT><BR>`, soft = t => `<FONT color='#d2d2d2'>${t}</FONT><BR>`, gold = t => `<FONT color='#e3c000'>${t}</FONT><BR>`;
const page = (title, does, main, more) => head(title) + soft(does) + '<BR>' + gold('[Item principal]') + soft(main) + (more ? '<BR>' + gold('[Aumenta a chance]') + soft(more) : '');
const PIECE = 'Ability Crystal';
// [rótulo, receita, página, descrição]; sem receita é uma pasta.
const TREE = ['Goblin do Chaos', null, [
  ['Melhoria de equipamento', 'nivel', page('Melhoria de equipamento', 'Sobe o item de +9 até +15.', 'Arma, armadura ou asa de +9 a +14', 'Talismã da sorte (até 10)') + '<BR>' + head('Atenção') + soft('Se a melhoria falhar, o item é destruído. Com o Talisman of Chaos Assembly ele volta a +0.')],
  ['Asas e capas', null, [
    ['1ª asa', null, [['Armas do Chaos', 'arma', page('Armas do Chaos', 'Cria uma arma do Chaos.', 'Arma ou armadura +4 ou mais, com opção +4 ou mais', 'Jewel of Chaos, Bless e Soul')], ['Relíquia da 1ª asa', 'base1', page('Relíquia da 1ª asa', 'Cria a relíquia usada para fazer a asa.', 'Arma do Chaos +4 ou mais, com opção +4 ou mais')], ['1ª asa', 'asa1', page('1ª asa', 'Cria uma das primeiras asas, por sorteio.', '1st Wing Relic', 'Lesser Spirit Stone')]]],
    ['2ª asa', null, [['Relíquia da 2ª asa', 'base2', page('Relíquia da 2ª asa', 'Cria a relíquia usada para fazer a asa.', '1ª asa +9 ou mais, com opção +4 ou mais')], ['2ª asa', 'asa2', page('2ª asa', 'Cria uma das segundas asas, por sorteio.', '2nd Wing Relic', 'Intermediate Spirit Stone')]]],
    ['3ª asa', null, [['Relíquia da 3ª asa', 'base3', page('Relíquia da 3ª asa', 'Cria a relíquia usada para fazer a asa.', '2ª asa +9 ou mais, com opção +4 ou mais')], ['3ª asa', 'asa3', page('3ª asa', 'Cria uma das terceiras asas, por sorteio.', '3rd Wing Relic ou Condor Feather', 'Greater Spirit Stone')]]],
    ['4ª asa', null, [['Relíquia da 4ª asa', 'base4', page('Relíquia da 4ª asa', 'Cria a relíquia usada para fazer a asa.', '3ª asa +13 ou mais, com opção +4 ou mais')], ['4ª asa', 'asa4', page('4ª asa', 'Cria uma das quartas asas, por sorteio.', "4th Wing Relic ou Garuda's Feather", 'Greater Spirit Stone')]]],
    ['5ª asa', null, [['Relíquia da 5ª asa', 'base5', page('Relíquia da 5ª asa', 'Cria a relíquia usada para fazer a asa.', '4ª asa +13 ou mais, com opção +4 ou mais')], ['5ª asa', 'asa5', page('5ª asa', 'Cria uma das quintas asas, por sorteio.', '5th Wing Relic', 'Top Grade Spirit Stone')]]],
  ]],
  ['Cartas da 5ª classe', null, [
    ['Carta de opção', null, [1, 2, 3, 4, 5].map(n => [`Azul, tipo ${n}`, 'carta' + n, page(`Carta azul, tipo ${n}`, 'Sorteia uma carta azul de opção. Ela vai para o livro de cartas.', PIECE)])],
    ['Carta de elite', null, ['azul', 'verde', 'roxa'].map((k, i) => ['Elite ' + k, 'elite' + (i + 1), page('Carta de elite ' + k, 'Sorteia uma carta de elite. Ela vai para o livro de cartas.', PIECE)])],
    ['Carta de habilidade', 'magia', page('Carta de habilidade', 'Sorteia uma carta de habilidade da sua classe.', PIECE)],
    ['Cristal de melhoria', 'cristal', page('Cristal de melhoria', 'Cria o cristal que sobe o nível das cartas.', PIECE)],
  ]],
  ['Artefatos', null, [
    ['Subir o nível', 'artNivel', page('Subir o nível do artefato', 'Sobe um nível, até +15. Gasta Artifact Enchantment Stone conforme o nível.', 'Artefato fora do tabuleiro', 'Artifact Enchantment Stone') + '<BR>' + head('Atenção') + soft('Se falhar, o artefato perde um nível.')],
    ['Subir o grau', 'artGrau', page('Subir o grau do artefato', 'As opções do artefato sobem para o grau seguinte.', 'Artefato fora do tabuleiro', 'Outro artefato igual, com as mesmas opções, e Artifact Enchantment Stone') + '<BR>' + head('Atenção') + soft('O segundo artefato e as pedras são gastos mesmo se falhar.')],
  ]],
  ['Núcleo de asa', null, [
    ['Criar núcleo', 'nucleo', page('Criar núcleo', 'Cria um núcleo para a asa da 5ª classe. As opções extras são sorteadas.', 'Pure Wing Core')],
    ['Subir o nível', 'nucleoNivel', page('Subir o nível do núcleo', 'Sobe um nível, até +15.', 'Núcleo de asa fora da asa') + '<BR>' + head('Atenção') + soft('Se falhar, o núcleo perde um nível. Do +8 em diante, volta a +0.')],
  ]],
  ['Maestria', null, [
    ['Subir de grau', 'mestre', page('Subir de grau', 'Troca o equipamento pelo grau seguinte de maestria ou lendário.', 'Arma, escudo ou armadura do grau anterior') + '<BR>' + soft('Quando o item serve para mais de um resultado, clique no resultado para trocar.') + '<BR>' + head('Atenção') + soft('Se falhar, o item principal é perdido.')],
    ['Alma do herói', 'alma', page('Alma do herói', 'Cria Ancient Hero\'s Soul.', 'Armadura comum de conjunto') + '<BR>' + head('Atenção') + soft('Se falhar, a armadura é perdida.')],
  ]],
  ['Brincos', null, [
    ['Subir o nível', 'brinco', page('Subir o nível do brinco', 'Sobe um nível, até +15.', 'Brinco fora do corpo') + '<BR>' + head('Atenção') + soft('Se falhar, o brinco perde um nível. Do +7 em diante, volta a +0.')],
    ['Próxima edição', 'mestre', page('Próxima edição do brinco', 'Troca o brinco pelo da edição seguinte. As opções são sorteadas de novo.', 'Brinco de +11 a +15') + '<BR>' + head('Atenção') + soft('Se falhar, o brinco volta a +0 e os materiais são perdidos.')],
  ]],
  ['Lendários', null, [['Subir a fase', 'fase', 'Pedras comuns'], ['Subir a fase (elite)', 'faseElite', 'Pedras de elite']].map(([n, k, s]) => [n, k, page(n, 'Sobe a opção até +16. Com a opção no máximo, sobe o nível.', 'Arma, escudo ou armadura lendária de conjunto', 'Talismã da sorte (até 10)') + '<BR>' + gold('[Pedras]') + soft(s) + '<BR>' + head('Atenção') + soft('Se falhar, a opção cai.')])],
]];
const FEATHER = { asa3: 13 * 512 + 53, asa4: 13 * 512 + 467 }; // a mesma página aceita a relíquia ou a pena
const CARD_HELP = soft('Ponha uma carta do caos, com o botão direito ou arrastando. Ela vira um item sorteado.'); // textos 2261 a 2263 do cliente
const BOX_HELP = soft('Ponha aqui os itens da mochila, com o botão direito ou arrastando.'), BOX_LIST = head('O que dá para fazer') + gold('Blood Castle: Scroll of Archangel + Blood Bone + 1 Chaos') + gold("Devil Square: Devil's Eye + Devil's Key + 1 Chaos") + gold('Opção 380: item de nível 380 +4 ou mais, com opção +4 ou mais, 1 Harmony e 1 Guardian') + gold('Fruta: 1 Creation + 1 Chaos') + gold('Pedra lapidar: 2 anéis ou 2 colares excelentes, 2 brincos ou 10 joias iguais') + gold('Poção de Bless ou Soul: até 25 joias') + gold('Poção pequena de SD: 3 poções grandes de vida');

export async function chaos({ cli, S, system, bag, play, popup }) {
  const win = {}, frame = {}, born = {}, wake = {}, open = {}, slots = new Map(), icons = new Map(), nodes = []; let cards = false, loading = null, size = '', goods = null, crate = null, cell = null, tip = null;
  let odds = {}, mix = null, text = '', shown = false, main = -1, charm = 0, amulet = false, dose = null, quote = null, held = [], boxed = null, busy = false;
  for (const [i, k] of Object.keys(IDS).entries()) { win[k] = S.blank(S.root, 'goblin-' + k, 970 + i); born[k] = new Promise(r => { wake[k] = r; }); }
  const send = (k, f, ...a) => call(get(frame[k].o, f), frame[k].o, ...a.map(lift)), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), at = (k, name) => { const o = path(name, frame[k].o); if (!o) throw new Error('tela sem ' + name); return [...S.live].find(c => c.o === o); };
  const tree = ([label, id, a, b]) => { const kids = Array.isArray(a) ? a : b, node = { label, uiName: '', id: -1 }; if (kids) node.nodes = kids.map(tree); else { node.id = nodes.length; nodes.push({ mix: id, text: a }); } return node; };
  // As telas só são buscadas na primeira conversa com o Goblin.
  const load = () => loading ??= (async () => {
    for (const k of Object.keys(IDS)) { await S.load(FILES[k], win[k], null); await born[k]; const o = path(IDS[k], win[k].o); if (!o) throw new Error('tela sem ' + IDS[k]); frame[k] = [...S.live].find(c => c.o === o); S.root.o[IDS[k]] = o; win[k].o._visible = false; send(k, 'SetAlign', NONE); send(k, 'SetVisible', false); }
    send('menu', 'initFixedTextObj', { Title: 'Escolha a combinação', btnCloseLabel: 'Fechar', mixExplain: 'Escolha o que você quer combinar.', ChanceInfo: 'A chance aparece antes de combinar.' }); send('menu', 'initButtonInfo', MENU.map(([Label], i) => ({ Label, MixSystem: i, MixType: 0 }))); send('menu', 'setBtnYPos', MENU.length);
    send('mix', 'InitText', { Title: 'Goblin do Chaos', MixListTitle: 'Combinações' }); send('mix', 'SetMixCategoryTreeData', tree(TREE)); send('mix', 'SetChanceInfo', { bVisible: false, Text: '' }); goods = S.blank(at('mix', 'mcMUMix'), 'itens', 5000); goods.o.hitTestDisable = true;
    send('box', 'InitText', 'Combinação comum', 'Combinar', ''); send('box', 'SetMixType', 0); crate = S.blank(at('box', 'mcMixInventory'), 'itens', 5000); crate.o.hitTestDisable = true;
  })();
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; for (const w of Object.keys(IDS)) { send(w, 'SetScale', S.h < 768 ? 83 : 100); send(w, 'SetWindowSize', S.w, S.h); } for (const e of icons.values()) if (e.kind >= 0) bag.paint(e); }
  function show(k, on = true) { if (!!open[k] === on) return; open[k] = on; if (on) { size = ''; fit(); } win[k].o._visible = on; send(k, 'SetVisible', on); hint(null); S.move(...S.mouse); }
  const inside = k => open[k] && S.inside(win[k], win[k].world(), ...S.mouse), wipe = () => { for (const e of icons.values()) e.node.drop(); icons.clear(); };
  const lend = () => bag.lend(open.mix && main >= 0 ? [main] : open.box ? held.map(h => h.from) : []);
  const hint = (it, r, node) => { if (tip === it) return; tip = it; bag.tip(it ? describe(it, bag.who, bag.classes) : null, r, node); };

  // ---- melhoria e criação
  const consult = go => { const id = mix && FEATHER[mix] === bag.bag[main]?.id ? mix + 'p' : mix; ask({ k: 'mix', mix: id, at: main, charm, amulet, ...(dose && { n: dose }), ...(go && { go: true }) }); };
  function clear(home = false) { shown = false; main = -1; charm = 0; amulet = false; dose = null; quote = null; busy = false; lend(); if (home) { mix = null; send('mix', 'SetDefaultPage', head('Melhorar e criar') + soft('Escolha uma combinação na lista ao lado.<BR><BR>Ao pôr o item principal, os outros materiais são tirados da mochila sozinhos.'), true); wipe(); slots.clear(); } else { send('mix', 'SetDefaultPage', text, false); send('mix', 'SetChanceInfo', { bVisible: false, Text: '' }); wipe(); slots.clear(); } }
  // A descrição fica na tela até haver um item principal que sirva.
  function turn() { if (shown) return; shown = true; send('mix', 'ChangePage', mix === 'nivel' ? 'mcItemMixPage' : 'mcWingMixPage'); send('mix', 'InitPage', { MainSlotTitle: 'Item principal', SubSlotTitle: 'Materiais', OptionalSlotTitle: mix === 'nivel' ? 'Materiais de apoio (talismãs)' : 'Materiais auxiliares', MixButtonLabel: 'Combinar' }); }
  function pick(n) { const c = nodes[n]; if (!c || c.mix === mix) return; mix = c.mix; text = c.text + (odds[mix] ? '<BR>' + gold('[Chance de sucesso]') + odds[mix].map(soft).join('') : '') + '<BR>' + soft('Ponha o item principal com o botão direito ou arrastando.'); clear(); }
  const extras = () => quote?.why ? [] : [...(charm ? [{ kind: 'charm', it: Object.values(bag.bag).find(o => o.id === (quote?.token ?? CHARM)), text: `${charm} / ${quote?.token === LUCKY ? 1 : CHARMS}` }] : []), ...(amulet ? [{ kind: 'amulet', it: Object.values(bag.bag).find(o => AMULETS.includes(o.id)), text: '1 / 1' }] : [])].filter(e => e.it);
  function draw() {
    if (!open.mix || !mix || !shown) return; const q = quote && !quote.why ? quote : null, sub = q?.sub ?? [], extra = extras(), tint = r => r.have >= r.need && (r.need > 0 || r.free) ? '#FFFFFF' : '#FF3319';
    slots.clear(); send('mix', 'SetSlotInfo', { SubSlotCount: sub.length, OptionalSlotCount: extra.length, bSelectable: false }); send('mix', 'SetSubItems', { SlotInfoList: sub.map(r => ({ Icon: 1, Quantity: `<font color='${tint(r)}'>${r.have} / ${r.need}</font>`, Countable: r.free })) }); send('mix', 'SetOptionalItems', { SlotInfoList: extra.map(e => ({ Icon: 1, Quantity: e.text })) });
    send('mix', 'SetMainItems', { SlotInfoList: [{ Icon: 1, Quantity: main >= 0 ? '1 / 1' : '0 / 1' }] }); send('mix', 'SetResultItems', { SlotInfoList: [{ Icon: 1, Quantity: '' }] });
    send('mix', 'SetMixForecast', { RequireZen: q ? `<font color='${bag.zen >= q.zen ? '#FFFFFF' : '#FF3319'}'>Zen: ${q.zen.toLocaleString('en-US')}</font>` : '', SucessRate: q ? `<font color='${q.rate >= 100 ? '#19FF7F' : '#FFCC19'}' size='14'><b>Chance: ${q.rate}%</b></font>` : '' });
    const sum = q?.parts?.length > 1 ? `${q.parts.map(([n, v]) => `${n} ${v}%`).join(' + ')}${q.parts.reduce((t, r) => t + r[1], 0) > 100 ? ' (máximo 100%)' : ''}. ` : ''; send('mix', 'SetChanceInfo', { bVisible: !!q, Text: q ? (sum && sum[0].toUpperCase() + sum.slice(1)) + (q.rate >= 100 ? 'Não falha.' : `Se falhar, ${q.risk}.`) : '' }); send('mix', 'SetEnableMixButton', !!q && !q.short && !busy, 0);
    const items = [[MAIN, 0, bag.bag[main] && { ...bag.bag[main], dur: 1 }], ...sub.map((r, i) => [SUB, i, r.view]), ...extra.map((e, i) => [EXTRA, i, { ...e.it, dur: 1 }]), [RESULT, 0, q?.result]], keep = new Set();
    for (const [type, i, it] of items) { const r = slots.get(type + ':' + i); if (!it || !r) continue; const key = [type, i, it.id, it.lv, it.exc, it.set].join(); keep.add(key); let e = icons.get(key); if (!e) icons.set(key, e = Object.assign(bag.make(goods, 'g' + key, type * 10 + i + 1, it, [0, 0, it.w * CELL, it.h * CELL]), { shown: type === MAIN ? bag.bag[main] : it }));
      const k = Math.min(1.25, (r[2] - 6) / Math.max(it.w, it.h) / CELL), n = e.node; e.r = r; n.sx = n.sy = k; n.x = r[0] + (r[2] - it.w * CELL * k) / 2; n.y = r[1] + (r[3] - it.h * CELL * k) / 2; n.fit(); } // o item inteiro cabe na casa
    for (const [k, e] of icons) if (!keep.has(k)) { e.node.drop(); icons.delete(k); }
  }
  // A tela avisa onde ficou cada casa; a posição usada é a da própria peça.
  function spot(type, i) { const page = at('mix', 'mcMUMix.mcPageList.' + (mix === 'nivel' ? 'mcItemMixPage' : 'mcWingMixPage')), base = type === MAIN || type === RESULT ? path('mcSrcSlotBlock.' + (type === MAIN ? 'mcSrcSlot' : 'mcResultSlot'), page.o) : path((type === SUB ? 'mcSubSlotBlock' : 'mcOptionalSlotBlock') + '.slot_' + i, page.o), o = path('mcSlot', base), c = [...S.live].find(n => n.o === o); if (!c) return; const m = c.world(), h = goods.world(); slots.set(type + ':' + i, [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], 53, 53]); }
  function start() {
    if (busy || !quote || quote.why) return; const go = () => { busy = true; consult(true); }; const lose = { nivel: 'Se falhar, o item será destruído.', alma: 'Se falhar, a armadura será perdida.', mestre: 'Se falhar, o item principal será perdido.' }[mix]; if (!lose || quote.guard || quote.rate >= 100) return go();
    call(get(popup(), 'addPopup'), popup(), lift({ type: 'YesNo', datas: { title: 'Atenção', msg: lose + ' Continuar?' }, callbackFunName: 'answer', callbackMovie: { answer: d => { if (get(d, 'result') === 'Yes' && open.mix) go(); else draw(); } } }));
  }

  // ---- combinação comum: a caixa aponta para itens que continuam na mochila até combinar
  const area = h => [cell.x + h.at % COLS * cell.k, cell.y + Math.floor(h.at / COLS) * cell.k, h.it.w * cell.k, h.it.h * cell.k], under = i => held.find(h => { const x = i % COLS - h.at % COLS, y = Math.floor(i / COLS) - Math.floor(h.at / COLS); return x >= 0 && y >= 0 && x < h.it.w && y < h.it.h; });
  function fill() {
    if (!open.box) return; held = held.filter(h => bag.bag[h.from]?.id === h.it.id); wipe(); const state = Array(SIZE).fill(VACANT); for (const h of held) { h.it = bag.bag[h.from]; icons.set(h.at, Object.assign(bag.make(crate, 'c' + h.at, h.at + 1, h.it, area(h)), { shown: h.it })); for (let y = 0; y < h.it.h; y++) for (let x = 0; x < h.it.w; x++) state[h.at + y * COLS + x] = HELD; }
    send('box', 'SetSlotStateAll', 0, state.join()); lend(); boxed = null; note(); if (held.length) ask({ k: 'box', at: held.map(h => h.from) });
  }
  let named = 'Combinação comum';
  function note() { const b = boxed; const t = cards ? 'Chaos Card Master' : 'Combinação comum'; if (named !== t) { named = t; send('box', 'InitText', t, 'Combinar', ''); } send('box', 'SetText', cards ? CARD_HELP : BOX_HELP, !b ? (held.length || cards ? '' : BOX_LIST) : (b.name ? head(b.name) : '') + (b.why ? `<FONT color='#FF3319'>${b.why}</FONT>` : gold(`Chance de sucesso: ${b.rate}%`) + (b.risk ? soft(`Se falhar, ${b.risk}.`) : soft('Não falha.')) + soft(`Zen: ${b.zen.toLocaleString('en-US')}`))); send('box', 'SetVisibleMixButton', !!b && !b.why); }
  function stow(from) { const it = bag.bag[from]; if (!it || held.some(h => h.from === from)) return; for (let i = 0; i < SIZE; i++) { const x = i % COLS, y = Math.floor(i / COLS); if (x + it.w > COLS || y + it.h > ROWS) continue; let free = true; for (let b = 0; b < it.h; b++) for (let a = 0; a < it.w; a++) if (under(i + b * COLS + a)) free = false; if (free) { held.push({ from, at: i, it }); return fill(); } } system('Não há espaço na caixa.'); }

  function grab(from) { // item da mochila vindo do botão direito ou arrastado
    const it = bag.bag[from]; if (!it || busy) return; hint(null); if (open.box) return stow(from); if (!mix) return system('Escolha uma combinação na lista.');
    if (it.id === (bag.bag[main]?.pent ? LUCKY : CHARM) && main >= 0) charm = Math.min(CHARMS, charm + it.dur); else if (AMULETS.includes(it.id) && main >= 0 && mix === 'nivel') amulet = true; else { main = from; charm = 0; amulet = false; dose = null; quote = null; lend(); } consult();
  }
  function close(tell = true) { if (!Object.values(open).some(Boolean)) return false; for (const k of Object.keys(IDS)) if (open[k]) show(k, false); wipe(); held = []; main = -1; quote = null; mix = null; busy = false; lend(); if (tell) bag.toggle(false); return true; }
  const dosed = i => quote.sub.filter(r => r.free).indexOf(quote.sub[i]);
  return {
    get open() { return open; }, get text() { return text; }, get quote() { return quote; }, get boxed() { return boxed; }, get held() { return held; }, get frames() { return frame; }, get slots() { return slots; }, get nodes() { return nodes; }, get charm() { return charm; }, pick, start, grab, close, hide: () => close(false),
    // Com a máquina aberta, o que sai da mochila vem para cá.
    sink: () => open.mix || open.box ? { inside: () => inside('mix') || inside('box'), sell() { const p = bag.held?.from; bag.release(); if (p >= 12 && p < 76) grab(p); else system('Guarde o item na mochila primeiro.'); }, grab } : null,
    packet(d) {
      if (d.k === 'goblin') { load().then(() => { close(false); cards = !!d.card; odds = d.odds ?? {}; if (!cards) return show('menu'); show('box'); bag.toggle(true); held = []; fill(); }).catch(e => { console.error(e); system('A tela do Goblin não abriu.'); }); return true; } if (d.k === 'goblinbye') { close(); return true; }
      if (d.k === 'quote') { if (!open.mix || d.at !== main) return true; quote = d; if (d.why) { system(d.why); return clear(), true; } else { turn(); charm = d.charm; amulet = d.guard; dose = d.count ?? (d.choices ? [d.pick] : null); } draw(); return true; } if (d.k === 'boxed') { if (open.box) { boxed = d; note(); } return true; }
      if (d.k === 'mixed') { play(d.good ? 'eMix' : 'eBreak'); system(d.text); busy = false; if (open.mix) { const o = bag.bag[d.at], keep = o && (mix === 'nivel' ? o.lv >= 9 && o.lv < 15 : mix === 'nucleoNivel' || mix === 'artNivel' || mix === 'brinco' || mix?.startsWith('fase') ? o.lv < 15 : mix === 'artGrau') ? d.at : -1; clear(); if (keep >= 0) { main = keep; lend(); consult(); } } else fill(); return true; } return false;
    },
    // A mochila mudou: confere os materiais de novo.
    changed() { if (open.mix && busy) { busy = false; draw(); } else if (open.box && held.some(h => bag.bag[h.from]?.id !== h.it.id)) fill(); },
    external(name, ...a) {
      if (name === 'UIInit') { const k = Object.keys(IDS).find(k => IDS[k] === a[0]); if (!k) return false; wake[k](); return true; } if (name === 'requestSlotInfo' && frame.mix && !frame.box) { cell ??= { x: a[0], y: a[1], k: a[2] }; return true; }
      if (name === 'SetSlotUIInfo') { if (open.mix && mix) spot(a[0], a[1]); return true; } if (!Object.values(open).some(Boolean)) return false;
      if (name === 'onOverGoblinMenu') return true; if (name === 'onClickGoblinMenu') { const to = MENU[a[0]]; if (!to) return true; show('menu', false); show(to[1]); bag.toggle(true); if (to[1] === 'mix') clear(true); else { held = []; fill(); } return true; }
      if (open.mix) {
        if (name === 'OnSelectCategory') { if (a[0] >= 0) pick(a[0]); return true; } if (name === 'OnClickMixStart') { start(); return true; } if (name === 'OnSelectSubItem') return true;
        if (name === 'OnClickNext' || name === 'OnClickPrev') { const k = dosed(a[0]); if (k < 0 || busy) return true; dose = [...quote.count]; dose[k] = Math.max(0, dose[k] + (name === 'OnClickNext' ? 1 : -1)); consult(); return true; }
        if (name === 'OnOverSlot') { const e = [...icons.entries()].find(([k]) => k.startsWith(`${a[0]},${a[1]},`))?.[1]; hint(e?.shown ?? null, e?.r, goods); return true; }
        if (name === 'OnClickSlot' && bag.held) { const p = bag.held.from; bag.release(); if (p >= 12 && p < 76) grab(p); return true; }
        if (name === 'OnClickRSlot' || name === 'OnClickSlot') { if (busy) return true; if (a[0] === RESULT && quote?.choices > 1) { dose = [(quote.pick + 1) % quote.choices]; consult(); return true; } if (name === 'OnClickSlot') return true; if (a[0] === MAIN) clear(); else if (a[0] === EXTRA) { const e = extras()[a[1]]; if (e?.kind === 'charm') charm = 0; else amulet = false; consult(); } return true; }
      }
      if (open.box) { if (/^onClickbtnMix/.test(name)) { if (held.length && boxed && !boxed.why) ask({ k: 'box', at: held.map(h => h.from), go: true }); return true; } const m = /^requestItemSlot(\w+)$/.exec(name); if (m && inside('box')) { const h = under(a[0]); if (m[1] === 'Over') hint(h && !bag.held ? h.it : null, h && area(h), crate); else if (m[1] === 'Out') hint(null); else if (bag.held) { const p = bag.held.from; bag.release(); if (p >= 12 && p < 76) grab(p); } else if (h) { held = held.filter(o => o !== h); hint(null); fill(); } return true; } }
      if (name === 'CloseWindow' && Object.keys(IDS).some(inside)) { close(); return true; } return false;
    },
    tick() { if (!Object.values(open).some(Boolean)) return; if ((open.mix || open.box) && !bag.open) return close(false); fit(); },
  };
}
