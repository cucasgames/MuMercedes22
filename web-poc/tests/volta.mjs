// Atualização do jogo com gente dentro: a página espera, recarrega e volta ao mesmo personagem. Uso: node tests/volta.mjs
import assert from 'node:assert/strict'; import { randomBytes } from 'node:crypto'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const accountsFile = path.join(fs.mkdtempSync(path.join(os.tmpdir(), 'mu-volta-')), 'contas.json'), PASS = randomBytes(6).toString('hex'); let s = await start({ port: 0, accountsFile }), code = 1; const port = s.port, a = await s.accounts.add('teste', PASS); assert.ok(!s.accounts.create(a, 'Voltador', 1)); { const m = s.mobs.list.find(m => m.foe && !m.still && !(s.zone(0).world.attr(m.x, m.y) & 1)); Object.assign(a.chars[0], { level: 380, map: 0, x: m.x, y: m.y, zen: 1e7 }); } // no campo: na área segura o MU Helper não liga
const until = async (f, what) => { for (let i = 0; i < 600; i++) { if (f()) return; await wait(50); } throw new Error('tempo esgotado: ' + what); };
await withChrome(async open => {
  const p = await open(`http://localhost:${port}/`), one = () => [...s.players.values()][0], inside = `window.pronto && !document.getElementById("jogo").hidden && cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden`, back = async what => { await p.until(`!window.marca && ${inside}`, 60000); assert.equal(one()?.name, 'Voltador', what); };
  try {
    await p.until('window.pronto', 60000); assert.equal(await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'teste',password:'${PASS}',server:0})}).then(r=>r.status)`), 200);
    await p.ev('location.reload();1'); await wait(500); await p.until(`window.pronto && [...document.querySelectorAll('#ui button')].some(b=>b.textContent==='Entrar'&&!b.disabled)`, 60000); assert.equal(s.players.size, 0); // recarregar por conta própria não entra sozinho
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until(inside, 60000); await until(one, 'entrou');
    // o arquivo das sessões não guarda o código do cookie
    const kept = JSON.parse(fs.readFileSync(path.join(path.dirname(accountsFile), 'sessoes.json'), 'utf8')); assert.equal(kept.l.length, 1); assert.match(kept.l[0][0], /^[0-9a-f]{64}$/); assert.equal(kept.l[0][1], 'teste');
    // atualização: desliga de verdade e liga de novo na mesma porta
    Object.assign(s.helper.set(one().char).main, { 14: 1 }); s.helper.start(one()); assert.ok(one().bot, 'MU Helper ligou'); one().bot.min = 0; const at = [one().zone.n, one().x, one().y]; await p.ev('window.marca=1'); await s.stop(); await p.until(`/atualizado/.test(document.getElementById('aviso').textContent) && !document.getElementById('espera').hidden`, 20000); await wait(1500); await p.shot('volta-atualizando.png'); assert.equal(await p.ev('window.marca'), 1);
    s = await start({ port, accountsFile }); await back('depois da atualização'); assert.deepEqual([one().zone.n, one().x, one().y], at); await until(() => one()?.bot?.since || one()?.bot?.paid, 'MU Helper voltou ligado'); console.log('atualização ok');
    // internet caiu
    await p.ev('window.marca=1'); one().ws.terminate(); await back('depois da queda'); console.log('queda ok');
    // a conexão antiga ainda presa no servidor sai para dar lugar a quem volta; a viva, não
    const enter = `fetch('/api/enter',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({name:'Voltador',back:true})}).then(r=>r.status)`; assert.equal(await p.ev(enter), 409);
    Object.defineProperty(one(), 'at', { get: () => 0, set() {} }); await p.ev('window.marca=1'); assert.equal(await p.ev(enter), 200); assert.equal(s.players.size, 0); await back('conexão presa'); console.log('conexão presa ok');
    // desconectado de propósito não volta
    await p.ev('window.marca=1'); one().ws.close(1008, 'desconectado'); await p.until(`!!document.querySelector('.server')`, 60000); assert.equal(await p.ev('window.marca'), 1); await wait(1500); assert.equal(s.players.size, 0); console.log('expulso ok');
    assert.deepEqual(p.errors.filter(e => !/favicon|Failed to fetch|ERR_/.test(String(e))), []); code = 0; console.log('Volta ok');
  } catch (e) { console.error(e); await p.shot('volta-erro.tmp.png'); }
}); s.close(); process.exit(code);
