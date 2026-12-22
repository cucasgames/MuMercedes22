// Fotografa os 16 bustos da criação. Uso: node tests/busts.mjs [classe...]
import { randomBytes } from 'node:crypto';
import fs from 'node:fs';
import os from 'node:os';
import path from 'node:path';
import { start } from '../server/server.mjs';
import { wait, withChrome } from './chrome.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-bustos-')), PASS = randomBytes(6).toString('hex'), s = await start({ port: 0, accountsFile: path.join(dir, 'c.json') }); await s.accounts.add('teste', PASS);
const only = process.argv.slice(2).map(Number);
await withChrome(async open => {
  const p = await open(`http://localhost:${s.port}/`), click = t => p.ev(`[...document.querySelectorAll('#ui button')].find(b=>b.textContent.includes(${JSON.stringify(t)})).click();1`);
  await p.until('window.pronto', 60000); await click('Regular'); await p.ev(`document.querySelectorAll('#ui input')[0].value='teste';document.querySelectorAll('#ui input')[1].value='${PASS}';document.querySelector('#ui form').requestSubmit();1`);
  await p.until(`!!document.querySelector('.lista')`, 60000); await click('Criar'); await wait(500);
  for (let i = 0; i < 16; i++) { if (only.length && !only.includes(i)) continue; await p.ev(`document.querySelectorAll('.cls')[${i}].click();1`); await wait(1800); await p.shot(`busto-${String(i).padStart(2, '0')}.tmp.png`); }
  console.log(p.errors, await p.ev('cli.info.missing.join()'));
});
s.close(); fs.rmSync(dir, { recursive: true, force: true }); process.exit(0);
