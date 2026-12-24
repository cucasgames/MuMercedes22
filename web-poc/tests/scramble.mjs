// Scramble Words na página: avisos, respostas na conversa e prêmio. Uso: node tests/scramble.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-palavra-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
await s.accounts.add('palavra', PASS); s.accounts.create(s.accounts.data.palavra, 'Letrada', 1); const c = s.accounts.data.palavra.chars[0]; Object.assign(c, { level: 300, map: 0, x: 140, y: 125, zen: 0, ruud: 0 });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); await p.until('window.pronto', 60000);
  await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'palavra',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`);
  await wait(500); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})');
  const say = t => p.ev(`(()=>{cli.withBytes(new TextEncoder().encode(${JSON.stringify(t)}),(q,n)=>cli.m._poc_say(q,n));return 1})()`), until = async (f, what) => { for (let i = 0; i < 200; i++) { if (f()) return; await wait(30); } throw new Error('tempo esgotado: ' + what); };
  await say('/evento palavras'); await until(() => s.scramble.state.state === 'play', 'começo'); await wait(900); await p.shot('palavras-rodada.png'); await say('/scramble errada'); await wait(700); await p.shot('palavras-resposta.tmp.png'); const word = s.scramble.state.word; await say('/scramble ' + word); await until(() => s.scramble.state.state === 'ready', 'acerto'); await wait(900); await p.shot('palavras.png');
  const errors = [...p.errors, ...await p.ev('H.vm.errors.slice(0,6)')]; assert.deepEqual(errors, []); return 0;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); console.log(code ? 'FALHOU' : 'Scramble Words na página ok'); process.exit(code ? 1 : 0);
