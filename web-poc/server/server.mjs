// Servidor da PoC: arquivos estáticos e mundo autoritativo por WebSocket. Só aceita este computador.
import { randomBytes } from 'node:crypto';
import fs from 'node:fs';
import http from 'node:http';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { WebSocketServer } from 'ws';
import { Accounts, ensureTestAccount, loadRules } from './accounts.mjs';
import { loadCombat } from './combat.mjs';
import { ITEM_TIME, loadDrops, OWNER_TIME, ZEN_TIME } from './drops.mjs';
import { loadItems } from './items.mjs';
import { dirOf, loadMobs } from './mobs.mjs';
import { isBag } from '../web/rules.js';
import { loadStatus } from './status.mjs';
import { findNear, findPath, loadWorld, stepTime } from './world.mjs';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const REPO = path.resolve(ROOT, '..');
const BASELINE = process.env.POC_BASELINE && path.resolve(process.env.POC_BASELINE); // pasta "motor" da versão anterior, só leitura
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css', '.mp3': 'audio/mpeg', '.wav': 'audio/wav' };
const MAX_CLIENTS = 200, MSGS_PER_SECOND = 20;
const TALK = 5; // distância da conversa com o NPC, em casas para cada lado
const THROW = 3; // até onde se larga um item, em casas: escolha nossa, o servidor original não confere
const MAX_LOOT = 1000; // itens no chão ao mesmo tempo: tabela do cliente, 0x0B932840
const REVIVE = 5000; // 4 s de DieRegen mais 1 s
const VIEW = 15; // ViewRange de Lorencia em MapAttribute.xml: cada um só recebe o que está a até 15 casas
const MAX_CHAT = 60; // MaxInputSize da caixa de conversa: 0x009C9156 no main.exe
const TRIES = 5, TRY_WINDOW = 60000, SESSION_MS = 12 * 3600e3, TICKET_MS = 30000;

