// Scramble Words, sem navegador. Uso: node tests/scramble.test.mjs
import assert from 'node:assert/strict'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
import { loadScramble } from '../server/scramble.mjs';
const data = path.join(path.dirname(fileURLToPath(import.meta.url)), '../../MuServer/Data'), out = [], mine = [], talk = [], gifts = [], p = { name: 'Fulano' };
const E = loadScramble(data, { all: t => out.push(t), tell: (_, t) => mine.push(t), chat: (_, t, c) => talk.push([t, c]), award: (_, f) => gifts.push(f) }), last = l => l.at(-1), at = (h, m, s = 0) => new Date(2026, 11, 24, h, m, s).getTime();
// Horários e níveis do arquivo.
assert.deepEqual(E.conf.times, [600, 720, 900, 1080, 1380]); assert.deepEqual(E.levels.map(l => [l.rounds, l.mix, l.words.length]), [[4, false, 12], [4, true, 12]]); assert.equal(E.next(at(9, 59, 30)), at(10, 0)); assert.equal(E.next(at(10, 0)), at(12, 0)); assert.equal(E.next(at(23, 30)), new Date(2026, 11, 25, 10, 0).getTime());
E.answer(p, 'nada'); assert.match(last(mine), /não está acontecendo/); assert.equal(E.state.state, 'closed');
// Aviso de cinco minutos uma vez só, e o começo na hora marcada.
const go = E.state.end; E.tick(go - 6 * 60000); assert.equal(out.length, 0); E.tick(go - 4.5 * 60000); E.tick(go - 4.4 * 60000); assert.deepEqual(out, ['O Scramble Words começa em 5 minutos.']); let now = go; E.tick(now); assert.equal(E.state.state, 'play'); assert.ok(out.includes('Começou o Scramble Words!'));
assert.equal(E.state.shown, [...E.state.word].reverse().join(''), 'nível 1: de trás para a frente'); const n = out.length; E.tick(now + 59000); assert.equal(out.length, n); E.tick(now + 60000); assert.equal(out.length, n + 2, 'repete a cada minuto');
E.answer(p, 'errado', now); assert.match(last(mine), /Resposta errada/); assert.deepEqual(last(talk), ['errado', '#2d0faf']); assert.equal(gifts.length, 0);
// Oito rodadas, um minuto entre elas, sem palavra repetida.
const seen = new Set(); for (let i = 0; i < 8; i++) { const s = E.state; assert.deepEqual([s.level, s.round, s.state], [i >> 2, i % 4, 'play']); assert.equal([...s.shown].sort().join(''), [...s.word].sort().join('')); assert.ok(!seen.has(s.word)); seen.add(s.word); E.answer(p, s.word, now); assert.equal(gifts.length, i + 1); if (i < 7) { assert.equal(E.state.state, 'ready'); E.answer(p, s.word, now); assert.match(last(mine), /não está acontecendo/); E.tick(now += 59000); assert.equal(E.state.state, 'ready'); E.tick(now += 1000); } }
assert.deepEqual(gifts, [...Array(4).fill('Event_ScrambleWord_Level_1'), ...Array(4).fill('Event_ScrambleWord_Level_2')]); assert.equal(E.state.state, 'closed'); assert.equal(last(out), 'O Scramble Words terminou.'); assert.ok(E.levels.every(l => l.words.every(w => !w.used)));
// Ninguém acerta: acaba em quinze minutos.
assert.ok(E.open(now)); assert.equal(E.open(now), false); E.tick(now + 14.9 * 60000); assert.equal(E.state.state, 'play'); E.tick(now + 15 * 60000); assert.equal(E.state.state, 'closed'); console.log('Scramble Words ok');
