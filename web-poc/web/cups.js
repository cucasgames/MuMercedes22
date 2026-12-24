// Os torneios de Mait: EventInfo (menu e convite da dupla), OrdealSquareEnterMenu (torneio do Tormented Square), StrongestMatchMenu, StrongestMatchRank e StrongestMatchResult (Chaos Castle: Survival).
// A placa e o resultado do torneio do Tormented Square usam as telas de tormented.js, como no cliente. Textos 4022 a 4055 e 4394 a 4405, em português.
import { screen } from './screen.js';
const number = n => Math.round(n).toLocaleString('pt-BR'), CC = 'Chaos Castle: Survival', SELECT = 5, LEADER = 2, MEMBER = 3, SECONDS = 30; // MATCH_INFO_STATE_*; 0x008BF8DA passa 30 a SetMatchEnterTimer
const PHASE = ['', 'Eliminatória', 'Semifinal', 'Final'], days = l => l.length > 2 ? `Dias ${l[0]} a ${l.at(-1)}` : l.length > 1 ? `Dias ${l[0]} e ${l[1]}` : `Dia ${l[0]}`;
// Com muitos horários a linha não cabe: mostra o primeiro, o último e quantos são (NOSSO).
const hours = l => l.length > 5 ? `${l.length} por dia, de ${l[0]} a ${l.at(-1)}` : l.join(' ');
const INVITE = { // InitRequestEnter: líder, membro (0x008C08AE a 0x008C0E46)
  1: ['Entrando na fila do torneio do Tormented Square.\nAs 4 melhores duplas de cada eliminatória vão à semifinal. Quem passa não pode trocar de dupla.', 'Quem lidera a dupla entrou na fila do torneio. Aceite para ir à batalha.\nAs 4 melhores duplas de cada eliminatória vão à semifinal. Quem passa não pode trocar de dupla.'],
  2: ['Entrando na fila do torneio do Tormented Square.\nAs 2 melhores duplas de cada semifinal vão à final e não jogam outra semifinal.', 'Quem lidera a dupla entrou na fila do torneio. Aceite para ir à batalha.\nAs 2 melhores duplas de cada semifinal vão à final e não jogam outra semifinal.'],
  3: ['Entrando na fila da final, que decide a melhor dupla do Tormented Square. A dupla em 1º lugar recebe o prêmio e entra no Hall da Fama.', 'Quem lidera a dupla entrou na fila da final. A dupla em 1º lugar recebe o prêmio e entra no Hall da Fama.'],
};

