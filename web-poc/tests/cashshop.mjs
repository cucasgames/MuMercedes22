// Loja do jogo na tela: abre pela tecla X, confere abas, páginas e busca, compra, usa, presenteia e fotografa.
import assert from 'node:assert/strict'; import { randomBytes } from 'node:crypto'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-xis-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('lojista', PASS); await s.accounts.add('amiga', PASS); s.accounts.create(s.accounts.data.lojista, 'Comprador', 1); s.accounts.create(s.accounts.data.amiga, 'Presenteada', 1); if (!s.accounts.data.amiga.chars[0]) s.accounts.create(s.accounts.data.amiga, 'Amigona', 1);
const A = s.accounts.data.lojista, B = s.accounts.data.amiga, char = A.chars[0]; A.coins = { wcoin: 5000, goblin: 9000 };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'lojista',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
  await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })');
  try {
    const rect = () => p.ev(`(()=>{const r=document.querySelector('#loja canvas').getBoundingClientRect();return [r.left,r.top,r.width,r.height]})()`), R = { v: null }, click = async (x, y) => { const [l, t, w, h] = R.v, a = [l + x * w / 640, t + y * h / 429]; await p.mouse('mouseMoved', ...a); await p.mouse('mousePressed', ...a, { button: 'left', clickCount: 1 }); await p.mouse('mouseReleased', ...a, { button: 'left', clickCount: 1 }); await wait(250); };
    await p.key('keyDown', 'x', 88); await p.key('keyUp', 'x', 88); await p.until('H.mall.open && H.mall.list.length', 15000); R.v = await rect(); await wait(2500); await p.shot('loja-x.png');
    const names = () => p.ev('H.mall.list.map(o=>o.name)'), first = await names(); assert.equal(first.length, 9); await click(317, 408); assert.notDeepEqual(await names(), first); await click(241, 408); assert.deepEqual(await names(), first);
    // Aba de pergaminhos, compra do primeiro que serve e uso com dois cliques na lista.
    await click(50, 110); await p.until(`H.mall.list.some(o=>/Scroll|Cherry/.test(o.name))`, 5000); const l = await p.ev('H.mall.list.map(o=>[o.name,o.price,o.ok])'), i = l.findIndex(o => /Scroll/.test(o[0])), [cx, cy] = [188 + i % 3 * 122, 139 + Math.floor(i / 3) * 121]; await wait(800);
    await click(cx, cy); assert.equal(await p.ev('H.mall.ask?.kind'), 'buy'); await wait(400); await p.shot('loja-x-compra.png'); await click(320 - 58 + 26, (429 - 291) / 2 + 259); await p.until('H.mall.data.box.length === 1', 5000); assert.equal(A.coins.goblin, 9000 - l[i][1]); assert.equal(await p.ev('H.mall.ask'), null);
    await click(530, 163); await click(530, 163); assert.equal(await p.ev('H.mall.ask?.kind'), 'use'); await wait(400); await p.shot('loja-x-usar.png'); await click(320 - 58 + 26, Math.round((429 - 202) / 2) + 175); await p.until('H.mall.data.box.length === 0', 5000); assert.equal(Object.keys(char.seals).length, 1);
    // Zona do WCoin e busca.
    await click(210, 11); await p.until(`H.mall.list.length && H.mall.list.every(o=>o.coin===0)`, 5000); await click(530, 327); await p.ev(`document.querySelector('#loja input').value='elite';1`); await click(607, 330); await p.until(`H.mall.list.length === 3`, 5000); await wait(1200); await p.shot('loja-x-busca.png');
    // Presente para outra conta.
    const g = await p.ev('H.mall.list.findIndex(o=>o.gift&&o.ok)'), gx = 146 + g % 3 * 122; await click(gx, 139); assert.equal(await p.ev('H.mall.ask?.kind'), 'gift'); await p.ev(`(()=>{const [,w]=document.querySelectorAll('#loja input'),n=document.querySelector('#loja textarea');w.value='${B.chars[0].name}';n.value='Para você';return 1})()`); await wait(300); await p.shot('loja-x-presente.png'); await click(320 - 58 + 26, (429 - 267) / 2 + 231); const end = Date.now() + 5000; while (!B.cash?.l.length && Date.now() < end) await wait(50); assert.equal(B.cash.l[0].text, 'Para você'); assert.equal(B.cash.l[0].from, 'Comprador');
    await p.key('keyDown', 'Escape', 27); await p.key('keyUp', 'Escape', 27); await wait(200); assert.equal(await p.ev('H.mall.open'), false); assert.deepEqual(p.errors, []); console.log('tela da loja do jogo ok'); return 0;
  } catch (e) { console.error(e); await p.shot('loja-x-erro.tmp.png'); return 1; }
}); await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
