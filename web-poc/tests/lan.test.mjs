// Modo da rede da casa: quem entra e quem fica de fora.
import assert from 'node:assert/strict';
import fs from 'node:fs';
import http from 'node:http';
import os from 'node:os';
import path from 'node:path';
import { loadSite } from '../server/site.mjs';
import { start } from '../server/server.mjs';
const dir = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-casa-')), site = env => loadSite(dir, env);
const shut = site({}); assert.equal(shut.bind, '127.0.0.1'); assert.ok(!shut.knows('192.168.0.5:8090') && !shut.near('192.168.0.9') && shut.near('127.0.0.1') && shut.knows('localhost:8090'));
const home = site({ MU_LAN: '192.168.0.5' }); assert.ok(home.knows('192.168.0.5:8090') && home.knows('localhost:8090') && home.near('::ffff:192.168.0.9')); assert.ok(!home.knows('192.168.0.55:8090') && !home.knows('mal.exemplo.com') && !home.near('192.168.1.9') && !home.near('8.8.8.8'));
for (const v of ['8.8.8.8', '0.0.0.0', '192.168.0', '10.1.2.3.4', 'casa']) assert.throws(() => site({ MU_LAN: v }), v); assert.throws(() => site({ MU_LAN: '192.168.0.5', MU_SITE: 'https://jogo.exemplo.com' }));
const s = await start({ port: 0, adminPort: 0, env: { MU_LAN: '192.168.0.5' }, accountsFile: path.join(dir, 'c.json') }), adm = await s.admin.ready;
const get = (port, host) => new Promise((ok, no) => http.get({ host: '127.0.0.1', port, path: '/', headers: { host } }, r => { r.resume(); ok(r.statusCode); }).on('error', no));
assert.equal(await get(s.port, '192.168.0.5:' + s.port), 200); assert.equal(await get(s.port, 'mal.exemplo.com'), 403); assert.equal(await get(adm, '192.168.0.5:' + adm), 403); console.log('rede da casa: ok'); process.exit(0);
