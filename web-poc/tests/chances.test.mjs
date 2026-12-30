// A chance mostrada é a chance sorteada: pergunta à máquina o que ela mostra, combina milhares de vezes e compara. Uso: node tests/chances.test.mjs
import assert from 'node:assert/strict'; import path from 'node:path';
import { loadChaos } from '../server/chaos.mjs'; import { loadItems } from '../server/items.mjs'; import { loadCombat } from '../server/combat.mjs';
const DATA = path.resolve(import.meta.dirname, '../../MuServer/Data'), CLIENT = path.resolve(import.meta.dirname, '../../MuClient/Data'), items = loadItems(DATA, CLIENT), id = (g, i) => g * 512 + i;
loadCombat(DATA, items, path.resolve(import.meta.dirname, '../../Database/08_Seed_DefaultData.sql'));
const [BLESS, SOUL, LIFE, CREATION] = [13, 14, 16, 22].map(i => id(14, i)), CHAOS = id(12, 15), CHARM = id(14, 53), SWORD = id(0, 5), N = 4000, box = {}; let sent = [];
const m = loadChaos(DATA, { items, tell() {}, send: (p, o) => sent.push(o), purse() {}, save() {}, near: () => true });
const it = (i, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more }), who = list => { const p = { box, char: { cls: 1, level: 400, evo: 1, zen: 1e9, items: {} } }; for (const o of list) assert.ok(items.put(p.char, { ...o }) >= 12); return p; }, last = k => sent.findLast(o => o.k === k), at = (p, i) => +Object.keys(p.char.items).find(k => p.char.items[k].id === i);
const near = (n, rate, what) => { assert.ok(Math.abs(n / N - rate / 100) <= 4.5 * Math.sqrt(Math.max(rate / 100 * (1 - rate / 100), 0) / N), `${what}: mostra ${rate}%, saiu ${(n / N * 100).toFixed(1)}%`); console.log(`${what}: mostra ${rate}%, saiu ${(n / N * 100).toFixed(1)}%`); };
const jewels = () => [BLESS, SOUL, CHAOS, CREATION].map(i => it(i, { dur: 50 }));
// Tela de melhoria e criação: mostra uma vez, combina N vezes. d é o pedido da página, sem o lugar do item.
function mix(what, list, main, d, want, parts) {
  const ask = go => { const p = who(list); sent = []; m.ask(p, { k: 'mix', at: at(p, main), ...d, ...(go && { go }) }); return p; }; ask(); const q = last('quote'); assert.equal(q.why, undefined, what); assert.equal(q.rate, want, what); if (parts) assert.deepEqual(q.parts, parts); assert.equal(!!q.risk, q.rate < 100, 'o que se perde');
  let good = 0; for (let i = 0; i < N; i++) { ask(true); const r = last('mixed'); assert.ok(r, what); if (r.good) good++; } near(good, q.rate, what); return q;
}
for (const [k, base] of [60, 60, 55, 55, 50, 50].entries()) mix(`+${k + 10} comum`, [it(SWORD, { lv: 9 + k }), ...jewels()], SWORD, { mix: 'nivel' }, base, [['base', base]]);
mix('+15 com sorte e 10 talismãs', [it(SWORD, { lv: 14, luck: 1 }), ...jewels(), it(CHARM, { dur: 10 })], SWORD, { mix: 'nivel', charm: 10 }, 85, [['base', 50], ['sorte', 25], ['talismã', 10]]);
mix('+13 excelente', [it(SWORD, { lv: 12, exc: 1 }), ...jewels()], SWORD, { mix: 'nivel' }, 45, [['base', 45]]);
mix('1ª asa sem pedra', [it(id(20, 114))], id(20, 114), { mix: 'asa1', n: [0] }, 20); mix('1ª asa com 6 pedras', [it(id(20, 114)), it(id(12, 404), { dur: 6 })], id(20, 114), { mix: 'asa1', n: [6] }, 50);
mix('3ª asa com a relíquia', [it(id(20, 116)), it(id(12, 406), { dur: 20 })], id(20, 116), { mix: 'asa3', n: [20] }, 24);
// Caixa comum.
{ const list = [it(id(14, 22)), it(CHAOS)], ask = go => { const p = who(list); sent = []; m.ask(p, { k: 'box', at: Object.keys(p.char.items).map(Number), ...(go && { go }) }); }; ask(); const q = last('boxed'); assert.equal(q.rate, 90); assert.ok(q.risk); let good = 0; for (let i = 0; i < N; i++) { ask(true); if (last('mixed').good) good++; } near(good, q.rate, 'Fruta na caixa comum'); }
// Joias direto no item: o que aparece ao passar por cima.
const over = (what, jewel, item, want) => { const ask = () => { const p = who([it(SWORD, item), it(jewel, { dur: 1 })]); return [p, at(p, jewel), at(p, SWORD)]; }, [p, a, b] = ask(); sent = []; m.foretell(p, { from: a, to: b }); const o = last('odds'); assert.equal(o.rate, want, what); assert.equal(p.char.items[a].dur, 1, 'perguntar não gasta'); assert.equal(!!o.risk, want < 100);
  let good = 0; for (let i = 0; i < N; i++) { const [p, a, b] = ask(); assert.equal(m.polish(p, a, b), ''); const now = p.char.items[b]; if (jewel === LIFE ? now.opt > (item.opt ?? 0) : now.lv > (item.lv ?? 0)) good++; else if (jewel === SOUL) assert.equal(o.risk, now.lv === 0 ? item.lv >= 7 ? 'o item volta a +0' : 'o item fica em +0' : `o item cai para +${now.lv}`); } near(good, o.rate, what); return o; };
over('Bless em +5', BLESS, { lv: 5 }, 100); over('Soul em +0', SOUL, { lv: 0 }, 50); over('Soul em +6', SOUL, { lv: 6 }, 50); over('Soul em +8', SOUL, { lv: 8 }, 50); assert.equal(over('Soul em +8 com sorte', SOUL, { lv: 8, luck: 1 }, 75).luck, 25); over('Life', LIFE, { opt: 2 }, 50);
{ const p = who([it(SWORD, { lv: 9 }), it(SOUL)]); sent = []; m.foretell(p, { from: at(p, SOUL), to: at(p, SWORD) }); assert.match(last('odds').why, /\+9/); sent = []; m.foretell(p, { from: 'x', to: {} }); m.foretell(p, {}); assert.equal(sent.length, 0); }
// Escrito na joia e nas páginas da máquina.
const tips = i => items.tips(it(i)).map(t => t[1]).join('\n'); assert.match(tips(SOUL), /sucesso: 50%\nEm item com sorte: 75%/); assert.match(tips(LIFE), /50%/); assert.match(tips(BLESS), /100%/);
assert.match(m.ODDS.nivel[0], /\+10\sa\s\+11:\s60%; \+12\sa\s\+13:\s55%; \+14\sa\s\+15:\s50%/); assert.match(m.ODDS.nivel[3], /\+15:\s30%/); assert.match(m.ODDS.asa1[0], /20% sem pedra.*até 100% \(com 16\)/); assert.match(m.ODDS.asa3[0], /até 24% \(com 5\)/); assert.match(m.ODDS.asa3[1], /até 40% \(com 8\)/); console.log(m.ODDS);
console.log('chances mostradas iguais às sorteadas');
