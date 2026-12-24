// Itens da sorte, contratos e anéis que trocam o corpo, sem navegador. Números: Items/Lucky/*.xml, ItemOptionManager.xml, PetSettings.ini e Common.ini.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { EXTENSION, loadLucky } from '../server/lucky.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-sorte-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), id = (g, i) => g * 512 + i, data = path.resolve(import.meta.dirname, '../../MuServer/Data');
try {
  const items = s.items, tiers = s.combat.tree.gear.tiers, L = loadLucky(data, { items, tiers }), low = loadLucky(data, { items, tiers, roll: () => 0 }), who = (cls, more = {}) => ({ name: 'Sorte', cls, level: 300, str: 900, agi: 900, vit: 500, ene: 500, cmd: 0, life: 900, mana: 900, zen: 0, items: {}, ...more }), T = (i, dur = 1) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur });
  // ---- bilhetes: dez, cada um com a peça da classe
  assert.equal(L.tickets.size, 10); for (const [i, t] of L.tickets) for (const o of t.l) { const d = items.defs.get(o.id); assert.ok(L.is(o.id), d?.name); assert.equal(d.classes[o.cls] > 0, true, `${i} ${d.name} ${o.cls}`); const it = L.forge(i, o.cls); assert.ok(it.lv >= 0 && it.lv <= 15 && it.opt <= 3 && it.dur === 255 && it.skill === 0); assert.ok(s.combat.tree.gear.setOf(it) > 0, d.name + ' sem conjunto'); }
  const armor = id(13, 135), helm = id(13, 137); assert.equal(L.forge(armor, 1).id, id(8, 62)); assert.equal(L.forge(helm, 3), null, 'Magic Gladiator não tem elmo');
  // Sorteio pelos pesos: +3 é o nível mais comum (20,6 %) e o atributo +5 sai em 70 %.
  { const n = {}, stat = { 4: 0, 8: 0 }; let luck = 0; for (let i = 0; i < 20000; i++) { const it = L.forge(armor, 1); n[it.lv] = (n[it.lv] ?? 0) + 1; stat[it.set & 12]++; luck += it.luck; } assert.ok(Math.abs(n[3] / 20000 - .2057) < .015); assert.ok(Math.abs(stat[4] / 20000 - .7) < .02); assert.ok(Math.abs(luck / 20000 - .5) < .02); }
  // ---- usar o bilhete: pede 4 por 4 livres
  { const c = who(1, { items: { 12: T(armor) } }); assert.ok(L.open(c, 12).got); const l = Object.values(c.items); assert.equal(l.length, 1); assert.equal(l[0].id, id(8, 62)); assert.equal(L.open(c, 12), undefined);
    const full = who(1, { items: { 12: T(armor) } }); for (const x of [3, 7]) for (const y of [3, 7]) full.items[12 + y * 8 + x] = T(id(14, 13)); assert.match(L.open(full, 12), /4 por 4/); assert.ok(full.items[12]); const mg = who(3, { items: { 12: T(helm) } }); assert.match(L.open(mg, 12), /classe/); assert.ok(mg.items[12]); }
  // ---- Jewel of Extension
  { const c = who(1, { items: { 12: T(EXTENSION), 20: { ...L.forge(armor, 1), dur: 10 }, 30: T(id(8, 0), 20) } }); assert.equal(L.extend(c, 30, 20), null); assert.match(L.extend(c, 12, 30), /só serve/); assert.equal(L.extend(c, 12, 20), ''); assert.equal(c.items[20].dur, 255); assert.ok(!c.items[12]); c.items[12] = T(EXTENSION); assert.match(L.extend(c, 12, 20), /inteira/); c.items[20].dur = 0; assert.match(L.extend(c, 12, 20), /já perdeu/); assert.ok(c.items[12]); }
  // ---- fundição: 60 % inteira, 10 % gasta, nada sem durabilidade
  { const it = L.forge(armor, 1); assert.equal(L.melt([it]).rate, 60); assert.equal(L.melt([{ ...it, dur: 100 }]).rate, 10); assert.ok(L.melt([{ ...it, dur: 0 }]).why); assert.ok(L.melt([it, T(id(14, 13))]).why); assert.equal(L.melt([T(id(14, 13))]), null); assert.equal(L.melt([it]).r.out().id, EXTENSION);
    const p = { char: who(1, { items: { 12: it } }), account: {}, ws: { readyState: 1, send() {} } }; assert.equal(s.chaos.match(p, [12]).name, 'Fundir item da sorte'); assert.equal(s.chaos.jewelable(it), false); assert.ok(s.drops.bound(it)); assert.ok(s.drops.bound(T(armor))); assert.equal(s.upkeep.cost({ ...it, dur: 5 }), null); }
  // ---- desgaste: 1 ponto a cada 2400 segundos vestida
  { assert.equal(L.last, 2400); const c = who(1, { items: { 3: L.forge(armor, 1), 4: T(id(9, 0), 20) } }); let hits = 0; for (let t = 0; t < 4800; t += 10) if (L.wear(c, 10)) hits++; assert.equal(hits, 2); assert.equal(c.items[3].dur, 253); assert.equal(c.items[4].dur, 20); }
  assert.equal(low.forge(armor, 1).lv, 0);
  // ---- contratos e Eunice
  { const p = { char: who(1, { seals: {} }) }, S = s.cash, on = i => { p.char.seals = { [i]: Date.now() + 1e6 }; return S.sum(p.char); }; assert.deepEqual(on(id(20, 383)), { fury: 5 }); assert.deepEqual(on(id(20, 384)), { pace: 20 }); assert.deepEqual(on(id(20, 385)), { life: 800 }); assert.deepEqual(on(id(20, 386)), { mana: 800 }); assert.deepEqual(on(id(20, 387)), { ag: 100 });
    assert.deepEqual(on(id(19, 17)), {}); p.char.evo = 5; assert.deepEqual(on(id(19, 17)), { expMore: 50 }); }
  // ---- anéis que trocam o corpo: dano, zen e a experiência com o ajudante
  { const S = s.cash, ring = i => ({ ...T(id(13, i), 255), until: Date.now() + 1e6 }), c = who(1, { items: { 10: ring(76) } }); assert.equal(S.skin(c), id(13, 76)); assert.deepEqual(S.sum(c), { min: 30, max: 30, mag: 30, curse: 30, zenMore: 50 }); c.items[8] = T(id(13, 80), 255); assert.equal(S.sum(c).expMore, 50);
    c.items[11] = ring(122); assert.equal(S.skin(c), id(13, 122)); assert.equal(S.sum(c).min, 40); assert.equal(S.sum(c).zenMore, undefined); c.items[11].until = Date.now() - 1; assert.equal(S.skin(c), id(13, 76)); delete c.items[8]; c.items[10] = ring(78); assert.equal(S.sum(c).min, 30); assert.equal(S.sum(c).expMore, undefined); c.items[8] = T(id(13, 123), 255); assert.equal(S.sum(c).expMore, 115); }
  // ---- ofertas: o que o servidor não sabe usar continua fora
  { const S = s.cash.sales, off = S.filter(o => !o.ok).map(o => o.key).sort((a, b) => a - b); assert.deepEqual(off, [163, 164, 181, 192, 193, 194, 195, 196, 197, 204, 205, 339, 378, 379, 380, 381, 389, 390, 395, 396, 546, 547, 548, 549]); }
  // ---- artefato de caixa: com opções sorteadas, ou as do arquivo
  { const l = Array.from({ length: 400 }, () => s.drops.bag('Item_(20,103,0)_Spider_Artifact_Box', who(1), 0)).flat().filter(o => o.it), a = l.find(o => s.artifacts.is(o.it)); assert.ok(a, 'a caixa dá um artefato'); assert.ok(a.it.art[0] !== 255); assert.deepEqual(s.artifacts.script(id(20, 96), -1), Array(6).fill(255)); const f = s.artifacts.script(id(20, 96), '1;1;1;2;2;1'); assert.deepEqual([f[0], f[2], f[4], f[5]], [1, 2, 255, 255]); }
  console.log('itens da sorte, contratos, anéis e artefatos de caixa: ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
