import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
import { dirOf } from '../server/mobs.mjs';
import { findPath, stepMs, stepTime } from '../server/world.mjs';

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-contas-')), file = path.join(tmp, 'contas.json');
const s = await start({ port: 0, accountsFile: file }), w = s.world, url = `ws://127.0.0.1:${s.port}/world`;
const PASS = 'senha-do-teste';
const call = async (name, body, cookie = '', headers = {}) => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${name}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie, ...headers }, body: JSON.stringify(body) }); return { status: r.status, cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };

// Contas
await s.accounts.add('conta1', PASS); assert.ok(!fs.readFileSync(file, 'utf8').includes(PASS));
const wrong = await call('login', { account: 'conta1', password: 'x', server: 0 }), nobody = await call('login', { account: 'ninguem', password: 'x', server: 0 });
assert.equal(wrong.status, 401); assert.deepEqual([nobody.status, nobody.error], [wrong.status, wrong.error]);
assert.equal((await call('login', { account: '__proto__', password: 'x', server: 0 })).status, 401);
assert.equal((await call('characters', {})).status, 401);
assert.equal((await call('login', { account: 'conta1', password: PASS, server: 0 }, '', { origin: 'http://outro.site' })).status, 403);
const burst = await Promise.all(Array.from({ length: 12 }, () => call('login', { account: 'forca', password: 'x', server: 0 }))); assert.equal(burst.filter(r => r.status === 429).length, 7);
let L = await call('login', { account: 'CONTA1', password: PASS, server: 0 }); assert.equal(L.status, 200); const C = L.cookie;

// Criação: as regras de MuServer/1. DataServer/config.ini
assert.equal(L.classes.length, 16); assert.deepEqual(L.allowed, [0, 1, 2]);
for (const n of ['abc', 'nomecompridodemais', 'com espaço', "a'b;c", 'a%sb', '<b>oi']) assert.equal((await call('create', { name: n, cls: 1 }, C)).status, 409, n);
assert.equal((await call('create', { name: 'Cedo', cls: 5 }, C)).status, 409);
L = await call('create', { name: 'Guerreiro', cls: 1 }, C); assert.equal(L.status, 200); assert.equal(L.characters[0].str, 28); assert.equal(L.characters[0].level, 1);
assert.deepEqual(L.allowed, [0, 1, 2, 5, 8, 9, 10, 11, 12, 13, 14, 15]); // 220, 250, 200 e 200 continuam fechadas
assert.equal((await call('create', { name: 'guerreiro', cls: 1 }, C)).status, 409);
for (const n of ['Dois1', 'Tres1', 'Quatro']) assert.equal((await call('create', { name: n, cls: 5 }, C)).status, 200);
assert.equal((await call('create', { name: 'Cinco', cls: 1 }, C)).status, 409); // 4 por dia
assert.equal((await call('delete', { name: 'Dois1', password: 'errada' }, C)).status, 409); assert.equal((await call('delete', { name: 'Dois1', password: PASS }, C)).characters.length, 3);
s.accounts.data.conta1.chars[1].level = 250; assert.equal((await call('characters', {}, C)).allowed.length, 16);
assert.equal((await call('delete', { name: 'Tres1', password: PASS }, C)).status, 409); // acima do nível 40
assert.equal(stepTime(1, 0), 333); assert.equal(stepTime(1, 1), 471);

