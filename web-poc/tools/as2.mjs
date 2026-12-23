// Mostra o código AS2 de uma tela, para estudo. Uso: node tools/as2.mjs tela.raw [filtro de classe]
import fs from 'node:fs'; import { inflate, parse } from '../web/swf.js'; import { decode } from '../web/avm1.js';
const [file, want = ''] = process.argv.slice(2), mv = parse(await inflate(new Uint8Array(fs.readFileSync(file))));
const BIN = { 0x0a: '+', 0x0b: '-', 0x0c: '*', 0x0d: '/', 0x0e: '==', 0x0f: '<', 0x10: '&&', 0x11: '||', 0x13: 'eq', 0x21: '.', 0x29: 'lt', 0x3f: '%', 0x47: '+', 0x48: '<', 0x49: '==', 0x54: 'instanceof', 0x60: '&', 0x61: '|', 0x62: '^', 0x63: '<<', 0x64: '>>', 0x65: '>>>', 0x66: '===', 0x67: '>', 0x68: 'gt' };
const PROPS = ['_x', '_y', '_xscale', '_yscale', '_currentframe', '_totalframes', '_alpha', '_visible', '_width', '_height', '_rotation', '_target', '_framesloaded', '_name', '_droptarget', '_url', '_highquality', '_focusrect', '_soundbuftime', '_quality', '_xmouse', '_ymouse'];
function show(ins, ind, regs = {}) {
  const st = [], out = [], pop = () => st.pop() ?? '¿', q = s => /^"[A-Za-z_$][\w$]*"$/.test(s) ? s.slice(1, -1) : null, say = s => out.push(ind + s), targets = new Set(ins.filter(i => i.to != null).map(i => i.to));
  const args = () => { const n = +pop(), l = []; for (let i = 0; i < n; i++) l.push(pop()); return l.join(', '); }, mem = (o, k) => q(k) ? `${o}.${q(k)}` : `${o}[${k}]`;
  ins.forEach((i, n) => {
    if (targets.has(n)) say(`L${n}:`);
    const { op } = i;
    if (op === 0x96) for (const v of i.v) st.push(v && v.reg != null ? regs[v.reg] ?? 'r' + v.reg : JSON.stringify(v) ?? 'undefined');
    else if (BIN[op]) { const b = pop(), a = pop(); st.push(`(${a} ${BIN[op]} ${b})`); }
    else if (op === 0x12) st.push('!' + pop()); else if (op === 0x17) { const v = pop(); if (/[(=]/.test(v)) say(v); }
    else if (op === 0x1c) { const k = pop(); st.push(q(k) ?? `eval(${k})`); } else if (op === 0x1d || op === 0x3c) { const v = pop(), k = pop(); say(`${op === 0x3c ? 'var ' : ''}${q(k) ?? k} = ${v}`); } else if (op === 0x41) say('var ' + pop());
    else if (op === 0x4e) { const k = pop(), o = pop(); st.push(mem(o, k)); } else if (op === 0x4f) { const v = pop(), k = pop(), o = pop(); say(`${mem(o, k)} = ${v}`); }
    else if (op === 0x3d) { const f = pop(); st.push(`${q(f) ?? f}(${args()})`); } else if (op === 0x52) { const k = pop(), o = pop(); st.push(k === '""' || k === 'undefined' ? `${o}(${args()})` : `${mem(o, k)}(${args()})`); }
    else if (op === 0x40) { const f = pop(); st.push(`new ${q(f) ?? f}(${args()})`); } else if (op === 0x53) { const k = pop(), o = pop(); st.push(`new ${mem(o, k)}(${args()})`); }
    else if (op === 0x42) st.push(`[${args()}]`); else if (op === 0x43) { const c = +pop(), l = []; for (let k = 0; k < c; k++) { const v = pop(); l.unshift(`${pop()}: ${v}`); } st.push(`{${l.join(', ')}}`); }
    else if (op === 0x87) { const v = pop(), r = regs[i.r] ?? 'r' + i.r; if (ins[n + 1]?.op === 0x17) say(`${r} = ${v}`), st.push(''); else st.push(`(${r} = ${v})`); }
    else if (op === 0x9d) say(`if ${pop()} goto L${i.to}`); else if (op === 0x99) say(`goto L${i.to}`); else if (op === 0x3e) say('return ' + pop());
    else if (op === 0x50) st.push(`(${pop()} + 1)`); else if (op === 0x51) st.push(`(${pop()} - 1)`); else if (op === 0x4c) { const v = pop(); st.push(v, v); } else if (op === 0x4d) { const a = pop(), b = pop(); st.push(a, b); }
    else if (op === 0x44) st.push(`typeof ${pop()}`); else if (op === 0x18 || op === 0x4a) st.push(`Number(${pop()})`); else if (op === 0x4b || op === 0x46 || op === 0x55) st.push((op === 0x4b ? 'String' : 'enum') + `(${pop()})`);
    else if (op === 0x22) { const k = pop(), o = pop(); st.push(`${o}.${PROPS[k] ?? k}`); } else if (op === 0x23) { const v = pop(), k = pop(), o = pop(); say(`${o}.${PROPS[k] ?? k} = ${v}`); }
    else if (op === 0x8e || op === 0x9b) { const rn = { ...i.pre }; i.params.forEach(p => { if (p.reg) rn[p.reg] = p.name; }); const head = `function ${i.name}(${i.params.map(p => p.name).join(', ')})`, body = show(i.body, ind + '  ', rn); if (i.name) say(head + ' {\n' + body + '\n' + ind + '}'); else st.push(head + ' {\n' + body + '\n' + ind + '}'); }
    else if (op === 0x69) { const s = pop(); say(`class ${pop()} extends ${s}`); } else if (op === 0x3a || op === 0x3b) { const k = pop(); st.push(op === 0x3a ? `delete ${mem(pop(), k)}` : 'delete ' + k); } else if (op === 0x26) say(`trace(${pop()})`); else if (op === 0x34) st.push('getTimer()'); else if (op === 0x30) st.push(`random(${pop()})`);
    else if (op === 0x81) say('gotoFrame ' + i.frame); else if (op === 0x9f) say('goto ' + pop()); else if (op === 0x2b) { const o = pop(), c = pop(); st.push(`cast(${o}, ${c})`); } else if (op === 0) say('end'); else say(`<${op.toString(16)}>`);
  });
  return out.join('\n');
}
const names = new Map([...mv.exports].map(([k, v]) => [v, k]));
for (const [id, a, e] of mv.init) if ((names.get(id) ?? '').includes(want)) console.log(`// ==== ${names.get(id) ?? id}\n` + show(decode(mv.code, a, e), ''));
const walk = (s, n) => s.frames.forEach((f, i) => f.forEach(t => { if (t.op === 'code') { const x = show(decode(mv.code, t.a, t.e), '  '); if (x.trim() !== 'end' && n.includes(want)) console.log(`// ${n} quadro ${i + 1}\n` + x); } for (const ev of t.events ?? []) if (n.includes(want)) console.log(`// ${n} evento ${ev.mask.toString(16)} em ${t.name ?? t.id}\n` + show(decode(mv.code, ev.a, ev.e), '  ')); }));
walk(mv.root, 'raiz'); for (const [id, c] of mv.chars) if (c.type === 'sprite') walk(c, names.get(id) ?? 'sprite ' + id);
