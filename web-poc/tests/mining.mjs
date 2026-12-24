// Mineração na página: buracos no chão, clique, gesto com a picareta, pergunta de continuar, prêmio e fogos. Uso: node tests/mining.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-mina-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i;
const it = (g, i, dur = 1, more = {}) => ({ id: id(g, i), lv: 0, skill: 0, luck: 0, opt: 0, dur, ...more });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    const hole = s.mining.holes.find(o => o.map === 8 && o.t === 605), near = s.mining.of(8);
    await s.accounts.add('mina1', PASS); s.accounts.create(s.accounts.data.mina1, 'Mineira', 1); const c = s.accounts.data.mina1.chars[0]; Object.assign(c, { cls: 1, level: 400, map: 8, x: hole.x + 3, y: hole.y + 1, zen: 5e6 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'mina1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); const P = [...s.players.values()][0];
    const until = async (f, what, ms = 9000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(50); } };
    for (const k in c.items) if (+k === 0 || +k === 1 || +k >= 12) delete c.items[k]; c.items[0] = it(0, 41, 255); s.purse(P); s.show(P); for (const m of P.zone.mobs.list) if (Math.hypot(m.x - hole.x, m.y - hole.y) < 14) { m.dead = true; m.gone = true; m.back = Infinity; P.zone.ground.hide(m); }
    // um buraco em cada estágio, para a foto
    await p.until(`H.mines.holes.size === ${near.length}`, 10000); console.log('minas na tela'); await p.until('cli.m._magic_props() > 0', 10000); await wait(1200); await p.shot('mina-buraco.png');
    const [x, y] = await p.ev(`(()=>{for(let y=.1;y<.8;y+=.004)for(let x=.2;x<.8;x+=.003)if(cli.m._poc_tile(x,y)===${hole.y * 256 + hole.x})return [x+.004,y+.005];return null})()`), box = await p.ev('[document.querySelector("canvas").clientWidth,document.querySelector("canvas").clientHeight]');
    for (const k of s.mining.kinds.values()) k.rates = [1e6, 1e6, 1e6, 1e6, 1e6]; const tap = async (px, py) => { for (const [type, extra] of [['mouseMoved', {}], ['mousePressed', { button: 'left', clickCount: 1 }], ['mouseReleased', { button: 'left', clickCount: 1 }]]) { await p.mouse(type, px, py, extra); await wait(110); } };
    await tap(x * box[0], y * box[1]); await until(() => P.dig, 'começar a minerar'); assert.ok(Math.max(Math.abs(P.x - hole.x), Math.abs(P.y - hole.y)) <= 1); await p.until('cli.m._poc_gesture_at(cli.m._poc_stat(15), 416) > 8', 5000); await p.ev('cli.m._poc_camera(0,0,.45);1'); await wait(250); await p.shot('mina-golpe.png'); await p.ev('cli.m._poc_camera(0,0,1/.45);1');
    await until(() => !P.dig, 'fim do golpe'); await wait(500); await p.shot('mina-pergunta.png'); assert.equal(hole.stage, 1);
    const say = o => p.ev(`cli.withBytes(new TextEncoder().encode('\\x15' + ${JSON.stringify(JSON.stringify(o))}), (a, n) => cli.m._poc_send(a, n));1`);
    await tap(585, 316); /* Sim */ await until(() => P.dig, 'continuar pela pergunta');
    await until(() => !P.dig, 'segundo golpe'); assert.equal(hole.stage, 2); await wait(300); hole.stage = 4; await say({ k: 'mine', id: hole.id }); await until(() => P.dig, 'último golpe'); await until(() => !P.dig, 'fim do último'); await wait(900); await p.shot('mina-fogos.png'); await until(() => Object.values(c.items).filter(o => o.id === id(14, 13)).reduce((t, o) => t + o.dur, 0) >= 33, 'prêmio');
    assert.equal(await p.ev(`H.mines.holes.get(${hole.id}).s`), -1); await until(() => hole.up, 'o buraco volta', 13000); await wait(300); assert.equal(await p.ev(`H.mines.holes.get(${hole.id}).s`), 0);
    // os três desenhos lado a lado, para a foto
    await p.ev('H.mines.hide();cli.m._poc_camera(0,0,.6);1'); const spots = [[605, 0], [605, 2], [605, 4], [606, 0], [606, 2], [606, 4], [607, 0], [607, 2], [607, 4]].map(([t, s2], i) => ({ id: 9000 + i, t, s: s2, x: P.x - 2 + (i % 3) * 2, y: P.y - 2 + Math.floor(i / 3) * 2 }));
    await p.ev(`H.mines.packet({k:'holes',l:${JSON.stringify(spots)}});1`); await wait(1500); await p.shot('mina-desenhos.png');
  } catch (e) { failed = 1; console.error(e); await p.shot('mina-erro.tmp.png').catch(() => {}); }
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'mineração na página: FALHOU' : 'mineração na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
