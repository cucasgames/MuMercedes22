// Aparência de um personagem: junta o corpo da classe com o que ele veste e segura.
// Endereços do main.exe: texturas por classe em 0x00A440DF, armas em 0x0108D134 (RenderLinkObject), ações em 0x0117EE46.
const PLAYER = '/assets/Player/', ITEM = '/assets/Item/', NONE = 0xFFFF, T = 25, id = (g, i) => g * 512 + i;

// Alguns modelos de item trazem no lugar da pele ou do cabelo um nome que o cliente troca pelo da classe.
const SKIN = ['skin_barbarian_01.jpg', 'skin_wizard_01.jpg', 'skin_archer_01.jpg', 'skin_special_01.jpg', 'level_man02.jpg', 'skin_class603.jpg', 'skin_class107.jpg', 'skin_class108.jpg'];
const HQ = { 0: 'hqskinclass101.jpg', 1: 'hqskinclass102.jpg', 2: 'hqskinclass103.jpg', 3: 'hqskin_special_01.jpg', 4: 'hqlevel_man02.jpg', ...Object.fromEntries([8, 9, 10, 11, 12, 13, 14, 15].map(c => [c, `hqskinclass1${String(c + 1).padStart(2, '0')}.jpg`])) };
const HAIR = { 4: 'hair_r.jpg', 5: 'hair_class603.tga', 6: 'hair_class207.tga', 7: 'hair_class108.tga' };
// Da 2ª à 5ª: 0x0163AC05 a 0x0163BE25. A 5ª repete a 4ª. O que não está aqui vale como na evolução anterior; das classes 8 a 15 o cliente só troca a pele HQ.
const SKINS = [, { 0: 'level_man022.jpg', 1: 'level_man01.jpg', 2: 'level_man033.jpg' }, { 0: 'skinclass302.jpg', 1: 'skinclass301.jpg', 2: 'skinclass303.jpg', 3: 'skinclass304.jpg', 4: 'skin_class305.jpg', 6: 'skin_class207.jpg', 7: 'skin_class308.jpg' }, { 2: 'skinclass303_4thcolor.jpg', 8: 'hqskinclass409.jpg', 13: 'hqskinclass414.jpg' }];
const nn = c => String(c + 1).padStart(2, '0'), HQS = [, { 0: 'hqlevel_man022.jpg', 1: 'hqskinclass202.jpg', 2: 'hqlevel_man033.jpg' }, Object.fromEntries(Array.from({ length: 16 }, (_, c) => [c, (c < 5 ? 'hqskin_class3' : 'hqskinclass3') + nn(c) + '.jpg']).filter(([c]) => c < 5 || c > 7)), Object.fromEntries(Array.from({ length: 16 }, (_, c) => [c, `hqskinclass4${nn(c)}.jpg`]))];
const HAIR4 = { 4: 'hqhair_r.jpg', 5: 'skinclass406_hair.tga', 6: 'tknight_hair.tga', 7: 'hair_class108.tga' }, HQHAIR4 = { 5: 'hqhair406.tga', 6: 'hqhair407.tga', 7: 'hqhair108.tga' };
const latest = (list, first, cls, evo) => { for (let e = evo; e > 0; e--) if (list[e][cls]) return list[e][cls]; return first[cls]; };
export function skin(type, name) { // type: classe e evolução (rules.js); name em minúsculas; devolve o caminho da troca ou null
  const cls = type & 15, evo = Math.min(3, type >> 4);
  const f = /^hqskin2/.test(name) ? { 13: `hqskin2class${[1, 1, 3, 4][evo]}14.jpg` }[cls] : /^(hqskin|hqlevel)/.test(name) ? latest(HQS, HQ, cls, evo) : /^(skin_|level)/.test(name) ? latest(SKINS, SKIN, cls, evo) : /^hqhair/.test(name) ? { 4: 'hqhair_r.jpg', ...evo === 3 && HQHAIR4 }[cls] : /^hair_/.test(name) ? (evo === 3 ? HAIR4 : HAIR)[cls] : null;
  return f ? PLAYER + f : null;
}

