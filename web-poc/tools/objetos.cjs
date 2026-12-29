// Lê do unpacked_main.exe como o cliente cria, move e desenha cada objeto dos cenários: malha escondida, malhas somadas como luz, transparência, velocidade.
// Executa CreateObject (0x014DAD70), MoveObject (0x0160DAD7) e o desenho (0x015FB0AA) para cada tipo que existe nos .obj. Uso: node tools/objetos.cjs [mapa]  -> web/objetos.json
const fs = require('fs'), path = require('path'), { fork } = require('child_process'), { Emu, pop, image, sections } = require('./emu.cjs');
const DATA = path.join(__dirname, '../../MuClient/Data/'), WORLD = 0x209a5cc, CLOCK = 0x7488a10, INIT = 0x36000000, OBJ = 0x37000000, MODEL = 0x38000000, FAR = 0x39000000;
// Quantas vezes cada rotina é chamada no programa: as do motor são chamadas de muitos lugares, as de um mapa, de poucos.
const uses = new Map(); for (const [v, z, f] of sections) if (v < 0x1c00000) for (let i = f; i < f + z - 5; i++) if (image[i] === 0xe8) { const t = v + i - f + 5 + image.readInt32LE(i + 1); if (t > 0x401000 && t < 0x1d50000) uses.set(t, (uses.get(t) || 0) + 1); }
const body = a => { let n = 0; const at = v => { for (const [s, z, f] of sections) if (v >= s && v < s + z) return v - s + f; return -1; }; for (let i = at(a); n < 160; i++, n++) if (image[i] === 0xc3 && image[i - 1] === 0x5d || image[i] === 0xc9 && image[i + 1] === 0xc3) return n; return n; };
const key = Buffer.from([0xd1, 0x73, 0x52, 0xf6, 0xd2, 0x9a, 0xcb, 0x27, 0x3e, 0xaf, 0x59, 0x31, 0x37, 0xb3, 0xe7, 0xa2]);
function placed(folder) { const f = path.join(DATA, `World${folder}/EncTerrain${folder}.obj`); if (!fs.existsSync(f)) return []; const s = fs.readFileSync(f), d = Buffer.alloc(s.length); let k = 0x5e; for (let i = 0; i < s.length; i++) { d[i] = (s[i] ^ key[i & 15]) - k & 255; k = s[i] + 0x3d & 255; } const n = d.readUInt16LE(2); if (!n) return []; const z = (d.length - 4) / n; return Array.from({ length: n }, (_, i) => { const p = 4 + i * z; return { type: d.readInt16LE(p), pos: [2, 6, 10].map(k => d.readFloatLE(p + k)), yaw: d.readFloatLE(p + 22), scale: d.readFloatLE(p + 26), off: z === 46 && d[p + 45] }; }).filter(o => o.type >= 0); }
const types = folder => [...new Set(placed(folder).map(o => o.type))].sort((a, b) => a - b);
const meshes = (folder, t) => { try { const b = fs.readFileSync(path.join(DATA, `Object${folder}/Object${String(t + 1).padStart(2, '0')}.bmd`)); return b.length; } catch { return 0; } };
// Classe de cada mapa novo (RTTI .?AVCGM...), registradas em 0x00C3C2F3. Os mapas de 0 a 56 usam rotinas soltas, que perguntam sozinhas se o mapa é o delas.
const at = v => { for (const [s, z, f] of sections) if (v >= s && v < s + z) return v - s + f; return -1; }, w32 = v => image.readUInt32LE(at(v));
const CLASS = { 57: 0x1d8561c, 58: 0x1d8561c, 62: 0x1d8300c, 63: 0x1d85284, 64: 0x1d7f2fc, 69: 0x1d7f47c, 70: 0x1d7f62c, 71: 0x1d7f6e0, 72: 0x1d7f8d8, 79: 0x1d83f54, 80: 0x1d8110c, 81: 0x1d8110c, 82: 0x1d821fc, 91: 0x1d7c694, 92: 0x1d7d8bc, 93: 0x1d7eaa4, 94: 0x1d81f34, 95: 0x1d7f228, 96: 0x1d7d8bc, 100: 0x1d84060, 101: 0x1d7d8bc, 110: 0x1d8201c, 111: 0x1d7d8bc, 112: 0x1d7fd88, 113: 0x1d82350, 114: 0x1d81cc8, 115: 0x1d81e9c, 116: 0x1d82c24, 117: 0x1d82cec, 118: 0x1d82db4, 119: 0x1d82e84, 120: 0x1d82f64, 121: 0x1d7bebc, 122: 0x1d83cb0, 123: 0x1d81c24, 124: 0x1d81c24, 125: 0x1d81c24, 126: 0x1d81c24, 127: 0x1d81c24, 128: 0x1d7bfe0, 129: 0x1d7c0dc, 130: 0x1d7c20c, 131: 0x1d83118, 132: 0x1d806ac, 133: 0x1d7da08, 134: 0x1d7e070, 135: 0x1d82b5c, 136: 0x1d7e4a0, 137: 0x1d80abc, 138: 0x1d807cc, 139: 0x1d7e9d0, 140: 0x1d7e5e0, 141: 0x1d83950, 142: 0x1d83ebc, 143: 0x1d80fe8, 144: 0x1d832ec, 145: 0x1d7cb44, 146: 0x1d828d4, 147: 0x1d7d5e4 }, CURSED = 0x1d7f0a8,
  // Marcas de área do Doppelganger (caixas que ninguém deve ver). Nos mapas 65 a 68 o cliente atual não tem mais o código que as esconde: uso a mesma regra que ele aplica no 82 (0x00BBAB28). Decisão nossa.
  MARKS = { 65: [70, 99, 101], 66: [3, 6, 47, 48], 67: [47, 48], 68: [47, 48] }, OLD = [0x1d58560, 0x1d58584, 0x1d586e4, 0x1d58998], FAKE = 0x3b000000;
