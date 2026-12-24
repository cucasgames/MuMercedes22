// Seguir (janela de comandos): a pessoa anda atrás da outra até clicar noutro lugar. No cliente original quem faz isso é o próprio main.exe, com o caminho comum.
// ESTIMADO: anda quando fica a mais de duas casas e para quando a outra some da tela, morre ou troca de mapa.
const GAP = 2, STOP = new Set([1, 5, 9, 10, 14, 19, 20]); // andar, NPC, atacar, pegar, magia, mover e entrar em evento
export function loadTail({ near, route, go, tell, players }) {
  function start(p, id) { const t = players.get(id); if (!t || t === p) return tell(p, 'Escolha outra pessoa.'); if (p.dead || p.travel || !near(p, t)) return tell(p, 'Agora não.'); p.tail = t; tell(p, `Você está seguindo ${t.char.name}. Clique no chão para parar.`); follow(p); }
  function stop(p, why) { if (!p.tail) return; p.tail = null; if (why) tell(p, why); }
  const acted = (p, code) => { if (STOP.has(code)) stop(p); };
  function follow(p) {
    const t = p.tail; if (!t) return; if (p.dead || p.travel || players.get(t.id) !== t || t.dead || t.travel || !near(p, t)) return stop(p, 'Você parou de seguir.');
    if (p.timer || Math.max(Math.abs(p.x - t.x), Math.abs(p.y - t.y)) <= GAP) return; const r = route(p, t); if (r?.length) go(p, r);
  }
  return { start, stop, acted, tick: () => { for (const p of players.values()) if (p.tail) follow(p); } };
}
