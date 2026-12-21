# AGENTS.md — Guia para Agentes de IA

Instruções operacionais e invariantes técnicos para trabalhar no workspace **MU Online Season 22 Part 1-3 (IGC Server Suite)** (`MuServer/` e `MuClient/` atualizados para Part 1-3; `zSources/` e os dumps REA atuais permanecem na base `22.1.1.0` / Part 1-1 pendentes de porting/re-dump).

---

## 1. Visão Geral e Regras de Workspace

- **Stack principal:** C++ (MSVC / Toolset `v143`, Windows SDK `10.0`, `CharacterSet=MultiByte`) + scripts Lua 5.4.8 (servidor) e LuaJIT/Lua 5.1 (cliente) + configurações XML/INI.
- **Git (3 volumes e fluxo contínuo):** repositório inicializado em branch `main` com `.gitignore` na raiz; sempre revise `git status`, gere commit das alterações validadas e faça `git push origin main` ao finalizar cada tarefa com mudanças no código/documentação/ferramentas (mantendo cada push abaixo do limite de 2 GB e sem commitar logs, caches de IDE, `obj/`/`bin/` temporários ou arquivos de runtime do cliente).
- **Escopo de buscas (`rg` / `Get-ChildItem`):** ao pesquisar texto/código no repositório, ignore diretórios de assets binários e bibliotecas de terceiros para evitar ruído e estouro de contexto:
  - Excluir de buscas textuais: `MuClient/Data/` (exceto `MuClient/Data/Custom/Scripts/`), `zSources/Library/` e `zSources/dump/` (binário PE de ~30 MB — não o remova nem o ignore em análises via REA).
