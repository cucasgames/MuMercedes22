// Combo do Blade Knight e Impale na tela: o combo mostra o efeito original em cima do alvo e o dano somado; a Impale sai de cima da montaria. Uso: node tests/strikes.mjs
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-golpes-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), PASS = 'senha-do-teste', id = (g, i) => g * 512 + i;
const open5 = m => { for (let y = -5; y < 6; y++) for (let x = -5; x < 6; x++) if (s.world.attr(m.x + x, m.y + y) & 13) return false; return true; };
await s.accounts.add('golpe', PASS); s.accounts.create(s.accounts.data.golpe, 'Combista', 1); const c = s.accounts.data.golpe.chars[0], foe = s.mobs.list.find(m => m.foe && open5(m)); for (const m of s.mobs.list) { m.next = Infinity; if (m !== foe) m.gone = true; }
Object.assign(foe, { hp: 1e7, max: 1e7 }); foe.attack = { ...foe.attack, block: 1 }; const it = (i, o = {}) => ({ id: i, lv: 0, dur: 200, opt: 0, ...o }), spear = [...s.items.defs.values()].find(d => d.kb === 7);
Object.assign(c, { zen: 0, level: 400, evo: 2, combo: true, str: 1000, agi: 600, vit: 300, ene: 200, life: 5000, mana: 3000, skills: [19, 41, 42, 47], x: foe.x + 2, y: foe.y, items: { 0: it(id(0, 3)), 1: it(id(0, 3)) } });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'golpe',password:'${PASS}',server:0})}).then(()=>1)`);
    await p.ev('delete window.pronto;location.reload();1'); await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000);
    await p.ev('telas.then(h => { window.H = h; return 1; })'); await p.until('window.H?.spells.list.length > 0 && cli.m._magic_count(2) > 4', 60000); await wait(1200); const P = [...s.players.values()][0], D = n => s.skills.defs.get(n), names = [];
    const cast = n => { Object.assign(P, { mp: 3000, ag: 900, ready: 0, wait: {}, path: [], prey: null }); Object.assign(foe, { prey: null, next: Infinity }); s.cast(P, D(n), foe, foe); };
    cast(19); await wait(450); cast(41); await wait(450); const before = foe.hp; cast(42); await wait(700); assert.ok(before - foe.hp >= 1000 * 1.5 + 600 + 200, 'sem o dano do combo: ' + (before - foe.hp)); let most = 0; for (let i = 0; i < 20 && !most; i++) { most = await p.ev('cli.m._magic_count(0)'); await wait(20); } assert.ok(most, 'sem o efeito'); for (const k of 'ab') { await p.shot(`combo-${k}.png`); await wait(130); }
    await wait(2500); const horse = it(id(13, 2), { pl: 1, on: 1 }); c.items = { 0: it(spear.id), 20: horse }; P.ws.close(); await wait(800); await p.ev('delete window.pronto;location.reload();1'); await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await wait(4000);
    const Q = [...s.players.values()][0]; await p.shot('impale-montado.png'); const hp = foe.hp; Object.assign(Q, { mp: 3000, ag: 900, ready: 0, wait: {} }); s.cast(Q, D(47), foe, foe); await wait(250); await p.shot('impale-golpe.png'); await wait(500); assert.ok(foe.hp < hp, 'a Impale não feriu');
    assert.deepEqual((await p.ev('cli.info.missing')).filter(f => /Effect|Skill|Sound|magias/.test(f)), []); assert.deepEqual(p.errors, []); console.log('combo e Impale na tela: tudo certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('golpes-erro.tmp.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
