// Mostra imagens em uma folha, sobre fundo cinza. Uso: node tests/imgs.mjs saida.png foto.png ...
import fs from 'node:fs'; import path from 'node:path'; import { wait, withChrome } from './chrome.mjs';
const [out, ...f] = process.argv.slice(2);
await withChrome(async open => { const p = await open('about:blank'); await p.ev(`document.body.style='margin:0;background:#667;font:11px sans-serif;color:#fff';document.body.innerHTML=${JSON.stringify(f.map(x => `<div style="float:left;margin:3px"><div>${path.basename(x)}</div><img style="max-width:300px;max-height:190px;border:1px solid #f0f" src="data:image/${/jpe?g$/.test(x) ? 'jpeg' : 'png'};base64,${fs.readFileSync(x).toString('base64')}"></div>`).join(''))};1`); await wait(500); await p.shot(out); });
