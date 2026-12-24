// Alianças, guildas rivais e guerra de guildas. Regras de CGRelationShipReqJoinBreakOff e GCGuildWarRequestResult (protocol.cpp), TUnionEx.cpp (DataServer), gObjGuildWarProc e gObjGuildWarCheck (user.cpp) e Common.ini [Guilds].
import fs from 'node:fs';
import path from 'node:path';
import { MASTER } from './guild.mjs';
export const ALLY = 1, RIVAL = 2, GOAL = 20; // GOAL: pontos que vencem a guerra; a morte de quem lidera vale 2
import { FULL } from './soccer.mjs';
const key = s => String(s).toLowerCase();

// h: guilds, gens, players, tell, send, ask, mark, all, pk(p), owner() dona do castelo, frozen() motivo do cerco ou '', castle(p), duel.
export function loadUnion(dataDir, h) {
  const ini = fs.readFileSync(path.join(dataDir, 'Common.ini'), 'latin1'), get = k => { const m = new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(ini); if (!m) throw new Error('Falta no Common.ini: ' + k); return +m[1]; }, conf = { members: get('AllianceMinGuildMember'), guilds: get('AllianceMaxGuilds') };
  const { guilds } = h, data = guilds.data, save = guilds.save, find = n => data[key(n)] ?? null, count = g => Object.keys(g.members).length, here = n => [...h.players.values()].find(p => p.name === n), wars = new Map();
  const pact = g => g?.union ? Object.values(data).filter(o => o.union === g.union) : g ? [g] : [], head = g => g?.union === key(g?.name), both = l => { for (const g of l) { guilds.refresh(g); for (const p of guilds.online(g)) h.mark(p); } };
  // 0 nada, 1 mesma aliança, 2 rivais.
  const tie = (a, b) => !a || !b || a === b ? 0 : a.union && a.union === b.union ? ALLY : a.rival === key(b.name) && b.rival === key(a.name) ? RIVAL : 0, bond = (p, t) => tie(guilds.of(p), guilds.of(t)), kin = (p, t) => { const a = guilds.of(p), b = guilds.of(t); return !!a && (a === b || tie(a, b) === ALLY); };
  const busy = (p, t) => p.duel || t.duel ? 'Não durante um duelo.' : p.asked || t.asked || p.waiting || t.waiting || t.shop || t.mixing || t.trade ? `${t.name} está ocupado agora.` : '';

  // Quem pede entra na aliança de quem recebe o pedido.
  function refuse(p, t, kind) {
    if (!t || t === p) return 'Escolha quem lidera a outra guilda.'; const a = guilds.of(p), b = guilds.of(t); if (!a || !b) return 'As duas pessoas precisam ter guilda.'; const why = busy(p, t); if (why) return why; if (a.members[p.name] !== MASTER || b.members[t.name] !== MASTER) return 'Isso só se resolve entre quem lidera as duas guildas.'; if (a === b) return 'Vocês são da mesma guilda.';
    if (kind === RIVAL) return a.rival || b.rival ? 'Uma das guildas já tem rival.' : tie(a, b) === ALLY ? 'As guildas são aliadas.' : '';
    if (h.frozen()) return h.frozen(); if (count(b) < conf.members) return `A guilda de ${t.name} precisa de ${conf.members} membros para liderar uma aliança.`; if (head(b) && pact(b).length >= conf.guilds) return 'A aliança está cheia.'; if (key(h.owner() ?? '') === key(a.name)) return 'A guilda dona do castelo não entra na aliança de outra.'; if (a.union) return 'A sua guilda já está em uma aliança.'; if (tie(a, b) === RIVAL) return 'As guildas são rivais.'; if (b.union && !head(b)) return 'A outra guilda não lidera a aliança em que está.';
    const x = h.gens.side(p.char), y = h.gens.side(t.char); return !y ? 'Quem lidera a aliança não faz parte de um Gens.' : !x ? 'Entre em um Gens para formar uma aliança.' : x !== y ? 'Quem lidera a aliança é do outro Gens.' : '';
  }
  function ally(p, t) { const why = refuse(p, t, ALLY); if (why) return h.tell(p, why); h.ask(p, t, 'union', 'Aliança', `A guilda ${guilds.of(p).name} quer entrar na sua aliança.`); h.tell(p, `Pedido enviado a ${t.name}.`); }
  function allied(p, t, ok) { if (!ok) return h.tell(p, `${t.name} recusou a aliança.`); const why = refuse(p, t, ALLY); if (why && !/ocupado/.test(why)) return h.tell(p, why); const a = guilds.of(p), b = guilds.of(t); b.union = key(b.name); a.union = b.union; save(); for (const o of pact(b).flatMap(guilds.online)) h.tell(o, `A guilda ${a.name} entrou na aliança ${b.name}.`); both(pact(b)); }
  function cut(g) { const l = pact(g); delete g.union; if (l.length === 2) delete l.find(o => o !== g).union; save(); for (const o of l.flatMap(guilds.online)) h.tell(o, `A guilda ${g.name} saiu da aliança.`); both(l); }
  // Sai da aliança. Quem lidera a aliança só sai quando não resta outra guilda; antes, retira uma por uma.
  function part(p) { const g = guilds.of(p); if (!g || g.master !== p.name) return h.tell(p, 'Só quem lidera a guilda pode fazer isso.'); if (!g.union) return h.tell(p, 'A sua guilda não está em uma aliança.'); if (h.frozen()) return h.tell(p, h.frozen()); if (head(g) && pact(g).length > 1) return h.tell(p, 'Quem lidera a aliança precisa antes retirar as outras guildas.'); cut(g); }
  function expel(p, name) { const g = guilds.of(p), o = find(name); if (!g || g.master !== p.name || !head(g)) return h.tell(p, 'Só quem lidera a aliança pode fazer isso.'); if (!o || o === g || o.union !== g.union) return h.tell(p, 'Escolha uma guilda da aliança.'); if (h.frozen()) return h.tell(p, h.frozen()); cut(o); }

  const rivalry = (p, t) => { const why = refuse(p, t, RIVAL); if (why) return h.tell(p, why); h.ask(p, t, 'rival', 'Guilda rival', `A guilda ${guilds.of(p).name} quer ser rival da sua.`); h.tell(p, `Pedido enviado a ${t.name}.`); };
  function rivals(p, t, ok) { if (!ok) return h.tell(p, `${t.name} recusou a rivalidade.`); const why = refuse(p, t, RIVAL); if (why && !/ocupado/.test(why)) return h.tell(p, why); const a = guilds.of(p), b = guilds.of(t); a.rival = key(b.name); b.rival = key(a.name); save(); for (const [g, o] of [[a, b], [b, a]]) for (const m of guilds.online(g)) h.tell(m, `A guilda ${o.name} agora é rival da sua.`); both([a, b]); }
  // Fim da rivalidade: as duas lideranças precisam concordar.
  function truce(p, t) { const g = guilds.of(p); if (!g || g.master !== p.name) return h.tell(p, 'Só quem lidera a guilda pode fazer isso.'); const o = g.rival && find(g.rival); if (!o) return h.tell(p, 'A sua guilda não tem rival.'); t ??= here(o.master); if (!t) return h.tell(p, 'Quem lidera a guilda rival não está no jogo.'); if (guilds.of(t) !== o || o.master !== t.name) return h.tell(p, 'Escolha quem lidera a guilda rival.'); const why = busy(p, t); if (why) return h.tell(p, why); h.ask(p, t, 'truce', 'Guilda rival', `A guilda ${g.name} quer encerrar a rivalidade.`); h.tell(p, `Pedido enviado a ${t.name}.`); }
  function calm(p, t, ok) { if (!ok) return h.tell(p, `${t.name} não quis encerrar a rivalidade.`); const a = guilds.of(p), b = guilds.of(t); if (!a || !b || tie(a, b) !== RIVAL) return; delete a.rival; delete b.rival; save(); for (const m of [a, b].flatMap(guilds.online)) h.tell(m, 'A rivalidade entre as guildas terminou.'); both([a, b]); }

  // ---- guerra: vence quem faz 20 pontos.
  const warOf = g => g ? wars.get(key(g.name)) : null, fight = (p, t) => { const a = guilds.of(p), b = guilds.of(t), w = warOf(a); return !!w && w.on && a !== b && w === warOf(b); };
  // type 1: Battle Soccer (soccer.mjs), a mesma declaração, num campo só.
  function declare(p, name, type = 0) {
    const a = guilds.of(p); if (!a) return h.tell(p, 'Você não está em uma guilda.'); if (warOf(a)) return h.tell(p, 'Não é possível declarar guerra agora.'); if (h.pk(p) >= 6) return h.tell(p, 'Quem está fora da lei não declara guerra.'); if (a.master !== p.name) return h.tell(p, 'Só quem lidera a guilda declara guerra.'); const b = find(name); if (!b) return h.tell(p, 'Essa guilda não existe.'); if (a === b) return;
    if (warOf(b)) return h.tell(p, 'Não é possível declarar guerra agora.'); if (tie(a, b) === ALLY) return h.tell(p, 'Não se declara guerra a uma guilda aliada.'); const t = here(b.master); if (!t) return h.tell(p, 'Quem lidera a outra guilda não está no jogo.'); if (h.pk(t) >= 6 || busy(p, t)) return h.tell(p, 'Não é possível declarar guerra agora.'); if (h.castle(p) || h.castle(t)) return h.tell(p, 'Não se declara guerra dentro do Chaos Castle.');
    if (type && (!h.soccer().on || h.live?.('soccer') === false)) return h.tell(p, 'O Battle Soccer está desligado.'); if (type && [...wars.values()].some(w => w.type)) return h.tell(p, 'O campo do Battle Soccer já está em uso.');
    const w = { type, g: [key(a.name), key(b.name)], names: [a.name, b.name], score: [0, 0], on: false }; wars.set(w.g[0], w); wars.set(w.g[1], w); if (type) h.ask(p, t, 'war', 'Battle Soccer', `A guilda ${a.name} quer jogar Battle Soccer.`); else h.ask(p, t, 'war', 'Guerra de guildas', `A guilda ${a.name} declara guerra à sua.`); h.tell(p, type ? 'Desafio de Battle Soccer enviado.' : 'Você declarou guerra.');
  }
  const drop = w => { for (const k of w.g) wars.delete(k); }, sides = w => w.g.map(find), board = w => { if (w.type) return h.soccer().board(w); const l = sides(w); l.forEach((g, i) => { if (g) for (const p of guilds.online(g)) h.send(p, { k: 'war', on: w.on, foe: w.names[1 - i], score: [w.score[i], w.score[1 - i]] }); }); };
  function accept(p, t, ok) { const w = warOf(guilds.of(p)); if (!w || w.on) return; if (!ok) { drop(w); return h.tell(p, w.type ? 'O desafio de Battle Soccer foi recusado.' : 'A declaração de guerra foi recusada.'); } if (h.castle(p) || h.castle(t)) { drop(w); return h.tell(p, 'Não se declara guerra dentro do Chaos Castle.'); } w.on = true; w.g.forEach((k, i) => { for (const o of guilds.online(find(k))) h.tell(o, w.type ? `Começou um Battle Soccer contra a guilda ${w.names[1 - i]}.` : `Começou a guerra contra a guilda ${w.names[1 - i]}!`); }); if (w.type) { if (w.g[0] !== key(guilds.of(t).name)) { w.g.reverse(); w.names.reverse(); } h.soccer().open(w, [t, p]); } else board(w); }
  // how: 'score', 'left' (quem lidera saiu) ou 'gone' (a guilda acabou).
  function finish(w, winner, how = 'score') {
    const why = { score: ['', ''], left: [' Quem lidera a outra guilda saiu.', ' Quem lidera a guilda saiu.'], gone: [' A outra guilda foi desfeita.', ' A guilda foi desfeita.'] }[how]; w.on = false; w.g.forEach((k, i) => { const g = find(k); if (g) for (const o of guilds.online(g)) { h.tell(o, (i === winner ? `Sua guilda venceu ${w.type ? 'o Battle Soccer' : 'a guerra'}!` : `Sua guilda perdeu ${w.type ? 'o Battle Soccer' : 'a guerra'}.`) + why[i === winner ? 0 : 1]); if (!w.type) h.send(o, { k: 'war', on: false, won: i === winner }); } }); drop(w); if (w.type) h.soccer().close(w); h.all(`${w.type ? 'Battle Soccer' : 'Guerra de guildas'}: ${w.names[0]} ${w.score[0]} x ${w.score[1]} ${w.names[1]}.`);
  }
  // Morte de um rival de guerra. Devolve true quando conta para a guerra, e não para o PK.
  function killed(p, t) {
    if (!fight(p, t)) return false; const g = guilds.of(p), w = warOf(g), i = w.g.indexOf(key(g.name)); score(w, i, guilds.of(t).master === t.name ? 2 : 1); return true;
  }
  // Pontos de um lado; ao chegar no total, a disputa acaba. Vencer passando do total sem tomar ponto vale 3 para a guilda; tomando até 10, vale 2.
  function score(w, i, n) {
    const g = find(w.g[i]), top = w.type ? FULL : GOAL; w.score[i] += n; if (w.score[i] < top) return board(w); const a = w.score[i], b = w.score[1 - i]; g.score = (g.score ?? 0) + (a > top && b === 0 ? 3 : a > top && b <= 10 ? 2 : 1); save(); guilds.refresh(g); finish(w, i);
  }
  // ObjAttack.cpp:346: em guerra não se bate em monstro; no futebol, antes do apito não se bate em nada.
  const idle = (p, t) => { const w = warOf(guilds.of(p)); return !!w?.on && (w.type ? !w.go : !t.ws); };
  // Quem lidera saiu do jogo: a guerra acaba e a outra guilda vence.
  function left(p) { const g = guilds.of(p), w = warOf(g); if (!w || g.master !== p.name) return; if (!w.on) return drop(w); finish(w, 1 - w.g.indexOf(key(g.name)), 'left'); }
  // A guilda vai ser desfeita: solta aliança, rival e guerra. Devolve o motivo para não desfazer, ou ''.
  function dissolve(g) { if (head(g) && pact(g).length > 1) return 'Retire antes as outras guildas da aliança.'; const w = warOf(g); if (w) w.on ? finish(w, 1 - w.g.indexOf(key(g.name)), 'gone') : drop(w); if (g.union) cut(g); const o = g.rival && find(g.rival); if (o) { delete o.rival; delete g.rival; both([o]); } save(); return ''; }
  const view = g => ({ union: g.union ? pact(g).sort((a, b) => head(b) - head(a)).map(o => ({ name: o.name, mark: o.mark, n: count(o) })) : [], head: head(g), rival: (o => o ? { name: o.name, mark: o.mark, n: count(o) } : null)(g.rival && find(g.rival)) });
  const enter = p => { const g = guilds.of(p), w = warOf(g); if (w?.on && !w.type) board(w); };
  return { conf, pact, head, tie, bond, kin, ally, allied, part, expel, rivalry, rivals, truce, calm, declare, accept, killed, score, idle, fight, left, dissolve, view, enter, warOf, wars, online: g => pact(g).flatMap(guilds.online) };
}