const ask = (list, slot, args) => pop(args, E => { const a = Array.from({ length: args }, (_, i) => E.arg(i)), keep = E.r.slice(); let r = 0; for (const v of list) { r = E.run(w32(v + slot), a, FAKE) & 255; E.r.set(keep); if (r) break; } return r; });
// Rotina curta que compara o mapa atual com números ("estou no mapa tal?"): sempre executada, por mais usada que seja.
const asked = new Map(), asksMap = to => { if (!asked.has(to)) { const i = at(to), n = body(to); let r = false; if (i >= 0 && n < 160) for (let k = i; k < i + n && !r; k++) r = image.readUInt32LE(k) === WORLD; asked.set(to, r); } return asked.get(to); };
// Desenhos especiais: tabela tipo -> rotina em 0x020CD768, montada em 0x0075A101 (push rotina, push tipo, call 0x0075A1D2) e consultada em 0x015FB342 antes do desenho comum.
const SPECIAL = new Map(); for (let v = 0x754e50; v < 0x75a1c2; v++) { const i = at(v); if (image[i] !== 0xe8 || (v + 5 + image.readInt32LE(i + 1)) >>> 0 !== 0x75a1d2) continue; const near = image[i - 2] === 0x6a, t = near ? image[i - 1] : image.readUInt32LE(i - 4); SPECIAL.set(t, image.readUInt32LE(near ? i - 6 : i - 9)); }
const COUNT = 40, TIMES = Array.from({ length: 16 }, (_, i) => 1000 + i * 250); // malhas de faz de conta; quatro segundos amostrados
// a mesma preparação de look, para quem executa os objetos noutro emulador (tools/magias/cenario.cjs)
const own = to => { const n = uses.get(to) || 0; return (to >= 0x6a0000 && to < 0xc40000 && (n <= 30 || body(to) < 60)) || (to >= 0x14d0000 && to < 0x1660000 && n <= 12); };
function looker(e, H, map) {
  const thing = v => { if (!v) return 0; const p = FAKE + (v & 0xffff) * 16; e.w32(p, v); return p; }; H[0x698dd5] = H[0xbc32ea] = H[0x119c505] = E => thing(CLASS[E.arg(0)]); H[0xb42962] = () => thing(CURSED); H[0x69c442] = 'run'; H[0x107e304] = () => 0;
  for (const [slot, n, via] of [[0x2c, 1, 0xc3a43e], [0x30, 1, 0xc3a59e], [0x34, 2, 0xc3a73f], [0x38, 3, 0xc3a890], [0x3c, 3, 0xc3aa00]]) H[via] = CLASS[map] ? ask([CLASS[map]], slot, n) : pop(n, () => 0);
  H[0x7e53e8] = ask(OLD, 0x18, 3); H[0x7e543f] = ask(OLD, 0x1c, 3); H[0x7e5394] = ask(OLD, 0x14, 2); const was = e.native; e.native = (to, nx) => asksMap(to) || was(to, nx) || to !== 0xb37b61 && own(to);
}
// watch: devolve o que o objeto cria (partículas, efeitos, brilhos), com sorteio de verdade, em vez das regras de desenho.
function stage(map, type, siege = 0, watch = 0, count = COUNT) { // siege: o cliente troca os destroços do castelo quando o cerco começa (byte 0x02278777, lido em 0x00B184F8)
  const e = new Emu(), H = e.hooks = {}, draws = [], made = [], tone = E => [0, 4, 8].map(i => +E.rf(MODEL + 0x54 + i).toFixed(3)); let time = 1000;
  H[0x6a39a3] = () => 0x3f000000; H[0xc425fd] = H[0xc427ae] = H[0xc4277d] = pop(1, () => MODEL); H[0x172daad] = () => OBJ; H[0x106c76c] = E => E.r[1]; H[0x106cb71] = 'run'; H[0x10639d5] = E => E.r[1]; H[0x106d495] = pop(1, () => 0);
  H[0x69c442] = 'run'; // "é o mapa do castelo?", que recebe o mapa por parâmetro
  H[0xa6c87e] = H[0xa6c8a6] = 'run'; H[0x1bd9cc1] = watch ? (s => () => (s = Math.imul(s, 214013) + 2531011 >>> 0) >>> 16 & 0x7fff)(7) : () => 0x2000; H[0x172e900] = E => { E.r[4] -= E.r[0]; return E.r[0]; }; H[0x172e1a6] = () => undefined; H[0x172daf4] = () => 0;
  H[0x6a3ad9] = pop(8, E => { draws.push(['body', E.arg(0), E.fa(1), E.arg(2), E.fa(3), E.fa(4), E.fa(5), E.arg(6), E.arg(7), E.r8(MODEL + 0x94), tone(E)]); return 0; });
  H[0x6a3b34] = pop(8, E => { draws.push([E.arg(0), E.arg(1), E.fa(2), E.arg(3), E.fa(4), E.fa(5), E.fa(6), E.arg(7), E.r8(MODEL + 0x94), tone(E)]); return 0; });
  for (const a of [0x14915c7, 0x14ccb85, 0x148e133, 0x11a46c8, 0x1413272, 0x130ad32, 0x130c30d, 0x15f98a1, 0x15f93cf, 0x1083dbc]) H[a] = E => { made.push(a.toString(16) + (a === 0x148e133 || a === 0x11a46c8 ? `:${E.arg(0)}/${E.arg(4)}` : a === 0x1413272 || a === 0x14915c7 ? ':' + E.arg(0) : '')); return a === 0x1083dbc ? 1 : 0; }; H[0x1083dbc] = Object.assign(H[0x1083dbc], { pop: undefined }); delete H[0x1083dbc];
  H[0x107e304] = () => 0; H[0x75b093] = pop(2, E => E.arg(0)); H[0x75b0bd] = pop(1, E => E.arg(0)); H[0x1616410] = pop(1, () => +SPECIAL.has(type)); H[0x75ab61] = pop(1, E => { E.w32(FAKE, SPECIAL.get(type)); return FAKE; }); const thing = v => { if (!v) return 0; const p = FAKE + (v & 0xffff) * 16; E0.w32(p, v); return p; }, E0 = e; H[0x698dd5] = H[0xbc32ea] = H[0x119c505] = E => thing(CLASS[E.arg(0)]); H[0xb42962] = () => thing(CURSED);
  for (const [slot, n, via] of [[0x2c, 1, 0xc3a43e], [0x30, 1, 0xc3a59e], [0x34, 2, 0xc3a73f], [0x38, 3, 0xc3a890], [0x3c, 3, 0xc3aa00]]) H[via] = CLASS[map] ? ask([CLASS[map]], slot, n) : pop(n, () => 0);
  H[0x7e53e8] = ask(OLD, 0x18, 3); H[0x7e543f] = ask(OLD, 0x1c, 3); H[0x7e5394] = ask(OLD, 0x14, 2);
  e.native = to => { return asksMap(to) || own(to); };
  e.w32(WORLD, map); e.w8(0x2278777, siege); e.w32(0xb904220, 0); e.limit = 2e5; e.wf(0x7488a10, time); e.w16(MODEL + 0x24, count); e.w16(MODEL + 0x26, count); e.w16(MODEL + 0x28, 1); e.w8(MODEL + 0x94, map === 8 && [11, 12, 13, 73, 75, 79].includes(type) ? 0 : 255); /* marcadas na carga do Tarkan: 0x01653C35 */
  return { e, H, draws, made };
}
function look(map, type, seen, siege = 0, watch = 0) {
  const { e, draws, made } = stage(map, type, siege, watch);
  for (let i = 0; i < 0x40; i += 4) e.w32(INIT + i, 0); e.w16(INIT, type); for (const i of [4, 8]) e.wf(INIT + i, 1000); e.wf(INIT + 0x28, 1); e.w8(INIT + 0x2d, 1); e.w8(INIT + 0x2e, 1);
  e.run(0x14dad70, [INIT]); const o = OBJ, st = () => ({ hide: e.r32(o + 0x68), blend: e.r32(o + 0x74), lum: +e.rf(o + 0xa8).toFixed(3), u: +e.rf(o + 0xac).toFixed(4), v: +e.rf(o + 0xb0).toFixed(4), speed: +e.rf(o + 0xbc).toFixed(4), z: +e.rf(o + 0x158 + 8).toFixed(2) });
  if (watch) { for (const t of TIMES) { e.wf(CLOCK, t); for (const [f, a] of [[0x160dad7, [o]], [0x15fb0aa, [o, 0, 0, 0, -1, -1]], [0x14d8e52, [o, 0, 0]], [0x1607c79, [o]]]) { e.w8(o, 1); e.run(f, a); } } return made; }
  const born = st(), frames = []; for (const t of TIMES) { e.wf(CLOCK, t); e.w8(o, 1); e.run(0x160dad7, [o]); draws.length = 0; e.w8(o, 1); e.run(0x15fb0aa, [o, 0, 0, 0, -1, -1]); e.run(0x14d8e52, [o, 0, 0]); frames.push({ ...st(), draws: draws.slice() }); }
  for (const [k, v] of e.unknown) seen.set(k, (seen.get(k) || 0) + v);
  return rule(born, frames); }
