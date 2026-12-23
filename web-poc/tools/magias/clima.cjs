// Grava o clima de cada mapa (chuva, neve, folhas, cinzas, bolhas): executa a criação e o movimento (0x01329746) e o desenho (0x01329E54) das partículas do ar, com o herói parado.
// Uso: node tools/magias/clima.cjs            -> web/cenario/c<n>.bin.gz e clima.json      node tools/magias/clima.cjs <mapa> [atributo]   só mostra
// As gotas nascem numa caixa em volta do herói. A página repete a caixa lado a lado pelo mapa, e a gravação dá a volta como as dos objetos.
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { fork } = require('child_process'), { Palco, HERO, O, DATA, pop } = require('./palco.cjs'), G = require('./gravar.cjs'), { looker, ask, CLASS } = require('../objetos.cjs');
const OUT = path.join(__dirname, '../../web/cenario/'), AIR = 0xa85b580, SLOT = 0xb4, MAIN = 0x32020000, WARM = 300, LOOP = 125, TAIL = 200, THING = 0x3c000000;
function record(map, wall = 0) {
  require('./imagens.cjs').use(map);
  const p = new Palco({ skill: 0 }), e = p.e, H = e.hooks, steps = [], cap = G.capture(p), mine = new Set(), born = []; looker(e, H, map); cap.lights = false; H[0xa0309a] = () => 1; // sempre à vista
  // Mapas novos: criação e movimento passam pela classe do mapa (0x00C3AC73 e 0x00C3ADC1).
  for (const [slot, via] of [[0x64, 0xc3ac73], [0x68, 0xc3adc1]]) H[via] = CLASS[map] ? ask([CLASS[map]], slot, 1) : pop(1, () => 0);
  for (const f of [0x132cdfc, 0x132ce27, 0x132ce52, 0x132ce7d, 0x132cea8, 0x132ced3]) H[f] = () => { e.w32(THING, CLASS[map] ?? 0); return THING; };
  let splash = false;
  const spark = H[0x148e133]; H[0x148e133] = E => { if (splash) spark(E); return 0; }; const put = H[0x148e133];
  e.w32(0x209a5cc, map); e.w16(0xbc4fb98 + 2 * (((HERO[1] / 100 | 0) << 8) + (HERO[0] / 100 | 0)), wall); e.w8(O(MAIN), 1); e.w32(MAIN + 0x188, HERO[0] / 100 | 0); e.w32(MAIN + 0x18c, HERO[1] / 100 | 0); HERO.forEach((v, k) => { e.wf(O(MAIN) + 0x158 + 4 * k, v); e.wf(MAIN + 0x1b4 + 4 * k, v); });
  const live = i => e.r8(AIR + i * SLOT + 8);
  for (let s = 0; s < WARM + LOOP + TAIL; s++) {
    e.wf(0x7488a10, 1000 + s * 40); e.api[0x1d528ec] = () => 1024 + s * 40; const was = Array.from({ length: 200 }, (_, i) => live(i)); splash = s >= WARM && s < WARM + LOOP; H[0x148e133] = splash ? spark : put; p.call(0x1329746, [], AIR); if (s < WARM) continue;
    for (let i = 0; i < 200; i++) if (!was[i] && live(i)) { if (s < WARM + LOOP) { mine.add(i); const a = AIR + i * SLOT; born.push(Array.from({ length: 40 }, (_, k) => e.rf(a + 0xc + k * 4))); } else mine.delete(i); } else if (!live(i)) mine.delete(i);
    if (s >= WARM + LOOP && !mine.size) break; const hide = []; for (let i = 0; i < 200; i++) if (live(i) && !mine.has(i)) { hide.push(i); e.w8(AIR + i * SLOT + 8, 0); } p.call(0x12fc1a8, [], 0xa984b88); p.call(0x1387c8b, [], 0xa864234); cap.take(); p.call(0x1329e54, [], AIR); p.draw(); steps.push(cap.take()); for (const i of hide) e.w8(AIR + i * SLOT + 8, 1); }
  const loop = steps.slice(0, LOOP); steps.slice(LOOP).forEach((s, i) => loop[i % LOOP].prims.push(...s.prims)); return { skill: 0, dist: 1, hit: 1, act: 0, speed: 0, steps: loop, made: cap.made, blurs: 0, cls: 0, born, length: steps.length, unknown: e.unknown };
}
module.exports = { record };
if (require.main === module && process.argv[2]) { const r = record(+process.argv[2], +(process.argv[3] ?? 0)); G.resume(r); console.log(r.length, 'nascidas', r.born.length); for (let k = 0; k < 40; k++) { const v = r.born.map(b => b[k]), a = Math.min(...v), b = Math.max(...v); if (Math.abs(b) > 1e-3 && Math.abs(b) < 1e5) process.stdout.write(`+${(12 + k * 4).toString(16)}: ${a.toFixed(1)}..${b.toFixed(1)}  `); } console.log([...r.unknown].slice(0, 12).join(' ')); console.log(JSON.stringify(r.steps[5]?.prims.slice(0, 2))); }
// Mapas em que o clima muda conforme o chão do herói: atributos 0x800 e 0x1000 (0x01329834 a 0x01329941 e 0x01329C9D). O mapa 0 já tem as folhas em src/fx.cpp.
let fold = map => map + 1; const has = f => fs.existsSync(path.join(DATA, f.replace(/\.tga$/, '.OZT').replace(/\.jpg$/, '.OZJ')));
// 0x0163A103: folha e floco vêm da pasta do mapa (o .jpg troca o .tga, menos no 91 e no 92); a chuva só em alguns mapas.
function relabel(map, { head, data }) {
  const W = `World${fold(map)}/`, skip = 4 + data.readUInt32LE(0);
  head.images = head.images.map(n => { const f = n.replace(/^.*\//, ''); if (/^leaf01/.test(f)) return [map === 91 || map === 92 ? '' : W + 'leaf01.jpg', W + 'leaf01.tga'].find(x => x && has(x)) ?? '?' + n; if (/^leaf02/.test(f)) return has(W + 'leaf02.jpg') ? W + 'leaf02.jpg' : '?' + n;
    if (/^rain01/.test(f) && [95, 96, 110, 111, 144].includes(map) || /^rain0[23]/.test(f) && [95, 96, 110, 111, 143, 144].includes(map)) return has(W + f) ? W + f : '?' + n; return n; });
  const h = Buffer.from(JSON.stringify(head)), z = Buffer.alloc(4); z.writeUInt32LE(h.length); return { data: Buffer.concat([z, h, data.subarray(skip)]), images: head.images };
}
// Caixa em que as gotas nascem em volta do herói, arredondada para 50: [x, y, largura, altura].
const boxOf = born => [0, 1].flatMap(k => { const v = born.map(b => b[5 + k] - HERO[k]), r = x => Math.round(x / 50) * 50; return [r(Math.min(...v)), r(Math.max(...v))]; }).map((v, i, a) => i === 0 ? a[0] : i === 1 ? a[2] : i === 2 ? a[1] - a[0] : a[3] - a[2]);
const BY_FLOOR = [100, 101, 110, 111, 122, 131];
if (require.main === module && !process.argv[2]) {
  if (process.send) { process.on('message', ([map, wall]) => { let r = null, box = null; try { r = record(map, wall); box = boxOf(r.born); for (const s of r.steps) s.prims = s.prims.filter(q => q.tex && (q.v ? q.v.some(v => v[0] !== q.v[0][0] || v[1] !== q.v[0][1] || v[2] !== q.v[0][2]) : q.size[0])); if (!r.steps.some(s => s.prims.length)) r = null; else r = relabel(map, G.pack(0, [r], { target: false, world: false })); } catch (e) { process.send({ map, wall, bad: e.message }); return; } process.send({ map, wall, box, images: r?.images, data: r && r.data.toString('base64') }); }); import('../../web/pastas.js').then(p => { fold = n => n >= 128 && n <= 130 ? 129 : p.worldOf(n); process.send({ ready: true }); }); }
  else { const jobs = [], index = {}, files = new Map(), dir = path.join(OUT, '../clima'); let left; for (let m = 1; m < 150; m++) for (const w of BY_FLOOR.includes(m) ? [0, 0x800, 0x1000] : [0]) jobs.push([m, w]); left = jobs.length; const got = [];
    for (let i = 0; i < 6; i++) { const c = fork(__filename); c.on('message', x => { if (x.map !== undefined) { got.push(x); left--; } const j = jobs.shift(); if (j) c.send(j); else c.disconnect(); if (!left && got.length) finish(); }); }
    const finish = () => { got.sort((a, b) => a.map - b.map || a.wall - b.wall); fs.rmSync(dir, { recursive: true, force: true }); fs.mkdirSync(dir, { recursive: true }); let bytes = 0; for (const x of got) { if (x.bad) console.log('falha', x.map, x.wall, x.bad); if (!x.data) continue; if (x.images.some(n => n[0] === '?')) console.log('sem imagem', x.map, x.images.join()); if (!files.has(x.data)) { const id = files.size, z = zlib.gzipSync(Buffer.from(x.data, 'base64'), { level: 9 }); files.set(x.data, id); bytes += z.length; fs.writeFileSync(path.join(dir, id + '.bin.gz'), z); } (index[x.map] ??= {})[x.wall] = [files.get(x.data), ...x.box]; } fs.writeFileSync(path.join(dir, 'indice.json'), JSON.stringify(index)); console.log(Object.keys(index).length, 'mapas com clima,', files.size, 'gravações,', (bytes / 1e6).toFixed(1), 'MB', JSON.stringify(index)); got.length = 0; }; }
}
