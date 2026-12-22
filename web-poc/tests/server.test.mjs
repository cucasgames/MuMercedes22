import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
import { findPath, stepTime } from '../server/world.mjs';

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

let seq = 0;
async function newTicket() { const n = 'jog' + ++seq; await s.accounts.add('acc' + n, PASS); const c = (await call('login', { account: 'acc' + n, password: PASS, server: 0 })).cookie; await call('create', { name: 'P' + n, cls: 1 }, c); return { c, name: 'P' + n, ticket: (await call('enter', { name: 'P' + n }, c)).ticket }; }
const connect = async (t) => { t ??= await newTicket(); return new Promise(ok => {
  const ws = new WebSocket(url + '?ticket=' + t.ticket), c = { ws, pos: new Map(), steps: [], rejects: 0, closed: 0, t };
  ws.on('close', code => { c.closed = code; });
  ws.on('message', d => {
    if (d[0] === 1) c.id = d.readUInt32LE(1);
    if (d[0] === 3) { c.pos.set(d.readUInt32LE(1), [d[5], d[6]]); if (d.readUInt32LE(1) === c.id) ok(c); }
    if (d[0] === 4) c.pos.delete(d.readUInt32LE(1));
    if (d[0] === 2) { const id = d.readUInt32LE(1); c.steps.push({ id, from: [d[5], d[6]], to: [d[7], d[8]], ms: d.readUInt16LE(9), at: performance.now() }); c.pos.set(id, [d[7], d[8]]); }
    if (d[0] === 6) c.rejects++;
  });
}); };
const wait = ms => new Promise(r => setTimeout(r, ms));
for (const u of [url, url + '?ticket=' + '0'.repeat(48)]) assert.equal(await new Promise(ok => new WebSocket(u).on('close', ok)), 1008);
const a = await connect(), b = await connect();
assert.equal(await new Promise(ok => new WebSocket(url + '?ticket=' + a.t.ticket).on('close', ok)), 1008); // o bilhete vale uma vez
assert.equal((await call('enter', { name: a.t.name }, a.t.c)).status, 409); // já está no jogo
assert.equal((await call('enter', { name: 'Guerreiro' }, a.t.c)).status, 404); // personagem de outra conta await wait(50);
assert.deepEqual(a.pos, b.pos);

// Destino a exatamente 4 passos.
const [x, y] = a.pos.get(a.id); let goal;
for (let dy = -4; dy <= 4 && !goal; dy++) for (let dx = -4; dx <= 4; dx++) if (findPath(w, x, y, x + dx, y + dy)?.length === 4) { goal = [x + dx, y + dy]; break; }
a.ws.send(Buffer.from([1, ...goal])); await wait(2400);
assert.deepEqual(a.pos.get(a.id), goal); assert.deepEqual(b.pos.get(a.id), goal);
assert.deepEqual(a.steps.map(q => q.to), b.steps.map(q => q.to));
for (const q of a.steps) assert.ok(w.walkable(...q.to));

// Mandar pedidos repetidos não acelera.
const n = a.steps.length; for (let i = 0; i < 10; i++) a.ws.send(Buffer.from([1, x, y])); await wait(700);
assert.ok(a.steps.length > n, 'nao voltou a andar');
for (let i = 1; i < a.steps.length; i++) assert.ok(a.steps[i].at - a.steps[i - 1].at >= a.steps[i - 1].ms - 25, 'passo adiantado'); // inclui os passos dos pedidos repetidos

let blocked; for (let i = 0; i < 65536 && !blocked; i++) if (!w.walkable(i & 255, i >> 8)) blocked = [i & 255, i >> 8];
b.ws.send(Buffer.from([1, ...blocked])); await wait(50); assert.equal(b.rejects, 1);

const bad = await connect(); bad.ws.send(Buffer.from([9])); await wait(50); assert.equal(bad.closed, 1003);
const flood = await connect(); for (let i = 0; i < 60; i++) flood.ws.send(Buffer.from([1, ...blocked])); await wait(80); assert.equal(flood.closed, 1008);
for (const p of ['/assets/..%2f..%2f..%2fAGENTS.md', '/..%2fpackage.json']) assert.notEqual((await fetch(`http://127.0.0.1:${s.port}${p}`)).status, 200);
const last = a.pos.get(a.id); a.ws.close(); await wait(50); assert.ok(!b.pos.has(a.id));
const again = await connect({ ...a.t, ticket: (await call('enter', { name: a.t.name }, a.t.c)).ticket }); assert.deepEqual(again.pos.get(again.id), last); // volta para onde saiu
console.log(`servidor ok: contas, 16 classes e regras de criação; ${a.steps.length} passos sincronizados, destino bloqueado recusado, excesso e mensagem invalida desconectados`);
s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(0);
