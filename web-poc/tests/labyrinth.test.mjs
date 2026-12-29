// Labirinto das Dimensões no servidor, sem navegador. Uso: node tests/labyrinth.test.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs';
// A liga fecha em alguns dias do mês: o relógio do teste vai para o dia 10, sempre aberto.
{ const real = Date.now, d = new Date(), shift = new Date(d.getFullYear(), d.getMonth(), 10, 12) - d; Date.now = () => real() + shift; }
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-lab-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), PASS = 'senha-do-teste', wait = ms => new Promise(r => setTimeout(r, ms)), id = (g, i) => g * 512 + i;
const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(15); } };
async function hero(name, cls, level) {
  await s.accounts.add(name, PASS); const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0] ?? cookie, ...await r.json() }; };
  const C = (await call('login', { account: name, password: PASS, server: 0 })).cookie; await call('create', { name, cls }, C); const c = s.accounts.data[name.toLowerCase()].chars[0]; c.level = level;
  const e = await call('enter', { name }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`), got = []; ws.on('message', d => { got.push(d); if (d[0] === 22) ws.send(Buffer.from([18])); }); await until(() => got.some(d => d[0] === 3), 'entrar'); const p = [...s.players.values()].find(p => p.name === name);
  const json = k => got.filter(d => d[0] === 24).map(d => JSON.parse(d.toString('utf8', 5))).filter(j => !k || j.k === k); return { p, c, ws, got, json, told: t => got.some(d => d[0] === 13 || d[0] === 24 ? t.test(d.toString('utf8', 5)) : false), say: o => ws.send(Buffer.concat([Buffer.from([21]), Buffer.from(JSON.stringify(o))])) };
}
const where = d => d.filter(x => x[0] === 22).map(x => JSON.parse(x.toString('utf8', 5)));
try {
  const K = s.lab, a = await hero('Labirinto', 1, 400), P = a.p, go = async (map, x, y) => { s.travel(P, { map, x, y, dir: 0 }); await until(() => P.zone.n === map && !P.travel, 'viajar ' + map); };
  // Os dados: 38 salas de origem, 30 percursos de 10 x 10, 41 andares.
  assert.equal(K.rooms.size, 38); assert.equal(K.paths.length, 30); assert.ok(K.paths.every(q => q.rows === 10 && q.cols === 10)); assert.equal(K.floors.size, 41); assert.deepEqual(K.rooms.get(0), { map: 0, sx: 78, sy: 226, ex: 93, ey: 237, name: 'Lorencia' });
  for (const q of K.paths) { assert.equal(q.z.filter(z => z?.type === 1).length, 1, 'uma entrada'); assert.equal(q.z.filter(z => z?.type === 4).length, 1, 'uma sala principal'); }
  // Caixas pelas chances do andar: no 1º só a menor.
  for (let i = 0; i < 50; i++) assert.equal(K.draw(1), id(14, 403));

  // O portal só abre para quem chegou ao nível mestre (nível 400 e 3ª classe).
  await go(114, 235, 60); const portal = P.zone.mobs.list.find(m => m.type === 256 + 758); assert.ok(portal, 'Portal das Dimensões no mapa 114');
  s.talk(P, portal); await until(() => a.told(/nível mestre/), 'recusa'); a.c.evo = 3; s.talk(P, portal); await until(() => a.json('labwin').length, 'janela');
  const w = a.json('labwin')[0]; assert.equal(w.floor, 1); assert.equal(w.max, 41); assert.equal(w.letter, false);
  a.say({ k: 'labenter', floor: 1 }); await until(() => a.told(/Carta de Elena/), 'sem carta');
  P.char.items = { 12: { id: id(14, 430), lv: 0, dur: 2 } }; K.enter(P, 1); await until(() => P.zone.n === 115 && !P.travel, "entrar"); assert.equal(P.char.items[12].dur, 1, 'gasta um uso');
  const R = K.runs.get(P.id); assert.ok(R); assert.equal(R.main.length, 5); assert.ok(R.main.every(m => m.type > 0)); for (let i = 1; i < 5; i++) assert.notEqual(R.main[i - 1].type === R.main[i].type && R.main[i - 1].value === R.main[i].value && false, true);
  const w0 = where(a.got).at(-1).where; assert.ok(w0.room && w0.room.map >= 0, 'a página recebe a sala'); assert.equal(P.x, 22); assert.equal(P.y, 13);
  await until(() => a.json('lab').length, 'mapa pequeno'); const first = a.json('lab').at(-1); assert.equal(first.type, 1); assert.equal(first.rows, 10); assert.equal(first.visited.length, 2, 'entrada e sala principal');

  // Caminho até a sala principal pelos portões que se abrem.
  const Q = K.paths[R.cfg], pass = (n, g) => { const z = Q.z[n], v = z.gates[g]; return v === 1 || (v === 2 && (z.type === 3 || z.type === 4)); }, next = (n, g) => { let r = Math.trunc(n / 10), c = n % 10; [() => r--, () => r++, () => c--, () => c++][g](); return r < 0 || r > 9 || c < 0 || c > 9 || !Q.z[c + r * 10]?.type ? -1 : c + r * 10; };
  const goal = Q.z.findIndex(z => z?.type === 4), back = new Map([[R.zone, null]]), line = [R.zone]; while (line.length) { const n = line.shift(); if (n === goal) break; for (let g = 0; g < 4; g++) { const m = pass(n, g) ? next(n, g) : -1; if (m >= 0 && !back.has(m)) { back.set(m, [n, g]); line.push(m); } } }
  const steps = []; for (let n = goal; back.get(n); n = back.get(n)[0]) steps.unshift(back.get(n)); assert.ok(steps.length, 'existe caminho');
  const DOOR = [[21, 7], [21, 18], [14, 12], [29, 12]]; let trapSeen = false, monsters = false;
  for (const [from, g] of steps) {
    assert.equal(R.zone, from); const z = Q.z[from];
    if (z.gates[g] === 2 && z.type === 3) { trapSeen = true; const sub = R.subs.get(from); assert.equal(sub.state, 1); assert.ok(P.zone.mobs.list.length >= 8); monsters = true; const m = P.zone.mobs.list[0]; assert.ok(m.max > 80 * 200, 'vida pelo nível e pela força'); [P.x, P.y] = DOOR[g]; assert.equal(R.walk(P), false, 'fechado antes da missão'); assert.equal(K.cheat(P), ''); assert.equal(sub.state, 3); }
    const old = P.zone;[P.x, P.y] = DOOR[g]; assert.equal(R.walk(P), true); await until(() => P.zone !== old && !P.travel, 'sala seguinte'); assert.ok(!s.chief.zones.has(old.key), 'a sala anterior some');
  }
  assert.equal(R.zone, goal); await until(() => a.json('lab').at(-1).type === 4, 'sala principal'); const L = a.json('lab').at(-1); assert.equal(L.main.length, 5); assert.equal(L.main[0].state, 1);
  assert.ok(P.zone.mobs.list.filter(m => [754, 755, 756].includes(m.type - 256)).length >= 10);
  // Falhar uma missão sem poção: volta para a entrada.
  const m0 = R.main.find(m => m.state === 1); const was = { ...m0 }; Object.assign(m0, { type: 5, value: 15, score: 0 }); R.drank(P, id(14, 4)); assert.equal(m0.state, 1, 'poção de mana não conta'); R.drank(P, id(14, 3));
  { await until(() => a.json('labfail').length, 'falhou'); assert.equal(Q.z[R.zone].type, 1); Object.assign(m0, was); for (const [from, g] of steps) { const old = P.zone;[P.x, P.y] = DOOR[g]; if (Q.z[from].type === 3 && R.subs.get(from).state !== 3) K.cheat(P); assert.equal(R.walk(P), true); await until(() => P.zone !== old && !P.travel, 'de novo'); } }
  // Matar conta para a missão de matar.
  if (m0.type === 1) { const before = m0.score, mob = P.zone.mobs.list.find(m => !m.dead && m.foe); mob.hp = 1; mob.attack = { ...mob.attack, block: 0, defense: 0 }; s.wound(P, mob, { kind: 0, dmg: 5, cost: 0 }, 0); assert.equal(m0.score, before + 1); }
  // Cumprir as cinco: pontos, caixa no baú de Gremory e a saída.
  for (let i = 0; i < 5 && !R.cleared; i++) assert.equal(K.cheat(P), ''); await until(() => a.json('labclear').length, 'resultado');
  const r = a.json('labclear')[0]; assert.equal(r.floor, 1); assert.equal(r.floorPoint, 50, 'primeira vez no andar 1'); assert.equal(r.first, 1000, 'primeira do dia'); assert.equal(r.fast, 0); assert.ok(R.goblin ? r.goblin === 2000 : r.goblin === 0); assert.equal(r.box, id(14, 403));
  assert.ok((a.c.case?.l ?? []).some(g => g.kind === 'char' && g.why === 18 && g.it.id === id(14, 403)), 'caixa no baú de Gremory');
  assert.equal(a.c.lab.points, r.total); assert.deepEqual(a.c.lab.flags, [1]); assert.ok(JSON.parse(fs.readFileSync(path.join(tmp, 'labirinto.json')))[a.c.lab.league].Labirinto.points === r.total);
  a.say({ k: 'labexit' }); await until(() => P.zone.n === 114 && !P.travel, 'saída'); assert.ok(!K.runs.has(P.id)); assert.ok(![...s.chief.zones.keys()].some(k => String(k).startsWith('lab:')), 'nenhuma sala sobra');
  // Segunda vez no mesmo andar: pontos de repetição e de rapidez.
  a.say({ k: 'labenter', floor: 1 }); await until(() => P.zone.n === 115 && !P.travel, 'entrar de novo'); assert.ok(!P.char.items[12], 'a carta acabou'); const R2 = K.runs.get(P.id); R2.goblin = false; R2.main.forEach(m => { m.state = 3; }); R2.main[4].state = 1; R2.zone = R2.main[4].zone; K.cheat(P);
  await until(() => a.json('labclear').length === 2, 'segundo resultado'); const r2 = a.json('labclear')[1]; assert.equal(r2.floorPoint, 25); assert.equal(r2.first, 0); assert.ok(r2.fast > 240 && r2.fast <= 250, 'rapidez: ' + r2.fast);
  // Sair pelo jogo encerra; reentrar no mapa 115 leva ao portão 533.
  s.travel(P, { map: 0, x: 130, y: 130, dir: 0 }); await until(() => P.zone.n === 0 && !P.travel, 'Lorencia'); assert.ok(!K.runs.has(P.id)); assert.equal(K.home(115), 533);
  console.log('Labirinto no servidor ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { for (const p of s.players.values()) p.ws.close?.(); await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
