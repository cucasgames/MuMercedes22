// Torneio do Tormented Square e Chaos Castle: Survival na página: o menu de Mait, os calendários, o convite, o placar, a classificação e os resultados. Uso: node tests/cups.mjs [torneio|survival]
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict'; import { WebSocket } from 'ws';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const only = process.argv[2], PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-cups-tela-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const till = async (f, what, n = 600) => { for (let i = 0; i < n && !f(); i++) await wait(100); assert.ok(f(), what); };
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0, tough;
  try {
    const make = async (acc, name, cls) => { await s.accounts.add(acc, PASS); s.accounts.create(s.accounts.data[acc], name, cls); return Object.assign(s.accounts.data[acc].chars[0], { cls, level: 450, map: 79, x: 57, y: 75, zen: 0 }); };
    await make('dupla1', 'Aurora', 1); await make('dupla2', 'Bruma', 2);
    const call = async (n, b, cookie = '') => { const r = await fetch(`http://127.0.0.1:${s.port}/api/${n}`, { method: 'POST', headers: { 'Content-Type': 'application/json', cookie }, body: JSON.stringify(b) }); return { cookie: r.headers.get('set-cookie')?.split(';')[0] ?? cookie, ...(await r.json().catch(() => ({}))) }; };
    const C = (await call('login', { account: 'dupla2', password: PASS, server: 0 })).cookie, e = await call('enter', { name: 'Bruma' }, C), ws = new WebSocket(`ws://127.0.0.1:${s.port}/world?ticket=${e.ticket}`); ws.on('message', d => { if (d[0] === 22) ws.send(Buffer.from([18])); });
    await p.front(); await p.until('window.pronto', 60000); await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'dupla1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.w = h.cups; return 1; })');
    const find = n => [...s.players.values()].find(o => o.name === n), P = find('Aurora'), B = find('Bruma'), both = [P, B], { dsf: T, ccf: K } = s.events.cups; tough = setInterval(() => { for (const o of both) if (!o.dead && o.hp < 1e8) o.hp = 1e9; }, 10);
    const mait = P.zone.mobs.list.find(m => m.type === 256 + 643); assert.ok(mait); s.travel(P, { map: 79, x: 48, y: 53, dir: 0 }); await wait(4000); await p.until('document.getElementById("espera").hidden', 60000); await p.ev(`H.talk(${mait.id});1`); await wait(3500); await p.shot('torneios-menu.png');
    // Clique de verdade, no meio do botão pedido, para provar o caminho todo da tela.
    const press = async n => { const [x, y] = await p.ev(`(()=>{const c=[...H.S.live].filter(c=>c.o._name==='${n}').find(c=>{for(let q=c;q;q=q.parent)if(q.o?._visible===false)return false;return true}),m=c.world();return [(m[4]+Number(c.o._width)/2)*H.S.fit,(m[5]+Number(c.o._height)/2)*H.S.fit]})()`); for (const t of ['mouseMoved', 'mousePressed', 'mouseReleased']) { await p.mouse(t, x, y, t === 'mouseMoved' ? {} : { button: 'left', clickCount: 1 }); await wait(150); } };
    const ready = () => p.until('document.getElementById("espera").hidden', 60000);
    if (only !== 'survival') {
      T.lists().winner.push({ names: ['Pedra', 'Vento'], points: 812300 }); T.lists().semi.push({ names: ['Lua', 'Sol'], points: 96500 }, { names: ['Rio', 'Mar'], points: 84200 }); Object.assign(T.rule, { before: 1, wait: .15, round: .15, rest: 6, teams: 1, users: 2 }); T.rehearse(1); T.cal.forced = 0; // só na prova: uma dupla basta
      await press('btnEnterDevilSquare'); await wait(3500); await p.shot('torneio-calendario.png'); await press('btnTournamentUser'); await wait(800); await p.shot('torneio-semifinal.png');
      P.party = B.party = { list: [P, B], last: '' }; await press('btnRequestEnter'); await till(() => T.q.teams[0], 'pedido'); await wait(2500); await p.shot('torneio-convite.png');
      ws.send(Buffer.concat([Buffer.from([21]), Buffer.from('{"k":"dsfaccept","ok":true}')])); await press('btnEnterOK'); await till(() => both.every(o => o.zone.n === 102 && !o.travel), 'no mapa 102'); await ready(); T.cycle.start = Date.now() + 1000;
      await till(() => T.q.state === 2 && T.q.round === 1, 'rodada 1'); const z = P.zone; for (const m of z.mobs.list.slice(0, 5)) z.event.slain(P, m, [[P.id, 1]]); await p.until('H.square.playing', 9000); await wait(2500); await p.shot('torneio-placar.png');
      T.q.round = 15; T.q.left = 0; await till(() => T.q.sent, 'resultado'); await wait(2000); await p.shot('torneio-resultado.png'); await till(() => both.every(o => o.zone.n === 79 && !o.travel), 'volta'); await ready(); assert.ok(T.lists().semi.some(t => t.names[0] === 'Aurora')); await p.ev('H.square.close();1'); if (P.party) P.party = B.party = null;
    }
    if (only !== 'torneio') {
      for (const [i, n] of ['Lua', 'Sol', 'Rio', 'Mar', 'Pedra', 'Aurora', 'Vento'].entries()) K.score({ name: n }, 60 - i * 7, 1); Object.assign(K.rule, { before: .5, wait: .1, play: 1, stay: .3 }); K.rehearse(1); K.cal.forced = 0; await p.ev('H.hide?.call;w.packet({k:"mait"});1'); await wait(2500);
      await press('btnEnterChaosCatle'); await wait(3500); await p.shot('survival-calendario.png'); await press('btnPrelimRank'); await wait(3000); await p.shot('survival-classificacao.png'); await p.ev('w.close();1');
      for (const o of both) o.zone.world.att[3 + o.y * 256 + o.x] |= 1; ws.send(Buffer.concat([Buffer.from([21]), Buffer.from('{"k":"ccfenter"}')])); await press('btnEnterChaosCastle'); await till(() => both.every(o => o.zone.n === 97 && !o.travel), 'no castelo ' + K.why(P)); await ready(); K.cycle.start = Date.now(); const r = K.room, w = P.zone;
      // o começo da sala foi marcado quando ela abriu: a prova espera o minuto da entrada
      await till(() => r.phase === 'play', 'a batalha', 900); await wait(3000); await p.shot('survival-batalha.png'); r.people.get(P.id).kills = 12; r.beat(P); r.beat(P); for (const m of w.mobs.list.filter(m => m.foe && !m.dead)) { m.dead = true; w.mobs.leave(m); } r.end = Date.now(); await till(() => r.phase === 'end', 'fim'); await wait(3000); await p.shot('survival-resultado.png');
      await till(() => both.every(o => o.zone.n === 79 && !o.travel), 'volta do castelo'); assert.equal(K.lists()[1].find(e => e.name === 'Aurora').points, 25 + 16 + 3);
    }
  } catch (e) { failed = 1; console.error(e); await p.shot('cups-erro.tmp.png').catch(() => {}); } clearInterval(tough);
  const bad = await p.ev('H.vm.errors.map(String).slice(0,3)').catch(() => []); if (bad?.length) { failed = 1; console.log(bad); } if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'Torneios na página: FALHOU' : 'Torneios na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
