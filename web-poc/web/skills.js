// Magias na página: carga dos efeitos, barra mcSkillHotKey (teclas 1 a 0), lista das magias conhecidas e lançamento com o botão direito.
import { prefs } from './prefs.js';
import { call, G, get, lift, path } from './avm1.js';
import { MOBS } from './mobs.js';

// As gravações ficam em web/magias (tools/magias/gravar.cjs). O índice vem ao entrar no jogo; cada magia, quando é conhecida ou aparece na tela.
// Até a magia chegar, ela funciona e só o efeito não aparece.
let effects = null;
export const loadEffects = cli => (effects ??= (async () => {
  const { m } = cli, clips = new Map(), models = new Map(), lost = f => { if (!cli.info.missing.includes(f)) cli.info.missing.push(f); return -1; };
  const index = await (await fetch('/magias/indice.json')).json(); for (const [n, k] of Object.entries(index)) m._magic_motion(+n, k.act, k.pace[0], k.pace[1] + k.pace[2], k.blade ? 1 : 0, k.speed);
  const key = f => f.replace(/\.bmp$/i, '.jpg').replace(/\.(\w+)$/, x => x.toLowerCase()), image = f => cli.texture('/assets/' + key(f)), alpha = f => /\.tga$/i.test(f) ? 1 : 0;
  // A imagem da malha está na pasta do modelo ou numa das outras duas de efeitos.
  const skin = async (dir, f) => { for (const d of new Set([dir, 'Skill', 'Effect', 'Monster', 'Item/texture'])) try { return await image(d + '/' + f); } catch { /* tenta a pasta seguinte */ } return lost(dir + '/' + f); };
  const model = f => { if (!models.has(f)) models.set(f, (async () => { try {
    const { bytes } = await cli.load('/assets/' + f + '.bmd'), k = cli.withBytes(bytes, (p, n) => m._magic_bmd(p, n)); if (k < 0) return lost(f); const dir = f.split('/')[0];
    await Promise.all(Array.from({ length: m._magic_meshes(k) }, async (_, i) => { const t = m.UTF8ToString(m._magic_mesh(k, i)); if (!t) return; const id = await skin(dir, t); if (id >= 0) m._magic_skin(k, i, id, alpha(t)); })); return k;
  } catch { return lost(f); } })()); return models.get(f); };
  const sounds = new Map(), last = new Map(); let audio = null;
  const need = n => index[n] ? film(n, 'magias/' + n) : clips.get(n);
  const film = (n, file) => { if (!clips.has(n)) clips.set(n, (async () => {
    const r = await fetch(`/${file}.bin.gz`); if (!r.ok) return lost(file); const b = new Uint8Array(await new Response(r.body.pipeThrough(new DecompressionStream('gzip'))).arrayBuffer()), size = new DataView(b.buffer).getUint32(0, true), head = JSON.parse(new TextDecoder().decode(b.subarray(4, 4 + size)));
    const [im, mo] = await Promise.all([Promise.all(head.images.map(f => f[0] === '?' ? -1 : image(f).catch(() => lost(f)))), Promise.all(head.models.map(f => f[0] === '?' ? -1 : model(f)))]);
    const meta = new Int32Array([head.target, head.world, head.takes.length, ...head.takes.flatMap(t => [t.dist, t.hit, t.steps]), im.length, ...im.flatMap((t, i) => [t, alpha(head.images[i])]), mo.length, ...mo]);
    cli.withBytes(b.subarray(4 + size), (p, n2) => cli.withBytes(new Uint8Array(meta.buffer), q => m._magic_clip(n, p, n2, q))); return head;
  })().catch(() => lost(file))); return clips.get(n); };
  // Efeitos dos objetos de cada mapa: web/cenario (tools/magias/cenario.cjs). Os números ficam acima dos das magias.
  const scenes = await fetch('/cenario/indice.json').then(r => r.json()).catch(() => ({}));
  m.cenario = async map => { m._magic_scenery(); sky = ''; await Promise.all(Object.entries(scenes[map] ?? {}).map(async ([type, [id, yaw, ...size]]) => { if (await film(1e5 + id, 'cenario/' + id) !== -1 && m.mapa === map) m._magic_scene(+type, 1e5 + id, yaw, ...size); })); };
  // Clima: web/clima (tools/magias/clima.cjs). Em alguns mapas ele muda com o atributo do chão (0x800 e 0x1000).
  const skies = await fetch('/clima/indice.json').then(r => r.json()).catch(() => ({})); let sky = '';
  m.clima = (map, attr) => { const by = skies[map], w = by && (attr & 0x800 && by[2048] ? 2048 : attr & 0x1000 && by[4096] ? 4096 : 0), e = by?.[w], k = map + ':' + (e ? e[0] : ''); if (k === sky) return; sky = k; m._magic_sky(0, 0, 0, 1, 1); if (e) film(2e5 + e[0], 'clima/' + e[0]).then(h => { if (h !== -1 && sky === k) m._magic_sky(2e5 + e[0], ...e.slice(1)); }); };
  if (m.mapa !== undefined) m.cenario(m.mapa);
  // Som com volume e lado pela posição. ESTIMADO: some a 15 casas do personagem; a curva do cliente não foi lida.
  const wave = f => { if (!sounds.has(f)) sounds.set(f, fetch('/assets/' + f).then(r => { if (!r.ok) throw 0; return r.arrayBuffer(); }).then(b => audio.decodeAudioData(b)).catch(() => { lost(f); return null; })); return sounds.get(f); };
  // Buracos da mina, faísca da picareta e fogos: web/minas (tools/magias/minas.cjs).
  const MINE = 3e5, plots = new Map(), number = f => { let n = plots.get(f); if (!n) plots.set(f, n = MINE + plots.size); return n; };
  m.mina = async (spot, f, x, y, yaw, still = () => true) => { if (!f) return m._magic_spot(spot, 0, 0, 0, 0); const n = number(f); if (await film(n, 'minas/' + f) !== -1 && still()) m._magic_spot(spot, n, x * 100 + 50, y * 100 + 50, yaw); };
  m.estouro = async (f, x, y, yaw = 0) => { const n = number(f); if (await film(n, 'minas/' + f) !== -1) m._magic_burst(n, x, y, yaw); };
  // Ajudas e males no corpo (web/magias/a<número>) e o efeito de subir de nível, em quem estiver na tela.
  const body = await fetch('/magias/ajudas.json').then(r => r.json()).catch(() => ({ draw: [], tint: [] })), BODY = 4e5, wear = new Map(), rise = [5e5, 5e5 + 1];
  m.ajudas = async (id, l) => { wear.set(id, l); m._poc_tint(id, ...(body.tint.find(t => l.includes(t[0])) ?? [0, -1, 0, 0]).slice(1)); l = l.filter(n => body.draw.includes(n)); wear.set(id, l); await Promise.all(l.map(n => film(BODY + n, 'magias/a' + n))); if (wear.get(id) !== l) return; m._magic_halo(id, 0); for (const n of l) m._magic_halo(id, BODY + n); if (!l.length) wear.delete(id); };
  // O desenho das magias dos monstros: web/magias/m<monstro>-<magia> (tools/magias/chefes.cjs). Vem quando o monstro aparece; quem chegou tarde não vê o primeiro.
  const FOES = 1e6, feats = await fetch('/magias/chefes.json').then(r => r.json()).catch(() => ({})), feat = (n, s) => film(FOES + n * 1000 + s, `magias/m${n}-${s}`);
  m.chefe = n => { for (const s of feats[n] ?? []) feat(n, s); };
  // O que o corpo de cada monstro solta o tempo todo: web/magias/v<n> (tools/magias/corpo.cjs). kind: o tipo carregado.
  const LIVE = 2e6, alive = await fetch('/magias/vivos.json').then(r => r.json()).catch(() => ({})); m.vivo = async (n, kind) => { const v = alive[n]; if (v !== undefined && await film(LIVE + v, 'magias/v' + v) !== -1) m._magic_body(kind, LIVE + v); };
  for (const [n, k] of m.vivos ?? []) m.vivo(n, k);
  m.golpe = async (id, n, s) => { if (!feats[n]?.includes(s)) return; const t = performance.now(); if (await feat(n, s) !== -1 && performance.now() - t < 1000) m._magic_follow(id, FOES + n * 1000 + s); };
  m.pedra = async (t, x, y, tx, ty) => { const f = 'pedra-' + t, n = number(f); if (await film(n, 'minas/' + f) !== -1) m._magic_throw(n, x, y, tx, ty); };
  m.subiu = async (id, high) => { const k = high ? 1 : 0; if (await film(rise[k], 'magias/nivel' + (k ? 2 : '')) !== -1) m._magic_follow(id, rise[k]); }; film(rise[0], 'magias/nivel');
  m.toque = (f, x, y) => ring(f, x, y, 0, 0);
  m.magia = n => { need(n); };
  m.som = async (n, i, ...at) => { const f = (await clips.get(n))?.sounds?.[i]; if (f) ring(f, ...at); };
  m.voz = (n, slot, ...at) => { const who = MOBS[n], hurt = slot === 9; if (hurt) slot = 2; if (who?.person !== undefined) return void ((hurt || slot === 4) && m.grito(0, who.person, slot, ...at)); const l = who?.cries, castle = slot === 4 && BLAST(cli.world - 1), f = castle ? `Sound/eMonsterBoom${1 + dice(2)}.wav` : l?.[slot === 4 ? 4 : slot + Math.floor(Math.random() * 2)]; if (f) { cli.info.cries = (cli.info.cries ?? 0) + 1; ring(f, ...at); } };
  // Grito da pessoa: 0x01170FFF ao levar dano e 0x011757C8 ao morrer. No Chaos Castle a morte é uma explosão (0x011756FC); no Fenrir, o som é o dele (0x01170DFD e 0x01175834).
  const BLAST = map => map >= 18 && map <= 23 || map === 53 || map === 97; // Chaos Castle: quem morre explode, monstro ou pessoa
  const WOMEN = new Set([2, 5, 7, 8, 9, 12, 14]), FENRIR = 13 * 512 + 37, dice = n => Math.floor(Math.random() * n), cries = { hurt: 0, dead: 0, last: '' };
  function cry(cls, slot, fenrir, map) {
    const say = f => 'Sound/' + f + '.wav', her = WOMEN.has(cls); if (slot !== 4) return fenrir ? dice(3) ? [] : [say('pWpain' + (1 + dice(2)))] : [say(her ? 'pFemaleScream' + (1 + dice(2)) : cls === 4 && dice(5) ? 'pDarkPain' : 'pMaleScream' + (1 + dice(3)))];
    if (BLAST(map)) return [say('eMonsterBoom' + (1 + dice(2)))]; return [say(her ? 'pFemaleScream2' : cls === 4 ? 'pDarkDeath' : 'pMaleDie'), ...(fenrir ? [say('pWdeath')] : [])];
  }
  cli.info.shouts = cries; m.grito = (id, cls, slot, ...at) => { for (const f of cry(cls, slot, cli.steedOf(id >>> 0) === FENRIR, cli.world - 1)) { cries[slot === 4 ? 'dead' : 'hurt']++; cries.last = f; ring(f, ...at); } };
  const ring = async (f, x, y, rx, ry) => {
    if (!prefs.volume) return; const now = performance.now(); if (now - (last.get(f) ?? -1e9) < 90) return; last.set(f, now); cli.info.sounds = (cli.info.sounds ?? 0) + 1;
    audio ??= new AudioContext(); if (audio.state === 'suspended') audio.resume().catch(() => {}); const w = await wave(f); if (!w || performance.now() - now > 400) return;
    const dx = x - m._poc_stat(9) * 100, dy = y - m._poc_stat(10) * 100, far = Math.hypot(dx, dy) / 1500; if (far >= 1) return; const s = audio.createBufferSource(), g = audio.createGain(), p = audio.createStereoPanner(); s.buffer = w; g.gain.value = prefs.volume * .9 * (1 - far); p.pan.value = Math.max(-1, Math.min(1, (dx * rx + dy * ry) / 1500)); s.connect(g).connect(p).connect(audio.destination); s.start();
  };
  image('Effect/blur01.jpg').then(t => m._magic_blur(t), () => lost('Effect/blur01.jpg')); Promise.all(['Effect/Magic_Ground1.jpg', 'Effect/Damage_ring_mono.jpg'].map(image)).then(([a, b]) => m._magic_rings(a, b), () => lost('Effect/Magic_Ground1.jpg')); return { need };
})());