- **Binários de referência, porting e runtime sem código-fonte:**
  - `zSources/dump/IGC_dump.dll` (dump REA atual base Part 1-1: `22.1.1.0 S` / `T4`, image base `0x10CF0000`) e `MuClient/unpacked_main.exe` (~96,22 MB, dump desempacotado base Part 1-1) são os **binários de referência atuais** usados via **REA** (`reverse-engineer-anything`) para analisar, confirmar e atualizar o código-fonte de `zSources/IGC_DLL.sln` (`zSources/ClientDLL/`). Os binários entregues no pacote S22 Part 1-3 (`MuClient/IGC.dll` `22.13.0+13` e `MuClient/main.exe` `1.21.25.0`) ainda aguardam novo dump e validação cruzada via REA.
  - `zSources/GameServer/_port/` (`callgraph/`, `tools/`) e `zSources/ClientDLL/_port/` (`tools/`) são artefatos auxiliares de porting/engenharia reversa. Nem eles nem `zSources/dump/IGC_dump.dll` ou `MuClient/unpacked_main.exe` devem ser empacotados/distribuídos no cliente final de produção (`MuClient/` de entrega aos jogadores).
  - `wiki/` é a **base de conhecimento persistente** de todos os `.exe` e `.dll` (endereços, offsets, structs, hooks e evidências REA). Sempre inclua e priorize `wiki/` nas buscas de engenharia reversa, e não a empacote em produção.
  - `MuServer/7. ChatServer/` contém os dados/configurações (`config.ini`, `Data/`); o código-fonte do ChatServer está em `zSources/ChatServer/ChatServer.vcxproj` (gera `C:\MuServer\7. ChatServer\IGC.ChatServer.exe`).
  - `MuServer/` no repositório armazena os dados/configurações versionados (sem os `.exe` no Git); o diretório oficial de **saída e execução** do servidor é **`C:\MuServer\`** (cada projeto compilado tem seu `<OutDir>`/`<PostBuildEvent>` gravando o `.exe` em sua respectiva pasta dentro de `C:\MuServer\`).
  - **Regra obrigatória de entrega e verificação em `C:\MuServer\`:** sempre que qualquer arquivo em `MuServer/` (configs, XML, INI, scripts Lua, dados) ou código C++ de `GameServer`/`DataServer`/`ConnectServer`/`ChatServer` for alterado, sincronize/recompile para `C:\MuServer\` e execute `powershell -NoProfile -ExecutionPolicy Bypass -File "Tools\Sync-MuServer.ps1"` (com `-Build` quando houver alteração C++) para verificar integridade (SHA-256 dos dados e presença/consistência dos 10 `.exe` em cada pasta).

---

## 2. Mapa Rápido do Projeto

| Área | Caminho Principal | Arquivos-Chave / Observações |
| :--- | :--- | :--- |
| **Solutions VS** | `zSources/*.sln` | `IGC_Server_Suite_9.5.sln`, `GameServer.sln`, `DataServer.sln`, `ConnectServer.sln`, `IGC_DLL.sln` |
| **GameServer (x64)** | `zSources/GameServer/` | `GameServer.cpp`, `GameMain.cpp`, `ProtocolCodes.h`, `protocol.cpp`, `DSProtocol.cpp`, `EDSProtocol.cpp`, `SProtocol.cpp`, `LuaApi.cpp`, `LuaPlugin.cpp`, `LuaSkill.cpp`, `LuaBag.cpp`, `LuaExecutor.cpp`, `MuLua.cpp` |
| **DataServer (x64)** | `zSources/DataServer/` | `DataServer.cpp`, `Config.cpp`, `ProtocolCore.cpp`, `DSprotocol.cpp`, `DSprotocol2.cpp`, `DSprotocolExt*.cpp`, `EDSprotocol.cpp`, `Sprotocol.cpp`, `Fprotocol.cpp`, `Query.cpp` |
| **ConnectServer** | `zSources/ConnectServer/` | `ConnectServer.cpp`, `protocol.cpp`, `ServerData.cpp`, `Config.cpp`, `IOCP.cpp`, `wsUdp.cpp` |
| **ClientDLL (Win32)** | `zSources/ClientDLL/` | `dllmain.cpp`, `MainPatch.cpp`, `ProtocolParse.cpp`, `GameProtocol.cpp`, `HookManager.cpp`, `Engine.cpp`, `Config.cpp`, `ServerInfo.cpp`, `LuaManager.cpp`, `LuaGame*.cpp`, `LuaUI*.cpp`, `CustomMap.cpp`, `CustomMonster.cpp` |
| **Dump / Referência S22** | `zSources/dump/IGC_dump.dll` | Dump REA base Part 1-1 (`22.1.1.0 S`, base `0x10CF0000`) usado com REA para atualizar `zSources/IGC_DLL.sln` (`ClientDLL`) |
| **Main Desempacotado S22** | `MuClient/unpacked_main.exe` | Dump desempacotado base Part 1-1 (~96,22 MB) usado com REA (pendente re-dump para `main.exe` `1.21.25.0` Part 1-3) |
| **Wiki de Binários (.exe/.dll)** | `wiki/` | `INDEX.md`, `TEMPLATE.md`, `IGC_DLL.md`, `Main_EXE.md`, `GameServer_EXE.md`, `DataServer_EXE.md`, `ConnectServer_EXE.md` — consultar antes do REA e atualizar a cada descoberta |
| **Configs do Servidor** | `MuServer/` | `1. DataServer/config.ini`, `1. DataServer_BattleCore/config.ini`, `2. ConnectServer/ServerList.xml`, `2. ConnectServer/Config.ini`, `3..9. GameServer_*/GameServer.ini`, `7. ChatServer/config.ini` |
| **Dados & Scripts Server** | `MuServer/Data/` | `Common.ini`, `MapServerInfo.xml`, `Plugins/PluginSettings.ini`, `Scripts/` (Lua 5.4.8), `Plugins/LuaAPI/` |
| **Banco de Dados (SQL)** | `Database/` | `00..08_*.sql` + `Install-Databases.ps1` + `README.md` — scripts idempotentes SQL Server 2012+ para `MuOnline`, `Events`, `Ranking`, `BattleCore` e `Me_MuOnline` |
| **Cliente & Scripts UI/Game** | `MuClient/` | Cliente S22 Part 1-3 (`main.exe` `1.21.25.0`, `IGC.dll` `22.13.0+13`, `Game Launcher.exe` `1.12.1.3`), `config.ini`, `Data/Custom/Scripts/UI/` (`.usc`), `Data/Custom/Scripts/Game/` (`.gsc`) |

---

## 3. Build e Comandos (`MSBuild.exe` / PowerShell)

### Matriz dos Projetos `.vcxproj`

| Projeto | Plataforma Obrigatória | Runtime Library | Macros / Padrões Críticos | Saída |
| :--- | :--- | :--- | :--- | :--- |
| `zSources/GameServer/GameServer.vcxproj` | `x64` | `/MT` (Debug e Release) | `GAMESERVER_UPDATE=2201`, `GAMESERVER_VERSION "22.1.1.0"`, CallingConvention `FastCall` (`/Gr`), Lua 5.4.8 compilada via `..\Library\lua54\lua54_lib.c` + `LuaCompat54.h`, `WarningLevel=TurnOffAllWarnings` | `IGC.GameServer.exe` (Debug) / `IGC.GameServer_R.exe` (Release) |
| `zSources/DataServer/DataServer.vcxproj` | `x64` | `/MT` (Debug e Release) | `DATASERVER_VERSION "22.1.1.0"`, `stdcpp17`, Release usa `Optimization=Disabled` e define `EF`, vincula `cryptlib.lib` Release x64, ODBC (`odbc32.lib`, `odbccp32.lib`) | `IGC.DataServer.exe` |
| `zSources/ConnectServer/ConnectServer.vcxproj` | `x64` ou `Win32` | `/MTd` (Debug) / `/MT` (Release) | `CONNECTSERVER_VERSION "21.2.3.4 S"`, Pugixml compilado direto | `IGC.ConnectServer.exe` |
| `zSources/ClientDLL/IGC_DLL.vcxproj` | **`Win32` (obrigatório)** | **`/MD` em Debug e Release** | `UseDebugLibraries=false`, `NDEBUG`, `IGCS9_EXPORTS`, LuaJIT x86 estático (`lua51.lib`) via `CustomBuild` (`BuildLuaJIT.ps1`), MinHook C sem PCH, GLee + FreeType + Crypto++ | `IGC.dll` |

### Armadilhas de Build (Leia antes de compilar)

1. **`OutDir` e espelhamento do servidor em `C:\MuServer\`:** os 3 projetos do servidor (`DataServer`, `ConnectServer`, `GameServer`) já definem `<OutDir>` dentro de `C:\MuServer\` (`1. DataServer\`, `2. ConnectServer\`, `3. GameServer_Regular\`) e possuem `<PostBuildEvent>` para espelhar `IGC.DataServer.exe` para `1. DataServer_BattleCore\` e `IGC.GameServer_R.exe` para `4..9. GameServer_*`. Já `zSources/ClientDLL/IGC_DLL.vcxproj` define `<OutDir>..\..\MuClient\</OutDir>`, gravando `IGC.dll` diretamente em `MuClient\`.
2. **Toolset `v143` vs BuildTools (`vswhere`):** `-latest` pode selecionar o BuildTools sem o toolset `v143` (erro `MSB8020`); selecione a instância do VS que contém `PlatformToolsets\v143` (ex.: `C:\Program Files\Microsoft Visual Studio\18\Enterprise\MSBuild\Current\Bin\MSBuild.exe`) ou use `Tools\Sync-MuServer.ps1 -Build`.
3. **Não altere `IntDir` na `ClientDLL`:** `zSources/Library/LuaJIT/BuildLuaJIT.ps1` valida estritamente que `-BuildRoot` seja `zSources\ClientDLL\<Configuration>\LuaJIT` e depende de `$(VCInstallDir)Auxiliary\Build\vcvars32.bat`.
4. **Adição de novos arquivos C++:** os `.vcxproj` listam arquivos explicitamente. Sempre adicione novos `.cpp`/`.h` no `.vcxproj` correspondente e inclua `#include "stdafx.h"` no topo dos `.cpp` (exceto fontes C sem PCH como `..\Library\MinHook\src\*.c` e `..\Library\lua54\lua54_lib.c`).

