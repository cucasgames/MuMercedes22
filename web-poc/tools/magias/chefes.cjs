// Grava o desenho das magias dos monstros: põe o monstro no palco, com a ação de web/golpes.json, e roda as rotinas do mapa dele no main.exe.
// A cada passo o cliente chama AttackEffect (0x01182597) enquanto o golpe dura, 15 passos; ela passa pela tabela do mapa.
// Cada mapa tem uma tabela de 31 rotinas; 19 move os brilhos do corpo, 20 o rastro, 21 desenha o corpo e 22 solta o golpe. Endereços em wiki/Main_EXE.md.
// Uso: node tools/magias/chefes.cjs [monstro ...]   RESUMO=1 só mostra, não grava.   -> web/magias/m<monstro>-<magia>.bin.gz; depois, `indice` junta os nomes em chefes.json
const fs = require('fs'), path = require('path'), zlib = require('zlib'), { execFileSync } = require('child_process'), { Emu, image, sections } = require('../emu.cjs'), { Palco, HERO, C, O, models, images, sounds, infoOf, DATA } = require('./palco.cjs'), G = require('./gravar.cjs');
const ROOT = path.join(__dirname, '../..'), DIST = path.join(ROOT, 'dist/'), OUT = path.join(ROOT, 'web/magias/'), raw = JSON.parse(fs.readFileSync(DIST + 'monstros-bruto.json')), moves = JSON.parse(fs.readFileSync(path.join(ROOT, 'web/golpes.json')));
// A tabela de cada classe de mapa: 0x01D7BEBC em diante.
const TABLES = [0x1d7bebc, 0x1d7bfe0, 0x1d7c0dc, 0x1d7c20c, 0x1d7c694, 0x1d7e9d0, 0x1d7f228, 0x1d7f47c, 0x1d7f62c, 0x1d7f6e0, 0x1d7f8d8, 0x1d7fd88, 0x1d80fe8, 0x1d81c24, 0x1d8201c, 0x1d82350, 0x1d828d4, 0x1d83118, 0x1d832ec, 0x1d83cb0, 0x1d83ebc, 0x1d84060, 0x1d8561c];
const SELF = 0x9800000, SETS = 0x107ea61, rom = new Emu(), slot = (t, i) => rom.r32(t + 4 * i) >>> 0, cache = new Map();
const INNER = new Set([0xc3867b, 0xb37473]); // Selupan e o ninho: a escolha fica numa segunda rotina
// Imagens que só o carregador dos corpos (0x01619DEC) pede, junto com o monstro.
const file = a => { for (const [v, z, o] of sections) if (a >= v && a < v + z) return o + a - v; return -1; }, word = a => { let s = ''; for (let i = file(a); image[i] >= 32; i++) s += String.fromCharCode(image[i]); return s; };
for (let a = 0x1619dec; a < 0x162fc00; a++) { const i = file(a); if (image[i] !== 0xe8 || a + 5 + image.readInt32LE(i + 1) !== 0x166da33 || image[i - 5] !== 0x68 || image[i - 10] !== 0x68) continue; const id = image.readUInt32LE(i - 9); if (!images.has(id)) images.set(id, word(image.readUInt32LE(i - 4)).replace(/\\/g, '/')); }
// O mapa que escolhe a ação deste monstro para esta magia.
function tableOf(n, skill, act) {
  for (const t of TABLES) { const e = new Emu(), c = 0x9000000, o = c + 0x325c; let got = null; e.limit = 4000; e.native = a => INNER.has(a); e.hooks = new Proxy({ [SETS]: E => { got ??= E.arg(1); return 0; } }, { get: (q, k) => q[k] ?? (/^\d+$/.test(String(k)) && !INNER.has(+k) ? +k < 0x401000 ? () => 0 : () => 1 : undefined), has: () => true }); e.w32(c + 0x14e, n); e.w32(c + 0x3e, skill); e.w32(o + 0x5c, kindOf(n).t); e.w32(MAP, mapOf(n)); try { e.run(slot(t, 23), [c, o], SELF); } catch { /* rotina de outro mapa */ } if (got === act) return t; } return 0;
}
const MAP = 0x209a5cc, mapOf = n => +Object.keys(raw).find(k => +k.split('@')[0] === n).split('@')[1], kindOf = n => Object.entries(raw).find(([k]) => +k.split('@')[0] === n)?.[1], poses = (file, a, k) => { const id = `${file} ${a} ${k.toFixed(2)}`; if (!cache.has(id)) cache.set(id, execFileSync('node', [DIST + 'bones.cjs', DATA + file + '.bmd', a, k, 0].map(String)).toString().trim().split(' ').map(Number)); return cache.get(id); };
function film(n, skill, dist = 400) {
  const kind = kindOf(n), [act, fps] = moves[n][skill], table = tableOf(n, skill, act), p = new Palco({ skill, cls: 0, dist }), e = p.e, cap = G.capture(p), c = C[0], o = O(c), info = infoOf(kind.file), keys = info.keys[act]?.[0] ?? 2, last = keys - 1.01, own = kind.t, steps = [], lost = new Map(); models.set(own, kind.file);
  const run = (f, args, self) => { try { p.call(f, args, self); } catch (x) { const m = f.toString(16) + ' ' + x.message.slice(0, 80); lost.set(m, (lost.get(m) ?? 0) + 1); } }, scaled = b => b.map((v, i) => i % 4 === 3 ? v * kind.scale : v * kind.scale);
  const stand = (a, k) => { scaled(poses(kind.file, a, k)).forEach((v, j) => e.wf(0x33000000 + 4 * j, v)); };
  e.w32(c + 0x14e, n); e.w32(c + 0x3e, skill); e.w32(o + 0x5c, own); e.wf(o + 0xa0, kind.scale); e.w16(c + 0x48, 1); e.w8(c + 0x29, 1); e.w32(MAP, mapOf(n)); const b = p.model(own); e.wf(b + 0x74, kind.scale); HERO.forEach((v, i) => e.wf(b + 0x78 + 4 * i, v));
  const calm = !table || (() => { const q = new Set(cap.made); stand(0, 0); for (let i = 0; i < 25; i++) { run(slot(table, 19), [o, b], SELF); run(slot(table, 20), [c, o, b], SELF); } const n = cap.made.length; cap.made.length = 0; cap.take(); void q; return !n; })(); // brilho do corpo parado não é da magia
  let quiet = 0, frame = 0, prior = 0; for (let s = 0; s < 130 && quiet < 12; s++) {
    const was = Math.trunc(frame); frame += fps / 25; const key = frame, on = key <= last; if (Math.trunc(frame) !== was) prior = act; e.w16(o + 0x2c, prior); // PlayAnimation, 0x01083DBC
    const fresh = e.r8(c + 0x29) > 0; stand(on ? act : 0, on ? key : 0); e.wf(o + 0xd0, on ? key : 0); e.w8(o + 0x2a, on ? act : 0); e.w8(o + 0x2b, 0); e.w16(b + 0xa8, on ? act : 0);
    if (on) { run(0x118a926, [c, o]); if (table && calm) { run(slot(table, 19), [o, b], SELF); run(slot(table, 20), [c, o, b], SELF); } if (table && fresh) run(slot(table, 22), [c, o, b], SELF); }
    run(0x12fc1a8, [], 0xa984b88); run(0x13801b0); run(0x1387c8b, [], 0xa864234); p.draw(); if (on && table && calm) run(slot(table, 21), [c, o, b], SELF); const now = cap.take(); now.prims = now.prims.filter(q => q.model !== own); now.sounds = now.sounds.filter(x => !/eMeleeHit/.test(sounds.get(x) ?? '') && !steps.slice(-3).some(q => q.heard.includes(x))); now.heard = now.sounds; steps.push(now); quiet = now.prims.length || now.lights.length || now.sounds.length || on ? 0 : quiet + 1;
  }
  steps.length -= quiet; return { skill, dist, hit: 13, act, speed: fps / 25, steps, made: cap.made, blurs: cap.blurs, warn: [p.warn, ...lost].filter(Boolean).join(' | ').slice(0, 400), cls: n, table, unknown: e.unknown };
}
module.exports = { film, tableOf };
if (require.main === module) {
  if (process.argv[2] === 'indice') { const all = {}; for (const f of fs.readdirSync(OUT)) { const m = /^m(\d+)-(\d+)\.bin\.gz$/.exec(f); if (m) (all[m[1]] ??= []).push(+m[2]); } fs.writeFileSync(OUT + 'chefes.json', JSON.stringify(all)); console.log(Object.keys(all).length, 'monstros'); process.exit(0); }
  const list = process.argv.slice(2).map(Number);
  for (const n of list.length ? list : Object.keys(moves).map(Number)) for (const s of Object.keys(moves[n] ?? {}).map(Number)) {
    const r = film(n, s); console.log(`mapa ${r.table.toString(16)}`); G.resume(r); if (process.env.RESUMO) continue; if (!r.steps.some(q => q.prims.length)) continue;
    const { data } = G.pack(0, [r], { target: false, world: false }), z = zlib.gzipSync(data, { level: 9 }); fs.writeFileSync(`${OUT}m${n}-${s}.bin.gz`, z); console.log(' arquivo', z.length);
  }
}
