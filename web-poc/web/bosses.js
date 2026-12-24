// Chefes: as barras de vida (BossHPUI), as cinco cartas do Evolution Monster (MonsterCompensation) e as marcas de perigo no chão.
import { screen } from './screen.js';
import { path } from './avm1.js';
const BARS = 10, number = n => Math.round(n).toLocaleString('pt-BR');
export function raidUi({ cli, S, system }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)); let pick = null, shown = [], pending = null, drawn = 0, ends = 0;
  const life = screen({ S, file: 'BossHPUI', id: null, z: 938, align: 0 });
  const cards = screen({ S, file: 'MonsterCompensation', id: null, z: 978.2, align: 0, ready(w) { w.send('SetInitText', 'Prêmio do Evolution Monster', 'Tempo:', 'segundos', 'Escolha uma das cartas.', ''); } });
  // Dez barras em quatro cores: a de baixo é sempre a cor seguinte, e a última barra é a de número 0.
  const color = n => (41 - n) % 4;
  function bars() { if (!life.on) return; { shown.forEach(([n, hp, max], i) => { const t = path(`HP${i}.tfName`, life.frame.o); if (t) t.autoSize = 'left'; life.send('SetBossInfo', n, number(hp), number(max), i, 0); }); for (let i = shown.length; i < 2; i++) life.send('SetBossInfo', '', '0', '0', i, -1); } shown.forEach(([, hp, max], i) => { const left = Math.ceil(hp / max * BARS), part = left ? (hp / max * BARS - (left - 1)) * 100 : 0; life.send('UpdateHpHud', { _index: i, _currIndex: color(left), _nextIndex: (color(left) + 1) % 4, _gaugeValue: part, _remainCount: left, _hp: number(hp) }); }); }
  // A tela mostra a caixa ganha na primeira carta que termina de virar; aqui ela fica sempre na escolhida.
  function reveal() { if (!pick) return; const face = (i, n) => cards.at(`mcMonsterCompensation.mcCard.mcComBox${i}.mcCardAni${n}`), back = face(pick.i, 1); if (!back || back.o._visible !== false) return; const got = pick.l[pick.i]; const f = face(pick.i, got + 1); if (f) f.o._visible = true; for (let i = 0; i < 5; i++) if (i !== pick.i && pick.l[i] !== got) { const x = face(i, got + 1); if (x) x.o._visible = false; } }
  function choose(i) { if (pending !== 'open') return; pending = 'sent'; ask({ k: 'card', i }); }
  return {
    life, cards, choose, get marks() { return drawn; }, get bars() { return shown; },
    packet(d) {
      if (d.k === 'bosses') { shown = d.l; if (!shown.length) life.show(false); else life.open().then(bars).catch(e => console.error(e)); return true; }
      if (d.k === 'marks') { for (const [x, y, r, ms, kind] of d.l) { cli.m._magic_mark((x + .5) * 100, (y + .5) * 100, (r + .5) * 100, ms, kind); drawn++; } return true; }
      if (d.k === 'cards') { pick = null; pending = 'open'; ends = performance.now() + d.ms + 4000; cards.open().then(() => { cards.send('SetInitMC'); cards.fit(); }).catch(e => { console.error(e); system('A tela das cartas não abriu.'); }); return true; }
      if (d.k === 'card') { pending = 'shown'; ends = performance.now() + 5000; pick = d; cards.send('OpenCard', d.i, ...d.l); return true; } if (d.k === 'cardsbye') { cards.show(false); return true; } return false;
    },
    external(name, ...a) {
      if (name === 'UIInit') return life.born(a[0]) || cards.born(a[0]); if (!cards.on) return false; const m = /^OnClickBtnComBoxSlot(\d)$/.exec(name); if (m) { choose(+m[1]); return true; }
      if (name === 'CloseWindowNow') { if (pending === 'shown') cards.show(false); return true; } return false;
    },
    hide() { life.show(false); cards.show(false); shown = []; }, tick() { if (life.on && life.fit()) bars(); if (cards.on) { cards.fit(); reveal(); if (performance.now() > ends) cards.show(false); } },
  };
}
