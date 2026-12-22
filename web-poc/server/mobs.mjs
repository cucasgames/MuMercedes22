// NPCs e monstros de um mapa: nascem e andam pelas regras do GameServer. Ainda não lutam: isso depende de vida, dano e morte.
import fs from 'node:fs';
import path from 'node:path';
import { findPath, stepMs } from './world.mjs';

const rand = n => Math.floor(Math.random() * n);
const attrs = tag => Object.fromEntries([...tag.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
const read = (dir, f) => fs.readFileSync(path.join(dir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, '');
const GUARDS = new Set([247, 249]), MOB_SPEED = 10; // gObjPathMonsterSpeed: 10 para os números de Lorencia

export function loadMobs(dataDir, world, map) {
  const block = new RegExp(`<Map Number="${map}"[^>]*>([\\s\\S]*?)</Map>`).exec(read(dataDir, 'Monsters/MonsterSpawn.xml'));
  if (!block) throw new Error(`Mapa ${map} ausente em MonsterSpawn.xml`);
  const info = new Map([...read(dataDir, 'Monsters/MonsterList.xml').matchAll(/<Monster [^>]*>/g)].map(m => { const a = attrs(m[0]); return [+a.Index, a]; }));
  const list = [], taken = new Uint8Array(65536);
  const add = (n, x, y, dir, dist) => {
    const a = info.get(n) ?? {}; taken[y * 256 + x]++;
    list.push({ type: 256 + n, x, y, dir: dir === -1 ? rand(8) : dir, x0: x, y0: y, dist, range: +a.MoveRange || 0, guard: GUARDS.has(n), rest: false, path: [], next: Date.now() + rand(1000) });
  };
  // gObjMonster.cpp e MonsterSetBase.cpp: tipo 0 nasce no ponto exato, 1 em qualquer casa livre da área, 2 a até três casas do ponto.
  const free = (x0, y0, w, h) => { for (let i = 0; i < 100; i++) { const x = x0 + rand(w), y = y0 + rand(h); if (x >= 0 && y >= 0 && x < 256 && y < 256 && !(world.attr(x, y) & 13)) return [x, y]; } return null; };
  let lost = 0;
  for (const [, spot, body] of block[1].matchAll(/<Spot ([^>]*)>([\s\S]*?)<\/Spot>/g)) for (const [tag] of body.matchAll(/<Spawn [^>]*>/g)) {
    const kind = +attrs(spot).Type, s = attrs(tag), x = +s.StartX, y = +s.StartY, dir = +(s.Dir ?? 0), dist = +(s.Distance ?? 0);
    if (kind === 0) { add(+s.Index, x, y, dir, dist); continue; }
    for (let i = 0; i < (kind === 1 ? +(s.Count ?? 1) : 1); i++) { const p = kind === 1 ? free(x, y, Math.max(1, s.EndX - x), Math.max(1, s.EndY - y)) : free(x - 3, y - 3, 7, 7); p ? add(+s.Index, ...p, dir, dist) : lost++; }
  }
  for (const [tag] of read(dataDir, 'ShopList.xml').matchAll(/<Shop [^>]*>/g)) { const s = attrs(tag); if (+s.NPCIndex >= 0 && +s.MapNumber === map) add(+s.NPCIndex, +s.PosX, +s.PosY, +s.Dir, 0); }

  const open = (x, y) => world.walkable(x, y) && !(world.attr(x, y) & 2); // zzzpath.h, CanWeMoveForward: o caminho todo evita a casa com atributo 2
  // Um pensamento por vez: metade das vezes descansa; senão sorteia até dez destinos perto, sem se afastar do nascimento.
  function think(m, now) {
    if (rand(2) === 0) { m.next = now + 500; return; }
    m.next = now + 1000; if (!m.range || m.dist < 1) return;
    for (let i = 0; i < 10; i++) {
      const x = m.x + rand(m.range * 2 + 1) - m.range, y = m.y + rand(m.range * 2 + 1) - m.range; if (x < 0 || y < 0 || x > 255 || y > 255 || (x === m.x && y === m.y)) continue;
      const a = world.attr(x, y); if (m.guard ? a & 2 : a & 15 || taken[y * 256 + x]) continue;
      if (Math.trunc(Math.hypot(x - m.x0, y - m.y0)) > m.dist) continue;
      const p = findPath(world, m.x, m.y, x, y, 300, open); if (!p || p.length > 14) continue;
      taken[m.y * 256 + m.x]--; taken[y * 256 + x]++; m.path = p; m.next = now; return;
    }
  }
  // Avança quem já pode agir. step(m, x, y, ms) avisa cada passo, antes de mudar a posição.
  function tick(now, step) {
    for (const m of list) {
      if (now < m.next) continue;
      if (!m.path.length) { think(m, now); if (!m.path.length) continue; }
      const [x, y] = m.path.shift(), dx = x - m.x, dy = y - m.y, ms = stepMs(dx, dy, MOB_SPEED);
      step(m, x, y, ms);
      m.next = now + ms + (m.path.length ? 0 : m.guard ? 3000 : 500);
    }
  }
  const names = Object.fromEntries([...new Set(list.map(m => m.type - 256))].map(n => [n, info.get(n)?.Name ?? '']));
  return { list, tick, lost, names };
}
const DIRS = [0, 1, 2, 7, 0, 3, 6, 5, 4]; // RoadPathTable: 0 é (-1,-1) e segue no sentido horário
export const dirOf = (dx, dy) => DIRS[(dy + 1) * 3 + dx + 1];
