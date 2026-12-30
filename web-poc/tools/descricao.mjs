// Descrição de cada item: quais linhas o cliente mostra (Data/Local/itemtooltip.bmd) com o texto em português (tools/descricao.txt).
// Uso: node tools/descricao.mjs   grava web/descricao.json
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
const here = path.dirname(fileURLToPath(import.meta.url)), local = path.join(here, '../../MuClient/Data/Local'), KEY = [0xfc, 0xcf, 0xab], SIZE = 136, WIDE = 46;
export function lines() { // id do item -> números das linhas, na ordem; registro: grupo, índice, nome de 64 bytes, dois campos e pares linha/cor
  const b = fs.readFileSync(path.join(local, 'itemtooltip.bmd')), out = new Map();
  for (let at = 0; at + SIZE <= b.length; at += SIZE) { const r = Buffer.from(b.subarray(at, at + SIZE).map((v, i) => v ^ KEY[i % 3])); if (!r[4]) continue; const l = []; for (let k = 76; k < SIZE; k += 4) { const n = r.readInt16LE(k); if (n >= 0) l.push(n); } out.set(r.readUInt16LE(0) * 512 + r.readUInt16LE(2), l); }
  return out;
}
export function words() {
  const out = new Map(); for (const l of fs.readFileSync(path.join(here, 'descricao.txt'), 'utf8').split(/\r?\n/)) { if (!l || l[0] === '#') continue; const i = l.indexOf('|'), t = l.slice(i + 1); for (const n of l.slice(0, i).split(',').filter(Boolean)) { if (out.has(+n)) throw new Error('linha repetida: ' + n); out.set(+n, t); } }
  return out;
}
const wrap = t => t.split('/').flatMap(p => { const out = ['']; for (const w of p.split(' ')) { const last = out.at(-1); if (last && last.length + w.length + 1 > WIDE) out.push(w); else out[out.length - 1] = last ? last + ' ' + w : w; } return out; });
export function build() {
  const text = words(), used = new Map(), items = {}; for (const [id, l] of lines()) { const have = l.filter(n => text.has(n)).map(n => { const t = text.get(n); if (!used.has(t)) used.set(t, used.size); return used.get(t); }); if (have.length) items[id] = [...new Set(have)]; }
  return { textos: [...used.keys()].map(wrap), itens: items };
}
if (process.argv[1] === fileURLToPath(import.meta.url)) { const o = build(); fs.writeFileSync(path.join(here, '../web/descricao.json'), JSON.stringify(o)); console.log(Object.keys(o.itens).length, 'itens,', o.textos.length, 'textos'); }
