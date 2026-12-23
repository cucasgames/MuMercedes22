// Música e som de fundo de cada mapa. A tabela sons.json vem do cliente original (tools/sons.cjs): depende do mapa, do tipo de chão sob o personagem, da área segura e, em alguns mapas, de um atributo da casa.
import { prefs } from './prefs.js';
export function tunes({ cli, map, mood }) {
  let table = null, at = -1, song = null, songName = '', next = 0, wall = 0; const m = cli.m, loops = new Map();
  fetch('/sons.json').then(r => r.json()).then(t => { table = t; }).catch(e => console.error(e));
  const start = f => { const a = new Audio('/assets/' + f); a.loop = true; return a; }, stop = a => { a.pause(); a.removeAttribute('src'); }, go = a => { if (a.paused) a.play().catch(() => {}); }; // sem um clique antes, o navegador recusa; tenta de novo no segundo seguinte
  function rule(n) {
    const e = table[n]; m.clima?.(n, Math.max(0, m._world_attr(Math.trunc(m._poc_stat(9)), Math.trunc(m._poc_stat(10))))); if (!e) return {}; const x = Math.trunc(m._poc_stat(9)), y = Math.trunc(m._poc_stat(10)), safe = m._poc_stat(17) ? 1 : 0, a = Math.max(0, m._world_attr(x, y)); if (a & 0x1800) wall = a & 0x800 || 0x1000; // entre as duas áreas segue a última
    if (e.box && safe && x >= e.box[0] && x <= e.box[2] && y >= e.box[1] && y <= e.box[3]) return e.box[4]; const q = e.alt?.[`${safe}|${m._world_floor(x, y)}|${wall}`] ?? e, s = e.states?.[mood()]; return { m: s ?? q.m ?? e.m, s: q.s };
  }
  function quiet() { if (song) stop(song); song = null; songName = ''; for (const a of loops.values()) stop(a); loops.clear(); at = -1; }
  return {
    quiet, get song() { return songName; }, get loops() { return [...loops.keys()]; }, get playing() { return !!song && !song.paused; },
    tick(now) {
      if (now < next || !table) return; next = now + 500; const n = map(); if (n === undefined || n === null) return quiet(); if (n !== at) { quiet(); at = n; wall = 0; }
      const r = rule(n), loud = prefs.volume, want = loud ? r.s ?? [] : []; if (r.m && r.m !== songName) { if (song) stop(song); song = start(r.m); songName = r.m; } // sem música na regra, segue a que já toca, como no cliente
      if (song) { song.volume = loud * .6; if (loud && prefs.all.isMusicPlay) go(song); else song.pause(); } // a altura da música em relação aos efeitos é escolha nossa
      for (const [f, a] of loops) if (!want.includes(f)) { stop(a); loops.delete(f); } for (const f of want) { if (!loops.has(f)) loops.set(f, start(f)); const a = loops.get(f); a.volume = loud * .5; go(a); }
    },
  };
}
