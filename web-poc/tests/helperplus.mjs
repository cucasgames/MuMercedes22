// Convite digitado do Helper Plus, com cliques e teclas de verdade: quem lidera escreve o nome, confere e começa; a outra pessoa aceita na própria tela. Uso: node tests/helperplus.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { fresh } from '../server/helper.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-convite-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const until = async (f, what, ms = 8000) => { const end = Date.now() + ms; while (!f()) { if (Date.now() > end) throw new Error('tempo esgotado: ' + what); await wait(50); } };
const code = await withChrome(async open => {
  // Um endereço para cada pessoa: o cookie de entrada é por endereço.
  const join = async (host, account, name, cls) => {
    const p = await open(`http://${host}:${s.port}/`); await s.accounts.add(account, PASS); s.accounts.create(s.accounts.data[account], name, cls); const c = s.accounts.data[account].chars[0]; Object.assign(c, { level: 400, map: 0, x: 133, y: 158, helper: fresh(), helpOff: 1 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'${account}',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 60000); await p.ev('telas.then(h => { window.H = h; return 1; })'); c.zen = 5e6;
    p.c = c; p.P = [...s.players.values()].find(o => o.name === name); return p;
  };
  const a = await join('localhost', 'plusa', 'Lidera', 1), b = await join('127.0.0.1', 'plusb', 'Convida', 2); let failed = 0;
  const point = (p, expr) => p.ev(`(()=>{const n=${expr};if(!n)return null;const m=n.world(),q=H.S.canvas.getBoundingClientRect().width/H.S.w,o=n.o;return [(m[4]+o._width/2*Math.abs(m[0]/((o._xscale||100)/100)))*q,(m[5]+o._height/2*Math.abs(m[3]/((o._yscale||100)/100)))*q]})()`);
  const press = async (p, xy) => { assert.ok(xy, 'peça da tela não achada'); await p.front(); await p.mouse('mouseMoved', ...xy); await wait(120); for (const t of ['mousePressed', 'mouseReleased']) { await p.mouse(t, ...xy, { button: 'left', clickCount: 1 }); await wait(120); } await wait(300); };
  const write = async (p, text) => { for (const ch of text) { await p.cmd('Input.dispatchKeyEvent', { type: 'keyDown', key: ch, text: ch }); await p.cmd('Input.dispatchKeyEvent', { type: 'keyUp', key: ch }); await wait(40); } await wait(200); }, row = (i, k) => `H.autos.w.at('mcLeaderMacro.mcPartyMember${i}.${k}')`;
  try {
    await a.front(); await a.ev(`H.autos.external('topmenu', 'MacroMenu', { data: 'AutomaticMacroStart' });1`); await a.until('H.autos.open && H.autos.data', 20000); await wait(1200); await a.shot('convite-aberta.png');
    const at = (i, k, more) => a.ev(`${row(i, k)}?.o.${more}`), name = async (i, text) => { await press(a, [616, 184 + 27 * (i - 1)]); await press(a, [576, 212 + 27 * (i - 1)]); assert.equal(await at(i, 'dmPartyState', 'selectedIndex'), 1, 'Convidar'); await press(a, await point(a, row(i, 'tiCharacterName'))); await write(a, text); assert.equal(await at(i, 'tiCharacterName', 'text'), text); if (i === 1 && text === 'Convida') await a.shot('convite-digitado.png'); await press(a, await point(a, row(i, 'btnCharacterJoin'))); };
    // Nome que não existe: a tela avisa, limpa o campo e deixa escrever de novo.
    await name(1, 'Ninguem'); await a.until("H.autos.w.at('mcLeaderMacro.mcPartyMember1.tiCharacterName').o.text === ''", 4000); assert.equal(await at(1, 'tiCharacterName', 'disabled'), false); await a.shot('convite-inexistente.tmp.png');
    await press(a, await point(a, row(1, 'tiCharacterName'))); await write(a, 'Convida'); await a.shot('convite-digitado.png'); await press(a, await point(a, row(1, 'btnCharacterJoin'))); await a.until("H.autos.w.at('mcLeaderMacro.mcPartyMember1.tiCharacterName').o.disabled === true", 4000); assert.equal(await at(1, 'tiCharacterName', 'text'), 'Convida'); assert.equal(a.P.x, 133, 'digitar não anda');
    // Começar: o convite chega na outra tela, e o Helper Plus espera a resposta.
    await press(a, [559, 514]); await until(() => a.P.plus, 'começar'); assert.equal(a.P.plus.step, 'call'); assert.equal(a.P.plus.need, 2); await b.front(); await wait(1500); await b.shot('convite-recebido.png'); assert.equal(a.P.plus.step, 'call', 'espera a resposta');
    await press(b, [585, 316]); await until(() => a.P.party?.list.length === 2, 'aceitar'); assert.equal(a.P.party.list[0], a.P); assert.equal(a.P.party.list[1], b.P); await until(() => a.P.plus?.ground, 'reservar o campo'); await until(() => a.P.zone.n === a.P.plus?.ground.map && !a.P.travel, 'viagem', 40000); await a.front(); await a.until('!H.autos.open && H.autos.on', 6000); await wait(1500); await a.shot('convite-grupo.tmp.png');
    // Reabrir com o grupo formado mostra o nome como integrante.
    await a.ev('H.autos.stop();1'); await until(() => !a.P.plus, 'parar'); await wait(400); await a.ev('H.autos.toggle();1'); await a.until('H.autos.open', 8000); await wait(800); assert.equal(await at(1, 'tfPartyState', 'text'), 'No grupo'); assert.equal(await at(1, 'tiCharacterName', 'text'), 'Convida'); await a.shot('convite-no-grupo.png');
    for (const p of [a, b]) assert.deepEqual(p.errors.filter(e => !/favicon/.test(String(e))), []); console.log('Convite do Helper Plus ok');
  } catch (e) { failed = 1; console.error(e); await a.shot('convite-falha.tmp.png').catch(() => {}); await b.shot('convite-falha-b.tmp.png').catch(() => {}); } return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(code);
