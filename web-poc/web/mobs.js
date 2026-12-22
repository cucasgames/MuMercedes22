// NPCs e monstros de Lorencia: número do MonsterList.xml -> modelo, escala, velocidade e armas.
// Tudo lido de unpacked_main.exe: criação em 0x0115FE37, arquivos em 0x01617468 e 0x01619DEC, ossos em 0x0115EB4E.
import { swings } from './outfit.js';
const A = '/assets/', N = A + 'NPC/', M = A + 'Monster/', I = A + 'Item/', P = A + 'Player/', S = A + 'Skill/', T = 25; // base de 25 quadros por segundo: ESTIMADA
const hold = (file, bone) => ({ file: I + file + '.bmd', bone }), wings = file => ({ file: I + file + '.bmd', bone: 47, z: 15, keys: .25 * T }); // asa: osso 47 e 15 de altura, 0x0117F7AB
const npc = (body, o = {}) => ({ skeleton: N + body + '.bmd', idle: 0, walk: 0, parts: [body, ...o.extra ?? []].map(f => N + f + '.bmd'), scale: .9, idleKeys: .25 * T, ...o });
const monster = (n, scale, walk, attach = []) => ({ skeleton: `${M}Monster${n}.bmd`, idle: 0, walk: 2, parts: [`${M}Monster${n}.bmd`], scale, idleKeys: .25 * T, walkKeys: walk * T, attach, fight: { blows: [3, 4, 4], keys: .33 * T, more: 0, draw: 0, shock: 5, shockKeys: .5 * T, die: 6, dieKeys: .55 * T } }); // golpes: um 3 a cada três, 0x01173FB1; velocidades: 0x01641C39
// Humanos: esqueleto do jogador. Ações por arma, 0x01173A47 (parado) e 0x011726A5 (andando).
const human = (parts, idle, walk, o = {}) => ({ skeleton: P + 'player.bmd', idle, walk, parts, scale: .9, ...o });
const set = f => ['Helm', 'Armor', 'Pant', 'Glove', 'Boot'].map(p => P + f(p) + '.bmd');

export const MOBS = {
  0: monster('01', .8, .34, [hold('Axe07', 42)]), 1: monster('02', .85, .34, [hold('Sword05', 19)]), 2: monster('03', .5, .34), 3: monster('10', .4, .34), 4: monster('01', 1.15, .34, [hold('Spear08', 42)]),
  6: monster('05', .85, .34, [hold('Staff03', 41)]), 7: monster('06', 1.6, .34, [hold('Axe03', 41), hold('Axe03', 32)]),
  14: human([S + 'Skeleton01.bmd'], 11, 52, { scale: .95, attach: [hold('Sword07', 33), hold('Shield05', 42)], fight: swings(1, [6, 0, false], null) }),
  226: npc('Breeder'), 230: npc('Alex'), 240: npc('Storage01'), 250: npc('Man01', { extra: ['ManHead01', 'ManUpper01', 'ManGloves01', 'ManBoots01'] }), 251: npc('Smith01', { scale: .95 }),
  253: npc('Girl01', { extra: ['GirlHead01', 'GirlUpper01', 'GirlLower01'] }), 254: npc('Wizard01'), 255: npc('Female01', { extra: ['FemaleHead02', 'FemaleUpper02', 'FemaleLower02', 'FemaleBoots02'] }),
  249: human(set(p => p + 'Male10'), 14, 55, { attach: [hold('Spear08', 33)] }),
  257: human(set(p => p + 'Male25'), 32, 32, { scale: 1, z: 70, attach: [wings('Wing04')] }),
  375: human(set(p => `HDK_${p}Male02`), 1, 50, { attach: [wings('Wing02')] }),
  543: npc('duprian', { scale: 1 }), 547: npc('UnitedMarkedPlace_julia', { scale: 1 }), 584: npc('Akeron/lesnar', { scale: 1.1 }), 764: npc('scent'), 891: npc('Gillard', { idleKeys: .175 * T }),
};
export const LORENCIA = Object.keys(MOBS).map(Number);
const animal = f => ({ skeleton: `${A}Object1/${f}.bmd`, idle: 0, walk: 0, parts: [`${A}Object1/${f}.bmd`] });
export const FISH = animal('Fish01'), BIRD = animal('Bird01');
