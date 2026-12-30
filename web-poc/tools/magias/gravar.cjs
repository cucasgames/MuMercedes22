// Grava as magias: executa o código do main.exe passo a passo e guarda tudo o que ele manda desenhar, iluminar e tocar.
// Uso: node tools/magias/gravar.cjs [magia ...]   (sem argumentos grava todas)   RESUMO=1 só mostra, não grava.
const fs = require('fs'), path = require('path'), { Palco, HERO, C, O, models, images, sounds, infoOf, paceOf, pop } = require('./palco.cjs');
// [classe, caminho de entrada, 1 se depende do alvo, 1 se a direção é do mundo e não de quem lança, ação de zSources/GameServer/AttackSpeedDataTable.h quando o caminho gravado não a escolhe]
const LIST = { 1: [0, 't', 1], 2: [0, 't', 1, 1], 3: [0, 't', 1], 4: [0, 't', 1], 5: [0, 'a', 1], 7: [0, 't', 1], 8: [0, 'a'], 9: [0, 'a'], 10: [0, 'a'], 11: [0, 't', 1], 12: [0, 'a'], 13: [0, 'a', 1, 1], 14: [0, 'a'], 17: [0, 't', 1], 19: [1, 't', 1], 20: [1, 't', 1], 21: [1, 't', 1], 22: [1, 't', 1], 23: [1, 't', 1], 24: [2, 'ax', 0, 0, 276], 26: [2, 't', 1], 27: [2, 't', 1], 28: [2, 't', 1], 41: [1, 'a'], 56: [3, 'a'], 60: [4, 't', 1],
  59: [1, 't', 0, 1], 214: [5, 't', 1, 0, 173], 240: [8, 't', 1, 0, 272], 241: [11, 'hl'], 245: [12, 't', 1, 0, 165], 260: [6, 'hf', 1], 261: [6, 'f', 1], 271: [7, 't', 1], 274: [7, 't', 1], 283: [8, 'hl', 1], 292: [9, 'ha', 1], 2004: [10, 'tl', 1, 0, 240], 2006: [10, 'tl', 1, 0, 241], 2028: [13, 'h', 1], 2091: [14, 'hl', 1], 2105: [15, 'hl', 1],
  6: [0, 't'], 15: [0, 't'], 16: [0, 't'], 18: [1, 'h', 0, 0, 211], 30: [2, 't'], 38: [0, 't', 1], 39: [0, 't', 1], 40: [0, 'a'], 42: [1, 't'], 43: [1, 'hl', 1], 44: [1, 't', 1], 45: [0, 't', 1], 46: [2, 't', 1], 47: [1, 't', 1], 48: [1, 't'],
  49: [1, 't', 1], 51: [2, 't', 1], 52: [2, 't', 1], 55: [3, 't', 1], 57: [3, 't', 1], 58: [0, 't'], 61: [4, 't', 1], 62: [4, 'h', 0, 0, 244], 63: [4, 't'], 64: [4, 't'], 65: [4, 'a', 1], 66: [4, 'h'], 73: [3, 't', 1], 74: [4, 't', 1],
  76: [0, 't', 1], 77: [2, 't'], 78: [4, 't', 1], 215: [5, 'h', 0, 0, 171], 217: [5, 't'], 218: [5, 't'], 219: [5, 't', 1], 221: [5, 't'], 222: [5, 't'], 223: [5, 'hl', 1], 224: [5, 'hl', 1], 225: [5, 'hl', 1], 230: [5, 't'], 232: [1, 't', 1],
  233: [0, 't'], 234: [2, 't'], 235: [2, 'a', 1], 236: [3, 't', 1], 237: [3, 't', 1], 238: [4, 'hl', 1], 242: [11, 'hl', 1], 243: [11, 'hl', 1], 244: [11, 't'], 246: [12, 'hl', 1], 247: [12, 'hl', 1], 262: [6, 't', 1], 263: [6, 'hl', 1], 264: [6, 't', 1],
  265: [6, 'hl', 1], 266: [6, 't'], 267: [6, 't'], 268: [6, 't'], 269: [6, 't', 1], 270: [6, 't', 1], 272: [7, 't'], 273: [7, 't'], 275: [7, 'hl', 1], 276: [7, 'h', 0, 0, 185], 277: [7, 'hl', 1], 278: [7, 't'], 279: [7, 't'], 282: [6, 't', 1],
  284: [8, 'h', 0, 0, 209], 285: [8, 'hl', 1], 286: [8, 't'], 287: [8, 't'], 288: [5, 'hl'], 289: [5, 't'], 293: [9, 'hl', 1], 294: [9, 'hl', 1], 295: [9, 'hl'], 297: [9, 'hl'], 344: [1, 'a', 1], 425: [2, 't'], 426: [2, 't', 0, 0, 165], 430: [2, 't'],
  432: [2, 't'], 461: [5, 't', 1], 495: [0, 't', 1], 565: [6, 't'], 631: [9, 'hl', 1], 642: [0, 'h', 0, 0, 199], 651: [2, 'hl'], 652: [2, 't'], 700: [7, 't'], 723: [1, 'hl', 1], 724: [0, 't', 1], 725: [0, 't'], 726: [0, 't', 1], 727: [2, 't', 1],
  729: [5, 't', 1], 730: [5, 't', 1], 731: [3, 't', 1], 732: [3, 't', 1], 733: [3, 't', 1], 734: [3, 't', 1], 737: [4, 'hl', 1], 739: [6, 't', 1], 740: [0, 't'], 813: [1, 'hl', 1], 1125: [0, 't', 1], 1126: [0, 't', 1], 1127: [0, 't', 1], 1500: [1, 't'],
  1501: [1, 'hl', 1], 1502: [1, 't'], 1503: [1, 't'], 2001: [10, 'h', 0, 0, 234], 2002: [10, 't', 1], 2003: [10, 'hl', 1], 2005: [10, 't', 1], 2007: [12, 't'], 2008: [12, 't'], 2009: [12, 't'], 2010: [12, 't'], 2011: [12, 't'], 2012: [3, 'h', 0, 0, 248], 2013: [3, 't', 1],
  2014: [3, 't'], 2015: [3, 't'], 2016: [3, 't'], 2021: [10, 't'], 2023: [2, 'hl', 1], 2024: [2, 't'], 2025: [2, 'hl', 1], 2026: [2, 't'], 2027: [2, 't'], 2029: [13, 'hl', 1], 2030: [13, 'hl', 1], 2031: [13, 't'], 2032: [13, 't'], 2036: [7, 'h', 0, 0, 189],
  2040: [1, 't', 1], 2043: [1, 't', 1], 2044: [2, 'hl', 1], 2049: [3, 't', 1], 2085: [7, 't'], 2090: [14, 'h', 0, 0, 266], 2092: [14, 'hl', 1], 2093: [14, 'h', 0, 0, 268], 2095: [4, 'h', 0, 0, 144], 2097: [4, 't'], 2098: [4, 't'], 2099: [4, 't'], 2100: [4, 't'], 2101: [8, 'hl', 1],
  2102: [8, 'hl', 1], 2103: [8, 'hl', 1], 2106: [15, 'hl'], 2107: [15, 'h', 0, 0, 275], 2108: [15, 'h'],
  2037: [0, 't', 1], 2047: [2, 'hl', 1], 2051: [3, 't', 1], 2054: [4, 'hl', 1], 2058: [5, 't', 1], 2060: [5, 'hl', 1], 2061: [6, 't', 1], 2063: [6, 't', 1], 2065: [7, 't', 1], 2068: [8, 'hl', 1], 2071: [9, 'hl', 1], 2073: [10, 't', 1], 2076: [12, 't', 1], 2080: [11, 'hl', 1],
  2082: [13, 'hl', 1], 2086: [0, 't', 1], 2087: [0, 't', 1], 2088: [0, 't', 1], 2089: [7, 't', 1], 2094: [14, 'hl', 1], 2096: [4, 'h', 0, 0, 144], 2109: [15, 'h', 0, 0, 275] };
