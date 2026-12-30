// Pasta das texturas das peças de vestir. Uso: node tests/wear.mjs → results/wind.png
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-vestir-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, V = 0xFFFF;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); await p.ev(`document.getElementById('hud').hidden=true;cli.m._poc_look(134.6,129.4,330,-.785,.35);1`);
  const bad = [], got = () => // o Worker guarda aqui o que baixou
    p.ev(`caches.open('mu-poc-v1').then(c=>c.keys()).then(l=>l.map(r=>decodeURIComponent(new URL(r.url).pathname).toLowerCase()))`);
  const wear = async (cls, n) => { await p.ev(`cli.dressed(${cls},${JSON.stringify([V, V, ...[7, 8, 9, 10, 11].map(g => id(g, n)), V, ...Array(8).fill(0)])}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,20),1))`); await wait(700); };
  await wear(2, 12); await p.shot('wind.png'); const head = await p.ev(`import('/outfit.js').then(o=>[12,14].map(n=>o.outfit(2,{parts:['rosto','b','c','d','e']},[65535,65535,7*512+n,65535,65535,65535,65535,65535],{[7*512+n]:['x.bmd',0,0]}).parts.includes('rosto')))`); if (head.join() !== 'true,false') bad.push('rosto sob o elmo: ' + head); let l = await got();
  if (!l.some(f => /\/player\/upper_09\.ozj$/.test(f))) bad.push('Wind Armor não usou Player/upper_09'); if (l.some(f => /\/item\/.*upper_09\.ozj$/.test(f))) bad.push('Wind Armor buscou a textura preta de Item');
  await wear(1, 388); l = await got(); if (!l.some(f => /\/player\/upper_07b\.ozt$/.test(f))) bad.push('Crusader sem upper_07b');
  const miss = await p.ev('cli.info.missing.join()'); if (miss) bad.push('ausentes: ' + miss); console.log(bad.length ? bad : 'texturas de vestir ok', p.errors); return bad.length + p.errors.length;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code ? 1 : 0);
