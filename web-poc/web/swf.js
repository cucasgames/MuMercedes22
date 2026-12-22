// Leitor de telas Flash/GFx (.ozg já decifrado). Só lê: devolve formas, imagens, textos, linhas do tempo e código AS2.
const TW = 20;
const text = new TextDecoder(), legacy = new TextDecoder('windows-1252');

class Bits {
  constructor(d, p = 0) { this.d = d; this.p = p; this.b = 0; this.v = new DataView(d.buffer, d.byteOffset, d.byteLength); }
  align() { if (this.b) { this.b = 0; this.p++; } return this; }
  u8() { this.align(); return this.d[this.p++]; }
  u16() { this.align(); this.p += 2; return this.v.getUint16(this.p - 2, true); }
  s16() { this.align(); this.p += 2; return this.v.getInt16(this.p - 2, true); }
  u32() { this.align(); this.p += 4; return this.v.getUint32(this.p - 4, true); }
  ub(n) { let v = 0; while (n) { const k = Math.min(n, 8 - this.b); v = v * (1 << k) + ((this.d[this.p] >> (8 - this.b - k)) & ((1 << k) - 1)); this.b += k; n -= k; if (this.b === 8) { this.b = 0; this.p++; } } return v; }
  sb(n) { const v = this.ub(n); return n && v >= 2 ** (n - 1) ? v - 2 ** n : v; }
  str() { this.align(); let e = this.p; while (this.d[e]) e++; const s = this.d.subarray(this.p, e); this.p = e + 1; return text.decode(s); }
  pstr() { const n = this.u8(), s = this.d.subarray(this.p, this.p + n); this.p += n; return text.decode(s); }
  rect() { this.align(); const n = this.ub(5), r = [this.sb(n), this.sb(n), this.sb(n), this.sb(n)].map(x => x / TW); this.align(); return r; } // x0, x1, y0, y1
  matrix() {
    this.align(); let a = 1, d = 1, b = 0, c = 0, n;
    if (this.ub(1)) { n = this.ub(5); a = this.sb(n) / 65536; d = this.sb(n) / 65536; }
    if (this.ub(1)) { n = this.ub(5); b = this.sb(n) / 65536; c = this.sb(n) / 65536; }
    n = this.ub(5); const m = [a, b, c, d, this.sb(n) / TW, this.sb(n) / TW]; this.align(); return m;
  }
  cx(alpha) { // multiplicadores e somas de cor
    this.align(); const add = this.ub(1), mul = this.ub(1), n = this.ub(4), k = alpha ? 4 : 3, o = [1, 1, 1, 1, 0, 0, 0, 0];
    if (mul) for (let i = 0; i < k; i++) o[i] = this.sb(n) / 256; if (add) for (let i = 0; i < k; i++) o[4 + i] = this.sb(n); this.align(); return o;
  }
  color(alpha) { const r = this.u8(), g = this.u8(), b = this.u8(); return [r, g, b, alpha ? this.u8() / 255 : 1]; }
}

function fill1(r, v) {
  const t = r.u8();
  if (t === 0) return { color: r.color(v > 2) };
  if (t === 0x10 || t === 0x12 || t === 0x13) { const m = r.matrix(), k = r.u8() & 15, stops = []; for (let i = 0; i < k; i++) stops.push([r.u8() / 255, r.color(v > 2)]); if (t === 0x13) r.u16(); return { gradient: stops, m, radial: t !== 0x10 }; }
  if (t >= 0x40 && t <= 0x43) { const id = r.u16(), m = r.matrix(); return { image: id, m, repeat: !(t & 1), smooth: t < 0x42 }; }
  throw new Error('preenchimento ' + t);
}
function fills(r, v) { let n = r.u8(); if (n === 255 && v > 1) n = r.u16(); return Array.from({ length: n }, () => fill1(r, v)); }
function lines(r, v) {
  let n = r.u8(); if (n === 255) n = r.u16(); const out = [];
  for (; n--;) {
    const w = r.u16() / TW; if (v < 4) { out.push({ w, color: r.color(v > 2) }); continue; }
    const a = r.u8(); r.u8(); if ((a >> 4 & 3) === 2) r.u16();
    if (a & 8) out.push({ w, color: fill1(r, v).color ?? [255, 255, 255, 1] }); else out.push({ w, color: r.color(true) });
  }
  return out;
}

