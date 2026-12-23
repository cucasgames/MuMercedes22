// Janela de viagem (tecla M): a tela GFx original MoveCommand. Destinos, nível e zen chegam do servidor (MoveReq.xml); quem decide a viagem é ele.
// Chamadas do main.exe: textos em 0x00939D8A, lista em 0x0093A9BC. Os cinco favoritos ficam guardados neste navegador.
import { call, get, lift, path } from './avm1.js';
const ALIGN = 10, ID = 'g_mcMoveCommand', MAX = 5, KEY = 'mapas-favoritos';
const TEXT = { mainTitle: 'Viagem', strife: 'Disputa', mapName: 'Mapa', limitLv: 'Nível', reqZen: 'Zen', favorite: 'Favorito', favoriteTitle: 'Mapas favoritos', showMap: 'Ver o mapa', close: 'Fechar', sortOrder: 'Ordem padrão', sortDifficult: 'Por dificuldade', sortName: 'Por nome' };

export async function travel({ cli, S, system, level }) {
  const win = S.blank(S.root, 'viagem', 997); let wake; const born = new Promise(r => { wake = r; }); let frame = null, list = [], sort = 0, open = false, size = '', filling = false;
  let liked = []; try { liked = JSON.parse(localStorage.getItem(KEY) ?? '[]').filter(Number.isInteger).slice(0, MAX); } catch { /* sem favoritos */ }
  const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift)), keep = () => localStorage.setItem(KEY, JSON.stringify(liked));
  const order = () => sort === 1 ? [...list].sort((a, b) => a.hard - b.hard) : sort === 2 ? [...list].sort((a, b) => a.abc - b.abc) : list; let rows = [];
  function rewind() { for (const l of ['scrollingMapInfo', 'scrollingFavorInfo']) { const o = frame.o[l]; o._scrollPosition = 0; o._selectedIndex = -1; if (o._scrollBar) o._scrollBar._position = 0; } }
  function fill() {
    const { lv, zen } = level(); rows = order(); filling = true; send('ClearMapInfo'); rewind();
    rows.forEach((w, i) => send('SetMoveMapDataObj', { orderIdx: String(i), strStrife: w.battle ? 'Sim' : '', strMap: w.name, strLv: String(w.min), strZen: String(w.zen), btnChecked: liked.includes(w.index), bDisabled: lv < w.min || (w.max > 0 && lv > w.max) || zen < w.zen, mapIdx: w.index }));
    for (const n of liked) send('AddMoveMapDataByMapIndex', n); filling = false;
    for (const l of ['scrollingMapInfo', 'scrollingFavorInfo']) call(get(frame.o[l], 'invalidateData'), frame.o[l]);
  }
  function fit() { const k = `${S.w}x${S.h}x${S.scale}`; if (k === size) return; size = k; send('SetScale', S.h < 768 ? 83 : 100); send('SetWindowSize', S.w, S.h); }
  function toggle(on = !open) { if (on === open || (on && !list.length)) return; open = on; win.o._visible = on; send('SetVisible', on); if (on) { size = ''; fit(); fill(); } S.move(...S.mouse); }
  return {
    toggle, get open() { return open; }, get frame() { return frame; }, get rows() { return rows; },
    async start() {
      await S.load('MoveCommand', win, null); await born; const o = path(ID, win.o); if (!o) throw new Error('tela sem ' + ID); frame = [...S.live].find(c => c.o === o); S.root.o[ID] = o; // as linhas da lista procuram a janela em _root.g_mcMoveCommand
      send('InitFixtedText', TEXT); send('SetAlign', ALIGN); win.o._visible = false; send('SetVisible', false);
    },
    external(name, ...a) {
      if (name === 'UIInit' && a[0] === ID) { wake(); return true; } if (!open) return false;
      if (name === 'ScrollListChange' && a[1] === ID) { const w = rows[a[0]]; if (w) cli.withBytes(new Uint8Array([19, w.index & 255, w.index >> 8]), (p, n) => cli.m._poc_send(p, n)); toggle(false); return true; }
      if (name === 'SortMapList') { if (!filling && a[0] !== sort) { sort = a[0]; fill(); } return true; }
      if (name === 'AddFavoriteMap') { liked.push(rows[a[0]].index); keep(); return true; } if (name === 'DeleteFavoriteMap') { liked.splice(a[0], 1); keep(); return true; }
      if (name === 'FavoriteListFull') { system(`Só cabem ${MAX} mapas favoritos.`); return true; } if (name === 'OnOverMoveMap') return true;
      if (name === 'CloseWindow' && S.inside(win, win.world(), ...S.mouse)) { toggle(false); return true; } return false;
    },
    show(l) { list = l; }, hide() { toggle(false); }, tick() { if (open) fit(); },
  };
}
