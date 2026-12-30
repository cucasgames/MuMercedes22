// Textos das missões em português. missions-pt.json: resumo do texto em inglês do cliente (ou do nome no XML do servidor) → tradução NOSSA. Texto que mudar no cliente volta a aparecer em inglês.
import fs from 'node:fs';
import { createHash } from 'node:crypto';
const TEXT = JSON.parse(fs.readFileSync(new URL('./missions-pt.json', import.meta.url), 'utf8'));
export const keyOf = s => createHash('sha1').update(s.trim()).digest('hex').slice(0, 12), translated = s => keyOf(s) in TEXT;
export const pt = s => TEXT[keyOf(s)] ?? s;
