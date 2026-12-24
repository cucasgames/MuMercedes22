// Kundun e as Box of Kundun, sem navegador: a volta sorteada, a vida que recupera, o prêmio e as cinco caixas. Números: MonsterRegenSpanTime.xml, Common.ini [Kundun] e ItemBags.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { start } from '../server/server.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-kundun-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, H = 3600000;
try {
  const c = { name: 'Caixa', cls: 1, level: 400, evo: 1, items: {} }, z = s.zone(36), k = z.mobs.list.find(m => m.type - 256 === 275); assert.ok(k, 'o Kundun nasce no Kalima 7'); assert.equal(k.base, 5000000);
  const ground = { players: () => [], step() {}, hide() {}, show() {}, hit() {} }, now = Date.now() + 1000;
  // 500 de vida por segundo; depois de 600 segundos, mais 500 a 15.499.
  k.hp = 1000; z.mobs.tick(now, ground); assert.equal(k.hp, 1000); z.mobs.tick(now + 10000, ground); assert.equal(k.hp, 6000); z.mobs.tick(now + 611000, ground); const more = k.hp - 1000 - 611 * 500; assert.ok(more >= 500 && more < 15500, String(more)); k.hp = k.max - 10; z.mobs.tick(now + 700000, ground); assert.equal(k.hp, k.max);
  // Volta entre 18 e 24 horas depois de morrer.
  const seen = new Set(); for (let i = 0; i < 200; i++) { z.mobs.kill(k, now); seen.add((k.back - now) / H); } assert.deepEqual([...seen].sort((a, b) => a - b), [18, 19, 20, 21, 22, 23, 24]);
  // As cinco caixas: uma peça por abertura, para as 16 classes; e a do Kundun nunca fica vazia.
  for (let n = 1; n <= 5; n++) { const file = s.boxes.floor({ id: id(14, 11), lv: 7 + n }); assert.match(file, new RegExp(`Kundun_Box\\+${n}$`)); for (let cls = 0; cls < 16; cls++) for (let i = 0; i < 20; i++) { const l = s.drops.bag(file, { ...c, cls }, 0); assert.equal(l.length, 1); assert.ok(l[0].zen || s.items.view(l[0].it)); } }
  for (let i = 0; i < 200; i++) assert.ok(s.drops.bag('Monster_(275)_Kundun', c, 36).length);
  // Pentagrama de iniciante e os quatro errtels, do mesmo elemento.
  { const l = s.drops.bag('Item_(14,286,0)_Pentagram_Box', c, 0).map(o => o.it); assert.deepEqual(l.map(i => i.id), [215, 222, 232, 242, 252].map(n => id(12, n))); assert.equal(new Set(l.map(i => i.el)).size, 1); assert.deepEqual(l[0].pent, [0, 0, 0, 0, -1]); for (const e of l.slice(1)) { assert.equal(e.ert.filter(Boolean).length, 1); assert.equal(e.ert[0][1], 0); assert.ok(s.items.view(e)); } }
  console.log('Kundun e caixas: ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
