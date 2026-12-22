// Cria duas contas de teste com as 16 classes já com atributos e magias, para ver os efeitos sem subir de nível. Uso, com o servidor desligado: node tools/magias.mjs
// Nível, atributos, vida e mana são valores de teste. As contas que já existem não mudam.
import { randomBytes } from 'node:crypto';
import fs from 'node:fs';
import net from 'node:net';
import path from 'node:path';
import { Accounts, ensureTestAccount, loadRules } from '../server/accounts.mjs';
import { loadItems } from '../server/items.mjs';
import { loadSkills } from '../server/skills.mjs';
const ROOT = path.resolve(import.meta.dirname, '..'), REPO = path.resolve(ROOT, '..'), D = path.join(REPO, 'MuServer/Data'), id = (g, i) => g * 512 + i;
if (await new Promise(ok => { const c = net.connect(8090, '127.0.0.1', () => { c.destroy(); ok(true); }); c.on('error', () => ok(false)); })) { console.error('Desligue o servidor antes: ele guarda as contas na memória.'); process.exit(1); }
const rules = loadRules(REPO), acc = new Accounts(path.join(ROOT, 'dados/contas.json'), rules), items = loadItems(D, path.join(REPO, 'MuClient/Data')), skills = loadSkills(D, items), note = []; await ensureTestAccount(acc);
const GEAR = { 0: { 0: id(5, 0) }, 1: { 0: id(0, 1) }, 2: { 0: id(4, 15), 1: id(4, 0) }, 3: { 0: id(0, 1) }, 4: { 0: id(2, 8) }, 9: { 0: id(0, 1) }, 13: { 0: id(0, 1) }, 15: { 0: id(0, 1) } };
const NAMES = ['Mago', 'Cavaleiro', 'Elfa', 'Gladiador', 'LordeNegro', 'Invocadora', 'Lutador', 'Lanceira', 'MagaRunica', 'Matadora', 'Pistoleira', 'MagoDeLuz', 'Lemuriana', 'Ilusao', 'Alquimista', 'Cruzado'];
for (const [name, from] of [['magias1', 0], ['magias2', 8]]) {
  if (acc.data[name]) { console.log(`${name}: já existe, não mudou.`); continue; } const password = randomBytes(6).toString('base64url').replace(/[-_]/g, 'x'); await acc.add(name, password); note.push(`Conta: ${name}`, `Senha: ${password}`, '');
  for (let cls = from; cls < from + 8; cls++) {
    const bag = Object.fromEntries(Object.entries(GEAR[cls] ?? {}).map(([k, n]) => [k, { id: n, lv: 0, dur: 200, opt: 0 }])), known = [...skills.defs.values()].filter(d => d.classes[cls] === 1 && !(d.id >= 19 && d.id <= 23)).map(d => d.id); for (let i = 0; i < 4; i++) bag[12 + i] = { id: id(14, i < 2 ? 3 : 6), lv: 0, dur: 3, opt: 0 };
    if (cls === 0) { known.splice(known.indexOf(14), 1); bag[20] = { id: id(15, 13), lv: 0, dur: 1, opt: 0 }; } // o pergaminho de Inferno, para experimentar o aprendizado
    acc.data[name].chars.push({ name: NAMES[cls], cls, level: 300, str: 600, agi: 400, vit: 200, ene: 900, cmd: 400, life: 3000, mana: 3000, items: bag, zen: 1e6, skills: known });
  }
}
acc.save(); if (note.length) { const f = path.join(ROOT, 'dados/contas-das-magias.txt'); fs.appendFileSync(f, note.join('\r\n') + '\r\n'); console.log('Contas criadas. Senhas em', f); }
