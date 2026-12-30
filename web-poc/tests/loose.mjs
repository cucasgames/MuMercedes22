// Peças fora do corpo (bolsa, lojas, baú e chão), peças que não abriam e NPCs do mapa de Natal. Uso: node tests/loose.mjs → results/itens-soltos.png, vestido-N.png, natal.png
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-soltos-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, V = 0xFFFF;
// Elmos com cabeça, elmos com ponto sobrando no nome do modelo, ossos a mais, malha oculta, modelo próprio da bolsa, conjuntos da sorte, Imperial e Dominion.
const L = [[7, 12], [7, 45], [7, 106], [7, 109], [7, 65], [7, 70], [7, 291], [7, 325], [7, 362], [7, 417], [8, 222], [8, 246], [8, 318], [8, 404], [8, 59], [8, 60], [8, 61], [8, 73], [8, 65], [8, 70], [9, 65], [9, 176], [8, 406], [8, 412], [8, 419], [8, 428], [8, 435], [7, 428], [10, 406], [9, 428], [0, 5], [2, 6]]
  .map(([g, i]) => ({ ...s.items.view({ id: id(g, i), lv: 0, dur: 1 }), id: id(g, i), name: s.items.defs.get(id(g, i)).name, cls: 0 }));
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); const bad = [];
  const got = () => p.ev(`caches.open('mu-poc-v1').then(c=>c.keys()).then(l=>l.map(r=>decodeURIComponent(new URL(r.url).pathname).toLowerCase()))`), before = new Set(await got());
  const fail = await p.ev(`(async()=>{const c=document.createElement('canvas');c.id='folha';c.width=1280;c.height=460;c.style='position:fixed;inset:0;z-index:99999';document.body.append(c);const x=c.getContext('2d');x.fillStyle='#38506a';x.fillRect(0,0,1280,460);x.font='11px sans-serif';const bad=[];let n=0;
    for(const o of ${JSON.stringify(L)}){const X=n%16*80,Y=Math.floor(n++/16)*112;try{const k=await cli.good(o,0);await new Promise(r=>setTimeout(r,20));const im=cli.icon(k,o,60,80,10,1),t=document.createElement('canvas');if(!im.data.some((v,i)=>i%4===3&&v>99))bad.push(o.name+' vazio');t.width=im.width;t.height=im.height;t.getContext('2d').putImageData(im,0,0);x.drawImage(t,X,Y+8)}catch(e){bad.push(o.name+': '+e.message)}x.fillStyle='#fff';x.fillText(o.name.slice(0,13),X+2,Y+106)}return bad})()`);
  bad.push(...fail); const fresh = (await got()).filter(f => !before.has(f)), flesh = fresh.filter(f => /\/(skin_|level|hqskin|hqlevel|hqhair|hair_|nude_)[^/]*$/.test(f)); if (flesh.length) bad.push('parte do corpo na bolsa: ' + flesh);
  for (const f of ['armor_inventory60', 'armormale61_inventory', 'armormale62_inventory', 'armormale74_inven']) if (!fresh.some(u => u.endsWith(`/player/${f}.bmd`))) bad.push('sem o modelo da bolsa ' + f);
  await p.shot('itens-soltos.png'); await p.ev(`document.getElementById('folha').remove();document.getElementById('hud').hidden=true;cli.m._poc_look(134.6,129.4,330,-.785,.35);1`);
  for (const [cls, i] of [[1, 222], [1, 318], [1, 406], [1, 428], [2, 65]]) { await p.ev(`cli.dressed(${cls},${JSON.stringify([V, V, ...[7, 8, 9, 10, 11].map(g => s.items.defs.has(id(g, i)) ? id(g, i) : V), V, ...Array(8).fill(0)])}).then(k=>(cli.m._poc_scene_actor(k,13550,12850,20),1))`).catch(e => bad.push(`conjunto ${i}: ${e.message}`)); await wait(700); await p.shot(`vestido-${i}.png`); }
  // NPCs do mapa de Natal: 465 a 475. As imagens dos oito Papais Noéis só existem com número (0x016184CF).
  const noel = await p.ev(`(async()=>{const l=cli.info.missing,out=[];for(const n of [465,467,468,469,470,471,472,473,474,475]){const a=l.length;await cli.type(256+n).catch(e=>l.push('ERRO '+e.message));if(l.length>a)out.push(n+': '+l.slice(a).join())}return out})()`); bad.push(...noel);
  const q = await open(`http://localhost:${s.port}/?mundo=63`); await q.until('window.pronto', 60000); await q.ev(`document.getElementById('hud').hidden=true;cli.m._poc_look(222.5,24.5,450,-.785,.35);Promise.all([[468,222,22]].map(([n,x,y])=>cli.type(256+n).then(k=>cli.m._poc_scene_actor(k,x*100+50,y*100+50,20)))).then(()=>1)`); await wait(1500); await q.shot('natal.png');
  const miss = await p.ev('cli.info.missing.join()'); if (miss) bad.push('ausentes: ' + miss); console.log(bad.length ? bad : 'peças soltas, conjuntos e Natal ok', p.errors); return bad.length + p.errors.length;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code ? 1 : 0);
