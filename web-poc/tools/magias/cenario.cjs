// Grava os efeitos dos cenários (fogo, fumaça, água, faíscas, luzes): executa, para cada objeto que o cliente anima, as rotinas MoveObject (0x0160DAD7), RenderObject (0x015FB0AA e 0x014D8E52) e RenderObjectVisual (0x01607C79).
// Uso: node tools/magias/cenario.cjs            -> web/cenario/*.bin.gz e indice.json      node tools/magias/cenario.cjs <mapa> <tipo>   só mostra
// A gravação dá a volta: o que nasce em LOOP passos segue até sumir, e a sobra do fim é somada ao começo. Assim ela se repete sem emenda.
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { fork } = require('child_process'), { Palco, HERO, O, models, sounds, pop, infoOf, DATA } = require('./palco.cjs'), G = require('./gravar.cjs');
const OUT = path.join(__dirname, '../../web/cenario/'), TAIL = 130, MAIN = 0x32020000, OBJ = 0x37000000, INIT = 0x36f00000, FAKE = 0x3b000000, two = n => String(n).padStart(2, '0');
const { look, looker, placed } = require('../objetos.cjs'), IMG = require('./imagens.cjs');
function record(map, type, folder, scale = 1, yaw = 0, LOOP = 100) {
  IMG.use(map);
  models.set(type, `Object${folder}/Object${two(type + 1)}`); const p = new Palco({ skill: 0 }), e = p.e, H = e.hooks, steps = []; let open = false;
  const cap = G.capture(p, () => open); looker(e, H, map); H[0x172daad] = (a => E => { const r = H.first ? OBJ : a(E); H.first = false; return r; })(H[0x172daad]); const born = [], wide = e.native; e.native = (a, n) => a === 0x160dad7 || a === 0x15fb0aa || a === 0x14d8e52 || a === 0x1607c79 || a >= 0x14d5000 && a < 0x14dc000 || a >= 0x1602000 && a < 0x1613000 || a >= 0x7d0000 && a < 0x7f0000 || wide(a, n);
  e.w32(0x209a5cc, map); e.w32(0xb904220, 0); for (let i = 0; i < 0x40; i += 4) e.w32(INIT + i, 0); e.w16(INIT, type); e.wf(INIT + 4, HERO[0]); e.wf(INIT + 8, HERO[1]); e.wf(INIT + 12, HERO[2]); e.wf(INIT + 0x28, scale); e.w8(INIT + 0x2d, 1); e.w8(INIT + 0x2e, 1);
  HERO.forEach((v, k) => { e.wf(O(MAIN) + 0x158 + 4 * k, v); e.wf(MAIN + 0x1b4 + 4 * k, v); }); e.w8(O(MAIN), 1); H.first = true; e.wf(0x7488a10, 1000); p.call(0x14dad70, [INIT]);
  const o = OBJ; HERO.forEach((v, k) => e.wf(o + 0x158 + 4 * k, v)); for (let k = 0; k < 3; k++) e.wf(o + 0x164 + 4 * k, k === 2 ? yaw : 0); // ângulo do objeto logo depois da posição
  for (let s = 0; s < LOOP + TAIL; s++) {
    const before = cap.made.length; e.api[0x1d528ec] = () => 1024 + s * 40; // timeGetTime, que alguns objetos usam para criar um efeito por segundo
    e.wf(0x7488a10, 1000 + s * 40); open = false; cap.lights = s < LOOP; if (s < LOOP) { e.w8(o, 1); for (const [f, a] of [[0x160dad7, [o]], [0x15fb0aa, [o, 0, 0, 0, -1, -1]], [0x14d8e52, [o, 0, 0]], [0x1607c79, [o]]]) p.call(f, a); }
    if (cap.made.length > before) born.push(s);
    p.call(0x12fc1a8, [], 0xa984b88); p.call(0x13801b0); p.call(0x1387c8b, [], 0xa864234); open = true; p.draw(); const now = cap.take(); now.sounds = []; steps.push(now); if (s >= LOOP && !now.prims.length && s > LOOP + 3) break;
  }
  // Quem nasce em lotes de tempos em tempos pede uma volta do tamanho certo, para o primeiro lote não cair em cima do último.
  const gap = born[1] - born[0]; if (LOOP === 100 && gap > 1 && gap <= 100 && LOOP % gap && born.every((s, i) => !i || s - born[i - 1] === gap)) return record(map, type, folder, scale, yaw, gap * Math.max(1, Math.round(LOOP / gap)));
  const loop = steps.slice(0, LOOP); steps.slice(LOOP).forEach((s, i) => { const t = loop[i % LOOP]; t.prims.push(...s.prims); t.lights.push(...s.lights); }); return { skill: 0, dist: 1, hit: 1, act: 0, speed: 0, steps: loop, made: cap.made, blurs: 0, warn: p.warn, cls: 0, unknown: e.unknown, length: steps.length };
}
module.exports = { record };
if (require.main === module && process.argv[2]) { const [m, t, f] = process.argv.slice(2).map(Number), t0 = Date.now(), r = record(m, t, f || m + 1); G.resume(r); console.log(Date.now() - t0, 'ms', r.length, 'passos', [...r.unknown].sort((a, b) => b[1] - a[1]).slice(0, 25).map(([a, n]) => a + ':' + n).join(' ')); }
// O valor mais comum numa lista: ângulo e tamanho com que o tipo aparece no mapa.
const common = l => { const n = new Map(); for (const v of l) n.set(v, (n.get(v) ?? 0) + 1); return [...n].sort((a, b) => b[1] - a[1])[0][0]; };
const LORENCIA = [50, 51, 52, 55, 80, 90, 130, 131, 132, 150]; // já feitos em src/fx.cpp
function survey([map, world, folders]) { // tipos do mapa que criam alguma coisa, e uma chave que junta os iguais
  const all = placed(world).filter(o => !o.off && o.scale > 0 && o.scale < 50), out = [], bad = [];
  for (const type of new Set(all.map(o => o.type))) { if (map === 0 && LORENCIA.includes(type)) continue; let made; try { made = look(map, type, new Map(), 0, 1); } catch (x) { bad.push(map + ':' + type + ' ' + x.message.slice(0, 60)); continue; } if (!made.length) continue;
    const mine = all.filter(o => o.type === type), yaw = common(mine.map(o => Math.round(((o.yaw % 360) + 360) % 360))), scale = common(mine.map(o => +o.scale.toFixed(1))) || 1, n = {}; for (const m of made) n[m] = (n[m] ?? 0) + 1; out.push({ map, type, folder: folders[type] ?? folders[-1], yaw, scale, vary: mine.some(o => Math.abs(o.scale / scale - 1) > .08), key: [folders[type] ?? folders[-1], type, yaw, scale, JSON.stringify(n), [...IMG.filesOf(map)].join()].join('|') }); }
  return { out, bad };
}
// Quanto o tamanho e o espalhamento crescem quando o objeto dobra de escala: 0 não muda, 1 acompanha.
function growth(a, b) {
  const sum = r => { let size = 0, wide = 0, n = 0; for (const s of r.steps) for (const q of s.prims) if (q.size) { size += q.size[0]; wide += Math.hypot(...q.pos); n++; } return n ? [size / n, wide / n] : null; }, x = sum(a), y = sum(b);
  return x && y ? [0, 1].map(k => x[k] ? +Math.min(2, Math.max(0, y[k] / x[k] - 1)).toFixed(2) : 0) : [0, 0];
}
const film = j => { const r = record(j.map, j.type, j.folder, j.scale, j.yaw), heavy = r.steps.reduce((a, s) => a + s.prims.length, 0), lit = r.steps.some(s => s.lights.length); if (!heavy && !lit) return null; const { head, data } = G.pack(0, [r], { target: false, world: false }), grow = j.vary ? growth(r, record(j.map, j.type, j.folder, j.scale * 2, j.yaw)) : [0, 0], z = zlib.gzipSync(data, { level: 9 }); fs.writeFileSync(OUT + j.id + '.bin.gz', z); return { grow, size: z.length, heavy, images: head.images, models: head.models }; };
if (process.send && require.main === module) process.on('message', ({ job, list }) => { for (const x of list) { let r, bad; try { r = job === 'survey' ? survey(x) : film(x); } catch (e) { bad = `${x.map}:${x.type} ${e.message.slice(0, 80)}`; } process.send({ x, r, bad }); } process.send({ end: 1 }); process.disconnect(); });
const spread = (job, list, N, got) => Promise.all(Array.from({ length: N }, (_, i) => new Promise((ok, no) => { const c = fork(__filename); c.on('message', m => m.end ? ok() : got(m)); c.on('error', no); c.send({ job, list: list.filter((_, k) => k % N === i) }); })));
if (require.main === module && !process.send && !process.argv[2]) (async () => {
  const { loadMaps } = await import('../../server/maps.mjs'), { worldOf, modelsOf } = await import('../../web/pastas.js'), maps = [...loadMaps(path.join(__dirname, '../../../MuServer/Data'), DATA, []).files.keys()].sort((a, b) => a - b), bad = [], jobs = [];
  await spread('survey', maps.map(n => [n, worldOf(n), { '-1': modelsOf(n), ...(n === 128 ? Object.fromEntries([66, 67, 68, 69, 70].map(t => [t, 129])) : {}) }]), 6, m => { if (m.bad) bad.push(m.bad); else { jobs.push(...m.r.out); bad.push(...m.r.bad); } });
  jobs.sort((a, b) => a.map - b.map || a.type - b.type); const first = new Map(); for (const j of jobs) { if (!first.has(j.key)) first.set(j.key, { ...j, id: first.size }); } const films = [...first.values()]; console.log(maps.length, 'mapas,', jobs.length, 'objetos com efeito,', films.length, 'gravações');
  fs.mkdirSync(OUT, { recursive: true }); for (const f of fs.readdirSync(OUT)) fs.unlinkSync(OUT + f); const done = new Map(), T = Date.now(); let n = 0; await spread('film', films, 6, m => { n++; if (n % 25 === 0) console.log(n, ((Date.now() - T) / 1000).toFixed(0) + ' s'); if (m.bad) bad.push(m.bad); else if (m.r) done.set(m.x.id, m.r); else bad.push(`${m.x.map}:${m.x.type} vazio`); });
  const index = {}; for (const j of jobs) { const id = first.get(j.key).id; if (done.has(id)) (index[j.map] ??= {})[j.type] = [id, j.yaw, j.scale, ...done.get(id).grow]; } for (const n of [92, 96]) index[n] = index[n - 1]; /* a Arca repassa os objetos ao mapa anterior: 0x00B089D1 */ fs.writeFileSync(OUT + 'indice.json', JSON.stringify(index)); const l = [...done].sort((a, b) => b[1].size - a[1].size);
  console.log(done.size, 'arquivos,', (l.reduce((a, [, r]) => a + r.size, 0) / 1e6).toFixed(1), 'MB; maiores:', l.slice(0, 6).map(([id, r]) => id + ' ' + r.size + ' ' + r.heavy).join(', ')); console.log('falhas:', bad.join('; ') || 'nenhuma');
})();
