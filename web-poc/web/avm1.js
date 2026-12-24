// Máquina do ActionScript 2 (AVM1) para as telas GFx do cliente. Cobre as instruções que os arquivos .ozg usam.
import { Bits } from './swf.js';
const REG = ['this', 'arguments', 'super', '_root', '_parent', '_global'];

// Transforma o código de a até e em uma lista de instruções, com os saltos já apontando para o índice de destino.
export function decode(d, a, e, pool = { v: [] }) {
  const r = new Bits(d, a), out = [], at = new Map();
  while (r.p < e) {
    at.set(r.p, out.length); const op = r.u8(), n = op > 127 ? r.u16() : 0, end = r.p + n, i = { op }; out.push(i);
    if (op === 0x88) { pool.v = Array.from({ length: r.u16() }, () => r.str()); out.pop(); at.set(end, out.length); }
    else if (op === 0x96) {
      i.v = [];
      while (r.p < end) {
        const t = r.u8();
        i.v.push(t === 0 ? r.str() : t === 1 ? (r.p += 4, r.v.getFloat32(r.p - 4, true)) : t === 2 ? null : t === 3 ? undefined : t === 4 ? { reg: r.u8() } : t === 5 ? !!r.u8()
          : t === 6 ? (() => { const b = new DataView(new ArrayBuffer(8)); b.setUint32(4, r.u32(), true); b.setUint32(0, r.u32(), true); return b.getFloat64(0, true); })() : t === 7 ? r.u32() | 0 : pool.v[t === 8 ? r.u8() : r.u16()]);
      }
    }
    else if (op === 0x99 || op === 0x9d) i.to = end + r.s16();
    else if (op === 0x87) i.r = r.u8();
    else if (op === 0x81) i.frame = r.u16() + 1; else if (op === 0x8c) i.label = r.str(); else if (op === 0x9f) i.play = r.u8() & 1; else if (op === 0x83) i.url = [r.str(), r.str()]; else if (op === 0x94) i.to2 = [end + r.u16()];
    else if (op === 0x8f) { const f = r.u8(), t = r.u16(), c = r.u16(), z = r.u16(); i.catch = f & 4 ? { reg: r.u8() } : r.str(); i.has = f & 3; i.to2 = [end + t, end + t + c, end + t + c + z]; }
    else if (op === 0x9b) { i.name = r.str(); i.params = Array.from({ length: r.u16() }, () => ({ reg: 0, name: r.str() })); i.nreg = 0; i.pre = {}; i.flags = 0x2a; const s = r.u16(); i.body = decode(d, r.p, r.p + s, { v: pool.v }); r.p += s; continue; }
    else if (op === 0x8e) {
      i.name = r.str(); const np = r.u16(); i.nreg = r.u8(); const f = i.flags = r.u16(); i.params = Array.from({ length: np }, () => ({ reg: r.u8(), name: r.str() }));
      // this, arguments e super podem vir em registradores; _root, _parent e _global sempre que pedidos
      i.pre = {}; let k = 1; REG.forEach((name, j) => { const load = j < 3 ? f >> j * 2 & 1 : f >> [6, 7, 8][j - 3] & 1; if (load) i.pre[k++] = name; });
      const s = r.u16(); i.body = decode(d, r.p, r.p + s, { v: pool.v }); r.p += s; continue;
    }
    r.p = Math.max(end, r.p);
  }
  at.set(r.p, out.length); at.set(e, out.length); for (const i of out) if (i.to2) i.to2 = i.to2.map(p => { if (!at.has(p)) throw new Error('bloco cortado'); return at.get(p); }); else if (i.to != null) { if (!at.has(i.to)) throw new Error('salto para o meio de uma instrução'); i.to = at.get(i.to); }
  return out;
}

