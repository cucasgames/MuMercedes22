// Grava o que o cliente desenha no corpo de quem tem uma ajuda ou um mal (CreateBuffEffect, 0x00FDFABC, e o que o personagem desenha a cada passo enquanto a tem) e o efeito de subir de nível (0x00FF9D2E).
// Uso: node tools/magias/ajudas.cjs [número ...]   RESUMO=1 só mostra. Saída: web/magias/a<número>.bin.gz, nivel.bin.gz e nivel2.bin.gz. "indice" escreve ajudas.json: quais têm desenho e a cor que alguns males dão ao corpo.
const fs = require('fs'), zlib = require('zlib'), { Palco, C, O, sounds, infoOf, paceOf, pop } = require('./palco.cjs'), G = require('./gravar.cjs');
const WARM = 75, SPAN = 125, IDLE = 1, MAKE = 0xfdfabc, HAS = 0x1063585, BODY = 0x1141c87, LAST = 0x106d6ca; // BODY: RenderCharacter, que também cria as faíscas e fitas das ajudas a cada quadro
function stage(n) {
  const p = new Palco({ skill: 0, cls: 0, dist: 400 }), cap = G.capture(p), e = p.e, wide = e.native; e.native = (a, x) => a !== LAST && (a >= 0xfdfabc && a < 0xfe2e40 || a >= 0x121ca30 && a < 0x121cb80 || a >= 0x1325416 && a < 0x1325500 || wide(a, x));
  e.w8(O(C[0]) + 0x3b, 1); // é jogador: faíscas presas aos ossos só vivem assim
  for (const [i, bone] of [33, 42].entries()) { e.w16(C[0] + 0x19b4 + i * 0x3fc, -1); e.w8(C[0] + 0x19b9 + i * 0x3fc, bone); } // mãos vazias, cada uma no seu osso
  e.hooks[HAS] = pop(1, E => +(E.r[1] === O(C[0]) + 0x358 && E.arg(0) === n)); // só quem está sendo gravado tem a ajuda
  return { p, cap, e };
}
const lastOf = act => infoOf('Player/player').keys[act][0] - 1;
function idle(p, s) { const sp = paceOf(IDLE)[0] || .28, last = lastOf(IDLE); p.step(IDLE, +((s * sp) % last).toFixed(2), last); p.call(BODY, [C[0], O(C[0]), 0]); }
function buff(n) {
  const { p, cap } = stage(n), steps = []; p.call(MAKE, [n, O(C[0]), 0]); for (let s = 0; s < WARM + SPAN; s++) { idle(p, s); p.draw(); steps.push(cap.take()); if (s === 40 && !steps.some(t => t.prims.length || t.lights.length)) return { skill: n, steps: [], made: cap.made, unknown: p.e.unknown }; }
  // Volta: o ponto entre 75 e 125 passos em que o desenho mais se parece com o do começo.
  const sum = s => { const m = new Map(); for (const q of s.prims) { const k = q.k + (q.tex ?? q.model), v = q.v ? q.v[0] : q.pos, o = m.get(k) ?? [0, 0, 0, 0]; o[0]++; for (let i = 0; i < 3; i++) o[i + 1] += v[i]; m.set(k, o); } return m; }, gap = (a, b) => { let d = 0; for (const k of new Set([...a.keys(), ...b.keys()])) { const x = a.get(k) ?? [0, 0, 0, 0], y = b.get(k) ?? [0, 0, 0, 0]; d += Math.abs(x[0] - y[0]) * 30 + Math.hypot(...[1, 2, 3].map(i => x[i] / (x[0] || 1) - y[i] / (y[0] || 1))); } return d; };
  const first = sum(steps[WARM]); let best = SPAN - 1, low = Infinity; for (let l = 75; l < SPAN; l++) { const d = gap(first, sum(steps[WARM + l])); if (d < low) { low = d; best = l; } }
  const loop = steps.slice(WARM, WARM + best), voice = steps.slice(0, WARM).flatMap(s => s.sounds); for (const s of loop) s.sounds = []; return { skill: n, cls: 0, dist: 1, hit: 1, act: IDLE, speed: 0, steps: loop, made: cap.made, blurs: 0, warn: p.warn, voice: voice.map(x => sounds.get(x) ?? x), unknown: p.e.unknown, seam: low };
}
function level(high) { // high: da terceira classe em diante são outras fitas, sem o círculo (0x01018985)
  const { p, cap, e } = stage(-1), o = O(C[0]), at = o + 0x158, turn = o + 0x164, lit = o + 0xec, half = Buffer.alloc(4), steps = []; half.writeFloatLE(e.rf(0x1d5449c)); const S = half.readInt32LE(0); idle(p, 0); p.draw(); cap.take();
  const size = E => { half.writeFloatLE(e.rf(E)); return half.readInt32LE(0); }, tape = (sub, k) => p.call(0x132cf10, [0x7f78, at, at, turn, sub, o, k, 2, 0, 0, -1, 0, -1, 0]);
  if (high) { const k = size(0x1d55724); tape(0x2d, k); for (let i = 0; i < 19; i++) tape(0x2e, k); } else for (let i = 0; i < 15; i++) tape(0, S); if (!high) p.call(0x11a46c8, [0x7f84, at, turn, lit, 0, o, -1, 0, 0, 0, 0, -1, 0, 0]);
  let quiet = 0; for (let s = 1; s < 200 && quiet < 8; s++) { idle(p, s); p.draw(); const t = cap.take(); t.sounds = []; steps.push(t); quiet = t.prims.length || t.lights.length ? 0 : quiet + 1; } steps.length -= quiet; steps[0].sounds.push(0x98);
  return { skill: 'nivel', cls: 0, dist: 1, hit: 1, act: IDLE, speed: 0, steps, made: cap.made, blurs: 0, warn: p.warn, unknown: p.e.unknown };
}
// Cor do corpo com cada mal, na ordem em que o programa pergunta por eles: 0x0160464C.
function tints() {
  const { p, e } = stage(-1), box = 0x3b000000, out = []; let asked; e.hooks[HAS] = pop(1, E => { asked.push(E.arg(0)); return 0; }); asked = []; p.call(0x160464c, [O(C[0]), box]); const order = [...new Set(asked)];
  for (const n of order) { e.hooks[HAS] = pop(1, E => +(E.arg(0) === n)); for (let i = 0; i < 3; i++) e.wf(box + 0x54 + i * 4, 1); p.call(0x160464c, [O(C[0]), box]); out.push([n, ...[0, 1, 2].map(i => +e.rf(box + 0x54 + i * 4).toFixed(3))]); } return out;
}
module.exports = { buff, level };
const run = n => { const r = /^nivel/.test(n) ? level(n === 'nivel2') : buff(+n), busy = r.steps.some(s => s.prims.length || s.lights.length), note = `${n}: ${r.steps.length} passos, até ${Math.max(0, ...r.steps.map(s => s.prims.length))} desenhos, emenda ${r.seam?.toFixed(0)}, sons ${r.voice ?? ''} pulou ${[...r.unknown ?? []].slice(0, 12).map(([a, k]) => a + ':' + k).join(' ')}`; return { r, busy, note }; };
// O que cada gravação usa, para conferir: tipos, figuras e quantos desenhos por passo.
const say = (n, r) => { const m = new Map(); for (const s of r.steps) for (const q of s.prims) { const k = q.k + (q.mix ?? '') + ' ' + G.nameOf(q.model ?? q.tex); m.set(k, (m.get(k) ?? 0) + 1); } return `${n} passos ${r.steps.length} emenda ${r.seam?.toFixed(0) ?? '-'} ${[...m].map(([k, v]) => k + ' x' + (v / r.steps.length).toFixed(1)).join(', ')} luzes ${r.steps.reduce((a, s) => a + s.lights.length, 0)}`; };
if (require.main === module && process.argv[2] === 'indice') fs.writeFileSync(G.OUT + 'ajudas.json', JSON.stringify({ draw: fs.readdirSync(G.OUT).map(f => +(/^a(\d+)\.bin/.exec(f)?.[1] ?? 0)).filter(Boolean).sort((a, b) => a - b), tint: tints() }));
else if (require.main === module) for (const n of process.argv.slice(2)) { let r; try { r = run(n).r; } catch (x) { console.log(n, 'ERRO', x.message.slice(0, 160)); continue; }
  if (!r.steps.some(s => s.prims.length || s.lights.length)) { console.log(n, 'nada'); continue; } const { data } = G.pack(0, [r], { target: false, world: false }), z = zlib.gzipSync(data, { level: 9 }); if (!process.env.RESUMO) fs.writeFileSync(G.OUT + (/^nivel/.test(n) ? n : 'a' + n) + '.bin.gz', z); console.log(say(n, r), z.length, 'bytes'); }
