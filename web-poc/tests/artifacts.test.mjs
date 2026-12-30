// Artefatos no servidor: tabuleiro e formatos lidos dos mapas do servidor, opções, nível pela FormulaData, tabuleiro cheio,
// colocar, mover e tirar, subir nível e grau no Goblin e a criação na caixa do Chaos. Fonte: ArtifactSystem.cpp e ChaosBox.cpp (ArtifactItemMix).
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs';
import { isBag } from '../web/rules.js';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-artefato-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, { items, artifacts: A, chaos, combat } = s, got = [];
const who = () => { got.length = 0; return { id: 902, ws: { readyState: 1, send: d => got.push(d) }, zone: { n: 0 }, x: 100, y: 100, account: {}, char: { cls: 0, level: 800, ml: 0, evo: 3, items: {}, zen: 0, ruud: 0, str: 1000, agi: 1000, vit: 1000, ene: 1000 } } };
const said = re => got.some(d => re.test(String(d))), N = A.NONE;
const art = (i, sets, lv = 0) => ({ id: id(20, 95 + i), lv, skill: 0, luck: 0, opt: 0, dur: 1, art: sets });
try {
  // ---- dados: 22 casas, formatos de 1 a 7 casas, sete artefatos 20,96..102, 34 conjuntos de opções
  assert.equal(A.MAP.slots, 22); assert.deepEqual(A.MAP.sizes, [1, 2, 3, 4, 5, 6, 7]); assert.equal(A.MAP.full, 28); assert.equal(A.MAP.fragment, id(20, 95));
  assert.deepEqual([...A.KINDS.keys()], [96, 97, 98, 99, 100, 101, 102].map(i => id(20, i))); assert.equal(A.SETS.size, 34);
  assert.deepEqual(A.SLOTS, [22, 27, 32, 33, 34, 35, 36, 44, 45, 52, 53, 54, 55, 56, 64, 65, 72, 73, 75, 76, 82, 87]);
  assert.equal(A.SETS.get(16).values[4], 5); assert.equal(A.SETS.get(16).rates[4], 2000); assert.equal(A.SETS.get(28).values[0], 100); assert.equal(A.SETS.get(29).formula, 5);
  // ---- opções sorteadas pelo OptionSelect do tipo; o valor pelo Rate do conjunto
  for (let t = 1; t <= 7; t++) { const it = A.make(A.itemOf(t)), o = it.art; assert.ok(A.SELECT.some(x => x.type === t && x.sets[0] === o[0]), 'conjunto do tipo ' + t); assert.ok(A.SETS.get(o[0]).values.includes(o[1])); assert.deepEqual(o.slice(2), [N, N, N, N]); }
  { const seen = new Set(); for (let i = 0; i < 3000; i++) seen.add(A.pick()); assert.ok(seen.has(id(20, 96)) && seen.size >= 5); }
  // ---- colocar: cabe na casa certa, recusa fora do tabuleiro, tipo repetido e sobreposição
  const p = who(), c = p.char; c.items[12] = art(1, [1, 5, N, N, N, N]); c.items[13] = art(2, [5, 10, N, N, N, N]); c.items[14] = art(1, [1, 5, N, N, N, N]);
  assert.equal(A.place(p, 12, 0), false); assert.ok(said(/Não cabe/)); assert.ok(c.items[12]);
  assert.equal(A.place(p, 12, 22), true); assert.ok(!c.items[12]); assert.deepEqual(A.view(c).l[0].cells, [22]);
  assert.equal(A.place(p, 14, 27), false); assert.ok(said(/Já há um artefato deste tipo/));
  const two = A.SLOTS.find(q => A.cells(1, q, A.board(c))); assert.ok(two !== undefined); assert.equal(A.place(p, 13, two), true); assert.equal(A.view(c).l.length, 2);
  assert.equal(A.cells(1, 22, A.board(c, 1)), null, 'a casa 22 já tem o tipo 1');
  // ---- soma: defesa +5 e força +10 no nível 0; com nível, a fórmula do conjunto
  assert.deepEqual(A.sum(c), { def: 5, str: 10 }); const before = combat.stats(c);
  c.arts[0].lv = 7; const f1 = Math.trunc(5 ** 1.05 + 7 * ((5 / 7) ** 4.7) + 7); assert.equal(A.sum(c).def, f1); assert.ok(combat.stats(c).tree.def >= f1);
  assert.ok(A.tips(c.items[14]).some(([, t]) => /^Defesa \+5 \[grau 5\]/.test(t.replace(/<[^>]*>/g, ''))), JSON.stringify(A.tips(c.items[14])));
  void before;
  // ---- mover e tirar
  const free = A.SLOTS.find(q => q !== 22 && A.cells(0, q, A.board(c, 0))); assert.equal(A.move(p, 1, free), true); assert.equal(c.arts[0].pos, free);
  assert.equal(A.take(p, 1, 40), true); assert.equal(c.items[40].id, id(20, 96)); assert.equal(c.items[40].lv, 7); assert.deepEqual(c.items[40].art, [1, 5, N, N, N, N]); assert.ok(!c.arts[0]);
  // ---- tabuleiro cheio: tipos 1, 2, 3, 4, 5 e 7 cobrem as 22 casas e somam a opção 28 (todos os atributos +100)
  { const q = who(), d = q.char; let ok = true; const order = [6, 4, 3, 2, 1, 0];
    const tryAll = (k) => { if (k === order.length) return true; const t = order[k]; for (const pos of A.SLOTS) { const b = A.board(d); if (A.cells(t, pos, b)) { d.arts[t] = { pos, lv: 0, art: [N, N, N, N, N, N] }; if (tryAll(k + 1)) return true; delete d.arts[t]; } } return false; };
    d.arts = {}; ok = tryAll(0); assert.ok(ok, 'os tipos 1, 2, 3, 4, 5 e 7 cobrem o tabuleiro'); assert.equal(A.full(d), true); assert.deepEqual(A.sum(d), { str: 100, agi: 100, vit: 100, ene: 100 }); }
  // ---- subir o nível no Goblin: 20,94 conforme o nível, 1.000.000 de zen no +0
  { const q = who(), d = q.char; d.zen = 50000000; d.items[12] = art(1, [1, 5, N, N, N, N]); d.items[13] = { id: id(20, 94), lv: 0, skill: 0, luck: 0, opt: 0, dur: 5 };
    const r = chaos.quote(q, 'artNivel', 12, []); assert.ok(!r.why && !r.short, r.why); assert.equal(r.zen, 1000000); assert.equal(r.rate, 100); assert.equal(r.sub[0].need, 1);
    chaos.enchant(q, 'artNivel', 12, []); assert.equal(d.items[12].lv, 1); assert.equal(d.items[13].dur, 4); assert.equal(d.zen, 49000000);
    d.items[12].lv = 15; assert.ok(chaos.quote(q, 'artNivel', 12, []).why, 'no +15 não há mais receita'); }
  // ---- subir o grau: precisa de outro igual; o valor vai para o grau seguinte
  { const q = who(), d = q.char; d.zen = 50000000; d.items[12] = art(1, [1, 5, N, N, N, N]); d.items[13] = { id: id(20, 94), lv: 0, skill: 0, luck: 0, opt: 0, dur: 50 }; d.items[20] = art(1, [1, 6, N, N, N, N]);
    assert.ok(chaos.quote(q, 'artGrau', 12, []).short, 'sem o par igual'); d.items[21] = art(1, [1, 5, N, N, N, N]);
    const r = chaos.quote(q, 'artGrau', 12, []); assert.ok(!r.short && !r.why); assert.equal(r.rate, 70); assert.equal(r.sub[0].need, 40); assert.deepEqual(r.result.art, [1, 6, N, N, N, N]);
    const rnd = Math.random; Math.random = () => 0; try { chaos.enchant(q, 'artGrau', 12, []); } finally { Math.random = rnd; } assert.deepEqual(d.items[12].art, [1, 6, N, N, N, N]); assert.ok(!d.items[21] && d.items[20], 'gasta só o par igual'); assert.equal(d.items[13].dur, 10); }
  // ---- criação na caixa do Chaos: 1 fragmento e 50 Jewels of Creation, 10.000.000 de zen
  { const q = who(), d = q.char; d.zen = 20000000; d.items[12] = { id: id(20, 95), lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }; d.items[13] = { id: id(14, 22), lv: 0, skill: 0, luck: 0, opt: 0, dur: 50 };
    const r = chaos.match(q, [12, 13]); assert.equal(r.name, 'Artefato aranha'); assert.equal(r.rate, 70); assert.ok(r.zen >= 10000000);
    d.items[13].dur = 49; assert.ok(chaos.match(q, [12, 13]).why); }
  // ---- pela mensagem da página
  { const q = who(), d = q.char; d.items[12] = art(3, [10, 3, N, N, N, N]); assert.equal(A.message(q, { k: 'art', a: 'open' }), true); assert.ok(said(/"k":"arts"/));
    const pos = A.SLOTS.find(x => A.cells(2, x, A.board(d))); A.message(q, { k: 'art', a: 'place', at: 12, pos }); assert.ok(d.arts[2]); A.message(q, { k: 'art', a: 'take', t: 3 }); assert.ok(!d.arts[2] && Object.values(d.items).some(o => o.id === id(20, 98))); }
  console.log('artefatos: ok');
} finally { s.close?.(); s.server?.close?.(); fs.rmSync(tmp, { recursive: true, force: true }); }
process.exit(0);
