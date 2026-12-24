// Movimento e efeitos no corpo, na página: vira sem saltos, anda e corre com as ações certas, ajudas em quem as tem (também nos outros e nos monstros) e o efeito de subir de nível. Uso: node tests/moving.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-anda-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('anda', PASS); s.accounts.create(s.accounts.data.anda, 'Andarilho', 1); const c = s.accounts.data.anda.chars[0]; Object.assign(c, { cls: 1, level: 200, str: 900, agi: 900, vit: 900, ene: 900, map: 0, x: 140, y: 125, zen: 0, ruud: 0, life: 9000, mana: 9000 }); c.items = { 0: { id: 5, lv: 9, dur: 50, opt: 0, skill: 0, luck: 0 }, 6: { id: 11 * 512 + 1, lv: 7, dur: 50, opt: 0, skill: 0, luck: 0 } };
    await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'anda',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await wait(1500);
    const P = [...s.players.values()][0], me = P.id; for (const m of s.mobs.list) m.next = Infinity; const go = (x, y) => p.ev(`cli.withBytes(new Uint8Array([1,${x},${y}]),(q,n)=>cli.m._poc_send(q,n));1`);
    // Um caminho de ida e volta, com o lugar e a direção de cada quadro.
    const track = async (points, ms) => { await p.ev(`(()=>{window.T=[];const f=()=>{T.push([performance.now(),...[0,1,2,3,4,5].map(i=>cli.m._poc_seen(${me},i))]);if(window.T.on!==0)requestAnimationFrame(f)};f();return 1})()`); for (const q of points) { await go(...q); await wait(ms); for (let i = 0; i < 80 && (P.x !== q[0] || P.y !== q[1]); i++) await wait(100); } await wait(700); return p.ev('(()=>{T.on=0;return T})()'); };
    const world = P.zone.world, free = (x, y) => !(world.attr(x, y) & 12), judge = (name, T) => {
      let jump = 0, spin = 0, stall = 0, run = 0; for (let i = 1; i < T.length; i++) { const dt = T[i][0] - T[i - 1][0]; if (dt > 60) continue; const d = Math.hypot(T[i][1] - T[i - 1][1], T[i][2] - T[i - 1][2]), a = Math.abs(((T[i][3] - T[i - 1][3]) % 360 + 540) % 360 - 180); jump = Math.max(jump, d - dt * .75); if (T[i][5] && T[i - 1][5]) { spin = Math.max(spin, a / dt); run = d < .01 ? run + dt : 0; stall = Math.max(stall, run); } }
      console.log(name, 'quadros', T.length, 'salto', jump.toFixed(1), 'giro/ms', spin.toFixed(2), 'parada no caminho ms', stall.toFixed(0), 'ações', [...new Set(T.filter(t => t[5]).map(t => t[4]))].join()); assert.ok(jump < 12, name + ': salto'); assert.ok(stall < 130, name + ': parou no meio do caminho'); };
    const X = P.x, Y = P.y; let A = [X + 6, Y], B = [X + 2, Y + 5]; if (!free(...A)) A = [X - 6, Y]; if (!free(...B)) B = [X - 2, Y - 5];
    const T1 = await track([A, B, [X, Y]], 2300); judge('cidade', T1); assert.ok(T1.some(t => t[4] === 50), 'anda desarmado na cidade');
    assert.deepEqual([P.x, P.y], [X, Y], 'chegou'); const L = T1.at(-1); assert.ok(Math.hypot(L[1] - X * 100 - 50, L[2] - Y * 100 - 50) < 1, 'termina no centro da casa');
    // Fora da cidade: anda e depois corre.
    s.hop?.(P, 0, 0); const spot = (() => { for (let y = 60; y < 200; y++) for (let x = 60; x < 200; x++) { let ok = 1; for (let i = 0; i < 26 && ok; i++) for (let j = -2; j < 3; j++) if (world.attr(x + i, y + j) & 13) ok = 0; if (ok) return [x, y]; } })(); assert.ok(spot, 'campo');
    s.travel(P, { map: 0, x: spot[0], y: spot[1] }); await p.until(`Math.abs(cli.m._poc_seen(${me},0)-${spot[0] * 100 + 50})<200`, 20000); await wait(1500);
    const T2 = await track([[spot[0] + 12, spot[1]], [spot[0] + 24, spot[1]]], 2700); judge('campo', T2); const acts = new Set(T2.filter(t => t[5]).map(t => t[4])); assert.ok(acts.has(52), 'anda armado ' + [...acts]); assert.ok(acts.has(80), 'corre armado ' + [...acts]); await p.shot('anda-corre.png');
    // Botão apertado: anda sem parar, seguindo o ponteiro, e só para depois de soltar.
    await go(...spot); await wait(200); P.path = []; await wait(1000); s.travel(P, { map: 0, x: spot[0], y: spot[1] }); await wait(2500); const hx = P.x, hy = P.y, box = await p.ev('[innerWidth,innerHeight]'), aim = await p.ev(`(()=>{for(let a=.1;a<.9;a+=.02)for(let b=.15;b<.8;b+=.02){const t=cli.m._poc_tile(a,b);if(t>=0&&(t&255)-${hx}>3&&Math.abs((t>>8)-${hy})<2&&!H.S.move(a*innerWidth,b*innerHeight))return [a,b]}return 0})()`); assert.ok(aim, 'ponto na tela');
    const mouse = (type, x, y) => p.cmd('Input.dispatchMouseEvent', { type, x: x * box[0], y: y * box[1], button: 'left', buttons: type === 'mouseReleased' ? 0 : 1, clickCount: 1 });
    await mouse('mousePressed', ...aim); await wait(4500); const far = Math.hypot(P.x - hx, P.y - hy); console.log('segurando andou', far.toFixed(1), 'casas'); assert.ok(far > 9, 'andou direto: ' + far); assert.ok(P.path.length, 'ainda anda'); await mouse('mouseReleased', ...aim); await wait(2600); const px = P.x, py = P.y; await wait(900); assert.deepEqual([P.x, P.y], [px, py], 'parou ao soltar');
    // Vestir e tirar muda a ficha aberta e a vida.
    const put = (a, b) => p.ev(`cli.withBytes(new Uint8Array([4,${a},${b}]),(q,n)=>cli.m._poc_send(q,n));1`), sheets = []; const raw = P.ws.send.bind(P.ws); P.ws.send = b => { if (b[0] === 21 || b[0] === 16) sheets.push([b[0], b.subarray(5).toString()]); return raw(b); };
    P.card = ' '; await put(0, 12); await wait(500); assert.ok(!c.items[0] && c.items[12], 'tirou'); assert.ok(sheets.some(x => x[0] === 21), 'ficha nova ao tirar'); const off = sheets.filter(x => x[0] === 21).at(-1)[1]; sheets.length = 0; await put(12, 0); await wait(500); assert.ok(c.items[0], 'vestiu'); const on = sheets.filter(x => x[0] === 21).at(-1)?.[1]; assert.ok(on && on !== off, 'ficha nova ao vestir'); P.ws.send = raw;
    // Ajudas no corpo, em si e num monstro.
    const B1 = s.buffs, shots = []; for (const [name, l] of [['escudo', [4]], ['vida', [8]], ['ataque-defesa', [1, 2]], ['reflexo', [71]], ['saude', [76]], ['veneno', [55]], ['gelo', [56]], ['atordoado', [61]]]) { B1.clear(P); for (const n of l) B1.give(P, n, 60); await p.until(`${l.every(n => [55, 56].includes(n)) ? 1 : `cli.m._magic_halos(${me})===${l.filter(n => n !== 55 && n !== 56 && n !== 61).length}`}`, 15000); await wait(1200); await p.shot(`ajuda-${name}.png`); shots.push(name); }
    B1.clear(P); await p.until(`cli.m._magic_halos(${me})===0`, 5000);
    const near = P.zone.mobs.list.find(m => m.foe && !m.dead && P.seen.has(m.id)); if (near) { B1.give(near, 58, 30); await p.until(`cli.m._magic_halos(${near.id})===1`, 8000); }
    // Subir de nível.
    for (const [name, evo] of [['nivel', 1], ['nivel2', 3]]) { c.evo = evo; const l = c.level; s.learn(P, 5e8); assert.ok(c.level > l, 'subiu'); await wait(700); await p.until('cli.m._magic_count(0) > 0', 6000); await p.shot(name + '.png'); await wait(2200); await p.until('cli.m._magic_count(0) === 0', 4000); }
  } catch (e) { failed = 1; console.error(e); await p.shot('anda-erro.tmp.png').catch(() => {}); }
  const errors = p.errors ?? []; if (errors.length) { failed = 1; console.log(errors.slice(0, 5)); } console.log(failed ? 'Movimento na página: FALHOU' : 'Movimento na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