// Objetos do AS2 são objetos do JavaScript sem os protótipos dele: a cadeia de protótipos, os acessores e o for..in são os nativos.
export const CLIP = Symbol('clipe'), HOME = Symbol('dono'), MAKE = Symbol('cria');
export const OP = Object.create(null), FP = Object.create(OP), AP = Object.create(OP), SP = Object.create(OP), NP = Object.create(OP), BP = Object.create(OP);
export const G = Object.create(OP);
export const hide = (o, k, v) => { Object.defineProperty(o, k, { value: v, writable: true, configurable: true, enumerable: false }); return v; };
export const nat = f => { Object.setPrototypeOf(f, FP); delete f.name; delete f.length; return f; };
export const obj = (props, proto = OP) => Object.assign(Object.create(proto), props);
export const arr = list => Object.setPrototypeOf(Array.from(list), AP);
export const methods = (o, list) => { for (const k in list) hide(o, k, nat(list[k])); return o; };
export const klass = (name, proto, make, where = G) => { const f = nat(function () {}); f.prototype = proto; hide(proto, 'constructor', f); f[MAKE] = make; hide(where, name, f); return f; };
// Converte dados comuns do JavaScript para objetos do AS2.
export const lift = v => Array.isArray(v) ? arr(v.map(lift)) : v && typeof v === 'object' && Object.getPrototypeOf(v) === Object.prototype ? obj(Object.fromEntries(Object.entries(v).map(([k, x]) => [k, lift(x)]))) : v;

class Super { constructor(self, home) { this.self = self; this.home = home; } }
const own = (o, k) => Object.prototype.hasOwnProperty.call(o, k), isObj = o => o !== null && (typeof o === 'object' || typeof o === 'function');
export const vm = { root: null, clip: null, errors: [], trace: null, goto: null, depth: 0 };
export const fail = (e, where) => { if (vm.errors.length < 200) vm.errors.push(where + ': ' + (e?.stack ?? e)); };
// Chama uma função do AS2 vinda de fora, sem deixar um erro derrubar a tela inteira.
export const call = (f, self, ...a) => { if (typeof f !== 'function') return undefined; try { return f.apply(self, a); } catch (e) { fail(e, 'chamada'); return undefined; } };

export function get(o, k) {
  if (o === null || o === undefined) return undefined;
  switch (typeof o) { case 'string': return k === 'length' ? o.length : SP[k]; case 'number': return NP[k]; case 'boolean': return BP[k]; }
  if (o instanceof Super) return Reflect.get(Object.getPrototypeOf(o.home) ?? OP, k, o.self);
  if (k === '__proto__') return Object.getPrototypeOf(o) ?? undefined;
  const c = o[CLIP]; if (c !== undefined && !own(o, k)) { const kid = c.child(k); if (kid !== undefined) return kid; }
  return o[k];
}
export function set(o, k, v) {
  if (!isObj(o)) return; if (o instanceof Super) o = o.self;
  if (k === '__proto__') { if (isObj(v)) Object.setPrototypeOf(o, v); return; }
  if (typeof v === 'function' && v[HOME] === undefined && v[MAKE] === undefined && o[CLIP] === undefined && o !== G) v[HOME] = o;
  try { o[k] = v; } catch { /* propriedade só de leitura */ }
}
const has = (o, k) => k in o || (o[CLIP] !== undefined && o[CLIP].child(k) !== undefined);
export function path(s, from) {
  let o = from; for (const p of String(s).split(/[.:/]+/)) { if (!p) continue; let v = get(o, p); if (v === undefined && o === from) v = p === '_level0' || p === '_root' ? vm.root : G[p]; if (v === undefined) return undefined; o = v; }
  return o;
}
const num = v => v === null || v === undefined ? NaN : typeof v === 'string' ? (v.trim() === '' ? NaN : Number(v)) : Number(v);
const str = v => typeof v === 'function' ? '[type Function]' : String(v);
const prim = v => typeof v === 'function' ? '[type Function]' : isObj(v) ? `${v}` : v;

function lookup(ctx, k) {
  for (let s = ctx.scope; s; s = s.up) if (has(s.o, k)) return s;
  return null;
}
function read(ctx, k) {
  k = str(k); if (k === 'this') { const s = lookup(ctx, 'this'); return s ? s.o.this : ctx.self; }
  const s = lookup(ctx, k); if (s) return get(s.o, k);
  if (k === '_root' || k === '_level0') return vm.root; if (k === '_global') return G; if (k === '_parent') return get(ctx.clip, '_parent');
  return /[.:/]/.test(k) ? path(k, ctx.clip) : undefined;
}
function write(ctx, k, v) {
  k = str(k); if (/[.:/]/.test(k)) { const i = Math.max(k.lastIndexOf('.'), k.lastIndexOf(':'), k.lastIndexOf('/')); return set(path(k.slice(0, i), ctx.clip), k.slice(i + 1), v); }
  const s = lookup(ctx, k); set(s && s.o !== G ? s.o : ctx.clip, k, v);
}
function define(ctx, k, v, only) { let s = ctx.scope; while (s.block && !(has(s.o, k)) && s.up) s = s.up; if (!only || !own(s.o, k)) s.o === ctx.clip ? set(s.o, k, v) : (s.o[k] = v); }

