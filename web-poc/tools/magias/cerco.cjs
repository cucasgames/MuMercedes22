// Grava os efeitos do Castle Siege: a pedra das máquinas (0x48E e 0x48F, criadas por 0x00C5C03F) e os pedaços do portão e da estátua que quebram (0x00B1F582).
// Uso: node tools/magias/cerco.cjs   RESUMO=1 só mostra   -> web/minas/pedra-1, pedra-2, portao e estatua .bin.gz
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { Palco, HERO, C, O } = require('./palco.cjs'), G = require('./gravar.cjs'), OUT = path.join(__dirname, '../../web/minas/'), P = 0x30001000;
function film(start, { target = 0, max = 200 } = {}) {
  const p = new Palco({ skill: 9, cls: 0, dist: 400 }), cap = G.capture(p), e = p.e, steps = []; e.w32(0x209a5cc, 30); start(p, e); let quiet = 0;
  for (let i = 0; i < max && quiet < 12; i++) { p.call(0x12fc1a8, [], 0xa984b88); p.call(0x13801b0); p.call(0x1387c8b, [], 0xa864234); p.draw(); const now = cap.take(); steps.push(now); quiet = now.prims.length || i < 20 ? 0 : quiet + 1; }
  steps.length -= quiet; return { skill: 0, dist: target || 1, hit: 1, act: 0, speed: 0, steps, made: cap.made, blurs: 0, warn: p.warn, cls: 0, unknown: e.unknown };
}
// Alturas do cliente: a pedra sai de 500 e mira 100; o vale de Loren fica em 225 (TerrainHeight.OZB do mapa 31).
const vec = (e, a, v) => v.forEach((x, i) => e.wf(a + 4 * i, x)), FAR = 6000;
const stone = (type, far = FAR) => film((p, e) => { vec(e, P, [HERO[0], HERO[1], HERO[2] + 275]); vec(e, P + 0x10, [HERO[0], HERO[1] - far, HERO[2] - 125]); vec(e, P + 0x20, [1, 1, 1]); p.call(0x11a46c8, [type, P, P + 0x10, P + 0x20, 0, O(C[0]), 1, 0, 0, 0, 0, -1, 0, 0]); }, { target: far });
const ruin = type => film((p, e) => { const o = O(C[1]); e.w32(o + 0x5c, type); vec(e, o + 0x158, HERO); vec(e, o + 0x164, [0, 0, 0]); p.call(0xb1f582, [o]); });
module.exports = { film, stone, ruin };
if (require.main === module) for (const [name, r, target] of [['pedra-1', stone(0x48e), 1], ['pedra-2', stone(0x48f), 1], ['portao', ruin(0x7f2)], ['estatua', ruin(0x7f3)]]) {
  G.resume(r); const y = r.steps.map(s => s.prims.find(q => q.k === 'm')?.pos).map((v, i) => v && i % 5 === 0 ? `${i}:${v.map(Math.round)}` : '').filter(Boolean); console.log(name, y.slice(0, 40).join(' '), r.unknown ? [...r.unknown].slice(0, 6).map(x => (+x || x).toString(16)).join() : ''); if (process.env.RESUMO) continue;
  const { data } = G.pack(0, [r], { target: !!target, world: false }), z = zlib.gzipSync(data, { level: 9 }); fs.writeFileSync(OUT + name + '.bin.gz', z); console.log(' arquivo', z.length);
}
