// Tormented Square (Batalha) na página: janela de Levine, confirmação, placar das rodadas e resultado. Uso: node tests/tormented.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-tsq-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('praca1', PASS); s.accounts.create(s.accounts.data.praca1, 'Ordalia', 1); const c = s.accounts.data.praca1.chars[0]; Object.assign(c, { cls: 1, level: 350, map: 79, x: 64, y: 48, zen: 0 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'praca1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.w = h.square; return 1; })'); const P = [...s.players.values()][0];
    const tough = setInterval(() => { if (!P.dead && P.hp < 1e8) P.hp = 1e9; }, 10), T = s.events.tormented, say = o => p.ev(`cli.withBytes(new TextEncoder().encode('\\x15' + ${JSON.stringify(JSON.stringify(o))}), (a, n) => cli.m._poc_send(a, n));1`);
    // Só na prova: uma pessoa basta para começar, e as rodadas são curtas.
    T.units[0].minUsers = 1; Object.assign(T.rule, { before: 0.3, wait: 0.15, round: 0.15, rest: 6 }); T.rehearse();
    const levine = P.zone.mobs.list.find(m => m.type === 256 + 695); assert.ok(levine, 'Levine no Mercado de Loren'); await wait(1500); await p.ev(`H.talk(${levine.id});1`); await p.until('H.square && document.querySelector("canvas")', 5000);
    await wait(2500); await p.shot('tormented-levine.png');
    await p.ev('w.external("onClickIndexBtn", 0, "");1'); for (let i = 0; i < 100 && T.squares[0].teams.every(t => !t); i++) await wait(100); assert.ok(T.squares[0].teams.some(Boolean), 'pedido feito'); await wait(2500); await p.shot('tormented-aceitar.png');
    await p.ev('w.external("onOkBtnClick");1'); for (let i = 0; i < 300 && (P.zone.n !== 103 || P.travel); i++) await wait(100); assert.equal(P.zone.n, 103); await p.until('document.getElementById("espera").hidden', 60000);
    const q = T.squares[0]; for (let i = 0; i < 400 && !(q.state === 2 && q.round === 1); i++) await wait(100); assert.equal(q.state, 2, 'rodada 1');
    const z = P.zone; for (const m of z.mobs.list.slice(0, 5)) z.event.slain(P, m); await p.until('w.playing', 9000); await wait(2500); await p.shot('tormented-placar.png');
    for (let i = 0; i < 1200 && !(q.round === 6 && q.state === 3 && q.sent); i++) await wait(100); assert.ok(q.sent, 'resultado enviado'); await wait(2000); await p.shot('tormented-resultado.png');
    for (let i = 0; i < 300 && (P.zone.n !== 79 || P.travel); i++) await wait(100); assert.equal(P.zone.n, 79); assert.ok((P.char.case?.l ?? []).some(e => e.why === 11), 'prêmio no baú de Gremory'); clearInterval(tough);
  } catch (e) { failed = 1; console.error(e); await p.shot('tormented-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'Tormented Square na página: FALHOU' : 'Tormented Square na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
