// Lê do unpacked_main.exe a música e o som de fundo de cada mapa: executa o trecho da rotina de cena (0x01663DF0 a 0x01665B85) para cada mapa, tipo de chão e área segura.
// Uso: node tools/sons.cjs   -> web/sons.json
const fs = require('fs'), path = require('path'), { Emu, pop, image, sections } = require('./emu.cjs');
const WORLD = 0x209a5cc, TILE = 0xb904234, HERO = 0xa857cd4, NAMES = 0x209a668, SCENE = 0xc280638, BODY = 0x3a000000, FAKE = 0x3b000000, TOP = 0x33000000, DATA = path.join(__dirname, '../../MuClient/Data');
const at = v => { for (const [s, z, f] of sections) if (v >= s && v < s + z) return v - s + f; return -1; }, w32 = v => image.readUInt32LE(at(v)), str = v => { const i = at(v); return i < 0 ? '' : image.toString('latin1', i, i + 120).split('\0')[0]; };
// Nome de cada som: o cliente registra número e arquivo em 0x007B1EEE. O último texto empilhado antes da chamada é o arquivo, e o último número, o som.
const sounds = new Map(); for (const [v, z, f] of sections) if (v < 0x1c00000) for (let i = f; i < f + z - 5; i++) if (image[i] === 0xe8 && v + i - f + 5 + image.readInt32LE(i + 1) === 0x7b1eee) {
  let name = '', n = -1; for (let k = Math.max(f, i - 70); k < i; k++) { if (image[k] === 0x68) { const a = image.readUInt32LE(k + 1), s = a > 0x1d00000 && a < 0x2000000 ? str(a) : ''; if (/\.(wav|ogg|mp3)$/i.test(s)) name = s; else if (a < 0x2000) n = a; if (s || a < 0x2000) k += 4; } else if (image[k] === 0x6a && k === i - 2) n = image[k + 1]; } if (name && n >= 0) sounds.set(n, name.replace(/\\/g, '/')); }
