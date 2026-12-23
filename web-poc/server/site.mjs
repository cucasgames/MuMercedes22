// Onde o jogo está publicado e o que a administração liga e desliga.
// Sem MU_SITE vale o uso neste computador, com os comandos de teste. Com MU_SITE=https://jogo.exemplo.com vale a publicação: só esse endereço é aceito, o cookie exige HTTPS e não há conta nem comando de teste.
import fs from 'node:fs';
import path from 'node:path';
export function loadSite(dir, env = {}) {
  const url = env.MU_SITE ? new URL(env.MU_SITE) : null; if (url && url.protocol !== 'https:') throw new Error('MU_SITE precisa começar com https://');
  const file = path.join(dir, 'ajustes.json'), saved = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}, set = { signup: !url, closed: false, message: '', ...saved }, max = Number(env.MAX_PLAYERS ?? 300); if (!Number.isInteger(max) || max < 1) throw new Error('MAX_PLAYERS inválido');
  return {
    public: !!url, trial: !url, origin: url?.origin, set, max, knows: host => url ? host === url.host : /^(localhost|127\.0\.0\.1)(:\d+)?$/.test(host ?? ''),
    // Publicado, o jogo fica atrás do servidor de HTTPS, na mesma máquina: o endereço de quem joga é o último que ele anota.
    ip: req => (url && String(req.headers['x-forwarded-for'] ?? '').split(',').at(-1).trim()) || req.socket.remoteAddress,
    save(o) { Object.assign(set, o); fs.mkdirSync(dir, { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(set)); fs.renameSync(file + '.novo', file); },
  };
}
