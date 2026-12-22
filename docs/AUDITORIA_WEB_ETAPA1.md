# Auditoria Técnica de Viabilidade — Cliente Web (Etapa 1)

**Projeto:** MU Online Season 22 Part 1-3 (IGC Server Suite) — iniciativa "Mu Mercedes Web"
**Branch:** `arch/web-client-wasm`
**Data:** 2026-12-22
**Autor da auditoria:** Claude (Opus 4.8) — desenvolvimento técnico
**Escopo:** Etapa 1 do briefing — inventário de código-fonte, dependências e viabilidade de portar para C++/WebAssembly/Emscripten/WebGL2/WebGPU, com o objetivo de **executar e renderizar o jogo diretamente no navegador** (sem streaming de vídeo).

> **Revisado em 22/12/2026, na Etapa 3.** A primeira versão afirmava leituras não feitas, licenças erradas (GLee, Vld) e texturas criptografadas; esses pontos foram corrigidos. As compatibilidades com WebAssembly da tabela de bibliotecas são avaliação, não teste, exceto quando indicado.
>
> Este documento apresenta **evidências verificadas em arquivos reais** do repositório. Onde uma afirmação é inferência (e não observação direta), isso está sinalizado. Nenhuma fórmula, configuração ou recurso gráfico foi inventado.

---

## 0. Observações críticas de pré-condição (ler primeiro)

Três premissas do briefing **não se confirmam** no repositório atual. Elas alteram materialmente o planejamento e precisam de decisão do proprietário antes de qualquer avanço.

| # | Premissa do briefing | Realidade verificada | Evidência |
| :-- | :--- | :--- | :--- |
| P1 | Implementação experimental em `MU MERCEDES` | A pasta está vazia. A versão anterior foi localizada depois em `C:\Projetos\Projeto-MUMercedes\mu-mercedes-novo`. Ela usa **WebGL2 próprio em JavaScript e servidor Node**, sem Three.js nem FastAPI. O proprietário decidiu recomeçar do zero; ela serve só de comparação. | `motor/mundo.js`, `servidor/fonte.mjs` |
| P2 | Ler documentação obrigatória: `docs/HANDOFF.md`, `docs/PROJECT_STATUS.md`, `docs/DECISIONS.md`, `docs/KNOWN_ISSUES.md`, `docs/ARCHITECTURE.md`, `docs/CLIENTDLL.md`, `docs/INFERNO.md`, `docs/main/README.md`, `docs/lua/README.md`, `CHANGELOG.md` | **Nenhum desses arquivos existe.** Não há diretório `docs/` (foi criado agora por esta auditoria) nem `CHANGELOG.md`. | `find . -iname "*.md"` lista apenas `AGENTS.md`, `README.md`, `Database/README.md` e `wiki/*.md` |
| P3 | Portar "código-fonte próprio ou autorizado" do cliente para rodar no navegador | O **engine do cliente não tem código-fonte**. O cliente é o `main.exe` proprietário da Webzen/MU (empacotado). O único fonte de cliente (`zSources/ClientDLL`) é uma **DLL de mod injetada** no `main.exe`, não um engine autônomo. | Ver §3.2 e §5 |

**Documentação que existe:** `AGENTS.md` e `README.md` (raiz) foram lidos inteiros na Etapa 1. `Database/README.md` e `wiki/INDEX.md` foram lidos na Etapa 3. As demais páginas da `wiki/` só foram pesquisadas por palavra-chave.

---

## 1. Sumário executivo (veredito)

**A arquitetura proposta — recompilar o cliente do jogo para C++/WASM/Emscripten e renderizá-lo no navegador — NÃO é viável com os códigos-fonte disponíveis neste repositório.** O motivo é estrutural e não contornável por esforço de porting:

