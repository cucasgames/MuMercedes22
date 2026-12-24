// Palco: dois personagens de mentira na memória do emulador e as funções do main.exe que recebem, movem e desenham uma magia.
// O que o programa desenha é interceptado em gravar.cjs. Endereços em wiki/Main_EXE.md, seção "Magias".
const fs = require('fs'), path = require('path'), { execFileSync } = require('child_process'), { Emu, I, pop } = require('../emu.cjs');
const { models, images, sounds } = require('./tabelas.cjs')();
const DATA = path.join(__dirname, '../../../MuClient/Data/'), DIST = path.join(__dirname, '../../dist/');
const HERO = [1050, 2050, 170], C = [0x32000000, 0x32010000], O = c => c + 0x325c, PLAYER = 0xa96;
// Tamanho real de cada imagem: o programa usa para calcular o tamanho das placas.
const sizes = new Map(), sizeOf = t => {
  if (sizes.has(t)) return sizes.get(t); let r = null; const n = images.get(t);
  if (n) for (const x of ['ozj', 'ozt']) {
    const f = DATA + n.replace(/\.\w+$/, '.' + x); if (!fs.existsSync(f)) continue; let b = fs.readFileSync(f); if (x === 'ozt') { b = b.subarray(4); r = [b.readUInt16LE(12), b.readUInt16LE(14), b[16] / 8]; break; }
    b = b.subarray(24); for (let i = 2; i < b.length;) { const m = b[i + 1]; if (m >= 0xc0 && m <= 0xc3) { r = [b.readUInt16BE(i + 7), b.readUInt16BE(i + 5), 3]; break; } i += 2 + b.readUInt16BE(i + 2); } if (r) break;
  }
  sizes.set(t, r); return r;
};
const infos = new Map(), infoOf = n => {
  if (!n) return null; if (infos.has(n)) return infos.get(n); let r = null; const f = DATA + n + '.bmd';
  if (fs.existsSync(f)) { const s = execFileSync('node', [DIST + 'info.cjs', f], { stdio: ['ignore', 'pipe', 'ignore'] }).toString('latin1'), m = /ossos=(\d+) acoes=(\d+)/.exec(s); if (m) r = { bones: +m[1], acts: +m[2], mesh: [...s.matchAll(/^ {2}malha (.+?) tri=/gm)].map(x => x[1]), keys: [...s.matchAll(/quadros (\d+) trava=(\d)/g)].map(x => [+x[1], +x[2]]) }; }
  infos.set(n, r); return r;
};
const POSES = DIST + 'poses.json'; let poses = {}; try { poses = JSON.parse(fs.readFileSync(POSES)); } catch { /* primeira vez */ }
const pose = (a, k) => { const id = `${a} ${k.toFixed(2)}`; if (!poses[id]) { poses[id] = execFileSync('node', [DIST + 'bones.cjs', DATA + 'Player/player.bmd', a, k, 0].map(String)).toString().trim().split(' ').map(Number); fs.writeFileSync(POSES, JSON.stringify(poses)); } return poses[id]; };
const GL = { 0x1d525d0: ['translate', 3], 0x1d52608: ['alphaFunc', 2], 0x1d52614: ['vertex2f', 2], 0x1d5261c: ['loadIdentity', 0], 0x1d52640: ['texEnvi', 3], 0x1d52650: ['push', 0], 0x1d52654: ['pop', 0], 0x1d52668: ['depthMask', 1], 0x1d52674: ['rotate', 4], 0x1d52688: ['texCoord2fv', 1], 0x1d52694: ['blendFunc', 2], 0x1d526a4: ['getFloatv', 2], 0x1d526ac: ['bind', 2], 0x1d526b0: ['vertex3fv', 1], 0x1d526b4: ['texCoord2f', 2], 0x1d526b8: ['color3fv', 1], 0x1d526bc: ['color3f', 3], 0x1d526c0: ['vertex3f', 3], 0x1d526c4: ['normal3f', 3], 0x1d526c8: ['end', 0], 0x1d526cc: ['enable', 1], 0x1d526d0: ['disable', 1], 0x1d526d4: ['color4f', 4], 0x1d526d8: ['begin', 1], 0x1d525cc: ['color3ub', 3], 0x1d525fc: ['color4ub', 4], 0x1d52658: ['mult', 1], 0x1d5264c: ['matrixMode', 1] };
// Faixas do programa que rodam de verdade; fora delas a função é pulada e anotada em unknown.
const RUN = [[0xad0000, 0xb37000], [0xb38000, 0xc42000], [0xc43000, 0xc5f000], [0x1604b00, 0x1608000], [0x15791e0, 0x1579400], [0xa6c000, 0xa72000], [0x1005000, 0x1007000], [0xe20000, 0xe40c00], [0xe5da00, 0xe60000], [0x104c000, 0x104c700], [0xaa9000, 0xab6000], [0x106a000, 0x108d000], [0x1141000, 0x1387c8b], [0x1387c8b, 0x14ce000], [0x14ced00, 0x14e2d00], [0x15f0000, 0x1602000], [0x165a000, 0x1664000], [0x753400, 0x7b1f00]];
const ONE = new Set([0xade270, 0x741d8b, 0x741b2b, 0x69d523, 0x6f09dd, 0x6a3b8f, 0x1616410, 0x75ab38, 0xaa8e91, 0xaa8eb1, 0xfbbbd3, 0x69e115, 0x69b5dc, 0x69c225, 0x69b2c1, 0x73d5c4, 0x69c442, 0x69c246, 0x737022, 0x737052, 0x74fe97, 0x6c80f8, 0x7a6d57, 0x7a6ce7, 0xa02fe4, 0x90e2c8, 0x69e4fc, 0xe426d6, 0xe42509, 0xe42461, 0xe423fd, 0x1329746, 0x14cc000]);
const pure = a => a >= 0x148e000 && a < 0x1493300 || a >= 0x1387c8b && a < 0x1388000 || a >= 0x13a8f00 && a < 0x13a9600 || a >= 0x1412700 && a < 0x1415000 || a >= 0x1d4fc00 && a < 0x1d4fd00 || a >= 0x132cd00 && a < 0x132ce00;

