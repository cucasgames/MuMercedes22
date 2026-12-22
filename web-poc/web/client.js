// Cola fina entre o navegador e o WebAssembly.
import criarCliente from '/dist/cliente.js';
import { BIRD, FISH, LORENCIA, MOBS } from './mobs.js';
import { mark } from './rules.js';
import { bare, glow, outfit, place, skin, swings } from './outfit.js';

const PLAYER = '/assets/Player/', ITEM = '/assets/Item/', // as texturas dos itens vêm de Item/texture (0x01637F3F); as que não estão lá, do lado do modelo
  PARTS = ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'];
// Escala de cada classe no mundo: 0x01176938 no main.exe.
const SCALE = [.9, .9, .88, .95, .92, .9, 1.03, .9, .9, .9, .9, .99, .9, .9, .8, 1.1];
const cls = (n, idle, walk) => ({ scale: SCALE[n - 1], skeleton: PLAYER + 'player.bmd', idle, walk, fight: swings(n - 1, null, null), parts: PARTS.map(p => `${PLAYER}${p}Class${n}.bmd`) });
export const BULL = MOBS[0];
// As 16 classes, na ordem de ClassNumber (classdef.h).
export const CLASSES = Array.from({ length: 16 }, (_, i) => cls(String(i + 1).padStart(2, '0'), ...bare(i)));
export const CAST = [...CLASSES, BULL];

// Busto de cada classe na criação: giro Z e X, deslocamento da câmera e escala, da tabela em 0x0089FA8D do main.exe.
const BUST = [[-40, 0, 0, 0, 4.9], [-12, 0, 0, 0, 5], [5, 8, 4.8, 0, 8], [-13, 8, 0, 4.8, 5], [-18, 8, 0, 0, 5.1], [2, 2, 4.8, 0, 8], [0, 0, 2, -7.5, 5.1], [-2, 8, 4.8, -2, 8], [-2, 8, 10.8, 2.8, 8], [-2, 1, 10.8, -1, 8], [-2, 1, 10.8, -1, 5.2], [-2, 1, 14.8, 5, 7.6], [-2, 1, 10.8, 4, .078], [-2, 1, 10.8, 0, 8.6], [-2, 1, 14.8, 0, 7.6], [-2, 1, 12.8, -23, .19]];

// Malhas de luz: somadas à cena em vez de cobrir. O sufixo _R é a convenção do jogo; as demais foram escolhidas pela imagem (fundo preto).
const BRIGHT = /(_r|^light\d?|^light_\d+|^fire_\d+|^streetlight_brightness\d*|^candle2|^horse_drawn_03|^tile_space01|cloak\d*_glow\d*|^flareblue|^fire_15f_blue|^fire_sq|^lightmarks)$/;

// O brilho muda em +3, +5, +7, +9, +11, +13 e +15; níveis do mesmo degrau são iguais. As marcas de excelente e de conjunto (16 e 32) continuam.
export const step = v => { const lv = v & 15; return (lv < 3 ? 0 : lv === 15 ? 15 : Math.min(13, lv - 1 | 1)) | v & 48; };
const tidy = ids => [...ids.slice(0, 8), ...Array.from({ length: 8 }, (_, i) => { const v = ids[8 + i] ?? 0; return i > 1 && i < 7 && (v & 15) > 9 ? v : step(v); })]; // nas peças da armadura vale o nível exato: a aura do conjunto muda de +10 a +15;
// Malhas que não recebem camada: pele, cabelo e as marcadas no nome com _R, _N ou _S.
const BARE = /^(skin|level|hqskin|hqlevel|hair|hqhair)|_[rhsn]*n[rhsn]*$/;