- O **engine gráfico do cliente MU (carregamento de modelos `.bmd`, renderização do mundo, animação esquelética, game loop, entrada, câmera, pipeline OpenGL, parser de protocolo do lado cliente) reside inteiramente dentro do `main.exe` proprietário e empacotado**, para o qual **não há código-fonte** — apenas o binário e um dump desempacotado usado para engenharia reversa (`MuClient/unpacked_main.exe`).
- O único código-fonte de cliente disponível, `zSources/ClientDLL/` (`IGC.dll`, 106 `.cpp` / 201 `.h`), **não é um jogo**: é uma DLL de modificação **injetada** no `main.exe`. Ela depende de **689 endereços virtuais fixos** do `main.exe`, aguarda o protetor desempacotar o executável em memória (`polling` do byte `0x02099FF8` até virar `0x32`) e então aplica hooks/patches. Sem o `main.exe` carregado em memória, este código não tem função.
- A `ClientDLL` **nem sequer cria seu próprio contexto gráfico** — ela **reutiliza o contexto OpenGL do `main.exe`**. Suas rotinas de renderização (`MeshRenderer`, `ModelAnimation`, `ModelView`, `GrassRenderer`, `ShadowRenderer` etc.) operam sobre structs e recursos cujo **dono é o `main.exe`**.

Em resumo: **não existe um cliente para recompilar.** O que existe é (a) um servidor C++ nativo de grande porte e específico de Windows, e (b) uma camada de mods que estende um cliente proprietário fechado.

**Recomendação resumida (detalhada em §7):** a única rota tecnicamente honesta para "jogo no navegador via C++/WASM" é **reimplementar um novo cliente do zero** em C++/Emscripten/WebGL2, reaproveitando apenas: (1) o **protocolo de rede** (documentado em código no servidor), (2) os **assets gráficos** (se houver autorização de uso e um decodificador dos formatos proprietários), e (3) opcionalmente o **servidor** como backend autoritativo. Isso é um projeto de reconstrução, não um porting. A implementação Three.js/WebGL anterior (ausente aqui) provavelmente seguia exatamente essa rota de reconstrução — e suas "limitações visuais" não são um defeito de tecnologia, mas o custo real de reconstruir um engine comercial.

---

## 2. Metodologia e evidências

Todas as medições abaixo foram obtidas por inspeção direta (sem presunção). Comandos-chave e resultados:

- Estrutura e rastreamento Git: `git log`, `git ls-files`, `find`, `ls`.
- Contagem de fontes por módulo: `find <modulo> -name "*.cpp"/"*.h" -not -path "*/_port/*"`.
- Densidade de offsets fixos do `main.exe` na `ClientDLL`: `grep -rhoE "0x00[0-9A-Fa-f]{6}"` → **689 ocorrências**.
- Mecanismo de hook: `grep -riE "MinHook|VirtualProtect|WriteProcessMemory|detour"` → `Engine.cpp`, `HookManager.cpp`, `MeshRenderer.cpp`, `ModelLookup.cpp`, `SpriteRenderer.cpp` etc.
- Criação de contexto gráfico: `grep -rlE "wglCreateContext|ChoosePixelFormat|CreateWindowEx"` na `ClientDLL` → **apenas `LuaConsole.cpp`** (janela de console de debug), confirmando reuso do contexto do `main.exe` para o jogo.
- Presença de WASM/Emscripten/WebGL/CMake cross-platform no fonte: `grep -riE "emscripten|__EMSCRIPTEN__|wasm|webgl"` → **nenhuma**; único `CMakeLists.txt` é o do Pugixml (lib vendored).
- Formatos de asset: contagem por extensão em `MuClient/Data`.
- Dependências do servidor: `grep -riE "sqlext|odbc|WSAStartup|CreateIoCompletionPort|windows.h"`.

---

## 3. Inventário de código-fonte disponível

### 3.1 Servidor — C++ nativo, **com** código-fonte (Windows/x64)

| Projeto | `.vcxproj` | Plataforma | `.cpp` / `.h` | Papel |
| :--- | :--- | :--- | :--- | :--- |
| GameServer | `zSources/GameServer/GameServer.vcxproj` | **x64** | 316 / 339 | Lógica de jogo, combate, eventos, mapas, Lua 5.4.8, tradução de opcodes S22 |
| DataServer | `zSources/DataServer/DataServer.vcxproj` | **x64** | 48 / 53 | Join/Data/ExDataServer via ODBC (SQL Server) |
| ConnectServer | `zSources/ConnectServer/ConnectServer.vcxproj` | x64/Win32 | 11 / 15 | Lista de servidores, status UDP, auto-update |
| ChatServer | `zSources/ChatServer/ChatServer.vcxproj` | — | 2 / 2 | Friend/Messenger (quase todo em libs/headers) |

