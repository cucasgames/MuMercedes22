// Árvores de habilidade: as telas GFx originais MasterSkillTree (3ª classe) e SkillTree4th (4ª classe). Quem manda é o servidor.
// Os ícones não estão nas telas: no cliente o main.exe os desenha por cima, das folhas new_Master_Icon e 4th_Skill_Icon (25 por linha, 20 x 28).
import { call, get, lift } from './avm1.js';
import { question, screen } from './screen.js';
const MASTER = 'g_MasterSkillTree', FOURTH = 'g_SkillTree4th', W = 20, H = 28, ROW = 25, SHEET = 450, ROWS = 7, COLS = 10, DEPTH = 5000, [T_CLASS, T_LEVEL, T_POINT, T_EXP, ...T_TREE] = [1, 2, 4, 8, 16, 32, 64];
// Nomes das três árvores de cada classe: tabela do main.exe no arquivo 0x50B080 (textos 1751, 1755, 1759, 1763, 1767, 3136, 3330, 4606, 5397, 5530, 5792, 5920, 5929, 6063, 6659 e 6809).
const TREES = [['Paz', 'Sabedoria', 'Superação'], ['Proteção', 'Bravura', 'Fúria'], ['Bênção', 'Salvação', 'Tempestade'], ['Solidez', 'Espírito de luta', 'Ultimato'], ['Determinação', 'Justiça', 'Conquista'], ['Guardião', 'Caos', 'Honra'], ['Força de vontade', 'Determinação', 'Destruição'], ['Divindade', 'Retaliação', 'Obsessão'], ['Vingança', 'Severidade', 'Frieza'], ['Punição', 'Crueldade', 'Dureza'], ['Ritual', 'Sangue derramado', 'Sacrifício'], ['Brilho', 'Providência', 'Crepúsculo'], ['Tesouro', 'União', 'Liberdade'], ['Sangue', 'Aniquilação', 'Especulação'], ['Construção', 'Sábio', 'Elemento'], ['Fé', 'Punição', 'Guerra santa']];
const TIERS = { 1137: [127, 227, 239], 1138: [126, 226, 238], 1139: [133, 233, 245], 1140: [124, 222, 236], 1141: [129, 229, 241], 1142: [130, 230, 242], 1143: [126, 226, 238], 1144: [131, 231, 243], 1145: [122, 224, 234], 1146: [132, 232, 244], 1157: [130, 230, 242], 1193: [122, 224, 234], 1194: [122, 224, 234], 1195: [122, 224, 234], 1241: [126, 226, 238], 1242: [126, 226, 238] }; // 4thtreesideoption: um ícone por nível de ativação
const TEXT4 = { SkillUpgradeTab: 'Melhorias', ActiveSkillTab: 'Explosão do mal', PassiveSkillOption: 'Opções de magia', PassiveDebuffOption: 'Opções de mal', SelectDebuffTitle: 'Escolha do mal', ExplainSelectDebuff: 'Escolha uma das duas opções abaixo. Ela vale para a magia que está sendo melhorada.', Btn_OK: 'OK', Btn_Cancel: 'Cancelar', StatTitle: 'Atributos da 4ª classe', AvailableStatText: 'Pontos para distribuir', AccumulatedStatText: 'Pontos já dados', PointExpain: 'Botão direito: 8 de uma vez. Distribua de 8 em 8.', PointResult: 'Vai gastar 0 pontos da árvore.' };
const STAT = ['Força', 'Agilidade', 'Vitalidade', 'Energia', 'Comando'], commas = n => Number(n).toLocaleString('en-US'), num = v => String(Math.round(v * 100) / 100).replace('.', ','), esc = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
const LINK = { on: 1, off: 2, dotOn: 3, dotOff: 4, purpleOn: 5, purpleOff: 6 }, BACK = { 1: 1, 2: 1, 3: 3, 4: 2 }; // moldura por tipo de casa: amarela (magia), vermelha (escolha do mal) e roxa (mal), como dizem os textos 5262, 5263 e 5266

