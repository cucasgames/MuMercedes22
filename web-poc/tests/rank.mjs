// Selo sobre a cabeça na página. Uso: node tests/rank.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-selo-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('selo', PASS); const a = s.accounts.data.selo; s.accounts.create(a, 'Vipada', 1); Object.assign(a.chars[0], { level: 300, map: 0, x: 140, y: 125 }); a.vip = { type: 4, until: Date.now() + 9e6 };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'selo',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
  await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})');
  const ink = `(()=>{const c=document.getElementById('selos');if(c.hidden)return 0;const d=c.getContext('2d').getImageData(0,0,c.width,c.height).data;let n=0;for(let i=3;i<d.length;i+=4)if(d[i]>20)n++;return n})()`;
  await p.until(`${ink} > 300`, 10000); await p.shot('selo-vip.png'); a.vip.type = 1; s.mark([...s.players.values()][0]); await wait(1200); await p.shot('selo-bronze.tmp.png'); assert.ok(await p.ev(ink) > 300);
  delete a.vip; s.mark([...s.players.values()][0]); await p.until(`${ink} === 0`, 5000); const errors = [...p.errors, ...await p.ev('H.vm.errors.slice(0,6)')]; assert.deepEqual(errors, []); return 0;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); console.log(code ? 'FALHOU' : 'selo na página ok'); process.exit(code ? 1 : 0);
