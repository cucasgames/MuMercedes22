// Cartas do caos: Chaos Card Master em Lorencia, uma carta por vez, sorteio pelo arquivo do servidor. Fontes: CashLotterySystem.cpp, ChaosBox.cpp, ChaosCards/*.xml.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { start } from '../server/server.mjs'; import { CARD_MASTER } from '../server/lottery.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-cartas-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), { items } = s, L = s.chaos.lottery, id = (g, i) => g * 512 + i;
try {
  assert.equal(L.cards.size, 4); assert.ok([92, 93, 95].every(i => L.cards.has(id(14, i)))); const seen = new Set(); let none = 0;
  for (let i = 0; i < 4000; i++) { const it = L.draw(id(14, 92)); if (!it) { none++; continue; } assert.ok(items.defs.has(it.id)); assert.ok(it.lv >= 0 && it.lv <= 15 && it.opt <= 7); seen.add(it.id); } assert.ok(seen.size > 20, 'variedade: ' + seen.size); assert.equal(L.draw(id(14, 13)), null);
  const said = [], p = { id: 1, name: 'Carta', ws: { send() {}, readyState: 1 }, account: { name: 'x' }, char: { cls: 1, level: 400, zen: 0, items: { 12: { id: id(14, 92), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }, 13: { id: id(14, 93), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }, 14: { id: id(14, 13), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 } } } };
  const q = at => s.chaos.match(p, at); p.box = { type: 256 + CARD_MASTER }; assert.match(q([]).why, /Coloque a carta/); assert.match(q([14]).why, /Só|só/); assert.match(q([12, 13]).why, /uma carta/); let r; for (let i = 0; i < 50 && !(r = q([12])).r; i++); assert.deepEqual([r.rate, r.zen], [100, 0]); assert.ok(r.r.out().id); // sem zen nenhum
  p.box = { type: 256 + 238 }; assert.ok(q([12]).why, 'no Goblin a carta não vira nada'); console.log(`cartas do caos: ok (${seen.size} itens, ${none} sorteios vazios)`); void said;
} finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); }