// Malha de cada item que é luz somada à cena: ItemObjectAttribute, 0x014DC9CB. Os itens com -2 (tudo luz: 4,6 4,13 4,14 4,16 5,6 5,8 5,48) ficam opacos: o desenho deles tem mais passos, não levantados.
const GLOW = Object.fromEntries([[0, 5, 1], [0, 10, 1], [0, 13, 1], [0, 14, 1], [0, 39, 1], [2, 4, 1], [2, 5, 0], [2, 6, 1], [3, 0, 1], [5, 0, 2], [5, 5, 2], [5, 7, 1], [5, 9, 1], [5, 11, 2], [5, 38, 2], [5, 45, 2], [6, 11, 1], [6, 12, 1], [6, 13, 1], [6, 14, 1], [6, 27, 1], [6, 28, 1], [6, 37, 1], [12, 0, 0], [12, 3, 0], [12, 132, 0], [12, 424, 0], [13, 0, 1]].map(([g, i, m]) => [id(g, i), m]));
export const glow = n => GLOW[n] ?? -1;

// ---- matrizes 3x4 por linhas
const angle = (x, y, z, px = 0, py = 0, pz = 0) => { const r = Math.PI / 180, [sr, cr, sp, cp, sy, cy] = [Math.sin(x * r), Math.cos(x * r), Math.sin(y * r), Math.cos(y * r), Math.sin(z * r), Math.cos(z * r)]; return [cp * cy, sr * sp * cy - cr * sy, cr * sp * cy + sr * sy, px, cp * sy, sr * sp * sy + cr * cy, cr * sp * sy - sr * cy, py, -sp, sr * cp, cr * cp, pz]; };
const times = (a, b) => Array.from({ length: 12 }, (_, i) => { const r = (i >> 2) * 4, c = i % 4; return a[r] * b[c] + a[r + 1] * b[c + 4] + a[r + 2] * b[c + 8] + (c === 3 ? a[r + 3] : 0); });
// R_ConcatTransforms (0x00A6F8DE) com a saída por cima da primeira matriz, como o cliente faz com a segunda arma (0x0108FAC3): cada casa já usa as que acabou de gravar.
const onto = (a, b) => { a = [...a]; for (let i = 0; i < 12; i++) { const r = (i >> 2) * 4, c = i % 4; a[i] = a[r] * b[c] + a[r + 1] * b[c + 4] + a[r + 2] * b[c + 8] + (c === 3 ? a[r + 3] : 0); } return a; };
const ME = angle(0, 0, 0), grow = k => ME.map((v, i) => i % 5 ? v : v * k); // os três da diagonal são 0, 5 e 10

// Arma guardada nas costas (osso 47), como na cidade.
const range = (g, a, b) => Array.from({ length: b - a + 1 }, (_, i) => id(g, a + i)), SMALL = new Set([id(0, 132), id(0, 133), id(0, 139), id(0, 140), id(0, 146), id(0, 147)]), SHIELD_A = new Set([14, 15, 27, 37].map(i => id(6, i))), SHIELD_B = new Set([16, 43].map(i => id(6, i)));
const CROSS = new Set([...range(4, 8, 14), ...[16, 18, 19, 26, 30].map(i => id(4, i))]);
const BACK = { [id(4, 20)]: [-60, 0, -80, -5, 20, 0], [id(4, 23)]: [-60, 0, -80, -5, 20, -5], [id(4, 24)]: [90, 0, -80, 10, 20, -5], [id(4, 68)]: [70, 0, 90, -10, 10.5, 10], [id(4, 73)]: [70, 0, 90, -10, 14, 10], [id(4, 74)]: [70, -10, 90, -10, 10, 10], [id(5, 9)]: [110, 180, 90, -10, 5, -10], [id(5, 8)]: [70, 0, 90, -10, 5, 10], [id(6, 6)]: [30, 0, 90, -15, 0, -25],
  ...Object.fromEntries([160, 165, 166].map(i => [id(5, i), [70, 0, 90, 0, 7, 0]])), ...Object.fromEntries([53, 74].map(i => [id(2, i), [70, 0, 90, -10, 15, 30]])), ...Object.fromEntries([35, 36, 37].map(i => [id(3, i), [70, 0, 90, -20, 20, 40]])) };
