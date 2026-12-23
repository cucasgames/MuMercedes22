// Mapas, portões, viagem, renascimento e lugar salvo, sem navegador.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs'; import { isNpc } from '../server/mobs.mjs';
import { worldOf } from '../web/pastas.js';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-mapas-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), A = s.maps, PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms));
const until = async (f, ms = 5000, what = f) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };

// O cliente traz os mesmos portões em Gate.bmd (14 bytes por linha, XOR de 3 bytes) e as mesmas viagens em movereq.bmd.
{ const K = [0xfc, 0xcf, 0xab], row = (b, at, n) => Buffer.from(b.subarray(at, at + n)).map((v, k) => v ^ K[k % 3]), D = path.resolve(import.meta.dirname, '../../MuClient/Data'), b = fs.readFileSync(D + '/Gate.bmd'); let same = 0; const other = [];
  for (let i = 1; i < 512; i++) { const q = Buffer.from(row(b, i * 14, 14)), g = A.gates.get(i); if (!q[0]) continue; [q[0] === 1, q[1], q[2], q[3], q[4], q[5], q.readUInt16LE(6)].join() === [g?.enter, g?.map, g?.x0, g?.y0, g?.x1, g?.y1, g?.target].join() ? same++ : other.push(i); }
  assert.equal(same, 178); assert.deepEqual(other, [451]); // no 451 o servidor só inverteu os cantos
  const m = fs.readFileSync(D + '/Local/movereq.bmd'), dif = []; for (let i = 0; i < m.readUInt32LE(0); i++) { const q = Buffer.from(row(m, 4 + i * 84, 84)), w = A.warps.get(q.readInt32LE(0)); if (w && [q.readInt32LE(68), q.readInt32LE(72), q.readInt32LE(76), q.readInt32LE(80)].join() !== [w.min, w.max, w.zen, w.gate].join()) dif.push(`${w.name}: cliente ${[68, 72, 76, 80].map(o => q.readInt32LE(o))}, servidor ${[w.min, w.max, w.zen, w.gate]}`); }
  console.log('viagens diferentes entre cliente e servidor:', dif.length ? dif.join('; ') : 'nenhuma'); }

// Todo portão e toda viagem levam a uma casa livre, em um mapa com terreno; todo mapa sabe onde renascer.
for (const g of A.gates.values()) if (g.enter && A.files.has(g.map)) assert.ok(A.exit(g.index) || A.bare.includes(A.gates.get(g.target)?.map), 'portão sem saída: ' + g.index);
for (const w of A.warps.values()) for (let i = 0; i < 5; i++) { const p = A.land(A.exit(w.gate)); assert.ok(A.world(p.map).walkable(p.x, p.y), w.name); }
for (const n of A.files.keys()) { const p = A.respawn(n); assert.ok(A.world(p.map).walkable(p.x, p.y), 'renascer em ' + n); } assert.equal(A.respawn(1).map, 0); assert.equal(A.respawn(10).map, 2); assert.equal(A.respawn(8).map, 8); assert.equal(A.respawn(63).map, 63); assert.equal(A.respawn(26).map, 2);
assert.deepEqual([0, 2, 5, 8, 14].map(c => A.birth(c).map), [0, 3, 51, 3, 51]); assert.deepEqual([26, 36, 48, 88, 106, 125, 2].map(worldOf), [25, 25, 99, 83, 103, 124, 3]);
// Moradores de todos os mapas: todos nasceram e a página tem a ficha de cada um.
const cards = JSON.parse(fs.readFileSync(path.resolve(import.meta.dirname, '../web/monstros.json'))), D = path.resolve(import.meta.dirname, '../../MuClient/Data'); let people = 0, foes = 0, traps = 0; const none = new Set();
for (const n of A.files.keys()) { const l = s.zone(n).mobs.list; assert.equal(s.zone(n).mobs.lost, 0, 'mapa ' + n); for (const m of l) { isNpc(m.type - 256) ? people++ : m.foe ? foes++ : m.trap && traps++; if (!cards[m.type - 256]) none.add(m.type - 256); if (m.foe) assert.ok(!(s.zone(n).world.attr(m.x, m.y) & 12)); } }
assert.deepEqual([...none], []); const gone = new Set(); for (const k of Object.values(cards)) for (const f of [k.skeleton, ...k.parts, ...(k.attach ?? []).map(a => a.file)]) if (!fs.existsSync(path.join(D, f))) gone.add(f); assert.deepEqual([...gone], []); assert.deepEqual(cards[106].maps, [39]); // armadilha 106 (Kanturu): o cliente só traz o modelo no mapa 39

