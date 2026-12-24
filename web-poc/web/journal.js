// Missões comuns e guia, nas telas originais: conversa com o NPC (NpcQuestProgress), janela da tecla T (MyQuestInfo) e resumo (QuestSummary). As regras são todas do servidor.
import { evoOf } from './rules.js';
import { call, get, lift, path, set } from './avm1.js';
import { question, screen } from './screen.js';
const GUIDE = 0, JOB = 1, REPEAT = 4, DAYS = 5, READY = 2, WORDS = 0, PRIZE = 2, OPTIONS = 5, OK = '#FFFFFF', LACK = '#FF3319', CELL = 26;
const TABS = ['Missões guia', 'Missão de evolução', 'Aprendizado', 'Com prêmio', 'Repetíveis', 'Entradas em eventos'];
const GOLD = s => `<font color='#FFAA00'>${s}</font>`, plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;'), flat = s => String(s).replace(/;/g, ','), lines = s => String(s).replace(/;\s*/g, '\n');

export function journal({ cli, S, system, bag, popup, info, arenas }) {
  let book = null, main = new Map(), guide = new Map(), l = [], g = null, talk = null, tab = GUIDE, picked = 0, whole = false, listed = [], brief = [], days = [], job = null, icons = [], goods = null, loading = null, first = true;
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'mq', ...o })), (p, n) => cli.m._poc_send(p, n)), fail = e => { console.error(e); system('A tela das missões não abriu.'); };
  const read = () => loading ??= fetch('/api/missions').then(r => r.json()).then(b => { book = b; main = new Map(b.main.map(q => [q.i, q])); guide = new Map(b.guide.map(q => [q.i, q])); });
  const goal = (q, n, done) => `<font color='${done ? OK : LACK}'>${plain(q.goal)}${q.need ? ` ${n}/${q.need}` : ''}</font>`, gifts = q => q.gifts.map(plain).join('<BR>') || '-';

  // ---- conversa
  const chat = screen({ S, file: 'NpcQuestProgress', id: null, z: 967, ready(w) { w.send('InitText', 'Concluir'); w.send('SetUPCText', 'Condição', 'Prêmio'); } });
  const choices = () => [...talk.l.map(([i, s]) => ({ text: `${['', '[Em andamento] ', '[Concluída] '][s]}${main.get(i).name}`, i, s })), ...(talk.help ? [{ text: 'Receber ajuda de ataque e defesa', op: 'help' }] : []), ...(talk.shop ? [{ text: 'Abrir a loja', op: 'shop' }] : []), ...(talk.gens ? [{ text: 'Receber o prêmio do mês', gens: 'gensprize' }, { text: 'Sair do Gens', gens: 'gensout' }] : [])];
  function face() {
    const t = talk; if (!t || !chat.on) return; if (t.castle) { const all = t.castle.l.map((text, i) => ({ text, castle: i })), pages = Math.max(1, Math.ceil(all.length / OPTIONS)); t.page = Math.min(t.page, pages - 1); t.buttons = all.slice(t.page * OPTIONS, (t.page + 1) * OPTIONS); chat.send('SetUIOpenText', t.castle.head ?? 'Castelo de Loren', t.castle.title, '', info().who.name); chat.send('SetUIType', WORDS); chat.send('SetCharMent', ''); chat.send('SetQuestMent', plain(t.castle.text)); chat.send('VisibleSelArrowBtn', t.page > 0, t.page < pages - 1); return chat.send('SetSelectBtnContent', t.buttons.map(o => flat(o.text) + ';').join('')); }
    const q = t.q && main.get(t.q[0]), say = q?.say, set = b => { t.buttons = b; chat.send('SetSelectBtnContent', b.map(o => flat(o.text) + ';').join('')); };
    chat.send('SetUIOpenText', 'Missões', q ? q.name : 'Escolha uma missão', t.name, info().who.name); chat.send('VisibleSelArrowBtn', false, false); chat.send('SetUIType', WORDS); chat.send('SetCharMent', '');
    if (!q) { const all = choices(), pages = Math.max(1, Math.ceil(all.length / OPTIONS)); t.page = Math.min(t.page, pages - 1); chat.send('SetQuestMent', all.length ? 'O que você deseja?' : 'Não há missão para você aqui agora.'); chat.send('VisibleSelArrowBtn', t.page > 0, t.page < pages - 1); return set(all.slice(t.page * OPTIONS, (t.page + 1) * OPTIONS)); }
    const back = { text: 'Voltar', op: 'back' }; if (t.q[1] === READY) { chat.send('SetQuestMent', lines(say.prize || say.title)); chat.send('SetConditionRewardText', goal(q, q.need, true), gifts(q)); chat.send('SetUIType', PRIZE); chat.send('SetDisableBtn', false); t.buttons = []; return; }
    const pages = t.q[1] ? [say.wait || say.diary || say.title] : say.talk, last = t.page >= pages.length - 1; chat.send('SetQuestMent', lines(pages[Math.min(t.page, pages.length - 1)]));
    if (last) { const n = l.find(o => o[0] === q.i)?.[1] ?? 0; chat.send('SetCharMent', [`Condição: ${q.goal}${q.need ? ` ${t.q[1] ? n + '/' : ''}${q.need}` : ''}`, ...(q.fee && !t.q[1] ? [`Custo: ${q.fee.toLocaleString('pt-BR')} zen`] : []), ...(q.gifts.length ? ['Prêmio: ' + q.gifts.join(', ')] : [])].join('\n')); }
    set(t.q[1] ? [...(q.go ? [{ text: 'Ir ao lugar da missão', op: 'go' }] : []), { text: 'Desistir da missão', op: 'quit' }, back] : last ? [{ text: 'Aceitar', op: 'yes' }, back] : [{ text: 'Continuar', op: 'more' }, back]);
  }
  const loren = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'castle', ...o })), (p, n) => cli.m._poc_send(p, n)); // conversas do castelo: siege.mjs
  function hang(tell = true) { if (!talk) return false; const c = talk.castle; talk = null; chat.show(false); if (tell) c ? loren({ bye: true }) : ask({ op: 'bye' }); return true; }
  function choose(o) { const t = talk; if (!o || !t) return; if (t.castle) return loren({ o: o.castle }); if (o.gens) { hang(); const send = () => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: o.gens })), (p, n) => cli.m._poc_send(p, n)); return o.gens === 'gensout' ? question(popup(), 'Gens', 'Sair do Gens? A contribuição será perdida.', yes => yes && send()) : send(); } const i = t.q?.[0]; if (o.i) { t.q = [o.i, o.s]; t.page = 0; return face(); } if (o.op === 'back') { t.q = null; t.page = 0; return face(); } if (o.op === 'more') { t.page++; return face(); } if (o.op === 'quit') return drop(i); if (o.op === 'yes') { t.q = null; t.page = 0; t.then = i; } if (o.op === 'go' || o.op === 'shop') { ask({ op: o.op, i }); return hang(false); } ask({ op: o.op, i }); }
  const drop = i => question(popup(), 'Desistir', `Desistir da missão<BR>${plain(main.get(i).name)}?`, yes => { if (yes) { ask({ op: 'quit', i }); if (talk) hang(); } });

  // ---- janela T
  // Rótulos de exemplo ('Name') que o filme traz e nenhum código preenche.
  const blot = n => { for (const c of n?.kids?.values() ?? []) if (c.kids) blot(c); else if (c.o?.text === 'Name') c.o.text = ''; };
  const win = screen({ S, file: 'MyQuestInfo', id: null, z: 966, ready(w) {
    w.send('InitText', { Title: 'Minhas missões', TabTypeTitle: 'Tipo de missão', Condition: 'Condição', Reward: 'Prêmio', QuestGiveUpButton: 'Desistir', QuestLeaveButton: 'Ir agora', EventMapEnterTime: 'Horários', EventMapEnterLevel: 'Níveis' }); blot(w.at('mcMyQuestInfo.mcMyGuideQuest')); const t = path('mcMyQuestInfo.mcMyGuideQuest.tfChapterName.textField', w.frame.o); if (t) set(t, 'textAutoSize', 'shrink'); goods = S.blank(w.frame, 'itens', 5000); goods.o.hitTestDisable = true;
  } });
  const mine = () => { const c = info().who; return book.guide.filter(q => q.ch === (guide.get(g?.[0]) ?? book.guide.at(-1)).ch && q.fits[c.cls] && (q.fits[c.cls] === 1 || evoOf(c) >= q.fits[c.cls])); }, wipe = () => { for (const e of icons) e.node.drop(); icons = []; };
  function steer() {
    const q = guide.get(g?.[0]), all = mine(), at = q ? all.findIndex(o => o.i === q.i) : all.length; if (!q) { win.send('SetGuideQuestList', '', 0); win.send('SetGuideQuestRequirement', 'Todas as missões guia foram concluídas.', ''); win.send('SetGuideQuestReward', '', '', '', '', ''); win.send('SetDisableGuideQuestButton', true, true); return; }
    win.send('SetChapterName', book.chapters[q.ch - 1] ?? ''); win.send('SetGuideQuestList', all.map(o => plain(flat(o.name))).join(';'), at); win.send('SetGuideQuestListFocus', at); win.send('SetGuideChapterCheckBox', whole);
    const done = g[2] === READY, lv = info().who.level + (info().who.ml ?? 0); win.send('SetGuideQuestRequirement', goal(q, g[1], done), `<font color='${lv >= q.min ? OK : LACK}'>Nível exigido: ${q.min}</font>`); win.send('SetGuideQuestReward', ...Array.from({ length: 5 }, (_, i) => plain(q.gifts[i] ?? '')));
    win.send('ChangeGuideGiveUpOrMoveButtonLabel', done ? 'Receber prêmio' : 'Ir agora'); win.send('ChangeGuideGiveUpButtonLabel', whole ? 'Pular capítulo' : 'Pular'); win.send('SetDisableGuideQuestButton', done, !done && !q.go);
  }
  function detail() {
    const o = listed[picked]; if (!o) { win.send('SetMyQuest', 'Não há missões ativas.'); win.send('VisibleContent', false, true); win.send('UpdateQuestButtonState', false, false, 'Ir agora'); return; }
    const q = main.get(o[0]), done = !!o[2]; win.send('VisibleContent', true, true); win.send('SetMyQuest', lines(q.say.diary || q.say.title || q.name)); win.send('SetConditionReward', goal(q, o[1], done), GOLD(gifts(q))); win.send('UpdateQuestButtonState', true, done ? true : q.go, done ? q.npc ? 'Ir ao NPC' : 'Concluir' : 'Ir agora');
  }
  function evolution() {
    wipe(); const j = job; if (!j) return; if (!j.title) return win.send('SetJobChange', 'Missão de evolução', 'Não há outra missão de evolução para a sua classe.', ''); win.send('SetJobChange', j.title, `NPC: ${j.npc}`, j.s === 1 ? 'Missão em andamento' : 'Missão ainda não aceita');
    j.l.slice(0, 3).forEach((o, i) => { const text = `<font color='${o.have >= o.need ? OK : LACK}'>${plain(o.name)} ${o.have}/${o.need}</font>`; if (!o.it) return win.send('SetJobChangeMob', i, text); spot = null; win.send('SetJobChangeItem', i, text); if (!spot) return; const [x, y, w, h] = spot, k = Math.min(1, w / (o.it.w * CELL), h / (o.it.h * CELL)), e = bag.make(goods, 'ev' + i, i + 1, { ...o.it, dur: 1 }, [0, 0, o.it.w * CELL, o.it.h * CELL]), n = e.node; n.sx = n.sy = k; n.x = x + (w - o.it.w * CELL * k) / 2; n.y = y + (h - o.it.h * CELL * k) / 2; n.fit(); icons.push(e); });
  }
  let spot = null, busy = false; const guarded = f => { if (busy) return; busy = true; try { f(); } finally { busy = false; } };
  function fill(whereTo = tab) {
    if (!win.on || !book) return; guarded(() => {
      if (whereTo !== JOB) wipe(); if (whereTo === GUIDE) steer(); else if (whereTo === JOB) evolution(); else if (whereTo === DAYS) days.forEach(([name, used, limit], i) => win.send('SetEventMapEnterCountInfo', i, name, limit > 200 ? `${used}` : `${used} / ${limit}`));
      else { const now = l.filter(o => main.get(o[0]).tab === whereTo), same = now.map(o => o[0]).join() === listed.map(o => o[0]).join() && whereTo === shownTab; listed = now; shownTab = whereTo; if (!same) { picked = 0; win.send('SetMyQuestList', now.map(([i], n) => ({ Index: n, QuestIndex: i, Name: main.get(i).name, NewQuest: false }))); } detail(); }
    });
  }
  let shownTab = -1;
  function open(at = GUIDE, i = null) { win.open().then(async () => { await read(); tab = at; shownTab = -1; guarded(() => { win.send('CreateTabButtons', TABS.map((Name, Index) => ({ Index, Name, NewQuest: false }))); if (at) win.send('SelectTab', at); }); turn(at); if (i !== null) { const n = listed.findIndex(o => o[0] === i); if (n > 0) { guarded(() => win.send('SelectQuest', at, n)); picked = n; detail(); } } }).catch(fail); }
  function turn(n) { tab = n; if (n === JOB) ask({ op: 'job' }); else if (n === DAYS) ask({ op: 'days' }); fill(); }
  const shut = () => { if (!win.on) return false; wipe(); win.show(false); return true; }, toggle = () => shut() || open();

  // ---- resumo na tela: a guia e as primeiras em andamento
  // Tela nova do cliente (winQuestSummary): ela mesma se põe à direita, a 20% da altura.
  const board = S.blank(S.root, 'resumo', 930), sum = { on: false, frame: null, send: (f, ...a) => call(get(sum.frame.o, f), sum.frame.o, ...a.map(lift)), ready: () => { const l = [sum.frame?.o, 'mcForms', '_form', 'slQuestList'].reduce((o, k) => get(o, k)); if (!(get(l, 'totalColumns') > 0)) return false; if (!(get(l, '_scrollPosition') >= 0)) set(l, '_scrollPosition', 0); return true; }, inside: () => sum.on && S.inside(board, board.world(), ...S.mouse),
    open: () => (sum.loading ??= (async () => { board.o._visible = false; await S.load('winQuestSummary', board, null); sum.frame = [...S.live].find(c => { let n = c; while (n && n !== board) n = n.parent; return n && c !== board && get(c.o, 'initPosition'); }); if (!sum.frame) throw new Error('winQuestSummary não respondeu'); set(sum.frame.o, '_keyName', 'winQuestSummary'); sum.send('onFileLoad'); sum.send('setTextInfo', { title: 'Missões' }); })()).then(() => sum.show(true)),
    show(v) { sum.on = v; if (!sum.frame) return; board.o._visible = v; if (v) sum.send('openWindow'); }, fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k !== sum.size) { sum.size = k; sum.send('initPosition'); } } };
  function resume() { if (!sum.on || !book) return; const q = guide.get(g?.[0]); brief = [...(q ? [{ g: true, q, n: g[1], done: g[2] === READY }] : []), ...[...l].sort((a, b) => b[2] - a[2]).map(o => ({ q: main.get(o[0]), n: o[1], done: !!o[2] }))]; sum.send('SetQuestList', brief.map((o, Index) => ({ Index, Category: o.g ? 0 : o.q.tab, Name: `${o.g ? '[Guia] ' : ''}${plain(o.q.name)}`, Requirement: o.done ? "<font color='#FFAA00'>Cumprida! Clique aqui.</font>" : `<font color='#C8C8C8'>${plain(o.q.goal)}${o.q.need ? ` ${o.n}/${o.q.need}` : ''}</font>`, Completion: o.done }))); }

  return {
    castle(d) { if (d.shut) { if (talk?.castle) hang(false); return; } const t = talk = { castle: d, page: 0 }; chat.open().then(() => { if (talk === t) face(); else if (!talk) chat.show(false); }).catch(fail); },
    show: () => ask({ op: 'all' }), win, chat, sum, toggle, open, get talk() { return talk; }, get tab() { return tab; }, get list() { return l; }, get guide() { return g; }, get brief() { return brief; }, get book() { return book; }, get picked() { return picked; }, choose, close: () => hang() || shut(), hide() { hang(false); shut(); sum.show(false); l = []; g = null; first = true; },
    packet(d) {
      if (d.k === 'mq') { l = d.l; g = d.g; Promise.all([read(), first ? sum.open() : null]).then(() => { first = false; sum.late = true; fill(); if (talk?.q?.[1] === 1) { const o = l.find(o => o[0] === talk.q[0]); if (o?.[2]) talk.q[1] = READY; face(); } }).catch(fail); return true; }
      if (d.k === 'mqnpc') { const old = talk?.npc === d.npc ? talk : null; talk = { ...d, page: 0, q: null }; const next = old?.then && d.l.find(o => o[0] === old.then); if (next) talk.q = next; const t = talk; Promise.all([read(), chat.open()]).then(() => { if (talk === t) face(); else if (!talk) chat.show(false); }).catch(fail); return true; }
      if (d.k === 'mqbye') { if (!talk?.castle) hang(false); return true; } if (d.k === 'mqjob') { job = d; if (tab === JOB) fill(); return true; } if (d.k === 'mqdays') { days = d.l; if (tab === DAYS) fill(); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return chat.born(a[0]) || win.born(a[0]); if (/^Quest(Dialog)?TextWidth$|^OnRoll(Over|Out)ChapterCheck$/.test(name)) return true; if (name === 'JobChangeItemSlot') { spot = a.map(Number); return true; }
      if (chat.on && chat.inside()) { if (name === 'onClickSelectBtn') { choose(talk?.buttons[a[0]]); return true; } if (name === 'onClickbtnNext' || name === 'onClickbtnPrevious') { talk.page = Math.max(0, talk.page + (name === 'onClickbtnNext' ? 1 : -1)); face(); return true; } if (name === 'onClickbtnConfirm') { if (talk?.q) ask({ op: 'done', i: talk.q[0] }); return true; } if (name === 'CloseWindow') return hang(); }
      if (name === 'winQuestSummary') { if (a[0] === 'onButtonClose') sum.show(false); return true; }
      if (name === 'QuestSummary') { if (a[0] === 'OnClickQuest') { const o = brief[Number(get(a[1], 'index'))]; if (o) o.g ? open(GUIDE) : open(o.q.tab, o.q.i); } return true; }
      if (!win.on) return false; if (name === 'OnSelectTab') { if (!busy) turn(Number(a[0])); return true; } if (name === 'OnSelectQuest') { if (!busy) { picked = Number(a[0]); detail(); } return true; } if (name === 'OnClickQuest' || name === 'ScrollingGuideQuestClick' || name === 'ScrollingGuideQuestChange') return true;
      if (name === 'OnSelectChapterCheck') { if (!busy) { whole = !!a[0]; win.send('ChangeGuideGiveUpButtonLabel', whole ? 'Pular capítulo' : 'Pular'); } return true; } if (!win.inside()) return false;
      if (name === 'onClickbtnLeaveGuideQuestImmediately') { ask({ op: g?.[2] === READY ? 'gclaim' : 'ggo' }); return true; } if (name === 'onClickbtnGuideQuestGiveUp') { const all = whole; question(popup(), 'Missões guia', all ? 'Pular todas as missões<BR>deste capítulo?' : 'Pular esta missão guia?', yes => { if (yes) { whole = false; ask({ op: 'gskip', all }); } }); return true; }
      if (name === 'onClickbtnLeaveQuestImmediately') { const o = listed[picked]; if (o) ask({ op: o[2] && !main.get(o[0]).npc ? 'done' : 'go', i: o[0] }); return true; } if (name === 'onClickbtnQuestGiveUp') { const o = listed[picked]; if (o) drop(o[0]); return true; }
      if (name === 'onClickbtnEnterTime' || name === 'onClickbtnEnterLevel') { shut(); arenas(); return true; } if (name === 'CloseWindow') return shut(); return false;
    },
    tick() { if (chat.on) chat.fit(); if (win.on) win.fit(); if (sum.on) { sum.fit(); if (sum.late && sum.ready()) { sum.late = false; sum.send('SetMonsterSoulList', []); resume(); } } }, // a lista nasce vazia e sem linhas: a conta 0/0 deixa a posição dela inválida, e nenhuma linha recebe os dados
  };
}
