// NPCs e monstros de um mapa: nascem, andam, perseguem, atacam, morrem e renascem pelas regras do GameServer (gObjMonster.cpp).
import fs from 'node:fs';
import path from 'node:path';
import { findPath, stepMs } from './world.mjs';

const rand = n => Math.floor(Math.random() * n);
const attrs = tag => Object.fromEntries([...tag.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]));
const read = (dir, f) => fs.readFileSync(path.join(dir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, '');
const CORPSE = 3000; // quanto o corpo fica no chão: ESTIMADO
const GUARDS = new Set([247, 249]);
// gObjPathMonsterSpeed (PathSystem.cpp).
const SLOW = [[817, 820], [855, 858], [884, 887], [901, 904], [933, 936], [951, 954]], speedOf = (n, a) => SLOW.some(([x, y]) => n >= x && n <= y) ? 8 : n > 988 && +a.MoveSpeed > 0 ? Math.max(1, Math.trunc(4000 / a.MoveSpeed)) : 10;
// Quem é NPC: a lista de gObjSetMonster (user.cpp). O resto é monstro. Armadilha é quem age por gObjMonsterTrapAct.
const NPCS = new Set([367, 371, 379, 385, 415, 416, 417, 464, 465, 478, 479, 492, 522, 540, 603, 604, 643, 651, 695, 748, 758, 873, 874, 891]); for (const [a, b] of [[204, 259], [368, 370], [375, 377], [380, 384], [406, 408], [450, 453], [467, 475], [541, 547], [566, 568], [577, 584], [658, 668], [682, 688], [719, 725], [764, 766], [939, 941]]) for (let n = a; n <= b; n++) NPCS.add(n); // 758: o Portal das Dimensões abre a janela do Labirinto (0x0149A115)
export const isNpc = n => NPCS.has(n), isTrap = n => (n >= 100 && n <= 110) || n === 523;

export function loadMobs(dataDir, world, map, away = new Set(), ease = () => 1) { // ease: a parte da vida com que os monstros nascem; away: NPCs que mudam de mapa, postos por fora
  const block = new RegExp(`<Map Number="${map}"[^>]*>([\\s\\S]*?)</Map>`).exec(read(dataDir, 'Monsters/MonsterSpawn.xml'));
  const info = new Map([...read(dataDir, 'Monsters/MonsterList.xml').matchAll(/<Monster [^>]*>/g)].map(m => { const a = attrs(m[0]); return [+a.Index, a]; }));
  const soft = (hp, n) => Math.trunc(hp * ease(map, n)), fighter = a => ({ foe: true, level: +a.Level, base: +a.HP, max: soft(+a.HP, +a.Index), hp: soft(+a.HP, +a.Index), attack: { level: +a.Level, min: +a.DamageMin, max: +a.DamageMax, defense: +a.Defense, magic: +a.MagicDefense || 0, rate: +a.AttackRate, block: +a.BlockRate, absorb: +a.DamageAbsorption || 0, extra: +a.ExtraDefense || 0, up: +a.DamageCorrection || 0, expLevel: +a.ExpLevel || 0 }, soul: { el: +a.PentagramMainAttrib || 0, pattern: +a.PentagramAttribPattern || 0, min: +a.PentagramDamageMin || 0, max: +a.PentagramDamageMax || 0, rate: +a.PentagramAttackRate || 0, block: +a.PentagramDefenseRate || 0, def: +a.PentagramDefense || 0, stern: a.PunishImmune === '1' }, reach: +a.AttackRange, sees: +a.ViewRange, pace: +a.AttackSpeed, regen: +a.RegenTime * 1000 + 1000, prey: null, count: 0, hurt: new Map(), dead: false, gone: false, back: 0, rot: 0 });
  const list = [], taken = new Uint8Array(65536);
  // Elemento: o do lugar onde nasce vale mais que o do MonsterList; 6 sorteia um dos cinco.
  const element = (v, own) => (v ||= own) > 5 ? 1 + rand(5) : v;
  const add = (n, x, y, dir, dist, el = 0) => {
    if (away.has(n)) return; const a = info.get(n) ?? {}; taken[y * 256 + x]++;
    list.push({ type: 256 + n, x, y, dir: dir === -1 ? rand(8) : dir, x0: x, y0: y, spot: y * 256 + x, dist, ...(isTrap(n) ? { trap: true, attack: fighter(a).attack, reach: +a.AttackRange, pace: +a.AttackSpeed, idle: +a.MoveSpeed } : !isNpc(n) && n !== 200 && a.IsTrap !== '1' && +a.HP > 0 ? fighter(a) : {}), range: isNpc(n) && !GUARDS.has(n) ? 0 : +a.MoveRange || 0, speed: speedOf(n, a), ...(n === 200 && { ball: true, still: true }), guard: GUARDS.has(n), rest: false, path: [], next: Date.now() + rand(1000) }); const m = list.at(-1); if (m.foe) m.el = element(el, m.soul.el);
  };
  // gObjMonster.cpp e MonsterSetBase.cpp: tipo 0 nasce no ponto exato, 1 em qualquer casa livre da área, 2 a até três casas do ponto.
  const free = (x0, y0, w, h) => { for (let i = 0; i < 100; i++) { const x = x0 + rand(w), y = y0 + rand(h); if (x >= 0 && y >= 0 && x < 256 && y < 256 && !(world.attr(x, y) & 13)) return [x, y]; } return null; };
  // Área toda dentro de parede: a casa livre mais perto, até 24 casas em volta (MonsterSetBase.cpp).
  const ring = (x0, y0) => { for (let r = 4; r <= 24; r++) { const l = []; for (let y = y0 - r; y <= y0 + r; y++) for (let x = x0 - r; x <= x0 + r; x++) if (Math.max(Math.abs(x - x0), Math.abs(y - y0)) === r && !(world.attr(x, y) & 13)) l.push([x, y]); if (l.length) return l[rand(l.length)]; } return null; };
  let lost = 0;
  for (const [, spot, body] of (block?.[1] ?? '').matchAll(/<Spot ([^>]*)>([\s\S]*?)<\/Spot>/g)) for (const [tag] of body.matchAll(/<Spawn [^>]*>/g)) {
    const kind = { 3: 1, 4: 2 }[attrs(spot).Type] ?? +attrs(spot).Type, s = attrs(tag), x = +s.StartX, y = +s.StartY, dir = +(s.Dir ?? 0), dist = +(s.Distance ?? 0), el = +(s.Element ?? 0);
    if (kind === 0) { add(+s.Index, x, y, dir, dist, el); continue; }
    for (let i = 0; i < (kind === 1 ? +(s.Count ?? 1) : 1); i++) { const p = kind === 1 ? free(x, y, Math.max(1, s.EndX - x), Math.max(1, s.EndY - y)) : free(x - 3, y - 3, 7, 7); const q = p ?? ring(x, y); q ? add(+s.Index, ...q, dir, dist, el) : lost++; }
  }
  for (const [tag] of read(dataDir, 'ShopList.xml').matchAll(/<Shop [^>]*>/g)) { const s = attrs(tag); if (+s.NPCIndex >= 0 && s.BattleCore !== '1' && +s.MapNumber === map) add(+s.NPCIndex, +s.PosX, +s.PosY, +s.Dir, 0); }

  const open = (x, y) => world.walkable(x, y) && !(world.attr(x, y) & 2); // zzzpath.h, CanWeMoveForward: o caminho todo evita a casa com atributo 2
  const claim = (m, x, y) => { taken[m.spot]--; taken[m.spot = y * 256 + x]++; };
  const far = (m, p) => Math.trunc(Math.hypot(m.x - p.x, m.y - p.y));
  // Linha sem parede entre duas casas.
  const clear = (a, b) => { const n = Math.max(Math.abs(a.x - b.x), Math.abs(a.y - b.y)); for (let i = 1; i < n; i++) if (world.attr(Math.round(a.x + (b.x - a.x) * i / n), Math.round(a.y + (b.y - a.y) * i / n)) & 4) return false; return true; };
  const here = p => !p.dead && !p.left && !p.travel && (!p.zone || p.zone.world === world), fair = p => here(p) && !(world.attr(p.x, p.y) & 1); // na área segura ninguém é alvo
  // Emotion 1 de gObjMonsterBaseAct: bate se alcança; senão anda até perto do alvo. Devolve false quando desiste.
  function chase(m, now, hit) {
    const p = m.prey; if (!fair(p) || --m.count < 0) return m.prey = null, false; const d = far(m, p);
    if (d <= m.reach) { if (!clear(m, p)) { m.prey = null; m.next = now + 500; return true; } if (m.x !== p.x || m.y !== p.y) m.dir = dirOf(Math.sign(p.x - m.x), Math.sign(p.y - m.y)); m.next = now + m.pace + (m.buffs?.[278]?.lag ?? 0); hit(m, p); return true; }
    let best = null, near = 1e9; for (let y = p.y - m.reach; y <= p.y + m.reach; y++) for (let x = p.x - m.reach; x <= p.x + m.reach; x++) { if (x < 0 || y < 0 || x > 255 || y > 255 || world.attr(x, y) & 15 || taken[y * 256 + x] || (x === p.x && y === p.y) || Math.trunc(Math.hypot(x - p.x, y - p.y)) > m.reach) continue; const k = Math.hypot(x - m.x, y - m.y); if (k < near) { near = k; best = [x, y]; } }
    const way = best && findPath(world, m.x, m.y, ...best, 500, open); m.next = now + 400; if (!way?.length || way.length > 14) return true; claim(m, ...best); m.path = way; m.next = now; return true;
  }
  // Quem é atingido vira para quem bateu (90% das vezes se o alcança; sempre que não há parede no caminho).
  function provoke(m, p) { if (m.mind || m.dead || m.still || !fair(p) || m.spare?.(p) || (far(m, p) <= m.reach ? rand(10) === 0 : !clear(m, p))) return; if (m.prey !== p) { m.prey = p; m.count = 10; } else m.count = Math.max(m.count, 10); }
  // MonsterRegenSpanTime.xml: o Kundun, o Lord Silvester e o Core Magriffy voltam num tempo sorteado entre os dois limites (SetRegenTime).
  const spans = new Map([...read(dataDir, 'Monsters/MonsterRegenSpanTime.xml').matchAll(/<Monster ([^>]*)\/>/g)].map(([, t]) => { const a = attrs(t); return [+a.Index, ['Hour', 'Minute', 'Second'].map(k => [+a['RegenMin' + k], +a['RegenMax' + k]])]; }));
  const rest = m => { const s = spans.get(m.type - 256); if (!s) return m.regen; const [h, i, e] = s.map(([a, b]) => b > a ? a + rand(b - a + 1) : a); return ((h * 60 + i) * 60 + e) * 1000; };
  const heal = k => +new RegExp(`^${k}\\s*=\\s*(\\d+)`, 'm').exec(read(dataDir, 'Common.ini'))[1], REFILL = { sec: 500, rand: heal('RefillHPRandValue'), add: heal('RefillHPAddValue'), every: heal('RefillHPInterval') };
  // gObjRefillMonsterHP: o Kundun (275 e 657) recupera 500 de vida por segundo (GameMain.cpp:1251) e, a cada intervalo do Common.ini [Kundun], mais um sorteio.
  function refill(m, now) { const n = Math.trunc((now - (m.fed ??= now)) / 1000); if (n < 1) return; m.fed += n * 1000; let more = REFILL.sec * n; m.beat = (m.beat ?? 0) + n; if (m.beat > REFILL.every) { m.beat = 0; more += rand(Math.max(1, REFILL.rand)) + REFILL.add; } m.hp = Math.min(m.max, m.hp + more); }
  function kill(m, now) { m.dead = true; m.hp = 0; m.prey = null; m.path = []; m.fed = undefined; taken[m.spot]--; m.rot = now + CORPSE; m.back = m.once ? Infinity : now + rest(m); }
  // Armadilha: gObjMonsterTrapAct. Direção 3 vigia a fila em X, 1 em Y, 8 a área em volta; sem alcance, só a própria casa.
  function spring(m, now, ground) { m.next = now + m.idle; for (const p of ground.players()) { if (!here(p)) continue; const dx = p.x - m.x, dy = p.y - m.y, r = m.reach; if (r > 0 ? m.dir === 3 ? dy === 0 && dx > 0 && dx <= r + 1 : m.dir === 1 ? dx === 0 && dy < 0 && -dy <= r + 1 : m.dir === 8 && Math.abs(dx) <= r && Math.abs(dy) <= r : dx === 0 && dy === 0) { m.next = now + m.pace; return ground.hit(m, p); } } }
  // Um pensamento por vez: metade das vezes descansa; senão sorteia até dez destinos perto, sem se afastar do nascimento.
  function think(m, now, ground) {
    if (m.mind) return m.mind(now, ground);
    if (m.foe) {
      if (m.prey && chase(m, now, ground.hit)) return;
      if (!m.prey && !m.tame) { let best = null; for (const p of ground.players()) if (fair(p) && !m.spare?.(p) && far(m, p) < m.sees && (!best || far(m, p) < far(m, best))) best = p; if (best && rand(2) === 0) { m.prey = best; m.count = 30; m.next = now + 500; return; } }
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
  // Manda andar até uma casa, no máximo quinze passos por vez.
  function stroll(m, x, y, n = 14) { if (m.dead || m.still) return false; const p = findPath(world, m.x, m.y, x, y, 1500, open)?.slice(0, n); if (!p?.length) return false; claim(m, ...p.at(-1)); m.path = p; m.next = Math.min(m.next, Date.now()); return true; }
  // Emotion 2 de gObjMonsterBaseAct: por dez pensamentos de 0,8 s, corre três casas para o lado oposto de quem bateu. Depois volta a atacar.
  function flee(m, p) {
    if (m.dead || !p) return; m.fear = 10; m.scare = p; m.prey = null; m.next = Math.min(m.next, Date.now() + 800);
    m.mind = now => { if (m.fear-- <= 0) { m.mind = undefined; m.prey = m.scare; m.count = 10; return; } m.next = now + 800; const dx = Math.sign(m.x - m.scare.x), dy = Math.sign(m.y - m.scare.y); if (dx || dy) for (let n = 3; n; n--) if (stroll(m, m.x + n * dx, m.y + n * dy, 3)) break; };
  }
  // Avança quem já pode agir. ground.step(m, x, y, ms) avisa cada passo, antes de mudar a posição; hit(m, p) é um golpe; hide e show, o corpo que some e o monstro que renasce.
  function tick(now, ground) {
    const { step } = ground; for (const m of [...list]) {
      if (m.dead) { if (!m.gone && now >= m.rot) { m.gone = true; ground.hide(m); if (m.back === Infinity) list.splice(list.indexOf(m), 1); } if (now < m.back) continue; if (m.base) m.max = soft(m.base, m.type - 256); m.turn?.(m); Object.assign(m, { dead: false, gone: false, hp: m.max, x: m.x0, y: m.y0, spot: m.y0 * 256 + m.x0, next: now + 500 }); m.hurt.clear(); taken[m.spot]++; ground.show(m); continue; }
      if (m.type === 531 || m.type === 913) refill(m, now); if (now < m.next || m.still || m.hold > now) continue; if (m.trap) { spring(m, now, ground); continue; }
      if (!m.path.length) { think(m, now, ground); if (!m.path.length) continue; } if (m.buffs?.[241]) { m.path = []; m.next = now + 500; continue; } // preso pela Radiance: bate, mas não anda
      const [x, y] = m.path.shift(), dx = x - m.x, dy = y - m.y, ms = stepMs(dx, dy, m.speed) * (m.slow > now ? 3 : 1); // devagar: um terço da velocidade
      step(m, x, y, ms, m.path[0]);
      m.next = now + ms + (m.path.length || m.prey ? 0 : m.guard ? 3000 : 500);
    }
  }
  const names = Object.fromEntries([...new Set(list.map(m => m.type - 256))].map(n => [n, info.get(n)?.Name ?? '']));
  const people = Object.keys(names).map(Number).filter(isNpc); // quem é NPC, para a página
  // Põe ou tira um NPC que muda de lugar.
  const join = (n, x, y, dir) => { away.delete(n); add(n, x, y, dir, 0); return list.at(-1); }, leave = m => { taken[m.spot]--; list.splice(list.indexOf(m), 1); };
  // ---- monstros de evento, postos e tirados por fora
  const nameOf = n => info.get(n)?.Name ?? '', sheetOf = n => { const a = info.get(n); return a && !isTrap(n) ? { type: 256 + n, ...fighter(a), range: +a.MoveRange || 0, speed: speedOf(n, a) } : { type: 256 + n }; };
  // more: hp e attack próprios; back Infinity para não renascer; still para porta e estátua; turn, chamada antes de renascer.
  const spawn = (n, x, y, dir, dist, more = {}) => { add(n, x, y, dir, dist); const m = list.at(-1); names[n] = nameOf(n); if (isNpc(n) && !people.includes(n)) people.push(n); if (m.trap) return Object.assign(m, more); if (!isNpc(n) && !m.foe) Object.assign(m, sheetOf(n)); Object.assign(m, more); if (more.hp) { m.max = more.hp; m.base = 0; } return m; };
  const mold = (m, n) => { const { regen } = m; Object.assign(m, sheetOf(n), { regen }); names[n] = nameOf(n); }; // o mesmo corpo com outro tipo
  const move = (m, x, y) => { claim(m, x, y); Object.assign(m, { x, y, path: [] }); }, wipe = () => { const l = list.splice(0); taken.fill(0); return l; };
  return { list, people, join, leave, tick, stroll, flee, provoke, kill, clear, lost, names, spawn, mold, move, wipe, free, nameOf };
}
const DIRS = [0, 1, 2, 7, 0, 3, 6, 5, 4]; // RoadPathTable: 0 é (-1,-1) e segue no sentido horário
export const dirOf = (dx, dy) => DIRS[(dy + 1) * 3 + dx + 1];
