// Conversor de almas: a tela MonsterSoulReward do cliente. A escolha vira pergunta e quem dá o prêmio é o servidor.
import { question, screen } from './screen.js';
export function soulReward({ cli, S, system, popup }) {
  let now = null; const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n));
  const win = screen({ S, file: 'MonsterSoulReward', id: null, z: 977.9, align: 0, ready(w) { w.send('SetText', { Description: 'Trocar por qual item?', CloseButton: 'Fechar' }); } }); // Text.bmd 5481 e 4813
  function close() { if (!win.on) return false; win.show(false); now = null; return true; }
  function pick(n) { const o = now?.l.find(o => o.n === n), at = now?.at; if (o) question(popup(), now.name, `Almas -> ${o.name}\nDeseja trocar?`, yes => { if (yes) ask({ k: 'soul', at, n }); }); } // 5485 e 5487
  return {
    win, close, pick, hide: close, get open() { return win.on; },
    packet(d) { if (d.k === 'soulbye') { close(); return true; } if (d.k !== 'soul') return false; now = d; win.open().then(() => { win.send('SetTitle', d.name); win.send('SetRewardType', d.l.map(o => ({ RewardType: o.n, ButtonTitle: o.name }))); }).catch(e => { console.error(e); system('A tela não abriu.'); }); return true; },
    external(name, ...a) { if (name === 'UIInit') return win.born(a[0]); if (!win.on) return false; if (name === 'OnClickRewardButton') { pick(Number(a[0])); return true; } if (name === 'CloseWindow' && win.inside()) { close(); return true; } return false; },
    tick() { if (win.on) win.fit(); },
  };
}
