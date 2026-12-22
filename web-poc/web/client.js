// Cola fina entre o navegador e o WebAssembly.
import criarCliente from '/dist/cliente.js';

const FEMALE = new Set([2]);
const PLAYER = '/assets/Player/', PARTS = ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'];
const cls = (n, idle, walk) => ({ skeleton: PLAYER + 'player.bmd', idle, walk, parts: PARTS.map(p => `${PLAYER}${p}Class${n}.bmd`) });
export const BULL = { skeleton: '/assets/Monster/Monster01.bmd', idle: 0, walk: 2, parts: ['/assets/Monster/Monster01.bmd'] };
// As 16 classes, na ordem de ClassNumber (classdef.h).
export const CLASSES = Array.from({ length: 16 }, (_, i) => cls(String(i + 1).padStart(2, '0'), ...(FEMALE.has(i) ? [2, 51] : [1, 50])));
export const CAST = [...CLASSES, BULL];

// Busto de cada classe na criação: giro Z e X, deslocamento da câmera e escala, da tabela em 0x0089FA8D do main.exe.
const BUST = [[-40, 0, 0, 0, 4.9], [-12, 0, 0, 0, 5], [5, 8, 4.8, 0, 8], [-13, 8, 0, 4.8, 5], [-18, 8, 0, 0, 5.1], [2, 2, 4.8, 0, 8], [0, 0, 2, -7.5, 5.1], [-2, 8, 4.8, -2, 8], [-2, 8, 10.8, 2.8, 8], [-2, 1, 10.8, -1, 8], [-2, 1, 10.8, -1, 5.2], [-2, 1, 14.8, 5, 7.6], [-2, 1, 10.8, 4, .078], [-2, 1, 10.8, 0, 8.6], [-2, 1, 14.8, 0, 7.6], [-2, 1, 12.8, -23, .19]];

// Malhas de luz: somadas à cena em vez de cobrir. O sufixo _R é a convenção do jogo; as demais foram escolhidas pela imagem (fundo preto).
const BRIGHT = /(_r|^light\d?|^light_\d+|^fire_\d+|^streetlight_brightness\d*|^candle2|^horse_drawn_03|^tile_space01)$/;