### Comandos Prontos (PowerShell 5.1)

```powershell
# Compilar servidor (Release|x64) -> C:\MuServer\..., copiar dados de MuServer\ e validar SHA-256 + 9 .exe
powershell -NoProfile -ExecutionPolicy Bypass -File "Tools\Sync-MuServer.ps1" -Build

# Apenas sincronizar alteracoes de MuServer\ -> C:\MuServer\ e verificar integridade
powershell -NoProfile -ExecutionPolicy Bypass -File "Tools\Sync-MuServer.ps1"

# MSBuild direto (garantindo toolset v143)
$msbuild = & "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe" -all -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -find "MSBuild\**\Bin\MSBuild.exe" | Where-Object {
    $root = Split-Path (Split-Path (Split-Path $_ -Parent) -Parent) -Parent
    Get-ChildItem -Path (Join-Path $root "Microsoft\VC") -Filter "v143" -Directory -Recurse -ErrorAction SilentlyContinue | Select-Object -First 1
} | Select-Object -First 1

# Server (saida configurada em C:\MuServer\ + PostBuildEvent para as demais pastas)
& $msbuild "zSources\DataServer\DataServer.vcxproj" /m /p:Configuration=Release /p:Platform=x64
& $msbuild "zSources\ConnectServer\ConnectServer.vcxproj" /m /p:Configuration=Release /p:Platform=x64
& $msbuild "zSources\GameServer\GameServer.vcxproj" /m /p:Configuration=Release /p:Platform=x64

# ClientDLL (Win32 Release - nunca usar x64)
& $msbuild "zSources\ClientDLL\IGC_DLL.vcxproj" /m /p:Configuration=Release /p:Platform=Win32 /p:OutDir="$PWD\MuClient\"
```