// Espadas Temple Guard e Imperial: cada mão tem a sua posição (0x0108E255); as curtas ainda recebem o giro da segunda (0x0108E427).
const PAIR = new Set([128, 129, 134, 135, 136, 141].map(i => id(0, i))), SHORT = new Set([131, 138].map(i => id(0, i)));
export function onBack(item, kb, second) {
  if (kb === 84) return angle(...second ? [-90, 180, 90, -23, 5, -3] : [90, 180, 90, 23, 5, -28]);
  if (PAIR.has(item)) return angle(...second ? [-115, -180, 90, 23, 15, 45] : [-65, -180, 90, -23, 17, 45]);
  const g = item >> 9, M = SHORT.has(item) ? angle(...second ? [77, 0, 90, -10, 15, 40] : [65, 0, 90, -20, 17, 40]) : angle(...BACK[item] ?? (CROSS.has(item) ? [0, 20, 180, -10, 8, 40] : g === 4 ? [70, 0, 90, -10, 5, 10] : kb === 115 ? [-110, 0, 90, -5, 10, 0] : kb === 123 ? [50, -30, 95, -20, 5, 35] : SMALL.has(item) ? [70, 0, 90, -20, 15, 40]
    : SHIELD_A.has(item) ? [50, 0, 90, -28, 0, -25] : SHIELD_B.has(item) ? [30, 0, 90, -20, 0, -20] : g === 6 ? [70, 0, 90, -10, 0, 0] : [70, 0, 90, -20, 5, 40]));
  if (!second || g === 6 || item === id(4, 20) || kb === 8) return M; return kb === 11 || kb === 75 ? times(M, angle(45, 0, 0)) : onto(M, angle(145, 0, 275, 0, 10, -30));
}

// Capas: presas ao osso 19 e viradas (0x01180673 e 0x01092369); as demais asas ficam no osso 47. As de pano (12.49, 12.50, 12.135, 12.426, 12.428, 12.436 e 13.30) são simuladas em src/cloth.cpp.
const CAPE = new Set([id(12, 40), ...range(12, 154, 161), ...range(12, 172, 193), id(12, 198), id(12, 262), id(12, 269), id(12, 270), id(12, 278), id(12, 279), id(12, 284), id(12, 418), id(12, 420), id(12, 421), id(12, 429), id(12, 434), id(12, 437), id(12, 442), id(12, 444), id(12, 445), ...range(21, 0, 5)]);
// Capas de pano, como o cliente as cria (0x0113664C): imagem e osso, colunas, linhas, tipo, x, y, z, largura, altura, esferas (x, y, z, raio, osso) que empurram o pano para fora do corpo.
const TORSO = r => [4, -10, -10, -10, r, 17, 10, -10, -10, r, 17, -10, -10, 20, r + 2, 17, 10, -10, 20, r + 2, 17], back = (file, w, h) => [file, 19, 10, 10, 0x1405, 0, 15, 5, w, h, ...TORSO(35)], ribbon = (side, type, r) => [ITEM + 'monk_manto01.tga', 19, 2, 5, type, side * 25, 15, 2, 12, 180, 2, 0, -15, -20, 35, 2, 0, 0, 0, r, 17];
const FIELD = back(ITEM + 'nccape.tga', 180, 170), MONK = [back(ITEM + 'monke_manto.tga', 180, 170), ribbon(1, 0x9000, 45), ribbon(-1, 0x11000, 50)], LORD = [['/assets/Player/darklordrobe.tga', 19, 10, 10, 0x1005, 0, 8, 10, 180, 180, ...TORSO(25)]];
export const CLOTH = new Map([[id(12, 49), [FIELD]], [id(12, 428), [FIELD]], [id(12, 135), [back(ITEM + 'nccape.tga', 150, 130)]], [id(12, 50), MONK], [id(12, 436), MONK], [id(13, 30), LORD], [id(12, 426), LORD]]);
// Capa do Battle Soccer, a mesma para os dois times; a cor é posta em src/main.cpp (0x01145D5F).
export const BANNER = ['/assets/Player/robe01.jpg', '/assets/Player/robe02.jpg', [19, 10, 10, 0x405, 0, 10, 0, 75, 120, 0]];
// As do Illusion Knight e a 12.154 têm giro e deslocamento próprios (0x01091CBA e 0x01091EE8).
const KNIGHT = [[-12, -5], [-12, -5], [-37, -15], [-37, -15], [-30, -25], [-30, -25], [-145, 0], [-145, 0]];
const cape = n => n >= id(12, 172) && n <= id(12, 179) ? angle(0, -90, -180, ...KNIGHT[n - id(12, 172)]) : n === id(12, 154) ? angle(0, 90, 0, -30, -12, 0) : angle(0, 90, 0, -47, -7, 0);

