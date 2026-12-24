// Grava os efeitos da mineração e dos fogos: os buracos (0x5B2 a 0x5B4, em três cores), a faísca da picareta (0x5B8) e o foguete (0x7FCA), todos criados por CreateEffect (0x011A46C8).
// Uso: node tools/magias/minas.cjs   -> web/minas/<tipo>-<desenho>.bin.gz, golpe.bin.gz e fogos.bin.gz
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { Palco, HERO } = require('./palco.cjs'), G = require('./gravar.cjs'), OUT = path.join(__dirname, '../../web/minas/'), P = 0x30001000;
function film(type, sub, { scale = 1, light = [0, 0, 0], loop = 0, max = 260, skip = 0 } = {}) {
  const p = new Palco({ skill: 9, cls: 0, dist: 400 }), cap = G.capture(p), e = p.e, steps = []; HERO.forEach((v, i) => { e.wf(P + 4 * i, v); e.wf(P + 0x20 + 4 * i, light[i]); e.wf(P + 0x10 + 4 * i, 0); }); e.wf(P + 0x30, scale);
  p.call(0x11a46c8, [type, P, P + 0x10, P + 0x20, sub, 0, -1, 0, 0, 0, e.r32(P + 0x30), -1, 0, 0]); let quiet = 0;
  for (let i = 0; i < (loop ? loop + skip : max); i++) { p.step(161, 0, 8); p.draw(); const now = cap.take(); if (i < skip) continue; steps.push(now); quiet = now.prims.length ? 0 : quiet + 1; if (!loop && quiet > 12 && i > 20) break; }
  return { skill: 0, dist: 1, hit: 1, act: 0, speed: 0, steps, made: cap.made, blurs: 0, warn: p.warn, cls: 0, unknown: e.unknown, length: steps.length };
}
module.exports = { film };
if (require.main === module) { fs.mkdirSync(OUT, { recursive: true });
  const save = (name, r) => { const { head, data } = G.pack(0, [r], { target: false, world: false }), z = zlib.gzipSync(data, { level: 9 }); fs.writeFileSync(OUT + name + '.bin.gz', z); console.log(name, r.length, 'passos', z.length, 'bytes', Math.max(...r.steps.map(s => s.prims.length)), 'desenhos', head.images.join(' '), head.models.join(' '), head.sounds.join(' ')); };
  for (const kind of [1, 2, 3]) for (const [i, type] of [0x5b2, 0x5b3, 0x5b4].entries()) save(`${604 + kind}-${i}`, film(type, kind, { loop: 100, skip: 30 }));
  save('golpe', film(0x5b8, 0, { scale: .5, light: [.8, .2, 0] })); save('fogos', film(0x7fca, 0, { light: [1, 1, 1] })); }
