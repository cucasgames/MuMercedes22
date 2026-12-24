// Chaves dos eventos: com a chave desligada o horário passa e nada começa; ligada, começa. Relógio adiantado, sem navegador.
import assert from 'node:assert/strict'; import fs from 'node:fs'; import os from 'node:os'; import path from 'node:path'; import { start } from '../server/server.mjs';
const tmp = fs.mkdtempSync(path.join(os.tmpdir(), 'mu-chaves-')), s = await start({ port: 0, accountsFile: path.join(tmp, 'contas.json') }), MIN = 60000, flip = (k, on) => s.switches.set(k, on);
try {
  // Os horários de duas semanas, minuto a minuto, com e sem a chave.
  const day0 = new Date(); day0.setHours(0, 0, 0, 0); const run = (tick, days = 8, from = 1) => { for (let m = 0; m < days * 1440; m++) if (tick(+day0 + from * 864e5 + m * MIN)) return true; return false; };
  for (const [k, tick] of [
    ['crywolf', t => { s.wolf.tick(t); return s.wolf.C.state > 0; }],
    ['acheron', t => { s.acheron.tick(t); return s.acheron.A.state > 0; }],
    ['arca', t => { s.acheron.tick(t); return s.acheron.C.state > 1; }],
    ['rei', t => { s.invasions.tick(t); return s.invasions.plan().length > 0; }],
  ]) { if (k === 'arca') flip('acheron', false); const span = k === 'rei' ? 2 : 8, step = { crywolf: 1, acheron: 20, arca: 60, rei: 90 }[k]; if (k === 'rei') { flip('dragao', false); flip('mago', false); } flip(k, false); assert.equal(run(tick, span, step), false, k + ' desligado'); flip(k, true); assert.equal(run(tick, span, step + span), true, k + ' ligado'); }
  // Cerco: desligado fica encerrado; ligado volta à etapa do calendário; sem atacantes, acaba uma vez só.
  const V = s.siege, stages = V.conf.stages, base = +day0 + 200 * 864e5, at = n => V.S.begin + stages.find(x => x.n === n).at + 1000; V.S.begin = base; V.S.stage = 1; flip('cerco', false); V.tick(at(1)); assert.equal(V.S.stage, 8); V.tick(at(3)); assert.equal(V.S.stage, 8); flip('cerco', true); V.tick(at(3) + 5000); assert.equal(V.S.stage, 3); V.tick(at(6)); assert.equal(V.S.stage, 6); V.tick(at(7)); assert.equal(V.S.stage, 8); const book = path.join(tmp, 'castelo.json'); fs.rmSync(book); for (let i = 1; i < 20; i++) V.tick(at(7) + i * 1000); assert.ok(!fs.existsSync(book), 'o cerco sem atacantes não recomeça'); V.tick(V.S.begin + V.conf.days * 864e5 + 1000); assert.equal(V.S.stage, 1, 'nova semana');
  // Medusa, Loren Deep e as três batalhas com inscrição.
  { const far = +day0 + 40 * 864e5, hours = (tick, days) => { for (let m = 0; m < days * 1440; m++) if (tick(far + m * MIN)) return true; return false; }, R = s.raids, C = s.events.cups;
    for (const [k, tick, days] of [['medusa', t => { R.tick(t); return R.medusa.until > 0; }, 2], ['loren', t => { R.tick(t); return R.deep.on; }, 8], ['tormented', t => { s.events.tormented.tick(t); return !!s.events.tormented.cycle; }, 8], ['torneio', t => { C.dsf.tick(t); return !!C.dsf.cycle; }, 32], ['survival', t => { C.ccf.tick(t); return !!C.ccf.cycle; }, 32]]) { if (k === 'loren') flip('medusa', false); flip(k, false); assert.equal(hours(tick, days), false, k + ' desligado'); flip(k, true); assert.equal(hours(t => tick(t + days * 864e5), days), true, k + ' ligado'); } }
  console.log('chaves dos eventos ok');
} catch (e) { console.error(e); process.exitCode = 1; } finally { s.close(); fs.rmSync(tmp, { recursive: true, force: true }); process.exit(); }
