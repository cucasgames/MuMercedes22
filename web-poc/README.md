# PoC C++/WebAssembly

Cliente experimental isolado. Lê os recursos de `MuClient/Data` e `MuServer/Data` sem copiar nem alterar nada. Resultados em `docs/WEB_POC_RESULTADOS.md`.

## Preparar (uma vez)

Requer Node e Git Bash. O Emscripten fica em `.toolchain/`, fora do Git (testado com a versão 7.0.5):

    git clone --depth 1 https://github.com/emscripten-core/emsdk.git .toolchain/emsdk
    cd .toolchain/emsdk && python emsdk.py install 7.0.5 && python emsdk.py activate 7.0.5
    cd ../.. && npm install

## Usar

    npm run build     # gera dist/
    npm start         # http://localhost:8090, só neste computador
    # administração: http://localhost:8091, senha em dados/senha-da-administracao.txt
    npm test          # regras do servidor, contas e criação
    node tools/moedas.mjs conta wcoin 500   # credita moedas da loja
    node tools/pacote.mjs C:\pasta-nova      # monta o pacote de publicação (publicar/LEIA-ME.md)
    node tests/load.mjs 300 espalhados 15   # carga com robôs (ou "juntos")
    node tests/admin.mjs     # cadastro e página de administração
    node tests/cashshop.mjs  # loja do jogo (tecla X)
    node tests/screens.mjs   # login, criação, seleção e entrada, no Chrome
    node tests/travel.mjs    # janela de viagem (M), favoritos e tela de espera
    node tests/events.mjs bc # eventos na página: janela, bc, ds, cc, ig (no jogo, CTRL+T abre a janela)
    node tests/people.mjs grupo # grupo, guilda, pvp ou duelo, com dois jogadores
    node tests/chaos.mjs     # Goblin do Chaos na página (no jogo, /teste chaos dá os materiais)
    node tests/quests.mjs    # evoluções na página; "corpos" fotografa as 16 classes (no jogo: /teste nivel N, /teste missao, /teste evoluir)
    node tests/daily.mjs     # conserto, bau, troca, amigos, loja e opcoes; escolha uma parte pelo nome
    node tests/cups.mjs torneio # torneios de Mait na página: torneio ou survival (no jogo: /evento torneio 1, /evento survival 1)
    node tests/worlds.mjs 0 3 # entra e fotografa um terço dos mapas (0, 1 e 2)
    node tools/objetos.cjs   # relê do main.exe as regras dos objetos de cada mapa
    node tests/hud.mjs       # HUD, minimapa e conversa entre dois jogadores
    node tests/items.mjs     # inventário, dica, troca de lugar e roupa das 16 classes
    node tests/shop.mjs      # lojas: conversa, preço, compra e venda
    node tests/combat.mjs    # combate: golpes, dano, morte, nível, revide e volta
    node tests/drops.mjs     # itens no chão, poções e atalhos
    node tests/magic.mjs     # magias: barra, teclas, lista e foto de cada efeito (SO=5,9 escolhe quais; LOTE=1/8 a 8/8 testa as outras 159, por classe)
    node tests/buffs.mjs     # ajudas e males na página
    node tests/tree.mjs 1    # árvores da 3ª e da 4ª classe (o número é a classe)
    node tests/cards.mjs 1   # cartas da 5ª classe (no jogo, /teste cartas dá os materiais)
    node tests/mounts.mjs    # montarias, Guardiões, ajudantes e corvo (no jogo: /teste montarias, guardioes ou ajudantes)
    node tests/trainer.mjs   # treinador de bichos (no jogo: /teste treinador)
    node tests/muun.mjs      # inventário de MUUN, Monica e ataque (no jogo: tecla Y e /teste muun)
    node tests/missions.mjs  # missões: NPC, janela da tecla T e resumo
    node tests/helper.mjs    # MU Helper: opções (tecla Z), ligar e desligar (Home)
    node tests/rooms.mjs     # Kanturu, Illusion Temple e Doppelganger
    node tests/gens.mjs      # Gens, aliança, guilda rival e guerra, com duas pessoas
    node tests/siege.mjs     # Castle Siege, com duas pessoas
    node tests/sound.mjs     # música e som de fundo por mapa
    node tests/scenery.mjs 57:c 7:b 2:30   # clima (c), bichos (b) e efeitos de objeto (mapa:tipo)
    node tests/character.mjs # janela do personagem: valores, pontos e fotos (0, 4... escolhe a classe)
    node tools/conferir-itens.mjs # compara os itens do cliente com os do servidor
    node tests/colors.mjs    # brilho por conjunto e capas
    node tests/auras.mjs     # excelentes, conjuntos e auras de +9 a +15
    node tools/lang.mjs ../MuClient "Text(kor).txt"   # textos do cliente (sem o nome, lista os arquivos)
    node tests/mobs.mjs      # fotos dos NPCs e monstros de Lorencia
    node tests/effects.mjs fogueira 63.3 123 700 -.785 .6   # foto de um lugar com os efeitos
    node dist/core_test.cjs ../MuClient/Data    # todos os modelos; 8 falhas conhecidas
    node dist/terrain_test.cjs ../MuClient/Data ../MuServer/Data/Map/Terrains/00_Lorencia.att
    node dist/info.cjs arquivo.bmd    # malhas, ossos e ações

    node dist/files_test.cjs ../MuClient/Data    # imagens e interface

Escolha a classe na página ou por `?classe=0`, `1` ou `2`. `?mundo=3` visita outro mapa, sem servidor: o clique move a câmera. Com o servidor ligado, `node tests/tour.mjs 2 3 4` abre vários mapas e anota o que falta.

Medição no Chrome (feche outras abas da PoC): ligue o servidor com `POC_BASELINE` apontando para a pasta `motor` da versão anterior e rode `node tests/browser.mjs`.

## Contas de teste

Na primeira execução o servidor cria a conta `teste` com senha sorteada e a anota em `dados/conta-de-teste.txt`.
A pasta `dados/` fica fora do Git. Nada disso lê ou grava os bancos do servidor de verdade.

**Som, efeitos e clima dos mapas.** `node tools/sons.cjs` refaz `web/sons.json`; `node tools/magias/cenario.cjs` (uns dois minutos) refaz `web/cenario`; `node tools/magias/clima.cjs` (meio minuto) refaz `web/clima`. Com `<mapa> <tipo>` ou `<mapa> <atributo>` só mostram o resultado.

**Efeitos das magias.** `node tools/magias/gravar.cjs 4 10` executa o código do `main.exe` e regrava as magias 4 e 10 em `web/magias` (sem número, regrava todas; leva de segundos a minutos por magia). `RESUMO=1` só mostra o que a magia desenha e toca. Depois rode `node tools/magias/gravar.cjs indice`. Precisa de `MuClient/unpacked_main.exe` e de um `bash build.sh` anterior; não compile durante a gravação.

`node tools/magias.mjs`, com o servidor desligado, cria as contas `magias1` e `magias2`: as 16 classes no nível 300 e com magias. As senhas ficam em `dados/contas-das-magias.txt`.

Controles: clique anda ou ataca; botão direito lança a magia escolhida (segurado, repete); teclas 1 a 0 escolhem a magia da barra; botão do meio gira a câmera; roda aproxima.

`/?medir=1` mostra as medições durante o jogo e `/?mundo=N` visita um mapa sem login.

Para ver os brilhos, escreva na conversa do jogo `/teste 13`, `/teste 15 exc` ou `/teste 15 set` (níveis 0 a 15).
