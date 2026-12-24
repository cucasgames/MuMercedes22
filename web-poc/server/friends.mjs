// Amigos, conversa particular e cartas: DataServer/Fprotocol.cpp, FriendDB.cpp e as rotinas WZ_Friend*/WZ_WriteMail do banco.
// A sala de conversa do ChatServer vira uma conversa entre duas pessoas.
import fs from 'node:fs'; import path from 'node:path';
import { total } from '../web/rules.js';
import { M, tally } from './season.mjs';
export const MAX_FRIENDS = 49, LETTER = 1000, SUBJECT = 32, BODY = 1000, FRIEND_LEVEL = 6; // MAX_FRIEND 50 conta a própria pessoa; carta custa 1000 zen; nível do texto 1067 do cliente
const BOX = 50; // ESTIMADO: o cliente avisa quando a caixa enche, mas o limite não foi achado

export function loadFriends(file, { accounts, players, tell, send, purse }) {
  const data = Object.assign(Object.create(null), fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {});
  const save = () => { fs.mkdirSync(path.dirname(file), { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(data, null, 1)); fs.renameSync(file + '.novo', file); };
  const real = n => { const k = String(n).toLowerCase(); for (const a of Object.values(accounts.data)) for (const c of a.chars) if (c.name.toLowerCase() === k) return c.name; return null; };
  const book = n => data[n] ??= { list: [], waits: [], mails: [], next: 1 }, online = n => { for (const p of players.values()) if (p.name === n) return p; return null; }, clean = (s, n, lines = false) => String(s ?? '').replace(lines ? /[\u0000-\u0009\u000b-\u001f\u007f\ufffd]/g : /[\u0000-\u001f\u007f\ufffd]/g, '').slice(0, n);
  const seen = (n, by) => { const o = online(n); return !!o && book(n).list.includes(by); };
  const list = p => { const b = book(p.name); send(p, { k: 'friends', list: b.list.map(name => ({ name, on: seen(name, p.name) })), quiet: !!b.quiet, alone: !!b.alone }); };
  const head = m => ({ id: m.id, from: m.from, title: m.title, date: m.date, read: !!m.read }), mails = p => send(p, { k: 'mails', list: book(p.name).mails.map(head), max: BOX });
  const around = n => { for (const f of data[n]?.list ?? []) { const o = online(f); if (o) list(o); } };
  const next = p => { const name = book(p.name).waits[0]; if (name) send(p, { k: 'friendask', name }); };
  const link = (a, b) => { if (!book(a).list.includes(b)) book(a).list.push(b); };

  function add(p, name) {
    const n = real(name), b = book(p.name); if (!n) return tell(p, 'Esse personagem não existe.'); if (n === p.name) return tell(p, 'Você não pode adicionar a si mesmo.'); if (b.list.includes(n)) return tell(p, `${n} já está na sua lista.`);
    if (b.list.length >= MAX_FRIENDS) return tell(p, 'Sua lista de amigos está cheia.'); const o = book(n); if (o.alone) return tell(p, `${n} não aceita pedidos de amizade.`); if (b.waits.includes(n)) return answer(p, n, true);
    if (!o.waits.includes(p.name)) { o.waits.push(p.name); save(); tally(p, M.friend); } tell(p, `Pedido de amizade enviado para ${n}.`); const w = online(n); if (w) next(w);
  }
  function answer(p, name, ok) {
    const b = book(p.name), i = b.waits.indexOf(name); if (i < 0) return; b.waits.splice(i, 1);
    if (ok) { if (b.list.length >= MAX_FRIENDS || book(name).list.length >= MAX_FRIENDS) tell(p, 'Uma das listas de amigos está cheia.'); else { link(p.name, name); link(name, p.name); tell(p, `${name} agora está na sua lista de amigos.`); const o = online(name); if (o) { tell(o, `${p.name} aceitou seu pedido de amizade.`); list(o); } } }
    save(); list(p); next(p);
  }
  function drop(p, name) { const b = book(p.name); if (!b.list.includes(name)) return; b.list = b.list.filter(n => n !== name); if (data[name]) data[name].list = data[name].list.filter(n => n !== p.name); save(); list(p); const o = online(name); if (o) list(o); }

  // ---- conversa: só entre amigos dos dois lados, ligados, e se a outra pessoa aceita
  function talk(p, name, t) {
    if (!book(p.name).list.includes(name)) return; const o = online(name); if (!o || !seen(name, p.name)) return tell(p, `${name} não está no jogo.`); if (book(name).quiet) return tell(p, `${name} recusa conversas.`); if (book(p.name).quiet) return tell(p, 'Você está recusando conversas.');
    t = clean(t, 100).trim(); if (t) for (const [w, other] of [[p, name], [o, p.name]]) send(w, { k: 'ftalk', other, from: p.name, text: t }); else send(p, { k: 'ftalk', other: name });
  }
  function whisper(p, name, t) { t = clean(t, 60).trim(); if (!t) return; const n = real(name), o = n && online(n); if (!o) return tell(p, 'Esse personagem não está no jogo.'); send(o, { k: 'say', kind: 'whisper', name: p.name, text: t }); if (o !== p) send(p, { k: 'say', kind: 'whisper', name: p.name, text: t }); }

  // ---- cartas. O texto chega em pedaços, porque cada mensagem da página é curta.
  function mail(p, d) {
    if (d.k === 'mail') { p.letter = { to: clean(d.to, 10), title: clean(d.title, SUBJECT).trim(), text: '' }; return; } const l = p.letter; if (!l) return; if (d.k === 'mailmore') { l.text = (l.text + clean(d.t, 200, true)).slice(0, BODY); return; } p.letter = null;
    const to = real(l.to), fail = t => { tell(p, t); send(p, { k: 'mailed', ok: false }); }; if (!to) return fail('Esse personagem não existe.'); if (to === p.name) return fail('Você não pode mandar carta para si mesmo.'); if (!l.title || !l.text.trim()) return fail('Escreva o assunto e o texto da carta.');
    if (p.trade) return fail('Termine a troca primeiro.'); if (p.char.zen < LETTER) return fail(`A carta custa ${LETTER.toLocaleString('pt-BR')} de zen.`); const b = book(to); if (b.mails.length >= BOX) return fail('A caixa de cartas dessa pessoa está cheia.');
    p.char.zen -= LETTER; const m = { id: b.next++, from: p.name, title: l.title, text: l.text, date: new Date().toISOString() }; b.mails.push(m); save(); accounts.save(); purse(p); tell(p, 'Carta enviada.'); tally(p, M.letter); send(p, { k: 'mailed', ok: true }); const o = online(to); if (o) { tell(o, 'Você recebeu uma carta.'); mails(o); send(o, { k: 'letter' }); }
  }
  function read(p, id) { const m = book(p.name).mails.find(m => m.id === id); if (!m) return; if (!m.read) { m.read = true; save(); } send(p, { k: 'mailbody', ...head(m), text: m.text }); }
  function burn(p, ids) { const b = book(p.name), n = b.mails.length; b.mails = b.mails.filter(m => !ids.includes(m.id)); if (b.mails.length !== n) { save(); mails(p); } }

  return {
    data, online, real, whisper, mutual: (a, b) => !!data[a]?.list.includes(b) && !!data[b]?.list.includes(a),
    ask(p, d) {
      const name = typeof d.name === 'string' ? d.name.slice(0, 10) : ''; if (d.k === 'whisper') return whisper(p, name, d.t); if (total(p.char) < FRIEND_LEVEL) return tell(p, `Amigos e cartas funcionam a partir do nível ${FRIEND_LEVEL}.`);
      if (d.k === 'friends') { list(p); mails(p); next(p); } else if (d.k === 'fadd') add(p, name); else if (d.k === 'fans') answer(p, name, d.ok === true); else if (d.k === 'fdel') drop(p, name); else if (d.k === 'ftalk') talk(p, name, d.t);
      else if (d.k === 'fveto') { const b = book(p.name); if (typeof d.quiet === 'boolean') b.quiet = d.quiet; if (typeof d.alone === 'boolean') b.alone = d.alone; save(); list(p); } else if (d.k === 'mread') read(p, d.i); else if (d.k === 'mdel') burn(p, (Array.isArray(d.l) ? d.l : [d.i]).slice(0, BOX)); else mail(p, d);
    },
    // Entrou ou saiu: as listas dos amigos mudam.
    enter(p) { const b = data[p.name]; if (!b) return; around(p.name); const n = b.mails.filter(m => !m.read).length; if (n) { tell(p, `Você tem ${n} carta${n > 1 ? 's' : ''} para ler.`); send(p, { k: 'letter' }); } next(p); }, leave: p => around(p.name),
    // Personagem apagado sai de todas as listas.
    forget(name) { if (!data[name]) return; for (const b of Object.values(data)) { b.list = b.list.filter(n => n !== name); b.waits = b.waits.filter(n => n !== name); } delete data[name]; save(); },
  };
}