Dimensão: **~389.291 linhas** de `.cpp` somente no GameServer (sem `_port/`). Especificidades de build que são **barreiras de portabilidade**: `PlatformToolset=v143` (MSVC), `CharacterSet=MultiByte`, `CallingConvention=FastCall` (`/Gr`), runtime `/MT`. Tudo ligado à toolchain MSVC/Windows.

> **Nota:** o servidor tem fonte completo e é a parte mais aproveitável — mas é o **backend**, não o renderizador do jogo. Ele não resolve o objetivo de "renderizar no navegador"; resolve "ter um servidor autoritativo".

### 3.2 Cliente — `zSources/ClientDLL` (`IGC.dll`): mod injetado, **não** é o engine

106 `.cpp` / 201 `.h`, plataforma **Win32 (x86) obrigatória**, ABI `/MD` + `NDEBUG` deliberada para casar com o layout Release do `main.exe` (passagem de `std::string` pelos hooks — ver `AGENTS.md` §4.1 e `README.md`).

Evidências de que é uma camada de hook sobre binário proprietário, e não um cliente autônomo:

1. **Modelo de injeção** (`dllmain.cpp`): em `DLL_PROCESS_ATTACH`, cria thread que faz *busy-wait* lendo `ReadProcessMemory` do endereço `0x02099FF8` do próprio processo até o byte virar `0x32` (sinal de que o protetor do `main.exe` terminou o unpack); só então chama `Setup()`, que inicializa **34 subsistemas** aplicando hooks nos endereços do `main.exe`.
2. **689 endereços virtuais fixos** do `main.exe` espalhados pelo código (`grep` acima). Cada chamada de função ou leitura de struct do engine é um cast de ponteiro para um VA do `main.exe`.
3. **Reuso do contexto gráfico do `main.exe`**: a DLL não cria janela/contexto OpenGL para o jogo (apenas o console de debug o faz). Logo, toda renderização "própria" (`Mesh*`, `Model*`, `*Renderer`) desenha dentro do contexto e sobre os dados do `main.exe`.
4. **Manutenção via engenharia reversa**: `AGENTS.md` §5 e `README.md` descrevem o fluxo de atualização por REA contra `zSources/dump/IGC_dump.dll` e `MuClient/unpacked_main.exe`, com `Tools/MainSigMaker.py` resolvendo 957 VAs — isto é, o fonte é mantido **em função de um binário externo**, não é autossuficiente.

**Conclusão (revista na Etapa 3):** a `ClientDLL` não roda sozinha no navegador, mas contém rotinas do cliente em C++ legível que **podem ser portadas**: animação (`ModelAnimation.cpp`), matemática (`MathOptimizer.cpp`), transformação e luz (`ModelTransform.cpp`). A animação já foi portada e testada em `web-poc/`.

### 3.3 Bibliotecas de terceiros (vendored) e licenças

`zSources/Library/`:

| Lib | Uso | Licença (arquivo presente) | WASM/Emscripten? |
| :--- | :--- | :--- | :--- |
| Boost | GameServer (chrono, thread etc.) | Boost Software License (`libs/date_time/xmldoc/license.xml`) | Parcial — muitos headers sim; componentes com I/O/thread exigem adaptação |
| Crypto++ | DataServer e ClientDLL | Arquivos em domínio público, compilação com copyright próprio (`Cryptopp/License.txt`) | Não testado |
| GLee | Extensões OpenGL (ClientDLL) | **GPLv3**, segundo `Glee/license.txt` | Desnecessário: WebGL2 não usa `wglGetProcAddress`. Não levar ao cliente web |
| LuaJIT | Cliente (Lua 5.1) | MIT (`LuaJIT/COPYRIGHT`) | Não: o JIT gera código nativo. Alternativa: Lua 5.1 puro (não testado) |
| MinHook | Hook inline x86 (ClientDLL) | BSD 2-Clause (`MinHook/LICENSE.txt`) | **Sem sentido no WASM** — não há código nativo a "hookar" |
| Pugixml | XML (servidor/cliente) | MIT | **Sim** — portável direto |
| mpir | Big integers | LGPL/GPL (`mpir/COPYING`, `COPYING.LIB`) | Compilável; atenção à licença LGPL |
| iniparser | INI | Nenhum arquivo de licença encontrado: **a confirmar** | Não testado |
| lua / lua54 | Lua 5.1 e 5.4.8 (servidor) | MIT | **Sim** — Lua puro compila para WASM |
| Vld | Detector de vazamento (debug) | LGPL 2.1 (`Vld/COPYING.txt`) | Irrelevante (só Windows) |