export function construct(f, args) {
  if (typeof f !== 'function') return undefined;
  if (f[MAKE]) return f[MAKE](...args);
  const p = f.prototype, o = Object.create(isObj(p) ? p : OP); hide(o, '__constructor__', f); if (AP.isPrototypeOf(o)) hide(o, 'length', 0); f.apply(o, args); return o; // classe que herda de Array nasce vazia, não sem tamanho
}
function invoke(o, k, args) {
  if (k === undefined || k === '' || k === null) {
    if (o instanceof Super) { const f = own(o.home, '__constructor__') ? o.home.__constructor__ : Object.getPrototypeOf(o.home)?.constructor; return typeof f === 'function' ? f.apply(o.self, args) : undefined; }
    return typeof o === 'function' ? o.apply(undefined, args) : undefined;
  }
  const f = get(o, k); return typeof f === 'function' ? f.apply(o instanceof Super ? o.self : o, args) : undefined;
}

// Cada função guarda o clipe em que nasceu e o escopo; home é o protótipo dono do método, base do super.
function func(ins, ctx) {
  const scope = ctx.scope, clip = ctx.clip, { params, pre, flags, nreg, body } = ins, needSuper = !(flags & 32) || Object.values(pre).includes('super');
  const f = function (...a) {
    if (vm.depth > 200) throw new Error('recursão demais');
    const L = Object.create(null), R = new Array(Math.max(4, nreg)), self = this; let sup;
    if (needSuper && isObj(self)) { const p = f.prototype; sup = new Super(self, isObj(p) && Object.prototype.isPrototypeOf.call(p, self) ? p : f[HOME] ?? Object.getPrototypeOf(self) ?? OP); }
    const args = !(flags & 8) || Object.values(pre).includes('arguments') ? hide2(arr(a), f) : null;
    if (ins.op === 0x9b || !(flags & 2)) L.this = self; if (ins.op === 0x9b || !(flags & 8)) L.arguments = args; if (sup && (ins.op === 0x9b || !(flags & 32))) L.super = sup;
    for (const r in pre) { const n = pre[r]; R[r] = n === 'this' ? self : n === 'arguments' ? args : n === 'super' ? sup : n === '_root' ? vm.root : n === '_global' ? G : get(clip, '_parent'); }
    for (let i = 0; i < params.length; i++) { const p = params[i]; if (p.reg) R[p.reg] = a[i]; else L[p.name] = a[i]; }
    const keep = vm.clip; vm.clip = clip; vm.depth++;
    try { const c = { self, clip, scope: { o: L, up: scope }, R, ret: undefined }; run(body, c, 0, body.length); return c.ret; } finally { vm.clip = keep; vm.depth--; }
  };
  Object.setPrototypeOf(f, FP); delete f.name; delete f.length; hide(f.prototype = Object.create(OP), 'constructor', f); return f;
}
const hide2 = (a, f) => { hide(a, 'callee', f); return a; };

export function exec(ins, clip) {
  const keep = vm.clip; vm.clip = clip; vm.depth++;
  try { run(ins, { self: clip, clip, scope: { o: clip, up: { o: G, up: null } }, R: new Array(4), ret: undefined }, 0, ins.length); } catch (e) { fail(e, 'quadro de ' + clip); } finally { vm.clip = keep; vm.depth--; }
}