export async function boot(canvas, cast = CAST, world = 1) {
  const t0 = performance.now(), worker = new Worker('/decoder.js'), wait = new Map(); let seq = 0, hits = 0, files = 0;
  worker.onmessage = ({ data }) => { const [ok, no] = wait.get(data.id); wait.delete(data.id); files++; if (data.hit) hits++; data.error ? no(new Error(data.error)) : ok(data); };
  const load = (url, jpeg = false, size = 0) => new Promise((ok, no) => { wait.set(++seq, [ok, no]); worker.postMessage({ id: seq, url, jpeg, size }); });

  const m = await criarCliente();
  const tInit = performance.now();
  if (!m.ccall('poc_init', 'number', ['string'], ['#' + canvas.id])) throw new Error('WebGL2 indisponível');
  const withBytes = (buf, f) => { const u = new Uint8Array(buf), p = m._malloc(u.length); m.HEAPU8.set(u, p); try { return f(p, u.length); } finally { m._free(p); } };

  const skeletons = new Map(), missing = [], check = n => { if (n < 0) throw new Error(m.UTF8ToString(m._poc_error())); return n; };

  async function loadCast(cast) {
    const files_ = new Map(), get = url => { if (!files_.has(url)) files_.set(url, load(url)); return files_.get(url); };
    const urls = [...new Set(cast.flatMap(k => [k.skeleton, ...k.parts]))], bytes = new Map((await Promise.all(urls.map(get))).map((r, i) => [urls[i], r.bytes]));
    const dirs = [], base0 = m._poc_mesh_count(), ids = []; // daqui até as texturas não há espera: duas cargas não se misturam
    for (const k of cast) {
      if (!skeletons.has(k.skeleton)) skeletons.set(k.skeleton, withBytes(bytes.get(k.skeleton), (p, n) => check(m._poc_skeleton(p, n))));
      const id = check(m._poc_kind(skeletons.get(k.skeleton), k.idle, k.walk)); ids.push(id);
      for (const part of k.parts) { const n = withBytes(bytes.get(part), (p, n) => check(m._poc_part(id, p, n))); for (let i = 0; i < n; i++) dirs.push(part.slice(0, part.lastIndexOf('/') + 1)); }
    }
    files_.clear();
    const byTexture = new Map();
    dirs.forEach((dir, i) => { const name = m.UTF8ToString(m._poc_mesh_texture(base0 + i)).split('\\').pop().toLowerCase(); if (name.startsWith('hide')) return; const key = dir + name; byTexture.has(key) ? byTexture.get(key).push(base0 + i) : byTexture.set(key, [base0 + i]); });
    await Promise.all([...byTexture].map(async ([key, meshes]) => {
      const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga');
      try {
        const r = await load(base + (tga ? '.OZT' : '.OZJ'), !tga), t = withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(p, n) : m._poc_texture_rgba(p, r.w, r.h));
        if (t < 0) missing.push(key); else for (const i of meshes) m._poc_mesh_use(i, t, BRIGHT.test(base) ? 2 : tga ? 1 : 0);
      } catch { missing.push(key); }
    }));
    return ids;
  }

  // Mapa: World{n} traz o chão, Object{n} traz os modelos. O mapa anterior é solto.
  let own = null, turn = Promise.resolve(); // texturas do mapa atual; um mapa de cada vez
  const cli = { world: 0 };
  const loadWorld = world => (turn = turn.catch(() => {}).then(() => openWorld(world)).then(() => { cli.world = world; }));
  async function openWorld(world) {
    if (own) { m._world_reset(); own.forEach(t => m._poc_texture_free(t)); } own = [];
    const W = `/assets/World${world}/`, enc = W + 'EncTerrain' + world, O = `/assets/Object${world}/`;
    const need = async (url, f) => { if (!withBytes((await load(url)).bytes, f)) throw new Error(url + ': ' + m.UTF8ToString(m._world_error())); };
    await Promise.all([need(enc + '.map', (p, n) => m._world_map(p, n)), need(enc + '.att', (p, n) => m._world_wall(p, n)), need(enc + '.obj', (p, n) => m._world_objects(p, n)), need(W + 'TerrainHeight.OZB', (p, n) => m._world_height(p, n))]);
    try { await need(W + 'TerrainLight.OZB', (p, n) => m._world_light(p, n)); } catch { missing.push('TerrainLight.OZB'); withBytes(new Uint8Array(58 + 3 * 65536).fill(255), (p, n) => m._world_light(p, n)); }
    const names = []; for (let t = m._world_next_type(-1); t >= 0; t = m._world_next_type(t)) { const n = m.UTF8ToString(m._world_model_name(world, t)); if (n && !(world === 1 && t >= 130 && t <= 133)) names.push([t, n]); } // 130 a 133: marcadores de efeito
    const bmds = await Promise.all(names.map(([, n]) => load(O + n + '.bmd').catch(() => (missing.push(n + '.bmd'), null)))), meshDir = O;
    names.forEach(([t, n], i) => { if (bmds[i] && withBytes(bmds[i].bytes, (p, k) => m._world_model(t, p, k)) < 0) missing.push(n + ': ' + m.UTF8ToString(m._world_error())); });
    const tiles = ['TileGrass01', 'TileGrass02', 'TileGround01', 'TileGround02', 'TileGround03', 'TileWater01', 'TileWood01', ...[1, 2, 3, 4, 5, 6, 7].map(i => 'TileRock0' + i), ...Array.from({ length: 34 }, (_, i) => 'ExtTile' + String(i + 1).padStart(2, '0'))]; // ordem até TileRock07 lida de unpacked_main.exe, 0x01639767; ExtTile a partir de 14
    await Promise.all(tiles.map(async (t, i) => { if (!m._world_tile_used(i)) return; try { const r = await load(W + t + '.OZJ', true, 256); withBytes(r.bytes, p => m._world_tile(i, p, r.w)); } catch { missing.push(t); } }));
    await Promise.all([1, 2].map(async i => { try { const t = withBytes((await load(W + `TileGrass0${i}.OZT`)).bytes, (p, n) => m._poc_texture_ozt(p, n)); if (t >= 0) { own.push(t); m._world_grass(i - 1, t); } } catch { /* nem todo mapa tem as duas gramas */ } }));
    m._world_ready();
    const by = new Map(); for (let i = 0; i < m._world_mesh_count(); i++) { const n = m.UTF8ToString(m._world_mesh_texture(i)).split('\\').pop().toLowerCase(); if (!n.startsWith('hide') && n !== 'bosbb.jpg') by.has(n) ? by.get(n).push(i) : by.set(n, [i]); }
    await Promise.all([...by].map(async ([n, list]) => {
      const base = n.replace(/\.[^.]+$/, ''), tga = n.endsWith('.tga');
      try { const r = await load(meshDir + base + (tga ? '.OZT' : '.OZJ'), !tga), t = withBytes(r.bytes, (p, k) => tga ? m._poc_texture_ozt(p, k) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw 0; own.push(t); for (const i of list) m._world_mesh_use(i, t, tga ? 1 : 0, BRIGHT.test(base) ? 1 : 0); }
      catch { missing.push(n); }
    }));
  }

  // O busto vem do servidor só quando a classe é vista pela primeira vez. rect em pixels da tela, ou null para tirar.
  const busts = []; let wanted = 0;
  const bust = async (cls, rect) => {
    const turn = ++wanted; if (!rect) return m._poc_bust(-1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
    const f = `/assets/Logo/NewFace${String(cls + 1).padStart(2, '0')}.bmd`; busts[cls] ??= loadCast([{ skeleton: f, idle: 0, walk: 1, parts: [f] }]).catch(e => { busts[cls] = null; throw e; });
    const [id] = await busts[cls], [az, ax, dx, dz, scale] = BUST[cls]; if (turn === wanted) m._poc_bust(id, ...rect(), 5 - dx, -500, 46 - dz, ax, 0, az, scale);
  };
  if (cast.length) await loadCast(cast); if (world) await loadWorld(world);
  const now = performance.now() - t0;
  const info = { modelReady: now, texturesReady: now, wasmInit: tInit - t0, missing, get hits() { return hits; }, get files() { return files; } };
  return Object.assign(cli, { m, info, load, withBytes, loadCast, loadWorld, bust, busy: () => { const b = m._world_busy(); return [b % 16 * 16 + 8, (b >> 4) * 16 + 8]; } });
}
