// Gens na página: a janela original GensRanking (tecla B) e as perguntas de quem administra cada facção. As regras são todas do servidor.
import { question, screen } from './screen.js';
const TYPE = { 1: 1, 2: 2 }; // GENS_TYPE_DUPRIAN e GENS_TYPE_BARNERT de MUDefines
export function gens({ cli, S, system, popup }) {
  let me = null; const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const win = screen({ S, file: 'GensRanking', id: null, z: 956, ready(w) { w.send('InitText', 'Gens', 'Facção', 'Colocação', 'Posto', '', 'Contribuição', 'Prêmios'); w.send('SetGensInfo', 'Os prêmios dos Gens são entregues na primeira semana de cada mês, por quem administra a sua facção.\nQuem não recebe nessa semana perde o prêmio do mês.'); } });
  function fill() {
    const g = me; if (!g?.side || !win.on) return; win.send('SetGensTeamName', g.name); win.send('SetGensMark', TYPE[g.side], Math.max(1, g.cls)); win.send('SetGensRanking', g.rank ? `${g.rank}º` : '-'); win.send('SetRanking', g.title || '-'); win.send('SetContribution', g.points.toLocaleString('pt-BR'));
    win.send('SetNextContribution', g.next > 0 ? `Faltam ${g.next.toLocaleString('pt-BR')} de contribuição para o próximo posto.` : 'Daqui em diante o posto depende da colocação.');
  }
  const open = () => win.open().then(fill).catch(e => { console.error(e); system('A janela dos Gens não abriu.'); });
  return {
    win, get me() { return me; },
    packet(d) {
      if (d.k === 'gens') { me = d; if (!d.side) win.show(false); else if (d.open) open(); else fill(); return true; }
      if (d.k === 'gensjoin') { question(popup(), 'Gens', `Entrar no Gens ${d.name}?`, ok => ok && ask({ k: 'gensjoin' })); return true; } return false;
    },
    toggle() { if (win.on) return win.show(false); if (!me?.side) return system('Você não faz parte de um Gens. Fale com a administração do Duprian, em Lorencia, ou do Vanert, em Noria.'); open(); },
    external(key, cmd, arg) { if (key === 'UIInit') return win.born(cmd); if (win.on && win.inside() && (key === 'CloseWindow' || cmd === 'CloseWindow')) { win.show(false); return true; } return false; },
    close() { if (!win.on) return false; win.show(false); return true; }, hide() { win.show(false); me = null; }, tick() { if (win.on) win.fit(); },
  };
}
