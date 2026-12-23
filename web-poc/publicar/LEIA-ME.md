# Publicar a versão web

**Ainda não foi feito em nenhum servidor.** O pacote foi testado neste computador (Windows). O Caddy, o serviço do Linux e a VPS precisam ser conferidos no dia da publicação.

## O que é preciso

- Uma VPS com Linux, 2 núcleos rápidos, 2 GB de memória e 10 GB de disco. O jogo usa um núcleo só: velocidade por núcleo vale mais que quantidade.
- Um endereço (domínio) apontando para a VPS, com as portas 80 e 443 abertas. **As portas 8090 e 8091 não devem ser abertas.**
- Node 24.4 ou mais novo (testado no 26.15) e o Caddy.

## Passos

1. Neste computador, monte o pacote em uma pasta nova: `node tools/pacote.mjs C:\pacote-mu --com-cliente` (uns 4 GB). Ele leva só o que o jogo lê, sem senhas do servidor original.
2. Envie a pasta para `/opt/mu` na VPS e, em `/opt/mu/web-poc`, rode `npm ci --omit=dev`.
3. Crie a pessoa de serviço e a pasta dos dados: `useradd --system mu` e `install -d -o mu -m 700 /var/lib/mu`.
4. Troque `jogo.exemplo.com` pelo seu endereço em `Caddyfile` e em `mu-web.service`. Copie o primeiro para `/etc/caddy/Caddyfile` e o segundo para `/etc/systemd/system/`.
5. Ligue: `systemctl enable --now mu-web` e `systemctl reload caddy`.

## Administração

A página só atende dentro da própria VPS. Do seu computador, abra um túnel e deixe a janela aberta:

    ssh -L 8091:127.0.0.1:8091 usuario@endereco-da-vps

Depois abra `http://localhost:8091`. A primeira senha está em `/var/lib/mu/senha-da-administracao.txt`; troque-a em Ajustes. Para refazer uma senha perdida, apague `admin.json` nessa pasta e reinicie o serviço.

Publicado, o cadastro começa **fechado**: abra-o em Ajustes quando quiser receber gente.

## Dados e cópias

Tudo que é das pessoas fica em `/var/lib/mu`: `contas.db`, `guildas.json`, `gens.json`, `amigos.json`, `castelo.json`. Uma cópia por dia vai para `copias/`, e ficam as 14 mais novas. **Leve essas cópias para fora da VPS**: se o disco dela falhar, as cópias vão junto.

Para voltar uma cópia: pare o serviço, guarde os arquivos atuais em outra pasta (inclusive `contas.db-wal` e `contas.db-shm`), coloque os da cópia no lugar e ligue de novo.

## Atualizar

Ligue a manutenção na administração, faça uma cópia, troque as pastas do pacote e rode `systemctl restart mu-web`. Ao desligar, o servidor guarda lugar, vida e itens de quem está dentro.

## O que falta decidir

- Pagamento de verdade: não existe. As moedas são creditadas na administração.
- Quem perde a senha pede a troca a quem administra: o cadastro não guarda e-mail.
- As contas da versão web são separadas das do servidor original (SQL Server).