> **Ponto de licença importante:** Boost, LuaJIT, Pugixml e MinHook são permissivos. **GLee (GPLv3)** e **mpir (LGPLv3/GPLv3)** exigem cuidado — mpir só importa se o algoritmo dependente dele for levado ao cliente (improvável). A licença do próprio código IGC/IGCN e dos assets Webzen **não consta no repositório** e precisa ser esclarecida pelo proprietário (ver §6).

### 3.4 Binários sem código-fonte (não recompiláveis)

| Artefato | O que é | Recompilável? |
| :--- | :--- | :--- |
| `MuClient/main.exe` (`1.21.28.0`, empacotado) | **O engine/cliente do jogo** (proprietário Webzen/MU) | **Não** — sem fonte, empacotado |
| `MuClient/unpacked_main.exe` (~96 MB) | Dump desempacotado p/ REA | Não — é o mesmo binário, só desprotegido |
| `MuClient/IGC.dll`, `zSources/dump/IGC_dump.dll` | Build/dump da ClientDLL | A DLL sim (via fonte); o dump é referência |
| `Game Launcher.exe`, `muplayer.exe`, `Popup.exe`, `awesomium_process.exe`, `freetype.dll`, `DSETUP.dll` | Utilitários do pacote | Não (sem fonte) |
| **Assets** `MuClient/Data/` | 16.324 `.bmd`, dos quais **1.396 abertos (versão `0x0A`)** e os demais cifrados; OZJ (JPEG comum com 24 bytes extras) e OZT (TGA com 4 bytes extras) **sem criptografia nas amostras lidas**; OZD/OZG, `.map` e `Lang.mpr` cifrados ou ainda não decodificados | São dados, não código. Contagem por versão em `docs/WEB_POC_RESULTADOS.md` |

---

## 4. Classificação explícita (fonte × executável × config × lib × asset)

- **Código-fonte próprio/autorizado (recompilável):** servidor (`GameServer`, `DataServer`, `ConnectServer`, `ChatServer`) e `ClientDLL` — todos **C++ MSVC/Windows**.
- **Executáveis sem fonte (não recompiláveis):** `main.exe` e demais `.exe`/`.dll` do pacote `MuClient/` (exceto `IGC.dll`, que vem do fonte).
- **Configuração:** `MuServer/**` (`.ini`, `.xml`), `MuClient/config.ini`, `Database/*.sql`, `wiki/**` (conhecimento de RE).
- **Bibliotecas de terceiros:** `zSources/Library/**` (ver §3.3).
- **Recursos gráficos/dados:** `MuClient/Data/**` (modelos, texturas, mapas, sons, `Lang.mpr`) — proprietários; só parte é criptografada.

---

## 5. Dependências que bloqueiam WebAssembly

### 5.1 Lado cliente (`ClientDLL`) — bloqueios estruturais
- **Injeção em processo Windows** (`ReadProcessMemory`, `DLL_PROCESS_ATTACH`, hooks MinHook, `VirtualProtect`): **impossível** no navegador — não há processo nativo nem o `main.exe` para injetar.
- **689 VAs fixos do `main.exe`**: cada um é uma dependência de um binário que não existirá no WASM.
- **OpenGL imediato via GLee / contexto do `main.exe`**: WebGL2 é um subconjunto do OpenGL ES 3.0, sem modo imediato (`glBegin/glVertex`) e sem `wgl*`. Todo o pipeline teria de ser reescrito.
- **LuaJIT (JIT x86)**: não compila para WASM; exigiria Lua puro.
- **Formatos proprietários (`.bmd`, `.ozj`, `.ozt`, `.att`, `Lang.mpr`)**: o **parser/decodificador oficial está dentro do `main.exe`**, não na `ClientDLL`. Portá-los exige reimplementar os loaders a partir de documentação/engenharia reversa.

