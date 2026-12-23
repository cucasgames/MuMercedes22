// Amigos, conversas e cartas: as telas GFx originais FriendMenu (lista e caixa) e FriendWindow (janelas soltas). Quem guarda tudo é o servidor.
import { call, G, get, lift, set } from './avm1.js';
import { field } from './field.js';
import { question, screen } from './screen.js';
const SPOT = [510, 40], STEP = 26, ME = 0, OTHER = 1, PIECE = 200, TALK = 'talk', WRITE = 'write', READ = 'read';

// O servidor aceita 256 bytes por mensagem: o texto vai em pedaços.
function pieces(t) { const l = ['']; let n = 0; for (const c of t) { const k = new TextEncoder().encode(JSON.stringify(c)).length - 2; if (n + k > PIECE) { l.push(''); n = 0; } l[l.length - 1] += c; n += k; } return l; }

// No HUD o primeiro filme carregado (ImageData) traz um FocusHandler que não escuta o teclado. No cliente cada janela solta tem o seu; aqui a escuta só vale com o foco dentro dela.
function listen(S, w) { const g = G.gfx.managers, d = g.InputDelegate.instance, f = g.FocusHandler.instance; call(get(d, 'addEventListener'), d, 'input', lift({ handleInput: e => { for (let n = S.focus; n; n = n.parent) if (n === w.win) return call(get(f, 'handleInput'), f, e); } }), 'handleInput'); }