export function cupsUi({ cli, S, system }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), fail = what => e => { console.error(e); system(`A tela ${what} não abriu.`); };
  const info = screen({ S, file: 'EventInfo', id: null, z: 978.1, align: 0, ready(w) {
    w.send('InitButton', 'Confirmar', 'Cancelar', 'Fechar'); w.send('InitSelectMatch', 'Torneios', 'Chaos Castle', 'Illusion Temple', 'Tormented Square'); // textos 4224, 4225, 1002, 4033, 4229 e 4230, encurtados para caber; o título do cliente é o 4280
  } });
  const cup = screen({ S, file: 'OrdealSquareEnterMenu', id: null, z: 978.2, ready(w) {
    w.send('InitText', 'Tormented Square', 'Ranking', 'Torneio', 'Dupla', 'Pontos', 'Calendário', PHASE[1], PHASE[2], PHASE[3], 'Entrar'); w.send('InitBtnText', PHASE[2], PHASE[3], 'Campeã', 'Pedir entrada', 'Hall da Fama');
  } });
  const castle = screen({ S, file: 'StrongestMatchMenu', id: null, z: 978.3, ready(w) {
    w.send('InitText', CC, 'Classificação', 'Veja aqui os pontos somados e a sua colocação.', 'Calendário', PHASE[1], PHASE[2], PHASE[3], 'Entrar'); w.send('InitBtnText', 'Ver eliminatória', 'Ver semifinal', 'Entrar no Survival');
  } });
  const rank = screen({ S, file: 'StrongestMatchRank', id: null, z: 978.4, ready(w) { w.send('InitText', 'Survival: classificação', 'Lugar', 'Nome', 'Pontos', 'Ver a minha', 'Hall da Fama', 'Fechar'); } });
  const result = screen({ S, file: 'StrongestMatchResult', id: null, z: 978.5, ready(w) { w.send('InitText', CC, 'OK'); } });
  const all = [info, cup, castle, rank, result], off = w => w.on && w.show(false); let timer = 0;
  const only = w => { for (const o of all) if (o !== w) off(o); return w.open(); };
  function menu() { only(info).then(() => { info.send('SetSelectMatch', 3); info.send('SetEventInfoState', SELECT); }).catch(fail('dos torneios')); }
  function invite(d) {
    clearTimeout(timer); only(info).then(() => {
      info.send('SetRequestEnter', 'Torneio: entrada', ...INVITE[d.stage], 'Deseja entrar no torneio?', ''); info.send('SetEventInfoState', 0); info.send('SetEventInfoState', d.leader ? LEADER : MEMBER); info.send('SetMatchEnterTimer', SECONDS);
      timer = setTimeout(() => off(info), SECONDS * 1000);
    }).catch(fail('do convite'));
  }
  const schedule = d => [...d.days.map(days), ...d.hours.map(hours)];
  function tournament(d) {
    only(cup).then(() => {
      cup.send('SetMatchSchedule', ...schedule(d)); for (const [t, l] of [[2, d.semi], [3, d.final], [4, d.winner]]) { cup.send('ClearUserRank', t); for (const e of l) cup.send('AddRankUser', t, t === 4 ? 'Campeã' : PHASE[t], e.name, number(e.points)); } // AddRankUser: tipo 2 semifinal, 3 final, 4 campeã
    }).catch(fail('do torneio'));
  }
  function survival(d) {
    only(castle).then(() => {
      castle.send('SetMenuInfo', ...schedule(d), 'Vença o Survival e ponha o seu nome no Hall da Fama. Mostre o seu valor!'); // texto 4054 (0x009A6142)
      castle.send('SetRankViewBtnState', d.stage === 1, d.stage === 2 || d.stage === 3); castle.send('SetEnterChaosCathleBtnState', d.stage > 0);
    }).catch(fail('do Survival'));
  }
  function ranking(d) {
    if (d.n === 2) return system('Não é possível ver a classificação agora.'); if (d.n === 1) return system('Ainda não há classificação.'); // textos 4040 e 4055
    rank.open().then(() => { rank.send('ClearScrollListData'); rank.send('SetRankInfo', `Classificação: ${PHASE[d.type].toLowerCase()}.\n${d.type === 1 ? 'Do 1º ao 20º lugar vão à semifinal.' : 'Do 1º ao 10º lugar vão à final.'}`); rank.send('SetHeroName', d.me); for (const e of d.l) rank.send('AddScrollListData', e.rank, e.name, e.points); }).catch(fail('da classificação'));
  }
  function done(d) {
    const head = d.won ? d.stage === 3 ? 'Parabéns pela vitória no Survival!' : 'Boa sorte para ser a pessoa mais forte do continente!' : 'Você não venceu este desafio.'; // textos 4051, 4050 e 4049
    only(result).then(() => result.send('SetResultInfo', `${head}\n\nMonstros vencidos: ${d.kills}\nPessoas vencidas: ${d.beaten}\nPontos: ${d.points}`)).catch(fail('do resultado'));
  }
  return {
    packet(d) {
      if (d.k === 'mait') menu(); else if (d.k === 'dsfwin') tournament(d); else if (d.k === 'dsfask') invite(d); else if (d.k === 'dsfin') { clearTimeout(timer); for (const w of all) off(w); } else if (d.k === 'dsferr') { if (info.on) { clearTimeout(timer); off(info); } }
      else if (d.k === 'ccfwin') survival(d); else if (d.k === 'ccfrank') ranking(d); else if (d.k === 'ccferr') { if (!d.n) for (const w of all) off(w); } else if (d.k === 'ccfresult') done(d); else return false; return true;
    },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0]));
      if (info.on) {
        if (name === 'OnClickChaosCastleMenu') { off(info); ask({ k: 'cup', of: 'ccf' }); return true; }
        if (name === 'OnClickDevilSquareMenu') { off(info); ask({ k: 'cup', of: 'dsf' }); return true; }
        if (name === 'OnClickCursedTempleMenu') { off(info); system('O campeonato do Illusion Temple ainda não existe na versão web.'); return true; }
        if (name === 'OnClickEnterMatch' || name === 'OnClickCancelMatch') { const ok = name === 'OnClickEnterMatch'; if (!ok || Number(a[0]) === MEMBER) clearTimeout(timer); off(info); ask({ k: 'dsfaccept', ok }); return true; }
      }
      if (cup.on && name === 'OnClickRequestEnter') { ask({ k: 'dsfenter' }); return true; }
      if (cup.on && /^OnClick(League|Tournament|Final)User$/.test(name)) return true; // as três listas já estão na tela
      if (castle.on && name === 'OnClickPrelimRank') { ask({ k: 'ccfrank', type: 1 }); return true; }
      if (castle.on && name === 'OnClickFinalRank') { ask({ k: 'ccfrank', type: 2 }); return true; }
      if (castle.on && name === 'OnClickEnterCastle') { ask({ k: 'ccfenter' }); return true; }
      if (rank.on && name === 'NotFindCharacterName') { system('Você só se vê na lista se estiver entre os 50 primeiros.'); return true; } // texto 4053
      if ((cup.on || rank.on) && name === 'OnClickHallOfHonnor') { system('O Hall da Fama do cliente é uma página de internet, que não existe na versão web.'); return true; } // textos 4048 e 4410
      if (result.on && name === 'onClickbtnOk') { off(result); return true; }
      if (name === 'CloseWindow') { const w = [result, rank, castle, cup, info].find(w => w.inside()); if (w) { off(w); return true; } }
      return false;
    },
    close() { const w = [result, rank, castle, cup, info].find(w => w.on); if (!w) return false; off(w); return true; },
    hide() { for (const w of all) off(w); }, toggle() { return false; }, tick() { for (const w of all) if (w.on) w.fit(); },
  };
}