---

## 4. Invariantes Críticos (Não Quebrar)

1. **ABI da `ClientDLL` (`IGC.dll` ↔ `main.exe`):**
   - Nunca mude `IGC_DLL.vcxproj` para `/MDd` ou `_DEBUG`. O `main.exe` passa `std::string` em layout Release pelos hooks; `Debug|Win32` mantém `/MD` e `NDEBUG` propositalmente para compatibilidade binária.
   - Em `zSources/ClientDLL/dllmain.cpp`, `InitThread` aguarda `MAIN_INIT_CHECK` (`0x0205DFEC`) tornar-se `0x32` (após unpack do protetor do `main.exe`) antes de chamar `Setup()`. Não remova esse aguardo nem reordene `Setup()` sem validar os hooks.

2. **Protocolo de Rede Season 22:**
   - Os opcodes C2S/S2C do Season 22 (base Part 1-1 em `zSources/`, dados/cliente em Part 1-3) foram remapeados em relação à base 9.5 — consulte `zSources/GameServer/ProtocolCodes.h` como referência canônica.
   - Qualquer mudança de struct ou opcode de pacote deve ser mantida em paridade estrita (tamanhos, alinhamento/packing e endianness) entre `ClientDLL`, `GameServer`, `DataServer` e `ConnectServer`.

