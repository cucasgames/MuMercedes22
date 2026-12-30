// Ficha do personagem: as linhas vêm do CharacterInfoSetup.txt do cliente (dentro de Lang.mpr) e os números, das contas do servidor.
// Que número vai em que linha foi lido do main.exe: 0x00893CE3 (dano) e 0x00894419 (demais).
import path from 'node:path';
import { total } from '../web/rules.js';
import { openLang } from '../tools/lang.mjs';
const int = Math.trunc;

export function loadSheet(clientData, combat) {
  // Número, cor do nome, nome, separador, 16 classes, quadro (1 topo, 2 lista, 3 efeitos), ordem, cor, prefixo e sufixo do valor, os mesmos do bônus e botão.
  const rows = new TextDecoder('euc-kr').decode(openLang(path.dirname(clientData)).read('characterinfosetup.txt')).split('\n').map(l => l.trim().split('\t').map(s => s.trim())).filter(v => v.length === 29).map(v => {
    const t = s => s.replace(/^"|"$/g, ''), n = v.slice(4, 20).map(Number); return { id: +v[0], tint: +v[1], name: t(v[2]), classes: n, box: +v[20], order: +v[21], color: +v[22], before: t(v[23]), after: t(v[24]), color2: +v[25], before2: t(v[26]), after2: t(v[27]), plus: v[28] === '1' };
  });
  if (rows.length < 100 || !rows.some(r => r.id === 8 && r.plus)) throw new Error('CharacterInfoSetup.txt: formato desconhecido');
  const list = cls => rows.filter(r => r.box > 0 && r.classes[cls]).sort((a, b) => a.box - b.box || a.order - b.order).map(({ classes, ...r }) => r);
  const F = (tag, n) => (...v) => int(combat.formula(tag, n, ...v)), ch = n => F('Character', n), cp = n => F('CombatPower', n);
  // Porcentagens de cada classe, com a mesma fórmula ou constante do main.exe (0x0089739E a 0x00898030).
  const SKILL = {
    1: c => ({ 164: ch(65)(c.str, c.agi) }), 2: c => ({ 157: ch(61)(c.str, c.agi) }), 3: c => ({ 165: ch(66)(c.str, c.agi), 162: ch(71)(c.str, c.agi), 159: cp(26)(c.ene) }), 4: c => ({ 36: ch(54)(c.ene, c.cmd) }),
    6: c => ({ 39: ch(67)(c.str, c.agi), 38: ch(68)(c.str, c.ene), 28: ch(69)(c.str, c.vit) }), 7: c => ({ 40: int(c.str / 10) + 97, 41: int(c.agi / 10) + 97 }), 8: () => ({ 124: 40 }), 9: c => ({ 166: ch(70)(c.str, c.agi) }),
    10: c => ({ 124: cp(27)(c.ene) }), 11: () => ({ 124: 50 }), 12: c => ({ 124: cp(28)(c.ene) }), 13: c => ({ 161: int(c.str / 30) + int(c.agi / 30) + 200 }), 14: () => ({ 124: 65 }), 15: c => ({ 156: ch(60)(c.str, c.ene) }),
  };
  const POWER = { 1: 125, 2: 158, 3: 126, 4: 155, 6: 127, 7: 129, 9: 128, 13: 160, 15: 125 };
  // s: resultado de combat.stats, já com as magias de ajuda. rate: porcentagem mágica das armas.
  // Zero aparece como "-", igual ao original. Efeito que ainda não existe na versão web não vem aqui, e a linha fica com "-".
  function values(c, s, rate) {
    const x = s.special, two = v => `${v[0]} ~ ${v[1]}`, v = { 2: [total(c)], 5: [c.points ?? 0], 8: [c.str], 13: [c.agi], 24: [c.vit], 29: [c.ene], 42: [c.cmd ?? 0], 10: [two(s.attack), 0], 11: [s.rate, 0], 12: [s.pvp[0], 0], 20: [s.defense * 2], 21: [`${[0, 5, 8].includes(c.cls) ? s.magic : s.speed} / ${s.topSpeed}`], 22: [s.block, 0], 23: [s.pvp[1], 0], 32: [two(s.spell), int(s.spell[1] * rate / 100)], 43: [s.luck], [POWER[c.cls]]: [s.power] };
    if (c.cls === 5) v[33] = [two(s.spell.slice(2))]; for (const [k, ids] of [[1, [9, 14]], [4, [15]], [6, [16]], [7, [17]], [2, [18]], [3, [19]], [9, [30]], [10, [31]]]) if (x[k]) for (const i of ids) v[i] = x[k];
    for (const [k, n] of Object.entries(SKILL[c.cls]?.(c) ?? {})) v[k] = [n]; delete v.undefined; return Object.assign(v, combat.facets?.(s.elem));
  }
  return { list, values };
}
