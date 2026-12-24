// Season Pass: calendário, missões, experiência, prêmios, bilhetes, loja de pontos, bônus e chifres. Fontes: SeasonPass.cpp e Events/SeasonPass.xml.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { start } from '../server/server.mjs'; import { M, PASS_TICKET, loadSeason, tally } from '../server/season.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-passe-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), { items } = s, id = (g, i) => g * 512 + i;
let clock = new Date(2026, 11, 24, 12).getTime(), vip = false, full = false, dice = 0; const told = [], sent = [], box = [];
const T = loadSeason('../MuServer/Data', { items, now: () => clock, roll: () => dice, vip: () => vip, tell: (p, t) => told.push(t), send: (p, o) => sent.push(o), save() {}, fresh() {}, prize: (p, type, its) => { if (full) return false; box.push({ type, its }); return true; } });
const p = { id: 1, name: 'Passe', zone: { n: 113 }, char: { cls: 1, level: 400, zen: 0, items: {} } }, c = p.char, DAY = 864e5;
try {
  // ---- calendário: o do servidor, depois o do cliente; entre temporadas nada conta
  const on = (...a) => T.current(new Date(...a).getTime())?.id; assert.deepEqual([on(2026, 10, 20), on(2026, 10, 2), on(2026, 11, 3, 8, 29), on(2026, 11, 3, 8, 30), on(2027, 0, 3), on(2027, 0, 8), on(2028, 1, 4)], [43, undefined, 43, 1, undefined, 2, undefined]);
  tally(p, M.kill); assert.equal(c.pass, undefined); T.enter(p); // antes de entrar não conta
  // ---- missões: 1700 monstros valem 5 e repetem 7 vezes; o excesso se perde
  tally(p, M.kill, 1699); assert.deepEqual(c.pass.m[1], [1699, 0]); tally(p, M.kill, 10); assert.deepEqual([c.pass.m[1], c.pass.exp, c.pass.gain], [[0, 1], 5, 5]); for (let i = 0; i < 9; i++) tally(p, M.kill, 1700); assert.deepEqual([c.pass.m[1], c.pass.exp], [[0, 7], 35]);
  tally(p, M.mage); tally(p, M.mage); assert.equal(c.pass.exp, 85); tally(p, M.boss, 1e6); tally(p, M.repair, 5); assert.equal(c.pass.exp, 102); assert.equal(T.level(102), 1); assert.match(told.at(-1), /missão/); assert.ok(told.some(t => /nível 1/.test(t)));
  clock += DAY; tally(p, M.mage); assert.deepEqual([c.pass.exp, c.pass.gain, Object.keys(c.pass.m).length], [152, 50, 1]); // dia novo
  // ---- prêmios
  assert.match(T.claim(p, 1, 1), /Gold/); assert.match(T.claim(p, 0, 2), /nível/); assert.equal(T.claim(p, 0, 1), ''); assert.match(T.claim(p, 0, 1), /já foi/); assert.deepEqual(T.sum(c), { life: 30 }); assert.equal(box.length, 0);
  vip = true; assert.equal(T.typeOf(p), 1); assert.match(T.card(p, id(20, 123)), /já tem/); assert.equal(T.card(p, id(20, 124)), ''); vip = false; assert.match(T.card(p, id(20, 124)), /antes o Passe Gold/); assert.equal(T.grant(p, id(20, 123)), ''); assert.equal(T.grant(p, id(20, 124)), ''); assert.equal(T.typeOf(p), 2);
  // ---- bilhetes
  T.grant(p, PASS_TICKET, 25); assert.match(T.spend(p, 26, false), /bilhetes suficientes/); assert.equal(T.spend(p, 1, false), ''); assert.deepEqual([c.pass.exp, c.pass.tickets, c.pass.gain], [452, 24, 50]); assert.equal(T.spend(p, 20, false), ''); assert.equal(c.pass.exp, 6000); assert.match(T.spend(p, 1, false), /máximo/);
  full = true; assert.match(T.claim(p, 2, 20), /Gremory/); assert.equal(c.pass.got[2], 0); full = false; assert.equal(T.claim(p, 2, 20), ''); assert.equal(box[0].type, 24); assert.equal(box[0].its.length, 2 + 9 + 3); assert.ok(box[0].its.every(i => items.defs.has(i.id) && i.dur > 0)); // nível 1: 12 e 13; nove de Bless of Light; nível 20: 6, 8 e 11
  assert.equal(T.claim(p, 1, 20), ''); assert.equal(T.claim(p, 0, 20), ''); assert.deepEqual([T.sum(c).life, T.more(p), T.tempest(c), T.value(c, 414), T.value(c, 415)], [300, 50, 20, 10, 100]);
  // ---- loja de pontos
  assert.match(T.buy(p, 12), /pontos/); assert.match(T.spend(p, 0, true), /quantos/); assert.equal(T.spend(p, 4, true), ''); assert.deepEqual([c.pass.points, c.pass.tickets], [8, 0]); c.pass.points = 130; assert.equal(T.buy(p, 11), ''); assert.deepEqual([box.at(-1).its[0].id, box.at(-1).its[0].dur, c.pass.points], [id(14, 471), 10, 30]); assert.equal(T.buy(p, 12), ''); assert.equal(c.pass.points, 0); assert.match(T.buy(p, 99), /venda/);
  // ---- cristais: 110 em 100000 no mapa 113, até 100 por dia
  const m = { type: 256 + 1 }; dice = 110; assert.equal(T.slain(p, m), null); dice = 0; for (let i = 0; i < 100; i++) assert.equal(T.slain(p, m).it.id, id(20, 126)); assert.equal(T.slain(p, m), null); clock += DAY; assert.ok(T.slain(p, m)); p.zone.n = 0; assert.equal(T.slain(p, m), null);
  // ---- temporada nova: tudo de novo, menos bilhetes e pontos
  c.pass.tickets = 3; c.pass.points = 7; clock = new Date(2027, 0, 10).getTime(); assert.equal(T.sum(c), null); T.view(p); assert.deepEqual([sent.at(-1).exp, sent.at(-1).type, sent.at(-1).got, sent.at(-1).tickets, sent.at(-1).points], [0, 0, [0, 0, 0], 3, 7]);
  clock = new Date(2027, 0, 3).getTime(); T.view(p); assert.equal(sent.at(-1).off, true); assert.equal(T.message(p, { k: 'passar' }), false); assert.equal(T.message(p, { k: 'passget', t: 'x' }), true);
  // ---- a loja do jogo vende bilhete e carta do caos
  assert.ok(s.cash.sales.filter(o => o.parts.some(k => k.Type === 5 || k.Type === 6)).every(o => o.ok)); console.log('passe da temporada: ok');
} finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); }