const DIGITS = [49, 50, 51, 52, 53, 54, 55, 56, 57, 48], W = 32, H = 38;
export function skills({ cli, S, page, system }) {
  let list = [], spells = [], chosen = 0, art = null, hover = 0; const m = cli.m, wait = new Map(), root = () => page();
  const send = b => cli.withBytes(b, (p, n) => m._poc_send(p, n)), byId = n => list.find(k => k.id === n);
  // As folhas de ícones e as caixas da lista são as que o main.exe usa: newui_skill00, newui_skillbox e newui_skillbox2.
  const picture = async n => { const r = await cli.load(`/assets/Interface/${n}.OZJ`, true), c = document.createElement('canvas'); c.width = r.w; c.height = r.h; c.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(r.bytes), r.w, r.h), 0, 0); return c; };
  const box = Object.assign(document.createElement('div'), { className: 'magias', hidden: true }), tip = Object.assign(document.createElement('div'), { className: 'magia-dica', hidden: true }); document.body.append(box, tip);
  const describe = k => k.kind === 'order' ? `${k.name}\n${k.about}` : `${k.name}\n${[k.damage && `Dano ${k.damage}`, `Mana ${k.mana}`, k.ag && `AG ${k.ag}`, k.range && `Alcance ${k.range}`].filter(Boolean).join('  ')}${k.ok ? '' : '\nRequisitos insuficientes'}`;
  const say = (k, x, y) => { tip.hidden = !k; if (k) { tip.textContent = describe(k); Object.assign(tip.style, { left: Math.min(x, innerWidth - 190) + 'px', bottom: innerHeight - y + 8 + 'px' }); } };

  function refresh() {
    if (!root() || !list.length) return; const man = path('DataMan', get(G, 'gSystem')) ?? call(get(get(G, 'gSystem'), '__get__DataMan'), get(G, 'gSystem')), data = get(man, 'skill');
    call(get(data, 'setSkillAll'), data, lift(list.map(k => ({ Index: k.id, Name: k.name, Magic_Icon: k.icon, SkillUseType: 0, MasteryType: 0 }))));
    const c = byId(chosen); call(get(root(), 'SetSkillSlot'), root(), lift({ Elemental: 0, SelectSlot: spells.indexOf(chosen), SelectSkill: chosen, SelectUseSkill: !!c?.ok, SelectSkill_damageType: 0, arrSlots: Array.from({ length: 10 }, (_, slot) => ({ slot, skill: spells[slot] || 0, isUse: !!byId(spells[slot])?.ok, damageType: 0 })) }));
  }
  const choose = n => { if (!byId(n)) return; chosen = n; refresh(); };
  const register = (slot, n) => { spells = Array.from({ length: 10 }, (_, i) => i === slot ? n : spells[i] === n ? 0 : spells[i] ?? 0); send(new Uint8Array([15, slot, n & 255, n >> 8])); refresh(); };
  function close() { box.hidden = true; hover = 0; say(null); }
  // Lista das magias conhecidas, sobre a casa da magia escolhida. No cliente ela não é uma tela GFx; a posição é nossa.
  async function toggle() {
    if (!box.hidden || !list.length) return close(); art ??= await Promise.all(['newui_skill00', 'newui_skillbox', 'newui_skillbox2'].map(picture)); const node = [...S.live].find(c => c.o === path('_selectSlot', root())); if (!node) return;
    box.replaceChildren(...list.map(k => {
      const c = Object.assign(document.createElement('canvas'), { width: W, height: H, title: '' }), g = c.getContext('2d'), draw = on => { g.globalAlpha = 1; g.drawImage(art[on ? 2 : 1], 0, 0, W, H, 0, 0, W, H); g.globalAlpha = k.ok ? 1 : .35; g.drawImage(art[0], k.icon % 25 * 20, Math.floor(k.icon / 25) * 28, 20, 28, 6, 5, 20, 28); };
      draw(k.id === chosen); c.onpointerenter = () => { hover = k.id; draw(true); const r = c.getBoundingClientRect(); say(k, r.left, r.top); }; c.onpointerleave = () => { hover = 0; draw(k.id === chosen); say(null); }; c.onclick = () => { choose(k.id); close(); }; return c;
    }));
    const b = node.bounds(node.world(), null), f = S.fit; box.hidden = false; Object.assign(box.style, { width: Math.min(8, list.length) * W + 'px', transform: `scale(${f})`, left: Math.max(4, (b[0] + b[2]) / 2 * f - Math.min(8, list.length) * W * f / 2) + 'px', bottom: innerHeight - b[1] * f + 6 + 'px' });
  }

  return {
    // Ícone solto de uma magia, para os botões do celular.
    async ready() { art ??= await Promise.all(['newui_skill00', 'newui_skillbox', 'newui_skillbox2'].map(picture)); }, icon(n) { const k = byId(n), c = Object.assign(document.createElement('canvas'), { width: 40, height: 56 }), g = c.getContext('2d'); g.globalAlpha = k.ok ? 1 : .35; g.drawImage(art[0], k.icon % 25 * 20, Math.floor(k.icon / 25) * 28, 20, 28, 0, 0, 40, 56); return c; },
    get list() { return list; }, get chosen() { return byId(chosen); }, get spells() { return spells; }, choose, register, toggle, refresh, get open() { return !box.hidden; },
    // Resposta de "enter" e mensagem 20. Magias novas entram nas casas vazias: escolha nossa, para a barra não começar vazia.
    show(l, s) {
      const old = new Set(list.map(k => k.id)); list = l; loadEffects(cli).then(e => { l.forEach(k => k.kind !== 'order' && e.need(k.id)); if (l.some(k => [41, 42, 43, 232].includes(k.id))) e.need(59); /* o efeito do combo */ }).catch(() => {}); spells = Array.from({ length: 10 }, (_, i) => byId(s?.[i]) ? s[i] : 0); const blank = !s?.some(Boolean);
      for (const k of list) if (k.kind !== 'order' && !spells.includes(k.id) && (blank || (old.size && !old.has(k.id)))) { const i = spells.indexOf(0); if (i < 0) break; spells[i] = k.id; send(new Uint8Array([15, i, k.id & 255, k.id >> 8])); }
      if (!byId(chosen)) chosen = spells.find(Boolean) ?? list[0]?.id ?? 0; close(); refresh();
    },
    hide() { list = []; spells = []; chosen = 0; wait.clear(); close(); },
    // Uma magia do próprio personagem saiu: mostra o atraso dela na barra.
    used(n) { const k = byId(n); if (k?.delay > 0) { wait.set(n, performance.now() + k.delay); call(get(root(), 'onUseSkillDelay'), root(), lift({ skill: n, delaytime: k.delay })); } },
    // Lança a magia escolhida. target: monstro ou jogador sob o ponteiro, ou 0; tile: casa do mapa (y * 256 + x).
    cast(target, tile, spare = false) {
      const k = byId(chosen); if (spare && k?.kind !== 'help') target = 0; // sem CTRL, magia de ataque não mira em gente
      if (!k) { system('Você não tem uma magia escolhida.'); return false; } if (tile < 0 && !target || (wait.get(k.id) ?? 0) > performance.now()) return false; if (k.kind === 'one' && !target) return false; if (k.id === 153 && !target) { system('Escolha um alvo primeiro.'); return false; }
      const b = new Uint8Array(9), v = new DataView(b.buffer); b[0] = 14; v.setUint16(1, k.id, true); v.setUint32(3, target, true); b[7] = tile < 0 ? 0 : tile & 255; b[8] = tile < 0 ? 0 : tile >> 8; send(b); return true;
    },
    // Número com a lista aberta e o ponteiro numa magia: guarda ali. Fora disso a própria tela trata as teclas.
    press(code) { const i = DIGITS.indexOf(code); if (i < 0 || !hover) return false; register(i, hover); return true; },
    external(key, cmd, arg) {
      if (key !== 'main') return false; if (cmd === 'onOpenSkillWindow') { toggle(); return true; } if (cmd === 'onSelectSkill') { const n = get(arg, 'skill'); if (!hover && byId(n)) { choose(n); close(); } return true; }
      if (cmd === 'onSkillTooltip') { say(byId(get(arg, 'skill')), get(arg, 'x') * S.fit, get(arg, 'y') * S.fit); return true; } if (cmd === 'offSkillTooltip') { say(null); return true; } return cmd === 'onLoadSkillSlot';
    },
  };
}
