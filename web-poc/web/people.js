// Grupo, duelo, guilda e a janela de comandos: as telas GFx originais PartyFrame, CommandWindow, Duel, GuildCreateFrame, GuildInfoFrame e GuildPosition, mais a pergunta de sim ou não de Popups.
// Quem decide tudo é o servidor. No jogo original escolhe-se a ação na janela de comandos (tecla D) e depois clica-se na pessoa; aqui também.
import { prefs } from './prefs.js';
import { call, get, lift, path } from './avm1.js';
import { loadEffects } from './skills.js';
import { field } from './field.js';
import { tga } from './images.js';
const IDS = { party: 'g_mcPartyFrame', command: 'g_mcCommandWindow', duel: 'g_mcDuel', create: 'g_mcGuildCreate', guild: 'g_mcGuildInfo', rank: 'g_mcGuildPosition' }, FILES = { party: 'PartyFrame', command: 'CommandWindow', duel: 'Duel', create: 'GuildCreateFrame', guild: 'GuildInfoFrame', rank: 'GuildPosition' };
const NONE = 9; // alinhamento da janela: 9 no main.exe para estas telas; a posição vem do próprio filme
export const PK = ['#96FFF0', '#568CEE', '#8CB1EE', '#FFDC00', '#FF9600', '#FF4400', '#FF0000']; // cor do nome por situação: 0x009EF325
const GUILD = '#C8FF00', GREEN = '#32e286', WHISPER = 2, PARTY = 5, CLAN = 6, UNION = 7, GENS = 9, HTML = 101, KINDS = { whisper: WHISPER, party: PARTY, guild: CLAN, union: UNION, gens: GENS }, RANKS = { 128: 'Mestre', 64: 'Assistente', 32: 'M. de batalha', 0: 'Membro' };
const REACH = 2; // casas: 0x008A2808
const ACTIONS = { Trade: ['trade', 'Clique na pessoa com quem você quer trocar.'], Party: ['party', 'Clique na pessoa que você quer convidar para o grupo.'], Guild: ['join', 'Clique em quem lidera a guilda em que você quer entrar.'], Duel: ['duel', 'Clique na pessoa que você quer desafiar.'], GuildUnion: ['union', 'Clique em quem lidera a aliança em que a sua guilda quer entrar.'], RivalOn: ['rival', 'Clique em quem lidera a guilda que será rival da sua.'], RivalOff: ['truce', 'Clique em quem lidera a guilda rival, para encerrar a rivalidade.'], AddFriend: ['fadd', 'Clique na pessoa que você quer na sua lista de amigos.'], Whisper: ['whisper', 'Clique na pessoa com quem você quer falar em particular.'], Purchase: ['sview', 'Clique na pessoa com a loja aberta.'], Follow: ['tail', 'Clique na pessoa que você quer seguir.'] };
// Na tela o quadro 1 da paleta é o quadrado vazio; guardado, o vazio é 0.
const BATTLE = 63; // Vulcanus: o mapa de batalha dos Gens ligado no GensSystem.xml; lá o nome do outro Gens não aparece
const plain = t => String(t).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;'), palette = hex => [...hex].map(c => parseInt(c, 16) + 1).join(','), hexed = s => String(s).split(',').slice(0, 64).map(n => (Math.max(0, Math.min(15, (Number(n) || 1) - 1))).toString(16)).join('').padEnd(64, '0');

