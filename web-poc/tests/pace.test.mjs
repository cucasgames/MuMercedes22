// Velocidade dos golpes: conferida com as contas do GameServer (AttackSpeedData.cpp) feitas à mão, e o efeito da agilidade em cada classe. Uso: node tests/pace.test.mjs
import assert from 'node:assert/strict'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
import { hold, tempo, wait } from '../server/pace.mjs'; import { loadItems } from '../server/items.mjs'; import { loadCombat } from '../server/combat.mjs'; import { loadSkills } from '../server/skills.mjs';
const root = path.join(path.dirname(fileURLToPath(import.meta.url)), '../..'), D = path.join(root, 'MuServer/Data'), items = loadItems(D, path.join(root, 'MuClient/Data')), K = loadSkills(D, items);
const kind = (cls, k, v, m = v) => ({ cls, held: { kind: k, right: k > 0, left: false, arm: k > 0 }, speed: v, magic: m }), id = (g, i) => g * 512 + i, d = (g, i) => items.defs.get(id(g, i));
// Quadros = teto(tamanho / (base + velocidade x ganho)), cada um com 40 ms.
assert.equal(wait(kind(1, 1, 0)), 28 * 40); assert.equal(wait(kind(1, 1, 100)), 11 * 40); assert.equal(wait(kind(1, 1, 200)), 7 * 40); assert.equal(wait(kind(1, 1, 288)), 6 * 40 - 40); assert.equal(wait(kind(1, 0, 0)), 12 * 40);
assert.equal(wait(kind(0, 1, 0, 200), 3), 9 * 40); assert.equal(wait(kind(0, 1, 200, 0), 3), 21 * 40, 'magia de Mago não olha a velocidade física'); assert.equal(wait(kind(1, 1, 200, 0), 41), 13 * 40, 'Twisting Slash usa a física');
assert.equal(wait(kind(1, 1, 0), 42), wait(kind(1, 1, 275), 42), 'Rageful Blow tem tempo fixo'); assert.equal(wait(kind(1, 1, 100), 47), 390, 'a Impale está fora do modelo: tabela por faixa'); assert.equal(wait(kind(1, 0, 100), 47), 171);
assert.deepEqual([tempo(kind(0, 1, 5, 9), 3), tempo(kind(1, 1, 5, 9), 41), tempo(kind(1, 1, 5, 9), 47)], [9, 5, 5]);
assert.deepEqual([hold(2, null, items.defs.get(id(4, 0))).kind, hold(1, d(0, 1)).kind, hold(1).kind, hold(1, null, d(6, 0)).arm], [3, 1, 0, false]);
for (const k of K.defs.values()) k.classes.forEach((ok, cls) => { if (ok) for (const v of [0, 90, 350]) { const w = wait(kind(cls, 1, v), k.id); assert.ok(w >= 40 && w <= 3600, k.name + ' ' + cls + ': ' + w); } });
// Mais agilidade, golpes mais rápidos até o limite da classe; antes o ganho parava em 112 de velocidade.
const combat = loadCombat(D, items, path.join(root, 'Database/08_Seed_DefaultData.sql'));
for (let cls = 0; cls < 16; cls++) { const at = agi => combat.stats({ cls, level: 400, ml: 0, evo: 1, str: 500, agi, vit: 100, ene: 500, cmd: 100, items: { 0: { id: id(0, 1), lv: 0, dur: 20 } } }), l = [100, 700, 1500, 2500].map(at); for (let i = 1; i < 4; i++) { assert.ok(l[i].speed >= l[i - 1].speed && l[i].magic >= l[i - 1].magic); assert.ok(wait(l[i]) <= wait(l[i - 1])); } assert.ok(wait(l[3]) < wait(l[0]), 'classe ' + cls); assert.ok(l[3].speed <= l[3].topSpeed); }
console.log('velocidade ok');
