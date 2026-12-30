// Descrição dos itens na página: números e textos do cliente original. Uso: node tests/dicas.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs'; import { build, lines, words } from '../tools/descricao.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-dicas-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), id = (g, i) => g * 512 + i, it = (g, i, more = {}) => ({ id: id(g, i), lv: 0, skill: 0, luck: 0, opt: 0, dur: 20, ...more });
// ---- sem página: o arquivo está em dia e cada linha existe no cliente
assert.deepEqual(JSON.parse(fs.readFileSync(new URL('../web/descricao.json', import.meta.url), 'utf8')), build()); const all = lines(), real = new Set([...all.values()].flat()); for (const n of words().keys()) assert.ok(real.has(n), 'linha sem item: ' + n);
const say = (g, i, more) => s.items.tips(it(g, i, more)).filter(t => t[0] === 'w').map(t => t[1]).join(' | ');
assert.equal(say(5, 0), 'Dano mágico: +3%'); assert.equal(say(5, 0, { lv: 9 }), 'Dano mágico: +34%'); assert.match(say(5, 21), /^Maldição: \+\d+%$/); assert.match(say(2, 8), /^Dano do Dark Spirit: \+\d+%/); assert.match(say(12, 3), /Dano: \+32%.*Absorve 25%/); assert.match(say(12, 36), /Dano: \+39%.*Absorve 39%/); assert.equal(say(13, 8, { lv: 2 }), 'Resistência a gelo: 3'); assert.match(say(15, 3), /^Dano da magia: \d+ ~ \d+$/);
// Escudos: os 13 de cada linha do cliente (1165 e 1513) e só eles.
for (const [n, t] of [[1165, 'defesa do escudo'], [1513, 'Defesa do Dark Horse']]) assert.deepEqual([...s.items.defs.keys()].filter(i => say(i >> 9, i & 511).includes(t)).sort((a, b) => a - b), [...all].filter(([i, l]) => l.includes(n) && s.items.defs.has(i)).map(([i]) => i).sort((a, b) => a - b), 'linha ' + n);
for (const [i] of s.items.defs) s.items.face(it(i >> 9, i & 511)); // nenhuma dica quebra
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('dicas1', PASS); s.accounts.create(s.accounts.data.dicas1, 'Leitora', 0); const c = s.accounts.data.dicas1.chars[0]; Object.assign(c, { cls: 0, level: 350, map: 0, x: 130, y: 130, zen: 1000, ruud: 0 }); c.items = {};
    const LIST = [[12, 5, 0, { lv: 9, luck: 1, opt: 2 }], [14, 15, 3], [17, 12, 4, { lv: 5 }], [40, 14, 13], [41, 13, 8, { lv: 3 }], [42, 14, 224], [43, 14, 45], [36, 13, 3]]; for (const [k, g, i, more] of LIST) c.items[k] = it(g, i, more);
    await p.front(); await p.until('window.pronto', 60000); await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'dicas1',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await p.ev('H.bag.toggle(true);1'); await wait(1500);
    await p.ev(`import('/inventory.js').then(m => { window.D = m.describe; return 1; })`); const text = k => p.ev(`D(H.bag.bag[${k}], H.bag.who, H.bag.classes).replace(/<br>/g, '\\n').replace(/<[^>]*>/g, '')`);
    assert.match(await text(12), /Dano mágico: \+34%/); assert.match(await text(14), /Dano da magia: \d+/); assert.match(await text(17), /Absorve \d+% do dano/); assert.match(await text(40), /Aumenta o nível do item até \+6/); assert.match(await text(41), /Resistência a gelo: 4/); assert.match(await text(42), /200% de experiência/);
    for (const [k, name] of [[12, 'cajado'], [17, 'asa.tmp'], [40, 'joia.tmp'], [42, 'luz.tmp']]) { const [x, y] = await p.ev(`H.bag.rect(${k})`); await p.mouse('mouseMoved', x, y); await wait(700); await p.shot(`dica-${name}.png`); }
  } catch (e) { failed = 1; console.error(e); await p.shot('dica-erro.tmp.png').catch(() => {}); }
  if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } console.log(failed ? 'dicas: FALHOU' : 'dicas na página ok'); return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
