// HUD do jogo: abre as telas GFx originais do cliente na ordem do main.exe (0x009F9AC0) e as liga aos dados do servidor.
import { character } from './character.js';
import { call, G, get, lift, path, set, vm } from './avm1.js';
import { Stage } from './gfx.js';
import { groupOf, hotkeys } from './hotkeys.js';
import { dds } from './images.js';
import { inventory } from './inventory.js';
import { loot } from './loot.js';
import { shop } from './shop.js';
import { storage } from './storage.js';
import { friends } from './friends.js';
import { market } from './market.js';
import { options } from './options.js'; import { systemMenu } from './system.js';
import { prefs } from './prefs.js';
import { loadEffects, skills } from './skills.js';
import { arena } from './events.js';
import { buffBar } from './buffs.js';
import { cards } from './cards.js';
import { trees } from './tree.js';
import { people } from './people.js';
import { chaos } from './chaos.js';
import { elemental } from './element.js'; import { relics } from './artifacts.js'; import { seasonPass } from './season.js'; import { hunting } from './hunting.js'; import { bank } from './bank.js'; import { rebuy } from './rebuy.js'; import { helperplus } from './helperplus.js';
import { tamer } from './tamer.js';
import { ruudShop } from './ruud.js'; import { soulReward } from './souls.js'; import { mossShop } from './moss.js'; import { miner } from './mining.js';
import { raidUi } from './bosses.js';
import { wolfUi } from './crywolf.js';
import { arcaUi } from './arca.js'; import { labyrinthUi } from './labyrinth.js'; import { tormentedUi } from './tormented.js'; import { cupsUi } from './cups.js';
import { muuns } from './muun.js';
import { journal } from './journal.js';
import { rooms } from './rooms.js';
import { cashshop } from './cashshop.js';
import { gens } from './gens.js';
import { siege } from './siege.js';
import { minigames } from './minigames.js';
import { tunes } from './sound.js';
import { helper } from './helper.js';
import { isWing5, wing5 } from './wing.js';
import { forge } from './forge.js';
import { quest } from './quest.js';
import { panel } from './panel.js';
import { ranks } from './rank.js';
import { titleOf, total } from './rules.js';
import { travel } from './travel.js';
const RIDES = [2, 3, 4, 37].map(i => 13 * 512 + i).concat(20 * 512 + 247);

const DIR = '/assets/Interface/GFx/';
// Lista que o main.exe envia em LoadFrameFiles.
const FRAMES = { mcData: ['datas\\ImageData'], mcTopLevel: ['frame\\Tooltip', 'frame\\Popups'], mcBottomFrame: ['frame\\main'], mcBottom: ['frame\\ItemDurability', 'frame\\Chat', 'frame\\AlarmFrame', 'frame\\topmenu', 'frame\\bufflist'], mcBottomHud: ['frame\\hudPlayerName', 'frame\\hudMap', 'frame\\hudNotice'] };
// Menus e teclas de InitMenuInfo (0x009DAC90); os rótulos do Text.txt do cliente aqui estão em português.
const item = (key, label, keyCode = key.length === 1 ? key.charCodeAt(0) : 0) => ({ keyCode, key, label }), menu = (label, ...subMenu) => ({ label, subMenu });
const MENU = {
  IngameShop: item('X', 'Loja do jogo'), CharacterInfo: item('C', 'Personagem'),
  Inventory: menu('Inventário', item('I', 'Inventário'), item('Y', 'Inventário de MUUN'), item('K', 'Baú de Gremory'), item('J', 'Banco de itens')),
  Quest: menu('Missões', item('T', 'Missões'), item('CTRL+T', 'Eventos'), item('L', 'Passe da temporada'), item('H', 'Pontos de caça'), item('End', 'Registro de caça', 35)), // NOSSO: a tecla L; a do cliente não está nas telas
  Community: menu('Comunidade', item('F', 'Amigos'), item('G', 'Guild'), item('B', 'Gens'), item('N', 'Procurar grupo'), item('D', 'Comandos')),
  System: menu('Sistema', item('M', 'Mover'), item('O', 'Opções'), item('F1', 'Painel de comandos', 112), item('P', 'Lojas pessoais'), item('ESC', 'Sistema', 27)),
};
const CHAT = { typeFormatWHISPER: 'Sussurro', typeFormatPARTY: 'Grupo', typeFormatGUILD: 'Guild', typeFormatGENS: 'Gens', typeFormatUNION: 'Aliança', strNormal: 'Geral', strParty: 'Grupo', strGuild: 'Guild', strGens: 'Gens', strWhisper: 'Sussurro', strSystem: 'Sistema', strBlock: 'Bloquear', MaxInputSize: 60, MaxUsetNameSize: 10 };
const MAP = { MaxPartyCount: 5, txAlphaControl: 'Transparência', txAlphaDownKey: ' [ ', txAlphaDownText: 'Menos', txAlphaUpKey: ' ] ', txAlphaUpText: 'Mais', txSizeControl: 'Tamanho', txSizeDownKey: ' - ', txSizeDownText: 'Reduzir', txSizeUpKey: ' + ', txSizeUpText: 'Ampliar' };
const NORMAL = 1, SYSTEM = 3, BALLOON = 5000; // tempo do balão de fala: ESTIMADO
const plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/>/g, '&gt;');

