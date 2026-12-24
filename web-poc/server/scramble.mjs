// Scramble Words: ScrambleWords.cpp e Events/ScrambleWords.xml. Uma palavra embaralhada por vez, para o servidor inteiro; quem acerta com /scramble ganha o prêmio.
import fs from 'node:fs';
import path from 'node:path';

const attrs = t => Object.fromEntries([...t.matchAll(/(\w+)="([^"]*)"/g)].map(m => [m[1], m[2]])), roll = n => Math.floor(Math.random() * n), MINUTE = 60000;
const BAGS = { 400: 'Event_ScrambleWord_Level_1', 401: 'Event_ScrambleWord_Level_2' }; // ItemBagScript.lua, BAG_EVENT

// h: all(texto), tell(p, texto), chat(p, texto, cor) mostra a resposta na conversa de todos, award(p, saco).
export function loadScramble(dataDir, h) {
  const xml = fs.readFileSync(path.join(dataDir, 'Events/ScrambleWords.xml'), 'utf8').replace(/<!--[\s\S]*?-->/g, ''), one = t => attrs(new RegExp(`<${t} [^>]*>`).exec(xml)?.[0] ?? ''), ev = one('Event'), talk = one('ChatMessage');
  const conf = { on: ev.Enable === '1', pause: +ev.TimeToStartMinutes, most: +ev.MaxEventTimeMinutes, winner: ev.NotifyWinner === '1', chat: talk.Enable === '1', color: `#${[talk.Red, talk.Green, talk.Blue].map(v => (+v).toString(16).padStart(2, '0')).join('')}`, times: [...xml.matchAll(/<Start [^>]*>/g)].map(m => attrs(m[0])).map(a => a.Hour * 60 + +a.Minute).sort((a, b) => a - b) };
  const levels = [...xml.matchAll(/<Difficulty ([^>]*)>([\s\S]*?)<\/Difficulty>/g)].map(([, a, b]) => { const d = attrs(a), words = [...b.matchAll(/<Word [^>]*>/g)].map(m => attrs(m[0])).map(w => ({ word: w.Data, hint: w.Hint ?? '', used: false })); return { rounds: Math.min(+d.RoundsCount, words.length), mix: d.ScrambleType === '1', bag: BAGS[d.ItemBagID], words }; }).filter(d => d.words.length);
  let state = 'off', end = 0, told = false, said = 0, level = 0, round = 0, word = null, shown = '';

  // O próximo começo do dia, ou o primeiro de amanhã.
  const next = now => { const d = new Date(now), m = d.getHours() * 60 + d.getMinutes(), t = conf.times.find(t => t > m) ?? conf.times[0] + 1440; return new Date(d.getFullYear(), d.getMonth(), d.getDate(), 0, t).getTime(); };
  function rest(now) { for (const d of levels) for (const w of d.words) w.used = false; word = null; told = false; state = conf.on && conf.times.length && levels.length ? 'closed' : 'off'; if (state === 'closed') end = next(now); }
  const speak = () => { h.all(`Rodada ${round + 1}: descubra a palavra: ${shown}`); h.all(`Dificuldade ${level + 1}${word.hint ? `. Dica: ${word.hint}` : ''}. Responda com /scramble <palavra>.`); };
  function draw(now) {
    const free = levels[level].words.filter(w => !w.used); if (!free.length) return rest(now); word = free[roll(free.length)]; word.used = true; const l = [...word.word];
    if (levels[level].mix) for (let i = l.length - 1; i > 0; i--) { const k = roll(i + 1); [l[i], l[k]] = [l[k], l[i]]; } else l.reverse();
    shown = l.join(''); state = 'play'; end = now + conf.most * MINUTE; said = now; speak();
  }
  function open(now) { level = round = 0; h.all('Começou o Scramble Words!'); draw(now); }
  function tick(now) {
    if (state === 'closed') { if (h.live?.('palavras') === false) { if (now >= end) rest(now); return; } if (!told && end - now <= 5 * MINUTE && end - now > 4 * MINUTE) { told = true; h.all('O Scramble Words começa em 5 minutos.'); } if (now >= end) open(now); }
    else if (state === 'ready') { if (now >= end) draw(now); }
    else if (state === 'play') { if (now - said >= MINUTE) { said = now; speak(); } if (now >= end) { h.all('O Scramble Words terminou.'); rest(now); } }
  }
  function answer(p, t, now = Date.now()) {
    if (state !== 'play') return h.tell(p, 'O Scramble Words não está acontecendo agora.'); if (conf.chat) h.chat(p, t, conf.color); if (t !== word.word) return h.tell(p, 'Resposta errada, tente de novo.');
    h.tell(p, 'Parabéns, a resposta está certa!'); if (conf.winner) h.all(`${p.name} descobriu a palavra: ${t}!`); h.award(p, levels[level].bag);
    if (++round >= levels[level].rounds) { round = 0; if (++level >= levels.length) { h.all('O Scramble Words terminou.'); return rest(now); } }
    state = 'ready'; end = now + conf.pause * MINUTE; h.all(`A próxima rodada começa em ${conf.pause} ${conf.pause === 1 ? 'minuto' : 'minutos'}.`);
  }
  rest(Date.now());
  return { conf, levels, tick, answer, next, open: (now = Date.now()) => { if (state === 'play' || state === 'ready') return false; open(now); return true; }, get state() { return { state, end, level, round, word: word?.word, shown }; } };
}
