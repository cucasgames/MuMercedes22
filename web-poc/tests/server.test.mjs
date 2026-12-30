import assert from 'node:assert/strict';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { WebSocket } from 'ws';
import { compare } from '../tools/conferir-itens.mjs';
import { start } from '../server/server.mjs'; import * as pace from '../server/pace.mjs';
import { dirOf } from '../server/mobs.mjs';
import { refusal } from '../web/rules.js';
import { findPath, stepMs, stepTime } from '../server/world.mjs';

const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-contas-')), file = path.join(tmp, 'contas.json');
const s = await start({ port: 0, accountsFile: file }), w = s.world, url = `ws://127.0.0.1:${s.port}/world`;
const PASS = 'senha-do-teste';
const call = async (name, body, cookie = '', headers = {}) => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${name}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie, ...headers }, body: JSON.stringify(body) }); return { status: r.status, cookie: r.headers.get('set-cookie')?.split(';')[0], ...await r.json() }; };

// Contas
await s.accounts.add('conta1', PASS); s.accounts.flush(); { const l = s.accounts.db.prepare('SELECT corpo FROM contas').all(); assert.equal(l.length, 1); assert.ok(!l[0].corpo.includes(PASS)); }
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
{ const home = M.map(m => [m.x, m.y]); let now = Date.now() + 2000, steps = 0; for (let i = 0; i < 2400; i++) s.mobs.tick(now += 50, { players: () => [], step: (m, x, y) => { assert.ok(!(w.attr(x, y) & 2) || m.guard, 'passo em casa proibida'); assert.ok(Math.max(Math.abs(x - m.x), Math.abs(y - m.y)) === 1); m.x = x; m.y = y; steps++; } });
  assert.ok(steps > 500, 'monstros parados: ' + steps); M.forEach((m, i) => { if (m.type - 256 >= 200 && !m.guard) assert.deepEqual([m.x, m.y], home[i]); m.next = Date.now(); }); }

