// Efeitos permanentes no corpo dos monstros (névoa do Poison, olhos, faíscas, chamas) e as vozes de quem não estava na tabela geral. Uso: node tests/vivos.mjs [números]
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-vivos-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000);
  const only = process.argv.slice(2).map(Number), list = only.length ? only : [39, 36, 41, 45, 40, 63, 12, 291, 561, 448], shots = [], live = await p.ev(`fetch('/magias/vivos.json').then(r=>r.json())`);
  await p.ev(`document.getElementById('hud').hidden=true;cli.m._poc_look(135.5,128.5,900,-.785,.6);1`); await p.ev(`import('/skills.js').then(x=>x.loadEffects(cli)).then(()=>1)`); await p.until('!!cli.m.vivo', 30000);
  for (const n of list) { assert.notEqual(live[n], undefined, 'sem efeito gravado: ' + n); await p.ev(`cli.type(${256 + n}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,0),1))`); await p.until('cli.m._magic_bodies()>0', 15000); await wait(900); const f = `vivo-${n}.tmp.png`; await p.shot(f); shots.push([n, f]); }
  const quiet = await p.ev(`cli.type(${256 + 3}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,0),new Promise(r=>setTimeout(()=>r(cli.m._magic_bodies()),900))))`); assert.equal(quiet, 0, 'aranha não tem efeito');
  const html = shots.map(([n, f]) => `<div style="float:left;width:250px;height:290px;overflow:hidden;position:relative;font:16px sans-serif;color:#ff0"><img style="position:absolute;left:-195px;top:-50px;width:640px" src="data:image/png;base64,${fs.readFileSync('results/' + f).toString('base64')}"><b style="position:absolute;left:4px;top:2px">${n}</b></div>`);
  const q = await open('about:blank'); await q.ev(`document.body.style.margin=0;document.body.innerHTML=${JSON.stringify(html.join(''))};1`); await wait(500); await q.shot('monstros-vivos.png'); for (const [, f] of shots) fs.rmSync('results/' + f);
  // Vozes: o Cursed Wizard (34) grita como gente; o Berserker (350) usa o som que o mapa toca.
  const cry = await p.ev(`(async()=>{const {MOBS}=await import('/mobs.js');cli.m.voz(34,4,135,128);const a=cli.info.shouts.last;cli.m.voz(537,4,135,128);cli.m.voz(534,4,135,128);return [a,cli.info.shouts.last,MOBS[350].cries,MOBS[340].cries[4]]})()`);
  assert.equal(cry[0], 'Sound/pMaleDie.wav'); assert.equal(cry[1], 'Sound/pFemaleScream2.wav'); assert.match(cry[2][4], /ber_death/); assert.match(cry[3], /darkelf_death/); assert.deepEqual(p.errors, []); console.log('ok', shots.length, 'monstros;', cry.flat().length, 'vozes');
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(0);
