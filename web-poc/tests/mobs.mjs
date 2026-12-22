// Fotografa cada NPC e monstro de Lorencia, parado e andando, em uma folha. Uso: node tests/mobs.mjs [números]
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-mobs-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000);
  const only = process.argv.slice(2).map(Number), all = await p.ev(`import('/mobs.js').then(x=>x.LORENCIA)`), list = only.length ? only : all, shots = [];
  await p.ev(`document.getElementById('hud').hidden=true;cli.m._poc_look(135.5,128.5,620,-.785,.6);1`);
  for (const n of list) { await p.ev(`cli.type(${256 + n}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,0),1))`); await wait(350); const f = `mob-${n}.tmp.png`; await p.shot(f); shots.push([n, f]); }
  const html = shots.map(([n, f]) => `<div style="float:left;width:250px;height:230px;overflow:hidden;position:relative;font:16px sans-serif;color:#ff0"><img style="position:absolute;left:-195px;top:-70px;width:640px" src="data:image/png;base64,${fs.readFileSync('results/' + f).toString('base64')}"><b style="position:absolute;background:#000">${n}</b></div>`);
  for (let i = 0; i < html.length; i += 10) { const q = await open('about:blank'); await q.ev(`document.body.style.margin=0;document.body.innerHTML=${JSON.stringify(html.slice(i, i + 10).join(''))};1`); await wait(500); await q.shot(`moradores-${i / 10 + 1}.png`); }
  for (const [, f] of shots) fs.rmSync('results/' + f); console.log('ausentes:', await p.ev('cli.info.missing.join()'), p.errors);
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(0);
