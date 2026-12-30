// Menu do sistema (Esc): abre, fecha, recusa, troca de personagem, volta aos servidores e sai. Uso: node tests/sistema.mjs
import assert from 'node:assert/strict'; import { randomBytes } from 'node:crypto'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-esc-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), a = await s.accounts.add('sistema', PASS); s.accounts.create(a, 'Primeira', 1); s.accounts.create(a, 'Segunda', 0);
const one = () => [...s.players.values()][0], until = async (f, what, n = 200) => { for (let i = 0; i < n; i++) { if (f()) return; await wait(50); } throw new Error('tempo esgotado: ' + what); };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`), inside = `cli.m._poc_stat(9) > 0 && !document.getElementById("jogo").hidden && document.getElementById("espera").hidden`;
  try {
    const login = () => p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'sistema',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`), go = async () => { await p.until(`[...document.querySelectorAll('#ui button')].some(b=>b.textContent==='Entrar'&&!b.disabled)`, 30000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until(inside, 60000); await p.ev('telas.then(h=>{window.H=h;return 1})'); await wait(500); };
    const esc = async () => { for (const type of ['keyDown', 'keyUp']) await p.key(type, 'Escape', 27); }, on = v => p.until(`H.menuEsc.on===${v}`, 6000);
    // Clica de verdade no meio do botão desenhado.
    const hit = async n => { const [x, y] = await p.ev(`(()=>{const S=H.S,f=H.menuEsc.frame,o=[...S.live].find(c=>c.parent===f&&String(c.o._name)==='${n}'),b=o.bounds(o.world(),null),r=document.getElementById('jogo').getBoundingClientRect();return [r.left+(b[0]+b[2])/2*S.fit,r.top+(b[1]+b[3])/2*S.fit]})()`); await p.mouse('mouseMoved', x, y); await wait(100); for (const t of ['mousePressed', 'mouseReleased']) await p.mouse(t, x, y, { button: 'left', clickCount: 1 }); };
    await p.until('window.pronto', 60000); await login(); await wait(500); await p.until('window.pronto', 60000); await go(); const first = one().name, other = first === 'Primeira' ? 'Segunda' : 'Primeira';
    await esc(); await on(true); await wait(400); await p.shot('menu-sistema.png'); await esc(); await on(false); await esc(); await on(true); await hit('_btnClose'); await on(false);
    // com uma janela aberta, o Esc fecha a janela antes de abrir o menu
    await p.ev('H.open("I");1'); await p.until('H.bag.open', 5000); await esc(); await p.until('!H.bag.open', 3000); assert.equal(await p.ev('H.menuEsc.on'), false);
    // recusas do servidor
    one().struck = Date.now(); await esc(); await on(true); await hit('_btnCharSelect'); await on(false); await wait(400); assert.ok(!one().quit); one().struck = 0; one().shop = {}; await p.ev('H.menuEsc.toggle(true);1'); await on(true); await hit('_btnCharSelect'); await wait(400); assert.ok(!one().quit); delete one().shop;
    // troca de personagem: 6 segundos, sem pedir a senha, e entra com o outro
    await p.ev('window.marca=1;H.menuEsc.toggle(true);1'); await on(true); await hit('_btnCharSelect'); await until(() => one()?.quit, 'contagem'); await wait(4000); assert.equal(s.players.size, 1); await p.shot('menu-sistema-contagem.png'); await until(() => !s.players.size, 'saiu'); await p.until(`/Trocar conta/.test(document.getElementById('ui').textContent)`, 30000); await wait(800); await p.shot('menu-sistema-personagens.png'); assert.equal(await p.ev('window.marca'), 1);
    s.accounts.data.sistema.chars.reverse(); await p.ev('location.reload();1'); await wait(500); await p.until('window.pronto', 60000); await go(); assert.equal(one().name, other);
    // servidores e sair: pedem a senha de novo
    await esc(); await on(true); await hit('_btnServerSelect'); await until(() => one()?.quit, 'contagem'); await until(() => !s.players.size, 'servidores'); await p.until(`/MU ONLINE|Servidor/i.test(document.getElementById('ui').textContent)`, 30000); await wait(500); await p.shot('menu-sistema-servidores.tmp.png'); assert.equal(await p.ev(`fetch('/api/characters',{method:'POST',headers:{'Content-Type':'application/json'},body:'{}'}).then(r=>r.status)`), 401);
    await login(); await wait(500); await p.until('window.pronto', 60000); await go(); await esc(); await on(true); await hit('_btnExit'); await until(() => one()?.quit, 'contagem'); await until(() => !s.players.size, 'sair'); await p.until(`/Você saiu do jogo/.test(document.getElementById('ui').textContent)`, 30000); await p.shot('menu-sistema-sair.tmp.png');
    assert.deepEqual([...p.errors.filter(e => !/401/.test(e)), ...await p.ev('H.vm.errors.slice(0,6)')], []); console.log('menu do sistema: ok'); return 0;
  } catch (e) { console.error(e, p.errors); await p.shot('menu-erro.tmp.png'); return 1; }
}); await s.stop(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
