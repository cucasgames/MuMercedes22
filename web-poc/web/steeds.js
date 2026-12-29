// Montarias, ajudantes e espíritos: modelo, tamanho, assento e ritmo lidos das classes MURide_* do main.exe (vtables 0x01D8E6A0 a 0x01D8ECBC); ajudantes, de Data/Local/pet.bmd.
const id = (g, i) => g * 512 + i, SKILL = '/assets/Skill/', ITEM = '/assets/Item/', T = 25; // o ritmo do cliente é em quadros por passo de 1/25 s
const pace = (all, more = {}) => Array.from({ length: 8 }, (_, i) => (more[i] ?? all) * T), sit = (seat, z) => ({ seat, z });
const ride = (file, scale, seat, rates) => ({ file: SKILL + file + '.bmd', scale, ...seat, rates });
const BASE = .4, slow = pace(BASE, { 0: .2, 1: .2, 5: .2 }), RIDES = {
  [id(13, 2)]: ride('Rider01', 1, sit('Bip01 Spine', 20), pace(.34)), [id(13, 3)]: ride('Rider02', 1, sit('Bip01 Spine1', 50), pace(.34)), [id(13, 4)]: ride('DarkHorse', 1, sit('Bip01 Spine1', 30), pace(.34, { 0: .3, 1: .3, 4: .3, 7: .3 })), [id(20, 247)]: ride('Divine_Horse', 1, sit('sit_pos_0', 0), pace(BASE, { 0: .1, 1: .35 })), [id(12, 471)]: ride('ghost_horse', 1, sit('sit_pos_0', 10), slow),
};
for (const [a, b, f, g] of [[483, 484, ['icedragon', .85, 0, slow], ['icedragon_rare', .85, 0, slow]], [75, 76, ['fiercelion', 1.2, 0, pace(BASE, { 0: .2, 1: .2, 5: .2, 3: .7 })], ['fiercelionR', 1.2, 0, pace(BASE, { 0: .2, 1: .2, 5: .2, 3: .7 })]], [83, 84, ['shiningtails', 1.2, 10, pace(BASE, { 0: .35, 1: .35, 2: .5, 3: .7 })], ['rare_shiningtails', 1.35, 10, pace(BASE, { 0: .35, 1: .35, 2: .5, 3: .7 })]],
  [93, 94, ['Ur', .23, 15, pace(BASE, { 0: .2, 1: .2, 2: .25, 3: .35 })], ['UrUp', .24, 20, pace(BASE, { 0: .2, 1: .2, 2: .3, 3: .4 })]], [51, 52, ['Leviathan', 1, 15, pace(BASE, { 0: .2, 1: .2, 2: .3, 3: .3, 4: .35 })], ['Leviathan_rare', 1, 15, pace(BASE, { 0: .2, 1: .2, 2: .3, 3: .3, 4: .35 })]], [53, 54, ['taurus', 1.85, 15, pace(BASE, { 0: .25, 1: .25, 2: .35, 3: .35, 4: .35 })], ['taurus_rare', 1.85, 15, pace(BASE, { 0: .25, 1: .25, 2: .35, 3: .35, 4: .35 })]], [55, 56, ['rhino', 1.9, 0, pace(BASE, { 0: .25, 1: .25, 2: .5, 3: .7 })], ['rhino_rare', 1.9, 0, pace(BASE, { 0: .25, 1: .25, 2: .5, 3: .7 })]]])
  for (const [n, [file, scale, z, rates]] of [[a, f], [b, g]]) RIDES[id(12, n)] = ride(file, scale, sit('sit_pos_0', z), rates);
