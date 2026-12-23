// Telas próprias de três eventos: a entrada e o painel do Kanturu, o placar do Illusion Temple e a barra do Doppelganger.
// As duas primeiras são telas GFx do cliente. A barra não é: o main.exe a desenha com as imagens Double_*, e daqui saem as mesmas medidas (0x00C84525 a 0x00C8510F).
import { screen } from './screen.js';
import { titleOf } from './rules.js';
import { tga } from './images.js';
const NONE = 0, DOOR = 1, PANEL = 2, SKILLS = [210, 211, 212, 213], TEAMS = ['Aliança', 'Ilusão'], W = 20, H = 28; // textos 2387 e 2388; ícone na folha newui_skill00
const BAR = { at: [413, 327], back: [227, 87], x: 59, y: 78, w: 167, h: 7, share: .645, tall: .75 }, STEPS = 22, COLORS = ['rgb(255,150,0)', 'rgb(255,70,0)', 'rgb(255,0,0)'], SHEETS = ['Y', 'O', 'R']; // 0x00CC49B0, 0x00C845E0, 0x00C84930
const clock = ms => { const s = Math.max(0, Math.ceil(ms / 1000)); return [s / 60, s % 60].map(v => String(Math.trunc(v)).padStart(2, '0')).join(':'); }, box = (w, h) => [[[0, 0, w, 0], [w, 0, w, h], [w, h, 0, h], [0, h, 0, 0]]];

