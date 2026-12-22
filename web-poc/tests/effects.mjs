// Fotografa os efeitos de Lorencia: fogos, lampiões, casa, chafariz, bichos. Uso: node tests/effects.mjs nome x y distância giro inclinação ...
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const s = await start({ port: 0, accountsFile: 'results/contas-efeitos.tmp.json' }), a = process.argv.slice(2);
await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); await p.ev(`document.getElementById('hud').hidden=true;cli.enterWorld(1,[]).then(()=>1)`);
  for (let i = 0; i + 5 < a.length; i += 6) { const [n, x, y, d, az, inc] = a.slice(i, i + 6); await p.ev(`cli.m._poc_look(${x},${y},${d},${az},${inc})`); await wait(2500); await p.shot(n + '.png'); console.log(n, await p.ev('JSON.stringify({particulas:cli.m._fx_count(0),luzes:cli.m._fx_count(1),passaros:cli.m._fx_count(2),peixes:cli.m._fx_count(3),...medida})')); }
  if (p.errors.length) console.log(p.errors);
});
s.close(); process.exit(0);
