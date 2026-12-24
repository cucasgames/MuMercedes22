// Labirinto das Dimensões: as telas originais LabyrinthInfo (missões e resultado), LabyrinthMinimap (Tab), LabyrinthZoneName
// e a janela de entrada winLabyrinthReboot (Portal das Dimensões). Textos 5047 a 5108 e 5344 a 5367 do cliente, em português.
import { call, get, lift, set } from './avm1.js';
import { screen } from './screen.js';
const number = n => Math.round(n).toLocaleString('pt-BR'), two = n => String(n).padStart(2, '0');
// Textos 5058 a 5065, pela ordem dos tipos de missão do servidor (1 a 7).
const MISSION = ['', 'Alcance o número de monstros derrotados', 'Derrote os monstros dentro do tempo', 'Alcance o dano acumulado', 'Alcance o tempo de uso do Ajudante (s)', 'Cace monstros sem itens de recuperar vida', 'Cace monstros sem itens de recuperar mana', 'Alcance a experiência pedida'];
const HELP = "<FONT color='#FFFFFF'>Passe pelos portões de uma área para outra e encontre a saída do labirinto.</FONT><BR><FONT color='#FFFFFF'>Você conclui o labirinto ao cumprir as missões da área principal.</FONT><BR><FONT color='#FFFF00'>O mapa pequeno (tecla Tab) ajuda a achar o caminho.</FONT><BR>";
const STATE = { 0: 0, 1: 1, 3: 3 }; // NONE, IN_PROGRESS e COMPLETE de MUDefines têm os mesmos números do servidor

