// Missões na página: conversa com o NPC, janela da tecla T e resumo. Uso: node tests/missions.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-diario-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('missao', PASS); s.accounts.create(s.accounts.data.missao, 'Aprendiz', 1); const c = s.accounts.data.missao.chars[0]; Object.assign(c, { level: 60, zen: 5000, map: 0, x: 168, y: 129 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'missao',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; window.f = h.diary; return 1; })'); const P = [...s.players.values()][0];
    const click = async (x, y) => { await p.mouse('mouseMoved', x, y); await wait(120); for (const t of ['mousePressed', 'mouseReleased']) { await p.mouse(t, x, y, { button: 'left', clickCount: 1 }); await wait(100); } await wait(300); };
    // Centro de um botão da tela, em pontos da janela.
    const spot = async (w, name) => JSON.parse(await p.ev(`(()=>{const n=f.${w}.at('${name}'),m=n.world(),c=document.querySelector('canvas').getBoundingClientRect(),q=c.width/H.S.w,b=n.o;return JSON.stringify([(m[4]+b._width*Math.abs(m[0]/(b._xscale/100))/2)*q,(m[5]+b._height*Math.abs(m[3]/(b._yscale/100))/2)*q])})()`)), press = async (w, name) => click(...await spot(w, name));
    await p.until('f.sum.on && f.brief.length >= 1', 20000); await wait(1500); assert.ok(await p.ev(`(()=>{const n=['mcForms','_form','slQuestList','container','renderer0','txName'].reduce((n,k)=>[...n.kids.values()].find(c=>c.o?._name===k),f.sum.frame);return n.raw.length>0})()`), 'linhas do resumo'); await p.shot('diario-resumo.png');
    // Conversa com o soldado: escolher, ouvir, aceitar.
    const npc = s.mobs.list.find(m => m.type - 256 === 257 && Math.hypot(m.x - P.x, m.y - P.y) < 5); s.talk(P, npc); await p.until('f.talk && f.chat.on && f.talk.buttons', 20000); await wait(1500); await p.shot('diario-npc.png');
    const pick = (await p.ev('f.talk.buttons.findIndex(b=>b.i===440||b.i===441||b.i>=440)')); assert.ok(pick >= 0); await press('chat', `mcNpcQuest.mcNpcTalk.btnSelect${pick + 1}`); await p.until('f.talk.q', 4000); const which = await p.ev('f.talk.q[0]');
    for (let i = 0; i < 12 && await p.ev("f.talk.buttons[0].op==='more'"); i++) await press('chat', 'mcNpcQuest.mcNpcTalk.btnSelect1'); await wait(300); await p.shot('diario-aceitar.png'); assert.equal(await p.ev('f.talk.buttons[0].op'), 'yes'); await press('chat', 'mcNpcQuest.mcNpcTalk.btnSelect1'); await p.until(`f.list.some(o=>o[0]===${which})`, 5000); assert.equal(c.mq[which].s, 1);
    // Cumprida: a tela troca para o prêmio.
    const q = s.missions.main.get(which); c.mq[which].n = q.need; s.missions.show(P); await p.until('f.talk?.q?.[1]===2', 5000); await wait(500); await p.shot('diario-premio.png'); await press('chat', 'mcNpcQuest.mcNpcQuestState.btnConfirm'); await p.until(`!f.list.some(o=>o[0]===${which})`, 5000);
    await p.ev('f.close()'); assert.equal(await p.ev('f.chat.on'), false);
    // Janela T: guia, evolução, repetíveis e eventos.
    s.missions.speak(P, npc); s.missions.accept(P, which); s.missions.ask(P, { op: 'bye' }); await p.until(`f.list.some(o=>o[0]===${which})`, 5000); await p.ev('f.close();1'); for (const t of ['keyDown', 'keyUp']) await p.key(t, 't', 84); await p.until('f.win.on', 20000); await wait(1800); await p.shot('diario-guia.png');
    for (const [n, name] of [[1, 'evolucao'], [4, 'repetiveis'], [5, 'eventos']]) { await p.ev(`f.win.send('SelectTab', ${n});1`); await wait(900); assert.equal(await p.ev('f.tab'), n); await p.shot(`diario-${name}.png`); }
    // Receber o prêmio da guia pela janela.
    c.gq.s = 2; const was = c.gq.i, need = s.missions.guide.get(was); if (need.kind === 3 || need.kind === 1 || need.kind === 4) assert.fail('guia inesperada'); s.missions.show(P); await p.ev("f.win.send('SelectTab', 0);1"); await wait(700); await press('win', 'mcMyQuestInfo.mcMyGuideQuest.btnLeaveGuideQuestImmediately'); await p.until(`f.guide[0]!==${was}`, 5000); assert.ok(c.gq.i > was);
    // Ir ao lugar da missão.
    await p.ev("f.win.send('SelectTab', 4);1"); await wait(500); const x = P.x; await press('win', 'mcMyQuestInfo.mcMyQuest.btnLeaveQuestImmediately'); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 30000); for (let i = 0; i < 100 && !(P.zone.n === q.map && P.path.length || P.x !== x); i++) await wait(100); assert.equal(P.zone.n, q.map); assert.notEqual(P.x, x);
    if (p.errors.length) throw new Error('erros na página: ' + p.errors.slice(0, 3).join(' | ')); console.log('Missões na página ok');
  } catch (e) { console.error(e); console.log(await p.ev('JSON.stringify({on:f.sum.on,id:f.sum.id,n:f.list.length,g:f.guide,b:!!f.book,talk:f.talk,vm:H.vm.errors.map(String).slice(0,4)})').catch(String), p.errors.slice(0, 4)); await p.shot('diario-falha.tmp.png').catch(() => {}); failed = 1; } return failed;
}); await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
