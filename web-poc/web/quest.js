// Missões de evolução: a tela GFx original NpcJobChangeQuest. A conversa vem do servidor, uma fala por vez; aqui ficam o desenho e os botões.
import { call, get, lift, path } from './avm1.js';
import { describe } from './inventory.js';
const ID = 'g_mcNpcJobChangeQuest', FILE = 'NpcJobChangeQuest', ALIGN = 9, NONE = -1, ZEN = 0, MOB = 1, ITEM = 2, PIECES = 3, CELL = 26, OK = '#FFFFFF', LACK = '#FF3319'; // QUEST_TYPE_* do MUDefines
const plain = s => String(s).replace(/&/g, '&amp;').replace(/</g, '&lt;').replace(/;/g, ',');

export async function quest({ cli, S, system, bag, popup, evolved }) {
  const win = S.blank(S.root, 'missao', 985); let wake; const born = new Promise(r => { wake = r; });
  let frame = null, loading = null, data = null, open = false, size = '', icons = [], goods = null, tip = null, asked = 0;
  const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift)), ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), at = name => { const o = path(name, frame.o); return [...S.live].find(c => c.o === o); };
  // A tela só é buscada na primeira conversa.
  const load = () => loading ??= (async () => {
    await S.load(FILE, win, null); await born; const o = path(ID, win.o); if (!o) throw new Error('tela sem ' + ID); frame = [...S.live].find(c => c.o === o); S.root.o[ID] = o; win.o._visible = false; send('SetAlign', ALIGN); send('SetVisible', false); send('InitText', 'Zen', 'Concluir'); goods = S.blank(at('mcJobChangeQuest'), 'itens', 5000); goods.o.hitTestDisable = true;
  })().catch(e => { loading = null; throw e; });
  const fit = () => { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); if (data) place(); };
  function show(on) { if (open === on) return; open = on; if (on) { size = ''; } win.o._visible = on; send('SetVisible', on); if (on) fit(); else wipe(); S.move(...S.mouse); }
  const hint = e => { if (tip === e) return; tip = e; bag.tip(e ? describe(e.it, bag.who, bag.classes) : null, e?.r, goods); }, wipe = () => { hint(null); for (const e of icons) e.node.drop(); icons = []; };
  // Cada item no meio da casa dele, inteiro.
  function place() {
    wipe(); const l = (data?.jobs ?? []).filter(j => j.it), many = l.length > 1; l.slice(0, 3).forEach((j, i) => {
      const slot = at('mcJobChangeQuest.' + (many ? 'mcRequireItem3Piece.isItemPiece' + (i + 1) : 'mcRequireItem.isItem')); if (!slot) return; const m = slot.world(), h = goods.world(), w = slot.o._width, t = slot.o._height, x = (m[4] - h[4]) / h[0], y = (m[5] - h[5]) / h[3], k = Math.min(1.25, (w - 6) / j.it.w / CELL, (t - 6) / j.it.h / CELL);
      const e = bag.make(goods, 'q' + i, i + 1, j.it, [0, 0, j.it.w * CELL, j.it.h * CELL]), n = e.node; n.sx = n.sy = k; n.x = x + (w - j.it.w * CELL * k) / 2; n.y = y + (t - j.it.h * CELL * k) / 2; n.fit(); icons.push(Object.assign(e, { it: j.it, r: [x, y, w, t] }));
    });
  }
  function draw() {
    const d = data, jobs = d.jobs ?? [], items = jobs.filter(j => j.it), line = j => `<font color='${j.have >= j.need ? OK : LACK}'>${plain(j.it ? j.it.name + (j.it.lv ? ' +' + j.it.lv : '') : j.name)} ${j.it && j.need === 1 ? '' : `${j.have}/${j.need}`}</font>`;
    send('SetText', d.name, d.title); send('SetQuestText', d.text); send('SetSelectBtnContent', d.options.map(o => plain(o) + ';').join('')); send('SetDisableBtn', !d.ready);
    if (d.zen) { send('SetRequireZen', d.zen.toLocaleString('en-US')); send('SetUIType', ZEN); path('mcJobChangeQuest.mcRequireZen', frame.o)._visible = true; } // com separador, Number() não reconhece e a tela esconderia
    else if (!jobs.length) send('SetUIType', NONE); else if (!items.length) { send('SetQuestMob', jobs.map(line).join(';')); send('SetUIType', MOB); }
    else if (items.length > 1) { send('SetQuestItemThreePiece', items.map(line).join(';')); send('SetUIType', PIECES); } else { send('SetQuestItem', line(items[0]) + ';'); send('SetUIType', ITEM); }
    place();
  }
  function close(tell = true) { if (!open) return false; show(false); data = null; if (tell) ask({ k: 'questbye' }); return true; }
  return {
    get open() { return open; }, get data() { return data; }, get frame() { return frame; }, get icons() { return icons; }, close, hide: () => close(false),
    packet(d) {
      if (d.k === 'evolve') { evolved(d.evo); return true; }
      if (d.k === 'pass') { const n = ++asked; call(get(popup(), 'addPopup'), popup(), lift({ type: 'YesNo', datas: { title: d.title, msg: d.text }, callbackFunName: 'answer', callbackMovie: { answer: r => { if (n === asked && get(r, 'result') === 'Yes') ask({ k: 'pass' }); } } })); return true; }
      if (d.k !== 'quest') return false; if (!d.text) { close(false); return true; } data = d; load().then(() => { if (data !== d) return; show(true); draw(); }).catch(e => { console.error(e); system('A tela da missão não abriu.'); }); return true;
    },
    external(name, ...a) {
      if (name === 'UIInit' && a[0] === ID) { wake(); return true; } if (!open) return false;
      if (name === 'onClickSelectBtn') { if (a[1] === undefined || a[1] === ID) { if (data.options[a[0]]) ask({ k: 'quest', i: a[0] }); } return true; }
      if (/^onClickbtnComplete/.test(name)) { if (data.ready) ask({ k: 'quest', i: -1 }); return true; }
      if (/^ItemPieceSlot\d$/.test(name) || name === 'requestSlotInfo') return true;
      if (name === 'CloseWindow' && S.inside(win, win.world(), ...S.mouse)) { close(); return true; } return false;
    },
    tick() { if (!open) return; fit(); const h = goods.world(), x = (S.mouse[0] - h[4]) / h[0], y = (S.mouse[1] - h[5]) / h[3]; hint(icons.find(e => x >= e.r[0] && y >= e.r[1] && x < e.r[0] + e.r[2] && y < e.r[1] + e.r[3]) ?? null); },
  };
}
