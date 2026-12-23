// Janela do personagem: a tela GFx original CharacterInfoFrame. As linhas de cada classe chegam do servidor, lidas do CharacterInfoSetup.txt do cliente;
// aqui ficam a tradução e as cores. Chamadas do main.exe: textos em 0x008907BC, montagem em 0x008915BE, valores em 0x00891FA5 e cliques em 0x0089BD17.
import { call, get, lift, path } from './avm1.js';
import { titleOf } from './rules.js';
const ALIGN = 9, ID = 'g_CharacterInfoFrame', STAT = { 8: 0, 13: 1, 24: 2, 29: 3, 42: 4 }, PAUSE = 100; // linha do atributo: número no servidor; 100 ms entre dois pontos, 0x0089DF57
const LISTS = ['slStatInfo', 'slDetailInfo', 'slPantagramOption']; // as duas últimas nascem sem dados e a posição da rolagem fica em NaN
const COLORS = ['#FFFFFF', '#7FB2FF', '#FF3319', '#FFCC19', '#19FF7F', '#A00000', '#FF19FF', '#0000A0', '#A06600', '#00FF00', '#666666', '#CC7FCC', '#B266FF', '#E56B0A', '#800080', '#FFFF00', '#00B0F0', '#00B050', '#CCFF00', '#00FFFF', '#BCBCBC', '#C1C469']; // 0x007FF19A
const TEXT = { StatButton: 'Normal', PentagramButton: 'Elemental', MasterSkillTree: '3ª', SkillTree4th: '4ª', SkillTree5th: '5ª', DetailInfo: 'Efeitos e opções' };
const ELEMENT = { ResistRate: 'Aumento e redução contra o elemento', AttackPVE: 'PvE', AttackPVP: 'PvP', DefensePVE: 'PvE', DefensePVP: 'PvP', ElementalOption: 'Opções elementais', PantagramOptionText: '' };
const S1 = '* (E) ', DO = '* ', KIND = { 133: 'explosão', 139: 'raio', 145: 'área' };
const NAME = {
  1: 'Classe', 2: 'Nível', 3: 'Guild', 4: 'Servidor', 5: 'Pontos livres', 6: 'Fruta: criar', 7: 'Fruta: reduzir', 8: 'Força', 13: 'Agilidade', 24: 'Vitalidade', 29: 'Energia', 42: 'Comando',
  // Os nomes desta lista cabem em cerca de 15 letras; (E) é o "(S)" do original, o bônus da especialidade da classe.
  9: S1 + 'Ataque', 14: S1 + 'Ataque', 15: S1 + 'Defesa', 16: S1 + 'Tx. def.', 17: S1 + 'Def. PvP', 18: S1 + 'Tx. atq.', 19: S1 + 'Atq. PvP', 30: S1 + 'Mágico', 31: S1 + 'Maldição',
  10: DO + 'Ataque', 11: DO + 'Tx. ataque', 12: DO + 'Tx. atq. PvP', 20: DO + 'Defesa', 21: DO + 'Vel. ataque', 22: DO + 'Tx. defesa', 23: DO + 'Tx. def. PvP', 28: DO + 'Corpo (%)', 32: DO + 'Dano mágico', 33: DO + 'Maldição',
  36: DO + 'Atq. magia', 37: DO + 'Atq. magia', 38: DO + 'Divino', 39: DO + 'Em área', 40: DO + 'Retaliação', 41: DO + 'Fúria', 124: DO + 'Atq. mágico', ...Object.fromEntries([125, 126, 127, 128, 129, 155, 158, 160].map(n => [n, DO + 'P. combate'])),
  156: DO + 'Divino (%)', 157: DO + 'Vendaval (%)', 159: DO + 'Magia (%)', 161: DO + 'Ilusão (%)', 162: DO + 'Caos (%)', 163: DO + 'Monarca (%)', 164: DO + 'Fúria (%)', 165: DO + 'Luta (%)', 166: DO + 'Trevas (%)',
  43: 'Chance de dano crítico', 44: 'Aumento do dano crítico', 45: 'Chance de dano excelente', 46: 'Aumento do dano excelente', 47: 'Aumento do ataque de magia', 48: 'Chance de dano duplo', 67: 'Chance de dano triplo', 49: 'Chance de ignorar defesa', 50: 'Redução do uso de AG', 51: 'Redução de dano (%)', 52: 'Reflexão de dano',
  53: 'Vida ao matar monstro', 54: 'Mana ao matar monstro', 55: 'SD ao matar monstro', 56: 'Recuperação de vida', 57: 'Recuperação de mana', 58: 'Parte do SD ao ser atacado', 59: 'Chance de ignorar SD', 60: 'Recuperação de SD', 61: 'Recuperação de AG', 62: 'Chance de atordoar', 63: 'Resistência a atordoamento', 64: 'Recuperar toda a mana', 65: 'Recuperar toda a vida', 66: 'Recuperar todo o SD',
  68: 'Absorção de dano', 69: 'Bloqueio com escudo', 70: 'Bloqueio com arma', 71: 'Absorção do escudo', 72: 'Defesa básica', 73: 'Absorção de vida', 74: 'Absorção de SD', 75: 'Chance de devolver dano', 76: 'Parte do SD ao atacar', 77: 'Aumento de dano', 78: 'Redução do uso de mana', 79: 'Aumento do zen obtido', 117: 'Redução de dano', 131: 'Correção de dano',
  ...Object.fromEntries(Object.entries(KIND).flatMap(([k, t]) => ['Aumento de ataque', 'Crítico', 'Excelente', 'Dano duplo', 'Dano triplo'].map((s, i) => [+k + i, `${s} (${t})`]))), 150: 'Defesa contra dano extra', 152: 'Redução de dano extra',
  80: 'Ataque elemental', 81: 'Ataque elem. (PvP)', 82: 'Taxa de ataque (PvP)', 83: 'Defesa (PvP)', 84: 'Taxa de defesa (PvP)', 85: 'Marca elemental', 86: 'Chance de crítico elemental', 91: 'Absorção de SD', 92: 'Absorção de vida', 93: 'Sangramento (dano)', 94: 'Paralisia (s)', 95: 'Prisão (s)', 96: 'Punição (dano extra)', 97: 'Cegueira (menos ataque)', 98: 'Esquiva elemental forte', 99: 'Esquiva elemental', 115: 'Aumento do dano elemental', 116: 'Aumento da defesa elemental',
};
const plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;'), paint = (t, c) => `<font color='${COLORS[c]}'>${plain(t)}</font><br>`;

