// Junta várias fotos em uma folha. Uso: node tests/sheet.mjs saida.png foto1.png foto2.png ...
import fs from 'node:fs';
import { wait, withChrome } from './chrome.mjs';
const [out, ...files] = process.argv.slice(2);
await withChrome(async open => {
  const p = await open('about:blank'); const imgs = files.map(f => `<img title="${f}" style="width:420px;float:left" src="data:image/png;base64,${fs.readFileSync('results/' + f).toString('base64')}">`).join('');
  await p.ev(`document.body.style.margin=0;document.body.innerHTML=${JSON.stringify(imgs)};1`); await wait(500); await p.shot(out);
});
