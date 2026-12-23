// MU Helper na página: opções (Z), condições, escolha de magias e o botão do alto. Uso: node tests/helper.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-ajudante-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    let at = null; for (let y = 60; y < 250 && !at; y++) for (let x = 60; x < 250 && !at; x++) { let ok = true; for (let j = -7; j <= 7 && ok; j++) for (let i = -7; i <= 7; i++) if (s.world.attr(x + i, y + j) & 13) { ok = false; break; } if (ok) at = [x, y]; }
    await s.accounts.add('ajuda', PASS); s.accounts.create(s.accounts.data.ajuda, 'Robozinho', 0); const c = s.accounts.data.ajuda.chars[0]; Object.assign(c, { level: 300, zen: 1e6, map: 0, x: at[0], y: at[1], ene: 900, skills: [4, 9, 3, 16] }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'ajuda',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.f = h.robot; return 1; })'); const P = [...s.players.values()][0];
    const click = async (x, y, button = 'left') => { await p.mouse('mouseMoved', x, y); await wait(120); for (const t of ['mousePressed', 'mouseReleased']) { await p.mouse(t, x, y, { button, clickCount: 1 }); await wait(100); } await wait(300); }, key = async (k, code, n) => { for (const t of ['keydown', 'keyup']) await p.ev(`document.body.dispatchEvent(new KeyboardEvent('${t}',{key:'${k}',code:'${code}',keyCode:${n},bubbles:true,cancelable:true}));1`); await wait(150); };
    // Centro de uma casa de magia ou de um botão, em pontos da janela.
    const slot = async k => JSON.parse(await p.ev(`(()=>{const r=f.slots.get('${k}'),m=f.main.frame.world(),q=document.querySelector('canvas').getBoundingClientRect().width/H.S.w;return JSON.stringify([(m[4]+(r[0]+r[2]/2)*m[0])*q,(m[5]+(r[1]+r[3]/2)*m[3])*q])})()`));
    const spot = async (w, name) => JSON.parse(await p.ev(`(()=>{const n=f.${w}.at('${name}'),m=n.world(),b=n.o,q=document.querySelector('canvas').getBoundingClientRect().width/H.S.w;return JSON.stringify([(m[4]+b._width*Math.abs(m[0]/(b._xscale/100))/2)*q,(m[5]+b._height*Math.abs(m[3]/(b._yscale/100))/2)*q])})()`));
    await p.until('f.set', 10000); await key('z', 'KeyZ', 90); await p.until('f.main.on && f.slots.size > 5', 20000); await wait(1200); await p.shot('ajudante-caca.png');
    if (process.env.NOMES) console.log(await p.ev(`(()=>{const out=[];const go=(o,at,d)=>{for(const k of Object.keys(o??{})){const n=f.main.at(at+k);if(n&&n.o&&d<4&&n.o!==o){out.push(at+k);}}};return JSON.stringify([...H.S.live].map(n=>String(n.o)).filter(t=>/Macro/i.test(t)).slice(0,120))})()`));
    // Escolher a magia básica e uma ajuda.
    await click(...await slot('0:0')); await p.until('f.choosing', 4000); await wait(500); await p.shot('ajudante-escolher.png'); await click(...await slot(`2:${await p.ev('f.choices.indexOf(4)')}`)); assert.equal(await p.ev('f.set.skills[0]'), 4);
    await click(...await slot('0:1')); await p.until('f.choosing', 4000); await click(...await slot(`2:${await p.ev('f.choices.indexOf(9)')}`)); assert.equal(await p.ev('f.set.skills[1]'), 9);
    await click(...await slot('1:0')); await p.until('f.choosing', 4000); await click(...await slot(`2:${await p.ev('f.choices.indexOf(16)')}`)); assert.equal(await p.ev('f.set.buffs[0]'), 16); await wait(400);
    for (const [x, y, k, name] of [[1079, 152, 1, 'ajudante-pocao'], [1079, 212, 5, 'ajudante-grupo'], [1001, 327, 7, 'ajudante-condicao']]) { await click(x, y); await p.until('f.sub.on', 8000); await wait(700); await p.shot(name + '.png'); assert.ok(k); await p.ev('f.closeSub();1'); await wait(200); }
    for (const [n, name] of [[1, 'ajudante-coleta'], [2, 'ajudante-outros']]) { await p.ev(`f.main.send('ShowTap',${n},0);1`); await wait(600); await p.shot(name + '.png'); }
    // Guardar pela própria tela e ligar pela tecla.
    await p.ev(`f.main.send('ShowTap',0,0);1`); await wait(300); await click(...await spot('main', process.env.SALVAR ?? 'btnSave')); await wait(500); assert.deepEqual(c.helper?.skills, [4, 9, 0]); assert.equal(c.helper.buffs[0], 16); assert.equal(c.helper.main.length, 34);
    await key('z', 'KeyZ', 90); await p.until('!f.main.on', 4000); const m = s.mobs.spawn(3, at[0] + 4, at[1], 1, 0, { still: true }); Object.assign(m, { id: 6e5, zone: P.zone, next: Infinity, hp: 1e9, max: 1e9 }); s.hop(m, m.x, m.y); await key('Home', 'Home', 36); await p.until('f.bot?.on', 5000);
    const end = Date.now() + 15000; while (m.hp === 1e9 && Date.now() < end) await wait(100); assert.ok(m.hp < 1e9, 'caçou'); await wait(600); await p.shot('ajudante-ligado.png'); await key('Home', 'Home', 36); await p.until('!f.bot.on', 5000); assert.equal(P.bot, null);
    const bad = p.errors.filter(e => !/favicon/.test(String(e))); assert.deepEqual(bad, []); console.log('MU Helper na página ok');
  } catch (e) { failed = 1; console.error(e); await p.shot('ajudante-falha.tmp.png').catch(() => {}); console.error(p.errors); } return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
