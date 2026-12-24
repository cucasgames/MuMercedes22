// O jogo em celular e tablet: telas pequenas, toque emulado. Uso: node tests/phone.mjs
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-fone-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const code = await withChrome(async open => {
  const p = await open('about:blank'); let failed = 0;
  const size = (width, height, dpr) => p.cmd('Emulation.setDeviceMetricsOverride', { width, height, deviceScaleFactor: dpr, mobile: true });
  try {
    await p.cmd('Emulation.setTouchEmulationEnabled', { enabled: true, maxTouchPoints: 5 }); await size(844, 390, 2);
    await p.cmd('Page.navigate', { url: `http://localhost:${s.port}/` }); await p.front(); await wait(800); await p.until('window.pronto', 60000); await wait(2500); await p.shot('fone-entrada.tmp.png');
    await s.accounts.add('fone', PASS); s.accounts.create(s.accounts.data.fone, 'Dedo', 1); Object.assign(s.accounts.data.fone.chars[0], { level: 300, map: 0, x: 135, y: 125, str: 500, agi: 300, vit: 300, ene: 200, cmd: 0, skills: [41, 42, 43, 48, 19, 22] });
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'fone',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000); await wait(1500); await p.shot('fone-personagens.tmp.png');
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); await p.ev('telas.then(h=>{window.H=h;return 1})'); await wait(2500); await p.shot('fone-jogo.tmp.png');
    const P = [...s.players.values()][0], Z = P.zone; for (const m of Z.mobs.list) if (m.foe) m.next = Infinity;
    // Dedos de verdade, pelo protocolo do navegador.
    const send = (type, l) => p.cmd('Input.dispatchTouchEvent', { type, touchPoints: l.map(([x, y], id) => ({ x, y, id })) }), tap = async (x, y, ms = 60) => { await send('touchStart', [[x, y]]); await wait(ms); await send('touchEnd', []); await wait(120); };
    const mid = async sel => p.ev(`(()=>{const e=${sel},b=e.getBoundingClientRect();return b.width?[b.left+b.width/2,b.top+b.height/2]:null})()`), press = async (sel, ms) => { const at = await mid(sel); assert.ok(at, 'à vista: ' + sel); await tap(...at, ms); };
    await wait(400); assert.equal(await p.ev("document.getElementById('toque').hidden"), false); await p.shot('celular-jogo.png');
    // Direcional: segurar para a direita anda enquanto o dedo está lá, e para ao soltar.
    const [sx, sy] = await mid("document.querySelector('#toque .pau')"), from = [P.x, P.y]; await send('touchStart', [[sx, sy]]); await send('touchMove', [[sx + 50, sy]]); await wait(1800); const far = Math.hypot(P.x - from[0], P.y - from[1]); await send('touchEnd', []); await wait(900); const stop = [P.x, P.y]; await wait(700); assert.ok(far >= 3, 'andou ' + far); assert.deepEqual([P.x, P.y], stop, 'parou');
    // Toque no chão anda; segurar o dedo continua andando.
    await tap(520, 120); await wait(900); assert.notDeepEqual([P.x, P.y], stop, 'toque no chão'); await wait(1200);
    // Atacar acha o monstro mais perto; a magia mira nele.
    const M = Z.mobs.list.find(m => m.foe && !m.dead && m.x > 100 && m.y > 40); s.travel(P, { map: 0, x: M.x - 2, y: M.y, dir: 1 }); for (let i = 0; i < 100 && P.travel; i++) await wait(100); await p.until('document.getElementById("espera").hidden', 20000); P.hp = 1e6; for (const m of Z.mobs.list) if (m !== M && m.foe && Math.hypot(m.x - M.x, m.y - M.y) < 14) s.vanish(Z, m); M.reach = 0; M.hp = M.max = 1e9; await p.until(`cli.m._poc_type_of(${M.id}) >= 256`, 6000); await wait(900); await press("document.querySelector('#toque .bater')"); await wait(1500); assert.equal(await p.ev('cli.m._poc_prey()'), M.id); assert.ok(M.hp < 1e9, 'golpe'); await p.shot('fone-ataque.tmp.png');
    const spells = await p.ev('H.spells.spells.filter(Boolean).length'); assert.ok(spells >= 5, 'magias'); { P.mana = 1e6; const hp = M.hp; await press("document.querySelector('#toque .m')", 500); await wait(900); assert.ok(M.hp < hp, 'magia acertou'); await p.shot('fone-magia.tmp.png'); }
    // Poção pelo botão.
    const pot = () => p.ev("H.keys.find(0)?.count ?? 0"), had = await pot(); P.hp = 10; await p.ev("0"); if (await mid("document.querySelector('#toque [aria-label=\"Poção Q\"]')")) { await press("document.querySelector('#toque [aria-label=\"Poção Q\"]')"); await wait(700); assert.equal(await pot(), had - 1, 'poção'); }
    // Menu, inventário, lupa com dois dedos e dois toques para vestir ou tirar.
    await press("[...document.querySelectorAll('#toque .topo button')][0]"); await wait(300); await p.shot('celular-menu.png'); await press("[...document.querySelectorAll('#toque .t-menu button')].find(b=>b.textContent==='Inventário')"); await p.until('H.bag.open', 6000); await wait(1300); assert.ok(await p.ev("document.querySelector('#toque .d').hidden"), 'botões saem da frente da mochila'); await p.shot('fone-bolsa.tmp.png');
    await send('touchStart', [[640, 180], [740, 180]]); for (let i = 1; i <= 8; i++) { await send('touchMove', [[640 - i * 6, 180], [740 + i * 6, 180]]); await wait(30); } await send('touchEnd', []); await wait(900); assert.ok(await p.ev('toque.zoom') > 1.5, 'lupa'); await p.shot('celular-lupa.png');
    const put = Object.keys(P.char.items).find(k => +k < 12 && +k > 1), r = await p.ev(`H.bag.rect(${put}).map((v, i) => v - H.S.pan[i])`); if (put && r[0] > 0 && r[0] < 844 && r[1] > 0 && r[1] < 390) { await tap(...r); await tap(...r); await wait(900); assert.equal(P.char.items[put], undefined, 'dois toques tiram o item'); }
    await press("[...document.querySelectorAll('#toque .topo button')][1]"); await wait(500); assert.equal(await p.ev('toque.zoom'), 1); await p.ev('H.bag.toggle(false);1'); await wait(500);
    // Conversa: abre o campo de texto de verdade, que chama o teclado do aparelho.
    await press("[...document.querySelectorAll('#toque .topo button')][0]"); await press("[...document.querySelectorAll('#toque .t-menu button')].find(b=>b.textContent==='Conversar')"); await wait(500); assert.equal(await p.ev("document.activeElement.id"), 'escrita'); await p.cmd('Input.insertText', { text: 'oi do celular' }); await wait(300); await p.shot('fone-conversa.tmp.png');
    // O teclado cobre metade da tela: o campo sobe e fica à vista. Quando ele fecha, tudo volta.
    const board = h => p.ev(`Object.defineProperty(visualViewport,'height',{configurable:true,get:()=>${h}});visualViewport.dispatchEvent(new Event('resize'));document.getElementById('escrita').getBoundingClientRect().bottom`); assert.ok(await board(190) <= 190, 'campo acima do teclado'); await p.shot('fone-teclado.tmp.png'); await board(390); assert.equal(await p.ev("document.getElementById('jogo').getBoundingClientRect().top"), 0); await p.ev('delete visualViewport.height;1');
    // Banco: dois dedos aumentam a janela e não apertam nada nela.
    await p.ev("H.S.press(27,true);H.S.press(27,false);1"); await p.ev("H.hotkey(74);1"); await p.until("document.getElementById('banco')&&!document.getElementById('banco').hidden", 6000); await wait(500); const wide = await p.ev("document.getElementById('banco').getBoundingClientRect().width"); await send('touchStart', [[380, 200], [460, 200]]); for (let i = 1; i <= 6; i++) { await send('touchMove', [[380 - i * 8, 200], [460 + i * 8, 200]]); await wait(30); } await send('touchEnd', []); await wait(300); assert.ok(await p.ev("document.getElementById('banco').getBoundingClientRect().width") > wide * 1.6, 'banco aumentado'); await p.shot('fone-banco.tmp.png'); await p.ev("H.hotkey(74);1"); await wait(500); assert.equal(await p.ev("document.getElementById('banco').style.transform"), '');
    // Jogo lento: a imagem 3D perde pontos; fluido de novo: recupera.
    assert.deepEqual(await p.ev("(()=>{const l=leveza,o=[];l.q=l.cap=1;l.slow=l.fast=0;for(let i=0;i<4;i++)l.tune(15);o.push(l.q);for(let i=0;i<99;i++)l.tune(15);o.push(l.q);for(let i=0;i<20;i++)l.tune(60);o.push(l.q);l.on=false;l.q=1;return o})()"), [.875, .5, .625]);
    await size(390, 844, 2); await wait(1200); await p.shot('fone-em-pe.tmp.png'); await size(1180, 820, 2); await wait(1200); await p.shot('celular-tablet.png');
    console.log('memória da placa', await p.ev('Math.round(cli.m._poc_stat(6)/1048576)'), 'MB; wasm', await p.ev('Math.round(cli.m._poc_stat(4)/1048576)'), 'MB'); assert.deepEqual(await p.ev('H.vm.errors.map(String).slice(0,3)'), []);
  } catch (e) { failed = 1; console.error(e); await p.shot('fone-falha.tmp.png').catch(() => {}); }
  if (p.errors.length) { failed = 1; console.log(p.errors.slice(0, 5)); } return failed;
});
await s.close(); fs.rmSync(dir, { recursive: true, force: true }); if (!code) console.log('celular: ok'); process.exit(code ? 1 : 0);
