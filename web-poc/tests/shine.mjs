// Fotografa uma roupa em cada nível de brilho, lado a lado. Uso: node tests/shine.mjs [saida.png] [classe] [oito itens grupo.índice, ou - para vazio]
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const [out = 'brilho-niveis.png', cls = '1', ...gear] = process.argv.slice(2), LEVELS = [0, 3, 5, 7, 9, 11, 13, 15];
const ids = Array.from({ length: 8 }, (_, i) => (gear.length ? gear : ['0.20', '6.13', '7.1', '8.1', '9.1', '10.1', '11.1', '-'])[i] ?? '-').map(t => t === '-' ? 0xFFFF : +t.split('.')[0] * 512 + +t.split('.')[1]);
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-shine-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); await p.ev(`document.getElementById('hud').hidden=true;cli.m._poc_look(135.5,128.5,560,-.785,.45);1`); const shots = [];
  for (const lv of LEVELS) { await p.ev(`cli.dressed(${cls},${JSON.stringify([...ids, ...Array(8).fill(lv)])}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,20),1))`); await wait(400); const f = `brilho-${lv}.tmp.png`; await p.shot(f); shots.push(f); }
  const html = shots.map((f, i) => `<div style="float:left;width:310px;height:312px;overflow:hidden;position:relative;font:bold 20px sans-serif;color:#ff0"><img style="position:absolute;left:-485px;top:-125px" src="data:image/png;base64,${fs.readFileSync('results/' + f).toString('base64')}"><b style="position:absolute;background:#000;padding:2px 6px">+${LEVELS[i]}</b></div>`).join('');
  const q = await open('about:blank'); await q.ev(`document.body.style="margin:0;overflow:hidden";document.body.innerHTML=${JSON.stringify(html)};1`); await wait(500); await q.shot(out);
  for (const f of shots) fs.rmSync('results/' + f); console.log('ausentes:', await p.ev('cli.info.missing.join()'), 'erros:', p.errors); return p.errors.length;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code ? 1 : 0);
