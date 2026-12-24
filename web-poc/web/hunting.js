// Registro de caça: a tela original HuntRecord, com a janela grande e a pequena. Textos 4890 a 5022 e 6854 do cliente, em português. A janela dos pontos de caça é NOSSA: no cliente eles só aparecem numa dica.
import { G, get, lift, set } from './avm1.js'; import { titleOf } from './rules.js'; import { screen } from './screen.js';
const TEXT = { myInfoLabel: 'Deixar à vista', tableTabLabel: 'Tabela', graphTabLabel: 'Gráfico', accureInfo: 'Total', perSecInfo: 'Por segundo', DateLabel: 'Data', LevelLabel: 'Nível', HuntTimeLabel: 'Tempo', NorDmg: 'Dano', AttDmg: 'Elemental', heal: 'Cura', MonCnt: 'Monstros', BaseExp: 'EXP base', BonusExp: 'EXP bônus', Exp: 'EXP', NorDmgPerSec: 'Dano/s', AttDmgPerSec: 'Elemental/s', healPerSec: 'Cura/s', MonCntPerSec: 'Monstros/s', BaseExpPerSec: 'EXP base/s', BonusExpPerSec: 'EXP bônus/s', ExpPerSec: 'EXP/s', miniWndTitle: 'Registro de caça' };
const num = n => Math.round(n).toLocaleString('pt-BR');

export function hunting({ cli, S, system }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), fail = e => { console.error(e); system('A tela não abriu.'); };
  let data = null, big = false, mini = false, maps = '', points = null; const clock = s => ({ hour: Math.floor(s / 3600), minute: Math.floor(s / 60) % 60, second: s % 60 });
  const row = r => ({ date: { year: r.d[0], month: r.d[1], date: r.d[2] }, time: clock(r.sec), level: r.lv, norDmg: r.nor, attDmg: r.pen, heal: r.heal, killCnt: r.kill, baseExp: r.base, bonusExp: r.bonus, exp: r.exp });
  const w = screen({ S, file: 'HuntRecord', id: 'scene', z: 966, ready: w => { w.send('noTest'); const t = w.at('_TestController'); if (t) t.o._visible = false; } }); // bancada de teste do estúdio
  const seen = () => { S.root.o._visible = true; }; // ao fechar, a tela apaga a raiz inteira, que aqui é de todas
  const now = r => { if (r) w.send('setCurInfo', row(r)); else for (const k of ['curHuntingData', 'curHuntingDataPerSec']) set(w.frame.o, k, lift({})); }; // sem registro no dia, a linha de hoje fica com traços
  function fill() {
    const d = data, key = JSON.stringify(d.maps); if (key !== maps) { maps = key; w.send('initWindow', { ...TEXT, mapInfo: d.maps.map(([index, label]) => ({ label, index })) }); }
    w.send('setCharInfo', { titleLabel: d.mine ? 'Meu registro de caça' : `Registro de caça de ${d.name}`, classInfo: titleOf(d), label: 'Classe:', chBox: d.open }); w.send('setCheck', d.open); w.send('setPastInfo', d.past.map(row)); now(d.cur);
  }
  function close() { if (!w.on) return false; w.send('close'); return true; }
  function gone() { queueMicrotask(seen); big = mini = false; w.show(false); ask({ k: 'hunt', op: 'close' }); }
  // ---- pontos de caça
  const box = Object.assign(document.createElement('div'), { id: 'pontos', hidden: true }); document.body.append(box); for (const t of ['pointerdown', 'pointermove', 'pointerup', 'wheel']) box.addEventListener(t, e => e.stopPropagation());
  const el = (tag, t, c = '') => Object.assign(document.createElement(tag), { textContent: t, className: c });
  function draw() {
    if (!points || box.hidden) return; const p = points, head = el('div', 'Pontos de caça', 'alto'), x = el('button', '×'); x.onclick = () => { box.hidden = true; }; head.append(x); const t = el('table', ''); for (const [name, v, pct, part, here] of p.l) { const r = el('tr', '', here ? 'aqui' : ''); r.append(el('td', name), el('td', v ? `+${num(v)}${pct ? '%' : ''}` : '-'), el('td', `${part.toFixed(1).replace('.', ',')}%`)); t.append(r); }
    box.replaceChildren(head, el('p', `Pontos: ${num(p.pt)}${p.off ? `   Inativos: ${num(p.off)}` : ''}`), el('p', `Monstros hoje: ${num(p.mon)} de ${num(p.max)}   Meta da semana: ${p.week}%`), t, el('p', p.l.some(o => o[4]) ? 'A linha marcada é a que este mapa faz crescer.' : 'Os pontos vêm dos mapas de caça, para personagens do nível 400 em diante.', 'nota'), el('p', 'Dano e Redução de dano não rendem nada: no servidor original eles multiplicam um valor que é sempre zero.', 'nota'));
  }
  return {
    w, get data() { return data; }, get open() { return w.on; }, get big() { return big; }, get mini() { return mini; }, get points() { return points; }, get board() { return !box.hidden; },
    toggle() { if (!close()) ask({ k: 'hunt', op: 'open' }); }, show(name) { ask({ k: 'hunt', op: 'open', name }); }, close() { if (!box.hidden) { box.hidden = true; return true; } return close(); }, toggleBoard() { box.hidden = !box.hidden; draw(); if (!box.hidden && !points) { box.hidden = true; system('Os pontos de caça ainda não chegaram do servidor.'); } }, hide() { if (w.on) gone(); box.hidden = true; data = points = null; },
    packet(d) {
      if (d.k === 'huntpt') { if (d.open) box.hidden = false; else points = d; draw(); return true; } if (d.k === 'huntmini') { if (w.on) { w.send('setMiniInfo', { time: clock(d.sec), norDmg: d.nor, attDmg: d.pen, heal: d.heal, killCnt: d.kill, baseExp: d.base, bonusExp: d.bonus, exp: d.exp }); if (d.cur && big) now(d.cur); } return true; }
      if (d.k !== 'hunt') return false; data = d; if (!d.first) { if (w.on) fill(); return true; } w.open().then(() => { fill(); if (big) return; big = true; mini = false; w.send('open', { mine: d.mine, curMapIndex: d.map }); }).catch(fail); return true;
    },
    external(name, ...a) {
      if (name === 'HuntRecord') { get(G, 'HuntRecord').prototype.onLoad = () => {}; w.born('scene'); return true; } if (!w.on) return false; // onLoad só abre a bancada de teste da tela
      if (name === 'onMiniWnd') { mini = true; big = false; ask({ k: 'hunt', op: 'close' }); return true; } if (name === 'onBigWnd') { if (!big) { big = true; mini = false; ask({ k: 'hunt', op: 'open' }); } return true; }
      if (name === 'closeWindow') { gone(); return true; } if (name === 'setCheckBox' && w.inside()) { ask({ k: 'hunt', op: 'check', v: !!a[0] }); return true; } if (name === 'changeMap') { if (Number(a[0]) !== data?.map) ask({ k: 'hunt', op: 'map', map: Number(a[0]) }); return true; } return false;
    },
    tick() { if (w.on) w.fit(); },
  };
}
