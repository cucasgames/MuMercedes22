// Janela de opções (tecla O): a tela original winOption. Os nomes dos campos são os que o main.exe manda em 0x009DF82F e 0x009DFC71. No cliente original
// parte disso fica no servidor; aqui tudo fica neste navegador.
import { call, get, lift, set } from './avm1.js';
import { prefs } from './prefs.js';
const TEXT = { Title: 'Opções', Volume: 'Volume', Effect: 'Limite de efeitos', AutoAtk: 'Ataque automático', Whisper: 'Som do sussurro', Slide: 'Dicas na tela', CharacterInfo: 'Nome das pessoas', MonsterInfo: 'Nome dos monstros', Close: 'Fechar', Music: 'Música', Mute: 'Mudo', SwitchModeTitle: 'Trocar de modo', SwitchModeMinutesTitle: 'min' };
const LATER = { isSlideHelp: 'Dicas na tela', isSwitchMode: 'Trocar de modo' };

export function options({ S, system }) {
  const win = S.blank(S.root, 'opcoes', 994); let frame = null, on = false, loading = null; const send = (f, ...a) => call(get(frame.o, f), frame.o, ...a.map(lift));
  const load = () => loading ??= (async () => { win.o._visible = false; await S.load('winOption', win, null); frame = [...S.live].find(c => { let n = c; while (n && n !== win) n = n.parent; return n && c !== win && get(c.o, 'initPosition'); }); if (!frame) throw new Error('winOption não respondeu'); set(frame.o, '_keyName', 'winOption'); send('onFileLoad'); send('InitText', TEXT); })().catch(e => { loading = null; throw e; });
  function show(v) { on = v; if (frame) win.o._visible = v; if (v) { send('setDatas', prefs.all); send('initPosition'); } S.move(...S.mouse); }
  return {
    get on() { return on; }, get frame() { return frame; }, toggle(v = !on) { if (!v) return show(false); load().then(() => show(true)).catch(e => { console.error(e); system('A janela de opções não abriu.'); }); }, close() { if (!on) return false; show(false); return true; }, hide() { if (on) show(false); },
    external(key, cmd, arg) {
      if (key !== 'winOption') return false; if (cmd === 'close') show(false);
      else if (cmd === 'onChange' && arg && on) { for (const k of Object.keys(prefs.all)) { const v = get(arg, k); if (v === undefined || v === prefs.all[k]) continue; prefs.set(k, v); if (LATER[k]) system(`${LATER[k]}: a escolha fica guardada, mas ainda não muda nada na versão web.`); if (k === 'effectLimit') system('O limite vale para o que aparecer a partir de agora.'); } } return true;
    },
  };
}
