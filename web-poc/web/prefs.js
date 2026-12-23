// Preferências deste navegador. Volume de 1 a 9 e efeitos de 1 a 5, como nas telas do cliente; os valores iniciais são escolha nossa.
const KEY = 'opcoes', all = { volum: 5, isMute: false, effectLimit: 5, isAutoAttack: true, isWhisperSound: true, isSlideHelp: false, isPlayerInfo: true, isMonsterInfo: false, isMusicPlay: true, isSwitchMode: false, switchModeTime: 10 }, heard = new Set();
try { for (const [k, v] of Object.entries(JSON.parse(localStorage.getItem(KEY) ?? '{}'))) if (typeof v === typeof all[k]) all[k] = v; } catch { /* valores iniciais */ }
export const prefs = {
  all, on: f => { heard.add(f); f(all); }, set(k, v) { all[k] = v; localStorage.setItem(KEY, JSON.stringify(all)); for (const f of heard) f(all); },
  get volume() { return all.isMute || localStorage.getItem('som') === '0' ? 0 : all.volum / 9; }, // o botão de som do login vale para tudo
};
