// Penalidade dos mapas altos (MapPenalty.xml, MapPenalty.cpp, CalcPenaltyDamage*, ExpPenaltyCalc): quem está abaixo do nível do mapa bate menos, apanha mais e ganha menos experiência.
// up: correção de dano da pessoa (asas da 5ª classe); m.up: a do monstro (DamageCorrection do MonsterList.xml).
import fs from 'node:fs';
import path from 'node:path';
export function loadPenalty(dataDir) {
  const text = fs.readFileSync(path.join(dataDir, 'Map/MapPenalty.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), on = /<MapPenalty\s+Enable="1"/.test(text), maps = new Map(on ? [...text.matchAll(/<Map Number="(\d+)" PenaltyLevel="(\d+)"/g)].map(m => [+m[1], +m[2]]) : []), int = Math.trunc;
  const gap = (map, level) => Math.max(0, Math.min(7, (maps.get(map) ?? 0) - level)), cut = (map, level, up, m) => { const g = gap(map, level); return g ? g * 10 + Math.max(0, (m?.up ?? 0) - (up ?? 0)) : 0; };
  return {
    maps, gap,
    dealt: (map, level, up, m, dmg) => dmg > 0 ? Math.max(0, int(dmg * (100 - cut(map, level, up, m)) / 100)) : dmg,
    taken: (map, level, up, m, dmg) => dmg > 0 ? int(dmg * (100 + cut(map, level, up, m)) / 100) : dmg,
    exp: (map, level, exp) => int(exp * (100 - gap(map, level) * 10) / 100),
  };
}
