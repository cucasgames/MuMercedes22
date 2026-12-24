// Helper Plus: a tela original AutomaticMacro. Textos 5668 a 5765 do cliente, em português. Os nomes dos campos vêm do MuHelper.xml.
import { screen } from './screen.js';
const TEXT = { tfLeaderMacroTitle: 'Helper Plus', tfRole: 'Integrante', tfState: 'Situação', tfName: 'Nome', bmMainPosition1: 'Zona principal', bmMainPosition2: 'Zona secundária', bmAttribute1: 'Todos', bmAttribute2: 'Fogo', bmAttribute3: 'Água', bmAttribute4: 'Terra', bmAttribute5: 'Vento', bmAttribute6: 'Trevas', strInputCharacterName: 'Nome do personagem', strPartyMatchingAutoJoin: 'Entra sozinho', tfPartyRunning: 'No grupo', tfPartyRecruit: 'Procurando', tfPartyMember: 'Pessoa ', tfUnregister: 'Vazio', tfImmediatelyRegister: 'Convidar', tfPartyMatching: 'Esperar grupo', btnCharacterJoin: 'Convidar', tfHuntingSettingTitle: 'Campo de caça', tfHuntingMap: 'Lugar', tfPosition: 'Zona', tfAttribute: 'Elemento', tfPlaySettingTitle: 'Outras opções', tfPlayMent1: 'Depois de', tfPlayMent2: 'mortes', tfPlayMent3: 'Ao ligar', rbLeaderWaitSafetyZone: 'Ir para a área segura', rbLeaderAutoMatching: 'Esperar o grupo se formar', rbLeaderIntactlyPlay: 'Não esperar grupo', btnAutoStart: 'Começar', btnImmediatelyStart: 'Ir agora', btnCancel: 'Parar', btnExit: 'Fechar' };

export function helperplus({ cli, S, system, hud }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'plus', ...o })), (p, n) => cli.m._poc_send(p, n)), fail = e => { console.error(e); system('A tela não abriu.'); }; let data = null, on = false, party = [], filling = false;
  const w = screen({ S, file: 'AutomaticMacro', id: null, z: 966.4, align: 0, ready: w => w.send('SetAutomaticMacroFixedText', TEXT) }), area = name => data?.areas.find(a => a[1] === String(name));
  function fill() { const s = data.set, a = data.areas.find(a => a[0] === s.area) ?? data.areas[0]; filling = true; w.send('LoadHuntingMap', data.areas.map(a => a[1])); w.send('SetAutomaticHuntingMap', !!a?.[2], !!a?.[3]); w.send('LoadAutomaticConfig', { huntingMapName: a?.[1] ?? '', mainPosition: s.type, attribute: s.el, dieCount: s.deaths, etcSetting: 0, etcSetting2: s.stay }); w.send('VisibleLeaderMacro', true); w.send('OpeningAutomaticMacro', party); filling = false; }
  function close() { if (!w.on) return false; w.show(false); return true; }
  return {
    w, get open() { return w.on; }, get data() { return data; }, get on() { return on; }, close, hide() { close(); data = null; on = false; hud('topmenu', 'setPlayAutomaticMacro', false); }, toggle() { if (!close()) ask({ op: 'open' }); }, stop: () => ask({ op: 'stop' }),
    packet(d) {
      if (d.k === 'plusset') { data = d; party = d.l; if (!d.areas.length) { system('Seu nível ainda não alcança nenhum campo do Helper Plus.'); return true; } w.open().then(fill).catch(fail); return true; } if (d.k === 'plusok') { if (w.on) w.send('SetDirectRegistUserValid', d.i, d.ok); if (!d.ok) system('Este personagem não está no jogo.'); return true; }
      if (d.k !== 'plus') return false; on = !!d.on; hud('topmenu', 'setPlayAutomaticMacro', on); const news = JSON.stringify(party) !== JSON.stringify(d.l); party = d.l; if (w.on) { if (d.off) w.send('CancelAutoPlay'); else if (d.go) close(); else if (news) w.send('RefrashPartyMember', party); } return true;
    },
    external(name, ...a) {
      if (name === 'topmenu' && a[0] === 'MacroMenu') { const v = String(a[1]?.name ?? a[1]?.cmd ?? a[1]?.data ?? a[1]); if (v === 'AutomaticMacroStart') this.toggle(); else if (v === 'AutomaticMacroStop') this.stop(); else return false; return true; }
      if (name === 'UIInit') return w.born(a[0]); if (name === 'CancelAutoStart') { if (on) ask({ op: 'cancel' }); return true; } if (name === 'VisibleLeaderMacro' || name === 'InputReadyRelease' || name === 'onClickCharacterNameInput' || name === 'onClickLeaderDieCount' || name === 'UpdateCharacterInput') return true;
      if (name === 'SelectedLeaderHuntingMap') { const o = area(a[0]); if (o && !filling) w.send('SetAutomaticHuntingMap', o[2], o[3]); return true; } if (name === 'SaveAutomaticConfig') { const o = a[0], m = area(o.huntingMapName); if (m) ask({ op: 'save', area: m[0], type: +o.mainPosition || 0, el: +o.attribute || 0, deaths: +o.dieCount || 1, stay: +o.etcSetting2 || 0 }); return true; }
      if (name === 'onClickAutoStart') { const names = a.slice(2).map(v => v == null ? '' : String(v)).filter(v => v && v !== 'undefined'); ask({ op: 'start', more: a[0] ? Number(a[1]) || 0 : 0, names }); return true; } if (name === 'onClickImmediatelyStart') { ask({ op: 'start', now: true }); return true; } if (name === 'onClickAutoPlayCancel') { ask({ op: 'stop' }); return true; }
      if (name === 'onClickDirectRegistUserValid') { ask({ op: 'check', i: Number(a[0]), name: String(a[1] ?? '') }); return true; } if (name === 'CloseWindow' && w.inside()) return close(); return false;
    },
    tick() { if (w.on) w.fit(); },
  };
}