export function labyrinthUi({ cli, S, system, bag }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  let state = null, mapOn = false, nameTimer = 0; const fail = what => e => { console.error(e); system(`A tela ${what} do Labirinto não abriu.`); };
  const info = screen({ S, file: 'LabyrinthInfo', id: null, z: 936.6, align: 0, ready(w) { w.send('InitText', { HelpText: HELP, MissionCompleteText: 'Concluída!!', strExit: 'Saída do labirinto', ResultButtonText: 'OK', ClearLabyrinth: 'Labirinto concluído!' }); w.send('InitInfo'); } });
  const map = screen({ S, file: 'LabyrinthMinimap', id: null, z: 936.7, align: 0, ready(w) { w.send('SetAlpha', 80); } });
  const zone = screen({ S, file: 'LabyrinthZoneName', id: null, z: 936.8, align: 0, ready(w) { w.send('InitText'); } });
  const all = [info, map, zone];
  const score = m => m.type === 3 || m.type === 7 ? `${number(m.score)} / ${number(m.value)}` : `${m.score} / ${m.value}`, rate = m => m.value ? Math.min(100, Math.floor(m.score * 100 / m.value)) : 0;
  const row = m => ({ Index: m.order, State: STATE[m.state] ?? 0, Type: MISSION[m.type] ?? '', Score: score(m), ProgressRate: rate(m) });
  function missions(d) {
    info.send('InitInfo'); if (d.type === 1) info.send('ShowHelp');
    if (d.sub) { info.send('SetSingleMission', MISSION[d.sub.type] ?? '', score(d.sub)); info.send('SetPosSingleMission', S.h - 130); // NOSSO: o cliente passa a altura de outra janela; aqui, acima da barra de baixo
      if (d.sub.state === 3) info.send('CompleteSingleMission', false); }
    if (d.main) info.send('SetMainMission', d.main.map(row));
  }
  function minimap(d) { map.send('CreateZone', d.rows, d.cols); map.send('SetVisitedZone', d.zones); }
  function named(text) { zone.open().then(() => { zone.send('SetZoneName', text); clearTimeout(nameTimer); nameTimer = setTimeout(() => zone.show(false), 3000); }).catch(fail('do nome da área')); } // ESTIMADO: três segundos na tela
  function result(d) {
    const lines = [`[Experiência ganha] ${number(d.exp)}`, `[Monstros derrotados] ${number(d.kills)}`, `[Prêmios] ${d.name || '-'}`, '', `${number(d.floorPoint)} pontos do labirinto`];
    if (d.first) lines.push(`${number(d.first)} pontos a mais (aventura do dia)`); if (d.fast) lines.push(`${number(d.fast)} pontos de tempo (${two(Math.floor(d.secs / 3600))}:${two(Math.floor(d.secs / 60) % 60)}:${two(d.secs % 60)})`); if (d.goblin) lines.push(`${number(d.goblin)} pontos a mais (Duende do Labirinto)`);
    lines.push('', `Total: ${number(d.total)} — na liga: ${number(d.all)}`);
    info.open().then(() => info.send('PrintResult', `Resultado do andar ${d.floor} do labirinto`, lines.join('<BR>'))).catch(fail('do resultado'));
  }

  // Janela do Portal das Dimensões: escolher o andar e entrar (EventCall onLabyrinthEnter).
  const door = S.blank(S.root, 'janela-winLabyrinthReboot', 977.6); let frame = null, loading = null, doorOn = false, asked = null;
  // Os dois quadros de item, como o cliente os preenche (0x009D6240): a Carta de Elena na entrada e a caixa 14,403 no prêmio.
  let drawn = []; const pictures = d => { for (const e of drawn.splice(0)) e.node.drop(); for (const [it, box, slot] of [[d.need, 'mcEnterItem', 'enterItemSlot0'], [d.gift, 'mcRewardItem', 'rewardItemSlot0']]) { const o = get(get(frame.o, box), slot), c = it && [...S.live].find(n => n.o === o); if (!c) continue; o._visible = true; const icon = get(o, 'RenderTargetIcon'); drawn.push(bag.make(c, 'item', 50, { ...it, stack: 0 }, [0, 0, Number(icon?._width) || 40, Number(icon?._height) || 40])); } };
  const call2 = (f, ...a) => frame && call(get(frame.o, f), frame.o, ...a.map(lift));
  const load = () => loading ??= (async () => { door.o._visible = false; await S.load('winLabyrinthReboot', door, null); frame = [...S.live].find(c => { let n = c; while (n && n !== door) n = n.parent; return n && c !== door && get(c.o, 'InitFixedData'); }); if (!frame) throw new Error('winLabyrinthReboot não respondeu'); set(frame.o, '_keyName', 'winLabyrinthReboot');
    for (let i = 0; i < 200 && !get(frame.o, 'arrLeagueInfo'); i++) await new Promise(r => setTimeout(r, 16)); // o onLoad da janela guarda os quadros internos (mcEnterItem, arrLeagueInfo) um quadro depois
    call2('onFileLoad');
    call2('InitFixedData', { title: 'Labirinto das Dimensões', explanation: 'Derrote os monstros do labirinto e encontre a saída.<BR>O Duende do Labirinto aparece se você achar a saída em até 10 áreas.', enterTitle: 'Item exigido', rewardTitle: 'Prêmio principal', MonsterElementTitle: 'Elemento dos monstros', floorTitle: 'Escolha o andar', strClear: 'Concluído', btnEnter: 'Entrar', notStartLabyrinth: 'A liga do Labirinto das Dimensões não está acontecendo.', strRemainTime: 'Tempo restante:', strDays: 'd', strHours: 'h', strMinutes: 'min' });
  })().catch(e => { loading = null; throw e; });
  function shut() { if (!doorOn) return false; doorOn = false; call2('closeWindow'); door.o._visible = false; S.move(...S.mouse); return true; }
  function opening(d) {
    asked = d; load().then(() => {
      call2('SetClearFloor', d.cleared.map(f => f - 1));
      const top = Array.from({ length: 5 }, (_, i) => d.top[i] ? { characterName: d.top[i].name, leaguePoint: number(d.top[i].points), characterClass: d.top[i].cls + 1, rank: d.top[i].rank } : { characterName: '', leaguePoint: '', characterClass: 1, rank: 0 }); // ESTIMADO: o quadro do ícone da classe
      call2('OpeningProcess', { leagueTitle: `Liga da semana ${d.week || 1}`, arrLeagueInfo: top, leagueTopGrade: `Seus pontos: ${number(d.points)}`, leagueRemainTime: Math.floor(d.left / 1000), maxFloor: d.max, curFloor: Math.max(1, d.floor - 1) });
      doorOn = true; door.o._visible = true; call2('openWindow'); pictures(d); S.move(...S.mouse); if (!d.letter) system('Para entrar é preciso ter a Carta de Elena.'); // KeyWindow: o onFileLoad fecha a janela; openWindow a mostra
    }).catch(fail('de entrada'));
  }

  return {
    info, map, zone, get state() { return state; }, get open() { return doorOn; },
    packet(d) {
      if (d.k === 'labwin') { opening(d); return true; }
      if (d.k === 'lab') { const first = !state || state.zone !== d.zone; state = d; shut(); Promise.all([info.open(), map.load()]).then(() => { missions(d); minimap(d); if (mapOn) map.show(); }).catch(fail('das missões')); if (first) named(d.name); return true; }
      if (d.k === 'labsub') { if (!state) return true; state.sub = d.sub; info.send('SetSingleMission', MISSION[d.sub.type] ?? '', score(d.sub)); if (d.sub.state === 3) { info.send('CompleteSingleMission', true); system('Portão aberto.'); } return true; }
      if (d.k === 'labmain') { if (!state?.main) return true; state.main[d.m.order] = d.m; const r = row(d.m); info.send('UpdateMainMission', d.m.order, r.Type, r.Score, r.ProgressRate, d.m.state === 3); if (d.m.state === 3) system('Missão concluída!'); return true; }
      if (d.k === 'labfail') { system('Você falhou na missão e voltou para a entrada do labirinto.'); return true; }
      if (d.k === 'labclear') { result(d); system('Você concluiu o labirinto!'); return true; }
      if (d.k === 'labend') { this.hide(); return true; }
      return false;
    },
    // Tab: o mapa pequeno, só dentro do labirinto.
    tab() { if (!state) return false; mapOn = !mapOn; map.load().then(() => { if (mapOn) { minimap(state); map.show(); } else map.show(false); }).catch(fail('do mapa pequeno')); return true; },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0]));
      if (name === 'OnClickExit') { if (!state) return false; ask({ k: 'labexit' }); return true; }
      if (name === 'winLabyrinthReboot') { const [cmd, arg] = a; if (cmd === 'onLabyrinthEnter') { const floor = get(arg, 'selectedFloor'); shut(); ask({ k: 'labenter', floor }); } else if (cmd === 'curFloor' || cmd === 'onUnload' || cmd === 'close') shut(); return true; }
      if (name === 'CloseWindowNow' || name === 'CloseUI') return shut();
      return false;
    },
    close: shut,
    hide() { for (const w of all) w.show(false); state = null; mapOn = false; shut(); },
    tick() { for (const w of all) if (w.on) w.fit(); if (doorOn && asked) S.move(...S.mouse); },
  };
}