// ---- um jogador
await s.accounts.add('viajante', PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };
const C = (await call('login', { account: 'viajante', password: PASS, server: 0 })).cookie; await call('create', { name: 'Elfinha', cls: 2 }, C); const c = s.accounts.data.viajante.chars[0];
const join = async () => { const w = await call('where', { name: 'Elfinha' }, C), e = await call('enter', { name: 'Elfinha' }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => got.push(d)); await until(() => got.some(d => d[0] === 3)); return { w, e, ws, got, P: [...s.players.values()][0], of: t => got.filter(d => d[0] === t), json: t => JSON.parse(got.findLast(d => d[0] === t).toString('utf8', 5)) }; };
let J = await join(), { P } = J; assert.deepEqual([J.w.where.map, J.e.where.name, P.zone.n], [3, 'Noria', 3]); assert.ok(J.w.kinds.length > 5 && J.e.scene.npcs.length && J.e.warps.length > 60); // a elfa nasce em Noria
P.zone.mobs.list.forEach(m => { m.next = Infinity; }); const put = (x, y) => { clearTimeout(P.timer); Object.assign(P, { x, y, path: [], timer: null, gate: 0 }); }, ride = n => J.ws.send(Buffer.from([19, n, 0]));
// Portão 25: Noria para Lorencia. Pisa, some, e só aparece no mapa novo depois que a página avisa.
const step = async g => { const w = P.zone.world; for (let y = g.y0 - 1; y <= g.y1 + 1; y++) for (let x = g.x0 - 1; x <= g.x1 + 1; x++) if (w.walkable(x, y) && !A.at(g.map, x, y)) for (let v = g.y0; v <= g.y1; v++) for (let u = g.x0; u <= g.x1; u++) if (w.walkable(u, v) && Math.max(Math.abs(u - x), Math.abs(v - y)) === 1 && w.walkable(u, y) && w.walkable(x, v)) { put(x, y); J.got.length = 0; J.ws.send(Buffer.from([1, u, v])); return; } throw new Error('portão cercado'); };
const ready = async () => { J.ws.send(Buffer.from([18])); await until(() => J.of(3).some(d => d.readUInt32LE(1) === P.id)); };
c.level = 9; await step(A.gates.get(25)); await until(() => J.of(22).length || J.of(13).length); if (J.of(13).length) { assert.match(J.got.find(d => d[0] === 13).toString('utf8', 5), /nível/); c.level = 60; await wait(400); await step(A.gates.get(25)); await until(() => J.of(22).length); }
assert.ok(P.travel); assert.equal(J.json(22).where.map, 0); assert.equal(P.zone.n, 0); assert.ok(!J.of(3).length); assert.ok(J.of(4).some(d => d.readUInt32LE(1) === P.id)); const e = A.exit(25); assert.ok(P.x >= e.x0 && P.x <= e.x1 && P.y >= e.y0 && P.y <= e.y1);
J.ws.send(Buffer.from([1, P.x + 1, P.y])); await wait(60); assert.ok(P.travel && !P.path.length && !P.timer, 'andou no meio da viagem'); await ready(); assert.ok(!P.travel); assert.equal(c.map, 0);
// Janela de viagem: nível, zen, voo, facção e servidor de instância.
const refused = async (n, re) => { J.got.length = 0; ride(n); await until(() => J.of(13).length, 2000, 'viagem ' + n); assert.match(J.of(13)[0].toString('utf8', 5), re); assert.ok(!J.of(22).length && P.zone.n === 0); };
Object.assign(c, { level: 60, zen: 1e6 }); await refused(21, new RegExp('nível ' + A.warps.get(21).min)); c.level = 400; await refused(42, /Gens/); c.level = 230; await refused(11, /máximo.*220/); delete c.items[7]; await refused(23, /voar/); c.level = 1800; await refused(77, /instância/); c.zen = 100; await refused(3, /Zen/); await refused(200, /não existe/);
Object.assign(c, { level: 60, zen: 10000 }); J.got.length = 0; ride(4); await until(() => J.of(22).length); assert.equal(P.zone.n, 2); assert.equal(c.zen, 10000 - A.warps.get(4).zen); await ready();
// Dois jogadores em mapas diferentes na mesma casa não se enxergam; morrer nos Dungeons volta a Lorencia.
assert.ok([...P.seen].every(id => id === P.id || s.loots.has(id) || P.zone.mobs.list.some(m => m.id === id))); s.travel(P, A.land(A.exit(2))); await until(() => J.of(22).length > 1); J.got.length = 0; await ready(); assert.equal(P.zone.n, 1); P.zone.mobs.list.forEach(m => { m.next = Infinity; });
// Armadilha: fere quem está na linha dela.
{ const t = P.zone.mobs.list.find(m => m.trap && m.type === 356 && m.dir === 3 && P.zone.world.walkable(m.x + 2, m.y)); assert.ok(t); put(t.x + 2, t.y); P.hp = 50; J.got.length = 0; t.next = 0; await until(() => J.of(14).some(d => d.readUInt32LE(1) === t.id)); t.next = Infinity; put(t.x + 2, t.y + 1); J.got.length = 0; t.next = 0; await wait(200); assert.ok(!J.of(14).length); t.next = Infinity; }
{ const m = P.zone.mobs.list.find(m => m.foe); P.hp = 1; m.attack = { ...m.attack, min: 500, max: 500, rate: 9999 }; for (let i = 0; i < 40 && !P.dead; i++) P.zone.ground.hit(m, P); assert.ok(P.dead); J.got.length = 0; await until(() => J.of(22).length, 7000); assert.equal(P.zone.n, 0); await ready(); assert.ok(!P.dead && P.x >= 130 && P.x < 151); }
// Marlon e Elena mudam de mapa; quem sai volta ao mesmo lugar; mapa vazio é esquecido.
for (const r of s.rovers) for (let i = 0; i < 6; i++) { const was = r.spot.map; s.rove(r); assert.notEqual(r.spot.map, was); for (const z of s.zones.values()) assert.equal(z.mobs.list.filter(m => m.type === 256 + r.npc).length, z.n === r.spot.map ? 1 : 0); }
s.travel(P, A.land(A.exit(22))); J.got.length = 0; await ready(); const [x, y] = [P.x, P.y]; J.ws.close(); await until(() => !s.players.size); assert.deepEqual([c.map, c.x, c.y], [2, x, y]); J = await join(); P = J.P; assert.deepEqual([J.w.where.map, P.zone.n, P.x, P.y], [2, 2, x, y]); J.ws.close();
console.log(`mapas ok: ${A.files.size} terrenos, ${A.gates.size} portões, ${A.warps.size} viagens; ${foes} monstros, ${people} NPCs e ${traps} armadilhas nos lugares do servidor, todos com ficha do cliente`);
s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(0);
