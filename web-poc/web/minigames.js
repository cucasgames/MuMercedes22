// Minigames de cartas e inventário de evento, nas telas originais: MiniGameRummy, MiniGameHelpWindow, BombHunt, JewelBingo, NumberBaseball e EventInventoryFrame.
// Quem decide tudo é o servidor (server/minigames.mjs). Textos do cliente (4146 a 4187, 4555 a 4558, 4940 a 4998, 5123 a 5188, 5336 a 5338, 6005 e 6006) em português.
import { call, get, lift, set } from './avm1.js';
import { describe } from './inventory.js';
import { question, screen } from './screen.js';
const RUMMY = 7, BOMB = 8, BINGO = 9, BALL = 11, SLOTS = 32, EMPTY = 255, HAND = 8, NAMES = { [RUMMY]: 'MU Rummy', [BOMB]: 'Caça às Bombas', [BINGO]: 'Jewel Bingo', [BALL]: 'Bolas e Números' };
const head = t => `<FONT color='#ffaa00' size='12'>${t}</FONT><BR>`, body = l => `<FONT color='#ebebeb'>${l.map(t => ' - ' + t).join('<BR>')}</FONT><BR><BR>`, START = 'Junte 24 pedaços de carta, que caem dos monstros, para formar um baralho. Cada partida gasta um.';
const RULES = head('Como jogar') + body(['Clique no baralho, no canto de baixo à esquerda, para virar cartas.', 'Clique em uma carta e depois em uma casa vazia para movê-la.', 'Com o botão direito, a carta é jogada fora.', 'Três cartas que combinam nas casas de cima dão pontos.', 'Ao encerrar, você recebe o prêmio dos pontos.'])
  + head('Pontos') + body(['Mesma cor em sequência: de 50 (1 2 3) a 100 (6 7 8)', 'Cores diferentes em sequência: de 10 a 60', 'Mesmo número: de 20 (1 1 1) a 90 (8 8 8)']) + head('Prêmio') + body(['Menos de 250 pontos: caixa inferior', 'De 250 a 399: caixa intermediária', '400 ou mais: caixa superior', 'No jogo X3 são três baralhos e três caixas']);
const TRIPLE = head('Jogo X3') + body(['Gasta três baralhos. Os pontos se fazem do mesmo jeito.', 'O prêmio é o mesmo, em três caixas.']);
const MINES = head('Como jogar') + body(['Clique em uma casa vazia para abrir.', 'O número diz quantas bombas há nas 8 casas em volta.', 'Com o botão direito você põe uma carta de bomba.', 'Ache todas as bombas sem pisar em nenhuma.']) + head('Pontos') + body(['Número: x10', 'Carta certa: 50', 'Carta errada: -20', 'Pisar na bomba: -50', 'Limpar o campo: 500']) + head('Prêmio') + body(['0 a 150: caixa inferior', '151 a 850: caixa intermediária', '851 a 1100: caixa superior', 'Mais de 1100: caixa de luxo']);
const LINES = head('Começo') + body([START]) + head('Como jogar') + body(['Clique em uma joia à direita e ponha no tabuleiro.', 'O botão de distribuir põe todas de uma vez.', 'Marque a joia sorteada e forme linhas.', 'As linhas que passam pelo centro valem mais.']) + head('Pontos') + body(['Linha pelo centro: 312', 'Linha comum: 240', 'Joia: 45']) + head('Prêmio') + body(['1000 ou mais: caixa premium', '900 ou mais: caixa superior', '700 ou mais: caixa intermediária', 'Menos de 700: caixa inferior']);
const DIGITS = head('Começo') + body([START]) + head('Como jogar') + body(['Descubra o número secreto de 3 algarismos diferentes.', 'S: algarismo certo no lugar certo.', 'B: algarismo certo em outro lugar.', 'OUT: nenhum algarismo certo.', 'São 5 tentativas; SSS encerra o jogo.']) + head('Pontos') + body(['Cada S: 40. Cada B: 10.', 'SSS: 600, 500, 400, 320 ou 285, conforme a tentativa']) + head('Prêmio') + body(['Mais de 450: caixa superior', 'De 300 a 450: caixa intermediária', 'Menos de 300: caixa inferior']);
// Avisos do Rummy, com os números de MuRummyMng.cpp.
const SAY = { 0: 'Falta baralho.', 1: 'Clique no baralho para virar cartas.', 2: 'Não dá para virar mais cartas.', 3: 'Não dá para virar cartas durante a combinação.', 4: 'A carta foi jogada fora.', 5: 'As cartas combinaram!', 6: 'As cartas não combinam.', 7: 'Falta espaço no inventário.', 12: 'O jogo especial pede uma carta especial.' };
// murummyslot.bmd: as casas 0 a 4 mostram, 5 a 7 combinam, 8 é a carta especial e 9, a especial na combinação. Moldura de escolhida, de baralho e de trancada; e o que conta em cada combinação.
const PLACES = [...Array(5).fill([1, 0, 3, 0, 0, 0, 0, 0]), ...Array(3).fill([1, 0, 3, 1, 0, 38, 1, 1]), [2, 4, 3, 0, 0, 0, 0, 0], [2, 0, 3, 1, 38, 0, 0, 1]], LOCK = 2, READY = 1, PLAY = 2, EFFECT = { no: 1501, ok: 1502 };

