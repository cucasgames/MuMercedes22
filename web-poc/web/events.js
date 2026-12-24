// Eventos: janela de entrada (EventMapEntranceUI), relógio (TimeCounter), contagem (EventMapRoundCount) e os avisos do centro da tela (hudNotice), as telas GFx originais.
// Quem decide tudo é o servidor: a mensagem 24 traz um assunto em k. Chamadas no main.exe: textos 0x00854C47, dados 0x00855E17, avisos 0x009DD9FF. A tela EventMapProgressInfo existe nos arquivos, mas este main.exe nunca a cria.
import { call, get, lift, path } from './avm1.js';
import { loadEffects } from './skills.js';
const ALIGN = { door: 0, clock: 9, count: 0 }, IDS = { door: 'mcEventMapEntranceUI', clock: 'g_mcTimeCounter', count: 'g_mcRoundCount' }, GOLD = '#ffc832', RED = '#FF3319', WHITE = '#FFFFFF', GREEN = '#32e286'; // alinhamento 0x00813228, 0x0081250E e 0x00813A6F; cores 0x009DDE02
const FILES = { door: 'EventMapEntranceUI', clock: 'TimeCounter', count: 'EventMapRoundCount' }, OTHER = ['Doppelganger', 'Illusion Temple', 'Labirinto', 'Chefe em grupo'];
const NAMES = ['Chaos Castle', 'Blood Castle', 'Devil Square', OTHER[0], OTHER[1], 'Fortaleza Imperial', OTHER[2], OTHER[3]], HERE = [0, 1, 2, 3, 4, 5, 7];
const TEXT = { GroupBossTitleText: 'Chefes possíveis', GroupBossDesc: 'Illusion of Kundun<br>Medusa<br>Selupan<br>Nix<br>God of Darkness', TitleText: 'Eventos', TabBtnText0: 'Mapas de evento', TabBtnText1: 'Chefes', TabBtnText2: 'Guerras', EntranceTimeBtnText: 'Horários', SelectFloorTitleText: '', RequireItemText: 'Item exigido', RewardItemText: 'Prêmios', MonsterAttText: '', EnterBtnText: 'Entrar', ...Object.fromEntries(NAMES.map((n, i) => ['EventMapBtnText' + i, n])) };
const ABOUT = {
  0: 'Vença todos os guardas e seja a última pessoa de pé. O chão desaba conforme restam menos, e os guardas podem explodir ao cair.',
  1: 'Elimine os monstros, destrua o portão e a estátua de cristal e devolva a arma divina ao Arcanjo antes que o tempo acabe.',
  2: 'Some pontos vencendo o maior número de monstros. Os chefes chegam nos últimos minutos.',
  3: 'De um a quatro grupos defendem cada um o seu caminho. Se três monstros chegarem ao portal, o grupo sai. Quem resistir abre os baús e disputa o último com os outros.',
  4: 'Duas equipes de cinco disputam dez pedras. Tire a relíquia da pedra amaldiçoada, leve até uma pedra livre e segure por dez segundos para ocupá-la.',
  5: 'Uma instância só sua: vença os monstros de cada zona, derrube os portões e siga pelo portal. O caminho muda a cada entrada.',
  7: 'Dois chefes sorteados e cinco minutos para vencê-los. Quem causar 1 milhão de dano ganha prêmio; maior dano e último golpe ganham mais. Exige a 4ª evolução.',
};
const clockText = ms => { const m = Math.max(1, Math.ceil(ms / 60000)); return m >= 60 ? `${Math.floor(m / 60)} h ${m % 60} min` : `${m} min`; }, number = n => n.toLocaleString('pt-BR');

