// Tempo de cada golpe e de cada magia, pela velocidade de ataque ou pela mágica: CAttackSpeedData do GameServer (AttackSpeedData.cpp), no modo que o
// AntiHack.ini usa (SpeedHackTableMode = 2). É o tempo que o movimento leva no cliente. Magia fora do modelo cai na tabela por faixa de velocidade.
import fs from 'node:fs';
const { actions, skills } = JSON.parse(fs.readFileSync(new URL('./attack-speed.json', import.meta.url))), FRAME = 40, GAP = 200, FEW = .01;
const index = JSON.parse(fs.readFileSync(new URL('../web/magias/indice.json', import.meta.url)));
const TABLE = [[8, 1016], [11, 969], [14, 937], [17, 922], [20, 875], [25, 828], [29, 781], [34, 703], [40, 672], [46, 640], [54, 593], [62, 547], [72, 515], [96, 437], [112, 390], [131, 359], [156, 312], [187, 282], [229, 235], [287, 187], [374, 156], [520, 93], [812, 16], [10000, 10]];
const NOT_ARMS = new Set([10, 11, 14, 15, 75, 89, 90, 91, 114]), BOWS = [8, 9], GUN = 84;
// O que está nas mãos: 0 nada, 1 arma, 2 cajado de duas mãos, 3 arco ou besta, 4 pistola (GetWeaponType). bare: o que a tabela por faixa olha.
export function hold(cls, right, left) {
  const arm = d => !!d && !NOT_ARMS.has(d.kb), any = l => [right, left].some(d => d && l.includes(d.kb));
  const kind = cls === 2 && any(BOWS) ? 3 : cls === 10 && any([GUN]) ? 4 : [0, 3, 11].includes(cls) && right && right.id >> 9 === 5 && right.two ? 2 : arm(right) || arm(left) ? 1 : 0;
  return { kind, right: !!right, left: !!left, arm: arm(right) || arm(left) };
}
const rate = ([, type, base, more, cap, top], s) => { const v = type === 2 ? s.magic : s.speed; return !type ? base : cap > 0 && v >= cap ? base + top : base + v * more; };
// s: números de combat.stats, com cls, held, speed e magic. n: magia de base; 0 é o golpe comum.
function modeled(s, n) {
  const k = skills[n], by = k?.by[s.cls]; if (!by) return 0; const l = n === 0 ? by[s.held.kind] ?? Object.values(by).flat() : Object.values(by).flat(); let best = 0;
  for (const a of l) {
    const m = actions[a], go = m && rate(m, s); if (!(go > 0)) continue; let t = Math.max(1, Math.ceil(m[0] / go - FEW)) * FRAME;
    if (k.hits) { const [hits, add, mul] = k.hits, fast = s.speed * mul + add, first = Math.ceil(hits / go - FEW), end = first * go; if (fast > 0 && m[0] > end) t = (Math.ceil((m[0] - end) / fast - FEW) + first) * FRAME; }
    if (!best || t < best) best = t;
  } return best && Math.max(best, k.gap ? GAP : 0);
}
function tabled(s, n) {
  const { right, left, arm } = s.held; let t = TABLE.find(([top]) => s.speed <= top)[1], k = 1;
  if ([0, 2].includes(s.cls)) k = !right ? .55 : n ? .79 : s.cls === 2 ? .93 : 1; else if (s.cls === 5) k = !right && left ? .6 : right || left ? n ? .79 : 1 : .55; else if (s.cls === 8) k = right || left ? n ? .79 : 1 : .55; else if (!arm) k = .44;
  return Math.trunc(t * k);
}
export const wait = (s, n = 0) => modeled(s, n) || tabled(s, n);
// A velocidade que acelera o movimento da magia na tela: a mágica nos movimentos de magia, a de ataque nos outros.
export const tempo = (s, n) => index[n]?.pace?.[2] > 0 ? s.magic : s.speed;
