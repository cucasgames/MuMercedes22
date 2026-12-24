// Vila do Papai Noel e espírito das cerejeiras na página. Uso: node tests/festive.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-festa-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json'), off: [] }), id = (g, i) => g * 512 + i;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('festa', PASS); s.accounts.create(s.accounts.data.festa, 'Convidado', 1); const c = s.accounts.data.festa.chars[0]; Object.assign(c, { cls: 1, level: 400, map: 0, x: 135, y: 125, items: {}, zen: 0 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'festa',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); const P = [...s.players.values()][0];
    // O convite do dia: botão direito leva à vila; lá, o presente.
    const at = Object.keys(c.pocket ?? {}).find(k => c.pocket[k].id === id(13, 66)); assert.ok(at, 'convite ao entrar'); await p.ev(`cli.withBytes(new TextEncoder().encode('\\x15' + JSON.stringify({ k: 'mini', g: 'pocket', op: 'use', i: ${at} })), (a, n) => cli.m._poc_send(a, n));1`);
    for (let i = 0; i < 300 && !(P.zone.n === 62 && !P.travel); i++) await wait(100); assert.equal(P.zone.n, 62); await p.until('document.getElementById("espera").hidden', 30000); s.travel(P, { map: 62, x: 232, y: 36, dir: 1 }); await wait(4000); await p.shot('noel-vila.png');
    const santa = P.zone.mobs.list.find(m => m.type === 256 + 465); s.festive.talk(P, santa); await wait(1500); await p.shot('noel-presente.png'); assert.equal(P.account.noel, 1);
    s.festive.talk(P, P.zone.mobs.list.find(m => m.type === 256 + 472)); await wait(600);
    // Espírito das cerejeiras: a lista de trocas.
    const one = (i, dur) => ({ id: id(14, i), lv: 0, skill: 0, luck: 0, opt: 0, dur }); c.items = {}; c.pocket = { 0: one(88, 9), 1: one(88, 3), 2: one(504, 24) }; s.purse(P); const n = P.zone.mobs.spawn(450, P.x + 1, P.y, 1, 0); Object.assign(n, { zone: P.zone }); s.festive.talk(P, n); await wait(2500); await p.shot('cerejeira.png');
    P.desk.l[0](); await wait(800); assert.equal(s.festive.have(c, id(14, 88)), 2);
  } catch (e) { failed = 1; console.error(e); await p.shot('festa-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'Bolsas de temporada na página: FALHOU' : 'Bolsas de temporada na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