const music = i => str(w32(NAMES + i * 4)).replace(/\\/g, '/');
function scene(map, { tile = 0, safe = 0, x = 100, y = 100, wall = 0, rand = 0x3fff } = {}) {
  const e = new Emu(), H = e.hooks = {}, log = []; e.limit = 3e5;
  H[0xfcf655] = E => { log.push(['m', E.t, 1]); return 0; }; H[0xfcf5f3] = E => { log.push(['m', E.t, 0]); return 0; }; H[0x6854af] = pop(1, E => { E.t = E.arg(0); return E.r[1]; }); H[0x68aea3] = H[0x623430] = () => 0;
  H[0x7b2019] = E => { log.push(['s', E.arg(0), 1, E.arg(2) & 255]); return 0; }; H[0x7b20f9] = E => { log.push(['s', E.arg(0), 0]); return 0; }; H[0x1bd9cc1] = () => rand; H[0x172e1a6] = () => undefined; H[0x7b2f06] = H[0xe583d0] = () => 0; H[0x14d5a5c] = E => 0;
  for (const g of [0xfd4fe9, 0x1662747, 0x1662772, 0xb64ce6, 0x119c530, 0x119c55b, 0xbc32ea, 0x132ced3, 0x119c505, 0xb0be77]) H[g] = E => FAKE + E.arg(0) * 0x100;
  e.native = to => (to >= 0xaa0000 && to < 0xc40000) || (to >= 0x14a8600 && to < 0x14a8800) || to === 0x71c001 || to === 0x69c442; e.w32(WORLD, map); e.w32(TILE, tile); e.w32(HERO, BODY); e.w8(BODY + 4, safe); e.w32(BODY + 0x188, x); e.w32(BODY + 0x18c, y); e.w16(0xbc4fb98, wall); e.w32(SCENE, 100); e.w32(SCENE + 0x10000000 & 0, 0);
  e.r[4] = TOP - 0x4000; e.r[5] = TOP; e.w32(TOP, 0); e.w32(TOP + 4, 0xdead0); let err = ''; try { e.run(0x1663df0); } catch (x) { err = x.message.slice(0, 90); }
  const on = new Map(); for (const [k, v, go, loop] of log) { const key = k + v; if (go) on.set(key, k === 'm' ? { m: str(v).replace(/\\/g, '/') } : { s: v, loop }); else on.delete(key); } return { on: [...on.values()], err, seen: [...e.unknown.keys()], log };
}
module.exports = { scene, sounds, music };
// Estados de evento que o cliente troca à parte, com o endereço de onde foram lidos.
const STATES = {
  30: { cerco: 13 }, // 0x00B1A51C, com o byte do cerco ligado
  39: { luta: 24, pesadelo: 25 }, // 0x00C2594F
  45: { jogo: 30 }, 46: { jogo: 30 }, 47: { jogo: 30 }, 48: { jogo: 30 }, 49: { jogo: 30 }, 50: { jogo: 30 }, 98: { jogo: 30 }, 99: { jogo: 30 }, // 0x00B429EF
  58: { luta: 35 }, // 0x00C360DA
};
// Músicas de fundo que dependem de um objeto do evento, que aqui não existe: vale a que toca na entrada.
const FIXED = { 30: 12, 9: 50, 32: 50, 64: 37, 95: 47, 112: 'Data/Sound/Ferea/BGM/Feria_BGM.mp3' }; for (const n of [45, 46, 47, 48, 49, 50, 98, 99]) FIXED[n] = 29; for (const n of [65, 66, 67, 68]) FIXED[n] = 43; // 0x00B1A51C, 0x007514D4, 0x00B5263E, 0x00B50859, 0x00B72119, 0x00B429EF, 0x00BBF4C4
const lost = new Set(), real = f => { let d = DATA, out = []; for (const p of f.replace(/^data\//i, '').split('/')) { const n = fs.existsSync(d) && fs.readdirSync(d).find(x => x.toLowerCase() === p.toLowerCase()); if (!n) { lost.add(f); return null; } out.push(n); d = path.join(d, n); } return out.join('/'); };
const song = v => real(typeof v === 'number' ? music(v) : v);
if (require.main === module) {
  const out = {}, bad = []; for (let n = 0; n < 148; n++) {
    const pick = o => { const r = scene(n, o); if (r.err) bad.push(n + ' ' + r.err); const q = {}, m = r.on.filter(q => q.m).map(q => real(q.m)).filter(Boolean), s = r.on.filter(q => q.s !== undefined && q.loop).map(q => real(sounds.get(q.s) ?? '?' + q.s)).filter(Boolean); if (m.length) q.m = m.at(-1); if (s.length) q.s = [...new Set(s)]; return q; };
    const base = pick({}), b = JSON.stringify(base), e = { ...base }; if (FIXED[n] !== undefined) e.m = song(FIXED[n]); if (n === 30) e.s = [real(sounds.get(0x1e4))]; const alt = {}; // chave: s de área segura, t de tipo de chão, w de atributo da casa
    for (const safe of [0, 1]) for (let tile = 0; tile < 14; tile++) for (const wall of [100, 101].includes(n) ? [0, 0x800, 0x1000] : [0]) { const q = pick({ safe, tile, wall }), k = `${safe}|${tile}|${wall}`; if (JSON.stringify(q) !== b) alt[k] = q; } if (Object.keys(alt).length) e.alt = alt;
    if (n === 2) e.box = [205, 13, 214, 31, pick({ safe: 1, x: 208, y: 20 })]; // a igreja de Devias, 0x01665291
    if (STATES[n]) e.states = Object.fromEntries(Object.entries(STATES[n]).map(([k, v]) => [k, song(v)])); if (Object.keys(e).length) out[n] = e; }
  fs.writeFileSync(path.join(__dirname, '../web/sons.json'), '{\n' + Object.entries(out).map(([n, e]) => `"${n}":${JSON.stringify(e)}`).join(',\n') + '\n}\n');
  console.log(Object.keys(out).length, 'mapas com som;', Object.values(out).filter(e => e.m || e.alt).length, 'com música; falhas:', bad.length, 'arquivos ausentes:', [...lost].join(' ') || 'nenhum');
}
