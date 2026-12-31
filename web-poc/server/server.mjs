// Servidor da PoC: arquivos estáticos e mundo autoritativo por WebSocket. Só aceita este computador.
import { createHash, randomBytes } from 'node:crypto';
import fs from 'node:fs';
import http from 'node:http';
import { openAdmin } from './admin.mjs';
import { loadVendors } from './vendors.mjs';
import { loadStarter } from './starter.mjs';
import { loadSite } from './site.mjs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';
import { WebSocketServer } from 'ws';
import { Accounts, PASSWORD, ensureTestAccount, loadRules } from './accounts.mjs';
import { CRITICAL, EXCELLENT, loadCombat } from './combat.mjs';
import { purseOf } from './cards.mjs';
import { loadDrops } from './drops.mjs'; import { RATES, setRates } from './rates.mjs'; import { PLANS } from './plans.mjs'; import { loadEditor } from './editor.mjs';
import { loadItems } from './items.mjs';
import { INSTANCE, loadMaps, loadRovers } from './maps.mjs';
import { dirOf, isNpc, loadMobs } from './mobs.mjs';
import { evoOf, isBag, total, typeOf } from '../web/rules.js';
import { loadSkills } from './skills.mjs';
import { loadSheet } from './sheet.mjs';
import { loadStatus } from './status.mjs';
import { HOSTS, loadEvents } from './events.mjs'; import { loadLocals } from './locals.mjs';
import { loadSpells } from './spells.mjs';
import { loadRaids } from './raids.mjs';
import { loadSiege } from './siege.mjs';
import { loadCrywolf } from './crywolf.mjs';
import { loadAcheron } from './acheron.mjs'; import { loadMining } from './mining.mjs'; import { loadMarriage } from './marriage.mjs'; import { loadLabyrinth } from './labyrinth.mjs'; import { loadSatchel } from './satchel.mjs'; import { loadArtifacts } from './artifacts.mjs';
import { loadInvasions, LOST, PASS, WHOLE } from './invasions.mjs';
import { KEEPER as VAULT_KEEPER, loadStorage, spaces } from './storage.mjs';
import { loadUpkeep } from './upkeep.mjs';
import { loadHelper } from './helper.mjs';
import { GOBLIN, loadChaos } from './chaos.mjs'; import { CARD_MASTER } from './lottery.mjs'; import { EXTENSION, loadLucky } from './lucky.mjs'; import { loadSouls } from './souls.mjs'; import { loadTail } from './tail.mjs'; import { loadLimits } from './limits.mjs'; import { FOLIAGE, loadFestive, SANTA, SPIRIT, VILLAGE } from './festive.mjs'; import { loadMoss, MOSS } from './moss.mjs'; import { M as PASSE, loadSeason, tally } from './season.mjs';
// Pergaminhos Oblivion, protocol.cpp:15915: qual árvore zeram e qual parte dela (0: inteira).
const OBLIVION = Object.fromEntries([[152, 3, 1], [156, 3, 1], [153, 3, 2], [157, 3, 2], [154, 3, 3], [158, 3, 3], [155, 3, 0], [159, 3, 0], [509, 4, 0]].map(([i, n, part]) => [13 * 512 + i, [n, part]]));
import { HARMONY_NPCS, loadForge, SEED_NPCS } from './forge.mjs';
import { loadFriends } from './friends.mjs';
import { loadMarket } from './market.mjs';
import { loadBosses } from './bosses.mjs';
import { BOOK, EVO, GOLD, loadEvo } from './evomon.mjs'; import { DECK, HAND, POCKET, SPECIAL, loadMinigames } from './minigames.mjs';
import { KEEPER, loadGuilds } from './guild.mjs';
import { loadParty } from './party.mjs';
import { loadGens, STEWARDS } from './gens.mjs';
import { loadUnion, RIVAL } from './union.mjs';
import { loadSoccer } from './soccer.mjs';
import { loadScramble } from './scramble.mjs';
import { loadCommands } from './commands.mjs'; import { loadResets } from './resets.mjs'; import { loadLadder } from './ladder.mjs';
import { loadSwitches, OFF } from './switches.mjs';
import { loadQuests } from './quests.mjs';
import { loadPvp } from './pvp.mjs';
import { loadBuffs } from './buffs.mjs';
import { loadMastery } from './mastery.mjs';
import { loadPenalty } from './penalty.mjs';
import { loadTrainer, TRAINER } from './trainer.mjs';
import { ADNIEL, loadElement, loadSoul } from './element.mjs';
import { loadArts } from './arts.mjs';
import { CASTLES, loadRavens, isOrder, orderOf, orders } from './mounts.mjs';
import { MONICA, muunLooks } from './muun.mjs';
import { loadMissions } from './missions.mjs';
import { loadBoxes } from './boxes.mjs'; import { JAMES, loadRuud } from './ruud.mjs'; import { loadCash, vipOf } from './cash.mjs'; import { loadBonus } from './bonus.mjs';
import { loadHunting } from './hunting.mjs'; import { loadHuntPoint } from './huntpoint.mjs'; import { loadBank } from './bank.mjs'; import { loadRebuy } from './rebuy.mjs'; import { loadOffline } from './offline.mjs'; import { loadHelperPlus } from './helperplus.mjs';
import { findNear, findPath, loadWorld, stepMs } from './world.mjs';
import * as pace from './pace.mjs';
import * as combo from './combo.mjs';

const ROOT = path.resolve(path.dirname(fileURLToPath(import.meta.url)), '..');
const REPO = path.resolve(ROOT, '..');
const BASELINE = process.env.POC_BASELINE && path.resolve(process.env.POC_BASELINE); // pasta "motor" da versão anterior, só leitura
const SERVED = new Set(['.ozj', '.ozt', '.ozd', '.ozg', '.ozp', '.ozb', '.bmd', '.map', '.att', '.obj', '.wav', '.mp3', '.ogg']); // da pasta do cliente só saem estes: lá também há scripts, chave e programas
const TYPES = { '.html': 'text/html; charset=utf-8', '.js': 'text/javascript', '.wasm': 'application/wasm', '.css': 'text/css', '.mp3': 'audio/mpeg', '.wav': 'audio/wav', '.ogg': 'audio/ogg' };
const MSGS_PER_SECOND = 20;
const TALK = 5; // distância da conversa com o NPC, em casas para cada lado
const THROW = 3; // até onde se larga um item, em casas: escolha nossa, o servidor original não confere
const WING = 6; // ITEM_KIND_A_WING
const MAX_LOOT = 1000; // itens no chão ao mesmo tempo: tabela do cliente, 0x0B932840
const ASK = 5000, ASK_GUILD = 30000; // resposta a um convite: 5 s de gObjInterfaceTimeCheck; a guilda não tem prazo no original, 30 s é escolha nossa
const REVIVE = 5000; // 4 s de DieRegen mais 1 s
const EMPTY = 60000; // mapa vazio continua vivo por um minuto, para renascer quem morreu: escolha nossa
const MAX_CHAT = 60; // MaxInputSize da caixa de conversa: 0x009C9156 no main.exe
const TRIES = 5, TRY_WINDOW = 60000, SESSION_MS = 12 * 3600e3, TICKET_MS = 30000;

