// Casamento na página, com duas pessoas: pedido e aceite pela conversa, na igreja de Devias, e os fogos. Uso: node tests/marriage.mjs → results/casamento.png
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-casar-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
for (const m of s.zone(2).mobs.list) if (m.foe) m.next = Infinity; const until = async (f, name, ms = 10000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + name); await wait(30); } };
const code = await withChrome(async open => {
  const pages = []; let failed = 0;
  try {
    for (const [i, [name, cls]] of [['Noiva', 2], ['Noivo', 1]].entries()) {
      const a = 'par' + i; await s.accounts.add(a, PASS); s.accounts.create(s.accounts.data[a], name, cls); Object.assign(s.accounts.data[a].chars[0], { level: 300, map: 2, x: 13 + i, y: 26, zen: 1e6 });
      const p = await open(`http://${i ? '127.0.0.1' : 'localhost'}:${s.port}/`); pages.push(p); await p.front(); await p.until('window.pronto', 60000);
      await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'${a}',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
      await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})'); p.p = [...s.players.values()].find(o => o.name === name);
    }
    for (const P of pages) P.p.char.zen = 1e6; const [A, B] = pages, say = (P, t) => P.ev(`cli.withBytes(new TextEncoder().encode(${JSON.stringify(t)}),(p,n)=>cli.m._poc_say(p,n));1`); for (const [i, P] of pages.entries()) { s.travel(P.p, { map: 2, x: 13 + i, y: 26, dir: i ? 7 : 3 }); await P.front(); await wait(600); }
    await say(A, '/prop Noivo'); await wait(500); await say(B, '/accept'); await until(() => B.p.char.wed === 'Noiva' && A.p.char.wed === 'Noivo', 'os dois casados'); await wait(900); await B.shot('casamento.png');
  } catch (e) { failed = 1; console.error(e); for (const [i, p] of pages.entries()) await p.shot(`casamento-falha-${i}.tmp.png`).catch(() => {}); }
  for (const p of pages) { const l = [...p.errors, ...await p.ev('window.H ? H.vm.errors.slice(0,6) : []').catch(() => [])]; if (l.length) { failed = 1; console.error(l.slice(0, 4)); } } return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); if (!code) console.log('casamento na página: ok'); process.exit(code ? 1 : 0);
