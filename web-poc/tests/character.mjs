// Janela do personagem: abre com C, confere linha por linha com a conta do servidor, soma pontos no botão, mostra os efeitos e fotografa.
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import assert from 'node:assert/strict';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-ficha-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }); for (const m of s.mobs.list) m.next = Infinity;
const cls = +(process.argv[2] ?? 1), end = process.argv[2] ? '-' + cls : ''; await s.accounts.add('ficha', PASS); s.accounts.data.ficha.chars.push({ name: 'Outro', cls: 1, level: 300, str: 28, agi: 20, vit: 25, ene: 10, cmd: 0, life: 110, mana: 20 }); assert.equal(s.accounts.create(s.accounts.data.ficha, 'Ficha', cls), null);
const c = s.accounts.data.ficha.chars[1]; s.accounts.data.ficha.chars.reverse(); Object.assign(c, { level: 50, points: 12, str: c.str + 120, agi: c.agi + 60 });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'ficha',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
    await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await wait(2500);
    const texts = () => p.ev(`(()=>{const o=[];const w=k=>{if(k.o?._visible===false)return;if(k.plain?.trim())o.push(k.plain.trim());if(k.isClip)k.order.forEach(w)};w([...H.S.live].find(k=>k.name==='ficha')??H.sheet.frame);return o})()`);
    const click = async ([x, y]) => { await p.ev(`(()=>{tela.setPointerCapture=()=>{};for(const t of ['pointermove','pointerdown','pointerup'])tela['on'+t]({clientX:${x},clientY:${y},button:0,pointerId:1,preventDefault(){}});return 1})()`); await wait(400); };
    const key = (k = 67) => p.ev(`H.hotkey(${k});1`); await key(); await p.until('H.sheet.open && H.sheet.data.values[8]', 5000); await wait(500); await p.shot(`ficha${end}.png`); let t = await texts(); console.log(t.join(' | '));
    // O que está escrito é o que o servidor calculou.
    const who = [...s.players.values()][0], S0 = s.combat.stats(who.char); for (const v of [c.str, c.agi, c.vit, c.ene, c.level, 12, S0.attack.join(' ~ '), S0.rate, S0.pvp[0], S0.defense * 2, `${[0, 5, 8].includes(c.cls) ? S0.magic : S0.speed} / ${S0.topSpeed}`]) assert.ok(t.some(x => x.replace(/%$/, '') === String(v)), 'não aparece: ' + v);
    const str = c.str; await click([139, 237]); assert.equal(c.str, str + 1); assert.equal(c.points, 11); t = await texts(); assert.ok(t.includes(String(str + 1)) && t.includes('11')); assert.equal(await p.ev('H.info?.who?.str ?? ' + (str + 1)), str + 1);
    c.points = 1; await click([139, 237]); assert.equal(c.points, 0); await click([139, 237]); assert.equal(c.str, str + 2); await wait(300); await p.shot(`ficha-sem-pontos${end}.png`); // sem pontos, sem botões
    await click([320, 283]); await wait(500); await p.shot(`ficha-efeitos${end}.png`); assert.ok((await texts()).some(x => x.includes('Chance de dano crítico')));
    await key(73); await wait(500); await p.shot(`ficha-inventario${end}.png`); await click([1223, 43]); assert.deepEqual(await p.ev('[H.bag.open,H.sheet.open]'), [false, true], 'o X do inventário'); await key(); await wait(200); assert.equal(await p.ev('H.sheet.open'), false); await key(); await wait(500); await click([142, 84]); await p.shot(`ficha-elemental${end}.png`); await click([80, 84]); await click([534, 43]); assert.equal(await p.ev('H.sheet.open'), false, 'o X não fechou');
    assert.equal(await p.ev('H.vm.errors.length'), 0, await p.ev('String(H.vm.errors[0]).slice(0,400)')); assert.deepEqual(p.errors, []); console.log('janela do personagem: certo'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('ficha-erro.png'); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
