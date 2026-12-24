// Selo animado sobre a cabeça: VIP e guilda dona do castelo. Imagens de Data/Custom/Interface; medidas de CustomRank.cpp e RankBar.cpp da IGC.dll.
import { tga } from './images.js';
const FRAMES = 12, STEP = 100, CW = 180, CH = 60, W = 95, H = 30, LEFT = 50, LIFT = 40; // telas virtuais de 640 × 480
export function ranks({ cli, S }) {
  const c = Object.assign(document.createElement('canvas'), { id: 'selos', hidden: true }), g = c.getContext('2d'), who = new Map(), art = new Map(); c.style.cssText = 'position:fixed;inset:0;pointer-events:none'; document.getElementById('jogo').before(c); let dirty = false;
  const image = n => { if (!art.has(n)) { art.set(n, null); cli.load(`/assets/Custom/Interface/${n}.ozt`).then(r => { const t = tga(new Uint8Array(r.bytes, 4)), im = new OffscreenCanvas(t.w, t.h); im.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(t.o), t.w, t.h), 0, 0); art.set(n, im); }).catch(() => {}); } return art.get(n); };
  // Quadros 0 a 4 na primeira linha, 5 a 9 na segunda, 10 e 11 na terceira.
  function tick() {
    if (!who.size) { if (!c.hidden) c.hidden = true; return; } c.hidden = false; if (c.width !== S.w || c.height !== S.h) { c.width = S.w; c.height = S.h; } else if (dirty) g.clearRect(0, 0, c.width, c.height); dirty = false;
    const m = cli.m, f = Math.floor(performance.now() / STEP) % FRAMES, u = f % 5, v = f / 5 | 0, k = S.h / 480; /* ESTIMADO: a mesma escala nos dois sentidos, para o selo não esticar em tela larga */ let p = m._poc_heads() >> 3; const n = m.HEAPF64[p++];
    for (let i = 0; i < n; i++, p += 4) { const [id, x, y, up] = m.HEAPF64.subarray(p, p + 4), name = who.get(id), im = name && image(name); if (!im) continue; g.drawImage(im, u * CW, v * CH, CW, CH, Math.round(x * S.w - LEFT * k), Math.round(y * S.h - (LIFT + up) * k), W * k, H * k); dirty = true; }
  }
  return { tick, packet(d) { if (d.k === 'mark') { if (d.crest) who.set(d.id, d.crest); else who.delete(d.id); } return false; }, external: () => false, close() {}, hide() { who.clear(); c.hidden = true; }, who };
}
