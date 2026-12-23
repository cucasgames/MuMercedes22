// Treinador de bichos na página: tela GuardianMix, as seis misturas, conserto e o botão da montaria. Uso: node tests/trainer.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-treinador-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('doma', PASS); s.accounts.create(s.accounts.data.doma, 'Domador', 1); const c = s.accounts.data.doma.chars[0]; Object.assign(c, { cls: 4, level: 400, ml: 800, evo: 5, str: 2000, agi: 2000, cmd: 2000, map: 0, x: 135, y: 125 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'doma',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.f = h.stable; return 1; })'); const P = [...s.players.values()][0];
    const it = (g, i, dur = 1, more = {}) => ({ id: id(g, i), lv: 0, skill: 0, luck: 0, opt: 0, dur, ...more }), pay = [it(14, 13, 30), it(14, 14, 30), it(14, 22, 20), it(12, 15, 5)], ride = '[...H.S.live].find(k=>k.name==="mcRide").o._visible';
    const fill = list => { for (const k of Object.keys(c.items)) if (+k >= 12) delete c.items[k]; const at = list.map(o => s.items.put(c, o)); assert.ok(at.every(k => k >= 12), 'coube'); c.zen = 2e8; c.ruud = 0; s.purse(P); return at; }, press = async (x, y) => { for (const [t, e] of [['mouseMoved', {}], ['mousePressed', { button: 'left', clickCount: 1 }], ['mouseReleased', { button: 'left', clickCount: 1 }]]) { await p.mouse(t, x, y, e); await wait(120); } };
    fill(pay); await wait(400); assert.equal(await p.ev(ride), false); const n = s.mobs.spawn(226, P.x + 1, P.y + 1, 1, 0); Object.assign(n, { zone: P.zone }); s.trainer.talk(P, n); await p.until('f.open', 20000); await wait(1200); await p.shot('treinador.png');
    const mix = async (k, at) => { await p.ev(`f.mix.send('SelectTab',${k});1`); await wait(300); await p.ev(`f.grab(${at});1`); await p.until('f.quote', 6000); await wait(1000); return JSON.parse(await p.ev('JSON.stringify([f.quote.rate,f.quote.short,f.icons.size])')); };
    let at = fill([it(13, 31), ...pay]); await wait(300); assert.deepEqual(await mix(0, at[0]), [50, false, 6]); await p.shot('treinador-reviver.png');
    at = fill([it(12, 471, 200, { lv: 12, gua: { o: [0, 1, 2], e: 1 } }), it(14, 498), ...pay]); await wait(300); assert.equal((await mix(4, at[0]))[0], 70); await p.shot('treinador-evoluir.png');
    // Subir o Guardião clicando no botão da tela e respondendo sim.
    at = fill([it(12, 471, 200, { gua: { o: [0], e: 1 } }), it(14, 467, 50), it(14, 16, 30)]); await wait(300); await mix(2, at[0]); await p.shot('treinador-nivel.png'); await p.ev('f.start();1'); await p.until('H.mc.popup', 4000); await wait(900); const zen = c.zen; await press(585, 316); for (let i = 0; i < 40 && c.zen === zen; i++) await wait(100); assert.equal(zen - c.zen, 150000);
    await p.ev('f.close();H.bag.toggle(false);1'); assert.equal(await p.ev('f.open'), false);
    // Botão da montaria: aparece com o Guardião na mochila, monta e desce.
    at = fill([it(12, 471, 200, { gua: { o: [0], e: 1 } })]); await p.until(ride, 5000); await wait(400); await p.shot('montaria-botao.png');
    const zone = JSON.parse(await p.ev('(()=>{const k=[...H.S.live].find(k=>k.name==="_RideMain"),m=k.world(),c=document.querySelector("canvas").getBoundingClientRect();return JSON.stringify([(m[4]+m[0]*22),(m[5]+m[3]*28),c.width,H.S.w])})()')), k = zone[2] / zone[3]; await press(zone[0] * k, zone[1] * k); for (let i = 0; i < 30 && !c.items[at[0]].on; i++) await wait(100); assert.ok(c.items[at[0]].on, 'montou pelo botão'); await wait(900); await p.shot('montaria-descer.png'); await press(zone[0] * k, zone[1] * k); for (let i = 0; i < 30 && c.items[at[0]].on; i++) await wait(100); assert.ok(!c.items[at[0]].on, 'desceu pelo botão');
  } catch (e) { failed = 1; console.error(e); await p.shot('treinador-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'Treinador na página: FALHOU' : 'Treinador na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
