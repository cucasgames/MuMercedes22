// Barra de ajudas, males, invocação e saltos na página. Uso: node tests/buffs.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-ajudas-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(20); } };
for (const m of s.mobs.list) if (m.foe) m.next = Infinity;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('ajudas', PASS); s.accounts.create(s.accounts.data.ajudas, 'Auxilio', 1); const c = s.accounts.data.ajudas.chars[0]; Object.assign(c, { cls: 2, evo: 2, level: 380, str: 500, agi: 800, vit: 500, ene: 1200, life: 5000, mana: 5000, skills: [26, 27, 28, 30, 31, 32, 33, 34, 35, 36, 77, 2024], map: 0, x: 183, y: 100 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'ajudas',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await p.until('!!window.H', 20000); const P = [...s.players.values()][0], cast = n => { P.ready = 0; P.wait = {}; P.mp = 5000; P.ag = 900; s.cast(P, s.skills.defs.get(n), P, P); };
    for (const n of [27, 28, 77, 2024]) { cast(n); await wait(250); } await p.until('H.marks.list().size >= 4', 8000); s.buffs.give(P, 55, 60); s.buffs.give(P, 86, 60, {}, { slow: true }); await p.until('H.marks.list().size >= 6', 5000); await wait(900); await p.shot('magias-ajudas.png');
    // Dica: o evento da própria tela.
    await p.ev("H.marks.external('bufflist','onTooltip',{members:new Map(),get:0,BuffType:2,x:600,y:40});1").catch(() => 0); s.buffs.drop(P, 55); await p.until('!H.marks.list().has(55)', 5000); assert.deepEqual(await p.ev('H.vm.errors.length'), 0);
    console.log('itens', JSON.stringify(c.items), await p.ev('[0,1,2,3].map(i=>cli.m._magic_count(i)).join()')); for (const n of [2, 1, 6, 395]) { s.buffs.drop(P, n); } await wait(500); await p.shot('ajuda-sem.tmp.png');
    // Uma invocação de cada vez, ao lado de quem chamou.
    const land = [P.x, P.y]; for (const n of [30, 34, 35, 36]) { cast(n); await until(() => P.pet, 'invocação ' + n); await wait(1500); await p.shot(`ajuda-${n}.tmp.png`); cast(n); await until(() => !P.pet, 'dispensa ' + n); await wait(400); } s.hop(P, land[0] + 3, land[1]); await p.until(`cli.m._poc_stat(0) !== undefined`, 2000); await wait(600);
    assert.deepEqual(await p.ev('H.vm.errors.length'), 0); assert.deepEqual(p.errors, []); const lost = await p.ev('cli.info.missing'); console.log('faltando', JSON.stringify(lost)); console.log('ajudas ok');
  } catch (e) { failed = 1; console.error(e); await p.shot('ajudas-erro.tmp.png').catch(() => 0); console.log(await p.ev('JSON.stringify(H.vm.errors.slice(0,4))').catch(() => '')); } return failed;
});
await s.close?.(); process.exit(code ?? 0);
