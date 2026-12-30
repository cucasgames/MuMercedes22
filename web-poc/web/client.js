// Cola fina entre o navegador e o WebAssembly.
import { prefs } from './prefs.js';
import criarCliente from '/dist/cliente.js';
import { faunaOf, LORENCIA, MOBS } from './mobs.js';
import { mark, typeOf } from './rules.js';
import { PETS, reins, rideOf } from './steeds.js';
import { flowOf, grassOf, lightOf, modelsOf, tilesOf, worldOf } from './pastas.js';
import { BANNER, bare, glow, outfit, place, skin, swings } from './outfit.js';

const PLAYER = '/assets/Player/', ITEM = '/assets/Item/', WEAR = '/assets/Item/:vestir/', wears = f => { const n = /\/Item\/(?:Helm|Armor|Pant|Glove|Boot)(?:Male|Elf)(\d+)/i.exec(f); return !!n && +n[1] <= 84; }, // elmo, armadura, calça, luva e bota de 0 a 83 buscam a textura em Player (0x0163BF65), depois em Item e em Item/texture (0x0162FC32)
  // as texturas dos itens vêm de Item/texture (0x01637F3F); as que não estão lá, do lado do modelo
  PARTS = ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'];
// Escala de cada classe no mundo: 0x01176938 no main.exe.
const SCALE = [.9, .9, .88, .95, .92, .9, 1.03, .9, .9, .9, .9, .99, .9, .9, .8, 1.1];
const cls = (n, idle, walk) => ({ scale: SCALE[n - 1], skeleton: PLAYER + 'player.bmd', idle, walk, fight: swings(n - 1, null, null), parts: PARTS.map(p => `${PLAYER}${p}Class${n}.bmd`) });
export const BULL = MOBS[0];
// As 16 classes, na ordem de ClassNumber (classdef.h).
export const CLASSES = Array.from({ length: 16 }, (_, i) => cls(String(i + 1).padStart(2, '0'), ...bare(i)));
// Corpo de cada evolução: 2NN, 3NN e 4NN; a 5ª usa os da 4ª e as que já começam na 2ª usam NN (0x0163AC05).
const BORN2 = new Set([3, 4, 6, 7]), body = t => { const c = t & 15, e = Math.min(3, t >> 4), k = CLASSES[c]; return !k || !e ? k : { ...k, cls: t, parts: e === 1 && BORN2.has(c) ? k.parts : k.parts.map(p => p.replace(/Class/, 'Class' + (e + 1))) }; };
export const CAST = [...CLASSES, BULL];

// Busto de cada classe na criação: giro Z e X, deslocamento da câmera e escala, da tabela em 0x0089FA8D do main.exe.
const BUST = [[-40, 0, 0, 0, 4.9], [-12, 0, 0, 0, 5], [5, 8, 4.8, 0, 8], [-13, 8, 0, 4.8, 5], [-18, 8, 0, 0, 5.1], [2, 2, 4.8, 0, 8], [0, 0, 2, -7.5, 5.1], [-2, 8, 4.8, -2, 8], [-2, 8, 10.8, 2.8, 8], [-2, 1, 10.8, -1, 8], [-2, 1, 10.8, -1, 5.2], [-2, 1, 14.8, 5, 7.6], [-2, 1, 10.8, 4, .078], [-2, 1, 10.8, 0, 8.6], [-2, 1, 14.8, 0, 7.6], [-2, 1, 12.8, -23, .19]];

// Malhas de luz: somadas à cena em vez de cobrir. O sufixo _R é a convenção do jogo; as demais foram escolhidas pela imagem (fundo preto).
const BRIGHT = /(_r|^light\d?|^light_\d+|^fire_\d+|^streetlight_brightness\d*|^candle2|^horse_drawn_03|^tile_space01|cloak\d*_glow\d*|^flareblue|^fire_15f_blue|^fire_sq|^lightmarks)$/;

// O brilho muda em +3, +5, +7, +9, +11, +13 e +15; níveis do mesmo degrau são iguais. As marcas de excelente e de conjunto (16 e 32) continuam.
// Limite de efeitos (janela de opções): os botões da tela dizem 5, 7, 9, 11 e 13, o maior nível cujo brilho aparece; o último não corta nada.
const dim = v => { const n = prefs.all.effectLimit; return n > 4 ? v : Math.min(v & 15, n * 2 + 3) | v & ~15; };
export const step = w => { const v = dim(w), lv = v & 15; return (lv < 3 ? 0 : lv === 15 ? 15 : Math.min(13, lv - 1 | 1)) | v & 48; };
const tidy = ids => [...ids.slice(0, 8), ...Array.from({ length: 8 }, (_, i) => { const v = dim(ids[8 + i] ?? 0); return i > 1 && i < 7 && (v & 15) > 9 ? v : step(v); })]; // nas peças da armadura vale o nível exato: a aura do conjunto muda de +10 a +15;
// Malhas que não recebem camada: pele, cabelo e as marcadas no nome com _R, _N ou _S.
const BARE = /^(skin|level|hqskin|hqlevel|hair|hqhair)|_[rhsn]*n[rhsn]*$/;

