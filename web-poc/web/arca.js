// Arca Battle: os avisos (ArkaBattleNotice), o andamento (ArkaBattleProgress), a classificação dos sinais (ArkaBattleRegister) e o resultado (ArkaResultInfo). A conversa com Sir Lesnar usa a janela dos NPCs.
import { screen } from './screen.js';
const number = n => Math.round(n).toLocaleString('pt-BR'), TOWERS = ['', 'Torre do Fogo', 'Torre da Água', 'Torre da Terra', 'Torre do Vento', 'Torre das Trevas'], STATE = [['Livre', '#ffffff'], ['Liberando', '#ffcc33'], ['Ocupado', '#ff6666']], html = ([t, c]) => `<FONT color="${c}">${t}</FONT>`;
export function arcaUi({ S, system }) {
  let state = null, heard = 0, off = false, last = '', side = 'ShowBattleFieldWindow'; const fail = e => { console.error(e); system('A tela da Arca Battle não abriu.'); };
  const notice = screen({ S, file: 'ArkaBattleNotice', id: null, z: 938.4, align: 1, ready(w) { w.win.y = 120; w.win.fit(); w.send('SetNoticeTime', 10); } });
  const board = screen({ S, file: 'ArkaBattleProgress', id: null, z: 936.4, align: 4, ready(w) { w.win.y = -215; w.win.fit(); w.send('InitText', 'Campos', 'Guilda', 'Líder da guilda', 'Nome', 'Campo', 'Posição', 'Obeliscos', 'Nome', 'Estado', 'Posição', 'Arca Battle'); w.send(side); } });
  const marks = screen({ S, file: 'ArkaBattleRegister', id: null, z: 977.2, align: 0, ready(w) { w.send('InitText', 'Sinais do Lorde', 'Classificação', 'Lugar', 'Guilda', 'Sinais', 'Sua guilda', 'Voltar'); w.send('SetCautionText', 'Só entram na Arca Battle guildas com mais de 10 sinais registrados.'); } });
  const result = screen({ S, file: 'ArkaResultInfo', id: null, z: 977.3, align: 0, ready(w) { w.send('InitTitle', 'Resultado da Arca Battle', 'Fechar'); w.send('InitText', ...TOWERS.slice(1), 'Contribuição', 'Pontos de abate', 'Troféus de Batalha', 'Experiência'); } }), all = [notice, board, marks, result];
  function fill() {
    const now = JSON.stringify([state.lead, state.obs, state.crew]); if (now === last) return; last = now; board.send('ClearArkaBattleProgressInfo'); board.send('SetGuildMasterInfo', ...state.lead);
    state.obs.forEach(([el, place, guild, s, life], i) => board.send('SetObeliskInfo', i, TOWERS[el].split(' ').at(-1), place, guild || '-', html(life ? [`${life}%`, STATE[s][1]] : ['Destruído', '#999999']))); for (const [name, ok, at] of state.crew) board.send('AddGuildMemberInfo', name, ok ? 'Vivo' : 'Morto', at);
  }
  function list(d) { marks.send('ClearRegistBoardInfo'); for (const [n, g, v] of d.board) marks.send('AddRegisterGuildInfo', n, g, number(v)); d.mine ? marks.send('AddRegisterMyGuildInfo', d.mine[0], d.mine[1], number(d.mine[2])) : marks.send('AddRegisterMyGuildInfoNone'); }
  function end(d) { result.send('SetMent', d.won ? 'Vitória' : 'Fim da batalha', d.won ? 'Parabéns! Sua guilda conquistou um obelisco.' : 'Que pena! Conquiste um obelisco na próxima vez.'); result.send('SetTextValue', ...d.obs.map(g => g === null ? '-' : g ? `Guilda ${g}` : 'Nenhuma guilda'), `${number(d.points)} pontos`, number(d.kill), number(d.booty), number(d.exp)); }
  return {
    notice, board, marks, result, get state() { return state; },
    packet(d) {
      if (d.k !== 'arca') return false; if (d.note) { notice.open().then(() => notice.send('SetNotice', d.note, d.color, false)).catch(fail); return true; } if (d.board) { marks.open().then(() => list(d)).catch(fail); return true; } if (d.end) { board.show(false); result.open().then(() => end(d)).catch(fail); return true; }
      state = d; heard = performance.now(); if (d.obs.length && d.s < 9 && !off) board.open().then(fill).catch(fail); return true;
    },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0])); if (name === 'onClickbtnBack') { if (!marks.on) return false; marks.show(false); return true; } if (name === 'onClickbtnToggleBattle' || name === 'onClickbtnToggleGuild' || name === 'onClickbtnToggleMinimize' || name === 'onClickbtnToggleMaximize') { if (!board.on) return false; if (name.endsWith('Minimize')) board.send('ShowMinimizeWindow'); else { if (name.endsWith('Battle')) side = 'ShowBattleFieldWindow'; if (name.endsWith('Guild')) side = 'ShowGuildInfoWindow'; board.send(side); } last = ''; return true; }
      if (name === 'CloseWindowNow' || name === 'CloseUI') { const w = [result, marks, board].find(w => w.on && (a[0] === undefined || a[0] === w.id)); if (w) { if (w === board) off = true; w.show(false); return true; } } return false;
    },
    hide() { for (const w of all) w.show(false); state = null; last = ''; }, tick() { for (const w of all) if (w.on) w.fit(); if ((board.on || off) && performance.now() - heard > 5000) { off = false; board.show(false); notice.show(false); last = ''; } },
  };
}
