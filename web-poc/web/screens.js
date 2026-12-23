// Login, escolha e criação de personagem. A arte e as posições vêm de ServerSelect.ozg, winLoginSceneBottomUI.ozg e CharacterSelect.ozg (Season 22).
import { sheet } from './images.js';
import { titleOf, total, typeOf } from './rules.js';

// Camera_Angle_Position.bmd de World95 (login) e World94 (seleção).
const LOGIN_VIEW = [24475.796875, 7581.581055, 1834.539917, -84.5, -45, 35, 1], SELECT_VIEW = [15215.088867, 12186.536133, 529.371704, -84.5, -80, 35, 0];
const HERO = [13629, 12339], HERO_ANGLE = 90; // objeto 14 de EncTerrain94.obj, o pedestal; giro em 0x00B3837D no main.exe
const el = (tag, props = {}, ...kids) => { const e = document.createElement(tag), { css, ...rest } = props; Object.assign(e, rest); if (css) e.style.cssText = css; e.append(...kids); return e; };
const at = (x, y, w, h) => `left:${x}px;top:${y}px;` + (w ? `width:${w}px;` : '') + (h ? `height:${h}px;` : '');
export const post = async (name, body = {}) => {
  const r = await fetch('/api/' + name, { method: 'POST', headers: { 'Content-Type': 'application/json' }, body: JSON.stringify(body) }), o = await r.json();
  if (!r.ok) throw Object.assign(new Error(o.error), { status: r.status }); return o;
};

