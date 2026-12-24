// Tormented Square (Batalha): as telas originais OrdealSquareBattleEnter (Levine), OrdealSquareBattleCnt (aceitar a entrada),
// OrdealSquareScore (placar das rodadas) e OrdealSquareResult (resultado). O torneio (cup) usa o mesmo placar e o mesmo resultado. Textos 4394 a 4481 do cliente, em português.
import { get, set } from './avm1.js'; import { screen } from './screen.js';
const number = n => Math.round(n).toLocaleString('pt-BR'), two = n => String(n).padStart(2, '0'), clock = s => `${two(Math.floor(s / 60))}:${two(s % 60)}`;
const TITLE = 'Tormented Square (Batalha)', SHORT = 'Tormented Square', ACCEPT_SECONDS = 20; // ESTIMADO: o cliente passa a contagem a SetTimer em código protegido

export function tormentedUi({ cli, S, system }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const fail = what => e => { console.error(e); system(`A tela ${what} do Tormented Square não abriu.`); };
  const enter = screen({ S, file: 'OrdealSquareBattleEnter', id: null, z: 977.7, align: 0 });
  const cnt = screen({ S, file: 'OrdealSquareBattleCnt', id: null, z: 977.8, align: 0 });
  const score = screen({ S, file: 'OrdealSquareScore', id: null, z: 936.9, align: 0, ready(w) { w.send('InitText', 'Tormented Square', '-'); } });
  const result = screen({ S, file: 'OrdealSquareResult', id: null, z: 977.9, align: 0, ready(w) { w.send('InitText', `${TITLE}: resultado`, 'OK', 'Colocação', 'Equipe', 'Pontos'); } });
  const all = [enter, cnt, score, result]; let names = new Map(), playing = false;

  // Levine: uma linha por praça, com a faixa de nível; só a do nível do personagem fica ativa.
  function levine(d) {
    enter.open().then(() => {
      const when = d.open ? 'A entrada está aberta.' : `A entrada abre ${d.before} minutos antes de cada batalha (${d.times.join(' e ')}).`;
      enter.send('SetText', SHORT, `Herói, veio se testar no Tormented Square?\n${when}\nEm grupo, todos precisam aceitar antes de ir para a praça.`); // o título do texto 4473 não cabe na faixa
      const btns = get(enter.frame.o, 'm_aIndexBtn'); for (let i = d.rooms.length; i < 8; i++) { const b = btns && get(btns, i); if (b) set(b, '_visible', false); } // a tela tem 8 vagas de botão; as praças são 4
      d.rooms.forEach((r, i) => enter.send('SetIndexBtnText', i, `(${i + 1}) Tormented Square: nível ${r.min}${r.max ? ` a ${r.max}` : ' ou mais'}`, r.on)); // texto 4478 diz 651 ~ 820; o servidor aceita até o nível máximo (MAX)
    }).catch(fail('de entrada'));
  }
  function accept() { cnt.open().then(() => { cnt.send('SetText', TITLE, 'Entrando na fila do Tormented Square (Batalha). Em grupo, todos precisam aceitar antes de ir para a praça.', 'Deseja entrar no Tormented Square (Batalha)?', 'Aceitar', 'Cancelar'); cnt.send('SetTimer', ACCEPT_SECONDS); }).catch(fail('de confirmação')); }
  // Placar: o 1º lugar no quadro 0 e a própria equipe no quadro 2 (HeroParty_Slot_Index); 1 e 3, a equipe logo acima e a logo abaixo (ESTIMADO).
  function board(d) {
    playing = true; score.open().then(() => {
      for (const t of d.teams) if (!names.has(t.team)) { names.set(t.team, t.name); score.send('SetPartyNameInfo', t.team, t.name); }
      const l = [...d.teams].sort((a, b) => a.rank - b.rank), me = l.findIndex(t => t.team === d.my), at = i => l[i] ?? null, put = (slot, t) => t ? score.send('SetPartyRank2', slot, t.team, t.rank, number(t.points)) : score.send('SetPartyRank', slot, -1, 0, 0);
      put(0, at(0)); put(1, me > 1 ? at(me - 1) : null); put(2, at(me)); put(3, me >= 0 ? at(me + 1) : null);
      score.send('SetMatchInfo', d.round || 1, clock(d.left), d.state === 1 || d.state === 2 || d.state === 4 ? 1 : 0); // a tela só escreve o tempo com o estado 1 (ESTIMADO: enquanto o relógio corre)
    }).catch(fail('do placar'));
  }
  const AFTER = ['', 'Do 1º ao 4º lugar vão à semifinal.', '1º e 2º lugar vão à final.', 'O emblema foi para o baú.']; // textos 4469 a 4471
  function done(d) {
    result.open().then(() => {
      result.send('InitText', `${d.cup ? 'Torneio' : TITLE}: resultado`, 'OK', 'Colocação', 'Equipe', 'Pontos');
      result.send('ClearScrollListData'); for (const t of d.l) result.send('SetResultInfo', t.rank, t.name, number(t.points));
      const mine = d.l.findIndex(t => t.team === d.my), me = d.l[mine];
      result.send('SetResultExplain', me ? `Sua equipe ficou em ${me.rank}º lugar com ${number(me.points)} pontos.\n${d.cup ? AFTER[d.stage] : 'Os prêmios vão para o baú de Gremory.'}` : 'A batalha terminou.'); if (mine >= 0) result.send('SetHeroRankPosition', mine);
    }).catch(fail('do resultado'));
  }
  const off = w => w.on && w.show(false);
  function leave() { playing = false; names = new Map(); off(score); off(cnt); }

  return {
    get playing() { return playing; },
    packet(d) {
      if (d.k === 'tsqwin') { levine(d); return true; }
      if (d.k === 'tsqask') { off(enter); accept(); return true; }
      if (d.k === 'tsqerr') { off(cnt); return true; } // o servidor diz o motivo
      if (d.k === 'tsqin') { off(cnt); off(enter); names = new Map(); return true; }
      if (d.k === 'tsqnames') { names = new Map(); score.open().then(() => { for (const t of d.l) { names.set(t.team, t.name); score.send('SetPartyNameInfo', t.team, t.name); } }).catch(fail('do placar')); return true; }
      if (d.k === 'tsq') { board(d); return true; }
      if (d.k === 'tsqgoblin') { system('O Goblin do Caos apareceu!'); return true; }
      if (d.k === 'tsqstate') { if (d.state === 4) system('Fim da rodada.'); if (d.state === 5) system(d.cup ? 'O torneio do Tormented Square terminou!' : 'O Tormented Square (Batalha) terminou!'); if (d.state === 0 && playing) leave(); return true; }
      if (d.k === 'tsqresult') { done(d); return true; }
      if (d.k === 'over' && playing) { leave(); return false; }
      return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0]));
      if (name === 'onClickIndexBtn' && enter.on) { off(enter); ask({ k: 'tsqenter', room: Number(a[0]) }); return true; }
      if (name === 'onOkBtnClick' && cnt.on) { off(cnt); ask({ k: 'tsqaccept', ok: true }); return true; }
      if (name === 'onCancelBtnClick' && cnt.on) { off(cnt); ask({ k: 'tsqaccept', ok: false }); return true; }
      if (name === 'CloseWindow') { if (enter.inside()) { off(enter); return true; } if (result.inside()) { off(result); return true; } }
      return false;
    },
    close() { const w = [enter, result, cnt].find(w => w.on); if (!w) return false; if (w === cnt) ask({ k: 'tsqaccept', ok: false }); off(w); return true; },
    hide() { for (const w of all) off(w); leave(); },
    tick() { for (const w of all) if (w.on) w.fit(); },
  };
}