3. **Dois Runtimes Lua Incompatíveis:**
   - **`GameServer`** usa **Lua 5.4.8** (`zSources/Library/lua54/`).
   - **`ClientDLL`** usa **LuaJIT** (compatível com **Lua 5.1**).
   - Nunca use recursos exclusivos de Lua 5.4 (atributos `<const>`/`<close>`, divisão inteira `//`, operadores bitwise nativos `& | ~ << >>`, `utf8.*`) em scripts de `MuClient/Data/Custom/Scripts/`.
   - Nos scripts de `MuClient/Data/Custom/Scripts/Game/` (`Maps/`, `Monsters/`), o estado Lua é compartilhado entre scripts do mapa e recriado a cada troca de mapa: mantenha variáveis em `local` no escopo de arquivo, não em globais.

4. **Sincronização de Portas, `ServerCode` e `MapServerInfo.xml`:**
   - `ServerCode`, `IP` e `GameServerPort` devem permanecer idênticos entre `MuServer/<GS>/GameServer.ini`, `MuServer/2. ConnectServer/ServerList.xml` e `MuServer/Data/MapServerInfo.xml`.
   - `9. GameServer_BattleCore` (`ServerCode=480`, `GameServerPort=56120`) deve apontar para `1. DataServer_BattleCore` (`JoinServerPort=56770`, `DataServerPort=56760`, `ExDBPort=-1`) e manter `ConnectServerPort=55667` (UDP).

5. **Regras de XML, INI e Segurança:**
   - **XML:** nunca adicione comentários dentro de tags XML (`STRICTLY NO COMMENTS INSIDE TAGS`).
   - **Encoding:** mantenha `MuServer/7. ChatServer/config.ini` em **UTF-8 sem BOM** (`LanguageCodepage = 65001`).
   - **Segredo / Produção:** não exponha chaves reais de produção (`LuaUIScriptKey`, `LuaGameScriptKey`, senhas SQL) e não distribua `.lua` não criptografado em cliente de produção (apenas `.usc` / `.gsc` / `.lsc`).

---

## 5. Fluxo de Atualização via REA e Base de Conhecimento (`wiki/`)

- **Consultar `wiki/` antes de analisar (obrigatório):** antes de abrir qualquer `.exe` ou `.dll` no REA ou procurar manualmente endereços, offsets, hooks, structs ou opcodes, consulte `wiki/INDEX.md` e a página do binário correspondente (`wiki/IGC_DLL.md`, `wiki/Main_EXE.md`, `wiki/GameServer_EXE.md`, `wiki/DataServer_EXE.md`, `wiki/ConnectServer_EXE.md`) para reaproveitar o que já foi localizado.
- **Salvar toda descoberta na `wiki/` (obrigatório):** toda informação nova ou confirmada relacionada a qualquer `.exe` ou `.dll` (endereços VA/RVA, image base, assinaturas, structs/offsets, vtables, hooks/patches, opcodes, exports/imports, funções virtualizadas, Evidence IDs do REA e mapeamento para `zSources/`) deve ser salva imediatamente na página correspondente em `wiki/` seguindo `wiki/TEMPLATE.md`.
- **Escalabilidade por módulos:** quando a página de um binário crescer (ex.: `ProtocolParse`, `CustomMap`, `LuaUI`, `MainPatch`), crie subpáginas em `wiki/<Binario>/<Modulo>.md` e registre o link em `wiki/INDEX.md` e na página pai.
- **Alvo de referência para `IGC_DLL.sln`:** sempre que uma tarefa envolver atualizar, portar ou validar comportamentos de `zSources/IGC_DLL.sln` (`zSources/ClientDLL/`) contra o binário S22 de referência, utilize a skill **`reverse-engineer-anything` (REA)** tendo `zSources/dump/IGC_dump.dll` como alvo da DLL e `MuClient/unpacked_main.exe` como alvo de confirmação no cliente.
- **Validação cruzada obrigatória em `MuClient/unpacked_main.exe`:** sempre que analisar ou atualizar funções, hooks, patches de memória, offsets de structs ou chamadas de protocolo em `zSources/ClientDLL/` (`IGC.dll`) a partir de `zSources/dump/IGC_dump.dll`, **confirme o lado alvo diretamente em `MuClient/unpacked_main.exe` via REA** (`open_binary`), validando endereço exato (VA/RVA), bytes/prólogo originais, assinatura, calling convention e offsets de struct no cliente antes de consolidar a mudança. Salve os resultados confirmados em `wiki/IGC_DLL.md` (lado DLL) e `wiki/Main_EXE.md` (lado `main.exe` / `unpacked_main.exe`).
- **Abordagem summary-first no REA:**
  - Use ferramentas target-free (`inspect_pe_imports`, `inspect_native_exports`, `inspect_pe_load_config`, `inspect_pe_resources`) quando inspeções estruturais de PE bastarem.
  - Para engenharia reversa profunda, abra o binário com `open_binary` em `zSources/dump/IGC_dump.dll` e navegue com `binary_overview`, `list_procedures`, `analyze_function` (paginando facetas via `inspect_analysis_view` com `parent_evidence_id`) e `match_native_functions` / `compare_functions` ao comparar `IGC_dump.dll` com a `IGC.dll` compilada a partir de `zSources/IGC_DLL.sln`.
