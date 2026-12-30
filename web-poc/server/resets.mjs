// Reset de personagem: ResetSystem.xml e CResetSystem (ResetSystem.cpp). Nasce desligado; a chave fica no painel da administração (NOSSO: no original é o Enable do arquivo).
// Volta ao nível 1 e guarda classe, magias e nível de mestre. O que acontece com os atributos se escolhe no painel, a pedido do dono em 30/12/2026:
//   pontos: os atributos e os pontos livres zeram e a pessoa recebe N x número do reset (100, 200, 300...), mais os pontos das missões. É o ResetStats=1 com MultiplyPointByReset=1 do original.
//   acumulativo: atributos e pontos livres ficam, e o reset não dá pontos.
// NOSSO: N vale para todos; o original sobe N por faixa e soma pontos de VIP e de marco, e aqui não, para o número do painel ser o que a pessoa recebe. Os outros prêmios são os do arquivo.
// O reset automático está desligado no arquivo e não existe aqui.
import fs from 'node:fs'; import path from 'node:path';
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], /^-?\d+$/.test(m[2]) ? +m[2] : m[2]])), today = now => { const d = new Date(now); return `${d.getFullYear()}-${d.getMonth() + 1}-${d.getDate()}`; };
const BODY = 12, SOURCE = 17, MOST = 2e9, BAGS = { 300: 'ResetSystem_Regular', 301: 'ResetSystem_Milestone' }; // BAG_EVENT de ItemBagScript.lua
// Mapas em que o original recusa (CheckRequirements). As salas de evento da versão web são recusadas à parte.
const CLOSED = new Set([9, 32, 30, 31, 34, 39, 92, 96, 97, 98, 99, 52, 53, 36, ...[11, 12, 13, 14, 15, 16, 17], ...[18, 19, 20, 21, 22, 23], ...[24, 25, 26, 27, 28, 29], ...[45, 46, 47, 48, 49, 50], ...[69, 70, 71, 72], ...[82, 83, 84, 85, 86, 87, 88, 89, 90]]);

export const MODES = ['pontos', 'acumulativo'], MOST_POINTS = 1000, START = { mode: 'pontos', points: 100 };
// Confere o que veio do painel. Devolve o texto do erro, ou a escolha limpa.
export function checkReset(b) { if (!MODES.includes(b.mode)) return 'Escolha se o reset é por pontos ou acumulativo.'; if (!Number.isInteger(b.points) || b.points < 1 || b.points > MOST_POINTS) return `Pontos por reset: de 1 a ${MOST_POINTS}.`; return { mode: b.mode, points: b.points }; }

