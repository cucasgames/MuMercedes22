// Season Pass: a tela original SeasonPass, com as abas Desafio, Missão e Passe Especial. Textos 6158 a 6183 e 6250 a 6276 do cliente, em português.
import { call, get, lift } from './avm1.js'; import { screen } from './screen.js';
const PAGE = 6, NAMES = ['Passe MU', 'Passe Gold', 'Passe Premium'], num = n => Math.round(n).toLocaleString('pt-BR');
// mupassmissiontext.txt: o pedido e a linha do andamento (textos 6259 a 6265).
const MISSIONS = { 0: ['Usar o MU Helper por %s segundos', 's'], 1: ['Matar %s monstros nos campos de caça', 'mortos'], 2: ['Gastar %s de mana com magias', ''], 3: ['Usar %s poções', ''], 4: ['Usar %s itens de bônus', ''], 5: ['Consertar um MUUN Tempest %s vez', 'vezes'], 6: ['Consertar um Guardião %s vez', 'vezes'], 7: ['Consertar equipamentos %s vezes', 'vezes'], 8: ['Comprar %s item em loja pessoal', ''], 9: ['Pedir %s amizade nova', 'vezes'], 10: ['Mandar %s cartas para amigos', 'vezes'], 11: ['Subir %s nível', ''], 12: ['Desmontar itens %s vez', ''], 13: ['Combinar %s Poção de Soul', ''], 14: ['Vencer a Fortaleza Imperial'], 15: ['Causar 1 milhão de dano no Chefe em grupo'], 16: ['Entrar no Chaos Castle %s vez', 'vezes'], 17: ['Entrar no Blood Castle %s vez', 'vezes'], 18: ['Entrar na Devil Square %s vez', 'vezes'], 19: ['Encontrar e matar o Mago Branco'], 20: ['Vencer a batalha de Crywolf'], 21: ['Participar da batalha de Crywolf'], 22: ['Abrir %s Three Vacancy Box', 'vezes'], 23: ['Usar a Pandora Pick %s vezes', 'vezes'], 24: ['Pegar %s Jewel of Bless do chão', ''] };
const BUFF = { 411: ['Vida máxima', v => `+${v}`], 412: ['Experiência', v => `+${v / 1000}%`], 413: ['Opção dos MUUN Tempest', v => `+${v}X`], 414: ['Chance de Cristal do Chifre da Maestria', v => `+${(v / 1000).toFixed(3).replace('.', ',')}%`], 415: ['Chance de Cristal do Chifre da Maestria', v => `+${(v / 1000).toFixed(3).replace('.', ',')}%`] };

