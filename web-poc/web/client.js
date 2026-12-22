// Cola fina entre o navegador e o WebAssembly.
import criarCliente from '/dist/cliente.js';

const PLAYER = '/assets/Player/', PARTS = ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'];
const cls = (n, idle, walk) => ({ skeleton: PLAYER + 'player.bmd', idle, walk, parts: PARTS.map(p => `${PLAYER}${p}Class${n}.bmd`) });
export const BULL = { skeleton: '/assets/Monster/Monster01.bmd', idle: 0, walk: 2, parts: ['/assets/Monster/Monster01.bmd'] };
// Na ordem do servidor: Dark Wizard, Dark Knight, Fairy Elf. As ações 1/2 e 50/51 (sem arma) ainda não foram conferidas no cliente.
export const CAST = [cls('01', 1, 50), cls('02', 1, 50), cls('03', 2, 51), BULL];

export async function boot(canvas, cast = CAST) {
  const t0 = performance.now(), worker = new Worker('/decoder.js'), wait = new Map(); let seq = 0, hits = 0, files = 0;
  worker.onmessage = ({ data }) => { const [ok, no] = wait.get(data.id); wait.delete(data.id); files++; if (data.hit) hits++; data.error ? no(new Error(data.error)) : ok(data); };
  const load = (url, jpeg = false) => new Promise((ok, no) => { wait.set(++seq, [ok, no]); worker.postMessage({ id: seq, url, jpeg }); });

  const m = await criarCliente();
  const tInit = performance.now();
  if (!m.ccall('poc_init', 'number', ['string'], ['#' + canvas.id])) throw new Error('WebGL2 indisponível');
  const withBytes = (buf, f) => { const u = new Uint8Array(buf), p = m._malloc(u.length); m.HEAPU8.set(u, p); try { return f(p, u.length); } finally { m._free(p); } };

  const files_ = new Map(), get = url => { if (!files_.has(url)) files_.set(url, load(url)); return files_.get(url); };
  const check = n => { if (n < 0) throw new Error(m.UTF8ToString(m._poc_error())); return n; };
  const [att] = await Promise.all([fetch('/world.att').then(r => r.arrayBuffer()), ...cast.flatMap(k => [k.skeleton, ...k.parts]).map(get)]);
  if (!withBytes(att, (p, n) => m._poc_ground(p, n))) throw new Error('mapa de colisão inválido');
  const skeletons = new Map(), dirs = [];
  for (const k of cast) {
    if (!skeletons.has(k.skeleton)) skeletons.set(k.skeleton, withBytes((await get(k.skeleton)).bytes, (p, n) => check(m._poc_skeleton(p, n))));
    const id = check(m._poc_kind(skeletons.get(k.skeleton), k.idle, k.walk));
    for (const part of k.parts) { const n = withBytes((await get(part)).bytes, (p, n) => check(m._poc_part(id, p, n))); for (let i = 0; i < n; i++) dirs.push(part.slice(0, part.lastIndexOf('/') + 1)); }
  }
  files_.clear(); m._poc_ready();

  const missing = [], byTexture = new Map();
  dirs.forEach((dir, i) => { const name = m.UTF8ToString(m._poc_mesh_texture(i)).split('\\').pop().toLowerCase(); if (name.startsWith('hide')) return; const key = dir + name; byTexture.has(key) ? byTexture.get(key).push(i) : byTexture.set(key, [i]); });
  const textures = Promise.all([...byTexture].map(async ([key, meshes]) => {
    const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga');
    try {
      const r = await load(base + (tga ? '.OZT' : '.OZJ'), !tga), t = withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(p, n) : m._poc_texture_rgba(p, r.w, r.h));
      if (t < 0) missing.push(key); else for (const i of meshes) m._poc_mesh_use(i, t, tga ? 1 : 0);
    } catch { missing.push(key); }
  }));
  const info = { modelReady: performance.now() - t0, wasmInit: tInit - t0, missing, get hits() { return hits; }, get files() { return files; } };
  textures.then(() => { info.texturesReady = performance.now() - t0; });
  return { m, info, textures };
}