### 5.2 Lado servidor — adaptável, porém não é o objetivo "navegador"
- **Winsock + IOCP** (`CreateIoCompletionPort`): específico de Windows; em WASM/servidor Linux usar `epoll`/`io_uring` ou asio.
- **ODBC + SQL Server** (`sqlext.h`, `SQLConnect`): portável para outro acesso a dados, mas é trabalho.
- **MSVC/FastCall/MultiByte**: dependente de toolchain; migração para Clang/GCC exigiria limpeza ampla.
- O servidor **roda nativo** (não no navegador). Para o jogo web ele serviria como **backend via WebSocket** (ver §7).

---

## 6. Licenças e permissões (pendências do proprietário)

Esta auditoria **não encontrou** no repositório:
- Licença do código IGC/IGCN (a `ClientDLL` traz o crédito "iDev.Games — MuOnline S9EP2 IGC9.5 — TRONG.WIN — DAO VAN TRONG" em `dllmain.cpp`, indicando origem de terceiros).
- Autorização de uso/redistribuição dos **assets Webzen** (modelos, texturas, sons, mapas), que são propriedade intelectual da Webzen.

**Ação requerida:** o proprietário precisa confirmar por escrito qual código e quais assets são "próprios ou autorizados", pois o briefing condiciona a nova arquitetura a "código e recursos próprios, fornecidos ou devidamente autorizados". Sem isso, não se pode distribuir um cliente web com esses assets.

---

## 7. Veredito de viabilidade e alternativa recomendada

### 7.1 A proposta literal (recompilar o cliente para WASM): **inviável**
Não há cliente-fonte para recompilar. O que é "recompilável para WASM" (Lua puro, Pugixml, partes de Crypto++) são peças de infraestrutura, não o jogo.

### 7.2 Rota tecnicamente honesta: **novo cliente C++/WASM reconstruído** (viável, porém é reconstrução)
Um cliente web em C++/Emscripten/WebGL2 é **tecnicamente possível** e pode atingir boa fidelidade, mas significa **reimplementar o engine**, reaproveitando do acervo atual apenas:

1. **Protocolo de rede (alto reaproveitamento):** opcodes e structs C2S/S2C estão em fonte no servidor (`ProtocolCodes.h`, `ProtocolTranslate.cpp`, `protocol.cpp`) e no lado cliente em `ClientDLL/ProtocolParse.cpp`/`GameProtocol.cpp`. Reutilizáveis para falar com o servidor via **WebSocket** (ponte TCP↔WS).
2. **Servidor autoritativo (reaproveitável como backend):** manter o servidor C++ nativo rodando e colocar um gateway WebSocket na frente. Atende integralmente os requisitos de "servidor autoritativo, validação no servidor, anti-dupe, sessões/concorrência, log econômico".
3. **Assets (condicionado a §6):** reutilizáveis **se autorizados** e **se** forem implementados decodificadores de `.bmd`/`.ozj`/`.ozt`/`.att` (formatos documentáveis por RE, apoiados pela `wiki/`).
4. **Lógica de UI/jogo em Lua:** os scripts `.usc`/`.gsc`/`.lua` podem ser reaproveitados sob Lua puro (não-JIT) no WASM, com adaptação das bindings.

O que **precisa ser construído do zero**: loader de modelos/animação, renderer WebGL2 (terreno, personagens, skinning/animação esquelética, efeitos), câmera, sistema de entrada, áudio (Web Audio), carregamento progressivo (IndexedDB/Cache Storage) e workers.

### 7.3 Comparação com a versão anterior
A versão anterior foi localizada depois desta auditoria e medida contra a PoC. Ver `docs/WEB_POC_RESULTADOS.md`.

---

## 8. Próximos passos

A PoC da Etapa 3 foi feita. Resultados, arquitetura e matriz de migração: `docs/WEB_POC_RESULTADOS.md`.

---

## Apêndice A — Números verificados (resumo)

- Fontes: GameServer 316 `.cpp`/339 `.h` (~389k linhas); DataServer 48/53; ConnectServer 11/15; ChatServer 2/2; ClientDLL 106/201.
- ClientDLL: **689** VAs fixos do `main.exe`; `MainSigDB.json` resolve **957** VAs do `main.exe 1.21.28.0`.
- Assets `MuClient/Data`: ~16.324 `.bmd`, ~22.385 `.ozj`, ~4.356 `.ozt`, 188 `.ozb`, 182 `.ozg`, 1.269 `.ozd`, 119 `.att`.
- WASM/Emscripten/WebGL no fonte: **0 ocorrências**. CMake cross-platform: apenas Pugixml (vendored).
