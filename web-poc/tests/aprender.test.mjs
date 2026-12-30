// O aviso de quem não consegue aprender uma magia diz o motivo certo, e toda classe evoluída aprende tudo o que é dela. Uso: node tests/aprender.test.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { start } from '../server/server.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-aprender-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), who = (cls, evo, more = {}) => ({ cls, evo, level: 400, ml: 1400, str: 9e3, agi: 9e3, vit: 9e3, ene: 9e3, cmd: 9e3, items: {}, skills: [], ...more }), orb = i => ({ id: 12 * 512 + i, lv: 0, dur: 0 });
const say = (c, i) => s.skills.learn(c, orb(i));
assert.equal(say(who(1, 1), 13), '', 'Impale'); assert.equal(say(who(3, 2), 13), '', 'Impale no MG');
assert.match(say(who(1, 1), 19), /^Death Stab é para Blade Knight\. Faça antes a missão de evolução da 2ª classe\.$/); assert.match(say(who(1, 1), 12), /Blade Knight/); assert.match(say(who(1, 1), 44), /Blade Knight/);
assert.match(say(who(1, 1), 16), /^Sua classe não pode aprender Fire Slash\. Ela é de: Magic Gladiator\.$/); for (const i of [12, 19, 44]) assert.equal(say(who(1, 2), i), '');
let n = 0; for (let cls = 0; cls < 16; cls++) for (const d of s.items.defs.values()) if (s.items.teaches(d.id) && d.classes?.[cls]) { n++; const why = s.skills.learn(who(cls, 5), { id: d.id, lv: 0, dur: 0 }); assert.ok(!why || /já conhece/.test(why), `${cls} ${d.name}: ${why}`); }
console.log(`${n} aprendizados conferidos`); await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(0);
