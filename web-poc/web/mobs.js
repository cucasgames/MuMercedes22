// NPCs e monstros de todos os mapas: número do MonsterList.xml -> modelo, escala, velocidade e armas.
// web/monstros.json sai do unpacked_main.exe, executando a rotina de criação do cliente: tools/monstros.cjs e tools/monstros-pagina.mjs.
const A = '/assets/', raw = await fetch('/monstros.json').then(r => { if (!r.ok) throw new Error('/monstros.json'); return r.json(); });
export const MOBS = Object.fromEntries(Object.entries(raw).map(([n, k]) => [n, { ...k, skeleton: A + k.skeleton, parts: k.parts.map(f => A + f), attach: (k.attach ?? []).map(a => ({ ...a, file: A + a.file })) }]));
export const LORENCIA = [0, 1, 2, 3, 4, 6, 7, 14, 226, 230, 240, 249, 250, 251, 253, 254, 255, 257, 375, 543, 547, 584, 764, 891];
const animal = f => ({ skeleton: `${A}Object1/${f}.bmd`, idle: 0, walk: 0, parts: [`${A}Object1/${f}.bmd`] });
export const FISH = animal('Fish01'), BIRD = animal('Bird01');
