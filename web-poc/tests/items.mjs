// Itens: abre o inventário, confere dica, troca de lugar, recusa e roupa vista pelo outro jogador, e fotografa.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-hud-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
for (const [k, n, c, x, y] of [['huda', 'Cavaleiro', 1, 135, 128], ['hudb', 'Fada', 2, 137, 128], ['hudc', 'Campeador', 1, 80, 140]]) { await s.accounts.add(k, PASS); if (s.accounts.create(s.accounts.data[k], n, c)) throw new Error('criação'); Object.assign(s.accounts.data[k].chars[0], { x, y }); }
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
    await a.front(); const at = p => a.ev(`H.bag.rect(${p})`), fire = (types, [x, y], button = 0) => a.ev(`(()=>{tela.setPointerCapture=()=>{};for(const t of ${JSON.stringify(types)})tela['on'+t]({clientX:${x},clientY:${y},button:${button},pointerId:1,preventDefault(){}});return 1})()`), move = p => fire(['pointermove'], p), click = async (p, b) => { await fire(['pointermove', 'pointerdown', 'pointerup'], await at(p), b); await wait(400); };
    const mine = s.accounts.data.huda.chars[0].items, has = async p => !!(await a.ev(`!!H.bag.bag[${p}]`)), said = () => a.ev(`(()=>{const o=[];const w=n=>{if(n.plain!==undefined)o.push(n.plain);if(n.isClip)n.order.forEach(w)};w(H.S.root);return o.join('|')})()`), kind = p => p.ev(`(()=>{const me=cli.m._poc_stat(15);return cli.worn.get(${p === a ? 'me' : '[...cli.worn.keys()].find(k=>k!==me)'})})()`);
    await wait(3000); await a.shot('itens-equipado.png');
    // A tecla I abre e fecha; o clique na janela não faz andar.
    await key(a, 'i', 73); await wait(2500); assert.equal(await a.ev('H.bag.open'), true); await move([5, 5]); await wait(300); await a.shot('itens-inventario.png'); const steps = await a.ev('cli.m._poc_stat(12)');
    await move(await at(0)); await wait(600); await a.shot('itens-dica.png'); const tip = await said(); for (const x of ['Lighting Sword +9', '86 ~ 94']) assert.ok(tip.includes(x), 'falta na dica: ' + x); assert.ok(!tip.includes('(faltam'));
    // Pegar, levar, ver as casas pintadas e soltar. O outro jogador vê a armadura sair e voltar.
    const armor = mine[3]; assert.match(await kind(b), new RegExp(',' + armor.id + ',')); await click(3); assert.ok(await a.ev('!!H.bag.held')); await move(await at(13)); await wait(300); await a.shot('itens-nao-cabe.png'); await move(await at(53)); await wait(300); await a.shot('itens-levando.png');
    await click(53); assert.equal(await a.ev('H.bag.held'), null); const spot = Object.keys(mine).find(k => mine[k] === armor); assert.ok(+spot >= 12); await wait(600); assert.doesNotMatch(await kind(b), new RegExp(',' + armor.id + ',')); await wait(600); await a.shot('itens-sem-armadura.png');
    await click(+spot, 2); await wait(500); assert.equal(mine[3], armor); assert.match(await kind(b), new RegExp(',' + armor.id + ',')); // botão direito veste
    // Espada que pede mais força do que a pessoa tem: sai do corpo e volta (FREE_STATS).
    await click(0, 2); const sword = Object.keys(mine).find(k => mine[k].id === 14); assert.ok(+sword >= 12); await click(+sword, 2); await wait(300); assert.equal(mine[0]?.id, 14); await click(0, 2); await wait(300);
    await click(12, 2); assert.equal(mine[0]?.id, 1); assert.ok(await has(0)); // a espada curta da loja serve
    // Arrastar sem soltar o botão, largar fora da janela e fechar com Esc.
    const small = +Object.keys(mine).find(k => mine[k].id === 14 * 512); await fire(['pointermove', 'pointerdown'], await at(small)); await move(await at(75)); await fire(['pointerup'], await at(75)); await wait(400); assert.equal(mine[75]?.id, 14 * 512);
    await click(75); await fire(['pointermove', 'pointerdown', 'pointerup'], [300, 200]); await wait(300); assert.equal(await a.ev('H.bag.held'), null); assert.equal(mine[75], undefined); assert.ok([...s.loots.values()].some(l => l.it?.id === 14 * 512), 'não caiu no chão'); assert.equal(await a.ev('cli.m._poc_stat(12)'), steps, 'andou com a janela aberta');
    const cost = await a.ev(`(async()=>{const f=H.frame,t=[];H.frame=(...x)=>{const s=performance.now();f(...x);t.push(performance.now()-s)};await new Promise(r=>setTimeout(r,2000));H.frame=f;t.sort((p,q)=>p-q);return {quadros:t.length,mediaMs:t.reduce((p,q)=>p+q,0)/t.length,p95Ms:t[t.length*.95|0]}})()`); console.log('janela aberta:', cost);
    await key(a, 'Escape', 27); await wait(300); assert.equal(await a.ev('H.bag.open'), false);
    // As 16 classes com o conjunto de teste: na cidade (armas nas costas) e no campo (armas na mão).
    const sets = s.rules.classes.map(c => { const h = { ...c, cls: c.id, level: 1 }; s.items.equip(h); const l = s.items.look(h); return [...l.map(v => v[0]), ...l.map(v => v[1])]; });
    for (const [p, file] of [[a, 'itens-classes-cidade.jpg'], [await join(open, 'hudc'), 'itens-classes-campo.jpg']]) { await p.front(); await p.ev(`(async()=>{const m=cli.m,me=m._poc_stat(15),sheet=document.createElement('canvas');sheet.width=1280;sheet.height=1280;const g=sheet.getContext('2d'),sets=${JSON.stringify(sets)};m._poc_camera(0,0,.45);
      for(let c=0;c<16;c++){m._poc_dress(me,await cli.dressed(c,sets[c]));await new Promise(r=>setTimeout(r,350));m._poc_frame(0,tela.width,tela.height);const n=Math.min(tela.width,tela.height)*.62;g.drawImage(tela,(tela.width-n)/2,(tela.height-n)*.5,n,n,c%4*320,(c>>2)*320,320,320)}
      return sheet.toDataURL('image/jpeg',.9)})()`).then(d => fs.writeFileSync('results/' + file, Buffer.from(d.split(',')[1], 'base64'))); }
    console.log('ausentes:', await a.ev('cli.info.missing'));
    console.log('erros nas telas:', await a.ev('H.vm.errors.slice(0,8)')); assert.equal(await a.ev('H.vm.errors.length'), 0); assert.deepEqual(a.errors, []); assert.deepEqual(b.errors, []); console.log('Itens: tudo certo'); return 0;
  } catch (e) { console.error(e, a.errors, b.errors); await a.shot('itens-falha.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