export async function character({ cli, S, system, changed, branches }) {
  const win = S.blank(S.root, 'ficha', 998); let wake; const born = new Promise(r => { wake = r; });
  let frame = null, rows = [], fixed = {}, data = null, open = false, size = '', last = 0; const shown = new Map(), ask = (...b) => cli.withBytes(new Uint8Array(b), (p, n) => cli.m._poc_send(p, n)), send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift));
  // Valor e bônus de uma linha. Zero vira "-", como no original.
  const cells = r => { const [a, b] = fixed[r.id] ?? data?.values[r.id] ?? [0], v = a ? r.before + a + r.after : '-'; return [paint(v, r.color), b === undefined ? '' : paint(b ? r.before2 + b + r.after2 : '-', r.color2 || r.color)]; };
  function rewind() { for (const l of LISTS) { const o = frame.o[l]; o._scrollPosition = 0; o._selectedIndex = -1; if (o._scrollBar) o._scrollBar._position = 0; } }
  function build() { shown.clear(); send('ClearItems'); rewind(); for (const r of rows) { const c = cells(r); shown.set(r.id, c.join()); send('SetName', r.box, r.id, r.order, paint((r.box === 3 ? '* ' : '') + (NAME[r.id] ?? r.name), r.tint), ...c, r.plus ? 1 : 0); } finish(); }
  function finish() { send('SetPointText', !!data?.points); send('UpdateScorllList', 2); send('UpdateScorllList', 3); send('UpdateScorllList', 5); const [el, name] = data?.soul ?? [0, '']; send('SetElementalType', el); send('SetElementalItemName', name, el ? `Elemento: ${['Fogo', 'Água', 'Terra', 'Vento', 'Trevas'][el - 1]}` : ''); }
  function refresh() { const l = rows.map(r => [r, cells(r)]).filter(([r, c]) => shown.get(r.id) !== c.join()); for (const [r, c] of l) shown.set(r.id, c.join()); if (l.length) send('SetCharacterInfo', l.map(([r, c]) => ({ InfoType: r.id, SortOrder: r.order, TextPosition: r.box, String1: c[0], String2: c[1] }))); finish(); }
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); }
  function toggle(on = !open) { if (on === open || (on && !rows.length)) return; open = on; win.o._visible = on; send('SetVisible', on); ask(16, on ? 1 : 0); if (on) { size = ''; fit(); } S.move(...S.mouse); }
  return {
    toggle, get open() { return open; }, get data() { return data; }, get frame() { return frame; },
    async start() {
      await S.load('CharacterInfoFrame', win, null); await born; const o = path(ID, win.o); if (!o) throw new Error('tela sem ' + ID); frame = [...S.live].find(c => c.o === o);
      rewind(); send('InitText', TEXT); send('SetElementalText', ELEMENT); send('SetElementalType', 0); send('SetElementalItemName', '', ''); send('ClearItems'); send('SetAlign', ALIGN); send('SetDragArea', ''); win.o._visible = false; send('SetVisible', false);
    },
    external(name, ...a) {
      if (name === 'UIInit' && a[0] === ID) { wake(); return true; } if (!open) return false;
      if (name === 'onClickButton') { const now = performance.now(); if (STAT[a[0]] !== undefined && data?.points && now - last >= PAUSE) { last = now; ask(17, STAT[a[0]]); } return true; }
      if (name === 'CloseWindow' && S.inside(win, win.world(), ...S.mouse)) { toggle(false); return true; }
      if (name === 'onClickbtnElementalInfo') return true; const tree = { onClickbtnMasterSkillTree: '3ª', OnClick4thSkillTree: '4ª', OnClick5thSkillTree: '5ª' }[name]; if (tree) { if (!branches) system(`Árvore de magias da ${tree} classe: ainda não existe na versão web.`); else branches(parseInt(tree)); return true; } return false;
    },
    // Entrada no jogo: d é a resposta do servidor.
    show(d) { rows = d.sheet; data = { points: d.status.points, values: {} }; fixed = { 1: [titleOf(d.who)], 4: [d.server] }; send('SetCharacterName', plain(d.status.name)); build(); },
    evolved(who) { fixed[1] = [titleOf(who)]; refresh(); },
    // Números novos do servidor.
    refresh(d) { data = d; changed(d); refresh(); },
    hide() { toggle(false); rows = []; data = null; }, tick() { if (open) fit(); },
  };
}