// Fora do corpo (bolsa, lojas, baú, chão) o cliente não desenha a parte do corpo que vem na peça: 0x01088149 a 0x010887BA; os nomes, em 0x00A4404E.
// Imagem que não está na pasta do modelo: o cliente usa a de mesmo nome já carregada por outro (0x00A031DB) e, por fim, a de Item.
// Malhas que o corpo inteiro nunca desenha (0x00F3D71F e 0x0108AB80): estes nomes e os com H na marca. Uma regra que cite a malha ainda a mostra.
const SECRET = /^(master10_center|lightning_4sq|fire_sq|s195)\.|_[rsn]*h[rsn]*\.[^.]+$/;
const ELSEWHERE = ['Effect', 'Skill', 'Monster', 'Item'].map(d => `/assets/${d}/`);
const FLESH = /^(skin_|level|hid|hair_|hqskin|hqlevel|hqhair|nude_)/;

export async function boot(canvas, cast = CAST, world = 1, onprogress = null) {
  const t0 = performance.now(), worker = new Worker('/decoder.js'), wait = new Map(); let seq = 0, hits = 0, files = 0;
  worker.onmessage = ({ data }) => { const [ok, no] = wait.get(data.id); wait.delete(data.id); files++; if (data.hit) hits++; data.error ? no(new Error(data.error)) : ok(data); };
  const load = (url, jpeg = false, size = 0) => new Promise((ok, no) => { wait.set(++seq, [ok, no]); worker.postMessage({ id: seq, url, jpeg, size }); });

  const m = await criarCliente();
  const tInit = performance.now();
  m._poc_smooth(matchMedia('(pointer:coarse)').matches ? 0 : 1);
  if (!m.ccall('poc_init', 'number', ['string'], ['#' + canvas.id])) throw new Error('WebGL2 indisponível');
  const withBytes = (buf, f) => { const u = new Uint8Array(buf), p = m._malloc(u.length); m.HEAPU8.set(u, p); try { return f(p, u.length); } finally { m._free(p); } };

  const skeletons = new Map(), missing = [], check = n => { if (n < 0) throw new Error(m.UTF8ToString(m._poc_error())); return n; };

  const CARD = /ability(option|skill)_5th_icon$/, grays = new Map(), sheets = new Map();
  // Texturas de personagens e itens ficam guardadas: a mesma peça aparece na mochila, no corpo e em vários jogadores.
  const textures = new Map(), texture = key => {
    if (!textures.has(key)) textures.set(key, (async () => { const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga'), ext = tga ? '.OZT' : '.OZJ', from = d => load(d + base.split('/').pop() + ext, !tga), r = await (base.startsWith(WEAR) ? from(PLAYER).catch(() => from(ITEM)).catch(() => from(ITEM + 'texture/')) : base.startsWith(ITEM) ? load(base.replace(ITEM, ITEM + 'texture/') + ext, !tga).catch(() => load(base + ext, !tga)).catch(() => from(PLAYER)) : load(base + ext, !tga)), t = withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(p, n) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw new Error(key); return t; })());
    return textures.get(key);
  };
  // Brilho por nível, lido do main.exe por tools/shine.mjs: cor da base e camadas (1 CHROME, 2 METAL, 3 CHROME2, 4 CHROME4). As imagens de cada camada: RenderMesh, 0x01089C74.
  const FOLDER = { item: 'Item', effect: 'Effect', monster: 'Monster', npc: 'NPC', player: 'Player', skill: 'Skill', object: 'Object', interface: 'Interface', logo: 'Logo' };
  const GLARE = ['Flare', 'Magic_Ground1', 'shiny04', 'pin_lights', 'shiny05', 'flare01', 'flareRed', 'JointLaser01']; // na ordem de Glare, em fx.h
  let shine = null; const loadShine = () => (shine ??= Promise.all([fetch('/shine.json').then(r => { if (!r.ok) throw new Error('/shine.json'); return r.json(); }), ...['Chrome01', 'Shiny01', 'Chrome02'].map(n => texture('/assets/Effect/' + n + '.jpg')), texture(ITEM + 'rgb_mix.jpg'), ...GLARE.map(n => texture('/assets/Effect/' + n + '.jpg'))]).then(([j, ...t]) => { m._poc_waves(...t.slice(0, 4)); t.slice(4).forEach((n, i) => m._fx_glare(i, n)); return j; }).catch(e => { shine = null; throw e; }));
  const picture = file => '/assets/' + file.replace(/^(Data\/)?/, '').replace(/^Item\/texture\//i, 'Item/').toLowerCase().replace(/^([a-z]+)\//, (_, d) => (FOLDER[d] ?? d) + '/'); // caminho no main.exe -> arquivo servido
  async function loadCast(cast) {
    const lit = cast.some(k => k.lv?.some(l => l) || k.coat?.some(r => r[1] && r[1] < 9) || k.attach?.some(a => a.id !== undefined || a.lv >= 3)) ? await loadShine() : null, rules = new Map(), plan = (id, loose) => { const r = loose && lit?.bag[id] || lit?.body[id]; return r ? r.map(([at, wave, a, b, c, t]) => [at, wave, a, b, c, t ? lit.textures[t] : '']) : null; };
    // Camadas de um item: as do nível e, por cima, a do excelente (6) ou a do conjunto (5). Asa não tem a do excelente.
    const setOf = (id, v) => { if (!lit || !(v >= 3)) return null; const lv = Math.min(13, step(v) & 15), base = lv && lit.items[id] ? lit.sets[lit.items[id][(lv - 3) / 2]] : [0]; return v & 16 && id >> 9 < 12 ? [...base, [6, -1, 1, 1, 1]] : v & 32 && lit.ancient[id] ? [...base, [5, -1, ...lit.ancient[id]]] : base; };
    const files_ = new Map(), get = url => { if (!files_.has(url)) files_.set(url, load(url)); return files_.get(url); };
    const urls = [...new Set(cast.flatMap(k => [k.skeleton, ...k.parts, ...(k.attach ?? []).map(a => a.file)]))], bytes = new Map((await Promise.all(urls.map(get))).map((r, i) => [urls[i], r.bytes]));
    const dirs = [], bright = new Set(), crystal = new Set(), coats = new Map(), bare = new Map(), base0 = m._poc_mesh_count(), ids = []; // daqui até as texturas não há espera: duas cargas não se misturam
    const glaze = (mesh, i, [tint, ...list]) => { if (BARE.test(m.UTF8ToString(m._poc_mesh_texture(mesh)).split('\\').pop().toLowerCase().replace(/\.[^.]+$/, ''))) return; m._poc_mesh_tint(mesh, tint); for (const [wave, at, ...rgb] of list) if (at < 0 || at === i) m._poc_mesh_layer(mesh, wave, ...rgb); };
    const skeleton = url => { if (!skeletons.has(url)) skeletons.set(url, withBytes(bytes.get(url), (p, n) => check(m._poc_skeleton(p, n)))); return skeletons.get(url); };
    for (const k of cast) {
      const id = check(m._poc_kind(skeleton(k.skeleton), k.idle, k.walk, k.scale ?? 1, k.idleKeys ?? 0, k.walkKeys ?? 0, k.z ?? 0)); ids.push(id);
      for (const [part, base, light = -1, set, piece, hide, own] of [...k.parts.map((p, i) => [p, 0, k.coat ? -1 : k.glow, k.lv?.[i] && setOf(...k.lv[i]), false, i || k.coat ? undefined : k.hide, k.lv?.[i]?.[0]]), ...(k.attach ?? []).map(a => [a.file, withBytes(place(a).buffer, p => check(m._poc_attach(id, skeleton(a.file), p, a.keys ?? 1))), a.glow, a.piece ? null : setOf(a.id, a.lv), a.piece, undefined, a.id])]) { const n = withBytes(bytes.get(part), (p, n) => check(m._poc_part(id, p, n, base))), rule = piece ? null : plan(own, k.loose); if (k.coat && part === k.parts[0]) { const at = base0 + dirs.length; coats.set(at, k.coat); for (let i = 0; i < n; i++) bare.set(at + i, k.coat.some(r => r[0] === i && !r[1])); } for (let i = 0; i < n; i++) { const file = m.UTF8ToString(m._poc_mesh_texture(base0 + dirs.length)).split('\\').pop().toLowerCase(); if (k.loose && FLESH.test(file) || !k.coat && !k.glows && SECRET.test(file) && !rule?.some(r => r[0] === i)) { dirs.push(null); continue; } if (rule) rules.set(base0 + dirs.length, rule.filter(r => r[0] === -1 || r[0] === i || r[0] === m.UTF8ToString(m._poc_mesh_texture(base0 + dirs.length)).split('\\').pop().toLowerCase().replace(/\.[^.]+$/, ''))); if (i === light || light === -2) bright.add(base0 + dirs.length); if (set) glaze(base0 + dirs.length, i, set); if (piece) { crystal.add(base0 + dirs.length); for (const w of [7, 8, 4]) m._poc_mesh_layer(base0 + dirs.length, w, 1, 1, 1); } dirs.push(i === hide || hide === -2 ? null : [/^\/?(assets\/)?Monster\/Monster7[123]\.bmd$/i.test(part.replace(/^\/assets\//, '')) ? '/assets/NPC/' : wears(part) ? WEAR : part.slice(0, part.lastIndexOf('/') + 1), k.cls, k.loose, k.rename]); /* guardas do Chaos Castle usam as peles de Npc: 0x01619EA0 */ } if (piece) m._poc_kind_spot(id, base, 0, 0, 0, 0); }
      for (const s of k.spots ?? []) m._poc_kind_spot(id, ...s); if (k.aura) m._poc_kind_aura(id, k.aura);
      if (k.moves) withBytes(new Float32Array(k.moves.flat(2)).buffer, p => m._poc_kind_moves(id, p));
      if (k.fight) { const f = k.fight; withBytes(new Int32Array(f.blows).buffer, p => m._poc_kind_fight(id, f.draw, f.keys, f.more, f.shock, f.shockKeys, f.die, f.dieKeys, p, f.blows.length)); }
    }
    files_.clear();
    const byTexture = new Map();
    dirs.forEach((d, i) => { if (!d) return; const [dir, cls, loose, rename] = d, own = m.UTF8ToString(m._poc_mesh_texture(base0 + i)).split('\\').pop().toLowerCase(), name = rename?.[own] ?? own; if (name.startsWith('hide')) return; const key = (cls !== undefined && skin(cls, name)) || (loose && name.startsWith('field_') ? '!' : '') + dir + name; byTexture.has(key) ? byTexture.get(key).push(base0 + i) : byTexture.set(key, [base0 + i]); });
    await Promise.all([...byTexture].map(async ([key, meshes]) => {
      if (key[0] === '!') { key = key.slice(1); const own = key.replace('field_', '').replace(/\.[^.]+$/, '.tga'); if (await texture(own).then(() => true, () => false)) key = own; } // "field_X" veste; na bolsa entra a imagem "X.tga" (0x00A441D2)
      const base = key.replace(/\.[^.]+$/, ''), tga = key.endsWith('.tga');
      try { const t = await texture(key).catch(e => ELSEWHERE.reduce((p, d) => p.catch(() => texture(d + key.split('/').pop())), Promise.reject(e))).catch(() => { throw new Error(key); });
        if (CARD.test(base)) { grays.set(t, await texture(base.replace('_5th_icon', '_non_5th_icon') + '.jpg')); for (const i of meshes) { m._poc_mesh_cell(i); sheets.set(ids[0], t); } } for (const i of meshes) m._poc_mesh_use(i, t, crystal.has(i) || rules.has(i) && !rules.get(i).some(r => !r[1]) ? 3 : bare.has(i) ? (bare.get(i) ? (tga ? 1 : 0) : 3) : bright.has(i) || BRIGHT.test(base.split('/').pop()) ? 2 : tga ? 1 : 0); } catch { if (!missing.includes(key)) missing.push(key); }
    }));
    await Promise.all(cast.flatMap((k, i) => (k.capes ?? []).map(async ([file, ...v]) => { const t = await texture(file).catch(() => { if (!missing.includes(file)) missing.push(file); return -1; }); if (t >= 0) withBytes(new Float32Array(v).buffer, p => m._poc_kind_cape(ids[i], t, t, p)); })));
    // Malha normal com imagem trocada pela regra.
    await Promise.all([...rules].flatMap(([mesh, list]) => list.filter(r => !r[1] && r[5]).map(async r => { const key = picture(r[5]); try { m._poc_mesh_use(mesh, await texture(key), key.endsWith('.tga') ? 1 : 0); } catch { if (!missing.includes(key)) missing.push(key); } })));
    // Camadas do próprio item, na ordem do cliente. Só a segunda vez da malha normal é que muda o desenho.
    await Promise.all([...rules].flatMap(([mesh, list]) => list.filter(r => r[1]).map(async ([, wave, a, b, c, file]) => { let t = -1; if (file) { const key = picture(file); try { t = await texture(key); } catch { if (!missing.includes(key)) missing.push(key); return; } } m._poc_mesh_coat(mesh, wave, a, b, c, t); })));
    // Monstro ou NPC com desenho próprio: [malha, camada, r, g, b, imagem, mínimo do pulso, ritmo, deslize U e V, opacidade, luz do lugar].
    for (const [at, list] of coats) {
      const tex = await Promise.all(list.map(r => r[5] ? texture(picture(r[5])).catch(() => { if (!missing.includes(r[5])) missing.push(r[5]); return null; }) : -1));
      list.forEach(([i, wave, r, g, b, file, lo, speed, u, v, alpha, lum], n) => { const t = tex[n], mesh = at + i; if (t === null) return; if (wave) { withBytes(new Float32Array([r, g, b, alpha, lo, 1, speed, 0, wave > 2 && wave < 6 ? 0 : lum]).buffer, p => m._poc_mesh_glow(mesh, wave, t, p)); if (u || v) m._poc_layer_slide(u, v); } else { if (t >= 0) m._poc_mesh_use(mesh, t, /\.tga$/i.test(file) ? 1 : 0); if (u || v) m._poc_mesh_slide(mesh, u, v); } });
    }
    // MUUN: malhas de brilho na ordem do cliente. Sem o corpo inteiro, só aparece o que está na lista.
    for (const k of cast) if (k.glows) {
      const rows = k.glows.filter(r => r[0] >= 0 && r[0] < dirs.length), file = f => texture(ITEM + f.split('/').pop().toLowerCase().replace(/\.jpeg$/, '.jpg')).catch(() => { if (!missing.includes(f)) missing.push(f); return null; }), tex = await Promise.all(rows.map(r => r[11] ? file(r[11]) : -1));
      if (!k.whole) dirs.forEach((_, i) => { if (!rows.some(r => r[0] === i && !r[1])) m._poc_mesh_mode(base0 + i, 3); });
      rows.forEach((r, n) => { if (tex[n] === null) return; if (r[1]) withBytes(new Float32Array(r.slice(2, 11)).buffer, p => m._poc_mesh_glow(base0 + r[0], r[1], tex[n], p)); else if (tex[n] >= 0) m._poc_mesh_use(base0 + r[0], tex[n], /\.tga$/i.test(r[11]) ? 1 : 0); });
    }
    return ids;
  }

  // Um tipo (classe ou 256 + número do monstro) é carregado uma vez, quando aparece ou quando o mapa pede antes.
  const types = new Map();
  const type = t => {
    if (!types.has(t)) { const k = t < 256 ? body(t) : MOBS[t - 256]; if (!k) { missing.push('tipo ' + t); m._poc_type(t, -1); types.set(t, Promise.resolve(-1)); } else types.set(t, loadCast([k]).then(([id]) => (m._poc_type(t, id), t > 255 && (m.chefe?.(t - 256), m.vivo ? m.vivo(t - 256, id) : (m.vivos ??= []).push([t - 256, id])), id), e => { missing.push('tipo ' + t); m._poc_type(t, -1); types.delete(t); throw e; })); }
    return types.get(t);
  };
  setInterval(() => { const t = m._poc_need(); if (t >= 0) type(t).catch(() => {}); }, 100);
  // Roupa: cada combinação de classe e peças vira um tipo próprio. As mais antigas que ninguém usa são soltas.
  const looks = new Map(), worn = new Map(); let items = null;
  const dressed = (cls, ids) => {
    ids = tidy(ids); const key = cls + ':' + ids; let l = looks.get(key); if (l) { looks.delete(key); looks.set(key, l); return l; }
    l = (async () => { items ??= fetch('/api/outfits').then(r => { if (!r.ok) throw new Error('/api/outfits'); return r.json(); }).catch(e => { items = null; throw e; }); const [id] = await loadCast([outfit(cls, body(cls), ids.slice(0, 8), await items, ids.slice(8))]); l.id = id; return id; })();
    looks.set(key, l); l.catch(e => { missing.push('roupa ' + key + ': ' + e.message); looks.delete(key); });
    if (looks.size > 40) for (const [k, o] of looks) { if (looks.size <= 32) break; if (o.id === undefined || [...worn.values()].includes(k)) continue; looks.delete(k); m._poc_kind_drop(o.id); }
    return l;
  };
  // Veste um personagem que está à vista. Até a roupa chegar ele continua com a anterior.
  const dress = async (actor, ids) => {
    const cls = m._poc_type_of(actor); if (cls < 0 || cls > 255) return; ids = tidy(ids); const key = cls + ':' + ids; worn.set(actor, key);
    try { const [id] = await Promise.all([dressed(cls, ids), type(cls)]); await new Promise(requestAnimationFrame); if (worn.get(actor) === key) m._poc_dress(actor, id); } catch { /* fica com a roupa anterior */ }
  };
  const look = items => [...Array.from({ length: 8 }, (_, p) => items?.[p]?.id ?? 0xFFFF), ...Array.from({ length: 8 }, (_, p) => mark(items?.[p]))]; // casas 0 a 7 e o nível de cada uma, como a mensagem 9 do servidor
  // Montaria, ajudante e espírito: ids do item (0xFFFF: nenhum) e a cor do Fenrir. Cada modelo é carregado uma vez.
  const beasts = new Map(), beast = r => { const key = r.key ?? r.file; if (!beasts.has(key)) { const p = loadCast([{ skeleton: r.file, glow: r.glow, idle: 0, walk: r.walk ?? 0, scale: r.scale, parts: [r.file], glows: r.glows, whole: r.whole }]).then(([id]) => id); beasts.set(key, p); p.catch(e => { missing.push('montaria ' + r.file + ': ' + e.message); beasts.delete(key); }); } return beasts.get(key); }, led = new Map();
  let herd; const mount = async (actor, [steed, helper, soul, color, ...two], ids, shown = 0) => {
    for (const i of [0, 1, 2]) m._poc_muun_shy(actor, 2 + i, i !== shown); for (const i of [0, 1, 2]) muun(actor, i, two[i] ?? 0xFFFF); const key = [steed, helper, soul, color].join(), cls = m._poc_type_of(actor); if (cls < 0 || cls > 255) return; led.set(actor, key); const r = rideOf(steed, color), pets = [PETS[helper], PETS[soul]];
    try {
      const [n, ...k] = await Promise.all([r ? beast(r) : -1, ...pets.map(p => p ? beast(p) : -1)]); items ??= fetch('/api/outfits').then(r => r.json()); const kit = await items, at = p => ids[p] === 0xFFFF || !kit[ids[p]] ? null : [ids[p], kit[ids[p]][1]]; if (led.get(actor) !== key) return;
      const seat = new TextEncoder().encode((r?.seat ?? '') + '\0'), f = new Uint8Array(new Float32Array(r?.rates ?? Array(8).fill(0)).buffer), a = new Uint8Array(new Int32Array(reins(cls & 15, at(0), at(1))).buffer); withBytes(f, F => withBytes(a, A => withBytes(seat, s => m._poc_ride(actor, n, s, r?.z ?? 0, F, A, r?.own ?? 0)))); const shine = r?.shine ? await Promise.all(['lighting_mega01.jpg', 'lighting_mega02.jpg', 'flare01.jpg'].map(effect)) : [-1, -1, -1]; if (led.get(actor) !== key) return; withBytes(new Float32Array(r?.shine ?? Array(6).fill(0)).buffer, p => m._poc_ride_shine(actor, ...(shine.includes(-1) ? [-1, -1, -1] : shine), p)); pets.forEach((p, i) => m._poc_pet(actor, i, k[i], p?.way ?? 0, p?.keys ?? 0, p?.plus ?? 0, p?.speed ?? 0, p?.high ?? 0, p?.own ?? 0, p?.halt ? 1 : 0));
    } catch { /* continua a pé até o modelo chegar */ }
  };
  // MUUN em uso: modelo, tamanho, lugar e ritmos vêm de Data/Local/muunrenderinfo.bmd.
  const effect = f => texture('/assets/Effect/' + f.toLowerCase()).catch(() => texture(ITEM + f.toLowerCase())).catch(() => { if (!missing.includes(f)) missing.push(f); return -1; });
  const paired = new Map(), muun = async (actor, i, id) => {
    const at = actor + ':' + i; if ((paired.get(at) ?? 0xFFFF) === id && (id === 0xFFFF || m._poc_muun_act(actor, 2 + i) >= 0)) return; /* a pessoa pode ter sumido e voltado, sem o bicho */ paired.set(at, id); const none = new Float32Array(8); if (id === 0xFFFF) return withBytes(new Uint8Array(none.buffer), p => m._poc_muun(actor, 2 + i, -1, p));
    try { herd ??= fetch('/api/muuns').then(r => r.json()); const r = (await herd)[id]; if (!r) return; const [img, ...mote] = r[12], n = await beast({ key: 'muun' + id, file: ITEM + r[0], scale: r[1], glows: r[11], whole: r[10] }), dust = mote[1] ? await effect(img) : -1; if (paired.get(at) !== id) return; withBytes(new Float32Array(r.slice(2, 10)).buffer, p => m._poc_muun(actor, 2 + i, n, p)); if (dust >= 0) withBytes(new Float32Array([...mote, /\.tga$/i.test(img) ? 1 : 0]).buffer, p => m._poc_muun_motes(actor, 2 + i, dust, p)); } catch { paired.delete(at); }
  };
  const strip = actor => (led.delete(actor), paired.delete(actor + ':0'), paired.delete(actor + ':1'), paired.delete(actor + ':2'), worn.delete(actor));
  // Item sozinho, para a mochila. Peças de armadura são modeladas sobre o corpo: usam o esqueleto do jogador, na altura de 0x014C3FB6.
  const HEIGHT = { 7: -160, 8: -100, 9: -50, 10: -70, 11: 0 }, goods = new Map();
  const good = (it, cls) => {
    const key = `${it.id}:${cls}:${step(mark(it))}`; if (!goods.has(key)) { const g = it.id >> 9; goods.set(key, loadShine().then(j => { const f = j.swap[it.id] ? PLAYER + j.swap[it.id] : ITEM + it.model; return loadCast([{ loose: true, skeleton: g >= 7 && g <= 11 ? PLAYER + 'player.bmd' : f, idle: 0, walk: 0, parts: [f], cls, glow: glow(it.id), lv: [[it.id, mark(it)]] }]); }).then(([id]) => id)); goods.get(key).catch(() => goods.delete(key)); }
    return goods.get(key);
  };
  // Devolve os pixels do item num retângulo de w x h pontos, com folga em volta; k são pixels por ponto e turn, o giro sob o ponteiro.
  // Cartas da 5ª classe: o modelo é o mesmo e muda a casa da folha AbilityOption_5th_Icon ou AbilitySkill_5th_Icon (40 x 56, 25 por linha); a folha non é a de quem não tem a carta.
  const CARD_ROW = 25, CARD_U = 40 / 1024, CARD_V = 56 / 1024;
  const icon = (kind, it, w, h, pad, k, turn = null) => {
    if (it.cell !== undefined) m._poc_cell(it.cell % CARD_ROW * CARD_U, Math.floor(it.cell / CARD_ROW) * CARD_V, it.gray ? grays.get(sheets.get(kind)) ?? -1 : -1); else m._poc_cell(0, 0, -1);
    const [px, py, ax, ay, az, scale] = it.pose ?? [.5, .5, 270, -10, 0, .5], W = Math.round((w + pad * 2) * k), H = Math.round((h + pad * 2) * k), at = m._poc_icon(kind, W, H, (pad + w * px) * k, (pad + h * py) * k, scale * k, ax, turn ?? ay, az, HEIGHT[it.id >> 9] ?? 0);
    return new ImageData(new Uint8ClampedArray(m.HEAPU8.slice(at, at + W * H * 4).buffer), W, H);
  };
  let digits; const zoo = new Map(); // bichos já carregados, por modelo

  // Mapa: World{n} traz o chão, Object{n} traz os modelos. O mapa anterior é solto.
  let own = null, turn = Promise.resolve(); // texturas do mapa atual; um mapa de cada vez
  const cli = { world: 0, onprogress };
  // Etapas de uma carga: cada arquivo pronto empurra a barra dentro da faixa da etapa dele.
  const report = f => cli.onprogress?.(f), stage = (from, to, list) => { let n = 0; report(from); return Promise.all(list.map(p => p.finally(() => report(from + (to - from) * ++n / list.length)))); };
  const loadWorld = (world, room = null) => (turn = turn.catch(() => {}).then(() => (cli.world = 0, cli.room = null, openWorld(world, room))).then(() => { cli.world = world; cli.room = room && JSON.stringify(room); }));
  // Mapa do jogo: além do cenário, traz antes de entrar todos os NPCs e monstros dele e as classes pedidas.
  const enterWorld = async (world, classes, kinds = [], room = null) => {
    const show = cli.onprogress; if (cli.world !== world || cli.room !== (room && JSON.stringify(room))) { cli.onprogress = f => show?.(f * .6); try { await loadWorld(world, room); } finally { cli.onprogress = show; } }
    digits ??= Promise.all(['Font_Damage', 'FontSC', 'font_miss'].map(n => texture('/assets/Interface/' + n + '.tga'))).then(t => m._fx_digits(...t)).catch(() => { digits = null; missing.push('Font_Damage'); });
    const f = faunaOf(world - 1), fauna = Promise.all((f?.cast ?? []).map(([, k]) => { const n = k.skeleton; if (!zoo.has(n)) zoo.set(n, loadCast([k]).then(([id]) => id)); return zoo.get(n); })).then(ids => { ids.forEach((id, i) => m._poc_boid(f.cast[i][0], id)); if (f && world !== 1) m._fx_fauna(...f.set); }).catch(() => { zoo.clear(); missing.push('bichos'); });
    await stage(.6, 1, [fauna, digits, ...classes.map(type), ...kinds.map(n => type(256 + n).then(id => { const on = MOBS[n]?.maps; if (on) m._poc_type(256 + n, on.includes(world - 1) ? id : -1); }).catch(() => {}))]);
  };
  // Enquanto o jogador escolhe o personagem, adianta os moradores de Lorencia, um de cada vez para não travar a tela.
  let warming = null; const warm = () => (warming ??= (async () => { for (const n of LORENCIA) await type(256 + n).catch(() => {}); })());
  // Regras de desenho de cada objeto, lidas do main.exe: tools/objetos.cjs. Um número aponta para outro mapa de regras iguais.
  let rules; const ruleOf = async map => { rules ??= fetch('/objetos.json').then(r => r.json()); const all = await rules, r = all[map]; return (typeof r === 'number' ? all[r] : r) ?? {}; };
  // O vale de Loren tem dois cenários: em paz e durante o cerco, com os destroços. As malhas são as mesmas; mudam as regras.
  let siege = false, castle = null; const setRule = (r, from, k) => { const [mode, lum, U, V, a, ru, rv] = (r[k - from] ?? r['*'] ?? [1, 1, 0, 0, 1]) || [0, 1, 0, 0, 1], own = ru !== undefined && /_([rhsn]|dc|dt)*r([rhsn]|dc|dt)*\.[^.]+$/i.test(m.UTF8ToString(m._world_mesh_texture(k))), u = own ? ru : U, v = own ? rv : V; /* só a imagem com _R desliza */ withBytes(new Uint8Array(Float32Array.from([].concat(lum)).buffer), (p, n) => m._world_mesh_rule(k, mode, u, v, a, p, n / 4)); };
  function siegeScene(on) { siege = on; if (!castle) return; for (const [t, from, to] of castle.models) for (let k = from; k < to; k++) setRule((on ? castle.war : castle.peace)[t] ?? {}, from, k); for (const u of castle.uses) m._world_mesh_use(...u); }
  // Imagem com transparência (OZT: 4 bytes repetidos e um TGA), esticada para 256 x 256, que é o tamanho de um piso.
  const flat = buf => { const d = new Uint8Array(buf), v = new DataView(buf), w = v.getUint16(16, true), h = v.getUint16(18, true), b = d[20] >> 3, top = d[21] & 32, at = 22 + d[4], o = new Uint8Array(262144); for (let y = 0; y < 256; y++) for (let x = 0; x < 256; x++) { const r = y * h >> 8, s = at + ((top ? r : h - 1 - r) * w + (x * w >> 8)) * b, q = (y * 256 + x) * 4; o[q] = d[s + 2]; o[q + 1] = d[s + 1]; o[q + 2] = d[s]; o[q + 3] = b === 4 ? d[s + 3] : 255; } return { bytes: o, w }; };
  // room: sala do Labirinto (mapa 115), um recorte de outro mapa; o chão, os objetos e as regras vêm de lá, as paredes e a luz de World116 (0x00BB03F8).
  async function openWorld(world, room = null) {
    m._fx_stop(); if (own) { m._world_reset(); own.forEach(t => m._poc_texture_free(t)); } own = []; const map = room ? room.map : world - 1, folder = worldOf(map), rule = { ...await ruleOf(map) }; m._world_open(room ? 115 : map); castle = !room && map === 30 ? { peace: rule, war: await ruleOf('cerco'), models: [], uses: [] } : null; if ((map >= 11 && map <= 17) || map === 52) delete rule[9], delete rule[10]; // tábuas da ponte: o main.exe as esconde até a ponte baixar (0x0160FC91)
   
    const W = `/assets/World${folder}/`, enc = W + 'EncTerrain' + folder, dir = t => `/assets/Object${modelsOf(map, t)}/`;
    const need = async (url, f) => { if (!withBytes((await load(url)).bytes, f)) throw new Error(url + ': ' + m.UTF8ToString(m._world_error())); };
    const L = room ? '/assets/World116/' : W; await stage(0, .1, [need(enc + '.map', (p, n) => m._world_map(p, n)), need(room ? L + 'EncTerrain116.att' : enc + '.att', (p, n) => m._world_wall(p, n)), need(enc + '.obj', (p, n) => m._world_objects(p, n)), need(W + 'TerrainHeight.OZB', (p, n) => m._world_height(p, n))]);
    if (room) m._world_clip(room.sx - 14, room.sy - 7, room.ex - room.sx + 29, room.ey - room.sy + 15, (room.ex + 14.5) * 100, (room.ey + 7.5) * 100);
    try { await need(L + lightOf(map), (p, n) => m._world_light(p, n)); } catch { missing.push(L + lightOf(map)); withBytes(new Uint8Array(58 + 3 * 65536).fill(255), (p, n) => m._world_light(p, n)); }
    const hidden = r => r && r['*'] === 0 && Object.keys(r).every(k => k === '*' || k === 'speed' || r[k] === 0), names = []; for (let t = m._world_next_type(-1); t >= 0; t = m._world_next_type(t)) { const n = m.UTF8ToString(m._world_model_name(folder, t)); if (n && !(hidden(rule[t]) && (!castle || hidden(castle.war[t])))) names.push([t, n]); } // o que o cliente nunca desenha não é baixado
    const bmds = await stage(.1, .4, names.map(([t, n]) => load(dir(t) + n + '.bmd').catch(() => (missing.push(dir(t) + n + '.bmd'), null))));
    names.forEach(([t, n], i) => {
      const from = m._world_mesh_count(), r = rule[t]; if (!bmds[i]) return; if (withBytes(bmds[i].bytes, (p, k) => m._world_model(world, t, p, k)) < 0) return missing.push(n + ': ' + m.UTF8ToString(m._world_error())); m._world_speed(t, r?.speed ?? .16);
      if (r) for (let k = from; k < m._world_mesh_count(); k++) setRule(r, from, k); castle?.models.push([t, from, m._world_mesh_count()]);
    });
    m._world_tiles(); await stage(.4, .6, tilesOf(map).map(async (f, i) => { if (!m._world_tile_used(i)) return; try { const tga = f.endsWith('.OZT'), r = tga ? flat((await load('/assets/' + f)).bytes) : await load('/assets/' + f, true, 256); withBytes(r.bytes, p => m._world_tile(i, p, r.w)); } catch { missing.push(f); } }));
    await Promise.all(grassOf(map).map(async ({ layer, file, add }) => { if (!m._world_tile_used(layer) || !(await rules).capim.includes(file.toLowerCase())) return; const tga = file.endsWith('.OZT'), r = await load('/assets/' + file, !tga), t = withBytes(r.bytes, (p, n) => tga ? m._poc_texture_ozt(p, n) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) return missing.push(file); own.push(t); m._world_grass(layer, t, tga ? new DataView(r.bytes).getUint16(18, true) : r.h, +add); }));
    for (const f of flowOf(map)) m._world_flow(...f);
    m._world_ready(); m._poc_medium([7, 24, 25, 26, 27, 28, 29, 36, 128, 129, 130].includes(map) ? 2 : map === 132 ? 3 : 0); m._magic_scenery(); m.mapa = map; m.cenario?.(map);
    const by = new Map(), mdir = dir(-1); for (let i = 0; i < m._world_mesh_count(); i++) { const n = m.UTF8ToString(m._world_mesh_texture(i)).split('\\').pop().toLowerCase(); if (!n.startsWith('hide') && n !== 'bosbb.jpg') by.has(n) ? by.get(n).push(i) : by.set(n, [i]); }
    await stage(.6, .95, [...by].map(async ([n, list]) => {
      const base = n.replace(/\.[^.]+$/, ''), tga = n.endsWith('.tga'), mark = /_([rhsn]|dc|dt)+$/.exec(base)?.[0] ?? ''; if (mark.includes('h')) return; // marcas no nome da imagem: R soma à cena, H esconde (0x00F3D71F)
      try { const r = await load(mdir + base + (tga ? '.OZT' : '.OZJ'), !tga), t = withBytes(r.bytes, (p, k) => tga ? m._poc_texture_ozt(p, k) : m._poc_texture_rgba(p, r.w, r.h)); if (t < 0) throw 0; own.push(t); for (const i of list) { const u = [i, t, tga ? 1 : 0, +mark.includes('r')]; m._world_mesh_use(...u); castle?.uses.push(u); } }
      catch { missing.push(mdir + n); }
    }));
    if (castle && siege) siegeScene(true);
    if (world === 1 && !room) {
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
  // Capa dos times do Battle Soccer, buscada na primeira partida.
  let flags = null; const banner = () => flags ??= Promise.all([texture(BANNER[0]), texture(BANNER[1])]).then(([a, b]) => withBytes(new Float32Array(BANNER[2]).buffer, p => m._poc_banner(a, b, p)), () => { flags = null; missing.push(BANNER[0]); });
  if (cast.length) await loadCast(cast); if (world) await loadWorld(world);
  const now = performance.now() - t0;
  const info = { modelReady: now, texturesReady: now, wasmInit: tInit - t0, missing, get hits() { return hits; }, get files() { return files; } };
  return Object.assign(cli, { m, info, steedOf: actor => parseInt(led.get(actor)) || 0, load, texture, withBytes, loadCast, look, dressed, dress, mount, strip, worn, good, icon, step, loadWorld, enterWorld, siegeScene, warm, type, bust, banner, busy: () => { const b = m._world_busy(); return [b % 16 * 16 + 8, (b >> 4) * 16 + 8]; } });
}