const spot = { x: 135, y: 128 }; // todos nascem na praça para se enxergarem
let seq = 0, E; // E: última resposta de entrada
async function newTicket() { const n = 'jog' + ++seq; await s.accounts.add('acc' + n, PASS); const c = (await call('login', { account: 'acc' + n, password: PASS, server: 0 })).cookie; await call('create', { name: 'P' + n, cls: 1 }, c); return { c, name: 'P' + n, ticket: (E = await call('enter', { name: 'P' + n }, c)).ticket }; }
const connect = async (t) => { t ??= await newTicket(); if (!t.kept) Object.assign(s.accounts.data['acc' + t.name.slice(1).toLowerCase()].chars[0], spot); return new Promise(ok => {
  const ws = new WebSocket(url + '?ticket=' + t.ticket), c = { ws, pos: new Map(), types: new Map(), steps: [], said: [], looks: new Map(), moves: [], names: new Map(), rejects: 0, closed: 0, t };
  ws.on('close', code => { c.closed = code; });
  ws.on('message', d => {
    if (d[0] === 1) c.id = d.readUInt32LE(1);
    if (d[0] === 3) { assert.equal(d.length, 10); c.types.set(d.readUInt32LE(1), d.readUInt16LE(7)); c.pos.set(d.readUInt32LE(1), [d[5], d[6]]); if (d.readUInt32LE(1) === c.id) ok(c); }
    if (d[0] === 4) c.pos.delete(d.readUInt32LE(1));
    if (d[0] === 2) { const id = d.readUInt32LE(1); c.steps.push({ id, from: [d[5], d[6]], to: [d[7], d[8]], ms: d.readUInt16LE(9), at: performance.now() }); c.pos.set(id, [d[7], d[8]]); }
    if (d[0] === 6) c.rejects++;
    if (d[0] === 7) c.said.push([d.readUInt32LE(1), d.toString('utf8', 5)]);
    if (d[0] === 9) c.looks.set(d.readUInt32LE(1), Array.from({ length: 16 }, (_, i) => i < 8 ? d.readUInt16LE(5 + i * 2) : d[13 + i]));
    if (d[0] === 10) c.moves.push([...d.subarray(5)]);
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
assert.deepEqual([E.status.life, E.status.mana, E.status.ag, E.status.sd], [110, 20, 25, 102]); assert.ok(E.scene.marks.length > 10); assert.ok(Object.keys(E.scene.names).length > 10); assert.deepEqual(E.where, { map: 0, world: 1, name: 'Lorencia', file: 'Navimap01.OZP' });

// Itens: 0 a 11 é o corpo, 12 a 75 a mochila. O cavaleiro nível 1 veste a armadura de volta, mas não a espada que pede 203 de força: ela só vale enquanto não sai da mão (WORN_COUNTS).
{ const mv = async (from, to) => { const n = a.moves.length; a.ws.send(Buffer.from([4, from, to])); for (let i = 0; i < 40 && a.moves.length === n; i++) await wait(10); assert.deepEqual(a.moves.at(-1).slice(1, 3), [from, to]); return a.moves.at(-1)[0]; };
  const me = s.accounts.data['acc' + a.t.name.slice(1)].chars[0], it = me.items, [sword, armor, short, small] = [it[0], it[3], it[12], it[13]]; assert.deepEqual([sword.id, armor.id, short.id, small.id], [14, 8 * 512 + 62, 1, 6 * 512]); assert.equal(b.looks.get(a.id)[3], armor.id); assert.equal(b.looks.get(a.id)[11], armor.lv);
  assert.equal(await mv(3, 52), 0); await wait(30); assert.equal(b.looks.get(a.id)[3], 0xFFFF); assert.equal(it[52], armor); assert.equal(it[3], undefined);
  assert.equal(await mv(52, 2), 1); assert.equal(await mv(52, 53), 0); assert.equal(await mv(53, 3), 0); await wait(30); assert.equal(b.looks.get(a.id)[3], armor.id); // sobrepor a si mesmo pode
  const swapped = async (from, to, x, y) => { const was = { ...it }; assert.equal(await mv(from, to), 2); assert.equal(it[to], x); assert.equal(it[from], y); assert.equal(Object.keys(it).length, Object.keys(was).length); for (const k in it) delete it[k]; Object.assign(it, was); s.redress(a.p ?? [...s.players.values()].find(p => p.id === a.id)); await wait(30); }; // ocupado por um só: troca
  await swapped(0, 12, sword, short); assert.equal(await mv(0, 75), 1); assert.equal(await mv(0, 99), 1); assert.equal(await mv(40, 41), 1); // fora, inexistente e vazio
  assert.equal(await mv(0, 52), 0); assert.equal(await mv(52, 0), 1); assert.equal(await mv(12, 0), 0); await wait(30); assert.equal(b.looks.get(a.id)[0], 1); assert.deepEqual(a.looks.get(a.id), b.looks.get(a.id)); await swapped(13, 0, small, short);
  const who = { cls: 1, str: 999, agi: 999, vit: 999, ene: 999, cmd: 999, level: 400 }, I = n => s.items.view({ id: n, lv: 0 }), big = I(15), bow = I(4 * 512 + 8);
  assert.equal(big.two, true); assert.equal(refusal({ 12: big, 1: small && I(6 * 512) }, 12, 0, who), 'duas mãos'); assert.equal(refusal({ 12: I(6 * 512), 0: big }, 12, 1, who), 'duas mãos'); assert.equal(refusal({ 0: big }, 0, 1, who), ''); assert.equal(refusal({ 12: bow }, 12, 0, who), 'classe');
  for (const c of s.rules.classes) { const h = { ...c, cls: c.id, level: 1 }; s.items.equip(h); const B = s.items.bag(h); assert.ok(h.items[3] && h.items[4] && h.items[7], c.name); for (const p of Object.keys(B)) if (+p >= 12) { const o = { ...B }; o[-1] = o[p]; delete o[p]; assert.equal(refusal(o, -1, +p, h), '', c.name + ' ' + p); } } }

// Lojas: preços de CItem::Value, distância da conversa, compra, pilha, venda e recusas.
{ const I = s.items, id = (g, i) => g * 512 + i, cost = (g, i, lv = 0, dur = 1, o = {}) => { const p = I.price({ id: id(g, i), lv, dur, opt: 0, ...o }); return [p.buy, p.sell]; };
  assert.deepEqual([...I.shops.keys()].sort(), [230, 231, 239, 241, 242, 243, 244, 245, 246, 248, 250, 251, 253, 254, 255, 259, 376, 377, 379, 415, 416, 417, 545, 577, 578, 583, 604, 891]); assert.deepEqual(cost(14, 3), [1500, 500]); assert.deepEqual(cost(14, 1, 1, 3), [498, 160]); assert.deepEqual(cost(14, 13), [3000000, 1000000]); assert.deepEqual(cost(13, 7, 1, 255), [1200000, 400000]); assert.equal(I.price({ id: id(13, 20), lv: 0, dur: 1 }), null);
  const amy = s.mobs.list.find(m => m.type === 256 + 253), P = [...s.players.values()].find(p => p.id === a.id), c = P.char, was = { x: P.x, y: P.y, items: c.items, zen: c.zen }, out = []; a.ws.on('message', d => { if (d[0] >= 11 && d[0] <= 13) out.push([d[0], d.toString('utf8', 5)]); }); const ask = async (...b) => { out.length = 0; a.ws.send(Buffer.from(b)); await wait(60); return out.map(o => o[0]).join(); }, hail = () => { const b = Buffer.alloc(4); b.writeUInt32LE(amy.id); return ask(5, ...b); };
  c.items = {}; c.zen = 10000; assert.equal(await ask(6, 0, 3), '13,11'); assert.equal(c.zen, 10000); // sem conversar, não compra
  { const part = JSON.parse(fs.readFileSync(new URL('../server/precos.json', import.meta.url), 'utf8')).magias; for (const [g, i, full] of [[15, 3, 100000], [15, 0, 1500000], [15, 9, 8000000], [12, 7, 300000]]) { const [b, v] = cost(g, i); assert.equal(b, full * part / 100); assert.ok(v < b && v > 0, 'revenda'); } for (const i of s.skills?.books?.keys() ?? []) { const p = I.price({ id: i, lv: 0, dur: 1, opt: 0 }); assert.ok(p.sell < p.buy); } } // magias a 10% do original, sem lucro na revenda
  Object.assign(P, { x: amy.x + 5, y: amy.y - 2, path: [] }); assert.equal(await hail(), '12'); assert.equal(JSON.parse(out[0][1]).tabs[0].find(i => i.place === 3).buy, 1500);
  await ask(6, 0, 3); await ask(6, 0, 3); assert.deepEqual(Object.entries(c.items).map(([k, i]) => [+k, i.id, i.dur]), [[12, id(14, 3), 2]]); assert.equal(c.zen, 7000); assert.equal(I.shops.get(253)[0].find(i => i.place === 3).it.dur, 1); // o estoque da loja não muda
  assert.equal(await ask(6, 0, 119), '13,11'); assert.equal(await ask(6, 9, 0), '13,11'); assert.equal(await ask(6, 0, 38), '13,11'); assert.equal(c.zen, 7000);
  assert.equal(await ask(7, 12), '11'); assert.equal(c.zen, 8000); assert.deepEqual(c.items, {}); assert.equal(await ask(7, 12), '13,11'); assert.equal(c.zen, 8000);
  c.items[12] = { id: id(14, 13), lv: 0, dur: 1, opt: 0 }; c.zen = 1999999999; assert.equal(await ask(7, 12), '13,11'); assert.ok(c.items[12]); // teto de 2 bilhões
  P.x += 1; assert.equal(await ask(7, 12), '13,11'); assert.ok(c.items[12]); P.x -= 1; await ask(8); assert.equal(await ask(7, 12), '13,11'); Object.assign(P, { x: was.x, y: was.y }); Object.assign(c, { items: was.items, zen: was.zen }); }

// Combate: contas do servidor, aproximação, golpe, morte do monstro, experiência, nível, revide, morte e volta do personagem.
{ const K = s.combat, near = (v, a, b) => assert.ok(v >= a && v <= b, v + ' fora de ' + a + '..' + b), knight = { cls: 1, str: 28, agi: 20, vit: 25, ene: 10, cmd: 0, level: 1, life: 110, mana: 20, items: {} };
  const N = K.stats(knight); assert.deepEqual([N.hands, N.defense, N.rate, N.block, N.speed, N.magic], [[[4, 7]], 3, 42, 6, 1, 1]); const armed = K.stats({ ...knight, items: { 0: { id: 1, lv: 0, dur: 20 } } }), sword = s.items.view({ id: 1, lv: 0 }); assert.deepEqual(armed.hands, [[4 + sword.dmg[0], 7 + sword.dmg[1]]]);
  const spider = kinds(3)[0]; assert.deepEqual([spider.max, spider.attack.min, spider.attack.max, spider.attack.defense, spider.regen], [27, 4, 7, 1, 11000]);
  assert.equal(K.reward(1, spider.attack, 1), 15 * 50); assert.equal(K.reward(1, spider.attack, .5), 7 * 50); assert.equal(K.reward(10, spider.attack, 1), 29 * 50); for (let i = 0; i < 200; i++) { const r = K.strike(knight, N, spider.attack); r.kind & 16 ? assert.equal(r.dmg, 0) : near(r.dmg, 3, 6); const q = K.suffer(spider.attack, N); q.kind & 16 ? assert.equal(q.dmg, 0) : near(q.dmg, 1, 4); } // 50: xp do precos.json
  const up = { ...knight, exp: 95 }, exp = l => l < 1 ? 0 : 10 * l * l * (l + 9); assert.equal(K.gain(up, 500, exp), 2); assert.deepEqual([up.level, up.exp, up.points, up.life, up.mana], [3, 595, 10, 114, 21]);
  const old = { ...knight, level: 20, exp: exp(19) + 100, zen: 1000 }; assert.deepEqual(K.lose(old, exp), { exp: Math.trunc((exp(20) - exp(19)) / 1000), zen: 40 }); assert.deepEqual(K.lose({ ...knight, exp: 50, zen: 1000 }, exp), { exp: 0, zen: 0 }); assert.deepEqual([9e3, 11e3, 20e3, 30e3].map(t => K.heal(5, t)), [0, 1, 5, 10]);

  { const elf = { ...knight, cls: 2, items: {} }; s.items.equip(elf); assert.equal(K.stats(elf).reach, 6); }
  // Ao vivo: o personagem sai de longe, anda até a aranha e bate até ela morrer. As outras ficam quietas.
  const P = [...s.players.values()].find(p => p.id === a.id), c = P.char, was = { x: P.x, y: P.y, items: c.items }, log = []; a.ws.on('message', d => { if (d[0] >= 14 && d[0] <= 16) log.push(d[0] === 16 ? { t: 16, ...JSON.parse(d.toString('utf8', 5)) } : d[0] === 15 ? { t: 15, id: d.readUInt32LE(1), by: d.readUInt32LE(5) } : { t: 14, id: d.readUInt32LE(1), to: d.readUInt32LE(5), kind: d[9], dmg: d.readUInt32LE(10), left: d[14], speed: d.readUInt16LE(15) }); });
  const until = async (f, ms = 15000) => { const end = Date.now() + ms; while (!f()) { assert.ok(Date.now() < end, 'tempo esgotado: ' + f + JSON.stringify(log.slice(-4))); await wait(20); } }, hit = m => { const q = Buffer.alloc(5); q[0] = 9; q.writeUInt32LE(m.id, 1); a.ws.send(q); };
  const calm = m => { for (const o of M) if (o !== m && o.foe) o.next = Infinity; }; calm(null); const m = kinds(3).find(m => { const r = findPath(w, m.x, m.y, m.x + 5, m.y); return r?.length === 5 && [0, 1, 2, 3, 4, 5].every(k => !(w.attr(m.x + k, m.y) & 1)); }); assert.ok(m); m.path = []; m.x0 = m.x; m.y0 = m.y;
  c.items = {}; Object.assign(P, { x: m.x + 5, y: m.y, path: [], hp: 110 }); P.seen.add(m.id); hit(m); await until(() => log.some(l => l.t === 14 && l.id === a.id)); assert.ok(Math.max(Math.abs(P.x - m.x), Math.abs(P.y - m.y)) === 1, 'bateu de longe');
  const green = { level: c.level, points: c.points, life: c.life, mana: c.mana };
  m.next = Infinity; let last = 0; while (!m.dead) { hit(m); const n = log.filter(l => l.t === 14 && l.id === a.id).length; await until(() => m.dead || log.filter(l => l.t === 14 && l.id === a.id).length > n); assert.ok(!last || Date.now() - last >= pace.wait(s.combat.stats(c)) - 60, 'golpe adiantado'); last = Date.now(); }
  await until(() => log.some(l => l.t === 15 && l.id === m.id && l.by === a.id)); const blows = log.filter(l => l.t === 14 && l.id === a.id); assert.equal(blows.at(-1).left, 0); assert.ok(blows.reduce((t, l) => t + l.dmg, 0) >= 27);
  await until(() => log.some(l => l.gain)); assert.deepEqual([log.find(l => l.gain).gain, c.exp, c.level], [750, 750, 3]); /* o que sobra conta para os próximos níveis */ { const up = (o, x) => { const c = { cls: 1, exp: 0, points: 0, life: 0, mana: 0, ...o }; return [s.combat.gain(c, x, s.hud.exp), c.level, c.ml ?? 0, c.tree3 ?? 0, c.points]; }; assert.deepEqual(up({ level: 1 }, 99), [0, 1, 0, 0, 0]); assert.deepEqual(up({ level: 1 }, 1e13), [399, 400, 0, 0, 1995]); assert.deepEqual(up({ level: 400, evo: 3 }, s.combat.masterNext(0) + s.combat.masterNext(1)), [2, 400, 2, 2, 0]); assert.deepEqual(up({ level: 400, evo: 3, ml: 398 }, 1e13), [2, 400, 400, 2, 0]); } Object.assign(c, green, { exp: 15 }); s.vital(P); await until(() => !a.pos.has(m.id), 5000); await until(() => a.pos.has(m.id), 14000); assert.deepEqual([m.hp, m.dead, a.pos.get(m.id)], [27, false, [m.x0, m.y0]]);
  // Revide: o monstro persegue e mata; cinco segundos depois o personagem volta à praça com a vida cheia.
  log.length = 0; Object.assign(P, { x: m.x + 3, y: m.y, hp: 6 }); m.attack = { ...m.attack, rate: 9999 }; Object.assign(m, { prey: P, count: 30, next: 0 }); /* com o alvo já escolhido: antes disso ele pode sair passeando */ await until(() => log.some(l => l.t === 15 && l.id === a.id && l.by === m.id), 30000); assert.ok(P.dead); assert.equal(log.filter(l => l.t === 16).at(-1).hp, 0);
  a.ws.send(Buffer.from([1, P.x + 1, P.y])); hit(m); await wait(200); assert.ok(P.dead && !P.path.length); m.next = Infinity; await until(() => !P.dead, 7000); assert.equal(P.hp, 110); near(P.x, 130, 150); near(P.y, 116, 136); await wait(50); assert.deepEqual(a.pos.get(a.id), [P.x, P.y]); assert.ok(w.attr(P.x, P.y) & 1);
  // Da área segura não se ataca nem se é atacado.
  log.length = 0; Object.assign(m, { x: P.x, y: P.y, hp: 30 }); P.seen.add(m.id); hit(m); m.next = 0; m.prey = P; m.count = 30; await wait(300); assert.deepEqual([log.length, m.prey, m.hp], [0, null, 30]);
  Object.assign(P, { x: was.x, y: was.y, path: [], prey: null }); a.pos.set(a.id, [P.x, P.y]); c.items = was.items; Object.assign(m, { x: m.x0, y: m.y0 }); for (const o of M) o.next = Date.now(); }

// Itens no chão e poções: sorteio, dono, prazo, espaço, recusas de largar, atalhos e recuperação aos poucos.
{ const D = s.drops, id = (g, i) => g * 512 + i, P = [...s.players.values()].find(p => p.id === a.id), c = P.char, was = { items: c.items, zen: c.zen }, other = [...s.players.values()].find(p => p.id === b.id), out = []; a.ws.on('message', d => { if (d[0] === 13 || d[0] === 17) out.push([d[0], d.readUInt32LE(1), d.toString('utf8', 5)]); if (d[0] === 18) out.push([18, d.readUInt32LE(1), d[5]]); });
  let zen = 0, things = 0; for (let i = 0; i < 4000; i++) for (const o of D.fall({ level: 21 }, { type: 258, level: 4 }, 40)) if (o.zen) { zen++; assert.equal(o.zen, 20 * JSON.parse(fs.readFileSync(new URL('../server/precos.json', import.meta.url), 'utf8')).zen); } else { things++; assert.ok(s.items.defs.has(o.it.id) && o.it.dur >= 0); } assert.ok(zen >= 4000 && zen < 4060, 'zen em toda morte ' + zen); assert.ok(things > 3500 && things <= 4000, 'um item por monstro ' + things);
  for (let i = 0; i < 300; i++) { assert.ok(D.fall({ level: 21 }, { type: 258, level: 4 }, 1).every(o => o.it)); }
  const ask = async (...q) => { out.length = 0; a.ws.send(Buffer.from(q)); await wait(80); return out.map(o => o[0]).join(); }, grab = l => { const q = Buffer.alloc(4); q.writeUInt32LE(l.id); return ask(10, ...q); }, apple = (dur = 1) => ({ id: id(14, 0), lv: 0, dur, opt: 0 });
  Object.assign(other, { x: P.x, y: P.y }); c.items = {}; c.zen = 0; let l = s.toss(P.x + 1, P.y, { zen: 77 }); await wait(30); assert.equal(JSON.parse(out.find(o => o[0] === 17)[2]).zen, 77); await grab(l); assert.equal(c.zen, 77); assert.ok(out.some(o => o[0] === 18 && o[2] === 1)); await grab(l); assert.equal(c.zen, 77);
  l = s.toss(P.x, P.y, { it: apple() }, other.char); await grab(l); assert.deepEqual(c.items, {}); assert.ok(s.loots.has(l.id)); l.free = 0; await grab(l); assert.equal(c.items[12].id, id(14, 0)); // dono por dez segundos
  l = s.toss(P.x, P.y, { it: { id: 15, lv: 0, dur: 20, opt: 0 } }); const full = c.items; c.items = Object.fromEntries(Array.from({ length: 64 }, (_, i) => [12 + i, apple()])); await grab(l); assert.ok(s.loots.has(l.id)); c.items = full; l.until = 0; await wait(80); assert.ok(!s.loots.has(l.id)); // sem espaço fica; no prazo some
  assert.equal(await ask(11, 12, P.x, P.y), '17'); assert.deepEqual(c.items, {}); l = [...s.loots.values()].at(-1); assert.equal(l.owner, null); await grab(l);
  for (const it of [{ id: id(14, 13) }, { id: 1, exc: 1 }, { id: 1, lv: 15 }, { id: id(12, 1) }]) { c.items[20] = { lv: 0, dur: 1, opt: 0, ...it }; assert.equal(await ask(11, 20, P.x, P.y), '13', JSON.stringify(it)); assert.ok(c.items[20]); } delete c.items[20];
  const T = { life: 1000, mana: 500, sd: 400 }, q = () => ({ hp: 100, mp: 0, sd: 0, fill: {}, drank: {} }); let o = q(); assert.ok(D.drink(o, apple(), T, 1000)); assert.equal(o.hp, 100 + s.items.defs.get(id(14, 0)).value * 10 + 100); assert.equal(D.drink(o, apple(), T, 1050), false);
  o = q(); D.drink(o, { id: id(14, 3), lv: 0 }, T, 1000); assert.equal(o.hp, 100); const all = s.items.defs.get(id(14, 3)).value * 10 + 400; D.soak(o, T); assert.equal(o.hp, 100 + Math.trunc(all * .34)); D.soak(o, T); D.soak(o, T); assert.equal(o.hp, 100 + all); assert.equal(D.soak(o, T), false);
  o = q(); D.drink(o, { id: id(14, 4), lv: 0 }, T, 1000); assert.equal(o.mp, s.items.defs.get(id(14, 4)).value * 10 + 100); D.drink(o, { id: id(14, 35), lv: 0 }, T, 1000); D.soak(o, T); D.soak(o, T); assert.equal(o.sd, 100);
  c.items = { 12: apple(2) }; P.hp = 10; await ask(12, 12); assert.equal(c.items[12].dur, 1); assert.ok(P.hp > 10); await wait(120); await ask(12, 12); assert.deepEqual(c.items, {}); await ask(13, 1, 0, 28, 0); assert.deepEqual(c.keys, [null, [id(14, 0), 0], null, null]);
  P.hp = c.life; Object.assign(c, was); for (const l of s.loots.values()) l.until = 0; await wait(80); }

// Ficha do personagem: itens iguais no cliente e no servidor, pontos, bônus por classe, poder de combate e mensagens.
{ const it = compare(); assert.ok(it.both > 4700); assert.deepEqual(it.diff.filter(d => d.combat), [], 'item.bmd e ItemList.xml discordam');
  const B = s.combat, P = [...s.players.values()].find(p => p.id === a.id), c = P.char, was = { ...c }, own = { hp: P.hp, mp: P.mp, sd: P.sd, dead: P.dead }, out = [], on = d => out.push(Buffer.from(d)); a.ws.on('message', on); const ask = async (...q) => { out.length = 0; a.ws.send(Buffer.from(q)); await wait(80); return out.filter(d => d[0] === 21).map(d => JSON.parse(d.toString('utf8', 5))); };
  const dk = o => ({ cls: 1, level: 400, str: 100, agi: 100, vit: 100, ene: 100, cmd: 0, life: 500, mana: 100, items: {}, ...o });
  // StatSpecialize.xml, Dark Knight: 10% com 1500, 30% com 2000 e 45% com 3000; no meio, em linha reta.
  for (const [v, pct] of [[750, .05], [1500, .1], [1750, .2], [2000, .3], [3000, .45], [9000, .45]]) { const x = B.stats(dk({ str: v })), base = [x.hands[0][0] - x.special[1][0], x.hands[0][1] - x.special[1][1]]; x.special[1].forEach((n, i) => assert.ok(Math.abs(n - base[i] * pct) <= 1, `força ${v}: ${n} de ${base[i]}`)); }
  const bare = B.stats(dk({ str: 1000, agi: 1000 })), armed = B.stats(dk({ str: 1000, agi: 1000, items: { 0: { id: 19, lv: 0, dur: 50, opt: 0 } } })); assert.ok(armed.power > bare.power && armed.bonus > bare.bonus); assert.equal(s.items.defs.get(19).might, 38);
  const C0 = dk({ str: 1000, agi: 1000 }), top = Math.max(...Array.from({ length: 400 }, () => B.strike(C0, bare, { level: 1, defense: 0, block: 0, absorb: 0 }).dmg)); assert.ok(top > bare.attack[1] && top <= bare.attack[1] + bare.bonus, `golpe ${top}`);
  // Pontos.
  const t = dk({ points: 2 }); assert.equal(B.raise(t, 0), ''); assert.equal(t.str, 101); assert.equal(B.raise(t, 2), ''); assert.deepEqual([t.vit, t.life, t.points], [101, 500 + 3, 0]); assert.match(B.raise(t, 0), /pontos/); t.points = 1; assert.match(B.raise(t, 4), /inválido/); assert.match(B.raise(t, 9), /inválido/); t.str = 62000; assert.match(B.raise(t, 0), /máximo/); assert.equal(t.points, 1); assert.equal(B.raise({ ...t, cls: 4 }, 4), '');
  // Mensagens: só chega com a janela aberta, e cada ponto passa pelo servidor.
  Object.assign(c, { cls: 1, points: 3, items: {} }); P.dead = 0; P.hp = c.life; assert.equal((await ask(16, 0)).length, 0); let r = await ask(16, 1); assert.equal(r.length, 1); assert.equal(r[0].points, 3); assert.deepEqual(r[0].values[8], [c.str]); const str = c.str, life = c.life;
  r = await ask(17, 0); assert.equal(c.str, str + 1); assert.equal(r.at(-1).points, 2); assert.equal(r.at(-1).who.str, str + 1); await ask(17, 2); assert.equal(c.life, life + 3); await ask(17, 4); assert.equal(c.points, 1); assert.ok(out.some(d => d[0] === 13)); await ask(17, 3); await ask(17, 3); assert.equal(c.points, 0); P.dead = 1; c.points = 1; await ask(17, 0); assert.equal(c.points, 1); P.dead = 0;
  await ask(16, 0); assert.equal((await ask(17, 0)).length, 1); a.ws.off('message', on); Object.keys(c).forEach(k => k in was || delete c[k]); Object.assign(c, was); Object.assign(P, own); }

// Magias: contas do servidor, aprendizado, gasto, distância, área, ajuda, lugares da barra e recuperação.
{ const K = s.skills, id = (g, i) => g * 512 + i, P = [...s.players.values()].find(p => p.id === a.id), c = P.char, was = { ...c }, own = { x: P.x, y: P.y, hp: P.hp, mp: P.mp, ag: P.ag }, out = []; a.ws.on('message', d => out.push(Buffer.from(d))); const got = t => out.filter(d => d[0] === t), until = async (f, ms) => { const end = Date.now() + ms; while (!f()) { assert.ok(Date.now() < end, String(f)); await wait(30); } };
  Object.assign(c, { cls: 0, level: 200, str: 100, agi: 100, vit: 100, ene: 800, life: 900, mana: 2000, items: {}, skills: [], spells: undefined });
  const fire = K.defs.get(4), S0 = s.combat.stats(c), [[lo, hi]] = K.range(fire, c, S0); assert.deepEqual(S0.spell, [Math.trunc(800 / 9) + S0.special[9][0], Math.trunc(800 / 4) + S0.special[9][1]]); assert.deepEqual([lo, hi], [S0.spell[0] + 8 + 26, S0.spell[1] + 12 + 39]); // dano da magia, uma vez e meia no máximo, e energia/30
  const staff = [...s.items.defs.values()].find(d => d.kb === 12 && d.pow && K.range(fire, { ...c, level: 400, str: 2000, agi: 2000, ene: 800, items: { 0: { id: d.id, lv: 0, dur: 50, opt: 0 } } }, S0)[0][0] > lo); assert.ok(staff, 'cajado aumenta o dano mágico');
  assert.deepEqual(K.known(c), [17]); assert.equal(K.known({ ...c, cls: 1 }).length, 0); assert.deepEqual(K.known({ ...c, cls: 4 }), [60]);
  // Aprender com o pergaminho.
  const use = async (it) => { out.length = 0; c.items[12] = { lv: 0, dur: 1, opt: 0, ...it }; a.ws.send(Buffer.from([12, 12])); await wait(120); return got(13).map(d => d.toString('utf8', 5)).join(); };
  assert.match(await use({ id: id(15, 3) }), /aprendeu/); assert.equal(c.items[12], undefined); assert.deepEqual(c.skills, [4]); assert.equal(JSON.parse(got(20)[0].toString('utf8', 5)).skills.length, 2); assert.match(await use({ id: id(15, 3) }), /já conhece/); assert.ok(c.items[12]);
  c.ene = 100; assert.match(await use({ id: id(15, 9) }), /Energia/); c.ene = 800; assert.match(await use({ id: id(12, 7) }), /classe/); delete c.items[12];
  c.skills = [4, 9, 1]; const foes = M.filter(m => m.foe), m = foes[0]; for (const o of M) { o.next = Infinity; o.prey = null; } m.attack = { ...m.attack, block: 1, defense: 0 };
  const cast = (n, t, x, y) => { const q = Buffer.alloc(9); q[0] = 14; q.writeUInt16LE(n, 1); q.writeUInt32LE(t?.id ?? 0, 3); q[7] = x ?? t.x; q[8] = y ?? t.y; out.length = 0; P.ready = 0; a.ws.send(q); };
  const reset = o => Object.assign(o, { hp: 5000, max: 5000, dead: false, gone: false, x: m.x0, y: m.y0 }); let free = null; for (let r = 3; r < 6 && !free; r++) for (const [dx, dy] of [[r, 0], [-r, 0], [0, r], [0, -r]]) if (Array.from({ length: r }, (_, k) => w.attr(m.x0 + Math.sign(dx) * (k + 1), m.y0 + Math.sign(dy) * (k + 1))).every(v => !(v & 13))) { free = [m.x0 + dx, m.y0 + dy]; break; } assert.ok(free);
  reset(m); Object.assign(P, { x: free[0], y: free[1], path: [], prey: null, mp: 100, ag: 0, hp: 900, dead: false, beat: 0 }); await wait(100); P.seen.add(m.id);
  cast(4, m); await wait(80); assert.equal(got(19).length, 1, `sem resposta: herói ${P.x},${P.y} alvo ${m.x},${m.y} caminho ${P.path.length} meta ${JSON.stringify(P.goal)} avisos ${got(13).map(d => d.toString('utf8', 5))}`); const e = got(19)[0]; assert.deepEqual([e.readUInt32LE(1), e.readUInt16LE(5), e.readUInt32LE(7), e[11], e[12]], [a.id, 4, m.id, m.x, m.y]); assert.ok(P.mp < 100); assert.equal(m.hp, 5000); await wait(400); const h = got(14)[0]; assert.ok(h[9] & 32); assert.equal(m.hp, 5000 - h.readInt32LE(10));
  cast(5, m); await wait(80); assert.equal(got(19).length, 0); P.mp = 1; cast(4, m); await wait(80); assert.equal(got(19).length, 0); assert.match(got(13)[0].toString('utf8', 5), /Mana/); // desconhecida; sem mana
  // Área: atinge cinco no máximo, e só quem está no raio.
  const crowd = foes.slice(0, 7); for (const o of crowd) reset(o); const farm = foes[7]; Object.assign(farm, { hp: 5000, max: 5000, x: P.x + 9, y: P.y }); P.mp = 500; cast(9, null, P.x + 1, P.y); await wait(450); assert.equal(got(19).length, 1); assert.equal(new Set(got(14).map(d => d.readUInt32LE(5))).size, 5); assert.equal(farm.hp, 5000);
  assert.ok(K.targets(K.defs.get(8), { x: 0, y: 0 }, { x: 5, y: 0 }, null, [{ x: 3, y: 0 }, { x: -3, y: 0 }, { x: 3, y: 4 }]).length === 1); // à frente
  // Longe: anda até o alcance.
  let way = null; for (let r = 11; r > 7 && !way; r--) for (const [dx, dy] of [[r, 0], [-r, 0], [0, r], [0, -r]]) { const p = findPath(w, m.x0 + dx, m.y0 + dy, free[0], free[1]); if (p?.length && p.length < 20) { way = [m.x0 + dx, m.y0 + dy]; break; } } if (way) { Object.assign(P, { x: way[0], y: way[1], path: [] }); await wait(100); P.seen.add(m.id); cast(4, m); await until(() => got(19).length, 9000); assert.ok(Math.hypot(P.x - m.x, P.y - m.y) < 7); }
  // Ajuda da elfa: cura e defesa por 60 segundos.
  Object.assign(c, { cls: 2, skills: [26, 27, 28] }); Object.assign(P, { hp: 10, mp: 500, path: [], prey: null }); cast(26, null, P.x, P.y); await wait(100); assert.ok(P.hp >= 10 + 165); cast(27, null, P.x, P.y); await wait(100); assert.equal(P.buffs[2].power, 102); assert.ok(P.buffs[2].until > Date.now() + 58000); s.buffs.clear(P);
  // Lugares da barra: cada magia ocupa um só, e só entra a que se conhece.
  const slot = (i, n) => a.ws.send(Buffer.from([15, i, n & 255, n >> 8])); slot(0, 26); slot(3, 27); slot(4, 26); slot(5, 9); await wait(80); assert.deepEqual(c.spells, [0, 0, 0, 27, 26, 0, 0, 0, 0, 0]);
  assert.deepEqual(K.refill({ cls: 0 }, { mana: 1000, ag: 100 }, false), { mp: 37, ag: 5 }); assert.deepEqual(K.refill({ cls: 1 }, { mana: 1000, ag: 100 }, true), { mp: 37, ag: 10 });
  for (const k of Object.keys(c)) delete c[k]; Object.assign(c, was); Object.assign(P, own, { path: [], prey: null }); a.pos.set(a.id, [P.x, P.y]); for (const o of crowd.concat(farm)) Object.assign(o, { x: o.x0, y: o.y0 }); for (const o of M) o.next = Date.now(); for (const l of s.loots.values()) l.until = 0; await wait(100); }

const bad = await connect(); bad.ws.send(Buffer.from([9])); await wait(50); assert.equal(bad.closed, 1003);
const flood = await connect(); for (let i = 0; i < 60; i++) flood.ws.send(Buffer.from([1, ...blocked])); await wait(80); assert.equal(flood.closed, 1008);
for (const p of ['/assets/..%2f..%2f..%2fAGENTS.md', '/..%2fpackage.json']) assert.notEqual((await fetch(`http://127.0.0.1:${s.port}${p}`)).status, 200);
const last = a.pos.get(a.id); a.ws.close(); await wait(50); assert.ok(!b.pos.has(a.id));
const back = await call('enter', { name: a.t.name }, a.t.c); assert.equal(back.items[0].name, 'Short Sword'); assert.deepEqual([back.zen, back.ruud], [1000, 100]);
const again = await connect({ ...a.t, kept: true, ticket: back.ticket }); assert.deepEqual(again.pos.get(again.id), last); // volta para onde saiu
{ // Duas espadas nas costas: a segunda fica junto do corpo, cruzada com a primeira.
  const { onBack } = await import('../web/outfit.js'); for (const n of [1, 3, 5, 16, 20, 128, 131, 135]) { const a = onBack(n, 1, false), b = onBack(n, 1, true), far = Math.hypot(a[3] - b[3], a[7] - b[7], a[11] - b[11]); assert.ok(far < 60, n + ': ' + far); } }
console.log(`servidor ok: contas, 16 classes e regras de criação; ${mine(a).length} passos sincronizados, destino bloqueado recusado, excesso e mensagem invalida desconectados; conversa, nomes e valores do HUD; itens e regras de lugar; lojas, preços, compra e venda; combate, experiência, morte e volta; itens no chão e poções; magias`);
s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(0);
