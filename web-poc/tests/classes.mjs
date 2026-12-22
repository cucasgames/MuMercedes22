// Fotografa as 16 classes no cenário da seleção. Requer o servidor ligado (POC_URL). Uso: node tests/classes.mjs
import { URL0, wait, withChrome } from './chrome.mjs';
await withChrome(async open => {
  const p = await open(URL0 + '/?mundo=94'); await p.until('window.pronto', 90000);
  await p.ev(`document.getElementById('hud').hidden=true;cli.m._poc_view(14700,12277,330,-84.5,-80,35,2);window.fotos=[];1`);
  for (let k = 0; k < 16; k++) { await p.ev(`cli.m._poc_scene_actor(${k},14229.3,12360.4,80);1`); await wait(300); await p.ev(`new Promise(r=>requestAnimationFrame(()=>{const c=document.getElementById('tela'),o=document.createElement('canvas'),h=c.height,w=h*.5;o.width=w;o.height=h;cli.m._poc_frame(0,c.width,h);o.getContext('2d').drawImage(c,(c.width-w)/2,0,w,h,0,0,w,h);fotos.push(o);r(1)}))`); }
  await p.ev(`import('/client.js').then(()=>{document.body.innerHTML='';fotos.forEach(o=>{o.style='width:155px;height:310px;display:inline-block;vertical-align:top';document.body.append(o)})})`); await wait(400); await p.shot('classes.png');
});
