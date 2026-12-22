// Magias na página: carga dos efeitos, barra mcSkillHotKey (teclas 1 a 0), lista das magias conhecidas e lançamento com o botão direito.
import { call, G, get, lift, path } from './avm1.js';

// Modelos e imagens na ordem de Model e Tex, em src/magic.cpp. O número é a malha de luz: -2 são todas.
const MODELS = [['Skill/Poison01', -2], ['Skill/Fire01', 1], ['Skill/Ice01', -2], ['Skill/Ice02', -2], ['Skill/Storm01', 0], ['Skill/Circle01', 0], ['Skill/Circle02', 0], ['Skill/Magic02', 0], ['Skill/Blast01', 0], ['Skill/Inferno01', -2], ['Skill/Stone01', 0], ['Skill/Stone02', 0], ['Skill/m_waves', 0], ['Skill/m_Piercing', -2],
  ['Skill/Arrow01', 1], ['Skill/SwordForce', 0], ['Effect/lightofbird_attack', 0], ['Effect/alchemist_skill_magic', -2], ['Effect/cs_skill_part1', 0], ['Effect/cs_skill_part2', 0], ['Effect/ak_skill_sword', 2], ['Effect/gunman_ice_stone02_big', 0], ['Effect/gunman_ice_stone01_chip', 0], ['Effect/spin_cross', 0], ['Effect/magicpin01', 0], ['Skill/combo', 0]];
const IMAGES = ['Fire01', 'smoke01', 'Flame01', 'Thunder01', 'Spark03', 'Explotion01', 'JointThunder01', 'JointSpirit01', 'JointLaser01', 'JointEnergy01', 'Magic_Ground2', 'blur01', 'Kwave'];
// Vem depois de entrar no jogo, sem segurar a tela: até acabar, a magia funciona e só o efeito não aparece.
let effects = null;
export const loadEffects = cli => (effects ??= (async () => {
  const at = f => `/assets/${f}.bmd`; await Promise.all(MODELS.map(async ([f, glow], i) => { try { const [k] = await cli.loadCast([{ skeleton: at(f), idle: 0, walk: 0, parts: [at(f)], glow }]); cli.m._magic_model(i, k); } catch (e) { cli.m._magic_model(i, -1); cli.info.missing.push(f); } }));
  await Promise.all(IMAGES.map(async (f, i) => { try { cli.m._magic_texture(i, await cli.texture(`/assets/Effect/${f}.jpg`)); } catch { cli.m._magic_texture(i, -1); cli.info.missing.push(f); } })); cli.m._magic_ready();
})());

const DIGITS = [49, 50, 51, 52, 53, 54, 55, 56, 57, 48], W = 32, H = 38;
export function skills({ cli, S, page, system }) {
  let list = [], spells = [], chosen = 0, art = null, hover = 0; const m = cli.m, wait = new Map(), root = () => page();
  const send = b => cli.withBytes(b, (p, n) => m._poc_send(p, n)), byId = n => list.find(k => k.id === n);
  // As folhas de ícones e as caixas da lista são as que o main.exe usa: newui_skill00, newui_skillbox e newui_skillbox2.
  const picture = async n => { const r = await cli.load(`/assets/Interface/${n}.OZJ`, true), c = document.createElement('canvas'); c.width = r.w; c.height = r.h; c.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(r.bytes), r.w, r.h), 0, 0); return c; };
  const box = Object.assign(document.createElement('div'), { className: 'magias', hidden: true }), tip = Object.assign(document.createElement('div'), { className: 'magia-dica', hidden: true }); document.body.append(box, tip);
  const describe = k => `${k.name}\n${[k.damage && `Dano ${k.damage}`, `Mana ${k.mana}`, k.ag && `AG ${k.ag}`, k.range && `Alcance ${k.range}`].filter(Boolean).join('  ')}${k.ok ? '' : '\nRequisitos insuficientes'}`;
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
    get list() { return list; }, get chosen() { return byId(chosen); }, get spells() { return spells; }, choose, register, toggle, refresh, get open() { return !box.hidden; },
    // Resposta de "enter" e mensagem 20. Magias novas entram nas casas vazias: escolha nossa, para a barra não começar vazia.
    show(l, s) {
      const old = new Set(list.map(k => k.id)); list = l; spells = Array.from({ length: 10 }, (_, i) => byId(s?.[i]) ? s[i] : 0); const blank = !s?.some(Boolean);
      for (const k of list) if (!spells.includes(k.id) && (blank || (old.size && !old.has(k.id)))) { const i = spells.indexOf(0); if (i < 0) break; spells[i] = k.id; send(new Uint8Array([15, i, k.id & 255, k.id >> 8])); }
      if (!byId(chosen)) chosen = spells.find(Boolean) ?? list[0]?.id ?? 0; close(); refresh();
    },
    hide() { list = []; spells = []; chosen = 0; wait.clear(); close(); },
    // Uma magia do próprio personagem saiu: mostra o atraso dela na barra.
    used(n) { const k = byId(n); if (k?.delay > 0) { wait.set(n, performance.now() + k.delay); call(get(root(), 'onUseSkillDelay'), root(), lift({ skill: n, delaytime: k.delay })); } },
    // Lança a magia escolhida. target: monstro ou jogador sob o ponteiro, ou 0; tile: casa do mapa (y * 256 + x).
    cast(target, tile) {
      const k = byId(chosen); if (!k) { system('Você não tem uma magia escolhida.'); return false; } if (tile < 0 && !target || (wait.get(k.id) ?? 0) > performance.now()) return false; if (k.kind === 'one' && !target) return false;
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
