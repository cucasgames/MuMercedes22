// Monta a pasta que vai para o servidor publicado, só com o que o jogo lê. Uso: node tools/pacote.mjs <pasta nova> [--com-cliente]
// Sem --com-cliente ficam de fora os recursos do MuClient (uns 4 GB), que podem ser enviados à parte. Nada é alterado no projeto.
import { fork } from 'node:child_process'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { fileURLToPath } from 'node:url';
const HERE = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..'), REPO = path.resolve(HERE, '..');
if (process.send) {
  // Liga o servidor anotando cada arquivo que ele abre, e passa por todos os mapas.
  const seen = new Set(), note = f => { if (typeof f !== 'string' && !(f instanceof URL)) return; const p = path.resolve(f instanceof URL ? fileURLToPath(f) : f); if (p.startsWith(REPO + path.sep)) seen.add(p); }; for (const k of ['readFileSync', 'readdirSync', 'openSync', 'statSync', 'existsSync']) { const old = fs[k]; fs[k] = (f, ...a) => { note(f); return old(f, ...a); }; }
  const { start } = await import('../server/server.mjs'), s = await start({ port: 0, accountsFile: path.join(process.argv[2], 'contas.json') }), bad = []; for (const n of s.maps.files.keys()) try { s.zone(n); } catch (e) { bad.push([n, e.message]); } await s.stop(); process.send({ files: [...seen], bad }, () => process.exit());
} else {
  const [to, ...flags] = process.argv.slice(2), out = to && path.resolve(to); if (!out) { console.error('Uso: node tools/pacote.mjs <pasta nova> [--com-cliente]'); process.exit(1); } if (fs.existsSync(out) && fs.readdirSync(out).length) { console.error('A pasta já existe e não está vazia. Escolha outra: nada foi apagado.'); process.exit(1); } if (out.startsWith(REPO + path.sep)) { console.error('Escolha uma pasta fora do projeto.'); process.exit(1); }
  const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-pacote-')), got = await new Promise((ok, no) => { const k = fork(fileURLToPath(import.meta.url), [tmp], { stdio: ['ignore', 'ignore', 'inherit', 'ipc'] }); k.once('message', ok); k.once('exit', c => no(new Error('o servidor não abriu: ' + c))); }); fs.rmSync(tmp, { recursive: true, force: true });
  let files = 0, size = 0; const put = (from, rel, data) => { const f = path.join(out, rel); fs.mkdirSync(path.dirname(f), { recursive: true }); if (data === undefined) fs.copyFileSync(from, f); else fs.writeFileSync(f, data); files++; size += fs.statSync(f).size; }, all = (dir, rel) => { for (const f of fs.readdirSync(dir, { recursive: true })) if (fs.statSync(path.join(dir, f)).isFile()) put(path.join(dir, f), path.join(rel, f)); };
  for (const d of ['server', 'web', 'admin', 'publicar']) all(path.join(HERE, d), path.join('web-poc', d)); for (const f of ['package.json', 'package-lock.json', 'tools/moedas.mjs', 'tools/lang.mjs', 'dist/cliente.js', 'dist/cliente.wasm']) put(path.join(HERE, f), path.join('web-poc', f));
  // No Linux o nome precisa bater letra por letra: aqui aparece o que o código pede com outra grafia. O arquivo vai com o nome pedido.
  const real = got.files.filter(f => fs.existsSync(f) && fs.realpathSync.native(f) !== f).map(f => `${path.relative(REPO, f)} (o nome é ${path.basename(fs.realpathSync.native(f))})`);
  // Do config.ini do DataServer, que tem senhas, vão só as regras que o jogo lê.
  const strip = t => t.split(/\r?\n/).filter(l => /^\s*(\w+CreateMinLevel|CharacterCreateLimitPerDay|CharacterDeleteMaxLevel|GensRankingUpdateTimeHour)\s*=/.test(l)).join('\n') + '\n', hot = [];
  // CustomRank.xml e ItemBank.xml trazem a senha do arquivo do cliente: o jogo não a usa, e ela vai em branco.
  const blank = t => t.replace(/\bPassword="[^"]*"/g, 'Password=""');
  // Há listas que o jogo só lê quando precisa delas (as quedas de cada mapa, na primeira morte): estas pastas vão inteiras, mesmo o que não foi aberto ao ligar.
  const asked = new Set(got.files.map(f => f.toLowerCase())), more = ['Items', 'Events', 'Monsters', 'Map', 'Skills', 'ItemBags', 'Shops', 'ChaosCards', 'CashShop'].flatMap(d => fs.readdirSync(path.join(REPO, 'MuServer/Data', d), { recursive: true }).map(f => path.join(REPO, 'MuServer/Data', d, f))).filter(f => fs.statSync(f).isFile() && !asked.has(f.toLowerCase()));
  for (const f of [...got.files, ...more]) {
    const rel = path.relative(REPO, f); if (/^web-poc[\\/]/.test(rel) || !fs.existsSync(f)) continue; if (fs.statSync(f).isDirectory()) { if (!rel.startsWith('MuClient')) for (const n of fs.readdirSync(f)) { const g = path.join(f, n); if (fs.statSync(g).isFile()) put(g, path.join(rel, n)); } continue; }
    if (/1\. DataServer[\\/]config\.ini$/i.test(rel)) put(f, rel, Buffer.from(strip(fs.readFileSync(f, 'latin1')), 'latin1')); else if (/Plugins[\\/](CustomRank|ItemBank)\.xml$/i.test(rel)) put(f, rel, Buffer.from(blank(fs.readFileSync(f, 'latin1')), 'latin1')); else put(f, rel); if (/\.(ini|xml)$/i.test(rel) && /(password|scriptkey|\bpwd)\s*=\s*"?[^\s"]/i.test(fs.readFileSync(path.join(out, rel), 'latin1'))) hot.push(rel);
  }
  if (flags.includes('--com-cliente')) { const OK = /\.(ozj|ozt|ozd|ozg|ozp|ozb|bmd|map|att|obj|wav|mp3)$/i, D = path.join(REPO, 'MuClient/Data'); for (const f of fs.readdirSync(D, { recursive: true })) if (OK.test(f)) put(path.join(D, f), path.join('MuClient/Data', f)); }
  if (real.length) console.log(`Pedidos com outra grafia, já acertados no pacote: ${real.length}\n  ${real.slice(0, 5).join('\n  ')}`);
  console.log(`Pacote em ${out}: ${files} arquivos, ${(size / 1048576).toFixed(0)} MB.`); for (const [n, e] of got.bad) console.log(`Mapa ${n} não abriu: ${e}`); if (hot.length) { console.error('ATENÇÃO, há senha ou chave em: ' + hot.join(', ')); process.exit(1); } console.log('Nenhuma senha ou chave nos arquivos de configuração do pacote. Siga web-poc/publicar/LEIA-ME.md.');
}