export function seasonPass({ cli, S, system, bag, mall }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), kinds = () => new Map(info.rewards.map(r => [r.id, r]));
  let info = null, data = null, tab = 0, want = null, made = false, over = null, wish = false; const sub = (name, f, ...a) => { const o = get(w.frame.o, name); return call(get(o, f), o, ...a.map(lift)); };
  const w = screen({ S, file: 'SeasonPass', id: null, z: 938.2, align: 0 });
  // Texto curto de um prêmio no nível dado, como o mupassrewardtext.txt.
  const label = (id, lv) => { const r = kinds().get(id); return !r ? '' : r.buff ? BUFF[r.buff][1](r.v[lv - 1]) : `X${r.n}`; };
  const about = (id, lv) => { const r = kinds().get(id); return !r ? '' : r.buff ? `${BUFF[r.buff][0]}: ${BUFF[r.buff][1](r.v[lv - 1])}` : `${r.name}${r.n > 1 ? ` x${r.n}` : ''}`; };
  function make() { // uma vez por página aberta
    if (made || !info) return; made = true; S.root.o.mcSeasonPass = w.frame.o; // a própria tela se procura por este nome
    w.send('InitText', { titleText: 'Passe da temporada', challengeTabName: 'Desafio', MissionTabName: 'Missão', SpecialTabName: 'Passe Especial', ingameShopName: 'Obter bilhetes', ticketUse: 'Usar bilhete', muPassRewardText: 'Prêmios', endDate: '', itemCountText: 'Bilhetes', nextLevelExpText: 'Próximo nível', totalLevelExpText: 'Nível máximo', cautionTitle: 'Trocar bilhetes do passe', myticketCount: 'Aumentar a EXP do passe', btnOKText: 'OK', btnCancelText: 'Cancelar', muPassText: 'Passe da temporada', caution3ment: 'A EXP acima do nível máximo será perdida.', progressMissionCntText: 'Em andamento', completeMissionCntText: 'Cumpridas', dailyExpText: 'EXP ganha hoje', getRewardText: 'Receber' });
    sub('MissionTabMC', 'InitText', { stateText0: 'Ativa', stateText1: 'Cumprida', stateText2: '-', text0: 'Missões do dia', text1: 'Etapas', text2: 'EXP', text3: 'Situação' });
    sub('SpecialPassTabMC', 'InitText', { sPassPointText: 'Pontos do Passe Especial', sPassPoint: '0', passTicket: '0', accumPoint: '0', usePassTicket: 'Usar bilhete', passShopText: 'Loja de pontos' });
    sub('ChallengeTabMC', 'InitText', { normalPassText: "<FONT size='12'>PASSE<br>MU</FONT>", goldPassText: "<FONT size='12'>PASSE<br>GOLD</FONT>", premiumPassText: "<FONT size='12'>PASSE<br>PREMIUM</FONT>" });
    w.send('SetAccumExpArray', info.table); w.send('SetTicketExp', info.ticket); const ch = get(w.frame.o, 'ChallengeTabMC'), page = get(ch, 'mcChallengePage'); call(get(page, 'CreateGaugeBar'), page, info.table.length);
    info.lists.forEach((l, t) => { sub('ChallengeTabMC', 'CreateRewardBagList', [t, ...l]); sub('ChallengeTabMC', 'SetRewardItemText', [t, ...l.map((ids, i) => ids.map(id => label(id, i + 1)))]); });
    for (const r of info.rewards.filter(r => r.buff)) w.send('SetMainIcon', r.id, r.id, r.type);
    sub('MissionTabMC', 'SetMissionTabPage', Math.ceil(info.missions.length / PAGE), 0); sub('MissionTabMC', 'CreateMissionList', info.missions.map(([type, gain, need, max]) => ({ point: gain, count: max, type: 1, maxScore: need, name: MISSIONS[type]?.[0].replace('%s', num(need)) ?? `Missão ${type}` })));
    if (info.shop.length) { sub('SpecialPassTabMC', 'CreatePurchaseList', info.shop.map(o => ({ index: o.n, itemName: o.name, price: num(o.price), btnText: 'Comprar' }))); info.shop.forEach((o, i) => { const row = w.at(`SpecialPassTabMC.PurchasePage.PurchaseInfo${i}`), k = Math.min(58 / o.it.w, 48 / o.it.h, 34); if (row) bag.make(row, 'item', 500, { ...o.it, stack: 0 }, [4 + (60 - o.it.w * k) / 2, 4 + (50 - o.it.h * k) / 2, o.it.w * k, o.it.h * k]); }); const b = get(w.frame.o, 'btnSpecialPassTab'); if (b) b._visible = true; }
  }
  function draw() {
    const d = data, T = info.table, top = T.length, base = d.lv ? T[d.lv - 1] : 0, max = d.lv < top ? T[d.lv] - base : -1, tickets = n => Math.max(0, Math.ceil(n / info.ticket));
    w.send('SetLevel', d.lv); w.send('SetMaxExp', max); w.send('SetCurrentExp', d.lv < top ? d.exp - base : 0); w.send('SetItemCount', d.tickets); w.send('SetNextLevelTikcet', d.lv < top ? tickets(T[d.lv] - d.exp) : -1); w.send('SetTotalLevelTicket', d.lv < top ? tickets(T[top - 1] - d.exp) : -1);
    const e = new Date(d.end), two = n => String(n).padStart(2, '0'); w.send('SetEndDateText', `Termina em ${two(e.getDate())}/${two(e.getMonth() + 1)}/${e.getFullYear()} ${two(e.getHours())}:${two(e.getMinutes())}`);
    const done = info.missions.filter(([t, , , max]) => (d.m[t]?.[1] ?? 0) >= max).length, doing = info.missions.filter(([t, , , max]) => d.m[t] && d.m[t][1] < max).length; w.send('SetMissionInfo', doing, done, d.gain);
    sub('ChallengeTabMC', 'SetRewardState', ...d.got, d.type >= 1 ? 1 : 0, d.type >= 2 ? 1 : 0); for (const r of info.rewards.filter(r => r.buff)) w.send('SetMainIconState', r.id, d.got[r.type] > 0 ? 1 : 2);
    sub('MissionTabMC', 'InitMissionData'); info.missions.forEach(([t], i) => { const m = d.m[t]; if (m) sub('MissionTabMC', 'UpdateMissionInfo', { index: i, currScore: m[0], completeCount: m[1] }); });
    sub('SpecialPassTabMC', 'SetSpecialPassPoint', num(d.points)); sub('SpecialPassTabMC', 'SetSpecialPassAccumPoint', `1 bilhete = ${info.per} pontos`);
  }
  function choose(n) { tab = n; bag.tip(null); w.send('SetCurrentTab', n); }
  function show() { if (!info || !data || !wish) return; const first = !w.on; w.open().then(() => { if (!wish) return w.show(false); make(); draw(); if (first) choose(0); }).catch(e => { console.error(e); system('A tela do passe da temporada não abriu.'); }); }
  function close() { if (!w.on && !wish) return false; wish = false; w.show(false); bag.tip(null); over = null; ask({ k: 'passbye' }); return true; }
  const hint = (html, x, y, wd, h) => { over = html; bag.tip(html, [x, y, wd, h], w.frame); };

  return {
    w, get open() { return w.on; }, get data() { return data; }, get info() { return info; }, get tab() { return tab; }, sub, close,
    toggle(on = !wish) { if (!on) return close(); wish = true; ask({ k: 'passopen' }); },
    hide() { wish = false; over = null; want = null; if (w.on) w.show(false); data = null; }, tick() { if (w.on) w.fit(); },
    packet(d) {
      if (d.k === 'passinfo') { info ??= d; return true; } if (d.k !== 'passview') return false;
      if (d.off) { if (wish) { system('Não há temporada do passe aberta agora.'); close(); } return true; } data = d; show(); return true;
    },
    external(name, ...a) {
      if (name === 'UIInit') return w.born(a[0]); if (!w.on) return false; const n = a.map(Number);
      if (name === 'onClickChallengeTab') { choose(0); return true; } if (name === 'onClickMissionTab') { choose(1); return true; } if (name === 'onClickSpecialTab') { choose(2); return true; }
      if (name === 'onClickIngameShopBtn') { close(); mall(); return true; } if (name === 'onClickCautionOKBtn') { if (n[0] > 0) ask({ k: 'passexp', n: n[0] }); return true; } if (name === 'onClickPurchaseBtn') { if (n[0] > 0) ask({ k: 'passpoint', n: n[0] }); return true; }
      if (name === 'onClickSpecialPurchaseBuyBtn') { ask({ k: 'passbuy', n: n[0] }); return true; }
      if (name === 'onClickRewardReqBtn') { want = { t: n[0], lv: n[1] + 1 }; let c = 0; for (let i = data.got[want.t]; i < want.lv; i++) c += info.lists[want.t][i].filter(x => x >= 0).length; bag.tip(null); w.send('OpenCaution2', `Há ${c} prêmio(s) do ${NAMES[want.t]} ainda não recebido(s). Receber os prêmios até o nível escolhido?`); return true; }
      if (name === 'onClickCaution2OKBtn') { if (want) ask({ k: 'passget', ...want }); want = null; return true; }
      if (name === 'onOverRewardIcon') { const [main, , type, bagAt, icon, x, y, wd, h] = n, r = kinds().get(icon); if (!r) return true; const lv = main ? data.got[type] : bagAt + 1; hint(`<font color='#ffcc66'>${NAMES[type]}</font><br>${main ? lv ? about(icon, lv) : `${BUFF[r.buff][0]}: ainda não recebido` : `Nível ${lv}<br>${about(icon, lv)}`}`, x, y, wd, h); return true; }
      if (name === 'onOverMissionInfo') { const [i, x, y, wd, h] = n, q = info.missions[i]; if (!q) return true; const m = data.m[q[0]] ?? [0, 0], t = MISSIONS[q[0]], unit = t?.[1]; hint(`Limite por dia: ${m[1]}/${q[3]}<br>${unit === undefined ? `Andamento: ${m[1] >= q[3] ? 'cumprida' : 'não cumprida'}` : `Andamento: ${num(m[0])} de ${num(q[2])} ${unit}`}`, x, y, Math.min(wd, 60), h); return true; }
      if (name === 'onOutRewardIcon' || name === 'onOutMissionInfo') { if (over !== null) { over = null; bag.tip(null); } return true; }
      if (name === 'CloseWindow' && w.inside()) { close(); return true; } return false;
    },
  };
}
