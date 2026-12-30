// Botões da mochila no servidor: expansões do inventário e do baú, dividir, juntar e desmontar.
// Fontes: protocol.cpp (14,162 / 14,163, CGOverlapItemSplitRequest, CGBundleItemInventory), user.cpp (CheckOutOfInventory) e ItemDecomposition.cpp.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs';
import { BAG, BAG_END, bagEnd, band, EXT_END, isBag, refusal, rowsOf } from '../web/rules.js';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-bolsa-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, { items, satchel, storage } = s, got = [];
const it = (g, i, dur = 1, more = {}) => ({ id: id(g, i), lv: 0, skill: 0, luck: 0, opt: 0, dur, ...more });
const who = (l = []) => { const zone = { n: 0 }, p = { id: 901, ws: { readyState: 1, send: d => got.push(d) }, zone, x: 100, y: 100, account: {}, char: { cls: 0, level: 400, evo: 1, items: {}, zen: 0, ruud: 0 } }; for (const o of l) items.put(p.char, o); got.length = 0; return p; };
const said = re => got.some(d => re.test(String(d))), count = (c, i) => Object.entries(c.items).filter(([k, o]) => isBag(+k) && o.id === i).reduce((t, [, o]) => t + o.dur, 0);
try {
  // ---- regras: linhas por expansão e faixas que um item não atravessa
  assert.deepEqual([rowsOf({}), rowsOf({ ext: 1 }), rowsOf({ ext: 2 }), rowsOf({ ext: 5 })], [8, 12, 16, 16]); assert.deepEqual([bagEnd({}), bagEnd({ ext: 2 }), EXT_END, BAG_END], [76, 140, 140, 76]);
  assert.deepEqual([band(0), band(7), band(8), band(11), band(12), band(15)], [[0, 8], [0, 8], [8, 12], [8, 12], [12, 16], [12, 16]]);
  { const b = { 12: { w: 1, h: 2 } }; assert.equal(refusal(b, 12, BAG + 7 * 8, { ext: 2 }), 'fora da mochila'); assert.equal(refusal(b, 12, BAG + 8 * 8, { ext: 0 }), 'fora da mochila'); assert.equal(refusal(b, 12, BAG + 8 * 8, { ext: 1 }), ''); assert.equal(refusal(b, 12, BAG + 11 * 8, { ext: 2 }), 'fora da mochila'); assert.equal(refusal(b, 12, BAG + 12 * 8, { ext: 2 }), ''); }

  // ---- expansão do inventário: 14,162, até 2; no máximo, o item fica
  const p = who([it(14, 162), it(14, 162), it(14, 162)]), c = p.char;
  assert.equal(satchel.use(p, 12), true); assert.equal(c.ext, 1); assert.equal(c.items[12], undefined); assert.ok(said(/Inventário expandido \(1 de 2\)/));
  satchel.use(p, 13); assert.equal(c.ext, 2); got.length = 0; satchel.use(p, 14); assert.equal(c.ext, 2); assert.ok(c.items[14]); assert.ok(said(/todas as expansões/)); delete c.items[14];
  // A mochila cheia passa para as linhas novas.
  for (let k = BAG; k < BAG_END; k++) c.items[k] = it(14, 13); assert.equal(items.put(c, it(14, 14)), BAG_END); assert.equal(items.put(who().char, it(14, 14)), BAG);
  for (const k of Object.keys(c.items)) delete c.items[k];

  // ---- poções: pilha de até 255 (NOSSO, a pedido do dono); joias e o resto seguem o original
  assert.deepEqual([[14, 0], [14, 3], [14, 6], [14, 8], [14, 40], [14, 94], [14, 133], [14, 7], [14, 13]].map(([g, i]) => items.defs.get(id(g, i)).stack), [255, 255, 255, 255, 255, 255, 255, 250, items.defs.get(id(14, 14)).stack]);
  for (let k = 0; k < 6; k++) items.put(c, it(14, 3, 50)); satchel.bundle(p); assert.deepEqual(Object.values(c.items).map(o => o.dur).sort((a, b) => b - a), [255, 45]);
  for (const k of Object.keys(c.items)) delete c.items[k];

  // ---- trocar com o item da casa ocupada: nunca some nada, e o que não cabe não muda
  { const was = c.items, all = o => Object.values(o).map(i => i.lv).sort().join(); c.items = { 12: it(7, 1, 1, { lv: 1 }), 30: it(8, 1, 1, { lv: 2 }) }; assert.equal(items.trade(c, 12, 30), 12); assert.deepEqual([c.items[30].lv, c.items[12].lv, Object.keys(c.items).length], [1, 2, 2]); assert.equal(items.trade(c, 12, 50), -1); assert.equal(items.trade(c, 99, 30), -1);
    c.items = { 12: it(7, 1, 1, { lv: 1 }), 14: it(7, 1, 1, { lv: 2 }), 16: it(7, 1, 1, { lv: 3 }) }; assert.equal(items.trade(c, 12, 15), -1, 'dois itens embaixo'); assert.equal(all(c.items), '1,2,3');
    c.items = { 12: it(14, 13, 1, { lv: 1 }), 13: it(7, 1, 1, { lv: 2 }) }; const b = items.trade(c, 12, 13); assert.ok(b > 12); assert.equal(all(c.items), '1,2'); // o maior não cabe na casa do menor: vai para a primeira livre
    c.items = Object.fromEntries(Array.from({ length: 64 }, (_, k) => [12 + k, it(14, 13, 1, { lv: k % 9 })]).filter(([k]) => ![12, 13, 20, 21].includes(k))); c.items[12] = it(7, 1, 1, { lv: 9 }); const n = all(c.items); for (let k = 12; k < 76; k++) for (const q of [14, 22, 40]) items.trade(c, k, q); assert.equal(all(c.items), n, 'mochila cheia');
    c.items = was; }
  // ---- joias caídas de monstro valiam 0 e sumiam ao juntar
  for (let k = 0; k < 4; k++) c.items[12 + k] = it(14, 13 + k % 2, 0); satchel.bundle(p); assert.deepEqual([count(c, id(14, 13)), count(c, id(14, 14))], [2, 2]); for (const k of Object.keys(c.items)) delete c.items[k];
  items.put(c, it(14, 13, 0)); assert.equal(c.items[12].dur, 1); assert.equal(items.make({ Cat: 14, Index: 13 }).dur, 1); assert.equal(items.make({ Cat: 14, Index: 14, Durability: 5 }).dur, 5); delete c.items[12];
  { const box = { items: { 1: it(14, 14, 0), 2: it(0, 0, 0) } }; assert.equal(items.heal(box), 1); assert.deepEqual([box.items[1].dur, box.items[2].dur], [1, 0]); }

  // ---- dividir: de 1 até a quantidade menos 1, numa área livre
  c.items[12] = it(14, 290, 50); satchel.split(p, 12, 20); assert.equal(c.items[12].dur, 30); assert.equal(c.items[13].dur, 20);
  got.length = 0; satchel.split(p, 12, 30); assert.ok(said(/mais itens do que/)); assert.equal(c.items[12].dur, 30); satchel.split(p, 12, 0); assert.equal(c.items[12].dur, 30);
  c.items[14] = it(14, 162); got.length = 0; satchel.split(p, 14, 1); assert.ok(said(/não se divide/));
  c.items[15] = it(14, 290, 9, { until: Date.now() + 60000 }); got.length = 0; satchel.split(p, 15, 2); assert.ok(said(/prazo/));
  for (const k of Object.keys(c.items)) delete c.items[k];

  // ---- juntar: pilhas iguais viram uma; além de 50 o pó vira cápsula (14,293)
  c.items[12] = it(14, 290, 30); c.items[20] = it(14, 290, 30); c.items[30] = it(14, 290, 30); c.items[40] = it(14, 13, 10); c.items[41] = it(14, 13, 15); c.items[50] = it(14, 290, 5, { lv: 1 });
  satchel.bundle(p); assert.equal(count(c, id(14, 290)) - 5, 40); assert.equal(count(c, id(14, 293)), 1); assert.equal(count(c, id(14, 13)), 25); assert.equal(Object.values(c.items).filter(o => o.id === id(14, 13)).length, 1); assert.ok(Object.values(c.items).some(o => o.id === id(14, 290) && o.lv === 1 && o.dur === 5));
  // Exatamente o limite fica pilha; o Fragmento de Mithril guarda o elemento ao virar Mithril.
  for (const k of Object.keys(c.items)) delete c.items[k]; c.items[12] = it(14, 290, 25); c.items[13] = it(14, 290, 25); satchel.bundle(p); assert.deepEqual(Object.values(c.items).map(o => [o.id, o.dur]), [[id(14, 290), 50]]);
  for (const k of Object.keys(c.items)) delete c.items[k]; c.items[12] = it(12, 144, 4, { el: 3 }); c.items[13] = it(12, 144, 3, { el: 3 }); c.items[14] = it(12, 144, 3, { el: 2 }); satchel.bundle(p);
  assert.deepEqual(Object.values(c.items).map(o => [o.id, o.dur, o.el ?? null]).sort(), [[id(12, 144), 2, 3], [id(12, 144), 3, 2], [id(12, 145), 1, 3]].sort());
  for (const k of Object.keys(c.items)) delete c.items[k];

  // ---- desmontar: tipos do XML (excelente e pentagrama estão desligados), 300 de zen
  assert.deepEqual([...satchel.rates.keys()].sort(), [2, 3, 5, 6, 7]); const art = it(20, 96, 1);
  assert.equal(satchel.kind(art), 6); assert.equal(satchel.kind(it(0, 0, 1, { exc: 1 })), 1); assert.equal(satchel.kind(it(0, 0, 1, { set: 1 })), 2); assert.equal(satchel.kind(it(14, 13)), 0);
  c.items[12] = art; got.length = 0; satchel.apart(p, 12); assert.ok(said(/300 de zen/)); assert.ok(c.items[12]); c.zen = 1000; satchel.apart(p, 12); assert.equal(c.items[12].id, id(20, 94)); assert.equal(c.zen, 700); assert.ok(said(/Desmontado: 1 × Artifact Enchantment Stone/));
  c.items[13] = it(0, 0, 1, { exc: 1 }); got.length = 0; satchel.apart(p, 13); assert.ok(said(/não pode ser desmontado/)); assert.ok(c.items[13]);
  c.items[14] = it(13, 4, 255); got.length = 0; satchel.apart(p, 14); assert.ok(said(/não pode ser desmontado/));
  c.items[15] = it(14, 290, 5, { until: Date.now() - 1000 }); satchel.apart(p, 15); assert.equal(c.items[15].id, id(14, 290)); assert.equal(c.items[15].until, undefined);
  // Montaria guardiã: 70% / 28% / 2% entre os três prêmios.
  assert.deepEqual(satchel.rates.get(5).rate, [7000, 2800, 200]); assert.deepEqual(satchel.rewards.get(5).map(o => o.item), [id(14, 469), id(14, 467), id(14, 468)]);

  // ---- baú: a expansão abre as casas 120 a 239; um item não fica entre as páginas
  const v = who([it(14, 163)]), npc = { zone: v.zone, x: 101, y: 100 }; storage.open(v, npc); const sv = d => storage.vault(v, d), box = () => v.account.vault;
  v.char.items[20] = it(14, 13); sv({ k: 'vin', from: 20, at: 130 }); assert.equal(box().items[130], undefined); satchel.use(v, 12); assert.equal(box().ext, 1); storage.open(v, npc);
  sv({ k: 'vin', from: 20, at: 130 }); assert.equal(box().items[130].id, id(14, 13));
  v.char.items[22] = it(14, 13); v.char.items[22].id = id(0, 0); const tall = items.defs.get(id(0, 0)).h; sv({ k: 'vin', from: 22, at: 14 * 8 }); assert.equal(box().items[112], tall > 1 ? undefined : box().items[112]); sv({ k: 'vin', from: 22, at: 239 - 8 * (tall - 1) }); assert.ok(box().items[239 - 8 * (tall - 1)]);
  sv({ k: 'vmove', at: 130, to: 5 }); assert.ok(box().items[5]); v.char.zen = 1e6; sv({ k: 'vout', at: 5 }); assert.equal(box().items[5], undefined);
  console.log('mochila e baú: ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