export function start({ port = 8090, adminPort = null, env = {}, dataDir = path.join(REPO, 'MuServer/Data'), clientData = process.env.MU_CLIENT ? path.resolve(process.env.MU_CLIENT) : path.join(REPO, 'MuClient/Data'), accountsFile = path.join(ROOT, 'dados/contas.json'), off = ['cereja', 'bordo', 'natal'] } = {}) {
  const rules = loadRules(REPO), accounts = new Accounts(accountsFile, rules), site = loadSite(path.dirname(accountsFile), env), switches = loadSwitches(site, off), live = switches.live; setRates(site.set.rates);
  const maps = loadMaps(dataDir, clientData, rules.classes.map(c => c.gate)), hud = loadStatus(dataDir), items = loadItems(dataDir, clientData), upkeep = loadUpkeep(dataDir, { items, wear: c => combat.tree.sum(c) ?? {} }), combat = loadCombat(dataDir, items, path.join(REPO, 'Database/08_Seed_DefaultData.sql')), drops = loadDrops(dataDir, items, combat.gear, 0, undefined, live), skills = loadSkills(dataDir, items), sheet = loadSheet(clientData, combat), tree = combat.tree, steeds = combat.mounts, muuns = combat.muuns, eggs = fs.readdirSync(path.join(dataDir, 'ItemBags')).filter(f => /^Item_\((20,14|13,(21|22|35)0|13,22[12])/.test(f));
  { let n = 0; for (const a of Object.values(accounts.data)) { for (const c of a.chars ?? []) n += items.heal(c.items); n += items.heal(a.vault); } if (n) { console.log('Pilhas sem quantidade acertadas:', n); accounts.save(); } } // joias caídas até 30/12/2026
  // Fora do Windows, maiúsculas e minúsculas são nomes diferentes, e os arquivos do cliente se citam de qualquer jeito: o índice acha o nome de verdade.
  const shelf = site.public || process.platform !== 'win32' ? new Map(fs.readdirSync(clientData, { recursive: true }).filter(f => SERVED.has(path.extname(f).toLowerCase())).map(f => [f.replaceAll('\\', '/').toLowerCase(), f])) : null;
  const mounts = [['/dist/', path.join(ROOT, 'dist')], ['/assets/', clientData], ['/baseline/', BASELINE], ['/', path.join(ROOT, 'web')]];

  const sessions = new Map(), tickets = new Map(), tries = new Map(), players = new Map(); let nextId = 1; accounts.live = () => [...players.values()].map(p => p.account);
  // As sessões sobrevivem ao reinício, para quem joga voltar sozinho depois de uma atualização. No arquivo só vai o resumo do código do cookie; bots: quem estava com o MU Helper ligado ao desligar.
  const sealed = sid => createHash('sha256').update(String(sid)).digest('hex'), sessionsFile = path.join(path.dirname(accountsFile), 'sessoes.json'), boot = randomBytes(6).toString('hex'), resume = new Set();
  const keep = (bots = []) => { try { const now = Date.now(); fs.writeFileSync(sessionsFile + '.novo', JSON.stringify({ at: now, bots, l: [...sessions].filter(([, s]) => s.until > now).map(([k, s]) => [k, s.account.name.toLowerCase(), s.until]) }), { mode: 0o600 }); fs.renameSync(sessionsFile + '.novo', sessionsFile); } catch (e) { console.error('Não gravou as sessões:', e.message); } };
  if (fs.existsSync(sessionsFile)) try { const o = JSON.parse(fs.readFileSync(sessionsFile, 'utf8')); for (const [k, n, until] of o.l) if (until > Date.now() && accounts.data[n]) sessions.set(k, { account: accounts.data[n], until }); if (Date.now() - o.at < 600000) for (const n of o.bots) resume.add(n); } catch (e) { console.error('Não leu as sessões:', e.message); }
  // Zona: um mapa com os moradores, os itens no chão e as regras dele. Nasce quando alguém entra; view é o ViewRange do mapa em MapAttribute.xml.
  const zones = new Map(), zone = n => {
    if (zones.has(n)) return zones.get(n); const z = furnish(n, maps.world(n), n); rovers.forEach(r => r.spot.map === n && post(r)); events.golden(z); invasions.fill(z); if (n === VILLAGE && live('natal')) post(noel); return z;
  }, furnish = (n, world, key) => {
    const z = { n, key, world, mobs: loadMobs(dataDir, world, n, new Set(rovers.map(r => r.npc)), (n, kind) => n >= INSTANCE || kind === EVO || kind === GOLD ? 1 : wolf.ease(n)), view: maps.view(n), used: Date.now() }; for (const m of z.mobs.list) { m.id = nextId++; m.zone = z; }
    const inside = function* () { for (const p of players.values()) if (p.zone === z) yield p; }, seen = m => { for (const p of inside()) sight(p, m); };
    z.ground = { step: walk, hit: bite, players: inside, hide: seen, show: m => { m.dir = m.trap ? m.dir : Math.floor(Math.random() * 8); seen(m); } }; zones.set(key, z); return z;
  };
  // NPCs que mudam de lugar: QuestNPCTeleport.xml.
  const noel = { npc: SANTA, spot: { map: VILLAGE, x: 234, y: 38, dir: 1 }, body: null }, hail = on => { const m = noel.body; if (on) { if (!m) post(noel); } else if (m) { noel.body = null; m.gone = true; m.zone.ground.hide(m); m.zone.mobs.leave(m); } }; // lugar do MiniMap.xml
  const rovers = loadRovers(dataDir), post = r => { const s = r.spot, z = zones.get(s.map); if (!z) return; const m = z.mobs.join(r.npc, s.x, s.y, s.dir); Object.assign(m, { id: nextId++, zone: z }); r.body = m; for (const p of z.ground.players()) { sight(p, m); p.ws.send(text(23, p.id, JSON.stringify(scene(z)))); } };
  const rove = r => { const m = r.body; if (m && [...m.zone.ground.players()].some(p => p.shop === m)) return; r.body = null; if (m) { m.gone = true; m.zone.ground.hide(m); m.zone.mobs.leave(m); } const l = r.spots.filter(s => s.map !== r.spot.map); r.spot = l[Math.floor(Math.random() * l.length)]; post(r); };
  // O que a página precisa saber do mapa: nomes, quem é NPC, marcas do mapa pequeno.
  const scene = z => { const l = z.mobs.list, kinds = [...new Set([...l.map(m => m.type - 256), ...z.event?.kinds ?? [...events.goldKinds(z.n), ...invasions.kinds(z.n), ...raids.kinds(z.n), ...bosses.kinds(z.n), ...wolf.kinds(z.n), ...acheron.kinds(z.n), ...lab.kinds(z.n), ...evo.kinds(z), ...siege.kinds(z.n)]])]; return { map: z.n, names: { ...z.mobs.names, ...Object.fromEntries(kinds.map(n => [n, z.mobs.nameOf(n)])), ...Object.fromEntries(rovers.map(r => [r.npc, r.name])) }, npcs: kinds.filter(isNpc), kinds, marks: hud.marks(z.n, n => l.find(m => m.type === 256 + n)) }; };
  const local = site.knows;
  const inWorld = a => [...players.values()].some(p => p.account === a) || [...tickets.values()].some(t => t.account === a && t.until > Date.now());
  const starter = loadStarter(site, items, rules.classes);
  const outfit = a => { const bare = a.chars.filter(c => !c.items); bare.forEach(c => site.trial && !starter.conf().on ? items.equip(c) : starter.dress(c)); if (bare.length) accounts.save(); }; // uma vez por personagem
  const list = a => (outfit(a), { account: a.name, slots: 10, characters: a.chars, allowed: accounts.allowed(a), classes: rules.classes });

  // Conta uma tentativa; true quando passou do limite no prazo.
  const many = (key, max, ms = TRY_WINDOW) => { const now = Date.now(); let t = tries.get(key); if (!(t?.until > now)) tries.set(key, t = { n: 0, until: now + ms }); return ++t.n > max; };
  const shut = () => site.set.closed ? [503, { error: site.set.message || 'O jogo está em manutenção. Volte daqui a pouco.' }] : null, bar = a => { const b = accounts.banned(a); return b && [403, { error: `Conta bloqueada${b.until ? ` até ${new Date(b.until).toLocaleString('pt-BR')}` : ''}.${b.why ? ` Motivo: ${b.why}` : ''}` }]; };
  // Tudo que muda algo é POST com JSON, da própria página.
  const api = {
    login: async (b, _, req, res) => {
      const now = Date.now(), ip = site.ip(req), key = (site.public ? ip + ' ' : '') + String(b.account).toLowerCase().slice(0, 10); if (site.public && many('ip ' + ip, 30)) return [429, { error: 'Muitas tentativas. Espere um minuto.' }]; for (const [k, t] of tries) if (t.until < now) tries.delete(k);
      const t = tries.get(key) ?? { n: 0, until: now + TRY_WINDOW };
      if (t.n >= TRIES) return [429, { error: 'Muitas tentativas. Espere um minuto.' }];
      t.n++; tries.set(key, t); // conta antes de conferir: pedidos simultâneos também contam
      const a = await accounts.check(b.account, b.password); if (!a) return [401, { error: 'Conta ou senha incorreta.' }]; const no = bar(a) ?? shut(); if (no) { tries.delete(key); return no; }
      if (b.server !== 0) return [409, { error: 'Este servidor ainda não existe na versão web.' }];
      tries.delete(key); for (const [k, s] of sessions) if (s.account === a || s.until < now) sessions.delete(k);
      const sid = randomBytes(24).toString('hex'); sessions.set(sealed(sid), { account: a, until: now + SESSION_MS }); keep();
      res.setHeader('Set-Cookie', `sid=${sid}; HttpOnly; SameSite=Strict; Path=/${site.public ? '; Secure' : ''}`); return [200, list(a)];
    },
    signup: async (b, _, req) => {
      const no = shut(); if (no) return no; if (!site.set.signup) return [403, { error: 'A criação de contas está fechada.' }]; const name = String(b.account ?? ''), pass = String(b.password ?? '');
      if (!/^[A-Za-z0-9]{4,10}$/.test(name)) return [409, { error: 'A conta deve ter de 4 a 10 letras ou números.' }]; if (pass.length < PASSWORD[0] || pass.length > PASSWORD[1]) return [409, { error: `A senha deve ter de ${PASSWORD[0]} a ${PASSWORD[1]} caracteres.` }]; if (pass.toLowerCase().includes(name.toLowerCase())) return [409, { error: 'A senha não pode conter o nome da conta.' }];
      if (accounts.data[name.toLowerCase()]) return [409, { error: 'Essa conta já existe.' }]; if (many('novo ' + site.ip(req), 5, 3600e3)) return [429, { error: 'Muitas contas criadas daqui. Tente mais tarde.' }]; try { await accounts.add(name, pass); } catch (e) { return [409, { error: /existe/.test(e.message) ? 'Essa conta já existe.' : 'Não foi possível criar agora.' }]; } return [200, {}];
    },
    logout: async (_, a) => { for (const [k, s] of sessions) if (s.account === a) sessions.delete(k); keep(); return [200, {}]; },
    characters: async (_, a) => [200, list(a)],
    create: async (b, a) => { const error = accounts.create(a, b.name, b.cls); return error ? [409, { error }] : [200, list(a)]; },
    delete: async (b, a) => {
      recall(a); if (inWorld(a)) return [409, { error: 'Saia do jogo antes de apagar.' }];
      const now = Date.now(), key = '#' + a.name, t = tries.get(key)?.until > now ? tries.get(key) : { n: 0, until: now + TRY_WINDOW };
      if (t.n >= TRIES) return [429, { error: 'Muitas tentativas. Espere um minuto.' }]; t.n++; tries.set(key, t);
      const char = a.chars.find(c => c.name === b.name); if (char && guilds.leads(char.name)) return [409, { error: 'Desfaça a guilda antes de apagar quem a lidera.' }];
      const error = await accounts.remove(a, b.name, b.password); if (error) return [409, { error }]; if (char) { guilds.erase(char.name); friends.forget(char.name); for (const c of Object.values(accounts.data).flatMap(a => a.chars)) if (c.wed === char.name) delete c.wed; } tries.delete(key); return [200, list(a)];
    },
    // Para onde este personagem vai entrar: a página carrega o mapa antes de pedir o bilhete.
    where: async (b, a) => { const c = a.chars.find(c => c.name === b.name); if (!c) return [404, { error: 'Personagem não encontrado.' }]; const { map } = whereabouts(c); return [200, { where: maps.about(map), kinds: scene(zone(map)).kinds }]; },
    enter: async (b, a) => {
      const char = a.chars.find(c => c.name === b.name); if (!char) return [404, { error: 'Personagem não encontrado.' }];
      const no = bar(a) ?? shut(); if (no) return no; recall(a); if (b.back) for (const [k, t] of tickets) if (t.account === a) tickets.delete(k); if (b.back) for (const p of players.values()) if (p.account === a && Date.now() - p.at > 5000) { p.ws.terminate(); depart(p); } if (inWorld(a)) return [409, { error: 'Esta conta já está no jogo.' }];
      for (const [k, t] of tickets) if (t.until < Date.now()) tickets.delete(k);
      outfit(a);
      if (combat.right(char, hud.exp)) accounts.save();
      const ticket = randomBytes(24).toString('hex'); tickets.set(ticket, { account: a, char, until: Date.now() + TICKET_MS }); return [200, { ticket, status: hud.status(char), sheet: sheet.list(char.cls), server: rules.servers.find(s => s.code === 0)?.name ?? '', who: { name: char.name, cls: char.cls, str: char.str, agi: char.agi, vit: char.vit, ene: char.ene, cmd: char.cmd, level: char.level, ml: char.ml ?? 0, evo: evoOf(char), ext: char.ext ?? 0 }, classes: rules.classes.map(c => c.name), items: stock(char), zen: char.zen, ruud: char.ruud ?? 0, keys: char.keys ?? [], skills: [...skills.list(char), ...perched(char)], spells: char.spells ?? [], where: maps.about(whereabouts(char).map), scene: scene(zone(whereabouts(char).map)), warps: [...maps.warps.values()].filter(w => maps.exit(w.gate)) }];
    },
  };
  async function callApi(name, req, res, send) {
    const json = (code, o) => send(code, JSON.stringify(o), 'application/json; charset=utf-8');
    if (!Object.hasOwn(api, name)) return json(404, { error: 'pedido desconhecido' });
    if (!/^application\/json/.test(req.headers['content-type'] ?? '') || (req.headers.origin && new URL(req.headers.origin).host !== req.headers.host)) return json(403, { error: 'negado' });
    let text = ''; for await (const c of req) { text += c; if (text.length > 2048) return json(413, { error: 'pedido grande demais' }); }
    let body; try { body = JSON.parse(text); } catch { body = null; } if (!body || typeof body !== 'object') return json(400, { error: 'pedido invalido' });
    const s = sessions.get(sealed(/(?:^|;\s*)sid=([0-9a-f]{48})/.exec(req.headers.cookie ?? '')?.[1]));
    if (name !== 'login' && name !== 'signup' && !(s?.until > Date.now())) return json(401, { error: 'Entre com a sua conta.' });
    json(...await api[name](body, s?.account, req, res));
  }

  // Modelo de cada item que aparece no corpo: a página monta com ele os outros jogadores.
  const MUUNS = JSON.stringify(muunLooks(clientData, items.defs));
  const OUTFITS = JSON.stringify(Object.fromEntries([...items.defs.values()].filter(d => d.part >= 0 && d.part < 8).map(d => [d.id, [d.model, d.kb, d.two ? 1 : 0]])));

  const server = http.createServer((req, res) => {
    const send = (code, body, type = 'text/plain') => res.writeHead(code, { 'Content-Type': type, 'Cache-Control': 'no-cache', 'X-Content-Type-Options': 'nosniff' }).end(body);
    let url; try { url = decodeURIComponent(new URL(req.url, 'http://x').pathname); } catch { return send(400, 'pedido invalido'); }
    if (!local(req.headers.host)) return send(403, 'negado');
    if (req.method === 'POST' && url.startsWith('/api/')) return callApi(url.slice(5), req, res, send).catch(e => { console.error(e); if (!res.headersSent) send(500, '{"error":"Erro no servidor."}', 'application/json'); });
    if (req.method !== 'GET') return send(405, 'somente GET');
    if (url === '/api/site') return send(200, JSON.stringify({ signup: site.set.signup && !site.set.closed, closed: site.set.closed, message: site.set.message, boot }), 'application/json; charset=utf-8');
    if (url === '/api/servers') return send(200, JSON.stringify(rules.servers.map(s => ({ ...s, open: s.code === 0 }))), 'application/json; charset=utf-8');
    if (url === '/api/missions') return send(200, missions.catalog.json ??= JSON.stringify(missions.catalog), 'application/json; charset=utf-8');
    if (url === '/api/muuns') return send(200, MUUNS, 'application/json; charset=utf-8');
    if (url === '/api/outfits') return send(200, OUTFITS, 'application/json; charset=utf-8');
    if (url === '/') url = '/index.html';
    serve(url, req, res, send);
  });
  // Arquivos da página e do jogo; o painel da administração usa os mesmos para desenhar os itens.
  function serve(url, req, res, send) {
    const [prefix, dir] = mounts.find(([p]) => url.startsWith(p));
    if (!dir) return send(404, 'nao encontrado');
    const known = prefix === '/assets/' && shelf ? shelf.get(url.slice(prefix.length).toLowerCase()) : url.slice(prefix.length); if (known === undefined) return send(404, 'nao encontrado'); const file = path.join(dir, known);
    if (!file.startsWith(dir + path.sep)) return send(403, 'negado');
    const ext = path.extname(file).toLowerCase(); if (prefix === '/assets/' && !SERVED.has(ext)) return send(404, 'nao encontrado');
    // Etiqueta por tamanho e data: quem já tem o arquivo não baixa de novo.
    fs.stat(file, (e, st) => {
      if (e || !st.isFile()) return send(404, 'nao encontrado'); const tag = `"${st.size.toString(36)}-${Math.trunc(st.mtimeMs).toString(36)}"`, head = { 'Content-Type': TYPES[ext] ?? 'application/octet-stream', 'Cache-Control': prefix === '/assets/' && site.public ? 'public, max-age=86400' : 'no-cache', 'X-Content-Type-Options': 'nosniff', ETag: tag, ...ext === '.html' && { 'X-Frame-Options': 'DENY', 'Referrer-Policy': 'same-origin' } };
      if (req.headers['if-none-match'] === tag) return res.writeHead(304, head).end(); const s = fs.createReadStream(file); s.on('error', () => res.destroy()); res.on('close', () => s.destroy()); s.once('open', () => { res.writeHead(200, { ...head, 'Content-Length': st.size }); s.pipe(res); });
    });
  }

  const wss = new WebSocketServer({
    server, path: '/world', maxPayload: 256,
    verifyClient: ({ origin, req }) => local(req.headers.host) && players.size < site.max && (!origin || new URL(origin).host === req.headers.host),
  });
  const msg = (type, id, extra = []) => { const b = Buffer.alloc(5 + extra.length); b[0] = type; b.writeUInt32LE(id, 1); Buffer.from(extra).copy(b, 5); return b; };
  const near = (p, e) => p.zone === e.zone && Math.abs(p.x - e.x) <= p.zone.view && Math.abs(p.y - e.y) <= p.zone.view;
  const text = (type, id, t) => msg(type, id, Buffer.from(t, 'utf8'));
  const looks = p => { const b = Buffer.alloc(38), muun = muuns.steed(p.char); items.look(p.char).forEach(([v, lv], i) => { b.writeUInt16LE(v, i * 2); b[16 + i] = lv; }); { const s = cash.skin(p.char); if (s) for (let i = 2; i < 7; i++) { b.writeUInt16LE(i === 2 ? s : 0xFFFF, i * 2); b[16 + i] = 0; } } /* anel que troca o corpo: vai no lugar do elmo */ steeds.look(p.char).forEach((v, i) => i < 3 ? b.writeUInt16LE(!i && muun || v, 24 + i * 2) : b.writeUInt8(muun ? 0 : v, 30)); muuns.look(p.char).forEach((v, i) => b.writeUInt16LE(v, 31 + i * 2)); b[37] = p.face ?? 0; return msg(9, p.id, b); }; // casas 0 a 7, montaria, ajudante, espírito e cor do Fenrir
  // Mensagens com dados para a página: 11 mochila e zen, 12 loja aberta, 13 aviso.
  // Ficha: só vai para quem está com a janela aberta, e só quando muda.
  const send24 = (p, o) => p.ws.readyState === 1 && p.ws.send(text(24, p.id, JSON.stringify(o))); // eventos: relógio, placar, terreno, janela
  const soulOf = c => { const it = element.worn(c); return it ? [it.el, items.defs.get(it.id).name] : [0, '']; };
  const card = (p, always) => { if (!p.card && !always) return; const c = p.char, { str, agi, vit, ene, cmd, level, points = 0 } = c, s = JSON.stringify({ who: { str, agi, vit, ene, cmd, level, ml: c.ml ?? 0, evo: evoOf(c) }, points, values: sheet.values(c, able(p), skills.rate(c)), soul: soulOf(c) }); if (always || s !== p.card) p.ws.send(text(21, p.id, s)); if (p.card) p.card = s; };
  const stock = c => { const b = items.bag(c); for (const k in b) { const v = upkeep.cost(c.items[k]); if (v) b[k].mend = [upkeep.less(c, v), upkeep.less(c, upkeep.cost(c.items[k], true))]; if (satchel.whole(c.items[k])) b[k].whole = 1; } return b; }; // mend: preço do conserto no ferreiro e pela mochila; whole: não se desmonta
  const satchel = loadSatchel(dataDir, { items, tell: (p, m) => tell(p, m), purse: p => purse(p), save: () => accounts.save() });
  const season = loadSeason(dataDir, { items, tell: (p, m) => tell(p, m), send: (p, o) => send24(p, o), save: () => accounts.save(), vip: p => !!vipOf(p.account), prize: (p, type, its) => market.prize(p, type, its), fresh: p => { show(p); purse(p); vital(p); } }); const VACANCY = 14 * 512 + 441; muuns.lift.tempest = season.tempest; /* bônus 413 */
  const mining = loadMining(dataDir, { items, mission: p => tally(p, PASSE.pick), players: { values: () => players.values() }, tell: (p, m) => tell(p, m), all: t => everyone(t), send: (p, o) => send24(p, o), purse: p => purse(p), save: () => accounts.save(), later: (ms, f) => later(ms, f), near: (a, b) => near(a, b), nextId: () => nextId++, mapName: n => maps.about(n).name, halt: p => { p.path = []; p.goal = p.prey = null; clearTimeout(p.cool); },
    march: (p, o) => { const r = findNear(p.zone.world, p.x, p.y, o.x, o.y, 1); if (!r?.length) return false; p.goal = p.prey = null; clearTimeout(p.cool); p.path = r; if (!p.timer) step(p); return true; } });
  const artifacts = loadArtifacts(dataDir, { items, tell: (p, m) => tell(p, m), purse: p => purse(p), save: () => accounts.save(), send: send24, formula: (...a) => items.formula(...a), total });
  const purse = p => { p.ws.send(text(11, p.id, JSON.stringify({ items: stock(p.char), zen: p.char.zen, ruud: p.char.ruud ?? 0, ext: p.char.ext ?? 0, vext: p.account?.vault?.ext ?? 0 }))); card(p); pack(p); minis.sync(p); };
  // Inventário de MUUN: só vai quando muda. on: quais dos que estão em uso têm a opção valendo.
  const packs = new WeakMap(), pack = p => { const c = p.char, l = c.muun ?? {}, on = muuns.active(c).map(e => e.i), s = JSON.stringify({ k: 'muun', l: Object.fromEntries(Object.entries(l).map(([k, it]) => [k, { ...items.view({ ...it, dur: Math.ceil(it.dur) }), tips: muuns.tips(it, c), sell: muuns.price(it.id) || null, kind: muuns.kind(it.id) }])), on, ride: muuns.steed(c) ? c.mride : -1, face: p.face ?? 0 }); if (packs.get(p) === s || !packs.has(p) && !c.muun) return; packs.set(p, s); if (p.ws.readyState === 1) p.ws.send(text(24, p.id, s)); };
  const tell = (p, t) => p.ws.send(text(13, p.id, t));
  const show = p => { const b = looks(p); for (const o of players.values()) if (o.seen.has(p.id)) o.ws.send(b); };
  const appear = e => e.loot ? text(17, e.id, JSON.stringify({ x: e.x, y: e.y, fresh: Date.now() - e.born < 1000, zen: e.zen, it: e.it && items.view(e.it) })) : msg(3, e.id, [e.x, e.y, e.type & 255, e.type >> 8, e.dir]);
  // Situação de PK e guilda de quem aparece: cor do nome e emblema.
  // Selo sobre a cabeça (CustomRankSystem.cpp): guilda dona do castelo e, depois, o VIP da conta. Nenhum aparece no Chaos Castle nem no mapa 97.
  const RANKS = [...fs.readFileSync(path.join(dataDir, 'Plugins/CustomRank.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, '').matchAll(/<Rank ([^>]*)\/>/g)].map(([, t]) => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]]))), file = r => r?.ImageName.replace(/\.tga$/i, '');
  const crest = (e, g) => { if (e.zone.n >= 18 && e.zone.n <= 23 || e.zone.n === 53 || e.zone.n === 97) return null; if (g && siege.owner() && g.name.toLowerCase() === siege.owner().toLowerCase()) return file(RANKS.find(r => r.SiegeLord === '1')); const v = vipOf(e.account); return v ? file(RANKS.find(r => +r.VipType === v.type)) : null; };
  const badge = e => { const g = guilds.of(e), top = crest(e, g); return { k: 'mark', id: e.id, ...(top && { crest: top }), pk: pvp.pk(e).level, ...(market.title(e) && { shop: market.title(e) }), ...siege.mark(e), ...(g && { guild: g.name, mark: g.mark, rank: g.members[e.name], ...(unions.warOf(g)?.on && { war: 1 }), ...(g.rival && { rival: g.rival }) }), ...(gens.side(e.char) && { gens: gens.frame(e.char), side: gens.side(e.char) }) }; }, mark = e => { const b = badge(e); for (const o of players.values()) if (o.seen.has(e.id)) send24(o, b); };
  // Mostra ou esconde e para p, conforme a distância. Quem anda (moved) sempre compara com todos.
  const sight = (p, e) => { const n = !p.travel && !e.travel && (p === e || near(p, e) && !e.gone && !(e.dead && !p.seen.has(e.id)) && !siege.hidden(p, e)); if (n === p.seen.has(e.id)) return; if (n) { p.seen.add(e.id); p.ws.send(appear(e)); if (e.ws) { p.ws.send(text(8, e.id, e.name)); p.ws.send(looks(e)); send24(p, badge(e)); } if (!e.loot) { glows(p, e); if (e.auras?.length) wears(p, e); } } else { p.seen.delete(e.id); p.ws.send(msg(e.loot ? 18 : 4, e.id, e.loot ? [0] : [])); } };
  // next: a casa seguinte, para a página fazer a curva; run: já embalou.
  function walk(e, x, y, ms, next, run) {
    const b = msg(2, e.id, [e.x, e.y, x, y, ms & 255, ms >> 8, (next ? 1 : 0) | (run ? 2 : 0), ...(next ?? [x, y])]), from = [...players.values()].filter(p => p.seen.has(e.id));
    for (const p of from) p.ws.send(b); e.dir = dirOf(x - e.x, y - e.y); e.x = x; e.y = y;
    for (const p of players.values()) if (p !== e && p.zone === e.zone) sight(p, e); if (e.ws) survey(e);
  }
  // Compara p com tudo que há no mapa dele.
  const survey = p => { for (const o of players.values()) sight(p, o); for (const m of p.zone.mobs.list) sight(p, m); for (const l of loots.values()) sight(p, l); };
  // Só andam os mapas com gente; o vazio é esquecido depois de um tempo, com o que ficou no chão.
  const loots = new Map(); let healed = 0, lords = null; const timers = new Set();
  const clock = setInterval(() => { bonus.tick(); if (!players.size) { cash.tick(Date.now()); wolf.tick(Date.now()); acheron.tick(Date.now()); } if (players.size) { const now = Date.now(); events.tick(now); invasions.tick(now); raids.tick(now); bosses.tick(now); wolf.tick(now); acheron.tick(now); evo.tick(now); siege.tick(now); arts.tick(now); ravens.tick(now); tail.tick(); festive.tick(players); cash.tick(now); huntpoint.tick(); if (lords !== siege.owner()) { lords = siege.owner(); for (const p of players.values()) mark(p); } scramble.tick(now); plus.tick(now); for (const p of players.values()) if (p.bot) helper.tick(p, now); for (const p of players.values()) p.zone.used = now; for (const z of zones.values()) if (now - z.used < 5000) z.mobs.tick(now, z.ground); else if (now - z.used > EMPTY && z.n && !z.event) { zones.delete(z.key); for (const r of rovers) if (r.spot.map === z.n) r.body = null; for (const l of loots.values()) if (l.zone === z) loots.delete(l.id); } for (const l of loots.values()) if (now >= l.until) clear(l); for (const r of rovers) if (now >= r.next) { r.next = now + r.every; rove(r); } if (now - healed >= 1000) { healed = now; pvp.tick(now); gens.tick(now); for (const z of zones.values()) for (const m of z.mobs.list) if (m.buffs && !m.dead) buffs.beat(m, now); party.beat(players.values()); } for (const p of players.values()) if (now >= (p.pulse ??= now)) { p.pulse = Math.max(p.pulse + 1000, now + 500); /* cada um no seu instante, uma vez por segundo: todos juntos travariam o servidor cheio */ heal(p, now); follow(p, now); missions.pulse(p, now); season.pulse(p); hunting.pulse(p); huntpoint.pulse(p); soccer.pulse(p); plus.pulse(p, now); offline.pulse(p); if (!p.dead && !p.travel && ++p.worn % 10 === 0) { const aged = lucky.wear(p.char, 10); if (upkeep.idle(p.char, p.zone.world.attr(p.x, p.y) & 1) || aged) frayed(p); } pvp.calm(p, now); if (p.asked?.until <= now) reply(p, false); } } }, 50);

  // ---- combate
  // Mensagens: 14 golpe (quem bate, quem recebe, tipo, dano, vida que sobra em %, velocidade de ataque), 15 morte (quem morre e quem matou), 16 números do próprio personagem.
  // No tipo do golpe, 32 marca o que veio de magia: a página não repete o movimento.
  const strike = (e, t, { kind, dmg }, left, speed) => { const b = msg(14, e.id, Buffer.alloc(12)); b.writeUInt32LE(t.id, 5); b[9] = kind; b.writeUInt32LE(Math.min(dmg, 2e9), 10); b[14] = left; b.writeUInt16LE(speed, 15); const to = [...players.values()].filter(o => o.seen.has(e.id) || o.seen.has(t.id)); for (const o of to) o.ws.send(b); };
  const swing = (p, m, speed) => strike(p, m, { kind: 128, dmg: 0 }, 100, speed); // 128: só o movimento de quem bate, sem número
  const fallen = (e, by) => { const b = msg(15, e.id, Buffer.alloc(4)); b.writeUInt32LE(by.id, 5); for (const o of players.values()) if (o.seen.has(e.id)) o.ws.send(b); };
  const vital = (p, more = {}) => { Object.assign(p.char, { hp: p.hp, mp: p.mp, shield: p.sd }); if (p.ws.readyState === 1) p.ws.send(text(16, p.id, JSON.stringify({ ...hud.status(p.char), ...energy(p), life: buffs.top(p), hp: p.hp, mp: p.mp, shield: p.sd, bp: p.ag, ...more }))); card(p); };
  const percent = (hp, max) => hp <= 0 ? 0 : Math.max(1, Math.floor(hp * 100 / max)), later = (ms, f) => { const t = setTimeout(() => { timers.delete(t); f(); }, ms); timers.add(t); };
  // Um segundo de recuperação: a natural e a das poções já bebidas.
  function heal(p, now) { if (p.dead || p.travel) return; const { world } = p.zone; const over = buffs.beat(p, now); if (p.dead) return; const drunk = drops.soak(p, tops(p)), gift = tree.sum(p.char) ?? {}, safe = world.attr(p.x, p.y) & 1, n = !p.buffs[240] && p.hp < buffs.top(p) ? combat.heal(total(p.char), now - p.fought) + (p.beat % 7 ? 0 : Math.trunc(buffs.top(p) * (gift.healLife ?? 0) / 100) + (gift.restLife ?? 0)) : 0; if (n) p.hp = Math.min(buffs.top(p), p.hp + n);
    const top = energy(p), r = ++p.beat % 3 ? null : skills.refill(p.char, top, safe, gift), was = p.mp + p.ag; if (r) { p.mp = Math.min(top.mana, p.mp + r.mp); p.ag = Math.min(top.ag, p.ag + r.ag); }
    const back = mend(p, now, safe, gift); if (n || drunk || over || back || was !== p.mp + p.ag) vital(p); }
  // O SD volta sozinho na área segura: gObjShieldAutoRefill.
  function mend(p, now, safe, gift) { const top = tops(p).sd; if (!safe || p.sd >= top) { p.rested = now; return false; } const t = now - (p.rested ??= now); if (t < 10000) return false; const v = Math.trunc(top / 30) / 25 * (t >= 25000 ? 3 : t >= 15000 ? 2.5 : 2) + 1; p.sd = Math.min(top, Math.trunc(p.sd) + Math.trunc(v * (100 + (gift.healSd ?? 0)) / 100)); return true; }
  // Ao apanhar, as árvores podem encher um medidor; ao bater, metade das vezes devolvem vida e SD.
  const spring = p => { const g = tree.sum(p.char); if (!g || p.dead || p.hp <= 0) return; const t = full(p), go = v => v > 0 && Math.random() * 100 < v; if (go(g.fullLife)) p.hp = t.hp; if (go(g.fullMana)) p.mp = t.mp; if (go(g.fullSd)) p.sd = t.sd; }, sip = p => { const g = tree.sum(p.char); if (!g || !(g.drainLife || g.drainSd) || p.dead) return; const t = tops(p); if (Math.random() < .5) p.hp = Math.min(t.life, p.hp + Math.trunc(g.drainLife ?? 0)); if (Math.random() < .5) p.sd = Math.min(t.sd, p.sd + Math.trunc(g.drainSd ?? 0)); vital(p); };
  // Um item perdeu durabilidade.
  const frayed = p => { purse(p); accounts.save(); }, scrape = (p, m, spell) => { if (upkeep.weapon(p.char, { defense: m.attack?.defense ?? combat.stats(m.char).defense, magic: m.attack?.magic ?? combat.stats(m.char).defense }, spell)) frayed(p); };
  const energy = p => ({ mana: tree.top(p.char).mana + (p.sum.pool ?? 0), ag: Math.trunc(hud.status(p.char).ag * (100 + (p.sum.gauge ?? 0)) / 100) }), tops = p => ({ ...hud.tops(p.char), mana: energy(p).mana, life: buffs.top(p) }), full = p => { const t = tops(p); return { hp: t.life, mp: t.mana, sd: t.sd, ag: energy(p).ag }; };
  // Ajudas e males: buffs.mjs. Dano contínuo em gente passa pelo SD (90%), como no original.
  const halt = p => { p.ran = 0; clearTimeout(p.timer); clearTimeout(p.cool); Object.assign(p, { timer: null, cool: null, path: [], goal: null, prey: null, spell: null }); };
  function bleed(e, n, { by, dot }) { const p = players.get(by?.id) === by ? by : null; if (!e.ws) return p ? wound(p, e, { kind: 32, dmg: n, cost: 0 }, 0, Date.now(), null, !!dot) : void (e.hp = Math.max(1, e.hp - n)); const sd = Math.min(Math.trunc(e.sd), Math.trunc(n * .9)); e.sd -= sd; e.hp = Math.max(0, e.hp - n + sd); strike(p ?? e, e, { kind: 32, dmg: n }, percent(e.hp, buffs.top(e)), 0); vital(e); if (e.hp <= 0) perish(e, p ?? e); }
  const buffs = loadBuffs(dataDir, { wear: e => { for (const o of players.values()) if (o.seen.has(e.id)) wears(o, e); }, tree, send: (p, o) => send24(p, o), stats: combat.stats, growth: p => combat.growth[p.char.cls], players, stop: halt, bleed, share: (p, n, by) => { p.hp = Math.max(0, p.hp - n); vital(p); if (p.hp <= 0) perish(p, by); } });
  const high = loadPenalty(dataDir), cores = combat.tree.cores;
  const element = loadElement(dataDir, { items, combat }), soul = loadSoul(element, { felt: (t, a, n) => hunting.taken(t, a.type - 256, n, true), shielded: (t, a) => offline.shielded(t, a), buffs, able: p => buffs.able(p), tops: p => tops(p), vital: p => vital(p), strike, percent, wound: (...a) => wound(...a), perish: (...a) => perish(...a), wings: p => combat.loft(buffs.able(p)) }); skills.stamp = element.stamp; skills.lent = c => [...soul.lent(c), ...steeds.lent(c), ...siege.lent(c)];
  // Quem apareceu na tela com elemento: os avisos do mesmo instante vão juntos.
  // Ajudas e males visíveis no corpo de alguém; junta os avisos do mesmo instante.
  const wears = (p, e) => { if (!p.wear) { p.wear = new Map(); setImmediate(() => { const l = [...p.wear]; p.wear = null; if (players.has(p.id)) for (let i = 0; i < l.length; i += 200) send24(p, { k: 'aura', l: l.slice(i, i + 200) }); }); } p.wear.set(e.id, e.auras ?? []); };
  const glows = (p, e) => { const el = e.ws ? element.worn(e.char)?.el ?? 0 : e.el; if (!el && !e.ws) return; if (!p.glow) { p.glow = []; setImmediate(() => { const l = p.glow; p.glow = null; if (players.has(p.id)) for (let i = 0; i < l.length; i += 200) send24(p, { k: 'el', l: l.slice(i, i + 200) }); }); } p.glow.push([e.id, el]); };
  const able = buffs.able; // números de combate com o que está ativo
  // Escudo erguido (magia 18): o script corta o dano pela metade.
  const braced = (p, dmg) => p.block > Date.now() ? Math.trunc(skills.run(18, p.char, {}, dmg)[0] ?? dmg) : dmg;
  // O golpe gasta ajudante e montaria e pode acordar a cura do Guardião. Cavalo: quem é atingido perde 1 de vida.
  function jolted(p, dmg, held) {
    if (!dmg) return; if (muuns.hurt(p.char, dmg)) { frayed(p); if (Object.values(p.char.muun).some((it, i) => i < 3 && it.dur <= 0)) book(p); } const g = held.tree, u = steeds.hurt(p.char, dmg, [0, 1, 10].includes(p.zone.event?.ev)); if (g.horseCut && p.hp > 1) p.hp--; if (g.rideHeal && p.hp > 0 && Math.random() * 100 < steeds.HEAL) p.hp = Math.min(buffs.top(p), p.hp + g.rideHeal); if (!u) return;
    for (const it of u.gone) tell(p, `${items.defs.get(it.id).name} acabou e sumiu.`); for (const it of u.off) tell(p, `${items.defs.get(it.id).name} ficou sem durabilidade.`); if (u.gone.length || u.off.length || u.twin) { show(p); book(p); } frayed(p);
  }
  // O golpe do monstro sai da vida, sem passar pelo SD.
  function bite(m, p) { if (p.ws && spells.strike(m, p)) { if (m.band) invasions.rally(m, p); return; } claw(m, p); }
  // quiet: o corpo já mostrou a magia, só sai o dano.
  function claw(m, p, quiet) {
    if (!p.ws) return arts.maul(m, p); if (p.dead || offline.shielded(p, m)) return; if (m.band) invasions.rally(m, p); const me = able(p), a = buffs.foe(m), r = combat.suffer(m.fury > Date.now() ? { ...a, min: a.min + m.rage, max: a.max + m.rage } : a, me); if (quiet) r.kind |= 32; r.dmg = high.taken(p.zone.n, total(p.char), me.up, m.attack, r.dmg); r.dmg = combat.ward(me, r.dmg, false); const back = buffs.mirror(p, r.dmg); r.dmg = buffs.guard(p, braced(p, r.dmg), m); p.fought = Date.now(); p.hp = Math.max(0, p.hp - r.dmg); hunting.taken(p, m.type - 256, r.dmg, false); jolted(p, r.dmg, me); strike(m, p, r, percent(p.hp, buffs.top(p)), 0); if (r.dmg) spring(p); const echo = Math.trunc(r.dmg * (me.reflect ?? 0) / 100) + (r.dmg && Math.random() * 100 < (me.tree.revenge ?? 0) ? buffs.foe(m).max : 0); if (echo) later(10, () => { if (!m.dead && m.foe && players.has(p.id)) wound(p, m, { kind: 32, dmg: echo, cost: 0 }, 0, Date.now(), null, true); }); if (back) later(10, () => { if (!m.dead && m.foe && players.has(p.id)) wound(p, m, { kind: 32, dmg: back, cost: 0 }, 0, Date.now(), null, true); }); if (r.dmg) { vital(p); if (upkeep.armor(p.char, m.attack.min)) frayed(p); } if (p.hp <= 0) perish(p, m); else if (r.dmg) soul.after(m, p, r.dmg);
  }
  // Golpe de jogador em jogador: o SD absorve a maior parte e o resto sai da vida.
  function clash(p, t, r, speed) {
    if (offline.shielded(t, p) || unions.idle(p, t)) return; huntpoint.struck(p, t); p.foe = t; p.lost = null;
    const now = Date.now(), held = able(t), kept = combat.ward(held, r.dmg, !!(r.kind & 32)); if (kept !== r.dmg) { r.sd = Math.min(r.sd, kept); r.dmg = kept; r.life = kept - r.sd; } const back = Math.random() * 100 < (held.tree.revenge ?? 0) ? r.dmg : buffs.mirror(t, r.dmg), echo = Math.trunc(r.dmg * (held.reflect ?? 0) / 100); if (echo) later(10, () => { if (!p.dead && players.has(p.id)) bleed(p, echo, { by: t }); }); if (r.cost) p.hp = Math.max(0, p.hp - r.cost); if (r.dmg) { const n = buffs.guard(t, braced(t, r.dmg), p), k = n / r.dmg; Object.assign(r, { dmg: n, sd: Math.trunc(r.sd * k) }); r.life = n - r.sd; buffs.drop(t, 72); if (buffs.sap(t, p)) vital(p); if (back) later(10, () => { if (!p.dead && players.has(p.id)) bleed(p, back, { by: t }); }); } t.sd = Math.max(0, t.sd - r.sd); t.hp = Math.max(0, t.hp - r.life); jolted(t, r.dmg, held); if (r.dmg && held.tree.dinoCut && p.hp > 1) { p.hp--; vital(p); } t.fought = now; strike(p, t, r, percent(t.hp, buffs.top(t)), speed); if (r.cost) vital(p); if (!r.dmg) return; if (upkeep.armor(t.char, combat.stats(p.char).attack[0])) frayed(t); if (t.hp > 0) spring(t); sip(p); vital(t); pvp.defend(p, t); if (t.hp <= 0) perish(t, p);
  }
  function perish(p, by) {
    mining.settle(p); helper.stop(p); storage.leave(p); market.shut(p); cash.fell(p);
    const room = p.zone.event, foe = by.ws && by !== p ? by : null, duel = p.duel; if (foe) room?.beat?.(foe, p); room?.died?.(p); room?.lost?.(p); p.dead = true; clearTimeout(p.timer); clearTimeout(p.cool); Object.assign(p, { timer: null, path: [], goal: null, prey: null, spell: null, fill: {}, nova: null }); buffs.clear(p); if (p.shop) { p.shop = null; p.ws.send(text(12, p.id, 'null')); }
    fallen(p, by); if (foe) huntpoint.killed(foe, p); if (foe && !duel) { if (acheron.killed(foe, p)) { ladder.add('arca', foe, { kills: 1 }); ladder.add('arca', p, { deaths: 1 }); } else if (!unions.killed(foe, p)) pvp.killer(foe, p); gens.killed(foe, p); siege.killed(foe, p); } if (foe && duel) pvp.point(foe, p);
    const siegeDeath = siege.free(p) || !!foe && !duel && acheron.foes(foe, p) > 0, free = room?.noLoss || duel || siegeDeath || foe && (room || gens.battle(p.zone.n)), lost = free ? { exp: 0, zen: 0 } : combat.lose(p.char, hud.exp, party.penalty(p), !!foe); if (!room && !duel && !siegeDeath && !(foe && gens.battle(p.zone.n))) { const n = pvp.spill(p, !!foe), it = p.char.items?.[n]; if (it && toss(p.zone, p.x, p.y, { it }, p.char)) { delete p.char.items[n]; if (n < 8) show(p); tell(p, `Você deixou cair: ${items.defs.get(it.id).name}${it.lv ? ' +' + it.lv : ''}.`); purse(p); } }
    vital(p, { lost }); if (lost.zen) purse(p); accounts.save(); later(REVIVE, () => revive(p));
  }
  // Onde o personagem está: o lugar salvo, a cidade se saiu morto, ou o portão inicial da classe (DefaultClassType) na primeira vez.
  function whereabouts(c) { if (c.x >= 0 && c.map === undefined) c.map = 0; events.purge(c); const spot = !(c.x >= 0) || !maps.has(c.map) || c.map >= INSTANCE ? maps.birth(c.cls) : c.map === 64 ? maps.town(0) : c.map === 6 && huntpoint.battle.on ? maps.town(2) : events.isRoom(c.map) || raids.home(c.map) || bosses.home(c) || lab.home(c.map) ? maps.land(maps.exit(raids.home(c.map) || bosses.home(c) || lab.home(c.map) || events.home(c.map))) : c.hp === 0 ? maps.respawn(c.map) : maps.world(c.map).walkable(c.x, c.y) ? c : maps.town(c.map); if (spot !== c) Object.assign(c, { map: spot.map, x: spot.x, y: spot.y, ...(c.hp === 0 && { hp: undefined, mp: undefined, shield: undefined }) }); return c; }
  // Muda de mapa. O personagem some até a página avisar que carregou o novo (mensagem 18); mensagem 22: para onde vai.
  function travel(p, to) {
    mining.settle(p); p.toDig = null;
    helper.stop(p); storage.leave(p); market.shut(p);
    clearTimeout(p.timer); clearTimeout(p.cool); const goal = to.zone ?? zone(to.map), same = p.zone === goal, room = p.zone.event; if (room && !same) { events.leave(p, room); room.away?.(p, goal); } Object.assign(p, { timer: null, cool: null, path: [], goal: null, prey: null, spell: null }); if (p.shop) { p.shop = null; p.ws.send(text(12, p.id, 'null')); }
    for (const o of players.values()) if (o.seen.delete(p.id)) o.ws.send(msg(4, p.id)); if (same) { Object.assign(p, { x: to.x, y: to.y, dir: to.dir, gate: maps.at(to.map, to.x, to.y)?.index ?? 0 }); return arrived(p); }
    for (const id of p.seen) if (id !== p.id) p.ws.send(msg(loots.has(id) ? 18 : 4, id, loots.has(id) ? [0] : [])); p.seen.clear(); Object.assign(p, { travel: true, zone: goal, x: to.x, y: to.y, dir: to.dir, gate: maps.at(to.map, to.x, to.y)?.index ?? 0 }); Object.assign(p.char, { map: to.map, x: p.x, y: p.y }); accounts.save();
    p.ws.send(text(22, p.id, JSON.stringify({ where: { ...maps.about(to.map), ...p.zone.room && { room: p.zone.room } }, scene: scene(p.zone) })));
  }
  function arrived(p) { p.travel = false; if (CASTLES.has(p.zone.n)) { if (muuns.steed(p.char)) { muuns.ride(p.char, -1); show(p); pack(p); tell(p, 'No Chaos Castle não se usam montarias.'); } const u = steeds.used(p.char), l = [u.ride, u.guard, u.soul].filter(Boolean); if (l.length) { for (const it of l) delete it.on; show(p); book(p); purse(p); tell(p, 'No Chaos Castle não se usam montarias.'); } } for (const o of players.values()) if (o !== p) sight(o, p); sight(p, p); survey(p); mining.arrive(p); events.arrive(p); raids.arrive(p); bosses.arrive(p); wolf.arrive(p); acheron.arrive(p); siege.arrive(p); if (p.bound) { const b = p.bound; p.bound = null; if (b.map === p.zone.n) march(p, b.x, b.y, 65536); } }
  // Anda até a casa pedida. Devolve false se não há caminho.
  function march(p, x, y, most) { const route = findPath(p.zone.world, p.x, p.y, x, y, most); if (!route) return false; p.goal = p.prey = p.toDig = null; clearTimeout(p.cool); p.path = route; if (!p.timer) step(p); return true; } // o passo em curso termina no tempo dele
  // Portão sob os pés.
  // Caminhada longa pedida por um botão: o mapa inteiro serve, e o MU Helper se desliga antes. Devolve false só se não há caminho.
  function roam(p, x, y) { if (p.dead) return true; if (mining.digging(p)) return tell(p, 'Termine a mineração primeiro.'), true; if (!findPath(p.zone.world, p.x, p.y, x, y, 65536)) return false; helper.stop(p); return march(p, x, y, 65536); }
  function portal(p) {
    const g = maps.at(p.zone.n, p.x, p.y); if (!g) { p.gate = 0; return p.zone.event?.walk?.(p) ?? false; } if (p.gate === g.index) return false; p.gate = g.index; if (p.zone.event) return p.zone.event.step?.(p, g) ?? false; // avisa uma vez por visita
    const t = maps.exit(g.index), why = maps.refuse(p.char, t, winged(p), g) || raids.refuse(t.map) || siege.refuse(p, t, g); if (why) { tell(p, why); return false; } if (bosses.gate(p, g)) return false; const field = acheron.gate(p, g); if (field) return field === 'go'; travel(p, maps.land(t)); return true;
  }
  const winged = p => items.defs.get(p.char.items?.[7]?.id)?.ka === WING || steeds.flies(p.char);
  // Comando de mover, da janela M: cobra o zen só depois de o portão aceitar.
  function ride(p, n) {
    const w = maps.warps.get(n), t = w && maps.exit(w.gate); if (!t) return tell(p, 'Este destino não existe.'); if (p.shop) return tell(p, 'Feche a loja antes de viajar.'); if (p.duel) return tell(p, 'Não se viaja durante um duelo.'); if (p.pitch) return tell(p, 'Não se viaja durante o Battle Soccer.'); if (pvp.stuck(p)) return tell(p, 'Quem está fora da lei não pode viajar por aqui.'); const cost = w.zen * pvp.fare(p); if ((p.char.zen ?? 0) < cost) return tell(p, 'Zen insuficiente.');
    const why = maps.fare(p.char, w) || maps.refuse(p.char, t, winged(p)) || raids.refuse(t.map) || siege.refuse(p, t); if (why) return tell(p, why); if (w.battle && p.party) party.leave(p); p.char.zen -= cost; travel(p, maps.land(t)); accounts.save(); purse(p);
  }
  // Para onde vai quem morreu num evento: a cidade, ou o começo da própria sala.
  const haven = p => { const o = events.out(p.zone.event, p); if (o.spot) return o.spot; return { ...maps.land(maps.exit(o.gate)), ...o.stay && { zone: p.zone } }; };
  function revive(p) {
    if (!players.has(p.id)) return; for (const o of players.values()) if (o.seen.delete(p.id)) o.ws.send(msg(4, p.id)); Object.assign(p, { dead: false, ...full(p) }); cash.wake(p); festive.wake(p); huntpoint.wake(p); const refuge = plus.wake(p); travel(p, refuge !== null ? spot(refuge) : p.duel ? spot(p.duel.a.gates[p.duel.who.indexOf(p)]) : p.zone.event ? haven(p) : soccer.spot(p) ?? siege.home(p) ?? (wolf.home(p) || acheron.home(p) ? spot(wolf.home(p) || acheron.home(p)) : maps.respawn(p.zone.n))); vital(p); p.zone.event?.back?.(p);
  }
  // Com "flechas": "infinitas" no precos.json, atira sem gastar, mas a flecha, o virote ou a aljava precisa estar na mão (escolha do dono; no original, com IsDecreaseArrow desligado, nem isso se confere).
  const endless = () => RATES.flechas === 'infinitas';
  // Gasta uma flecha. Devolve o motivo para não atirar, ou ''. Com Infinity Arrow não gasta, e a flecha +1 a +3 pede mais mana.
  function shoot(p, bow = [0, 1].find(k => AMMO[items.defs.get(p.char.items[k]?.id)?.kb])) {
    const load = bow === undefined ? null : p.char.items[1 - bow]; if (bow !== undefined && items.defs.get(load?.id)?.kb === 75) return ''; /* a aljava atira sem munição: DecreaseArrow */ if (items.defs.get(load?.id)?.kb !== AMMO[items.defs.get(p.char.items[bow]?.id)?.kb] || !(load?.dur > 0)) return 'Você está sem munição.';
    const extra = 10 + 5 * Math.min(3, load.lv); if (p.buffs[6] && p.mp >= extra) { p.mp -= extra; return ''; } if (endless()) return ''; if (--load.dur <= 0) { delete p.char.items[1 - bow]; show(p); } purse(p); return '';
  }
  const AMMO = { 8: 10, 9: 11 }; // arco pede flecha, besta pede virote
  // Anda até o alcance e bate uma vez. Quem repete o pedido é a página, ao fim de cada golpe, como o cliente do jogo.
  function hunt(p) {
    const { world, mobs } = p.zone, m = p.prey, now = Date.now(); if (!m || p.dead) return; if (buffs.held(p)) { clearTimeout(p.cool); p.cool = setTimeout(hunt, 200, p); return; } if (m.dead || m.gone || m.travel || !near(p, m) || m.ws && !players.has(m.id)) { p.prey = null; p.path = []; return; }
    const s = able(p), d = Math.trunc(Math.hypot(p.x - m.x, p.y - m.y)), reach = p.spell && p.bot?.close ? 1 : p.spell ? p.spell.shape.reach ?? p.spell.range + (p.spell.shape.wave && p.buffs[324] ? 1 : 0) : s.reach;
    if (d > reach || !mobs.clear(p, m)) {
      if (!p.path.length || p.aim !== m.y * 256 + m.x) { p.aim = m.y * 256 + m.x; p.path = findNear(world, p.x, p.y, m.x, m.y, reach) ?? []; if (!p.path.length) { p.prey = null; return p.ws.send(Buffer.from([6, 1])); } }
      return step(p);
    }
    p.path = []; const why = m.ws && pvp.refuse(p, m) || wolf.vigil(p) && 'Quem guarda o altar não ataca.'; if (why) { p.prey = p.spell = null; return tell(p, why); } if (world.attr(p.x, p.y) & 1) { p.prey = null; return; } // não se ataca de dentro da área segura
    if (now < p.ready) { clearTimeout(p.cool); p.cool = setTimeout(hunt, p.ready - now, p); return; }
    if (p.spell) { const d = p.spell; p.prey = p.spell = null; return cast(p, d, m, m); }
    const bow = [0, 1].find(k => AMMO[items.defs.get(p.char.items[k]?.id)?.kb]); p.prey = null;
    if (bow !== undefined) { const empty = shoot(p, bow); if (empty) return tell(p, empty); }
    combo.chain(p, 0, now); p.ready = now + pace.wait(s); p.fought = now; if (p.x !== m.x || p.y !== m.y) p.dir = dirOf(Math.sign(m.x - p.x), Math.sign(m.y - p.y));
    if (m.ball || unions.idle(p, m)) { swing(p, m, s.speed); if (!unions.idle(p, m)) soccer.kick(p, m); return; }
    s.gap = d; const r = m.ws ? pvp.strike(p, m, s, able(m)) : combat.strike(p.char, s, buffs.foe(m)); if (!m.ws) r.dmg = high.dealt(p.zone.n, total(p.char), s.up, m.attack, r.dmg); if (r.dmg) scrape(p, m, false); land(p, m, r, s.speed, now);
  }
  // O golpe comum e, se acertou, o elemental. Monstro de padrão 2 só sente o elemental: ObjAttack.cpp:688.
  function land(p, m, r, speed, now) { const blow = r.dmg; siege.reveal(p); if (!m.ws && m.soul?.pattern === 2) r.dmg = 0; if (r.combo && r.dmg > 0) { if (m.ws) pvp.link(p, m, able(p), able(m), r, r.combo); else r.dmg += high.dealt(p.zone.n, total(p.char), able(p).up, m.attack, r.combo); flash(p, 59, m, m, 0); } if (m.ws) clash(p, m, r, speed); else wound(p, m, r, speed, now); if (blow > 0) soul.after(p, m, blow); }
  // O que o golpe ou a magia faz no monstro.
  // as: a invocação que bateu no lugar da pessoa. quiet: dano contínuo ou refletido, que não acorda quem dorme.
  function wound(p, m, r, speed, now = Date.now(), as = null, quiet = false) {
    if (!quiet && !as && r.dmg && m.hp > r.dmg) arts.howl(p, m); if (!quiet && r.dmg) { const more = arts.bled(m); if (more) r.dmg += more(r.dmg); }
    const { mobs, event } = m.zone; if (m.shut || m.dead || m.ball || !as && unions.idle(p, m)) return; evo.touch(p, m); if (m.shield > now || bosses.bars(p, m) || acheron.bars(p, m)) r.dmg = 0; if (m.castle) r.dmg = siege.soften(p, m, r.dmg); if (r.dmg && event?.soften) r.dmg = event.soften(m, r.dmg); if (!quiet) { p.foe = m; p.lost = null; } if (r.dmg && !quiet) buffs.drop(m, 72);
    if (!Number.isFinite(r.dmg)) { console.error('Dano inválido recusado:', p.name, p.spell?.id, m.type - 256); r.dmg = 0; }
    const took = Math.min(m.hp, r.dmg); m.hp -= took; if (r.cost) p.hp = Math.max(0, p.hp - r.cost); m.hurt.set(p.id, (m.hurt.get(p.id) ?? 0) + took); m.felt?.(p, took, r.dmg);
    strike(as ?? p, m, r, percent(m.hp, m.max), speed); hunting.dealt(p, m.type - 256, r.dmg, !!(r.kind & 64)); if (r.dmg && !quiet && !as) sip(p); if (r.cost) vital(p); if (m.hp > 0) return later(100, () => { if (players.has(p.id)) { mobs.provoke(m, as ?? p); invasions.rally(m, as ?? p); } });
    const chased = m.prey === p || !!as; mobs.kill(m, now); hunting.slain(p, m.type - 256); huntpoint.slain(p); souls.slain(p, m.type - 256, p.party?.list); if (m.buffs) buffs.clear(m); fallen(m, p); const part = [...m.hurt], at = { x: m.x, y: m.y, zone: m.zone }; event?.slain?.(p, m, part); const top = players.get(part.reduce((a, b) => b[1] > a[1] ? b : a)[0]), bag = m.gold || !event?.noDrop && !m.bare && !bosses.sealed(m) ? events.goldBag(m.type - 256) : null; if (top) { quests.slain(top, m); missions.slain(top, m); limits.slain(top, m.type - 256); } const horn = season.slain(top, m); if (horn) toss(at.zone, at.x, at.y, horn, top.char); invasions.slain(p, m); raids.slain(p, m); bosses.slain(p, m); wolf.slain(p, m); acheron.slain(p, m, part); evo.slain(p, m); siege.slain(p, m); if (m.gold) m.gold.dead = true; later(800, () => { if (m.gold?.loot || bag) { const to = m.type === 531 ? p : top ?? p; /* o prêmio do Kundun é de quem deu o último golpe: gObjMonster.cpp:4443 */ for (const o of m.gold?.loot ? m.gold.loot(p, m, top) : drops.bag(bag, to.char, m.zone.n)) toss(at.zone, at.x, at.y, o, to.char); } else if (!event?.noDrop && !m.bare) spoils(p, m, at, part, chased, event?.noZen); const groups = new Map(); for (const [id, dmg] of part) { const o = players.get(id); if (o?.party && !event?.exp) { groups.set(o.party, (groups.get(o.party) ?? 0) + dmg); continue; } if (o && o.zone === m.zone && Math.hypot(o.x - at.x, o.y - at.y) <= 20) earn(o, m, dmg / m.max); } for (const [g, dmg] of groups) party.split(g, m, dmg / m.max, at, (o, share) => combat.worth(total(o.char), m.attack, share)); });
    pvp.atone(p, m.level);
    later(2000, () => { if (players.has(p.id) && !p.dead) { const t = tops(p), g = tree.sum(p.char) ?? {}, back = (k, v) => g[k] > 0 ? Math.trunc(v / g[k]) : 0; p.hp = Math.min(t.life, p.hp + m.level + back('killLife', t.life) + Math.trunc(t.life / 8) * (g.killLifePart ?? 0) + (g.killLifeFlat ?? 0)); p.mp = Math.min(t.mana, p.mp + back('killMana', t.mana) + Math.trunc(t.mana / 8) * (g.killManaPart ?? 0) + (g.killManaFlat ?? 0)); p.sd = Math.min(t.sd, p.sd + back('killSd', t.sd)); vital(p); } }); // gObjMonsterDieLifePlus
  }
  // ---- magias. Mensagens: 19 alguém lança (magia, alvo, casa e velocidade), 20 magias que o personagem conhece.
  const book = p => p.ws.send(text(20, p.id, JSON.stringify({ skills: [...skills.list(p.char), ...perched(p.char)], spells: p.char.spells ?? [] })));
  // Quanto uma magia gasta de mana e AG nesta pessoa.
  const burden = (p, d) => { const t = tree.sum(p.char) ?? {}; return [Math.max(d.mana ? 1 : 0, Math.trunc((d.mana + Math.trunc(d.mana * (p.sum.mana ?? 0) / 100)) * (100 - (t.thrift ?? 0)) / 100)), Math.trunc((d.ag + Math.trunc(d.ag * (p.sum.ag ?? 0) / 100)) * (100 - (t.agCut ?? 0)) / 100)]; };
  // Lança: UseSkill, ObjUseSkill.cpp. t: monstro ou jogador escolhido, ou nulo; at: casa mirada.
  function cast(p, d, t, at) {
    const { world, mobs } = p.zone, now = Date.now(), c = p.char, why = skills.short(d, c), help = d.shape.calm || ['help', 'self', 'spot'].includes(d.shape.kind), art = siege.arts[d.id] ?? arts.get(d.id); if (why) return tell(p, why); if (d.id === 40 && p.nova) return arts.burst(p); if (buffs.held(p)) return; if (now < (p.wait[d.id] ?? 0)) return;
    if (!help && wolf.vigil(p)) return tell(p, 'Quem guarda o altar não ataca.');
    if (!help && world.attr(p.x, p.y) & 1) return tell(p, 'Não se lançam magias de ataque na área segura.');
    const no = art?.check?.(p, t, at, d); if (no) return tell(p, no); const [mana, ag] = burden(p, d);
    if (p.mp < mana) return tell(p, 'Mana insuficiente.'); if (p.ag < ag) return tell(p, 'AG insuficiente.'); if (d.id === 24 || d.shape.bow) { const empty = shoot(p); if (empty) return tell(p, empty); } p.mp -= mana; tally(p, PASSE.mana, Math.trunc(mana)); p.ag -= ag; const s = able(p, Math.trunc(d.quick ?? 0)); p.ready = now + pace.wait(s, d.id); p.wait[d.id] = now + d.delay; if (!help) p.fought = now; const link = combo.chain(p, d.id, now);
    if (at.x !== p.x || at.y !== p.y) p.dir = dirOf(Math.sign(at.x - p.x), Math.sign(at.y - p.y)); flash(p, d.id === 40 ? 58 : d.id, t, at, pace.tempo(s, d.id)); if (soul.cast[d.id]) { soul.cast[d.id](p); return vital(p); } if (art?.use) { art.use(p, d, t, at); return vital(p); } vital(p);
    if (help) { const to = t?.ws ? t : p, [value, secs] = skills.help(d, c, to.char); if (d.id === 26) { to.hp = Math.min(buffs.top(to), to.hp + value); hunting.healed(p, value); } else { const def = d.id === 27; if (buffs.give(to, def ? 2 : 1, secs, def ? { def: value } : { atk: value }, { power: value })) tell(to, `${def ? 'Defesa' : 'Ataque'} +${value} por ${secs} segundos.`); } return vital(to); }
    if (t) art?.start?.(p, t); const bonus = arts.streak(p, d); blow(p, d, t, at, { s, bonus, link });
  }
  const flash = (p, n, t, at, speed) => { const b = msg(19, p.id, Buffer.alloc(10)); b.writeUInt16LE(n, 5); b.writeUInt32LE(t?.id ?? 0, 7); b[11] = at.x; b[12] = at.y; b.writeUInt16LE(speed, 13); for (const o of players.values()) if (o.seen.has(p.id)) o.ws.send(b); };
  // Os golpes de uma magia. extra: dano somado (Nova). center: de onde sai, quando não é da pessoa (campo). quiet: sem mostrar o lançamento.
  function blow(p, d, t, at, { s = able(p), extra = 0, bonus = 0, center = null, quiet = false, link = false } = {}) {
    const { world, mobs } = p.zone, c = p.char, art = arts.get(d.id), shape = d.shape.blow ?? d.shape, wizard = skills.wizard(d, c); if (d.id === 40 && !quiet) flash(p, 40, null, p, s.speed);
    // O dano sai quando o movimento chega ao meio, que é quando o efeito nasce. Quem morreu ou saiu no caminho não recebe.
    const range = skills.range(d, buffs.grown(p), s).map(([a, b]) => [a + extra, b + extra]), single = link && combo.SINGLE.has(d.id), hits = single ? 1 : (shape.hits ?? 1) + bonus, last = single ? 1 : Math.max(hits, art?.hits ? 4 : 0), more = link ? combo.worth(buffs.grown(p), Math.trunc((tree.sum(c) ?? {}).combo ?? 0)) : 0; for (let n = 1; n <= last; n++) later((shape.delay ?? 300) + (n - 1) * (shape.gap ?? 150), () => {
      if (!players.has(p.id) || p.dead || p.zone.world !== world) return; const foes = mobs.list.filter(m => (m.foe || m.ball) && !m.shut && !m.dead && !m.gone && !(world.attr(m.x, m.y) & 1)), live = t && !t.dead && (!t.ws || players.has(t.id) && !pvp.refuse(p, t)) ? t : null, rival = p.duel?.who.find(o => o !== p); // as de área só pegam a pessoa escolhida ou quem está no duelo: ObjUseSkill.cpp:3182
      if (rival && !pvp.refuse(p, rival)) foes.push(rival);
      if (d.shape.kind === 'one' && !live) return; const me = buffs.grown(p), spell = m => ({ id: d.id, range, magic: wizard, scale: dmg => skills.scale(d, me, m, dmg, n) }), l = art?.aim?.(p, d, live, at, foes) ?? skills.targets(d, center ?? p, live ?? at, live, foes);
      l.forEach((m, i) => { const go = () => {
        if (m.dead || !players.has(p.id) || p.dead || m.zone !== p.zone || n > (art?.hits?.(m, p) ?? hits)) return; if (unions.idle(p, m)) return; if (m.ball) return soccer.kick(p, m); if (m.ws) { s.gap = Math.hypot(p.x - m.x, p.y - m.y); const r = pvp.strike(p, m, s, able(m), spell(m)); r.kind |= 32; r.combo = more; if (r.dmg) scrape(p, m, wizard); land(p, m, r, s.speed); if (r.dmg && !m.dead) art?.hit?.(p, m, r, d); return; }
        s.gap = Math.hypot(p.x - m.x, p.y - m.y); const r = combat.strike(c, s, buffs.foe(m), spell(m)); r.dmg = high.dealt(p.zone.n, total(c), s.up, m.attack, r.dmg); r.kind |= 32; r.combo = more; if (r.dmg) scrape(p, m, wizard); land(p, m, r, s.speed); if (d.id === 214 && r.dmg) { p.hp = Math.min(buffs.top(p), p.hp + skills.drain(c, m)); vital(p); } if (r.dmg && !m.dead) art?.hit?.(p, m, r, d); if (n === 1) arts.extra(p, m, r, d);
      }; if (shape.chain && i) later(shape.chain * i, go); else go(); }); if (n === 1 && l.length && !(live ?? l[0]).ball) { art?.after?.(p, d); arts.burstOf(p, d, live && l.includes(live) ? live : l[0], range); }
    });
  }
  // Outro jogador como alvo: a página só pede com CTRL apertado, em duelo ou no Chaos Castle.
  const rival = (p, id) => { const t = players.get(id); if (!t || t === p || t.dead || !near(p, t) || pvp.refuse(p, t)) return null; const why = huntpoint.duel(p, t); if (why) tell(p, why); return why ? null : t; };
  // Pedido de magia: com alvo longe, anda até o alcance antes. As de área saem para a casa mirada.
  const fly = (p, mode, id) => { const who = players.get(id), prey = mode === 3 ? p.zone.mobs.list.find(m => m.id === id && m.foe && !m.dead && near(p, m)) ?? (who && who !== p && near(p, who) && !pvp.refuse(p, who) ? who : null) : null, why = ravens.order(p, mode, prey); return why ? tell(p, why) : send24(p, { k: 'raven', mode: p.raven.mode }); };
  const perched = c => steeds.used(c, true).soul && c.cls === 4 ? orders : [];
  function want(p, n, id, x, y) {
    if (isOrder(n)) return fly(p, orderOf(n), id);
    const d = skills.up(skills.defs.get(n), p.char); if (!d || !skills.known(p.char).includes(n)) return tell(p, 'Você não conhece esta magia.'); p.goal = null; clearTimeout(p.cool);
    if (d.shape.kind === 'self') { if (Date.now() >= p.ready || p.nova) cast(p, d, null, p); return; } if (d.shape.kind === 'spot') { if (Date.now() >= p.ready) cast(p, d, null, reachOf(p, d, x, y)); return; }
    if (d.shape.kind === 'help') { const a = players.get(id), o = a?.zone === p.zone && !a.travel ? a : p; if (Date.now() < p.ready || !close(p, o, d.range)) return; return cast(p, d, o, o); }
    const m = p.zone.mobs.list.find(m => m.id === id && (m.foe || m.ball) && !m.shut && !m.dead && near(p, m)) ?? rival(p, id); if (m) { p.prey = m; p.spell = d; p.aim = -1; if (!p.timer) hunt(p); return; }
    if (d.shape.kind === 'one' || Date.now() < p.ready) return; p.prey = null; p.path = []; cast(p, d, null, reachOf(p, d, x, y));
  }
  // A casa mirada, trazida para dentro do alcance.
  const reachOf = (p, d, x, y) => { const l = Math.hypot(x - p.x, y - p.y), k = l > d.range ? d.range / l : 1; return { x: Math.round(p.x + (x - p.x) * k), y: Math.round(p.y + (y - p.y) * k) }; };
  // Aparece em outra casa do mesmo mapa, sem andar até lá.
  function hop(e, x, y) { if (e.ws) { halt(e); e.gate = maps.at(e.zone.n, x, y)?.index ?? 0; } for (const o of players.values()) if (o.seen.delete(e.id)) o.ws.send(msg(4, e.id)); Object.assign(e, { x, y }); for (const o of players.values()) if (o !== e) sight(o, e); if (e.ws) { sight(e, e); survey(e); storage.step(e); } }
  // O que o monstro deixa. O zen vem da experiência do último da lista de dano e só existe se o monstro perseguia quem o matou (gObjMonsterExpDivision).
  function spoils(p, m, at, part, chased, poor) {
    const last = players.get(part.at(-1)?.[0]), top = players.get(part.reduce((a, b) => b[1] > a[1] ? b : a)[0]), relic = top && (missions.drop(top, m) ?? quests.drop(top, m)); if (relic) return toss(at.zone, at.x, at.y, relic, relic.owner);
    for (const o of drops.fall(p.char, m, chased && last ? combat.worth(total(last.char), m.attack, part.at(-1)[1] / m.max) * (100 + (combat.tree.sum(last.char)?.zenMore ?? 0)) / 100 : 0, top && !gens.battle(at.zone.n) ? combat.tree.sum(top.char)?.dropMore ?? 0 : 0, top && !gens.battle(at.zone.n) ? (vipOf(top.account)?.drop ?? 0) + bonus.drop : 0, { map: at.zone.n, castle: siege.kin(p), arca: acheron.more(p) > 0 })) if (!poor || o.it) toss(at.zone, at.x + (o.dx ?? 0), at.y + (o.dy ?? 0), o, o.it ? top?.char : null) ?? (o.it && o.dx !== undefined && toss(at.zone, at.x, at.y, o, top?.char)); /* casa com parede: cai onde o monstro estava */
  }
  function earn(p, m, share) {
    if (p.dead || share <= 0 || !combat.worthy(p.char, m.level)) return; const room = m.zone.event, exp = room?.exp ? Math.trunc(room.exp(p, m, share) * combat.rate) : Math.trunc(combat.reward(total(p.char), m.attack, share) * (room?.half ? .5 : 1)); const own = high.exp(p.zone.n, total(p.char), exp), got = blessed(p, own); learn(p, got, own); room?.earned?.(p, got);
  }
  // Ajudantes que aumentam a experiência.
  const blessed = (p, exp) => { const t = tree.sum(p.char) ?? {}; return t.expNone ? 0 : Math.trunc(Math.trunc(exp * (100 + (vipOf(p.account)?.xp ?? 0) + bonus.xp + acheron.more(p) + season.more(p)) / 100) * (100 + (t.expMore ?? 0)) / 100); }; // o VIP e o bônus por horário somam à taxa do servidor, e os selos por cima (user.cpp:11363)
  function learn(p, exp, base = exp) {
    if (!Number.isFinite(exp)) return console.error('Experiência inválida recusada:', p.name, p.char.level, p.zone.n); // um valor que não é número estragaria o personagem para sempre
    hunting.gained(p, exp, Math.min(base, exp));
    const rose = steeds.feed(p.char, exp); for (const [it, n] of rose) tell(p, n > 0 ? `${items.defs.get(it.id).name} subiu para o nível ${steeds.lvl(it)}.` : `${items.defs.get(it.id).name} não sobe de nível: você não cumpre os requisitos do próximo.`); if (rose.length) purse(p);
    if (p.char.level >= combat.maxLevel && !combat.isMaster(p.char)) return; const up = combat.gain(p.char, exp, hud.exp); if (up) { Object.assign(p, full(p)); tally(p, PASSE.level, up); for (const o of players.values()) if (o.seen.has(p.id)) send24(o, { k: 'rise', id: p.id, high: evoOf(p.char) >= 3 }); } vital(p, { gain: exp, up: up > 0 }); accounts.save();
  }
  // ---- itens no chão. Mensagens: 17 aparece, 18 some (o último byte diz se foi para a mochila de quem recebe).
  function toss(z, x, y, { it, zen }, owner = null) {
    if (x < 0 || y < 0 || x > 255 || y > 255 || z.world.attr(x, y) & 12) return null; const now = Date.now(); if (loots.size >= MAX_LOOT) { const l = [...loots.values()]; clear(l.find(o => o.zen) ?? l[0]); } // chão cheio: sai o zen mais antigo, ou o item mais antigo
    const l = { loot: true, zone: z, id: nextId++, x, y, it, zen, owner, born: now, free: now + RATES.dono * 1000, until: now + RATES.chao * 1000 }; loots.set(l.id, l); for (const p of players.values()) sight(p, l); return l;
  }
  function clear(l, by) { loots.delete(l.id); for (const p of players.values()) if (p.seen.delete(l.id)) p.ws.send(msg(18, l.id, [p === by ? 1 : 0])); }
  function take(p, l) {
    if (!loots.has(l.id) || Date.now() >= l.until || p.dead || !close(p, l, 2)) return; if (p.shop) return tell(p, 'Feche a loja para pegar o que está no chão.');
    if (l.owner && l.owner !== p.char && Date.now() < l.free) return tell(p, 'Este item ainda pertence a outro jogador.');
    { const why = limits.refuse(p.char, l); if (why) return tell(p, why); }
    if (l.zen) { p.char.zen = Math.min(items.MAX_ZEN, p.char.zen + l.zen); tell(p, `Você pegou ${l.zen.toLocaleString('pt-BR')} de zen.`); }
    else { if (items.defs.get(l.it.id).ka === 12 && !p.zone.event?.canTake?.(l)) return tell(p, 'Este item ainda não pode ser pego na versão web.'); if (cards.is(l.it.id)) { const k = l.it.o === undefined ? cards.draw.option(p.char, l.it.id) : { id: l.it.id, lv: l.it.lv, o: l.it.o, x: l.it.x, n: l.it.n ?? 0 }; if (!k || !cards.ours(p.char, k)) return tell(p, 'Esta carta não é da sua classe.'); if (collect(p, k) < 0) return tell(p, 'O armazém de cartas está cheio.'); clear(l, p); return accounts.save(); } if (!quests.wants(p.char, l.it) || !missions.wants(p.char, l.it)) return tell(p, 'Só pega este item quem está com a missão dele e ainda não o tem.'); const heap = WHOLE[l.it.id] ? invasions.gather(p, l.it) : -1; if (heap > 0) { l.it.dur = heap; accounts.save(); return purse(p); } if (heap < 0 && items.put(p.char, l.it) < 0) return tell(p, 'Não há espaço no inventário.'); p.zone.event?.taken?.(p, l); acheron.got(p, l.it); if (l.it.id === 14 * 512 + 13) tally(p, PASSE.bless); tell(p, `Você pegou ${items.defs.get(l.it.id).name}${l.it.lv ? ' +' + l.it.lv : ''}.${tree.pocket.is(l.it.id) ? ' ' + POCKET : ''}`); }
    limits.took(p.char, l); clear(l, p); accounts.save(); purse(p);
  }
  // Larga um item da mochila ou do corpo. Devolve o motivo da recusa ou ''.
  // Trocou o que veste: aparência, magias, vida máxima e os números da ficha, como gObjCalCharacter depois de cada troca.
  const redress = p => { show(p); book(p); for (const o of players.values()) if (o.seen.has(p.id)) glows(o, p); buffs.settle(p); const t = tops(p); p.hp = Math.min(p.hp, t.life ?? buffs.top(p)); p.mp = Math.min(p.mp, t.mana); p.sd = Math.min(p.sd, t.sd); vital(p); };
  function lose(p, from, x, y) {
    const it = p.char.items[from]; if (!it) return 'Não há item neste lugar.'; if (p.shop) return 'Feche a loja para largar itens.'; if (it.id === LOST) { const no = invasions.open(p, it.lv, x, y); if (!no) delete p.char.items[from]; return no; } const worn = festive.ring(p, from); if (worn !== undefined) return worn; const box = boxes.floor(it); if (box) { const got = drops.bag(box, p.char, p.zone.n); if (--it.dur <= 0) delete p.char.items[from]; for (const o of got) if (o.ruud) tell(p, `Você ganhou ${boxes.gain(p, o.ruud)}.`); else toss(p.zone, p.x, p.y, o, p.char); return ''; } const why = it.until ? 'Item com prazo não pode ser largado.' : drops.bound(it); if (why) return why; const put = siege.place(p, it, x, y); if (put !== undefined) { if (!put) delete p.char.items[from]; return put; }
    if (!close(p, { x, y, zone: p.zone }, THROW) || p.zone.world.attr(x, y) & 12) ({ x, y } = p); if (!toss(p.zone, x, y, { it }, drops.open(it.id) ? null : p.char)) return 'Não é possível largar itens aqui.'; delete p.char.items[from]; if (!isBag(from) && from !== HAND) redress(p); return '';
  }
  // Montar, descer ou trocar: CGInventoryEquipment.
  function mount(p, from) {
    const c = p.char, it = c.items[from], n = p.zone.n, s = steeds.slot(it.id), old = steeds.used(c)[s]; if (p.dead) return; if (it.on) { const why = steeds.stay(c, it, n); if (why) return tell(p, why); delete it.on; }
    else { if (old) { const why = steeds.stay(c, old, n); if (why) return tell(p, why); delete old.on; } const why = steeds.refuse(c, it, n); if (why) { if (old) old.on = 1; return tell(p, why); } it.on = 1; }
    show(p); book(p); const t = tops(p); p.hp = Math.min(p.hp, t.life); p.mp = Math.min(p.mp, t.mana); accounts.save(); purse(p); vital(p); if (s === 'soul') send24(p, { k: 'raven', mode: it.on ? p.raven?.mode ?? 1 : -1 });
  }
  // Só na PoC: um bicho de cada tipo e o que o treinador pede.
  function stableTrial(p, what) {
    const at = (g, i) => g * 512 + i, one = (i, more = {}) => items.put(p.char, { id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: items.durability(items.defs.get(i), more.lv ?? 0), ...more }) < 0; let full = false; const add = (...a) => { full = one(...a) || full; };
    if (what === 'muun') { const set = (i, more = {}) => { full = muuns.put(p.char, { id: at(16, i), lv: 1, dur: 255, ...more }) < 0 || full; }; set(0, { lv: muuns.rank(at(16, 0)) + 1 }); set(211, { lv: 0, evo: at(16, 0) }); for (const i of [2, 2, 4, 504, 505, 212]) set(i); set(239, { lv: 0, dur: 0 }); set(240, { lv: 0 }); set(240, { lv: 0 }); for (const i of [142, 143, 144, 147]) add(at(20, i)); add(at(14, 16), { dur: 5 }); }
    else if (what === 'guardioes') for (const l of steeds.NUMBER) add(at(12, l[0]), steeds.endow({ id: at(12, l[0]), lv: 9 }, { min: 2 })); else if (what === 'ajudantes') for (const i of [0, 1, 64, 65, 67, 80, 106, 123]) add(at(13, i)); else if (what === 'treinador') { for (const [i, dur] of [[at(14, 13), 50], [at(14, 14), 50], [at(14, 22), 20], [at(12, 15), 20], [at(14, 16), 30], [at(14, 466), 10], [at(14, 477), 1], [at(14, 467), 50], [at(14, 468), 50], [at(14, 470), 5]]) add(i, { dur }); add(at(13, 31)); add(at(13, 31), { lv: 1 }); p.char.zen = Math.max(p.char.zen, 200000000); }
    else { add(at(13, 2)); add(at(13, 3), { din: 7 }); for (const fen of [0, 1, 2, 4]) add(at(13, 37), { fen }); if (p.char.cls === 4) { add(at(13, 4), { pl: 20 }); add(at(13, 5), { pl: 20 }); add(at(20, 247), { pl: 10 }); add(at(20, 248), { pl: 10 }); } }
    accounts.save(); purse(p); tell(p, full ? 'Teste: nem tudo coube na mochila.' : 'Teste: já está na mochila. Clique com o botão direito para usar.');
  }
  // Ovo ou caixa de MUUN: abre o saco de prêmios com o número do item.
  function hatch(p, from) {
    const c = p.char, it = c.items[from], n = it.id & 511, file = eggs.find(f => f.startsWith(`Item_(${it.id >> 9},${n},0)`)); if (!file) return tell(p, 'Este item ainda não pode ser usado na versão web.'); if (it.id >> 9 === 20 && muuns.room(c) < 0) return tell(p, 'O inventário de MUUN está cheio.');
    const all = drops.bag(file.slice(0, -4), c, p.zone.n), got = all.filter(o => o.it), zen = all.reduce((n, o) => n + (o.zen ?? 0), 0); if (!all.length) return tell(p, 'Não saiu nada: tente de novo.'); if (--it.dur <= 0) delete c.items[from]; if (zen) c.zen = Math.min(items.MAX_ZEN, (c.zen ?? 0) + zen); for (const o of got) if (items.put(c, o.it) < 0) toss(p.zone, p.x, p.y, o, c); accounts.save(); purse(p); tell(p, 'Você ganhou: ' + [...got.map(o => items.defs.get(o.it.id).name), ...zen ? [`${zen.toLocaleString('pt-BR')} de zen`] : []].join(', ') + '.');
  }
  function drink(p, from) {
    const it = (isBag(from) || from === HAND) && p.char.items[from]; if (!it) return; if (steeds.slot(it.id)) return mount(p, from); if (muuns.egg(it.id)) return hatch(p, from); if (skills.scroll(it.id)) { const why = skills.learn(p.char, it); if (why) return tell(p, why); delete p.char.items[from]; accounts.save(); tell(p, 'Você aprendeu uma nova magia.'); purse(p); return book(p); }
    if (OBLIVION[it.id]) { const [n, part] = OBLIVION[it.id], why = Date.now() - (p.struck ?? 0) < 60000 ? 'Espere um minuto sem ser atacado por outra pessoa.' : prune(p.char, n, part, p); if (why) return tell(p, why); if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); purse(p); return tell(p, 'Os pontos voltaram: distribua de novo na árvore.'); }
    if (satchel.use(p, from) || souls.use(p, from) || festive.use(p, from)) return;
    { const got = p.trade || p.vault || p.stall ? undefined : lucky.open(p.char, from); if (typeof got === 'string') return tell(p, got); if (got) { accounts.save(); purse(p); return tell(p, `Você ganhou: ${items.defs.get(got.got.id).name}${got.got.lv ? ` +${got.got.lv}` : ''}.`); } }
    if (it.id === PASS) { const why = invasions.pass(p); if (why) return tell(p, why); if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); return purse(p); }
    if (it.id === BOOK) { const why = evo.call(p); if (why) return tell(p, why); if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); return purse(p); }
    if (siege.drink(p, it)) { if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); return purse(p); }
    const box = boxes.open(p, from); if (box !== undefined) { if (box) return tell(p, box); if (it.id === VACANCY) tally(p, PASSE.vacancy); accounts.save(); return purse(p); }
    const done = cash.drink(p, from); if (done !== undefined) { if (done) return tell(p, done); if (it.id >> 9 === 14) tally(p, PASSE.buff); accounts.save(); purse(p); show(p); return vital(p); }
    if (!drops.family(it.id)) return tell(p, 'Este item ainda não pode ser usado na versão web.');
    p.zone.event?.drank?.(p, it.id); if (!drops.drink(p, it, tops(p), Date.now())) return; if ((it.id & 511) < 7 || (it.id & 511) >= 35 && (it.id & 511) <= 40) tally(p, PASSE.potion); if (--it.dur <= 0) delete p.char.items[from]; accounts.save(); purse(p); vital(p);
  }

  // Só na PoC: um pentagrama e um errtel de cada tipo, do mesmo elemento, e os materiais do Adniel.
  function relics(p) {
    const el = 1 + Math.floor(Math.random() * 5), one = (i, more = {}) => items.put(p.char, { id: 6144 + i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more }), born = (i, e) => element.birth({ id: 6144 + i, lv: e.lv ?? 0, skill: 0, luck: 0, opt: 0, dur: 1 }, { ElementalItem: el, ...e }); let full = false; const add = it => { full = items.put(p.char, it) < 0 || full; };
    const base = born(212, {}); base.pent = [0, 0, 0, 0, 0]; add(base); for (const i of [221, 231, 241, 251, 261]) add(born(i, { ErrtelRank: 3, lv: 7 })); add(born(221, { ErrtelRank: 1 })); add(born(145, {})); for (const [i, dur] of [[288, 30], [288, 30], [1024 + 189, 1], [1024 + 190, 1], [1024 + 13, 50], [1024 + 320, 5]]) full = one(i, { dur }) < 0 || full; p.char.zen += 20000000; accounts.save(); purse(p); tell(p, full ? 'Não coube tudo: a mochila está cheia.' : 'Pentagrama, errtels e materiais na mochila. O Adniel fica em Elbeland e Acheron.');
  }
  // Só na PoC: materiais para experimentar a máquina do Chaos.
  function bench(p) {
    const at = (g, i) => g * 512 + i, one = (i, more) => items.put(p.char, { id: i, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1, ...more }), arm = items.defs.get(at(0, 5)); let full = one(arm.id, { lv: 9, luck: 1, opt: 2, dur: items.durability(arm, 9) }) < 0; for (const [i, dur] of [[at(14, 13), 50], [at(14, 14), 50], [at(12, 15), 50], [at(14, 16), 20], [at(14, 53), 10], [at(12, 404), 20], [at(14, 96), 1], [at(20, 114), 3], [at(13, 16), 1], [at(13, 17), 1]]) full = one(i, { dur }) < 0 || full;
    p.char.zen = Math.max(p.char.zen, 100000000); accounts.save(); purse(p); tell(p, full ? 'Teste: nem tudo coube na mochila.' : 'Teste: materiais na mochila. O Goblin do Chaos fica em Noria (180, 103).');
  }
  // Só na PoC: material para experimentar as cartas da 5ª classe.
  function trial(p) { const c = p.char, bag = purseOf(c, items); if (evoOf(c) < 5) return tell(p, 'Teste: só para a 5ª classe.'); for (const s of cards.skills.filter(s => s.cls === c.cls)) for (let i = 0; i < 3; i++) cards.add(c, { ...cards.draw.option(c, s.id), n: 2 }); for (let b = 109; b < 114; b++) for (let i = 0; i < 9; i++) cards.add(c, { ...cards.draw.kind(c, b), n: 4 }); for (const a of [40, 41, 42]) for (let i = 0; i < 3; i++) cards.add(c, { ...cards.draw.elite(c, a), n: 4 }); let full = 0; for (const i of [239, 238, 164]) full += bag.gain(20 * 512 + i, 255).length; full += bag.gain(14 * 512 + 13, 50).length; c.zen = Math.max(c.zen, 1900000000); accounts.save(); purse(p); if (p.decked) dealt(p); tell(p, full ? 'Teste: cartas guardadas, mas nem todo o material coube na mochila.' : 'Teste: cartas no armazém e material na mochila.'); }
  function rehearse(p, what, secs) {
    if (what === 'palavras') return scramble.open() ? undefined : tell(p, 'O Scramble Words já começou.');
    if (what === 'acheron' || what === 'arca' || what === 'arca seguinte') return acheron.rehearse(p, what); if (what === 'tormented') { events.tormented.rehearse(); return tell(p, 'Teste: a entrada do Tormented Square (Batalha) está aberta; a batalha começa em 5 minutos.'); } if (what === 'torneio' || what === 'survival') { const s = secs >= 1 && secs <= 3 ? secs : 1, t = what === 'torneio' ? events.cups.dsf : events.cups.ccf, n = `${['', 'eliminatória', 'semifinal', 'final'][s]} do ${what === 'torneio' ? 'torneio do Tormented Square' : 'Chaos Castle: Survival'}`; return tell(p, t.rehearse(s) ? `Teste: a entrada da ${n} está aberta; começa em 5 minutos. Fale com Mait, no Mercado de Loren.` : 'Teste: já há uma batalha em curso.'); } if (what === 'labirinto') return tell(p, lab.cheat(p) || 'Teste: a missão desta sala foi cumprida.'); if (what === 'crywolf') return wolf.rehearse(p, 'comecar'); if (what === 'crywolf seguinte') return wolf.rehearse(p, 'seguinte'); if (what === 'balgass') return wolf.rehearse(p, 'balgass');
    if (['ferea', 'nix', 'trevas'].includes(what)) { bosses.skip(what); return tell(p, 'Teste: o chefe já pode aparecer.'); } if (what === 'medusa') return raids.swamp(); if (what === 'loren') return raids.loren(); if (what === 'kanturu') return raids.go('door1', Date.now()); if (what === 'ovos') { for (const m of raids.nest.eggs) if (!m.dead) m.hp = 1; return tell(p, 'Teste: os ovos do ninho estão com 1 de vida.'); }
    if (what === 'ouro') return events.invade(); if (what === 'dragao') return invasions.dragon(); if (what === 'rei') return invasions.king(); if (what === 'mago') return invasions.wizard(); if (what === 'kalima') { const lv = secs >= 1 && secs <= 7 ? secs : Math.max(1, invasions.floorOf(p.char) + 1); if (items.put(p.char, invasions.lost(lv)) < 0) return tell(p, 'Não há espaço no inventário.'); purse(p); return tell(p, 'Teste: Mapa Perdido na mochila. Largue-o no chão, fora da cidade.'); } const ev = { cc: 0, bc: 1, ds: 2, dg: 3, it: 4, ig: 5, chefes: 7 }[what]; if (ev !== 5) events.forced[ev] = Date.now() + secs * 1000; if (p.char.visits) delete p.char.visits[ev];
    if (ev === 4) return tell(p, 'Teste: abra a janela de eventos com CTRL+T e entre no Illusion Temple.'); if (!events.info(p).find(e => e.ev === ev).ticket && items.put(p.char, { id: events.TICKET[ev].at(-1)[0], lv: 0, skill: 0, luck: 0, opt: 0, dur: 10 }) < 0) return tell(p, 'Não há espaço no inventário.'); purse(p); tell(p, 'Teste: ingresso na mochila. Abra a janela de eventos com CTRL+T.');
  }
  const close = (p, n, d = TALK) => p.zone === n.zone && Math.abs(p.x - n.x) <= d && Math.abs(p.y - n.y) <= d;
  // Conversa com um NPC: por enquanto, só os que têm loja.
  function talk(p, n) {
    if (mining.busy(p)) return tell(p, 'Termine a mineração primeiro.'); if (p.vault) storage.shut(p); if (p.zone.event?.talk?.(p, n.type - 256, n)) return; if (siege.talk(p, n) || wolf.talk(p, n) || acheron.talk(p, n) || lab.talk(p, n) || events.tormented.talk(p, n) || events.cups.talk(p, n)) return; if (n.type - 256 === JAMES) return ruud.talk(p, n); if (n.type - 256 === MOSS) return moss.talk(p, n); if (n.type - 256 === SPIRIT || n.type - 256 === FOLIAGE) return pvp.outlaw(p) ? tell(p, 'O espírito não atende quem está fora da lei.') : void festive.talk(p, n); if (p.zone.n === VILLAGE && festive.talk(p, n)) return; if (raids.talk(p, n)) return; if (STEWARDS[n.type - 256] && gens.talk(p, n.type - 256)) return; if (missions.speak(p, n)) return; if (quests.talk(p, n)) return; if (n.type - 256 === VAULT_KEEPER) return pvp.outlaw(p) ? tell(p, 'O baú não atende quem está fora da lei.') : storage.open(p, n); if (n.type - 256 === KEEPER) return guilds.talk(p); if (n.type - 256 === MONICA) return send24(p, { k: 'monica', l: muuns.offers.map(o => [items.defs.get(o.need).name, o.many, items.defs.get(o.it.id).name, items.defs.get(o.it.evo)?.name ?? '']) }); if (n.type - 256 === GOBLIN) return pvp.outlaw(p) ? tell(p, 'O Goblin não atende quem está fora da lei.') : chaos.talk(p, n); if (n.type - 256 === CARD_MASTER) return chaos.talk(p, n); if (HARMONY_NPCS.has(n.type - 256) || SEED_NPCS.has(n.type - 256)) return pvp.outlaw(p) ? tell(p, 'Este NPC não atende quem está fora da lei.') : forge.talk(p, n); if (n.type - 256 === ADNIEL) return pvp.outlaw(p) ? tell(p, 'O Adniel não atende quem está fora da lei.') : altar.talk(p, n); if (n.type - 256 === TRAINER) return pvp.outlaw(p) ? tell(p, 'O treinador não atende quem está fora da lei.') : trainer.talk(p, n); if (HOSTS.has(n.type - 256)) return send24(p, { k: 'list', open: HOSTS.get(n.type - 256), l: events.info(p) }); if (locals.talk(p, n)) return;
    counter(p, n);
  }
  function counter(p, n) {
    const { mobs } = p.zone, tabs = items.shops.get(n.type - 256); if (!tabs?.length) return tell(p, `${mobs.names[n.type - 256] ?? 'NPC'}: não há nada para tratar aqui agora.`); if (pvp.outlaw(p)) return tell(p, 'As lojas não atendem quem está fora da lei.');
    p.shop = n; p.ws.send(text(12, p.id, JSON.stringify({ npc: n.id, name: mobs.names[n.type - 256], fix: storage.smith(n.type - 256), tabs: items.counter(n.type - 256).map(l => l.map(o => ({ ...o, buy: o.buy && o.buy + siege.levy(p, 'shop', o.buy) }))) })));
  }
  const limits = loadLimits(dataDir, path.join(path.dirname(accountsFile), 'raridades.json'), { items, drops, toss, range: () => party.range });
  const tail = loadTail({ players, near, tell, route: (p, t) => findNear(p.zone.world, p.x, p.y, t.x, t.y, 1), go: (p, r) => { p.goal = p.prey = p.toDig = null; clearTimeout(p.cool); p.path = r; step(p); } });
  const locals = loadLocals({ items, tell, send: send24, save: () => accounts.save(), purse: p => purse(p), go: (p, n) => ride(p, n), home: p => { if (p.duel || p.travel || pvp.stuck(p)) return tell(p, 'Não dá para viajar agora.'); travel(p, maps.town(0)); }, stores: p => market.ask(p, { k: 'shops', open: true }), pvp: { get arenas() { return pvp.arenas; }, watch: (p, n) => pvp.watch(p, n) }, busy: p => p.trade || p.vault || p.shop || p.box || p.stall || p.duel || p.pitch || p.dead || mining.busy(p) });
  const arrive = (p, n) => n.loot ? take(p, n) : close(p, n) && talk(p, n);
  // Anda até o NPC ou item se estiver longe e conversa ou pega ao chegar. No cliente o item se pega a uma casa e meia.
  function approach(p, n) {
    const span = n.loot ? 1 : n.near ?? TALK; if (close(p, n, span)) return arrive(p, n); const route = findNear(p.zone.world, p.x, p.y, n.x, n.y, n.loot ? 2 : span);
    if (!route?.length) return p.ws.send(Buffer.from([6, 1])); p.prey = null; clearTimeout(p.cool); p.goal = n; p.path = route; if (!p.timer) step(p);
  }

  function step(p) {
    p.timer = null; if (p.dead) return; if (buffs.held(p)) { p.timer = setTimeout(step, 200, p); return; } if (buffs.on(p, 241) || buffs.on(p, 65)) { p.path = []; return; } // preso: não anda
    const next = p.path.shift(); if (!next) p.ran = 0; if (!next) return p.toDig ? mining.land(p) : undefined;
    const [x, y] = next, safe = !!(p.zone.world.attr(p.x, p.y) & 1), ran = p.ran ?? 0, ms = stepMs(x - p.x, y - p.y, steeds.pace(p.char, p.zone.n, safe, p.buffs, buffs.lame(p), ran)), run = steeds.runs(p.char, p.zone.n, safe, p.buffs); p.ran = run ? Math.min(40, ran + ms / 40) : ran;
    walk(p, x, y, ms, p.path[0], run && ran >= 40); if (portal(p)) return; mining.step(p); storage.step(p); ruud.step(p); moss.step(p); if (p.trade?.with && !p.dead) storage.step(p.trade.with); if (p.shop && !close(p, p.shop)) p.shop = null, p.ws.send(text(12, p.id, 'null')); if (p.quest && !close(p, p.quest.body)) quests.shut(p); if (p.box && !close(p, p.box)) { p.box = null; send24(p, { k: 'goblinbye' }); } if (p.goal && close(p, p.goal, p.goal.loot ? 1 : 2)) p.path = []; if (p.goal && !p.path.length) { const n = p.goal; p.goal = null; arrive(p, n); } if (!p.path.length) missions.arrived(p); if (p.giver && !close(p, p.giver.body)) { p.giver = null; send24(p, { k: 'mqbye' }); }
    p.timer = setTimeout(p => { p.timer = null; if (!p.path.length) p.ran = 0; if (p.prey) hunt(p); else step(p); }, ms, p);
  }

  // ---- eventos: o que as salas podem pedir ao servidor. Mensagem 24: assunto em k.
  const hide = (z, m) => { m.gone = true; z.ground.hide(m); }, spot = n => { const g = maps.gates.get(n); return maps.land(g.enter ? maps.exit(n) : g); };
  const host = { ladder: (...a) => ladder.add(...a), live, cups: path.join(path.dirname(accountsFile), 'torneios.json'), unparty: p => party.leave(p), mounted: p => { const u = steeds.used(p.char, true); return !!(u.ride || u.guard || muuns.steed(p.char)); }, warring: p => { const g = guilds.of(p); return !!(g && unions.warOf(g)?.on); }, mission: (p, kind, n) => missions.event(p, kind, n), maps, items, drops, players, nextId: () => nextId++, contribute: (p, n) => { const g = gens.add(p, n); if (g) tell(p, `Contribuição: +${g}.`); }, save: () => accounts.save(), send: send24, tell, toss, later, purse, exp: learn, slay: (p, t) => { if (p.dead) return; p.hp = 0; tell(p, t); perish(p, p); vital(p); },
    open: (n, key, mask) => furnish(n, loadWorld(dataDir, maps.files.get(n), mask), key), shut: z => zones.delete(z.key), normal: () => [...zones.values()].filter(z => !z.event),
    born: (z, m) => { m.id = nextId++; m.zone = z; for (const p of z.ground.players()) { if (m.gold && !p.travel) p.ws.send(text(23, p.id, JSON.stringify(scene(z)))); sight(p, m); } }, gone: hide, vanish: (z, m) => { if (!m.dead) { m.dead = true; hide(z, m); z.mobs.leave(m); } },
    sweep: (z, only = () => true) => { for (const l of [...loots.values()]) if (l.zone === z && only(l)) clear(l); }, travel: (p, n, z) => travel(p, { ...spot(n), zone: z }), warp: (p, to) => travel(p, { ...to, zone: p.zone }),
    shove: (e, x, y) => { if (e.ws) { clearTimeout(e.timer); clearTimeout(e.cool); Object.assign(e, { timer: null, path: [], goal: null, prey: null }); walk(e, x, y, 300); } else { const [a, b] = [e.x, e.y]; e.zone.mobs.move(e, x, y); Object.assign(e, { x: a, y: b }); walk(e, x, y, 300); } },
    hurt: (p, dmg, m) => { p.hp = Math.max(0, p.hp - dmg); p.fought = Date.now(); strike(m, p, { kind: 0, dmg }, percent(p.hp, buffs.top(p)), 0); vital(p); if (p.hp <= 0) perish(p, m); }, gremory: (p, t, its) => { if (!market.prize(p, t, its)) for (const it of its) toss(p.zone, p.x, p.y, { it }, p.char); }, block: (p, x, y) => bosses.block(p, x, y), refuse: (p, n) => maps.refuse(p.char, maps.exit(n), winged(p)),
    claw: (m, p) => claw(m, p), warpMob: (m, x, y) => hop(m, x, y), vital: p => vital(p), pk: p => pvp.pk(p).level, get buffs() { return buffs; }, stop: p => halt(p) };
  const events = loadEvents(dataDir, host), invasions = loadInvasions(dataDir, host);

  // ---- magias dos monstros
  const moves = JSON.parse(fs.readFileSync(path.join(ROOT, 'web/golpes.json')));
  const spells = loadSpells(dataDir, moves, { players, buffs, claw, later, vital, stop: halt, shove: host.shove, slay: (p, m) => { if (p.dead) return; if (!p.ws) return; p.hp = 0; vital(p); perish(p, m); },
    show: (m, t, act, s) => { const [n, keys] = act ?? [255, 0], b = msg(25, m.id, Buffer.alloc(8)); b.writeUInt32LE(t.id, 5); b[9] = n; b.writeUInt16LE(Math.round((keys || 8.25) * 100), 10); for (const o of players.values()) if (o.seen.has(m.id)) { o.ws.send(b); if (act && s) send24(o, { k: 'feat', id: m.id, n: m.type - 256, s }); } },
    wear: (p, place, f) => { const it = p.char.items[place]; if (!it) return; it.dur = f(it.dur); frayed(p); }, warp: (m, x, y) => hop(m, x, y), summon: (...a) => raids.summon(...a) });
  const raids = loadRaids(dataDir, { ...host, zone, spells: () => spells, warpMob: (m, x, y) => hop(m, x, y), kill: (p, m) => { if (p.dead) return; p.hp = 0; vital(p); perish(p, m); } });

  // Prêmio que vai ao baú de Gremory (tipo de GremoryCase.xml); sem lugar lá, cai no chão.
  const chief = { ...host, zone, zones, spells: () => spells, warpMob: (m, x, y) => hop(m, x, y), kill: (p, m) => { if (p.dead) return; p.hp = 0; vital(p); perish(p, m); }, ask: (...a) => ask(...a), stage: z => { for (const p of z.ground.players()) if (!p.travel) p.ws.send(text(23, p.id, JSON.stringify(scene(z)))); },
    loot: (p, n, m) => { const f = events.goldBag(n); if (f) for (const o of drops.bag(f, p.char, m.zone.n)) toss(m.zone, p.x, p.y, o, p.char); } }, bosses = loadBosses(dataDir, chief), evo = loadEvo(dataDir, chief), wolf = loadCrywolf(dataDir, path.join(path.dirname(accountsFile), 'crywolf.json'), Object.assign(chief, { riding: p => !!steeds.used(p.char).ride })), acheron = loadAcheron(dataDir, path.join(path.dirname(accountsFile), 'acheron.json'), Object.assign(chief, { guilds: () => guilds, unparty: p => party.leave(p), set: (p, to) => travel(p, to), room: (c, it) => items.put({ ...c, items: { ...c.items } }, it) >= 0 })), lab = loadLabyrinth(dataDir, path.join(path.dirname(accountsFile), 'labirinto.json'), Object.assign(chief, { able: p => buffs.able(p), top: combat.cap }));

  // ---- grupo, combate entre jogadores e guilda
  // Convite: uma pergunta por vez para cada pessoa. A resposta que não vem conta como recusa.
  const ask = (from, to, kind, title, t, ms = ['party', 'duel', 'trade'].includes(kind) ? ASK : ASK_GUILD) => { if (['duel', 'trade'].includes(kind) && (mining.busy(from) || mining.busy(to))) return tell(from, 'Um dos dois está minerando.'); if (kind === 'party' && helper.welcome(to, from)) return later(0, () => { if (players.has(from.id) && players.has(to.id)) party.answer(from, to, true); }); to.asked = { kind, from, until: Date.now() + ms }; from.waiting = to; send24(to, { k: 'ask', title, text: t, ms }); };
  const reply = (p, ok) => { const a = p.asked; if (!a) return; p.asked = null; a.from.waiting = null; send24(p, { k: 'asked' }); if (players.has(a.from.id)) ({ party: party.answer, duel: pvp.accept, guild: guilds.answer, trade: storage.begin, union: unions.allied, rival: unions.rivals, truce: unions.calm, war: unions.accept, noel: (f, t, y) => festive.answer(f, y), nix: (f, t, y) => bosses.answer('nix', f, t, y), dark: (f, t, y) => bosses.answer('dark', f, t, y) })[a.kind](a.from, p, ok); };
  const castle = p => [0, 10].includes(p.zone.event?.ev), everyone = t => { for (const p of players.values()) tell(p, t); };
  const party = loadParty(dataDir, { top: p => buffs.top(p), mana: p => tree.top(p.char).mana, send: send24, tell, gens: (a, b) => gens.battle(a.zone.n) ? 'Não se forma grupo em um mapa de batalha.' : gens.side(a.char) !== gens.side(b.char) ? 'Não se forma grupo com alguém de outro Gens.' : '', learn: (p, exp) => learn(p, blessed(p, exp)), ask, castle, limit: (p, e, m) => !combat.worthy(p.char, m.level) ? 0 : high.exp(p.zone.n, total(p.char), Math.trunc(Math.trunc(Math.min(e, combat.isMaster(p.char) ? combat.masterNext(p.char.ml ?? 0) : hud.exp(p.char.level)) * (p.zone.event?.half ? .5 : 1)) * combat.rate)) });
  const pvp = loadPvp(dataDir, { wipe: p => buffs.clear(p), combat, castle, players, tell, mark, ask, purse, send: send24, save: () => accounts.save(), penalty: party.penalty, ally: (a, b) => unions.kin(a, b), arena: (a, b) => huntpoint.bar(a, b), foes: (a, b) => gens.battle(a.zone.n) ? gens.side(a.char) !== gens.side(b.char) ? 1 : -1 : acheron.foes(a, b) || siege.foes(a, b) || unions.fight(a, b) || unions.bond(a, b) === RIVAL ? 1 : 0, scale: (a, b) => siege.scale(a, b), war: (a, b) => siege.free(a) || acheron.foes(a, b) > 0 || gens.battle(a.zone.n) || unions.bond(a, b) === RIVAL, bound: drops.bound, fee: maps.warps.get(42).zen, gate: n => maps.gates.get(n), quit: party.leave, all: everyone, go: (p, n) => travel(p, spot(n)), hide: p => { buffs.give(p, 18, 36000); for (const o of players.values()) sight(o, p); }, show: p => { buffs.drop(p, 18); for (const o of players.values()) sight(o, p); }, glory: () => {}, refill: p => { Object.assign(p, full(p)); vital(p); } });
  const guilds = loadGuilds(dataDir, path.join(path.dirname(accountsFile), 'guildas.json'), { players, tell, send: send24, ask, mark: p => { mark(p); acheron.bless(p); }, rules, frozen: () => acheron.frozen(), more: g => unions.view(g), dissolve: g => { const why = siege.fighting() ? 'Não se desfaz uma guilda durante o cerco.' : unions.dissolve(g); if (!why) siege.erase(g.name); return why; }, gens: p => gens.side(p.char) });
  const gens = loadGens(dataDir, path.join(path.dirname(accountsFile), 'gens.json'), { players, chars: () => Object.values(accounts.data).flatMap(a => a.chars), tell, send: send24, mark, save: () => accounts.save(), now: () => Date.now(), room: (c, id, n) => { const bag = { ...c, items: { ...c.items } }; for (let i = 0; i < n; i++) if (items.put(bag, items.make({ Cat: Math.trunc(id / 512), Index: id % 512, Level: 0 })) < 0) return false; return true; }, give: (p, id) => { items.put(p.char, combat.gear.birth(items.make({ Cat: Math.trunc(id / 512), Index: id % 512, Level: 0 }))); purse(p); }, guild: p => guilds.of(p), quests: p => missions.betray(p) }); maps.duty = gens.enter;
  const unions = loadUnion(dataDir, { live, guilds, gens, players, tell, send: send24, ask, mark, all: everyone, pk: p => pvp.pk(p).level, owner: () => siege.owner(), frozen: () => siege.frozen(), castle, soccer: () => soccer });
  const soccer = loadSoccer(dataDir, { guilds, players, tell, send: send24, zone, later, travel, leave: (p, n) => travel(p, spot(n)), pk: p => pvp.pk(p).level, guild: p => { const g = guilds.of(p); return g ? g.name.toLowerCase() : null; }, online: k => guilds.online(guilds.data[k]), war: p => !!unions.warOf(guilds.of(p))?.on, score: unions.score, shove: host.shove,
    place: (m, x, y) => { m.zone.mobs.move(m, x, y); for (const o of players.values()) { if (o.seen.delete(m.id)) o.ws.send(msg(4, m.id)); if (o.zone === m.zone) sight(o, m); } } });
  const siege = loadSiege(dataDir, path.join(path.dirname(accountsFile), 'castelo.json'), { ...host, zone, claw, all: t => everyone(t), travel: (p, n) => travel(p, spot(n)), set: travel, tops: p => ({ ...tops(p), ag: energy(p).ag }), mana: p => tree.top(p.char).mana, vital, buffs: () => buffs, unions: () => unions, market: () => market, guilds, mark: p => mark(p), book: p => book(p), save: () => accounts.save(),
    flash: (m, n, t) => flash(m, n, t.ws ? t : null, t, 0), resee: e => { for (const o of players.values()) sight(o, e); }, shelter: (p, v) => combat.shelter(able(p), v), level: name => { const c = Object.values(accounts.data).flatMap(a => a.chars).find(c => c.name === name); return c ? total(c) : 0; }, room: (c, it) => items.put({ ...c, items: { ...c.items } }, it) >= 0, blunt: p => { const it = p.char.items[0] ?? p.char.items[1]; if (it?.dur > 0) { it.dur--; frayed(p); } } });
  const storage = loadStorage({ items, players, tell, send: send24, purse, save: () => accounts.save(), dress: (p, from) => { if (from < 8) show(p); if (from < 2) book(p); }, ask, near: close, sure, guildOf: p => guilds.of(p)?.name });
  const friends = loadFriends(path.join(path.dirname(accountsFile), 'amigos.json'), { accounts, players, tell, send: send24, purse });
  const market = loadMarket(dataDir, { items, players, tell, send: send24, purse, save: () => accounts.save(), mark });
  // Magias que fazem mais do que dano: arts.mjs. barred: motivo para não entrar no mapa pelo chamado do grupo.
  const barred = (o, n) => { if (pvp.stuck(o)) return `${o.name} está fora da lei e não pode vir.`; if (o.zone.n === n) return ''; const w = [...maps.warps.values()].find(w => maps.exit(w.gate)?.map === n), why = w && (maps.fare({ ...o.char, zen: Infinity }, w) || maps.refuse(o.char, maps.exit(w.gate), winged(o))); return why ? `${o.name}: ${why}` : ''; };
  const arts = loadArts(dataDir, { mounted: p => host.mounted(p), block: (p, x, y) => bosses.block(p, x, y), spark: (p, m, n) => flash(m, n, m, m, 0), jolt: (p, m, dmg, k) => m.ws ? bleed(m, dmg, { by: p }) : wound(p, m, { kind: 32 | [0, CRITICAL, EXCELLENT][k], dmg, cost: 0 }, 0), skills, buffs, combat, items, players, able, tops, vital, tell, walk, hop, barred, fallen, range: party.range, wound: (p, m, r, speed, as) => wound(p, m, r, speed, Date.now(), as), blow, hit: (m, t, r, hp) => strike(m, t, r, percent(hp, t.max), 0), fetch: (o, p, x, y) => o.zone === p.zone ? hop(o, x, y) : travel(o, { map: p.zone.n, x, y, dir: 1, zone: p.zone }),
    born: (z, m) => { m.id = nextId++; m.zone = z; for (const p of z.ground.players()) { if (!p.travel) p.ws.send(text(23, p.id, JSON.stringify(scene(z)))); sight(p, m); } }, gone: (z, m) => { if (!z.mobs.list.includes(m) || m.gone) return; const was = m.dead; m.dead = true; hide(z, m); if (!was) z.mobs.leave(m); else z.mobs.list.splice(z.mobs.list.indexOf(m), 1); } });
  // Espíritos do Dark Lord. O aviso leva quem mandou, o alvo e se o golpe se espalha.
  const ravens = loadRavens(steeds, { players, foes: p => p.zone.mobs.list.filter(m => m.foe && !m.shut && !m.dead && !m.gone && !m.trap && m.soul?.pattern !== 2 && near(p, m) && !(p.zone.world.attr(m.x, m.y) & 1)), rival: (p, t) => !pvp.refuse(p, t), stats: m => m.ws ? { block: able(m).block, defense: able(m).defense } : buffs.foe(m), tell: p => send24(p, { k: 'raven', mode: 0 }), frayed: p => frayed(p),
    show: (p, m, area) => { for (const o of players.values()) if (o.seen.has(p.id)) send24(o, { k: 'peck', id: p.id, to: m.id, area }); },
    hit: (p, m, dmg, kind) => { const r = { kind: 32 | (dmg ? kind === 2 ? EXCELLENT : 0 : 16), dmg, cost: 0, sd: 0, life: dmg }; if (!m.ws) return wound(p, m, { ...r, dmg: high.dealt(p.zone.n, total(p.char), able(p).up, m.attack, dmg) }, 0); if (pvp.refuse(p, m)) return; if (dmg) { r.dmg = combat.shelter(able(m), dmg); r.sd = Math.min(Math.trunc(m.sd), Math.trunc(r.dmg * .9)); r.life = r.dmg - r.sd; } clash(p, m, r, 0); } });
  // MUUN: uma vez por segundo refaz as condições e, com alvo a até 4 casas, dá o golpe. O aviso leva a casa dele e o alvo.
  function follow(p, now) {
    const c = p.char; if (!c.muun) return; if (muuns.tick(c, p.zone.n, now)) { book(p); pack(p); vital(p); } const m = p.foe, zone = p.zone; if (p.dead || p.travel || !m || p.lost === m) return; if (m.dead || m.gone || m.zone !== zone || m.ws && !players.has(m.id) || Math.hypot(m.x - p.x, m.y - p.y) > 4) { p.lost = m; return; }
    if ((zone.world.attr(m.x, m.y) | zone.world.attr(p.x, p.y)) & 1 || m.ws && pvp.refuse(p, m)) return;
    for (const e of muuns.ready(c, p.beasts ??= {}, now)) {
      if (m.ws && e.type === 53) { p.lost = m; return; } for (const o of players.values()) if (o.seen.has(p.id)) send24(o, { k: 'muhit', id: p.id, slot: e.i, to: m.id });
      later(600, () => { if (!players.has(p.id) || p.dead || m.dead || m.gone || m.zone !== p.zone) return; const foe = m.ws ? able(m) : buffs.foe(m), dmg = muuns.blow(c, e, foe.defense, !!m.ws), r = { kind: 32, dmg, cost: 0, sd: 0, life: dmg }; if (!m.ws) return wound(p, m, { ...r, dmg: high.dealt(p.zone.n, total(c), able(p).up, m.attack, dmg) }, 0); if (pvp.refuse(p, m)) return; r.dmg = combat.shelter(foe, dmg); r.sd = Math.min(Math.trunc(m.sd), Math.trunc(r.dmg * .9)); r.life = r.dmg - r.sd; clash(p, m, r, 0); });
    }
  }
  // MU Helper: escolhe o que fazer e pede às mesmas funções que atendem a página.
  const helper = loadHelper(dataDir, { began: p => hunting.start(p), ended: p => hunting.stop(p), items, skills, isBag, tell, send: send24, purse, save: () => accounts.save(), near, loots: () => loots.values(), top: p => buffs.top(p), held: p => buffs.held(p), range: party.range, affords: (p, d) => { const [mana, ag] = burden(p, d); return p.mp >= mana && p.ag >= ag; }, check: (p, d, m) => arts.get(d.id)?.check?.(p, m, m, d) ?? '',
    drink, approach, march, want: (p, n, i, x, y) => want(p, n, i, x, y), hit: (p, m) => { p.goal = null; p.prey = m; p.spell = null; p.aim = -1; if (!p.timer) hunt(p); }, fix: (c, i) => upkeep.cost(c.items[i], true) > 0 && typeof upkeep.repair(c, i, true) === 'number',
    feed: (p, at, i) => herd(p, { op: 'life', a: at, b: i }), guard: it => !!steeds.guardOf(it.id), worn: it => it.dur < items.durability(items.defs.get(it.id), it.lv, it), bless: (p, at, to) => trainer.mend(p, at, to), friends: (a, b) => friends.mutual(a.name, b.name), kin: (a, b) => { const g = guilds.of(a); return !!g && g === guilds.of(b); } });
  // Mover, usar, consertar e trocar MUUN. op: move, flip, life ou trade.
  function herd(p, d) {
    const c = p.char, n = v => Number.isInteger(v) ? v : -1; if (p.dead) return; if (p.trade || p.vault || p.stall) return tell(p, 'Termine a troca ou feche o baú e a loja primeiro.'); if (d.op === 'trade' && !zoneNpc(p, MONICA)) return tell(p, 'Fale com a Monica para trocar.');
    const why = d.op === 'move' ? muuns.move(c, n(d.a), n(d.b)) : d.op === 'flip' ? muuns.flip(c, n(d.a)) : d.op === 'life' ? isBag(n(d.a)) ? muuns.mend(c, n(d.a), n(d.b)) : 'Use uma Jewel of Life da mochila.' : d.op === 'trade' ? muuns.trade(c, n(d.n)) : d.op === 'face' ? d.a === 0 || d.a === 2 ? (p.face = d.a, '') : 'Pedido inválido.' : d.op === 'ride' ? muuns.ride(c, n(d.a), CASTLES.has(p.zone.n)) : d.op === 'sell' ? !p.shop || !close(p, p.shop) ? 'Fale com o vendedor primeiro.' : p.rebuying ? 'Feche a lista de recompra antes de vender.' : muuns.sell(c, n(d.a)) : 'Pedido inválido.'; packs.delete(p); if (why) { tell(p, why); return pack(p); }
    if (d.op === 'life') tally(p, PASSE.muun); accounts.save(); show(p); book(p); purse(p); vital(p); if (d.op === 'trade') tell(p, 'Troca feita: a pedra está no inventário de MUUN.');
  }
  const zoneNpc = (p, type) => p.zone.mobs.list.some(m => m.type - 256 === type && close(p, m));
  const forge = loadForge(dataDir, { items, gear: combat.gear, tell, send: send24, purse, show: p => show(p), save: () => accounts.save(), near: close });
  // Pentagramas e errtels: a mistura do Adniel e a janela do pentagrama.
  const altar = element.host({ tell, send: send24, purse, show: p => { show(p); book(p); for (const o of players.values()) if (o.seen.has(p.id)) glows(o, p); vital(p); }, save: () => accounts.save(), near: close });
  { const born = tree.gear.birth; tree.gear.birth = (it, e) => { if (!artifacts.is(it)) return born?.(it, e); for (const k of ['exc', 'ext', 'wing', 'set']) delete it[k]; it.art = artifacts.script(it.id, e.Exc); }; } // artefato saído de caixa
  const mastery = loadMastery(dataDir, { items, gear: tree.gear }); tree.gear.mark = (it, d, n) => { if (tree.gear.ears.is(it)) { const l = n === 0 ? [] : tree.gear.ears.draw(it.id, n => Math.floor(Math.random() * n), n); if (l.length) it.ear = l; return; } const b = mastery.bonus(d); if (b) it.more = b; if (n !== 0) { const a = mastery.arming(d, n); if (a.length) it.arms = a; } };
  const chaos = loadChaos(dataDir, { relics: artifacts, ears: tree.gear.ears, cores, mastery, grades: tree.gear.grades, cards: tree.cards, special: list => forge.match380(list), fate: { melt: l => lucky.melt(l) }, collect: (p, k) => collect(p, k), items, drops, tell, send: send24, purse, save: () => accounts.save(), near: close, levy: (p, v) => siege.levy(p, 'chaos', v), collect2: v => siege.collect(v) });
  // Errtel ou pergaminho solto em cima de um pentagrama. Nulo: não é este o caso.
  const trainer = loadTrainer(dataDir, { items, mounts: steeds, tell, send: send24, purse, show: p => { show(p); book(p); }, save: () => accounts.save(), near: close });
  const lucky = loadLucky(dataDir, { items, tiers: tree.gear.tiers }); const slip = (p, from, to) => { if (p.char.items[from]?.id === EXTENSION && !(p.trade || p.vault || p.stall)) return lucky.extend(p.char, from, to); if (!(p.trade || p.vault || p.stall)) { const fixed = trainer.mend(p, from, to); if (fixed !== null) return fixed; } const a = p.char.items[from], b = p.char.items[to]; if (cores.isCore(a) && cores.isWing(b)) { if (p.trade || p.vault || p.stall) return 'Não se mexe no núcleo durante troca, loja ou com o baú aberto.'; const why = cores.put(p, from, to); if (!why) tell(p, 'Núcleo encaixado na asa.'); return why; } if (!a || !b?.pent) return null; return a.ert ? altar.insert(p, from, to) : altar.open(p, from, to); };
  // Evoluiu: muda o corpo na tela de todos e enche os medidores.
  const remold = p => { p.type = typeOf(p.char); for (const o of players.values()) if (o.seen.delete(p.id)) { o.ws.send(msg(4, p.id)); sight(o, p); } };
  const quests = loadQuests(dataDir, clientData, { collect, maps, items, events, players, near: close, tell, send: send24, purse, later, toss, prize: market.prize, save: () => accounts.save(), travel: (p, n, z) => travel(p, { ...spot(n), zone: z }), evolve: (p, evo) => { remold(p); Object.assign(p, full(p)); vital(p); book(p); send24(p, { k: 'evolve', evo }); for (const o of players.values()) if (o !== p && o.seen.has(p.id)) tell(o, `${p.name} evoluiu de classe!`); } });
  // Só na PoC: sobe até o nível pedido (o que passa de 400 é nível mestre), com os pontos e a vida de cada nível.
  function drill(p, n) { const c = p.char; while (total(c) < n) { if (c.level < combat.maxLevel) { c.exp = hud.exp(c.level); combat.gain(c, 0, hud.exp); } else if (combat.isMaster(c)) { const was = c.ml ?? 0; c.mexp = combat.masterNext(was); combat.gain(c, 0, hud.exp); if ((c.ml ?? 0) === was) break; } else break; } Object.assign(p, full(p)); accounts.save(); vital(p); tell(p, `Teste: nível ${total(c)}.${total(c) < n ? ' Para passar daqui é preciso evoluir.' : ''}`); }
  // Só na PoC: entrega o que falta para a missão aceita.
  const missions = loadMissions(dataDir, clientData, { items, maps, events, near: close, buffs: () => buffs, monsters: new Map(Object.entries(quests.monsters).map(([k, v]) => [+k, v])), tell, send: send24, purse, save: () => accounts.save(), learn, travel, spot, roam, shop: counter, contribute: (p, n) => gens.add(p, n), birth: it => combat.gear.birth(it),
    collect: { is: n => cards.is(n), put: (p, it) => { const k = cards.draw.option(p.char, it.id); if (!k || collect(p, k) < 0) toss(p.zone, p.x, p.y, { it }, p.char); } }, zyro: () => rovers.find(r => r.npc === 568)?.spot, classic: () => quests });
  function supply(p) { const c = p.char, q = quests.list.find(q => quests.state(c, q.i) === 1); if (!q) return tell(p, 'Teste: aceite uma missão primeiro.'); for (const j of quests.jobs(c, q)) if (j.type === 2) c.quest.kills.n[j.id] = j.need; else for (let k = quests.owned(c, j); k < j.need;) { const dur = Math.min(j.need - k, items.defs.get(j.id).stack || 1); if (items.put(c, { id: j.id, lv: j.lv, skill: 0, luck: 0, opt: 0, dur }) < 0) return tell(p, 'Não há espaço no inventário.'); k += dur; } accounts.save(); purse(p); tell(p, `Teste: ${q.name}, tudo pronto. Fale com quem deu a missão.`); }
  const hear = (l, p, kind, t) => { for (const o of l) send24(o, { k: 'say', kind, name: p.name, text: t }); };
  // Conferir a senha da conta gasta tentativas, como no login.
  async function sure(p, password) { const now = Date.now(), key = '#' + p.account.name; let t = tries.get(key); if (!(t?.until > now)) t = { n: 0, until: now + TRY_WINDOW }; if (t.n >= TRIES) { tell(p, 'Muitas tentativas. Espere um minuto.'); return false; } t.n++; tries.set(key, t); const ok = await accounts.check(p.account.name, password); if (ok) tries.delete(key); else tell(p, 'Senha incorreta.'); return !!ok && players.has(p.id); }
  // Mensagem 21 da página: um pedido em JSON, com o assunto em k.
  // Árvores de habilidade: ver, aprender e distribuir os pontos de atributo.
  function grow(p, d) {
    const c = p.char, n = d.n === 4 ? 4 : 3, whole = v => Number.isInteger(v) ? v : -1; let e = null; if (d.book) send24(p, tree.pages(c)); if (d.k === 'learn') e = n === 3 ? tree.learn3(c, whole(d.id), skills.known(c)) : tree.learn4(c, whole(d.g), whole(d.l)); else if (d.k === 'side') e = tree.learnSide(c, whole(d.t), whole(d.s)); else if (d.k === 'stat') e = tree.learnStat(c, whole(d.t), whole(d.s), d.v); else if (d.k === 'spread') e = Array.isArray(d.v) ? tree.spread(c, d.v) : 'Distribuição inválida.'; if (e) tell(p, e);
    if (e === '') { accounts.save(); buffs.settle(p); const t = tops(p); p.hp = Math.min(p.hp, t.life); vital(p); book(p); purse(p); } send24(p, n === 3 && !['side', 'spread', 'stat'].includes(d.k) ? tree.card(c, skills.known(c)) : tree.card4(c));
  }
  // Zera uma árvore e devolve os pontos (tree.reset). Vale para os pergaminhos Oblivion e para o painel do administrador, que faz o papel do comando /mlsreset. No original a pessoa volta à escolha de personagem; aqui a tela se refaz no lugar (NOSSO).
  function prune(c, n, part = 0, p = [...players.values()].find(o => o.char === c)) {
    if (n === 3 && tree.used(c, 4).length) return 'Zere primeiro a árvore da 4ª classe.'; if (!tree.used(c, n, part).length) return 'Não há pontos gastos nesta árvore.'; tree.reset(c, n, part); const known = skills.known(c); if (c.spells) c.spells = c.spells.map(k => known.includes(k) || isOrder(k) ? k : 0);
    if (p) { buffs.settle(p); const t = tops(p); p.hp = Math.min(p.hp, t.life); p.mp = Math.min(p.mp, t.mana); vital(p); book(p); purse(p); show(p); send24(p, tree.card(c, known)); if (evoOf(c) > 3) send24(p, tree.card4(c)); } accounts.save(); return '';
  }
  // Cartas da 5ª classe: ver, mover, subir de nível, trocar as que sobram e converter.
  const cards = tree.cards, dealt = p => send24(p, cards.list(p.char));
  // Guarda uma carta. Devolve a casa, ou -1 com o armazém cheio.
  function collect(p, k) { const at = cards.add(p.char, k); if (at >= 0) { tell(p, `Carta guardada: ${cards.kinds.get(k.id).name}.`); if (p.decked) dealt(p); } return at; }
  function lay(p, d) {
    const c = p.char, n = k => Number.isInteger(d[k]) ? d[k] : -1, bag = purseOf(c, items); if (evoOf(c) < 5) return tell(p, 'As cartas são de quem tem a 5ª classe.'); if (d.k === 'deck') { p.decked = true; if (d.book) { const g = cards.guide(c, i => tree.list.get(i)?.Name ?? ''); for (const k of g.cards) k.push(items.view({ id: k[0], lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 })); g.all.forEach(b => { const s = cards.art(c, b[0]); b.push(s ? +tree.list.get(s.skill).IconNumber : items.icons.get(b.slice(0, 3).join()) ?? 0); }); send24(p, { ...g, turn: [cards.form(284, 1), cards.form(285, 1)] }); } return dealt(p); } if (p.trade) return tell(p, 'Termine a troca primeiro.');
    const gain = (i, q) => { for (const it of bag.gain(i, q)) toss(p.zone, p.x, p.y, { it }, c); }, e = d.k === 'dmove' ? cards.move(c, n('a'), n('b')) : d.k === 'dup' ? cards.raise(c, n('at'), n('lv'), bag) : d.k === 'dcut' ? cards.cut(c, n('at'), n('n'), { gain }) : d.k === 'dturn' ? cards.turn(c, n('at'), n('to'), bag) : 'Pedido inválido.'; if (e) { tell(p, e); return dealt(p); }
    accounts.save(); buffs.settle(p); p.hp = Math.min(p.hp, tops(p).life); vital(p); book(p); purse(p); dealt(p);
  }
  function social(p, d) {
    if (d.k === 'deck' || d.k === 'dmove' || d.k === 'dup' || d.k === 'dcut' || d.k === 'dturn') return lay(p, d);
    if (d.k === 'tree' || d.k === 'learn' || d.k === 'side' || d.k === 'spread' || d.k === 'stat') return grow(p, d);
    const t = Number.isInteger(d.id) ? players.get(d.id) : null, who = t && t !== p && !t.travel && near(p, t) ? t : null, name = typeof d.name === 'string' ? d.name : '', i = Number.isInteger(d.i) ? d.i : -1;
    if (mining.busy(p) && /^(trade|stall|art|mix|box|forge|duel|cash|bot|satchel)/.test(d.k)) return tell(p, 'Termine a mineração primeiro.'); if (d.k === 'bot' && d.op === 'start' && mining.pick(p)) return tell(p, 'O MU Helper não funciona com a Pandora Pick equipada.'); // textos 3825, 4018 e 4019
    if (/^cash/.test(d.k)) return cash.ask(p, d); if (d.k === 'hunt') return hunting.ask(p, d); if (bank.message(p, d) || rebuy.message(p, d) || plus.message(p, d) || minis.message(p, d) || ladder.message(p, d)) return;
    if (d.k === 'answer') return reply(p, d.ok === true); if (d.k === 'leave') return party.kick(p, i); if (d.k === 'lead') return party.lead(p, i); if (d.k === 'guild') return guilds.show(p);
    if (d.k === 'guildout' || d.k === 'guildfire') return void sure(p, String(d.pass ?? '')).then(ok => ok && (d.k === 'guildout' ? guilds.leave(p) : guilds.fire(p, name))).catch(console.error);
    if (d.k === 'guildrank') return guilds.promote(p, name, d.rank); if (d.k === 'questbye') { p.quest = null; return; } if (p.dead) return; if (d.k === 'kanturu') return raids.ask(p, d); if (d.k === 'card') return evo.choose(p, i); if (d.k === 'altar') return wolf.swear(p, i); if (d.k === 'castle' && acheron.ask(p, d)) return; if (d.k === 'castle' || d.k === 'gatekeeper') return siege.ask(p, d); if (d.k === 'temple') return void p.zone.event?.spell?.(p, d.s); if (d.k === 'tail') return tail.start(p, d.id); if (d.k === 'raven') return fly(p, d.mode, d.id); if (d.k === 'quest') return quests.answer(p, i); if (d.k === 'pass') return quests.go(p); if (d.k === 'mq') return missions.ask(p, d); if (d.k === 'bot') return helper.ask(p, d);
    if (d.k === 'guildnew') { if (![...p.zone.mobs.list].some(m => m.type - 256 === KEEPER && close(p, m))) return tell(p, 'Fale com o mestre das guildas.'); return guilds.create(p, name, d.mark, d.final === true); }
    if (/^(friends|f(add|ans|del|talk|veto)|m(ail|ailmore|ailsend|read|del)|whisper)$/.test(d.k)) return d.k === 'whisper' && [...players.values()].some(o => o.name.toLowerCase() === name.toLowerCase() && stranger(p, o)) ? tell(p, 'Em um mapa de batalha só se fala com quem é do mesmo Gens.') : friends.ask(p, d); if (/^(stall|shops|swares|case|cget|s(add|edit|back|open|shut|view|buy))$/.test(d.k)) return market.ask(p, d); if (d.k === 'trade') return storage.invite(p, who); if (/^t(in|out|zen|ok|bye)$/.test(d.k)) return storage.trade(p, d); if (/^v(in|out|move|tab|zen|open|pin|bye)$/.test(d.k)) return storage.vault(p, d);
    if (d.k === 'fix') { const own = !(p.shop && storage.smith(p.shop.type - 256) && close(p, p.shop)), n = p.trade ? 'Termine a troca primeiro.' : upkeep.repair(p.char, Number.isInteger(d.at) ? d.at : 255, own); if (typeof n === 'string') return tell(p, n); tally(p, PASSE.repair, n); accounts.save(); tell(p, n > 1 ? `${n} itens consertados.` : 'Item consertado.'); return purse(p); }
    if ((d.k === 'mix' || d.k === 'box' || d.k === 'forge') && p.trade) return tell(p, 'Termine a troca primeiro.'); if (d.k === 'mix' || d.k === 'box') return chaos.ask(p, d); if (d.k === 'odds') return chaos.foretell(p, d); if (d.k === 'forge') return forge.ask(p, d); if (d.k === 'ruudbuy') return ruud.buy(p, d.key); if (d.k === 'ruudbye') return ruud.close(p); if (d.k === 'mu') return herd(p, d); if (d.k === 'tame') return p.trade || p.vault || p.stall ? tell(p, 'Termine a troca ou feche o baú e a loja primeiro.') : trainer.ask(p, d); if (d.k === 'meld') return p.trade ? tell(p, 'Termine a troca primeiro.') : altar.ask(p, d); if (d.k === 'core') { if (p.trade || p.vault || p.stall) return tell(p, 'Não se mexe no núcleo durante troca, loja ou com o baú aberto.'); const why = Number.isInteger(d.at) ? cores.pull(p, d.at) : 'Pedido inválido.'; if (why) return tell(p, why); accounts.save(); purse(p); return tell(p, 'Núcleo tirado da asa.'); } if (d.k === 'errtel') { if (p.trade || p.vault) return tell(p, 'Não se faz isso durante a troca ou com o baú aberto.'); if (d.view) return send24(p, { k: 'penta', at: d.at, rows: element.chart(p.char, d.at) }); if (d.odds) return altar.odds(p, d.at, d.slot); const why = altar.remove(p, d.at, d.slot, d.bless === true); return why ? tell(p, why) : undefined; } if (d.k === 'party') return party.invite(p, who); if (d.k === 'duel') return pvp.challenge(p, who); if (d.k === 'join') return guilds.join(p, who); if (d.k === 'union') return unions.ally(p, who); if (d.k === 'rival') return unions.rivalry(p, who); if (d.k === 'truce') return unions.truce(p, who ?? undefined); if (d.k === 'unionout') return unions.part(p); if (d.k === 'unionfire') return unions.expel(p, name); if (d.k === 'war') return unions.declare(p, name);
    if (resets.message(p, d) || lab.message(p, d) || events.tormented.message(p, d) || events.cups.message(p, d) || satchel.message(p, d) || souls.message(p, d) || moss.message(p, d) || artifacts.message(p, d) || mining.message(p, d) || season.message(p, d)) return; if (d.k === 'gens') return gens.show(p, { open: true }); if (d.k === 'gensjoin' || d.k === 'gensout' || d.k === 'gensprize') { const m = p.zone.mobs.list.find(m => STEWARDS[m.type - 256] && close(p, m)); if (!m) return tell(p, 'Fale com a administração do Gens.'); return d.k === 'gensjoin' ? gens.join(p, STEWARDS[m.type - 256]) : d.k === 'gensout' ? gens.leave(p, m.type - 256) : gens.claim(p); }
  }
  // Conversa: ~ ou ] fala com o grupo, @ com a guilda e @> escreve o aviso da guilda, como em protocol.cpp:1891.
  const marriage = loadMarriage(dataDir, { items, players, chars: () => Object.values(accounts.data).flatMap(a => a.chars), tell, all: t => everyone(t), send: send24, near, purse, save: () => accounts.save(), total, pk: p => pvp.pk(p).level, battle: n => gens.battle(n), closed: q => !!bosses.home({ map: q.zone.n, x: q.x, y: q.y }),
    toss: (p, it) => toss(p.zone, p.x, p.y, { it }, p.char), enter: (p, n) => maps.refuse(p.char, { map: n, level: 0 }, winged(p)), busy: p => p.trade || p.vault || p.shop || p.box || p.stall || p.duel || p.pitch || p.quest || mining.busy(p), travel });
  const stranger = (p, o) => gens.battle(p.zone.n) && gens.side(p.char) !== gens.side(o.char); // no mapa de batalha não se ouve o outro Gens
  function chatter(p, t) {
    if (marriage.say(p, t) || huntpoint.say(p, t)) return true; if (t === '/offlevel') { offline.start(p); return true; } { const m = /^\/registro(?:\s+(\S+))?$/.exec(t); if (m) { hunting.ask(p, { op: 'open', name: m[1] ?? '' }); return true; } } // NOSSO: no cliente é uma opção sobre a pessoa
    if (t === '/pkclear') { const why = pvp.pardon(p); if (why) tell(p, why); else { tell(p, 'Sua situação foi limpa.'); purse(p); } return true; }
    if (/^[~\]]/.test(t)) { if (!p.party) tell(p, 'Você não está em um grupo.'); else if (t.length > 1) hear(p.party.list, p, 'party', t.slice(1)); return true; }
    const war = /^\/(war|battlesoccer)\s+(\S+)$/i.exec(t); if (war) { unions.declare(p, war[2], war[1].toLowerCase() === 'war' ? 0 : 1); return true; }
    if (resets.say(p, t) || commands.run(p, t)) return true; const guess = /^\/scramble(?:\s+(.*))?$/i.exec(t); if (guess) { scramble.answer(p, guess[1] ?? ''); return true; }
    if (site.trial && /^\/soc(start|stop)$/.test(t)) { if (!soccer.go(t === '/socstart')) tell(p, 'Não há partida de Battle Soccer.'); return true; } // no original é da equipe do jogo; aqui, só na PoC
    if (t[0] === '$') { const s = gens.side(p.char); if (!s) tell(p, 'Você não faz parte de um Gens.'); else if (t.length > 1) hear([...players.values()].filter(o => gens.side(o.char) === s), p, 'gens', t.slice(1)); return true; }
    if (t[0] !== '@') return false; const g = guilds.of(p); if (!g) tell(p, 'Você não está em uma guilda.'); else if (t[1] === '>') guilds.notice(p, t.slice(2).trim()); else if (t[1] === '@') { if (!g.union) tell(p, 'A sua guilda não está em uma aliança.'); else if (t.length > 2) hear(unions.online(g), p, 'union', t.slice(2)); } else if (t.length > 1) hear(guilds.online(g), p, 'guild', t.slice(1)); return true;
  }

  // ---- loja do jogo
  const boxes = loadBoxes(dataDir, { items, drops, tell, toss: (p, o) => toss(p.zone, p.x, p.y, o, p.char) }), souls = loadSouls(dataDir, path.join(path.dirname(accountsFile), 'almas.json'), { items, drops, tell, send: send24, purse, save: () => accounts.save(), room: c => boxes.room(c, 4, 4), monster: n => quests.monsters[n] ?? `Monstro ${n}`, map: n => maps.about(n).name }), moss = loadMoss(dataDir, clientData, { items, drops, tell, send: send24, purse, save: () => accounts.save(), near: close, room: c => boxes.room(c, 2, 4), everyone: t => { for (const o of players.values()) tell(o, t); } }), ruud = loadRuud(dataDir, { souls, items, drops, tell, send: send24, purse, save: () => accounts.save(), near: close });
  const bonus = loadBonus(dataDir, { site, tell, all: t => everyone(t) });
  const cash = loadCash(dataDir, { site, crest: p => mark(p), items, tree, buffs, players, tell, purse, show, vital, travel, send: send24, scroll: i => skills.scroll(i), season, lot: i => chaos.lottery.cards.has(i), lucky: i => lucky.ticket(i), box: (i, lv) => !!(boxes.floor({ id: i, lv }) || boxes.hand.has(`${i}+${lv}`)), save: () => accounts.save(), classes: rules.classes, war: n => gens.battle(n), lower: (p, k, v) => { combat.lower(p.char, k, v); vital(p); card(p, true); },
    owner: name => accounts.owner(name), online: a => [...players.values()].find(p => p.account === a), fare: (p, map) => maps.refuse(p.char, { map }, winged(p)),
    desk: path.join(path.dirname(accounts.file), 'creditos'), account: n => accounts.of(n),
    log: t => fs.appendFile(path.join(path.dirname(accounts.file), 'loja.log'), `${new Date().toISOString()} ${t}\n`, () => {}) });
  { const ride = steeds.sum, tips = items.tips, joined = new WeakMap(); items.tips = (it, c) => [...tips(it, c) ?? [], ...cash.tips(it), ...artifacts.tips(it), ...souls.tips(it)]; const paired = new WeakMap(), joint = (x, y) => { if (!y) return x; if (!x) return y; const m = paired.get(x); if (m?.y === y) return m.t; const t = { ...x }; for (const k in y) t[k] = (t[k] ?? 0) + y[k]; paired.set(x, { y, t }); return t; };
    steeds.sum = c => { const a = ride(c), b = joint(joint(joint(joint(cash.sum(c), artifacts.sum(c)), season.sum(c)), huntpoint.sum(c)), festive.sum(c)); if (!b) return a; if (!a) return b; const old = joined.get(b); if (old?.a === a) return old.t; const t = { ...a }; for (const k in b) t[k] = Array.isArray(b[k]) ? [...t[k] ?? [], ...b[k]] : typeof b[k] === 'number' ? (t[k] ?? 0) + b[k] : b[k]; joined.set(b, { a, t }); return t; }; }

  const festive = loadFestive(dataDir, { items, drops, live, tell, send: send24, room: (c, w, h) => boxes.room(c, w, h), ask, travel, spot, buffs, toss: (p, o) => toss(p.zone, p.x, p.y, o, p.char), purse, save: () => accounts.save(), refresh: (p, k) => { if (k) p[k] = Math.max(p[k], full(p)[k] ?? 0); redress(p); } });
  // ---- recordes e pontos de caça, banco de itens, recompra, treino offline e Helper Plus
  const buddy = n => Object.values(accounts.data).flatMap(a => a.chars).find(c => c.name.toLowerCase() === n.toLowerCase()), tier = p => vipOf(p.account)?.type ?? 0, occupied = p => !!(p.quit || p.trade || p.vault || p.shop || p.box || p.stall || p.duel || p.pitch || p.quest || p.mixing || mining.busy(p));
  const hunting = loadHunting(dataDir, { send: send24, tell, save: () => accounts.save(), total, find: buddy, label: n => maps.about(n).name, home: p => lab.home(p.zone.n) ? 115 : p.zone.n >= INSTANCE ? 121 : p.zone.n });
  const huntpoint = loadHuntPoint(dataDir, { tell, send: send24, all: t => everyone(t), players, vip: tier, guild: p => guilds.of(p), kin: (a, b) => unions.kin(a, b), travel: (p, to) => travel(p, to), busy: occupied, pk: p => pvp.pk(p), mark: p => mark(p), save: () => accounts.save(), free: (n, x, y) => !(maps.world(n).attr(x, y) & 0x1D), veil: (p, s) => buffs.give(p, 18, s), unveil: p => siege.reveal(p), wipe: (p, n) => buffs.drop(p, n), settle: p => { buffs.settle(p); const t = tops(p); p.hp = Math.min(p.hp, t.life); p.mp = Math.min(p.mp, t.mana); p.sd = Math.min(p.sd, t.sd); vital(p); } });
  const bank = loadBank(dataDir, { items, tell, send: send24, purse, save: () => accounts.save(), coins: a => cash.coins(a), busy: occupied });
  const minis = loadMinigames(dataDir, { live, items, pocket: tree.pocket, tell, send: send24, purse, save: () => accounts.save(), use: (p, at) => drink(p, at), box: it => boxes.floor(it), lose: (p, at) => lose(p, at, p.x, p.y), busy: p => p.trade || p.vault || p.shop || p.box || p.stall || p.duel || mining.busy(p), gremory: (p, t, its) => { if (!market.prize(p, t, its)) for (const it of its) toss(p.zone, p.x, p.y, { it }, p.char); } });
  const ladder = loadLadder(path.join(path.dirname(accountsFile), 'ranking.json'), { classes: rules.classes, combat, items, isBag, tell, send: send24, save: () => accounts.save(), chars: () => Object.values(accounts.data).flatMap(a => a.chars), level: total, evo: evoOf, guild: p => guilds.of(p)?.name, place: c => maps.about(c.map ?? 0).name, refresh: p => { book(p); purse(p); card(p, true); }, settle: p => { buffs.settle(p); vital(p); book(p); purse(p); card(p, true); }, busy: p => p.trade || p.vault || p.shop || p.box || p.stall || p.pitch || mining.busy(p) });
  // Os próximos eventos, para /eventinfo: só os ligados. Dragão Vermelho e Mago Branco usam o horário de cada um; no original os três repetiam o da Invasão Dourada (LimitedUseCommand.cpp).
  const soon = now => { const r = raids.when(now), b = bosses.when(now), v = invasions.when(), l = [['bc', 'Blood Castle', events.next(1, now)], ['cc', 'Chaos Castle', events.next(0, now)], ['ds', 'Devil Square', events.next(2, now)], ['ouro', 'Invasão Dourada', events.gold()], ['', 'God of Darkness', b.trevas], ['', 'Lord of Ferea', b.ferea], ['medusa', 'Medusa', r.medusa], ['', 'Selupan', r.selupan], ['', 'Nix', b.nix], ['it', 'Illusion Temple', events.next(4, now)], ['dg', 'Doppelganger', events.next(3, now)], ['', 'Kanturu', r.kanturu], ['dragao', 'Dragão Vermelho', v.dragao], ['mago', 'Mago Branco', v.mago]]; return l.filter(([k, , at]) => (!k || live(k)) && at !== null && at !== Infinity).map(([, n, at]) => [n, at]); };
  // Reset: resets.mjs. calm: o minuto sem ser atacado; reborn: portão inicial da classe, com vida cheia.
  const resets = loadResets(dataDir, { live, items, tell, site, earned: (c, l) => quests.earned(c, l), send: send24, save: () => accounts.save(), purse, grant: (a, k, n) => cash.grant(a, k, n), prize: (p, t, its) => market.prize(p, t, its), bag: (f, p) => drops.bag(f, p.char, p.zone.n), toss: (p, it) => toss(p.zone, p.x, p.y, { it }, p.char),
    busy: p => p.trade || p.vault || p.shop || p.box || p.stall || p.duel || p.pitch || p.quest || mining.busy(p), barred: p => !!p.zone.event || gens.battle(p.zone.n) || !!raids.home(p.zone.n) || !!bosses.home({ map: p.zone.n, x: p.x, y: p.y }) || !!lab.home(p.zone.n), calm: (p, now) => now - (p.struck ?? 0) >= 60000, alone: p => party.leave(p), wipe: p => buffs.clear(p),
    base: n => rules.classes[n], growth: n => tree.gift[n], gens: (p, n) => gens.add(p, n), reborn: p => { Object.assign(p, full(p)); show(p); book(p); purse(p); vital(p); travel(p, maps.birth(p.char.cls)); } });
  const commands = loadCommands(dataDir, { live, items, tell, save: () => accounts.save(), purse, level: total, vip: vipOf, coins: a => cash.coins(a), grant: (a, k, n) => cash.grant(a, k, n), prize: (p, t, its) => market.prize(p, t, its), light: (p, i, s) => cash.light(p, i, s), events: soon });
  // O saco é do tipo 2: item vai para o baú de Gremory (recompensa 17) e zen cai no chão, aos pés de quem acertou (Bag.cpp:769). Os avisos são do tipo 0: no centro da tela.
  const scramble = loadScramble(dataDir, { live, all: t => { for (const o of players.values()) send24(o, { k: 'info', text: t }); }, tell, chat: (p, t, color) => { for (const o of players.values()) send24(o, { k: 'post', tag: 'Scramble Words', name: p.name, text: t, color }); }, award: (p, file) => { for (const o of drops.bag(file, p.char, p.zone.n)) if (!o.it || !market.prize(p, 17, [o.it])) toss(p.zone, p.x, p.y, o, p.char); accounts.save(); } });
  const rebuy = loadRebuy(dataDir, { items, tell, send: send24, purse, save: () => accounts.save(), pentagram: i => !!items.base({ id: i, lv: 0 })?.pent, muun: i => i >> 9 === 16 });
  // Vender passa pela recompra: o item de valor fica 24 horas guardado.
  const sell = (p, at) => { const it = p.char.items[at], price = it && items.view(it).sell, why = items.sell(p.char, at); if (!why) rebuy.sold(p.char, it, price); return why; };
  const plus = loadHelperPlus(dataDir, { tell, send: send24, save: () => accounts.save(), purse, helper, players, march, busy: occupied, vip: tier, boss: p => !!bosses.home({ map: p.zone.n, x: p.x, y: p.y }), warp: (p, n) => travel(p, spot(n)), can: (p, n) => { const t = maps.gates.get(n); return !t || !maps.has(t.map) ? 'Este campo de caça não existe.' : pvp.stuck(p) ? 'Quem está fora da lei não pode viajar por aqui.' : maps.refuse(p.char, t, winged(p)); },
    fits: (p, a) => { const w = maps.warps.get(a.warp); return !w ? 'Este campo de caça não existe.' : total(p.char) < w.min ? `Este campo pede nível ${w.min}.` : ''; }, invite: (p, o) => party.invite(p, o), join: (o, p) => { const s = findNear(p.zone.world, p.x, p.y, p.x, p.y, 2)?.at(-1) ?? p; travel(o, { zone: p.zone, map: p.zone.n, x: s.x ?? p.x, y: s.y ?? p.y, dir: 1 }); } });
  const offline = loadOffline(dataDir, { tell, helper, purse, save: () => accounts.save(), vip: p => tier(p) > 0, hop, depart: p => depart(p), plus: p => !!p.plus, known: (p, n) => skills.known(p.char).includes(n), hostile: p => Date.now() - (p.struck ?? 0) });

  // Tira a pessoa do mundo: a página fechou, ou o treino offline acabou.
  function depart(p) {
    if (!players.has(p.id)) return; const { char } = p; clearTimeout(p.timer); clearTimeout(p.cool); p.left = true; if (p.hunting) huntpoint.leave(p, 'end'); hunting.stop(p); plus.leave(p); mining.settle(p); marriage.leave(p); storage.leave(p); events.tormented.gone(p); events.cups.gone(p); if (p.zone.event) { const r = p.zone.event; events.leave(p); r.away?.(p, null); } if (p.asked) reply(p, false); if (p.waiting) { const o = p.waiting; o.asked = null; p.waiting = null; send24(o, { k: 'asked' }); } if (p.duel) pvp.finish(p.duel, p); unions.left(p); party.leave(p); char.hp = p.dead ? 0 : p.hp; char.mp = p.mp; char.shield = p.sd; players.delete(p.id); friends.leave(p); market.shut(p, false); char.map = p.zone.n; char.x = p.x; char.y = p.y; accounts.save(); for (const o of players.values()) if (o.seen.delete(p.id)) o.ws.send(msg(4, p.id)); const g = guilds.of(p); if (g) guilds.refresh(g);
  }
  // Saída pelo menu do Esc (CGClientCloseMsg e gObjCloseSet): 0 sai do jogo, 1 volta aos personagens, 2 aos servidores. Leva 6 segundos (CloseGameDelayTime) e é recusada com uma janela aberta ou até um minuto depois de um ataque de outra pessoa.
  const LEAVE = 6;
  function quit(p, n) {
    if (![0, 1, 2].includes(n) || p.quit || p.offline || !players.has(p.id)) return; if (Date.now() - (p.struck ?? 0) < 60000) return tell(p, 'Espere um minuto sem ser atacado por outra pessoa para sair.'); if (occupied(p)) return tell(p, 'Feche antes a loja, o baú, a troca ou a janela que está aberta.');
    let left = LEAVE; const step = () => { if (!players.has(p.id)) return clearInterval(p.quit); if (left) return tell(p, `${['Saindo do jogo', 'Voltando aos personagens', 'Voltando aos servidores'][n]} em ${left--} segundo${left ? 's' : ''}.`); clearInterval(p.quit); const { ws } = p; depart(p); ws.close(4000 + n, 'saiu pelo menu'); }; p.quit = setInterval(step, 1000); step();
  }
  // Quem entra de novo recolhe o próprio personagem que ficou treinando.
  const recall = a => { for (const p of players.values()) if (p.account === a && p.offline && p.ws.readyState !== 1) depart(p); };

  let peak = 0; const vendors = loadVendors(dataDir, site, items, starter, quests); items.breed = it => steeds.guardOf(it.id) && !it.gua ? steeds.endow({ ...it }) : it; // Guardião comprado sorteia as opções, como o criado no treinador
  // Loja mudada no painel: quem está com ela aberta fecha, para não comprar outra coisa no lugar.
  const restock = npc => { for (const p of players.values()) if (p.shop?.type - 256 === npc) { p.shop = null; p.ws.send(text(12, p.id, 'null')); tell(p, 'A loja mudou. Fale com o vendedor de novo.'); } };
  const editor = loadEditor({ starter, accounts, players, items, combat, skills, quests, vendors, muuns, element, next: hud.exp, classes: rules.classes, spaces: a => spaces(a), chest: a => storage.chest({ account: a }), prune, used: (c, n) => tree.used(c, n).length, town: () => maps.town(0), where: n => maps.about(n).name, travel, busy: occupied, redress, purse, resets: () => resets });
  const lobby = { editor, starter, vendors, restock, serve, npc: n => zones.get(0).mobs.nameOf(n), classes: rules.classes, prune, used: (c, n) => tree.used(c, n).length, switches, switched: k => { if (k === 'natal') hail(live(k)); if (k === 'reset') for (const p of players.values()) resets.show(p); if (k === 'minigames') for (const p of players.values()) minis.enter(p); }, scramble: () => scramble, resets: () => resets, bonus, accounts, players, site, cash, events, invasions, zones, maps, items, tell, all: t => everyone(t), peak: () => peak, dir: path.dirname(accountsFile), kick: a => { for (const [k, s] of sessions) if (s.account === a) sessions.delete(k); keep(); for (const [k, t] of tickets) if (t.account === a) tickets.delete(k); recall(a); for (const p of players.values()) if (p.account === a) p.ws.close(1008, 'desconectado'); } };
  const admin = adminPort === null ? null : openAdmin(lobby, adminPort);
  wss.on('connection', (ws, req) => {
    // O bilhete vale uma vez, por 30 segundos, e já diz a conta e o personagem.
    const key = new URL(req.url, 'http://x').searchParams.get('ticket'), t = tickets.get(key); tickets.delete(key);
    if (!t || t.until < Date.now() || !t.account.chars.includes(t.char) || accounts.banned(t.account) || site.set.closed || [...players.values()].some(p => p.account === t.account)) return ws.close(1008, 'bilhete invalido');
    const { account, char } = t;
    // Volta para onde saiu.
    const { map, x, y } = whereabouts(char);
    const p = { id: nextId++, ws, account, char, name: char.name, type: typeOf(char), dir: 1, seen: new Set(), zone: zone(map), travel: false, gate: maps.at(map, x, y)?.index ?? 0, x, y, path: [], timer: null, cool: null, prey: null, aim: -1, ready: 0, fought: Date.now(), hp: char.hp > 0 ? Math.min(char.hp, tree.top(char).life) : tree.top(char).life, mp: 0, sd: 0, ag: 0, buffs: {}, wait: {}, sum: {}, hold: 0, slow: 0, beat: 0, worn: 0, trade: null, vault: null, spell: null, fill: {}, drank: {}, dead: false, left: false, shop: null, goal: null, budget: MSGS_PER_SECOND, at: Date.now() };
    const top = hud.tops(char); p.mp = char.hp === 0 ? top.mana : Math.min(char.mp ?? top.mana, top.mana); p.sd = char.hp === 0 ? top.sd : Math.min(char.shield ?? top.sd, top.sd);
    p.ag = energy(p).ag; ws.send(msg(1, p.id));
    p.since = Date.now(); players.set(p.id, p); peak = Math.max(peak, players.size); arrived(p); cash.expire(p); cash.wake(p); cash.greet(p); festive.enter(p); bonus.greet(p); mining.greet(p); season.enter(p); resets.show(p); minis.enter(p); if (resume.delete(char.name)) setTimeout(() => { if (players.has(p.id) && !p.dead && !p.travel) helper.start(p); }, 3000).unref(); guilds.enter(p); unions.enter(p); soccer.enter(p); gens.show(p); friends.enter(p); missions.enter(p); if (market.hold(char).l.length) tell(p, `Há ${market.hold(char).l.length} item(ns) no seu baú de Gremory.`);

    ws.on('message', (d, binary) => {
      const now = Date.now(); p.budget = Math.min(MSGS_PER_SECOND, p.budget + (now - p.at) / 1000 * MSGS_PER_SECOND); p.at = now;
      if (--p.budget < 0) return ws.close(1008, 'excesso de mensagens');
      if (binary && d[0] === 2 && d.length === 9) { const r = Buffer.from(d); r[0] = 5; return ws.send(r); }
      if (binary && d[0] === 3 && d.length > 1) { // fala: chega a quem enxerga o personagem
        const t = d.toString('utf8', 1).replace(/[\u0000-\u001f\u007f\ufffd]/g, '').trim(); if ([...t].length > MAX_CHAT) return ws.close(1003, 'mensagem invalida');
        if (!site.trial && /^\/(teste|evento|castelo)\b/.test(t)) return tell(p, 'Comando desconhecido.'); // comandos de teste não existem no servidor publicado
        // Só na PoC: /teste 13, /teste 15 exc ou /teste 15 set mudam o que está vestido, para ver os brilhos.
        const trial = /^\/teste (\d{1,2})(?: (exc|set))?$/.exec(t); if (trial && +trial[1] <= 15) { items.polish(char, +trial[1], trial[2]); accounts.save(); purse(p); show(p); return tell(p, `Teste: tudo que você veste agora é +${+trial[1]}${{ exc: ' excelente', set: ' de conjunto' }[trial[2]] ?? ''}.`); }
        // Só na PoC: /evento bc 20 marca o próximo começo para daqui a 20 segundos e entrega um ingresso. ig entra na hora; ouro chama a Invasão Dourada.
        const grow = /^\/teste nivel (\d{1,4})$/.exec(t); if (grow) return drill(p, Math.min(1800, +grow[1])); if (t === '/teste missao') return supply(p); if (t === '/teste cartas') return trial(p); if (t === '/teste minigames') { for (let i = 0; i < 8; i++) items.put(char, { id: DECK, lv: 0, skill: 0, luck: 0, opt: 0, dur: 1 }); items.put(char, { id: SPECIAL, lv: 0, skill: 0, luck: 0, opt: 0, dur: 9 }); accounts.save(); minis.sync(p); return tell(p, 'Teste: 8 baralhos e 9 cartas especiais no inventário de evento.'); } if (t === '/teste evoluir') return quests.promote(p) ? undefined : tell(p, 'Teste: não há outra evolução para esta classe.');
        if (t === '/teste chaos') return bench(p); if (t === '/teste pentagrama') return relics(p); const beasts = /^\/teste (montarias|guardioes|ajudantes|treinador|muun)$/.exec(t); if (beasts) return stableTrial(p, beasts[1]); const party = /^\/evento (tormented|labirinto|bc|ds|cc|dg|it|ig|ouro|dragao|rei|mago|ferea|nix|trevas|chefes|kalima|crywolf|crywolf seguinte|balgass|acheron|arca|arca seguinte|torneio|survival|palavras)(?: (\d{1,3}))?$/.exec(t); if (party) return rehearse(p, party[1], +(party[2] ?? 20));
        const keep = /^\/castelo (dona|inscricao|marcas|cerco|fim)(?: (\d{1,5}))?$/.exec(t); if (keep) return tell(p, siege.rehearse(p, keep[1], +(keep[2] ?? 1800))); // só na PoC: etapas do cerco na hora
        if (chatter(p, t)) return; if (t) for (const o of players.values()) if (o.seen.has(p.id) && !stranger(p, o)) o.ws.send(text(7, p.id, t)); return;
      }
      if (binary && d[0] === 18 && d.length === 1) { if (p.travel) { arrived(p); vital(p); } return; } // a página carregou o mapa novo
      if (binary && d[0] === 21 && d.length > 2) { let o; try { o = JSON.parse(d.toString('utf8', 1)); } catch { o = null; } if (!o || typeof o !== 'object') return ws.close(1003, 'mensagem invalida'); if (o.k === 'quit') return quit(p, o.n); return p.travel ? undefined : social(p, o); }
      if (binary) tail.acted(p, d[0]);
      if (binary && p.travel && d[0] !== 13 && d[0] !== 15 && d[0] !== 16) return; // no meio da viagem não se faz nada
      if (binary && d[0] === 19 && d.length === 3) { if (!p.dead) ride(p, d.readUInt16LE(1)); return; } // janela de mover
      if (binary && d[0] === 20 && d.length === 2) { if (d[1] === 255) return send24(p, { k: 'list', l: events.info(p) }); const why = p.duel ? 'Não durante um duelo.' : p.pitch ? 'Não durante o Battle Soccer.' : pvp.pk(p).level >= 4 && d[1] < 3 ? 'Quem está fora da lei não entra neste evento.' : events.enter(p, d[1]); return why ? tell(p, why) : undefined; } // janela de eventos: 255 pede os dados, outro número entra
      if (binary && p.dead && ((d[0] === 1 && d.length === 3) || (d[0] >= 4 && d[0] <= 12) || d[0] === 14 || d[0] === 17)) return; // morto só conversa
      if (binary && (p.trade && ([5, 6, 7, 10, 11, 12, 19, 20].includes(d[0]) || d[0] === 4 && (storage.offered(p, d[1]) || storage.offered(p, d[2]))) || p.vault && d[0] === 12)) { tell(p, 'Não se faz isso durante a troca ou com o baú aberto.'); return purse(p); }
      if (binary && mining.digging(p) && [1, 4, 5, 6, 7, 9, 10, 11, 12, 14, 19, 20].includes(d[0])) { if (d[0] === 1) ws.send(Buffer.from([6, 1])); if (d[0] === 4) purse(p); return; } // no meio de um golpe da picareta
      if (binary && (d[0] === 9 || d[0] === 14) && mining.pick(p)) return tell(p, 'Não se ataca com a Pandora Pick equipada.'); // texto 3815
      if (binary && d[0] === 9 && d.length === 5) { const m = p.zone.mobs.list.find(m => m.id === d.readUInt32LE(1)); if ((m?.foe || m?.ball) && !m.dead && near(p, m)) { p.goal = null; p.prey = m; p.spell = null; p.aim = -1; if (!p.timer) hunt(p); return; } const t = players.get(d.readUInt32LE(1)); if (t && !t.dead && near(p, t)) { const why = pvp.refuse(p, t) || huntpoint.duel(p, t); if (why) return tell(p, why); Object.assign(p, { goal: null, prey: t, spell: null, aim: -1 }); if (!p.timer) hunt(p); } return; } // ataca
      if (binary && d[0] === 4 && d.length === 3) { // muda um item de casa: quem decide é o servidor
        const [, from, to] = d, gem = mining.mend(p, from, to) ?? slip(p, from, to) ?? forge.rub(p, from, to) ?? chaos.polish(p, from, to); if (gem !== null) { if (gem) tell(p, gem); else { accounts.save(); if (to < 8) show(p); } return purse(p); } // joia em cima do item, ou pilha com pilha
        const back = p.trade ? -1 : items.trade(char, from, to); if (back >= 0) { ws.send(msg(10, p.id, [2, from, to, back])); accounts.save(); purse(p); if ([from, to, back].some(k => !isBag(k))) redress(p); return; } // trocou com o item da casa
        const why = items.move(char, from, to); ws.send(msg(10, p.id, [why ? 1 : 0, from, to])); if (!why) accounts.save();
        if (!why && !(isBag(from) && isBag(to))) redress(p); return;
      }
      if (binary && d[0] === 5 && d.length === 5) { const n = p.zone.mobs.list.find(m => m.id === d.readUInt32LE(1)); if (n && isNpc(n.type - 256) && near(p, n)) approach(p, n); return; }
      if (binary && ((d[0] === 6 && d.length === 3) || (d[0] === 7 && d.length === 2))) { // compra: aba e casa; venda: casa da mochila
        const why = !p.shop || !close(p, p.shop) ? 'Fale com o vendedor primeiro.' : d[0] === 6 ? vendors.refuse(char, p.shop.type - 256, d[1], d[2]) || items.buy(char, p.shop.type - 256, d[1], d[2], v => siege.levy(p, 'shop', v), siege.collect) : p.rebuying ? 'Feche a lista de recompra antes de vender.' : sell(p, d[1]); if (why) tell(p, why); else accounts.save(); return purse(p);
      }
      if (binary && d[0] === 10 && d.length === 5) { const l = loots.get(d.readUInt32LE(1)); if (l && near(p, l)) approach(p, l); return; } // pega do chão
      if (binary && d[0] === 11 && d.length === 4) { const why = lose(p, d[1], d[2], d[3]); if (why) tell(p, why); else accounts.save(); return purse(p); } // larga: casa e lugar no mapa
      if (binary && d[0] === 12 && d.length === 2) return drink(p, d[1]);
      if (binary && d[0] === 13 && d.length === 5 && d[1] < 4) { char.keys ??= []; for (let i = 0; i < 4; i++) char.keys[i] ??= null; char.keys[d[1]] = [d.readUInt16LE(2), d[4]]; return accounts.save(); } // atalho de item: posição, item e nível
      if (binary && d[0] === 14 && d.length === 9) return want(p, d.readUInt16LE(1), d.readUInt32LE(3), d[7], d[8]); // magia, alvo e casa
      if (binary && d[0] === 15 && d.length === 4 && d[1] < 10) { const n = d.readUInt16LE(2); if (n && !skills.known(char).includes(n) && !(isOrder(n) && perched(char).length)) return; char.spells ??= Array(10).fill(0); if (n) char.spells = char.spells.map(v => v === n ? 0 : v); char.spells[d[1]] = n; return accounts.save(); } // lugar da barra e magia; 0 esvazia
      if (binary && d[0] === 16 && d.length === 2) { p.card = d[1] ? ' ' : ''; return card(p); } // abre ou fecha a ficha
      if (binary && d[0] === 17 && d.length === 2) { const why = combat.raise(char, d[1]); if (why) tell(p, why); else { accounts.save(); vital(p); } return card(p, true); } // um ponto em um atributo
      if (binary && d[0] === 8 && d.length === 1) { p.shop = null; return; }
      if (!binary || d[0] !== 1 || d.length !== 3) return ws.close(1003, 'mensagem invalida');
      helper.strolled(p); if (!march(p, d[1], d[2])) return ws.send(Buffer.from([6, 1]));
    });
    ws.on('error', () => {});
    ws.on('close', () => { if (!offline.hold(p)) depart(p); });
  });
  return new Promise(ok => server.on('connection', k => { if (!site.near(k.remoteAddress)) k.destroy(); }).listen(port, site.bind, () => ok({ editor, starter, resets, vendors, site, born: host.born, vanish: host.vanish, festive, hail, tree, limits, tail, souls, moss, ladder, commands, mark, switches, scramble, soccer, minis, hunting, huntpoint, bank, rebuy, offline, plus, depart, sell, season, satchel, artifacts, mining, marriage, storage, cash, boxes, ruud, blessed, bonus, spells, siege, raids, bosses, wolf, acheron, lab, evo, chief, invasions, helper, redress: p => { show(p); book(p); }, muuns, talk, herd, hatch, follow, steeds, ravens, trainer, mount, learn, element, altar, mastery, soul, land, hud, tops, buffs, arts, show, able, hop, world: zone(0).world, friends, market, storage, upkeep, scrape, chaos, quests, drill, supply, events, party, pvp, guilds, gens, unions, vital, perish, wound, missions, zone, zones, maps, travel, purse, rovers, rove, items, skills, cast, combat, mobs: zone(0).mobs, drops, loots, toss: (...a) => toss(zone(0), ...a), players, accounts, rules, site, admin, port: server.address().port,
    // Desligar com gente dentro: todos saem com lugar e vida anotados antes de fechar o banco.
    stop: async () => { keep([...players.values()].filter(p => p.bot && !p.offline).map(p => p.name)); clearInterval(clock); ladder.flush(); server.close(); await admin?.close(); for (const p of players.values()) if (p.offline && p.ws.readyState !== 1) depart(p); else p.ws.close(1001, 'servidor desligando'); const end = Date.now() + 5000; while (players.size && Date.now() < end) { await new Promise(r => setTimeout(r, 50)); if (Date.now() > end - 3000) for (const p of players.values()) p.ws.terminate(); } wss.close(); accounts.close(); },
    close: () => { ladder.flush(); admin?.close(); accounts.close(); clearInterval(clock); for (const t of timers) clearTimeout(t); for (const p of players.values()) p.ws.terminate(); wss.close(); server.close(); } })));
}

if (process.argv[1] === fileURLToPath(import.meta.url)) {
  const s = await start({ off: OFF, env: process.env, adminPort: Number(process.env.ADMIN_PORT ?? 8091), port: Number(process.env.PORT ?? 8090), ...(process.env.POC_ACCOUNTS && { accountsFile: path.resolve(process.env.POC_ACCOUNTS) }) });
  const note = s.site.trial ? await ensureTestAccount(s.accounts) : null; if (note) console.log(`Conta de teste criada. A senha está em ${note}`);
  console.log(`Jogo em ${s.site.public ? s.site.origin : `http://localhost:${s.port}`}`); console.log(`Administração em http://localhost:${await s.admin.ready} (só neste computador)`); if (s.site.lan) console.log(`Na rede da casa: http://${s.site.lan}:${s.port}`); if (s.admin.note) console.log(`Senha da administração criada: está em ${s.admin.note}`);
  let leaving = false; for (const sig of ['SIGINT', 'SIGTERM']) process.on(sig, async () => { if (leaving) return; leaving = true; console.log('Desligando…'); await s.stop(); process.exit(0); });
}
