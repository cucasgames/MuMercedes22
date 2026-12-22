// Executa trechos do unpacked_main.exe para LER o que eles decidem (sem tela nem jogo). Lê as instruções pelo llvm-objdump do Emscripten.
// Só entende as instruções usadas pelas rotinas de desenho de itens; qualquer outra para com erro.
const { execFileSync } = require('node:child_process'), fs = require('node:fs'), path = require('node:path');
const ROOT = path.resolve(__dirname, '..'), OD = path.join(ROOT, '.toolchain/emsdk/upstream/bin/llvm-objdump' + (process.platform === 'win32' ? '.exe' : '')), EXE = path.resolve(ROOT, '../MuClient/unpacked_main.exe');
const image = fs.readFileSync(EXE), pe = image.readUInt32LE(60), sections = Array.from({ length: image.readUInt16LE(pe + 6) }, (_, i) => { const s = pe + 24 + image.readUInt16LE(pe + 20) + i * 40; return [0x400000 + image.readUInt32LE(s + 12), image.readUInt32LE(s + 16), image.readUInt32LE(s + 20)]; });
const L = { b: image, at: v => { for (const [a, z, r] of sections) if (v >= a && v < a + z) return v - a + r; return -1; } };
const code = new Map();
const hx=s=>{s=s.trim();const n=s[0]==='-';if(n)s=s.slice(1);const v=parseInt(s);return n?-v:v};
function fetch_(a){let i=code.get(a);if(i)return i;const t=execFileSync(OD,['-d','--no-show-raw-insn','--x86-asm-syntax=intel','--start-address=0x'+a.toString(16),'--stop-address=0x'+(a+0x3000).toString(16),EXE],{maxBuffer:1<<26}).toString();
 const l=[];for(const x of t.split('\n')){const m=/^\s*([0-9a-f]+):\s+(.*)$/.exec(x);if(m)l.push([parseInt(m[1],16),m[2].replace(/<.*?>/,'').trim()])}
 for(let k=0;k<l.length-1;k++){if(code.has(l[k][0]))continue;const s=l[k][1].split(/\s+/),op=s[0],r=l[k][1].slice(op.length).trim();code.set(l[k][0],[op,r?r.split(/,\s*(?![^\[]*\])/):[],l[k+1][0]])}dirty=1;return code.get(a)}