export function rooms({ cli, S, system }) {
  const ask = o => cli.withBytes(new TextEncoder().encode('\x15' + JSON.stringify(o)), (p, n) => cli.m._poc_send(p, n)), lost = e => { console.error(e); system('A tela do evento não abriu.'); };
  const canvas = (w, h, b) => { const c = new OffscreenCanvas(w, h); if (b) c.getContext('2d').putImageData(new ImageData(new Uint8ClampedArray(b), w, h), 0, 0); return c; }, jpeg = n => cli.load(`/assets/Interface/${n}.OZJ`, true).then(r => canvas(r.w, r.h, r.bytes)), targa = n => cli.load(`/assets/Interface/${n}.OZT`).then(r => { const t = tga(new Uint8Array(r.bytes, 4)); return canvas(t.w, t.h, t.o); });
  const paint = (node, c, w, h) => { node.art = [{ fill: { bitmap: { src: c, x: 0, y: 0, w: c.width, h: c.height }, m: [w / c.width, 0, 0, h / c.height, 0, 0], scaled: true }, paths: box(w, h) }]; S.dirty = true; };
  // ---- Kanturu
  let kind = NONE, left = 0, war = null, shown = ''; const size = w => { const k = S.h < 768 ? .83 : 1; w.send('SetStageSize', S.w / k, S.h / k); w.send('onResize'); };
  const tower = screen({ S, file: 'KanturuEvent', id: null, z: 935, ready(w) { w.send('Initialize', 'Atualizar', 'Entrar', 'Fechar'); w.send('SetUIType', NONE); } });
  async function view(n) { kind = n; if (!n) { if (tower.frame) { tower.send('SetUIType', NONE); tower.show(false); } return; } await tower.load(); if (kind !== n) return; tower.show(); size(tower); tower.send('SetUIType', n); }
  function kanturu(d) {
    if (d.shut) return kind === DOOR && view(NONE).catch(lost);
    if (d.door) return view(DOOR).then(() => tower.send('UpdateKanturu2ndEnterNpcUI', 'Kanturu', ...d.door, !!d.can)).catch(lost);
    if (!d.info) { war = null; return kind === PANEL && view(NONE).catch(lost); } war = d; left = performance.now() + d.ms; shown = ''; if (kind !== PANEL) view(PANEL).catch(lost);
  }
  // ---- Illusion Temple
  let match = null, end = 0, spell = 0, sheet = null, total = null, result = null, ready = false; const waits = {}, frames = [];
  const board = screen({ S, file: 'CursedTempleinfo', id: null, z: 936, ready(w) { w.send('ResetInfo'); } });
  const points = screen({ S, file: 'CursedTempleScore', id: null, z: 937, ready(w) { w.send('InitText', ...TEAMS); } });
  const final = screen({ S, file: 'CursedTempleResult', id: null, z: 938, align: 0, ready(w) { w.send('InitText', 'Resultado', ...TEAMS, 'Personagem', 'Classe', 'Mortes', 'Fechar'); w.send('SetGuildInfo', false, '', ''); } });
  const slot = i => board.at('mcCursedTempleInfo.mcSkillFrame.ssMapSkillSlot' + i);
  async function icons() {
    sheet ??= jpeg('newui_skill00'); const c = await sheet; for (let i = 0; i < 4; i++) { const n = slot(i); if (!n) continue; const one = new OffscreenCanvas(W, H); one.getContext('2d').drawImage(c, SKILLS[i] % 25 * W, Math.floor(SKILLS[i] / 25) * H, W, H, 0, 0, W, H); const k = S.blank(n.parent, 'magia' + i, 9000 + i); k.o.hitTestDisable = true; paint(k, one, W, H); k.x = n.o._x + (n.o._width - W) / 2; k.y = n.o._y + (n.o._height - H) / 2; k.fit(); frames[i] = k; } }
  const choose = i => { spell = (i + 4) % 4; board.send('SelectSkillSlot', spell); };
  function use(i = spell) { if (!match?.play) return false; choose(i); ask({ k: 'temple', s: SKILLS[spell] }); return true; }
  function temple(d) {
    if (d.over) { result = d; leave(); return final.load().then(() => { if (!result) return; final.show(); final.send('ClearScrollListData'); final.send('SetMatchResult', !!d.win); for (const [t, name, [cls, evo], n] of d.rows) final.send('SetResultInfo', t, name, titleOf({ cls, evo }), n); }).catch(lost); }
    if (d.point) { total = d.point; return points.load().then(() => { points.show(false); points.show(); points.send('SetVisible', true); points.frame.o.m_bTimeOver = true; points.send('SetScore', ...total); }).catch(lost); }
    if (d.spell) { waits[d.spell] = performance.now() + d.wait; return; }
    const first = !match; match = d; end = performance.now() + d.ms; shown = ''; if (first) board.open().then(async () => { if (!match) return board.show(false); if (!ready) { ready = true; await icons(); } choose(spell); }).catch(lost);
  }
  function leave() { match = null; if (board.on) board.show(false); }
  // ---- Doppelganger
  let race = null, bar = null, art = null, foe = 0, step = 0; const text = (g, t, y, size, color) => { g.font = `${size}px Tahoma, sans-serif`; g.textAlign = 'center'; g.fillStyle = color; g.fillText(t, 117 + 55, y + size); };
  async function open() { art ??= await Promise.all([targa('Double_back'), ...SHEETS.map(c => jpeg(`Double_bar(${c})`)), targa('Double_Baricon04'), targa('Double_Baricon01'), targa('Double_Micon01')]); bar ??= Object.assign(S.blank(S.root, 'barra-doppelganger', 939), {}); bar.o.hitTestDisable = true; bar.o._visible = !!race; step = 0; }
  // A barra enche da direita para a esquerda conforme o bando mais adiantado chega perto do portal; a cor muda a cada monstro que passa.
  function draw() {
    const k = 3, [bw, bh] = BAR.back, c = bar.c ??= new OffscreenCanvas(bw * k, bh * k), g = c.getContext('2d'), [back, y, o, r, me, ally, ice] = art, sheets = [y, o, r]; g.setTransform(k, 0, 0, k, 0, 0); g.clearRect(0, 0, bw, bh); g.drawImage(back, 0, 0, bw, bh);
    const stage = Math.min(2, race.n), fill = (s, p) => { if (p > 0) g.drawImage(s, s.width * BAR.share * (1 - p), 0, s.width * BAR.share * p, s.height * BAR.tall, BAR.x + (1 - p) * BAR.w, BAR.y, BAR.w * p, BAR.h); }; if (stage) fill(sheets[stage - 1], 1); fill(sheets[stage], foe);
    if (race.ice !== null) g.drawImage(ice, BAR.x - 6.5 + BAR.w * (STEPS - race.ice) / STEPS, BAR.y - 1, 13, 7); for (const [own, at] of [...race.us].sort((a, b) => a[0] - b[0])) g.drawImage(own ? me : ally, BAR.x - 4.5 + BAR.w * (STEPS - at) / STEPS, BAR.y + 1, 9, 8);
    text(g, `Passaram: ${race.n}/${race.of}`, 13, 10, COLORS[stage]); text(g, 'Tempo restante', 38, 10, COLORS[0]); text(g, clock(end - performance.now()), 50, 10, '#fff');
    const s = S.h / 480; bar.x = S.w - (640 - BAR.at[0]) * s; bar.y = BAR.at[1] * s; bar.fit(); paint(bar, c, bw * s, bh * s); // o cliente mede a tela em 640 por 480; aqui a barra fica presa à direita
  }
  function double(d) { if (d.n === undefined) { race = null; if (bar) bar.o._visible = false; return; } const first = !race; race = d; end = performance.now() + d.ms; if (first) { foe = d.pos / STEPS; open().catch(lost); } }
  const near = w => w.on && w.inside(), all = [tower, board, points, final];
  return {
    use, get match() { return match; }, get race() { return race; }, get war() { return war; }, get kind() { return kind; }, screens: { tower, board, points, final }, turn(d) { if (!match?.play) return false; choose(spell + d); return true; },
    packet(d) { if (d.k === 'kanturu') kanturu(d); else if (d.k === 'temple') temple(d); else if (d.k === 'double') double(d); else return false; return true; },
    external(name, ...a) {
      if (name === 'UIInit') return all.some(w => w.born(a[0])); if (name === 'onScoreEventEnd') { points.show(false); return true; } if (name === 'requestSkillSlotInfo' && board.frame === null) return true;
      if (kind === DOOR && near(tower)) { if (name === 'onClickRefreshBtn') { ask({ k: 'kanturu' }); return true; } if (name === 'onClickEnterBtn') { ask({ k: 'kanturu', go: 1 }); return true; } if (name === 'onClickCloseBtn') { view(NONE); return true; } }
      if (name === 'onClickbtnClose' && near(final)) { result = null; final.show(false); return true; } return false;
    },
    close() { if (final.on) { result = null; final.show(false); return true; } if (kind === DOOR) { view(NONE); return true; } return false; },
    hide() { result = race = war = null; leave(); if (bar) bar.o._visible = false; view(NONE); for (const w of [points, final]) if (w.on) w.show(false); },
    tick() {
      const now = performance.now(); for (const w of all) if (w.on && w.fit() && w === tower) size(tower);
      if (kind === PANEL && war && tower.on) { const t = clock(left - now); if (t !== shown) { shown = t; tower.send('UpdateKanturuInfoWindow', String(war.users), String(war.mobs), t); } }
      if (match && board.on) { const t = clock(end - now); if (t !== shown) { shown = t; board.send('SetMatchInfo', ...match.score.map(String), t); frames.forEach((f, i) => { f.o._alpha = (waits[SKILLS[i]] ?? 0) > now ? 35 : 100; }); } }
      if (race && bar && art && now - step > 60) { step = now; const to = race.pos / STEPS; foe = Math.abs(to - foe) <= .02 ? to : foe + Math.sign(to - foe) * .02; draw(); }
    },
  };
}
