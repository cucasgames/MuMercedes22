// Abre um Chrome próprio (perfil temporário), joga com dois clientes e mede. Requer o servidor ligado com POC_BASELINE.
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
const CHROME = process.env.CHROME ?? 'C:/Program Files/Google/Chrome/Application/chrome.exe', URL0 = process.env.POC_URL ?? 'http://localhost:8090';
const prof = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-poc-')), out = path.resolve('results'), wait = ms => new Promise(r => setTimeout(r, ms));
const proc = spawn(CHROME, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${prof}`, '--no-first-run', '--window-size=1280,720', '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows', 'about:blank'], { stdio: 'ignore' });
let code = 1;
try {
  const pf = path.join(prof, 'DevToolsActivePort'); for (let i = 0; i < 100 && !fs.existsSync(pf); i++) await wait(100); await wait(200);
  const base = `http://127.0.0.1:${fs.readFileSync(pf, 'utf8').split('\n')[0]}`;
  const open = async url => {
    const t = await (await fetch(`${base}/json/new?${encodeURIComponent(url)}`, { method: 'PUT' })).json(), ws = new WebSocket(t.webSocketDebuggerUrl), w = new Map(), errors = []; let id = 0;
    await new Promise(r => { ws.onopen = r; });
    ws.onmessage = e => { const m = JSON.parse(e.data); if (m.id) w.get(m.id)(m); else if (m.method === 'Runtime.exceptionThrown' || (m.method === 'Runtime.consoleAPICalled' && m.params.type === 'error')) errors.push(JSON.stringify(m.params).slice(0, 300)); };
    const cmd = (method, params = {}) => new Promise(r => { w.set(++id, r); ws.send(JSON.stringify({ id, method, params })); });
    await cmd('Runtime.enable'); await cmd('Page.enable');
    const ev = async s => { const r = await cmd('Runtime.evaluate', { expression: s, awaitPromise: true, returnByValue: true }); if (r.result.exceptionDetails) throw new Error(JSON.stringify(r.result.exceptionDetails)); return r.result.result.value; };
    const until = async (s, ms = 120000) => { const end = Date.now() + ms; while (Date.now() < end) { if (await ev(s)) return; await wait(100); } throw new Error('tempo esgotado: ' + s); };
    return { ev, until, errors, front: () => cmd('Page.bringToFront'), close: () => cmd('Page.close'), shot: async n => fs.writeFileSync(path.join(out, n), Buffer.from((await cmd('Page.captureScreenshot', { format: 'png' })).result.data, 'base64')) };
  };
  const R = { data: new Date().toISOString(), cpu: os.cpus()[0].model, sistema: os.release() };

  const ready = 'window.cli && cli.info.texturesReady && cli.m._poc_stat(9) > 0';
  const a = await open(URL0); await a.until(ready); const b = await open(URL0 + '/?classe=2'); await b.until(ready); await b.until('cli.m._poc_stat(11) === 2'); await a.until('cli.m._poc_stat(11) === 2');
  R.cargaFria = await a.ev('({modelo:cli.info.modelReady,texturas:cli.info.texturesReady,ausentes:cli.info.missing})');
  await a.front(); const from = await a.ev('[cli.m._poc_stat(9),cli.m._poc_stat(10)]');
  // O nascimento é sorteado: tenta outros pontos se o servidor recusar o destino.
  for (const p of ['.35,.3', '-.4,-.3', '.3,-.4', '-.3,.35', '.15,.15']) { const n = await a.ev('cli.m._poc_stat(13)'); await a.ev(`cli.m._poc_click(${p})`); await wait(300); if (await a.ev('cli.m._poc_stat(13)') === n) break; }
  await wait(500); await a.shot('andando.png'); await wait(5500);
  const to = await a.ev('[cli.m._poc_stat(9),cli.m._poc_stat(10)]'); R.movimento = { de: from, para: to, passos: await a.ev('cli.m._poc_stat(12)'), recusas: await a.ev('cli.m._poc_stat(13)'), rttMs: await a.ev('cli.m._poc_stat(8)') };
  if (from[0] === to[0] && from[1] === to[1]) throw new Error('o personagem não andou');
  await a.ev('cli.m._poc_camera(0,-.35,.42)'); await wait(400); await a.shot('personagem.png'); await a.ev('cli.m._poc_camera(0,.35,1/.42)');
  await b.close(); await a.until('cli.m._poc_stat(11) === 1');

  R.unidadesPorQuadro = await a.ev('[0,1,2,3].map(k => cli.m._poc_kind_stride(k))');
  R.fps = {};
  for (const n of [0, 200, 500, 900]) { await a.ev(`cli.m._poc_crowd(${n})`); await wait(2500); R.fps[n] = await a.ev('({...medida, triangulos: cli.m._poc_stat(2), wasmMB: cli.m._poc_stat(4)/1048576, wasmEmUsoMB: cli.m._poc_stat(5)/1048576, gpuMB: cli.m._poc_stat(6)/1048576})'); if (n === 200) { await a.ev('cli.m._poc_camera(0,0,2)'); await wait(600); await a.shot('multidao.png'); await wait(600); } }
  await a.close();
  const c = await open(URL0); await c.until(ready); R.cargaCache = await c.ev('({modelo:cli.info.modelReady,texturas:cli.info.texturesReady,cache:cli.info.hits+"/"+cli.info.files})'); await c.close();

  const d = await open(URL0 + '/bench.html'); await d.until('window.resultado', 300000); R.comparacao = await d.ev('resultado');
  R.errosConsole = [...a.errors, ...b.errors, ...c.errors, ...d.errors];
  fs.writeFileSync(path.join(out, 'medicao.json'), JSON.stringify(R, null, 2) + '\n'); console.log(JSON.stringify(R, null, 1));
  code = R.errosConsole.length || R.comparacao.erro ? 1 : 0;
} finally { proc.kill(); await wait(800); try { fs.rmSync(prof, { recursive: true, force: true }); } catch {} }
process.exit(code);
