// Passa por todos os mapas dentro do jogo e fotografa cada um junto do primeiro monstro. Uso: node tests/worlds.mjs [parte] [de quantas]
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const part = +(process.argv[2] ?? 0), of = +(process.argv[3] ?? 1), PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-mundos-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('mundos', PASS); s.accounts.create(s.accounts.data.mundos, 'Viajante', 1); const c = s.accounts.data.mundos.chars[0]; c.level = 400;
const all = [...s.maps.files.keys()].sort((a, b) => a - b), mine = all.filter((_, i) => i % of === part), rows = [];
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'mundos',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
    await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })');
    const P = [...s.players.values()][0]; P.zone.mobs.list.forEach(m => { m.next = Infinity; });
    for (const n of mine) {
      const l = s.zone(n).mobs.list; l.forEach(m => { m.next = Infinity; }); const w = s.zone(n).world, m = l.find(m => m.foe) ?? l[0]; let at = null; // uma casa livre a 3 do monstro
      if (m) for (let r = 2; r < 9 && !at; r++) for (let y = m.y - r; y <= m.y + r && !at; y++) for (let x = m.x - r; x <= m.x + r; x++) if (Math.max(Math.abs(x - m.x), Math.abs(y - m.y)) === r && w.walkable(x, y)) { at = { map: n, x, y, dir: 1 }; break; }
      for (let v = 8; v < 248 && !at; v++) for (let u = 8; u < 248; u++) if (w.walkable(u, v)) { at = { map: n, x: u, y: v, dir: 1 }; break; } at ??= s.maps.town(n); if (at.map !== n) { rows.push({ n, nome: s.maps.about(n).name, erro: 'sem casa livre' }); continue; } if (P.zone.n === n) P.zone = s.zone(n === 0 ? 1 : 0);
      const before = await p.ev('cli.info.missing.length'), t = Date.now(); s.travel(P, at); try { await p.until(`H.map.map === ${n} && document.getElementById("espera").hidden`, 25000); } catch { rows.push({ n, nome: s.maps.about(n).name, erro: 'não carregou', avisos: p.errors.splice(0).slice(0, 2) }); break; }
      const ms = Date.now() - t; await wait(700); await p.shot(`mundo-${n}.tmp.png`); rows.push({ n, nome: s.maps.about(n).name, ms, monstros: l.length, quadro: Math.round(await p.ev('window.medida?.fps ?? 0')), wasm: await p.ev('Math.round(cli.m._poc_stat(5)/1048576)'), gpu: await p.ev('Math.round(cli.m._poc_stat(6)/1048576)'), falta: [...new Set(await p.ev(`cli.info.missing.slice(${before})`))], erros: p.errors.splice(0) });
    }
    assert.equal(await p.ev('H.vm.errors.length'), 0, await p.ev('String(H.vm.errors[0]).slice(0,400)')); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('mundo-erro.tmp.png'); return 1; }
});
fs.writeFileSync(`results/mundos-${part}.tmp.json`, JSON.stringify(rows)); console.log(`parte ${part}: ${rows.length} de ${mine.length} mapas; com erro: ${JSON.stringify(rows.filter(r => r.erro || r.erros?.length)).slice(0, 700)}`); s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
