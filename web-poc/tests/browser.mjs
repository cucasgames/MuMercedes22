// Joga com dois clientes, em contas temporárias, e mede. Requer POC_BASELINE (pasta "motor" da versão anterior).
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { randomBytes } from 'node:crypto';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const out = path.resolve('results'), PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-medir-'));
const s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), URL0 = `http://localhost:${s.port}`; await s.accounts.add('medira', PASS); await s.accounts.add('medirb', PASS);
for (const [k, n, c] of [['medira', 'Cavaleiro', 1], ['medirb', 'Fada', 2]]) if (s.accounts.create(s.accounts.data[k], n, c)) throw new Error('criação');
// Entra pela interface; a aba nova parte da tela de login.
async function join(open, account) {
  const p = await open(URL0 + '/?medir=1'); await p.until('window.pronto', 60000);
  await p.ev(`(async()=>{await fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'${account}',password:'${PASS}',server:0})});delete window.pronto;location.reload();return 1})()`);
  await wait(300); await p.until('window.pronto', 60000); await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until(ready, 60000); return p;
}
const ready = 'cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden';
const code = await withChrome(async open => {
  const R = { data: new Date().toISOString(), cpu: os.cpus()[0].model, sistema: os.release() };

  const f = await open(URL0); await f.until('window.pronto', 60000); R.loginFrioMs = await f.ev('Math.round(performance.now())'); await f.close();
  const a = await join(open, 'medira'), b = await join(open, 'medirb'); await b.until('cli.m._poc_stat(14) === 2'); await a.until('cli.m._poc_stat(14) === 2');
  await a.front(); const from = await a.ev('[cli.m._poc_stat(9),cli.m._poc_stat(10)]');
  // O nascimento é sorteado: tenta outros pontos se o servidor recusar o destino.
  for (const p of ['.35,.3', '-.4,-.3', '.3,-.4', '-.3,.35', '.15,.15']) { const n = await a.ev('cli.m._poc_stat(13)'); await a.ev(`cli.m._poc_click(${p})`); await wait(300); if (await a.ev('cli.m._poc_stat(13)') === n) break; }
  await wait(500); await a.shot('andando.png'); await wait(5500);
  const to = await a.ev('[cli.m._poc_stat(9),cli.m._poc_stat(10)]'); R.movimento = { de: from, para: to, passos: await a.ev('cli.m._poc_stat(12)'), recusas: await a.ev('cli.m._poc_stat(13)'), rttMs: await a.ev('cli.m._poc_stat(8)') };
  if (from[0] === to[0] && from[1] === to[1]) throw new Error('o personagem não andou');
  await a.ev('cli.m._poc_camera(0,-.35,.42)'); await wait(400); await a.shot('personagem.png'); await a.ev('cli.m._poc_camera(0,.35,1/.42)');
  await b.close(); await a.until('cli.m._poc_stat(14) === 1');

  R.unidadesPorQuadro = await a.ev('[0,1,2,3].map(k => cli.m._poc_kind_stride(k))');
  R.fps = {}; await a.ev('crowdReady().then(() => 1)');
  for (const n of [0, 200, 500, 900]) { await a.ev(`cli.m._poc_crowd(${n})`); await wait(2500); R.fps[n] = await a.ev('({...medida, triangulos: cli.m._poc_stat(2), wasmMB: cli.m._poc_stat(4)/1048576, wasmEmUsoMB: cli.m._poc_stat(5)/1048576, gpuMB: cli.m._poc_stat(6)/1048576})'); if (n === 200) { await a.ev('cli.m._poc_camera(0,0,2)'); await wait(600); await a.shot('multidao.png'); await wait(600); } }
  await a.close();
  const c = await open(URL0 + '/?mundo=1'); await c.until('window.pronto', 60000); R.lorenciaEClassesCacheMs = await c.ev('Math.round(cli.info.modelReady)'); await c.close();

  const d = await open(URL0 + '/bench.html'); await d.until('window.resultado', 300000); R.comparacao = await d.ev('resultado');
  R.errosConsole = [...a.errors, ...b.errors, ...c.errors, ...d.errors];
  fs.writeFileSync(path.join(out, 'medicao.json'), JSON.stringify(R, null, 2) + '\n'); console.log(JSON.stringify(R, null, 1));
  return R.errosConsole.length || R.comparacao.erro ? 1 : 0;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
