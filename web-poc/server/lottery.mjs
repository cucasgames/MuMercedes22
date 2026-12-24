// Cartas do caos: a carta, sozinha na caixa do Chaos Card Master, vira um item sorteado.
// Fontes: CashLotterySystem.cpp (GetItem), ChaosBox.cpp (LotteryItemMix), NpcTalk.cpp (375), ChaosCardManager.xml e ChaosCards/*.xml. Os quatro arquivos de carta são iguais neste servidor.
import fs from 'node:fs';
import path from 'node:path';
export const CARD_MASTER = 375;
const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), rows = (t, n) => [...t.matchAll(new RegExp(`<${n}\\s([^>]*)>`, 'g'))].map(m => attrs(m[1])), part = (t, n) => new RegExp(`<${n}>([\\s\\S]*?)</${n}>`).exec(t)?.[1] ?? '';
export function loadLottery(dataDir, { forge, roll = n => Math.floor(Math.random() * n) }) {
  const read = f => fs.readFileSync(path.join(dataDir, f), 'latin1').replace(/<!--[\s\S]*?-->/g, ''), cards = new Map();
  for (const a of rows(read('ChaosCardManager.xml'), 'ChaosCard')) {
    const xml = read('ChaosCards/' + a.FileName), secs = new Map(rows(part(xml, 'GeneralRateSettings'), 'Section').map(s => [+s.ID, { id: +s.ID, w: +s.DropRate, skill: +s.SkillRate, luck: +s.LuckRate, opt: +s.OptionRate, exc: +s.ExcRate, l: [] }]));
    for (const m of xml.replace(/<GeneralRateSettings>[\s\S]*?<\/GeneralRateSettings>/, '').matchAll(/<Section ID="(\d+)"[^>]*>([\s\S]*?)<\/Section>/g)) secs.get(+m[1])?.l.push(...rows(m[2], 'Item'));
    cards.set(+a.ItemType * 512 + +a.ItemIndex, { secs: [...secs.values()], opts: rows(part(xml, 'OptionDrawSettings'), 'Option').map(o => ({ lv: +o.Level, w: +o.SuccessRate })) });
  }
  const weigh = l => { const sum = l.reduce((t, e) => t + e.w, 0); if (sum <= 0) return null; let n = roll(sum); return l.find(e => (n -= e.w) < 0); }, luck = n => roll(1000000) < n;
  // Um item da carta, ou null se a seção sorteada não tem nenhum: aí a carta fica.
  function draw(card) {
    const c = cards.get(card), s = c && weigh(c.secs); if (!s?.l.length) return null; const a = s.l[roll(s.l.length)], n = k => +(a[k] ?? 0); let exc = a.Exc ?? '-1';
    const skill = n('Skill') === 1 && luck(s.skill) ? 1 : 0, lucky = n('Luck') === 1 && luck(s.luck) ? 1 : 0, opt = n('Option') === 1 && luck(s.opt) ? Math.min(7, weigh(c.opts)?.lv ?? 0) : 0;
    if (/^-[45]\b/.test(exc)) exc = luck(s.exc) ? exc.replace('-4', '-2').replace('-5', '-3') : '-1';
    return forge({ Cat: n('Cat'), Index: n('Index'), MinLevel: n('MinLevel'), MaxLevel: n('MaxLevel'), Durability: n('Durability'), Skill: skill, Luck: lucky, Option: opt, Exc: exc.includes(';') ? exc : +exc, SetItem: n('SetItem'), SocketCount: n('SocketCount'), ElementalItem: n('ElementalItem') });
  }
  return { cards, draw };
}
