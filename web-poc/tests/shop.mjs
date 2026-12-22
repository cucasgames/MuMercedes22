// Loja: conversa com o NPC, abre a janela, confere abas, dica e preço, compra e vende de verdade, e fotografa.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { findNear } from '../server/world.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-loja-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('loja', PASS); if (s.accounts.create(s.accounts.data.loja, 'Freguês'.replace('ê', 'e'), 1)) throw new Error('criação');
const char = s.accounts.data.loja.chars[0], npc = n => s.mobs.list.find(m => m.type === 256 + n), amy = npc(253), hanzo = npc(251); { let best = null; for (let y = amy.y - 9; y <= amy.y + 9; y++) for (let x = amy.x - 9; x <= amy.x + 9; x++) { const d = Math.max(Math.abs(x - amy.x), Math.abs(y - amy.y)), r = d >= 7 && s.world.walkable(x, y) && findNear(s.world, x, y, amy.x, amy.y, 5); if (r?.length && (!best || r.length < best.n)) best = { n: r.length, x, y }; } console.log('NPC', amy.x, amy.y, 'começo', best); char.x = best.x; char.y = best.y; }
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'loja',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
  await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })');
  try {
    const fire = (types, [x, y], button = 0) => p.ev(`(()=>{tela.setPointerCapture=()=>{};for(const t of ${JSON.stringify(types)})tela['on'+t]({clientX:${x},clientY:${y},button:${button},pointerId:1,preventDefault(){}});return 1})()`), at = i => p.ev(`H.store.rect(${i})`), bag = i => p.ev(`H.bag.rect(${i})`), click = async (xy, b) => { await fire(['pointermove', 'pointerdown', 'pointerup'], xy, b); await wait(500); };
    const said = () => p.ev(`(()=>{const o=[];const w=n=>{if(n.plain!==undefined)o.push(n.plain);if(n.isClip)n.order.forEach(w)};w(H.S.root);return o.join('|')})()`), zen = () => char.zen, count = (id, lv = 0) => Object.values(char.items).filter(i => i.id === id && i.lv === lv).reduce((t, i) => t + i.dur, 0);
    char.zen = 100000; await wait(1500);
    // Clique no NPC longe: o personagem anda até ele e a loja abre sozinha.
    const SPOT = `(()=>{const m=cli.m;for(let y=.1;y<.8;y+=.02)for(let x=.2;x<.8;x+=.02){const i=m._poc_pick(x,y);if(i===${amy.id})return [x*innerWidth,y*innerHeight]}return null})()`, spot = await p.ev(SPOT); if (spot) await fire(['pointermove', 'pointerdown', 'pointerup'], spot); else await p.ev(`H.talk(${amy.id});1`); console.log('clique no NPC:', !!spot);
    await p.until('H.store.open && H.bag.open', 15000); await wait(3500); await fire(['pointermove'], [5, 5]); await wait(400); await p.shot('loja-pocoes.png');
    await fire(['pointermove'], await at(3)); await wait(700); assert.ok((await said()).includes('Preço de compra: 1,500 zen'), 'sem preço'); await p.shot('loja-dica.png');
    const big = 14 * 512 + 3, had = count(big); await click(await at(3)); await click(await at(3), 2); assert.equal(count(big), had + 2); assert.equal(zen(), 97000);
    char.zen = 10; await click(await at(3)); assert.equal(count(big), had + 2); assert.ok((await said()).includes('Zen insuficiente')); char.zen = 97000;
    // Venda: pega na mochila e solta na loja.
    const place = +Object.keys(char.items).find(k => +k >= 12 && char.items[k].id === big), units = char.items[place].dur; await click(await bag(place)); await click(await at(60)); assert.equal(char.items[place], undefined); assert.equal(zen(), 97000 + Math.floor(units * 1500 / 3 / 10) * 10);
    // Clique de verdade no NPC visível.
    await p.ev('H.store.close();H.bag.toggle(false);1'); await wait(1200); const seen = await p.ev(SPOT); assert.ok(seen, 'NPC fora da tela'); await fire(['pointermove'], seen); await wait(400); await p.shot('loja-npc.png'); await fire(['pointermove', 'pointerdown', 'pointerup'], seen); await p.until('H.store.open && H.bag.open', 8000);
    // Afastar fecha a janela; o ferreiro tem armas e escudos.
    await p.ev('H.store.close();1'); char.items = Object.fromEntries(Object.entries(char.items).filter(([k]) => +k < 12)); char.zen = 500000; Object.assign([...s.players.values()][0], { x: hanzo.x, y: hanzo.y + 2 }); await p.ev(`H.talk(${hanzo.id});1`); await wait(300); const live = [...s.players.values()][0]; live.seen.add(hanzo.id); await p.ev(`H.talk(${hanzo.id});1`); await p.until('H.store.open', 8000); await wait(4000);
    await click(await at(76)); assert.equal(count(5), 0); const blade = Object.values(char.items).find(i => i.id < 512 && i.lv === 3); assert.ok(blade, 'espada não veio'); assert.equal(zen(), 500000 - 86400); await fire(['pointermove'], await at(76)); await wait(800); await p.shot('loja-ferreiro.png');
    // Comando de teste dos brilhos, pela conversa.
    await p.ev('H.store.close();H.bag.toggle(false);1'); const say = t => p.ev(`(()=>{const b=new TextEncoder().encode(' '+${JSON.stringify(t)});b[0]=3;cli.withBytes(b,(p,n)=>cli.m._poc_send(p,n));return 1})()`);
    await say('/teste 15 exc'); await wait(5000); assert.ok(Object.entries(char.items).filter(([k]) => +k < 7).every(([, i]) => i.lv === 15 && (i.exc || i.id >> 9 === 12)), JSON.stringify(char.items)); assert.ok((await said()).includes('+15 excelente')); await p.shot('teste-15-excelente.png');
    console.log('ausentes:', await p.ev('cli.info.missing'), 'erros nas telas:', await p.ev('H.vm.errors.slice(0,8)')); assert.equal(await p.ev('H.vm.errors.length'), 0); assert.deepEqual(p.errors, []); console.log('Loja: tudo certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('loja-falha.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