// Parado e andando de cada classe sem arma na mão.
const STAND = { 2: 2, 5: 3, 7: 5, 8: 6, 9: 6, 10: 1, 11: 1, 12: 2, 14: 6, 15: 8 }, WALK51 = new Set([2, 5, 7, 8, 9, 12, 14]);
export const bare = cls => [STAND[cls] ?? 1, WALK51.has(cls) ? 51 : 50];
// Com a arma na mão, fora da cidade. right e left: [id, KindB, duas mãos] ou null.
export function armed(cls, right, left) {
  if (left?.[1] === 89) return [33, right ? 65 : 66]; if (left?.[1] === 114) return right ? [35, 68] : [36, 69]; if (right?.[1] === 90) return [34, 67];
  if (cls === 10 && right?.[1] === 84 && left?.[1] === 84) return [32, 64]; if (right?.[1] === 8 || left?.[1] === 8) return [15, 56]; if (right?.[1] === 9 || left?.[1] === 9) return [16, 57];
  const w = right ?? (left && left[0] >> 9 !== 6 ? left : null); if (!w) return bare(cls); const [n, , two] = w, g = n >> 9;
  if (g < 3) return !two ? cls === 9 ? [29, 63] : cls === 15 ? [37, 70] : [11, 52] : [21, 23, 25, 31].includes(n) ? [28, 62] : [12, 53];
  if (g === 3) return cls === 7 ? [18, 55] : n === id(3, 1) ? [13, 54] : n === id(3, 2) ? [13, 55] : two ? [14, 55] : [11, 55];
  if (g === 5) return n >= id(5, 14) && n <= id(5, 20) ? [17, 58] : two ? [14, 55] : [11, 52]; return bare(cls);
}

// Quadros por passo de 1/25 s de cada ação: tabela de 0x01641C39, com o que SetPlayerWalk muda ao andar (0x0117151D). O Rage Fighter tem os dele.
const PACE = { 1: .28, 2: .28, 3: .24, 5: .28, 6: .28, 8: .28, 11: .26, 12: .24, 13: .24, 14: .28, 15: .26, 16: .22, 17: .3, 18: .2, 19: .28, 20: .28, 21: .28, 22: .3, 23: .3, 24: .225, 25: .3, 26: .3, 27: .3, 28: .24, 29: .15, 32: .26, 33: .25, 34: .25, 35: .25, 36: .25, 37: .2, 56: .4, 59: .43, 61: .35, 62: .3, 63: .4, 64: .4, 65: .43, 66: .43, 67: .4, 68: .43, 69: .43, 70: .43, 86: .76, 87: .36, 91: .3, 92: .3, 93: .3, 94: .3, 95: .3, 96: .3, 97: .3, 98: .35, 99: .35, 100: .35, 101: .35, 102: .35 };
const pace = (cls, a) => T * (cls === 6 && a >= 50 && a <= 60 ? .32 : cls === 6 && a >= 79 && a <= 90 ? .28 : PACE[a] ?? (a < 61 ? .33 : .34));
// Parado, andando e correndo em cada lugar: área segura, fora dela, na água e no céu. SetPlayerWalk (0x011713BA) e SetPlayerStop (0x011731FB).
export function moves(cls, right, left, wings) {
  const [R, L] = [right?.[1], left?.[1]], g = n => right ? right[0] >> 9 === n : false, guns = cls === 10 && R === 84 && L === 84, hand = armed(cls, right, left), calm = [...bare(cls), cls === 11 ? 99 : 79];
  const fly = R === 9 || L === 9 ? [21, 90] : guns ? [22, 91] : L === 89 ? [23, 92] : R === 90 ? [24, 93] : L === 114 ? right ? [26, 94] : [27, 95] : [[2, 5, 8, 14].includes(cls) ? 25 : 19, 89], sky = [...fly, fly[1]];
  const run = !right && !left ? calm[2] : right && right[0] >> 9 < 3 ? left && left[0] >> 9 < 3 ? cls === 6 ? 79 : 81 : !right[2] ? 80 : [21, 23, 25, 31].includes(right[0]) ? 96 : 82 : cls === 11 ? 98 : cls === 12 && R === 90 ? 100 : L === 114 ? right ? 101 : 102 : right && right[0] >= id(5, 14) && right[0] <= id(5, 20) ? 86 : g(5) ? right[2] ? 83 : 80
    : cls === 7 && g(3) ? 87 : cls === 10 && (R === 84 || L === 84) ? 97 : g(3) ? 83 : R === 8 || L === 8 ? 84 : R === 9 || L === 9 ? 85 : 79;
  const field = wings ? sky : [...hand, run]; return [calm, field, wings ? sky : [hand[0], 61, 88], sky].map(s => s.map(a => [a, pace(cls, a)]));
}

