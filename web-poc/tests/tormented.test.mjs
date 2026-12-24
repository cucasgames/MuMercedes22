// Tormented Square (Batalha) no servidor, sem navegador. Uso: node tests/tormented.test.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-tsq-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms)), id = (g, i) => g * 512 + i;
const until = async (f, what, ms = 10000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
async function hero(name, cls, level) {
  await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0] ?? cookie, ...(await r.json()) }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie; await call('create', { name, cls }, C); const c = s.accounts.data[name.toLowerCase()].chars[0]; c.level = level;
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(o => o.name === name);
  const json = k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(j => !k || j.k === k);
  return { p, c, ws, got, json, told: t => got.some(d => d[0] === 13 || d[0] === 24 ? t.test(d.toString('utf8', 5)) : false), say: o => ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])) };
}
try {
  const T = s.events.tormented;
  // Os dados: quatro praças, seis rodadas por praça, os prêmios 1 a 14 de BattleCore.xml.
  assert.equal(T.units.length, 4); assert.deepEqual(T.units.map(u => u.min), [220, 401, 501, 651]); assert.equal(T.units[3].max, Infinity); assert.ok(T.units.every(u => u.minUsers === 3 && u.maxUsers === 20));
  assert.deepEqual(T.rates, [0, 0, 30, 0, 0, 30]); assert.equal(T.hops.length, 6); assert.deepEqual(T.regular[0].map(m => m.type), [354, 55, 434, 435, 444, 569]); assert.deepEqual(T.regular[0].map(m => m.point), [1000, 2000, 3000, 4000, 5000, 10000]);
  assert.ok(T.special.every(l => l.length === 6 && l.every(m => m.count === 10 && m.point === 30000 && !m.respawn))); assert.equal(T.prizes.size, 14); assert.equal(T.prizes.get(1), id(14, 265)); assert.equal(T.prizes.get(14), id(14, 280));
  assert.deepEqual(T.rule, { before: 5, wait: 1, round: 2, rest: 10, notice: 10 }); assert.deepEqual(T.times, [6 * 60 + 14, 22 * 60 + 30]);

  const a = await hero('PracaUm', 1, 300), b = await hero('PracaDois', 2, 320), c = await hero('PracaTres', 0, 250), A = a.p, B = b.p, Cc = c.p;
  for (const o of [A, B, Cc]) { s.travel(o, { map: 79, x: 64, y: 48, dir: 0 }); } await until(() => [A, B, Cc].every(o => o.zone.n === 79 && !o.travel), 'Mercado de Loren');
  const levine = A.zone.mobs.list.find(m => m.type === 256 + 695); assert.ok(levine, 'Levine no Mercado de Loren');
  s.talk(A, levine); await until(() => a.json('tsqwin').length, 'janela de Levine'); const w = a.json('tsqwin')[0]; assert.deepEqual(w.rooms.map(r => r.on), [true, false, false, false]); assert.equal(w.open, false);
  // Fora do horário: resposta 8.
  a.say({ k: 'tsqenter', room: 0 }); await until(() => a.json('tsqerr').some(e => e.n === 8), 'fechado');

  // Testes mais curtos: a entrada abre já, e as rodadas ficam curtas.
  Object.assign(T.rule, { before: 0.1, wait: 0.05, round: 0.04, rest: 5 }); T.rehearse(); assert.ok(T.entrance(), 'entrada aberta');
  // Grupo de dois: só quem lidera pede; a equipe só entra quando os dois aceitam.
  const g = { list: [A, B], last: '' }; A.party = B.party = g;
  b.say({ k: 'tsqenter', room: 0 }); await until(() => b.json('tsqerr').some(e => e.n === 3), 'só o líder');
  c.c.level = 500; c.say({ k: 'tsqenter', room: 0 }); await until(() => c.json('tsqerr').some(e => e.n === 13), 'faixa de nível'); c.c.level = 250;
  a.say({ k: 'tsqenter', room: 0 }); await until(() => a.json('tsqask').length && b.json('tsqask').length, 'pedido ao grupo');
  a.say({ k: 'tsqaccept', ok: true }); await wait(200); assert.equal(A.zone.n, 79, 'espera o outro aceitar');
  b.say({ k: 'tsqaccept', ok: true }); await until(() => A.zone.n === 103 && B.zone.n === 103 && !A.travel && !B.travel, 'grupo na praça 1');
  c.say({ k: 'tsqenter', room: 0 }); await until(() => c.json('tsqask').length, 'pedido sozinho'); c.say({ k: 'tsqaccept', ok: true }); await until(() => Cc.zone.n === 103 && !Cc.travel, 'sozinho na praça 1');
  const tough = setInterval(() => { for (const o of [A, B, Cc]) if (!o.dead && o.hp < 1e8) o.hp = 1e9; }, 10); // os monstros da praça derrubariam os personagens de teste
  const q = T.squares[0]; assert.equal(A.zone, Cc.zone, 'mesma praça'); assert.equal(q.teams.filter(Boolean).length, 2); assert.equal(q.users.size, 3);

  // A batalha começa: espera (READY), nomes das equipes, rodada 1 com os monstros.
  await until(() => q.state === 1, 'espera da batalha', 15000); await until(() => a.json('tsqnames').length, 'nomes'); assert.deepEqual(a.json('tsqnames')[0].l.map(t => t.name).sort(), ['PracaTres', 'PracaUm']);
  await until(() => q.state === 2 && q.round === 1, 'rodada 1', 10000); const z = A.zone; assert.ok(z.mobs.list.filter(m => m.type === 256 + 354).length >= 90, 'Blade Hunter da rodada 1'); assert.equal(z.mobs.list.filter(m => m.type === 256 + 652).length, 10, 'dez Goblins Dourados');
  // Pontos: Point / 10 * (10 - membros) + Point / membros.
  const blade = z.mobs.list.find(m => m.type === 256 + 354), gold = z.mobs.list.find(m => m.type === 256 + 652); z.event.slain(A, blade); z.event.slain(Cc, gold);
  const ta = q.teams.find(t => t?.members.includes(A)), tc = q.teams.find(t => t?.members.includes(Cc)); assert.equal(ta.points, 1300); assert.equal(tc.points, 9 * 3000 + 30000);
  await until(() => a.json('tsq').some(o => o.round === 1 && o.teams.length === 2), 'placar'); const st = a.json('tsq').at(-1); assert.equal(st.my, ta.slot);
  // Sem experiência nem itens comuns nas praças; o Goblin do Caos leva 1 de dano.
  assert.equal(z.event.exp(A, blade, 1), 0); assert.equal(z.event.noDrop, true); assert.equal(z.event.soften({ type: 256 + 709 }, 5000), 1); assert.equal(z.event.soften(blade, 5000), 5000);
  // Intervalo e rodada 2; uma caixa do Goblin na mochila vai ao baú quando a batalha acaba.
  await until(() => q.state === 4, 'intervalo', 10000); assert.equal(z.mobs.list.length, 0, 'o intervalo limpa a praça'); await until(() => q.state === 2 && q.round === 2, 'rodada 2 ' + q.round + ':' + q.state + ':' + q.users.size, 10000);
  A.char.items[12] = { id: id(14, 265), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 };
  await until(() => q.round === 6 && q.state === 3, 'fim da rodada 6 ' + q.round + ':' + q.state, 70000); await until(() => a.json('tsqresult').length && c.json('tsqresult').length, 'resultado', 10000);
  const res = c.json('tsqresult')[0]; assert.equal(res.l[0].name, 'PracaTres', 'mais pontos em 1º'); assert.equal(res.l[0].rank, 1); assert.equal(res.l[1].rank, 2);
  // Prêmio: 3 começaram; Praca3 1º: 0 + 2 * (3 - 1) / 13 = 0, + 4 + 1 + 1 = tipo 6 (14,270); Praca1 2º: 0 + 4 + 0 + 1 = tipo 5 (14,269).
  const box = o => (o.char.case?.l ?? []).filter(e => e.why === 11).map(e => e.it.id);
  assert.deepEqual(box(Cc), [id(14, 270)]); assert.deepEqual(box(A), [id(14, 269)]); assert.deepEqual(box(B), [id(14, 269)]);
  await until(() => [A, B, Cc].every(o => o.zone.n === 79 && !o.travel), 'volta ao Mercado de Loren', 15000);
  assert.ok(!Object.values(A.char.items).some(it => it.id === id(14, 265)), 'a caixa saiu da mochila'); assert.ok(box(A).includes(id(14, 265)), 'e foi ao baú'); assert.equal(T.squares[0].users.size, 0);
  clearInterval(tough); console.log('tormented: ok');
} finally { s.close?.(); for (const p of s.players.values()) p.ws.close(); setTimeout(() => process.exit(process.exitCode ?? 0), 100); }