export function trees({ cli, S, system, popup, info, titleOf }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const tip = Object.assign(document.createElement('div'), { className: 'magia-dica arvore', hidden: true }); document.body.append(tip);
  const sheets = new Map(), sheet = n => { if (!sheets.has(n)) { sheets.set(n, null); cli.load(`/assets/Interface/${n}.OZJ`, true).then(r => { const c = new OffscreenCanvas(r.w, r.h); c.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(r.bytes), r.w, r.h), 0, 0); sheets.set(n, c); dirty = true; }).catch(() => sheets.delete(n)); } return sheets.get(n); };
  let book = null, three = null, four = null, dirty = false, tab = 0, page = 0, over = null, branch = null, stat = null, built = false, bound = [];
  const icon3 = (n, on) => [`new_Master_${on ? '' : 'non_'}Icon${n >= SHEET ? '01' : ''}`, n % SHEET], icon4 = (n, on) => [`4th_Skill_${on ? '' : 'Non_'}Icon`, n];
  // Ícone dentro de um clipe da tela, no lugar do botão btn.
  const pics = new Map();
  function paint(key, home, btn, [file, n], on = true) {
    const im = sheet(file); if (!im || !home) return; const x = btn?._x ?? 0, y = btn?._y ?? 0, w = btn?._width || W, h = btn?._height || H, sign = [file, n, on, x, y, w, h].join(); let e = pics.get(key); if (e && (e.home !== home || e.node.dead)) { if (!e.node.dead) e.node.drop(); e = null; }
    if (!e) { const node = S.blank(home, 'icone' + key, DEPTH + (key === 'd1' ? 1 : 0)); node.o.hitTestDisable = true; pics.set(key, e = { node, home }); } if (e.sign === sign) return; e.sign = sign; const k = Math.min(w / W, h / H), x0 = x + (w - W * k) / 2, y0 = y + (h - H * k) / 2, x1 = x0 + W * k, y1 = y0 + H * k;
    e.node.art = [{ fill: { bitmap: { src: im, x: n % ROW * W, y: Math.floor(n / ROW) * H, w: W, h: H }, m: [k, 0, 0, k, x0, y0], scaled: true }, paths: [[[x0, y0, x1, y0], [x1, y0, x1, y1], [x1, y1, x0, y1], [x0, y1, x0, y0]]] }]; e.node.o._visible = on; S.dirty = true;
  }
  const wipe = p => { for (const [k, e] of pics) if (k.startsWith(p)) { if (!e.node.dead) e.node.drop(); pics.delete(k); } };
  const clip = o => o && [...S.live].find(c => c.o === o), dig = (o, ...l) => l.reduce((v, k) => v && get(v, k), o);
  const master = screen({ S, file: 'MasterSkillTree', id: MASTER, z: 982, align: 0, ready: () => { dirty = true; } }), fourth = screen({ S, file: 'SkillTree4th', id: FOURTH, z: 983, align: 0, ready: w => { w.send('SetText', TEXT4); dirty = true; } });
  const both = [master, fourth], hint = t => { tip.hidden = !t; if (t) { tip.textContent = t; const [x, y] = S.mouse.map((v, i) => v * S.fit - S.pan[i]); Object.assign(tip.style, { bottom: 'auto', left: Math.min(x + 14, innerWidth - 300) + 'px', top: Math.min(y + 14, innerHeight - tip.offsetHeight - 6) + 'px' }); } };
  // As telas avisam só quando o ponteiro entra; a saída é medida aqui.
  const on = ([, key, at]) => { const [x, y] = S.mouse; if (!key) return Math.hypot(x - at[0], y - at[1]) < 60; const e = pics.get(key); if (!e || e.node.dead) return false; const b = e.node.bounds(e.node.world(), null); return !!b && x >= b[0] - 3 && x <= b[2] + 3 && y >= b[1] - 3 && y <= b[3] + 3; };
  const sure = (...a) => { over = null; hint(''); question(popup(), ...a); };
  const fill = (t, v) => t.replace('{v}', num(v)), join = l => l.filter(Boolean).join('\n');

  // ---- 3ª classe
  const row3 = at => book?.three.find(r => r[0] === at), now3 = at => three?.l.find(r => r[0] === at);
  function draw3() {
    if (!master.frame || !book || !three) return; const w = master, i = info(), spent = [0, 0, 0]; if (bound[0] !== book) { bound[0] = book; wipe('a'); w.send('Init'); w.send('SetSkillSlot', book.three.map(r => r[0]).join() + ','); for (const r of book.three) w.send('SetArrowDirection', r[0], book.arrows[r[0]] ?? 0); }
    for (const r of book.three) { const v = now3(r[0]); if (!v) continue; spent[r[6]] += v[2]; w.send('SetRank', r[0], v[2]); const s = dig(w.frame.o, 'amcSkill', r[0] - 1, 'mcSkillSlot'); paint('a' + r[0], clip(s), s && get(s, 'btnBase'), icon3(r[3], v[2] > 0 || !v[7])); }
    w.send('SetText', T_CLASS, titleOf(i.who)); w.send('SetText', T_LEVEL, `Nível mestre: ${i.who.ml ?? 0}`); w.send('SetText', T_POINT, `Pontos: ${three.points}`); const s = i.status, a = s.exp - s.prevExp, b = s.nextExp - s.prevExp; w.send('SetText', T_EXP, `EXP: ${(Math.max(0, a) / Math.max(1, b) * 100).toFixed(2).replace('.', ',')}%`); T_TREE.forEach((t, k) => w.send('SetText', t, `${TREES[book.cls][k]}: ${spent[k]}`));
  }
  function hint3(at) { const r = row3(at), v = now3(at); if (!r || !v) return ''; return join([r[2], `${r[5]}ª fileira, nível ${v[2]}/${v[3]}`, r[4] && fill(r[4], v[5] || v[6]), v[5] && v[6] && r[4].includes('{v}') ? `Próximo nível: ${num(v[6])}` : '', v[2] < v[3] && `Pontos necessários: ${v[4]}`, r[8] && `Pede: ${r[8]}`, r[7].length && `Pede no nível 10: ${r[7].join(', ')}`, v[7]]); }
  function click3(at) { const r = row3(at), v = now3(at); if (!v) return; if (v[7]) return system(v[7]); sure('Árvore mestre', `Melhorar ${r[2]}?\nVai gastar ${v[4]} ${v[4] > 1 ? 'pontos' : 'ponto'}.`, ok => ok && ask({ k: 'learn', n: 3, id: r[1] })); }

  // ---- 4ª classe
  const groups = t => [...new Set(book.four.filter(r => (r[6] === 2 ? 2 : 0) === t).map(r => r[0]))], group = () => groups(tab)[page], here = () => book.four.filter(r => r[0] === group()), now4 = r => four?.l.find(v => v[0] === r[0] && v[1] === r[1]), slot4 = at => here().find(r => r[1] === at);
  const cells = () => dig(fourth.frame?.o, 'm_mcSkillGroup', 'm_mcSkillSlotArray'), born = () => { const l = cells(); return l && dig(l, ROWS * COLS - 1, 'btnSlot'); };
  function draw4() {
    const w = fourth, i = info(); if (!w.frame || !book || !four) return; if (!built) { built = true; w.send('GenerateSkillTree', { NumLines: ROWS, NumRows: COLS }); return; } if (!born()) return;
    if (bound[1] !== book) { bound[1] = book; tab = page = 0; w.send('SetTabInfo', [0, 2].map(t => ({ TabIndex: t, GroupIndexList: groups(t) }))); }
    w.send('SetClassName', titleOf(i.who)); w.send('SetLevel', `Nível mestre: ${i.who.ml ?? 0}`); w.send('SetRemainPoint', `Pontos: ${four.points}`); const s = i.status; w.send('SetExp', `EXP: ${(Math.max(0, s.exp - s.prevExp) / Math.max(1, s.nextExp - s.prevExp) * 100).toFixed(2).replace('.', ',')}%`); w.send('SetCurrentPage', tab, page);
    const l = here(), lv = at => { const r = slot4(at); return r ? now4(r)?.[3] ?? 0 : 0; }; w.send('SetSkillSlots', { GroupIndex: group(), UIGroup: tab, SlotInfo: l.map(r => { const v = now4(r); return { Index: r[1], CurrentPoint: v[3], MaxPoint: v[4], SlotBG: BACK[r[7]] }; }) });
    w.send('SetSkillSlotLinkInfo', { LinkInfo: l.flatMap(r => r[8].filter(n => n >= 0).map(n => { const to = slot4(n), on = lv(r[1]) >= r[9] && r[9] > 0, p = to?.[7] === 3; return { From: r[1], To: n, LinkState: p ? (on ? LINK.purpleOn : LINK.purpleOff) : on ? LINK.on : LINK.off }; })) });
    const seen = new Set(); for (const r of l) { const o = dig(cells(), r[1], 'mcSkillSlot'), v = now4(r); seen.add('b' + r[1]); paint('b' + r[1], clip(o), o && get(o, 'btnBase'), icon4(r[4], v[3] > 0 || !v[8])); } for (const [k, e] of pics) if (k[0] === 'b') e.node.o._visible = seen.has(k);
    w.send('CreateSideOption', book.sides.map((r, k) => { const v = four.s[k]; return { tooltipText: `<font color='${v[3] ? '#ffffff' : '#8c8c8c'}'>${esc(r[3])}</font>`, skillPoint: v[3], lockState: four.used[r[0]] >= r[5][0] ? 2 : 1, bgState: r[0] + 1 }; }));
    book.sides.forEach((r, k) => { const o = dig(w.frame.o, 'mcSkillTree4th', 'mcSideOption' + k), open = four.used[r[0]] >= r[5][0], tier = Math.max(0, r[5].findLastIndex(n => four.used[r[0]] >= n)); paint('c' + k, clip(o), o && get(o, 'btnBase'), icon4(TIERS[r[2]][tier], open)); });
  }
  const hint4 = at => { const r = slot4(at), v = r && now4(r); return v ? join([r[3], `Nível ${v[3]}/${v[4]}`, fill(r[5], v[6] || v[7]), v[6] && v[7] && r[5].includes('{v}') ? `Próximo nível: ${num(v[7])}` : '', v[3] < v[4] && `Pontos necessários: ${v[5]}`, v[8]]) : ''; };
  const hintSide = k => { const r = book.sides[k], v = four.s[k], used = four.used[r[0]], next = r[5].findIndex(n => used < n); return join([r[3], `Nível ${v[3]}/${v[4]}`, fill(r[4], v[6] || v[7]), v[6] && v[3] < v[4] && `Próximo nível: ${num(v[7])}`, `Pontos usados neste lado: ${used}`, next >= 0 && `Com ${r[5][next]} pontos, vai até o nível ${r[6][next]}.`, v[8]]); };
  function click4(at) {
    const r = slot4(at), v = r && now4(r); if (!v) return; if (v[8]) return system(v[8]); const pair = here().filter(o => o[7] === 3);
    if (r[7] === 3 && !v[3] && pair.length === 2) { over = null; branch = pair; fourth.send('SetBranchSkillInfo', pair.map(o => ({ skillGroup: o[0], skillIndex: o[1], skillExplain: fill(o[5], now4(o)[7]) }))); fourth.send('VisibleSetBranchSkill', true); pair.forEach((o, k) => { const m = dig(fourth.frame.o, 'mcSelectSkill'); paint('d' + k, clip(m), get(m, 'btnBranchSkill' + k), icon4(o[4], true)); }); hint(''); return; }
    sure('Árvore da 4ª classe', `Melhorar ${r[3]}?\nVai gastar ${v[5]} ${v[5] > 1 ? 'pontos' : 'ponto'}.`, ok => ok && ask({ k: 'learn', n: 4, g: r[0], l: r[1] }));
  }
  const lead = () => book.cls === 4, words = l => { const who = info().who, keys = ['str', 'agi', 'vit', 'ene', 'cmd'], N = ['Strength', 'Dexterity', 'Vitality', 'Energy', 'Charisma'], o = {}; N.slice(0, lead() ? 5 : 4).forEach((n, k) => { o['Explain' + n] = STAT[k]; o[n] = String(who[keys[k]] ?? 0); o['Add' + n] = four.given[k]; }); return o; };
  function clickSide(k) {
    const r = book.sides[k], v = four.s[k]; if (!r) return; if (!r[7]) { if (v[8]) return system(v[8]); return sure('Árvore da 4ª classe', `Melhorar ${r[3]}?\nVai gastar ${v[5]} ponto.`, ok => ok && ask({ k: 'side', n: 4, t: r[0], s: r[1] })); }
    if (v[8] && !four.free) return system(v[8]); stat = r; const w = fourth; over = null; hint(''); w.send('SetCurrentSideOptionSkillPoint', v[3], v[8] ? 0 : Math.min(four.points, v[4] - v[3]), v[4]); w.send('SetStatInfoText', words()); w.send(lead() ? 'VisibleStatPointEx' : 'VisibleStatPoint', true);
  }
  function toggle(n) {
    const w = n === 3 ? master : fourth, o = n === 3 ? fourth : master; if (w.on) return shut(); o.show(false); over = null; hint(''); const i = info(); if (n === 3 && (i.who.evo ?? 1) < 3) return system('A árvore mestre é de quem tem a 3ª classe.'); if (n === 4 && (i.who.evo ?? 1) < 4) return system('Esta árvore é de quem tem a 4ª classe.');
    ask({ k: 'tree', n, ...(book?.cls !== i.who.cls && { book: 1 }) }); w.open().then(() => { dirty = true; }).catch(() => system('Não foi possível abrir a árvore.'));
  }
  const shut = () => { for (const w of both) w.show(false); hint(''); over = stat = branch = null; };
  return {
    toggle, ask, get busy() { return dirty; }, where(k) { const e = pics.get(k), b = e && e.node.bounds(e.node.world(), null); return b && [(b[0] + b[2]) / 2, (b[1] + b[3]) / 2]; }, get open() { return both.some(w => w.on); }, get book() { return book; }, get cards() { return { three, four }; }, master, fourth,
    packet(o) { if (o.k === 'treebook') { book = o; wipe(''); bound = []; dirty = true; return true; } if (o.k !== 'tree') return false; if (o.n === 3) three = o; else four = o; dirty = true; return true; },
    external(name, ...a) {
      if (name === 'UIInit') return both.some(w => w.born(a[0])); if (!both.some(w => w.frame)) return false; const n = Number(a[0]);
      if (name === 'RequestPositionInfo' || name === 'RequestSlotUIInfo' || name === 'RequestSideOptionUIPos' || name === 'RequestSideOptionUISize' || name === 'RequestSelectBranchUIPos' || name === 'OnBtnClickChangeStat' && four) { if (name === 'OnBtnClickChangeStat') fourth.send('SetStatInfoText', words()); return true; }
      if (name === 'CloseWindow') { if (!both.some(w => w.inside())) return false; shut(); return true; } if (!this.open) return false;
      if (name === 'OnBtnSkillSlotOver') { over = [() => hint3(n), 'a' + n]; return true; } if (name === 'OnClickBtnSkillSlot') { click3(n); return true; } if (name === 'OnBtnExpOver') { const s = info().status; over = [() => `EXP: ${commas(Math.max(0, s.exp - s.prevExp))} / ${commas(s.nextExp - s.prevExp)}`, null, [...S.mouse]]; return true; }
      if (name === 'OnMouseOverSlot') { over = [() => hint4(Number(a[1])), 'b' + a[1]]; return true; } if (name === 'OnMouseClickSlot') { click4(Number(a[1])); return true; } if (name === 'OnBtnOverSideOption') { over = [() => hintSide(n), 'c' + n]; return true; } if (name === 'OnBtnClickSideOption') { clickSide(n); return true; }
      if (name === 'OnChangeTab') { tab = n; page = 0; dirty = true; return true; } if (name === 'onClickprevBtn') { if (page > 0) page--; dirty = true; return true; } if (name === 'onClicknextBtn') { if (page < groups(tab).length - 1) page++; dirty = true; return true; }
      if (name === 'SelectBranchSkill') { ask({ k: 'learn', n: 4, g: n, l: Number(a[1]) }); branch = null; return true; } if (name === 'VisibleBranchSkill') { branch = null; return true; } if (name === 'OnClickUpgradeSideStat') { if (stat) ask({ k: 'stat', n: 4, t: stat[0], s: stat[1], v: a.map(Number) }); return true; } if (name === 'VisibleStat') { if (!a[0]) stat = null; return true; } return false;
    },
    tick() { const w = both.find(o => o.on); if (!w) return; w.fit(); if (dirty) { dirty = false; if (w === master) draw3(); else { draw4(); if (!born()) dirty = true; } } if (over) { if (on(over)) hint(over[0]()); else { over = null; hint(''); } } },
    hide() { shut(); three = four = book = null; bound = []; }, shut,
  };
}