const DONE = 1;
function run(code, ctx, pc, end) {
  const S = [], R = ctx.R, pop = () => S.pop(); let a, b, c, steps = 0;
  const args = () => { const n = num(S.pop()) | 0, l = new Array(Math.max(0, n)); for (let i = 0; i < n; i++) l[i] = S.pop(); return l; };
  while (pc < end) {
    const i = code[pc++]; if (++steps > 5e6) throw new Error('laço sem fim');
    switch (i.op) {
      case 0x00: return DONE;
      case 0x96: for (const v of i.v) S.push(v !== null && typeof v === 'object' ? R[v.reg] : v); break;
      case 0x4e: b = pop(); a = pop(); S.push(get(a, typeof b === 'number' ? b : str(b))); break;
      case 0x4f: c = pop(); b = pop(); a = pop(); set(a, typeof b === 'number' ? b : str(b), c); break;
      case 0x17: S.pop(); break;
      case 0x52: b = pop(); a = pop(); c = args(); S.push(invoke(a, b === undefined ? b : str(b), c)); break;
      case 0x1c: S.push(read(ctx, pop())); break;
      case 0x1d: b = pop(); a = pop(); write(ctx, a, b); break;
      case 0x9d: if (truth(pop())) pc = i.to; break;
      case 0x99: pc = i.to; if (pc < 0) throw new Error('salto'); break;
      case 0x12: S.push(!truth(pop())); break;
      case 0x87: R[i.r] = S.at(-1); break;
      case 0x4c: S.push(S.at(-1)); break;
      case 0x4d: b = pop(); a = pop(); S.push(b, a); break;
      case 0x49: b = pop(); a = pop(); S.push(equal(a, b)); break;
      case 0x66: b = pop(); a = pop(); S.push(a === b); break;
      case 0x47: b = prim(pop()); a = prim(pop()); S.push(typeof a === 'string' || typeof b === 'string' ? str(a) + str(b) : num(a) + num(b)); break;
      case 0x0a: b = pop(); a = pop(); S.push(num(a) + num(b)); break;
      case 0x0b: b = pop(); a = pop(); S.push(num(prim(a)) - num(prim(b))); break;
      case 0x0c: b = pop(); a = pop(); S.push(num(prim(a)) * num(prim(b))); break;
      case 0x0d: b = pop(); a = pop(); S.push(num(prim(a)) / num(prim(b))); break;
      case 0x3f: b = pop(); a = pop(); S.push(num(a) % num(b)); break;
      case 0x0e: b = pop(); a = pop(); S.push(num(a) === num(b)); break;
      case 0x0f: b = pop(); a = pop(); S.push(num(a) < num(b)); break;
      case 0x10: b = pop(); a = pop(); S.push(truth(a) && truth(b)); break;
      case 0x11: b = pop(); a = pop(); S.push(truth(a) || truth(b)); break;
      case 0x48: b = prim(pop()); a = prim(pop()); S.push(less(a, b)); break;
      case 0x67: b = prim(pop()); a = prim(pop()); S.push(less(b, a)); break;
      case 0x13: b = pop(); a = pop(); S.push(str(a) === str(b)); break;
      case 0x29: b = pop(); a = pop(); S.push(str(a) < str(b)); break;
      case 0x68: b = pop(); a = pop(); S.push(str(a) > str(b)); break;
      case 0x21: b = pop(); a = pop(); S.push(str(a) + str(b)); break;
      case 0x14: S.push(str(pop()).length); break;
      case 0x18: S.push(Math.trunc(num(pop())) || 0); break;
      case 0x4a: S.push(num(prim(pop()))); break;
      case 0x4b: S.push(str(pop())); break;
      case 0x50: S.push(num(pop()) + 1); break;
      case 0x51: S.push(num(pop()) - 1); break;
      case 0x60: b = pop(); a = pop(); S.push(num(a) & num(b)); break;
      case 0x61: b = pop(); a = pop(); S.push(num(a) | num(b)); break;
      case 0x62: b = pop(); a = pop(); S.push(num(a) ^ num(b)); break;
      case 0x63: b = pop(); a = pop(); S.push(num(a) << num(b)); break;
      case 0x64: b = pop(); a = pop(); S.push(num(a) >> num(b)); break;
      case 0x65: b = pop(); a = pop(); S.push(num(a) >>> num(b)); break;
      case 0x3c: b = pop(); a = pop(); define(ctx, str(a), b); break;
      case 0x41: define(ctx, str(pop()), undefined, true); break;
      case 0x3d: { const n = pop(), l = args(), s = typeof n === 'string' ? lookup(ctx, n) : null, f = s ? get(s.o, n) : read(ctx, n); S.push(typeof f === 'function' ? f.apply(s && (s.block || s.o === ctx.clip) ? s.o : undefined, l) : undefined); break; }
      case 0x3e: ctx.ret = pop(); return DONE;
      case 0x40: a = read(ctx, pop()); S.push(construct(a, args())); break;
      case 0x53: b = pop(); a = pop(); c = args(); S.push(construct(b === undefined || b === '' ? a : get(a, str(b)), c)); break;
      case 0x42: S.push(arr(args())); break;
      case 0x43: { const n = num(pop()) | 0, l = []; for (let k = 0; k < n; k++) { const v = pop(); l.push([str(pop()), v]); } const o = Object.create(OP); for (const [k, v] of l.reverse()) set(o, k, v); S.push(o); break; }
      case 0x8e: case 0x9b: a = func(i, ctx); if (i.name) define(ctx, i.name, a); else S.push(a); break;
      case 0x69: { b = pop(); a = pop(); const p = Object.create(isObj(b?.prototype) ? b.prototype : OP); hide(p, '__constructor__', b); a.prototype = p; break; }
      case 0x2c: { a = pop(); const n = num(pop()); for (let k = 0; k < n; k++) pop(); break; }
      case 0x44: a = pop(); S.push(a === null ? 'null' : isObj(a) && a[CLIP]?.isClip ? 'movieclip' : typeof a); break;
      case 0x54: b = pop(); a = pop(); S.push(instance(a, b)); break;
      case 0x2b: a = pop(); b = pop(); S.push(instance(a, b) ? a : null); break;
      case 0x46: case 0x55: { a = i.op === 0x46 ? read(ctx, pop()) : pop(); S.push(null); if (isObj(a)) { const seen = new Set(); if (a[CLIP]?.isClip) for (const n of a[CLIP].names()) seen.add(n); for (const k in a) seen.add(k); S.push(...seen); } break; }
      case 0x3a: b = pop(); a = pop(); S.push(isObj(a) ? delete2(a, str(b)) : false); break;
      case 0x3b: { a = str(pop()); const s = lookup(ctx, a); S.push(s ? delete2(s.o, a) : false); break; }
      case 0x22: b = num(pop()); a = pop(); S.push(get(target(ctx, a), PROPS[b])); break;
      case 0x23: c = pop(); b = num(pop()); a = pop(); set(target(ctx, a), PROPS[b], c); break;
      case 0x26: a = pop(); vm.trace?.(str(a)); break;
      case 0x34: S.push(Math.floor(performance.now() - vm.t0)); break;
      case 0x30: S.push(Math.floor(Math.random() * num(pop()))); break;
      case 0x45: a = pop(); S.push(isObj(a) && a[CLIP] ? String(get(a, '_target')) : undefined); break;
      case 0x94: { const s = ctx.scope, o = pop(), [z] = i.to2; ctx.scope = { o: isObj(o) ? o : Object.create(null), up: s, block: true }; let r; try { r = run(code, ctx, pc, z); } finally { ctx.scope = s; } if (r === DONE) return DONE; pc = r ?? z; break; }
      case 0x8f: {
        const [t, h, z] = i.to2; let r;
        try { r = run(code, ctx, pc, t); } catch (e) { if (!(i.has & 1)) throw e; const v = e?.as2 ? e.value : obj({ message: String(e) }); if (typeof i.catch === 'object') R[i.catch.reg] = v; else define(ctx, i.catch, v); r = run(code, ctx, t, h); }
        finally { if (i.has & 2) run(code, ctx, h, z); } if (r === DONE) return DONE; pc = r > z ? r : z; break;
      }
      case 0x2a: a = pop(); throw { as2: true, value: a, toString: () => 'erro do AS2: ' + str(a) };
      case 0x06: vm.goto(ctx.clip, 'play'); break; case 0x07: vm.goto(ctx.clip, 'stop'); break; case 0x04: vm.goto(ctx.clip, 'next'); break; case 0x05: vm.goto(ctx.clip, 'prev'); break;
      case 0x81: vm.goto(ctx.clip, 'stop', i.frame); break; case 0x8c: vm.goto(ctx.clip, 'stop', i.label); break; case 0x9f: vm.goto(ctx.clip, i.play ? 'play' : 'stop', pop()); break;
      case 0x83: break; case 0x9a: pop(); pop(); break; case 0x8a: break;
      default: throw new Error('instrução ' + i.op.toString(16));
    }
  }
  return pc > end || pc < 0 ? pc : undefined; // saiu do bloco por um salto
}
export const PROPS = ['_x', '_y', '_xscale', '_yscale', '_currentframe', '_totalframes', '_alpha', '_visible', '_width', '_height', '_rotation', '_target', '_framesloaded', '_name', '_droptarget', '_url', '_highquality', '_focusrect', '_soundbuftime', '_quality', '_xmouse', '_ymouse'];
const target = (ctx, a) => typeof a === 'string' ? (a === '' ? ctx.clip : path(a, ctx.clip)) : a ?? ctx.clip;
const truth = v => typeof v === 'number' ? v !== 0 && v === v : !!v;
const less = (a, b) => typeof a === 'string' && typeof b === 'string' ? a < b : (a = num(a), b = num(b), a !== a || b !== b ? undefined : a < b);
// NaN conta como igual a NaN: uma lista que nasce sem dados (ScrollingList.invalidateData) chama a si mesma com NaN e só para nessa comparação.
const equal = (a, b) => { if (a === b || (a !== a && b !== b)) return true; if (a == null || b == null) return a == b; if (isObj(a) && isObj(b)) return false; a = prim(a); b = prim(b); return typeof a === typeof b ? a === b : num(a) === num(b); };
const instance = (a, b) => isObj(a) && isObj(b?.prototype) && Object.prototype.isPrototypeOf.call(b.prototype, a);
const delete2 = (o, k) => { try { return delete o[k]; } catch { return false; } };