// Contornos por estilo. Cada caminho é uma lista [x0,y0, x1,y1] ou [x0,y0, cx,cy, x1,y1]; o estilo 0 é desenhado ao contrário para fechar.
function outline(r, v, F, L) {
  let nf = r.align() && r.ub(4), nl = r.ub(4), x = 0, y = 0, f0 = 0, f1 = 0, ln = 0; const layers = []; let fill, line;
  const layer = () => { layers.push({ F, L, fill: fill = new Map(), line: line = new Map() }); }; layer();
  const add = (m, k, s) => { if (!k) return; m.has(k) ? m.get(k).push(s) : m.set(k, [s]); };
  const seg = s => { add(fill, f1, s); if (f0) { const q = []; for (let i = s.length - 2; i >= 0; i -= 2) q.push(s[i], s[i + 1]); add(fill, f0, q); } add(line, ln, s); };
  for (;;) {
    if (r.ub(1)) {
      const straight = r.ub(1), n = r.ub(4) + 2, ox = x, oy = y;
      if (straight) { if (r.ub(1)) { x += r.sb(n); y += r.sb(n); } else if (r.ub(1)) y += r.sb(n); else x += r.sb(n); seg([ox / TW, oy / TW, x / TW, y / TW]); }
      else { const cx = x + r.sb(n), cy = y + r.sb(n); x = cx + r.sb(n); y = cy + r.sb(n); seg([ox / TW, oy / TW, cx / TW, cy / TW, x / TW, y / TW]); }
    } else {
      const f = r.ub(5); if (!f) break;
      if (f & 1) { const n = r.ub(5); x = r.sb(n); y = r.sb(n); }
      if (f & 2) f0 = r.ub(nf); if (f & 4) f1 = r.ub(nf); if (f & 8) ln = r.ub(nl);
      if (f & 16) { r.align(); F = fills(r, v); L = lines(r, v); nf = r.ub(4); nl = r.ub(4); layer(); }
    }
  }
  r.align();
  // Emenda os trechos em contornos fechados.
  const chain = list => {
    const start = new Map(), key = (a, b) => a + ',' + b, out = []; for (const s of list) { const k = key(s[0], s[1]); start.has(k) ? start.get(k).push(s) : start.set(k, [s]); }
    const used = new Set();
    for (const s of list) { if (used.has(s)) continue; const path = [s]; used.add(s); for (let e = s; ;) { const nx = start.get(key(e.at(-2), e.at(-1)))?.find(q => !used.has(q)); if (!nx) break; used.add(nx); path.push(nx); e = nx; } out.push(path); }
    return out;
  };
  return layers.flatMap(l => [...[...l.fill].filter(([k]) => l.F[k - 1]).map(([k, s]) => ({ fill: l.F[k - 1], paths: chain(s) })), ...[...l.line].filter(([k]) => l.L[k - 1]).map(([k, s]) => ({ line: l.L[k - 1], paths: chain(s) }))]);
}

export async function inflate(d) {
  if (String.fromCharCode(...d.subarray(0, 3)).replace('SW', 'FX')[0] !== 'C') return d;
  const body = new Uint8Array(await new Response(new Blob([d.subarray(8)]).stream().pipeThrough(new DecompressionStream('deflate'))).arrayBuffer()), o = new Uint8Array(8 + body.length); o.set(d.subarray(0, 8)); o.set(body, 8); return o;
}

