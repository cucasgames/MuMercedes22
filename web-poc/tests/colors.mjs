// Folha com a cor do brilho de vários conjuntos em +11 e com as capas vistas por trás. Uso: node tests/colors.mjs → results/brilho-conjuntos.png e results/capas.png
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-cores-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, V = 0xFFFF, defs = s.items.defs;
// Um conjunto por cor da tabela, na ordem dos itens. Só entram os que têm as cinco peças.
const SETS = [1, 3, 4, 6, 7, 13, 14, 15, 16, 17, 18, 21, 28, 29, 31, 34].filter(n => [8, 9, 10, 11].every(g => defs.has(id(g, n)))).slice(0, 16).map(n => { const cls = Math.max(0, defs.get(id(8, n)).classes.findIndex(c => c > 0)); return { cls, ids: [V, V, defs.has(id(7, n)) ? id(7, n) : V, ...[8, 9, 10, 11].map(g => id(g, n)), V], lv: 11, name: defs.get(id(8, n)).name.replace(/ Armor/, '') }; });
// As capas de pano: a classe é a primeira que pode vestir.
const CLOTHS = [[12, 49], [12, 50], [12, 135], [12, 426], [12, 428], [12, 436], [13, 30]].map(([g, i]) => [Math.max(0, defs.get(id(g, i)).classes.findIndex(c => c > 0)), g, i]);
const CAPES = [[11, 12, 155], [11, 12, 158], [13, 12, 173], [13, 12, 174], [13, 12, 176], [13, 12, 178], [6, 12, 50], [4, 12, 40], ...CLOTHS].map(([cls, g, i]) => { const o = {}; Object.assign(o, { cls }); s.items.equip(Object.assign(o, { level: 1, str: 0, agi: 0, vit: 0, ene: 0, cmd: 0 })); return { cls, ids: [V, V, ...s.items.look(o).slice(2, 7).map(v => v[0]), id(g, i)], lv: 0, name: defs.get(id(g, i)).name }; });
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/?mundo=1`); await p.until('window.pronto', 60000); await p.ev(`document.getElementById('hud').hidden=true;1`);
  for (const [out, list, turn] of [['brilho-conjuntos.png', SETS, 20], ['capas.png', [...CAPES.map(k => ({ ...k, turn: 245 })), ...CAPES.map(k => ({ ...k, turn: 65 }))], 245]]) {
    const shots = []; await p.ev(`cli.m._poc_look(135.5,128.5,560,-.785,.45);1`);
    for (const k of list) { await p.ev(`cli.dressed(${k.cls},${JSON.stringify([...k.ids, ...Array(8).fill(k.lv)])}).then(n=>(cli.m._poc_scene_actor(n,13550,12850,${k.turn ?? turn}),1))`); await wait(k.turn && CLOTHS.some(c => id(c[1], c[2]) === k.ids[7]) ? 1500 : 350); await p.shot('t.tmp.png'); shots.push([fs.readFileSync('results/t.tmp.png').toString('base64'), k.name]); }
    const html = shots.map(([b, n]) => `<div style="float:left;width:${100 / Math.min(8, list.length)}%;height:${100 / Math.ceil(list.length / 8)}%;overflow:hidden;position:relative;font:bold 13px sans-serif;color:#ff0"><img style="position:absolute;left:50%;margin-left:-630px;top:-125px" src="data:image/png;base64,${b}"><span style="position:relative">${n}</span></div>`).join('');
    const q = await open('about:blank'); await q.ev(`document.documentElement.style.height='100%';document.body.style="margin:0;overflow:hidden;height:100%";document.body.innerHTML=${JSON.stringify(html)};1`); await wait(500); await q.shot(out);
  }
  fs.rmSync('results/t.tmp.png'); console.log('ausentes:', await p.ev('cli.info.missing.join()'), 'erros:', p.errors); return p.errors.length;
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code ? 1 : 0);