// Golpes com o que está nas mãos: SetPlayerAttack, 0x01173FB1. Velocidade: 0x0116E98B (quadros por passo de 1/25 s; o segundo número soma por ponto de velocidade de ataque).
const FAST = [.6, .004], HIT = [.25, .004], SHOT = [.3, .002], ANGEL = new Set([21, 23, 25, 31]); // 0.21, 0.23, 0.25 e 0.31
export function swings(cls, right, left) {
  const g = w => w ? w[0] >> 9 : -1, blade = w => w && g(w) < 3, r = right, l = left && g(left) !== 6 ? left : null, make = (acts, [keys, more] = HIT, draw = 0) => ({ blows: acts, keys: keys * T, more: more * T, draw, shock: 337, shockKeys: .4 * T, die: cls === 13 ? 353 : 349, dieKeys: .45 * T });
  const fist = () => make([7, 8, 9, 12, 14].includes(cls) ? [112] : [111], FAST);
  if (r?.[1] === 8 || l?.[1] === 8) return make([126], SHOT); if (r?.[1] === 9 || l?.[1] === 9) return make([127], SHOT); if (r?.[1] === 84 && l?.[1] === 84) return make([131]); if (r?.[1] === 84 || l?.[1] === 84) return make([132]);
  if (blade(r) && !r[2]) return cls === 9 ? make([130]) : blade(l) ? make([113, 115, 114, 116]) : make([113, 114]);
  if (blade(r)) return ANGEL.has(r[0]) ? make([120]) : make([117, 118, 119]); if (blade(l)) return make([115, 116], HIT, 1);
  if (g(r) === 5) return r[2] ? make([163, 164], HIT, 1) : cls === 12 ? make([112], FAST) : make([113, 114], HIT, 1);
  if (g(r) === 3) return r[0] === id(3, 1) || r[0] === id(3, 2) ? make([121]) : cls === 7 ? make([122]) : make([123, 124, 125]); return fist();
}

// Peças de cristal que cada parte da armadura ganha no +15: 0x014D7A04. Arquivo, osso, giro e deslocamento.
const CRYSTAL = [[['head', 20, 180, -90, 0, 28, 20, 0]], [['bodyleft', 35, 0, -90, 0, 5, -20, 0], ['bodyright', 26, 0, -90, 0, 5, -20, 0]], [['pantleft', 3, 0, 90, 180, 25, 5, -5], ['pantright', 10, 0, 90, 180, 25, 5, 5]], [['armleft', 36, 0, -90, 0, 30, 0, 20], ['armright', 27, 0, -90, 0, 30, 0, -20]], [['bootleft', 4, 0, 90, 180, 20, 15, -10], ['bootright', 11, 0, 90, 180, 20, 15, 10]]];
// Nível do conjunto completo, que decide a aura: 0x0115A9CA. O Magic Gladiator não usa elmo e o Rage Fighter não usa luvas. Abaixo de +9 não conta.
export function fullSet(cls, ids, lv) { const use = [2, 3, 4, 5, 6].filter(p => !(cls === 3 && p === 2) && !(cls === 6 && p === 5)), low = Math.min(...use.map(p => ids[p] === NONE ? 0 : (lv[p] ?? 0) & 15)); return low >= 9 && use.every(p => ids[p] % 512 === ids[6] % 512) ? low : 0; }

