# Publicar a versão web

**Publicado em 28/12/2026** em uma VPS Ubuntu 22.04 (2 núcleos, 4 GB) que já tinha outro site, com o Caddy na frente dos dois.

## O que é preciso

- Uma VPS com Linux, 2 núcleos rápidos, 2 GB de memória e 10 GB de disco. O jogo usa um núcleo só: velocidade por núcleo vale mais que quantidade.
- Um endereço (domínio) apontando para a VPS, com as portas 80 e 443 abertas. **As portas 8090 e 8091 não devem ser abertas.**
- Node 24.4 ou mais novo (testado no 26.15) e o Caddy.

## Passos

1. Neste computador, monte o pacote em uma pasta nova: `node tools/pacote.mjs C:\pacote-mu --com-cliente` (uns 4 GB). Ele leva só o que o jogo lê, sem senhas do servidor original.
2. Envie a pasta para `/opt/mu` na VPS (`tar -cf - . | gzip -1 | ssh servidor 'tar -xzf - --no-same-owner -C /opt/mu'` levou 3 minutos) e, em `/opt/mu/web-poc`, rode `npm ci --omit=dev`. O Node fica em `/opt/mu-node`, só para o jogo: outros sites continuam com o deles.
3. Crie a pessoa de serviço e a pasta dos dados: `useradd --system mu` e `install -d -o mu -m 700 /var/lib/mu`.
4. Troque `jogo.exemplo.com` pelo seu endereço em `Caddyfile` e em `mu-web.service`. Copie o primeiro para `/etc/caddy/Caddyfile` (se já houver outros sites, **acrescente o bloco ao fim**, guarde uma cópia antes e rode `caddy validate`) e o segundo para `/etc/systemd/system/`.
5. Ligue: `systemctl enable --now mu-web` e `systemctl reload caddy`.

## Administração

A página só atende dentro da própria VPS. Do seu computador, abra um túnel e deixe a janela aberta:

    ssh -L 8091:127.0.0.1:8091 usuario@endereco-da-vps

Depois abra `http://localhost:8091`. A primeira senha está em `/var/lib/mu/senha-da-administracao.txt`; troque-a em Ajustes. Para refazer uma senha perdida, apague `admin.json` nessa pasta e reinicie o serviço.

Para abrir de qualquer lugar, use o segundo endereço do `Caddyfile`. São cinco tentativas de senha por minuto para cada endereço de internet, e quem errar aparece no registro. Recarregar o Caddy derruba as conexões de quem está jogando.

Publicado, o cadastro começa **fechado**: abra-o em Ajustes quando quiser receber gente.

## Dados e cópias

Tudo que é das pessoas fica em `/var/lib/mu`: `contas.db`, `guildas.json`, `gens.json`, `amigos.json`, `castelo.json`. Uma cópia por dia vai para `copias/`, e ficam as 14 mais novas. **Leve essas cópias para fora da VPS**: se o disco dela falhar, as cópias vão junto.

Para voltar uma cópia: pare o serviço, guarde os arquivos atuais em outra pasta (inclusive `contas.db-wal` e `contas.db-shm`), coloque os da cópia no lugar e ligue de novo.

## Conferir depois de publicar

Entre no jogo, saia da cidade e **mate um monstro**: há listas que só são lidas nessa hora. Veja também `journalctl -u mu-web`.

## Atualizar

Ligue a manutenção na administração, faça uma cópia, troque as pastas do pacote e rode `systemctl restart mu-web`. Ao desligar, o servidor guarda lugar, vida e itens de quem está dentro.

## O que falta decidir

- Pagamento de verdade: não existe. As moedas são creditadas na administração.
- Quem perde a senha pede a troca a quem administra: o cadastro não guarda e-mail.
- As contas da versão web são separadas das do servidor original (SQL Server).
