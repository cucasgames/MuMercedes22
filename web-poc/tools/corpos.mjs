// Desenho próprio de monstros e NPCs: executa RenderObject (0x015FB0AA) do unpacked_main.exe com o modelo de cada um, em 16 instantes, e anota malha por malha o que ele manda desenhar.
// As rotinas próprias vêm da tabela 0x020CD768 (tools/objetos.cjs). Uso: node tools/corpos.mjs   -> web/corpos.json. Com números, só mostra. Precisa de dist/monstros-bruto.json (tools/monstros.cjs) e de web/monstros.json.
import fs from 'node:fs'; import path from 'node:path'; import { createRequire } from 'node:module'; import { execFileSync, fork } from 'node:child_process'; import { bitmaps } from './imagens.mjs';
const need = createRequire(import.meta.url), { stage, OBJ, MODEL, CLOCK } = need('./objetos.cjs'), { pop } = need('./emu.cjs'), ROOT = path.resolve(import.meta.dirname, '..'), DATA = path.join(ROOT, '../MuClient/Data/');
const raw = JSON.parse(fs.readFileSync(path.join(ROOT, 'dist/monstros-bruto.json'))), cards = JSON.parse(fs.readFileSync(path.join(ROOT, 'web/monstros.json'))), TIMES = Array.from({ length: 16 }, (_, i) => 1000 + i * 250);
const meshes = f => execFileSync('node', [path.join(ROOT, 'dist/info.cjs'), DATA + f], { encoding: 'utf8', stdio: ['ignore', 'pipe', 'ignore'] }).split(/\r?\n/).flatMap(l => l.match(/^ {2}malha (.*) tri=/)?.[1] ?? []);
const stem = n => n.split(/[\\/]/).pop().toLowerCase().replace(/\.[^.]+$/, '');
// Um modelo. Devolve, por instante, os desenhos com o pulso (0x0166DD9E) em 0 e em 1 e a cor da luz do lugar pela metade: assim se sabe o que pulsa e o que segue a luz.
function draw(r, map, names) {
  const { e, H, draws } = stage(map, r.t, 0, 1, names.length), stems = names.map(stem); let word = '', pulse = 0, speed = 0, seed = 0;
  for (const f of [0x737022, 0xa6ce40, 0xa6c84e, 0xa6cba6, 0xa6ca98, 0xa6ce71, 0x7bafea, 0x7bafd0, 0xa6cea2, 0x69b5dc, 0x160464c]) H[f] = 'run'; H[0x73d61c] = E => { E.st.push(Math.cos(E.fa(0))); }; H[0x6a4ebd] = E => { E.st.push(Math.sin(E.fa(0))); };
  H[0x166dd9e] = E => { speed = E.fa(0); E.st.push(pulse); }; H[0x1bd9cc1] = () => (seed = Math.imul(seed, 214013) + 2531011 >>> 0) >>> 16 & 0x7fff;
  H[0x6854af] = pop(1, E => { word = ''; for (let p = E.arg(0), c; c = E.r8(p); p++) word += String.fromCharCode(c); return E.r[1]; }); H[0x108ccda] = pop(1, () => stems.indexOf(stem(word))); H[0x623430] = () => 0;
  for (let i = 0; i < 0x400; i += 4) e.w32(OBJ + i, 0); for (const i of [0xa8, 0xdc, 0xa0]) e.wf(OBJ + i, 1); e.w32(OBJ + 0x5c, r.t); e.w32(OBJ + 0x74, r.blend ?? -1); e.w32(OBJ + 0x68, r.kind ?? -1); e.w8(OBJ + 4, 1);
  const shot = (t, p, light) => { pulse = p; speed = 0; seed = t; e.wf(CLOCK, t); e.w8(OBJ, 1); for (const i of [0, 4, 8]) { e.wf(MODEL + 0x54 + i, light); e.wf(OBJ + 0xec + i, light); } e.w8(MODEL + 0x94, 255); draws.length = 0; e.run(0x15fb0aa, [OBJ, 0, 0, 0, -1, -1]); return { l: draws.slice(), speed }; };
  const one = TIMES.map(t => shot(t, 1, 1)); return { one, zero: one[0].speed ? TIMES.map(t => shot(t, 0, 1)) : one, half: TIMES.map(t => shot(t, 1, .5)), unknown: [...e.unknown] };
}
const mean = l => l.reduce((a, b) => a + b, 0) / l.length, round = (v, n = 3) => +v.toFixed(n), rate = l => { let r = []; for (let k = 1; k < l.length; k++) { let d = l[k] - l[k - 1]; if (Math.abs(d) > .5) d -= Math.sign(d); r.push(d); } r.sort((a, b) => a - b); const m = r[r.length >> 1] * 4; return Math.abs(m) < 1e-4 ? 0 : round(m, 4); };
// Marcas do desenho (zSources/ClientDLL/MainModel.h) -> camada da página: 1 CHROME, 2 METAL, 3 CHROME2, 4 CHROME4, 5 CHROME3; 9 soma com a luz do vértice; 10 soma sem ela. CHROME5 a 7 e a onda (0x400) não são reproduzidos.
const WAVES = [[0x4, 1], [0x8, 2], [0x200, 3], [0x1000, 4], [0x800, 5]], SKIP = 0x4000 | 0x10000 | 0x20000 | 0x80000 | 0x100000 | 0x80;
// Linhas [malha, camada, r, g, b, imagem, mínimo do pulso, ritmo, deslize U, deslize V, opacidade (-1 soma), luz do lugar]. Malha sem linha não aparece.
function rows(q, names, left) {
  if (!q.one.some(f => f.l.length)) throw Error('nada desenhado neste estado');
  const sign = f => f.l.map(d => [d[0], d[1], d[3], d[7]].join()).join('|'), count = new Map(); for (const f of q.one) count.set(sign(f), (count.get(sign(f)) || 0) + 1);
  const best = [...count].sort((a, b) => b[1] - a[1])[0][0], ok = q.one.map((_, i) => i).filter(i => [q.one, q.zero, q.half].every(l => sign(l[i]) === best)); if (!ok.length) throw Error('desenho muda com o pulso'); const out = [];
  q.one[ok[0]].l.forEach(([who, flag, , blend, , , , image, stream], n) => {
    const at = (l, k) => ok.map(i => l[i].l[n][k]), body = who === 'body';
    for (const mesh of body ? names.map((_, i) => i).filter(i => i !== image) : [who]) {
      if (mesh < 0 || mesh >= names.length) continue; if (flag & SKIP) { left.add((flag >>> 0).toString(16)); continue; }
      const lit = !(flag & 0x1a0c) && (blend === mesh || blend <= -2 || body && /_([rhsn]|dc|dt)*r([rhsn]|dc|dt)*$/.test(stem(names[mesh]))), wave = lit ? 10 : (WAVES.find(([f]) => flag & f)?.[1] ?? (flag & 0x40 ? 9 : 0)); if (wave && wave < 9 && !(flag & 0x40)) { left.add((flag >>> 0).toString(16)); continue; }
      const file = body || image < 0 ? '' : FILES.get(image); if (file === undefined) throw Error('imagem ' + image + ' desconhecida');
      const alpha = round(mean(at(q.one, 2))), color = l => [0, 1, 2].map(c => mean(ok.map(i => { const d = l[i].l[n]; return d.at(-1)[c] * (lit ? d[4] : d[2]); }))), hi = color(q.one), lo = color(q.zero), dim = color(q.half), top = Math.max(...hi), low = Math.max(...lo), flows = lit || stream === mesh, u = flows ? rate(q.one.map(f => f.l[n]?.[5] ?? 0)) : 0, v = flows ? rate(q.one.map(f => f.l[n]?.[6] ?? 0)) : 0;
      if (!wave && alpha >= .99) { const old = out.find(o => o[0] === mesh && !o[1]); if (old) { if (file) old[5] = file; } else out.push([mesh, 0, 1, 1, 1, file, 1, 0, u, v, 1, 1]); continue; }
      const k = Math.max(top, low); if (!(k > .004)) continue; const base = top >= low ? hi : lo;
      out.push([mesh, wave || 9, ...base.map(c => round(c)), file, round(Math.min(top, low) / k), Math.abs(top - low) > .01 ? round(q.one[0].speed, 4) : 0, u, v, wave ? -1 : alpha, +(Math.abs(Math.max(...dim) / top - .5) < .1)]);
    }
  }); return out;
}
const pickOf = n => { const l = Object.keys(raw).filter(k => k.startsWith(n + '@') && raw[k].t !== undefined && raw[k].t !== 2710); return l.find(k => cards[n].skeleton.toLowerCase().startsWith((raw[k].file ?? '?').toLowerCase() + '.')) ?? l[0]; };
const FILES = bitmaps(), one = (n, left) => { const key = pickOf(n); if (!key) return null; const r = raw[key], names = meshes(cards[n].skeleton), q = draw(r, +key.split('@')[1], names); return { key, r, names, q, rows: rows(q, names, left) }; };
if (process.send) process.on('message', l => { const out = {}, bad = [], left = {}; for (const n of l) { const s = new Set(); try { const o = one(n, s); if (!o) continue; if (!(o.rows.length === o.names.length && o.rows.every(r => !r[1] && !r[5] && !r[8] && !r[9]))) out[n] = o.rows; if (s.size) left[n] = [...s]; } catch (x) { bad.push(n + ': ' + x.message.slice(0, 100)); } } process.send({ out, bad, left }); process.disconnect(); });
else if (process.argv[2]) for (const n of process.argv.slice(2)) { const s = new Set(), o = one(n, s); console.log(n, o.key, o.r.t, o.names.join(' ')); console.log(o.q.one[0].l.map(d => JSON.stringify(d)).join('\n')); console.log(o.rows.map(x => JSON.stringify(x)).join('\n'), [...s].join(' ')); if (process.env.V) console.log(o.q.unknown.map(([k, v]) => k.toString(16) + ':' + v).join(' ')); }
else {
  const all = Object.keys(cards), N = 6, out = {}, bad = [], left = {}; await Promise.all(Array.from({ length: N }, (_, i) => new Promise((ok, no) => { const c = fork(import.meta.filename); c.on('message', r => { Object.assign(out, r.out); Object.assign(left, r.left); bad.push(...r.bad); ok(); }); c.on('error', no); c.on('exit', k => k && no(Error('saiu ' + k))); c.send(all.filter((_, k) => k % N === i)); })));
  const textures = ['']; for (const l of Object.values(out)) for (const r of l) { let i = textures.indexOf(r[5]); if (i < 0) i = textures.push(r[5]) - 1; r[5] = i; }
  fs.writeFileSync(path.join(ROOT, 'web/corpos.json'), JSON.stringify({ textures, kinds: Object.fromEntries(Object.entries(out).sort((a, b) => a[0] - b[0])) }));
  const why = new Map(); for (const [n, l] of Object.entries(left)) for (const f of l) (why.get(f) ?? why.set(f, []).get(f)).push(n); console.log(Object.keys(out).length, 'com desenho próprio;', textures.length - 1, 'imagens; falhas:', bad.join('; ') || 'nenhuma'); for (const [f, l] of why) console.log('fora', f, l.length, l.slice(0, 12).join(' '));
}
