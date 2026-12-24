// Itens e zen no chão: carrega o modelo, conta ao WebAssembly onde ele cai, toca o som e escreve o nome.
import { prefs } from './prefs.js';
import { call, get, path, set } from './avm1.js';

const id = (g, i) => g * 512 + i, ZEN = id(14, 15), JEWELS = new Set([id(12, 15), ...[13, 14, 16, 22, 31].map(i => id(14, i))]); // sons e cor: 0x014DD3E7 e 0x015F736C
// Cores de 0x009EF1F9. A ordem das perguntas é a de 0x015F736C.
const colour = it => it.exc ? '#19FF7F' : it.set ? '#00FF00' : JEWELS.has(it.id) || it.lv >= 7 ? '#FFCC19' : it.lv === 3 || it.lv === 4 ? '#E56B0A' : it.lv >= 5 || it.luck || it.skill || it.opt ? '#7FB2FF' : it.lv ? '#FFFFFF' : '#B2B2B2';
const plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;');
export const title = o => o.zen ? `Zen ${o.zen}` : (o.it.exc ? 'Excellent ' : '') + o.it.name + (o.it.lv ? ` +${o.it.lv}` : '') + (o.it.skill ? ' +Habilidade' : '') + (o.it.opt ? ' +Opção' : '') + (o.it.luck ? ' +Sorte' : '');

export function loot({ cli, S, send, cls }) {
  const { m } = cli, list = new Map(), sounds = new Map(); let names = true, lying = null;
  const play = f => { if (!prefs.volume) return; let a = sounds.get(f); if (!a) sounds.set(f, a = new Audio(`/assets/Sound/${f}.wav`)); a.currentTime = 0; a.volume = prefs.volume * .9; a.play().catch(() => {}); };
  // Giro e escala no chão de cada item: ItemAngle, 0x016113BC, executada fora do jogo para todos os itens (ground.json).
  const pose = async i => {
    lying ??= fetch('/ground.json').then(r => { if (!r.ok) throw new Error('/ground.json'); return r.json(); }).then(j => { const o = new Map(); for (const [k, text] of Object.entries(j)) { const v = k.split(',').map(Number); for (const r of text.split(' ')) { const [g, a] = r.split('.'), [from, to = from] = a.split('-').map(Number); for (let n = from; n <= to; n++) o.set(id(+g, n), v); } } return o; }).catch(e => { lying = null; throw e; });
    return (await lying).get(i) ?? [0, 0, -45, .8];
  };
  async function add(key, o) {
    remove(key); list.set(key, o); const it = o.it ?? { id: ZEN, lv: 0, model: 'Gold01.bmd' };
    send('hudPlayerName', 'addItem', { key, name: `<font color='${o.zen ? '#FFCC19' : colour(it)}'>${plain(title(o))}</font>`, x: -999, y: 0 });
    try { const [kind, p] = await Promise.all([cli.good(it, cls()), pose(it.form ?? it.id)]); if (list.get(key) !== o) return; m._poc_loot(key, kind, it.id >> 9, o.x, o.y, o.fresh ? 1 : 0, ...p, o.zen ?? 0); if (o.fresh) play(o.zen ? 'pDropMoney' : JEWELS.has(it.id) ? 'eGem' : 'pDropItem'); }
    catch (e) { cli.info.missing.push('item no chão ' + it.model + ': ' + e.message); }
  }
  function remove(key, mine) { if (!list.delete(key)) return; m._poc_loot_drop(key); send('hudPlayerName', 'removeItem', key); if (mine) play('pGetItem'); }
  return {
    list, add, remove, play, toggle() { names = !names; }, get names() { return names; }, clear() { for (const k of [...list.keys()]) remove(k); },
    external(key, cmd, arg) { if (key !== 'hudPlayerName' || !/^(add|del)ItemMC$/.test(cmd)) return false; const o = list.get(get(arg, 'key')); if (o && cmd === 'addItemMC') o.mc = get(arg, 'mc'); return true; },
    // Posição dos nomes. over: item sob o ponteiro, que mostra o nome mesmo com os outros escondidos.
    labels(over) {
      let p = m._poc_loots() >> 3; const n = m.HEAPF64[p++];
      for (let i = 0; i < n; i++, p += 3) {
        const [key, fx, fy] = m.HEAPF64.subarray(p, p + 3), t = list.get(key); if (!t?.mc || get(t.mc, '_initData') !== undefined) continue;
        const x = Math.round(S.px(fx)), y = Math.round(S.py(fy)), on = fx > -.5 && (names || key === over); if (on !== t.on) set(t.mc, '_visible', t.on = on);
        if (on && x !== t.px) set(t.mc, '_x', t.px = x); if (on && y !== t.py) set(t.mc, '_y', t.py = y);
      }
    },
  };
}