export async function friends({ cli, S, system, popup, invite }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)); let list = [], mails = [], sort = 'name', flip = false, rooms = new Map(), seq = 0, me = '', pending = null;
  const menu = screen({ S, file: 'FriendMenu', id: 'g_mcMyFriend', z: 980, ready: w => { w.send('InitText', ['Amigos', 'Adicionar', 'Excluir', 'Conversar', 'Escrever', 'Amigos', 'Janelas', 'Cartas', 'Nome', 'Situação', 'Recusar conversas', 'Esconder', 'Escrever', 'Ler', 'Responder', 'Excluir', 'De', 'Data', 'Assunto', 'Janelas', 'Para', 'Assunto', 'Grupo', 'Recusar pedidos']); const [a, b] = ['cbRefuseTalk', 'cbRefuseFriendAddRequest'].map(k => w.at('mcFriend.' + k)); b.x = a.x; b.y = a.y - 13; b.fit(); } });
  const desk = screen({ S, file: 'FriendWindow', id: 'g_mcFriendWindow', z: 981, ready: w => { listen(S, w); w.send('InitText', ['Escrever carta', 'Ler carta', 'Responder', 'Excluir', 'Conversa', 'Convidar', 'Excluir', 'Anterior', 'Próxima', 'Fechar', 'Enviar', 'Para', 'Assunto', 'Desligado', 'Fechar', 'Assunto']); } });
  const day = d => { const t = new Date(d), n = v => String(v).padStart(2, '0'); return `${n(t.getDate())}/${n(t.getMonth() + 1)}/${t.getFullYear()}`; };
  function draw() {
    const by = sort === 'name' ? (a, b) => a.name.localeCompare(b.name) : (a, b) => b.on - a.on || a.name.localeCompare(b.name); menu.send('ClearFriendList'); menu.send('AddFriends', [...list].sort(by).map((f, i) => ({ CharacterID: f.name, Server: f.on ? 'No jogo' : 'Desligado', Number: i }))); post(); windows();
  }
  const post = () => { menu.send('ClearMailBox'); menu.send('AddLetterList', mails.map(m => ({ CharacterID: m.from, Date: day(m.date), Text: m.title, IsRead: m.read, LetterID: m.id }))); }, windows = () => menu.send('UpdateWindowList', [...rooms].map(([id, r]) => ({ Title: r.title, UIID: id })));
  const place = () => { const n = rooms.size % 6; return [SPOT[0] + n * STEP, SPOT[1] + n * STEP]; }, shown = () => desk.open().then(() => { S.move(...S.mouse); });
  const opened = (r) => { const id = ++seq; rooms.set(id, r); windows(); return id; };
  function talk(name) { for (const [id, r] of rooms) if (r.kind === TALK && r.name === name) { desk.send('SelectWindow', id); return r; } const r = { kind: TALK, name, title: `Conversa: ${name}`, ready: false, wait: [] }, at = place(), id = opened(r); r.id = id; shown().then(() => desk.send('AddChatRoom1', id, ...at, r.title, 0, '', 0)); return r; }
  const line = (r, d) => r.ready ? desk.send('AddChatText', r.id, d.from === r.name ? OTHER : ME, d.text) : r.wait.push(d);
  // Escrever: a tela tem campo para nome, assunto e texto; o limite é o do servidor.
  function write(name = '', title = '', answer = false) { const at = place(), r = { kind: WRITE, title: name ? `Carta para ${name}` : 'Carta nova', name }, id = opened(r); r.id = id; shown().then(() => { desk.send(answer ? 'AddReplyLetter' : 'AddWriteLetter', id, ...at, 'Escrever carta (1.000 zen)', name, title); const w = desk.at(String(id)); if (w) { set(get(w.o, 'taLetter'), 'maxChars', 1000); set(get(w.o, 'tiSubTitle'), 'maxChars', 32); set(get(w.o, 'tiReceiveName'), 'maxChars', 10); } }); }
  const forget = id => { rooms.delete(id); windows(); }, shut = id => { desk.send('CloseWindow', id); forget(id); };
  const pick = id => mails.find(m => m.id === id), reply = m => m && write(m.from, ('RE: ' + m.title).slice(0, 32), true);
  function step(id, by) { const i = mails.findIndex(m => m.id === by.id) + by.go, m = mails[i]; if (!m) return; shut(id); ask({ k: 'mread', i: m.id }); }
  const alone = name => question(popup(), 'Amizade', `${name} quer ser seu amigo. Aceitar?`, ok => { pending = null; ask({ k: 'fans', name, ok }); });
  function toggle(on = !menu.on) { if (!on) { menu.show(false); return; } ask({ k: 'friends' }); menu.open().then(draw).catch(e => { console.error(e); system('A tela de amigos não abriu.'); }); }
  const add = () => field({ title: 'Adicionar amigo', label: 'Nome do personagem', max: 10 }, name => ask({ k: 'fadd', name }));
  return {
    menu, desk, rooms, toggle, add, talk, write, get list() { return list; }, get mails() { return mails; }, show(name) { me = name; },
    hide() { menu.show(false); desk.send('ClearWindow'); rooms.clear(); desk.show(false); list = []; mails = []; pending = null; }, close() { if (menu.on) { menu.show(false); return true; } return false; },
    tick() { if (menu.on) menu.fit(); if (desk.on) desk.fit(); },
    packet(d) {
      if (d.k === 'friends') { list = d.list; if (menu.frame) { menu.send('SetTalkDefuse', d.quiet); menu.send('SetFriendAddRequestDefuse', d.alone); draw(); } return true; } if (d.k === 'mails') { mails = d.list; if (menu.frame) post(); return true; }
      if (d.k === 'friendask') { if (pending !== d.name) { pending = d.name; alone(d.name); } return true; } if (d.k === 'ftalk') { const r = talk(d.other); if (d.text) line(r, d); return true; } if (d.k === 'letter') return true;
      if (d.k === 'mailed') { const r = [...rooms.values()].find(r => r.sent); if (r) { r.sent = false; if (d.ok) shut(r.id); } return true; }
      if (d.k === 'mailbody') { const at = place(), id = opened({ kind: READ, title: `Carta de ${d.from}`, letter: d.id }); shown().then(() => desk.send('AddLetterText', id, ...at, d.id, `${d.from}, ${day(d.date)}`, d.title, d.text, 0, 0)); const m = pick(d.id); if (m) m.read = true; menu.send('SetMailReaded', d.id, true); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return menu.born(a[0]) || desk.born(a[0]); if (!menu.frame && !desk.frame) return false; const id = Number(a[0]);
      if (name === 'onClickAddFriend') add(); else if (name === 'onClickDeleteFriend') { if (a[0]) question(popup(), 'Amigos', `Tirar ${a[0]} da lista?`, ok => ok && ask({ k: 'fdel', name: a[0] })); } else if (name === 'onClickTalkWithFriend') { if (a[0]) ask({ k: 'ftalk', name: a[0] }); }
      else if (name === 'PartyInvitation') { if (a[0] && a[1]) invite(a[1]); } else if (name === 'onClickTalkDefuse') ask({ k: 'fveto', quiet: !!a[0] }); else if (name === 'onClickFriendRequestDefuse') ask({ k: 'fveto', alone: !!a[0] });
      else if (name === 'SendWriteLetter') write(a[0] ?? ''); else if (name === 'ReadLetter') { if (a[0] !== undefined) ask({ k: 'mread', i: id }); } else if (name === 'SendReplyLetterByInfo') { if (a[0]) write(String(a[0]), ('RE: ' + (a[1] ?? '')).slice(0, 32), true); } else if (name === 'DeleteLetterByLetterID') { if (a[0] !== undefined) question(popup(), 'Cartas', 'Apagar esta carta?', ok => ok && ask({ k: 'mdel', i: id })); }
      else if (name === 'CheckedMailList') { const l = Array.from({ length: id }, (_, i) => a[1][i]); if (l.length) question(popup(), 'Cartas', `Apagar ${l.length} carta(s)?`, ok => ok && ask({ k: 'mdel', l })); }
      else if (name === 'sortFriendName') { sort = 'name'; draw(); } else if (name === 'sortFriendServer') { sort = 'on'; draw(); } else if (/^sortMail/.test(name)) { const f = { sortMailName: m => m.from, sortMailDate: m => m.date, sortMailTitle: m => m.title }[name]; flip = !flip; mails.sort((x, y) => (f(x) < f(y) ? -1 : 1) * (flip ? 1 : -1)); post(); }
      else if (name === 'WindowToggle') desk.send('WindowToggle', id); else if (name === 'AllHideWindow') desk.send('AllHideWindow');
      else if (name === 'LoadComplete') { const r = rooms.get(id); if (r?.kind === TALK) { r.ready = true; desk.send('SetChatTitle', id, r.title); desk.send('AddFriendAtChatRoom', id, me, ME, 0); desk.send('AddFriendAtChatRoom', id, r.name, OTHER, 0); for (const d of r.wait.splice(0)) line(r, d); } }
      else if (name === 'AddChatText') { const r = rooms.get(Number(a[1])); if (r && String(a[0]).trim()) ask({ k: 'ftalk', name: r.name, t: String(a[0]).slice(0, 100) }); } else if (name === 'InviteUserList' || name === 'RequestInviteUser') system('A conversa entre três ou mais pessoas ainda não existe na versão web.');
      else if (name === 'WriteLetter') { const [, to, title, text] = a.map(String), r = rooms.get(id); if (r) r.sent = true; ask({ k: 'mail', to: to.trim(), title: title.slice(0, 32) }); for (const t of pieces(text.slice(0, 1000))) ask({ k: 'mailmore', t }); ask({ k: 'mailsend' }); }
      else if (name === 'SendReplyLetterByID') reply(pick(rooms.get(id)?.letter)); else if (name === 'DeleteLetterByUIID') { const l = rooms.get(id)?.letter; if (l) { ask({ k: 'mdel', i: l }); shut(id); } } else if (name === 'PrevLetter' || name === 'NextLetter') step(id, { id: Number(a[1]), go: name === 'PrevLetter' ? -1 : 1 });
      else if (name === 'CloseFriendWindow') forget(id); else if (name === 'CloseWindow' && menu.inside()) menu.show(false); else return /^(MinimizeWindow|DeleteWindow|CloseReadLetter|NotUseHotKey|UseHotKey|UpdateLetter\w*|onClickInput\w*|FriendWindowPosition|WindowPosition|RequestChatUser)$/.test(name); return true;
    },
  };
}
