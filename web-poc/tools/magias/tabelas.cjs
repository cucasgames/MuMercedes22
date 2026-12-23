// Lê do unpacked_main.exe os nomes de modelos, imagens e sons por número, executando os carregadores do próprio programa.
const fs = require('fs'), path = require('path'), { Emu } = require('../emu.cjs');
const EXE = path.join(__dirname, '../../../MuClient/unpacked_main.exe'), b = fs.readFileSync(EXE), pe = b.readUInt32LE(60), at0 = pe + 24 + b.readUInt16LE(pe + 20), S = [];
for (let i = 0; i < b.readUInt16LE(pe + 6); i++) { const s = at0 + i * 40; S.push([0x400000 + b.readUInt32LE(s + 12), b.readUInt32LE(s + 16), b.readUInt32LE(s + 20)]); }
const va = f => { for (const [a, z, r] of S) if (f >= r && f < r + z) return a + f - r; return 0; }, at = v => { for (const [a, z, r] of S) if (v >= a && v < a + z) return v - a + r; return -1; };
const calls = t => { const r = []; for (let i = 0x400; i < 0x1951000; i++) if ((b[i] === 0xe8 || b[i] === 0xe9) && va(i) + 5 + b.readInt32LE(i + 1) === t) r.push(va(i)); return r; };
const fn = a => { let f = at(a); while (f > 0 && !(b[f] === 0x55 && b[f + 1] === 0x8b && b[f + 2] === 0xec && (b[f - 1] === 0xcc || b[f - 1] === 0xc3 || b[f - 3] === 0xc2 || b[f - 1] === 0x90 || b[f - 1] === 0))) f--; return va(f); };
const text = v => { const f = at(v); if (f < 0) return ''; let e = f; while (b[e] >= 32 && b[e] < 127 && e - f < 90) e++; return b.toString('latin1', f, e); };
const MODEL = 0x16302a6, MODELTEX = 0x162fc32, TEXTURE = 0x166da33, SOUND = 0x7b1eee;
module.exports = () => {
  const cache = path.join(__dirname, '../../dist/tabelas.json'); if (fs.existsSync(cache)) { const j = JSON.parse(fs.readFileSync(cache)); return { models: new Map(j.models), images: new Map(j.images), sounds: new Map(j.sounds) }; }
  const models = new Map(), images = new Map(), sounds = new Map(), first = new Set(calls(MODEL).map(fn));
  const go = (f, limit) => {
    const e = new Emu(); e.limit = limit; const str = a => { let s = ''; for (let c; c = e.r8(a++);) s += String.fromCharCode(c); return s; }, H = e.hooks;
    H[MODEL] = E => { const [t, d, n, i] = [0, 1, 2, 3].map(k => E.arg(k)); if (!models.has(t)) models.set(t, (str(d) + str(n) + (i < 0 ? '' : i < 10 ? '0' + i : i)).replace(/^Data\\/i, '').replace(/\\/g, '/')); return 0; };
    H[0x69e4d2] = E => { let k = 2; const s = str(E.arg(1)).replace(/%(0?)(\d*)([dis])/g, (_, z, w, c) => { const v = E.arg(k++); return (c === 's' ? str(v) : String(v | 0)).padStart(+w || 0, z || ' '); }); for (let i = 0; i <= s.length; i++) E.w8(E.arg(0) + i, s.charCodeAt(i) || 0); return s.length; }; // sprintf dos nomes numerados
    H[MODELTEX] = () => 0; H[0x172e900] = E => { E.r[4] -= E.r[0]; }; H[TEXTURE] = E => { const x = E.arg(0), y = E.arg(1), [id, s] = x > 0x100000 ? [y, x] : [x, y]; if (s > 0x400000 && !images.has(id)) images.set(id, str(s).replace(/\\/g, '/')); return 1; };
    try { e.run(f, [0, 0, 0, 0]); } catch { /* o carregador para em algo da tela; o que já leu vale */ }
  };
  for (const f of first) go(f, 3e6); for (const f of new Set(calls(TEXTURE).map(fn))) if (!first.has(f)) go(f, 1e6);
  for (const c of calls(SOUND)) { const f = at(c), id = b[f - 2] === 0x6a ? b[f - 1] : b[f - 5] === 0x68 ? b.readUInt32LE(f - 4) : -1; let s = ''; for (let i = f; i > f - 160 && !s; i--) if (b[i] === 0x68) { const t = text(b.readUInt32LE(i + 1)); if (/\.wav$/i.test(t)) s = t; } if (id >= 0 && s && !sounds.has(id)) sounds.set(id, s.replace(/\\/g, '/').replace(/^Data\//i, '')); }
  fs.writeFileSync(cache, JSON.stringify({ models: [...models], images: [...images], sounds: [...sounds] })); return { models, images, sounds };
};
if (require.main === module) { const t = module.exports(); console.log('modelos', t.models.size, 'imagens', t.images.size, 'sons', t.sounds.size); }