export async function boot(canvas, cast = CAST, world = 1, onprogress = null) {
  const t0 = performance.now(), worker = new Worker('/decoder.js'), wait = new Map(); let seq = 0, hits = 0, files = 0;
  worker.onmessage = ({ data }) => { const [ok, no] = wait.get(data.id); wait.delete(data.id); files++; if (data.hit) hits++; data.error ? no(new Error(data.error)) : ok(data); };
  const load = (url, jpeg = false, size = 0) => new Promise((ok, no) => { wait.set(++seq, [ok, no]); worker.postMessage({ id: seq, url, jpeg, size }); });

  const m = await criarCliente();
  const tInit = performance.now();
  if (!m.ccall('poc_init', 'number', ['string'], ['#' + canvas.id])) throw new Error('WebGL2 indisponível');
  const withBytes = (buf, f) => { const u = new Uint8Array(buf), p = m._malloc(u.length); m.HEAPU8.set(u, p); try { return f(p, u.length); } finally { m._free(p); } };

  const skeletons = new Map(), missing = [], check = n => { if (n < 0) throw new Error(m.UTF8ToString(m._poc_error())); return n; };

  // Texturas de personagens e itens ficam guardadas: a mesma peça aparece na mochila, no corpo e em vários jogadores.
  const textures = new Map(), texture = key => {
    if (!textures.has(key)) textures.set(key, (async () => { const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga'), ext = tga ? '.OZT' : '.OZJ', own = () => load(base + ext, !tga), r = await (base.startsWith(ITEM) ? load(base.replace(ITEM, ITEM + 'texture/') + ext, !tga).catch(own) : own()), t = withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(p, n) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw new Error(key); return t; })());
    return textures.get(key);
  };
  // Brilho por nível, lido do main.exe por tools/shine.mjs: cor da base e camadas (1 CHROME, 2 METAL, 3 CHROME2, 4 CHROME4). As imagens de cada camada: RenderMesh, 0x01089C74.
  const GLARE = ['Flare', 'Magic_Ground1', 'shiny04', 'pin_lights', 'shiny05', 'flare01', 'flareRed', 'JointLaser01']; // na ordem de Glare, em fx.h
  let shine = null; const loadShine = () => (shine ??= Promise.all([fetch('/shine.json').then(r => { if (!r.ok) throw new Error('/shine.json'); return r.json(); }), ...['Chrome01', 'Shiny01', 'Chrome02'].map(n => texture('/assets/Effect/' + n + '.jpg')), texture(ITEM + 'rgb_mix.jpg'), ...GLARE.map(n => texture('/assets/Effect/' + n + '.jpg'))]).then(([j, ...t]) => { m._poc_waves(...t.slice(0, 4)); t.slice(4).forEach((n, i) => m._fx_glare(i, n)); return j; }).catch(e => { shine = null; throw e; }));
  async function loadCast(cast) {
    const lit = cast.some(k => k.lv?.some(l => l?.[1] >= 3) || k.attach?.some(a => a.lv >= 3)) ? await loadShine() : null;
    // Camadas de um item: as do nível e, por cima, a do excelente (6) ou a do conjunto (5). Asa não tem a do excelente.
    const setOf = (id, v) => { if (!lit || !(v >= 3)) return null; const lv = Math.min(13, step(v) & 15), base = lv && lit.items[id] ? lit.sets[lit.items[id][(lv - 3) / 2]] : [0]; return v & 16 && id >> 9 < 12 ? [...base, [6, -1, 1, 1, 1]] : v & 32 && lit.ancient[id] ? [...base, [5, -1, ...lit.ancient[id]]] : base; };
    const files_ = new Map(), get = url => { if (!files_.has(url)) files_.set(url, load(url)); return files_.get(url); };
    const urls = [...new Set(cast.flatMap(k => [k.skeleton, ...k.parts, ...(k.attach ?? []).map(a => a.file)]))], bytes = new Map((await Promise.all(urls.map(get))).map((r, i) => [urls[i], r.bytes]));
    const dirs = [], bright = new Set(), crystal = new Set(), base0 = m._poc_mesh_count(), ids = []; // daqui até as texturas não há espera: duas cargas não se misturam
    const glaze = (mesh, i, [tint, ...list]) => { if (BARE.test(m.UTF8ToString(m._poc_mesh_texture(mesh)).split('\\').pop().toLowerCase().replace(/\.[^.]+$/, ''))) return; m._poc_mesh_tint(mesh, tint); for (const [wave, at, ...rgb] of list) if (at < 0 || at === i) m._poc_mesh_layer(mesh, wave, ...rgb); };
    const skeleton = url => { if (!skeletons.has(url)) skeletons.set(url, withBytes(bytes.get(url), (p, n) => check(m._poc_skeleton(p, n)))); return skeletons.get(url); };
    for (const k of cast) {
      const id = check(m._poc_kind(skeleton(k.skeleton), k.idle, k.walk, k.scale ?? 1, k.idleKeys ?? 0, k.walkKeys ?? 0, k.z ?? 0)); ids.push(id);
      for (const [part, base, light = -1, set, piece] of [...k.parts.map((p, i) => [p, 0, k.glow, k.lv?.[i] && setOf(...k.lv[i])]), ...(k.attach ?? []).map(a => [a.file, withBytes(place(a).buffer, p => check(m._poc_attach(id, skeleton(a.file), p, a.keys ?? 1))), a.glow, a.piece ? null : setOf(a.id, a.lv), a.piece])]) { const n = withBytes(bytes.get(part), (p, n) => check(m._poc_part(id, p, n, base))); for (let i = 0; i < n; i++) { if (i === light || light === -2) bright.add(base0 + dirs.length); if (set) glaze(base0 + dirs.length, i, set); if (piece) { crystal.add(base0 + dirs.length); for (const w of [7, 8, 4]) m._poc_mesh_layer(base0 + dirs.length, w, 1, 1, 1); } dirs.push([part.slice(0, part.lastIndexOf('/') + 1), k.cls]); } if (piece) m._poc_kind_spot(id, base, 0, 0, 0, 0); }
      for (const s of k.spots ?? []) m._poc_kind_spot(id, ...s); if (k.aura) m._poc_kind_aura(id, k.aura);
      if (k.armed) m._poc_kind_armed(id, ...k.armed);
      if (k.fight) { const f = k.fight; withBytes(new Int32Array(f.blows).buffer, p => m._poc_kind_fight(id, f.draw, f.keys, f.more, f.shock, f.shockKeys, f.die, f.dieKeys, p, f.blows.length)); }
    }
    files_.clear();
    const byTexture = new Map();
    dirs.forEach(([dir, cls], i) => { const name = m.UTF8ToString(m._poc_mesh_texture(base0 + i)).split('\\').pop().toLowerCase(); if (name.startsWith('hide')) return; const key = (cls !== undefined && skin(cls, name)) || dir + name; byTexture.has(key) ? byTexture.get(key).push(base0 + i) : byTexture.set(key, [base0 + i]); });
    await Promise.all([...byTexture].map(async ([key, meshes]) => {
      const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga');
      try { const t = await texture(key); for (const i of meshes) m._poc_mesh_use(i, t, crystal.has(i) ? 3 : bright.has(i) || BRIGHT.test(base.split('/').pop()) ? 2 : tga ? 1 : 0); } catch { if (!missing.includes(key)) missing.push(key); }
    }));
    return ids;
  }

  // Um tipo (classe ou 256 + número do monstro) é carregado uma vez, quando aparece ou quando o mapa pede antes.
  const types = new Map();
  const type = t => {
    if (!types.has(t)) { const k = t < 256 ? CLASSES[t] : MOBS[t - 256]; if (!k) { missing.push('tipo ' + t); m._poc_type(t, -1); types.set(t, Promise.resolve(-1)); } else types.set(t, loadCast([k]).then(([id]) => (m._poc_type(t, id), id), e => { missing.push('tipo ' + t); m._poc_type(t, -1); types.delete(t); throw e; })); }
    return types.get(t);
  };
  setInterval(() => { const t = m._poc_need(); if (t >= 0) type(t).catch(() => {}); }, 100);
  // Roupa: cada combinação de classe e peças vira um tipo próprio. As mais antigas que ninguém usa são soltas.
  const looks = new Map(), worn = new Map(); let items = null;
  const dressed = (cls, ids) => {
    ids = tidy(ids); const key = cls + ':' + ids; let l = looks.get(key); if (l) { looks.delete(key); looks.set(key, l); return l; }
    l = (async () => { items ??= fetch('/api/outfits').then(r => { if (!r.ok) throw new Error('/api/outfits'); return r.json(); }).catch(e => { items = null; throw e; }); const [id] = await loadCast([outfit(cls, CLASSES[cls], ids.slice(0, 8), await items, ids.slice(8))]); l.id = id; return id; })();
    looks.set(key, l); l.catch(e => { missing.push('roupa ' + key + ': ' + e.message); looks.delete(key); });
    if (looks.size > 40) for (const [k, o] of looks) { if (looks.size <= 32) break; if (o.id === undefined || [...worn.values()].includes(k)) continue; looks.delete(k); m._poc_kind_drop(o.id); }
    return l;
  };
  // Veste um personagem que está à vista. Até a roupa chegar ele continua com a anterior.
  const dress = async (actor, ids) => {
    const cls = m._poc_type_of(actor); if (cls < 0 || cls > 15) return; ids = tidy(ids); const key = cls + ':' + ids; worn.set(actor, key);
    try { const [id] = await Promise.all([dressed(cls, ids), type(cls)]); await new Promise(requestAnimationFrame); if (worn.get(actor) === key) m._poc_dress(actor, id); } catch { /* fica com a roupa anterior */ }
  };
  const look = items => [...Array.from({ length: 8 }, (_, p) => items?.[p]?.id ?? 0xFFFF), ...Array.from({ length: 8 }, (_, p) => mark(items?.[p]))]; // casas 0 a 7 e o nível de cada uma, como a mensagem 9 do servidor
  const strip = actor => worn.delete(actor);
  // Item sozinho, para a mochila. Peças de armadura são modeladas sobre o corpo: usam o esqueleto do jogador, na altura de 0x014C3FB6.
  const HEIGHT = { 7: -160, 8: -100, 9: -50, 10: -70, 11: 0 }, goods = new Map();
  const good = (it, cls) => {
    const key = `${it.model.toLowerCase()}:${cls}:${step(mark(it))}`; if (!goods.has(key)) { const f = ITEM + it.model, g = it.id >> 9; goods.set(key, loadCast([{ skeleton: g >= 7 && g <= 11 ? PLAYER + 'player.bmd' : f, idle: 0, walk: 0, parts: [f], cls, glow: glow(it.id), lv: [[it.id, mark(it)]] }]).then(([id]) => id)); goods.get(key).catch(() => goods.delete(key)); }
    return goods.get(key);
  };
  // Devolve os pixels do item num retângulo de w x h pontos, com folga em volta; k são pixels por ponto e turn, o giro sob o ponteiro.
  const icon = (kind, it, w, h, pad, k, turn = null) => {
    const [px, py, ax, ay, az, scale] = it.pose ?? [.5, .5, 270, -10, 0, .5], W = Math.round((w + pad * 2) * k), H = Math.round((h + pad * 2) * k), at = m._poc_icon(kind, W, H, (pad + w * px) * k, (pad + h * py) * k, scale * k, ax, turn ?? ay, az, HEIGHT[it.id >> 9] ?? 0);
    return new ImageData(new Uint8ClampedArray(m.HEAPU8.slice(at, at + W * H * 4).buffer), W, H);
  };
  let digits, animals; // pássaros e peixes de Lorencia

  // Mapa: World{n} traz o chão, Object{n} traz os modelos. O mapa anterior é solto.
  let own = null, turn = Promise.resolve(); // texturas do mapa atual; um mapa de cada vez
  const cli = { world: 0, onprogress };
  // Etapas de uma carga: cada arquivo pronto empurra a barra dentro da faixa da etapa dele.
  const report = f => cli.onprogress?.(f), stage = (from, to, list) => { let n = 0; report(from); return Promise.all(list.map(p => p.finally(() => report(from + (to - from) * ++n / list.length)))); };
  const loadWorld = world => (turn = turn.catch(() => {}).then(() => (cli.world = 0, openWorld(world))).then(() => { cli.world = world; }));
  // Mapa do jogo: além do cenário, traz antes de entrar todos os NPCs e monstros dele e as classes pedidas.
  const enterWorld = async (world, classes) => {
    const show = cli.onprogress; if (cli.world !== world) { cli.onprogress = f => show?.(f * .6); try { await loadWorld(world); } finally { cli.onprogress = show; } }
    digits ??= Promise.all(['Font_Damage', 'FontSC', 'font_miss'].map(n => texture('/assets/Interface/' + n + '.tga'))).then(t => m._fx_digits(...t)).catch(() => { digits = null; missing.push('Font_Damage'); });
    animals ??= loadCast([FISH, BIRD]).then(([a, b]) => m._poc_boids(a, b)).catch(() => { animals = null; });
    await stage(.6, 1, [animals, digits, ...classes.map(type), ...LORENCIA.map(n => type(256 + n).catch(() => {}))]);
  };
  // Enquanto o jogador escolhe o personagem, adianta os moradores de Lorencia, um de cada vez para não travar a tela.
  let warming = null; const warm = () => (warming ??= (async () => { for (const n of LORENCIA) await type(256 + n).catch(() => {}); })());
  async function openWorld(world) {
    m._fx_stop(); if (own) { m._world_reset(); own.forEach(t => m._poc_texture_free(t)); } own = [];
    const W = `/assets/World${world}/`, enc = W + 'EncTerrain' + world, O = `/assets/Object${world}/`;
    const need = async (url, f) => { if (!withBytes((await load(url)).bytes, f)) throw new Error(url + ': ' + m.UTF8ToString(m._world_error())); };
    await stage(0, .1, [need(enc + '.map', (p, n) => m._world_map(p, n)), need(enc + '.att', (p, n) => m._world_wall(p, n)), need(enc + '.obj', (p, n) => m._world_objects(p, n)), need(W + 'TerrainHeight.OZB', (p, n) => m._world_height(p, n))]);
    try { await need(W + 'TerrainLight.OZB', (p, n) => m._world_light(p, n)); } catch { missing.push('TerrainLight.OZB'); withBytes(new Uint8Array(58 + 3 * 65536).fill(255), (p, n) => m._world_light(p, n)); }
    const names = []; for (let t = m._world_next_type(-1); t >= 0; t = m._world_next_type(t)) { const n = m.UTF8ToString(m._world_model_name(world, t)); if (n && !(world === 1 && t >= 130 && t <= 133)) names.push([t, n]); } // 130 a 133: marcadores de efeito
    const bmds = await stage(.1, .4, names.map(([, n]) => load(O + n + '.bmd').catch(() => (missing.push(n + '.bmd'), null)))), meshDir = O;
    names.forEach(([t, n], i) => { if (bmds[i] && withBytes(bmds[i].bytes, (p, k) => m._world_model(world, t, p, k)) < 0) missing.push(n + ': ' + m.UTF8ToString(m._world_error())); });
    const tiles = ['TileGrass01', 'TileGrass02', 'TileGround01', 'TileGround02', 'TileGround03', 'TileWater01', 'TileWood01', ...[1, 2, 3, 4, 5, 6, 7].map(i => 'TileRock0' + i), ...Array.from({ length: 34 }, (_, i) => 'ExtTile' + String(i + 1).padStart(2, '0'))]; // ordem até TileRock07 lida de unpacked_main.exe, 0x01639767; ExtTile a partir de 14
    await stage(.4, .6, tiles.map(async (t, i) => { if (!m._world_tile_used(i)) return; try { const r = await load(W + t + '.OZJ', true, 256); withBytes(r.bytes, p => m._world_tile(i, p, r.w)); } catch { missing.push(t); } }));
    await Promise.all([1, 2].map(async i => { try { const t = withBytes((await load(W + `TileGrass0${i}.OZT`)).bytes, (p, n) => m._poc_texture_ozt(p, n)); if (t >= 0) { own.push(t); m._world_grass(i - 1, t); } } catch { /* nem todo mapa tem as duas gramas */ } }));
    m._world_ready();
    const by = new Map(); for (let i = 0; i < m._world_mesh_count(); i++) { const n = m.UTF8ToString(m._world_mesh_texture(i)).split('\\').pop().toLowerCase(); if (!n.startsWith('hide') && n !== 'bosbb.jpg') by.has(n) ? by.get(n).push(i) : by.set(n, [i]); }
    await stage(.6, .95, [...by].map(async ([n, list]) => {
      const base = n.replace(/\.[^.]+$/, ''), tga = n.endsWith('.tga');
      try { const r = await load(meshDir + base + (tga ? '.OZT' : '.OZJ'), !tga), t = withBytes(r.bytes, (p, k) => tga ? m._poc_texture_ozt(p, k) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw 0; own.push(t); for (const i of list) m._world_mesh_use(i, t, tga ? 1 : 0, BRIGHT.test(base) ? 1 : 0); }
      catch { missing.push(n); }
    }));
    if (world === 1) {
      const t = await Promise.all([['/assets/Effect/Fire01.OZJ', 0], ['/assets/Effect/smoke01.OZJ', 0], [W + 'leaf01.OZT', 1]].map(async ([u, tga]) => { const r = await load(u, !tga), t = withBytes(r.bytes, (p, k) => tga ? m._poc_texture_ozt(p, k) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw new Error(u); own.push(t); return t; }));
      m._fx_start(...t);
    }
    report(1);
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
  return Object.assign(cli, { m, info, load, texture, withBytes, loadCast, look, dressed, dress, strip, worn, good, icon, step, loadWorld, enterWorld, warm, type, bust, busy: () => { const b = m._world_busy(); return [b % 16 * 16 + 8, (b >> 4) * 16 + 8]; } });
}
