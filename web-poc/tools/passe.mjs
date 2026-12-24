// Calendário do Season Pass do cliente (Lang.mpr, mupassinfo.txt, bloco 0). O XML do servidor para em 3 de dezembro de 2026; o cliente traz as temporadas seguintes. Uso: node tools/passe.mjs
import fs from 'node:fs'; import path from 'node:path'; import { openLang } from './lang.mjs';
const client = path.resolve(process.argv[2] ?? '../MuClient'), b = openLang(client).read('mupassinfo.txt'), text = b.toString(b[0] === 0xff ? 'utf16le' : 'latin1');
const l = [...text.split(/^end/m)[0].matchAll(/^(\d+)\s+"([\d-]+ [\d:]+)"\s+"([\d-]+ [\d:]+)"/gm)].map(m => ({ id: +m[1], start: m[2], end: m[3] }));
if (!l.length) throw new Error('mupassinfo.txt sem temporadas'); fs.writeFileSync('server/season-calendar.json', JSON.stringify(l, null, 1) + '\n'); console.log('ok', l.length, l[0].start, l.at(-1).end);