- **Rastreabilidade de endereços:** preserve a convenção já adotada em `zSources/ClientDLL/` anotando os endereços do dump (base `0x10D10000`, ex.: `// dump 10D71BD0` ou `// S22 IGC_dump.dll sub_...`) junto às funções, estruturas e hooks atualizados.
- **Separação de evidências e ABI:** distinga observações estáticas recuperadas do dump (endereços, pseudocódigo, structs, constantes) de inferências ou decisões de reconstrução; mantenha estritamente a ABI `Win32` + `/MD` + `NDEBUG` e valide a compilação de `zSources/ClientDLL/IGC_DLL.vcxproj` com `MSBuild.exe` (`/p:Platform=Win32`) após cada alteração.

---

## 6. Verificação Pós-Alteração

- **Alterações em C++ (`zSources/`):** compile o(s) `.vcxproj` afetado(s) via `MSBuild.exe` com a plataforma correta (`x64` para módulos server indo para `C:\MuServer\`, `Win32` para `IGC_DLL.vcxproj` com `/p:OutDir="..."`), garantindo `0` erros. Para módulos do servidor, finalize com `Tools\Sync-MuServer.ps1 -Build` (ou `Sync-MuServer.ps1` após o build) para confirmar a atualização dos `.exe` em todas as pastas de `C:\MuServer\`.
- **Sincronização obrigatória de `MuServer/` → `C:\MuServer\`:** sempre que alterar qualquer arquivo dentro de `MuServer/` (configs, XML, INI, scripts Lua, dados) ou compilar projeto server, execute `powershell -NoProfile -ExecutionPolicy Bypass -File "Tools\Sync-MuServer.ps1"` e garanta `0` ausentes/divergentes (SHA-256) e todos os 10 `.exe` válidos em `C:\MuServer\`.
- **Alterações em XML/INI:** valide a integridade sintática do XML (sem comentários dentro de tags) e confira paridade de portas, `ServerCode` e `ClientVersion`/`ClientSerial`.
- **Alterações em Lua:** confira compatibilidade com a versão alvo (**5.4.8** no servidor vs **LuaJIT/5.1** no cliente).
- **Descobertas em `.exe` / `.dll`:** confirme que hooks/endereços da `IGC.dll` foram validados contra `MuClient/unpacked_main.exe` via REA quando aplicável, e que todos os novos endereços, offsets, structs, hooks e evidências REA foram salvos na página correspondente em `wiki/` (`wiki/IGC_DLL.md`, `wiki/Main_EXE.md`, etc.) e indexados em `wiki/INDEX.md`.
- **Commit e Push ao finalizar:** após validar builds/testes e revisar `git status`, faça commit seletivo dos arquivos modificados/criados da tarefa (sem logs/caches/arquivos temporários de runtime) e execute `git push origin main`.
