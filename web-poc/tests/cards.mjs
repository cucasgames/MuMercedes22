// Cartas da 5ª classe na página, com as telas originais. Uso: node tests/cards.mjs [classe]
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-cartas-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') }), cls = +(process.argv[2] ?? 1), C = s.combat.tree.cards;
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('cartas', PASS); s.accounts.create(s.accounts.data.cartas, 'Folha', 1); const c = s.accounts.data.cartas.chars[0]; Object.assign(c, { cls, evo: 5, level: 400, ml: 1100, str: 3000, agi: 2000, vit: 2000, ene: 2000, cmd: cls === 4 ? 1000 : 0, life: 9000, mana: 5000, skills: [], map: 0, x: 183, y: 100, zen: 1.9e9, ruud: 0, items: { 12: { id: 20 * 512 + 239, lv: 0, dur: 250, opt: 0 }, 13: { id: 20 * 512 + 238, lv: 0, dur: 250, opt: 0 } } });
    const give = (e, at, lv, n) => { const i = C.add(c, { id: e.id, lv, o: e.o, x: e.x, n }); if (at >= 0) assert.equal(C.move(c, i, at), ''); }, mine = (a, b) => C.book.filter(e => e.cls[cls] && C.kinds.get(e.id).a === a && (!b || C.kinds.get(e.id).b === b));
    const art = mine(36); give(art[0], 0, 2, 5); give(mine(43)[0], 3, 0, 0); for (let i = 0; i < 5; i++) give(mine(37, 109 + i)[i], 5 + i, i, i * 2); give(mine(40)[0], 35, 1, 3); for (let i = 0; i < 4; i++) give(mine(38, 109 + i)[1], 15 + i, 0, 1); for (const e of mine(37, 109).slice(3, 8)) give(e, -1, 0, 4);
    await p.front(); await p.until('window.pronto', 60000); await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'cartas',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h => { window.H = h; return 1; })'); await p.until('!!window.H', 20000);
    await p.ev(`(()=>{const f=H.pack.external;window.ult=[];H.pack.external=function(n,...a){ult.push(n+':'+a.join());return f.call(H.pack,n,...a)};return 1})()`); await p.ev('H.sheet.toggle();1'); await p.until('H.sheet.open', 15000); await wait(600); await p.ev(`H.sheet.external('OnClick5thSkillTree');H.sheet.toggle();1`); await p.until('H.pack.board.on&&H.pack.viewer.on&&!!H.pack.book&&!H.pack.busy', 25000); await wait(2500); await p.shot('cartas-tabuleiro.png');
    const click = async ([x, y], button = 'left') => { await p.mouse('mouseMoved', x, y); await wait(150); await p.mouse('mousePressed', x, y, { button, clickCount: 1 }); await wait(100); await p.mouse('mouseReleased', x, y, { button, clickCount: 1 }); await wait(250); }, till = async (f, what) => { const end = Date.now() + 5000; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what + ' ' + await p.ev('ult.slice(-6).join(" ")')); await wait(30); } }, spot = k => p.ev(`H.pack.spot('${k}')`), place = n => p.ev(`H.pack.place(${n})`);
    // Escolher uma carta para a casa 10, que é do tipo 1.
    await click(await place(10)); await p.until('H.pack.chooser.on', 5000); await wait(1200); await p.shot('cartas-escolha.png'); await click(await spot('e1')); await till(() => c.deck[10], 'pôr a carta'); assert.equal(C.kinds.get(c.deck[10].id).b, 109);
    // Tirar com o botão direito.
    await click(await place(18), 'right'); await till(() => !c.deck[18], 'tirar a carta');
    // Subir pelo livro.
    const at = await p.ev(`H.pack.shown.findIndex(e=>e&&e[0]===${art[0].id}&&e[2]===${art[0].x})`); await click(await spot('l' + at)); await p.until('H.pack.works.on', 5000); await wait(1200); await p.shot('cartas-subir.png'); await p.ev(`H.pack.external('onClickbtnOk',0);1`); await till(() => c.deck[0].lv === 3, 'subir'); assert.equal(c.deck[0].n, 4);
    await p.ev(`H.pack.external('onClickbtnReturn');1`); await wait(300); await p.ev(`H.pack.external('onClickbtnOk',1);1`); await till(() => c.deck[0].n === 3, 'trocar a que sobra'); console.log(await p.ev('ult.slice(-5).join(" ")')); await p.ev(`H.pack.external('onClickbtnCancel');1`);
    await p.ev(`H.pack.external('onClickViewTypeToggle');1`); await wait(900); await p.shot('cartas-lista.png');
    console.log('erros', JSON.stringify(await p.ev('H.vm.errors.slice(0,4).map(String)'))); assert.equal(await p.ev('H.vm.errors.length'), 0); assert.deepEqual(p.errors, []); console.log('cartas na tela ok');
  } catch (e) { failed = 1; console.error(e); await p.shot('cartas-erro.tmp.png').catch(() => 0); console.log(p.errors.slice(0,3)); console.log(await p.ev('JSON.stringify([H.vm.errors.slice(0,4).map(String),ult.slice(-8)])').catch(() => '')); } return failed;
});
await s.close?.(); process.exit(code ?? 0);