export function start({ port = 8090, dataDir = path.join(REPO, 'MuServer/Data'), clientData = path.join(REPO, 'MuClient/Data'), accountsFile = path.join(ROOT, 'dados/contas.json') } = {}) {
  const rules = loadRules(REPO), accounts = new Accounts(accountsFile, rules);
  const world = loadWorld(dataDir), mobs = loadMobs(dataDir, world, 0), hud = loadStatus(dataDir, 0), items = loadItems(dataDir, clientData), combat = loadCombat(dataDir, items, path.join(REPO, 'Database/08_Seed_DefaultData.sql')), drops = loadDrops(dataDir, items);
  const mounts = [['/dist/', path.join(ROOT, 'dist')], ['/assets/', clientData], ['/baseline/', BASELINE], ['/', path.join(ROOT, 'web')]];

  const sessions = new Map(), tickets = new Map(), tries = new Map(), players = new Map(); let nextId = 1; for (const m of mobs.list) m.id = nextId++;
  const local = host => /^(localhost|127\.0\.0\.1)(:\d+)?$/.test(host ?? '');
  const inWorld = a => [...players.values()].some(p => p.account === a) || [...tickets.values()].some(t => t.account === a && t.until > Date.now());
  const outfit = a => { const bare = a.chars.filter(c => !c.items); bare.forEach(items.equip); if (bare.length) accounts.save(); }; // conjunto de teste, uma vez por personagem
  const list = a => (outfit(a), { account: a.name, slots: 10, characters: a.chars, allowed: accounts.allowed(a), classes: rules.classes });

  // Tudo que muda algo é POST com JSON, da própria página.
  const api = {
    login: async (b, _, req, res) => {
      const now = Date.now(), key = String(b.account).toLowerCase().slice(0, 10); for (const [k, t] of tries) if (t.until < now) tries.delete(k);
      const t = tries.get(key) ?? { n: 0, until: now + TRY_WINDOW };
      if (t.n >= TRIES) return [429, { error: 'Muitas tentativas. Espere um minuto.' }];
      t.n++; tries.set(key, t); // conta antes de conferir: pedidos simultâneos também contam
      const a = await accounts.check(b.account, b.password); if (!a) return [401, { error: 'Conta ou senha incorreta.' }];
      if (b.server !== 0) return [409, { error: 'Este servidor ainda não existe na versão web.' }];
      tries.delete(key); for (const [k, s] of sessions) if (s.account === a || s.until < now) sessions.delete(k);
      const sid = randomBytes(24).toString('hex'); sessions.set(sid, { account: a, until: now + SESSION_MS });
      res.setHeader('Set-Cookie', `sid=${sid}; HttpOnly; SameSite=Strict; Path=/`); return [200, list(a)];
    },
    logout: async (_, a) => { for (const [k, s] of sessions) if (s.account === a) sessions.delete(k); return [200, {}]; },
    characters: async (_, a) => [200, list(a)],
    create: async (b, a) => { const error = accounts.create(a, b.name, b.cls); return error ? [409, { error }] : [200, list(a)]; },
    delete: async (b, a) => {
      if (inWorld(a)) return [409, { error: 'Saia do jogo antes de apagar.' }];
      const now = Date.now(), key = '#' + a.name, t = tries.get(key)?.until > now ? tries.get(key) : { n: 0, until: now + TRY_WINDOW };
      if (t.n >= TRIES) return [429, { error: 'Muitas tentativas. Espere um minuto.' }]; t.n++; tries.set(key, t);
      const error = await accounts.remove(a, b.name, b.password); if (error) return [409, { error }]; tries.delete(key); return [200, list(a)];
    },
    enter: async (b, a) => {
      const char = a.chars.find(c => c.name === b.name); if (!char) return [404, { error: 'Personagem não encontrado.' }];
      if (inWorld(a)) return [409, { error: 'Esta conta já está no jogo.' }];
      for (const [k, t] of tickets) if (t.until < Date.now()) tickets.delete(k);
      outfit(a);
      const ticket = randomBytes(24).toString('hex'); tickets.set(ticket, { account: a, char, until: Date.now() + TICKET_MS }); return [200, { ticket, status: hud.status(char), who: { cls: char.cls, str: char.str, agi: char.agi, vit: char.vit, ene: char.ene, cmd: char.cmd, level: char.level }, classes: rules.classes.map(c => c.name), items: items.bag(char), zen: char.zen, ruud: char.ruud, keys: char.keys ?? [], names: mobs.names, marks: hud.marks(n => mobs.list.find(m => m.type === 256 + n)) }];
    },
  };
  async function callApi(name, req, res, send) {
    const json = (code, o) => send(code, JSON.stringify(o), 'application/json; charset=utf-8');
    if (!Object.hasOwn(api, name)) return json(404, { error: 'pedido desconhecido' });
    if (!/^application\/json/.test(req.headers['content-type'] ?? '') || (req.headers.origin && new URL(req.headers.origin).host !== req.headers.host)) return json(403, { error: 'negado' });
    let text = ''; for await (const c of req) { text += c; if (text.length > 2048) return json(413, { error: 'pedido grande demais' }); }
    let body; try { body = JSON.parse(text); } catch { body = null; } if (!body || typeof body !== 'object') return json(400, { error: 'pedido invalido' });
    const s = sessions.get(/(?:^|;\s*)sid=([0-9a-f]{48})/.exec(req.headers.cookie ?? '')?.[1]);
    if (name !== 'login' && !(s?.until > Date.now())) return json(401, { error: 'Entre com a sua conta.' });
    json(...await api[name](body, s?.account, req, res));
  }

  // Modelo de cada item que aparece no corpo: a página monta com ele os outros jogadores.
  const OUTFITS = JSON.stringify(Object.fromEntries([...items.defs.values()].filter(d => d.part >= 0 && d.part < 8).map(d => [d.id, [d.model, d.kb, d.two ? 1 : 0]])));

  const server = http.createServer((req, res) => {
    const send = (code, body, type = 'text/plain') => res.writeHead(code, { 'Content-Type': type, 'Cache-Control': 'no-cache', 'X-Content-Type-Options': 'nosniff' }).end(body);
    let url; try { url = decodeURIComponent(new URL(req.url, 'http://x').pathname); } catch { return send(400, 'pedido invalido'); }
    if (!local(req.headers.host)) return send(403, 'negado');
    if (req.method === 'POST' && url.startsWith('/api/')) return callApi(url.slice(5), req, res, send).catch(e => { console.error(e); if (!res.headersSent) send(500, '{"error":"Erro no servidor."}', 'application/json'); });
    if (req.method !== 'GET') return send(405, 'somente GET');
    if (url === '/api/servers') return send(200, JSON.stringify(rules.servers.map(s => ({ ...s, open: s.code === 0 }))), 'application/json; charset=utf-8');
    if (url === '/api/outfits') return send(200, OUTFITS, 'application/json; charset=utf-8');
    if (url === '/world.att') return send(200, world.att, 'application/octet-stream');
    if (url === '/') url = '/index.html';
    const [prefix, dir] = mounts.find(([p]) => url.startsWith(p));
    if (!dir) return send(404, 'nao encontrado');
    const file = path.join(dir, url.slice(prefix.length));
    if (!file.startsWith(dir + path.sep)) return send(403, 'negado');
    fs.readFile(file, (e, b) => e ? send(404, 'nao encontrado') : send(200, b, TYPES[path.extname(file).toLowerCase()] ?? 'application/octet-stream'));
  });

  const wss = new WebSocketServer({
    server, path: '/world', maxPayload: 256,
    verifyClient: ({ origin, req }) => local(req.headers.host) && players.size < MAX_CLIENTS && (!origin || new URL(origin).host === req.headers.host),
  });
  const msg = (type, id, extra = []) => { const b = Buffer.alloc(5 + extra.length); b[0] = type; b.writeUInt32LE(id, 1); Buffer.from(extra).copy(b, 5); return b; };
  const near = (p, e) => Math.abs(p.x - e.x) <= VIEW && Math.abs(p.y - e.y) <= VIEW;
  const text = (type, id, t) => msg(type, id, Buffer.from(t, 'utf8'));
  const looks = p => { const b = Buffer.alloc(24); items.look(p.char).forEach(([v, lv], i) => { b.writeUInt16LE(v, i * 2); b[16 + i] = lv; }); return msg(9, p.id, b); };
  // Mensagens com dados para a página: 11 mochila e zen, 12 loja aberta, 13 aviso.
  const purse = p => p.ws.send(text(11, p.id, JSON.stringify({ items: items.bag(p.char), zen: p.char.zen })));
  const tell = (p, t) => p.ws.send(text(13, p.id, t));
  const show = p => { const b = looks(p); for (const o of players.values()) if (o.seen.has(p.id)) o.ws.send(b); };
  const appear = e => e.loot ? text(17, e.id, JSON.stringify({ x: e.x, y: e.y, fresh: Date.now() - e.born < 1000, zen: e.zen, it: e.it && items.view(e.it) })) : msg(3, e.id, [e.x, e.y, e.type & 255, e.type >> 8, e.dir]);
  // Mostra ou esconde e para p, conforme a distância. Quem anda (moved) sempre compara com todos.
  const sight = (p, e) => { const n = p === e || (near(p, e) && !e.gone && !(e.dead && !p.seen.has(e.id))); if (n === p.seen.has(e.id)) return; if (n) { p.seen.add(e.id); p.ws.send(appear(e)); if (e.ws) { p.ws.send(text(8, e.id, e.name)); p.ws.send(looks(e)); } } else { p.seen.delete(e.id); p.ws.send(msg(e.loot ? 18 : 4, e.id, e.loot ? [0] : [])); } };
  function walk(e, x, y, ms) {
    const b = msg(2, e.id, [e.x, e.y, x, y, ms & 255, ms >> 8]), from = [...players.values()].filter(p => p.seen.has(e.id));
    for (const p of from) p.ws.send(b); e.dir = dirOf(x - e.x, y - e.y); e.x = x; e.y = y;
    for (const p of players.values()) if (p !== e) sight(p, e);
    if (e.ws) { for (const o of players.values()) sight(e, o); for (const m of mobs.list) sight(e, m); for (const l of loots.values()) sight(e, l); }
  }
  // Sem ninguém no mundo não há para quem andar.
  const loots = new Map(); let healed = 0; const timers = new Set();
  const clock = setInterval(() => { if (players.size) { const now = Date.now(); mobs.tick(now, ground); for (const l of loots.values()) if (now >= l.until) clear(l); if (now - healed >= 1000) { healed = now; for (const p of players.values()) heal(p, now); } } }, 50);

  // ---- combate
  // Mensagens: 14 golpe (quem bate, quem recebe, tipo, dano, vida que sobra em %, velocidade de ataque), 15 morte (quem morre e quem matou), 16 números do próprio personagem.
  const strike = (e, t, { kind, dmg }, left, speed) => { const b = msg(14, e.id, Buffer.alloc(12)); b.writeUInt32LE(t.id, 5); b[9] = kind; b.writeUInt32LE(dmg, 10); b[14] = left; b.writeUInt16LE(speed, 15); const to = [...players.values()].filter(o => o.seen.has(e.id) || o.seen.has(t.id)); for (const o of to) o.ws.send(b); };
  const fallen = (e, by) => { const b = msg(15, e.id, Buffer.alloc(4)); b.writeUInt32LE(by.id, 5); for (const o of players.values()) if (o.seen.has(e.id)) o.ws.send(b); };
  const vital = (p, more = {}) => { Object.assign(p.char, { hp: p.hp, mp: p.mp, shield: p.sd }); if (p.ws.readyState === 1) p.ws.send(text(16, p.id, JSON.stringify({ ...hud.status(p.char), hp: p.hp, mp: p.mp, shield: p.sd, ...more }))); };
  const percent = (hp, max) => hp <= 0 ? 0 : Math.max(1, Math.floor(hp * 100 / max)), later = (ms, f) => { const t = setTimeout(() => { timers.delete(t); f(); }, ms); timers.add(t); };
  // Um segundo de recuperação: a natural e a das poções já bebidas.
  function heal(p, now) { if (p.dead) return; const drunk = drops.soak(p, hud.tops(p.char)), n = p.hp < p.char.life ? combat.heal(p.char.level, now - p.fought) : 0; if (n) p.hp = Math.min(p.char.life, p.hp + n); if (n || drunk) vital(p); }
  const full = p => { const t = hud.tops(p.char); return { hp: t.life, mp: t.mana, sd: t.sd }; };
  // O golpe do monstro sai da vida, sem passar pelo SD.
  function bite(m, p) {
    const r = combat.suffer(m.attack, combat.stats(p.char)); p.fought = Date.now(); p.hp = Math.max(0, p.hp - r.dmg); strike(m, p, r, percent(p.hp, p.char.life), 0); if (r.dmg) vital(p); if (p.hp > 0) return;
    p.dead = true; clearTimeout(p.timer); clearTimeout(p.cool); Object.assign(p, { timer: null, path: [], goal: null, prey: null, fill: {} }); if (p.shop) { p.shop = null; p.ws.send(text(12, p.id, 'null')); }
    fallen(p, m); const lost = combat.lose(p.char, hud.exp); vital(p, { lost }); if (lost.zen) purse(p); accounts.save(); later(REVIVE, () => revive(p));
  }
  const place = () => { const s = world.spawn; let x, y; do { x = s.x0 + Math.floor(Math.random() * (s.x1 - s.x0 + 1)); y = s.y0 + Math.floor(Math.random() * (s.y1 - s.y0 + 1)); } while (!world.walkable(x, y)); return { x, y }; };
  function revive(p) {
    if (!players.has(p.id)) return; for (const o of players.values()) if (o.seen.delete(p.id)) o.ws.send(msg(4, p.id)); Object.assign(p, place(), { dead: false, ...full(p), dir: 1 });
    for (const o of players.values()) { sight(o, p); if (o !== p) sight(p, o); } for (const m of mobs.list) sight(p, m); for (const l of loots.values()) sight(p, l); vital(p);
  }
  const AMMO = { 8: 10, 9: 11 }; // arco pede flecha, besta pede virote
  // Anda até o alcance e bate uma vez. Quem repete o pedido é a página, ao fim de cada golpe, como o cliente do jogo.
  function hunt(p) {
    const m = p.prey, now = Date.now(); if (!m || p.dead) return; if (m.dead || m.gone || !near(p, m)) { p.prey = null; p.path = []; return; }
    const s = combat.stats(p.char), d = Math.trunc(Math.hypot(p.x - m.x, p.y - m.y));
    if (d > s.reach || !mobs.clear(p, m)) {
      if (!p.path.length || p.aim !== m.y * 256 + m.x) { p.aim = m.y * 256 + m.x; p.path = findNear(world, p.x, p.y, m.x, m.y, s.reach) ?? []; if (!p.path.length) { p.prey = null; return p.ws.send(Buffer.from([6, 1])); } }
      return step(p);
    }
    p.path = []; if (world.attr(p.x, p.y) & 1) { p.prey = null; return; } // não se ataca de dentro da área segura
    if (now < p.ready) { clearTimeout(p.cool); p.cool = setTimeout(hunt, p.ready - now, p); return; }
    const bow = [0, 1].find(k => AMMO[items.defs.get(p.char.items[k]?.id)?.kb]), load = bow === undefined ? null : p.char.items[1 - bow]; p.prey = null;
    if (bow !== undefined) { if (items.defs.get(load?.id)?.kb !== AMMO[items.defs.get(p.char.items[bow].id).kb] || !(load.dur > 0)) return tell(p, 'Você está sem munição.'); if (--load.dur <= 0) { delete p.char.items[1 - bow]; show(p); } purse(p); }
    p.ready = now + s.wait; p.fought = now; if (p.x !== m.x || p.y !== m.y) p.dir = dirOf(Math.sign(m.x - p.x), Math.sign(m.y - p.y));
    const r = combat.strike(p.char, s, m.attack), took = Math.min(m.hp, r.dmg); m.hp -= took; if (r.cost) p.hp = Math.max(0, p.hp - r.cost); m.hurt.set(p.id, (m.hurt.get(p.id) ?? 0) + took);
    strike(p, m, r, percent(m.hp, m.max), s.speed); if (r.cost) vital(p); if (m.hp > 0) return later(100, () => { if (players.has(p.id)) mobs.provoke(m, p); });
    const chased = m.prey === p; mobs.kill(m, now); fallen(m, p); const part = [...m.hurt], at = { x: m.x, y: m.y }; later(800, () => { spoils(p, m, at, part, chased); for (const [id, dmg] of part) { const o = players.get(id); if (o && Math.hypot(o.x - at.x, o.y - at.y) <= 20) earn(o, m, dmg / m.max); } });
    later(2000, () => { if (players.has(p.id) && !p.dead) { p.hp = Math.min(p.char.life, p.hp + m.level); vital(p); } }); // gObjMonsterDieLifePlus
  }
  // O que o monstro deixa. O zen vem da experiência do último da lista de dano e só existe se o monstro perseguia quem o matou (gObjMonsterExpDivision).
  function spoils(p, m, at, part, chased) {
    const last = players.get(part.at(-1)?.[0]), top = players.get(part.reduce((a, b) => b[1] > a[1] ? b : a)[0]);
    for (const o of drops.fall(p.char, m, chased && last ? combat.worth(last.char.level, m.attack, part.at(-1)[1] / m.max) : 0)) toss(at.x + (o.dx ?? 0), at.y + (o.dy ?? 0), o, o.it ? top?.char : null);
  }
  function earn(p, m, share) {
    if (p.dead || share <= 0 || p.char.level >= combat.maxLevel) return; const exp = combat.reward(p.char.level, m.attack, share), up = combat.gain(p.char, exp, hud.exp); if (up) Object.assign(p, full(p)); vital(p, { gain: exp, up }); accounts.save();
  }
  // ---- itens no chão. Mensagens: 17 aparece, 18 some (o último byte diz se foi para a mochila de quem recebe).
  function toss(x, y, { it, zen }, owner = null) {
    if (loots.size >= MAX_LOOT || x < 0 || y < 0 || x > 255 || y > 255 || world.attr(x, y) & 12) return null; const now = Date.now();
    const l = { loot: true, id: nextId++, x, y, it, zen, owner, born: now, free: now + OWNER_TIME, until: now + (zen ? ZEN_TIME : ITEM_TIME) }; loots.set(l.id, l); for (const p of players.values()) sight(p, l); return l;
  }
  function clear(l, by) { loots.delete(l.id); for (const p of players.values()) if (p.seen.delete(l.id)) p.ws.send(msg(18, l.id, [p === by ? 1 : 0])); }
  function take(p, l) {
    if (!loots.has(l.id) || Date.now() >= l.until || p.dead || !close(p, l, 2)) return; if (p.shop) return tell(p, 'Feche a loja para pegar o que está no chão.');
    if (l.owner && l.owner !== p.char && Date.now() < l.free) return tell(p, 'Este item ainda pertence a outro jogador.');
    if (l.zen) { p.char.zen = Math.min(items.MAX_ZEN, p.char.zen + l.zen); tell(p, `Você pegou ${l.zen.toLocaleString('pt-BR')} de zen.`); }
    else { if (items.defs.get(l.it.id).ka === 12) return tell(p, 'Este item ainda não pode ser pego na versão web.'); if (items.put(p.char, l.it) < 0) return tell(p, 'Não há espaço no inventário.'); tell(p, `Você pegou ${items.defs.get(l.it.id).name}${l.it.lv ? ' +' + l.it.lv : ''}.`); }
    clear(l, p); accounts.save(); purse(p);
  }
  // Larga um item da mochila ou do corpo. Devolve o motivo da recusa ou ''.
  function lose(p, from, x, y) {
    const it = p.char.items[from]; if (!it) return 'Não há item neste lugar.'; if (p.shop) return 'Feche a loja para largar itens.'; const why = drops.bound(it); if (why) return why;
    if (!close(p, { x, y }, THROW) || world.attr(x, y) & 12) ({ x, y } = p); if (!toss(x, y, { it }, drops.open(it.id) ? null : p.char)) return 'Não é possível largar itens aqui.'; delete p.char.items[from]; if (from < 8) show(p); return '';
  }
  function drink(p, from) {
    const it = isBag(from) && p.char.items[from]; if (!it) return; if (!drops.family(it.id)) return tell(p, 'Este item ainda não pode ser usado na versão web.');
    if (!drops.drink(p, it, hud.tops(p.char), Date.now())) return; if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); purse(p); vital(p);
  }
  const ground = { step: walk, hit: bite, players: () => players.values(), hide: m => { for (const p of players.values()) sight(p, m); }, show: m => { m.dir = Math.floor(Math.random() * 8); for (const p of players.values()) sight(p, m); } };

  const close = (p, n, d = TALK) => Math.abs(p.x - n.x) <= d && Math.abs(p.y - n.y) <= d;
  // Conversa com um NPC: por enquanto, só os que têm loja.
  function talk(p, n) {
    const tabs = items.shops.get(n.type - 256); if (!tabs?.length) return tell(p, `${mobs.names[n.type - 256] ?? 'NPC'}: esta conversa ainda não existe na versão web.`);
    p.shop = n; p.ws.send(text(12, p.id, JSON.stringify({ npc: n.id, name: mobs.names[n.type - 256], tabs: items.counter(n.type - 256) })));
  }
  const arrive = (p, n) => n.loot ? take(p, n) : close(p, n) && talk(p, n);
  // Anda até o NPC ou item se estiver longe e conversa ou pega ao chegar. No cliente o item se pega a uma casa e meia.
  function approach(p, n) {
    if (close(p, n, n.loot ? 1 : TALK)) return arrive(p, n); const route = findNear(world, p.x, p.y, n.x, n.y, n.loot ? 2 : TALK);
    if (!route?.length) return p.ws.send(Buffer.from([6, 1])); p.prey = null; clearTimeout(p.cool); p.goal = n; p.path = route; if (!p.timer) step(p);
  }

  function step(p) {
    p.timer = null; if (p.dead) return;
    const next = p.path.shift(); if (!next) return;
    const [x, y] = next, ms = stepTime(x - p.x, y - p.y);
    walk(p, x, y, ms); if (p.shop && !close(p, p.shop)) p.shop = null, p.ws.send(text(12, p.id, 'null')); if (p.goal && close(p, p.goal, p.goal.loot ? 1 : 2)) p.path = []; if (p.goal && !p.path.length) { const n = p.goal; p.goal = null; arrive(p, n); }
    p.timer = setTimeout(p => { p.timer = null; if (p.prey) hunt(p); else step(p); }, ms, p);
  }

  wss.on('connection', (ws, req) => {
    // O bilhete vale uma vez, por 30 segundos, e já diz a conta e o personagem.
    const key = new URL(req.url, 'http://x').searchParams.get('ticket'), t = tickets.get(key); tickets.delete(key);
    if (!t || t.until < Date.now() || !t.account.chars.includes(t.char) || [...players.values()].some(p => p.account === t.account)) return ws.close(1008, 'bilhete invalido');
    const { account, char } = t, cls = char.cls;
    // Volta para onde saiu. No primeiro acesso nasce em Lorencia, o único mapa simulado (no jogo, algumas classes começam em outros).
    let { x, y } = char;
    if (!(x >= 0 && world.walkable(x, y)) || char.hp === 0) ({ x, y } = place()); // quem saiu morto volta na praça, com a vida cheia
    const p = { id: nextId++, ws, account, char, name: char.name, type: cls, dir: 1, seen: new Set(), x, y, path: [], timer: null, cool: null, prey: null, aim: -1, ready: 0, fought: Date.now(), hp: char.hp > 0 ? Math.min(char.hp, char.life) : char.life, mp: 0, sd: 0, fill: {}, drank: {}, dead: false, left: false, shop: null, goal: null, budget: MSGS_PER_SECOND, at: Date.now() };
    const top = hud.tops(char); p.mp = char.hp === 0 ? top.mana : Math.min(char.mp ?? top.mana, top.mana); p.sd = char.hp === 0 ? top.sd : Math.min(char.shield ?? top.sd, top.sd);
    ws.send(msg(1, p.id));
    players.set(p.id, p); for (const o of players.values()) { sight(p, o); if (o !== p) sight(o, p); } for (const m of mobs.list) sight(p, m); for (const l of loots.values()) sight(p, l);

    ws.on('message', (d, binary) => {
      const now = Date.now(); p.budget = Math.min(MSGS_PER_SECOND, p.budget + (now - p.at) / 1000 * MSGS_PER_SECOND); p.at = now;
      if (--p.budget < 0) return ws.close(1008, 'excesso de mensagens');
      if (binary && d[0] === 2 && d.length === 9) { const r = Buffer.from(d); r[0] = 5; return ws.send(r); }
      if (binary && d[0] === 3 && d.length > 1) { // fala: chega a quem enxerga o personagem
        const t = d.toString('utf8', 1).replace(/[\u0000-\u001f\u007f\ufffd]/g, '').trim(); if ([...t].length > MAX_CHAT) return ws.close(1003, 'mensagem invalida');
        // Só na PoC: /teste 13, /teste 15 exc ou /teste 15 set mudam o que está vestido, para ver os brilhos.
        const trial = /^\/teste (\d{1,2})(?: (exc|set))?$/.exec(t); if (trial && +trial[1] <= 15) { items.polish(char, +trial[1], trial[2]); accounts.save(); purse(p); show(p); return tell(p, `Teste: tudo que você veste agora é +${+trial[1]}${{ exc: ' excelente', set: ' de conjunto' }[trial[2]] ?? ''}.`); }
        if (t) for (const o of players.values()) if (o.seen.has(p.id)) o.ws.send(text(7, p.id, t)); return;
      }
      if (binary && p.dead && ((d[0] === 1 && d.length === 3) || (d[0] >= 4 && d[0] <= 12))) return; // morto só conversa
      if (binary && d[0] === 9 && d.length === 5) { const m = mobs.list.find(m => m.id === d.readUInt32LE(1)); if (m?.foe && !m.dead && near(p, m)) { p.goal = null; p.prey = m; p.aim = -1; if (!p.timer) hunt(p); } return; } // ataca
      if (binary && d[0] === 4 && d.length === 3) { // muda um item de casa: quem decide é o servidor
        const [, from, to] = d, why = items.move(char, from, to); ws.send(msg(10, p.id, [why ? 1 : 0, from, to])); if (!why) accounts.save();
        if (!why && (from < 8 || to < 8)) show(p); return;
      }
      if (binary && d[0] === 5 && d.length === 5) { const n = mobs.list.find(m => m.id === d.readUInt32LE(1)); if (n && n.type >= 456 && near(p, n)) approach(p, n); return; }
      if (binary && ((d[0] === 6 && d.length === 3) || (d[0] === 7 && d.length === 2))) { // compra: aba e casa; venda: casa da mochila
        const why = !p.shop || !close(p, p.shop) ? 'Fale com o vendedor primeiro.' : d[0] === 6 ? items.buy(char, p.shop.type - 256, d[1], d[2]) : items.sell(char, d[1]); if (why) tell(p, why); else accounts.save(); return purse(p);
      }
      if (binary && d[0] === 10 && d.length === 5) { const l = loots.get(d.readUInt32LE(1)); if (l && near(p, l)) approach(p, l); return; } // pega do chão
      if (binary && d[0] === 11 && d.length === 4) { const why = lose(p, d[1], d[2], d[3]); if (why) tell(p, why); else accounts.save(); return purse(p); } // larga: casa e lugar no mapa
      if (binary && d[0] === 12 && d.length === 2) return drink(p, d[1]);
      if (binary && d[0] === 13 && d.length === 5 && d[1] < 4) { char.keys ??= []; for (let i = 0; i < 4; i++) char.keys[i] ??= null; char.keys[d[1]] = [d.readUInt16LE(2), d[4]]; return accounts.save(); } // atalho de item: posição, item e nível
      if (binary && d[0] === 8 && d.length === 1) { p.shop = null; return; }
      if (!binary || d[0] !== 1 || d.length !== 3) return ws.close(1003, 'mensagem invalida');
      const route = findPath(world, p.x, p.y, d[1], d[2]);
      if (!route) return ws.send(Buffer.from([6, 1]));
      p.goal = p.prey = null; clearTimeout(p.cool); p.path = route; if (!p.timer) step(p); // o passo em curso termina no tempo dele
    });
    ws.on('error', () => {});
    ws.on('close', () => { clearTimeout(p.timer); clearTimeout(p.cool); p.left = true; char.hp = p.dead ? 0 : p.hp; char.mp = p.mp; char.shield = p.sd; players.delete(p.id); char.x = p.x; char.y = p.y; accounts.save(); for (const o of players.values()) if (o.seen.delete(p.id)) o.ws.send(msg(4, p.id)); });
  });
  return new Promise(ok => server.listen(port, '127.0.0.1', () => ok({ world, items, combat, mobs, drops, loots, toss, players, accounts, rules, port: server.address().port, close: () => { clearInterval(clock); for (const t of timers) clearTimeout(t); for (const p of players.values()) p.ws.terminate(); wss.close(); server.close(); } })));
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const s = await start({ port: Number(process.env.PORT ?? 8090), ...(process.env.POC_ACCOUNTS && { accountsFile: path.resolve(process.env.POC_ACCOUNTS) }) });
  const note = await ensureTestAccount(s.accounts); if (note) console.log(`Conta de teste criada. A senha está em ${note}`);
  console.log(`PoC em http://localhost:${s.port}`);
}
