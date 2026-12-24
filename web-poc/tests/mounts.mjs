// Montarias na página: cada uma parada e andando, com ajudante e corvo. Uso: node tests/mounts.mjs [comuns | guardioes | ajudantes | corvo]
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-monta-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, only = process.argv[2]?.split(',');
const LISTS = { comuns: [['uniria', id(13, 2)], ['dinorant', id(13, 3)], ['cavalo', id(13, 4)], ['divino', id(20, 247)], ['fenrir', id(13, 37)], ['fenrir-preto', id(13, 37), 1], ['fenrir-azul', id(13, 37), 2], ['fenrir-ouro', id(13, 37), 4]], guardioes: s.steeds.NUMBER.flatMap((l, n) => l.map((i, k) => [`guardiao${n + 1}${k ? 'r' : ''}`, id(12, i)])) };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('monta', PASS); s.accounts.create(s.accounts.data.monta, 'Cavaleiro', 1); const c = s.accounts.data.monta.chars[0]; Object.assign(c, { cls: 4, level: 400, ml: 1400, evo: 5, str: 9e3, agi: 9e3, vit: 9e3, ene: 9e3, cmd: 9e3, map: 0, x: 147, y: 100, life: 90000, mana: 90000 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'monta',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); const P = [...s.players.values()][0], me = 'cli.m._poc_stat(15)';
    for (const m of s.mobs.list) if (m.foe) m.next = Infinity; const it = (i, more = {}) => ({ id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 200, ...more }), show = async list => { c.items = { 0: it(id(2, 8), { lv: 9 }), ...list }; s.purse(P); s.redress(P); await wait(300); };
    for (const [k, list] of Object.entries(LISTS)) if (!only || only.includes(k)) for (const [name, i, fen] of list) {
      await show({ 20: it(i, { on: 1, fen, lv: 0, pl: 20 }) }); try { await p.until(`cli.m._poc_mounted(${me}) >= 0`, 15000); } catch { throw new Error(name + ': ' + JSON.stringify(await p.ev('cli.info?.missing ?? cli.missing ?? 0'))); } await wait(700); await p.shot(`monta-${name}.png`);
    }
    if (!only || only.includes('ajudantes')) for (const [name, n] of [['anjo', 0], ['diabinho', 1], ['demonio', 64], ['espirito', 65], ['rena', 67], ['panda', 80], ['unicornio', 106], ['esqueleto', 123]]) { await show({ 8: it(id(13, n)) }); await wait(1500); await p.shot(`ajudante-${name}.png`); }
    if (!only || only.includes('corvo')) { await show({ 20: it(id(13, 4), { on: 1, pl: 30 }), 23: it(id(13, 5), { on: 1, pl: 30 }) }); await wait(1500); await p.shot('corvo.png');
      // As ordens do corvo na lista de habilidades e na barra.
      s.redress(P); await p.until('H.spells.list.filter(k => k.kind === "order").length === 4', 5000); await p.ev('H.spells.register(1,151);H.spells.register(2,153);H.spells.choose(151);H.spells.toggle();1'); await wait(1500); await p.shot('corvo-ordens.png'); assert.equal(await p.ev('document.querySelectorAll(".magias canvas").length >= 4'), true); await p.ev('H.spells.cast(0, 0);1'); await wait(400); assert.equal(P.raven?.mode, 1); await p.ev('H.spells.choose(150);H.spells.cast(0, 0);1'); await wait(400); assert.equal(P.raven?.mode, 0); }
  } catch (e) { failed = 1; console.error(e); await p.shot('monta-erro.tmp.png').catch(() => {}); }
  const errors = p.errors ?? []; if (errors.length) { failed = 1; console.log(errors.slice(0, 5)); } console.log(failed ? 'Montarias na página: FALHOU' : 'Montarias na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