// NPCs e monstros: quantidade, casas e direção vêm dos XML do servidor.
const M = s.mobs.list, kinds = n => M.filter(m => m.type === 256 + n);
assert.equal(s.mobs.lost, 0); assert.ok(M.length > 300); assert.equal(kinds(249).length, 5); assert.equal(new Set(M.map(m => m.id)).size, M.length);
assert.ok(kinds(254).some(m => m.x === 118 && m.y === 113 && m.dir === 3)); for (const m of M) if (m.type - 256 < 200) assert.ok(!(w.attr(m.x, m.y) & 13), `monstro ${m.type - 256} em casa proibida`);
assert.deepEqual([dirOf(0, -1), dirOf(1, 0), dirOf(0, 1), dirOf(-1, 0)], [1, 3, 5, 7]); assert.deepEqual([stepMs(1, 0, 10), stepMs(1, 1, 10)], [400, 566]);
{ const home = M.map(m => [m.x, m.y]); let now = Date.now() + 2000, steps = 0; for (let i = 0; i < 2400; i++) s.mobs.tick(now += 50, (m, x, y) => { assert.ok(!(w.attr(x, y) & 2) || m.guard, 'passo em casa proibida'); assert.ok(Math.max(Math.abs(x - m.x), Math.abs(y - m.y)) === 1); m.x = x; m.y = y; steps++; });
  assert.ok(steps > 500, 'monstros parados: ' + steps); M.forEach((m, i) => { if (m.type - 256 >= 200 && !m.guard) assert.deepEqual([m.x, m.y], home[i]); m.next = Date.now(); }); }

const spot = { x: 135, y: 128 }; // todos nascem na praça para se enxergarem
let seq = 0, E; // E: última resposta de entrada
async function newTicket() { const n = 'jog' + ++seq; await s.accounts.add('acc' + n, PASS); const c = (await call('login', { account: 'acc' + n, password: PASS, server: 0 })).cookie; await call('create', { name: 'P' + n, cls: 1 }, c); return { c, name: 'P' + n, ticket: (E = await call('enter', { name: 'P' + n }, c)).ticket }; }
const connect = async (t) => { t ??= await newTicket(); if (!t.kept) Object.assign(s.accounts.data['acc' + t.name.slice(1).toLowerCase()].chars[0], spot); return new Promise(ok => {
  const ws = new WebSocket(url + '?ticket=' + t.ticket), c = { ws, pos: new Map(), types: new Map(), steps: [], said: [], names: new Map(), rejects: 0, closed: 0, t };
  ws.on('close', code => { c.closed = code; });
  ws.on('message', d => {
    if (d[0] === 1) c.id = d.readUInt32LE(1);
    if (d[0] === 3) { assert.equal(d.length, 10); c.types.set(d.readUInt32LE(1), d.readUInt16LE(7)); c.pos.set(d.readUInt32LE(1), [d[5], d[6]]); if (d.readUInt32LE(1) === c.id) ok(c); }
    if (d[0] === 4) c.pos.delete(d.readUInt32LE(1));
    if (d[0] === 2) { const id = d.readUInt32LE(1); c.steps.push({ id, from: [d[5], d[6]], to: [d[7], d[8]], ms: d.readUInt16LE(9), at: performance.now() }); c.pos.set(id, [d[7], d[8]]); }
    if (d[0] === 6) c.rejects++;
    if (d[0] === 7) c.said.push([d.readUInt32LE(1), d.toString('utf8', 5)]);
    if (d[0] === 8) c.names.set(d.readUInt32LE(1), d.toString('utf8', 5));
  });
}); };
const wait = ms => new Promise(r => setTimeout(r, ms));
for (const u of [url, url + '?ticket=' + '0'.repeat(48)]) assert.equal(await new Promise(ok => new WebSocket(u).on('close', ok)), 1008);
const a = await connect(), b = await connect();
assert.equal(await new Promise(ok => new WebSocket(url + '?ticket=' + a.t.ticket).on('close', ok)), 1008); // o bilhete vale uma vez
assert.equal((await call('enter', { name: a.t.name }, a.t.c)).status, 409); // já está no jogo
assert.equal((await call('enter', { name: 'Guerreiro' }, a.t.c)).status, 404); // personagem de outra conta
await wait(50); const people = c => [...c.pos].filter(([id]) => c.types.get(id) < 256).sort((p, q) => p[0] - q[0]); assert.equal(people(a).length, 2); assert.deepEqual(people(a), people(b));
assert.ok([...a.types.values()].some(t => t >= 256 + 200), 'nenhum NPC à vista'); for (const p of a.pos.values()) assert.ok(Math.abs(p[0] - spot.x) <= 16 && Math.abs(p[1] - spot.y) <= 16);

