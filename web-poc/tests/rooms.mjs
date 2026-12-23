// Telas do Kanturu, do Illusion Temple e do Doppelganger na página. Uso: node tests/rooms.mjs [kanturu|templo|duplo]
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs'; import { DG } from '../server/double.mjs'; import { IT } from '../server/temple.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-salas-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), E = s.events, what = process.argv.slice(2), has = k => !what.length || what.includes(k);
await s.accounts.add('salas', PASS); s.accounts.create(s.accounts.data.salas, 'Visitante', 1); const c = s.accounts.data.salas.chars[0]; Object.assign(c, { level: 500, evo: 3, zen: 2e6 });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  try {
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'salas',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 25000); await p.ev('telas.then(h => { window.H = h; window.Q = h.halls; return 1; })'); await wait(800);
    const P = [...s.players.values()][0], say = t => p.ev(`(()=>{const b=new TextEncoder().encode(${JSON.stringify(t)});cli.withBytes(b,(q,n)=>cli.m._poc_say(q,n));return 1})()`), sync = async map => { await p.until(`H.map.map === ${map} && document.getElementById("espera").hidden`, 40000); await wait(700); };
    const tell24 = o => { const j = Buffer.from(JSON.stringify(o)), b = Buffer.alloc(5 + j.length); b[0] = 24; b.writeUInt32LE(P.id, 1); j.copy(b, 5); P.ws.send(b); };
    const keep = setInterval(() => { P.hp = 1e7; }, 20), click = async (x, y, button = 'left') => { await p.mouse('mouseMoved', x, y); await wait(150); for (const t of ['mousePressed', 'mouseReleased']) { await p.mouse(t, x, y, { button, clickCount: 1 }); await wait(100); } await wait(300); }, room = ev => [...E.rooms].find(r => r.ev === ev);
    const spot = async (w, name) => JSON.parse(await p.ev(`(()=>{const n=Q.screens.${w}.at('${name}'),m=n.world(),b=n.o,q=document.querySelector('canvas').getBoundingClientRect().width/H.S.w;return JSON.stringify([(m[4]+b._width*Math.abs(m[0]/(b._xscale/100))/2)*q,(m[5]+b._height*Math.abs(m[3]/(b._yscale/100))/2)*q])})()`));
    if (process.env.NOMES) { await p.ev(`(Q.screens.${process.env.NOMES}.load(),1)`); await wait(6000); console.log(p.errors, await p.ev('H.vm.errors.map(e=>String(e).slice(0,600)).join()')); console.log(await p.ev(`JSON.stringify([...H.S.live].map(n=>String(n.o)).filter(t=>/temple|kanturu|Match|g_mc/i.test(t)).slice(0,90))`)); return 0; }
    if (has('kanturu')) {
      s.travel(P, { map: 38, x: 141, y: 187, dir: 1 }); await sync(38); await p.ev(`cli.withBytes(new TextEncoder().encode('\\x15{"k":"kanturu"}'),(a,n)=>cli.m._poc_send(a,n));1`); await p.until('Q.kind === 1 && Q.screens.tower.on', 8000); await wait(700); await p.shot('kanturu-entrada.png'); await click(...await spot('tower', 'mcKanturu2ndEnterNpc.btnClose')); await p.until('Q.kind === 0', 4000);
      tell24({ k: 'kanturu', info: true, users: 4, mobs: 17, ms: 754000 }); await p.until('Q.kind === 2 && Q.screens.tower.on', 6000); await wait(600); await p.shot('kanturu-painel.png'); tell24({ k: 'kanturu', info: false }); await p.until('Q.kind === 0', 4000);
    }
    if (has('templo')) {
      s.travel(P, { map: 79, x: 205, y: 57, dir: 1 }); await sync(79); for (const k in c.items) if (Object.is(+k, 8)) delete c.items[k]; await say('/evento it 12'); await wait(300); E.forced[IT] = Date.now() + 9000; assert.equal(E.enter(P, IT), ''); await sync(P.zone.n); const r = room(IT); while (r.phase === 'wait') await wait(50); await wait(1500); r.end = 0; while (r.phase !== 'play') await wait(50);
      await p.until('Q.match && Q.screens.board.on', 8000); await wait(1500); await p.shot('templo-painel.png'); const at = await spot('board', 'mcCursedTempleInfo.mcSkillFrame.ssMapSkillSlot0'); P.mp = 500; await p.ev('Q.use(0);1'); await wait(500); assert.ok(P.buffs[34], 'proteção'); console.log('casa', at);
      r.send({ k: 'temple', point: [3, 12] }); await wait(900); await p.shot('templo-pontos.png'); r.end = 0; await p.until('Q.screens.final.on', 9000); await wait(900); await p.shot('templo-resultado.png'); await click(...await spot('final', 'mcMatchResult.btnClose')); await p.until('!Q.screens.final.on', 4000); r.end = 0; await sync(79);
    }
    if (has('duplo')) {
      await say('/evento dg 12'); await wait(300); E.forced[DG] = Date.now() + 9000; assert.equal(E.enter(P, DG), ''); await sync(P.zone.n); const r = room(DG); while (r.phase !== 'play') await wait(50); await p.until('Q.race', 8000); await wait(4000); await p.shot('duplo-barra.png'); const t = r.teams[0]; t.goal = 1; t.at = 14; tell24({ k: 'double', n: 1, of: 3, ms: 4e5, pos: 14, ice: 8, us: [[1, 11], [0, 5]] }); await wait(1700); await p.shot('duplo-barra-1.tmp.png');
    }
    clearInterval(keep); console.log('faltando:', JSON.stringify(await p.ev('cli.info.missing'))); assert.equal(await p.ev('H.vm.errors.length'), 0, await p.ev('H.vm.errors.map(e => String(e).slice(0, 900)).join()')); assert.deepEqual(p.errors, []); console.log('salas na página: certo'); return 0;
  } catch (e) { console.error(e.message, p.errors.join().slice(0, 500)); await p.shot(`salas-erro-${what[0]}.tmp.png`); return 1; }
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