// ---- biblioteca básica
vm.t0 = performance.now();
methods(OP, {
  toString() { return '[object Object]'; }, valueOf() { return this; }, hasOwnProperty(k) { return own(this, k); }, isPropertyEnumerable(k) { return Object.prototype.propertyIsEnumerable.call(this, k); }, isPrototypeOf(o) { return isObj(o) && Object.prototype.isPrototypeOf.call(this, o); },
  addProperty(k, g, s) { if (typeof g !== 'function') return false; Object.defineProperty(this, k, { get() { return g.apply(this); }, set(v) { if (typeof s === 'function') s.call(this, v); }, enumerable: true, configurable: true }); return true; },
  watch() { return false; }, unwatch() { return false; },
});
methods(FP, { call(self, ...a) { return Function.prototype.apply.call(this, self ?? undefined, a); }, apply(self, a) { return Function.prototype.apply.call(this, self ?? undefined, a ? Array.from(a) : []); }, toString() { return '[type Function]'; } });
hide(FP, Symbol.hasInstance, undefined);
const A = Array.prototype;
methods(AP, {
  push(...a) { return A.push.apply(this, a); }, pop() { return A.pop.call(this); }, shift() { return A.shift.call(this); }, unshift(...a) { return A.unshift.apply(this, a); }, reverse() { return A.reverse.call(this); },
  splice(...a) { return arr(A.splice.apply(this, a)); }, slice(...a) { return arr(A.slice.apply(this, a)); }, concat(...a) { return arr([...Array.from(this), ...a.flatMap(x => Array.isArray(x) ? Array.from(x) : [x])]); },
  join(s = ',') { return Array.from(this, x => str(x)).join(s); }, toString() { return Array.from(this, x => str(x)).join(','); },
  sort(f, o) { if (typeof f === 'number') { o = f; f = null; } o ??= 0; const cmp = typeof f === 'function' ? (a, b) => num(f(a, b)) : o & 16 ? (a, b) => num(a) - num(b) : (a, b) => { a = str(a); b = str(b); if (o & 1) { a = a.toLowerCase(); b = b.toLowerCase(); } return a < b ? -1 : a > b ? 1 : 0; }; A.sort.call(this, o & 2 ? (a, b) => cmp(b, a) : cmp); return this; },
  sortOn(k, o = 0) { const ks = [].concat(Array.isArray(k) ? Array.from(k) : k), os = Array.isArray(o) ? o : ks.map(() => o); A.sort.call(this, (p, q) => { for (let i = 0; i < ks.length; i++) { let a = get(p, ks[i]), b = get(q, ks[i]); const f = os[i] ?? 0; if (f & 16) { a = num(a); b = num(b); } else { a = str(a); b = str(b); if (f & 1) { a = a.toLowerCase(); b = b.toLowerCase(); } } if (a !== b) return (a < b ? -1 : 1) * (f & 2 ? -1 : 1); } return 0; }); return this; },
});
methods(SP, {
  toString() { return String(this); }, valueOf() { return String(this); }, charAt(i) { return String(this).charAt(num(i) | 0); }, charCodeAt(i) { return String(this).charCodeAt(num(i) | 0); }, concat(...a) { return String(this) + a.map(str).join(''); },
  indexOf(s, i) { return String(this).indexOf(str(s), i ?? 0); }, lastIndexOf(s, i) { return String(this).lastIndexOf(str(s), i ?? Infinity); }, slice(a, b) { return String(this).slice(a, b); }, substring(a, b) { return String(this).substring(a, b); }, substr(a, b) { return String(this).substr(a, b); },
  split(s, n) { return arr(s === undefined ? [String(this)] : String(this).split(str(s), n)); }, toLowerCase() { return String(this).toLowerCase(); }, toUpperCase() { return String(this).toUpperCase(); },
});
methods(NP, { toString(r) { return Number(this).toString(r ?? 10); }, valueOf() { return Number(this); } }); methods(BP, { toString() { return String(this.valueOf()); }, valueOf() { return Boolean.prototype.valueOf.call(this); } });
const conv = (name, proto, f) => { const k = klass(name, proto, f), g = nat((...a) => f(...a)); hide(g, 'prototype', proto); hide(proto, 'constructor', g); for (const p of Reflect.ownKeys(k)) if (p === MAKE) g[MAKE] = f; hide(G, name, g); return g; };
conv('Object', OP, v => isObj(v) ? v : Object.create(OP)); conv('Function', FP, v => v); conv('Array', AP, (...a) => a.length === 1 && typeof a[0] === 'number' ? Object.setPrototypeOf(new Array(a[0]), AP) : arr(a));
methods(conv('String', SP, v => v === undefined ? '' : str(v)), { fromCharCode: (...a) => String.fromCharCode(...a) }); conv('Boolean', BP, v => truth(v));
const N = conv('Number', NP, v => v === undefined ? 0 : num(v)); for (const k of ['MAX_VALUE', 'MIN_VALUE', 'NEGATIVE_INFINITY', 'POSITIVE_INFINITY', 'NaN']) hide(N, k, Number[k]);
const M = hide(G, 'Math', Object.create(OP)); for (const k of Reflect.ownKeys(Math)) if (typeof k === 'string') hide(M, k, typeof Math[k] === 'function' ? nat((...a) => Math[k](...a.map(num))) : Math[k]);
// GFx do cliente (main.exe, 0x5637E0 e 0x563850): uma comparação só, em que "não é número" perde a vez para o segundo valor.
hide(M, 'max', nat((a, b) => { a = num(a); b = num(b); return a > b ? a : b; })); hide(M, 'min', nat((a, b) => { a = num(a); b = num(b); return a < b ? a : b; }));
const DP = Object.create(OP); klass('Date', DP, (...a) => { const o = Object.create(DP); o[MAKE] = a.length ? new Date(...a) : new Date(); return o; });
for (const k of ['getTime', 'getFullYear', 'getMonth', 'getDate', 'getDay', 'getHours', 'getMinutes', 'getSeconds', 'getMilliseconds']) hide(DP, k, nat(function () { return this[MAKE][k](); }));
klass('Error', Object.create(OP), message => obj({ message, name: 'Error' }));
methods(G, {
  trace: s => vm.trace?.(str(s)), parseInt: (s, r) => parseInt(str(s), r), parseFloat: s => parseFloat(str(s)), isNaN: v => Number.isNaN(num(prim(v))), isFinite: v => Number.isFinite(num(v)), escape: s => escape(str(s)), unescape: s => unescape(str(s)), getTimer: () => Math.floor(performance.now() - vm.t0),
  ASSetPropFlags(o, names, on, off = 0) { if (!isObj(o)) return; const l = names === null || names === undefined ? Object.getOwnPropertyNames(o) : Array.isArray(names) ? Array.from(names) : str(names).split(','); for (const k of l) { const d = Object.getOwnPropertyDescriptor(o, k); if (d?.configurable && (on | off) & 1) { d.enumerable = !(on & 1); Object.defineProperty(o, k, d); } } },
}); hide(G, 'Infinity', Infinity); hide(G, 'NaN', NaN); hide(G, '_global', G);
