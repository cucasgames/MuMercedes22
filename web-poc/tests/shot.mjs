// Fotografa lugares do mapa. Uso: node tests/shot.mjs nome x y distancia [giro] [inclinacao] ...
import { URL0, wait, withChrome } from './chrome.mjs';
const a = process.argv.slice(2);
await withChrome(async open => {
  const p = await open(URL0 + (process.env.QUERY ?? '/?mundo=1')); await p.until('window.cli && cli.info.texturesReady'); await wait(1500);
  console.log(await p.ev('JSON.stringify({ms:cli.info.texturesReady|0,ausentes:cli.info.missing,arquivos:cli.info.files})'));
  for (let i = 0; i + 5 < a.length + 0; i += 6) { const [n, x, y, d, az, inc] = a.slice(i, i + 6); await p.ev(`cli.m._poc_look(${x},${y},${d},${az},${inc})`); await wait(900); await p.shot(n + '.png'); console.log(n, await p.ev('document.getElementById("dados").textContent.replace(/\\n/g," | ")')); }
  if (p.errors.length) console.log(p.errors);
});
