// Abre vários mapas e anota o que falta em cada um. Uso: node tests/tour.mjs 1 2 3 ...  Grava results/mapas.json e fotos results/w*.tmp.png
import fs from 'node:fs';
import { URL0, wait, withChrome } from './chrome.mjs';
const all = fs.existsSync("results/mapas.json") ? JSON.parse(fs.readFileSync("results/mapas.json")) : {}; // refaz só os mapas pedidos
await withChrome(async open => { for (const w of process.argv.slice(2)) {
  const p = await open(URL0 + '/?mundo=' + w);
  try {
    await p.until('!!window.cli || document.getElementById("dados")?.textContent.startsWith("Falha")', 90000);
    if (!await p.ev('!!window.cli')) { all[w] = { falha: await p.ev('document.getElementById("dados").textContent') }; continue; }
    await p.until('cli.info.texturesReady'); await p.ev('cli.m._poc_look(...cli.busy(), 2600, -.785, .724); document.getElementById("hud").hidden = true'); await wait(700); await p.shot('w' + w + '.tmp.png');
    all[w] = await p.ev('({ms: Math.round(cli.info.texturesReady), arquivos: cli.info.files, gpuMB: Math.round(cli.m._poc_stat(6)/1048576), fps: Math.round(window.medida?.fps), objetos: cli.m._world_visible(), ausentes: cli.info.missing})'); if (p.errors.length) all[w].erros = p.errors;
  } catch (e) { all[w] = { falha: String(e) }; } finally { await p.close(); }
} });
fs.writeFileSync('results/mapas.json', JSON.stringify(all, null, 1) + '\n');
for (const [w, r] of Object.entries(all)) console.log(w, r.falha ?? `${r.ms} ms, ${r.gpuMB} MB, ${r.fps} fps, ${r.objetos} obj, ausentes ${r.ausentes.length}: ${r.ausentes.slice(0, 5)}`, r.erros ?? '');