// Anel que troca o corpo (13,76 a 13,78 e 13,122): o servidor manda o anel no lugar do elmo. O cliente desenha um modelo só com os ossos do jogador (SubType 0x541, 0x5BB, 0x5BC e 0x552); armas e asas continuam.
const BODY = new Map([[76, 'panda'], [77, 'panda_brown'], [78, 'panda_pink'], [122, 'trans_skeleton']].map(([i, f]) => [id(13, i), ITEM + f + '.bmd']));
// Elmos que mostram o rosto: o cliente desenha a cabeça da classe por baixo (0x011766A0).
const FACE = new Set([0, 2, 10, 11, 12, 13, 63, 65, 68, 70, 87, 88, 89, 186, 187, 335, 377].map(i => id(7, i)));
// Monta a ficha para o carregador. body: ficha da classe; ids: casas 0 a 7; lv: o nível de cada uma; items: id -> [modelo, KindB, duas mãos].
export function outfit(type, body, ids, items, lv = []) {
  const cls = type & 15;
  const at = p => ids[p] === NONE || !items[ids[p]] ? null : [ids[p], items[ids[p]][1], !!items[ids[p]][2]], file = p => ITEM + items[ids[p]][0], attach = [], both = (bone, m) => ({ use: [bone, m], town: [bone, m] });
  for (const p of [0, 1]) {
    const it = at(p); if (!it) continue; const [n, kb] = it, second = kb === 8 || (p === 1 && kb !== 10), back = [47, onBack(n, kb, second)], hand = [second ? 42 : 33, ME];
    attach.push({ file: file(p), id: n, lv: lv[p] ?? 0, glow: glow(n), ...(kb === 89 ? both(17, times(angle(0, 0, 0, 26, 20, 25), grow(1.12))) : kb === 90 ? both(33, ME) : kb === 114 ? both(42, ME) : n === id(4, 7) || n === id(4, 15) || kb === 75 ? { use: back, town: back } : kb === 14 ? { use: hand, town: [-1, ME] } : { use: hand, town: back }) });
  }
  if (at(7) && !CLOTH.has(ids[7])) attach.push({ file: file(7), id: ids[7], lv: lv[7] ?? 0, glow: glow(ids[7]), ...(CAPE.has(ids[7]) ? { use: [19, cape(ids[7])] } : { bone: 47, z: 15 }), keys: .25 * T });
  for (let p = 2; p < 7; p++) if (at(p) && (lv[p] & 15) === 15) for (const [name, bone, ...m] of CRYSTAL[p - 2]) attach.push({ file: ITEM + 'class15_' + name + '.bmd', piece: true, lv: 15, ...both(bone, angle(...m)) });
  // Luzes ao longo da mão com arma +15 (0x014D7B97) e olhos do conjunto +15 (0x01155BFA).
  const aura = fullSet(cls, ids, lv), spots = [0, 1].flatMap(p => at(p) && (lv[p] & 15) === 15 ? [[[27, 36][p], 1, 0, 0, 0], [[27, 36][p], 1, 10, 0, 0], [[27, 36][p], 1, 20, 0, 0], [[28, 37][p], 2, 10, 0, 0]] : []); if (aura === 15) spots.push([20, 3, 13, 10, 3], [20, 3, 13, 10, -3]);
  const capes = CLOTH.get(ids[7]); if (BODY.has(ids[2])) return { ...body, capes, hide: undefined, cls: type, parts: [BODY.get(ids[2])], lv: [null], attach, moves: moves(cls, at(0), at(1), !!at(7)), fight: swings(cls, at(0), at(1)) };
  const face = at(2) && FACE.has(ids[2]) ? [body.parts[0]] : [];
  return { ...body, capes, spots, aura, cls: type, parts: [...body.parts.map((f, i) => at(i + 2) ? file(i + 2) : f), ...face], lv: [...body.parts.map((f, i) => at(i + 2) ? [ids[i + 2], lv[i + 2] ?? 0] : null), ...face.map(() => null)], attach, moves: moves(cls, at(0), at(1), !!at(7)), fight: swings(cls, at(0), at(1)) };
}
export const place = a => { const flat = ([b, m]) => [b, ...m]; return new Float32Array([...flat(a.use ?? [a.bone, angle(0, 0, 0, 0, 0, a.z ?? 0)]), ...flat(a.town ?? a.use ?? [a.bone, angle(0, 0, 0, 0, 0, a.z ?? 0)])]); };
