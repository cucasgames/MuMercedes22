// Folha do brilho dos excelentes, dos conjuntos e das auras de +10 a +15. Uso: node tests/auras.mjs → results/excelente-conjunto.png e results/auras.png
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-auras-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, V = 0xFFFF;
const suit = (cls, n, lv, name, weapon = V) => ({ cls, name, ids: [weapon, V, ...[7, 8, 9, 10, 11].map(g => id(g, n)), V, ...Array(8).fill(lv)] });
const EXC = 16, SET = 32, DK = 1, sword = id(0, 14);
const SHEETS = [
  ['excelente-conjunto.png', [suit(DK, 1, 0, 'Dragon +0'), suit(DK, 1, EXC, 'Excelente +0'), suit(DK, 1, EXC | 9, 'Excelente +9'), suit(DK, 1, SET, 'Conjunto +0'), suit(DK, 1, SET | 9, 'Conjunto +9'), suit(2, 10, 0, 'Vine +0'), suit(2, 10, EXC, 'Excelente +0'), suit(2, 10, SET, 'Conjunto +0')], 20, 900],
  ['auras.png', [suit(DK, 1, 9, '+9', sword), suit(DK, 1, 10, '+10', sword), suit(DK, 1, 11, '+11', sword), suit(DK, 1, 12, '+12', sword), suit(DK, 1, 13, '+13', sword), suit(DK, 1, 15, '+15', sword), suit(0, 3, 15, 'Legendary +15'), suit(2, 14, 15 | EXC, 'Excelente +15')], 20, 9000]];
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); await p.ev(`document.getElementById('hud').hidden=true;1`);
  for (const [out, list, turn, ms] of SHEETS) {
    const shots = []; await p.ev(`cli.m._poc_look(135.5,128.5,620,-.785,.45);1`);
    for (const k of list) { await p.ev(`cli.dressed(${k.cls},${JSON.stringify(k.ids)}).then(n=>(cli.m._poc_scene_actor(n,13550,12850,${turn}),1))`); await wait(ms); await p.shot('t.tmp.png'); shots.push([fs.readFileSync('results/t.tmp.png').toString('base64'), k.name]); }
    const html = shots.map(([b, n]) => `<div style="float:left;width:25%;height:50%;overflow:hidden;position:relative;font:bold 13px sans-serif;color:#ff0"><img style="position:absolute;left:50%;margin-left:-630px;top:-140px" src="data:image/png;base64,${b}"><span style="position:relative">${n}</span></div>`).join('');
    const q = await open('about:blank'); await q.ev(`document.documentElement.style.height='100%';document.body.style="margin:0;overflow:hidden;height:100%";document.body.innerHTML=${JSON.stringify(html)};1`); await wait(500); await q.shot(out);
  }
  fs.rmSync('results/t.tmp.png'); console.log('ausentes:', await p.ev('cli.info.missing.join()'), 'erros:', p.errors); return p.errors.length;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code ? 1 : 0);
