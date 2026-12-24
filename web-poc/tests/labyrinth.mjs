// Labirinto das Dimensões na página: janela do portal, salas recortadas de outros mapas, missões, mapa pequeno e resultado. Uso: node tests/labyrinth.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-lab-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('labirinto1', PASS); s.accounts.create(s.accounts.data.labirinto1, 'Teseu', 1); const c = s.accounts.data.labirinto1.chars[0]; Object.assign(c, { cls: 1, level: 400, ml: 300, evo: 3, map: 114, x: 233, y: 58, items: { 12: { id: id(14, 430), lv: 0, dur: 5 } }, zen: 0, ruud: 0 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'labirinto1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.w = h.maze; return 1; })'); const P = [...s.players.values()][0]; P.hp = 1e9;
    const K = s.lab, ready = async () => { for (let i = 0; i < 300 && (P.zone.n !== 115 || P.travel); i++) await wait(100); assert.equal(P.zone.n, 115); await p.until(`cli.room === ${JSON.stringify(JSON.stringify(P.zone.room))} && document.getElementById("espera").hidden`, 60000); P.hp = 1e9; await wait(1800); }, calm = () => { for (const m of P.zone.mobs.list) if (m.foe) { m.reach = 0; m.tame = true; m.prey = null; } };
    // O Portal das Dimensões abre a janela de entrada.
    const portal = P.zone.mobs.list.find(m => m.type === 256 + 758); assert.ok(portal, 'portal no mapa 114: ' + P.zone.n + ' ' + P.x + ',' + P.y); await wait(1500); await p.ev(`H.talk(${portal.id});1`); await p.until('w.open', 15000); await wait(1500); await p.shot('labirinto-portal.png');
    // Entrar no andar 1: a sala é um pedaço de outro mapa, com as paredes de World116.
    const say = o => p.ev(`cli.withBytes(new TextEncoder().encode('\\x15' + ${JSON.stringify(JSON.stringify(o))}), (a, n) => cli.m._poc_send(a, n));1`); await say({ k: 'labenter', floor: 1 }); await ready(); assert.equal(await p.ev('w.open'), false);
    const R = K.runs.get(P.id), room = JSON.parse(await p.ev('cli.room')), src = P.zone.room; assert.equal(room.map, src.map); assert.equal(await p.ev('cli.world'), 116); assert.ok(await p.ev('cli.m._world_floor(22, 13) >= 0'));
    await p.until('w.state && w.info.on', 9000); await wait(800); await p.shot('labirinto-entrada.png');
    await p.ev('w.tab();1'); await p.until('w.map.on', 9000); await wait(1200); await p.shot('labirinto-mapa.png');
    // Até a sala principal, cumprindo a missão das salas de armadilha no caminho.
    const Q = K.paths[R.cfg], pass = (n, g) => { const z = Q.z[n], v = z.gates[g]; return v === 1 || (v === 2 && (z.type === 3 || z.type === 4)); }, next = (n, g) => { let r = Math.trunc(n / 10), cc = n % 10; [() => r--, () => r++, () => cc--, () => cc++][g](); return r < 0 || r > 9 || cc < 0 || cc > 9 || !Q.z[cc + r * 10]?.type ? -1 : cc + r * 10; };
    const goal = Q.z.findIndex(z => z?.type === 4), back = new Map([[R.zone, null]]), line = [R.zone]; while (line.length) { const n = line.shift(); if (n === goal) break; for (let g = 0; g < 4; g++) { const m = pass(n, g) ? next(n, g) : -1; if (m >= 0 && !back.has(m)) { back.set(m, [n, g]); line.push(m); } } }
    const steps = []; for (let n = goal; back.get(n); n = back.get(n)[0]) steps.unshift(back.get(n)); const DOOR = [[21, 7], [21, 18], [14, 12], [29, 12]]; let trap = false;
    for (const [from, g] of steps) {
      if (Q.z[from].type === 3 && R.subs.get(from).state !== 3) { calm(); if (!trap) { trap = true; await wait(1500); await p.shot('labirinto-armadilha.png'); } K.cheat(P); await wait(600); }
      const old = P.zone; [P.x, P.y] = DOOR[g]; assert.equal(R.walk(P), true); for (let i = 0; i < 300 && (P.zone === old || P.travel); i++) await wait(100); await ready();
    }
    calm(); await p.until('w.state && w.state.type === 4', 9000); await wait(1500); await p.shot('labirinto-principal.png');
    for (let i = 0; i < 5 && !R.cleared; i++) { K.cheat(P); await wait(400); } await p.until('w.info.on', 9000); await wait(1500); await p.shot('labirinto-resultado.png');
    await p.ev('w.external("OnClickExit");1'); for (let i = 0; i < 300 && (P.zone.n !== 114 || P.travel); i++) await wait(100); assert.equal(P.zone.n, 114); await p.until('document.getElementById("espera").hidden', 60000); assert.equal(await p.ev('!!w.state'), false);
  } catch (e) { failed = 1; console.error(e); await p.shot('labirinto-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'Labirinto na página: FALHOU' : 'Labirinto na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
