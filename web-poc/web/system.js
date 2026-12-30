// Menu do sistema (Esc): a tela original winSystemMenu. Campos e botões são os que o main.exe manda em 0x009F74D1 e recebe em 0x009F6E40. Quem conta o tempo e desconecta é o servidor.
import { call, get, lift, set } from './avm1.js';
const TEXT = { tfTitle: 'Sistema', btnExit: 'Sair do jogo', btnServerSelect: 'Escolher servidor', btnCharSelect: 'Trocar personagem', btnOption: 'Opções', btnClose: 'Fechar' }, MAIN = 6;
export const QUIT = { onExit: 0, onCharSelectClick: 1, onServerSelectClick: 2 };
export function systemMenu({ cli, S, system, choices }) {
  const win = S.blank(S.root, 'sistema', 994.5); let frame = null, on = false, loading = null, size = ''; const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift));
  const load = () => loading ??= (async () => { win.o._visible = false; await S.load('winSystemMenu', win, null); frame = [...S.live].find(c => { let n = c; while (n && n !== win) n = n.parent; return n && c !== win && get(c.o, 'initPosition'); }); if (!frame) throw new Error('winSystemMenu não respondeu'); set(frame.o, '_keyName', 'winSystemMenu'); send('onFileLoad'); send('InitText', TEXT); send('SceneChange', MAIN); })().catch(e => { loading = null; throw e; });
  const place = () => { size = `${S.w}x${S.h}`; send('initPosition'); }; function show(v) { on = v; if (!frame) return; win.o._visible = v; if (v) { frame.o._visible = true; place(); } S.move(...S.mouse); }
  return {
    get on() { return on; }, get frame() { return frame; }, toggle(v = !on) { if (!v) return show(false); load().then(() => show(true)).catch(e => { console.error(e); system('O menu do sistema não abriu.'); }); }, close() { if (!on) return false; show(false); return true; }, hide() { if (on) show(false); }, tick() { if (on && size !== `${S.w}x${S.h}`) place(); },
    packet: () => false,
    external(key, cmd) {
      if (key !== 'winSystemMenu') return false; if (cmd === 'onClose') show(false); else if (cmd === 'onOptionClick') { show(false); choices().toggle(true); } else if (cmd in QUIT) { show(false); cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify({ k: 'quit', n: QUIT[cmd] })), (p, n) => cli.m._poc_send(p, n)); } return true;
    },
  };
}