export async function arena({ cli, S, bag, system, hud, play }) {
  const win = {}, frame = {}, born = {}, wake = {}, icons = []; let list = [], at = 1, open = false, size = '', timer = null, asked = 0, last = '';
  for (const [i, k] of Object.keys(IDS).entries()) { win[k] = S.blank(S.root, 'evento-' + k, 940 + i); born[k] = new Promise(r => { wake[k] = r; }); }
  const send = (k, f, ...a) => call(get(frame[k].o, f), frame[k].o, ...a.map(lift)), ask = n => { asked = performance.now(); cli.withBytes(new Uint8Array([20, n]), (p, l) => cli.m._poc_send(p, l)); };
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; for (const w of Object.keys(IDS)) { send(w, 'SetScale', S.h < 768 ? 83 : 100); send(w, 'SetWindowSize', S.w, S.h); } }
  const live = (...names) => { let o = frame.door.o; for (const n of names) o = o && get(o, n); return [...S.live].find(c => c.o === o); };
  function pictures(e) { for (const i of icons.splice(0)) i.node.drop(); const put = (it, ...where) => { const c = it && live('mcEventInfo', ...where); if (c) icons.push(bag.make(c, 'item', 50, { ...it, stack: 0 }, [2, 2, 36, 36])); }; put(e.need, 'mcRequireItemInfo', 'icon0'); e.prizes.forEach((it, i) => put(it, 'mcRewardItemInfo', 'icon' + i)); }
  function draw() {
    const e = list.find(e => e.ev === at); if (!e) return; const [a, b] = e.levels[Math.max(0, e.level)], range = b ? `${a} a ${b}` : `${a} ou mais`, wait = e.off ? 'Desligado no momento' : e.left === null ? 'Aberto a qualquer hora' : e.open ? `Entrada aberta: começa em ${clockText(e.left)}` : `A entrada abre em ${clockText(e.left - e.before * 60000)}`;
    send('door', 'SetEventMainTitleAndDescTexts', e.level >= 0 && e.levels.length > 1 ? `${e.name} ${e.level + 1}` : e.name, `${ABOUT[at]}<br><br>Nível: ${range}${e.cost ? `<br>Entrada: ${number(e.cost)} de zen` : ''}`);
    send('door', 'SetEventNoticeEnterRemainTimeText', wait); send('door', 'SetEventNoticeEnterCountText', `Entradas hoje: ${e.used} de ${e.limit}`);
    send('door', 'SetRewardItemList', Object.fromEntries([0, 1, 2, 3].map(i => ['lbDesc' + i, e.prizes[i]?.name ?? '']))); send('door', 'SetVisibleMonsterElem', false); send('door', 'SetEnableBtnEnter', e.level < 0 || !e.open || e.used >= e.limit);
  }
  function pick(i) { if (!HERE.includes(i)) return system(`${NAMES[i]}: este evento ainda não existe na versão web.`); at = i; send('door', 'SetEvent', i); draw(); const e = list.find(e => e.ev === i); if (e) pictures(e); }
  function toggle(on = !open) { if (on === open) return; open = on; if (on) { size = ''; fit(); ask(255); } else for (const i of icons.splice(0)) i.node.drop(); win.door.o._visible = on; send('door', 'SetVisible', on); S.move(...S.mouse); }
  const plain = t => String(t).replace(/[<>&]/g, ''), notice = (t, color = GOLD) => hud('hudNotice', 'addText', `<font color='${color}'>${plain(t)}</font><br>`), aim = l => { hud('hudNotice', 'clearEventMapText'); for (const t of l) hud('hudNotice', 'addEventMapText', `<font size='16' color='${GREEN}'>${plain(t)}</font><br>`); };
  function over() { timer = null; last = ''; send('clock', 'CloseTimeCounter'); win.clock.o._visible = false; send('count', 'ClearAnimation'); aim([]); }
  function packet(d) {
    if (d.k === 'list') { list = d.l; if (d.open !== undefined) { at = d.open; toggle(true); } if (open) { send('door', 'SetEventEntraceData', NAMES.map((_, i) => ({ TabType: 0, EventIndex: i, IsActive: true }))); send('door', 'SetCurrentTab', 0); send('door', 'SetButtonAlarmVisibleFalseAll'); const t = {}; for (const e of list) if (e.ev === 7) t.GroupBossTitleText2 = 'Todo dia às ' + e.times.join(' e '); else if (e.ev < 5) { const l = e.times; t['EntranceTitleText_' + e.ev] = 'Horários: ' + e.name; t['EntranceDesc0_' + e.ev] = Array.from({ length: Math.ceil(l.length / 4) }, (_, i) => l.slice(i * 4, i * 4 + 4).join('   ')).join('\n'); t['EntranceDesc1_' + e.ev] = ''; } send('door', 'StoreTexts', { ...TEXT, ...t }); pick(at); } return; }
    if (d.k === 'break') { if (d.what) loadEffects(cli).then(() => cli.m.estouro(d.what, d.x * 100 + 50, d.y * 100 + 50, (d.dir - 1) * 45)); return play(d.s ?? 'eHitGate2'); } if (d.k === 'sling') { cli.m._poc_gesture(d.id, 1, 6.25, d.x, d.y); loadEffects(cli).then(() => cli.m.pedra(d.t, d.x * 100 + 50, d.y * 100 + 50, d.tx * 100 + 50, d.ty * 100 + 50)); return play('battlecastle/oSWFire'); } if (d.k === 'bridge') { cli.m._world_bridge(1); return play('eDownGate'); }
    if (d.k === 'areas') return void d.l.forEach(a => { cli.m._world_area(...a); if (a[4] === 8 && !a[5]) cli.m._world_bridge(0); }); if (d.k === 'over') return over();
    if (d.k === 'timer') { toggle(false); timer = performance.now() + d.ms; send('clock', 'CloseTimeCounter'); win.clock.o._visible = true; return send('clock', 'StartTimer', { strTitle: d.title, durationTime: d.ms, isIncrease: false }); }
    if (d.k === 'count') { win.count.o._visible = true; send('count', 'SetVisible', true); notice(`${d.title} ${d.n} segundos`, RED); return; }
    if (d.k === 'info') { notice(d.text); return system(d.text); }
    if (d.k === 'goal') { if (!d.text) { last = ''; return aim([]); } const l = d.list ? d.list.map(([n, s], i) => `${i + 1}. ${n} ${number(s)}`) : [d.now === null || d.now === undefined ? d.text : d.of ? `${d.text} ${d.now}/${d.of}` : `${d.text}: ${d.now}`], t = l.join(); if (t !== last) { last = t; aim(l); } return; }
    if (d.k === 'result') { system(`—— ${d.title} ——`); d.lines.forEach(l => system(l)); notice(`${d.title}: ${d.lines[0]}`, /fracas|não completou/i.test(d.lines[0]) ? RED : GOLD); }
  }
  let beat = -1;
  return {
    toggle, packet, get open() { return open; }, get frames() { return frame; }, get list() { return list; }, get last() { return last; },
    async start() {
      for (const k of Object.keys(IDS)) { await S.load(FILES[k], win[k], null); await born[k]; const o = path(IDS[k], win[k].o); if (!o) throw new Error('tela sem ' + IDS[k]); frame[k] = [...S.live].find(c => c.o === o); S.root.o[IDS[k]] = o; win[k].o._visible = false; }
      send('door', 'StoreTexts', TEXT); send('door', 'SetItemEmptyIconVisibleAll', false); for (const k of Object.keys(ALIGN)) send(k, 'SetAlign', ALIGN[k]); send('door', 'SetVisible', false);
    },
    external(name, ...a) {
      if (name === 'UIInit') { const k = Object.keys(IDS).find(k => IDS[k] === a[0]); if (!k) return false; wake[k](); return true; } if (name === 'onTimeCounterEnd') return true; if (!open) return false;
      if (name === 'onClickBtnSetEvent') { pick(Number(a[0])); return true; } if (name === 'onTabChange') { if (a[0]) system('Esta aba ainda não existe na versão web.'); return true; } if (name === 'onClickEventMapEnterBtn') { ask(at); return true; }
      if (name === 'onVisibleEnterTime' || name === 'SetItemSlotInfo' || name === 'onChangeFloor' || name.startsWith('OnMonsterAtt')) return true; if (name === 'CloseWindow' && S.inside(win.door, win.door.world(), ...S.mouse)) { toggle(false); return true; } return false;
    },
    hide() { toggle(false); over(); },
    tick() { if (open || timer) fit(); if (open && performance.now() - asked > 20000) ask(255); if (timer) { const n = Math.ceil((timer - performance.now()) / 1000); if (n !== beat && n > 0 && n <= 10) { beat = n; win.count.o._visible = true; send('count', 'SetVisible', true); send('count', 'AddCountAnimation', n); } if (n <= -1) timer = null; } },
  };
}