export async function hud(cli, canvas) {
  const { m, load, withBytes } = cli, open = async f => { const { bytes } = await load(DIR + f), n = withBytes(bytes, (p, k) => m._poc_decrypt(p, k)); if (n < 0) throw new Error(f); const at = m._poc_plain(); return m.HEAPU8.slice(at, at + n); };
  const bitmap = (w, h, px) => { const c = new OffscreenCanvas(w, h); c.getContext('2d').putImageData(new ImageData(px, w, h), 0, 0); return c; };
  const fetchImage = async f => { const im = dds(await open(f.replace(/\.\w+$/, '.ozd'))); return bitmap(im.w, im.h, im.o); };
  const fetchPicture = async f => createImageBitmap(new Blob([new Uint8Array((await load(DIR + f)).bytes).subarray(4)])); // .OZP: quatro bytes repetidos e um PNG
  const mc = {}; let ready; const done = new Promise(r => { ready = r; });
  const send = (key, f, ...a) => { const o = key.split('.').reduce((n, k, i) => i ? get(n, k) : mc[k], null); return call(get(o, f), o, ...a.map(lift)); }; // chama uma função de uma tela, ou de uma peça dela, pelo nome
  const system = msg => send('chat', 'AddChatInfo', { type: SYSTEM, msg });

  // ---- nomes sobre a cabeça e balões de fala
  let info = null; const fresh = new Set(), tags = new Map(), names = new Map();
  // Elemento de cada um, que a tela mostra ao lado do nome.
  const souls = new Map(), glow = o => { if (o.k !== 'el') return false; for (const [id, v] of o.l) { souls.set(id, v); const t = tags.get(id); if (t?.mc) tint(t); } return true; };
  const tint = t => { const v = souls.get(t.id) ?? 0, a = path('_info._attribute', t.mc) ?? path('_attribute', t.mc); if (!a) return; if (t.kind === 2) { set(a, '_visible', v > 0); if (v > 0) call(get(a, 'gotoAndStop'), a, v); } else call(get(t.mc, 'setElemental'), t.mc, v); };
  const tag = (id, type) => {
    const mob = type >= 256, name = mob ? info.scene.names[type - 256] ?? '' : names.get(id) ?? ''; const t = { id, kind: mob ? 2 : 1, mc: null, x: NaN, y: NaN }; tags.set(id, t);
    const own = id === m._poc_stat(15), at = { key: id, type: t.kind, name: plain(name), x: -999, y: 0, isShow: mob, hp: 100, elemental: souls.get(id) ?? 0 };
    send('hudPlayerName', 'addInfo', mob ? { ...at, mark: 0, visibleHpInfo: false, attArray: [], damageTypeArray: [] } : { ...at, GuildName: '', ServerName: '', isPlayerNameShow: !own, isPlayerHpShow: false, isStrifeGens: false, GensFrame: 29 });
    // GensFrame 29 é o quadro vazio: sem facção. Só monstro tem barra de vida.
    if (npc(type)) { const bar = path('_info._hp', t.mc); if (bar) set(bar, '_visible', false); } return t;
  };
  const npc = type => type >= 256 && !!info?.scene.npcs.includes(type - 256);
  // Vida, mana, SD e AG nos medidores e a barra de experiência, com dez partes por nível: 0x009B775D.
  const gauges = s => {
    const step = (s.nextExp - s.prevExp) / 10, gained = Math.max(0, s.exp - s.prevExp), page = Math.min(9, Math.floor(gained / step));
    send('main', 'setHPMP', { isToxic: false, hp: Math.ceil(s.hp), maxHp: Math.trunc(s.life), mp: Math.trunc(s.mp), maxMp: Math.trunc(s.mana), Shield: s.shield, ShieldMax: s.sd, SkillMana: s.bp ?? s.ag, SkillManaMax: s.ag });
    send('main.mcExpBar', 'setExpData', { ClassLevel: 1, rate: Math.trunc((gained - page * step) / step * 100), curExp: String(gained), maxExp: String(s.nextExp - s.prevExp), page });
  };
  // O que o combate muda: medidores e avisos na conversa.
  const vitals = s => {
    gauges(s); Object.assign(info.status, s); info.who.level = Math.min(400, s.level); info.who.ml = s.level - info.who.level;
    if (s.gain > 0) system(`Você ganhou ${s.gain} de experiência.`); if (s.up) system(`Você subiu para o nível ${s.level}! Pontos para distribuir: ${s.points}.`);
    if (s.lost) system('Você morreu.' + (s.lost.exp ? ` Experiência perdida: ${s.lost.exp}.` : '') + (s.lost.zen ? ` Zen perdido: ${s.lost.zen}.` : '') + ' Voltando à cidade…');
  };
  const drop = t => { tags.delete(t.id); souls.delete(t.id); cli.strip(t.id); send('hudPlayerName', 'removeInfo', { key: t.id, type: t.kind }); };
  function labels(target) {
    let p = m._poc_labels(target) >> 3; const n = m.HEAPF64[p++], seen = new Set();
    for (let i = 0; i < n; i++, p += 4) {
      const [id, type, fx, fy] = m.HEAPF64.subarray(p, p + 4), t = tags.get(id) ?? tag(id, type); seen.add(id); if (!t.mc || get(t.mc, '_initData') !== undefined) continue; // o onLoad do filme repõe a posição inicial
      const x = fx < -.5 ? NaN : Math.round(fx * S.w), y = Math.round(fy * S.h), on = !Number.isNaN(x); if (on !== t.on) set(t.mc, '_visible', t.on = on); if (fresh.delete(id)) crowd.dress(id);
      if (on && x !== t.x) set(t.mc, '_x', t.x = x); if (on && y !== t.y) set(t.mc, '_y', t.y = y);
    }
    for (const t of [...tags.values()]) if (!seen.has(t.id)) drop(t);
  }
  // O que chega entre conectar e a tela abrir (guilda, grupo, eventos) espera e é entregue, na ordem, logo depois.
  const early = [], WAIT = new Set([11, 12, 16, 20, 21, 22, 23, 24]), late = () => { for (const d of early.splice(0)) packet(d); };
  const utf8 = new TextDecoder(), packet = d => {
    if (WAIT.has(d[0]) && (!info || early.length)) return void early.push(d);
    const v = new DataView(d.buffer, d.byteOffset), id = v.getUint32(1, true); if (d[0] === 9) { const ids = Array.from({ length: 16 }, (_, i) => i < 8 ? v.getUint16(5 + i * 2, true) : v.getUint8(13 + i)); cli.dress(id, ids); if (d.length > 35) cli.mount(id, [0, 1, 2].map(i => v.getUint16(29 + i * 2, true)).concat(d[35], d.length > 39 ? [v.getUint16(36, true), v.getUint16(38, true), v.getUint16(40, true)] : []), ids, d[42]); return; } if (d[0] === 10) return bag.answer(d[5], d[6], d[7], d[8]);
    if (d[0] === 14) { const t = tags.get(v.getUint32(5, true)); if (t?.kind === 2) { t.hp = d[14]; if (t.mc) call(get(t.mc, 'setHp'), t.mc, t.hp); } return; } if (d[0] === 15) return;
    if (d[0] === 19) { if (id === m._poc_stat(15)) spells.used(v.getUint16(5, true)); return; } if (d[0] === 18) return drops.remove(id, d[5]); const text = utf8.decode(d.subarray(5)); if (d[0] === 17) return void drops.add(id, JSON.parse(text)); if (d[0] === 11) return bag.refresh(JSON.parse(text)); if (d[0] === 12) return info && store.show(JSON.parse(text), info); if (d[0] === 13) { mall?.say(text); coffer?.say(text); return system(text); } if (d[0] === 22) return info && void cli.ontravel?.(JSON.parse(text)); if (d[0] === 23) return info && scenery(info.map, JSON.parse(text)); if (d[0] === 24) { const o = JSON.parse(text); if (o.k === 'odds') return info && bag.odds(o); if (o.k === 'peck') return m._poc_peck(o.id, o.to, o.area); if (o.k === 'mood') return void (mood = o.s); if (o.k === 'muhit') return m._poc_muhit(o.id, 2 + o.slot, o.to); return info && (news.some(w => w.packet(o)) || marks?.packet(o) || grove?.packet(o) || glow(o) || altar?.packet(o) || mines?.packet(o) || relic?.packet(o) || herd?.packet(o) || diary?.packet(o) || robot?.packet(o) || stable?.packet(o) || raid?.packet(o) || wolf?.packet(o) || arca?.packet(o) || maze?.packet(o) || passport?.packet(o) || square?.packet(o) || james?.packet(o) || pack?.packet(o) || pals?.packet(o) || stalls?.packet(o) || vaults?.packet(o) || quests?.packet(o) || goblin?.packet(o) || anvil?.packet(o) || crowd?.packet(o) || halls?.packet(o) || mall?.packet(o) || faction?.packet(o) || castle?.packet(o) || arenas?.packet(o)); } if (d[0] === 21) return info && sheet.refresh(JSON.parse(text)); if (d[0] === 20) { const s = JSON.parse(text); return info && spells.show(s.skills, s.spells); } if (d[0] === 16) return info && vitals(JSON.parse(text));
    if (d[0] === 8) { names.set(id, text); const t = tags.get(id); if (t?.mc) call(get(t.mc, 'setPlayerName'), t.mc, lift({ name: plain(text), storeName: plain(text) })); crowd?.dress(id); }
    if (d[0] === 7 && info) { send('chat', 'AddChatInfo', { type: NORMAL, name: names.get(id) ?? '', msg: text.replace(/&/g, '&amp;') }); // a tela já troca < e >
      const t = tags.get(id); if (t?.mc) call(get(t.mc, 'setMessage'), t.mc, lift({ msg: text, time: BALLOON })); }
  };
  const social = o => withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => m._poc_send(p, n));
  const say = ({ wisper, text, type }) => {
    text = String(text ?? '').trim(); if (!text) return; const mark = { 1: '', 5: '~', 6: '@', 7: '@@', 9: '$' }[Number(type)]; if (wisper) return social({ k: 'whisper', name: String(wisper).slice(0, 10), t: text }); if (mark === undefined) return; if (mark && !/^[~@\]$]/.test(text)) text = mark + text;
    withBytes(new TextEncoder().encode(text), (p, n) => m._poc_say(p, n));
  };

  // No cliente quem ouve as teclas das janelas é o main.exe, não a tela.
  const openWindow = (key, label) => { if (key === 'I') bag.toggle(); else if (key === 'X') mall.toggle(); else if (key === 'C') sheet.toggle(); else if (key === 'M') { store.close(); trip.toggle(); } else if (key === 'CTRL+T') arenas.toggle(); else if (key === 'Y') herd.toggle(); else if (key === 'T') diary.toggle(); else if (key === 'F') pals.toggle(); else if (key === 'L') passport.toggle(); else if (key === 'J') coffer.toggle(); else if (key === 'F1') board1.toggle(); else if (key === 'H') hunts.toggleBoard(); else if (key === 'End') hunts.toggle(); else if (key === 'O') choices.toggle(); else if (key === 'P') stalls.toggle(); else if (key === 'K') stalls.gremory(); else if (key === 'G') crowd.toggleGuild(); else if (key === 'D') crowd.toggleCommand(); else if (key === 'B') faction.toggle(); else if (key === 'ESC' && (news.some(w => w.close()) || passport.close() || mall.close() || choices.close() || pals.close() || stalls.close() || bag.mend(false) || vaults.close() || quests.close() || goblin.close() || anvil.close() || plume.close() || altar.close() || stable.close() || james.close() || herd.close() || diary.close() || robot.close() || halls.close() || faction.close() || castle.close())); else if (key === 'ESC' && crowd.close()); else if (key === 'ESC' && arenas.open) arenas.toggle(false); else if (key === 'ESC' && trip.open) trip.toggle(false); else if (key === 'ESC' && sheet.open) sheet.toggle(false); else if (key === 'ESC' && bag.open) { store.close(); bag.toggle(false); } else if (key === 'ESC') menuEsc.toggle(true); else system(`${label}: esta janela ainda não existe na versão web.`); };
  const KEYS = new Map(Object.values(MENU).flatMap(o => o.subMenu ?? [o]).filter(o => o.keyCode).map(o => [o.keyCode, o]));
  let menuEsc, reward, gambler, board1, hunts, coffer, resale, autos, cups, minis, news = []; let passport, mines, relic, raid, wolf, arca, maze, square, james, mall, air, mood = '', castle, faction, halls, robot, diary, herd, stable, ridden = [-1, -1], plume, marks, pack, grove, pals, choices, stalls, vaults, quests, goblin, anvil, altar, crowd, arenas, trip, sheet, bag, store, keys, drops, spells, bar = null, board = null; const external = (key, cmd, arg, ...rest) => {
    if (drops?.external(key, cmd, arg) || (cmd === 'registItemHotKey' || cmd === 'useItemHotKey' || cmd === 'onItemTooltip' || cmd === 'offItemTooltip') && keys?.external(key, cmd, get(arg, 'slot'))) return;
    if (spells?.external(key, cmd, arg)) return;
    if (news.some(w => w.external(key, cmd, arg, ...rest))) return;
    if (marks?.external(key, cmd, arg)) return;
    if (grove?.external(key, cmd, arg, ...rest)) return;
    if (pack?.external(key, cmd, arg, ...rest)) return;
    if (pals?.external(key, cmd, arg, ...rest)) return;
    if (choices?.external(key, cmd, arg)) return;
    if (stalls?.external(key, cmd, arg, ...rest)) return;
    if (relic?.external(key, cmd, arg, ...rest)) return; if (passport?.external(key, cmd, arg, ...rest)) return; if (vaults?.external(key, cmd, arg, ...rest)) return;
    if (quests?.external(key, cmd, arg, ...rest)) return;
    if (goblin?.external(key, cmd, arg, ...rest)) return; if (anvil?.external(key, cmd, arg, ...rest)) return; if (altar?.external(key, cmd, arg, ...rest)) return; if (stable?.external(key, cmd, arg, ...rest)) return; if (raid?.external(key, cmd, arg, ...rest) || wolf?.external(key, cmd, arg, ...rest) || arca?.external(key, cmd, arg, ...rest) || maze?.external(key, cmd, arg, ...rest) || square?.external(key, cmd, arg, ...rest) || james?.external(key, cmd, arg, ...rest)) return; if (herd?.external(key, cmd, arg, ...rest)) return; if (diary?.external(key, cmd, arg, ...rest)) return; if (robot?.external(key, cmd, arg, ...rest)) return; if (key === 'main' && cmd === 'ride') { remount(); return; } if (plume?.external(key, cmd, arg, ...rest)) return;
    if (halls?.external(key, cmd, arg, ...rest)) return; if (faction?.external(key, cmd, arg)) return; if (castle?.external(key, cmd, arg)) return; if (crowd?.external(key, cmd, arg, ...rest)) return;
    if (arenas?.external(key, cmd, arg, ...rest)) return;
    if (trip?.external(key, cmd, arg, ...rest)) return;
    if (sheet?.external(key, cmd, arg, ...rest)) return;
    if (store?.external(key, cmd, arg, ...rest)) return;
    if (bag?.external(key, cmd, arg, ...rest)) return;
    const at = k => get(arg, k);
    if (cmd === 'onLoad') { mc[key] = typeof arg === 'string' ? path(arg, vm.root) : arg; if (key === 'UIFrame') send('UIFrame', 'LoadFrameFiles', FRAMES); }
    else if (key === 'UIFrame' && cmd === 'onFileLoad') ready();
    else if (key === 'hudPlayerName' && cmd === 'addMC') { const t = tags.get(at('key')); if (t) { t.mc = at('mc'); fresh.add(t.id); } }
    else if (key === 'hudMap' && cmd === 'baseMovie') { mc.hero = at('hero'); mc.map = at('map'); }
    else if (key === 'hudMap' && cmd === 'showMap') { S.map = !!arg && !!info; send('hudMap', 'setShowMap', S.map); }
    else if (key === 'chat' && cmd === 'onFocuseText') send('chat', at('focused') ? 'OpenEditText' : 'CloseEditText');
    else if (key === 'chat' && cmd === 'onEnterText') say({ wisper: at('wisper'), text: at('text'), type: at('type') });
    else if (key === 'main' && cmd === 'onHotKey') openWindow(at('key'), at('label'));
  };
  const S = new Stage({ canvas, fetchMovie: f => open(f + '.ozg'), fetchImage, fetchPicture, external });
  vm.root.isClient = true; await S.load('base.swf', S.root, null); let last = 0; const pump = setInterval(() => S.advance(performance.now()), 20); // as telas carregam mesmo fora do jogo
  try { await Promise.race([done, new Promise((_, no) => { last = setTimeout(no, 30000, new Error('O HUD não respondeu.')); })]); } finally { clearInterval(pump); clearTimeout(last); }

  // As perguntas ficam por cima das janelas abertas depois: o arquivo Popups sai do fundo da pilha e vai para a frente.
  { const n = [...S.live].find(c => c.o === mc.popup)?.parent, from = n?.parent; if (from && from !== S.root) { from.kids.delete(n.depth); from.list = null; n.parent = S.root; n.depth = 1200; S.root.put(n); } }

  send('main', 'InitMenuInfo', MENU); send('main.mcExpBar', 'InitExpText', { titleText: '' }); send('main', 'setStamina', { show: false, rate: 0 }); send('main', 'setQuestAlarm', false);
  S.left = () => send('chat', 'CloseEditText'); // clique fora do campo: sem isto a tela segue achando que se digita, e o Enter fica trocado
  send('chat', 'InitData', CHAT); send('hudMap', 'InitData', MAP); send('topmenu', 'useSubMenu', 0);
  send('topmenu', 'InitTooltipText', { MacroStop: 'Parar o MU Helper (Home)', MacroStart: 'Ligar o MU Helper (Home)', AutomaticMacroStop: 'Parar o Helper Plus', AutomaticMacroStart: 'Ligar o Helper Plus', MacroRecord: 'Registro de caça (End)', MacroOption: 'Opções do MU Helper (Z)', MacroGauge: '', DisabledAutomaticMacroStart: 'Helper Plus indisponível' });
  // Sem montaria, os dois botões dela somem: 0x009DA6C0 e 0x009DA900.
  send('main.mcRide', 'setRideInfo', { PetType: 0, ButtonType: 'non', isRide: false, isDisable: false }); send('main.mcGiantRide', 'setRideInfo', { bVisible: false, bDisabled: false, ButtonType: 'none' });
  // Placar, sala de PC e tempo de jogo vêm com valores de exemplo do arquivo: ficam escondidos.
  send('alarmframe', 'SetRankingScoreVisible', false); send('alarmframe', 'setPCRoomInfo', { enable: false }); send('alarmframe', 'setPlayTimeInfo', { enable: false });

  // Botão da montaria, ao lado da barra: 0x009DA6C0. 'main' é o Guardião, 'sub' a montaria comum e 'out' desce. Vale para a última usada.
  // Botão de montar: a cada clique passa ao seguinte, na ordem do cliente (0x00E13560): Guardião, montaria comum, MUUN da casa 0, MUUN da casa 1 e a pé.
  const saddle = () => {
    const all = Object.entries(bag?.bag ?? {}), pick = (i, f) => { const l = all.filter(([, it]) => f(it)), it = l.find(([, it]) => it.on) ?? l.find(([k]) => +k === ridden[i]) ?? l[0]; ridden[i] = it ? +it[0] : -1; return it && { p: +it[0], on: !!it[1].on }; };
    const l = [pick(0, it => it.kb === 79), pick(1, it => RIDES.includes(it.id)), ...[0, 1].map(m => herd?.list[m]?.kind === 4 ? { m, on: herd.ride === m } : null)], now = [2, 3, 0, 1].find(i => l[i]?.on) ?? -1, show = now < 0 ? l.findIndex(Boolean) : now; send('main.mcRide', 'setRideInfo', { PetType: 0, ButtonType: show < 0 ? 'non' : show ? 'sub' : 'main', isRide: now >= 0, isDisable: false }); return [l, now];
  };
  const remount = () => { const [l, now] = saddle(), next = l.findIndex((o, i) => o && i > now); if (next >= 2) return herd.mount(l[next].m); if (now >= 2) herd.mount(-1); for (const i of [0, 1]) if (l[i] && l[i].on !== (i === next)) use(l[i].p); };
  // Bebe ou usa um item da mochila. Quem decide o efeito é o servidor.
  const use = p => { const it = bag.bag[p]; if (!it) return; withBytes(new Uint8Array([12, p]), (q, n) => m._poc_send(q, n)); const g = groupOf(it.id); if (g > 2 && g < 8) drops.play(it.id === 14 * 512 ? 'pEatApple' : 'pDrink'); };
  drops = loot({ cli, S, send, cls: () => info?.who.cls ?? 1 });
  bag = await inventory({ cli, S, system, play: n => drops.play(n), popup: () => mc.popup, artifact: () => relic?.toggle(), stall: () => stalls.mine(), store: () => stalls?.sink() ?? relic?.sink() ?? vaults?.sink() ?? goblin?.sink() ?? anvil?.sink() ?? altar?.sink() ?? stable?.sink() ?? herd?.sink() ?? store, use, infuse: (a, p) => (isWing5(bag.bag[p]) ? plume : altar)?.insert(a, p), inspect: p => (isWing5(bag.bag[p]) ? plume : altar)?.view(p).catch(e => { console.error(e); system('A tela não abriu.'); }), changed: () => { saddle(); altar?.changed(); stable?.changed(); plume?.changed(); keys?.update(); goblin?.changed(); anvil?.changed(); pack?.changed(); } });
  keys = hotkeys({ S, cli, bag, use, system, page: () => bar ??= path('mcItemHotKey', mc.main) });
  spells = skills({ S, cli, system, page: () => board ??= path('mcSkillHotKey', mc.main) }); loadEffects(cli).catch(() => {});
  store = await shop({ cli, S, system, bag, popup: () => mc.popup, rebuy: () => resale.toggle() });
  hunts = hunting({ cli, S, system }); coffer = bank({ cli, system, info: () => info }); resale = rebuy({ cli, S, system, popup: () => mc.popup }); autos = helperplus({ cli, S, system, hud: send }); cups = cupsUi({ cli, S, system }); minis = minigames({ cli, S, system, bag, popup: () => mc.popup, hud: send, play: drops.play }); news = [menuEsc = systemMenu({ cli, S, system, choices: () => choices }), reward = soulReward({ cli, S, system, popup: () => mc.popup }), gambler = mossShop({ cli, S, system, bag }), hunts, coffer, resale, autos, cups, minis, ranks({ cli, S }), board1 = panel({ cli, system, bank: () => coffer, name: () => info?.who.name ?? names.get(m._poc_stat(15)) ?? '' })];
  passport = seasonPass({ cli, S, system, bag, mall: () => mall.toggle() }); marks = buffBar({ S, send }); grove = trees({ cli, S, system, popup: () => mc.popup, info: () => info, titleOf }); pack = cards({ cli, S, system, bag, info: () => info }); sheet = await character({ cli, S, system, branches: n => n === 5 ? pack.toggle() : grove.toggle(n), changed: d => { Object.assign(info.who, d.who); info.status.points = d.points; } }); trip = await travel({ cli, S, system, level: () => ({ lv: total(info.who), zen: bag.zen }) }); arenas = await arena({ cli, S, bag, system, hud: send, play: drops.play }); halls = rooms({ cli, S, system }); mall = cashshop({ cli, system, info: () => info }); faction = gens({ cli, S, system, popup: () => mc.popup }); air = tunes({ cli, map: () => info?.map?.map, mood: () => castle.now?.on ? 'cerco' : halls.match?.play ? 'jogo' : mood }); castle = siege({ cli, S, system, clock: o => arenas.packet(o), diary: () => diary }); crowd = await people({ cli, S, system, hud: send, play: drops.play, popup: () => mc.popup, notes: () => mc.hudNotice, tag: id => tags.get(id), me: () => m._poc_stat(15), names, map: () => info?.map, visit: name => stalls.visit(name) }); goblin = await chaos({ cli, S, system, bag, play: drops.play, popup: () => mc.popup }); anvil = forge({ cli, S, system, bag, play: drops.play, popup: () => mc.popup }); herd = muuns({ cli, S, system, bag, popup: () => mc.popup, store: () => store, changed: () => saddle() }); diary = journal({ cli, S, system, bag, popup: () => mc.popup, info: () => info, arenas: () => arenas.toggle(true) }); robot = helper({ cli, S, send, system, bag, magic: () => spells.list, info: () => info, record: () => hunts.toggle() }); raid = raidUi({ cli, S, system }); arca = arcaUi({ S, system }); maze = labyrinthUi({ cli, S, system, bag }); square = tormentedUi({ cli, S, system }); wolf = wolfUi({ cli, S, system, popup: () => mc.popup, classes: () => info?.classes ?? [] }); james = ruudShop({ cli, S, system, bag, popup: () => mc.popup }); mines = miner({ cli, S, system, bag, popup: () => mc.popup }); stable = tamer({ cli, S, system, bag, play: drops.play, popup: () => mc.popup }); altar = elemental({ cli, S, system, bag, play: drops.play, popup: () => mc.popup }); relic = relics({ cli, S, system, bag }); plume = wing5({ cli, S, system, bag, popup: () => mc.popup, busy: () => !!(goblin?.sink() ?? anvil?.sink() ?? altar?.sink() ?? stable?.sink() ?? vaults?.sink() ?? stalls?.sink()) }); quests = await quest({ cli, S, system, bag, popup: () => mc.popup, evolved: evo => { info.who.evo = evo; sheet.evolved(info.who); api.evolve?.(info.who); system(`Você evoluiu para ${titleOf(info.who)}!`); } }); vaults = await storage({ cli, S, system, bag, play: n => drops.play(n), me: () => info?.who.name }); pals = await friends({ cli, S, system, popup: () => mc.popup, invite: name => { const id = [...names].find(([, n]) => n === name)?.[0]; if (id === undefined) system(`${name} não está por perto.`); else social({ k: 'party', id }); } }); choices = options({ S, system }); prefs.on(o => m._poc_options((o.isAutoAttack ? 1 : 0) | (o.isPlayerInfo ? 2 : 0) | (o.isMonsterInfo ? 4 : 0))); stalls = await market({ cli, S, system, bag, popup: () => mc.popup, whisper: name => send('chat', 'SetWhisper', name), letter: name => pals.write(name) }); const pump2 = setInterval(() => S.advance(performance.now()), 20); try { await Promise.race([bag.start().then(store.start).then(sheet.start).then(trip.start).then(arenas.start).then(crowd.start), new Promise((_, no) => { last = setTimeout(no, 30000, new Error('O inventário não respondeu.')); })]); } finally { clearInterval(pump2); clearTimeout(last); }

  let where = '', turn = NaN, safe = -1;
  // Nome, mapa pequeno e marcas do mapa atual. Nem todo mapa tem imagem no cliente.
  function scenery(map, scene) {
    Object.assign(info, { map, scene }); send('topmenu', 'setMapName', map.name); where = ''; turn = NaN; safe = -1; send('hudMap', 'ClearWorldMap');
    if (map.file) { send('hudMap', 'LoadWorldMap', { fileName: map.file }); for (const k of scene.marks) send('hudMap', 'addUnit', { ...k, x: k.x * 2, y: (256 - k.y) * 2 }); } // 0x009D402C
  }
  const api = {
    S, send, mc, G, vm, open: openWindow, get passport() { return passport; }, get hunts() { return hunts; }, get coffer() { return coffer; }, get board1() { return board1; }, get menuEsc() { return menuEsc; }, get reward() { return reward; }, get gambler() { return gambler; }, get resale() { return resale; }, get autos() { return autos; }, get cups() { return cups; }, get minis() { return minis; }, get relic() { return relic; }, get mines() { return mines; }, get halls() { return halls; }, get mall() { return mall; }, get faction() { return faction; }, get castle() { return castle; }, get air() { return air; }, tagOf: id => tags.get(id), bag, marks, grove, store, sheet, trip, arenas, crowd, goblin, anvil, altar, stable, raid, wolf, arca, maze, square, james, herd, diary, robot, mount: () => { remount(); }, plume, quests, vaults, pals, stalls, choices, npc, scenery, pack, get map() { return info?.map; }, talk: id => withBytes(new Uint8Array([5, id & 255, id >> 8 & 255, id >> 16 & 255, id >>> 24]), (p, n) => m._poc_send(p, n)), pick(i) { withBytes(new Uint8Array([10, i & 255, i >> 8 & 255, i >> 16 & 255, i >>> 24]), (p, n) => m._poc_send(p, n)); }, keys, drops, spells, hotkey(code) { const rite = [65, 83, 68, 70].indexOf(code); if (rite >= 0 && halls.use(rite)) return; if (code === 90) return robot.toggle(); if (code === 9 && maze.tab()) return; if (code === 36) return robot.play(); if (spells.press(code) || keys.press(code)) return; if (code === 32) { const i = m._poc_loot_near(300); if (i) this.pick(i); return; } const o = KEYS.get(code); if (o) openWindow(o.key, o.label); }, packet, system, get on() { return !!info; },
    // data: resposta de "enter" do servidor.
    show(data) {
      setTimeout(late, 0); info = { ...data, map: data.where }; trip.show(data.warps); bag.show(data); sheet.show(data); pals.show(data.who.name); diary.show(); robot.show(); keys.show(data.keys);
      send('UIFrame', 'changeScene', G.enum.GameScene.Main);
      spells.show(data.skills, data.spells); gauges(data.status);
      scenery(data.where, data.scene); mines.load();
    },
    hide() { early.length = 0; if (!info) return; store.close(false); for (const w of news) w.hide(); passport.hide(); trip.hide(); arenas.hide(); halls.hide(); mall.hide(); faction.hide(); castle.hide(); air.quiet(); mood = ''; crowd.hide(); goblin.hide(); anvil.hide(); altar.hide(); relic?.hide(); mines?.hide(); stable.hide(); raid.hide(); wolf.hide(); arca.hide(); maze.hide(); square.hide(); james.hide(); herd.hide(); diary.hide(); robot.hide(); plume.hide(); quests.hide(); vaults.hide(); pals.hide(); stalls.hide(); choices.hide(); grove.hide(); pack.hide(); fresh.clear(); sheet.hide(); keys.hide(); spells.hide(); drops.clear(); bag.hide(); for (const t of [...tags.values()]) drop(t); names.clear(); send('chat', 'CloseEditText'); send('hudMap', 'ClearWorldMap'); info = null; S.map = false; S.focusOn(null); canvas.getContext('2d').clearRect(0, 0, canvas.width, canvas.height); },
    // Um quadro. mouse: fração da tela, ou null quando o ponteiro está no HUD ou fora da janela.
    frame(now, mouse) {
      const x = m._poc_stat(9), y = m._poc_stat(10); if (x >= 0) {
        const w = `${x | 0},${y | 0}`; if (w !== where) { where = w; send('topmenu', 'setPosition', { x: x | 0, y: y | 0 }); }
        labels((mouse && m._poc_pick(...mouse)) || m._poc_prey()); // sem nada sob o ponteiro, mostra quem está sendo atacado: escolha nossa
        drops.labels(mouse ? m._poc_loot_pick(...mouse) : 0); const zone = m._poc_stat(17); if (zone !== safe) { safe = zone; send('hudMap', 'onEnterSafeZone', !!zone); }
        if (S.map) { set(mc.map, '_x', -x * 2); set(mc.map, '_y', -(256 - y) * 2); const a = 225 - m._poc_stat(16); if (a !== turn) set(mc.hero, '_rotation', turn = a); } // 0x009D33E3 e 0x009D34FF
      }
      bag.tick(now); store.tick(now); for (const w of news) w.tick(); if (resale.open && !store.open) resale.close(); sheet.tick(); trip.tick(); arenas.tick(); halls.tick(); mall.tick(); faction.tick(); castle.tick(); air.tick(now); crowd.tick(); goblin.tick(); anvil.tick(); altar.tick(); relic?.tick(); stable.tick(); raid.tick(); wolf.tick(); arca.tick(); maze.tick(); square.tick(); passport.tick(); james.tick(); herd.tick(); diary.tick(); robot.tick(); plume.tick(); quests.tick(); vaults.tick(now); pals.tick(); stalls.tick(); grove.tick(); pack.tick(); S.advance(now);
    },
  }; return api;
}
