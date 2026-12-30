// Todo texto de missão tem tradução: nomes, falas, capítulos e conversas das evoluções. Uso: node tests/missions-pt.test.mjs
import fs from 'node:fs'; import path from 'node:path'; import assert from 'node:assert/strict'; import { fileURLToPath } from 'node:url';
import { openLang } from '../tools/lang.mjs'; import { translated } from '../server/missions-pt.mjs';
const root = fileURLToPath(new URL('../../', import.meta.url)), L = openLang(path.join(root, 'MuClient')), rows = f => new TextDecoder('euc-kr').decode(L.read(f)).split(/\r?\n/).map(l => l.split('\t')), lost = new Set(); let n = 0;
const see = s => { s = s?.trim(); if (!s || /^undefined$/i.test(s)) return; n++; if (!translated(s)) lost.add(s); }, xml = f => fs.readFileSync(path.join(root, 'MuServer/Data', f), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), main = new Set();
for (const f of ['Quests/MuQuest.xml', 'Quests/GuideQuest.xml', 'ClassQuest.xml']) for (const [, a] of xml(f).matchAll(/<QuestInfo ([^>]*)>/g)) { see(/\bName="([^"]*)"/.exec(a)[1].replace(/&apos;/g, "'").replace(/&amp;/g, '&')); if (f.includes('MuQuest')) main.add(/\bIndex="(\d+)"/.exec(a)[1]); }
for (const r of rows('muqueststring(kor).txt')) if (main.has(r[3])) see(r[1]); for (const r of rows('guidequeststring(kor).txt')) if (+r[3] === -1) see(r[1]);
for (const [i, text, ...v] of rows('dialog(kor).txt')) if (/^\s*\d+\s*$/.test(i)) { see(text); for (let k = 0; k + 2 < v.length && v[k].trim() !== ''; k += 3) see(v[k + 2]); }
assert.deepEqual([...lost], [], 'textos sem tradução'); assert.ok(n > 1500, 'textos conferidos: ' + n); console.log('textos de missões: ok,', n);
