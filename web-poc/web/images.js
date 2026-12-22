// Lê as imagens da interface do cliente (TGA do .ozt e DDS do .ozd) e recorta os pedaços.
export function tga(d) { // sem os 4 bytes do .ozt
  const v = new DataView(d.buffer, d.byteOffset, d.byteLength), w = v.getUint16(12, true), h = v.getUint16(14, true), n = d[16] / 8, top = d[17] & 32, o = new Uint8ClampedArray(w * h * 4);
  let px = d.subarray(18 + d[0]);
  if (d[2] === 10) {
    const out = new Uint8Array(w * h * n); let i = 0, q = 0;
    while (q < out.length) { const c = (px[i] & 127) + 1; if (px[i++] & 128) { for (let k = 0; k < c; k++) out.set(px.subarray(i, i + n), q + k * n); i += n; } else { out.set(px.subarray(i, i + c * n), q); i += c * n; } q += c * n; }
    px = out;
  }
  for (let y = 0; y < h; y++) for (let x = 0; x < w; x++) { const s = ((top ? y : h - 1 - y) * w + x) * n, q = (y * w + x) * 4; o[q] = px[s + 2]; o[q + 1] = px[s + 1]; o[q + 2] = px[s]; o[q + 3] = n === 4 ? px[s + 3] : 255; }
  return { w, h, o };
}

export function dds(d) {
  const v = new DataView(d.buffer, d.byteOffset, d.byteLength), u32 = i => v.getUint32(i, true), h = u32(12), w = u32(16), cc = String.fromCharCode(...d.subarray(84, 88)), o = new Uint8ClampedArray(w * h * 4);
  if (!cc.startsWith('DXT')) {
    const n = u32(88) / 8, m = [92, 96, 100, 104].map(i => { const k = u32(i); return k ? (31 - Math.clz32(k & -k)) / 8 : -1; });
    for (let i = 0; i < w * h; i++) for (let k = 0; k < 4; k++) o[i * 4 + k] = m[k] < 0 || m[k] >= n ? 255 : d[128 + i * n + m[k]];
    return { w, h, o };
  }
  const big = cc !== 'DXT1', c5 = c => [(c >> 11) * 255 / 31, (c >> 5 & 63) * 255 / 63, (c & 31) * 255 / 31], mix = (a, b, p, q, r) => a.map((x, i) => (p * x + q * b[i]) / r); let p = 128;
  for (let by = 0; by < h; by += 4) for (let bx = 0; bx < w; bx += 4) {
    const al = [];
    if (cc === 'DXT5') {
      const a = d[p], b = d[p + 1], t = [a, b]; for (let i = 1; i < 7; i++) t.push(a > b ? ((7 - i) * a + i * b) / 7 : i < 5 ? ((5 - i) * a + i * b) / 5 : i === 5 ? 0 : 255);
      for (let g = 0; g < 2; g++) { const bits = d[p + 2 + g * 3] | d[p + 3 + g * 3] << 8 | d[p + 4 + g * 3] << 16; for (let i = 0; i < 8; i++) al.push(t[bits >> i * 3 & 7]); }
      p += 8;
    } else if (big) { for (let i = 0; i < 16; i++) al.push((d[p + (i >> 1)] >> (i & 1) * 4 & 15) * 17); p += 8; }
    const A = v.getUint16(p, true), B = v.getUint16(p + 2, true), a = c5(A), b = c5(B), four = A > B || big, t = [a, b, four ? mix(a, b, 2, 1, 3) : mix(a, b, 1, 1, 2), four ? mix(a, b, 1, 2, 3) : [0, 0, 0]], ix = u32(p + 4); p += 8;
    for (let i = 0; i < 16; i++) { const x = bx + (i & 3), y = by + (i >> 2); if (x >= w || y >= h) continue; const k = ix >>> i * 2 & 3, q = (y * w + x) * 4; o[q] = t[k][0]; o[q + 1] = t[k][1]; o[q + 2] = t[k][2]; o[q + 3] = big ? al[i] : !four && k === 3 ? 0 : 255; }
  }
  return { w, h, o };
}

const canvas = (w, h) => { const c = document.createElement('canvas'); c.width = Math.ceil(w); c.height = Math.ceil(h); return c; };
const url = async c => `url(${URL.createObjectURL(await new Promise(r => c.toBlob(r)))})`;

// .ozt direto; .ozd passa pela decifragem do WebAssembly.
export async function sheet({ m, load, withBytes }, file) {
  const { bytes } = await load('/assets/' + file); let im;
  if (/\.ozd$/i.test(file)) { const n = withBytes(bytes, (p, k) => m._poc_decrypt(p, k)); if (n < 0) throw new Error(file); const at = m._poc_plain(); im = dds(m.HEAPU8.slice(at, at + n)); }
  else im = tga(new Uint8Array(bytes, 4));
  const c = canvas(im.w, im.h); c.getContext('2d').putImageData(new ImageData(im.o, im.w, im.h), 0, 0);
  const at = (l, t, r, b) => [c, l, t, r - l, b - t];
  return {
    all: () => url(c),
    cut: (l, t, r, b) => { const o = canvas(r - l, b - t); o.getContext('2d').drawImage(...at(l, t, r, b), 0, 0, r - l, b - t); return url(o); },
    // Moldura de 9 pedaços iguais, na ordem do arquivo Flash (da esquerda para a direita, de cima para baixo).
    nine: (list, w, h) => {
      const o = canvas(w, h), g = o.getContext('2d'), s = list[0][2] - list[0][0], X = [[0, s], [s, w - 2 * s], [w - s, s]], Y = [[0, s], [s, h - 2 * s], [h - s, s]];
      list.forEach((r, i) => { const [x, dx] = X[i % 3], [y, dy] = Y[i / 3 | 0]; g.drawImage(...at(...r), x, y, dx, dy); }); return url(o);
    },
    three: (list, w) => {
      const o = canvas(w, list[0][3] - list[0][1]), g = o.getContext('2d'), s = list[0][2] - list[0][0];
      [[0, s], [s, w - 2 * s], [w - s, s]].forEach(([x, dx], i) => g.drawImage(...at(...list[i]), x, 0, dx, o.height)); return url(o);
    },
  };
}
