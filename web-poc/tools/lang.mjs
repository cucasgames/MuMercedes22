// Textos do cliente: MuClient/Data/Lang.mpr é um ZIP com senha, coberto por um XOR de três bytes. A senha é lida do executável, não fica aqui.
// Uso: node tools/lang.mjs ../MuClient               lista os arquivos
//      node tools/lang.mjs ../MuClient "Text(kor).txt"   mostra um deles
import fs from 'node:fs';
import path from 'node:path';
import { pathToFileURL } from 'node:url';
import { inflateRawSync } from 'node:zlib';
const COVER = [0x20, 0x13, 0x77], KEY_AT = 0x01D8A19C; // unpacked_main.exe
function keyOf(exe) {
  const b = fs.readFileSync(exe), pe = b.readUInt32LE(60), base = b.readUInt32LE(pe + 52), first = pe + 24 + b.readUInt16LE(pe + 20);
  for (let s = first, n = b.readUInt16LE(pe + 6); n--; s += 40) { const at = KEY_AT - base - b.readUInt32LE(s + 12); if (at >= 0 && at < b.readUInt32LE(s + 16)) { const p = b.readUInt32LE(s + 20) + at; return b.subarray(p, b.indexOf(0, p)); } }
  throw new Error('senha não encontrada em ' + exe);
}
const CRC = Uint32Array.from({ length: 256 }, (_, n) => { for (let k = 0; k < 8; k++) n = n & 1 ? 0xEDB88320 ^ n >>> 1 : n >>> 1; return n; }), crc = (c, b) => (CRC[(c ^ b) & 255] ^ c >>> 8) >>> 0;

export function openLang(client) {
  const KEY = keyOf(path.join(client, 'unpacked_main.exe')), d = fs.readFileSync(path.join(client, 'Data/Lang.mpr')); for (let i = 0; i < d.length; i++) d[i] ^= COVER[i % 3];
  const end = d.lastIndexOf(Buffer.from([0x50, 0x4b, 5, 6])); if (end < 0) throw new Error('Lang.mpr: formato desconhecido');
  const list = new Map(); let p = d.readUInt32LE(end + 16);
  for (let n = d.readUInt16LE(end + 10); n--;) { const name = d.toString('latin1', p + 46, p + 46 + d.readUInt16LE(p + 28)).replace(/^\\/, ''); list.set(name.toLowerCase(), p); p += 46 + d.readUInt16LE(p + 28) + d.readUInt16LE(p + 30) + d.readUInt16LE(p + 32); }
  // Cifra clássica do ZIP: 12 bytes de cabeçalho e um DEFLATE comum.
  const read = name => {
    const c = list.get(name.toLowerCase()); if (c === undefined) throw new Error('Lang.mpr: falta ' + name);
    const h = d.readUInt32LE(c + 42), at = h + 30 + d.readUInt16LE(h + 26) + d.readUInt16LE(h + 28), o = Buffer.from(d.subarray(at, at + d.readUInt32LE(c + 20))); let a = 0x12345678, b = 0x23456789, k = 0x34567890;
    const step = x => { a = crc(a, x); b = Math.imul(b + (a & 255), 134775813) + 1 >>> 0; k = crc(k, b >>> 24); }; for (const x of KEY) step(x);
    for (let i = 0; i < o.length; i++) { const t = k | 2; o[i] ^= Math.imul(t & 0xffff, (t ^ 1) & 0xffff) >>> 8 & 255; step(o[i]); }
    return inflateRawSync(o.subarray(12));
  };
  return { names: [...list.keys()], read };
}

if (process.argv[2] && import.meta.url === pathToFileURL(process.argv[1]).href) { const l = openLang(process.argv[2]), n = process.argv[3]; if (n) process.stdout.write(l.read(n)); else console.log(l.names.join('\n')); }