// h: site, earned(c, nível): pontos ganhos em missões; live, items, tell, send, save, purse, grant(conta, moeda, valor), prize(p, tipo, itens), bag(arquivo, p), toss(p, item), busy(p), barred(p), alone(p), calm(p), base(classe), growth(classe), gens(p, n), reborn(p)
export function loadResets(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'ResetSystem.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), one = t => attrs(new RegExp(`<${t} [^>]*>`).exec(xml)[0]), all = (t, l) => [...new RegExp(`<${l}>([\\s\\S]*?)</${l}>`).exec(xml)[1].matchAll(new RegExp(`<${t} [^>]*>`, 'g'))].map(m => attrs(m[0]));
  const need = one('Requirements'), set = one('Settings'), daily = one('ResetSystem').MaxDailyResets, top = need.MaxInGameResets, ranges = all('Range', 'DynamicResetRangeList').map(r => ({ ...r, MaxReset: r.MaxReset === 'MAX' ? need.MaxWebResets : r.MaxReset, MaxCost: r.MaxCost === 'MAX' ? 2e8 : r.MaxCost })), rewards = new Map(all('Reward', 'RegResetsRewardList').map(r => [r.Id, r])), marks = new Map(all('Reward', 'MilestonesRewardList').map(r => [r.Id, r]));
  // Só as opções que o arquivo do servidor usa foram feitas; outra configuração tem de parar aqui, e não fazer algo diferente em silêncio.
  if (need.MinLevelMode !== 0 || set.ResetMasterLevel || set.StayOnPosition || set.MoveToCharSelectWindow || set.MaxResetPoints || set.LevelAfterReset !== 1 || !set.RemoveEquipment || ranges.some(r => r.CoinType !== 0) || [...rewards.values()].some(r => !BAGS[r.ItemBagID] || r.MultiplyPointByReset !== 1)) throw new Error('ResetSystem.xml: configuração ainda não atendida');
  const conf = () => h.site.set.reset ?? START;
  const range = n => ranges.find(r => n >= r.MinReset && n <= r.MaxReset), count = c => c.resets ?? 0, cost = c => { const r = range(count(c)); return r ? Math.min(r.MaxCost, r.Cost * (r.MultiplyCostPerResets ? count(c) + 1 : 1)) : 0; }, done = (c, now) => c.resetDay?.[0] === today(now) ? c.resetDay[1] : 0;
  // O prêmio sai da faixa do reset recém-feito; o marco, só quando ele fecha a faixa.
  function gift(p, n) { const r = range(n), a = r && rewards.get(r.RewardSetID); if (!a) return null; const b = n === r.MaxReset ? marks.get(r.MilestoneID) : null, sum = k => (a[k] ?? 0) + (b?.[k] ?? 0); return { points: conf().mode === 'pontos' ? conf().points * n : 0, zen: sum('Zen'), ruud: sum('Ruud'), wcoin: sum('WCoin'), goblin: sum('GP'), gens: sum('ContributePoints'), bags: [a, b].filter(r => BAGS[r?.ItemBagID]).map(r => BAGS[r.ItemBagID]) }; }

  // Por que não dá para resetar agora, na ordem do original.
  function refuse(p, now = Date.now()) {
    const c = p.char; if (!h.live('reset')) return 'O reset está desligado no momento.'; if (p.dead || p.travel) return 'Agora não.'; if (h.busy(p)) return 'Termine a troca ou feche a loja, o baú e as outras janelas antes de resetar.'; if (!h.calm(p, now)) return 'Espere um minuto sem ser atacado por outra pessoa.';
    if (c.level < need.MinLevel) return `Para resetar é preciso estar no nível ${need.MinLevel}.`; if (count(c) >= top) return `Você já fez o máximo de ${top} resets.`; if (c.zen < cost(c)) return `O reset custa ${cost(c).toLocaleString('pt-BR')} de zen, e você não tem o bastante.`;
    if (CLOSED.has(p.zone.n) || h.barred(p)) return 'Não dá para resetar neste mapa. Volte para uma cidade.'; if (Object.keys(c.items ?? {}).some(k => +k < BODY)) return 'Tire todos os equipamentos do corpo antes de resetar.'; if (daily > 0 && done(c, now) >= daily) return `Só dá para fazer ${daily} resets por dia.`; return '';
  }
  const about = p => { const on = h.live('reset'), c = p.char; return { k: 'reset', on, ...(on && { n: count(c), top, level: need.MinLevel, cost: cost(c), mode: conf().mode, points: gift(p, count(c) + 1)?.points ?? 0 }) }; }, show = (p, more = {}) => h.send(p, { ...about(p), ...more });
  function go(p, now = Date.now()) {
    const why = refuse(p, now), c = p.char; if (why) { h.tell(p, why); return false; } const price = cost(c), n = count(c) + 1, g = gift(p, n), kind = h.growth(c.cls), base = h.base(c.cls), old = c.level;
    if (set.RemoveFromParty) h.alone(p); if (set.ClearBuffs) h.wipe(p); const day = done(c, now) + 1;
    const fresh = conf().mode === 'pontos', back = fresh ? h.earned(c, old) : 0; if (fresh) { for (const k of ['str', 'agi', 'vit', 'ene', 'cmd']) c[k] = base[k]; c.points = back; }
    Object.assign(c, { level: 1, exp: 0, resets: n, resetDay: [today(now), day], zen: c.zen - price, life: base.life + (c.ml ?? 0) * kind.life + (c.vit - base.vit) * kind.perVit, mana: base.mana + (c.ml ?? 0) * kind.mana + (c.ene - base.ene) * kind.perEne }); // nível + mestre - 1 vezes o ganho da classe, mais o dos pontos postos
    if (g) {
      c.points = (c.points ?? 0) + g.points; c.zen = Math.min(h.items.MAX_ZEN, c.zen + g.zen); c.ruud = Math.min(MOST, (c.ruud ?? 0) + g.ruud); if (g.wcoin) h.grant(p.account, 'wcoin', g.wcoin); if (g.goblin) h.grant(p.account, 'goblin', g.goblin); h.gens(p, g.gens);
      const got = g.bags.flatMap(f => h.bag(f, p)); for (const o of got) { if (o.zen) c.zen = Math.min(h.items.MAX_ZEN, c.zen + o.zen); else if (o.ruud) c.ruud = Math.min(MOST, c.ruud + o.ruud); else if (o.it && !h.prize(p, SOURCE, [o.it]) && h.items.put(c, o.it) < 0) h.toss(p, o.it); } // baú de Gremory cheio: vai para a mochila ou para o chão (NOSSO, para não perder)
    }
    h.save(); h.tell(p, `Reset feito. Você tem ${n} reset${n > 1 ? 's' : ''}.`); if (g) h.tell(p, `Prêmio: ${g.points ? `${g.points} pontos, ` : ''}${g.wcoin} WCoin, ${g.goblin} Goblin Points e ${g.ruud} Ruud.`); h.reborn(p); show(p); return true;
  }
  return {
    refuse, go, gift, cost, range, about, show, conf, count,
    // /reset mostra o custo e pergunta; quem confirma é o botão da janela (NOSSO: no original o comando reseta na hora).
    say(p, t) { if (!/^\/reset$/i.test(t)) return false; const why = refuse(p); if (why) h.tell(p, why); else show(p, { ask: true }); return true; },
    message(p, d) { if (d.k !== 'reset') return false; if (d.go === true) go(p); else { const why = refuse(p); if (why) h.tell(p, why); else show(p, { ask: true }); } return true; },
  };
}
