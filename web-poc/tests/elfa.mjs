// A elfa das entradas da cidade (257): voa, com o conjunto +13 e a aura em volta. Uso: node tests/elfa.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-elfa-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('elfa', PASS); s.accounts.create(s.accounts.data.elfa, 'Visitante', 1); Object.assign(s.accounts.data.elfa.chars[0], { level: 200, map: 0, x: 168, y: 128, zen: 0, ruud: 0 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'elfa',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await wait(4000);
    const P = [...s.players.values()][0], elf = P.zone.mobs.list.find(m => m.type === 256 + 257 && P.seen.has(m.id)); assert.ok(elf, 'à vista'); assert.equal(await p.ev(`cli.m._poc_seen(${elf.id},3)`), 25, 'pose de voo');
    await p.ev('cli.m._poc_camera(0,0,.6);1'); await p.ev(`[...document.querySelectorAll("#ui *")].filter(e=>e.childElementCount&&e.textContent.startsWith("Missões")).at(-1)?.closest("#ui > *")?.style.setProperty("visibility","hidden");1`); await wait(1200); await p.shot('elfa.png');
    // Ela não carrega buff; quem fala com ela é que recebe o de ataque e defesa (NpcShadowPhantom, buff 3).
    assert.equal(await p.ev(`cli.m._magic_halos(${elf.id})`), 0); P.giver = { npc: 257, body: elf }; await p.ev(`cli.withBytes(new TextEncoder().encode('\\x15{"k":"mq","op":"help"}'),(q,n)=>cli.m._poc_send(q,n));1`);
    await p.until(`cli.m._magic_halos(${P.id}) > 0`, 15000); assert.deepEqual(P.buffs[3].adds, { atk: 105, def: 86 }); await wait(1200); await p.shot('elfa-buff.png');
  } catch (e) { failed = 1; console.error(e); }
  const errors = p.errors ?? []; if (errors.length) { failed = 1; console.log(errors.slice(0, 5)); } console.log(failed ? 'Elfa: FALHOU' : 'Elfa ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