const mine = c => c.steps.filter(q => q.id === a.id);
// Destino a exatamente 4 passos.
const [x, y] = a.pos.get(a.id); let goal;
for (let dy = -4; dy <= 4 && !goal; dy++) for (let dx = -4; dx <= 4; dx++) if (findPath(w, x, y, x + dx, y + dy)?.length === 4) { goal = [x + dx, y + dy]; break; }
a.ws.send(Buffer.from([1, ...goal])); await wait(2400);
assert.deepEqual(a.pos.get(a.id), goal); assert.deepEqual(b.pos.get(a.id), goal);
assert.deepEqual(mine(a).map(q => q.to), mine(b).map(q => q.to));
for (const q of mine(a)) assert.ok(w.walkable(...q.to));

// Mandar pedidos repetidos não acelera.
const n = mine(a).length; for (let i = 0; i < 10; i++) a.ws.send(Buffer.from([1, x, y])); await wait(700);
assert.ok(mine(a).length > n, 'nao voltou a andar');
for (let i = 1; i < mine(a).length; i++) assert.ok(mine(a)[i].at - mine(a)[i - 1].at >= mine(a)[i - 1].ms - 25, 'passo adiantado'); // inclui os passos dos pedidos repetidos

let blocked; for (let i = 0; i < 65536 && !blocked; i++) if (!w.walkable(i & 255, i >> 8)) blocked = [i & 255, i >> 8];
b.ws.send(Buffer.from([1, ...blocked])); await wait(50); assert.equal(b.rejects, 1);

// Conversa e nomes: o texto vai só a quem enxerga, sem caracteres de controle; mais de 60 letras derruba.
const say = (c, t) => c.ws.send(Buffer.concat([Buffer.from([3]), Buffer.from(t)]));
say(a, ' Olá\u0007, <b>! '); say(a, '   '); say(a, '😀'.repeat(60)); await wait(60);
for (const c of [a, b]) assert.deepEqual(c.said, [[a.id, 'Olá, <b>!'], [a.id, '😀'.repeat(60)]]);
assert.equal(b.names.get(a.id), a.t.name); assert.equal(a.names.get(b.id), b.t.name);
const long = await connect(); say(long, 'x'.repeat(61)); await wait(50); assert.equal(long.closed, 1003);
// Dark Knight de nível 1, pelas fórmulas e configurações do servidor.
assert.deepEqual([E.status.life, E.status.mana, E.status.ag, E.status.sd], [110, 20, 25, 102]); assert.ok(E.marks.length > 10); assert.ok(Object.keys(E.names).length > 10);

const bad = await connect(); bad.ws.send(Buffer.from([9])); await wait(50); assert.equal(bad.closed, 1003);
const flood = await connect(); for (let i = 0; i < 60; i++) flood.ws.send(Buffer.from([1, ...blocked])); await wait(80); assert.equal(flood.closed, 1008);
for (const p of ['/assets/..%2f..%2f..%2fAGENTS.md', '/..%2fpackage.json']) assert.notEqual((await fetch(`http://127.0.0.1:${s.port}${p}`)).status, 200);
const last = a.pos.get(a.id); a.ws.close(); await wait(50); assert.ok(!b.pos.has(a.id));
const again = await connect({ ...a.t, kept: true, ticket: (await call('enter', { name: a.t.name }, a.t.c)).ticket }); assert.deepEqual(again.pos.get(again.id), last); // volta para onde saiu
console.log(`servidor ok: contas, 16 classes e regras de criação; ${mine(a).length} passos sincronizados, destino bloqueado recusado, excesso e mensagem invalida desconectados; conversa, nomes e valores do HUD`);
s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(0);
