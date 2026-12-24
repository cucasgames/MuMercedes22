// Battle Soccer: BattleSoccerManager.cpp, GCGuildWarRequestResult (protocol.cpp), gObjMonster.cpp e gObjBackSpring2 (user.cpp). A disputa em si, com pontos e fim, é uma guerra de guildas do tipo 1: union.mjs.
import fs from 'node:fs';
import path from 'node:path';
import { dirOf } from './mobs.mjs';

export const ARENA = 6, BALL = 200, FULL = 100, POINT = 20; // quem chega a 100 vence; cada gol vale 20
const FIELD = { x0: 54, y0: 141, x1: 70, y1: 180 }, GOALS = [{ x0: 60, y0: 139, x1: 64, y1: 140 }, { x0: 60, y0: 181, x1: 64, y1: 182 }]; // retângulos de gBattleSoccerGroundInit
const SEATS = [[60, 153], [59, 164]], EXIT = 17, WARM = 10000, ROLL = 300, WALLS = 29; // ROLL: quanto a bola leva rolando na tela, NOSSO
const STEP = [[-1, -1], [0, -1], [1, -1], [1, 0], [1, 1], [0, 1], [-1, 1], [-1, 0]]; // RoadPathTable
const inside = (r, e) => e.x >= r.x0 && e.x <= r.x1 && e.y >= r.y0 && e.y <= r.y1;

// h: guilds, players, tell, send, zone(n), travel(p, to), leave(p, gate), pk(p), later, shove(e, x, y), place(m, x, y), war(g), score(w, team, n).
export function loadSoccer(dataDir, h) {
  const on = /^\s*Enable\s*=\s*1/m.test(fs.readFileSync(path.join(dataDir, 'Events/BattleSoccer.ini'), 'latin1')), balls = () => h.zone(ARENA).mobs.list.filter(m => m.type === 256 + BALL); let match = null;
  const home = m => h.place(m, m.x0, m.y0);
  // O placar vai para todos no servidor, como no original; my diz o time de quem joga.
  const show = (w, p) => h.send(p, { k: 'soccer', names: w.names, score: w.score, my: p.pitch === w ? w.g.indexOf(h.guild(p)) : -1 }), board = w => { for (const p of h.players.values()) show(w, p); };
  // Aceito: joga quem lidera e, da guilda, quem está no grupo de quem lidera. O time 0, vermelho, é o de quem aceitou.
  function open(w, chiefs) {
    match = w; w.go = false; balls().forEach(home);
    chiefs.forEach((c, team) => { const crew = [c, ...(c.party?.list ?? []).filter(p => p !== c && h.guild(p) === w.g[team])].filter(p => h.players.has(p.id) && h.pk(p) < 6 && !p.duel); for (const p of crew) { p.pitch = w; const [x, y] = SEATS[team]; if (!p.dead) h.travel(p, { map: ARENA, x, y, dir: 1 }); } });
    board(w); for (const k of w.g) for (const p of h.online(k)) h.tell(p, 'A partida começa em 10 segundos.'); h.later(WARM, () => { if (match === w) go(true); });
  }
  const go = v => { if (match) match.go = v; return !!match; };
  function close(w) { if (match !== w) return; match = null; for (const p of h.players.values()) { if (p.pitch === w) p.pitch = null; h.send(p, { k: 'soccer' }); } }
  // Um golpe empurra a bola duas casas para longe de quem bateu; na parede a direção se inverte e o passo se perde.
  function kick(p, m) {
    const { world } = m.zone; let d = m.x === p.x && m.y === p.y ? 0 : dirOf(Math.sign(m.x - p.x), Math.sign(m.y - p.y)), { x, y } = m; for (let n = 0; n < 2; n++) { const a = x + STEP[d][0], b = y + STEP[d][1]; if (world.attr(a, b) & WALLS) d = (d + 4) % 8; else { x = a; y = b; } }
    if (x !== m.x || y !== m.y) h.shove(m, x, y); h.later(ROLL, () => goal(m));
  }
  // Bola no gol da esquerda: ponto do azul (time 1); no da direita, do vermelho. Sem partida, só volta ao centro.
  function goal(m) { const t = GOALS.findIndex(r => inside(r, m)); if (t < 0) return; home(m); if (match) h.score(match, 1 - t, POINT); }
  // Quem está no campo sem ser de uma guilda em guerra vai para Lorencia, uma vez por segundo.
  function pulse(p) { if (p.zone.n === ARENA && !p.dead && !p.travel && !p.pitch && !h.war(p) && inside(FIELD, p)) h.leave(p, EXIT); }
  // Onde renasce quem joga: uma casa qualquer do campo.
  function spot(p) { if (!p.pitch) return null; const { mobs } = h.zone(ARENA), [x, y] = mobs.free(FIELD.x0, FIELD.y0, FIELD.x1 - FIELD.x0, FIELD.y1 - FIELD.y0) ?? SEATS[0]; return { map: ARENA, x, y, dir: 1 }; }
  const enter = p => { if (match) show(match, p); };
  return { on, open, close, go, kick, pulse, spot, board, enter, balls, get match() { return match; } };
}
