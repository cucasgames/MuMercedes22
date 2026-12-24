// Mineração no servidor: estágios, falha, prêmios, recusas, afastar-se e conserto da picareta.
// Fontes: MineSystem.cpp e MiningSystem.xml.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { loadMining } from '../server/mining.mjs'; import { isBag } from '../web/rules.js';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-mina-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, { items } = s, BLESS = id(14, 13), PICK = id(0, 41);
const got = [], told = [], loud = [], later = [], players = new Map(); let luck = 0, next = 1;
const M = loadMining('../MuServer/Data', { items, players, tell: (p, t) => told.push(t), all: t => loud.push(t), send: (p, o) => got.push(o), purse() {}, save() {}, later: (ms, f) => { later.push({ ms, f }); return 0; }, near: () => true, nextId: () => next++, mapName: () => 'Lost Tower', halt() {}, march: () => true, roll: () => luck });
const it = (i, dur = 1, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur, ...more }), run = () => { const l = later.splice(0); for (const e of l) e.f(); }, bless = c => Object.entries(c.items).filter(([k, o]) => isBag(+k) && o.id === BLESS).reduce((t, [, o]) => t + o.dur, 0);
const who = (n, o) => { const p = { id: n, name: 'Mina' + n, zone: { n: o.map }, x: o.x, y: o.y, seen: new Set(), char: { cls: 0, level: 400, items: { 0: it(PICK, 255) } } }; players.set(n, p); return p; };
try {
  // ---- tabela do servidor
  assert.deepEqual([...M.kinds.keys()], [605, 606, 607]); assert.deepEqual([...M.kinds.values()].map(k => k.cost), [2, 4, 8]); assert.deepEqual([...new Set(M.holes.map(o => o.map))].sort((a, b) => a - b), [4, 8, 33, 56, 57, 123]);
  assert.deepEqual([605, 606, 607].map(t => [1, 2, 3, 4, 5].map(n => M.common.get(`${t}:${n}`).n)), [[1, 3, 7, 16, 33], [2, 6, 15, 34, 67], [4, 12, 29, 65, 125]]);
  for (const l of [M.common, M.pandora]) for (const [k, e] of l) assert.equal(e.l.reduce((a, x) => a + x.dur, 0), e.n, k); // o que se entrega soma o que se anuncia

  // ---- dois acertos e parar: leva o prêmio do segundo estágio, o buraco some e volta em 10 segundos
  const o = M.holes.find(h => h.t === 605), p = who(900, o), c = p.char; const hit = () => { luck = 460000; M.dig(p, o); luck = 999999; };
  M.arrive(p); assert.equal(got.at(-1).l.length, M.of(o.map).length); hit(); assert.equal(o.stage, 1); assert.equal(c.items[0].dur, 253); assert.equal(got.at(-1).k, 'dig'); M.dig(p, o); assert.equal(o.stage, 1, 'não minera no meio do golpe'); run(); assert.deepEqual([got.at(-1).r, got.at(-1).n], [0, 1]);
  hit(); run(); assert.equal(got.at(-1).n, 3); M.message(p, { k: 'minestop' }); assert.equal(bless(c), 3); assert.equal(o.up, false); assert.equal(later[0].ms, 10000); o.until = 0; run(); assert.equal(o.up, true);
  // ---- falhar perde tudo; sair do jogo depois da falha não dá nada
  hit(); run(); luck = 999999; M.dig(p, o); M.settle(p); assert.equal(bless(c), 3); o.until = 0; run(); hit(); run(); M.dig(p, o); run(); assert.equal(bless(c), 3); assert.equal(o.up, false); assert.ok(got.some(d => d.k === 'dug' && d.r === 2)); o.until = 0; run();
  // ---- mudar de mapa ou afastar-se no meio leva o do estágio
  hit(); run(); p.x += 4; M.step(p); assert.equal(bless(c), 4); p.x -= 4; o.until = 0; run();
  // ---- quinto estágio: prêmio na hora, com fogos; o prêmio raro vai para todos
  for (const k of Object.keys(c.items)) if (+k) delete c.items[k]; for (let i = 0; i < 5; i++) { hit(); run(); } assert.equal(bless(c), 33); assert.ok(got.some(d => d.k === 'rocket')); assert.equal(loud.length, 0); assert.equal(M.mine(p), null); o.until = 0; run();
  for (const k of Object.keys(c.items)) if (+k) delete c.items[k]; for (let i = 0; i < 5; i++) { luck = 1; M.dig(p, o); run(); } assert.equal(bless(c), 100); assert.match(loud[0], /Mina900 conseguiu .*\(100\) no mapa Lost Tower/); o.until = 0; run();

  // ---- recusas
  const no = re => { told.length = 0; const d = c.items[0]?.dur; luck = 0; M.dig(p, o); assert.match(told[0] ?? '', re); assert.equal(o.who, null); assert.equal(c.items[0]?.dur, d); };
  const pick = c.items[0]; delete c.items[0]; no(/Equipe/); c.items[0] = pick; p.trade = {}; no(/troca/); delete p.trade; p.stall = true; no(/loja pessoal/); delete p.stall; pick.dur = 1; no(/durabilidade/); pick.dur = 200;
  const ring = [...items.defs.values()].find(d => d.kb === 33); c.items[10] = it(ring.id, 255); no(/transformação/); delete c.items[10]; const big = [...items.defs.values()].find(d => d.w === 2 && d.h === 4); for (const k of Object.keys(c.items)) if (+k) delete c.items[k]; for (let i = 0; i < 4; i++) items.put(c, it(big.id)); assert.equal(M.room(c), 32); no(/40 casas/); for (const k of Object.keys(c.items)) if (+k) delete c.items[k];
  const q = who(901, o); luck = 0; M.dig(q, o); told.length = 0; M.dig(p, o); assert.match(told[0], /Outro jogador/); run(); M.settle(q); o.until = 0; run();
  const two = M.of(o.map).find(h => h !== o && h.t === 605); luck = 1; M.dig(p, o); run(); told.length = 0; p.x = two.x; p.y = two.y; M.dig(p, two); assert.match(told[0], /outro lugar/); M.settle(p);
  // ---- conserto: +4 por Bless, sem passar de 255
  pick.dur = 250; c.items[12] = it(BLESS, 2); assert.equal(M.mend(p, 12, 0), ''); assert.equal(pick.dur, 254); assert.equal(c.items[12].dur, 1); assert.match(M.mend(p, 12, 0), /não precisa/); assert.equal(M.mend(p, 12, 13), null);
  // ---- mochila cheia na hora do prêmio: guarda e entrega no próximo login
  luck = 1; p.x = two.x; p.y = two.y; two.until = 0; two.up = true; M.dig(p, two); run(); for (let i = 0; i < 12; i++) items.put(c, it(big.id)); while (items.put(c, it(id(14, 0))) >= 0); M.settle(p); assert.equal(c.dug.length, 1); for (const k of Object.keys(c.items)) if (+k) delete c.items[k]; M.greet(p); assert.equal(c.dug, undefined); assert.equal(bless(c), 1);
  console.log('mineração: ok');
} finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); }
