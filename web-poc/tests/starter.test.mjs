// Kit do personagem novo: desligado começa sem nada; ligado, veste o que a classe usa e guarda o resto.
import assert from 'node:assert/strict'; import path from 'node:path'; import { fileURLToPath } from 'node:url'; import { loadItems } from '../server/items.mjs'; import { loadStarter } from '../server/starter.mjs';
const R = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '../..'), items = loadItems(path.join(R, 'MuServer/Data'), path.join(R, 'MuClient/Data')), site = { set: {} }, k = loadStarter(site, items), id = (g, i) => g * 512 + i;
const born = cls => ({ cls, level: 1, str: 18, agi: 18, vit: 15, ene: 30, cmd: 0 }), it = (g, i, more = {}) => ({ id: id(g, i), lv: 0, opt: 0, luck: false, skill: false, n: 1, ...more });
{ const c = born(0); k.dress(c); assert.deepEqual([c.items, c.zen, c.ruud], [{}, 0, 0]); }
const put = (cls, l) => { const r = k.check(l); assert.ok(Array.isArray(r), String(r)); site.set.kit = { ...k.conf(), lists: { ...k.conf().lists, [cls]: r } }; };
// Recusas: item de fora da lista, números errados, lista grande demais.
for (const l of [[it(13, 510)], [{ id: 'x' }], [it(0, 0, { lv: 16 })], [it(0, 0, { opt: 8 })], [it(0, 0, { n: 0 })], [it(0, 0, { n: 11 })], [it(0, 0, { lv: 1.5 })], Array(21).fill(it(0, 0)), null]) assert.equal(typeof k.check(l), 'string');
assert.equal(k.check([it(14, 3, { lv: 9, luck: true, n: 200 })])[0].lv, 0); // poção não tem nível nem sorte
put(1, [it(0, 0), it(0, 0), it(8, 5, { lv: 9, luck: true, opt: 2 }), it(7, 5), it(8, 5)]); put(-1, [it(14, 3, { n: 200 })]);
{ const c = born(1); k.dress(c); assert.deepEqual(c.items, {}); } // com lista pronta, mas desligado
site.set.kit = { ...k.conf(), on: true, zen: 5000 };
{
  const c = born(1); k.dress(c); assert.equal(c.zen, 5000); assert.equal(c.items[0].id, id(0, 0)); assert.equal(c.items[1].id, id(0, 0), 'espada também na outra mão'); assert.deepEqual([c.items[3].id, c.items[3].lv, c.items[3].opt, c.items[3].luck], [id(8, 5), 9, 2, 1]); assert.equal(c.items[2].id, id(7, 5));
  const bag = Object.entries(c.items).filter(([p]) => +p >= 12).map(([, i]) => i); assert.equal(bag.filter(i => i.id === id(8, 5)).length, 1, 'a segunda armadura vai para a mochila'); const pot = bag.filter(i => i.id === id(14, 3)), stack = items.defs.get(id(14, 3)).stack; assert.equal(pot.reduce((n, i) => n + i.dur, 0), 200); assert.ok(pot.every(i => i.dur <= stack));
}
{ const c = born(0); k.dress(c); assert.ok(Object.values(c.items).length > 0 && Object.values(c.items).every(i => i.id === id(14, 3)), 'a lista de uma classe não vai para a outra'); }
{ put(5, Array(20).fill(it(8, 5, { n: 10 }))); const c = born(5); k.dress(c); assert.ok(Object.keys(c.items).length < 40); } // sobra não quebra nada
for (const [q, cls] of [['dragon', 1], ['legendary', 0]]) { const l = k.find(q, cls); assert.ok(l.length > 0 && l.length <= 40 && l.every(o => o.name.toLowerCase().includes(q) && items.defs.get(o.id).classes[cls] > 0)); } assert.equal(k.find('d', -1).length, 0);
assert.ok(k.find('sphinx', 0).some(o => o.held) && k.find('sphinx', 0).some(o => !o.held)); // a versão presa e a comum aparecem separadas
// As armaduras do kit antigo se vendem ao NPC pelo preço normal; as outras presas, não.
{
  const c = { ...born(0), zen: 10, items: { 0: { id: id(0, 0), lv: 0, opt: 0, luck: 0, skill: 0, dur: 20 } } }, robe = { id: id(8, 64), lv: 9, opt: 3, luck: 1, skill: 0, dur: items.durability(items.defs.get(id(8, 64)), 9) };
  c.items[12] = { ...robe }; const v = items.view(robe).sell; assert.ok(v > 0); assert.equal(items.sell(c, 12), ''); assert.deepEqual([c.zen, c.items[12]], [10 + v, undefined]);
  c.items[3] = { ...robe }; assert.ok(items.sell(c, 3), 'vestido não se vende'); c.items[12] = { ...robe, id: 4163 }; assert.ok(items.sell(c, 12)); assert.equal(c.zen, 10 + v);
  for (const cls of [0, 1, 2, 3, 4, 5, 6, 7]) { const t = { ...born(cls), level: 400 }; items.equip(t); for (const [p, i] of Object.entries(t.items)) if (+p >= 2 && +p <= 6) assert.ok(items.view(i).sell > 0, items.defs.get(i.id).name); }
  assert.ok(!items.defs.get(id(8, 64)).keep && !items.defs.get(id(8, 64)).dump && !items.defs.get(id(8, 64)).swap);
}
console.log('kit inicial: ok');
