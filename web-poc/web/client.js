// Cola fina entre o navegador e o WebAssembly.
import criarCliente from '/dist/cliente.js';

export async function boot(canvas, modelUrl = '/assets/Monster/Monster01.bmd') {
  const t0 = performance.now(), worker = new Worker('/decoder.js'), wait = new Map(); let seq = 0, hits = 0, files = 0;
  worker.onmessage = ({ data }) => { const [ok, no] = wait.get(data.id); wait.delete(data.id); files++; if (data.hit) hits++; data.error ? no(new Error(data.error)) : ok(data); };
  const load = (url, jpeg = false) => new Promise((ok, no) => { wait.set(++seq, [ok, no]); worker.postMessage({ id: seq, url, jpeg }); });

  const m = await criarCliente();
  const tInit = performance.now();
  if (!m.ccall('poc_init', 'number', ['string'], ['#' + canvas.id])) throw new Error('WebGL2 indisponível');
  const withBytes = (buf, f) => { const u = new Uint8Array(buf), p = m._malloc(u.length); m.HEAPU8.set(u, p); try { return f(p, u.length); } finally { m._free(p); } };

  const [bmd, att] = await Promise.all([load(modelUrl), fetch('/world.att').then(r => r.arrayBuffer())]);
  const err = withBytes(bmd.bytes, (p, n) => m.UTF8ToString(m._poc_model_load(p, n))); if (err) throw new Error(err);
  if (!withBytes(att, (p, n) => m._poc_ground(p, n))) throw new Error('mapa de colisão inválido');

  const dir = modelUrl.slice(0, modelUrl.lastIndexOf('/') + 1), missing = [];
  const textures = Promise.all([...Array(m._poc_mesh_count()).keys()].map(async i => {
    const name = m.UTF8ToString(m._poc_mesh_texture(i)).split('\\').pop().toLowerCase(); if (name.startsWith('hide')) return;
    const base = name.replace(/\.[^.]+$/, ''), tga = name.endsWith('.tga');
    try {
      const r = await load(dir + base + (tga ? '.OZT' : '.OZJ'), !tga);
      if (!withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(i, p, n) : (m._poc_texture_rgba(i, p, r.w, r.h), 1))) missing.push(name);
    } catch { missing.push(name); }
  }));
  const info = { modelReady: performance.now() - t0, wasmInit: tInit - t0, missing, get hits() { return hits; }, get files() { return files; } };
  textures.then(() => { info.texturesReady = performance.now() - t0; });
  return { m, info, textures, bmd: modelUrl };
}
