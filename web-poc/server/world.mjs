// Regras do movimento. Tudo vem dos arquivos do servidor; o cliente só pede um destino.
import fs from 'node:fs';
import path from 'node:path';

export function loadWorld(dataDir, file, mask = 12) {
  const att = fs.readFileSync(path.join(dataDir, 'Map/Terrains', file));
  if (att.length !== 3 + 65536) throw new Error(file + ' com tamanho inesperado');
  // MapClass.cpp: índice y*256+x; bits 4 e 8 impedem a passagem; na Fortaleza Imperial, também o 16 dos portões.
  const attr = (x, y) => x < 0 || y < 0 || x > 255 || y > 255 ? 12 : att[3 + y * 256 + x];
  const walkable = (x, y) => x >= 0 && y >= 0 && x < 256 && y < 256 && (att[3 + y * 256 + x] & mask) === 0;
  return { att, attr, walkable };
}

const DIRS = [[0, -1], [1, 0], [0, 1], [-1, 0], [-1, -1], [1, -1], [1, 1], [-1, 1]];

// Rascunho das buscas, um só para todas: cada busca marca as casas com o seu número, e nada precisa ser limpo nem reservado de novo.
const prev = new Uint16Array(65536), mark = new Uint32Array(65536), queue = new Uint16Array(65536); let turn = 0;
const fresh = () => { if (turn === 0xffffffff) { mark.fill(0); turn = 0; } return ++turn; };
const trail = (from, to) => { const p = []; for (let q = to; q !== from; q = prev[q]) p.push([q & 255, q >> 8]); return p.reverse(); };

// Menor caminho em passos (busca em largura), sem cortar quinas. maxNodes limita o custo por pedido; open diz quais casas servem.
export function findPath(world, sx, sy, tx, ty, maxNodes = 20000, open = world.walkable) {
  if (!open(tx, ty)) return null;
  const start = sy * 256 + sx, goal = ty * 256 + tx;
  if (start === goal) return [];
  const now = fresh(); let size = 1; queue[0] = start; mark[start] = now;
  for (let i = 0; i < size && i < maxNodes; i++) {
    const c = queue[i], x = c & 255, y = c >> 8;
    for (const [dx, dy] of DIRS) {
      const nx = x + dx, ny = y + dy, k = ny * 256 + nx;
      if (mark[k] === now || !open(nx, ny)) continue; // fora do mapa, k pode repetir o de outra casa: open já recusa
      if (dx && dy && !(open(nx, y) && open(x, ny))) continue;
      prev[k] = c; mark[k] = now; if (k === goal) return trail(start, k); queue[size++] = k;
    }
  }
  return null;
}

// PathSystem.cpp, gObjPathStepTime e gObjPathPlayerSpeed: jogador a pé, sem montaria, asa, efeito ou bota +5.
const WALK_SPEED = 12;
export const stepMs = (dx, dy, speed) => Math.trunc((dx && dy ? 141.42136 : 100) * 40 / speed + 0.5);
export const stepTime = (dx, dy) => stepMs(dx, dy, WALK_SPEED);

// Caminho até a casa alcançável mais perto de um NPC (que pode estar atrás de um balcão ou cerca), a no máximo `reach` casas dele. Devolve null se não houver.
export function findNear(world, sx, sy, tx, ty, reach) {
  const start = sy * 256 + sx, open = world.walkable, now = fresh(); queue[0] = start; mark[start] = now; let size = 1, best = null, near = reach + 1;
  for (let i = 0; i < size; i++) {
    const c = queue[i], x = c & 255, y = c >> 8, d = Math.max(Math.abs(x - tx), Math.abs(y - ty)); if (d < near) { near = d; best = c; if (d <= 1) break; }
    for (const [dx, dy] of DIRS) { const nx = x + dx, ny = y + dy, k = ny * 256 + nx; if (mark[k] === now || !open(nx, ny) || (dx && dy && !(open(nx, y) && open(x, ny)))) continue; prev[k] = c; mark[k] = now; queue[size++] = k; }
  }
  return best === null ? null : trail(start, best);
}
