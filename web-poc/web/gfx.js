// Executa as telas GFx (Flash) do cliente em um canvas 2D: linha do tempo, desenho, mouse e teclado.
// A biblioteca do Flash que o AS2 usa está em gfxlib.js; a máquina do AS2, em avm1.js; o leitor dos arquivos, em swf.js.
import { inflate, parse } from './swf.js';
import { call, CLIP, decode, exec, fail, G, get, OP, set, vm } from './avm1.js';
import { library } from './gfxlib.js';

export const ID = [1, 0, 0, 1, 0, 0], NOCX = [1, 1, 1, 1, 0, 0, 0, 0], BASE = -16384;
export const mul = (p, m) => [p[0] * m[0] + p[2] * m[1], p[1] * m[0] + p[3] * m[1], p[0] * m[2] + p[2] * m[3], p[1] * m[2] + p[3] * m[3], p[0] * m[4] + p[2] * m[5] + p[4], p[1] * m[4] + p[3] * m[5] + p[5]];
export const pt = (m, x, y) => [m[0] * x + m[2] * y + m[4], m[1] * x + m[3] * y + m[5]];
export const inv = m => { const d = m[0] * m[3] - m[1] * m[2]; return d ? [m[3] / d, -m[1] / d, -m[2] / d, m[0] / d, (m[2] * m[5] - m[3] * m[4]) / d, (m[1] * m[4] - m[0] * m[5]) / d] : null; };
const mulcx = (p, c) => c === NOCX ? p : p === NOCX ? c : [p[0] * c[0], p[1] * c[1], p[2] * c[2], p[3] * c[3], p[0] * c[4] + p[4], p[1] * c[5] + p[5], p[2] * c[6] + p[6], p[3] * c[7] + p[7]];
const grow = (b, x, y) => { if (!b) return [x, y, x, y]; if (x < b[0]) b[0] = x; if (y < b[1]) b[1] = y; if (x > b[2]) b[2] = x; if (y > b[3]) b[3] = y; return b; };
const box = (b, m, r) => { for (const [x, y] of [[r[0], r[2]], [r[1], r[2]], [r[0], r[3]], [r[1], r[3]]]) b = grow(b, ...pt(m, x, y)); return b; };
const css = (c, x) => `rgba(${[0, 1, 2].map(i => Math.max(0, Math.min(255, Math.round(c[i] * x[i] + x[i + 4])))).join()},${Math.max(0, Math.min(1, c[3] * x[3] + x[7] / 255))})`;
export const rgb = n => [n >> 16 & 255, n >> 8 & 255, n & 255, 1];
export const surface = (w, h) => new OffscreenCanvas(Math.max(1, w), Math.max(1, h));

// Protótipos vistos pelo AS2: MovieClip e TextField.
export const CP = Object.create(OP), TP = Object.create(OP);

export class Node {
  constructor(S, char, mv, parent, depth, name) { Object.assign(this, { S, char, mv, parent, depth, name, x: 0, y: 0, sx: 1, sy: 1, r: 0, q: 0, m: ID, cx: NOCX, visible: true, entry: null, moved: false, tinted: false, clip: 0, mask: null, masks: null, o: null, dead: false, filters: null }); }
  place(m) {
    const d = m[0] * m[3] - m[1] * m[2] < 0 ? -1 : 1; this.m = m; this.x = m[4]; this.y = m[5]; this.sx = Math.hypot(m[0], m[1]); this.sy = Math.hypot(m[2], m[3]) * d;
    this.r = m[0] || m[1] ? Math.atan2(m[1], m[0]) : 0; this.q = m[2] || m[3] ? Math.atan2(-m[2] * d, m[3] * d) : 0; this.S.dirty = true;
  }
  fit() { this.moved = true; this.S.dirty = true; const { sx, sy, r, q } = this; this.m = r || q ? [sx * Math.cos(r), sx * Math.sin(r), -sy * Math.sin(q), sy * Math.cos(q), this.x, this.y] : [sx, 0, 0, sy, this.x, this.y]; }
  world() { return this.parent ? mul(this.parent.world(), this.m) : this.m; }
  bounds(m, b) { return box(b, m, this.char.box); }
  child() {}
  target() { return this.parent ? this.parent.target() + '.' + this.name : '_level0'; }
  kill() { this.dead = true; this.S.dirty = true; if (this.mask) this.mask.masks = null; if (this.masks) this.masks.mask = null; }
  drop() { this.kill(); this.parent?.take(this); }
  toString() { return this.target(); }
}

export class Clip extends Node {
  constructor(...a) { super(...a); this.isClip = true; this.kids = new Map(); this.by = new Map(); this.frame = -1; this.playing = true; this.art = null; this.list = null; }
  get order() { return this.list ??= [...this.kids.values()].sort((a, b) => a.depth - b.depth); } // do fundo para a frente
  child(k) { const n = this.by.get(k); return n && !n.dead ? n.o ?? undefined : k === '_level0' ? vm.root : undefined; }
  names() { return [...this.by].filter(([, n]) => n.o).map(([k]) => k); }
  put(n) { this.kids.get(n.depth)?.drop(); this.kids.set(n.depth, n); if (n.name && !this.by.has(n.name)) this.by.set(n.name, n); this.list = null; this.S.dirty = true; }
  take(n) { if (this.kids.get(n.depth) === n) this.kids.delete(n.depth); if (this.by.get(n.name) === n) { this.by.delete(n.name); for (const k of this.kids.values()) if (k.name === n.name) { this.by.set(n.name, k); break; } } this.list = null; this.S.dirty = true; }
  bounds(m, b) { for (const n of this.order) if (!n.clip) b = n.bounds(mul(m, n.m), b); for (const l of this.art ?? []) for (const p of l.paths) for (const s of p) for (let i = 0; i < s.length; i += 2) b = grow(b, ...pt(m, s[i], s[i + 1])); return b; }
  kill() { if (this.dead) return; call(this.o.onUnload, this.o); for (const n of [...this.kids.values()]) n.kill(); super.kill(); const S = this.S; S.live.delete(this); if (S.over === this) S.over = null; if (S.pressed === this) S.pressed = null; if (S.drag?.n === this) S.drag = null; }
}

