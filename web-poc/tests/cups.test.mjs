// Torneio do Tormented Square e Chaos Castle: Survival no servidor, sem navegador. Uso: node tests/cups.test.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs'; import { calendar } from '../server/cups.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-cups-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms)), id = (g, i) => g * 512 + i;
const until = async (f, what, ms = 10000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
async function hero(name, cls, level) {
  await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0] ?? cookie, ...(await r.json().catch(() => ({}))) }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie; await call('create', { name, cls }, C); const c = s.accounts.data[name.toLowerCase()].chars[0]; c.level = level;
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(o => o.name === name);
  const json = k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(j => !k || j.k === k);
  return { p, c: p.char, ws, got, json, say: o => ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])) };
}
const box = (o, why) => (o.char.case?.l ?? []).filter(e => e.why === why).map(e => e.it.id), group = (a, b) => { a.party = b.party = { list: [a, b], last: '' }; };
try {
  const { dsf: T, ccf: C } = s.events.cups;
  // Calendário e números dos arquivos.
  assert.deepEqual(T.cal.stages, [[17, 18, 19, 20], [21, 22], [23]]); assert.deepEqual(T.cal.hours(1), ['17:30', '19:00', '20:30', '22:00', '23:30']); assert.deepEqual(T.cal.hours(3), ['22:00']);
  assert.deepEqual(C.cal.stages, [[16, 17, 18], [19, 20], [21]]); assert.equal(C.cal.hours(1).length, 24); assert.deepEqual(C.cal.hours(3), ['08:00']);
  const day = (d, h = 12, m = 0) => +new Date(2026, 10, d, h, m); assert.equal(T.cal.today(day(16)), 0); assert.equal(T.cal.today(day(20)), 1); assert.equal(T.cal.today(day(22)), 2); assert.equal(T.cal.today(day(23)), 3);
  assert.equal(T.cal.next(day(16)), day(17, 17, 30)); assert.equal(T.cal.next(day(22, 23, 45)), day(23, 22)); assert.equal(T.cal.next(day(23, 22, 1)), +new Date(2026, 11, 17, 17, 30)); assert.equal(T.cal.month(day(16)), '2026-10'); assert.equal(T.cal.month(day(17)), '2026-11');
  assert.equal(calendar([[1]], [{ m: 0, stages: [1] }], 1).month(+new Date(2026, 0, 1)), '2026-01');
  assert.equal(T.rounds.length, 15); assert.deepEqual([T.rounds[14].type, T.rounds[14].point, T.rounds[4].count], [340, 200000, 50]); assert.equal(T.spots.length, 130); assert.equal(T.extra[14], 45000); assert.deepEqual([...T.prizes.values()], [id(14, 258), id(14, 259), id(14, 260), id(13, 277)]);
  assert.deepEqual(C.ladder, [30, 45, 60, 75, 90, 100]); assert.deepEqual([...C.prizes.values()], [id(14, 254), id(14, 256), id(14, 257), id(13, 276)]); assert.deepEqual(C.kinds, [644, 645]);

  const names = ['TorneioA', 'TorneioB', 'TorneioC', 'TorneioD'], H = []; for (const [i, n] of names.entries()) H.push(await hero(n, i % 3, 300 + i * 10)); const P = H.map(o => o.p), [A, B, Cc, D] = P;
  const market = async () => { for (const o of P) if (o.zone.n !== 79) s.travel(o, { map: 79, x: 57, y: 75, dir: 0 }); await until(() => P.every(o => o.zone.n === 79 && !o.travel && !o.dead), 'Mercado de Loren', 15000); }; await market();
  const mait = A.zone.mobs.list.find(m => m.type === 256 + 643); assert.ok(mait, 'Mait no Mercado de Loren'); s.talk(A, mait); await until(() => H[0].json('mait').length, 'menu de Mait');
  H[0].say({ k: 'cup', of: 'dsf' }); await until(() => H[0].json('dsfwin').length, 'calendário do torneio'); assert.equal(H[0].json('dsfwin')[0].open, false); H[0].say({ k: 'cup', of: 'ccf' }); await until(() => H[0].json('ccfwin').length, 'calendário do Survival');
  const err = (o, k, n) => until(() => o.json(k).at(-1)?.n === n, `${k} ${n}, veio ${o.json(k).at(-1)?.n}`);

  // ---- Torneio: eliminatória
  Object.assign(T.rule, { before: .12, wait: .04, round: .03, rest: 5, boss: 5 }); T.rehearse(1); assert.equal(T.cal.today(), 1); assert.ok(T.entrance());
  H[0].say({ k: 'dsfenter' }); await err(H[0], 'dsferr', 4); group(A, B); group(Cc, D); H[1].say({ k: 'dsfenter' }); await err(H[1], 'dsferr', 3);
  H[0].say({ k: 'dsfenter' }); await until(() => H[1].json('dsfask').length, 'pergunta à dupla'); assert.equal(H[0].json('dsfask')[0].leader, true); assert.equal(H[1].json('dsfask')[0].leader, false);
  H[0].say({ k: 'dsfaccept', ok: true }); H[1].say({ k: 'dsfaccept', ok: false }); await err(H[0], 'dsferr', 24); assert.equal(T.q.teams.filter(Boolean).length, 0);
  for (const [a, b] of [[0, 1], [2, 3]]) { H[a].say({ k: 'dsfenter' }); await until(() => T.q.teams.some(t => t?.members.includes(P[a])), 'pedido'); H[a].say({ k: 'dsfaccept', ok: true }); H[b].say({ k: 'dsfaccept', ok: true }); }
  await until(() => P.every(o => o.zone.n === 102 && !o.travel), 'as duas duplas no mapa 102'); assert.equal(A.zone, D.zone);
  const tough = setInterval(() => { for (const o of P) if (!o.dead && o.zone.n === 102) o.hp = 1e9; }, 10);
  await until(() => T.q.state === 1, 'espera', 15000); await until(() => H[0].json('tsqnames').length, 'nomes'); assert.deepEqual(H[0].json('tsqnames').at(-1).l.map(t => t.name).sort(), ['TorneioA / TorneioB', 'TorneioC / TorneioD']);
  await until(() => T.q.state === 2, 'rodada 1'); const z = A.zone; assert.equal(z.mobs.list.filter(m => m.type === 256 + 572).length, 130, 'Gollock'); assert.equal(z.mobs.list.filter(m => m.type === 256 + 654).length, 10, 'Tantalos dourados');
  z.event.slain(A, z.mobs.list.find(m => m.type === 256 + 572), []); z.event.slain(Cc, z.mobs.list.find(m => m.type === 256 + 654), []); assert.deepEqual(T.q.teams.filter(Boolean).map(t => t.points), [300, 10000]);
  await until(() => T.q.state === 4, 'intervalo'); assert.deepEqual(T.q.teams.filter(Boolean).map(t => t.points), [6300, 16000], '3.000 por pessoa ainda na praça'); assert.equal(z.mobs.list.length, 0);
  await until(() => T.q.round === 5 && T.q.state === 2, 'rodada de chefe', 60000); const boss = z.mobs.list.find(m => m.type === 256 + 315); assert.equal(z.mobs.list.filter(m => m.type === 256 + 315).length, Math.min(51, T.spots.filter(s => s.kind >= 1).length), 'o original só para depois de passar do limite');
  for (let i = 0; i < 200 && T.q.drops < 4; i++) z.event.slain(B, boss, [[B.id, 5]]); assert.equal(T.q.drops, 4); for (let i = 0; i < 50; i++) z.event.slain(B, boss, [[B.id, 5]]); assert.equal(T.q.drops, 4, 'no máximo quatro caixas por rodada');
  A.char.items[20] = { id: id(14, 258), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; s.travel(D, { map: 0, x: 135, y: 125, dir: 0 }); await until(() => T.q.users.size === 3, 'quem sai deixa a conta');
  T.q.round = 15; T.q.left = 0; await until(() => T.q.state === 3, 'fim da rodada 15'); await until(() => H[0].json('tsqresult').length, 'resultado'); const res = H[0].json('tsqresult')[0]; assert.equal(res.l[0].name, 'TorneioA / TorneioB'); assert.equal(res.stage, 1);
  await until(() => [A, B, Cc].every(o => o.zone.n === 79 && !o.travel), 'volta ao Mercado', 15000); assert.deepEqual(box(A, 9), [id(14, 258)], 'a caixa foi ao baú'); assert.deepEqual(T.lists().semi.map(t => t.names), [['TorneioA', 'TorneioB'], ['TorneioC', 'TorneioD']]);
  // Quem passou não joga outra eliminatória; na semifinal, só a mesma dupla.
  assert.equal(T.qualified(1, [A, B]), 22); assert.equal(T.qualified(2, [B, A]), 0); assert.equal(T.qualified(2, [A, Cc]), 21); assert.equal(T.qualified(3, [A, B]), 19); assert.equal(T.qualified(2, [{ name: 'Outro' }, { name: 'Mais' }]), 18);

  // ---- Final sem adversários: quem veio vence com o ponto inicial e recebe o emblema.
  T.lists().final.push({ names: ['TorneioA', 'TorneioB'], points: 10 }); await market(); T.rehearse(3); H[0].say({ k: 'dsfenter' }); await until(() => T.q.teams[0], 'pedido da final'); H[0].say({ k: 'dsfaccept', ok: true }); H[1].say({ k: 'dsfaccept', ok: true }); await until(() => A.zone.n === 102 && B.zone.n === 102 && !A.travel && !B.travel, 'na final');
  await until(() => T.lists().winner.length, 'campeões', 15000); assert.deepEqual(T.lists().winner[0], { names: ['TorneioA', 'TorneioB'], points: 1 }); assert.ok(box(B, 9).includes(id(13, 277)), 'Badge of Hardships no baú'); await until(() => A.zone.n === 79 && !A.travel, 'volta da final', 15000); clearInterval(tough);
  assert.equal(JSON.parse(fs.readFileSync(path.join(tmp, 'torneios.json'), 'utf8')).dsf.winner.length, 1, 'gravado em disco');

  // ---- Survival
  await market(); H[0].say({ k: 'ccfenter' }); await until(() => H[0].json('ccferr').length, 'fechado'); Object.assign(C.rule, { before: .1, wait: .04, play: .6, stay: .05 }); C.rehearse(1);
  H[3].c.level = 100; H[3].say({ k: 'ccfenter' }); await err(H[3], 'ccferr', 1); H[3].c.level = 330; Cc.char.items[10] = { id: id(13, 10), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; H[2].say({ k: 'ccfenter' }); await err(H[2], 'ccferr', 18); delete Cc.char.items[10];
  for (const o of H) o.say({ k: 'ccfenter' }); await until(() => P.every(o => o.zone.n === 97 && !o.travel), 'quatro no castelo'); assert.equal(A.party, null, 'o grupo é desfeito'); const r = C.room, w = A.zone; for (const o of P) o.hp = 1e9;
  assert.ok(w.world.attr(33, 90) & 1, 'área segura na espera'); await until(() => r.phase === 'play', 'a batalha', 15000); assert.equal(w.world.attr(33, 90) & 1, 0); const foes = () => w.mobs.list.filter(m => m.foe && !m.dead); assert.ok(foes().length > 85 && foes().length <= 96); assert.equal(r.carry.size, 6);
  r.slain(A, foes()[0], [[A.id, 9]]); r.beat(B); r.beat(B); assert.equal(r.people.get(A.id).kills, 1); assert.equal(r.people.get(B.id).beaten, 2);
  for (let i = 0; i < 400 && r.boxes() < 6; i++) { const m = {}; r.carry.add(foes()[1]); r.slain(A, foes()[1], [[A.id, 9]]); for (const o of P) if (!o.dead) o.hp = 1e9; } assert.ok(r.boxes() >= 3, 'as caixas caem pela escada de sorte');
  r.people.get(A.id).kills = 1; for (const o of [Cc, D]) s.travel(o, { map: 0, x: 135, y: 125, dir: 0 }); await until(() => H[2].json('ccfresult').length && H[3].json('ccfresult').length, 'quem sai perde'); assert.equal(H[2].json('ccfresult')[0].won, false);
  for (const m of foes()) { m.dead = true; m.hp = 0; w.mobs.leave(m); } r.end = Date.now(); await until(() => H[1].json('ccfresult').length, 'fim por tempo', 10000); assert.deepEqual({ ...H[1].json('ccfresult')[0] }, { k: 'ccfresult', won: true, stage: 1, points: 4, kills: 0, beaten: 2 }); assert.equal(H[0].json('ccfresult')[0].won, false);
  assert.deepEqual(C.lists()[1].map(e => [e.name, e.points]).slice(0, 2), [['TorneioB', 7], ['TorneioA', 1]], 'quem vence soma mais 3'); await until(() => A.zone.n === 79 && B.zone.n === 79 && !A.travel && !B.travel, 'volta do castelo', 15000);
  // Classificação e fases: a da eliminatória só se vê nos dias dela.
  C.cal.stage = 1; H[0].say({ k: 'ccfrank', type: 1 }); await until(() => H[0].json('ccfrank').length, 'classificação'); assert.equal(H[0].json('ccfrank')[0].n, 0); assert.equal(H[0].json('ccfrank')[0].l[0].name, 'TorneioB'); H[0].say({ k: 'ccfrank', type: 2 }); await err(H[0], 'ccfrank', 2); C.cal.stage = null;
  assert.equal(C.may({ name: 'TorneioB' }, 2), true); assert.equal(C.may({ name: 'Outro' }, 2), false); assert.equal(C.may({ name: 'TorneioB' }, 3), false);
  // Final do Survival com uma pessoa só não começa; com a vitória, o campeão vai para a lista e recebe a insígnia.
  C.score(B, 5, 2); C.rehearse(3); await wait(50); H[1].say({ k: 'ccfenter' }); await until(() => B.zone.n === 97 && !B.travel, 'na final'); await until(() => B.zone.n === 79 && !B.travel, 'poucas pessoas: volta', 15000); assert.equal(C.room, null);
  // Final disputada: quem vence entra na lista dos campeões e a insígnia cai aos seus pés. Montaria não entra.
  C.score(A, 4, 2); B.char.items[8] = { id: id(13, 3), lv: 0, skill: 0, luck: 0, opt: 0, dur: 255, on: 1 }; C.rehearse(3); H[1].say({ k: 'ccfenter' }); await err(H[1], 'ccferr', 17); delete B.char.items[8]; H[2].say({ k: 'ccfenter' }); await until(() => Cc.zone.n !== 79 || H[2].json('ccferr').length, 'fora do Mercado');
  for (const o of [H[0], H[1]]) o.say({ k: 'ccfenter' }); await until(() => A.zone.n === 97 && B.zone.n === 97 && !A.travel && !B.travel, 'final com dois'); const f = C.room, v = A.zone; A.hp = B.hp = 1e9; await until(() => f.phase === 'play', 'final começa', 15000); f.beat(A); for (const m of v.mobs.list.filter(m => m.foe && !m.dead)) { m.dead = true; m.hp = 0; v.mobs.leave(m); } A.hp = B.hp = 1e9; f.end = Date.now(); await until(() => f.phase === 'end', 'fim da final');
  assert.deepEqual(C.lists().winner, [{ name: 'TorneioA', points: 5 }]); await until(() => H[0].got.some(d => d[0] === 17 && d.toString('utf8', 5).includes(String(id(13, 276)))), 'Conqueror\'s Badge no chão');
  console.log('cups: ok');
} finally { s.close?.(); for (const p of s.players.values()) p.ws.close(); setTimeout(() => process.exit(process.exitCode ?? 0), 100); }
