// NPCs e monstros de todos os mapas: número do MonsterList.xml -> modelo, escala, velocidade e armas.
// web/monstros.json sai do unpacked_main.exe, executando a rotina de criação do cliente: tools/monstros.cjs e tools/monstros-pagina.mjs.
// web/corpos.json: o desenho próprio de cada um, malha por malha (tools/corpos.mjs).
const A = '/assets/', [raw, skins, voices] = await Promise.all(['/monstros.json', '/corpos.json', '/vozes.json'].map(f => fetch(f).then(r => { if (!r.ok) throw new Error(f); return r.json(); })));
// web/vozes.json: os sons que cada mapa toca por conta própria (tools/vozes.cjs); um número é a classe de quem tem corpo de personagem e grita como gente.
const voice = (n, k) => k.cries?.[4] ? {} : typeof voices[n] === 'number' ? { person: voices[n] } : voices[n] ? { cries: voices[n].map((f, i) => f || k.cries?.[i] || '') } : {};
// Papais Noéis dos presentes (468 a 475): um modelo só, e o cliente põe um algarismo no nome da imagem (0x016184CF).
const dress = n => n >= 468 && n <= 475 ? { rename: { 'xmassanta.jpg': `xmassanta${n - 467}.jpg` } } : {};
export const MOBS = Object.fromEntries(Object.entries(raw).map(([n, k]) => [n, { ...k, ...voice(n, k), ...dress(+n), skeleton: A + k.skeleton, parts: k.parts.map(f => A + f), attach: (k.attach ?? []).map(a => ({ ...a, file: A + a.file })), coat: skins.kinds[n]?.map(r => r.with(5, skins.textures[r[5]])) }]));
export const LORENCIA = [0, 1, 2, 3, 4, 6, 7, 14, 226, 230, 240, 249, 250, 251, 253, 254, 255, 257, 375, 543, 547, 584, 764, 891];
const animal = f => ({ skeleton: `${A}${f}.bmd`, idle: 0, walk: 0, parts: [`${A}${f}.bmd`] });
// Bichos de cada mapa: 0x00A0A3F8 (voam) e 0x00A0BF09 (andam). [quantos voam, jeito, quantos andam, jeito, modelos por vaga]; o jeito está em src/fx.cpp. Vagas 6 e 7: águas-vivas, com malha de luz (0x00A0C923).
const BAT = 'Object2/Bat01', RAT = 'Object2/Rat01', cave = [5, 1, 3, 1, { 0: RAT, 1: BAT }], crow = [5, 0, 0, 0, { 1: 'Object12/Crow01' }];
const FAUNA = { 0: [5, 0, 3, 0, { 0: 'Object1/Fish01', 1: 'Object1/Bird01' }], 1: cave, 3: [5, 2, 0, 0, { 1: 'Object1/Butterfly01' }], 4: [5, 1, 0, 0, { 1: BAT }], 6: [0, 0, 3, 2, { 0: 'Object7/Bug01' }], 7: [0, 0, 10, 3, Object.fromEntries([4, 5, 6, 7, 8, 9].map((n, i) => [i + 2, `Object8/Fish0${n}`]))], 52: crow };
for (let n = 11; n <= 17; n++) FAUNA[n] = crow; for (let n = 116; n <= 120; n++) FAUNA[n] = cave;
export const faunaOf = map => { const f = FAUNA[map]; return f && { set: f.slice(0, 4), cast: Object.entries(f[4]).map(([slot, file]) => [+slot, slot > 5 ? { ...animal(file), glow: 0 } : animal(file)]) }; };
