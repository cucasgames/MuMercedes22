// Executa trechos do unpacked_main.exe para LER o que eles fazem, sem tela nem jogo. Versão rápida do x86.cjs: traduz cada bloco de instruções para JavaScript.
const { execFileSync } = require('node:child_process'), fs = require('node:fs'), path = require('node:path');
const ROOT = path.resolve(__dirname, '..'), OD = path.join(ROOT, '.toolchain/emsdk/upstream/bin/llvm-objdump' + (process.platform === 'win32' ? '.exe' : '')), EXE = path.resolve(ROOT, '../MuClient/unpacked_main.exe');
const image = fs.readFileSync(EXE), pe = image.readUInt32LE(60), BASE = 0x400000, sections = Array.from({ length: image.readUInt16LE(pe + 6) }, (_, i) => { const s = pe + 24 + image.readUInt16LE(pe + 20) + i * 40; return [BASE + image.readUInt32LE(s + 12), Math.min(image.readUInt32LE(s + 16)), image.readUInt32LE(s + 20)]; });
const code = new Map(), hx = s => { s = s.trim(); const n = s[0] === '-'; if (n) s = s.slice(1); const v = parseInt(s); return n ? -v : v; };
// O desmonte de cada trecho fica guardado em dist/desmonte, para as próximas execuções.
const KEPT = path.join(ROOT, 'dist/desmonte/'), kept = (name, make) => { const f = KEPT + name; try { return fs.readFileSync(f, 'latin1'); } catch { /* primeira vez */ } const t = make(); fs.mkdirSync(KEPT, { recursive: true }); fs.writeFileSync(f + '.' + process.pid, t, 'latin1'); try { fs.renameSync(f + '.' + process.pid, f); } catch { fs.rmSync(f + '.' + process.pid, { force: true }); } return t; };
function fetch(a) {
  let i = code.get(a); if (i) return i;
  const t = kept(a.toString(16) + '-' + image.length + '.txt', () => execFileSync(OD, ['-d', '--no-show-raw-insn', '--x86-asm-syntax=intel', '--start-address=0x' + a.toString(16), '--stop-address=0x' + (a + 0x4000).toString(16), EXE], { maxBuffer: 1 << 26 }).toString()), l = [];
  for (const x of t.split('\n')) { const m = /^\s*([0-9a-f]+):\s+(.*)$/.exec(x); if (m) l.push([parseInt(m[1], 16), m[2].replace(/<.*?>/, '').trim()]); }
  for (let k = 0; k < l.length - 1; k++) { if (code.has(l[k][0])) continue; const op = l[k][1].split(/\s+/)[0], r = l[k][1].slice(op.length).trim(); code.set(l[k][0], [op, r ? r.split(/,\s*(?![^\[]*\])/) : [], l[k + 1][0]]); }
  return code.get(a);
}
const RN = ['eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi'], R16 = ['ax', 'cx', 'dx', 'bx', 'sp', 'bp', 'si', 'di'], R8 = { al: [0, 0], ah: [0, 8], cl: [1, 0], ch: [1, 8], dl: [2, 0], dh: [2, 8], bl: [3, 0], bh: [3, 8] };
const cb = new DataView(new ArrayBuffer(8)), F = v => { cb.setInt32(0, v); return cb.getFloat32(0); }, I = v => { cb.setFloat32(0, v); return cb.getInt32(0); };
const ea = o => { const m = /\[(.*)\]/.exec(o)[1]; if (/fs:/.test(o)) return '0x10000+(' + m + ')'; let s = ''; for (const t of m.replace(/ - /g, ' + -').split(' + ')) { const n = t[0] === '-', u = n ? t.slice(1) : t, q = /^(\d)\*(\w+)$/.exec(u); s += (s ? '+' : '') + (n ? '-' : '') + (q ? `Math.imul(${q[1]},r[${RN.indexOf(q[2])}])` : RN.includes(u) ? `r[${RN.indexOf(u)}]` : parseInt(u)); } return `(${s})`; };
const wide = o => o.startsWith('byte') || R8[o] ? 1 : o.startsWith('word') || R16.includes(o) ? 2 : 4;
const get = o => { let k = RN.indexOf(o); if (k >= 0) return `r[${k}]`; if (R8[o]) return `(r[${R8[o][0]}]>>>${R8[o][1]}&255)`; k = R16.indexOf(o); if (k >= 0) return `(r[${k}]&65535)`; if (o.includes('[')) return `e.r${wide(o) * 8}(${ea(o)})`; return `(${hx(o)}|0)`; };
const set = (o, v) => { let k = RN.indexOf(o); if (k >= 0) return `r[${k}]=${v};`; if (R8[o]) { const [q, s] = R8[o]; return `r[${q}]=r[${q}]&${~(255 << s)}|((${v})&255)<<${s};`; } k = R16.indexOf(o); if (k >= 0) return `r[${k}]=r[${k}]&0xffff0000|(${v})&65535;`; return `e.w${wide(o) * 8}(${ea(o)},${v});`; };
const isX = o => /^xmm/.test(o), dbl = o => o.startsWith('qword'), gf = o => isX(o) ? `x[${o[3]}]` : dbl(o) ? `e.rd(${ea(o)})` : `e.rf(${ea(o)})`, sf = (o, v, s) => isX(o) ? `x[${o[3]}]=${s ? `Math.fround(${v})` : v};` : s && !dbl(o) ? `e.wf(${ea(o)},${v});` : `e.wd(${ea(o)},${v});`;
const CC = { e: 'c===d', ne: 'c!==d', l: 'c<d', ge: 'c>=d', le: 'c<=d', g: 'c>d', a: '(c>>>0)>(d>>>0)', ae: '(c>>>0)>=(d>>>0)', b: '(c>>>0)<(d>>>0)', be: '(c>>>0)<=(d>>>0)', s: '(c-d|0)<0', ns: '(c-d|0)>=0' }, CF = { a: 'c>d', ae: 'c>=d', b: '!(c>=d)', be: '!(c>d)', e: '!(c<d||c>d)', ne: 'c<d||c>d', p: 'c!==c||d!==d', np: '!(c!==c||d!==d)' };
const cond = c => `(e.k?${CF[c] ?? 'false'}:${CC[c] ?? (c === 'p' ? 'e.par' : c === 'np' ? '!e.par' : 'null')})`;
const sx = (o, v) => ({ 1: `(${v}<<24>>24)`, 2: `(${v}<<16>>16)`, 4: v })[wide(o)];
function gen(op, o, at) {
  const g = k => get(o[k]), fl = (a, b) => `c=${a};d=${b};e.k=0;`, res = `c=${''}`, S = op.endsWith('ss');
  switch (op) {
    case 'xadd': return `t=${g(0)};u=${g(1)};${set(o[0], 't+u|0')}${set(o[1], 't')}${fl('t+u|0', 0)}`; case 'nop': case 'lock': case 'cld': case 'wait': return ''; case 'mov': case 'movzx': return set(o[0], g(1)); case 'movsx': return set(o[0], sx(o[1], g(1)));
    case 'lea': return set(o[0], ea(o[1]) + '|0'); case 'push': return `t=${g(0)};r[4]-=4;e.w32(r[4],t);`; case 'pop': return `t=e.r32(r[4]);r[4]+=4;${set(o[0], 't')}`;
    case 'pushad': case 'popad': case 'pushfd': case 'popfd': return '';
    case 'add': return `t=${g(0)}+${g(1)}|0;${set(o[0], 't')}${fl(sx(o[0], 't'), 0)}`; case 'sub': return `t=${sx(o[0], g(0))};u=${sx(o[0], g(1))};${set(o[0], 't-u|0')}${fl('t', 'u')}`; case 'cmp': return `t=${sx(o[0], g(0))};${fl('t', sx(o[0], g(1)))}`;
    case 'adc': return `t=${g(0)}+${g(1)}+((c>>>0)<(d>>>0)?1:0)|0;${set(o[0], 't')}${fl('t', 0)}`; case 'sbb': return `t=${g(0)}-${g(1)}-((e.k?c<d:(c>>>0)<(d>>>0))?1:0)|0;${set(o[0], 't')}${fl('t', 0)}`;
    case 'and': case 'or': case 'xor': return `t=${g(0)}${{ and: '&', or: '|', xor: '^' }[op]}${g(1)};${set(o[0], 't')}${fl(sx(o[0], 't'), 0)}`; case 'test': return `t=${g(0)}&${g(1)};${fl(sx(o[0], 't'), 0)}e.pr(t);`;
    case 'inc': case 'dec': return `t=${g(0)}${op === 'inc' ? '+' : '-'}1|0;${set(o[0], 't')}${fl(sx(o[0], 't'), 0)}`; case 'neg': return `t=${g(0)};${set(o[0], '-t|0')}${fl('0', 't')}`; case 'not': return set(o[0], `~${g(0)}`);
    case 'shl': case 'sar': case 'shr': return `t=${op === 'sar' ? sx(o[0], g(0)) : g(0)}${{ shl: '<<', sar: '>>', shr: '>>>' }[op]}${o[1] ? g(1) : 1};${set(o[0], 't|0')}${fl('t|0', 0)}`; case 'cdq': return 'r[2]=r[0]>>31;'; case 'cwde': return 'r[0]=r[0]<<16>>16;';
    case 'imul': return o.length === 3 ? set(o[0], `Math.imul(${g(1)},${g(2)})`) : o.length === 2 ? set(o[0], `Math.imul(${g(0)},${g(1)})`) : `t=Number(BigInt(r[0])*BigInt(${g(0)})>>32n);r[0]=Math.imul(r[0],${g(0)});r[2]=t;`; case 'mul': return `t=BigInt(r[0]>>>0)*BigInt(${g(0)}>>>0);r[0]=Number(t&0xffffffffn)|0;r[2]=Number(t>>32n)|0;`;
    case 'idiv': return `t=${g(0)}||1;u=r[0];r[0]=u/t|0;r[2]=u%t;`; case 'div': return `t=${g(0)}>>>0||1;u=r[0]>>>0;r[0]=u/t|0;r[2]=u%t|0;`; case 'leave': return 'r[4]=r[5];r[5]=e.r32(r[4]);r[4]+=4;';
    case 'xchg': return `t=${g(0)};u=${g(1)};${set(o[0], 'u')}${set(o[1], 't')}`; case 'bt': return `c=(${g(0)}>>>(${g(1)}&31)&1)?0:1;d=1;e.k=0;`;
    case 'rep': case 'stosd': case 'stosb': case 'stosw': case 'movsb': return /stos/.test(op + o.join()) ? `e.fill(${/byte|stosb/.test(op + o.join()) ? 1 : /word ptr|stosw/.test(op + o.join()) && !/dword/.test(o.join()) ? 2 : 4},${op === 'rep' ? 1 : 0});` : `e.copy(${/byte|movsb/.test(op + o.join()) ? 1 : 4},${op === 'rep' ? 1 : 0});`;
    case 'movsd': if (/es:|\[edi\]/.test(o[0] ?? 'es:')) return 'e.copy(4,0);'; return isX(o[0]) ? `x[${o[0][3]}]=${gf(o[1])};` : `e.wd(${ea(o[0])},${gf(o[1])});`;
    case 'movss': return isX(o[0]) ? `x[${o[0][3]}]=${gf(o[1])};` : `e.wf(${ea(o[0])},${gf(o[1])});`;
    case 'movaps': case 'movups': case 'movapd': case 'movdqa': case 'movdqu': case 'movlpd': case 'movq': case 'movlps': return isX(o[0]) && isX(o[1]) ? `x[${o[0][3]}]=x[${o[1][3]}];X[${o[0][3]}]=X[${o[1][3]}];` : isX(o[0]) ? `X[${o[0][3]}]=e.blk(${ea(o[1])});x[${o[0][3]}]=${/^mov(lpd|q)$/.test(op) ? 'e.rd' : 'e.rf'}(${ea(o[1])});` : `e.blkw(${ea(o[0])},X[${o[1][3]}]);`;
    case 'movd': return isX(o[0]) ? `x[${o[0][3]}]=F(${g(1)});e.raw=${g(1)};` : set(o[0], `I(x[${o[1][3]}])`); case 'cvtdq2pd': case 'cvtdq2ps': return `x[${o[0][3]}]=${isX(o[1]) ? `I(x[${o[1][3]}])` : `e.r32(${ea(o[1])})`};`; case 'cvtps2pd': case 'cvtpd2ps': return `x[${o[0][3]}]=${gf(o[1])};`;
    case 'unpcklps': case 'unpcklpd': return ''; case 'xorps': case 'xorpd': case 'pxor': return o[0] === o[1] ? `x[${o[0][3]}]=0;` : `x[${o[0][3]}]*=-1;`; case 'andps': case 'andpd': return `x[${o[0][3]}]=Math.abs(x[${o[0][3]}]);`; case 'sqrtss': case 'sqrtsd': return sf(o[0], `Math.sqrt(${gf(o[1])})`, S);
    case 'mulss': case 'mulsd': return sf(o[0], `${gf(o[0])}*${gf(o[1])}`, S); case 'addss': case 'addsd': return sf(o[0], `${gf(o[0])}+${gf(o[1])}`, S); case 'subss': case 'subsd': return sf(o[0], `${gf(o[0])}-${gf(o[1])}`, S); case 'divss': case 'divsd': return sf(o[0], `${gf(o[0])}/${gf(o[1])}`, S);
    case 'minss': return sf(o[0], `Math.min(${gf(o[0])},${gf(o[1])})`, S); case 'maxss': return sf(o[0], `Math.max(${gf(o[0])},${gf(o[1])})`, S);
    case 'cvtsi2ss': case 'cvtsi2sd': return `x[${o[0][3]}]=${g(1)};`; case 'cvttss2si': case 'cvttsd2si': return set(o[0], `Math.trunc(${gf(o[1])})|0`); case 'cvtss2sd': return `x[${o[0][3]}]=${gf(o[1])};`; case 'cvtsd2ss': return `x[${o[0][3]}]=Math.fround(${gf(o[1])});`;
    case 'comiss': case 'ucomiss': case 'comisd': case 'ucomisd': return `c=${gf(o[0])};d=${gf(o[1])};e.k=1;`; case 'lahf': return 't=c!==c||d!==d;r[0]=r[0]&0xffff00ff|((t||c==d?0x40:0)|(t?4:0)|(t||c<d?1:0))<<8;';
    case 'fld': return `f.push(${/^st/.test(o[0]) ? 'f[f.length-1]' : gf(o[0])});`; case 'fldz': return 'f.push(0);'; case 'fld1': return 'f.push(1);'; case 'fild': return `f.push(${g(0)});`;
    case 'fstp': case 'fst': return `t=${op === 'fstp' ? 'f.pop()' : 'f[f.length-1]'}??0;${/^st/.test(o[0]) ? '' : dbl(o[0]) ? `e.wd(${ea(o[0])},t);` : `e.wf(${ea(o[0])},t);`}`;
    case 'fmul': case 'fadd': case 'fsub': case 'fdiv': return `f.push(f.pop()${{ fmul: '*', fadd: '+', fsub: '-', fdiv: '/' }[op]}${gf(o[0])});`; case 'fchs': return 'f.push(-f.pop());';
  }
  if (/^set/.test(op)) return set(o[0], `${cond(op.slice(3))}?1:0`); if (/^cmov/.test(op)) return `if(${cond(op.slice(4))}){${set(o[0], g(1))}}`;
  return `throw Error(${JSON.stringify('op ' + op + ' ' + o + ' @' + at.toString(16))});`;
}
const blocks = new Map(), heads = new Map();
// Um bloco devolve o próximo endereço. Chamadas passam por e.call, que consulta os ganchos.
function block(a) {
  let b = blocks.get(a); if (b) return b; let s = '', ip = a, n = 0;
  for (; ;) {
    const i = fetch(ip); if (!i) { s += `throw Error('sem codigo ${ip.toString(16)}');`; break; } const [op, o, nx] = i; n++;
    if (op === 'jmp') { s += `e.c=c;e.d=d;return ${o[0].includes('[') || RN.includes(o[0]) ? get(o[0]) + '>>>0' : hx(o[0])};`; break; }
    if (op === 'ret') { s += `e.c=c;e.d=d;t=e.r32(r[4]);r[4]+=${4 + (o[0] ? hx(o[0]) : 0)};return t>>>0;`; break; }
    if (op === 'call') { s += `e.c=c;e.d=d;return e.call(${o[0].includes('[') || RN.includes(o[0]) ? `${get(o[0])}>>>0,${nx},${o[0].includes('[') && !/e[a-ds][xpi]/.test(o[0]) ? ea(o[0]) : -1}` : `${hx(o[0])},${nx},0`});`; break; }
    if (op[0] === 'j') { s += `e.c=c;e.d=d;return ${cond(op.slice(1))}?${hx(o[0])}:${nx};`; break; }
    s += gen(op, o, ip) + '\n'; ip = nx; if (n > 400) { s += `e.c=c;e.d=d;return ${ip};`; break; }
  }
  try { b = new Function('e', 'F', 'I', `const r=e.r,x=e.x,X=e.X,f=e.st;let c=e.c,d=e.d,t=0,u=0;${s}`); } catch (x) { throw Error('traduzindo ' + a.toString(16) + ': ' + x + '\n' + s.slice(0, 2000)); }
  blocks.set(a, b); return b;
}
// Quantos bytes a rotina tira da pilha ao voltar (thiscall e stdcall), para quando ela não é executada.
const tails = new Map(); function tail(a) { if (tails.has(a)) return tails.get(a); let n = 0; for (let ip = a, k = 0; k < 20000; k++) { const i = fetch(ip); if (!i) break; if (i[0] === 'ret') { n = i[1][0] ? hx(i[1][0]) : 0; break; } if (i[0] === 'jmp' && !k) break; ip = i[2]; } tails.set(a, n); return n; }
class Emu {
  constructor() { this.p = new Map(); this.r = new Int32Array(8); this.x = new Float64Array(8); this.X = Array(8).fill(null); this.st = []; this.c = 0; this.d = 0; this.k = 0; this.par = false; this.hooks = {}; this.api = {}; this.unknown = new Map(); this.lk = -1; this.lp = null; this.steps = 0; this.r[4] = 0x20000000; this.limit = 4e6; }
  pg(a) { const k = a >>> 16; if (k === this.lk) return this.lp; let g = this.p.get(k); if (!g) { const u = new Uint8Array(65536), lo = k * 65536; for (const [v, z, f] of sections) { const s = Math.max(lo, v), t = Math.min(lo + 65536, v + z); if (s < t) image.copy(u, s - lo, f + s - v, f + t - v); } g = new DataView(u.buffer); this.p.set(k, g); } this.lk = k; this.lp = g; return g; }
  r8(a) { return this.pg(a).getUint8(a & 65535); } w8(a, v) { this.pg(a).setUint8(a & 65535, v); }
  r16(a) { return (a & 65535) > 65534 ? this.r8(a) | this.r8(a + 1) << 8 : this.pg(a).getUint16(a & 65535, true); } w16(a, v) { if ((a & 65535) > 65534) { this.w8(a, v); this.w8(a + 1, v >> 8); } else this.pg(a).setUint16(a & 65535, v, true); }
  r32(a) { return (a & 65535) > 65532 ? this.r16(a) | this.r16(a + 2) << 16 : this.pg(a).getInt32(a & 65535, true); } w32(a, v) { if ((a & 65535) > 65532) { this.w16(a, v); this.w16(a + 2, v >>> 16); } else this.pg(a).setInt32(a & 65535, v, true); }
  rf(a) { return (a & 65535) > 65532 ? F(this.r32(a)) : this.pg(a).getFloat32(a & 65535, true); } wf(a, v) { if ((a & 65535) > 65532) this.w32(a, I(v)); else this.pg(a).setFloat32(a & 65535, v, true); }
  rd(a) { cb.setInt32(4, this.r32(a)); cb.setInt32(0, this.r32(a + 4)); return cb.getFloat64(0); } wd(a, v) { cb.setFloat64(0, v); const h = cb.getInt32(0), l = cb.getInt32(4); this.w32(a, l); this.w32(a + 4, h); }
  blk(a) { return [0, 4, 8, 12].map(k => this.r32(a + k)); } blkw(a, b) { (b ?? [0, 0, 0, 0]).forEach((v, k) => this.w32(a + 4 * k, v)); }
  fill(n, rep) { let c = rep ? this.r[1] >>> 0 : 1, a = this.r[7]; const v = this.r[0]; for (; c--; a += n) n === 4 ? this.w32(a, v) : n === 2 ? this.w16(a, v) : this.w8(a, v); this.r[7] = a; if (rep) this.r[1] = 0; }
  copy(n, rep) { let c = rep ? this.r[1] >>> 0 : 1, s = this.r[6], a = this.r[7]; for (; c--; a += n, s += n) n === 4 ? this.w32(a, this.r32(s)) : this.w8(a, this.r8(s)); this.r[7] = a; this.r[6] = s; if (rep) this.r[1] = 0; }
  pr(t) { let c = 0; for (let q = t & 255; q; q >>= 1) c += q & 1; this.par = !(c & 1); }
  push(v) { this.r[4] -= 4; this.w32(this.r[4], v); } arg(i) { return this.r32(this.r[4] + 4 * i); } fa(i) { return this.rf(this.r[4] + 4 * i); }
  // Gancho: recebe (e, retorno) com os argumentos em e.arg(i). Devolve o valor de eax; { pop: n } em h.pop tira n argumentos (stdcall e thiscall).
  call(to, nx, slot) {
    if (this.trace) this.trace(to, nx, slot); let h = slot > 0 ? this.api[slot] : this.hooks[to];
    if (h === undefined && slot === 0 && this.native(to, nx)) h = 'run'; if (h === undefined && slot === -1 && to > 0x401000 && this.native(to, nx)) h = 'run';
    if (h?.spy) { h(this, nx); h = 'run'; }
    if (h === 'run') { this.r[4] -= 4; this.w32(this.r[4], nx); return to; }
    if (h === undefined) { const k = slot > 0 ? 'api ' + slot.toString(16) : slot < 0 ? 'virtual ' + to.toString(16) + ' em ' + (nx).toString(16) : to.toString(16); this.unknown.set(k, (this.unknown.get(k) || 0) + 1); this.r[0] = 0; if (slot === 0) this.r[4] += tail(to); return nx; }
    const v = h(this, nx); if (v !== undefined) this.r[0] = v; if (h.pop) this.r[4] += 4 * h.pop; return nx;
  }
  native() { return false; }
  run(ip, args = [], self) { const sp = this.r[4], bp = this.r[5]; for (let i = args.length; i--;) this.push(args[i]); if (self !== undefined) this.r[1] = self; this.push(0xdead0); let n = 0; for (; ip !== 0xdead0;) { if (++n > this.limit) throw Error('laço em ' + ip.toString(16)); this.at = ip; ip = (blocks.get(ip) ?? block(ip))(this, F, I); } this.steps += n; this.r[4] = sp; this.r[5] = bp; return this.r[0]; }
}
const pop = (n, f) => Object.assign(f, { pop: n });
module.exports = { kept, Emu, F, I, pop, image, sections };