const R8={al:[0,0],ah:[0,8],cl:[1,0],ch:[1,8],dl:[2,0],dh:[2,8],bl:[3,0],bh:[3,8]},RN=['eax','ecx','edx','ebx','esp','ebp','esi','edi'],R16=['ax','cx','dx','bx','sp','bp','si','di'];
const f32=new Float32Array(1),i32=new Int32Array(f32.buffer);const F=v=>{i32[0]=v;return f32[0]},I=v=>{f32[0]=v;return i32[0]};
class Emu{constructor(){this.p=new Map();this.r=new Int32Array(8);this.x=new Float64Array(8);this.st=[];this.z=0;this.a=0;this.bb=0;this.hooks={};this.steps=0;this.unknown=new Map()}
 pg(a){const k=a>>>12;let g=this.p.get(k);if(!g){g=Buffer.alloc(4096);const f=L.at(k*4096);if(f>=0)L.b.copy(g,0,f,Math.min(f+4096,L.b.length));this.p.set(k,g)}return g}
 r8(a){a>>>=0;return this.pg(a)[a&4095]}w8(a,v){a>>>=0;this.pg(a)[a&4095]=v}
 r32(a){return this.r8(a)|this.r8(a+1)<<8|this.r8(a+2)<<16|this.r8(a+3)<<24}w32(a,v){for(let i=0;i<4;i++)this.w8(a+i,v>>>(8*i)&255)}
 ea(o){const m=/\[(.*)\]/.exec(o)[1];if(/fs:/.test(o))return 0x10000;let s=0,sg=1;for(const t of m.split(/\s+/)){if(t==='+'){sg=1;continue}if(t==='-'){sg=-1;continue}const q=/^(\d)\*(\w+)$/.exec(t);let v;if(q)v=q[1]*this.r[RN.indexOf(q[2])];else{const k=RN.indexOf(t);v=k>=0?this.r[k]:hx(t)}s+=sg*v}return s>>>0}
 get(o){let k=RN.indexOf(o);if(k>=0)return this.r[k];if(R8[o]){const[q,s]=R8[o];return this.r[q]>>>s&255}k=R16.indexOf(o);if(k>=0)return this.r[k]&0xffff;if(o.includes('[')){const a=this.ea(o);return o.startsWith('byte')?this.r8(a):o.startsWith('word')?this.r8(a)|this.r8(a+1)<<8:this.r32(a)}return hx(o)|0}
 set(o,v){let k=RN.indexOf(o);if(k>=0){this.r[k]=v;return}if(R8[o]){const[q,s]=R8[o];this.r[q]=this.r[q]&~(255<<s)|(v&255)<<s;return}k=R16.indexOf(o);if(k>=0){this.r[k]=this.r[k]&0xffff0000|v&0xffff;return}const a=this.ea(o);if(o.startsWith('byte'))this.w8(a,v&255);else if(o.startsWith('word')){this.w8(a,v&255);this.w8(a+1,v>>8&255)}else this.w32(a,v)}
 gf(o){return /^xmm/.test(o)?this.x[+o[3]]:o.startsWith('qword')?(()=>{const b=Buffer.alloc(8);const a=this.ea(o);for(let i=0;i<8;i++)b[i]=this.r8(a+i);return b.readDoubleLE()})():F(this.get(o))}
 sf(o,v){if(/^xmm/.test(o))this.x[+o[3]]=v;else this.w32(this.ea(o),I(v))}
 push(v){this.r[4]-=4;this.w32(this.r[4],v)}pop(){const v=this.r32(this.r[4]);this.r[4]+=4;return v}
 arg(i){return this.r32(this.r[4]+4*i)}
 fl(a,b){this.a=a;this.bb=b;this.k='s'}
 cc(c){const a=this.a,b=this.bb,ua=a>>>0,ub=b>>>0;if(this.k==='f'){const n=isNaN(a)||isNaN(b);return{a:a>b,ae:a>=b,b:n||a<b,be:n||a<=b,e:n||a==b,ne:!(n||a==b),p:n,np:!n}[c]}
  return{e:a===b,ne:a!==b,l:a<b,ge:a>=b,le:a<=b,g:a>b,a:ua>ub,ae:ua>=ub,b:ua<ub,be:ua<=ub,s:(a-b|0)<0,ns:(a-b|0)>=0,p:this.par,np:!this.par}[c]}
 run(ip,stop){const ret=0xdead0;this.push(ret);let n=0;for(;;){if(ip===ret)return;if(stop&&stop(ip))return;if(++n>3e6)throw Error('laço em '+ip.toString(16));const i=fetch_(ip);if(!i)throw Error('sem codigo '+ip.toString(16));const[op,o,nx]=i;let to=nx;const g=k=>this.get(o[k]);
  switch(op){case'nop':case'cld':case'wait':break;case'rep':{let n=this.r[1]>>>0;while(n--){this.w32(this.r[7],this.r32(this.r[6]));this.r[6]+=4;this.r[7]+=4}this.r[1]=0;break}case'mov':this.set(o[0],g(1));break;case'movzx':this.set(o[0],g(1));break;case'movsx':{const v=g(1);this.set(o[0],o[1].startsWith('word')||R16.includes(o[1])?v<<16>>16:v<<24>>24);break}
  case'lea':this.set(o[0],this.ea(o[1])|0);break;case'push':this.push(g(0));break;case'pop':this.set(o[0],this.pop());break;
  case'add':{const v=g(0)+g(1)|0;this.set(o[0],v);this.fl(v,0);break}case'sub':{const a=g(0),b=g(1);this.set(o[0],a-b|0);this.fl(a,b);break}case'cmp':{let a=g(0),b=g(1);if(o[0].startsWith('byte')||R8[o[0]]){a=a<<24>>24;b=b<<24>>24}this.fl(a,b);break}
  case'and':{const v=g(0)&g(1);this.set(o[0],v);this.fl(v,0);break}case'or':{const v=g(0)|g(1);this.set(o[0],v);this.fl(v,0);break}case'xor':{const v=g(0)^g(1);this.set(o[0],v);this.fl(v,0);break}
  case'test':{const v=g(0)&g(1);this.fl(v,0);let c=0;for(let q=v&255;q;q>>=1)c+=q&1;this.par=!(c&1);break}case'inc':this.set(o[0],g(0)+1|0);this.fl(g(0),0);break;case'dec':this.set(o[0],g(0)-1|0);this.fl(g(0),0);break;case'neg':this.set(o[0],-g(0)|0);this.fl(g(0),0);break;case'not':this.set(o[0],~g(0));break;
  case'shl':this.set(o[0],g(0)<<(o[1]?g(1):1));break;case'sar':this.set(o[0],g(0)>>(o[1]?g(1):1));break;case'shr':this.set(o[0],g(0)>>>(o[1]?g(1):1));break;case'cdq':this.r[2]=this.r[0]>>31;break;
  case'imul':o.length===3?this.set(o[0],Math.imul(g(1),g(2))):o.length===2?this.set(o[0],Math.imul(g(0),g(1))):this.r[0]=Math.imul(this.r[0],g(0));break;case'idiv':{const a=this.r[0],b=g(0)||1;this.r[0]=a/b|0;this.r[2]=a%b;break}case'div':{const a=this.r[0]>>>0,b=g(0)>>>0||1;this.r[0]=a/b|0;this.r[2]=a%b|0;break}
  case'leave':this.r[4]=this.r[5];this.r[5]=this.pop();break;case'ret':to=this.pop();if(o[0])this.r[4]+=hx(o[0]);break;
  case'jmp':to=o[0].includes('[')?g(0)>>>0:hx(o[0]);break;
  case'call':{if(o[0].includes('[')||RN.includes(o[0])){this.r[0]=0;break}const t=hx(o[0]),h=this.hooks[t];if(h===undefined){this.unknown.set(t,(this.unknown.get(t)||0)+1);this.r[0]=0;this.st.push(0);break}if(h==='run'){this.push(nx);to=t}else{const v=h(this,ip);if(v!==undefined)this.r[0]=v}break}
  case'movsd':case'movss':case'movaps':case'movapd':this.sf(o[0],this.gf(o[1]));break;case'movd':/^xmm/.test(o[0])?this.x[+o[0][3]]=F(g(1)):this.set(o[0],I(this.gf(o[1])));break;case'xorps':case'xorpd':if(o[0]===o[1])this.x[+o[0][3]]=0;else this.x[+o[0][3]]*=-1;break;
  case'mulss':case'mulsd':this.sf(o[0],this.gf(o[0])*this.gf(o[1]));break;case'addss':case'addsd':this.sf(o[0],this.gf(o[0])+this.gf(o[1]));break;case'subss':case'subsd':this.sf(o[0],this.gf(o[0])-this.gf(o[1]));break;case'divss':case'divsd':this.sf(o[0],this.gf(o[0])/this.gf(o[1]));break;
  case'cvtsi2ss':case'cvtsi2sd':this.sf(o[0],this.get(o[1]));break;case'cvttss2si':case'cvttsd2si':this.set(o[0],Math.trunc(this.gf(o[1])));break;case'cvtss2sd':case'cvtsd2ss':this.sf(o[0],this.gf(o[1]));break;
  case'comiss':case'ucomiss':case'comisd':case'ucomisd':this.a=this.gf(o[0]);this.bb=this.gf(o[1]);this.k='f';break;
  case'lahf':{const n=isNaN(this.a)||isNaN(this.bb),e=n||this.a==this.bb;this.set('ah',(e?0x40:0)|(n?4:0)|(n||this.a<this.bb?1:0));break}
  case'fld':this.st.push(this.gf(o[0]));break;case'fldz':this.st.push(0);break;case'fld1':this.st.push(1);break;case'fstp':{const v=this.st.pop()??0;if(o[0].includes('['))this.sf(o[0].replace('qword','dword'),v);break}
  default:if(op[0]==='j'){const v=this.cc(op.slice(1));if(v===undefined)throw Error('cc '+op);if(v)to=hx(o[0]);break}if(/^set/.test(op)){this.set(o[0],this.cc(op.slice(3))?1:0);break}throw Error('op '+op+' '+o+' @'+ip.toString(16))}
  ip=to}}}
module.exports = { Emu, F, I };