// MUUN de montar: classe CMuunRide (vtable 0x01D5527C), modelos em 0x006FF4A0, ritmos em 0x00700234. Não têm corrida: correndo, usam o passo de andar (ritmo 0 na ação 3).
// shine: cor do raio e do clarão que deixam no caminho (0x007006C1).
const GLINT = { 231: [.9, .1, .1, .9, .1, .1], 326: [1, .98, .65, .9, .1, .1], 328: [.9, 1, .65, 1, .5, 0], 330: [1, .98, .65, .1, 1, 0] };
for (const [n, file, scale, walk] of [[231, 'wolfpetVehicle', .6, .8], [232, 'wolfpetVehicle_evol', .6, .8], [326, 'rippen_ride', .9, .4], [327, 'rippenUp_ride', .9, .4], [328, 'pon_ride', .9, .4], [329, 'ponUp_ride', .9, .4], [330, 'griffs_ride', .9, .4], [331, 'griffsUp_ride', .9, .4]]) RIDES[id(16, n)] = { ...ride(file, scale, sit('Bip01 Spine1', 30), pace(.3, { 2: walk, 3: 0 })), own: 1, shine: GLINT[n] ?? GLINT[n - 1] };
// O modelo do Fenrir não tem o osso sit_pos_0 que o cliente procura: aqui o assento é o do cavalo, ESTIMADO.
const FENRIR = { 0: 'fenril_red', 1: 'fenril_black', 2: 'fenril_blue', 4: 'fenril_gold' };
export const rideOf = (n, color) => n === id(13, 37) ? ride(FENRIR[color] ?? FENRIR[0], 1, sit('Bip01 Spine1', 30), pace(BASE, { 2: 1, 3: .6 })) : RIDES[n];

// O tamanho 0,7 de quem pousa no ombro vem de 0x0072E61D (constante 0x01D548E0).
// way 0 voa acima da pessoa, 1 ronda perto do chão, 2 pousa no ombro. Anjo e diabinho não estão no pet.bmd: usam o voo dos outros e o tamanho é ESTIMADO.
const pet = (file, scale, way, keys, speed, plus, high) => ({ file, scale, way, keys: keys * T, speed, plus, high, own: way === 2 ? .5 : 3 }), fly = (f, s, plus = 0, speed = 1.8) => pet(ITEM + f + '.bmd', s, 0, .5, speed, plus, 230), walk = (f, s, keys, high = 20) => pet(ITEM + f + '.bmd', s, 1, keys, 2.3, 0, high), perch = f => pet(SKILL + f + '.bmd', .7, 2, .4, 0, 0, 0);
// halt: o pet.bmd dá ao unicórnio o movimento 6, que o cliente não registra (0x01077FB0 só cria 1 a 5 e 7): sem ele o modelo não anima (0x01060770) nem segue a pessoa. Seguir é NOSSO; parado, fica quieto como lá.
export const PETS = { [id(13, 0)]: { ...fly('helper01', 1), glow: 1 }, [id(13, 1)]: fly('helper02', 1), [id(13, 64)]: { ...fly('demon', .2, 5, 1), own: -1 }, [id(13, 65)]: fly('maria', .4), [id(13, 67)]: walk('xmas_deer', .8, .5), [id(13, 80)]: walk('PandaPet', .8, .5), [id(13, 106)]: { ...walk('pet_unicorn', .6, .8), halt: 1 }, [id(13, 123)]: walk('skeletonpet', .4, .5, 50), [id(13, 469)]: walk('PandaPet', .8, .5), [id(13, 470)]: walk('skeletonpet', .4, .5, 50),
  [id(13, 5)]: { ...perch('darkspirit'), walk: 1 }, [id(20, 248)]: { ...perch('DivineSpirit_N'), walk: 1 }, [id(20, 249)]: { ...perch('DivineSpirit_R1'), walk: 1 }, [id(20, 250)]: { ...perch('DivineSpirit_R2'), walk: 1 }, [id(20, 256)]: { ...perch('DivineSpirit_R2'), walk: 1 } };

// Ações da pessoa montada, conforme classe e armas: 0x00DDCC2C e 0x00DDCC9F. Parada, andando, correndo e golpeando.
export function reins(cls, right, left) {
  const n = left?.[1] === 89 ? 6 : right?.[1] === 90 ? 7 : left?.[1] === 114 ? 8 : cls === 9 ? 4 : right && left ? cls === 10 ? 5 : 3 : right ? 1 : left ? 2 : 0;
  return [38 + n, [71, 72, 73, 74, 71, 74, 75, 76, 77][n], [103, 104, 105, 106, 103, 106, 107, 108, 109][n], [342, 343, 344, 345, 342, 345, 346, 347, 348][n]];
}
