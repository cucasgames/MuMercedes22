import assert from 'node:assert/strict';
import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
import { findPath, stepTime } from '../server/world.mjs';

const s = await start({ port: 0 }), w = s.world, url = `ws://127.0.0.1:${s.port}/world`;
assert.equal(stepTime(1, 0), 333); assert.equal(stepTime(1, 1), 471);

const connect = () => new Promise(ok => {
  const ws = new WebSocket(url), c = { ws, pos: new Map(), steps: [], rejects: 0, closed: 0 };
  ws.on('close', code => { c.closed = code; });
  ws.on('message', d => {
    if (d[0] === 1) c.id = d.readUInt32LE(1);
    if (d[0] === 3) { c.pos.set(d.readUInt32LE(1), [d[5], d[6]]); if (d.readUInt32LE(1) === c.id) ok(c); }
    if (d[0] === 4) c.pos.delete(d.readUInt32LE(1));
    if (d[0] === 2) { const id = d.readUInt32LE(1); c.steps.push({ id, from: [d[5], d[6]], to: [d[7], d[8]], ms: d.readUInt16LE(9), at: performance.now() }); c.pos.set(id, [d[7], d[8]]); }
    if (d[0] === 6) c.rejects++;
  });
});
const wait = ms => new Promise(r => setTimeout(r, ms));
const a = await connect(), b = await connect(); await wait(50);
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
a.ws.close(); await wait(50); assert.ok(!b.pos.has(a.id));
console.log(`servidor ok: ${a.steps.length} passos sincronizados, destino bloqueado recusado, excesso e mensagem invalida desconectados`);
s.close(); process.exit(0);
