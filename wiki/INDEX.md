# Wiki Técnica de Binários (`.exe` e `.dll`) — MU Online S22 Part 1-3

Base de conhecimento persistente com endereços, RVAs, structs, offsets, hooks, opcodes e evidências de engenharia reversa (REA) já localizadas nos executáveis e DLLs do projeto.

> **Regra de ouro:** **Consulte esta wiki antes de abrir qualquer binário no REA** e **registre aqui toda nova descoberta** relacionada a `.exe` ou `.dll` imediatamente após localizá-la.

---

## Índice de Binários

| Binário | Versão / Arquitetura | Image Base | Projeto C++ (`zSources/`) | Página da Wiki | Status |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `zSources/dump/IGC_dump.dll` ↔ `MuClient/IGC.dll` | `22.13.0+13` (`Win32` x86, S22 Part 1-3) | `0x12590000` (`?Init@@YAHXZ` RVA `0xA4F80`, SHA-256 `513f57e8...`) | `zSources/IGC_DLL.sln` (`ClientDLL/`) | [IGC_DLL.md](IGC_DLL.md) | **Portado para `main.exe 1.21.28.0`:** `957/957` offsets atualizados (`799` alterados), `IGC.dll` SHA-256 `8f2238bb...` |
| `MuClient/main.exe` ↔ `MuClient/unpacked_main.exe` | `1.21.28.0` (`Win32` x86, S22 Part 1-3; `unpacked_main.exe` ~96,35 MB) | `0x00400000` (SHA-256 `1b800120...`) | Hooks em `zSources/ClientDLL/` | [Main_EXE.md](Main_EXE.md) | **Validado (`1.21.28.0`):** `957/957` offsets, `0` mudanças de opcode, `MAIN_INIT_CHECK 0x02099FF8`, loopback `0x0105DE0E`, `CAMERA_MAIN_ANGLE_X 0x01DA6C60` |
| `IGC.GameServer(_R).exe` | `22.1.1.0` / `2201` (`x64`) *(dados `MuServer/` em Part 1-3)* | `0x140000000` *(dump `0x140...`)* | `zSources/GameServer.sln` (`GameServer/`) | [GameServer_EXE.md](GameServer_EXE.md) | Inicial (referências principais do código) |
| `IGC.DataServer.exe` | `22.1.1.0` (`x64`) *(dados `MuServer/` em Part 1-3)* | `0x140000000` *(padrão x64)* | `zSources/DataServer.sln` (`DataServer/`) | [DataServer_EXE.md](DataServer_EXE.md) | Esqueleto pronto |
| `IGC.ConnectServer.exe` | `21.2.3.4 S` (`x64` / `Win32`) | `0x140000000` *(dump `0x140...`)* | `zSources/ConnectServer.sln` (`ConnectServer/`) | [ConnectServer_EXE.md](ConnectServer_EXE.md) | Inicial (entrada e timers mapeados) |
| `IGC.ChatServer.exe` | `Season 22` (`x64`) | `0x140000000` *(padrão x64)* | `zSources/ChatServer/ChatServer.vcxproj` | [ChatServer_EXE.md](ChatServer_EXE.md) | **Validado (`1.21.28.0`):** protocolo ExDB/cliente, filtro XML, log SQL ODBC assíncrono |

---

## Modelo e Organização

- **Template padrão:** [TEMPLATE.md](TEMPLATE.md) — use este modelo ao criar novas páginas ou subpáginas.
- **Subpáginas por módulo:** quando uma página principal ficar extensa (ex.: `ProtocolParse`, `CustomMap`, `LuaUI`, `MainPatch`, `ObjCalCharacter`), crie uma subpágina em `wiki/<Binario>/<Modulo>.md` (por exemplo, `wiki/IGC_DLL/ProtocolParse.md`) e adicione o link na tabela acima ou na página do binário pai.

---

## Legenda de Origem e Confiança

| Tag | Significado |
| :--- | :--- |
| `Observado (REA/Dump)` | Endereço, pseudocódigo, struct ou constante observada diretamente no binário via REA. |
| `Confirmado (Código C++)` | Endereço/comportamento já documentado e validado nos fontes de `zSources/`. |
| `Virtualizado/Emulado` | Função protegida/virtualizada no dump (ex.: VM/themida/protetor) cuja lógica foi recuperada por emulação ou reconstruída. |
| `Inferido/Pendente` | Hipótese ou comportamento parcial que ainda precisa de validação adicional. |
