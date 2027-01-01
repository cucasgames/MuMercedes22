// Controles de celular e tablet. Tudo aqui é NOSSO: o cliente original só conhece mouse e teclado.
// Direcional à esquerda; atacar, magias, poções e pegar à direita; menu com as janelas; a câmera e o tamanho das janelas ficam fixos.
// Os botões acompanham a altura da tela (--k) e o Menu fica ao lado do aviso de eventos (--f é a escala do HUD): no centro do topo ele cobria os buffs.
import { CLIP, get } from './avm1.js';
const HOLD = 450, SLOP = 10, TWICE = 320;
const CSS = `
 #toque{position:fixed;inset:0;pointer-events:none;z-index:2;font:12px system-ui,sans-serif;color:#eee;user-select:none;-webkit-user-select:none;-webkit-touch-callout:none} #toque [hidden]{display:none!important}
 #toque .lado{position:absolute;bottom:max(8px,env(safe-area-inset-bottom));pointer-events:none} #toque .e{left:max(10px,env(safe-area-inset-left));transform:scale(var(--k,1));transform-origin:0 100%} #toque .d{right:max(10px,env(safe-area-inset-right));width:220px;height:180px;transform:scale(var(--k,1));transform-origin:100% 100%}
 #toque button,#toque .pau{pointer-events:auto;touch-action:none;position:absolute;border:1px solid #b08a3c;border-radius:50%;background:#0d0b09b8;color:#e8d9b0;font:inherit;padding:0;display:grid;place-items:center;overflow:hidden} #toque button:active,#toque .ativa{background:#5a3a12d8}
 #toque .pau{position:relative;width:118px;height:118px;background:#0d0b0940;border-color:#b08a3c88} #toque .pau i{width:46px;height:46px;border-radius:50%;background:#c69d0066;pointer-events:none} #toque .pau.usa i{background:#c69d00cc}
 #toque .bater{width:72px;height:72px;right:0;bottom:0;font-weight:600} #toque .m{width:46px;height:46px} #toque .m canvas{width:30px;height:36px;pointer-events:none} #toque .p{width:38px;height:38px;font-size:11px} #toque .p canvas{pointer-events:none}
 #toque .topo{position:absolute;top:calc(env(safe-area-inset-top) + 38px*var(--f,1));left:calc(env(safe-area-inset-left) + 124px*var(--f,1));display:flex;gap:8px} #toque .topo button{position:static;border-radius:6px;height:34px;padding:0 12px} #toque .topo svg{width:18px;height:18px;display:block;pointer-events:none}
 #toque .t-menu,#toque .t-lista,#toque .vire{pointer-events:auto;position:absolute;left:50%;top:50%;transform:translate(-50%,-50%);box-sizing:border-box;width:min(560px,94vw);max-height:88vh;overflow:auto;padding:12px;background:#0d0b09f2;border:1px solid #6b5426;border-radius:6px}
 #toque .t-menu{display:grid;grid-template-columns:repeat(auto-fill,minmax(116px,1fr));gap:8px} #toque .t-menu button,#toque .vire button{position:static;border-radius:5px;min-height:42px;font-size:13px;padding:4px 6px} #toque .t-menu,#toque .t-lista{touch-action:pan-y} #toque .t-menu button{touch-action:pan-y}
 #toque .t-lista{display:flex;flex-wrap:wrap;gap:8px} #toque .t-lista p{width:100%;margin:0 0 4px} #toque .t-lista button{position:static;border-radius:5px;width:88px;min-height:74px;font-size:11px;touch-action:pan-y} #toque .t-lista canvas{width:32px;height:38px;pointer-events:none}
 #toque .vire{text-align:center;width:min(300px,90vw);font-size:15px} #toque .vire button{width:100%;margin-top:10px}`;
