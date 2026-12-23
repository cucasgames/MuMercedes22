// Algumas imagens de efeito têm o mesmo número e arquivos diferentes conforme o mapa (nuvem, areia, fumaça, queda d'água).
// Pergunta ao carregador do cliente (0x01649DA8) qual vale em cada um; nos mapas com classe própria, olha as cargas (0x0166DA33) feitas pelas rotinas da classe.
const { image, sections } = require('../emu.cjs'), { looker, CLASS } = require('../objetos.cjs'), { Palco, images, sizes, pop } = require('./palco.cjs');
const at = v => { for (const [a, z, f] of sections) if (v >= a && v < a + z) return v - a + f; return -1; }, text = v => { let i = at(v), s = ''; if (i < 0) return ''; while (image[i] >= 32 && image[i] < 127 && s.length < 60) s += String.fromCharCode(image[i++]); return image[i] === 0 ? s : ''; };
const clean = s => s.replace(/^Data\\/i, '').replace(/\\/g, '/'), IDS = new Set([0x7f89, 0x7f21, 0x7f22, 0x829a, 0x8021, 0x8004, 0x8341, 0x8342, 0x8025]), PLAIN = [[0x7f89, 'Effect/clouds.jpg'], [0x7f21, 'Effect/Map_Smoke1.jpg'], [0x7f22, 'Effect/Map_Smoke2.tga'], [0x8021, 'Effect/Impack03.jpg'], [0x8004, 'Effect/Chrome03.jpg']], known = new Map();
let sites; // cargas soltas no código: endereço, número e arquivo
function scan() { sites = []; for (const [v, z, f] of sections) if (v < 0x1c00000) for (let i = f; i < f + z - 12; i++) if (image[i] === 0x68 && image[i + 5] === 0x68 && IDS.has(image.readUInt32LE(i + 1))) { const n = text(image.readUInt32LE(i + 6)); if (/\.(jpg|tga)$/i.test(n)) sites.push([v + i - f, image.readUInt32LE(i + 1), clean(n)]); } }
function filesOf(map) {
  if (known.has(map)) return known.get(map); const out = new Map(PLAIN), p = new Palco({ skill: 0 }), e = p.e, H = e.hooks; looker(e, H, map); e.limit = 2e7;
  H[0x166da33] = pop(0, E => { const id = E.arg(1); if (IDS.has(id)) out.set(id, clean(text(E.arg(0)))); return 1; }); for (const a of [0x16302a6, 0x162fc32, 0x7b2019]) H[a] = pop(0, () => 1);
  const was = e.native; e.native = (a, n) => !(a >= 0x7b0000 && a < 0x7c0000) && !(a >= 0xc3c000 && a < 0xc43000) && was(a, n); e.w32(0x209a5cc, map); try { p.call(0x1649da8, []); } catch { /* o que veio até aqui vale */ }
  if (CLASS[map]) { if (!sites) scan(); const fns = []; for (let i = at(CLASS[map]), k = 0; k < 60; k++, i += 4) { const v = image.readUInt32LE(i); if (v < 0x401000 || v > 0x1c00000) break; if (v > 0xad0000 && v < 0xc40000) fns.push(v); } for (const [a, id, n] of sites) if (fns.some(v => { if (a < v || a - v > 0x6000) return false; for (let i = at(v) + 3; i < at(a); i++) if (image[i] === 0x55 && image[i + 1] === 0x8b && image[i + 2] === 0xec) return false; return true; })) out.set(id, n); }
  known.set(map, out); return out;
}
const use = map => { for (const [id, n] of filesOf(map)) images.set(id, n); sizes.clear(); };
module.exports = { filesOf, use };
if (require.main === module) for (let m = 0; m < 150; m++) { const l = [...filesOf(m)].filter(([id, n]) => (new Map(PLAIN)).get(id) !== n); if (l.length) console.log(m, l.map(([i, n]) => i.toString(16) + '=' + n).join(' ')); }
