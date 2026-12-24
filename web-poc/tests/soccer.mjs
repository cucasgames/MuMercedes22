// Battle Soccer na página, com duas pessoas em duas abas. Uso: node tests/soccer.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-bola-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
for (const m of s.zone(0).mobs.list) if (m.foe) m.next = Infinity;
const until = async (f, name, ms = 10000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + name); await wait(30); } }, mark = '11333311135555311355553113555531135555311135531111133111111331111'.slice(0, 64);
const code = await withChrome(async open => {
  const pages = []; let failed = 0;
  try {
    for (const [i, [name, cls]] of [['Rubra', 1], ['Azul', 2]].entries()) {
      const a = 'bola' + i; await s.accounts.add(a, PASS); s.accounts.create(s.accounts.data[a], name, cls); const c = s.accounts.data[a].chars[0]; Object.assign(c, { level: 300, map: 0, x: 80 + i * 2, y: 140 });
      s.guilds.data[['time', 'outro'][i]] = { name: ['Time', 'Outro'][i], mark, master: name, members: { [name]: 128 }, score: 0, notice: '', born: '2026-01-01' };
      const p = await open(`http://${i ? '127.0.0.1' : 'localhost'}:${s.port}/`); pages.push(p); await p.front(); await p.until('window.pronto', 60000);
      await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'${a}',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
      await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})'); p.p = [...s.players.values()].find(o => o.name === name);
    }
    const [A, B] = pages, ball = s.soccer.balls()[0], lines = P => P.ev(`JSON.stringify(H.crowd.match)`).then(JSON.parse);
    for (const [i, P] of pages.entries()) assert.equal(await P.ev('H.crowd.clan?.name'), ['Time', 'Outro'][i], 'a própria guilda logo ao entrar'); // os avisos que chegam antes de a tela abrir não se perdem
    s.unions.declare(B.p, 'Time', 1); await until(() => A.p.asked, 'desafio'); await A.front(); await wait(900); await A.shot('futebol-desafio.png'); await A.ev(`tela.onpointermove({clientX:585,clientY:316});1`); await wait(120); await A.mouse?.(585, 316); if (A.p.asked) await A.ev(`(()=>{const o={clientX:585,clientY:316,button:0,pointerId:1,preventDefault(){}};tela.setPointerCapture=()=>{};tela.onpointerdown(o);tela.onpointerup(o);return 1})()`);
    await until(() => s.soccer.match, 'aceite'); for (const P of pages) { await P.front(); await until(() => P.p.zone.n === 6 && !P.p.travel, 'campo', 40000); await P.until('document.getElementById("espera").hidden', 40000); }
    await until(() => s.soccer.match.go, 'apito', 15000); const w = s.soccer.match; assert.deepEqual((await lines(A)).my, 0); assert.deepEqual((await lines(B)).my, 1);
    // Clicar na bola anda até ela e chuta.
    await A.front(); s.travel(A.p, { map: 6, x: 60, y: 160, dir: 3 }); s.travel(B.p, { map: 6, x: 65, y: 163, dir: 1 }); await wait(1500); let at = null; await until(() => A.p.seen.has(ball.id), 'ver a bola'); for (let i = 0; i < 40 && !at; i++) { at = await A.ev(`(()=>{const o=[];for(let y=.1;y<.8;y+=.01)for(let x=.1;x<.95;x+=.01)if(cli.m._poc_pick(x,y)===${ball.id})o.push([x*innerWidth,y*innerHeight]);return o[o.length>>1]??null})()`); if (!at) await wait(100); } assert.ok(at, 'bola fora da tela');
    await wait(6500); const seen = await A.ev('JSON.stringify(H.crowd.area)').then(JSON.parse); assert.ok(seen.on && /Time/.test(seen.html) && /Outro/.test(seen.html), 'placar à vista'); assert.equal(await A.ev('cli.m._poc_capes()'), 2, 'as duas capas dos times'); await A.shot('futebol-campo.png'); const x = ball.x; await A.ev(`(()=>{const o={clientX:${at[0]},clientY:${at[1]},button:0,pointerId:1,preventDefault(){}};tela.setPointerCapture=()=>{};tela.onpointerdown(o);tela.onpointerup(o);return 1})()`); await until(() => ball.x > x, 'chute pelo clique');
    // Gol: o placar muda nas duas telas, cada uma com a própria guilda em cima.
    A.p.prey = null; await wait(1500); s.zone(6).mobs.move(ball, 62, 179); A.p.x = 62; A.p.y = 177; s.soccer.kick(A.p, ball); await until(() => w.score[0] === 20, 'gol'); s.travel(A.p, { map: 6, x: 61, y: 161, dir: 3 }); for (const P of pages) await P.until('H.crowd.match?.score[0] === 20', 5000); await A.until(`H.crowd.hostile(${B.p.id}, false)`, 5000); await wait(1200); await A.shot('futebol-gol.png'); await B.front(); await wait(1200); await B.shot('futebol-azul.png');
    // Quem recarrega a página volta a ver o placar; no fim ele some.
    s.unions.score(w, 0, 100); await A.front(); await A.until('H.crowd.match === null && !H.crowd.area.on', 5000); await until(() => A.p.zone.n === 0 && !A.p.travel, 'volta à cidade', 30000);
  } catch (e) { failed = 1; console.error(e); for (const [i, p] of pages.entries()) await p.shot(`futebol-falha-${i}.tmp.png`).catch(() => {}); }
  for (const p of pages) { const l = [...p.errors, ...await p.ev('window.H ? H.vm.errors.slice(0,6) : []').catch(() => [])]; if (l.length) { failed = 1; console.error(l.slice(0, 4).map(x => x.slice(0, 500))); } } return failed;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); console.log(code ? 'FALHOU' : 'Battle Soccer na página ok'); process.exit(code ? 1 : 0);