const KEYS = [['Inventário', 'I'], ['Personagem', 'C'], ['Mover', 'M'], ['Conversar', 13], ['Missões', 'T'], ['Eventos', 'CTRL+T'], ['Passe', 'L'], ['Pontos de caça', 'H'], ['MU Helper', 36], ['Opções do Helper', 90], ['Montaria', 'ride'], ['MUUN', 'Y'], ['Loja do jogo', 'X'], ['Lojas pessoais', 'P'], ['Banco de itens', 'J'], ['Baú de Gremory', 'K'], ['Amigos', 'F'], ['Guild', 'G'], ['Gens', 'B'], ['Comandos', 'D'], ['Painel', 'F1'], ['Nomes dos itens', 'names'], ['Opções', 'O'], ['Sistema', 'ESC'], ['Tela cheia', 'full']];

// api: hud() devolve o HUD; walk(x, y) anda para um ponto da tela; tap(e) é o clique no mundo; at(e) dá o ponto do toque em unidades do HUD.
export function touch({ cli, canvas, hud, active, walk, tap, at }) {
  const m = cli.m, make = (tag, cls, text = '', to) => { const e = Object.assign(document.createElement(tag), { className: cls, textContent: text }); if (tag === 'button') e.type = 'button'; to?.append(e); return e; };
  document.head.append(Object.assign(document.createElement('style'), { textContent: CSS }));
  const root = Object.assign(make('div', ''), { id: 'toque', hidden: true }), left = make('div', 'lado e', '', root), right = make('div', 'lado d', '', root), top = make('div', 'topo', '', root); document.body.append(root); root.oncontextmenu = e => e.preventDefault();

  // ---- direcional: anda para um ponto da tela na direção do dedo; o ritmo é o do botão segurado do mouse
  const stick = make('div', 'pau', '', left), knob = make('i', '', '', stick); let way = null, march = 0; stick.setAttribute('aria-label', 'Andar');
  const step = () => { if (!way || !active()) return halt(); const r = Math.min(innerWidth, innerHeight) * .32; walk(innerWidth / 2 + way[0] * r, innerHeight / 2 + way[1] * r); }, halt = () => { way = null; clearInterval(march); march = 0; knob.style.transform = ''; stick.classList.remove('usa'); };
  const steer = e => { const b = stick.getBoundingClientRect(); let x = (e.clientX - b.left - b.width / 2) / (b.width / 2), y = (e.clientY - b.top - b.height / 2) / (b.height / 2); const d = Math.hypot(x, y); if (d > 1) { x /= d; y /= d; } knob.style.transform = `translate(${x * 36}px,${y * 36}px)`; way = d < .25 ? null : [x / Math.min(d, 1), y / Math.min(d, 1)]; };
  stick.onpointerdown = e => { stick.setPointerCapture(e.pointerId); stick.classList.add('usa'); steer(e); clearInterval(march); march = setInterval(() => { if (way) step(); }, 240); step2(); }; const step2 = () => { if (way) step(); };
  stick.onpointermove = e => { if (march) steer(e); }; for (const t of ['pointerup', 'pointercancel', 'lostpointercapture']) stick.addEventListener(t, halt);

  // ---- alvo: quem já está sendo atacado, ou o monstro vivo mais perto
  const REACH = 1200, foe = () => {
    const H = hud(), mine = m._poc_stat(15), x = m._poc_seen(mine, 0), y = m._poc_seen(mine, 1), alive = id => m._poc_state(id) >= 0 && m._poc_state(id) < 3000, prey = m._poc_prey(); if (prey && alive(prey)) return prey;
    let best = 0, far = REACH; for (let i = 0, id; (id = m._poc_actor(i)); i++) { const t = m._poc_type_of(id); if (t < 256 || H.npc(t) || !alive(id)) continue; const d = Math.hypot(m._poc_seen(id, 0) - x, m._poc_seen(id, 1) - y); if (d < far) { far = d; best = id; } } return best;
  };
  const say = t => hud().send('chat', 'AddChatInfo', { type: 3, msg: t }), tile = id => { const at = i => Math.floor(m._poc_seen(id, i) / 100); return at(1) * 256 + at(0); };
  const hit = make('button', 'bater', 'Atacar', right); hit.onpointerdown = () => { if (!active()) return; const id = foe(); if (id) m._poc_attack(id); else say('Nenhum monstro por perto.'); };

  // ---- magias: cinco por vez, na ordem da barra; segurar troca a magia da casa
  const PLACES = [[91, 13], [77, 60], [40, 88], [-8, 90], [142, 20]], spots = []; let page = 0, busy = 0, before = '';
  const cast = n => { const H = hud(), me = m._poc_stat(15); if (!n || !active() || Math.trunc(m._poc_state(me) / 1000) === 1) return; if (H.spells.chosen?.id !== n) H.spells.choose(n); const k = H.spells.chosen; if (!k) return; const own = k.kind === 'self' || k.kind === 'help', id = own ? 0 : foe(); if (!id && k.kind === 'one') return; H.spells.cast(id, tile(id || me)); };
  PLACES.forEach(([r, b], i) => {
    const e = make('button', 'm', '', right); e.style.right = r + 'px'; e.style.bottom = b + 'px'; spots.push(e); let late = 0;
    e.onpointerdown = ev => { e.setPointerCapture(ev.pointerId); const n = hud().spells.spells[page * 5 + i]; if (!n) return pick(page * 5 + i); clearInterval(busy); cast(n); busy = setInterval(() => cast(n), 120); late = setTimeout(() => { if (hud().spells.chosen?.kind === 'help' || !foe()) { stop(); pick(page * 5 + i); } }, 900); };
    const stop = () => { clearInterval(busy); clearTimeout(late); }; for (const t of ['pointerup', 'pointercancel', 'lostpointercapture']) e.addEventListener(t, stop);
  });
  const turn = Object.assign(make('button', 'p', '1/2', right)); turn.style.cssText = 'right:128px;bottom:72px'; turn.setAttribute('aria-label', 'Trocar as magias'); turn.onpointerdown = () => { page ^= 1; before = ''; };
  const take = make('button', 'p', 'Pegar', right); take.style.cssText = 'right:170px;bottom:72px;width:44px;height:44px'; take.onpointerdown = () => { if (active()) hud().hotkey(32); };
  const shots = ['Q', 'W', 'E', 'R'].map((q, i) => { const e = make('button', 'p', '', right); e.style.cssText = `right:${i * 44}px;bottom:138px`; e.setAttribute('aria-label', 'Poção ' + q); e.onpointerdown = () => { if (active()) hud().hotkey(q.charCodeAt(0)); }; return e; });

  // ---- lista para escolher a magia de uma casa
  const list = make('div', 't-lista', '', root); list.hidden = true;
  async function pick(slot) { const H = hud(), l = H.spells.list; if (!l.length) return say('Você ainda não tem magias.'); await H.spells.ready(); list.replaceChildren(make('p', '', `Magia da casa ${slot + 1}`)); for (const k of l) { const b = make('button', '', '', list); b.append(H.spells.icon(k.id), make('span', '', k.name)); b.onclick = () => { H.spells.register(slot, k.id); list.hidden = true; before = ''; }; } const no = make('button', '', 'Fechar', list); no.onclick = () => { list.hidden = true; }; list.hidden = false; }

  // ---- menu
  const menu = make('div', 't-menu', '', root); menu.hidden = true; const open = make('button', '', 'Menu', top); open.onclick = () => { menu.hidden = !menu.hidden; list.hidden = true; };
  // Tela cheia: a barra do navegador come quase um quarto da altura com o aparelho deitado. O primeiro toque no jogo já abre; quem sai não é puxado de volta, e o botão ao lado do Menu reabre.
  const can = !!document.documentElement.requestFullscreen && document.fullscreenEnabled !== false, wide = make('button', '', '', top); wide.setAttribute('aria-label', 'Tela cheia'); wide.innerHTML = '<svg viewBox="0 0 18 18" fill="none" stroke="currentColor" stroke-width="2"><path d="M2 7V2h5M11 2h5v5M16 11v5h-5M7 16H2v-5"/></svg>'; wide.onclick = () => full(); let offered = false;
  addEventListener('pointerup', e => { if (e.pointerType !== 'touch' || offered || !can || !active() || wide.contains(e.target)) return; offered = true; if (!document.fullscreenElement) full(); }, true);
  async function full() { offered = true; try { if (document.fullscreenElement) return void await document.exitFullscreen(); if (!document.documentElement.requestFullscreen) return say('Este navegador não abre em tela cheia. No iPhone, use Compartilhar e Adicionar à Tela de Início.'); await document.documentElement.requestFullscreen({ navigationUI: 'hide' }); await screen.orientation?.lock?.('landscape'); } catch { /* sem trava de orientação o jogo continua */ } }
  for (const [t, k] of KEYS) make('button', '', t, menu).onclick = () => { menu.hidden = true; if (!active()) return; const H = hud(); if (k === 'full') full(); else if (k === 'ride') H.mount(); else if (k === 'names') H.drops.toggle(); else if (typeof k === 'number') { H.hotkey(k); H.S.press(k, true, k === 13 ? 13 : 0); H.S.press(k, false); } else H.open(k); };
  make('button', '', 'Fechar', menu).onclick = () => { menu.hidden = true; };
  const rotate = make('div', 'vire', 'Vire o aparelho de lado para jogar com letras maiores.', root), ok = make('button', '', 'Continuar assim', rotate); let upright = false; ok.onclick = () => { upright = true; };

  // ---- dedos na tela do jogo
  const fingers = new Map(); let one = null, last = null;
  const stage = () => hud().S, drop = () => { clearTimeout(one?.wait); one = null; };
  canvas.addEventListener('pointerdown', e => {
    if (e.pointerType !== 'touch' || !active()) return; e.preventDefault(); e.stopImmediatePropagation(); menu.hidden = list.hidden = true; if (fingers.size) return; /* só o primeiro dedo vale */ fingers.set(e.pointerId, [e.clientX, e.clientY]); canvas.setPointerCapture(e.pointerId);
    const on = stage().move(...at(e)); one = { x: e.clientX, y: e.clientY, t: performance.now(), hud: on, mode: '' }; if (!on) one.wait = setTimeout(() => { if (one && !one.mode) { one.mode = 'walk'; tap('start', one.x, one.y); } }, 180);
  }, true);
  canvas.addEventListener('pointermove', e => {
    if (e.pointerType !== 'touch' || !active()) return; e.stopImmediatePropagation(); if (!fingers.has(e.pointerId)) return; fingers.set(e.pointerId, [e.clientX, e.clientY]);
    if (!one) return; if (!one.mode && Math.hypot(e.clientX - one.x, e.clientY - one.y) > SLOP) { clearTimeout(one.wait); if (one.hud) { one.mode = 'drag'; stage().down(...at({ clientX: one.x, clientY: one.y })); } else { one.mode = 'walk'; tap('start', e.clientX, e.clientY); } }
    if (one.mode === 'drag') stage().move(...at(e)); else if (one.mode === 'walk') tap('move', e.clientX, e.clientY);
  }, true);
  const lift = e => {
    if (e.pointerType !== 'touch') return; e.stopImmediatePropagation(); if (!fingers.delete(e.pointerId)) return; if (!one) return; const o = one, S = stage(), now = performance.now(); drop(); if (e.type === 'pointercancel' || !active()) { if (o.mode === 'drag') S.up(...at(e)); if (o.mode === 'walk') tap('end'); return; }
    if (o.mode === 'walk') tap('end'); else if (o.mode === 'drag') S.up(...at(e));
    else if (!o.hud) { if (!hud().bag.held || !hud().bag.outside(m._poc_tile(o.x / innerWidth, o.y / innerHeight))) { tap('start', o.x, o.y); tap('end'); } }
    else if (hud().bag.lit !== null && !(last && now - last.t < TWICE && Math.hypot(last.x - o.x, last.y - o.y) < 20)) { last = { t: now, x: o.x, y: o.y }; return; } // um toque num item: a descrição fica na tela até o próximo toque. Para mudar de lugar, arrasta.
    else if (now - o.t < HOLD || hud().bag.held) { // toque: clique. Dois toques na mochila: botão direito, que veste, usa ou guarda.
      const item = hud().bag.lit !== null; if (!item) { S.down(...at(e)); S.up(...at(e)); } if (hud().bag.open && last && now - last.t < TWICE && Math.hypot(last.x - o.x, last.y - o.y) < 20) { if (hud().bag.held) hud().bag.release(); S.move(...at(e)); S.down(...at(e), 1); S.up(...at(e), 1); last = null; } else last = { t: now, x: o.x, y: o.y };
    }
    if (!hud().bag.held && !S.focus) S.move(-1, -1);
  }; for (const t of ['pointerup', 'pointercancel']) canvas.addEventListener(t, lift, true);

  // ---- a conversa sobe para cima do direcional; a tela dela só mexe na própria posição, por isso quem anda é a moldura
  function lay(S) {
    const k = Math.max(.85, Math.min(1.1, innerHeight / 390, innerWidth / 700)); root.style.setProperty('--k', k); root.style.setProperty('--f', S.fit); wide.hidden = !can || !!document.fullscreenElement;
    const chat = hud().mc.chat, view = get(chat, '_view')?.[CLIP], hold = chat?.[CLIP]?.parent, b = view?.bounds(view.world(), null); if (!b || left.hidden) return; const s = stick.getBoundingClientRect(), y = Math.min(0, Math.round((s.top - 4) / S.fit - (b[3] - hold.y))), x = Math.max(0, Math.round((s.left - 10) / S.fit)); if (hold.y === y && hold.x === x) return; hold.x = x; hold.y = y; hold.fit();
  }

  // ---- a cada quarto de segundo: o que mostrar
  const solid = (S, x, y) => !!S.pick(S.root, [1, 0, 0, 1, 0, 0], ...at({ clientX: x, clientY: y })), covered = (S, box) => { const b = box.getBoundingClientRect(); return [[.2, .2], [.8, .2], [.5, .5], [.2, .8], [.8, .8]].filter(([x, y]) => solid(S, b.left + b.width * x, b.top + b.height * y)).length; };
  function icons() {
    const H = hud(), l = H.spells.spells.slice(page * 5, page * 5 + 5), key = page + ':' + l; turn.textContent = `${page + 1}/2`; if (key !== before && H.spells.list.length) { before = key; H.spells.ready().then(() => l.forEach((n, i) => spots[i].replaceChildren(n && H.spells.list.some(k => k.id === n) ? H.spells.icon(n) : '+'))).catch(() => { before = ''; }); }
    l.forEach((n, i) => spots[i].classList.toggle('ativa', !!n && n === H.spells.chosen?.id)); shots.forEach((e, i) => { const f = H.keys.find(i); e.hidden = !f; if (!f) return; const t = `${f.it.name}|${f.count}`; if (e.dataset.t === t) return; e.dataset.t = t; e.textContent = `${'QWER'[i]} ${f.count}`; e.style.borderColor = { 3: '#d33', 4: '#46f', 5: '#4b4' }[f.group] ?? '#b08a3c'; });
  }
  setInterval(() => {
    const on = active(), S = on && stage(); root.hidden = !on; if (!on) { halt(); clearInterval(busy); fingers.clear(); drop(); return; } rotate.hidden = upright || innerHeight <= innerWidth || innerWidth > 600;
    const typing = !document.getElementById('escrita').hidden, modal = [...document.querySelectorAll('.painel,#banco,#loja,#senha')].some(e => !e.hidden && e.offsetWidth); left.hidden = typing || modal || (!march && covered(S, stick) > 2); if (left.hidden) halt(); lay(S); right.hidden = typing || modal || covered(S, right) > 1; if (right.hidden) clearInterval(busy); if (!right.hidden) icons();
  }, 250);
  return { foe, cast, fingers, again: () => { offered = false; } };
}
