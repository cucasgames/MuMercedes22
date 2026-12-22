// NPCs e monstros de um mapa: nascem, andam, perseguem, atacam, morrem e renascem pelas regras do GameServer (gObjMonster.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { findPath, stepMs } from './world.mjs';

const rand = n => Math.floor(Math.random() * n);
const attrs = tag => Object.fromEntries([...tag.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
const read = (dir, f) => fs.readFileSync(path.join(dir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, '');
const CORPSE = 3000; // quanto o corpo fica no chão: ESTIMADO
const GUARDS = new Set([247, 249]), MOB_SPEED = 10; // gObjPathMonsterSpeed: 10 para os números de Lorencia

export function loadMobs(dataDir, world, map) {
  const block = new RegExp(`<Map Number="${map}"[^>]*>([\\s\\S]*?)</Map>`).exec(read(dataDir, 'Monsters/MonsterSpawn.xml'));
  if (!block) throw new Error(`Mapa ${map} ausente em MonsterSpawn.xml`);
  const info = new Map([...read(dataDir, 'Monsters/MonsterList.xml').matchAll(/<Monster [^>]*>/g)].map(m => { const a = attrs(m[0]); return [+a.Index, a]; }));
  // Números de luta: de 200 em diante são NPCs e guardas, que aqui não lutam.
  const fighter = a => ({ foe: true, level: +a.Level, max: +a.HP, hp: +a.HP, attack: { level: +a.Level, min: +a.DamageMin, max: +a.DamageMax, defense: +a.Defense, rate: +a.AttackRate, block: +a.BlockRate, absorb: +a.DamageAbsorption || 0, expLevel: +a.ExpLevel || 0 }, reach: +a.AttackRange, sees: +a.ViewRange, pace: +a.AttackSpeed, regen: +a.RegenTime * 1000 + 1000, prey: null, count: 0, hurt: new Map(), dead: false, gone: false, back: 0, rot: 0 });
  const list = [], taken = new Uint8Array(65536);
  const add = (n, x, y, dir, dist) => {
    const a = info.get(n) ?? {}; taken[y * 256 + x]++;
    list.push({ type: 256 + n, x, y, dir: dir === -1 ? rand(8) : dir, x0: x, y0: y, spot: y * 256 + x, dist, ...(n < 200 && +a.DamageMax > 0 ? fighter(a) : {}), range: +a.MoveRange || 0, guard: GUARDS.has(n), rest: false, path: [], next: Date.now() + rand(1000) });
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
  const claim = (m, x, y) => { taken[m.spot]--; taken[m.spot = y * 256 + x]++; };
  const far = (m, p) => Math.trunc(Math.hypot(m.x - p.x, m.y - p.y));
  // Linha sem parede entre duas casas.
  const clear = (a, b) => { const n = Math.max(Math.abs(a.x - b.x), Math.abs(a.y - b.y)); for (let i = 1; i < n; i++) if (world.attr(Math.round(a.x + (b.x - a.x) * i / n), Math.round(a.y + (b.y - a.y) * i / n)) & 4) return false; return true; };
  const fair = p => !p.dead && !p.left && !(world.attr(p.x, p.y) & 1); // na área segura ninguém é alvo
  // Emotion 1 de gObjMonsterBaseAct: bate se alcança; senão anda até perto do alvo. Devolve false quando desiste.
  function chase(m, now, hit) {
    const p = m.prey; if (!fair(p) || --m.count < 0) return m.prey = null, false; const d = far(m, p);
    if (d <= m.reach) { if (!clear(m, p)) { m.prey = null; m.next = now + 500; return true; } if (m.x !== p.x || m.y !== p.y) m.dir = dirOf(Math.sign(p.x - m.x), Math.sign(p.y - m.y)); m.next = now + m.pace; hit(m, p); return true; }
    let best = null, near = 1e9; for (let y = p.y - m.reach; y <= p.y + m.reach; y++) for (let x = p.x - m.reach; x <= p.x + m.reach; x++) { if (x < 0 || y < 0 || x > 255 || y > 255 || world.attr(x, y) & 15 || taken[y * 256 + x] || (x === p.x && y === p.y) || Math.trunc(Math.hypot(x - p.x, y - p.y)) > m.reach) continue; const k = Math.hypot(x - m.x, y - m.y); if (k < near) { near = k; best = [x, y]; } }
    const way = best && findPath(world, m.x, m.y, ...best, 500, open); m.next = now + 400; if (!way?.length || way.length > 14) return true; claim(m, ...best); m.path = way; m.next = now; return true;
  }
  // Quem é atingido vira para quem bateu (90% das vezes se o alcança; sempre que não há parede no caminho).
  function provoke(m, p) { if (m.dead || !fair(p) || (far(m, p) <= m.reach ? rand(10) === 0 : !clear(m, p))) return; if (m.prey !== p) { m.prey = p; m.count = 10; } else m.count = Math.max(m.count, 10); }
  function kill(m, now) { m.dead = true; m.hp = 0; m.prey = null; m.path = []; taken[m.spot]--; m.rot = now + CORPSE; m.back = now + m.regen; }
  // Um pensamento por vez: metade das vezes descansa; senão sorteia até dez destinos perto, sem se afastar do nascimento.
  function think(m, now, ground) {
    if (m.foe) {
      if (m.prey && chase(m, now, ground.hit)) return;
      if (!m.prey) { let best = null; for (const p of ground.players()) if (fair(p) && far(m, p) < m.sees && (!best || far(m, p) < far(m, best))) best = p; if (best && rand(2) === 0) { m.prey = best; m.count = 30; m.next = now + 500; return; } }
    }
    if (rand(2) === 0) { m.next = now + 500; return; }
    m.next = now + 1000; if (!m.range || m.dist < 1) return;
    for (let i = 0; i < 10; i++) {
      const x = m.x + rand(m.range * 2 + 1) - m.range, y = m.y + rand(m.range * 2 + 1) - m.range; if (x < 0 || y < 0 || x > 255 || y > 255 || (x === m.x && y === m.y)) continue;
      const a = world.attr(x, y); if (m.guard ? a & 2 : a & 15 || taken[y * 256 + x]) continue;
      if (Math.trunc(Math.hypot(x - m.x0, y - m.y0)) > m.dist) continue;
      const p = findPath(world, m.x, m.y, x, y, 300, open); if (!p || p.length > 14) continue;
      claim(m, x, y); m.path = p; m.next = now; return;
    }
  }
  // Avança quem já pode agir. ground.step(m, x, y, ms) avisa cada passo, antes de mudar a posição; hit(m, p) é um golpe; hide e show, o corpo que some e o monstro que renasce.
  function tick(now, ground) {
    const { step } = ground; for (const m of list) {
      if (m.dead) { if (!m.gone && now >= m.rot) { m.gone = true; ground.hide(m); } if (now < m.back) continue; Object.assign(m, { dead: false, gone: false, hp: m.max, x: m.x0, y: m.y0, spot: m.y0 * 256 + m.x0, next: now + 500 }); m.hurt.clear(); taken[m.spot]++; ground.show(m); continue; }
      if (now < m.next) continue;
      if (!m.path.length) { think(m, now, ground); if (!m.path.length) continue; }
      const [x, y] = m.path.shift(), dx = x - m.x, dy = y - m.y, ms = stepMs(dx, dy, MOB_SPEED);
      step(m, x, y, ms);
      m.next = now + ms + (m.path.length || m.prey ? 0 : m.guard ? 3000 : 500);
    }
  }
  const names = Object.fromEntries([...new Set(list.map(m => m.type - 256))].map(n => [n, info.get(n)?.Name ?? '']));
  return { list, tick, provoke, kill, clear, lost, names };
}
const DIRS = [0, 1, 2, 7, 0, 3, 6, 5, 4]; // RoadPathTable: 0 é (-1,-1) e segue no sentido horário
export const dirOf = (dx, dy) => DIRS[(dy + 1) * 3 + dx + 1];
