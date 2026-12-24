// Biblioteca do Flash e do GFx que as telas do cliente usam: MovieClip, TextField, flash.geom, Mouse, Key, Selection, carregadores e relógios.
import { arr, call, CLIP, fail, G, get, hide, klass, MAKE, methods, nat, obj, OP, path, vm } from './avm1.js';
import { CP, font, ID, inv, mul, pen, pt, rgb, surface, Text, TP } from './gfx.js';

const proto = () => Object.create(OP), n2 = v => { v = Number(v); return Number.isFinite(v) ? v : null; }, hex = c => c[0] << 16 | c[1] << 8 | c[2];
const C = o => o?.[CLIP], CX = ['redMultiplier', 'greenMultiplier', 'blueMultiplier', 'alphaMultiplier', 'redOffset', 'greenOffset', 'blueOffset', 'alphaOffset'], MX = ['a', 'b', 'c', 'd', 'tx', 'ty'];

export function library(S) {
  const BMP = proto(), MP = proto(), PP = proto(), RP = proto(), XP = proto(), FMT = proto();
  const prop = (p, k, g, s) => Object.defineProperty(p, k, { configurable: true, enumerable: false, get() { const n = this[CLIP]; return n ? g(n) : undefined; }, set(v) { const n = this[CLIP]; if (n) s?.(n, v); else if (k === '_parent') Object.defineProperty(this, k, { value: v, writable: true, enumerable: true, configurable: true }); } }); // objeto feito com new, sem clipe: _parent é uma propriedade comum
  const matrix = m => { const o = Object.create(MP); MX.forEach((k, i) => { o[k] = m[i]; }); return o; }, point = (x = 0, y = 0) => obj({ x, y }, PP), rect = (x = 0, y = 0, width = 0, height = 0) => obj({ x, y, width, height }, RP);
  const colour = c => { const o = Object.create(XP); CX.forEach((k, i) => { o[k] = c[i]; }); return o; }, tint = (n, cx) => { n.cx = cx; n.tinted = true; S.dirty = true; };
  const num = (p, k, g, s) => prop(p, k, g, (n, v) => { v = n2(v); if (v !== null) s(n, v); }), field = (p, k, f, u = 1) => num(p, k, n => n[f] * u, (n, v) => { if (v / u !== n[f]) { n[f] = v / u; n.fit(); } });

  for (const p of [CP, TP]) {
    field(p, '_x', 'x'); field(p, '_y', 'y'); field(p, '_xscale', 'sx', 100); field(p, '_yscale', 'sy', 100);
    num(p, '_rotation', n => n.r * 180 / Math.PI, (n, v) => { v *= Math.PI / 180; n.q += v - n.r; n.r = v; n.fit(); });
    num(p, '_alpha', n => n.cx[3] * 100, (n, v) => { if (v / 100 !== n.cx[3]) tint(n, n.cx.with(3, v / 100)); });
    prop(p, '_visible', n => n.visible, (n, v) => { v = !!v; if (v !== n.visible) { n.visible = v; S.dirty = true; } });
    prop(p, '_name', n => n.name, (n, v) => { const P = n.parent; if (P?.by.get(n.name) === n) P.by.delete(n.name); n.name = String(v); P?.by.set(n.name, n); });
    prop(p, '_parent', n => n.parent?.o); prop(p, '_target', n => n.target()); prop(p, '_url', n => n.mv?.name ?? '');
    [0, 1].forEach(i => prop(p, ['_xmouse', '_ymouse'][i], n => pt(inv(n.world()) ?? ID, ...S.mouse)[i]));
    prop(p, 'filters', n => n.fx ?? arr([]), (n, v) => {
      n.fx = v; S.dirty = true; n.filters = Array.isArray(v) ? Array.from(v).filter(f => f?.blurX !== undefined && f.color !== undefined).map(f => { const d = f.distance ?? 0, a = (f.angle ?? 45) * Math.PI / 180; return { shadow: rgb(Number(f.color) || 0).with(3, f.alpha ?? 1), blur: (f.blurX + f.blurY) / 2, x: Math.cos(a) * d, y: Math.sin(a) * d }; }) : null;
    });
    prop(p, 'transform', n => Object.defineProperties(proto(), { matrix: { get: () => matrix(n.m), set: v => { n.place(MX.map(k => Number(v[k]))); n.moved = true; } }, colorTransform: { get: () => colour(n.cx), set: v => tint(n, CX.map(k => Number(v[k]))) } }));
    methods(p, {
      toString() { return C(this).target(); }, getDepth() { return C(this).depth; },
      swapDepths(d) { const n = C(this), P = n.parent; if (typeof d !== 'number') d = C(d)?.depth; if (!P || d === undefined || d === n.depth) return; const o = P.kids.get(d); P.kids.delete(n.depth); if (o) { P.kids.set(n.depth, o); o.depth = n.depth; } n.depth = d; P.kids.set(d, n); P.list = null; S.dirty = true; },
    });
  }
  [['_width', 0, 'sx'], ['_height', 1, 'sy']].forEach(([k, i, s]) => num(CP, k, n => { const b = n.bounds(n.m, null); return b ? b[i + 2] - b[i] : 0; }, (n, v) => { const b = n.bounds(ID, null), w = b ? b[i + 2] - b[i] : 0; if (w && v / w !== n[s]) { n[s] = v / w; n.fit(); } }));
  prop(CP, '_currentframe', n => n.frame + 1); for (const k of ['_totalframes', '_totalFrames', '_framesloaded']) prop(CP, k, n => n.char.frames.length); prop(CP, 'topmostLevel', n => n.topmost, (n, v) => { n.topmost = v; S.dirty = true; });

  const next = n => Math.max(0, 1 + Math.max(-1, ...[...n.kids.keys()].filter(k => k < 1048575))), depth = (n, d) => n2(d) ?? next(n);
  // Desenho por código: cada preenchimento vira uma camada igual às das formas do arquivo.
  const ink = (n, l) => { (n.art ??= []).push(l); n.pen = [0, 0]; n.up = true; S.dirty = true; return l; };
  const seg = (n, s) => { for (const l of [n.fillTo, n.lineTo]) if (l) { if (n.up || !l.paths.length) l.paths.push([]); l.paths.at(-1).push(s); delete l.path; delete l.flat; } n.up = false; n.pen = s.slice(-2); S.dirty = true; };
  methods(CP, {
    play() { S.go(C(this), 'play'); }, stop() { S.go(C(this), 'stop'); }, gotoAndPlay(f) { S.go(C(this), 'play', f); }, gotoAndStop(f) { S.go(C(this), 'stop', f); }, nextFrame() { S.go(C(this), 'next'); }, prevFrame() { S.go(C(this), 'prev'); },
    createEmptyMovieClip(name, d) { return S.blank(C(this), String(name), depth(C(this), d)).o; }, getNextHighestDepth() { return next(C(this)); }, getInstanceAtDepth(d) { return C(this).kids.get(d)?.o; },
    attachMovie(id, name, d, init) {
      const n = C(this), all = [C(vm.clip)?.mv, n.mv]; let mv = all.find(m => m?.exports.has(String(id))); if (!mv) for (const m of all) { const k = m && [...m.exports.keys()].find(k => k.toLowerCase() === String(id).toLowerCase()); if (k) { mv = m; id = k; break; } } /* o Flash não diferencia maiúsculas nesses nomes */ if (!mv) { fail('não existe: ' + id, 'attachMovie'); return undefined; }
      const outer = S.ctors; S.ctors = null; try { return S.spawn(mv, mv.exports.get(String(id)), n, depth(n, d), String(name), null, init)?.o; } finally { S.ctors = outer; }
    },
    duplicateMovieClip(name, d, init) { const n = C(this), c = n.char.id === undefined ? null : S.spawn(n.mv, n.char.id, n.parent, d, String(name), null, init); if (c) { c.place(n.m); c.cx = n.cx; } return c?.o; },
    createTextField(name, d, x, y, w, h) { const t = new Text(S, { type: 'edit', box: [0, Number(w), 0, Number(h)], color: [0, 0, 0, 1], size: 12, align: 0, left: 0, right: 0, leading: 0, text: '', readonly: true }, null, C(this), d, String(name)); t.x = Number(x); t.y = Number(y); t.fit(); C(this).put(t); return t.o; },
    removeMovieClip() { const n = C(this); if (n.depth >= 0 && n.parent) n.drop(); }, unloadMovie() { const n = C(this); for (const k of [...n.kids.values()]) k.drop(); n.art = null; S.dirty = true; }, loadMovie(u) { S.load(String(u), C(this), null); },
    localToGlobal(p) { [p.x, p.y] = pt(C(this).world(), Number(p.x), Number(p.y)); }, globalToLocal(p) { [p.x, p.y] = pt(inv(C(this).world()) ?? ID, Number(p.x), Number(p.y)); },
    getBounds(t) { const n = C(this), b = n.bounds(mul(inv((t ? C(t) : n).world()) ?? ID, n.world()), null) ?? [0, 0, 0, 0]; return obj({ xMin: b[0], yMin: b[1], xMax: b[2], yMax: b[3] }); },
    hitTest(a, y, shape) {
      const n = C(this), p = n.bounds(n.world(), null); if (!p) return false;
      if (typeof a === 'object' || typeof a === 'string') { const o = C(typeof a === 'string' ? path(a, this) : a), q = o?.bounds(o.world(), null); return !!q && p[0] <= q[2] && q[0] <= p[2] && p[1] <= q[3] && q[1] <= p[3]; }
      return shape ? S.inside(n, n.world(), a, y) : a >= p[0] && a <= p[2] && y >= p[1] && y <= p[3];
    },
    startDrag(lock, l, t, r, b) { const n = C(this), [x, y] = pt(inv(n.parent.world()) ?? ID, ...S.mouse); S.drag = { n, dx: lock ? 0 : n.x - x, dy: lock ? 0 : n.y - y, lim: l === undefined ? null : [l, t, r, b].map(Number) }; }, stopDrag() { S.drag = null; },
    setMask(m) { const n = C(this), k = C(m) ?? null; if (n.mask) n.mask.masks = null; n.mask = k; if (k) k.masks = n; S.dirty = true; },
    attachBitmap(b) { if (!b?.[MAKE]) return; const { width: w, height: h } = b; ink(C(this), { fill: { bitmap: b[MAKE], m: ID, scaled: true }, paths: [[[0, 0, w, 0], [w, 0, w, h], [w, h, 0, h], [0, h, 0, 0]]] }); },
    clear() { const n = C(this); n.art = n.fillTo = n.lineTo = null; S.dirty = true; }, endFill() { C(this).fillTo = null; C(this).up = true; },
    beginFill(c, a = 100) { const n = C(this); n.fillTo = ink(n, { fill: { color: rgb(Number(c) || 0).with(3, a / 100) }, paths: [] }); }, beginGradientFill() { C(this).fillTo = null; },
    beginBitmapFill(b, m, repeat = true, smooth = false) { const n = C(this); n.fillTo = b?.[MAKE] ? ink(n, { fill: { bitmap: b[MAKE], m: m ? MX.map(k => Number(m[k])) : ID, scaled: true, repeat, smooth }, paths: [] }) : null; },
    lineStyle(w, c = 0, a = 100) { const n = C(this); n.lineTo = w === undefined ? null : ink(n, { line: { w: Number(w), color: rgb(Number(c)).with(3, a / 100) }, paths: [] }); },
    moveTo(x, y) { const n = C(this); n.pen = [Number(x), Number(y)]; n.up = true; }, lineTo(x, y) { const n = C(this); seg(n, [...n.pen ?? [0, 0], Number(x), Number(y)]); }, curveTo(a, b, x, y) { const n = C(this); seg(n, [...n.pen ?? [0, 0], a, b, x, y].map(Number)); },
  });

  // ---- texto
  const t = (k, g, s) => prop(TP, k, g, s), redo = n => { n.lay = null; S.dirty = true; }, line = l => l.size * 1.117;
  t('text', n => n.plain, (n, v) => { v = `${v}`; if (n.isHtml || v !== n.raw) n.setText(v, false); }); t('htmlText', n => n.raw, (n, v) => { v = `${v ?? ''}`; if (!n.isHtml || v !== n.raw) n.setText(v, n.html); }); t('html', n => n.html, (n, v) => { n.html = !!v; });
  t('textColor', n => hex(n.fmt.color), (n, v) => { n.fmt.color = rgb(Number(v)); for (const r of n.runs) r.color = n.fmt.color; S.dirty = true; }); t('textWidth', n => n.layout().tw); t('textHeight', n => n.layout().th); t('length', n => n.plain.length);
  // Ao gravar, o tamanho é o do próprio campo, sem a escala dele: gfx.utils.Constraints conta com isso.
  [['_width', 'w', 'sx'], ['_height', 'h', 'sy']].forEach(([k, f, s]) => num(TP, k, n => n[f] * Math.abs(n[s]), (n, v) => { if (v !== n[f]) { n[f] = v; redo(n); } }));
  t('autoSize', n => n.auto, (n, v) => { v = v === true ? 'left' : v === false ? 'none' : String(v); if (v !== n.auto) { n.auto = v; n.changed(); } }); t('textAutoSize', n => n.shrink, (n, v) => { n.shrink = String(v); redo(n); }); t('verticalAlign', n => n.valign, (n, v) => { n.valign = String(v); S.dirty = true; }); t('wordWrap', n => n.wrap, (n, v) => { n.wrap = !!v; redo(n); });
  t('multiline', n => !!n.char.multiline, () => {}); t('password', n => !!n.char.password, (n, v) => { n.char = { ...n.char, password: !!v }; redo(n); }); t('maxChars', n => n.char.max ?? null, (n, v) => { n.char = { ...n.char, max: v }; });
  t('scroll', n => n.scroll, (n, v) => { v = Math.max(1, Math.min(n.o.maxscroll, Math.round(Number(v)) || 1)); if (v !== n.scroll) { n.scroll = v; S.dirty = true; S.hear(n, 'onScroller'); } });
  t('maxscroll', n => { const { lines, th } = n.layout(); if (th <= n.h - 2) return 1; let h = 0, k = lines.length; while (k > 0 && (h += line(lines[k - 1]) + n.fmt.leading) <= n.h - 2) k--; return Math.min(lines.length, k + 1); });
  t('bottomScroll', n => Math.min(n.layout().lines.length, n.scroll + n.fits - 1)); t('numLines', n => n.layout().lines.length); t('hscroll', () => 0, () => {}); t('maxhscroll', () => 0); t('variable', () => null, () => {}); t('caretIndex', n => n.plain.length);
  const apply = (n, f, runs) => { const u = {}; if (f.color != null) u.color = rgb(Number(f.color)); if (f.size != null) u.size = Number(f.size); if (f.bold != null) u.bold = !!f.bold; if (f.align != null) u.align = String(f.align); if (f.leading != null) n.fmt.leading = Number(f.leading); Object.assign(n.fmt, u); if (runs) for (const r of n.runs) Object.assign(r, u); redo(n); };
  const fmt = n => obj({ color: hex(n.fmt.color), size: n.fmt.size, bold: n.fmt.bold, align: n.fmt.align, leading: n.fmt.leading, font: 'Arial', leftMargin: n.fmt.left, rightMargin: n.fmt.right }, FMT);
  methods(TP, {
    getTextFormat() { return fmt(C(this)); }, getNewTextFormat() { return fmt(C(this)); }, setTextFormat(...a) { apply(C(this), a.at(-1), true); }, setNewTextFormat(f) { apply(C(this), f, false); }, replaceText(a, b, s) { const n = C(this), p = n.plain; n.setText(p.slice(0, a) + s + p.slice(b), false); },
    appendText(s) { const n = C(this); n.setText(n.raw + s, n.isHtml); }, appendHtml(s) { const n = C(this); n.setText(n.raw + s, true); }, getLineText(i) { return C(this).layout().lines[i]?.s.map(x => x.t).join('') ?? ''; }, getLineIndexAtPoint() { return -1; }, getCharIndexAtPoint() { return -1; }, removeTextField() { C(this).drop(); }, setImageSubstitutions() {}, addListener(l) { (C(this).heard ??= new Set()).add(l); }, removeListener(l) { C(this).heard?.delete(l); },
  });
  klass('TextField', TP, () => null)[MAKE] = undefined; klass('MovieClip', CP, () => null)[MAKE] = undefined;
  klass('TextFormat', FMT, (font = null, size = null, color = null, bold = null, italic = null, underline, url, target, align = null) => obj({ font, size, color, bold, italic, align, leading: null }, FMT));
  methods(FMT, { getTextExtent(s) { const size = this.size ?? 12; pen().font = font({ size, bold: this.bold }); const width = pen().measureText(String(s)).width, height = size * 1.117; return obj({ width, height, textFieldWidth: width + 4, textFieldHeight: height + 4 }); } });

  // ---- flash.*
  const pkg = p => p.split('.').reduce((o, k) => Object.hasOwn(o, k) ? o[k] : hide(o, k, proto()), G), geom = pkg('flash.geom');
  const become = (o, m) => MX.forEach((k, i) => { o[k] = m[i]; }), list = o => MX.map(k => o[k]);
  klass('Matrix', MP, (a = 1, b = 0, c = 0, d = 1, tx = 0, ty = 0) => matrix([a, b, c, d, tx, ty].map(Number)), geom);
  methods(MP, { identity() { become(this, ID); }, scale(x, y) { become(this, mul([x, 0, 0, y, 0, 0], list(this))); }, translate(x, y) { this.tx += x; this.ty += y; }, rotate(a) { become(this, mul([Math.cos(a), Math.sin(a), -Math.sin(a), Math.cos(a), 0, 0], list(this))); }, concat(o) { become(this, mul(list(o), list(this))); }, invert() { become(this, inv(list(this)) ?? ID); }, clone() { return matrix(list(this)); }, transformPoint(p) { return point(...pt(list(this), p.x, p.y)); }, createBox(x, y, r = 0, tx = 0, ty = 0) { become(this, [x * Math.cos(r), y * Math.sin(r), -x * Math.sin(r), y * Math.cos(r), tx, ty]); } });
  const P = klass('Point', PP, point, geom); methods(P, { distance: (a, b) => Math.hypot(a.x - b.x, a.y - b.y) }); Object.defineProperty(PP, 'length', { get() { return Math.hypot(this.x, this.y); } });
  methods(PP, { add(p) { return point(this.x + p.x, this.y + p.y); }, subtract(p) { return point(this.x - p.x, this.y - p.y); }, clone() { return point(this.x, this.y); }, toString() { return `(x=${this.x}, y=${this.y})`; } });
  klass('Rectangle', RP, rect, geom); for (const [k, g] of [['left', r => r.x], ['top', r => r.y], ['right', r => r.x + r.width], ['bottom', r => r.y + r.height]]) Object.defineProperty(RP, k, { get() { return g(this); }, set() {} });
  methods(RP, { contains(x, y) { return x >= this.x && y >= this.y && x < this.x + this.width && y < this.y + this.height; }, clone() { return rect(this.x, this.y, this.width, this.height); } });
  klass('ColorTransform', XP, (...a) => colour(CX.map((_, i) => a[i] ?? (i < 4 ? 1 : 0))), geom); Object.defineProperty(XP, 'rgb', { get() { return hex([this.redOffset, this.greenOffset, this.blueOffset]); }, set(v) { this.redMultiplier = this.greenMultiplier = this.blueMultiplier = 0; [this.redOffset, this.greenOffset, this.blueOffset] = rgb(v); } });
  klass('Transform', proto(), c => c.transform, geom); const COL = proto(); klass('Color', COL, c => { const o = Object.create(COL); hide(o, 'c', c); return o; });
  methods(COL, { setRGB(v) { const n = C(this.c); tint(n, [0, 0, 0, n.cx[3], ...rgb(v).slice(0, 3), 0]); }, getRGB() { return hex(C(this.c).cx.slice(4)); } });
  for (const [k, keys] of Object.entries({ GlowFilter: ['color', 'alpha', 'blurX', 'blurY', 'strength', 'quality', 'inner', 'knockout'], DropShadowFilter: ['distance', 'angle', 'color', 'alpha', 'blurX', 'blurY', 'strength', 'quality'], BlurFilter: ['blurX', 'blurY'], ColorMatrixFilter: ['matrix'] })) { const p = proto(); klass(k, p, (...a) => obj(Object.fromEntries(keys.map((x, i) => [x, a[i]])), p), pkg('flash.filters')); }
  const bitmap = im => { const o = Object.create(BMP); o[MAKE] = im; hide(o, 'width', im.w); hide(o, 'height', im.h); return o; }; S.bitmap = c => bitmap({ src: c, x: 0, y: 0, w: c.width, h: c.height });
  // Uma imagem ainda a caminho já devolve o tamanho certo; o desenho aparece quando ela chega.
  methods(klass('BitmapData', BMP, (w, h) => S.bitmap(surface(w, h)), pkg('flash.display')), { loadBitmap(name) { const mv = C(vm.clip)?.mv, id = mv?.exports.get(String(name)), p = id === undefined ? null : S.img(mv, id); return p ? p.as2 ??= bitmap(p) : undefined; } }); methods(BMP, { dispose() {}, clone() { return this; } });
  hide(hide(pkg('flash.external'), 'ExternalInterface', methods(proto(), { call: (name, ...a) => S.external(String(name), ...a), addCallback: () => true })), 'available', true); methods(G, { fscommand: (...a) => S.external('fscommand', ...a) });

  // ---- Mouse, Key, Stage e Selection
  const cast = (who, extra = {}) => { const L = S.listeners[who], o = methods(hide(G, who, proto()), { addListener(l) { L.add(l); return true; }, removeListener(l) { return L.delete(l); }, ...extra }); hide(o, '_listeners', arr([])); return o; };
  const K = cast('Key', { getCode: () => S.key, getAscii: () => S.ascii, isDown: c => S.keys.has(c), isToggled: () => false }); for (const [k, v] of Object.entries({ BACKSPACE: 8, TAB: 9, ENTER: 13, SHIFT: 16, CONTROL: 17, ALT: 18, CAPSLOCK: 20, ESCAPE: 27, SPACE: 32, PGUP: 33, PGDN: 34, END: 35, HOME: 36, LEFT: 37, UP: 38, RIGHT: 39, DOWN: 40, INSERT: 45, DELETEKEY: 46 })) hide(K, k, v);
  const M = cast('Mouse', { show() {}, hide() {}, setCursorType() {}, getTopMostEntity() { const h = S.hit(); return h ? (h.button ?? h.solid).o ?? h.solid.parent?.o : undefined; }, getPosition: () => point(...S.mouse), getButtonsState: () => 0 }); for (const [k, v] of Object.entries({ LEFT: 0, RIGHT: 1, HAND: 0, ARROW: 1, IBEAM: 2, mouseCount: 1 })) hide(M, k, v);
  const st = cast('Stage', { translateToScreen: p => p }); Object.defineProperties(st, { width: { get: () => S.w }, height: { get: () => S.h } }); for (const k of ['visibleRect', 'safeRect', 'originalRect']) Object.defineProperty(st, k, { get: () => rect(0, 0, S.w, S.h) });
  const none = () => null, zero = () => 0, off = () => -1;
  hide(cast('Selection', { setFocus(o) { S.focusOn(typeof o === 'string' ? path(o, vm.root) : o ?? null); return true; }, getFocus: () => S.focus?.target() ?? null, setSelection() {}, getBeginIndex: off, getEndIndex: off, getCaretIndex: off, getFocusBitmask: o => S.focus && C(o) === S.focus ? 1 : 0, getControllerMaskByFocusGroup: g => g ? 0 : 1, getControllerFocusGroup: zero, setControllerFocusGroup: () => true, getFocusArray: () => arr([0]), captureFocus() {}, setModalClip() {}, getModalClip: none, findFocus: none, moveFocus: none, getFocusGroup: zero }), 'numFocusGroups', 1);
  const sys = hide(G, 'System', proto()); hide(sys, 'capabilities', obj({ numControllers: 1, language: 'pt' })); hide(sys, 'security', methods(proto(), { allowDomain: () => true }));
  hide(G, 'AsBroadcaster', methods(proto(), { initialize(o) { hide(o, '_listeners', arr([])); const drop = (l, x) => { const i = Array.prototype.indexOf.call(l, x); if (i >= 0) Array.prototype.splice.call(l, i, 1); return i >= 0; }; methods(o, { addListener(l) { drop(this._listeners, l); this._listeners.push(l); return true; }, removeListener(l) { return drop(this._listeners, l); }, broadcastMessage(k, ...a) { for (const l of Array.from(this._listeners)) call(get(l, k), l, ...a); } }); } }));

  // ---- carregadores e relógios
  const ML = proto(); klass('MovieClipLoader', ML, () => { const o = Object.create(ML); hide(o, 'on', []); return o; });
  methods(ML, { addListener(l) { this.on.push(l); return true; }, removeListener(l) { const i = this.on.indexOf(l); if (i >= 0) this.on.splice(i, 1); return i >= 0; }, loadClip(u, to) { const n = C(typeof to === 'string' ? path(to, vm.root) : to); if (!n) return false; S.load(String(u), n, this); return true; }, unloadClip(to) { to?.unloadMovie(); return true; }, getProgress: () => obj({ bytesLoaded: 1, bytesTotal: 1 }) });
  const timer = once => (a, b, ...r) => { let f = a, self, ms = b; if (typeof a !== 'function') { self = a; ms = r.shift(); f = (...x) => call(get(self, String(b)), self, ...x); } ms = Math.max(1, Number(ms) || 0); const id = ++S.nt; S.timers.set(id, { f, self, ms, at: performance.now() + ms, a: r, once }); return id; }, stop = i => { S.timers.delete(i); };
  methods(G, { setInterval: timer(false), setTimeout: timer(true), clearInterval: stop, clearTimeout: stop, updateAfterEvent() {} });
  for (const k of ['Sound', 'LoadVars', 'XML', 'SharedObject', 'LocalConnection']) { const p = methods(proto(), { load() {}, attachSound() {}, start() {}, stop() {}, setVolume() {}, send() {}, connect() {} }); klass(k, p, () => Object.create(p)); } methods(G.SharedObject, { getLocal: () => obj({ data: obj({}), flush: nat(() => true) }) });
  // Cada filme registra as próprias classes: o "Button" de uma tela não é o da outra.
  methods(G.Object, { registerClass(name, f) { const mv = C(vm.clip)?.mv; if (mv && typeof f === 'function') mv.classes.set(String(name), f); return true; } });
}
