// Grava o que o corpo de cada monstro ou NPC solta o tempo todo (fumaça, brilho, fogo): põe o modelo no palco, parado, e roda as rotinas que o main.exe chama a cada passo e a cada quadro.
// Uso: node tools/magias/corpo.cjs [monstro ...]   RESUMO=1 só mostra.   -> web/magias/v<n>.bin.gz; `todos` grava todos; `indice` escreve vivos.json (monstro -> arquivo)
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { execFileSync } = require('child_process'), { Emu, image, sections, kept } = require('../emu.cjs'), { Palco, HERO, C, O, models, images, infoOf, DATA, pop } = require('./palco.cjs'), G = require('./gravar.cjs');
const ROOT = path.join(__dirname, '../..'), DIST = path.join(ROOT, 'dist/'), OUT = path.join(ROOT, 'web/magias/'), raw = JSON.parse(fs.readFileSync(DIST + 'monstros-bruto.json')), cards = JSON.parse(fs.readFileSync(path.join(ROOT, 'web/monstros.json')));
const TABLES = [0x1d7bebc, 0x1d7bfe0, 0x1d7c0dc, 0x1d7c20c, 0x1d7c694, 0x1d7e9d0, 0x1d7f228, 0x1d7f47c, 0x1d7f62c, 0x1d7f6e0, 0x1d7f8d8, 0x1d7fd88, 0x1d80fe8, 0x1d81c24, 0x1d8201c, 0x1d82350, 0x1d828d4, 0x1d83118, 0x1d832ec, 0x1d83cb0, 0x1d83ebc, 0x1d84060, 0x1d8561c];
const BRIGHT = [0x1490f8c, 0x1490e13]; // brilhos soltos: refeitos a cada quadro, presos aos ossos
const SELF = 0x9800000, rom = new Emu(), slot = (t, i) => rom.r32(t + 4 * i) >>> 0, MAP = 0x209a5cc, BODY = 0x1141c87, HAS = 0x1063585, WARM = 75, SPAN = 125;
const file = a => { for (const [v, z, o] of sections) if (a >= v && a < v + z) return o + a - v; return -1; }, word = a => { let s = ''; for (let i = file(a); image[i] >= 32; i++) s += String.fromCharCode(image[i]); return s; };
for (let a = 0x1619dec; a < 0x162fc00; a++) { const i = file(a); if (image[i] !== 0xe8 || a + 5 + image.readInt32LE(i + 1) !== 0x166da33 || image[i - 5] !== 0x68 || image[i - 10] !== 0x68) continue; const id = image.readUInt32LE(i - 9); if (!images.has(id)) images.set(id, word(image.readUInt32LE(i - 4)).replace(/\\/g, '/')); }
const pick = n => { const l = Object.keys(raw).filter(k => k.startsWith(n + '@') && raw[k].t !== undefined && raw[k].t !== 2710); return l.find(k => cards[n].skeleton.toLowerCase().startsWith((raw[k].file ?? '?').toLowerCase() + '.')) ?? l[0]; };
const cache = new Map(), poses = (f, a, k) => { const id = `${f} ${a} ${k.toFixed(2)}`; if (!cache.has(id)) cache.set(id, kept('pose-' + id.replace(/[^\w.]+/g, '_'), () => execFileSync('node', [DIST + 'bones.cjs', DATA + f + '.bmd', a, k, 0].map(String), { stdio: ['ignore', 'pipe', 'ignore'] }).toString()).trim().split(' ').map(Number)); return cache.get(id); };
function film(n) {
  const key = pick(n); if (!key) return null; const kind = raw[key], map = +key.split('@')[1], card = cards[n], f = card.skeleton.replace(/\.bmd$/i, ''), p = new Palco({ skill: 0, cls: 0, dist: 400 }), e = p.e, cap = G.capture(p), c = C[0], o = O(c), own = kind.t, lost = new Map(), steps = [];
  models.set(own, f); const info = infoOf(f), act = card.idle ?? 0, keys = info.keys[act]?.[0] ?? 2, last = Math.max(1, keys - 1), fps = (card.idleKeys ?? 6.25) / 25, STEP = Math.max(.25, last / 9), stand = k => { const i = Math.floor(k / STEP), t = k / STEP - i, a = poses(f, act, Math.min(last, i * STEP)); if (t < .01) return a; const b = poses(f, act, Math.min(last, (i + 1) * STEP)); return a.map((v, j) => v + (b[j] - v) * t); };
  const run = (a, args, self) => { try { p.call(a, args, self); } catch (x) { const m = a.toString(16) + ' ' + x.message.slice(0, 90); lost.set(m, (lost.get(m) ?? 0) + 1); } };
  const wide = e.native; e.native = (a, x) => a !== 0x106d6ca && (a >= 0x1325416 && a < 0x1325500 || wide(a, x)); e.hooks[HAS] = pop(1, () => 0);
  e.w32(c + 0x14e, n); e.w32(o + 0x5c, own); e.wf(o + 0xa0, card.scale); e.w8(o + 0x3b, 2); e.w32(MAP, map); for (const [i, b] of [33, 42].entries()) { e.w16(c + 0x19b4 + i * 0x3fc, -1); e.w8(c + 0x19b9 + i * 0x3fc, b); }
  const b = p.model(own); e.wf(b + 0x74, card.scale); HERO.forEach((v, i) => e.wf(b + 0x78 + 4 * i, v));
  for (let s = 0; s < WARM + SPAN; s++) {
    const k = s * fps % last; const now = stand(k); now.forEach((v, j) => e.wf(0x33000000 + 4 * j, v * (globalThis.TWICE ? card.scale : 1))); e.wf(o + 0xd0, k); e.w8(o + 0x2a, act); e.w8(o + 0x2b, 0); e.w16(b + 0xa8, act); e.wf(0x20cd6cc, s * 40);
    run(0x118a926, [c, o]); run(0x1195037, [c, o]); run(0xb1d9b9, [c, o]); for (const [i, l] of [[19, [o, b]], [20, [c, o, b]]]) for (const t of TABLES) run(slot(t, i), l, SELF); run(BODY, [c, o, 0]); for (const t of TABLES) run(slot(t, 21), [c, o, b], SELF);
    run(0x12fc1a8, [], 0xa984b88); run(0x13801b0); run(0x1387c8b, [], 0xa864234); run(0x12fd476, [], 0xa984b88); run(0x130762c, [0, 0], 0xa984b88); run(0x1380200, [0, 0]); run(0x1387c9d, [0, 0], 0xa864234); const t = cap.take(); run(BRIGHT[0], [], 0xa8947c8); run(BRIGHT[1], [0], 0xa8947c8); const u = cap.take(); for (const q of u.prims) q.free = true; t.prims.push(...u.prims); t.lights.push(...u.lights); t.bones = now; t.prims = t.prims.filter(q => q.model !== own); t.sounds = []; steps.push(t);
    if (s === 40 && !steps.some(q => q.prims.length || q.lights.length)) break;
  }
  return { n, key, steps, made: cap.made, lost, unknown: e.unknown };
}
// Prende cada brilho solto ao osso em que ele menos se mexe ao longo da gravação.
function bind(steps, scale) {
  const local = (q, m, b) => { const d = [0, 1, 2].map(i => (q.pos[i]) / scale - m[b * 12 + i * 4 + 3]); return [0, 1, 2].map(i => m[b * 12 + i] * d[0] + m[b * 12 + 4 + i] * d[1] + m[b * 12 + 8 + i] * d[2]); }, groups = new Map();
  for (const s of steps) { const at = new Map(); for (const q of s.prims) if (q.free && q.k === 's') { const k = q.tex + ':' + q.mix, i = at.get(k) ?? 0; at.set(k, i + 1); const g = groups.get(k + ':' + i) ?? []; g.push([q, s.bones]); groups.set(k + ':' + i, g); } }
  let worst = 0; for (const g of groups.values()) { const n = g[0][1].length / 12, some = g.filter((_, i) => i % Math.ceil(g.length / 25) === 0); let best = 0, low = Infinity;
    for (let b = 0; b < Math.min(n, 255); b++) { const l = some.map(([q, m]) => local(q, m, b)); let v = 0; for (let i = 0; i < 3; i++) { const c = l.reduce((a, x) => a + x[i], 0) / l.length; for (const x of l) v += (x[i] - c) ** 2; } v = v / l.length + Math.hypot(...l[0]) * 1e-4; if (v < low - 1e-6) { low = v; best = b; } }
    const loose = Math.sqrt(low) > 3; if (!loose) worst = Math.max(worst, Math.sqrt(low)); // solto: a quantidade muda a cada passo e cada um vai para o osso mais perto
    for (const [q, m] of g) { let on = best; if (loose) { let d = Infinity; for (let b = 0; b < Math.min(n, 255); b++) { const v = Math.hypot(...local(q, m, b)); if (v < d) { d = v; on = b; } } } q.k = 'b'; q.mesh = on; q.local = local(q, m, on); } }
  return worst;
}
// O ponto, depois do aquecimento, em que o desenho mais se parece com o do começo: ali a gravação dá a volta.
function loop(steps) {
  const sum = s => { const m = new Map(); for (const q of s.prims) if (q.k !== 'b') { const k = q.k + (q.tex ?? q.model), v = q.v ? q.v[0] : q.pos, o = m.get(k) ?? [0, 0, 0, 0]; o[0]++; for (let i = 0; i < 3; i++) o[i + 1] += v[i]; m.set(k, o); } else { const k = 'b' + q.tex, o = m.get(k) ?? [0, 0, 0, 0]; o[0]++; o[1] += q.rgb[0] * 60; o[2] += q.size[0]; m.set(k, o); } return m; };
  const gap = (a, b) => { let d = 0; for (const k of new Set([...a.keys(), ...b.keys()])) { const x = a.get(k) ?? [0, 0, 0, 0], y = b.get(k) ?? [0, 0, 0, 0]; d += Math.abs(x[0] - y[0]) * 30 + Math.hypot(...[1, 2, 3].map(i => x[i] / (x[0] || 1) - y[i] / (y[0] || 1))); } return d; };
  const face = s => JSON.stringify(s.prims.map(q => [q.k, q.tex, q.mix, q.mesh, q.local?.map(v => Math.round(v * 2)), q.size?.map(Math.round), q.rgb?.map(v => Math.round(v * 50)), Math.round(q.turn)])), body = steps.slice(WARM); if (body.every(s => s.prims.every(q => q.k === 'b') && !s.lights.length) && new Set(body.map(face)).size === 1) return body.slice(0, 1);
  const heavy = body.reduce((a, s) => a + s.prims.length, 0) / body.length > 120, [from, to] = heavy ? [30, 50] : [60, SPAN], first = sum(body[0]); let best = to - 1, low = Infinity; for (let l = from; l < to; l++) { const d = gap(first, sum(body[l])); if (d < low) { low = d; best = l; } } return body.slice(0, best);
}
function make(n) {
  const r = film(n); if (!r) return { n, note: 'sem modelo' }; if (!r.steps.some((s, i) => i >= Math.min(WARM, 30) && (s.prims.length || s.lights.length))) return { n, lost: [...r.lost] }; const off = bind(r.steps, cards[n].scale), steps = loop(r.steps), w = {}; for (const s of steps) for (const q of s.prims) { const k = q.k + (q.mix ?? '') + ' ' + G.nameOf(q.model ?? q.tex); w[k] = (w[k] ?? 0) + 1 / steps.length; }
  const { data } = G.pack(0, [{ skill: 0, cls: 0, dist: 1, hit: 1, act: 1, speed: 0, steps, made: r.made, blurs: 0 }], { target: false, world: false }); return { n, data: zlib.gzipSync(data, { level: 9 }).toString('base64'), size: data.length, steps: steps.length, off: +off.toFixed(1), what: Object.entries(w).map(([k, v]) => k + ' ' + v.toFixed(1)), lights: steps.reduce((a, s) => a + s.lights.length, 0), lost: [...r.lost] };
}
module.exports = { film, make };
if (process.send) process.on('message', n => { if (n === null) return process.exit(0); let r; try { r = make(n); } catch (x) { r = { n, note: 'ERRO ' + x.message.slice(0, 160) }; } process.send(r); });
else if (require.main === module) {
  // Vários ao mesmo tempo; o relatório de cada um fica em dist/vivos/<n>.json, para retomar de onde parou. DE=texto força refazer.
  const { fork } = require('child_process'), KEEP = DIST + 'vivos/', all = process.argv[2] === 'todos', list = (all ? Object.keys(cards) : process.argv.slice(2)).map(Number).filter(n => !all || !fs.existsSync(KEEP + n + '.json')); fs.mkdirSync(KEEP, { recursive: true });
  if (process.argv[2] === 'indice') { // monstros com o mesmo desenho dividem o arquivo
    const seen = new Map(), out = {}; let bytes = 0; for (const f of fs.readdirSync(OUT)) if (/^v\d+\.bin\.gz$/.test(f)) fs.unlinkSync(OUT + f); for (const f of fs.readdirSync(KEEP).sort((a, b) => parseInt(a) - parseInt(b))) { const r = JSON.parse(fs.readFileSync(KEEP + f)); if (!r.data) continue; if (!seen.has(r.data)) { seen.set(r.data, r.n); const z = Buffer.from(r.data, 'base64'); fs.writeFileSync(OUT + 'v' + r.n + '.bin.gz', z); bytes += z.length; } out[r.n] = seen.get(r.data); }
    fs.writeFileSync(OUT + 'vivos.json', JSON.stringify(out)); console.log(Object.keys(out).length, 'monstros,', seen.size, 'arquivos,', bytes, 'bytes'); process.exit(0); }
  const until = Date.now() + (+process.env.SEGUNDOS || 1e6) * 1000; let done = 0; for (let i = 0; i < Math.min(8, list.length); i++) { const c = fork(__filename), next = () => c.send(list.length && Date.now() < until ? list.shift() : null); c.on('message', r => { fs.writeFileSync(KEEP + r.n + '.json', JSON.stringify(r)); done++; if (!all) console.log(r.n, r.note ?? '', r.size ?? '', 'passos', r.steps, 'folga', r.off, r.what?.join(', ') ?? 'nada', 'luzes', r.lights, r.lost?.join(' | ')); next(); }); next(); } process.on('exit', () => console.log(done, 'gravados, faltam', list.length));
}