// Velocidade de cada ação do personagem: base, ganho por ponto de velocidade de ataque e de magia. Roda SetAttackSpeed, 0x0116E98B.
const PACES = DIST + 'ritmos.json'; let paces = null; const paceOf = a => {
  if (!paces) { try { paces = JSON.parse(fs.readFileSync(PACES)); } catch { /* primeira vez */ } } if (!paces) {
    const run = (p, m) => { const e = new Emu(), n = () => 0x34000000; e.hooks = { 0x6a39a3: n, 0xc425fd: n, 0x1083dbc: n, 0xab2cf1: E => { const a = E.arg(0); E.r[4] += 4; return 0x35000000 + a * 32; } }; e.r[4] = 0x20000000; e.push(I(m)); e.push(I(p)); e.run(0x116e98b); return Array.from({ length: 420 }, (_, a) => e.rf(0x35000000 + a * 32 + 4)); };
    const z = run(0, 0), p = run(100, 0), m = run(0, 100); paces = z.map((v, i) => [v, (p[i] - v) / 100, (m[i] - v) / 100].map(x => +x.toFixed(4))); fs.writeFileSync(PACES, JSON.stringify(paces)); }
  return paces[a] ?? [0, 0, 0];
};

// Desenho próprio de cada modelo: 0x00754E4A registra pares (tipo, função) num mapa que o desenho de objetos consulta em 0x015FB348.
let special = null; const specials = e => { if (special) return special; special = new Map(); for (let a = 0x754e4a; a < 0x75a1d2; a++) if (e.r8(a) === 0x68 && e.r8(a + 5) >= 0x68 && e.r8(a + 5) <= 0x6a) { const w = e.r8(a + 5) === 0x68, fn = e.r32(a + 1) >>> 0, t = w ? e.r32(a + 6) : e.r8(a + 6), c = a + (w ? 10 : 7); if (e.r8(c) === 0xe8 && (c + 5 + e.r32(c + 1)) >>> 0 === 0x75a1d2) special.set(t, fn); } return special; };