// h: hud(tela, função, ...), popup() devolve a tela Popups, tag(id) o nome sobre a cabeça, me() o próprio id, names, map() o mapa atual.
export async function people({ cli, S, system, hud, play, popup, notes, tag, me, names, map, visit }) {
  const win = {}, frame = {}, born = {}, wake = {}, open = {}, marks = new Map(); let size = '', group = { me: -1, l: [] }, spots = [], clan = null, rank = null, chosen = null, foe = 0, war = null, match = null, asking = 0, target = null, role = 64, always = false, draft = null;
  for (const [i, k] of Object.keys(IDS).entries()) { win[k] = S.blank(S.root, 'gente-' + k, 950 + i); born[k] = new Promise(r => { wake[k] = r; }); }
  const send = (k, f, ...a) => call(get(frame[k].o, f), frame[k].o, ...a.map(lift)), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; for (const w of Object.keys(IDS)) { send(w, 'SetScale', S.h < 768 ? 83 : 100); send(w, 'SetWindowSize', S.w, S.h); } }
  function show(k, on = true) { if (!!open[k] === on) return; open[k] = on; if (on) { size = ''; fit(); } win[k].o._visible = on; send(k, 'SetVisible', on); S.move(...S.mouse); }
  // Pergunta na caixa original de sim ou não.
  function question(title, msg, done) { const n = ++asking; call(get(popup(), 'addPopup'), popup(), lift({ type: 'YesNo', datas: { title, msg }, callbackFunName: 'answer', callbackMovie: { answer: d => { if (n === asking) done(get(d, 'result') === 'Yes'); } } })); }
  function withdraw() { asking++; const p = popup(), box = get(p, '_curPopup'); if (box) { box._visible = false; call(get(p, 'clearPopup'), p); } show('duel', false); }
  // O ponteiro de pessoa e a placa com o nome: 0x008A2EDF. Branco, ao alcance; vermelho, longe demais.
  let art = null, plate = null, spot = null; addEventListener('pointermove', e => { spot = [e.clientX, e.clientY]; }, true);
  const url = async (w, h, px) => { const c = new OffscreenCanvas(w, h); c.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(px), w, h), 0, 0); return URL.createObjectURL(await c.convertToBlob()); };
  function aim() {
    document.body.classList.toggle('alvo', !!chosen); if (!chosen) { if (plate) plate.hidden = true; return; }
    art ??= Promise.all([cli.load('/assets/Interface/Cursorid.OZT').then(r => tga(new Uint8Array(r.bytes, 4))).then(t => url(t.w, t.h, t.o)), cli.load('/assets/Interface/newui_Cursorid_wnd.OZJ', true).then(r => url(r.w, r.h, r.bytes))]).then(([hand, board]) => { document.body.style.setProperty('--alvo', `url(${hand}) 4 4, crosshair`); plate = document.createElement('div'); plate.id = 'placa'; plate.style.backgroundImage = `url(${board})`; document.body.append(plate); }).catch(e => { art = null; console.warn('ponteiro de pessoa', e); });
    if (!plate) return; const c = document.getElementById('tela'), id = spot && !S.over ? cli.m._poc_pick(spot[0] / c.clientWidth, spot[1] / c.clientHeight) : 0, person = id && cli.m._poc_type_of(id) < 256 && names.has(id); plate.hidden = !person; if (!person) return;
    plate.textContent = names.get(id); plate.style.color = cli.m._poc_gap(id) <= REACH ? '#fff' : '#f00'; plate.style.left = spot[0] + 5 + 'px'; plate.style.top = spot[1] + 5 + 'px';
  }
  // Senha da conta: um campo do navegador, que esconde o que se digita. No original é uma tela própria.
  function secret(title, done) {
    field({ title, label: 'Senha da conta', type: 'password' }, done);
  }

  // ---- nome sobre a cabeça: cor da situação de PK e nome da guilda
  // As capas do Battle Soccer: refeitas a cada quadro, porque quem muda de mapa volta sem elas.
  function capes(off) { cli.m._poc_side(cli.m._poc_stat(15), off ?? match.my); for (const [id, k] of marks) if (id !== cli.m._poc_stat(15)) cli.m._poc_side(id, off ?? (k.guild ? side(k.guild) : -1)); }
  function dress(id) { const t = tag(id), k = marks.get(id); if (!t?.mc || !k) return; const n = plain(names.get(id) ?? ''); call(get(t.mc, 'setPlayerName'), t.mc, lift({ name: `<font color='${PK[Math.min(6, k.pk)]}'>${n}</font>`, storeName: n })); call(get(t.mc, 'setStore'), t.mc, lift({ isOpen: !!k.shop, store: 'Loja', title: k.shop ?? '' })); call(get(t.mc, 'setGuildName'), t.mc, lift({ GuildName: k.guild ? `<font color='${TEAM[side(k.guild)] ?? GUILD}' size='12'>&lt; ${plain(k.guild)} &gt;</font>` : '' })); const top = get(t.mc, '_info'); call(get(top, 'setGensFrame'), top, k.gens ?? 29); call(get(top, 'setStrifeGens'), top, map()?.map === BATTLE && !!k.side && k.side !== marks.get(me())?.side); call(get(top, 'setCastleMark'), top, k.cs ?? 0); }
  // ---- grupo
  function party(d) {
    if (d) group = d; spots = d ? [] : spots; const boss = group.me === 0; show('party', group.l.length > 0);
    if (group.l.length) { send('party', 'SetPartyInfoAll', group.l.map((o, i) => ({ ChannelName: '', name: o.name, htmlName: `<font color='#FFFFFF'>${plain(o.name)}</font>`, MasterIsMe: boss, MyData: i === group.me, UserState: 0 }))); send('party', 'SetPartyMemberHPMP', group.l.map((o, i) => ({ index: i, HP: o.hp, MP: o.mp }))); } else hud('hudMap', 'setPartyUnits', []);
  }
  function state(l) { spots = l; send('party', 'SetPartyMemberHPMP', l.map(o => ({ index: o.i, HP: o.hp, MP: o.mp }))); const here = l.filter(o => o.i !== group.me && o.map === map()?.map); hud('hudMap', 'setPartyUnits', here.map(o => ({ x: o.x * 2, y: (256 - o.y) * 2, text: group.l[o.i]?.name ?? '' }))); }
  // ---- guilda
  function guild() {
    if (!clan) return show('guild', false); const own = rank === 128; send('guild', 'SetGuildMaster', own); send('guild', 'SetGuildName', clan.name); send('guild', 'SetGuildMark', palette(clan.mark)); send('guild', 'SetGuildScore', String(clan.score), `Mestre: ${clan.master}`); send('guild', 'SetGuildMemberNum', `${clan.members.length} / ${clan.seats}`); send('guild', 'SetRivalGuildName', clan.rival?.name ?? 'Nenhuma'); send('guild', 'SetUnion', !!clan.union?.length); for (const [f, l, at] of [['Union', clan.union ?? [], 'mcUnion.slUnion'], ['Rival', clan.rival ? [clan.rival] : [], 'mcRival.slRival']]) { send('guild', `Clear${f}Guild`); for (const o of l) send('guild', `Add${f}Guild`, palette(o.mark), o.name, o.n); const s = path('mcGuildInfo.' + at, frame.guild.o); if (s) call(get(s, 'invalidateData'), s); } send('guild', 'SetDisbandBtnText', own ? 'Desfazer' : 'Sair');
    send('guild', 'ClearGuildNotice'); if (clan.notice) send('guild', 'AddGuildNotice', clan.notice); send('guild', 'ClearGuildMember'); for (const o of clan.members) send('guild', 'AddGuildMember', o.name, RANKS[o.rank], o.on ? '1' : '-'); const list = path('mcGuildInfo.mcMember.slMember', frame.guild.o); if (list) call(get(list, 'invalidateData'), list);
  }
  function toggleGuild() { if (open.guild) return show('guild', false); if (!clan) return system('Você não está em uma guilda. Para criar uma, fale com o mestre das guildas, em Devias. Para entrar, use a tecla D.'); ask({ k: 'guild' }); show('guild'); guild(); send('guild', 'ShowGuildInfo'); }
  function roles() { send('rank', 'InitMentTitle', `${target}\n${role === 64 ? 'Nomear assistente do mestre' : 'Nomear mestre de batalha'}?`); }
  // ---- duelo: o placar usa as linhas do centro da tela, escolha nossa
  // A tela apaga uma linha a cada 5 segundos (NoticeText), mas limpar o texto para esse relógio de vez: por isso o placar é posto, limpo e posto de novo.
  let pinned = ''; const area = () => { const o = path('_eventMap', notes()); return o ? { on: !!get(o, '_visible'), html: String(get(path('tfNotice', o), 'htmlText') ?? '') } : null; };
  const pin = html => { pinned = html || ''; const put = () => { hud('hudNotice', 'clearEventMapText'); if (html) hud('hudNotice', 'addEventMapText', html); }; put(); if (html) put(); }, board = t => pin(t && `<font size='16' color='${GREEN}'>${plain(t)}</font><br>`);
  function duel(d) { if (d.state === 'over') { foe = 0; return board(''); } foe = d.foe; board(`Duelo  ${d.names[0]} ${d.score[0]} x ${d.score[1]} ${d.names[1]}`); if (d.state === 'count') play('iDuelWindow'); if (d.state === 'fight') play('iDuelStart'); }

  // ---- Battle Soccer: o placar, com as cores e a ordem de CNewUIBattleSoccerScore (0x00C4F4BD): quem joga vê a própria guilda primeiro. O cliente marca o time com uma capa de pano; a cor no nome da guilda é NOSSO.
  const TEAM = ['#FF3C00', '#0096FF'], side = name => match ? match.names.indexOf(name) : -1;
  function soccer(d) {
    const old = match; match = d.names ? d : null; if (match && old) d.score.forEach((n, i) => { if (n > old.score[i]) system(`Ponto da guilda ${d.names[i]}.`); }); // texto 534
    pin(match && (d.my === 1 ? [1, 0] : [0, 1]).map(i => `<font size='16' color='${TEAM[i]}'>${d.score[i]}   ${plain(d.names[i])}</font><br>`).join(''));
    if (match) cli.banner(); else capes(-1); for (const [id, k] of marks) if (k.guild) dress(id);
  }

  const light = c => '#' + c.slice(1).match(/../g).map(v => Math.round(parseInt(v, 16) * .4 + 153).toString(16)).join(''); // NOSSO: a cor do arquivo, clareada para se ler no fundo escuro da conversa
  function packet(d) {
    if (d.k === 'aura') { for (const [id, l] of d.l) loadEffects(cli).then(() => cli.m.ajudas?.(id, l)); return true; } if (d.k === 'feat') { loadEffects(cli).then(() => cli.m.golpe?.(d.id, d.n, d.s)); return true; } if (d.k === 'rise') { loadEffects(cli).then(() => cli.m.subiu?.(d.id, d.high)); return true; }
    if (d.k === 'mark') { marks.set(d.id, d); dress(d.id); return true; } if (d.k === 'party') { party(d); return true; } if (d.k === 'partyhp') { state(d.l); return true; } if (d.k === 'duel') { duel(d); return true; }
    if (d.k === 'ask') { if (d.title === 'Duelo') { send('duel', 'SetDuelInfo', 'Duelo', 0, d.text); show('duel'); play('iDuelWindow'); } else question(d.title, d.text, ok => ask({ k: 'answer', ok })); return true; } if (d.k === 'asked') { withdraw(); return true; }
    if (d.k === 'say') { if (d.kind === 'whisper' && prefs.all.isWhisperSound) play('iWhisper'); hud('chat', 'AddChatInfo', { type: KINDS[d.kind] ?? CLAN, name: d.name, msg: d.text.replace(/&/g, '&amp;') }); return true; }
    if (d.k === 'guild') { clan = d.g; rank = d.rank; if (open.guild) guild(); if (!clan) show('rank', false); return true; } if (d.k === 'guildnotice') { if (d.text) { hud('hudNotice', 'addText', `<font color='${GUILD}'>${plain(d.text)}</font><br>`); system('Aviso da guilda: ' + d.text); } return true; }
    if (d.k === 'post') { hud('chat', 'AddChatInfo', { type: HTML, name: d.name, msg: `<font color='${light(d.color)}'>[${plain(d.tag)}] ${plain(d.name)}: ${plain(d.text)}</font>` }); return true; }
    if (d.k === 'soccer') { soccer(d); return true; }
    if (d.k === 'war') { war = d.on ? d : null; board(d.on ? `Guerra  ${clan?.name ?? ''} ${d.score[0]} x ${d.score[1]} ${d.foe}` : ''); return true; }
    if (d.k === 'guildnew') { send('create', 'ClearText'); send('create', 'SetGuildMasterName', names.get(me()) ?? ''); send('create', 'SetBtnFlagTradeVisible', false); send('create', 'ShowGuildCreateInfo'); show('create'); return true; }
    if (d.k === 'guildcheck') { if (d.ok) send('create', 'ShowGuildCreateCheck'); return true; } if (d.k === 'guildmade') { show('create', false); return true; } return false;
  }
  return {
    packet, dress, toggleGuild, get frames() { return frame; }, get open() { return open; }, get group() { return group; }, get clan() { return clan; }, get foe() { return foe; }, get war() { return war; }, get match() { return match; }, get chosen() { return chosen; }, get spots() { return spots; }, get marks() { return marks; },
    forget: id => marks.delete(id), toggleCommand() { show('command', !open.command); if (!open.command) chosen = null; }, close() { for (const k of ['rank', 'create', 'guild', 'command']) if (open[k]) { show(k, false); chosen = null; return true; } return false; },
    // CTRL automático: F12 no original.
    lock() { always = !always; system(always ? 'Ataque a jogadores ligado: não é preciso segurar CTRL.' : 'Ataque a jogadores desligado: segure CTRL para atacar.'); }, hostile: (id, ctrl) => ctrl || always || id === foe || !!war && marks.get(id)?.guild === war.foe || side(marks.get(me())?.guild) >= 0 && side(marks.get(id)?.guild) === 1 - side(marks.get(me()).guild) || map()?.map >= 18 && map()?.map <= 23 || map()?.map === 53, // Chaos Castle
   
    // Com um comando escolhido, qualquer clique encerra a escolha; só vale para quem está a até 2 casas (0x008A271B).
    choose(id) { if (!chosen) return false; const gap = id ? cli.m._poc_gap(id) : -1, person = id && cli.m._poc_type_of(id) < 256; if (!person || gap > REACH) { chosen = null; send('command', 'ResetButton'); if (person) system('Longe demais: chegue a até 2 casas da pessoa e escolha o comando de novo.'); else system('Comando cancelado: é preciso clicar em uma pessoa.'); return !!person; } const name = names.get(id) ?? ''; if (chosen === 'whisper') hud('chat', 'SetWhisper', name); else if (chosen === 'sview') visit(name); else ask(chosen === 'fadd' ? { k: chosen, name } : { k: chosen, id }); chosen = null; send('command', 'ResetButton'); return true; },
    async start() {
      for (const k of Object.keys(IDS)) { await S.load(FILES[k], win[k], null); await born[k]; const o = path(IDS[k], win[k].o); if (!o) throw new Error('tela sem ' + IDS[k]); frame[k] = [...S.live].find(c => c.o === o); S.root.o[IDS[k]] = o; win[k].o._visible = false; send(k, 'SetAlign', NONE); send(k, 'SetVisible', false); }
      send('party', 'InitText', { Title: 'Grupo', PartyMemberMove: 'Ir até a pessoa', CancelMandate: 'Cancelar', Mandate: 'Passar liderança' }); send('command', 'InitTitle', 'Comandos'); send('command', 'InitBtnText', 'Trocar', 'Comprar', 'Grupo', 'Sussurrar', 'Guilda', 'Aliança', 'Rivalizar', 'Fim da rivalidade', 'Amigo', 'Seguir', 'Duelo');
      send('duel', 'InitText', 'Aceitar', 'Recusar', 'Sair'); send('rank', 'InitTitle', 'Cargo na guilda'); send('rank', 'InitBtnTitle', 'Assistente', 'Mestre de batalha', 'Nomear', 'Cancelar');
      send('create', 'InitText', 'Guilda', 'Como posso ajudar?', 'Nome', 'Emblema', 'Escolha a cor', 'Criar guilda', 'Voltar', 'Avançar', 'Trocar emblema'); send('guild', 'InitText', 'Guilda', 'Pontos', 'Membros', 'Rival', 'Avisos', 'Nome', 'Cargo', 'Canal', 'A sua guilda não está em uma aliança. Para entrar em uma, use a tecla D e clique em quem a lidera.'); send('guild', 'InitButtonText', 'Guilda', 'Membros', 'Aliança', 'Rival', 'Cargo', 'Tirar cargo', 'Expulsar', 'Sair', 'Desfazer', 'Rivalizar', 'Encerrar');
      call(get(popup(), 'setText'), popup(), lift({ Ok: 'OK', Yes: 'Sim', No: 'Não', Cancel: 'Cancelar' }));
    },
    external(name, ...a) {
      if (name === 'UIInit') { const k = Object.keys(IDS).find(k => IDS[k] === a[0]); if (!k) return false; wake[k](); return true; } if (!Object.values(open).some(Boolean)) return false; const f = n => get(a[0], n);
      if (name === 'LeaveParty') { const i = f('index'); question('Grupo', i === group.me ? 'Sair do grupo?' : `Retirar ${group.l[i]?.name} do grupo?`, ok => ok && ask({ k: 'leave', i })); return true; } if (name === 'MasterChange') { const i = f('index'); question('Grupo', `Passar a liderança para ${group.l[i]?.name}?`, ok => ok && ask({ k: 'lead', i })); return true; }
      if (name === 'onVisiblePartyCommand' || name === 'onOverbtnMember' || name === 'onRClickbtnMember' || name === 'onClickBuff') return true; if (name === 'onClickbtnMember') return true;
      if (name.startsWith('onClickbtn') && open.command && S.inside(win.command, win.command.world(), ...S.mouse)) { const n = name.slice(10); if (ACTIONS[n]) { chosen = ACTIONS[n][0]; system(ACTIONS[n][1]); return true; } }
      if (a[0] === IDS.duel) { if (name === 'onClickbtnOk' || name === 'onClickbtnCancel') { ask({ k: 'answer', ok: name === 'onClickbtnOk' }); show('duel', false); } return true; }
      if (a[0] === IDS.rank) { if (name === 'onClickbtnType1' || name === 'onClickbtnType2') { role = name.endsWith('1') ? 64 : 32; roles(); } else { if (name === 'onClickbtnOk') ask({ k: 'guildrank', name: target, rank: role }); show('rank', false); } return true; }
      if (name === 'requestCreateGuild') { send('create', 'ShowGuildCreateMark'); return true; } if (name === 'requestGuildMakeCheck') { draft = { name: String(a[0] ?? '').trim(), mark: hexed(a[1]) }; ask({ k: 'guildnew', ...draft }); return true; } if (name === 'requestGuildMakeConfirm') { if (draft) ask({ k: 'guildnew', ...draft, final: true }); return true; }
      if (/^onClickbtnToggle/.test(name)) return true; if (name === 'onClickbtnPosition') { if (!a[1]) return true; target = a[1]; role = 64; show('rank'); roles(); return true; } if (name === 'onClickbtnClear') { if (a[1]) question('Guilda', `Tirar o cargo de ${a[1]}?`, ok => ok && ask({ k: 'guildrank', name: a[1], rank: 0 })); return true; }
      if (name === 'onClickbtnFire') { if (a[1]) secret(`Expulsar ${a[1]} da guilda?`, pass => ask({ k: 'guildfire', name: a[1], pass })); return true; } if (name === 'onClickbtnDisband') { secret(rank === 128 ? `Desfazer a guilda ${clan?.name}? Não há volta.` : `Sair da guilda ${clan?.name}?`, pass => ask({ k: 'guildout', pass })); return true; }
      if (name === 'onClickbtnRivalAdd') { chosen = 'rival'; system(ACTIONS.RivalOn[1]); return true; } if (name === 'onClickbtnRivalDelete') { if (clan?.rival) question('Guilda rival', `Pedir o fim da rivalidade com ${clan.rival.name}?`, ok => ok && ask({ k: 'truce' })); return true; }
      if (name === 'onClickbtnUnionDisbandGuild') { const n = a[1]; if (n) question('Aliança', n === clan?.name ? 'Sair da aliança?' : `Retirar ${n} da aliança?`, ok => ok && ask(n === clan?.name ? { k: 'unionout' } : { k: 'unionfire', name: n })); return true; } if (name === 'onClickbtnUnionDisbandUnion') { question('Aliança', 'Sair da aliança?', ok => ok && ask({ k: 'unionout' })); return true; }
      if (name === 'CloseWindow') for (const k of ['rank', 'create', 'guild', 'command']) if (open[k] && S.inside(win[k], win[k].world(), ...S.mouse)) { show(k, false); if (k === 'command') chosen = null; return true; } return false;
    },
    hide() { document.getElementById('senha')?.remove(); withdraw(); for (const k of Object.keys(IDS)) show(k, false); marks.clear(); group = { me: -1, l: [] }; clan = null; rank = null; chosen = null; if (foe) board(''); foe = 0; if (war || match) board(''); war = match = null; always = false; aim(); }, tick() { aim(); if (match) capes(); if (Object.values(open).some(Boolean)) fit(); if (pinned && area()?.on === false) pin(pinned); }, get area() { return area(); }, // a janela de eventos limpa a mesma área ao trocar de mapa
  };
}