export function parse(d) {
  const h = new Bits(d, 8), rect = h.rect(); h.u8(); const fps = h.u8() ; h.u16();
  const movie = { version: d[3], rect, fps, chars: new Map(), atlas: new Map(), exports: new Map(), init: [], unknown: new Set() }, C = movie.chars;
  const sprite = (p, end) => {
    const s = { type: 'sprite', frames: [[]], labels: new Map() }; let f = s.frames[0];
    while (p < end) {
      const r = new Bits(d, p), head = r.u16(); let n = head & 63; const t = head >> 6; if (n === 63) n = r.u32(); const a = r.p, e = a + n; p = e;
      if (t === 0) break;
      const v = { 2: 1, 22: 2, 32: 3, 83: 4 }[t];
      if (t === 1) s.frames.push(f = []);
      else if (v) { const id = r.u16(), box = r.rect(); if (v === 4) { r.rect(); r.u8(); } C.set(id, { type: 'shape', box, get layers() { const q = new Bits(d, r.p), l = outline(q, v, fills(q, v), lines(q, v)); Object.defineProperty(this, 'layers', { value: l }); return l; } }); }
      else if (t === 39) { const id = r.u16(); r.u16(); const c = sprite(r.p, e); c.id = id; C.set(id, c); }
      else if (t === 37) {
        const id = r.u16(), box = r.rect(), x = r.u16(), o = { type: 'edit', id, box, color: [0, 0, 0, 1], size: 12, font: null, html: !!(x & 0x0200), multiline: !!(x & 0x20), wrap: !!(x & 0x40), password: !!(x & 0x10), readonly: !!(x & 8), border: !!(x & 0x0800), autosize: !!(x & 0x4000), noselect: !!(x & 0x1000), align: 0, left: 0, right: 0, indent: 0, leading: 0, variable: '', text: '' };
        // os bits vêm na ordem da especificação: primeiro byte na parte baixa
        const b0 = x & 255, b1 = x >> 8; o.password = !!(b0 & 16); o.multiline = !!(b0 & 32); o.wrap = !!(b0 & 64); o.readonly = !!(b0 & 8);
        o.html = !!(b1 & 2); o.border = !!(b1 & 8); o.noselect = !!(b1 & 16); o.autosize = !!(b1 & 64);
        if (b0 & 1) { o.font = r.u16(); } if (b1 & 128) o.fontClass = r.str(); if (b0 & 1 || b1 & 128) o.size = r.u16() / TW;
        if (b0 & 4) o.color = r.color(true); if (b0 & 2) o.max = r.u16();
        if (b1 & 32) { o.align = r.u8(); o.left = r.u16() / TW; o.right = r.u16() / TW; o.indent = r.u16() / TW; o.leading = r.s16() / TW; }
        o.variable = r.str(); if (b0 & 128) o.text = r.str(); C.set(id, o);
      }
      else if (t === 10 || t === 48 || t === 75) { const id = r.u16(), fl = r.u8(); r.u8(); C.set(id, { type: 'font', name: r.pstr().replace(/\0+$/, ''), bold: !!(fl & 1), italic: !!(fl & 2) }); }
      else if (t === 71 || t === 57) { const url = r.str(); if (t === 71) r.u16(); for (let k = r.u16(); k--;) { const id = r.u16(); C.set(id, { type: 'import', url, name: r.str() }); } }
      else if (t === 56) for (let k = r.u16(); k--;) { const id = r.u16(); movie.exports.set(r.str(), id); }
      else if (t === 78) { const c = C.get(r.u16()); if (c) c.grid = r.rect(); }
      else if (t === 1009) { const id = r.u16(), kind = r.u16(), fmt = r.u16(), w = r.u16(), hh = r.u16(), name = r.pstr(), file = r.pstr(), o = { type: 'image', file, w, h: hh, fmt, name }; if (kind === 9) movie.atlas.set(id, o); else C.set(id, o); }
      else if (t === 1008) { const id = r.u16(), img = r.u16(); C.set(id, { type: 'part', img, l: r.u16(), t: r.u16(), r: r.u16(), b: r.u16() }); }
      else if (t === 59) movie.init.push([r.u16(), a + 2, e]);
      else if (t === 12) f.push({ op: 'code', a, e });
      else if (t === 43) { s.labels.set(r.str(), s.frames.length); }
      else if (t === 28 || t === 5) { if (t === 5) r.u16(); f.push({ op: 'remove', depth: r.u16() }); }
      else if (t === 26 || t === 70) {
        const g = r.u8(), g2 = t === 70 ? r.u8() : 0, o = { op: 'place', depth: r.u16(), move: !!(g & 1) }; if (g2 & 8) r.str();
        if (g & 2) o.id = r.u16(); if (g & 4) o.m = r.matrix(); if (g & 8) o.cx = r.cx(true); if (g & 16) o.ratio = r.u16(); if (g & 32) o.name = r.str(); if (g & 64) o.clip = r.u16();
        if (g2 & 1) o.filters = filters(r); if (g2 & 2) o.blend = r.u8(); if (g2 & 4) o.cache = r.u8();
        if (g & 128) { r.u16(); const wide = d[3] > 5, fl = () => wide ? r.u32() : r.u16(); fl(); o.events = []; for (let m; (m = fl());) { const len = r.u32(), q = r.p; let key = 0, from = q; if (m & 0x20000) { key = r.u8(); from++; } o.events.push({ mask: m, key, a: from, e: q + len }); r.align().p = q + len; } }
        f.push(o);
      }
      else if (![9, 69, 74, 1000, 73, 77, 24, 65, 64, 41, 63, 58].includes(t)) movie.unknown.add(t);
    }
    if (s.frames.length > 1 && !s.frames.at(-1).length) s.frames.pop();
    return s;
  };
  movie.root = sprite(h.p, d.length); movie.code = d; return movie;
}

// Só o brilho e a sombra dos textos interessam; os demais filtros são pulados pelo tamanho.
function filters(r) {
  const out = []; let n = r.u8(); const fx = () => r.u32() / 65536;
  while (n--) {
    const t = r.u8();
    if (t === 0) { const c = r.color(true), bx = fx(), by = fx(), ang = fx(), dist = fx(), k = r.u16() / 256; r.u8(); out.push({ shadow: c, blur: (bx + by) / 2, x: Math.cos(ang) * dist, y: Math.sin(ang) * dist, k }); }
    else if (t === 1) { fx(); fx(); r.u8(); }
    else if (t === 2) { const c = r.color(true), bx = fx(), by = fx(), k = r.u16() / 256; r.u8(); out.push({ shadow: c, blur: (bx + by) / 2, x: 0, y: 0, k }); }
    else if (t === 3) r.p += 8 + 16 + 2 + 1; else if (t === 4 || t === 7) { const k = r.u8(); r.p += k * 5 + 19; } else if (t === 6) out.push({ matrix: Array.from({ length: 20 }, () => (r.p += 4, r.v.getFloat32(r.p - 4, true))) }); else throw new Error('filtro ' + t);
  }
  return out;
}
export { Bits, legacy };
