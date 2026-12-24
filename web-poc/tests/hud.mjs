// HUD: entra no jogo com uma conta temporária, confere barras, menus, minimapa, conversa e nomes, e fotografa.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-hud-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
for (const [k, n, c, x] of [['huda', 'Cavaleiro', 1, 135], ['hudb', 'Fada', 2, 137]]) { await s.accounts.add(k, PASS); if (s.accounts.create(s.accounts.data[k], n, c)) throw new Error('criação'); Object.assign(s.accounts.data[k].chars[0], { x, y: 128 }); }
async function join(open, account) {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'${account}',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
  await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000);
  await p.ev('telas.then(h => { window.H = h; return 1; })'); return p;
}
const key = (p, k, code) => p.ev(`['keydown','keyup'].forEach(t=>(document.activeElement??document.body).dispatchEvent(new KeyboardEvent(t,{key:'${k}',keyCode:${code},bubbles:true,cancelable:true})));1`);
const code = await withChrome(async open => {
  const a = await join(open, 'huda'), b = await join(open, 'hudb');
  try {
    await a.front(); await a.until('cli.m._poc_stat(14) === 2'); await wait(3000); await a.shot('hud-lorencia.png');
    const text = await a.ev(`(()=>{const o=[];const w=n=>{if(n.visible===false)return;if(n.plain!==undefined)o.push(n.plain);if(n.isClip)n.order.forEach(w)};w(H.S.root);return o.filter(Boolean)})()`); console.log(text.join(' | '));
    const has = t => assert.ok(text.some(x => x.includes(t)), 'falta no HUD: ' + t); has('Lorencia'); has('Fada'); for (const t of ['SCORE', 'dd/55', 'Map Name']) assert.ok(!text.some(x => x.includes(t)), 'sobrou exemplo: ' + t);
    // Tab abre o minimapa.
    await key(a, 'Tab', 9); await wait(2500); await a.shot('hud-minimapa.png'); assert.equal(await a.ev('H.S.map'), true); await key(a, 'Tab', 9); await wait(300); assert.equal(await a.ev('H.S.map'), false);
    // Enter abre a conversa; a mensagem chega ao outro jogador e vira balão.
    await key(b, 'Enter', 13); await wait(300); assert.equal(await b.ev('document.activeElement.id'), 'escrita'); await b.ev(`escrita.value='Olá, Lorencia! <b>';escrita.oninput();1`); await key(b, 'Enter', 13); await wait(800); await a.shot('hud-conversa.png');
    assert.equal(await b.ev('document.getElementById("escrita").hidden'), true); assert.ok(await a.ev(`(()=>{let n=0;const w=k=>{if(k.plain?.includes('Olá, Lorencia! <b>'))n++;if(k.isClip)k.order.forEach(w)};w(H.S.root);return n})()`) >= 2, 'a conversa não chegou');
    // Clicar na barra de baixo não faz o personagem andar; no chão, faz.
    const steps = () => a.ev('cli.m._poc_stat(12)'), n0 = await steps(); await a.ev(`(()=>{const c=tela;for(const t of ['pointerdown','pointerup'])c['on'+t]({clientX:innerWidth/2,clientY:innerHeight-20,button:0,pointerId:1,preventDefault(){}});return 1})()`).catch(() => {}); await wait(700); assert.equal(await steps(), n0, 'andou ao clicar no HUD');
    await a.ev(`cli.m._poc_click(.15,.15)`); await wait(900); assert.ok(await steps() > n0, 'não andou');
    // O NPC sob o ponteiro mostra o nome.
    await wait(2500); const npc = await a.ev(`(()=>{for(let y=.2;y<.7;y+=.02)for(let x=.02;x<.98;x+=.01){const i=cli.m._poc_pick(x,y);if(i&&cli.m.HEAPF64[(cli.m._poc_labels(i)>>3)+2]>=256&&x*innerWidth>360){tela.onpointermove({clientX:x*innerWidth,clientY:y*innerHeight});return [i,x,y]}}return null})()`); assert.ok(npc, 'nenhum NPC à vista'); await a.until(`(()=>{let k=0;const w=n=>{if(!n.visible)return;if(n.name==='_txName')k++;if(n.isClip)n.order.forEach(w)};w(H.S.root);return k})()`, 8000); await a.shot('hud-npc.png');
    const mark = await a.ev(`(()=>{const o=[];const w=n=>{if(!n.visible)return;if(n.name==='_txName')o.push(n.plain);if(n.isClip)n.order.forEach(w)};w(H.S.root);return o})()`); console.log('alvo:', mark); assert.equal(mark.length, 1); assert.ok(mark[0]);
    // Custo do HUD parado e andando.
    const cost = await a.ev(`(async()=>{const f=H.frame,t=[];H.frame=(...x)=>{const s=performance.now();f(...x);t.push(performance.now()-s)};await new Promise(r=>setTimeout(r,2500));H.frame=f;t.sort((p,q)=>p-q);return {quadros:t.length,mediaMs:t.reduce((p,q)=>p+q,0)/t.length,p95Ms:t[t.length*.95|0],fps:medida.fps}})()`); console.log(cost);
    console.log('erros nas telas:', await a.ev('H.vm.errors.slice(0,8)')); assert.equal(await a.ev('H.vm.errors.length'), 0); assert.deepEqual(a.errors, []); assert.deepEqual(b.errors, []); console.log('HUD: tudo certo'); return 0;
  } catch (e) { console.error(e, a.errors, b.errors); await a.shot('hud-lorencia.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
