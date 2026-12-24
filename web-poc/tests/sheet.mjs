// Janela C aberta ao vestir e tirar cada peça: os números da tela mudam, e o que está escrito é o que o servidor calcula. Uso: node tests/sheet.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-ficha-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('ficha', PASS); s.accounts.create(s.accounts.data.ficha, 'Medidor', 1); const c = s.accounts.data.ficha.chars[0], it = (g, i, lv = 0) => ({ id: g * 512 + i, lv, dur: 40, opt: 0 }); Object.assign(c, { level: 60, map: 0, x: 140, y: 125, str: 200, agi: 100, zen: 0, ruud: 0 });
    // Couro sem nível, o conjunto mais fraco: se nele a mudança aparece, aparece nos outros. Espada curta e escudo pequeno.
    c.items = { 0: it(0, 1), 1: it(6, 0), 2: it(7, 5), 3: it(8, 5), 4: it(9, 5), 5: it(10, 5), 6: it(11, 5) }; await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'ficha',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})'); await wait(3000);
    const P = [...s.players.values()][0]; await p.ev('H.hotkey(67);1'); await p.until('H.sheet.open && H.sheet.data.values[8]', 5000); await wait(800);
    // Os textos que a janela desenha.
    const texts = () => p.ev(`(()=>{const o=[];const w=k=>{if(k.o?._visible===false)return;if(k.plain?.trim())o.push(k.plain.trim());if(k.isClip)k.order.forEach(w)};w([...H.S.live].find(k=>k.name==='ficha')??H.sheet.frame);return o})()`);
    const vals = async () => JSON.stringify(await texts());
    const put = async (a, b) => { await p.ev(`cli.withBytes(new Uint8Array([4,${a},${b}]),(q,n)=>cli.m._poc_send(q,n));1`); await wait(900); };
    await p.shot('ficha-com.png');
    for (const [slot, name] of [[5, 'luva'], [6, 'bota'], [4, 'calça'], [3, 'armadura'], [2, 'elmo'], [1, 'escudo'], [0, 'espada']]) { const a = await vals(); await put(slot, 12); assert.ok(!c.items[slot] && c.items[12], 'tirou ' + name); const b = await vals(); if (slot === 5) await p.shot('ficha-sem-luva.png'); const A = JSON.parse(a), B = JSON.parse(b), diff = A.map((v, i) => [v, B[i]]).filter(([x, y]) => x !== y).map(l => l.join(' -> ')); console.log(name, diff); if (!diff?.length) failed = 1; await put(12, slot); assert.ok(c.items[slot], 'vestiu ' + name); assert.equal(await vals(), a, 'volta ao que era: ' + name); }
  } catch (e) { failed = 1; console.error(e); }
  const errors = p.errors ?? []; if (errors.length) { failed = 1; console.log(errors.slice(0, 5)); } console.log(failed ? 'Ficha: FALHOU' : 'Ficha ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