const OUT = path.join(__dirname, '../../web/magias/'), MAX = 130;
const REF = 0; // velocidade de ataque ou de magia de quem lança, na gravação

// Intercepta tudo o que o programa manda desenhar; take() devolve o que se juntou desde a última vez.
function capture(p, open = () => true) {
  const e = p.e, H = e.hooks, made = [], cap = { made, lights: true }; let now = { prims: [], lights: [], sounds: [] }, bound = 0, color = [1, 1, 1, 1], uv = [0, 0], shape = null, anim = {};
  let shift = [0, 0, 0]; const rel = q => [0, 1, 2].map(i => e.rf(q + 4 * i) - HERO[i]), moved = q => rel(q).map((v, i) => v + shift[i]), vec = q => [0, 1, 2].map(i => e.rf(q + 4 * i)), blend = () => e.r32(0xc280224), put = q => { if (open()) now.prims.push(q); };
  p.light = E => { if (!cap.lights) return; const [x, y] = [E.fa(0), E.fa(1)]; now.lights.push([x - HERO[0], y - HERO[1], ...vec(E.arg(2)), E.arg(3)]); }; p.sound = n => { now.sounds.push(n); };
  p.gl = (n, E) => {
    if (n === 'color3fv') color = [...vec(E.arg(0)), 1]; else if (n === 'color3f') color = [E.fa(0), E.fa(1), E.fa(2), 1]; else if (n === 'color4f') color = [0, 1, 2, 3].map(i => E.fa(i)); else if (n === 'texCoord2f') uv = [E.fa(0), E.fa(1)]; else if (n === 'texCoord2fv') uv = [e.rf(E.arg(0)), e.rf(E.arg(0) + 4)];
    else if (n === 'begin') shape = { mode: E.arg(0), v: [] }; else if (n === 'vertex3fv' && shape) shape.v.push([...moved(E.arg(0)), ...uv, ...color]); else if (n === 'vertex3f' && shape) shape.v.push([0, 1, 2].map(i => E.fa(i) - HERO[i] + shift[i]).concat(uv, color));
    else if (n === 'end' && shape) { const v = shape.v, q = shape.mode; if (q === 6 || q === 7) for (let i = 0; i + 3 < v.length; i += 4) put({ k: 'q', tex: bound, mix: blend(), v: v.slice(i, i + 4) }); else if (q === 4) for (let i = 0; i + 2 < v.length; i += 3) put({ k: 'q', tex: bound, mix: blend(), v: [v[i], v[i + 1], v[i + 2], v[i + 2]] }); else if (q === 5) for (let i = 0; i + 3 < v.length; i += 2) put({ k: 'q', tex: bound, mix: blend(), v: [v[i], v[i + 1], v[i + 3], v[i + 2]] }); else throw Error('forma ' + q); shape = null; }
    else if (n === 'push' || n === 'pop') shift = [0, 0, 0]; else if (n === 'translate') shift = [0, 1, 2].map(i => shift[i] + E.fa(i)); else if (n === 'rotate') p.warn = n;
  };
  H[0x165be05] = E => { bound = E.arg(0); return 0; };
  H[0x165d50f] = E => { put({ k: 's', tex: E.arg(0), mix: blend(), pos: rel(E.arg(1)), size: [E.fa(2), E.fa(3)], rgb: vec(E.arg(4)), turn: E.fa(5), uv: [6, 7, 8, 9].map(i => E.fa(i)) }); return 0; };
  H[0x14cfe13] = E => { put({ k: 'd', tex: E.arg(0), mix: blend(), pos: [E.fa(1) - HERO[0], E.fa(2) - HERO[1], E.fa(8)], size: [E.fa(3) * 100, E.fa(4) * 100], rgb: vec(E.arg(5)), turn: E.fa(6), alpha: E.fa(7) }); return 0; };
  // Animation: guarda ação, quadro e giro; quem desenha de fato é RenderBody ou RenderMesh.
  H[0x108404d] = pop(8, E => { anim = { act: e.r16(E.r[1] + 0x28), key: E.fa(1), angle: vec(E.arg(4)), of: E.arg(4) }; return 0; }); H[0x1084c62] = pop(12, () => 0);
  const body = (E, mesh, A, F) => { const b = E.r[1], type = e.r32(b + 0x300); if (!infoOf(models.get(type))) return 0; put({ k: 'm', model: type, mesh, flags: A(0), alpha: F(1), mb: A(2), ml: F(3), u: F(4), v: F(5), hide: mesh < 0 ? A(6) : -1, over: A(7), rgb: vec(b + 0x54), scale: e.rf(b + 0x74), pos: rel(b + 0x78), act: anim.act, key: anim.key, angle: anim.angle, of: anim.of, lit: e.r8(b + 0x50) }); return 0; };
  H[0x6a3ad9] = pop(8, E => body(E, -1, i => E.arg(i), i => E.fa(i))); H[0x108ab08] = pop(11, E => { const g = i => i ? i + 3 : 0; return body(E, -1, i => E.arg(g(i)), i => E.fa(g(i))); });
  const one = i => i === 7 ? 7 : i; H[0x6a3b34] = pop(8, E => body(E, E.arg(0), i => i === 6 ? -1 : E.arg(one(i) + (i < 6 ? 1 : 0)), i => E.fa(i + 1))); H[0x1087fde] = pop(11, E => { const g = i => i === 0 ? 1 : i < 6 ? i + 4 : 10; return body(E, E.arg(0), i => i === 6 ? -1 : E.arg(g(i)), i => E.fa(g(i))); });
  const spy = (a, n, f) => { H[a] = Object.assign(E => { made.push([n, E.arg(0), f?.(E)]); }, { spy: 1 }); }; spy(0x11a46c8, 'efeito', E => E.arg(4)); spy(0x132cf10, 'fita', E => E.arg(4)); spy(0x148e133, 'faísca', E => E.arg(4));
  // CreateBlur, 0x01326B3E: o rastro da arma. Só anota que a magia o usa; quem desenha é o jogo, com a pose do personagem.
  cap.blurs = 0; H[0x1326b3e] = () => { cap.blurs++; return 0; }; cap.take = () => { const r = now; now = { prims: [], lights: [], sounds: [] }; return r; }; cap.size = () => now.sounds.length; return cap;
}
function record(skill, dist, opt = {}) {
  const [cls, how] = LIST[skill], p = new Palco({ skill, cls, dist, ...opt }), cap = capture(p), made = cap.made, steps = [];
  p.start(how); const act = LIST[skill][4] ?? (p.act < 0 ? 161 : p.act), [base, more1, more2] = paceOf(act), sp = (base || .29) + (more1 + more2) * REF, keys = infoOf('Player/player')?.keys[act]?.[0] ?? 9; let quiet = 0, hit = 0;
  for (let s = 0; s < MAX && quiet < 12; s++) { const before = made.length; p.step(act, s * sp, keys - 1.01); if (!hit && s > 3 && (made.length > before + 1 || cap.size())) hit = s; p.draw(); const now = cap.take(); steps.push(now); quiet = now.prims.length || now.lights.length || now.sounds.length || s * sp < 7 ? 0 : quiet + 1; }
  steps.length -= quiet; if (skill === 59) steps.forEach((s, i) => { if (i) s.sounds = []; }); /* o som do golpe é de quem bate */ return { skill, cls, dist, act, speed: sp, hit: hit || 13, steps, made, blurs: cap.blurs, warn: p.warn };
}
// Opacidade de RenderSprite (0x0165DAE7): imagem com canal alfa usa o vermelho da cor também como opacidade, menos o sangue e o Hit.
const fade = q => /\.tga$/i.test(images.get(q.tex) ?? '') && ![0x7f49, 0x7df3].includes(q.tex) ? q.rgb[0] : 1;
const nameOf = t => models.get(t) ?? images.get(t) ?? '?' + (t >>> 0).toString(16);
function resume(r) {
  const n = new Map(), snd = [], add = (k, v = 1) => n.set(k, (n.get(k) ?? 0) + v); r.steps.forEach((s, i) => { for (const q of s.prims) add(`${q.k}${q.k === 'm' ? '' : q.mix} ${nameOf(q.model ?? q.tex)}`); for (const x of s.sounds) snd.push(`${i}:${(sounds.get(x) ?? x).toString().split('/').pop()}`); });
  const m = new Map(); for (const [k, t, s] of r.made) { const q = `${k} ${nameOf(t)}/${s}`; m.set(q, (m.get(q) ?? 0) + 1); }
  console.log(`\n== ${r.skill} classe ${r.cls} dist ${r.dist} ação ${r.act} rastro ${r.blurs} passos ${r.steps.length} luzes ${r.steps.reduce((a, s) => a + s.lights.length, 0)} ${r.warn ?? ''}\n desenha: ${[...n].sort((a, b) => b[1] - a[1]).map(([k, v]) => k + ' x' + v).join(', ')}\n cria: ${[...m].map(([k, v]) => k + ' x' + v).join(', ')}\n sons: ${snd.join(' ')}`);
}
// ---- arquivo web/magias/<número>.bin: tamanho e texto JSON com as tabelas, e depois os passos de cada tomada (ver Play em src/magic.cpp).
const near = (a, b) => Math.hypot(a[0] - b[0], a[1] - b[1], a[2] - b[2]), middle = q => q.k === 'q' ? [0, 1, 2].map(i => (q.v[0][i] + q.v[1][i] + q.v[2][i] + q.v[3][i]) / 4) : q.pos;
const seen = q => !q.rgb && !q.v || (q.k === 'q' ? q.v.some(v => Math.max(v[5], v[6], v[7]) > .008) : q.k === 'm' || Math.max(...q.rgb) > .008);
// Liga cada desenho ao mesmo desenho no passo seguinte, para o navegador suavizar entre os 25 passos por segundo.
function link(a, b) {
  const used = new Set(), at = b.map(middle); for (const q of a) { const m = middle(q); let best = -1, d = q.k === 'm' ? 400 : 110;
    b.forEach((o, i) => { if (used.has(i) || o.k !== q.k || o.tex !== q.tex || o.model !== q.model || o.mix !== q.mix || o.mesh !== q.mesh || (q.k === 'm' && o.of !== q.of)) return; const n = near(m, at[i]); if (n < d) { d = n; best = i; } }); q.next = best; if (best >= 0) used.add(best); }
}
function pack(skill, takes, own) { // own: cabeçalho próprio, dos cenários
  const imgs = [], mods = [], snds = [], idx = (l, x) => { let i = l.indexOf(x); if (i < 0) i = l.push(x) - 1; return i; }, out = []; const u8 = x => out.push(Buffer.from([Math.max(0, Math.min(255, Math.round(x)))])), i16 = x => { const b = Buffer.alloc(2); b.writeInt16LE(Math.max(-32768, Math.min(32767, Math.round(x)))); out.push(b); }, u16 = x => { const b = Buffer.alloc(2); b.writeUInt16LE(x & 65535); out.push(b); }, f32 = x => { const b = Buffer.alloc(4); b.writeFloatLE(x); out.push(b); };
  for (const t of takes) {
    for (const s of t.steps) s.prims = s.prims.filter(seen); t.steps.forEach((s, i) => link(s.prims, (t.steps[i + 1] ?? (own ? t.steps[0] : null))?.prims ?? []));
    for (const s of t.steps) {
      u16(s.prims.length); for (const q of s.prims) {
        u8('sqdmb'.indexOf(q.k)); u8(q.mix ?? 0); u16(q.k === 'm' ? idx(mods, nameOf(q.model)) : idx(imgs, nameOf(q.tex))); u16(q.next); const turn = q.turn === undefined ? 0 : ((q.turn % 360) + 360) % 360 * 64;
        if (q.k === 's') { q.pos.forEach(x => i16(x * 4)); q.size.forEach(x => i16(x * 4)); u16(turn); q.uv.forEach(x => i16(x * 8192)); [...q.rgb, fade(q)].forEach(x => u8(x * 255)); }
        if (q.k === 'b') { q.local.forEach(x => i16(x * 16)); q.size.forEach(x => i16(x * 4)); u16(turn); q.uv.forEach(x => i16(x * 8192)); [...q.rgb, fade(q)].forEach(x => u8(x * 255)); u8(q.mesh); } // brilho preso ao osso, na medida dele
        if (q.k === 'd') { q.pos.forEach(x => i16(x * 4)); q.size.forEach(x => i16(x * 4)); u16(turn); [...q.rgb, q.alpha].forEach(x => u8(x * 255)); }
        if (q.k === 'q') for (const v of q.v) { for (let i = 0; i < 3; i++) i16(v[i] * 4); i16(v[3] * 4096); i16(v[4] * 4096); for (let i = 5; i < 9; i++) u8(v[i] * 255); }
        if (q.k === 'm') { i16(q.mesh); i16(q.mb); i16(q.hide); u16(q.over === -1 ? 65535 : idx(imgs, nameOf(q.over))); u16(q.act); u16(q.lit); f32(q.flags); [q.alpha, q.ml, q.u, q.v, q.key, q.scale, ...q.rgb, ...q.pos, ...q.angle].forEach(f32); }
      }
      u16(s.lights.length); for (const l of s.lights) l.forEach(f32); u16(s.sounds.length); for (const n of s.sounds) u16(sounds.has(n) ? idx(snds, sounds.get(n)) : 65535);
    }
  }
  const [cls, , target, world] = own ? [0, '', own.target, own.world] : LIST[skill], pace = paceOf(takes[0].act), head = { skill, cls, act: takes[0].act, pace, speed: takes[0].speed, blade: takes.some(t => t.blurs) || [19, 20, 21, 22, 23, 41, 56].includes(skill), target: !!target, world: !!world, takes: takes.map(t => ({ dist: t.dist, hit: t.hit, steps: t.steps.length })), images: imgs, models: mods, sounds: snds };
  let text = Buffer.from(JSON.stringify(head)); text = Buffer.concat([text, Buffer.alloc((4 - text.length % 4) % 4, 32)]); const n = Buffer.alloc(4); n.writeUInt32LE(text.length); return { head, data: Buffer.concat([n, text, ...out]) };
}
module.exports = { record, capture, resume, pack, LIST, nameOf, OUT };
if (require.main === module) {
  // indice: junta o cabeçalho de cada gravação em indice.json, que a página lê primeiro.
  if (process.argv[2] === 'indice') { const all = {}; for (const n of Object.keys(LIST)) { const b = require('zlib').gunzipSync(fs.readFileSync(OUT + n + '.bin.gz')), h = JSON.parse(b.subarray(4, 4 + b.readUInt32LE(0))); all[n] = { act: h.act, pace: h.pace, speed: h.speed, blade: h.blade }; } fs.writeFileSync(OUT + 'indice.json', JSON.stringify(all)); console.log(Object.keys(all).length, 'magias'); process.exit(0); }
  const list = process.argv.slice(2).map(Number); fs.mkdirSync(OUT, { recursive: true });
  for (const s of list.length ? list : Object.keys(LIST).map(Number)) {
    if (process.env.COMO) LIST[s][1] = process.env.COMO; if (process.env.RESUMO) { resume(record(s, 400)); continue; }
    const takes = (LIST[s][2] ? [200, 400, 600] : [400]).map(d => record(s, d)); resume(takes[takes.length >> 1]); const { data } = pack(s, takes), z = require('zlib').gzipSync(data, { level: 9 }); fs.writeFileSync(OUT + s + '.bin.gz', z); const fl = new Set(); for (const t of takes) for (const q of t.steps) for (const m of q.prims) if (m.k === 'm') fl.add(`${(m.flags >>> 0).toString(16)}/${m.mb}/${m.lit}`); console.log(' arquivo', data.length, '->', z.length, 'desenho dos modelos', [...fl].join(' '), 'acerto', takes.map(t => t.hit).join());
  }
}
