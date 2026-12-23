// Que ação o cliente mostra quando um monstro usa uma magia: Local/monsterskill.bmd diz quais magias cada monstro tem; as rotinas de cada mapa, lidas pelo pacote 0x69 (0x0102E876, número em personagem+0x3E), escolhem a ação.
// Grava web/golpes.json: { monstro: { magia: [ação, quadros por segundo] } }. Uso: node tools/magias-monstros.cjs
const fs = require('fs'), path = require('path'), { Emu, image } = require('./emu.cjs'); const ROOT = path.resolve(__dirname, '..');
const raw = JSON.parse(fs.readFileSync(path.join(ROOT, 'dist/monstros-bruto.json'))), model = new Map(Object.entries(raw).map(([k, r]) => [+k.split('@')[0], r.t])), pace = new Map(Object.entries(raw).map(([k, r]) => [+k.split('@')[0], r.speed ?? {}]));
const b = fs.readFileSync(path.join(ROOT, '../MuClient/Data/Local/monsterskill.bmd')), KEY = [0xfc, 0xcf, 0xab], skills = new Map();
for (let o = 4; o + 48 <= b.length; o += 48) { const r = Buffer.from(b.subarray(o, o + 48)); for (let j = 0; j < 48; j++) r[j] ^= KEY[j % 3]; skills.set(r.readInt32LE(0), [...new Set(Array.from({ length: 10 }, (_, i) => r.readInt32LE(4 + 4 * i)).filter(v => v > 0))]); }
const FNS = (process.env.FNS ?? '7e7336 adcefc addc24 adfe22 ae00ce ae15d9 ae1856 ae330b ae3588 aec17d af50a2 b36983 b36fac b37473 b4ff60 b5a959 b62e08 b630c5 b69286 b6f452 b7a5c4 b7aa6e ba0ff2 bab5bf bb8cc4 bb9c69 bc893f bc8b81 bcf020 bdabc8 be0a35 bf4de8 bfc785 c01589 c09cb7 c0e725 c357e2 c3867b').split(' ').map(x => parseInt(x, 16));
const SET = 0x107ea61, C = 0x9000000, O = C + 0x325c, out = {}, errors = new Map();
function act(fn, n, skill) {
  const e = new Emu(); let got = null; e.limit = 4000; const known = { [SET]: E => { got ??= E.arg(1); return 0; } };
  e.hooks = new Proxy(known, { get: (t, k) => t[k] ?? (/^\d+$/.test(String(k)) ? +k < 0x401000 ? () => 0 : () => 1 : undefined), has: () => true });
  e.w32(C + 0x14e, n); e.w32(C + 0x3e, skill & 0xffff); e.w8(C + 0x14, 0); e.w32(O + 0x5c, model.get(n) ?? 0); try { e.run(fn, [C, O, 0], 0x9800000); } catch (x) { if (got === null) { errors.set(fn.toString(16) + ' ' + x.message.slice(0, 60), (errors.get(fn.toString(16) + ' ' + x.message.slice(0, 60)) ?? 0) + 1); return null; } } return got;
}
const where = {}; for (const [n, l] of skills) for (const fn of FNS) { const base = act(fn, n, 65535); for (const s of l) { const a = act(fn, n, s); if (a !== null && (a !== base || l.some(q => act(fn, n, q) !== base))) { (out[n] ??= {})[s] ??= [a, +((pace.get(n)?.[a] ?? pace.get(n)?.[3] ?? .33) * 25).toFixed(3)]; (where[fn.toString(16)] ??= new Set()).add(n); } } }
void image; if (process.argv[2] !== 'ver') fs.writeFileSync(path.join(ROOT, 'web/golpes.json'), JSON.stringify(out)); console.log(Object.keys(out).length, 'monstros de', skills.size); for (const [f, s] of Object.entries(where)) console.log(f, [...s].join()); for (const [k, v] of errors) console.log('erro', k, v); console.log(JSON.stringify(out)); console.log('sem:', [...skills.keys()].filter(n => !out[n]).join());