export function minigames({ cli, S, system, bag, popup, hud, play }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'mini', ...o })), (p, n) => cli.m._poc_send(p, n)), fail = what => e => { console.error(e); system(`A tela ${what} não abriu.`); };
  let closed = false, known = false, signs = null, state = { rummy: null, bomb: null, bingo: null, ball: null }, list = {}, tip = null, goods = null, held = null, hand = null; const icons = new Map(), timers = new Map();
  const later = (k, ms, f) => { clearTimeout(timers.get(k)); timers.set(k, setTimeout(f, ms)); };

  // ---- inventário de evento
  const pocket = screen({ S, file: 'EventInventoryFrame', id: null, z: 979.1, ready(w) { w.send('InitText', 'Inventário de evento', 'Aqui ficam os itens de evento. O botão direito usa.'); goods = S.blank(w.at('m_mcMovie.mcEventInventory') ?? w.at('mcEventInventory'), 'itens', 5000); goods.o.hitTestDisable = true; } });
  const slot = i => pocket.at(`mcEventInventory.isSlot${i}`), hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.it, bag.who, bag.classes) : null, e?.r, goods); };
  function area(i, it) { const c = slot(i), b = slot(i % 8 === 7 ? i - 1 : i + 1), h = goods.world(); if (!c || !b) return null; const m = c.world(), n = Math.abs(b.world()[4] - m[4]) / h[0]; return [(m[4] - h[4]) / h[0], (m[5] - h[5]) / h[3], n * (it?.w ?? 1), n * (it?.h ?? 1)]; }
  const under = () => { const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; for (let i = 0; i < SLOTS; i++) { const r = area(i); if (r && x >= r[0] && y >= r[1] && x < r[0] + r[2] && y < r[1] + r[3]) return i; } return null; };
  const owner = i => Object.keys(list).map(Number).find(k => { const it = list[k], x = i % 8 - k % 8, y = (i / 8 | 0) - (k / 8 | 0); return x >= 0 && y >= 0 && x < it.w && y < it.h; }) ?? null;
  function paint() {
    if (!pocket.on) return; const keep = new Set(); for (const [k, it] of Object.entries(list)) { const r = held !== +k && area(+k, it); if (!r) continue; const key = [k, it.id, it.lv, it.dur, ...r.map(Math.round)].join(); keep.add(key); let e = icons.get(key); if (!e) icons.set(key, e = bag.make(goods, 'e' + key, +k + 1, it, r)); e.it = it; e.at = +k; e.r = r; }
    for (const [k, e] of icons) if (!keep.has(k)) { if (tip === e) hint(null); e.node.drop(); icons.delete(k); }
  }
  function drop() { hand?.node.drop(); hand = null; held = null; paint(); }
  function lift1(k) { const it = list[k]; hint(null); held = k; const [, , w, h] = area(k, it); hand = bag.make(goods, 'mao', 900, it, [0, 0, w, h]); hand.w = w; hand.h = h; paint(); follow(); }
  function follow() { if (!hand) return; const h = goods.world(), n = hand.node; n.x = (S.mouse[0] - h[4]) / h[0] - hand.w / 2; n.y = (S.mouse[1] - h[5]) / h[3] - hand.h / 2; n.fit(); }
  function press(right) { const i = under(), k = i === null ? null : owner(i); if (held !== null) { const a = held; drop(); if (!right && i !== null && i !== a) ask({ g: 'pocket', op: 'move', i: a, b: i }); return; } if (k === null) return; if (right) { hint(null); ask({ g: 'pocket', op: 'use', i: k }); } else lift1(k); }
  const pocketShut = () => { if (!pocket.on) return false; drop(); hint(null); pocket.show(false); return true; }, pocketOpen = () => pocket.open().then(paint);

  // ---- MU Rummy
  const help = screen({ S, file: 'MiniGameHelpWindow', id: null, z: 979.9, ready: w => w.send('SetTextInfo', 'MU Rummy', 'Ajuda do MU Rummy', RULES, 'Fechar') });
  const rummy = screen({ S, file: 'MiniGameRummy', id: null, z: 979.2, ready(w) { for (const l of PLACES) w.send('AddSlotInfo', ...l); w.send('InitText', 'Evento: MU Rummy', 'MU Rummy', 'Pontos', 'Começar', 'Sair', 'Ajuda', 'Jogo comum', 'Jogo especial'); w.send('SetVisibleEventBG', 0, false); for (const [b, t] of [['btnGameStartX3', 'Começar X3'], ['btnPlayX3', 'Jogar X3'], ['btnCancel', 'Voltar']]) { const n = w.at('mcMiniGameRummy.mcEvent1.' + b) ?? w.at('m_mcMovie.mcMiniGameRummy.mcEvent1.' + b); if (n) set(n.o, 'label', t); } } });
  let faces = [], scene = 0, triple = false, still = false;
  const note = (n, t) => { rummy.send('SetSystemMessage' + n, t); if (t) later('note' + n, 3000, () => rummy.send('SetSystemMessage' + n, '')); };
  function lobby(d, x3) { scene = READY; triple = x3; rummy.send('SetMovieClipType', READY, x3); rummy.send('SetEventInfoText', x3 ? TRIPLE : RULES); rummy.send('SetSelectType', 1, !!d.specials); rummy.send('SetSelectType', 0, true); }
  function places(d) {
    const fresh = scene !== PLAY; if (fresh) { scene = PLAY; faces = []; rummy.send('SetMovieClipType', PLAY, d.x3); rummy.send('SetSystemMessage3', '* Jogar fora: botão direito'); for (let i = 0; i < 10; i++) { rummy.send('InitCardSlot', i); if (i >= HAND && !d.special) rummy.send('SetSlotSelected', i, LOCK); } rummy.send('SetCurrentScore', ''); }
    if (d.move) { const [a, b] = d.move; rummy.send('MoveCard', a, b, d.l[b]); faces = [...d.l]; play('MuRummy_card_move'); if (a === HAND) rummy.send('SetSlotSelected', HAND, 0); }
    else { still = true; d.l.forEach((f, i) => { if (faces[i] === f || faces[i] === undefined && !f) return; if (i >= HAND && !d.special) return; rummy.send('InitCardSlot', i); if (f) rummy.send('AddCard', i, f); }); still = false; faces = [...d.l]; }
    rummy.send('SetLeftCard0', d.left[0]); if (d.special) rummy.send('SetLeftCard1', d.left[1]); rummy.send('SetTotalScore', d.score + (d.x3 ? ' X 3' : ''));
  }
  function rummyDraw(d) {
    const was = state.rummy; state.rummy = d; if (d.open) { scene = 0; rummy.open().then(() => { if (state.rummy?.on) places(state.rummy); else lobby(state.rummy, false); }).catch(fail('do MU Rummy')); if (d.m === undefined) return; }
    if (d.m === 9) { system(`Você ganhou: ${d.item}. Pontos: ${d.total}.`); } if (!rummy.on) return;
    const ends = d.m === 5 || d.m === 6; if (ends) { const k = d.m === 5 ? EFFECT.ok : EFFECT.no; rummy.send('SetAlarm', k, 250); play(d.m === 5 ? 'MuRummy_card_success' : 'MuRummy_card_fail'); if (d.won) rummy.send('SetCurrentScore', String(d.won)); later('efeito', 2000, () => { rummy.send('ClearAlarm', k); if (state.rummy?.on) places(state.rummy); }); }
    else if (d.on) places(d); else if (was?.on || scene !== READY || d.m === undefined) lobby(d, false); if (d.m === 4) play('MuRummy_card_remove'); if (SAY[d.m]) note(scene === PLAY ? 2 : 1, SAY[d.m]);
  }

  // ---- bombas
  const bomb = screen({ S, file: 'BombHunt', id: null, z: 979.3, ready(w) {
    w.send('SetContentTitle', NAMES[BOMB]); w.send('SetHelpTitle', 'Ajuda'); w.send('SetHelpText', MINES); w.send('SetGameTitle', 'Bombas restantes', 'Pontos');
    w.send('SetScoreTitle', { ScoreTitle: 'Resultado', NumberScoreTitle: 'Números', SucceedBombScoreTitle: 'Bombas achadas', FailedBombScoreTitle: 'Cartas erradas', ExplodedBombScoreTitle: 'Pisou na bomba', ClearScoreTitle: 'Campo limpo', TotalScoreTitle: 'Total' });
  } });
  let cells = null; const laid = () => { cells?.done(); };
  const grid = d => cells ??= (() => { const o = {}; o.wait = new Promise(r => { o.done = r; }); bomb.send('CreateCell', d.rows, d.cols); bomb.send('CreateEffects', d.bombs); return o; })();
  async function bombDraw(d) {
    state.bomb = d; if (d.open) await bomb.open().catch(fail('das bombas')); if (!bomb.on) return; grid(d); await cells.wait; if (state.bomb !== d) return; if (d.begin || d.state === 1) bomb.send('InitializeGame');
    const l = Array.from({ length: d.rows * d.cols }, (_, i) => ({ CellIndex: i, NumNeighborBombs: 0, CellState: 0, CorrectMark: false })); for (const [i, s, v, ok] of d.l) l[i] = { CellIndex: i, NumNeighborBombs: v, CellState: s, CorrectMark: !!ok }; if (d.state > 1) bomb.send('RefreshCell', l);
    bomb.send('SetRemainBombs', d.left); bomb.send('SetCurrentScore', String(d.score)); bomb.send('SetActionButtonText', ['', 'Começar', 'Sair', 'Pegar o prêmio'][d.state]); if (d.m === 0) system(SAY[0]);
    if (d.state === 3) { const [n, a, b, c, e, t] = d.end; bomb.send('SetResultScore', { NumberScore: String(n), SucceedBombScore: String(a), FailedBombScore: b ? '-' + b : '0', ExplodedBombScore: c ? '-' + c : '0', ClearScore: String(e), TotalScore: String(t) }); if (d.over) { if (d.boom >= 0) bomb.send('Boom', d.boom); else bomb.send('PlaySuccessEffect'); } }
    bomb.send('SetGameState', d.state, d.over ? 2000 : 0); // ESTIMADO: dois segundos vendo o campo antes do resultado
  }

  // ---- Jewel Bingo
  const bingo = screen({ S, file: 'JewelBingo', id: null, z: 979.4, ready: w => w.send('InitText', { title: NAMES[BINGO], help: 'Ajuda', helpExplain: LINES, lackCard: SAY[0], startGame: 'Começar', autoRegist: 'Distribuir', getGift: 'Pegar o prêmio', explainGift: 'Escolha a caixa que combina com o tabuleiro.', explainRegist: 'Clique em uma joia e ponha no tabuleiro.', explainAutoRegist: 'O botão Distribuir põe as joias que faltam.', selectJewel: 'Marque a joia igual à da caixa.', scoreLucky: 'Linhas do centro', scoreNormal: 'Linhas comuns', scoreJewel: 'Joias', scoreTotal: 'Total', explainSelectBox: 'Escolha a caixa que combina com o tabuleiro.', timeSelectBox: 'Todas as joias estão no lugar.', remainTime: 'O jogo acabou. Veja os seus pontos.', explainSetJewel: 'Ponha a joia escolhida no tabuleiro.', errorSelectJewel: 'Escolha a joia à direita.', errorSelectTile: 'Clique em uma joia e ponha no tabuleiro.', gameOver: 'O jogo acabou. Veja os seus pontos.' }) });
  function bingoDraw(d) {
    const was = state.bingo; state.bingo = d; const show = () => {
      if (!bingo.on) return; if (d.m === 0) system(SAY[0]); if (d.bad) return bingo.send('SetWaitRelease'); if (d.begin) bingo.send('StartGame'); if (!d.state) { bingo.send('InitGame'); return bingo.send('SetGameState', 0); }
      const tiles = () => bingo.send('SetTile', [0, ...d.cells, ...d.left]);
      if (d.state === 2) { if (d.begin || d.open) bingo.send('SetGameState', 2); return tiles(); } if (d.state === 3) { tiles(); bingo.send('SetGameState', 3); return bingo.send('OpenGameBox'); }
      if (d.open && d.state === 4) bingo.send('SetGameState', 4); bingo.send('SetJewel', [0, d.next, d.draws, ...d.line.map(Boolean), ...d.cells, d.set]); if (d.state === 5) { bingo.send('SetGameState', 5); bingo.send('GameResult', [...d.cells, ...d.line.map(Boolean), ...d.points]); }
    }; if (d.open) bingo.open().then(show).catch(fail('do Jewel Bingo')); else show();
  }

  // ---- bolas: esta tela é das janelas novas do HUD (KeyWindow), que não se apresentam por UIInit
  const field = S.blank(S.root, 'janela-NumberBaseball', 979.5); field.o._visible = false; let ball = null, loading = null, ballOn = false; const tell = (f, ...a) => ball && call(get(ball.o, f), ball.o, ...a.map(lift));
  const ready = () => loading ??= (async () => { await S.load('NumberBaseball', field, null); ball = [...S.live].find(c => { let n = c; while (n && n !== field) n = n.parent; return n && c !== field && get(c.o, 'SettingPlayInfo'); }); if (!ball) throw new Error('NumberBaseball não respondeu'); for (let i = 0; i < 200 && get(ball.o, 'gameState') === undefined; i++) await new Promise(r => setTimeout(r, 16)); tell('setTextInfo', { title: NAMES[BALL], HelpExplain: DIGITS, btnStart: 'Começar', GameExplain: 'Os algarismos entram na ordem dos cliques.', GetReward: 'O prêmio foi para a caixa da Gremory.' }); })().catch(e => { loading = null; throw e; });
  const ballShut = () => { if (!ballOn) return false; ballOn = false; field.o._visible = false; S.move(...S.mouse); return true; };
  function ballDraw(d) {
    state.ball = d; const show = () => { if (!ballOn) return; if (d.m === 0) system(SAY[0]); if (d.begin) tell('StartGame'); if (!d.state) { if (d.open) tell('InitGame'); return; } tell('SettingPlayInfo', { Strikes: d.hits, Balls: d.balls, GuessNumber: d.l, Score: d.score, TargetNumber: d.key ?? [EMPTY, EMPTY, EMPTY], Restart: !!d.open, GameState: d.state }); };
    if (d.open) ready().then(() => { ballOn = true; field.o._visible = true; tell('openWindow'); place(); S.move(...S.mouse); show(); }).catch(fail('das bolas')); else show();
  }
  function place() { const b = ball?.o; if (!b) return; const w = Number(get(b, '_width')); set(b, '_x', Math.max(0, Math.floor(S.w / S.scale / 2 - w - 140))); set(b, '_y', 60); } // NOSSO: à esquerda, para não cobrir o inventário de evento

  const wins = { [RUMMY]: rummy, [BOMB]: bomb, [BINGO]: bingo }, isOn = t => t === BALL ? ballOn : wins[t].on;
  const shutGame = () => { help.show(false); let any = ballShut(); for (const w of Object.values(wins)) if (w.on) { w.show(false); any = true; } if (any) pocketShut(); return any; };
  function open(t) { if (isOn(t)) return shutGame(); shutGame(); ask({ op: 'window', t }); }
  const draw = { rummy: rummyDraw, bomb: bombDraw, bingo: bingoDraw, ball: ballDraw };
  return {
    pocket, rummy, bomb, bingo, help, open, area, get ball() { return ball; }, get ballOn() { return ballOn; }, get state() { return state; }, get list() { return list; }, get held() { return held; },
    close: () => help.on ? (help.show(false), true) : shutGame() || pocketShut(), hide() { known = false; shutGame(); pocketShut(); list = {}; state = {}; hud('alarmframe', 'ClearBannerAll'); },
    packet(d) {
      if (d.k !== 'mini') return false; if (d.g === 'banner') { signs = d.l; closed = !!d.off; }
     
      else if (d.g === 'pocket') { if (d.open) pocketOpen().catch(fail('do inventário de evento')); list = d.l; if (held !== null && !list[held]) drop(); hint(null); paint(); } else { if (d.open) pocketOpen().catch(fail('do inventário de evento')); draw[d.g]?.(d); } return true;
    },
    external(name, ...a) {
      if (name === 'alarmframe') { const t = Number(get(a[1], 'type')); if (a[0] === 'onClickBanner') { if (NAMES[t]) open(t); } else if (a[0] === 'onBannerTooltip') { if (NAMES[t]) bag.tip(`<FONT color='#ffaa00'>${closed ? 'Inventário de evento' : NAMES[t]}</FONT><BR>${closed ? 'Aqui ficam os itens de evento.' : 'Evento em andamento.'}<BR>Clique para abrir a janela.`, ['x', 'y', 'w', 'h'].map(k => Number(get(a[1], k)) || 0), S.root); } else if (a[0] === 'offBannerTooltip') bag.tip(null); else return false; return true; }
      if (name === 'NumberBaseball') { if (a[0] === 'AbleStart') ask({ g: 'ball', op: 'start' }); else if (a[0] === 'onSelectedNumber') { if (state.ball?.state === 1) ask({ g: 'ball', op: 'pick', n: Number(get(a[1], 'BallNumer')) }); } else if (/^close/i.test(a[0])) shutGame(); return true; }
      if (name === 'UIInit') return [pocket, rummy, help, bomb, bingo].some(w => w.born(a[0]));
      if (name === 'CheckMatchCardSlot') { if (!still) ask({ g: 'rummy', op: 'match', t: Number(a[0]) }); return true; }
      // Carta "sem cor" na casa 9: as três da combinação mudam para a cor dela. ESTIMADO: a quarta cor, a das cartas especiais.
      if (name === 'OnSetEventSlot') { const f = Number(a[2]); if (a[3] && f > 0 && f < 28) rummy.send('SetCardChanged', Number(a[1]), 27 + (f - 1) % 9 + 1); else rummy.send('SetCardChanged', Number(a[1])); return true; }
      if (name === 'SetEffectPosInfo') return true; if (name === 'OnCompleteCellInitialized') { laid(); return true; } if (name === 'OnGameStateChanged') return true;
      if (help.on && help.inside() && (name === 'onClickExitBtn' || name === 'CloseWindow')) { help.show(false); return true; }
      if (rummy.on) {
        const start = t => ask({ g: 'rummy', op: 'start', t }); if (name === 'OnClickBtnGameStart') { start(Number(a[0]) ? 1 : 0); return true; } if (name === 'OnClickBtnGameStartX3') { lobby(state.rummy, true); return true; } if (name === 'OnClickBtnPlayX3') { start(Number(a[0]) ? 3 : 2); return true; } if (name === 'OnClickBtnCancel') { lobby(state.rummy, false); return true; }
        if (name === 'OnClickBtnCardDec') { ask({ g: 'rummy', op: 'reveal' }); return true; } if (name === 'OnClickBtnCardSlot') { ask({ g: 'rummy', op: 'move', a: Number(a[0]), b: Number(a[1]) }); return true; } if (name === 'OnClickRBtnCardSlot') { ask({ g: 'rummy', op: 'drop', a: Number(a[0]) }); return true; }
        if (name === 'OnClickBtnHelp') { if (help.on) help.show(false); else help.open().catch(fail('de ajuda')); return true; } if (name === 'OnBtnHelpOver') return true;
        if (name === 'OnClickBtnEnd') { const r = state.rummy; question(popup(), 'MU Rummy', `Encerrar a partida e pegar o prêmio?<BR>Você tem ${r.score} pontos.${r.score < 250 ? '<BR>Menos de 250 dá a caixa inferior.' : ''}<BR>Os pontos e as cartas se perdem.`, yes => { if (yes) ask({ g: 'rummy', op: 'end' }); }); return true; }
      }
      if (bomb.on) { if (name === 'OnClickAction') { const s = state.bomb?.state; if (s === 1) ask({ g: 'bomb', op: 'start' }); else if (s === 3) ask({ g: 'bomb', op: 'prize' }); else shutGame(); return true; } if (name === 'OnLeftClickCell' || name === 'OnRightClickCell') { if (state.bomb?.state === 2) ask({ g: 'bomb', op: name === 'OnLeftClickCell' ? 'open' : 'mark', i: Number(a[0]) }); return true; } }
      if (bingo.on) {
        if (name === 'onClickBtnGameStart') { ask({ g: 'bingo', op: 'start' }); return true; } if (name === 'onClickSelectTile') { ask({ g: 'bingo', op: 'place', auto: !!a[0], j: Number(a[1]), i: Number(a[2]) }); return true; } if (name === 'onClickCheckTile') { ask({ g: 'bingo', op: 'hit', j: Number(a[0]), i: Number(a[1]) }); return true; }
        if (name === 'SelectBox') { ask({ g: 'bingo', op: 'box', n: Number(a[0]) }); return true; } if (name === 'onClickBingoEnd') { ask({ g: 'bingo', op: 'prize' }); return true; }
      }
      if (pocket.on && pocket.inside()) { const m = /requestItemSlot(\w+)$/.exec(name); if (m) { if (m[1] === 'Out') hint(null); else if (m[1] === 'Over') { const i = under(), k = i === null ? null : owner(i); hint(held !== null ? null : [...icons.values()].find(e => e.at === k) ?? null); } else if (m[1] === 'Click') press(false); else if (m[1] === 'ClickR') press(true); return true; } if (name === 'CloseWindow') { pocketShut(); return true; } }
      if (name === 'CloseWindow' && Object.values(wins).some(w => w.on && w.inside())) return shutGame(); return false;
    },
    tick() { if (!known) { known = true; ask({ op: 'enter' }); } if (signs) { hud('alarmframe', 'ClearBannerAll'); for (const t of signs) hud('alarmframe', 'AddBanner', t); signs = null; } for (const w of [rummy, bomb, bingo, help]) if (w.on) w.fit(); if (pocket.on) { if (pocket.fit()) paint(); follow(); } },
  };
}