// Resume o que foi pedido em cada instante. Por malha: [modo, brilhos, deslize U, deslize V por segundo, opacidade]; modo 1 comum, 2 somada com a luz do lugar vezes o brilho, 4 somada com a luz do vértice; somam-se. '*' vale para as demais.
// A textura só desliza na malha de luz e na que o modelo marca em +0x94 (0x010888E0); o sinal S no nome da imagem faria o mesmo, mas nenhuma das que recebem deslize o tem. Desenhada com o corpo, a malha cuja imagem tem _R vira a própria malha de luz (0x0108ABAE): o deslize dela vai no 6º e no 7º número.
// Reflexos de cromo (4, 0x200 a 0x1000), sombras (0x80) e ondas (0x20000 e 0x800000) por cima da malha não são reproduzidos.
function rule(born, frames) {
  const read = f => { const m = new Map();
    for (const [who, flag, a, blend, lum, U, V, hide, stream] of f.draws) for (const i of who === 'body' ? Array.from({ length: COUNT }, (_, i) => i).filter(i => i !== hide) : [who]) {
      const flows = blend === i || stream === i, u = flows ? U : 0, v = flows ? V : 0, ru = who === 'body' && !flows ? U : 0, rv = who === 'body' && !flows ? V : 0, add = blend === i || blend === -2 ? 2 : flag & 0x40 ? 4 : 0, q = m.get(i); if (flag & 0x80 || (q && flag & (0x4 | 0x1e00 | 0x20000 | 0x800000))) continue;
      m.set(i, !q ? { mode: add || 1, lum: add === 2 ? lum : 1, u, v, a, ru, rv } : add ? { mode: q.mode | add, lum: add === 2 ? lum : q.lum, u, v, a: q.a, ru: q.ru, rv: q.rv } : { ...q, mode: q.mode | 1 }); }
    return m; };
  const s = frames.map(read), all = new Map(), rate = l => { let r = []; for (let k = 1; k < l.length; k++) { let d = l[k] - l[k - 1]; if (Math.abs(d) > .5) d -= Math.sign(d); r.push(d); } r.sort((a, b) => a - b); const m = r[r.length >> 1] * 4; return Math.abs(m) < 1e-4 ? 0 : +m.toFixed(4); };
  for (let i = 0; i < COUNT; i++) { const l = s.map(m => m.get(i)); if (!l.some(Boolean)) { all.set(i, 0); continue; } const q = l.find(Boolean), lum = l.map(x => x ? +x.lum.toFixed(3) : 0); all.set(i, [q.mode, new Set(lum).size > 1 ? lum : lum[0], rate(l.map(x => x?.u ?? 0)), rate(l.map(x => x?.v ?? 0)), +q.a.toFixed(3), ...(R => R[0] || R[1] ? R : [])([rate(l.map(x => x?.ru ?? 0)), rate(l.map(x => x?.rv ?? 0))])]); }
  const n = new Map(); for (const v of all.values()) { const k = JSON.stringify(v); n.set(k, (n.get(k) || 0) + 1); } const base = [...n].sort((a, b) => b[1] - a[1])[0][0], out = {}; if (born.speed !== .16) out.speed = born.speed; if (base !== '[1,1,0,0,1]') out['*'] = JSON.parse(base); for (const [i, v] of all) if (JSON.stringify(v) !== base) out[i] = v; return out;
}
// O cliente só registra a classe do Doppelganger no 82 (0x00C3C486), mas ela mesma diz valer de 82 a 90 (0x00BBF57D) e os nove usam o mesmo cenário.
for (let n = 83; n <= 90; n++) CLASS[n] = CLASS[82];
const work = list => { const out = {}, seen = new Map(); for (const [m, f] of list) for (const t of types(f)) { try { (out[m] ??= {})[t] = MARKS[m]?.includes(t) ? { '*': 0 } : look(m, t, seen); if (m === 30) (out.cerco ??= {})[t] = look(m, t, seen, 1); } catch (x) { (out[m] ??= {})[t] = { erro: x.message.slice(0, 160) }; } } return { out, seen: [...seen] }; };
module.exports = { stage, SPECIAL, OBJ, MODEL, CLOCK, looker, look, types, placed, work, ask, CLASS };
if (require.main === module && process.argv[2]) console.log(JSON.stringify(work([[+process.argv[2], +(process.argv[3] ?? +process.argv[2] + 1)]]).out, null, 0).replace(/"(\d+)":\{/g, '\n$1 {'));
if (process.send && require.main === module) process.on('message', l => { process.send(work(l)); process.disconnect(); });
else if (require.main === module && !process.argv[2]) (async () => {
  const { loadMaps } = await import('../server/maps.mjs'), { grassOf, worldOf } = await import('../web/pastas.js'), M = loadMaps(path.join(__dirname, '../../MuServer/Data'), DATA, []); // cada mapa por si: os que dividem a pasta têm os mesmos objetos, mas podem ter regras diferentes
  const all = [...new Set([...M.files.keys(), 93, 94])].sort((a, b) => a - b).map(n => [n, worldOf(n)]), N = 6, out = {}, seen = new Map();
  await Promise.all(Array.from({ length: N }, (_, i) => new Promise((ok, no) => { const c = fork(__filename); c.on('message', r => { Object.assign(out, r.out); for (const [k, v] of r.seen) seen.set(k, (seen.get(k) || 0) + v); ok(); }); c.on('error', no); c.send(all.filter((_, k) => k % N === i)); })));
  const web = {}, bad = []; for (const [n, f] of all) for (const [t, r] of Object.entries(out[n] ?? {})) if (r.erro) bad.push(n + ':' + t + ' ' + r.erro); else if (Object.keys(r).length) (web[n] ??= {})[t] = r; // o que é comum não entra
  for (const n of [92, 96]) web[n] = web[n - 1]; // a classe da Arca só cuida dos obeliscos e repassa o resto à classe do mapa anterior (0x00B089D1, campo +1C posto em 0x00B07D9F)
  web.cerco = Object.fromEntries(Object.entries(out.cerco).filter(([, r]) => Object.keys(r).length));
  const first = new Map(); for (const [n] of all) if (web[n]) { const k = JSON.stringify(web[n]); first.has(k) ? web[n] = first.get(k) : first.set(k, n); }
  web.capim = [...new Set(all.flatMap(([n]) => grassOf(n).map(g => g.file)))].filter(f => fs.existsSync(path.join(DATA, f))).map(f => f.toLowerCase()); // imagens de capim que existem
  fs.writeFileSync(path.join(__dirname, '../web/objetos.json'), JSON.stringify(web)); fs.writeFileSync(path.join(__dirname, '../dist/objetos-vistas.json'), JSON.stringify([...seen])); console.log('falhas:', bad.join('; ') || 'nenhuma'); console.log(Object.keys(out).length, 'mapas,', Object.values(out).reduce((a, o) => a + Object.keys(o).length, 0), 'objetos');
})();
