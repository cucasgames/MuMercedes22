// Crywolf: o relógio da batalha (CrywolfTimer), as instruções (CrywolfExplain), o resultado (CrywolfResult) e a pergunta do altar.
import { question, screen } from './screen.js';
const clock = ms => { const s = Math.max(0, Math.ceil(ms / 1000)); return `${String(Math.floor(s / 60)).padStart(2, '0')}:${String(s % 60).padStart(2, '0')}`; }, number = n => Math.round(n).toLocaleString('pt-BR'), HELD = 1;
// As linhas são os textos 1957 a 1972 do cliente, em português.
const MISSION = ['<b>Missão 1. Defender a estátua do lobo</b>', 'Faça o contrato com os altares para proteger a estátua!', 'Só elfas podem dar força à estátua do lobo.', 'Proteja as elfas enquanto o contrato é feito!', '', '<b>Missão 2. Derrotar Balgass</b>', 'A Fortaleza de Crywolf só fica segura se Balgass for derrotado!', 'Derrote Balgass dentro do tempo!'], PRIZE = ['<b>Se a defesa vencer</b>', 'Os monstros ficam com 10% menos força até a próxima batalha.', '', '<b>Se a defesa falhar</b>', 'Os moradores de Crywolf somem até a próxima batalha.'];
export function wolfUi({ cli, S, system, popup, classes }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)); let state = null, heard = 0, until = 0, last = '';
  const time = screen({ S, file: 'CrywolfTimer', id: null, z: 937, align: 4, ready(w) { w.win.y = 70; w.win.fit(); w.send('InitText', { tfDarkelf: 'Dark Elf', tfBalgass: 'Balgass' }); } });
  const rules = screen({ S, file: 'CrywolfExplain', id: null, z: 977, align: 0, ready(w) { w.send('InitText', { tfTitle: 'Fortaleza de Crywolf', btnClose: 'Fechar', taMissionExplain: MISSION.join('<br>'), taRewardExplain: PRIZE.join('<br>') }); } });
  const result = screen({ S, file: 'CrywolfResult', id: null, z: 977.1, align: 0, ready(w) { w.send('InitText', { tfRank: 'Classificação', tfExp: 'Experiência', tfRanking: 'Lugar', tfCharacterName: 'Nome', tfClass: 'Classe', tfScore: 'Pontos', btnClose: 'Fechar' }); } }), all = [time, rules, result], fail = e => { console.error(e); system('A tela de Crywolf não abriu.'); };
  function draw() { if (!time.on || !state) return; const t = clock(until - performance.now()); if (t !== last) time.send('SetTimeText', { tfTime: last = t }); }
  function fill() { time.send('LightOnOffAll', state.lights.map(s => ({ contracted: s === HELD }))); const [a, b] = state.elves; time.send('SetMonsterTextData', { tfDarkelfCount: `${a}/${b}`, tfBalgassCount: state.boss === undefined ? '0/1' : state.boss ? '1/1' : '0/1', balgassHP: state.boss ?? 0 }); last = ''; draw(); }
  function end(d) { const l = Array.from({ length: 5 }, (_, i) => d.top[i] ? { _ranking: i + 1, _name: d.top[i][0], _class: classes()[d.top[i][1]] ?? '', _score: number(d.top[i][2]) } : { _ranking: '', _name: '', _class: '', _score: '' }); result.open().then(() => result.send('SetResultData', { result: d.won ? 1 : 0, isWin: d.won, bWin: d.won, tfMent: d.won ? 'A defesa da Fortaleza de Crywolf venceu!' : 'A defesa da Fortaleza de Crywolf falhou.', tfMyRank: d.rank, tfMyExp: number(d.exp), arrRankingUserData: l })).catch(fail); }
  return {
    time, rules, result, get state() { return state; },
    packet(d) {
      if (d.k !== 'crywolf') return false; if (d.rules) { rules.open().catch(fail); return true; } if (d.end) { rules.show(false); end(d); return true; }
      if (d.altar !== undefined) { question(popup(), `Altar ${d.altar + 1}`, `Este altar ainda aceita ${d.left} contrato(s).\nQuer fazer o contrato?`, yes => yes && ask({ k: 'altar', i: d.altar })); return true; }
      state = d; heard = performance.now(); until = performance.now() + d.ms; if (d.s === 3 || d.s === 4) time.open().then(fill).catch(fail); else time.show(false); return true;
    },
    external(name, ...a) { if (name === 'UIInit') return all.some(w => w.born(a[0])); if (name === 'CloseWindowNow' || name === 'CloseUI') { const w = [result, rules].find(w => w.on && (a[0] === undefined || a[0] === w.id)); if (w) { w.show(false); return true; } } return false; },
    hide() { for (const w of all) w.show(false); state = null; }, tick() { for (const w of all) if (w.on) w.fit(); if (time.on && performance.now() - heard > 5000) time.show(false); // o aviso vem a cada segundo, só para quem está no mapa
      draw(); },
  };
}
