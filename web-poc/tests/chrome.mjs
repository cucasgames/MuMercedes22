// Abre um Chrome próprio, com perfil temporário, e controla as abas pelo protocolo de depuração.
import { spawn } from 'node:child_process';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
export const wait = ms => new Promise(r => setTimeout(r, ms)), URL0 = process.env.POC_URL ?? 'http://localhost:8090';
export async function withChrome(run) {
  const CHROME = process.env.CHROME ?? 'C:/Program Files/Google/Chrome/Application/chrome.exe', out = path.resolve('results'), prof = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-poc-'));
  const proc = spawn(CHROME, ['--headless=new', '--remote-debugging-port=0', `--user-data-dir=${prof}`, '--no-first-run', '--window-size=1280,720', '--disable-background-timer-throttling', '--disable-renderer-backgrounding', '--disable-backgrounding-occluded-windows', 'about:blank'], { stdio: 'ignore' });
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
      return { ev, until, errors, cmd, key: (type, key, code) => cmd('Input.dispatchKeyEvent', { type, key, code: key, windowsVirtualKeyCode: code, ...(type === 'keyDown' && key === 'Enter' && { text: '\r' }) }), mouse: (type, x, y, more = {}) => cmd('Input.dispatchMouseEvent', { type, x, y, ...more }), front: () => cmd('Page.bringToFront'), close: () => cmd('Page.close'), shot: async n => fs.writeFileSync(path.join(out, n), Buffer.from((await cmd('Page.captureScreenshot', { format: 'png' })).result.data, 'base64')) };
    };
    return await run(open);
  } finally { proc.kill(); await wait(800); try { fs.rmSync(prof, { recursive: true, force: true }); } catch {} }
}
