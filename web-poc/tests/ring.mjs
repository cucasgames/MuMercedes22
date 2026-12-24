// Anéis do Panda e do Esqueleto na página: o corpo troca, a arma e a asa ficam, e volta ao tirar. Uso: node tests/ring.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-anel-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`);
  try {
    await s.accounts.add('anel', PASS); s.accounts.create(s.accounts.data.anel, 'Disfarce', 1); const c = s.accounts.data.anel.chars[0]; Object.assign(c, { cls: 1, level: 400, str: 2000, agi: 2000, map: 0, x: 135, y: 125 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'anel',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); const P = [...s.players.values()][0];
    const it = (i, dur = 255) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur }), ring = (n, i) => { c.items = { 0: it(id(0, 5)), 7: it(id(12, 5)), 3: { ...it(id(8, 1)), lv: 15 }, ...(i && { [n]: { ...it(id(13, i)), until: Date.now() + 1e7 } }) }; s.redress(P); };
    ring(10, 0); await wait(2500); await p.shot('anel-antes.png');
    for (const [n, i, name] of [[10, 76, 'panda'], [11, 122, 'esqueleto'], [10, 77, 'panda-marrom'], [11, 78, 'panda-rosa']]) { const from = p.errors.length; ring(n, i); await wait(2500); await p.shot(`anel-${name}${/-/.test(name) ? ".tmp" : ""}.png`); assert.equal(p.errors.length, from); }
    // Vencido: volta ao corpo de antes.
    c.items[11].until = Date.now() - 1; s.cash.expire(P); await wait(2000); await p.shot('anel-depois.png'); assert.deepEqual(p.errors, []); console.log('anéis que trocam o corpo ok'); return 0;
  } catch (e) { console.error(e); await p.shot('anel-erro.tmp.png'); return 1; }
}); await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
