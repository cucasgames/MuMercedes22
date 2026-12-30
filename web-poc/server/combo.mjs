// Combo do Blade Knight: ComboAttack.cpp (CheckCombo) e a conta Combo de Data/Scripts/Skills/Common.lua. Quem libera é a missão da pedra do Marlon (ClassQuest.xml, prêmio 203).
// Uma magia de abertura e duas das outras, diferentes entre si, cada uma até 3 s depois da anterior. Golpe comum ou qualquer outra magia desfaz.
export const OPEN = new Set([19, 20, 21, 22, 23, 631, 813]), NEXT = new Set([41, 42, 43, 232, 723, 1501, 344, 2040, 2043]), GAP = 3000;
// No original, com o combo estas trocam os três golpes por um só: SkillFireBlow, SkillSwordBlow e as da 5ª classe.
export const SINGLE = new Set([723, 1501, 2040, 2043]);
// Devolve true quando esta magia fecha o combo. n: 0 é o golpe comum.
export function chain(p, n, now) {
  if (!p.char.combo) return false; const c = p.combo;
  if (OPEN.has(n)) { p.combo = { until: now + GAP, second: 0 }; return false; }
  if (!NEXT.has(n) || !c || c.until < now) { p.combo = null; return false; }
  if (!c.second) { p.combo = { until: now + GAP, second: n }; return false; }
  p.combo = null; return c.second !== n;
}
// c: a pessoa já com os pontos somados das ajudas e da árvore. more: Combo Strengthener, em %.
export const worth = (c, more = 0) => { const n = Math.trunc(c.str * 1.5 + c.agi + c.ene); return n + Math.trunc(n * more / 100); };
