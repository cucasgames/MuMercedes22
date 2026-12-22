// Servidor da PoC: arquivos estáticos e mundo autoritativo por WebSocket. Só aceita este computador.
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { WebSocketServer } from 'ws';
import { findPath, loadWorld, stepTime } from './world.mjs';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const REPO = path.resolve(ROOT, '..');
const BASELINE = process.env.POC_BASELINE && path.resolve(process.env.POC_BASELINE); // pasta "motor" da versão anterior, só leitura
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css' };
const MAX_CLIENTS = 200, MSGS_PER_SECOND = 20;

export function start({ port = 8090, dataDir = path.join(REPO, 'MuServer/Data'), clientData = path.join(REPO, 'MuClient/Data') } = {}) {
  const world = loadWorld(dataDir);
  const mounts = [['/dist/', path.join(ROOT, 'dist')], ['/assets/', clientData], ['/baseline/', BASELINE], ['/', path.join(ROOT, 'web')]];

  const server = http.createServer((req, res) => {
    const send = (code, body, type = 'text/plain') => res.writeHead(code, { 'Content-Type': type, 'Cache-Control': 'no-cache', 'X-Content-Type-Options': 'nosniff' }).end(body);
    let url; try { url = decodeURIComponent(new URL(req.url, 'http://x').pathname); } catch { return send(400, 'pedido invalido'); }
    if (req.method !== 'GET') return send(405, 'somente GET');
    if (url === '/world.att') return send(200, world.att, 'application/octet-stream');
    if (url === '/') url = '/index.html';
    const [prefix, dir] = mounts.find(([p]) => url.startsWith(p));
    if (!dir) return send(404, 'nao encontrado');
    const file = path.join(dir, url.slice(prefix.length));
    if (!file.startsWith(dir + path.sep)) return send(403, 'negado');
    fs.readFile(file, (e, b) => e ? send(404, 'nao encontrado') : send(200, b, TYPES[path.extname(file).toLowerCase()] ?? 'application/octet-stream'));
  });

  const players = new Map(); let nextId = 1;
  const wss = new WebSocketServer({
    server, path: '/world', maxPayload: 64,
    verifyClient: ({ origin, req }) => players.size < MAX_CLIENTS && (!origin || new URL(origin).host === req.headers.host),
  });
  const msg = (type, id, extra = []) => { const b = Buffer.alloc(5 + extra.length); b[0] = type; b.writeUInt32LE(id, 1); Buffer.from(extra).copy(b, 5); return b; };
  const all = b => { for (const p of players.values()) p.ws.send(b); };

  function step(p) {
    p.timer = null;
    const next = p.path.shift(); if (!next) return;
    const [x, y] = next, ms = stepTime(x - p.x, y - p.y);
    all(msg(2, p.id, [p.x, p.y, x, y, ms & 255, ms >> 8]));
    p.x = x; p.y = y; p.timer = setTimeout(step, ms, p);
  }

  wss.on('connection', (ws, req) => {
    const cls = Number(new URL(req.url, 'http://x').searchParams.get('class') ?? 1);
    if (![0, 1, 2].includes(cls)) return ws.close(1008, 'classe invalida');
    let x, y; const s = world.spawn;
    do { x = s.x0 + Math.floor(Math.random() * (s.x1 - s.x0 + 1)); y = s.y0 + Math.floor(Math.random() * (s.y1 - s.y0 + 1)); } while (!world.walkable(x, y));
    const p = { id: nextId++, ws, cls, x, y, path: [], timer: null, budget: MSGS_PER_SECOND, at: Date.now() };
    ws.send(msg(1, p.id));
    for (const o of players.values()) ws.send(msg(3, o.id, [o.x, o.y, o.cls]));
    players.set(p.id, p); all(msg(3, p.id, [x, y, cls]));

    ws.on('message', (d, binary) => {
      const now = Date.now(); p.budget = Math.min(MSGS_PER_SECOND, p.budget + (now - p.at) / 1000 * MSGS_PER_SECOND); p.at = now;
      if (--p.budget < 0) return ws.close(1008, 'excesso de mensagens');
      if (binary && d[0] === 2 && d.length === 9) { const r = Buffer.from(d); r[0] = 5; return ws.send(r); }
      if (!binary || d[0] !== 1 || d.length !== 3) return ws.close(1003, 'mensagem invalida');
      const route = findPath(world, p.x, p.y, d[1], d[2]);
      if (!route) return ws.send(Buffer.from([6, 1]));
      p.path = route; if (!p.timer) step(p); // o passo em curso termina no tempo dele
    });
    ws.on('error', () => {});
    ws.on('close', () => { clearTimeout(p.timer); players.delete(p.id); all(msg(4, p.id)); });
  });
  return new Promise(ok => server.listen(port, '127.0.0.1', () => ok({ world, players, port: server.address().port, close: () => { for (const p of players.values()) p.ws.terminate(); wss.close(); server.close(); } })));
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const s = await start({ port: Number(process.env.PORT ?? 8090) });
  console.log(`PoC em http://localhost:${s.port}`);
}
