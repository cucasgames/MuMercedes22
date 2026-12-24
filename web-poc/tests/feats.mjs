// Magias dos chefes na página: cada uma é lançada pelo servidor e tem de tocar no navegador. Uso: node tests/feats.mjs [parte/partes] → results/magias-chefes.png (só a parte 1)
import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { randomBytes } from 'node:crypto'; import assert from 'node:assert/strict';
import { start } from '../server/server.mjs'; import { wait, withChrome } from './chrome.mjs';
const [part, parts] = (process.argv[2] ?? '1/1').split('/').map(Number), PASS = randomBytes(6).toString('hex'), dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-feitos-')), s = await start({ port: 0, accountsFile: path.join(dir, 'contas.json') });
const book = JSON.parse(fs.readFileSync('web/magias/chefes.json')), SHOW = [[459, 35], [459, 37], [504, 64], [716, 107], [734, 114], [746, 118], [673, 97], [593, 82]], all = Object.entries(book).flatMap(([n, l]) => l.map(k => [+n, k])).filter((_, i) => i % parts === part - 1);
const code = await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`); let failed = 0;
  try {
    await s.accounts.add('feitos', PASS); s.accounts.create(s.accounts.data.feitos, 'Plateia', 1); const c = s.accounts.data.feitos.chars[0]; Object.assign(c, { cls: 1, level: 1000, map: 0, x: 135, y: 125, items: {}, zen: 0 }); await p.front(); await p.until('window.pronto', 60000);
    await p.ev(`fetch('/api/login',{method:'POST',headers:{'Content-Type':'application/json'},body:JSON.stringify({account:'feitos',password:'${PASS}',server:0})}).then(()=>{delete window.pronto;location.reload();return 1})`); await wait(500); await p.until('window.pronto', 60000);
    await p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent==='Entrar').click();1`); await p.until('cli.m._poc_stat(9) > 0 && document.getElementById("espera").hidden', 40000); const P = [...s.players.values()][0], Z = P.zone; for (const m of Z.mobs.list) if (m.foe) m.next = Infinity; await wait(1500);
    await p.ev('window.plays=[];{const f=cli.m._magic_follow;cli.m._magic_follow=(a,b)=>{plays.push(b);return f(a,b)}};1'); const shots = [], silent = []; let last = 0, m = null;
    const act = async (n, k, photo) => {
      if (last !== n) { if (m) s.vanish(Z, m); m = Z.mobs.spawn(n, 136, 128, 1, 0, { once: true, still: true, next: Infinity }); s.born(Z, m); m.next = Infinity; m.reach = 0; m.tame = true; last = n; if (n === 519) { const o = Z.mobs.spawn(518, 134, 129, 1, 0, { once: true, still: true, next: Infinity }); s.born(Z, o); o.next = Infinity; o.reach = 0; o.tame = true; o.hp = o.max / 2; } /* a cura precisa de outro monstro ferido por perto */ await wait(900); }
      let ok = false; for (let t = 0; t < 2 && !ok; t++) { P.hp = 1e9; P.dead = false; P.buffs = {}; s.spells.cast(m, P, k); for (let i = 0; i < 30 && !ok; i++) { await wait(40); ok = await p.ev(`plays.includes(${1e6 + n * 1000 + k})`); } } // a segunda vez é para quem ainda estava baixando a gravação
      if (!ok) silent.push(`${n}-${k}`); if (photo) { await wait(500); await p.shot('t.tmp.png'); shots.push([fs.readFileSync('results/t.tmp.png').toString('base64'), `${s.zone(0).mobs.names?.[n] ?? n} · magia ${k}`]); }
    };
    if (part === 1) { for (const [n, k] of SHOW) if (book[n]?.includes(k)) await act(n, k, true); const q = await open('about:blank'); await q.ev(`document.documentElement.style.height='100%';document.body.style="margin:0;overflow:hidden;height:100%";document.body.innerHTML=${JSON.stringify(shots.map(([b, n]) => `<div style="float:left;width:25%;height:50%;overflow:hidden;position:relative;font:bold 13px sans-serif;color:#ff0"><img style="position:absolute;left:50%;margin-left:-760px;top:-120px" src="data:image/png;base64,${b}"><span style="position:relative">${n}</span></div>`).join(''))};1`); await wait(500); await q.shot('magias-chefes.png'); await p.front(); }
    for (const [n, k] of all) await act(n, k); assert.deepEqual(silent, [], 'magias que não tocaram');
    // Só se aceita faltar o que o próprio cliente não tem (há monstros que apontam para arquivos que não vieram).
    const here = f => { const w = path.join('../MuClient/Data', f.replace(/^\/assets\//, '')), b = path.basename(w).toLowerCase().replace(/\.\w+$/, ''); try { return fs.readdirSync(path.dirname(w)).some(x => x.toLowerCase().replace(/\.\w+$/, '') === b); } catch { return false; } }, gone = await p.ev('cli.info.missing'); assert.deepEqual(gone.filter(here), [], 'arquivos que existem e não carregaram'); if (gone.length) console.log('o cliente não tem:', gone.join(', '));
  } catch (e) { failed = 1; console.error(e); await p.shot('feitos-erro.tmp.png').catch(() => {}); }
  if (p.errors?.length) { failed = 1; console.log(p.errors.slice(0, 5)); } return failed;
});
fs.rmSync('results/t.tmp.png', { force: true }); await s.close(); fs.rmSync(dir, { recursive: true, force: true }); if (!code) console.log(`magias dos chefes ${part}/${parts}: ok, ${all.length} magias`); process.exit(code ? 1 : 0);