export async function screens(cli, root, { play, loading }) {
  const { m } = cli, files = ['Interface/GFx/ServerSelect_I1.ozd', 'Interface/GFx/winLoginSceneBottomUI_I1.ozd', 'Interface/GFx/CharacterSelect_I1.ozd', 'Interface/GFx/CharacterSelect_IA1.ozd', 'Interface/server_b2_all.OZT', 'Logo/MU-logo.OZT', 'Logo/MU-logo_g.OZT'];
  const [srv, bottom, sel, list, sb, logo, glow] = await Promise.all(files.map(f => sheet(cli, f)));
  const four = async (s, ...r) => Object.fromEntries(await Promise.all(['up', 'over', 'down', 'off'].map(async (k, i) => [k, await s.cut(...r[i])])));
  const tiles = (s, ...p) => p.map(([x, y]) => [x, y, x + s, y + s]);
  const box = tiles(16, [392, 84], [464, 84], [446, 84], [428, 84], [410, 84], [338, 84], [374, 84], [356, 84], [482, 84]);
  const small = tiles(8, [40, 1016], [715, 990], [50, 1016], [725, 990], [30, 1016], [20, 1016], [10, 1016], [0, 1016], [735, 990]);
  const art = {
    ok: await four(srv, [0, 84, 75, 119], [77, 84, 152, 119], [154, 84, 229, 119], [231, 84, 306, 119]),
    low: await four(bottom, [381, 0, 506, 35], [254, 0, 379, 35], [127, 0, 252, 35], [0, 0, 125, 35]),
    slot: await four(sel, [583, 839, 810, 894], [583, 782, 810, 837], [583, 668, 810, 723], [583, 725, 810, 780]), slotOver: await sel.cut(670, 586, 897, 641),
    cls: await four(sel, [147, 964, 292, 988], [0, 964, 145, 988], [735, 964, 880, 988], [294, 964, 439, 988]), clsShut: await sel.cut(588, 964, 733, 988), lock: await sel.cut(670, 643, 687, 663),
    server: await four(sb, [0, 0, 193, 26], [0, 26, 193, 52], [0, 52, 193, 78], [0, 0, 193, 26]),
    line: await srv.cut(500, 84, 793, 93), rule: await srv.cut(500, 95, 787, 97),
    field: await srv.three([[328, 84, 336, 108], [318, 84, 326, 108], [308, 84, 316, 108]], 188), stat: await sel.nine(small, 112, 42), window: await srv.nine(box, 309, 191),
    frame: await list.cut(0, 0, 337, 563), hood: await sel.cut(0, 586, 581, 919), logo: await logo.all(), glow: await glow.all(),
  };
  const button = (kind, text, css, onclick, extra = {}) => { const b = el('button', { type: 'button', textContent: text, className: 'arte ' + kind, onclick, css, ...extra }); for (const k in art[kind]) b.style.setProperty('--' + k, art[kind][k]); return b; };
  const input = (label, x, y, props) => el('input', { ariaLabel: label, spellcheck: false, autocomplete: 'off', css: at(x, y, 188, 24) + `background-image:${art.field}`, ...props });
  const image = (src, ...p) => el('i', { css: at(...p) + `background-image:${src}` });
  const say = (box, text, bad = true) => { box.textContent = text; box.classList.toggle('erro', bad); };
  const msgBox = css => { const d = el('div', { className: 'aviso', css }); d.setAttribute('role', 'status'); return d; };
  const heading = (text, w) => el('b', { textContent: text, css: at(9, 13, w) + 'text-align:center;color:#a8a8a8;font-size:14px' });

  // A tela é desenhada em 1024x768, como no arquivo original, e ampliada por igual.
  let place = () => {};
  const fit = () => { const s = Math.min(innerHeight / 768, innerWidth / 1024); root.style.cssText = `width:${innerWidth / s}px;height:${innerHeight / s}px;transform:scale(${s})`; place(innerWidth / s, innerHeight / s); };
  addEventListener('resize', fit);
  const show = (layout, ...kids) => { root.replaceChildren(...kids); place = layout; fit(); };
  const put = (e, x, y) => { e.style.left = x + 'px'; e.style.top = y + 'px'; };
  const view = v => m._poc_view(...v);
  // O modelo de cada classe só é baixado quando é escolhido pela primeira vez.
  let shown = -1; const actor = async (cls, items) => { cli.bust(0, null); const now = cls < 0 ? -1 : `${cls}:${items ? cli.look(items) : ''}`; if (now === shown && cls >= 0) return; shown = now; m._poc_scene_actor(-1, 0, 0, 0); if (cls < 0) return; const id = await (items ? cli.dressed(cls, cli.look(items)).catch(() => cli.type(cls)) : cli.type(cls)); if (shown === now) m._poc_scene_actor(id, ...HERO, HERO_ANGLE); };

  // Janela com título, campos e dois botões; serve ao login e à exclusão.
  function form({ title, sub, fields, onOk, onClose }) {
    const f = el('form', { className: 'janela', css: `width:309px;height:191px;background-image:${art.window}` }), msg = msgBox('left:0;top:196px;width:309px');
    f.append(heading(title, 291), image(art.line, 7, 34, 293, 9), el('span', { textContent: sub, css: at(25, 50, 260) + 'color:#ffc000' }), image(art.rule, 9, 136, 287, 2));
    const inputs = fields.map(([label, y, props]) => { const i = input(label, 100, y, props); f.append(el('span', { textContent: label, css: at(25, y + 4) + 'color:#a8a8a8' }), i); return i; });
    const ok = button('ok', 'OK', at(78, 146), null, { type: 'submit' }); f.append(ok, button('ok', 'Fechar', at(158, 146), onClose), msg);
    f.onsubmit = async e => {
      e.preventDefault(); if (ok.disabled) return; ok.disabled = true; say(msg, 'Aguarde…', false);
      try { await onOk(...inputs.map(i => i.value)); } catch (x) { say(msg, x.message); inputs.at(-1).value = ''; inputs.at(-1).focus(); } finally { ok.disabled = false; }
    };
    return f;
  }

  async function login(note = '') {
    view(LOGIN_VIEW);
    const [servers, site] = await Promise.all(['servers', 'site'].map(n => fetch('/api/' + n).then(r => r.json()))), extra = site.signup ? 44 : 0, brand = el('div', { className: 'marca', css: `background-image:${art.logo},${art.glow}` }), msg = msgBox('width:500px'); say(msg, note || (site.closed ? site.message || 'O jogo está em manutenção.' : ''));
    const h0 = 62 + servers.length * 32 + extra, p = el('div', { className: 'janela', css: `width:240px;height:${h0}px;background-image:${await srv.nine(box, 240, h0)}` }, heading('Escolha o servidor', 222));
    const layout = box => (w, h) => { put(brand, (w - 450) / 2, h * .08); put(box, (w - box.offsetWidth) / 2, (h - box.offsetHeight) * 2 / 3); put(msg, (w - 500) / 2, h - 60); };
    servers.forEach((s, i) => p.append(button('server', s.open ? s.name : s.name + ' (indisponível)', at(23, 46 + i * 32), () => {
      const f = form({
        title: 'MU ONLINE', sub: 'Servidor: ' + s.name, onClose: () => login(),
        fields: [['Conta', 75, { maxLength: 10, autocomplete: 'username' }], ['Senha', 104, { type: 'password', maxLength: 20, autocomplete: 'current-password' }]],
        onOk: async (account, password) => select(await post('login', { account, password, server: s.code })),
      });
      show(layout(f), brand, f); f.querySelector('input').focus();
    }, { disabled: !s.open })));
    // Criar conta: não existe no cliente original, que manda para o site. A janela e os campos são os mesmos do login.
    if (site.signup) p.append(button('server', 'Criar conta', at(23, 58 + servers.length * 32), () => {
      const f = form({ title: 'Criar conta', sub: 'Senha de 8 a 20 caracteres', onClose: () => login(), fields: [['Conta', 70, { maxLength: 10, autocomplete: 'username' }], ['Senha', 91, { type: 'password', maxLength: 20, autocomplete: 'new-password' }], ['Repita', 112, { type: 'password', maxLength: 20, autocomplete: 'new-password' }]],
        onOk: async (account, password, again) => { if (password !== again) throw new Error('As duas senhas não são iguais.'); await post('signup', { account, password }); select(await post('login', { account, password, server: 0 })); } });
      show(layout(f), brand, f); f.querySelector('input').focus();
    }));
    show(layout(p), brand, p, msg);
  }

  async function select(data, name) {
    let cur = data.characters.find(c => c.name === name) ?? data.characters[0];
    if (cli.world !== 94) { shown = -1; show(() => {}); await loading('Personagens', async () => { await Promise.all([cli.loadWorld(94), cur && cli.type(typeOf(cur))]); view(SELECT_VIEW); }); }
    view(SELECT_VIEW);
    const rows = el('div', { className: 'lista' }), msg = msgBox('width:600px'), low = el('div', { className: 'baixo' });
    const enter = button('low', 'Entrar', '', async () => { enter.disabled = true; const c = cur; try { await play(() => post('enter', { name: c.name }), c); } catch (e) { enter.disabled = false; say(msg, e.message); } });
    const del = button('low', 'Apagar', '', () => remove(data, cur)), make = button('low', 'Criar', '', () => create(data));
    low.append(make, del, enter, button('low', 'Trocar conta', '', async () => { await post('logout'); await api.login(); }));
    const draw = () => {
      rows.replaceChildren(...Array.from({ length: data.slots }, (_, i) => {
        const c = data.characters[i], b = button('slot', '', '', () => { cur = c; draw(); }, { disabled: !c, ariaLabel: c ? c.name : 'Vaga livre' }); if (!c) return b;
        b.style.setProperty('--sel', art.slotOver); b.setAttribute('aria-pressed', c === cur);
        b.append(el('span', { textContent: titleOf(c), css: at(19, 12) + 'color:#ccc' }), el('span', { textContent: c.name, css: at(19, 30) + 'color:#fff' }), el('span', { textContent: 'Nível ' + total(c), css: 'right:19px;top:30px;color:#ccc' })); return b;
      }));
      enter.disabled = del.disabled = !cur; make.disabled = data.characters.length >= data.slots; actor(cur ? typeOf(cur) : -1, cur?.items).catch(() => say(msg, 'Não foi possível abrir este personagem.'));
      say(msg, cur ? '' : 'Esta conta ainda não tem personagem. Clique em Criar.', false);
    };
    show((w, h) => { put(rows, w - 245, Math.max(8, (h - 580) / 2 - 40)); put(low, (w - 536) / 2, h - 62); put(msg, (w - 600) / 2, h - 100); }, rows, low, msg); draw(); cli.warm();
  }

  function remove(data, c) {
    const f = form({ title: 'Apagar personagem', sub: `${c.name}: não dá para desfazer.`, fields: [['Senha', 90, { type: 'password', maxLength: 20, autocomplete: 'current-password' }]], onClose: () => select(data, c.name), onOk: async password => select(await post('delete', { name: c.name, password })) });
    show((w, h) => put(f, (w - 309) / 2, (h - 191) / 2), f); f.querySelector('input').focus();
  }

  function create(data) {
    const p = el('form', { className: 'criar' }), msg = msgBox(at(96, 482, 300)); let cur = 1;
    p.append(image(art.frame, 355, 5, 337, 563));
    const stats = ['Força', 'Agilidade', 'Vitalidade', 'Energia', 'Comando'].map((t, i) => { const v = el('b', { css: at(51, 21, 48) + 'text-align:right;color:#fff' }), d = el('div', { css: at(394, 68.45 + i * 42, 112, 42) + `background-image:${art.stat}` }, el('span', { textContent: t, css: at(12, 5) + 'color:#ababab' }), v); p.append(d); return [d, v]; });
    const title = el('b', { css: at(395, 43, 110) + 'color:#ff9e00' }), count = el('span', { textContent: `Personagens: ${data.characters.length} de ${data.slots}`, css: at(355, 14, 337) + 'text-align:center;color:#ddd' });
    const name = input('Nome', 150, 450, { maxLength: 10 }), ok = button('ok', 'Criar', at(432.75, 447.25), null, { type: 'submit' });
    p.append(image(art.hood, -2, 379, 581, 333), title, count, el('span', { textContent: 'Nome', css: at(26, 454, 76) + 'text-align:center;color:#ff9e00' }), name, ok, button('ok', 'Cancelar', at(432.75, 484.25), () => select(data)), msg);
    const tabs = data.classes.map((c, i) => {
      const b = button('cls', c.name, at(519, i < 14 ? 39 + i * 29 : 444 + (i - 14) * 28), () => pick(i));
      if (!data.allowed.includes(i)) { b.classList.add('fechada'); b.style.setProperty('--up', art.cls.off); b.style.setProperty('--down', art.clsShut); b.append(el('i', { css: 'right:12px;top:2px;width:17px;height:20px;background-image:' + art.lock })); }
      p.append(b); return b;
    });
    view(SELECT_VIEW);
    const pick = i => {
      cur = i; const c = data.classes[i]; tabs.forEach((b, k) => b.setAttribute('aria-pressed', k === i)); title.textContent = c.name; cli.bust(i, rect).catch(() => say(msg, 'Não foi possível abrir o rosto desta classe.'));
      [c.str, c.agi, c.vit, c.ene, c.cmd].forEach((v, k) => { stats[k][1].textContent = v; stats[k][0].hidden = k === 4 && !v; });
      ok.disabled = !data.allowed.includes(i); say(msg, ok.disabled ? `Para criar, tenha um personagem de nível ${c.minLevel} na conta.` : '', false);
    };
    p.onsubmit = async e => {
      e.preventDefault(); if (ok.disabled) return; ok.disabled = true;
      try { const d = await post('create', { name: name.value, cls: cur }); select(d, name.value); } catch (x) { ok.disabled = false; say(msg, x.message); name.focus(); }
    };
    // O busto fica no vão da moldura (mcCharacterRender: 360x360 em 11,8 e 88,4). O personagem da conta continua no pedestal, atrás.
    let k = 1, left = 0, top = 0; const rect = () => { const c = Math.min(2, devicePixelRatio); return [(left + 11.8) * k * c, (top + 88.4) * k * c, 360 * k * c, 360 * k * c]; };
    show((w, h) => { left = (w - 692) / 2; top = (h - 712) / 2; k = innerHeight / h; put(p, left, top); cli.bust(cur, rect).catch(() => {}); }, p); pick(cur); name.focus();
  }

  const api = { select, login: async note => { actor(-1); show(() => {}); if (cli.world !== 95) await loading('MU Online', () => cli.loadWorld(95)); await login(note); }, hide: () => { shown = -1; show(() => {}); } };
  return api;
}
