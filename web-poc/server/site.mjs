// Onde o jogo está publicado e o que a administração liga e desliga.
// Sem MU_SITE vale o uso neste computador, com os comandos de teste. Com MU_SITE=https://jogo.exemplo.com vale a publicação: só esse endereço é aceito, o cookie exige HTTPS e não há conta nem comando de teste.
// Com MU_LAN=192.168.x.y (o endereço deste computador na rede da casa) vale também para os aparelhos dessa rede; o painel do administrador continua só aqui.
import fs from 'node:fs';
import path from 'node:path';
export function loadSite(dir, env = {}) {
  const url = env.MU_SITE ? new URL(env.MU_SITE) : null; if (url && url.protocol !== 'https:') throw new Error('MU_SITE precisa começar com https://');
  const lan = env.MU_LAN || null; if (lan && (url || !/^(10|192\.168|172\.(1[6-9]|2\d|3[01]))(\.\d{1,3}){2,3}$/.test(lan) || lan.split('.').length !== 4)) throw new Error('MU_LAN precisa ser o endereço deste computador na rede da casa, sem MU_SITE');
  const file = path.join(dir, 'ajustes.json'), saved = fs.existsSync(file) ? JSON.parse(fs.readFileSync(file, 'utf8')) : {}, set = { signup: !url, closed: false, message: '', ...saved }, max = Number(env.MAX_PLAYERS ?? 300); if (!Number.isInteger(max) || max < 1) throw new Error('MAX_PLAYERS inválido');
  return {
    public: !!url, trial: !url, origin: url?.origin, set, max, knows: host => url ? host === url.host : /^(localhost|127\.0\.0\.1)(:\d+)?$/.test(host ?? '') || !!lan && String(host ?? '').replace(/:\d+$/, '') === lan,
    // Quem pode abrir conexão: este computador e, com MU_LAN, os aparelhos da mesma rede (os três primeiros números iguais).
    lan, bind: lan ? '0.0.0.0' : '127.0.0.1', near: ip => { const a = String(ip ?? '').replace(/^::ffff:/, ''); return a === '127.0.0.1' || !!lan && a.startsWith(lan.slice(0, lan.lastIndexOf('.') + 1)); },
    // Publicado, o jogo fica atrás do servidor de HTTPS, na mesma máquina: o endereço de quem joga é o último que ele anota.
    ip: req => (url && String(req.headers['x-forwarded-for'] ?? '').split(',').at(-1).trim()) || req.socket.remoteAddress,
    save(o) { Object.assign(set, o); fs.mkdirSync(dir, { recursive: true }); fs.writeFileSync(file + '.novo', JSON.stringify(set)); fs.renameSync(file + '.novo', file); },
  };
}