export class Text extends Node {
  constructor(S, char, ...a) {
    super(S, char, ...a); const c = char; Object.assign(this, { w: c.box[1] - c.box[0], h: c.box[3] - c.box[2], ox: c.box[0], oy: c.box[2], scroll: 1, lay: null, auto: c.autosize ? 'left' : 'none', shrink: 'none', valign: 'none', wrap: c.wrap, html: c.html });
    this.fmt = { color: c.color, size: c.size, bold: false, align: ['left', 'right', 'center', 'justify'][c.align] ?? 'left', left: c.left, right: c.right, leading: c.leading };
    this.setText(c.text, c.html); const o = this.o = this.parent.past?.get(this.name) ?? Object.create(TP); o[CLIP] = this; o.type = c.readonly ? 'dynamic' : 'input'; o.selectable = !c.noselect;
  }
  // Na linha do tempo, um quadro pode trocar o texto por outro de mesmo nome: as referências guardadas pela tela passam a valer para o novo.
  drop() { if (this.entry && this.name) (this.parent.past ??= new Map()).set(this.name, this.o); super.drop(); }
  setText(s, html) { this.raw = String(s ?? ''); this.isHtml = html; this.runs = html ? markup(this.raw, this.fmt) : [{ ...this.fmt, t: this.raw.replace(/\r\n?/g, '\n') }]; this.changed(); }
  get plain() { return this.runs.map(r => r.t).join(''); }
  changed() {
    this.lay = null; this.S.dirty = true; if (this.auto === 'none') return; const { tw, th } = this.layout();
    if (!this.wrap) { const w = Math.ceil(tw) + 4; this.x += this.auto === 'right' ? this.w - w : this.auto === 'center' ? (this.w - w) / 2 : 0; this.w = w; this.m = [...this.m.slice(0, 4), this.x, this.y]; } this.h = Math.ceil(th) + 4;
  }
  bounds(m, b) { return box(b, m, [this.ox, this.ox + this.w, this.oy, this.oy + this.h]); }
  // Quebra em linhas; cada linha guarda os trechos já com a posição. "shrink" e "fit" reduzem a letra até caber.
  layout() {
    if (this.lay) return this.lay; const g = pen(), W = this.w - 4 - this.fmt.left - this.fmt.right, wide = t => g.measureText(t).width;
    const build = k => {
      const lines = []; let L; const open = r => { L = { s: [], w: 0, size: 0, align: r?.align ?? this.fmt.align }; lines.push(L); }; open(this.runs[0]);
      const put = (t, r) => { const w = wide(t), e = L.s.at(-1); if (e?.r === r) { e.t += t; } else L.s.push({ t, r, x: L.w }); L.w += w; L.size = Math.max(L.size, r.size * k); L.align = r.align; };
      for (const r of this.runs) {
        g.font = font(r, k);
        (this.char.password ? '*'.repeat(r.t.length) : r.t).split('\n').forEach((para, i) => {
          if (i) open(r); if (!para) { L.size ||= r.size * k; return; } if (!this.wrap) return put(para, r);
          for (let word of para.match(/ *[^ ]+| +$/g) ?? []) {
            if (L.w && L.w + wide(word) > W) { open(r); word = word.trimStart(); }
            while (word.length > 1 && wide(word) > W) { let n = 1; while (n < word.length - 1 && wide(word.slice(0, n + 1)) <= W) n++; put(word.slice(0, n), r); open(r); word = word.slice(n); }
            put(word, r);
          }
        });
      }
      let y = 0, tw = 0; for (const l of lines) { l.y = y; l.up = l.size * .905; y += l.size * 1.117 + (l === lines.at(-1) ? 0 : this.fmt.leading); tw = Math.max(tw, l.w); } return { lines, tw, th: y, k };
    };
    let k = 1, l = build(1); if (this.shrink !== 'none' && this.auto === 'none') while (k > .4 && (l.tw > this.w - 4 || l.th > this.h - 2)) l = build(k -= .05);
    return this.lay = l;
  }
  get fits() { const { lines } = this.layout(), from = this.scroll - 1, y0 = lines[from]?.y ?? 0; let n = 0; for (let i = from; i < lines.length && lines[i].y + lines[i].size - y0 <= this.h - 2; i++) n++; return Math.max(1, n); }
}
// Arial é a fonte que o fontconfig.txt do cliente manda usar.
export const font = (r, k = 1) => `${r.italic ? 'italic ' : ''}${r.bold ? 'bold ' : ''}${Math.max(1, r.size * k)}px Arial, "Arial Unicode MS", sans-serif`;
let pen_; export const pen = () => pen_ ??= surface(1, 1).getContext('2d');
const ENT = { lt: '<', gt: '>', amp: '&', quot: '"', apos: "'", nbsp: '\u00a0' };
function markup(s, base) {
  const out = [], st = [base]; let para = false;
  for (const m of s.matchAll(/<(\/?)([a-z]+)((?:\s+[a-z]+\s*=\s*(?:'[^']*'|"[^"]*"|[^\s>]+))*)\s*\/?>|([^<]+|<)/gi)) {
    if (m[4] !== undefined) { out.push({ ...st.at(-1), t: m[4].replace(/\r\n?/g, '\n').replace(/&(#x?[\da-f]+|\w+);/gi, (a, e) => e[0] === '#' ? String.fromCodePoint(/x/i.test(e[1]) ? parseInt(e.slice(2), 16) : +e.slice(1)) : ENT[e] ?? a) }); continue; }
    const tag = m[2].toLowerCase(), at = k => new RegExp(`\\b${k}\\s*=\\s*(?:'([^']*)'|"([^"]*)"|([^\\s>]+))`, 'i').exec(m[3])?.slice(1).find(x => x !== undefined);
    if (tag === 'br') { out.push({ ...st.at(-1), t: '\n' }); continue; }
    if (m[1]) { if (st.length > 1) st.pop(); if (tag === 'p') para = true; continue; }
    const f = { ...st.at(-1) }; if (tag === 'p') { if (para) out.push({ ...f, t: '\n' }); para = false; f.align = at('align')?.toLowerCase() ?? f.align; } if (tag === 'b') f.bold = true; if (tag === 'i') f.italic = true;
    if (tag === 'font') { const c = at('color'), z = at('size'); if (c) f.color = rgb(parseInt(c.replace('#', ''), 16) || 0); if (z) f.size = /^[+-]/.test(z) ? f.size + +z : +z || f.size; } st.push(f);
  }
  return out.length ? out : [{ ...base, t: '' }];
}

const base = name => name.split(/[\\/]/).pop().replace(/\.(swf|gfx|ozg)$/i, '');
const HAND = ['onPress', 'onRelease', 'onReleaseOutside', 'onRollOver', 'onRollOut', 'onDragOver', 'onDragOut'], isButton = o => HAND.some(k => typeof o[k] === 'function');

export class Stage {
  constructor({ canvas, fetchMovie, fetchImage, fetchPicture, external = () => {}, scale = 1, fps = 24 }) {
    Object.assign(this, { canvas, fetchMovie, fetchImage, fetchPicture, external, scale, fps, w: 1024, h: 768, dirty: true, live: new Set(), fresh: [], queue: [], timers: new Map(), nt: 0, clock: 0, last: 0, over: null, pressed: null, mouse: [-1, -1], keys: new Set(), key: 0, ascii: 0, focus: null, movies: new Map(), drag: null, listeners: { Key: new Set(), Mouse: new Set(), Stage: new Set(), Selection: new Set() }, tint: new Map(), draws: 0, hidden: null, typing: null, fit: 1, pan: [0, 0] }); // fit: pixels da página por unidade; pan: quanto a lupa do celular está deslocada
    vm.goto = (o, how, f) => this.go(o[CLIP], how, f); library(this);
    const root = this.root = new Clip(this, { type: 'sprite', frames: [[]], labels: new Map() }, null, null, 0, '_level0'); root.o = Object.create(CP); root.o[CLIP] = root; root.frame = 0; vm.root = root.o; this.live.add(root);
  }
  // Fração da tela do jogo em unidades do palco.
  px(f) { return f * this.w + (this.zoom > 1 ? (f * innerWidth + this.pan[0]) / this.fit - f * this.w : 0); }
  py(f) { return f * this.h + (this.zoom > 1 ? (f * innerHeight + this.pan[1]) / this.fit - f * this.h : 0); }
  resize(w, h) { this.w = Math.round(w); this.h = Math.round(h); this.dirty = true; this.tell('Stage', 'onResize'); this.flush(); }

  // O nome vem como "frame\\main.swf"; o arquivo é o .ozg de mesmo nome. Os atlas dele são pedidos junto.
  movie(name) {
    const key = base(name).toLowerCase();
    if (!this.movies.has(key)) this.movies.set(key, (async () => {
      const mv = parse(await inflate(await this.fetchMovie(base(name)))); Object.assign(mv, { name: key, names: new Map([...mv.exports].map(([k, v]) => [v, k])), classes: new Map(), pics: new Map(), codes: new Map() });
      await Promise.all([...mv.atlas.values()].map(a => this.pic(a))); return mv;
    })());
    return this.movies.get(key);
  }
  pic(a) { return a.wait ??= this.fetchImage(a.file).then(c => { // o .ozd pode ter lados maiores (potência de dois) que o tamanho declarado
    if (a.w && (c.width !== a.w || c.height !== a.h)) { const s = surface(a.w, a.h), g = s.getContext('2d'); g.imageSmoothingQuality = 'high'; g.drawImage(c, 0, 0, a.w, a.h); c = s; } a.src = c; this.dirty = true; }, e => fail(e, 'imagem ' + a.file)); }
  // Imagem ou recorte de atlas; uma imagem solta só é baixada quando alguém a usa.
  img(mv, id) {
    let p = mv.pics.get(id); if (!p) {
      const c = mv.chars.get(id), a = c?.type === 'part' ? mv.atlas.get(c.img) ?? mv.chars.get(c.img) : c?.type === 'image' ? c : null; if (!a) return null;
      p = { get src() { return a.src; }, x: c.l ?? 0, y: c.t ?? 0, w: c.w ?? c.r - c.l, h: c.h ?? c.b - c.t }; mv.pics.set(id, p); this.pic(a);
    }
    return p;
  }
  code(mv, a, e) { let c = mv.codes.get(a); if (!c) mv.codes.set(a, c = decode(mv.code, a, e)); return c; }

  // ---- linha do tempo. snap: o que há em cada profundidade no quadro f.
  snap(char, f) {
    const list = char.snaps ??= []; let cur = list.at(-1) ?? new Map();
    for (let i = list.length; i <= f; i++) {
      cur = new Map(cur);
      for (const t of char.frames[i]) {
        if (t.op === 'remove') cur.delete(t.depth);
        else if (t.op === 'place') { const o = t.move ? cur.get(t.depth) : null; if (t.move && !o) continue; cur.set(t.depth, { id: t.id ?? o?.id, born: t.id !== undefined ? t : o?.born, m: t.m ?? o?.m ?? ID, cx: t.cx ?? o?.cx ?? NOCX, name: t.name ?? o?.name, clip: t.clip ?? o?.clip ?? 0, events: t.events ?? o?.events, filters: t.filters ?? o?.filters }); }
      }
      list.push(cur);
    }
    return list[f];
  }
  show(c, f) {
    const s = this.snap(c.char, f); c.frame = f;
    for (const n of [...c.kids.values()]) if (n.entry && s.get(n.depth - BASE)?.born !== n.entry.born) n.drop();
    for (const [d, e] of s) {
      const n = c.kids.get(d + BASE); if (!n) { this.spawn(c.mv, e.id, c, d + BASE, e.name, e); continue; } if (!n.entry || n.entry === e) continue;
      if (!n.moved && n.entry.m !== e.m) n.place(e.m); if (!n.tinted) n.cx = e.cx; n.entry = e; this.dirty = true;
    }
    for (const t of c.char.frames[f]) if (t.op === 'code') this.queue.push(() => { if (!c.dead) exec(this.code(c.mv, t.a, t.e), c.o); });
  }
  // Cria um personagem da biblioteca. Os filhos do primeiro quadro já existem quando o construtor roda, e o do pai roda antes do deles.
  // Cada tela traz a sua cópia de MUDefines, de versões diferentes, e o código só cria a classe se ela não existir. A cópia com mais constantes é a mais nova e prevalece; as outras só completam. Assim a ordem de chegada, que varia com a rede, não muda nada.
  define(run) {
    const home = G.Common?.Global, old = home?.MUDefines; if (!old) { run(); const now = G.Common?.Global?.MUDefines; if (now) this.newest = Object.keys(now).length; return; }
    delete home.MUDefines; run(); const now = home.MUDefines; home.MUDefines = old; if (!now || now === old) return;
    const n = Object.keys(now).length, newer = n > this.newest; if (newer) this.newest = n; for (const k of Object.keys(now)) if (newer || !Object.hasOwn(old, k)) old[k] = now[k];
  }
  spawn(mv, id, parent, depth, name, entry, init) {
    const c = mv.chars.get(id), K = { shape: Node, edit: Text, sprite: Clip }[c?.type]; if (!K) return null;
    const outer = this.ctors; this.ctors ??= []; const n = new K(this, c, mv, parent, depth, name || (K === Node ? '' : 'instance' + ++this.nt));
    if (entry) { n.entry = entry; n.place(entry.m); n.cx = entry.cx; n.clip = entry.clip; n.filters = entry.filters; }
    if (K === Clip) {
      const k = mv.classes.get(mv.names.get(id)); n.o = Object.create(k?.prototype ?? CP); n.o[CLIP] = n; parent.put(n); this.live.add(n); this.fresh.push(n);
      this.ctors.push(() => { if (n.dead) return; this.event(n, 0x40200); if (init) for (const p in init) set(n.o, p, init[p]); if (k) call(k, n.o); });
      this.show(n, 0);
    } else parent.put(n);
    if (!outer) { while (this.ctors.length) this.ctors.shift()(); this.ctors = null; } return n;
  }
  blank(parent, name, depth, mv = parent.mv) { const old = parent === this.root && parent.kids.get(depth); if (old) throw new Error(`camada ${depth}: ${name} apagaria ${old.name}`); const n = new Clip(this, { type: 'sprite', frames: [[]], labels: new Map() }, mv, parent, depth, name); n.o = Object.create(CP); n.o[CLIP] = n; n.frame = 0; parent.put(n); this.live.add(n); return n; }
  event(n, mask) { for (const e of n.entry?.events ?? []) if (e.mask & mask) exec(this.code(n.mv, e.a, e.e), n.o); }
  go(n, how, f) {
    if (!n?.isClip || n.dead) return; const last = n.char.frames.length;
    if (how === 'next') f = n.frame + 2; if (how === 'prev') f = n.frame;
    if (f !== undefined) { const l = typeof f === 'string' ? n.char.labels.get(f) ?? (f.trim() ? Math.trunc(+f) : NaN) : Math.trunc(+f); if (Number.isNaN(l)) return; const t = Math.max(1, Math.min(last, l)) - 1; if (t !== n.frame) { this.show(n, t); this.flush(); } }
    n.playing = how === 'play';
  }
  flush() { if (this.running) return; this.running = true; try { for (let i = 0; this.queue.length && i < 1e5; i++) this.queue.shift()(); } finally { this.running = false; } }

  load(url, target, loader) {
    const tell = (k, ...a) => { for (const l of [...loader?.on ?? []]) call(get(l, k), l, ...a); };
    if (/\.(ozp|png|jpe?g)$/i.test(url)) return this.fetchPicture(url).then(c => { // imagem solta no lugar de um filme
      if (target.dead) return; for (const k of [...target.kids.values()]) k.drop(); const { width: w, height: h } = c;
      target.art = [{ fill: { bitmap: { src: c, x: 0, y: 0, w, h }, m: ID, scaled: true }, paths: [[[0, 0, w, 0], [w, 0, w, h], [w, h, 0, h], [0, h, 0, 0]]] }]; this.dirty = true;
    }).catch(e => { fail(e, 'imagem ' + url); });
    return this.movie(url).then(mv => {
      if (target.dead) return; tell('onLoadStart', target.o); for (const k of [...target.kids.values()]) k.drop();
      if (!mv.ready) { mv.ready = true; const boot = this.blank(target, '__init', 1048575, mv); for (const [, a, e] of mv.init) this.define(() => exec(this.code(mv, a, e), boot.o)); boot.drop(); }
      target.mv = mv; target.char = mv.root; target.playing = true; this.fresh.push(target); this.ctors = []; this.show(target, 0); while (this.ctors.length) this.ctors.shift()(); this.ctors = null; this.flush();
      (this.after ??= []).push(() => { tell('onLoadProgress', target.o, 1, 1); tell('onLoadComplete', target.o, 200); tell('onLoadInit', target.o); }); this.dirty = true;
    }).catch(e => { fail(e, 'filme ' + url); tell('onLoadError', target.o, String(e), 0); });
  }

  // ---- passo do tempo: chamado a cada quadro do jogo; as telas andam no ritmo do arquivo base (24 por segundo)
  advance(now) {
    this.clock += Math.min(250, now - (this.last || now)); this.last = now; const step = 1000 / this.fps;
    for (const [k, t] of [...this.timers]) if (now >= t.at && this.timers.has(k)) { t.at = now + t.ms; if (t.once) this.timers.delete(k); call(t.f, t.self, ...t.a); }
    for (let n = 0; this.clock >= step; n++) { if (n === 3) { this.clock = 0; break; } this.clock -= step; this.tick(); }
    this.flush(); if (this.dirty) this.render();
  }
  tick() {
    const born = this.fresh; this.fresh = []; for (const c of born) if (!c.dead) { this.event(c, 1); call(c.o.onLoad, c.o); }
    const done = this.after; this.after = null; for (const f of done ?? []) f();
    for (const c of [...this.live]) {
      if (c.dead || c.o.noAdvance === true) continue; const total = c.char.frames.length;
      if (total > 1 && c.playing && !born.includes(c)) this.show(c, (c.frame + 1) % total);
      this.event(c, 2); const f = c.o.onEnterFrame; if (typeof f === 'function') call(f, c.o);
    }
    this.flush();
  }

  // ---- desenho
  render() {
    this.dirty = false; this.draws++; const g = this.g ??= this.canvas.getContext('2d'); g.setTransform(1, 0, 0, 1, 0, 0); g.clearRect(0, 0, this.canvas.width, this.canvas.height); g.imageSmoothingQuality = 'high'; this.top = [];
    this.draw(g, this.root, [this.scale, 0, 0, this.scale, 0, 0], NOCX, null); for (const [n, m, x] of this.top) this.draw(g, n, m, x, null, true);
  }
  draw(g, n, m, cx, W, top) {
    if (!n.visible || n.masks) return; if (!top && n.o?.topmostLevel === true) { this.top.push([n, m, cx]); return; }
    m = mul(m, n.m); cx = mulcx(cx, n.cx); if (cx[3] <= 0 && cx[7] <= 0) return; if (W) W = { ...W, acc: mul(W.acc, n.m) };
    if (n.mask) { g.save(); g.setTransform(1, 0, 0, 1, 0, 0); g.clip(silhouette(n.mask, mul([this.scale, 0, 0, this.scale, 0, 0], n.mask.world()), new Path2D())); }
    if (n instanceof Text) this.write(g, n, m, cx);
    else if (!n.isClip) this.shape(g, n.mv, n.char.layers, m, cx, W);
    else {
      const s = n.o.scale9Grid, gr = s ? [s.x, s.x + s.width, s.y, s.y + s.height] : n.char.grid; if (gr && !W && (n.sx !== 1 || n.sy !== 1) && n.sx > 0 && n.sy > 0 && !n.r && !n.q) W = nine(n, m, gr);
      if (n.art) this.shape(g, n.mv, n.art, m, cx, W);
      const open = [];
      for (const k of n.order) {
        while (open.length && k.depth > open.at(-1)) { g.restore(); open.pop(); }
        if (k.clip) { g.save(); g.setTransform(1, 0, 0, 1, 0, 0); g.clip(silhouette(k, mul(m, k.m), new Path2D())); open.push(k.clip + BASE); } else this.draw(g, k, m, cx, W);
      }
      while (open.length) { g.restore(); open.pop(); }
    }
    if (n.mask) g.restore();
  }
  shape(g, mv, layers, m, cx, W) {
    if (W) m = W.m; const alpha = Math.max(0, Math.min(1, cx[3] + cx[7] / 255));
    for (const l of layers) {
      g.setTransform(...m); const f = l.fill, r = flat(l);
      if (l.line) { if (!W) { g.lineWidth = Math.max(l.line.w, 1 / Math.hypot(m[0], m[1])); g.strokeStyle = css(l.line.color, cx); g.lineJoin = g.lineCap = 'round'; g.stroke(route(l)); } continue; }
      if (f.color) { g.fillStyle = css(f.color, cx); if (r) { const q = W ? W.rect(r) : r; g.fillRect(q[0], q[1], q[2] - q[0], q[3] - q[1]); } else g.fill(W ? bend(l, W) : route(l), 'evenodd'); continue; }
      if (f.gradient) {
        const a = pt(f.m, -819.2, 0), b = pt(f.m, 819.2, 0), c = pt(f.m, 0, 0), s = f.radial ? g.createRadialGradient(...c, 0, ...c, Math.hypot(b[0] - c[0], b[1] - c[1])) : g.createLinearGradient(...a, ...b);
        for (const [o, k] of f.gradient) s.addColorStop(o, css(k, cx)); g.fillStyle = s; g.fill(W ? bend(l, W) : route(l), 'evenodd'); continue;
      }
      const im = f.bitmap ?? this.img(mv, f.image); if (!im?.src) continue; const src = this.coloured(im, cx), M = f.scaled ? f.m : [f.m[0] / 20, f.m[1] / 20, f.m[2] / 20, f.m[3] / 20, f.m[4], f.m[5]]; g.globalAlpha = alpha; g.imageSmoothingEnabled = f.smooth !== false;
      if (!r || Math.abs(M[1]) + Math.abs(M[2]) > 1e-3 || M[0] <= 0 || M[3] <= 0) this.tile(g, src, im, M, l, W);
      else for (const [x0, y0, x1, y1] of W ? W.cut(r) : [r]) {
        const u0 = (x0 - M[4]) / M[0], v0 = (y0 - M[5]) / M[3], u1 = (x1 - M[4]) / M[0], v1 = (y1 - M[5]) / M[3]; if (f.repeat && (u0 < -1 || v0 < -1 || u1 > im.w + 1 || v1 > im.h + 1)) { this.tile(g, src, im, M, l, W); break; }
        const d = W ? W.rect([x0, y0, x1, y1]) : [x0, y0, x1, y1], ew = (d[2] - d[0]) / (u1 - u0), eh = (d[3] - d[1]) / (v1 - v0), a0 = Math.max(0, u0), b0 = Math.max(0, v0), a1 = Math.min(im.w, u1), b1 = Math.min(im.h, v1); if (a1 <= a0 || b1 <= b0) continue;
        const X = d[0] + (a0 - u0) * ew, Y = d[1] + (b0 - v0) * eh, w = (a1 - a0) * ew, h = (b1 - b0) * eh;
        if (m[1] || m[2]) g.drawImage(src.c, src.x + a0, src.y + b0, a1 - a0, b1 - b0, X, Y, w, h);
        else { // encosta as bordas em pixels inteiros: peças vizinhas não deixam fresta
          const l = snap(m[0] * X + m[4]), t = snap(m[3] * Y + m[5]), r = snap(m[0] * (X + w) + m[4]), b = snap(m[3] * (Y + h) + m[5]);
          g.setTransform(m[0] < 0 ? -1 : 1, 0, 0, m[3] < 0 ? -1 : 1, l, t); g.drawImage(src.c, src.x + a0, src.y + b0, a1 - a0, b1 - b0, 0, 0, Math.max(1, Math.abs(r - l)), Math.max(1, Math.abs(b - t))); g.setTransform(...m);
        }
      }
      g.globalAlpha = 1;
    }
  }
  tile(g, src, im, M, l, W) {
    const p = W ? bend(l, W) : route(l); g.save();
    if (l.fill.repeat) { if (!src.cut) { src.cut = surface(im.w, im.h); src.cut.getContext('2d').drawImage(src.c, src.x, src.y, im.w, im.h, 0, 0, im.w, im.h); } const t = g.createPattern(src.cut, 'repeat'); t.setTransform(new DOMMatrix(M)); g.fillStyle = t; g.fill(p, 'evenodd'); }
    else { g.clip(p, 'evenodd'); g.transform(...M); g.drawImage(src.c, src.x, src.y, im.w, im.h, 0, 0, im.w, im.h); }
    g.restore();
  }
  // Cor multiplicada ou somada: guarda a versão tingida da imagem.
  coloured(im, cx) {
    if (cx[0] === 1 && cx[1] === 1 && cx[2] === 1 && !cx[4] && !cx[5] && !cx[6]) return im.raw ??= { c: im.src, x: im.x, y: im.y };
    const q = [0, 1, 2].map(i => Math.round(cx[i] * 32) / 32).concat([4, 5, 6].map(i => Math.round(cx[i] / 8) * 8)); im.key ??= ++this.nt; const k = im.key + ':' + q; let t = this.tint.get(k); if (t) return t;
    const c = surface(im.w, im.h), g = c.getContext('2d'); g.drawImage(im.src, im.x, im.y, im.w, im.h, 0, 0, im.w, im.h); const d = g.getImageData(0, 0, c.width, c.height), p = d.data;
    for (let i = 0; i < p.length; i += 4) for (let j = 0; j < 3; j++) p[i + j] = p[i + j] * q[j] + q[j + 3]; g.putImageData(d, 0, 0); t = { c, x: 0, y: 0 }; if (this.tint.size > 96) this.tint.delete(this.tint.keys().next().value); this.tint.set(k, t); return t;
  }
  write(g, n, m, cx) {
    if (n === this.hidden) return; const { lines, th, k } = n.layout(), y0 = lines[n.scroll - 1]?.y ?? 0, clip = lines.length > 1 || lines[0].w > n.w; g.setTransform(...m); if (clip) { g.save(); g.beginPath(); g.rect(n.ox, n.oy, n.w, n.h); g.clip(); }
    const dy = n.valign === 'center' ? Math.max(0, (n.h - th) / 2 - 2) : n.valign === 'bottom' ? Math.max(0, n.h - th - 4) : 0, fx = n.filters?.filter(f => f.shadow) ?? []; g.textBaseline = 'alphabetic'; g.lineJoin = 'round';
    for (const l of lines.slice(n.scroll - 1)) {
      const y = n.oy + 2 + dy + l.y - y0 + l.up, x = n.ox + 2 + n.fmt.left + (l.align === 'center' ? (n.w - 4 - l.w) / 2 : l.align === 'right' ? n.w - 4 - l.w - n.fmt.right : 0); if (y - l.up > n.oy + n.h) break;
      for (const s of l.s) {
        g.font = font(s.r, k); for (const f of fx) { g.strokeStyle = g.fillStyle = css(f.shadow, [1, 1, 1, cx[3], 0, 0, 0, 0]); if (f.blur > 0) { g.lineWidth = Math.min(4, f.blur); g.strokeText(s.t, x + s.x + f.x, y + f.y); } else g.fillText(s.t, x + s.x + f.x, y + f.y); }
        g.fillStyle = css(s.r.color, cx); g.fillText(s.t, x + s.x, y);
      }
    }
    if (clip) g.restore();
  }

  // ---- mouse e teclado. x e y em unidades do palco.
  inside(n, m, x, y) {
    if (n instanceof Text) { const i = inv(m); if (!i) return false; const [a, b] = pt(i, x, y); return a >= n.ox && b >= n.oy && a <= n.ox + n.w && b <= n.oy + n.h; }
    return n.isClip ? touch(n.art, m, x, y) || n.order.some(k => k.visible && !k.clip && this.inside(k, mul(m, k.m), x, y)) : touch(n.char.layers, m, x, y);
  }
  // O que está mais à frente sob o ponto: button recebe o clique; solid é o que se vê ali.
  pick(n, m, x, y) {
    if (!n.visible || n.masks || n.o?.hitTestDisable === true) return null; m = mul(m, n.m); if (n.mask && !this.inside(n.mask, n.mask.world(), x, y)) return null;
    if (!n.isClip) return this.inside(n, m, x, y) ? { button: n instanceof Text && n.o.type === 'input' ? n : null, solid: n } : null;
    const btn = n.o.enabled !== false && isButton(n.o), area = n.o.hitArea?.[CLIP]; if (area && btn) return this.inside(area, area.world(), x, y) ? { button: n, solid: n } : null;
    const cut = n.order.filter(k => k.clip).map(k => [k.depth, k.clip + BASE, this.inside(k, mul(m, k.m), x, y)]);
    let words = null; // texto ou desenho sem função não impede o clique no botão irmão que está atrás dele, como no Flash; já uma janela sempre cobre a de trás
    for (let i = n.order.length; i--;) { const k = n.order[i]; if (k.clip || cut.some(([a, b, ok]) => !ok && k.depth > a && k.depth <= b)) continue; const h = this.pick(k, m, x, y); if (h && !h.button && !btn && (!k.isClip || n !== this.root)) { words ??= h; continue; } if (h && words && !h.button) return words; if (h) return btn ? { button: n, solid: h.solid } : h; }
    return words ?? (touch(n.art, m, x, y) ? { button: btn ? n : null, solid: n } : null);
  }
  hit() {
    const tops = [], scan = (n, m) => { if (!n.visible) return; m = mul(m, n.m); for (const k of n.order) if (k.isClip) { if (k.o.topmostLevel === true) tops.push([k, m]); scan(k, m); } }; scan(this.root, ID);
    for (let i = tops.length; i--;) { const h = this.pick(...tops[i], ...this.mouse); if (h) return h; } return this.pick(this.root, ID, ...this.mouse);
  }
  tell(who, k, ...a) { for (const l of [...this.listeners[who]]) call(get(l, k), l, ...a); }
  each(k, ...a) { for (const c of [...this.live]) if (typeof c.o[k] === 'function' && !this.listeners.Mouse.has(c.o)) call(c.o[k], c.o, ...a); }
  move(x, y) {
    this.mouse = [x, y];
    if (this.drag) { const { n, dx, dy, lim } = this.drag, i = inv(n.parent.world()); if (i) { let [a, b] = pt(i, x, y); a += dx; b += dy; if (lim) { a = Math.max(lim[0], Math.min(lim[2], a)); b = Math.max(lim[1], Math.min(lim[3], b)); } n.x = a; n.y = b; n.fit(); } }
    const h = this.hit(), b = h?.button?.isClip ? h.button : null; this.solid = h?.solid ?? null;
    if (b !== this.over) { const old = this.over, p = this.pressed; this.over = b; if (old && !old.dead && (!p || p === old)) call(old.o[p ? 'onDragOut' : 'onRollOut'], old.o, 0, 0); if (b && (!p || p === b)) call(b.o[p ? 'onDragOver' : 'onRollOver'], b.o, 0, 0); }
    this.tell('Mouse', 'onMouseMove', 0, x, y); this.each('onMouseMove'); this.flush(); return !!this.solid;
  }
  down(x, y, button = 0) {
    this.move(x, y); const h = this.hit(), t = h?.solid.o ?? h?.solid.parent?.o; if (h?.button instanceof Text) this.focusOn(h.button.o); else if (this.focus instanceof Text) this.focusOn(null);
    this.tell('Mouse', 'onMouseDown', button, t, 0, x, y); this.each('onMouseDown', button, t);
    if (this.over && !this.over.dead) { this.pressed = this.over; call(this.over.o[button ? 'onPressAux' : 'onPress'], this.over.o, 0, 0, button); } this.flush(); return !!h;
  }
  up(x, y, button = 0) {
    this.move(x, y); const p = this.pressed, aux = button ? 'Aux' : '', h = this.hit(); this.pressed = null; this.tell('Mouse', 'onMouseUp', button, h?.solid.o ?? h?.solid.parent?.o, 0, x, y); this.each('onMouseUp', button);
    if (p && !p.dead) { if (p === this.over) call(p.o['onRelease' + aux], p.o, 0, 0, button); else { call(p.o['onReleaseOutside' + aux], p.o, 0, button); if (this.over) call(this.over.o.onRollOver, this.over.o, 0, 0); } } this.move(x, y); return !!h || !!p;
  }
  wheel(x, y, delta) { this.move(x, y); const h = this.hit(); if (!h) return false; this.tell('Mouse', 'onMouseWheel', delta, h.solid.o ?? h.solid.parent.o); this.flush(); return true; }
  press(code, down, char = 0) { this.key = code; this.ascii = char; if (down) this.keys.add(code); else this.keys.delete(code); this.tell('Key', down ? 'onKeyDown' : 'onKeyUp', 0); this.flush(); }
  type(text) { const n = this.focus; if (!(n instanceof Text)) return; n.setText(text, false); this.hear(n, 'onChanged'); this.flush(); }
  hear(n, k) { call(get(n.o, k), n.o, n.o); for (const l of [...n.heard ?? []]) call(get(l, k), l, n.o); }
  focusOn(o) {
    const n = o?.[CLIP] ?? null, old = this.focus; if (n === old) return; this.focus = n; this.dirty = true;
    if (old && !old.dead) call(get(old.o, 'onKillFocus'), old.o, o ?? null); if (n) call(get(n.o, 'onSetFocus'), n.o, old?.o ?? null); this.tell('Selection', 'onSetFocus', old?.o ?? null, o ?? null, 0);
    this.typing?.(n instanceof Text && n.o.type === 'input' ? n : null);
  }
}

// Pixel inteiro; os 32 avos absorvem a diferença mínima entre bordas que deveriam ser iguais.
const snap = v => Math.round(Math.round(v * 32) / 32);

// ---- caminhos
function touch(layers, m, x, y) { const i = layers && inv(m); if (!i) return false; const [a, b] = pt(i, x, y); return layers.some(l => { if (!l.fill) return false; const r = flat(l); return r ? a >= r[0] && b >= r[1] && a <= r[2] && b <= r[3] : pen().isPointInPath(route(l), a, b, 'evenodd'); }); }
function silhouette(n, m, out) {
  if (n instanceof Text) { const p = new Path2D(); p.rect(n.ox, n.oy, n.w, n.h); out.addPath(p, new DOMMatrix(m)); return out; }
  for (const l of (n.isClip ? n.art : n.char.layers) ?? []) if (l.fill) out.addPath(route(l), new DOMMatrix(m)); if (n.isClip) for (const k of n.order) silhouette(k, mul(m, k.m), out); return out;
}
const trace = (l, f) => { const p = new Path2D(); for (const c of l.paths) { if (!c.length) continue; p.moveTo(...f(c[0][0], c[0][1])); for (const s of c) s.length === 4 ? p.lineTo(...f(s[2], s[3])) : p.quadraticCurveTo(...f(s[2], s[3]), ...f(s[4], s[5])); if (l.fill) p.closePath(); } return p; };
const route = l => l.path ??= trace(l, (x, y) => [x, y]), bend = (l, W) => trace(l, (x, y) => W.point(x, y));
// Retângulo reto? Então a imagem é copiada direto, sem emenda visível entre as peças.
function flat(l) {
  if (l.flat !== undefined) return l.flat; l.flat = null; const c = l.fill && l.paths.length === 1 ? l.paths[0] : null, eq = (a, b) => Math.abs(a - b) < .06;
  if (!c || c.length < 4 || !c.every(s => s.length === 4 && (eq(s[0], s[2]) || eq(s[1], s[3])))) return null;
  let b = null; for (const s of c) b = grow(b, s[0], s[1]); if (c.every(s => (eq(s[0], b[0]) || eq(s[0], b[2]) || eq(s[1], b[1]) || eq(s[1], b[3]))) && Math.abs(c.reduce((a, s) => a + s[0] * s[3] - s[2] * s[1], 0)) / 2 > .995 * (b[2] - b[0]) * (b[3] - b[1]) - .5) l.flat = b; return l.flat;
}
// Escala de 9 partes: as bordas mantêm o tamanho e só o miolo estica.
function nine(n, m, g) {
  let b = null; for (const k of n.order) if (!k.clip) b = k.bounds(k.m, b); if (!b) return null;
  const axis = (a, z, g0, g1, s) => { const L = Math.max(0, g0 - a), R = Math.max(0, z - g1), k = Math.min(1, (z - a) * s / (L + R || 1)) / s, l = L * k, w = z - a - l - R * k; return v => v <= g0 ? a + (v - a) * k : v >= g1 ? z - (z - v) * k : a + l + (v - g0) / (g1 - g0) * w; };
  const fx = axis(b[0], b[2], g[0], g[1], n.sx), fy = axis(b[1], b[3], g[2], g[3], n.sy), split = (a, z, list) => { const c = [a, ...list.filter(v => v > a + .01 && v < z - .01).sort((p, q) => p - q), z]; return c.slice(1).map((v, k) => [c[k], v]); };
  return { m, acc: ID, point(x, y) { const [a, c] = pt(this.acc, x, y); return [fx(a), fy(c)]; }, rect(r) { return [...this.point(r[0], r[1]), ...this.point(r[2], r[3])]; },
    cut(r) { const i = inv(this.acc); if (!i || i[1] || i[2]) return [r]; const X = split(r[0], r[2], [g[0], g[1]].map(v => i[0] * v + i[4])); return split(r[1], r[3], [g[2], g[3]].map(v => i[3] * v + i[5])).flatMap(([y0, y1]) => X.map(([x0, x1]) => [x0, y0, x1, y1])); } };
}