class Palco {
  constructor(o) {
    Object.assign(this, { cls: 0, dist: 400, skill: 9, act: -1, seed: 7 }, o); this.log = []; const e = this.e = new Emu(), t = this; e.limit = 2e6; let heap = 0x40000000; this.models = new Map(); this.images = new Map();
    const helpers = [], isPure = a => pure(a) || helpers.some(h => a > h && a < h + 0x300);
    e.native = (a, nx) => { if (a === 0xb37b61 || a === 0xe41f2b) return false; if (nx && isPure(nx) && a < 0x172d000 && a > 0x401000) { if (!isPure(a) && !helpers.includes(a) && !RUN.some(([x, y]) => a >= x && a < y)) helpers.push(a); return true; } return ONE.has(a) || (a >= 0xe41000 && a < 0xe43000) || RUN.some(([x, y]) => a >= x && a < y); };
    for (const [a, [n, c]] of Object.entries(GL)) e.api[a] = pop(c, E => { t.gl(n, E); return 0; });
    const ret = v => () => v, alloc = E => { const p = heap; heap += (E.arg(0) + 15) & ~15; return p; };
    Object.assign(e.hooks, {
      0x1bd9cc1: () => { t.seed = (Math.imul(t.seed, 1103515245) + 12345) & 0x7fffffff; return t.seed >> 8 & 0x7fff; }, 0x172e900: E => { E.r[4] -= E.r[0]; }, 0x172e1a6: () => undefined, 0x172daad: alloc, 0x172dadd: () => 0,
      0x14ccb85: E => { t.light(E); return 0; }, 0x14ce9fc: E => { E.st.push(HERO[2]); return 0; }, 0x7b2019: E => { t.sound(E.arg(0)); return 0; }, 0x7b20f9: () => 0, 0x80e58c: ret(0x38000000),
      0x1be7730: E => { E.st.push(Math.atan(E.rd(E.r[4]))); }, 0x1bd5c90: E => { E.st.push(Math.sqrt(E.rd(E.r[4]))); }, 0x6a4ebd: E => { E.st.push(Math.sin(E.fa(0))); }, 0x73d61c: E => { E.st.push(Math.cos(E.fa(0))); },
      0x69bf52: ret(0x100), 0x6df475: pop(1, E => C[E.arg(0)] ?? 0), 0x115c376: E => E.arg(0) - 1, 0x14cec2e: ret(1), 0xa02fe4: pop(1, E => t.image(E.arg(0))), 0x6a39a3: ret(0x34000000), 0xc425fd: pop(1, E => t.model(E.arg(0))), 0x69be2f: () => t.cls, 0xab2cf1: pop(1, E => 0x3a000000 + E.arg(0) * 16), 0x90e0a5: pop(1, E => E.arg(0)), 0x7019ad: ret(0x100),
      0x75b093: pop(1, E => { E.w32(E.arg(0), 0); return E.arg(0); }), 0x75b0bd: pop(2, E => { E.w32(E.arg(0), specials(E).has(E.r32(E.arg(1))) ? 1 : 0); return E.arg(0); }), 0x75ab61: pop(1, E => { E.w32(0x30003000, specials(E).get(E.r32(E.arg(0)))); return 0x30003000; }),
      0x172e871: E => { E.w32(E.arg(0), -1); return 0; }, 0x172e820: E => { E.w32(E.arg(0), 0x80000000 | 0); return 0; }, 0x172de7a: ret(0), 0x115c263: ret(0), 0x1173ed0: ret(0), 0xa44965: pop(2, E => +(t.cls === 2 && E.arg(1) === 8)),
      0x107ea61: E => { const o = E.arg(0), a = E.arg(1); if (o === O(C[0])) t.act = a; E.w8(o + 0x2a, a & 255); E.w8(o + 0x2b, a >> 8); E.wf(o + 0xd0, 0); return 0; },
    });
    for (const [i, c] of C.entries()) {
      const o = O(c); e.w8(c + 0x14, i ? 0 : this.cls); e.w8(c + 0x46, i + 1); e.w8(c + 0x13, i); e.w8(o, 1); e.w8(o + 4, 1); e.w32(o + 0x5c, PLAYER); [HERO[0], HERO[1] - i * this.dist, HERO[2]].forEach((v, k) => e.wf(o + 0x158 + 4 * k, v)); e.wf(o + 0xdc, 1); e.wf(o + 0xa8, 1); for (let k = 0; k < 3; k++) e.wf(o + 0xec + 4 * k, 1);
      e.w8(o + 0x54, 7); e.w8(o + 0xb, 1); e.w32(o + 0x318, 0x33000000 + i * 0x10000); this.pose(i, 161, 0);
    }
    infoOf('Player/player').keys.forEach(([k, l], a) => { const p = 0x3a000000 + a * 16; e.wf(p + 4, paceOf(a)[0]); e.w16(p + 8, k); e.w8(p + 10, l); });
    // Armazenamento por thread, objeto do jogo e listas que o programa monta antes de começar.
    e.w32(0xa857ce0, 1); e.w32(0x1002c, 0x39000000); e.w32(0x39000000, 0x39001000); e.w32(0x39001004, 0x80000000 | 0); e.w8(0xd, 1); e.w32(0x380001f4, 0x38001000);
    { const n = heap; heap += 64; e.w32(n, n); e.w32(n + 4, n); e.w32(0xa864234, n); } // cabeça da lista de partículas
    e.w32(0xa857cd4, 0x32020000); e.w32(0x20cd6c8, 5); e.w32(0x209a5cc, 0); e.wf(0x20cd6cc, 0);
  }
  gl() {} light() {} sound() {}
  image(t) { let p = this.images.get(t); if (p) return p; p = 0x36000000 + this.images.size * 0x300; this.images.set(t, p); const [w, h, c] = sizeOf(t) ?? [64, 64, 3], e = this.e; e.w32(p, t); e.wf(p + 0x204, w); e.wf(p + 0x208, h); e.w8(p + 0x214, c); return p; }
  model(t) {
    let p = this.models.get(t); if (p) return p; const e = this.e; p = 0x35000000 + this.models.size * 0x1000; this.models.set(t, p); const i = infoOf(models.get(t)); e.w32(p + 0x300, t); e.w8(p + 0x94, 255); e.w16(p + 0x22, i?.bones ?? 1); e.w16(p + 0x24, i?.mesh.length ?? 1); e.w16(p + 0x26, i?.acts ?? 1); e.w32(p + 0x2c, p + 0x800); e.w32(p + 0x30, p + 0x400);
    (i?.keys ?? [[1, 0]]).forEach(([k, l], j) => { e.w16(p + 0x400 + 16 * j + 8, k); e.w8(p + 0x400 + 16 * j + 10, l); }); if (t === PLAYER) { e.wf(p + 0x74, 1); e.w16(p + 0x22, 120); e.w16(p + 0x26, 419); e.w32(p + 0x30, 0x3a000000); HERO.forEach((v, k) => e.wf(p + 0x78 + 4 * k, v)); } return p;
  }
  pose(i, a, k) { pose(a, k).forEach((v, j) => this.e.wf(0x33000000 + i * 0x10000 + 4 * j, v)); }
  call(f, args = [], self) { const e = this.e; e.r[4] = 0x20000000; e.r[5] = 0x20000000; e.st.length = 0; return e.run(f, args, self); }
  packet(bytes, f, args) { const P = 0x30000000; bytes.forEach((v, i) => this.e.w8(P + i, v)); this.call(f, [P, ...args]); }
  // Caminhos de entrada: t alvo (E5), a área (52), h o próprio personagem, l lista de atingidos (41 35), f golpes do Rage Fighter (24).
  start(how) {
    const s = this.skill, hi = s >> 8, lo = s & 255, y = (HERO[1] - this.dist) / 100 | 0, e = this.e;
    for (const k of how) {
      if (k === 't') this.packet([0xc1, 18, 0, 0, 1, hi, lo, 0x80, 2, 0, 0], 0x101ba54, [100, 1, 0]);
      if (k === 'a') this.packet([0xc3, 12, 0x52, 10, y, 0, hi, 0, lo, 1, 0x80, 2], 0x10255ae, [12, 1, 0]);
      if (k === 'l') this.packet([0xc3, 12, 0x41, 0x35, lo, hi, 1, 0, 1, 0, 2, 0, 0, 0], 0xffc965, [14]);
      if (k === 'f') this.packet([0xc1, 10, 0x24, 0, 1, hi, lo, 0x80, 2, 0], 0x104c10d, [10, 1]);
      if (k === 'h') { const P = 0x30002000; e.w32(0xa857cd4, C[0]); e.w32(P, C[0]); e.w32(P + 4, O(C[0])); e.w32(P + 8, s); e.w32(P + 12, s); e.w32(P + 16, 1); e.w32(P + 20, 2); e.w32(0xb904240, 10); e.w32(0xb904244, y); [HERO[0], HERO[1] - this.dist, HERO[2]].forEach((v, i) => e.wf(C[0] + 0x1b4 + 4 * i, v)); e.w32(0x209a198, 1); this.call(0xe298fe, [], P); }
      // Flecha comum criada à mão (tipo 0x43B), em três direções: o caminho da arma na mão não foi reproduzido.
      if (k === 'x') { const P = 0x30001000; [HERO[0], HERO[1], HERO[2] + 120].forEach((v, i) => e.wf(P + 4 * i, v)); for (let i = 0; i < 3; i++) e.wf(P + 0x20 + 4 * i, 1); for (const g of [-15, 0, 15]) { e.wf(P + 0x10, 0); e.wf(P + 0x14, 0); e.wf(P + 0x18, g); this.call(0x11a46c8, [0x43b, P, P + 0x10, P + 0x20, 0, O(C[0]), -1, 0, 0, 0, 0, -1, 0, 0]); } }
    }
  }
  // Um passo de 1/25 s. key: quadro do movimento de quem lança.
  step(act, key, last) {
    const e = this.e, c = C[0], o = O(c); this.pose(0, act, Math.min(key, last)); e.wf(o + 0xd0, key); e.w8(o + 0x2a, act & 255); e.w8(o + 0x2b, act >> 8); if (!this.begun) { this.begun = true; e.w8(c + 0x48, 1); e.w8(c + 0x29, 1); }
    if (key > last + 1) { e.w8(o + 0x2a, 1); e.w8(o + 0x2b, 0); } else { this.call(0x118a926, [c, o]); this.call(0x1195037, [c, o]); this.call(0xb1d9b9, [c, o]); } this.call(0x12fc1a8, [], 0xa984b88); this.call(0x13801b0); this.call(0x1387c8b, [], 0xa864234);
  }
  draw() { this.call(0x12fd476, [], 0xa984b88); this.call(0x130762c, [0, 0], 0xa984b88); this.call(0x1380200, [0, 0]); this.call(0x1387c9d, [0, 0], 0xa864234); this.call(0x1490f8c, [], 0xa8947c8); this.call(0x1490e13, [0], 0xa8947c8); }
}
module.exports = { Palco, HERO, C, O, PLAYER, models, images, sounds, sizes, sizeOf, infoOf, paceOf, pop, DATA };
