// Viagem na página: tela de espera, janela M, portão e volta. Uso: node tests/travel.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-viagem-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('viagem', PASS); assert.equal(s.accounts.create(s.accounts.data.viagem, 'Viajante', 1), null); const c = s.accounts.data.viagem.chars[0]; Object.assign(c, { level: 130, zen: 200000 });
const until = async f => { for (let i = 0; !f(); i++) { if (i > 100) throw new Error('tempo esgotado: ' + f); await wait(50); } };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'viagem',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
    await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await wait(1500);
    const P = [...s.players.values()][0]; c.zen = 200000; s.purse(P); await wait(200); await p.ev('H.hotkey(77);1'); await wait(900); assert.ok(await p.ev('H.trip.open'));
    const click = async ([x, y]) => { await p.ev(`(()=>{tela.setPointerCapture=()=>{};for(const t of ['pointermove','pointerdown','pointerup'])tela['on'+t]({clientX:${x},clientY:${y},button:0,pointerId:1,preventDefault(){}});return 1})()`); await wait(400); };
    await p.shot('viagem-janela.tmp.png');
    await click([260, 157]); assert.deepEqual(await p.ev(`JSON.parse(localStorage.getItem('mapas-favoritos'))`), [3]); await p.shot('viagem-favorito.png'); // marca Noria
    await click([105, 226]); await until(() => P.zone.n === 2); await p.until('H.map.map === 2 && document.getElementById("espera").hidden', 30000); await wait(300); assert.equal(c.zen, 197500); assert.equal(await p.ev('H.trip.open'), false); // clica em Devias 2
    const mem = [], go = async (n, shot) => { P.hp = 1e6; await p.ev(`(()=>{const e=document.getElementById('espera');window.viu=false;window.olho?.disconnect();(window.olho=new MutationObserver(()=>{if(!e.hidden)window.viu=true})).observe(e,{attributes:true});return 1})()`); const t = Date.now(); s.travel(P, s.maps.land(s.maps.exit(s.maps.warps.get(n).gate))); await p.until('window.viu', 15000); await wait(250); if (shot) await p.shot('viagem-espera.png'); await p.until('document.getElementById("espera").hidden', 60000); await wait(1200); assert.ok(!P.travel); assert.equal(await p.ev('H.map.map'), P.zone.n); mem.push([P.zone.n, Date.now() - t - 1450, await p.ev('Math.round(cli.m._poc_stat(5)/1048576)'), await p.ev('Math.round(cli.m._poc_stat(6)/1048576)')]); };
    for (const [i, n] of [3, 4, 10, 14, 4, 3].entries()) { if (!s.maps.warps.has(n)) continue; await go(n, !i); await p.shot(`viagem-${P.zone.n}.tmp.png`); }
    console.log('mapa, ms, WASM MB, GPU MB:', JSON.stringify(mem)); console.log('faltando:', JSON.stringify(await p.ev('cli.info.missing'))?.slice(0, 500));
    assert.equal(await p.ev('H.vm.errors.length'), 0, await p.ev('String(H.vm.errors[0]).slice(0,400)')); assert.deepEqual(p.errors, []); console.log('viagem: certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('viagem-erro.tmp.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
