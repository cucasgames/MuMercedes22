import fs from 'node:fs'; import path from 'node:path';
const CLIENT = path.resolve(import.meta.dirname, '../../MuClient');
// Número da imagem -> arquivo: cada carga no main.exe é push número, push nome.
export function bitmaps() {
  const b = fs.readFileSync(path.join(CLIENT, 'unpacked_main.exe')), pe = b.readUInt32LE(60), o = pe + 24 + b.readUInt16LE(pe + 20), S = Array.from({ length: b.readUInt16LE(pe + 6) }, (_, i) => [12, 16, 20].map(k => b.readUInt32LE(o + 40 * i + k))), out = new Map(), [, size, raw] = S[0];
  const name = v => { v -= 0x400000; const s = S.find(([a, z]) => v >= a && v < a + z); if (!s) return null; const k = v - s[0] + s[2]; let e = k; while (b[e] >= 32 && b[e] < 127 && e - k < 120) e++; const t = b.toString('latin1', k, e); return b[e] === 0 && /\.(jpg|tga|bmp)$/i.test(t) ? t.replace(/\\/g, '/') : null; };
  for (let i = raw; i < raw + size - 30; i++) { if (b[i] !== 0x68) continue; const n = b.readUInt32LE(i + 1); if (n < 32000 || n > 36000) continue; for (let j = i + 5; j < i + 24; j++) { const t = b[j] === 0x68 && name(b.readUInt32LE(j + 1)); if (t) { if (!out.has(n)) out.set(n, t); break; } } } return out;
}
