// Battle Soccer no servidor, sem navegador. Uso: node tests/soccer.test.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-gens-')), file = path.join(tmp, 'contas.json'), s = await start({ port: 0, accountsFile: file }), PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms));
const until = async (f, what, ms = 5000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) { for (const p of s.players.values()) console.log(p.name, (heard.get(p.name) ?? []).slice(-4)); throw new Error('tempo esgotado: ' + what); } await wait(15); } }, only = process.argv[2]?.split(',');
for (const m of s.mobs.list) if (m.foe) m.next = Infinity;
let slot = 0; const heard = new Map();
async function hero(name, cls = 1, level = 200, dx = slot++ % 5) {
  await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie, a = s.accounts.data[name.toLowerCase()]; s.accounts.create(a, name, cls); const c = a.chars[0]; Object.assign(c, { level, x: 80 + dx, y: 140, map: 0, zen: 5e6 });
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 13) heard.set(name, [...heard.get(name) ?? [], d.toString('utf8', 5)]); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(p => p.name === name);
  c.zen = 5e6; const h = { p, c, ws, got, call: (n, b) => call(n, b, C), json: k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(o => o.k === k), said: r => got.filter(d => d[0] === 13).map(d => d.toString('utf8', 5)).filter(t => r.test(t)).length, do: o => ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])), chat: t => ws.send(Buffer.concat([Buffer.from([3]), Buffer.from(t)])), hit: t => { const b = Buffer.alloc(5); b[0] = 9; b.writeUInt32LE(t.p.id, 1); ws.send(b); }, bye: async () => { ws.close(); await until(() => !s.players.has(p.id), 'sair'); } };
  return h;
}
const kill = (a, b) => { b.p.hp = b.p.sd = 0; s.perish(b.p, a.p); }, back = async h => { await until(() => !h.p.dead && !h.p.travel, 'voltar', 8000); s.travel(h.p, { map: 0, x: 80 + slot++ % 5, y: 140, dir: 1 }); await until(() => !h.p.travel, 'lugar'); };
const G = s.gens, U = s.unions, member = (side, more = {}) => ({ side, points: 10, cls: 14, rank: 0, reward: 0, kills: [], at: Date.now(), ...more }), mark = '1'.repeat(32) + '0'.repeat(32), near = async (h, map, x, y) => { s.travel(h.p, { map, x, y, dir: 1 }); await until(() => !h.p.travel, 'viagem'); };
const clan = (h, name, extra = 0) => { s.guilds.data[name.toLowerCase()] = { name, mark, master: h.p.name, members: { [h.p.name]: 128, ...Object.fromEntries(Array.from({ length: extra }, (_, i) => [`${name}${i}`, 0])) }, score: 0, notice: '', born: '2026-01-01' }; return s.guilds.data[name.toLowerCase()]; };
const attack = (h, id) => { const b = Buffer.alloc(5); b[0] = 9; b.writeUInt32LE(id, 1); h.ws.send(b); }, put = (h, x, y) => { h.p.path = []; h.p.x = x; h.p.y = y; };
const [a, b, c, d, e] = await Promise.all(['Rubra', 'Azul', 'Parceiro', 'Fora', 'Plateia'].map(n => hero(n, 1, 300))), A = clan(a, 'Time'), B = clan(b, 'Outro'); B.members.Parceiro = 0; B.members.Fora = 0;
const S = s.soccer, ball = S.balls()[0]; assert.deepEqual([S.balls().length, ball.x, ball.y, ball.foe], [1, 63, 160, undefined]);
// Desafio: só quem lidera, recusa e aceite.
c.chat('/battlesoccer Time'); await until(() => c.said(/Só quem lidera/), 'só mestre'); b.chat('/battlesoccer Time'); await until(() => a.p.asked, 'desafio'); assert.equal(a.json('ask').at(-1).title, 'Battle Soccer'); a.do({ k: 'answer', ok: false }); await until(() => b.said(/foi recusado/), 'recusa'); assert.equal(U.warOf(A), undefined);
s.party.invite(b.p, c.p); await until(() => c.p.asked, 'grupo'); c.do({ k: 'answer', ok: true }); await until(() => b.p.party, 'grupo feito');
b.chat('/BattleSoccer Time'); await until(() => a.p.asked, 'desafio 2'); a.do({ k: 'answer', ok: true }); await until(() => U.warOf(A)?.on, 'aceite'); const w = U.warOf(A);
// Quem aceitou é o vermelho; vai quem lidera e o grupo dele, quem está fora do grupo não vai.
assert.deepEqual([w.type, w.names, w.go], [1, ['Time', 'Outro'], false]); await until(() => [a, b, c].every(h => h.p.zone.n === 6 && !h.p.travel), 'campo'); assert.deepEqual([a, b, c].map(h => [h.p.x, h.p.y]), [[60, 153], [59, 164], [59, 164]]); assert.equal(d.p.zone.n, 0);
assert.deepEqual([a, b, c, d, e].map(h => h.json('soccer').at(-1).my), [0, 1, 1, -1, -1]); assert.deepEqual(e.json('soccer').at(-1).score, [0, 0]); assert.ok(a.said(/começa em 10 segundos/)); await wait(100); assert.ok(a.p.seen.has(ball.id));
// Antes do apito nada acontece; o pedido de outra partida é recusado.
put(a, 62, 160); attack(a, ball.id); await wait(700); assert.deepEqual([ball.x, ball.y], [63, 160]); const X = clan(d, 'Terceira'), Y = clan(e, 'Quarta'); delete B.members.Fora; d.chat('/battlesoccer Quarta'); await until(() => d.said(/já está em uso/), 'campo ocupado');
await until(() => w.go, 'apito', 12000); put(a, 62, 160); a.p.ready = 0; attack(a, ball.id); await until(() => ball.x === 65, 'chute'); assert.equal(ball.y, 160); const hit = a.got.filter(m => m[0] === 14).at(-1); assert.deepEqual([hit[9], hit.readUInt32LE(10)], [128, 0]); assert.equal(ball.dead, undefined);
// A direção é a de quem bate para a bola; na parede ela volta.
const kick = (x, y, bx, by) => { s.zone(6).mobs.move(ball, bx, by); put(a, x, y); S.kick(a.p, ball); return [ball.x, ball.y]; };
assert.deepEqual(kick(63, 161, 63, 160), [63, 158]); assert.deepEqual(kick(62, 159, 63, 160), [65, 162]); assert.deepEqual(kick(69, 160, 70, 160), [69, 160], 'bate na parede e volta uma'); await wait(400);
// Gol da direita: vermelho; da esquerda: azul. Cada um vale 20 e a bola volta ao centro.
kick(62, 177, 62, 179); await until(() => w.score[0] === 20, 'gol'); assert.deepEqual([ball.x, ball.y], [63, 160]); kick(62, 143, 62, 141); await until(() => w.score[1] === 20, 'gol contra'); await wait(60); assert.deepEqual(e.json('soccer').at(-1).score, [20, 20]);
// Matar um rival conta 1, e quem lidera 2; quem joga renasce no campo.
kill(a, c); assert.deepEqual(w.score, [21, 20]); kill(a, b); assert.deepEqual(w.score, [23, 20]); await until(() => !c.p.dead && !b.p.dead, 'renascer', 9000); for (const h of [b, c]) assert.ok(h.p.zone.n === 6 && h.p.x >= 55 && h.p.x < 70 && h.p.y >= 142 && h.p.y < 180, 'no campo');
// Magia também chuta; quem joga não viaja; quem não joga sai do campo.
await s.travel(e.p, { map: 6, x: 60, y: 170, dir: 1 }); await until(() => e.p.zone.n === 0 && !e.p.travel, 'para Lorencia', 4000); s.zone(6).mobs.move(ball, 63, 160); put(a, 61, 160); a.p.hp = 1e4; a.p.mp = a.p.ag = 5000; a.p.ready = 0; const d1 = s.skills.up(s.skills.defs.get(17), a.c); s.cast(a.p, d1, ball, ball); await until(() => ball.x === 65, 'magia'); await wait(400);
a.ws.send(Buffer.from([19, 3, 0])); await until(() => a.said(/Não se viaja durante o Battle Soccer/), 'viagem');
// Apito final e de novo.
a.chat('/socstop'); await until(() => !w.go, 'parar'); a.chat('/socstart'); await until(() => w.go, 'voltar');
w.score[0] = 90; w.score[1] = 0; kick(62, 177, 62, 179); await until(() => !U.warOf(A), 'fim'); await wait(60); assert.deepEqual([A.score, B.score, S.match], [3, 0, null], 'passou de 100 sem tomar ponto'); assert.ok(e.said(/Battle Soccer: Time 110 x 0 Outro/) && a.said(/venceu o Battle Soccer/) && b.said(/perdeu o Battle Soccer/)); assert.equal(e.json('soccer').at(-1).names, undefined);
await until(() => [a, b, c].every(h => h.p.zone.n === 0 && !h.p.travel), 'todos fora', 5000);
// Sem partida, a bola no gol só volta. Quem lidera saiu: acaba.
kick(62, 177, 62, 179); await until(() => ball.y === 160, 'volta sozinha'); b.chat('/battlesoccer Time'); await until(() => a.p.asked, 'desafio 3'); a.do({ k: 'answer', ok: true }); await until(() => S.match, 'segunda'); await b.bye(); await until(() => a.said(/Quem lidera a outra guilda saiu/), 'abandono'); assert.equal(S.match, null); assert.equal(a.p.pitch, null);
// Guerra comum: não se bate em monstro.
d.chat('/war Quarta'); await until(() => e.p.asked, 'guerra'); e.do({ k: 'answer', ok: true }); await until(() => U.warOf(X)?.on, 'guerra'); const m = s.mobs.list.find(m => m.foe && !m.dead), hp = m.hp; put(d, m.x, m.y + 1); d.p.ready = 0; assert.equal(U.idle(d.p, m), true); assert.equal(U.idle(d.p, e.p), false); attack(d, m.id); await wait(500); assert.equal(m.hp, hp); assert.ok(Y);
s.close(); fs.rmSync(tmp, { recursive: true, force: true }); console.log('Battle Soccer ok'); process.exit(0);
