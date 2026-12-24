// Mineração na página: desenho dos buracos (efeitos 0x5B2 a 0x5B4 do cliente), gesto 416 com os cinco golpes, sons e a pergunta de continuar.
// Tempos e sons do cliente (golpes nos quadros 7, 16, 25, 34,5 e 43,5); resultado em 0x00A811B4. Textos 3745, 3819, 3820 e 3822.
import { question } from './screen.js';
import { call, get } from './avm1.js';
import { loadEffects } from './skills.js';
const PICK = 41, DIG = 416, RATE = .29 * 25, HITS = [7, 16, 25, 34.5, 43.5], CLANG = ['RockMine_Attack', 'SendMine_Attack', 'SnowMine_Attack'], WIN = 'Sound/eGem.wav', LOSE = 'Sound/mIceMonsterDie.wav';
const drawing = s => s < 2 ? 0 : s === 2 ? 1 : 2, center = v => v * 100 + 50;

export function miner({ cli, S, system, bag, popup }) {
  const { m } = cli, ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => m._poc_send(p, n)), me = () => m._poc_stat(15), holes = new Map(), shown = new Map(); let turn = 0; const digs = new Map(), timers = new Set();
  const wait = (ms, f) => { const t = setTimeout(() => { timers.delete(t); f(); }, ms); timers.add(t); };
  // Cada estágio tem o seu desenho; 0 e 1 usam o mesmo.
  function draw(o) {
    const want = o.s < 0 ? '' : `${o.t}-${drawing(o.s)}`; if (shown.get(o.id) === want) return; shown.set(o.id, want); if (!m.mina) return void loadEffects(cli).then(() => { shown.delete(o.id); if (holes.get(o.id) === o) draw(o); });
    m.mina(o.id, want, o.x, o.y, o.id * 47 % 180, () => holes.has(o.id) && shown.get(o.id) === want);
  }
  function wipe() { for (const k of holes.keys()) m._magic_spot(k, 0, 0, 0, 0); holes.clear(); shown.clear(); }
  function dig(d) {
    const mine = d.id === me(), n = (digs.get(d.id) ?? 0) + 1; digs.set(d.id, n); if (mine) { turn++; close(); } m._poc_gesture(d.id, DIG, RATE, d.x, d.y);
    HITS.forEach((k, i) => wait(k / RATE * 1000, () => { if (digs.get(d.id) !== n || m._poc_gesture_at(d.id, DIG) < 0) return; const x = center(d.x), y = center(d.y); m.estouro?.('golpe', x, y);
      m.toque?.(i === 4 && mine ? d.r ? WIN : LOSE : `Sound/${CLANG[Math.floor(Math.random() * 3)]}.wav`, x, y); }));
  }
  // Tira a pergunta que ficou de um golpe anterior.
  let asking = 0; function close() { if (!asking) return; asking = 0; const q = popup(), box = get(q, '_curPopup'); if (box) { box._visible = false; call(get(q, 'clearPopup'), q); } }
  function dug(d) {
    turn++; close(); if (d.r === 2) return system('A mineração falhou: tudo o que estava neste buraco se perdeu.');
    if (d.r === 3) { if (d.n) system(`Você recebeu ${d.n} Jewel of Bless da mineração.`); return; }
    const o = holes.get(d.hole); if (o) m._poc_number(center(o.x), center(o.y), d.n); system('Parabéns, a mineração deu certo!'); if (d.r === 1) return;
    const n = turn; asking = n; question(popup(), 'Mineração', `Você já conseguiu ${d.n} Jewel of Bless.\nContinuar minerando? Se falhar, perde tudo.\n(Não: vão direto para a mochila.)`, ok => { if (asking === n) asking = 0; if (n === turn) ask(ok ? { k: 'mine', id: d.hole } : { k: 'minestop' }); });
  }
  return {
    holes, load() { ask({ k: 'mines' }); }, // ao entrar no jogo, a primeira lista chega antes de a tela existir
    // Clique no chão: só vale com a picareta na mão e em cima de um buraco. at: casa sob o ponteiro.
    click(at) { if (at < 0 || bag.bag[0]?.id !== PICK) return false; const x = at & 255, y = at >> 8; for (const o of holes.values()) if (o.s >= 0 && o.x === x && o.y === y) { ask({ k: 'mine', id: o.id }); return true; } return false; },
    packet(d) {
      if (d.k === 'holes') { wipe(); for (const o of d.l) { holes.set(o.id, o); draw(o); } return true; }
      if (d.k === 'hole') { const o = { ...d }; holes.set(o.id, o); draw(o); return true; }
      if (d.k === 'dig') { dig(d); return true; } if (d.k === 'dug') { dug(d); return true; }
      if (d.k === 'rocket') { loadEffects(cli).then(() => m.estouro('fogos', center(d.x), center(d.y))); return true; } return false;
    },
    hide() { wipe(); digs.clear(); for (const t of timers) clearTimeout(t); timers.clear(); turn++; asking = 0; }
  };
}
