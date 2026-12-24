// Casamento: pedido, recusas, prazo, presentes, ida até o par e divórcio. Fontes: Marry.cpp, GMMng.cpp e MarriageSystem.xml.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { loadMarriage } from '../server/marriage.mjs'; import { isBag } from '../web/rules.js';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-igreja-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), { items } = s, BLESS = 14 * 512 + 13;
const players = new Map(), told = new Map(), all = [], sent = [], gone = []; let clock = 1e6, next = 1, pk = 3;
const M = loadMarriage('../MuServer/Data', { items, players, chars: () => [...players.values()].map(p => p.char), tell: (p, t) => told.set(p.name, t), all: t => all.push(t), send: (p, o) => sent.push([p.name, o]), near: () => true, purse() {}, save() {}, toss() {}, total: c => c.level, pk: () => pk, battle: n => n === 63, closed: () => false, enter: () => '', busy: () => false, travel: (p, t) => gone.push([p.name, t]), now: () => clock });
const who = (name, cls, more = {}) => { const p = { id: next++, name, zone: { n: 2 }, x: 13, y: 25, dir: 1, char: { name, cls, level: 60, zen: 5000, items: {} }, ...more }; players.set(p.id, p); return p; }, bless = p => Object.entries(p.char.items).filter(([k, o]) => isBag(+k) && o.id === BLESS).length;
try {
  assert.deepEqual([M.set.on, M.set.level, M.set.zen, M.set.divorce, M.set.same, M.set.needs.length, M.set.gifts.length], [true, 50, 2000, true, false, 0, 2]); assert.deepEqual([...M.blocked].sort(), [5, 6]);
  const a = who('Ana', 2), b = who('Beto', 1), c = who('Caio', 0), said = (p, t, re) => { told.delete(p.name); assert.equal(M.say(p, t), true); assert.match(told.get(p.name) ?? '', re); };
  assert.equal(M.say(a, 'oi'), false); assert.equal(M.say(a, '/propor Beto'), false); said(a, '/prop', /nome de quem/); said(a, '/prop Zé', /não está no jogo/); said(a, '/prop ana', /você mesmo/); said(b, '/prop Caio', /classe masculina/); said(b, '/accept', /Ninguém/);
  b.char.zen = 1999; said(a, '/prop Beto', /zen/); b.char.zen = 5000; b.char.level = 49; said(a, '/prop Beto', /nível 50/); b.char.level = 60; b.x = 15; said(a, '/prop Beto', /igreja/); b.x = 14;
  // ---- prazo de 60 segundos e o aceite
  said(a, '/prop Beto', /enviado/); assert.match(told.get('Beto'), /Ana quer casar/); clock += 60001; said(b, '/accept', /prazo/); said(b, '/accept', /Ninguém/); M.say(a, '/prop beto'); b.y = 30; said(b, '/accept', /igreja/); b.y = 26; said(b, '/accept', /casaram/);
  assert.deepEqual([a.char.wed, b.char.wed, a.char.zen, b.char.zen, bless(a), bless(b)], ['Beto', 'Ana', 3000, 3000, 1, 1]); assert.match(all[0], /Ana e Beto/); assert.ok(sent.some(([, o]) => o.k === 'rocket')); said(a, '/prop Caio', /já é casado/);
  // ---- /teleport
  b.zone = { n: 0 }; b.x = 140; b.y = 120; M.say(a, '/teleport'); assert.deepEqual(gone[0], ['Ana', { map: 0, x: 140, y: 120, dir: 1 }]); const no = re => said(a, '/teleport', re);
  b.zone = { n: 8 }; no(/nível 130/); b.zone = { n: 24 }; no(/Não dá/); b.zone = { n: 63 }; no(/Não dá/); b.zone = { n: 0, event: {} }; no(/Não dá/); b.zone = { n: 0 }; b.dead = true; no(/Agora não/); b.dead = false; pk = 5; no(/fora da lei/); pk = 4; M.say(a, '/teleport'); assert.equal(gone.length, 2); players.delete(b.id); no(/não está no jogo/); players.set(b.id, b);
  said(c, '/teleport', /não é casado/); said(c, '/divorce', /não é casado/); said(a, '/divorce', /divorciaram/); assert.deepEqual([a.char.wed, b.char.wed], [undefined, undefined]); assert.match(told.get('Beto'), /se divorciou/);
  console.log('casamento: ok');
} finally { await s.close(); fs.rmSync(tmp, { recursive: true, force: true }); }
