// NOSSO: quando o jogo é atualizado, ou a internet cai, a página espera o servidor, recarrega (já com a versão nova) e entra no mesmo personagem. O login fica no cookie; aqui só vai o nome do personagem.
const KEY = 'volta', LIMIT = 4, CALM = 60000, UPDATE = 1001, LOST = 1006, pause = ms => new Promise(r => setTimeout(r, ms));
const read = () => { try { return JSON.parse(sessionStorage.getItem(KEY)) ?? {}; } catch { return {}; } }, write = o => { try { sessionStorage.setItem(KEY, JSON.stringify(o)); } catch { /* sem guardar, volta para o login */ } };
const site = () => fetch('/api/site', { cache: 'no-store' }).then(r => r.ok ? r.json() : null).catch(() => null);
let boot = null; const first = site().then(s => { boot = s?.boot ?? null; });
// Só volta sozinho de atualização ou queda. Quem foi desconectado pela administração, ou ligou o treino offline, fica na tela de login. Quatro quedas seguidas também param.
export function may(code) { if (code !== UPDATE && code !== LOST) return false; const o = read(); return !(o.n >= LIMIT && Date.now() - o.at < CALM); }
export async function comeback(name, code, say) {
  const text = code === UPDATE ? 'O jogo está sendo atualizado. Você volta sozinho em instantes' : 'A conexão caiu. Voltando ao jogo'; await first;
  for (let i = 0; ; i++) {
    const s = await site(); if (s && !s.closed && (code !== UPDATE || s.boot !== boot)) break;
    say(s?.closed ? s.message || 'O jogo está em manutenção. Você volta sozinho quando ele abrir.' : text + '.'.repeat(1 + i % 3)); await pause(1000);
  }
  say('Entrando de novo…'); if (code === UPDATE) await pause(Math.random() * 3000); // nem todos no mesmo instante
  const o = read(); write({ name, go: true, at: Date.now(), n: Date.now() - (o.at ?? 0) < CALM ? (o.n ?? 0) + 1 : 1 }); location.reload();
}
// Nome de quem estava jogando antes da recarga; vale uma vez.
export function pending() { const o = read(); if (!o.go) return null; write({ ...o, go: false }); return Date.now() - o.at < 5 * CALM ? o.name : null; }
// A conexão antiga pode levar uns segundos para sair do servidor.
export async function insist(ask) { for (let i = 0; ; i++) try { return await ask(); } catch (e) { if (e.status !== 409 || i >= 20) throw e; await pause(1000); } }
