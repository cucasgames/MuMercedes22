# Main_EXE (`MuClient/main.exe`)

Catálogo de endereços, estruturas, offsets e pontos de hook do executável principal do cliente **MU Online Season 22 Part 1-3** (endereços confirmados abaixo referem-se ao dump `unpacked_main.exe` da base Part 1-1).

---

## Metadados do Binário (Season 22 Part 1-3 — `1.21.28.0` Atual)

- **Arquivo empacotado (produção — S22 Part 1-3):** `MuClient/main.exe` (`1.21.28.0`, 37.049.856 bytes, SHA-256 `A5B008D392B3865F92DD42379CB8887E3D06EAC6174E57E732A2E9745C0ABFF0`)
- **Arquivo desempacotado (alvo REA/SigMaker atual — Scylla dump limpo):** `MuClient/unpacked_main.exe` (`1.21.28.0`, 101.033.984 bytes, SHA-256 `1B800120470E9C8EDDEEC97AB4E2FAA390014082CDE1629607A00397D2701D71`)
- **Dump anterior preservado localmente:** `MuClient/unpacked_main_old.exe` (`1.21.25.0`, 101.004.288 bytes)
- **Arquitetura / ABI:** `Win32` (x86), `ImageBase = 0x00400000`, `SizeOfImage = 0x10225000`, ABI Release `/MD`
- **Seções principais (`1.21.28.0`):** `.text` VA `0x00401000` (VSize `0x1951000`, Raw `0x1950A00`), `.rdata` VA `0x01D52000` (VSize `0x344000`, Raw `0x340000`), `.data` VA `0x02096000` (VSize `0xA1F7000`, Raw `0x37400`)
- **Validação cruzada `1.21.25.0` → `1.21.28.0`:**
  - **Offsets (`zSources/ClientDLL/`):** **`957 / 957`** resolvidos e aplicados (`799` alterados, `158` inalterados; `0` ausentes, `0` ambíguos, `0` duplicatas, `0` violações de monotonicidade em `854` entradas `.text`).
  - **Opcodes S2C / C2S:** **`0` mudanças** entre `1.21.25.0` e `1.21.28.0`:
    - `CStreamPacketEngine::Init`: `0x00AD2D20` → **`0x00AD2DDD`** (`944 / 944` callers, `0` head diffs)
    - `SetHeadSub`: **`0x0069D06E`** (`63 / 63` callers, `0` diffs)
    - Switch S2C `ProtocolCore`: `0x01054F5C` → **`0x010550A4`** (`188 / 188` heads, jump table `0x0105BC54` → **`0x0105BD9C`**, delta `+0x148`, `0` anomalias)
  - **Pontos-chave confirmados em `unpacked_main.exe 1.21.28.0`:**
    - `MAIN_INIT_CHECK`: **`0x02099FF8`** (inalterado; stock `b'2446=\x00\x00\x00BGRero243fydEBGR'`, primeiro byte `0x32`)
    - Loopback `127.0.0.1` bypass (`MainPatch.cpp`): **`0x0105DE0E`** (`75 20` → `EB 20`, antes `0x0105DCC6`)
    - `MAINPATCH_TEXT_END` (`MainPatch.cpp:159`): mantido em **`0x01D51FFD`** (`0x00401000 + VSize 0x1951000 - 3`)
    - `CAMERA_MAIN_ANGLE_X`: `0x01DA6C30` → **`0x01DA6C60`** (`+0x30`, única entrada `.rdata` deslocada; tabela float de 32 bytes idêntica)
    - `ModelLookup`: **`23 / 23`** assinaturas em conformidade exata (`RangeLast[2]` inalterado em `34520` / `0x86D8` @ `0x00A0273C`)
    - `MAIN_CREATE_MONSTER_HOOK`: **`0x0115FE8B`** (antes `0x0115FD3E`)
    - Slots IAT `opengl32.dll` / `kernel32.dll`: todos inalterados (`delta = 0`)
    - Globais `.data` / `.bss`: todos inalterados (`delta = 0`), incluindo `MAIN_FOG_DENSITY` (`0x0209A608`), `MAIN_FOG_COLOR` (`0x0209A60C`), `MAIN_BOID_OBJECTS` (`0x0C271590`), `MAIN_AMBIENT_OBJECTS` (`0x0C27AF50`), `MAIN_CONNECTION_CLOSED_FLAG` (`0x0C280670`) e `0x0B931FB8`

### Histórico — `1.21.25.0` (Season 22 Part 1-3 anterior)

- **Arquivo empacotado:** `MuClient/main.exe` (`1.21.25.0`, 36.819.296 bytes / ~35,11 MB, SHA-256 `7e05989a...`)
- **Arquivo desempacotado:** `MuClient/unpacked_main.exe` (`1.21.25.0`, 101.004.288 bytes / ~96,33 MB, SHA-256 `7a508f2aee6e693e1f8adb7cfc8943fc622e2e02560e3350fb6d42513cfa2ffb`)
- **Arquitetura / ABI:** `Win32` (x86), `ImageBase = 0x00400000`, `EntryVA = 0x0172DB43`, `SizeOfImage = 0x10220000`, ABI Release `/MD`
- **Seções principais (`1.21.25.0`):** `.text` `0x00401000..0x01D51A00`, `.rdata` `0x01D52000..0x02091E00`, `.data` `0x02096000..0x020CD400`
- **Pontos-chave confirmados em `unpacked_main.exe 1.21.25.0`:**
  - `MAIN_INIT_CHECK`: `0x02099FF8` (`"22345"`, primeiro byte `0x32`; serial `"LORDMUSEASON22"` em `0x0209A000`)
  - Loopback `127.0.0.1` bypass (`MainPatch.cpp`): `0x0105DCC6` (`75 20` → `EB 20`, antes `0x010484CB`)
  - `CAMERA_MAIN_CHAT_CALL`: `0x014B11A1` (antes `0x01488718`), `CAMERA_MAIN_ANGLE_Z`: `0x0C280050` (antes `0x0C138DFC`), `CAMERA_MAIN_VIEW_DIR`: `0x0C280070`
  - `SkinShop.xdc` (`PlayerSkin.cpp` `#32`): hook `0x01148A3C` (15 bytes), done `0x011495EC`, next `0x01148A4B`, render `0x015F2DEC`
  - `CustomMonster` (`#33`): hook `0x0115FD3E`, next `0x0115FD4E`, done `0x0116D98F` (`[ebp-0x1714]` / `[ebp-0x170C]`)
  - `ModelView` (`#34`): hook único `0x0115F1C7`, retorno `0x0115F1CD`
  - `FrameLimiter`: hook `0x01663AA2`, period `0x01663ABD`, continue `0x01663AF1`, tick `0x0C2805F4` (`lpFrame - 0x958` / `lpFrame - 0x8CC`)
  - `CustomMap::MapNameHook`: hook `0x014BD23A`, `g_dwMapNameNext = 0x014BD240` (`0x014BD200..0x014BD205` trata mapa `0x93` ArcanaArchive; `0x014BD204` caía no meio de `push 0x1ad6`, pulando `mov ecx, 0x74751d0` e causando crash em `0x00F2D336` lendo `0x00000038`), `g_dwMapNameDone = 0x014BD274`
  - `ModelLookup` (`0x00A02693`): `cmp dword ptr [ebp + 8], 0x86D8` (imediato em `0x00A02696`: `D8 86 00 00`, limite superior `34520` na Part 1-3, antes `0x867D` / `34429`)
- **Proteção:** O `main.exe` inicia empacotado/protegido e realiza unpack em memória antes de `WinMain`.

### SigMaker e Atualização Automatizada de Offsets (`Tools/`)

Para atualizar `zSources/ClientDLL/` entre versões (ex.: `1.21.25.0` → `1.21.28.0`):

- **Ferramentas:**
  - `Tools/MainSigMaker.py` (Python 3 + `pefile` + `capstone`): subcomandos `generate`, `scan`, `apply`, `make-sig` e `opcodes`.
  - `Tools/MainSigDB.json`: banco de assinaturas mascaradas regenerado a partir do dump limpo `1.21.28.0` (`957` VAs: `844` `code_unique`, `10` `code_multi`, `95` `data_xref`, `6` `derived_data`, `2` `data_failed`).
  - `Tools/Update-MainOffsets.ps1`: wrapper PowerShell 5.1 (`-TargetExe`, `-CompareOpcodesFrom`, `-Apply`, `-Build`).
- **Resultados dos autotestes:**
  - `1.21.28.0 → 1.21.28.0`: **`954 / 957` (`99,69%`)** (`936` `EXACT`, `3` `BACKUP`, `6` `DERIVED`, `9` `DELTA`), `1` ambíguo (`0x0115FBB5`), `2` sem xref direto (`0x0C271590`, `0x0C27AF50`).
  - `1.21.25.0 → 1.21.25.0`: `953 / 957` (`99,58%`), `1` ambíguo (`0x0115FA68`), `3` sem xref direto (`0x0B931FB8`, `0x0C271590`, `0x0C27AF50`).
  - `1.21.25.0 → 1.21.17.0` (cross-version real): `874 / 957` (`91,33%`), `871 / 871` (`100,00%` de precisão, `0` erros, `0` ambíguos).
- **Uso ao receber `main.exe 1.21.28.0` desempacotado:**
  ```powershell
  powershell -NoProfile -ExecutionPolicy Bypass -File "Tools\Update-MainOffsets.ps1" -TargetExe "MuClient\unpacked_main_1_21_28.exe" -CompareOpcodesFrom "MuClient\unpacked_main.exe"
  ```
  Revise `Tools\offset_report.json` (especialmente `missing` e `ambiguous`), e então rode com `-Apply -Build` (e regenere `Tools\MainSigDB.json` com `--version 1.21.28.0` após validar).

### Tabelas Históricas (Base `1.21.17.0` / Part 1-1)

*As tabelas detalhadas abaixo preservam a rastreabilidade da base `1.21.17.0` (`unpacked_main.exe` anterior); todos os `962` endereços em `zSources/ClientDLL/` já foram remapeados para `1.21.25.0`.*

---

## Pontos de Sincronização e Globais Confirmados

| Endereço (VA) | Símbolo / Finalidade | Tipo / Valor | Origem / Status | Observações |
| :--- | :--- | :--- | :--- | :--- |
| `0x0205DFEC` | `MAIN_INIT_CHECK` | `BYTE` (`0x01` no arquivo, `0x32` após unpack) | `Observado (REA/Dump)` | Primeiro byte de versão do `main.exe`; `IGC.dll` faz polling em `InitThread` até virar `0x32` |

---

## Hooks Confirmados em `unpacked_main.exe`

### `ChatExt` (`zSources/ClientDLL/ChatExt.cpp` / `.h`) — Lote 1

| Endereço Alvo | Tipo | Bytes Originais / Patch | Handler (`IGC_dump.dll`) | Retorno | Observações |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `0x009C6AAB` | Patch byte | `0x78` (120) *(substitui `0x3C` de `MainPatch.cpp`)* | — | — | Limite de tamanho de chat/whisper |
| `0x009C5920` | Patch byte | `0x78` (120) | — | — | Limite de buffer de chat |
| `0x009C592F` | Patch byte | `0x78` (120) | — | — | Limite de buffer de chat |
| `0x009C6DC7` | Patch byte | `0x79` (121) | — | — | Comparação `cmp eax, 0x79` / `push 0x79` |
| `0x009C6DCB` | Patch byte | `0x79` (121) | — | — | Limite `push 0x79` |
| `0x00835021` | `JMP` hook | `E9 ...` | `ChatSendHook1` (`0x10D4ED60`) | `0x00835073` | Envio estendido (`ebp - 0xA4`) |
| `0x009C5C71` | `JMP` hook | `E9 ...` | `ChatRecvLenHook` (`0x10D4ED30`) | `0x009C5C7F` | Cálculo seguro de comprimento (`GetChatTextLength`) |
| `0x009C6046` | `JMP` hook | `E9 ...` | `ChatRecvCopyHook` (`0x10D4ED80`) | `0x009C6050` | Cópia de mensagem recebida (`CopyChatText`) |
| `0x009C7BE3` | `JMP` hook | `E9 ...` | `ChatSendHook2` (`0x10D4EDA0`) | `0x009C7C26` | Segundo caminho de envio estendido (`ebp - 0x74`) |

### `PlayerSkin` (`zSources/ClientDLL/PlayerSkin.cpp` / `.h`) — Lote 2

Todos os 4 hooks confirmados byte a byte em `MuClient/unpacked_main.exe` (com `IGC.dll` carregada em `0x10F10000`, delta `+0x220000` sobre `IGC_dump.dll`):

| Endereço Alvo | Tipo | Destino (`IGC_dump.dll`) | Retorno / Original | Observações |
| :--- | :--- | :--- | :--- | :--- |
| `0x0113622E` | `JMP` hook | `ChangeCharacterExtHook` (`0x10D498C0`) | `0x01136233` | Intercepta `ChangeCharacterExt` após prólogo (`push ebp; mov ebp, esp; push -1`) |
| `0x01124C70` | `CALL` hook | `RenderEquipCallHook` (`0x10D4A640`) | `0x0115A4A6` | Substitui chamada de renderização de equipamento; salva `g_lpLastRenderedChar` |
| `0x01133518` | `JMP` hook | `PostMonsterRenderHook` (`0x10D498F0`) | `0x0113351D` | Pós-render de monstro (alvo também usado por `CustomMonster.cpp` `g_dwMonsterRenderDone`); lê flag em `[ebp-0x989]` e restaura `ecx = 0x020913A0` |
| `0x011520C3` | `JMP` hook | `CalcAttackSpeedHook` (`0x10D49690`) | `0x011520C9` | Cálculo de velocidade de ataque/animação (`sub esp, 0x1C` no trampolim) |

#### Funções e Offsets de Structs do Cliente (`unpacked_main.exe`) Usados pelo `PlayerSkin`

| Endereço / Offset | Papel no `main.exe` | Origem / Status | Observações |
| :--- | :--- | :--- | :--- |
| `0x0069BD81` | `GetCharacterClientManager()` (`__cdecl`) | `Observado (REA/Dump)` | Retorna instância do gerenciador de personagens |
| `0x006DF2A0` | `FindCharacterByKey(key)` (`__thiscall`) | `Observado (REA/Dump)` | Resolve `CHARACTER*` a partir de `iKey` |
| `0x006A37D2` | `GetModelManager()` (`__cdecl`) | `Observado (REA/Dump)` | Retorna gerenciador de `BMD` |
| `0x00C2E987` | `GetModel(modelId)` (`__thiscall`) | `Observado (REA/Dump)` | `0x0A94` (`2708`) = `MODEL_PLAYER`, `0x0AE9` (`2793`) = base `MODEL_ITEM` |
| `0x0115204F` | `DecodeItemLevel(bits)` (`__cdecl`) | `Observado (REA/Dump)` | Converte 3 bits de nível no CharSet |
| `0x01137373` | `DecodeWingCharSet(charSet, lpChar)` (`__cdecl`) | `Observado (REA/Dump)` | Decodifica wing/cape para `lpChar + 0x21AC` |
| `0x01077410` | `RenderPartObject(...)` (`__cdecl`, 12 args) | `Observado (REA/Dump)` | Renderiza arma/wing no bone vinculado |
| `0x020913A0` | Instância global (`ecx`) pós-render | `Observado (REA/Dump)` | Restaurada antes do retorno `0x0113351D` |
| `CHARACTER` offsets | `+0x0E` Live (`BYTE`), `+0x14E` MonsterType (`short`), `+0x19B4`/`+0x1DB0`/`+0x21AC` Parts (`0x3FC` stride, wing em `+0x21AC`, scale `+0x14`), `+0x3297` Kind (`1`), `+0x32B8` Obj.Type (`DWORD`) | `Observado (REA/Dump)` | Validados em `CalcAttackSpeedHook`, `IsPlayerSkin`, `DecodeEquipment` e `RenderEquipment` |
| `OBJECT` / `BMD` offsets | `OBJECT+0x5C` Model (`int`), `OBJECT+0x318` BoneTransform (`float*`); `BMD+0x22` NumBones (`short`), `+0x26` NumActions (`short`), `+0x2C` Bones (`Bone_t*`, stride `0x8C`), `+0x30` Actions (`+0x08` NumKeys `short`) | `Observado (REA/Dump)` | Validados em `ResolveModelLinks` e `RenderEquipment` |

### `CharacterInfo` (`btNotAddMasterLevelToLevel`) e Patches Locais — Lote 3

Todos os 4 alvos de `call 0x007423A1` (`GetLevel` de `CHARACTER_ATTRIBUTE*`) e o patch de nível `W` confirmados em `MuClient/unpacked_main.exe`:

| Endereço Alvo | Bytes Originais (`unpacked_main.exe`) | Destino / Patch | Observações |
| :--- | :--- | :--- | :--- |
| `0x0090A4E1` | `e8 bb 7e e3 ff` (`call 0x007423A1`) | `CCharacterInfo::GetShownLevel` (`0x10CFADB0`) | 1º ponto de `PatchNotAddMasterLevel` |
| `0x009844AC` | `e8 f0 de db ff` (`call 0x007423A1`) | `CCharacterInfo::GetShownLevel` (`0x10CFADB0`) | 2º ponto de `PatchNotAddMasterLevel` |
| `0x00995A53` | `e8 49 c9 da ff` (`call 0x007423A1`) | `CCharacterInfo::GetShownLevel` (`0x10CFADB0`) | 3º ponto de `PatchNotAddMasterLevel` |
| `0x00996877` | `e8 25 bb da ff` (`call 0x007423A1`) | `CCharacterInfo::GetShownLevel` (`0x10CFADB0`) | **4º ponto adicionado no Lote 3** (faltava em `CharacterInfo.cpp`) |
| `0x01024319` | `25 00 00 00 ff c1 e8 18` | `SetByte` `0x0102431C/1D/20` (`MainPatch.cpp`) | Correção local da máscara/shift do nível `W` (mantida) |
| `0x010484CB` | `75 20` (`jne 0x010484ED` em `CWsctlc::Connect` `0x01048427`) | `MemSet(0x010484CB, ASM_JMPS, 1)` (`EB 20`, `jmp short 0x010484ED`, `MainPatch.cpp`) | Correção local: `0x010484C4..0x010484E8` rejeita explicitamente `127.0.0.1` (`7F 00 00 01`) retornando `FALSE` antes de chamar `connect()` |

### Hooks Virtualizados (`CustomMap` `.xtt`/`.xap`/`.xbj`) — Fronteira Protegida

Confirmados em `MuClient/unpacked_main.exe` apontando para wrappers `.text` que saltam diretamente para `.winlice` na `IGC_dump.dll` (leitores nativos `.att`/`.map`/`.obj` do `main.exe` mantidos):

- `0x014A2EF1`: `JMP` → `0x10F274D0` (`IGC_dump.dll` `0x10D074D0`, string próxima `'%s file not found.'`, `.xtt`/`.att`)
- `0x014A2A6E`: `JMP` → `0x10F27930` (`IGC_dump.dll` `0x10D07930`, `.xap`/`.map`)
- `0x014B3795`: `JMP` → `0x10F27B40` (`IGC_dump.dll` `0x10D07B40`, string próxima `'%s file not found.'`, `.xbj`/`.obj`)

---

## Sistemas de Log Confirmados em `unpacked_main.exe`

| Sistema / Arquivo | Endereços (VA) / Xrefs | Detalhes |
| :--- | :--- | :--- |
| **`CErrorReport` (`MuError.log`)** | Objeto `g_ErrorReport` em `0x0733D340`; `Create` `0x00FACECA` (`MuError.log` `0x01D67EE8`, xref `0x00FACE1B`; `MuError%d.log` `0x01D67F30`, xref `0x00FACF7D`); `Write` `0x00FADB10` (`__cdecl`: `Write(&g_ErrorReport, fmt, ...)`) | Logger principal do `main.exe`. Ex.: chamada em `0x010483A5` registra `"[Socket Closed][Clear PacketQueue]"` (`0x01D69FD0`). |
| **Crash / Minidump** | `CrashLog.txt` `0x01D67C14` (xref `0x00FABD9D`); `CrashLog_%d.txt` `0x01D67C24`; `crash_%04d%02d%02d_%02d%02d%02d.dmp` `0x01D66EC8`; RTTI `.?AVCCallStackDump@leaf@@` | Grava minidump e call stack em crashes. O uploader SFTP Webzen associado já é ignorado por `UploaderSkip` (`0x00FAC452` em `MainPatch.cpp`). |
| **EventPipe (`.\EventPipe.Log`)** | String `0x01DCF438` (xref `0x0061A01A`), objeto global `0x0C13E83C`, init `0x006222A0` | Log auxiliar interno do cliente para eventos de pipe. |
| **RTTI e classes internas** | `.?AVCHtmlLog@leaf@@`, `.?AVCMuRGReport@@` / `.?AVIRGReportObj@ResourceGuard@@`, `.?AVLogBase@@` / `.?AVLogContextExitor@@` / `.?AVLogNull@@`, `ConsoleWindowClass` `0x01D68530` (xref `0x00FB0CAB`) | Classes auxiliares de log HTML, ResourceGuard e logging nulo/desabilitado em Release; `ConsoleWindowClass` é apenas verificação de janela. |

---

## Confirmação de Protocolo — `unpacked_main.exe 1.21.28.0`

| Opcode / Handler | Endereço (VA) | Evidência Estática | Impacto no Servidor (`zSources/GameServer/`) |
| :--- | :--- | :--- | :--- |
| **S2C `0x31` (`ReceiveShopItemList`)** | `ProtocolCore` case `0x010559F5` → call `0x0104ED8D`..`0x0104F559` | `0x0104EDC5: mov dword ptr [ebp - 0x14ac], 7` (cabeçalho fixo de **7 bytes**); `byte [eax+4]` = `btType` (`0` = Shop/Warehouse, `3`/`5` = ChaosBox), `byte [eax+5]` = `btCount`, `byte [eax+6]` = `btTab` | `GCUserWarehouseSend` e `GCUserChaosBoxSend` em `protocol.cpp` atualizados de `PMSG_SHOPITEMCOUNT` (6 bytes) para `PMSG_SHOP_ITEM_LIST` (7 bytes). |
| **S2C `0x00` (`ReceiveChat`)** | `ProtocolCore` case `0x010556EB` → call `0x00FECFCF` | Recebe chat local/party/guild/aliança/gens com `headcode = 0x00`. | `PChatProc` em `protocol.cpp` força `lpChat->h.headcode = 0x00` (antes reenviava `0x53`, que o `ProtocolTranslate` mapeia para `0x81` no cliente!). |
| **S2C `0x02` (`ReceiveWhisper`)** | `ProtocolCore` case `0x01055707` → call `0x00FED6BF` | Handler de sussurro (`headcode = 0x02`). | `CGChatWhisperRecv` já envia `PHeadSetB(..., 0x02, ...)`. |
| **S2C `0x31` stride** | `ReceiveShopItemList` (`0x0104F436`) | `add eax, 0x10` (1 byte slot + 15 bytes `MAX_ITEM_INFO`). | Compatível com `1 + MAX_ITEM_INFO` (`16` bytes/slot). |
| **S2C `0x4C` (`ReceiveWarehouseMoney`)** | `ProtocolCore` case `0x0105762B` → call `0x0104C05F` | `+0x03` result, `+0x04` WarehouseMoney, `+0x08` InventoryMoney. | Mapeado por `S2C_WAREHOUSE_MONEY` (`0x35 -> 0x4C`). |
| **S2C `0x95` (`ReceiveWarehouseState`)** | `ProtocolCore` case `0x01057647` → call `0x0104C0DA` | `+0x03` state byte. | Mapeado por `S2C_WAREHOUSE_STATE` (`0x9F -> 0x95`). |
| **S2C `0xC5` (`ReceiveNpcTalk`)** | `ProtocolCore` case `0x010559D8` → call `0x0104CBBD` | Handler de resposta NPC Talk. | Mapeado por `S2C_NPC_TALK` (`0xA7 -> 0xC5`). |
| **S2C `0x4D:00/01` (`MapServerMove` / `Auth`)** | `ProtocolCore` case `0x01058A25` → calls `0x00FEAE83` / `0x00FEB29B` | Subcodes `0x00` e `0x01` despachados corretamente. | Mapeado por `S2C_MAPSERVER` (`0x26 -> 0x4D`). |
| **S2C `0xC1:13` (`ReceiveSeasonPassInfo`)** | `ProtocolCore` case `0x01055E0F` → `0x01055ED7` → call `0x00E195AA` | Subcode `0x13` identidade no SeasonPass. | `GCSendPassInfo(aIndex)` (`0x34:13 -> 0xC1:13`) validado. |
| **S2C `0xA3` (`ReceiveQuestPrize`)** | `ProtocolCore` case `0x01057855` → call `0x01044940` (jump table `0x01045AD0`, tipos `200..208`) | Nos casos de troca de classe (`201`: `0x01044B88`, `204`: `0x010451B8`, `206`: `0x01045416`, `207`: `0x01045748`), lê `BYTE cls = pkt[6]` e `WORD wChangeUp = *(WORD*)(pkt + 8)`, chamando `MakeClass` (`0x0117E4AF`) e `GetChangeUpLevel` (`0x0117E59E`). | `PMSG_SETQUEST_PRIZE` em `protocol.cpp` corrigido: `ChangeUp` (`+7`) trocado por `btPad7` (`+7`) + `WORD wChangeUp` (`+8..9`). |
| **S2C `0x1F` (`ReceiveCreateCallMonster`)** | `ProtocolCore` case `0x010557B5` → call `0x00FF181F` | Em `0x00FF1F42`, sobrescreve `[Object + 0x3B]` com `SummonType` (`pkt[0x35]`, valor `1`), anulando o `SubType = 8` gravado por `CreateMonster` (`0x0119C1DC..0x0119C21E`) para `890` (`0x37A`), `962` (`0x3C2` Confusion Stone) e `982` (`0x3D6`) — causando render do modelo fallback `0` (Bull Fighter). | `user.cpp` (`gObjViewportListProtocolCreate`) exclui `CONFUSION_STONE_CLASS` (`962`) do branch `0x1F`, enviando via `0x13` (`PMSG_MONSTER_VIEWPORTCREATE`). |
| **S2C `0x53:20` (`ReceiveSkillKey`)** | `ProtocolCore[0x53]` `0x01055240` case `0x20` (`0x0105559D`) → call `0x01039641` | Lê `SkillKey` (`+0x04..+0x17`, 10×2B), `GameOption` (`+0x18`), `WORD SwitchModeTime/ScreenRefreshTime` (`+0x19..+0x1A`), `Q/W/E/R` (`+0x1B..+0x1E`), `ChatWindow` (`+0x1F`), `QWERLevel` (`+0x20..+0x23`) e `MenuOrder` (`+0x24..+0x28`, total **41 bytes**). | `PMSG_SKILLKEY` (41 bytes) e `S2C_41_13_TO_53_20` confirmados em paridade com `OptionData` SQL. |
| **S2C `0x3C:54` (`ReceiveChannelList`)** | `ProtocolCore[0x3C]` `0x0105A65E` case `0x54` (`0x0105AB34`) → call `0x0104710C` | Lê `btCount` (`+5`), `btVip` (`+6`) e entradas de **8 bytes** (`+7 + i*8`: `wServerCode`, `wMaxUserCount`, `wUserCount`, `btType`, `btVip`). | `PMSG_CHANNEL_LIST` (167 bytes, `0xC5:25 -> 0x3C:54`) confirmado em paridade. |
| **S2C `0x7E` (4th Skill Tree)** | `ProtocolCore[0x7E]` `0x0105BB61` | Subcodes despachados: `01` `0x01017DA0` (`AddSkillAns`, 19B), `02` `0x0104B82B` (`TreeList`, header `+0x0B`), `03` `0x0104B96B` (`Point`, 6B), `05` `0x00FE3A7D` (`SideAns`, 18B), `06` (`SideList`), `07` (`StatDist`). | Structs em `SkillTree4th.h` (`PMSG_ANS_SKILLTREE4TH_*`) confirmadas em paridade. |

---

## Protocolo ChatServer (Friend Chat Room) — `unpacked_main.exe 1.21.28.0`

| Direção / Opcode | Endereço (VA) | Evidência Estática / Layout | Impacto (`IGC.ChatServer.exe` / `IGC.dll`) |
| :--- | :--- | :--- | :--- |
| **S2C `0xA9` (`ReceiveFriendRoomCreateResult`)** | `0x00FEE7B8` | Recebe do GS `0xB2` → `0xA9`: `ServerIp` (`+0x03`, 15B), `RoomNumber` (`+0x12`), `Ticket` (`+0x14`), `Type` (`+0x18`), `Name` (`+0x19`, 10B), `Result` (`+0x23`), `wPort` (`+0x24`). | `IGC.dll` (`GameProtocol.cpp:310-317`) faz patch do `wPort` em `MAIN_B2_VALUE = 0x00FACD1E`. |
| **`ChatSocket::Connect`** | `0x00FACC6F` (`0x00FACD1D`) | `mov eax, 0xdaac` (porta hardcoded `55980`, operando em `0x00FACD1E`). | Patch dinâmico pela `IGC.dll` garante conexão na porta configurada (`56980`). |
| **C2S `0xC1:00` (Join Room)** | `0x0070D1FC` | `AddNullData(1)` (`+3`), `AddWord(room)` (`+4..+5`), `AddData(Xor3(ticketStr, 10), 10)` (`+6..+15`), **16 bytes**, com **XOR32** via `CStreamPacketEngine::AddData`. | `ChatServer.cpp` testa modo com e sem XOR32 e valida `ticket` (`1..0xFFFFFFFF`). |
| **C2S `0xC1:01` (Leave Room)** | `0x0070D37A` | 3 bytes (`C1 03 01`). | `OnClientPacket` encerra sessão e notifica saída (`S2C 0x01:01`). |
| **C2S `0xC1:05` (KeepAlive)** | `0x0070D9CF` | 3 bytes (`C1 03 05`). | Atualiza `lastSeen` para evitar `IDLE_TIMEOUT_MS`. |
| **C2S `0xC1:04` (Chat Message)** | `0x0070DAF5` | `AddByte(0)` (`+3`), `AddByte(len)` (`+4`), `AddData(Xor3(msg, len), len)` (`+5..`). | `ChatServer.cpp` aplica `FilterWords`, limita `1..100` e faz log SQL assíncrono. |
| **`CStreamPacketEngine::XorData`** | `0x00AD3302` | Confirma a chave `g_xor32[32]` usada em `Unxor32`. | Paridade confirmada com `ChatServer.cpp`. |
| **S2C Dispatch (`ChatRoomProtocolCore`)** | `0x00FE335A` → `0x01054FE8` | Despacha S2C `0x00`, `0x01`, `0x02`, `0x04`, `0x0D`. | Ver linhas abaixo. |
| **S2C `0xC1:00` (Join Result)** | `0x00FED147` | Se `pkt[3] == 0`, exibe mensagem localizada `0x422`. | `OnClientPacket` envia `{ 0xC1, 0x04, 0x00, 0x00 }` ao recusar entrada. |
| **S2C `0xC1:01` (Member Event)** | `0x00FED51F` | `pkt[3]` sub (`0` entrou / `1` saiu), `pkt[4]` index, `pkt[5..14]` nome (15B total). | `SendMemberEvent` em paridade. |
| **S2C `0xC2:02` (Member List)** | `0x008CF1DA` | Header 8B (`pkt[6]` count), stride `0x0B` (1B index + 10B nome). | `SendMemberList` limita `count < 255` e `size <= 65535`. |
| **S2C `0xC1:04` (Chat Message)** | `0x008CFC33` (`0x008CFC63`) | `pkt[3]` index, `pkt[4]` len (`cmp eax, 0x64` → **máximo 100 bytes**), `pkt[5..]` texto com `Xor3`. | `OnChatMessage` rejeita `length == 0 || length > 100` e define `out[4] = (BYTE)length`. |
| **S2C `0xC1:0D` (Notice)** | `0x00FED45A` | Mensagem de aviso (`pkt[5]`, terminador em `pkt[0x68] = 0`). | Documentado para referência. |

## Cifras dos arquivos de recursos (`Data/`)

| Item | Endereço (VA) | Origem | Observação |
| :--- | :--- | :--- | :--- |
| Constante delta[0] da LEA (`0xC3EFE9DB`) | `0x01F1E730`, `0x01F1E7B0`, `0x01F1EBB0`, `0x01F1EC30` (há mais) | Observado (busca de bytes) | Usada na cifra dos BMD `0x0F`. Rotina que a lê: Pendente |
| Chave de 32 bytes do `ModulusDecrypt` | `0x01DA72A8`, `0x01DA72CC` | Observado (busca de bytes) | BMD `0x0E`, `EncTerrain*.map` e `.att` |

Implementação e validação: `web-poc/src/decrypt.cpp` e `docs/WEB_POC_RESULTADOS.md`, seção 7.

## Terreno, objetos e câmera (`unpacked_main.exe`)

| Item | Endereço (VA) | Origem | Observação |
| :--- | :--- | :--- | :--- |
| Tabela de modelos de Lorencia | `0x0165320F`..`0x01653922` | Observado (chamadas com nome, número inicial e quantidade) | Ex.: `Tree` 0..12, `Grass` 20..27, `House` 115..119. Lista completa em `web-poc/src/terrain.cpp` |
| Ordem dos pisos | `0x01639767`..`0x01639BBF` | Observado | Grass01, Grass02, Ground01..03, Water01, Wood01, Rock01..07; corrigido: camada 14 é `AlphaTile01` e `ExtTile01` começa na 15 (`0x01639725`) |
| Geometria da grama | `0x014D35A0`..`0x014D373B` | Observado (disassembly) | Base da quina 0 à quina 2; topo com altura somada e X deslocado em `-50` (`0x01D764A0`) |
| Inclinação da câmera | `0x01DA6C60` | Observado | `-48.5` |
| Campo de visão gravado | `0x0209A5FC` | Observado no dump | `55`; `CameraNew.cpp` usa 39 por padrão |
| Luz e relevo do mapa | nomes `TerrainLight.bmp` e `TerrainHeight.ozb` | Observado (textos) | Arquivos `.OZB`; relevo de 24 bits com bytes em ordem alta, média, baixa e base -500, conferido nos dados |

## Login e seleção (`unpacked_main.exe`)

| Item | Endereço (VA) | Origem | Observação |
| :--- | :--- | :--- | :--- |
| vtable de `CLoginWin` | `0x01D78198` | Observado (RTTI) | Criação dos campos `0x00A4B2C0` (conta até 10, senha até 20), posição `0x00A4B596`, textos `0x00A4B943` |
| Posições de `CLoginWin` | `0x00A4B596` | Observado | Campos em (109,106) e (109,131); botões em (150,178) e (211,178). A janela Flash `ServerSelect.ozg` tem outras medidas |
| `CServerSelWin` | posição `0x00E1F76E`, desenho `0x00E20B7C` | Observado (RTTI) | Botões 108x26 (textura `0x7B0E`) e 193x26 (`0x7B0F`) |
| `CCharMakeWin` / `CCharSelMainWin` | posição `0x006E0AE4` / `0x006E2E66` | Observado (RTTI) | Janelas clássicas; a versão atual das telas está em `CharacterSelect.ozg` |
| Desenho do logotipo | `0x01669B3F`..`0x01669EE4` | Observado | Texturas `0x7B1E` e `0x7B1F`, centrado, topo em 5% da altura em unidades de 640x480 |
| `Camera_Angle_Position.bmd` | arquivos em `World94` e `World95` | Observado | "MAP" + versão, `ModulusDecrypt` a partir do byte 4; o conteúdo é texto INI com câmera, personagem e campo de visão (35) |

## Personagens, NPCs e monstros (`unpacked_main.exe`)

Análise estática do desmonte, base `0x400000`. Resultado conferido por fotos na PoC web; não comparado com o cliente original em execução.

| Endereço | O que é |
| :--- | :--- |
| `0x01D7EAA4` | vtable de `CGMCharacterScene_Ex`; pedestal é o objeto tipo 14 de `EncTerrain94.obj`, giro em `0x00B37E16` |
| `0x0163A9E0`, `0x0089F727`, `0x0089FA8D` | busto da criação (`Logo/NewFaceNN.bmd`): carga, desenho e tabela por classe |
| `0x0115D4F3`, `0x0115FE37` | `CreateCharacterPointer` (escala padrão 0,9) e criação de NPC/monstro por número |
| `0x01176938` | escala por classe: .90 .90 .88 .95 .92 .90 1.03 .90 .90 .90 .90 .99 .90 .90 .80 1.10 |
| `0x0115EB4E` | ossos das armas por monstro |
| `0x01617468`, `0x01619DEC` | `OpenNpc` e `OpenMonsterModel` (`Monster%02d` = índice + 1) |
| `0x01173A47`, `0x011726A5` | `SetPlayerStop` e `SetPlayerWalk`: ação por arma |
| `0x0108D134`, `0x0117F7AB` | `RenderLinkObject`; asa no osso 47, deslocamento (0, 0, 15), velocidade 0,25 |
| `0x0108FAC3` (dentro de `0x0108D134`) | Segunda arma nas costas: giro (145, 0, 275) e deslocamento (0, 10, -30) aplicados por `R_ConcatTransforms` (`0x00A6F8DE`) com a saída sobre a primeira matriz; o resultado depende dessa sobreposição. Espadas 0,128/129/134/135/136/141 têm posições próprias em `0x0108E28F` e 0,131/138 em `0x0108E43D`. |
| `0x0164369A` | tipo 1058 = `Skill/Skeleton01.bmd` |

Velocidade das ações: jogador 0,28; NPC 0,25; monstro parado 0,25 e 0,2, andando 0,34, ataque 0,33, dano 0,5, morte 0,55. `Data/Local/item.bmd`: 4 bytes de contagem e registros de 708 bytes com XOR `FC CF AB`; grupo u16 em 4 e índice u16 em 6. A tabela por número está em `web-poc/web/mobs.js`.

## Efeitos de Lorencia (`unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x0160E14D` | `MoveObject` do mapa: 50, 51, 52, 55 e 80 criam fogo; 90 e 150 só luz; 130, 131 e 132 são marcadores de fogo e fumaça; 117 e 122 piscam; 118 e 119 deslizam a textura |
| `0x01413272` | `CreateFire(tipo, objeto, x, y, z)` |
| `0x014CCB85` | `AddTerrainLight`: queda linear até o alcance, em casas |
| `0x014DAE00`, `0x014DB35A` | velocidade dos objetos (0,16; 0,3 nos tipos 90, 96, 97 e 150) e malha somada como luz: 52, 90, 150 = 1; 98, 119 = 2; 105 = 3; 117, 122 = 4; 118 = 8 |
| `0x0148E133`, `0x013A94A2` | `CreateParticle`; 32572 = `Effect/Fire01`, 32602 = `Effect/smoke01` |
| `0x0132B3F1`, `0x0132C6CE` | folhas: criação e movimento (até 200) |
| `0x00A0A990`, `0x00A0E781` | pássaros (até 5) |
| `0x00A0BF80`, `0x00A0CF78` | peixes (até 3; 10 nos mapas 8 e 34), só onde a primeira camada do chão é 5 |
| `0x0107E42A` | `MoveBoid`: alcance 400, separação 80, giro máximo de 13 graus |
| `0x00F9D720`, `0x0166CB40` | tela de carregamento: arte `lo_back_s5_im01` a `06` (1280x735), faixa `lo_back_s5_03` e `04`, barra `lo_lo` em (72, 540) com 656x15, em 800x600 |

## HUD Scaleform (`unpacked_main.exe`)

Análise estática do desmonte, base `0x400000`. Usado na PoC web e conferido por fotos; não comparado com o cliente original em execução. As telas ficam em `Data/Interface/GFx/*.ozg` (`ModulusDecrypt` + Flash/GFx, ActionScript 2).

| Endereço | O que é |
| :--- | :--- |
| `0x009F9AC0`–`0x009F9D50` | `mcUIFrame`, `LoadFrameFiles`: mcData = ImageData; mcTopLevel = Tooltip, Popups; mcBottomFrame = main; mcBottom = ItemDurability, Chat, AlarmFrame, topmenu, bufflist; mcBottomHud = hudPlayerName, hudMap, hudNotice |
| `0x009FA0B0` | `mcWinMan`: winPet, winParty, winQuestSummary, winOption, winSystemMenu |
| `0x009DA3C0`–`0x009DA600` | `setHPMP` |
| `0x009DA6C0`, `0x009DA900` | `setRideInfo` (mcRide e mcGiantRide); `ButtonType` "non" esconde |
| `0x009DAC90`–`0x009DB161` | `InitMenuInfo`: menus e atalhos |
| `0x009B738F`, `0x009B7400`–`0x009B78E0` | `InitExpText` e `setExpData` em `main.mcExpBar`: dez páginas; passo = faixa / 10 |
| `0x009F80BE`, `0x009F977F` | `setPosition` e `setMapName` |
| `0x009F8800`–`0x009F8A82` | `InitTooltipText` |
| `0x009D3580`–`0x009D3770` | `LoadWorldMap`: `Interface/GFx/Navimap/navimap%02d.ozp` |
| `0x009D402C`, `0x009D404D`, `0x009D33E3` | minimapa: x * 2, (256 - y) * 2 e giro = 225 - ângulo |
| `0x009D3DEC`, `0x009D3E70`, `0x009D4076` | `onEnterSafeZone`, `InitData` e `addUnit` (pacote `0xE7/0x03`: +4 chave, +5 tipo, +6 ícone, +7 remover, +8 x, +9 y, +10 nome) |
| `0x009ED300`–`0x009ED994`, `0x009EDE18` | hudPlayerName: `addInfo` e `setMessage` |
| `0x009C8F40`–`0x009C9180`, `0x009C9156` | `InitData` da conversa; `MaxInputSize` 60 ou 33 |
| `0x00D96E5E`, `0x01D8A19C` | leitura do `Data/Lang.mpr` e texto da senha: ZIP com senha coberto por XOR `20 13 77` (`web-poc/tools/lang.mjs`) |

`Data/Local/minimap.bmd` e `World*/Minimap.bmd` são do formato antigo e não alimentam este minimapa.

## Inventário, dica e itens no corpo (`unpacked_main.exe`)

Leitura estática por desmontagem; ids de modelo = id do item (grupo * 512 + índice) + `0xAED`.

| Endereço | O que é |
| :--- | :--- |
| `0x008EB39B` (vtable `0x01D667B4`), `0x008107A2` | `CGFxInventoryFrame` e a criação: grade 8x8, uma página, alinhamento 11 (direita) |
| `0x008EB4D1` | `InitText`: textos 3453, 1102, 3451, 1559, 4753, 5233, 5823 e 6083 |
| `0x00CA4B01`, `0x00CA46CC` | `RenderItemInfo` (tela `InfoPopup`, não `Tooltip`) e cor do nome |
| `0x007FED02`, `0x007FF19A` | linha da dica em HTML e tabela de 22 cores |
| `0x014C2726` | `RenderItem3D`: posição e giro do `itemtrsdata.txt`, projeção reta em pixels; sob o ponteiro gira ms * 0,2 |
| `0x014C3FB6` | `RenderObjectScreen`: armaduras usam `player.bmd` com altura -160, -100, -50, -70 e 0 (elmo, armadura, calça, luva, bota) |
| `0x0108D134` (chamada em `0x0117FFEA`) | `RenderLinkObject`: arma na mão (ossos 33 e 42) ou nas costas (osso 47); valores em `web-poc/web/outfit.js` |
| `0x0117EE46` | ação parado e andando por classe e arma |
| `0x00A440DF`–`0x00A4443D` | troca de `skin_`, `level`, `HQskin`, `hair_` e `HQhair_` pela textura da classe (em `Player/`) |
| `0x00A44965` | testa o KindB de um item |
| `0x014DC9CB` | `ItemObjectAttribute`: malha de luz do item em `+0x74` (BlendMesh; -2 = todas) |
| `0x014DC9CB` (campos) | `+0x74` malha de luz, `+0x68` malha que o corpo não desenha, `+0xA8` força, `+0xAC/+0xB0` deslize. -2 em 4:6, 4:13, 4:14, 4:16, 5:6, 5:8 e 5:48 |
| `0x010888E0`–`0x01088917` | `RenderMesh`: o deslize da textura só vale na malha de luz (argumento `+0x20`) ou na marcada no modelo em `+0x94`; sinal `S` no nome da imagem também marca |
| `0x0108ABAE` | `RenderBody`: malha cuja imagem tem `_R` vira a própria malha de luz, então desliza |
| `0x01653C35`–`0x01653CB5` | Tarkan (8): marca `+0x94` = 0 nos objetos 11, 12, 13, 73, 75 e 79 na carga |
| `0x01637F3F` | carga dos modelos `0x72B` a `0x734` (não vale para todos os itens): malhas em `Data\Item\`, texturas em `Item\texture\` |
| `0x011766A0` | cabeça da classe (`0x3707` + classe) desenhada sob os elmos 0, 2, 10 a 13, 63, 65, 68, 70, 87 a 89, 186, 187, 335 e 377 |
| `0x0162FC32` | `OpenTexture(modelo, pasta, wrap, filtro)`: tenta `Data\<pasta>`, a imagem já carregada com o mesmo nome, `Data\Item\` e `Data\Item\Texture\` |
| `0x0163BF65`–`0x0163D04F` | texturas dos grupos 7 a 11 (índices 0 a 83, 336 e 337) em `Player\`; modelo = `0xAED + grupo * 512 + índice` |
| `0x00AAA797`, `0x00AAA816`, `0x00AAA914` | desenho próprio das luvas do Rage Fighter (não portado) |

`itemtooltip.bmd` e `itemtooltiptext.bmd`: registros de 136 e 260 bytes, XOR `FC CF AB` seguido do XOR com `F1` conforme lido; textos em coreano.

## Luz, brilho, auras e capas (`unpacked_main.exe`)

Leitura estática por desmontagem, base `0x400000`. Conferido por fotos na PoC web; não comparado com o cliente original em execução.

| Endereço | O que é |
| :--- | :--- |
| `0x01084C62`, `0x015F93CF` | `BMD::Transform` (base 0,4; fator 0,8; mínimo 0,2; direção (1.3, 0, 2)) e `BodyLight` |
| `0x0115F314`, `0x0106CB71` | luz 0,3 somada aos personagens; construtor de `OBJECT` |
| `0x014DAD70`, `~0x014DC300` | `CreateObject` e `OpenObjects` (`.obj` versão 0: 30 bytes, sem luz por objeto) |
| `0x014CA964`, `0x014CADF6` | luz do relevo |
| `0x01089C74` | texturas das ondas; +3/+4 = (k, 0,6k, 0,6k), k = 0,6 + 0,15·sen(4t); +5/+6 = (0,5k, 0,7k, k); +7 CHROME (`0x44`); +9 METAL (`0x48`); +11 CHROME2 (`0x240`); +13 CHROME4 (`0x1040`) |
| `0x0165BB3A`, `0x0165BC55` | misturas ONE/ONE e ONE/ONE_MINUS_SRC_COLOR |
| `0x00EB1E23`, `0x07475DE8`, `0x0108B3EB`, `0x014DE43C` | `EnchantEffect`: montagem, mapa, uso e segunda cor |
| `0x015EF772`, `0x015791E8` | excelente e `RenderPartObjectEffect` |
| `0x015F2788`–`0x015F2CEF` | itens de conjunto (`0x840` = CHROME3); onda própria nos índices 284–299, 314, 349 e 403 |
| `0x014D7A04` (chamada em `0x01149B01`), `0x014FF3E1` | cristais do +15 e seu material |
| `0x014D7B97` | armas +15; partículas `lighting_mega01`–`03` = `0x8081`–`0x8083` |
| `0x0115A9CA`, `0x0A857CD8` | nível do conjunto completo e onde fica guardado |
| `0x011553A0`–`0x0115613D` | criação das auras de +10 a +15 e dos olhos |
| `0x01180340`–`0x01180A75`, `0x0108D134` | capas no osso 19 |
| `0x01091CBA`, `0x01091EE8` | capas 12.154 e 12.172–179 (tabela lida por `0x01135E30`, a reconferir) |
| `0x011367C9`, `0x01138963` | pano simulado; caso da 12.50 |

Texturas das auras: `0x7F78` `Effect/Flare.jpg`, `0x7F79` `Flare02.jpg`, `0x7FD6` `JointLaser01.jpg`, `0x7F6C` `shiny05`.

## Loja dos NPCs (`unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x01D6BDE8` | vtable de `CGFxNpcShop` (`NpcShop.ozg`, clip `g_mcNpcShop`): grade 8x15, 5 abas |
| `0x0094F625` | textos: `InitTitle` 230, `SetZenStatic` 3790, `InitBtnTitle` 1559, 239 e 4485, `InitTax` 1623 |

## Combate (`unpacked_main.exe`)

Leitura estática (desmontagem). Uso na versão web: `docs/WEB_POC_RESULTADOS.md`, seção 15.

| Endereço | O que é |
| :--- | :--- |
| `0x01173FB1` | `SetPlayerAttack`: ação do golpe pela arma e por um contador. Punho 111 (112 nas classes 7, 8, 9, 12 e 14); uma mão 113/114, com duas armas 113, 115, 114, 116; duas mãos 117–119 (120 em 0.21, 0.23, 0.25 e 0.31); lança 121–125; arco 126; besta 127; classe 9 130; pistolas 131/132; cajado de duas mãos 163/164. Monstro: 3 a cada três golpes, senão 4 |
| `0x01174E2F` | `SetPlayerDie`: jogador 349 (`0x15D`), classe 13 353 (`0x161`); monstro 6 (visto também em `0x011756C1`) |
| `0x01170CAF` | `SetPlayerShock`: jogador 337 (`0x151`), monstro 5 |
| `0x0116E98B` | `SetAttackSpeed(ataque, magia)`: punho 0,6 + 0,004·v; 113–134 0,25 + 0,004·v; 126–129 0,3 + 0,002·v; v ≥ 288 soma 1,148 |
| `0x01641C39` | velocidades das ações: monstro 3/4 = 0,33, 5 = 0,5, 6 = 0,55; jogador 337 = 0,4, morte 349–354 = 0,45 |
| `0x00FE6481` | recepção do dano: valor `u32` em +8, tipo nos quatro bits baixos de +0xD |
| `0x00745277`, `0x0148F989` | criação do número de dano, 140 acima do personagem |
| `0x0148FE1E`, `0x014902A4` | cor por tipo (0 vermelho no herói e laranja nos outros; 1 (0,1,1); 2 (0,1,.6); 3 (0,.6,1); 4 (1,0,1)) e tamanho (15; tipos 1–3, 50) |
| `0x0148FB7B`, `0x0148FC79` | passo (sobe 10, −0,3 por quadro; encolhe 5 até 15) e desenho |
| `0x0165DF28` | algarismos de `Interface/Font_Damage` (11 por imagem), vírgula de `FontSC`; o erro usa `font_miss` |
| `0x0072EA48` | caixa (-60, -60, 0) a (50, 50, 150) de uma família de personagens |

## Itens no chão e atalhos (`unpacked_main.exe`)

Leitura estática; nada foi visto em execução.

| Endereço | O que é |
| :--- | :--- |
| `0x0B932840` | tabela de itens no chão: 1000 entradas de `0x560` bytes |
| `0x014DD3E7` | `CreateItem`: queda nova começa 180 acima do terreno, com velocidade 20; escolhe o som (`pDropMoney`, `eGem`, `pDropItem`) |
| `0x015F70E9` | `MoveItems`: z soma a velocidade, que perde 6 por passo; para 30 acima do terreno (70 nos grupos 0 a 5); no ar gira em X (em Y no grupo 6) |
| `0x016113BC` | `ItemAngle`: giro e escala finais de cada item. Executada fora do jogo para os 4974 itens; resultado em `web-poc/web/ground.json` (chave: ângulos X, Y, Z e escala) |
| `0x014DCAF1`, `0x014DCB2B` | escala inicial do objeto: 0,8; 0,7 para os modelos `0x10ED` a `0x14FA` |
| `0x016148C4` | altura das peças modeladas sobre o corpo: grupo 7 −160, 8 −100, 9 −50, 10 −70, 11 zero |
| `0x015F618D` | `RenderItems`; em `0x015F6553` o monte de zen: clamp(raiz(valor)/2, 3, 80) moedas espalhadas; o nome fica em z + 30 |
| `0x015F736C` | tipo de cor do nome: joias, zen e +7 em diante 3; +3/+4 13; +5/+6, sorte, skill ou opção 1; comum 10; +1/+2 0; excelente 4; conjunto 9 |
| `0x009EF1F9` | as 22 cores: 0 `#FFFFFF`, 1 `#7FB2FF`, 3 `#FFCC19`, 4 `#19FF7F`, 9 `#00FF00`, 10 `#B2B2B2`, 13 `#E56B0A` … |
| `0x00C95A87` | barra de espaço: pega o primeiro item a menos de 300 unidades |
| `0x008C4FA4` | Ctrl + Q, W, E ou R sobre um item da mochila registra o atalho |
| `0x009BC8B7` | grupo do item no atalho: 3 vida (14.0–3), 4 mana (14.4–6), 5 antídoto (14.8), 6 SD (14.35–37), 7 compostas (14.38–40). Posições sem registro usam 3, 4, 5 e 6 |
| `0x009BBE1E` | contagem do atalho: do grupo 3 em diante soma o grupo todo e usa o item de maior número |

## Magias (`unpacked_main.exe`)

Leitura estática; as velocidades foram obtidas executando a rotina `0x0116E98B` fora do jogo.

| Endereço | O que é |
| :--- | :--- |
| `0x0101BA54` | recepção da magia de alvo único |
| `0x011758B9` | `SetPlayerMagic`: ação 161 ou 162; montado 300/301; com asa 165 ou 302; classe 14 usa 266/303 |
| `0x0118A926` → `0x01177E28`, `0x01182597` | golpe: tempo do ataque em c+0x29, magia em c+0x2E, alvo em c+0x48; na execução emulada o efeito nasce 13 passos (0,52 s) depois |
| `0x011A46C8`, `0x011A4738` | `CreateEffect` |
| `0x0A984B88` | conjunto de efeitos: 200 entradas de `0x3D8` bytes |
| `0x0121DB28` | movimento dos efeitos, chamado por `0x012FC1A8` |
| `0x0130762C` | desenho dos efeitos |
| `0x0116E98B` | velocidade das ações do personagem |

Ação por magia: 19 a 23 usam 137 a 141; 55 usa 331; 60 usa 144; 61 usa 145.

Campos do efeito: +0x5C tipo, +0x60 subtipo, +0x6C vida, +0x74 malha de luz, +0xA0 velocidade da animação, +0xA8 brilho, +0xAC e +0xB0 deslize u e v, +0xD0 quadro, +0xDC escala, +0xEC cor, +0xF8 direção, +0x158 posição, +0x164 ângulo, +0x34C dono.

Quadros por passo de 1/25 s (o segundo número é somado por ponto de velocidade de ataque, ou de magia de 161 a 165):

| Ações | Base | Por ponto |
| :--- | :--- | :--- |
| 137, 138, 140 | 0,3 | 0,004 |
| 139 | 0,27 | 0,004 |
| 141, 142 | 0,24 | 0,004 |
| 144 | 0,18 | 0,003 |
| 145 | 0,2 | 0,004 |
| 161 a 164 | 0,29 | 0,002 |
| 165 | 0,25 | 0,004 |
| 166 | 0,3 | 0,002 |
| 167, 331 | 0,4 | 0,002 |
| 168 | 0,6 | 0,002 |
| 169 | 0,5 | 0,002 |

Lista nativa de magias: classe `CNewUISkillList`, imagens `Interface\newui_skill00`, `newui_skillbox` e `newui_skillbox2`. Ícones de 20×28, 25 por linha; o índice é o `IconNumber`. O que cada magia desenha está gravado em `web-poc/web/magias`.

**Árvores de habilidade** (leitura estática, 2026-12-23): os títulos ficam no offset de arquivo `0x50B080` do `unpacked_main.exe`. As folhas das cartas da 5ª classe têm casas de 40×56, 25 por linha:

| Endereço do nome | Folha | Índice da casa |
| :--- | :--- | :--- |
| `0x019B5739` | `texture\AbilitySkill_5th_Icon.jpg` | `IconNumber` da magia |
| `0x019B578D` | `texture\AbilityOption_5th_Icon.jpg` | última coluna do `particlebook.txt` |
| `0x019B57B5` | `texture\AbilityOption_non_5th_Icon.jpg` | a mesma, para carta que a pessoa não tem |

**Mapa usado para gravar as magias** (obtido executando o código num emulador, `web-poc/tools/emu.cjs` e `web-poc/tools/magias/palco.cjs`; valores vistos em execução emulada, não no cliente em jogo):

| Endereço | O que é |
| :--- | :--- |
| `0x010255AE` | recepção da magia de área (0x52) |
| `0x00FFC965` | lista de atingidos, C3 41:35: magia word+4, autor +6, contagem +8, alvos +0xA |
| `0x0104C10D` → `0x00AAECA6`, `0x00AAB9B5` | golpes do Rage Fighter (0x24): autor +3/+4, magia +5/+6, alvo +7/+8 |
| `0x00E298FE` | magia do próprio herói, separada por classe |
| `0x00FDB4A6` → `0x00FDB952` | ajudas (buffs) |
| `0x0115C263` | apaga os efeitos do personagem |
| `0x0115A31A`, `0x01195037`, `0x00B1D9B9` | movimento, visual e runas do personagem |
| `0x0107EA61`, `0x0107EAD7` | SetAction, sem e com magia |
| `0x011A4643`, `0x011A4614` | variantes de CreateEffect |
| `0x0132CF10`, `0x013801B0`, `0x01380200` | fitas (joints): criar, mover, desenhar |
| `0x0148E133`, `0x01387C8B`, `0x01387C9D` | partículas: criar, mover, desenhar; a lista fica em `0x0A864234` |
| `0x014915C7`, `0x01490F8C`, `0x01490E13` | sprites: criar, marcar visíveis, desenhar; vetor em `0x0A8947C8` |
| `0x01326B3E` | CreateBlur, rastro da arma; vetor em `0x0AB0BEF8`, 1000 × 0x386C |
| `0x0165D50F` | RenderSprite |
| `0x014CFE13` | placa no chão: textura, x, y, tamanho em casas, luz, giro, alfa, altura |
| `0x0C280224` | mistura atual: 0 nenhuma, 1 (0, SRC_COLOR), 2 alfa, 3 (ONE, ONE), 4 (0, 1−SRC_COLOR), 5 (ONE, 1−SRC_COLOR), 6 alfa sem profundidade. As trocas ficam de `0x0165B981` a `0x0165BCE4` |
| `0x0165BE05` | BindTexture |
| `0x014CCB85`, `0x014CE9FC` | luz no terreno; altura do terreno |
| `0x007B2019` | toca som pelo número |
| `0x0108404D`, `0x01083DBC`, `0x01084C62`, `0x01085952` | Animation, PlayAnimation, Transform, osso para o mundo |
| `0x0108AB08`, `0x01087FDE` | RenderBody e RenderMesh. Sinais: 2 textura, 0x40 soma, 0x80 escurece, 4 e 0x200 a 0x1000 cromo |
| `0x00754E4A` | registra o desenho próprio de cada modelo de efeito (tipo, função), consultado em `0x015FB348`. Sem ele os modelos saem opacos, com fundo preto |

**Arquivos de dados das magias (abertos em 2026-12-22):**

- `Data/Local/skill.bmd`: 750 registros de 120 bytes, cifrados com XOR `FC CF AB` (a chave recomeça a cada registro), mais 4 bytes finais. O índice é o código da magia; 514 têm nome. Os campos conferidos por amostra são nome (EUC-KR), nível, dano, mana, alcance e o código. Não foi achado campo de modelo ou efeito. As magias 240, 241, 245 e 283 estão vazias nele.
- `Data/Effect/*.ein`: 415 arquivos, todos JSON válido. Descrevem partículas: textura, cor, vida, velocidade, tamanho, giro e emissão. O executável cita 13 pelo nome completo; quem usa os demais não foi localizado. Nenhuma das 41 magias gravadas os usou.
- `Data/Skill` e `Data/Effect`: 499 dos 583 modelos `.bmd` têm o nome no executável.

### Desenho próprio dos modelos de efeito (leitura estática e emulação)

Alguns modelos de efeito não passam pelo desenho comum: cada um tem função própria, registrada numa tabela. Quem emula só o caminho comum desenha a malha errada (era a causa do chão preto nas magias 266–268).

| O quê | Endereço (VA) | Observação |
| :--- | :--- | :--- |
| Registro função → tipo de modelo | `0x00754E4A` (chama `0x0075A1D2`) | pares empilhados: tipo e função |
| Funções próprias de desenho | `0x007534A3`–`0x007B1DA5` | uma por modelo |
| Consulta à tabela | `0x015FB348` | sem registro, segue para `RenderBody(2)` em `0x015FB3FE` |
| Tabela (mapa tipo → função) | `0x020CD768` | montada em `0x0075A101`, com 1267 registros; 216 modelos de monstro e NPC. Executadas por `web-poc/tools/corpos.mjs` a partir de `RenderObject` (`0x015FB0AA`); exemplo: Cent, tipo 2702, `0x007AD627` |
| Objetos de mapa na tabela | tipos 3, 4, 19, 23, 28, 29, 32, 39, 61, 62 e 64, entre outros até 499 | cada função confere o mapa atual e devolve 0 quando não é o dela |
| Chaos Machine (Noria, tipo 39) | `0x00753640` | malhas 0 e 5 comuns; 2 e 1 como luz (BlendMesh próprio); 3 e 4 marcadas em `+0x94`, com U = ∓(tempo mod 500) × 0,002; malha 1 com U e V = (tempo mod 2000) × 0,0005 |
| Liga/desliga `GL_CULL_FACE` | `0x0165B80C` | malha opaca desenha só a frente |
| Máscara de profundidade | `0x0165B852` | |
| Marcas no nome da textura | `0x00F3D71F` | sufixo depois do último `_`: `R H S N DC DT`; `master10_center`, `lightning_4sq`, `fire_sq` e `s195` ficam ocultos, `mu_rgb_lights` é brilhante |
| Montagem do nome de arquivo (`sprintf`) | `0x0069E4D2` | nomes numerados de textura |
| Carregar textura | `0x0166DA33` | |
| Carregar modelo | `0x016302A6`, `0x0162FC32` | |

## Janela do personagem (`unpacked_main.exe`)

Tela `CharacterInfoFrame.ozg` (GFx comprimido, `CFX`), instância `g_CharacterInfoFrame`. Leitura estática.

| VA | Função |
| --- | --- |
| `0x008906F3` | cria a janela (chamada em `0x00812A84`) |
| `0x008907BC` | textos (`InitText`) |
| `0x0089135C` | `SetCharacterName` |
| `0x008914AF` | `OnHotkeyExpand` |
| `0x008915BE` | monta as linhas da classe a partir de `CharacterInfoSetup.txt` |
| `0x00891AB7`, `0x00891B6B`, `0x00891FA5`, `0x008921B5` | formatam texto, decimal e inteiros; zero vira `-` |
| `0x007FED02` | cor por número, tabela em `0x007FF19A` |
| `0x00892758`, `0x00893CE3`, `0x00894419`, `0x00898108`, `0x008930DA` | atributos base, dano, demais valores, opções e elemento |
| `0x0089A9F0` | `SetPointText`: mostra os botões `+` quando há pontos |
| `0x0089BD17` | cliques; linhas 8, 13, 24, 29 e 42 são os atributos 0 a 4 |
| `0x0089DF57` | envia o ponto (`C1`, `0x81`, `0x32`, atributo), no máximo um a cada 100 ms |

`CharacterInfoSetup.txt` tem 29 colunas por TAB: linha, cor do nome, nome, grupo, 16 classes, quadro, ordem, cor, prefixo e sufixo do valor, cor, prefixo e sufixo do bônus, botão.

**Registro de `Data/Local/item.bmd`** (708 bytes; deslocamentos achados comparando os 4713 itens com `ItemList.xml`): KindA 592, KindB 593, Type 594, TwoHand 595, DropLevel u16 596, SkillIndex u16 600, Width 602, Height 603, DamageMin u16 604, DamageMax u16 606, SuccessfulBlocking u16 608, Defense u16 610, AttackSpeed 614, WalkSpeed 615, Durability 616, LegendaryGrade u16 618, MagicDurability u16 620, MagicPower u16 624, CombatPower u16 628, AttackRate u16 632, força/agilidade/energia/vitalidade/comando/nível exigidos u16 636 a 646, SetAttrib 656, 16 classes 657 a 672, Dump 680, Transaction 681, PersonalStore 682, StoreWarehouse 683, SellToNPC 684, ExpensiveItem 685, Repair 686, Overlap 687, preço (`Money` do `ItemList.xml`) u32 652 e, em poções e joias simples, u32 648. Dos 302 itens com preço no servidor, 267 batem em 652, 31 em 648; só as 4 Rumi Reward Box diferem (0 no cliente, 10000 no servidor).

## Evoluções das classes (`unpacked_main.exe`, leitura estática; portado em `web-poc/`)

- **Corpo por evolução:** a função em torno de `0x01641580` carrega `Player/{Helm,Armor,Pant,Glove,Boot}Class`. O modelo é `0x3707 + parte * 0x50 + evolução * 0x10 + classe`, com evolução de 0 a 4. Arquivos: inicial `ClassNN`, 2ª `Class2NN` (não existe para 04, 05, 07 e 08, que já começam na 2ª), 3ª `Class3NN`, 4ª e 5ª `Class4NN`.
- **Janela da missão:** `Interface/GFx/NpcJobChangeQuest.ozg`, criada em `0x008104FA`; classes `CGFxNpcJobChangeQuest` e `CNpcJobChangeQuestEIHandler`.
- **`Data/Local/quest.bmd`:** 200 registros de 1000 bytes, XOR `FC CF AB` recomeçando em cada registro. u16 em 0 = tarefas, em 2 = condições, em 4 = NPC, nome em 6. Tarefas de 40 bytes desde 40: tipo em 1, categoria u16 em 2, índice u16 em 4, quantidade em 8, 16 classes em 13 e quatro diálogos u16 em 30 (antes, aceita, pronta e concluída). Condições de 20 bytes desde 680: missão exigida em 2, nível mínimo u16 em 4, zen u32 em 12 e diálogo u16 em 16. Os números conferidos à mão batem com `MuServer/Data/ClassQuest.xml`; a comparação completa ainda não foi feita.
- **Falas:** `dialog(kor).txt` no `Lang.mpr`: número, texto e até quatro respostas de três colunas (destino, ação, texto). Ação `-1` continua, `1` aceita, `2` fecha, `3` conclui.
- **Nomes:** `text(kor).txt`: 2ª classe 25 a 27; 3ª 1668 a 1672, 1689, 3151 e 4589; 4ª 5163 a 5170; 5ª a partir de 6286.
- **Peles por evolução (`0x0163AC05` a `0x0163BE25`):** textura = base + evolução (0 a 4) * 16 + classe. Bases: `skin_`/`level` `0x7725`, `hair_` `0x7776`, `HQskin` `0x77C7`, `HQskin2` `0x7818`, `HQskin3` `0x7869`, `HQhair` `0x78BA`. As tabelas estão em `web-poc/web/outfit.js`.
- **Tela `NpcJobChangeQuest`:** `SetUIType` -1 conversa, 0 zen, 1 monstros, 2 um item, 3 três itens; `SetSelectBtnContent("a;b;")` com até três respostas; volta `onClickSelectBtn(índice, tela)` e `onClickbtnComplete{Mob,Item,ItemPiece}`.
- **Servidor:** `QuestInfo.cpp` (missões 0 a 14), `ClassChangeCmd.cpp` (`/classup`, `Commands.xml`, níveis 220, 400, 800 e 1200 em `Common.ini`). NPCs: Sebina 235 e Marlon 229 (Marlon também passa por Lorencia 137,87), 406 em Crywolf, 766 e 941.

## Mapas (`unpacked_main.exe`, leitura estática e emulação)

| Item | Endereço (VA) | Observação |
| :--- | :--- | :--- |
| Mapa atual | `0x0209A5CC` | número do servidor |
| Abrir mapa | `0x016388DF` | texturas `0x01639725`, modelos `0x01649DA8` |
| Mapa para pasta `World` | `0x01641294` | reproduzido em `web-poc/web/pastas.js` (`worldOf`) |
| Mapa para pasta `Object` | `0x01653983` | 45 a 50, 98 e 99 usam 47; 82 a 90 usam 83; 128 a 130 usam 131 |
| Pisos | 99 camadas, textura `0x7630 + camada` | capim em `0x7694 + camada` |
| Desenho do chão | `0x014CF48D` | Icarus (10 e 132) não tem chão: `0x0166B246` |
| Capim | `0x014D33FB` | liga em `0x0209A5B8`; altura = 2 vezes a da imagem; só em casa sem mistura |
| Telhados que somem | `0x0160DC21` | Lorencia piso 4; Devias piso 3 ou a partir de 10 |
| Criar, mover e desenhar objeto | `0x014DAD70`, `0x0160DAD7`, `0x015FB0AA` | depois `0x014D8E52` |
| Desenho do corpo e da malha | `0x006A3AD9`, `0x006A3B34` (real em `0x01087FDE`) | |
| Marcas no nome da textura | `0x00F3D71F` | `_R` soma luz, `_H` esconde |
| Classes por mapa | `0x00C3C2F3` | uma por mapa; `CursedTemple` em `0x00B42962` |

**Luz das malhas (`0x01089D7F`).** A malha indicada por BlendMesh é somada com a luz do objeto vezes o brilho. Malhas `_R`, ou pedidas com o sinal `0x40`, são somadas com a luz de cada vértice.

**OBJECT:** tipo `+0x5C`, malha escondida `+0x68` (`-2` esconde tudo), malha de luz `+0x74`, escala `+0xA0`, brilho `+0xA8`, deslize U e V `+0xAC` e `+0xB0`, velocidade `+0xBC`, transparência `+0xD8` (alvo) e `+0xDC`, posição `+0x158`.

**Classe de mapa, funções virtuais:** criar `0x2C`, mover `0x30`, visual `0x34`, malhas `0x38`, depois `0x3C`, monstro `0x48`.

**Doppelganger.** `CNewDoppelGanger` (tabela `0x01D821FC`) esconde os tipos 0 a 6, 47 e 48 (`0x00BBAB28`). Diz valer de 82 a 90 (`0x00BBF57D`), mas só é registrada no 82 (`0x00C3C486`).

**Janela de viagem:** textos `0x00939D8A`, limpar `0x00939F9E`, lista `0x0093A9BC`. A tela procura a si mesma em `_root.g_mcMoveCommand`.

### Eventos (S22 Part 1-3, leitura estática de `unpacked_main.exe`)

| O quê | Endereço | Nota |
| --- | --- | --- |
| É Blood Castle / é Chaos Castle | `0x0071BFE4` / `0x0071BFB0` | mapas 11 a 17 / 18 a 23, 53 e 97 |
| Pedido de movimento do cenário | `0x015F8FDF` (mapa, tipo, quadros, velocidade) | grava `0x0209A5D8`, `D4`, `DC` e `E0`; limpa em `0x015F8FB5` |
| Ponte do Blood Castle | `0x015F9009` | objeto 36: ângulo X começa em 35, a velocidade soma 1,5 por quadro, volta ao passar de 90; no quadro 0 some, mostra 9 e 10 e libera o atributo 8 em (13,70), 3 x 6 |
| Tábuas escondidas até a ponte baixar | `0x0160FC71` a `0x0160FC94` | tipos 9 e 10, salvo com `+0x54` = 4 |
| Quem baixa a ponte | `0x00AD37CC`, `0x0104AF56` | estado do evento: 20 quadros; área com atributo 8: na hora |
| Morte do portão e da estátua | `0x0075D085` / `0x0075D2A2` | ação 6: remove (`0x0106D495`), som `0x87` (`eHitGate2`) e pedaços `0x1AE` / `0x1B0` (`0x01087122`) |
| Arma do Arcanjo no chão (13,19) | `0x014DD9A5` | nível 0, 1 e 2: modelos `0x14F7`, `0xB00` e `0x12FF`, ou itens (5,10), (0,19) e (4,18) |
| Peles dos guardas do Chaos Castle | `0x01619EA0` | modelos `0x46` a `0x48` usam a pasta `Npc` |
| Buraco no chão | `0x014CEE02`, `0x014CF914` | atributo 8: casa não desenhada, em todos os mapas |
| Pasta do mapa 32 | `0x01638975` | usa a do 9 |
| Alinhamento das telas | `0x00813228`, `0x0081250E`, `0x00813A6F` | EventMapEntranceUI 0, TimeCounter 9, EventMapRoundCount 0 |
| Avisos do centro (`hudNotice`) | `0x009DD9FF`, `0x009DDB98`, cores `0x009DDE02` | `addText` e `addEventMapText`; a tela EventMapProgressInfo nunca é criada |

### Grupo, PvP, guilda e Chaos (S22 Part 1-3, leitura estática de `unpacked_main.exe`)

| O quê | Endereço | Nota |
| --- | --- | --- |
| Cor do nome por situação de PK | `0x009EF325` | 0 `#96FFF0`, 1 `#568CEE`, 2 `#8CB1EE`, 3 `#FFDC00`, 4 `#FF9600`, 5 `#FF4400`, 6 ou mais `#FF0000` |
| Nome da guilda sobre a pessoa | `0x009EC560` | `< %s >`, tamanho 12 |
| Tela de combinação, melhoria | `0x00A9F700` | textos 2336, 5326, 5587 e 591 |
| Tela de combinação, asas | `0x00AA7400` a `0x00AA8900` | textos 6195 a 6219, 6235 a 6249 e 6317 a 6319 |
| Leitor do `mix.bmd` (`CMixRecipeMgr`) | `0x00A8849B` | formato abaixo |
| Sons | `0x01654930`, `0x01654FD6`, `0x01654C33`, `0x01617A52` | `eMix`, `eBreak`, `eGem`, `nMix` |

**Tipos de conversa:** 1 geral, 2 sussurro, 3 sistema, 5 grupo, 6 guilda, 7 aliança, 9 Gens.

**Telas:** `g_mcPartyFrame`, `g_mcCommandWindow`, `g_mcDuel`, `g_mcDuelWatch`, `g_mcGuildCreate`, `g_mcGuildInfo`, `g_mcGuildPosition`, `g_mcMixGoblinSel`, `g_mcMixInven`, `g_mcMUMix`. Na `g_mcMUMix`, as páginas são `mcItemMixPage` (melhoria) e `mcWingMixPage` (asas). `SetSlotUIInfo(tipo, índice, x, y, largura, altura)` informa cada casa: tipo 0 principal, 1 material, 2 auxiliar, 3 resultado.

**`mix.bmd`.** XOR `FC CF AB`, reiniciado em cada bloco. Cabeçalho de 88 bytes com 22 contagens; depois 3330 registros de 928 bytes.

| Posição | Campo |
| --- | --- |
| 0, 4 | índice e código |
| 12, 16, 20 / 24, 28 / 36 | textos do nome, da descrição e do aviso |
| 48, 52 / 56 | tamanho e nível |
| 60, 64 | tipo e valor do zen |
| 68, 72 + k × 8 | quantidade de termos da chance e os termos |
| 328, 332 a 334 | chance máxima e opções |
| 348 + k × 72 | ingrediente: tipo mínimo e máximo; nível `+28` e `+32`; opção `+36` e `+40`; durabilidade `+44` e `+48`; quantidade `+60` e `+64`; marcas `+68` |
| 924 | quantidade de ingredientes |

Grupos: 0 Goblin, 2 itens 380, 3 castelo, 4 corvo e cavalo, 5 a 7 harmonia, 8 cartas, 9 cerejeira, 10 e 11 pedras, 12 de +10 a +15, 13 bordo, 14 arma do Chaos, 15 asas, 16 asas de monstro, 17 limitadas, 18 sobrevivência, 19 cartas de habilidade, 20 e 21 mastery.

### Dia a dia: conserto, baú, troca, amigos e opções (S22 Part 1-3, leitura estática de `unpacked_main.exe`)

| Endereço (VA) | O que é |
| :--- | :--- |
| `0x01497CF8` | NPCs que consertam: 243, 246, 251, 416, 578, 686 e 687; liga `SetVisibleRepair` em `0x00951653` |
| `0x0094F650` | textos da `NpcShop` (`InitTitle`, `SetZenStatic`); texto 3790 "Total Repair Cost" |
| `0x009A3300`–`0x009A3757` | textos e botões da `StorageInven` |
| `0x009A9500`–`0x009AA799` | textos da `Trade` |
| `0x008C9A00`–`0x008CB8FF` | `FriendMenu` e `AddLetterList` |
| `0x009DF82F`–`0x009DF9D8` | `InitText` da `winOption`: textos 2343, 389, 1840, 386, 387, 919, 3832, 3833, 1002, 4472, 4884, 5424 e 5425 |
| `0x009F6E00`–`0x009F7022` | comandos da `winSystemMenu`: `onLoad`, `SceneChange`, `onUnload`, `onClose`, `onExit`, `onServerSelectClick`, `onCharSelectClick`, `onOptionClick` |
| `0x009F7292`, `0x009F7485`, `0x009F7448`, `0x009F74AE` | `onExit`, `onCharSelectClick`, `onServerSelectClick` (chamam `0x006E3DBF` com 0, 1 e 2: sair, personagens, servidores) e `onOptionClick` |
| `0x009F74D1`–`0x009F7601` | `InitText` da `winSystemMenu`: textos 3450, 381, 382, 383, 385 e 1002 |
| `0x009F7602` | mostra ou esconde a `winSystemMenu` conforme a cena (3 e 5) |
| `0x009DFC71`–`0x009DFDEA` | `setDatas` da `winOption`: `isAutoAttack`, `isWhisperSound`, `isSlideHelp`, `isPlayerInfo`, `isMonsterInfo`, `isMusicPlay`, `isSwitchMode`, `switchModeTime`, `effectLimit`, `volum`, `isMute` |

IDs que as telas anunciam em `UIInit`: `g_mcMyFriend`, `g_mcFriendWindow`, `g_mcPersonalShop`, `g_mcPersonalShopProductList`, `g_mcPersonalShopRegister`, `g_mcPersonalShopPurchase`, `g_mcPersonalShopCaution`, `g_mcGremoryCase`. A `winOption` não anuncia: é uma `KeyWindow`, registrada pelo `winMan`.

### Pentagrama e dano elemental (S22 Part 1-3, leitura estática de `unpacked_main.exe`)

| Endereço (VA) | O que é |
| :--- | :--- |
| `0x01490326` (chamada em `0x00745CBD`) | cor do dano elemental: 1 fogo (1, 0, 0); 2 água (0, 0, 1); 3 terra (1, 1, 0); 4 vento (0,08, 0,55, 0,08); 5 trevas (0,19, 0,24, 0,55); 6 excelente (1, 1, 1); 7 crítico (0,5, 0,5, 0,5). Tamanho 15, deslocado 30 em x e y |
| `0x009544AB` | avisos da janela do pentagrama: 3720 e 3721 (confirmar), 3722 a 3726 (recusas), 4064, 4727, 4921, 4972 e 5879 |
| `0x009554DA` | casas fechadas: itens 7481 a 7484 abrem Integrity, Divinity, Blessing e Radiance (textos 4735 a 4738); só valem na janela `BackSlotClick` |
| `0x00956C6C` | `SetAttributeInfo`: cinco colunas, do elemento anterior ao próximo, com 110, 105, 95, 90 e 100 % de ataque (`0x01D6C4F4`) e de defesa (`0x01D6C508`) |
| `0x009571xx` | chamadas da tela `Pentagram`: `BackSlotClick`, `onClickbtnToggleInfoTap1/2`, `onOverbtnAtrribute*` |
| `0x0089B065` | cabeçalho elemental da ficha: `SetElementalType` e `SetElementalItemName` (textos 3713 a 3717) |
| `0x0089B4F5` | linhas 100 a 114 da ficha. Contra o elemento seguinte: 90 % (PvP 234 %); dois adiante: 95 % (246 %); o mesmo: 100 % (260 %); três adiante: 105 % (272 %); o anterior: 110 % (286 %). As duas defesas usam a coluna PvE. O peso incide só sobre os números do próprio pentagrama |

Telas: `ElementalMix` e `Pentagram` não anunciam nome em `UIInit`. Na `Pentagram`, `SetSlotInfo` leva cinco casas (1 aberta) e cinco postos; a casa 5 é a do próprio item.

### Desenho próprio dos itens (S22 Part 1-3, leitura estática e emulada de `unpacked_main.exe`)

| Endereço (VA) | O que é |
| :--- | :--- |
| `0x014E2D7C` | desenho do corpo de um item (vai até perto de `0x0155A36D`); os argumentos `[ebp+0x1c]` e `[ebp+0x20]` são -1 no uso comum |
| `0x006A3AD9` / `0x006A3B34` | desenha o corpo todo / uma malha: [malha,] sinais, alfa, malha de luz, brilho, U, V, textura. Sinais `0x42`: textura somada |
| `0x01087FDE` | rotina interna da malha. Em `0x01089D8C` compara a malha de luz com o **número de textura** gravado na malha (`word [malha+2]`); nos modelos conferidos do cliente ele é igual à posição da malha |
| `0x0108CCDA` | acha a malha pelo nome da textura |
| `0x00AAA816`, `0x00AAA4F6`, `0x00AAA9C6` | mapa de tipo para tipo base (objeto `0x02278640`) |
| `0x01530DD3`, `0x01531611`, `0x0152C910`, `0x0150DC21`, `0x015100D2` | casos da Temple Guard Sword, da garra `0xB6F`, das Lightning Claws, dos itens do tipo 8 e da Absolute Blade (`0xB5F`) |
| `0x07488A10` | relógio usado nas cores que pulsam |

Campos do atributo de item usados aqui: `+0x251` KindB e `+0x252` Type. Número de tipo do item = índice + `0xAED`. Imagens: 32543 `Chrome01`, 34273 `TempleGuard_sword_04_R`. Textos do núcleo de asa: 6301 a 6409.

### Montarias, ajudantes e corvo (S22 Part 1-1, leitura estática de `unpacked_main.exe`)

- **Classes `MURide_*`**: vtables `0x01D8E6A0` a `0x01D8ECBC`, base `0x01D8D49C`; `CMuunRide` `0x01D5527C`. Campos: `+0x14` personagem, `+0x18` objeto da pessoa, `+0x1C` objeto da montaria, `+0x20` modelo, `+0x24` deslocamento do assento, `+0x30` ação, `+0x40` ritmo por estado (padrão 0,4 quadro por passo de 1/25 s).
- **Assento**: osso `sit_pos_0` (nome em `0x022792C4`), `0x00DDC91D`; busca de osso `0x0106D17A`; `0x01086122` TransformPosition.
- **Estado pela ação da pessoa** `0x00E15C76`: <50 → 0; 50–78 → 1; 79–110 → 2; 111–136 → 3; 137–333 → 4; 334–348 → 6; 349–354 → 7; 355–416 → 8. **Ação da montaria** `0x00DDC6BD`: 0→0, 1→2, 2→3, 3/4→5, 6→4, 7→7. **Ações da pessoa** `0x00DDCC2C` e `0x00DDCC9F`; Dinorant voando `0x00DDF1AC`.
- **Modelos**: Uniria `0x417`, Dinorant `0x473`, cavalo `0x410`, Divine Horse `0x755`, Fenrir `0x4A9` (cor 1 `0x4A8`, 2 `0x4AA`, 4 `0x4AB`), Ghost Horse `0x673`, Ice Dragon `0x69C/D`, Fierce Lion `0x6CD/E`, Shining Tail `0x6F6/7`, Ur `0x738/9`, Leviathan `0x74B/C`, Taurus `0x77E/F`, Rhino `0x7A6/7`, Giant `0x741` a `0x743`.
- **Ataque montado**: `0x01173ED0` grava personagem `+0x31F0 = 1` e o tempo em `+0x31F4`; `0x00E154CE` limpa depois de 3000 ms.
- **Botões da montaria no HUD**: `0x009DA6C0` (comum) e `0x009DA900` (Giant). Estado em `0x00E13560` e `0x00E13707`: 0 `main` (Guardião), 1 a 3 `sub`, 4 `out`, −1 `non`.
- **Ajudantes**: `Data/Local/pet.bmd`, 8 registros de 416 bytes, XOR `FC CF AB`. Movimentos: PetActionStand `0x01076B37`, Round `0x0107641A`, Collecter `0x0106F7E3`, CollecterAdd `0x010719B0`, Skeleton `0x01073592`, Demon `0x0107575A`.
- **`pet.bmd`, campos**: `+12` item, `+20` escala, `+24` número de estados (5), `+28` tipo de movimento por estado, `+228` ritmo por estado. Registro dos movimentos `0x01077FB0`: 1 Stand, 2 Round, 3 Demon, 4 Collecter, 5 CollecterAdd, 7 Skeleton. O tipo 6 (unicórnio) não é registrado e a busca falha (`0x01060770`): ele não anda nem anima. As 5 ações de `pet_unicorn.bmd` são o mesmo galope.
- **Collecter/CollecterAdd**: alvo gira a 50 da pessoa em 4 s; no estado 0 anda a partir de 80 (`0x01D55724`) e vira sempre 8° por passo (`0x0107DA56`); estados 1 e 3 viram 20°; reposiciona a 900.
- **Corvo** `CSPetDarkSpirit` (vtable `0x01D55ADC`, movimento `0x0072F56C`) e `CSPetDivineSpirit` (`0x01D55AFC`): pousa no osso 35 + (0, 20, 20) + 30 de altura. Criação `0x0072E61D`, tamanho 0,7 (`0x01D548E0`); modelo `0x411`, ou `0x74A` (`Dark_Soul`, tamanho 0,3 em `0x01D546A4`) quando `0x0069C3ED` devolve 1.
- **Luz do objeto** `0x015F93CF`: luz do chão + cor própria (objeto `+0xEC`, vec3); com `+0x05` ou `+0x06` ligado a luz do chão vale inteira se `+0x06` = 1 e um décimo se 0. Tipo do objeto em `+0x3B`, copiado para o modelo `+0xCB` (`0x01141D38`, `0x01579329`), que escolhe a luz por direção. Construtor `0x0106CB71`: tipo 0, cor 0, `+0x06` = 1. Cor própria: montaria 0 (`0x00DDBCFB` não muda), `CMuunRide` 1 (`0x006FF7A0`), MUUN 1 (`0x006E7D6D`), ajudante 3 (`0x0106018A`, constante `0x01D5482C`), corvo 0,5 e tipo `0x40` (`0x0072E9F9`, `0x0072E8A4`), Demon `sen((t mod 10000) × 0,000314)` (`0x010756A5`, vtable `0x01DA19FC`).

### MUUN (S22 Part 1-1, leitura estática de `unpacked_main.exe`)

- **Arquivos** `Data/Local/muun*.bmd`: 4 bytes com a quantidade, registros com XOR `FC CF AB` reiniciado em cada um e 4 bytes de selo no fim.
- **`muunrenderinfo.bmd`** (612 bytes por registro): `+4` item (`8192 + índice`), `+272` escala, `+276/+280/+284` deslocamento x, y, z, `+568/+572/+576/+580/+584` ritmo das ações parado, brincando, andando, atacando e habilidade (quadros por passo de 1/25 s), `+596` alfa.
- **Estados** `0x006E8461`: parado (1 chance em 500 por quadro de brincar), brincando, andando quando a distância passa do deslocamento e atacando até a animação acabar. Giro de 10 graus por passo. **Movimento** `0x006E9748`: mola com rigidez 1,4, atrito 20 e massa 25.
- **Ícone** (`RenderItem3D`, `0x014C2726`): a escala é fixa em pixels; a casa só muda o ponto de apoio.
- **`CMuunRide`** (vtable `0x01D5527C`; criação `0x006FF4A0`, passo `0x006FFA9C`): modelos em `Data/Skill`: `0x5CB` `wolfpetVehicle` (16,231), `0x5CC` `wolfpetVehicle_evol` (232), `0x5CD/E` `rippen_ride`/`rippenUp_ride` (326/327), `0x5CF/D0` `pon_ride`/`ponUp_ride` (328/329), `0x5D1/2` `griffs_ride`/`griffsUp_ride` (330/331). Tamanho 0,6 nos dois primeiros e 0,9 nos demais. Assento: osso `Bip01 Spine1`, z +30 (`0x01D54498`).
- **Ritmos do `CMuunRide`** `0x00700234`: 0,3 por passo; ação 2 (andar) 0,8 no Tibetton e 0,4 nos demais. **Ação da pessoa para a da montaria** `0x00700348`: 38–46 → 0; 65–77 e 98–109 → 2 (a 3 nunca é usada); 342–348 → 4. Brilhos em `0x007006C1`, portados (linha abaixo).
- **Brilhos dos MUUNs**: carga do `muunmeshinfo.bmd` `0x006F9B38`, leitura `0x01616631`, desenho `0x01605D30–0x01607158`, onda `0x0166DD9E` = `(1 + sen(t · ritmo)) / 2`, `RenderMesh` `0x01087FDE`. `muunrenderinfo` `+600`: desenha antes o corpo inteiro.
- **Partículas dos MUUNs**: emissão `0x006E8E4D` (tipo 7 em rajada; tipo 13, sete pontos com relógios de 3100, 3250 e 2450 ms), criação `0x006E9FC5` (tabela `0x006EB709`), movimento `0x006EB744` (tabela `0x006ECBA9`), desenho `0x006ECBE5`, caixa do corpo `0x006E9BF0`, `MovePosition` `0x0107DF8F`.
- **Luzes dos montáveis**: `0x007006C1`; imagens `0x8081`/`0x8082` (`lighting_mega01/02`, subtipo 1) e `0x7EF7` (`flare01`, subtipo `0x13`); criação `0x0148E133`.
- **Anéis que trocam o corpo**: objeto do jogador `0xA96` com `+0x60` = modelo: `0x541` `Item/panda.bmd`, `0x552` `trans_skeleton`, `0x5BB` `panda_brown`, `0x5BC` o seguinte (inferido: `panda_pink`). Carga `0x01643A6C–0x01643B00`; testes de corpo trocado `0x006DE93x` e `0x006DEA0x`; criação `0x01167440…` (`+0x32BC` = submodelo). Aparência enviada pelo servidor: `13,76` → 503, `13,77` → 616, `13,78` → 617, `13,122` → 548.
- **Tipo do MUUN** (`+0xC` do registro): 4 montável, 5 herói. **Casa do herói** (2): `0x009674F0` só aceita o tipo 5 nela, e ele só nela; `SetOwningHeroMuun` em `0x009686C6`; clipe `mcHeroSlotFrame.slot_hero_pet`.
- **Qual acompanha**: `OnChangedAppearType` (`0x00968DAF` → `0x00968806`): botão 0 → opção 0 (principal), 1 → opção 2 (herói), em `personagem+0x324C` (lida por `0x006DFC0C`), pacote `4E:23`. `0x006E81B2`: só o MUUN da casa escolhida é desenhado; os outros, apenas com o ataque ativo (`+0xB8`).
- **`CMuunTransform`** (vtable `0x01D552B4`): só repassa à base; nenhum comportamento próprio encontrado.

### Missões e MU Helper (telas `.ozg` do cliente S22, leitura das ações Flash)

- **Resumo de missões**: o cliente usa `winQuestSummary.ozg` (família `win*`: `initPosition`, `onFileLoad`, `setTextInfo`, `openWindow`, `SetQuestList`). `QuestSummary.ozg` é a versão antiga.
- **`MacroMain`**: `SetMacroOption(vetor de 34, nomes)` e externo `SaveMacroOption`; casas por `isSlot(tipo, índice, x, y, largura, altura)` com tipo 0 magia, 1 ajuda, 2 lista e 3 item. `btnMenu` 0 a 3 abre poção, grupo, regra 1 e regra 2.
- **`MacroSub`**: `ShowWindow(1..8)` escolhe a página; `SetMacroSubOption(vetor de 28)` e externo `onClickbtnSave`.
- **Cliques nas casas**: `requestSkillSlotClick` e `requestSkillSlotClickR` com tipo e índice.
- **`TopMenu`**: `setPlayMacro`, `setMacroGauge({lv, value, maxValue})` e `setTooltipText`, este em resposta a `OverMacroGauge`; externo `("topmenu", "MacroMenu", nome)`.

### Magias dos monstros, Doppelganger e Kanturu (S22 Part 1-1, leitura estática de `unpacked_main.exe`)

| Endereço | O que é | Confiança |
| :--- | :--- | :--- |
| `0x0105BD9C` | Tabela de casos dos pacotes S2C | Observado |
| `0x0105589E` → `0x0102E876` | Pacote `0x69`: origem `+6`, alvo `+8`, número da magia `+3`/`+4` | Observado |
| `0x01173FB1` / `0x0107EA61` | `SetPlayerAttack` / `SetAction`; a classe do monstro fica em personagem `+0x14E` | Observado |
| `0x00B37473`, `0x00C3867B` | Rotinas de ataque dos monstros do Raklion (há uma por mapa) | Observado |
| `0x00CC49B0` | Cria a barra do Doppelganger em (413, 327), tela de 640 por 480 | Observado |
| `0x00C84525`–`0x00C8510F` | Desenha a barra: fundo 227×87, trilho em `x+59`, `y+78`, 167×7; enche da direita para a esquerda | Observado |
| `0x00C8534A` | Carrega `Double_back`, `Double_bar(R/O/Y)`, `Double_Baricon04/01` e `Double_Micon01` | Observado |
| `0x00FFA08E` | Monstros que passaram: limite `+4`, total `+5` | Observado |
| `0x00FFA0E2` | Bando mais adiantado: posição `/22` | Observado |
| `0x00FFA7D9` | Tempo `+4`, quantidade `+6`, pessoas a partir de `+8` (4 bytes: id e, em `+3`, posição); usa `(22 − posição) / 22` | Observado |
| `0x00FFA013` | Ice Walker: tipo 0 mostra na posição `+5`, tipo 1 esconde | Observado |
| `0x008138C0`, `0x0081395A`, `0x008139DF`, `0x00813CFA` | Alinhamento das telas: resultado 0, placar 9, painel 9, Kanturu 0 | Observado |

`Local/monsterskill.bmd`: cabeçalho `int` 150, registros de 48 bytes, XOR `fc cf ab`.

### Castelo de Loren (mapa 30)

| Endereço | O que é | Confiança |
|---|---|---|
| `0x0069C442` | "É o mapa do castelo?": recebe o mapa por parâmetro e compara com 30 | Observado |
| `0x02278777` / `0x00B184F8` | Byte "cerco em andamento" e a rotina que o lê | Observado |
| `0x00B1B471`, `0x00B1B66E`, `0x00B1B936` | Cria, move e desenha os objetos do mapa; os destroços dependem do byte do cerco | Observado |
| `0x00B1C6AD` | Cria os monstros e NPCs do castelo | Observado |
| `0x00B1D7C4` | Pose de descanso: portão (277) com o efeito 13 usa a ação 2 e não pode ser escolhido | Observado |
| `0x00B1D9B9` | A estátua (283) fica escondida e não pode ser escolhida fora do cerco | Observado |
| `0x00B1EF31`, `0x00B1EFDF` | Portão e estátua na ação 6 (morte): somem na hora; sons `0x87` e `0x1EA`, efeitos `0x494` e `0x1AE` | Observado |

### Sons, clima, bichos e efeitos dos mapas (S22 Part 1-1, leitura estática e emulada de `unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x01663DF0`–`0x01665B85` | escolha da música e do som de fundo por mapa |
| `0x00B1A51C`, `0x00C2594F`, `0x00B429EF`, `0x007514D4`, `0x00C360DA` | música conforme o estado: castelo, Kanturu, Illusion Temple, Devil Square, Raklion |
| `0x011713BA`, `0x01173FB1`, `0x01174E2F` | voz do monstro ao andar, golpear e morrer |
| `0x01607C79` | efeitos visuais do objeto de cenário (despacho em `0x0160B2E0`; classes de mapa pelo slot `0x34`, via `0x00C3A73F`) |
| `0x0148E133` / `0x014915C7` | cria partícula / cria brilho; objeto com posição em `+0x158` e ângulo em `+0x164` |
| `0x01329746` / `0x01329E54` | clima: cria e move / desenha (`this` = `0x0A85B580`, 200 vagas de `0xB4` bytes, viva em `+8`, posição em `+0x20`) |
| `0x00C3AC73` / `0x00C3ADC1` | clima dos mapas com classe: criação (slot `0x64`) e movimento (slot `0x68`) |
| `0x00A0A3F8` / `0x00A0BF09` | bichos que voam (`0x0C271968`, 40 vagas) / que andam (`0x0C27B328`, 10 vagas), `0x3D8` bytes cada, tipo em `+0x5C` |
| `0x00A0E483` / `0x00A0E55D` / `0x00A0E781` | voo do morcego / da borboleta / do pássaro e do corvo |
| `0x01649DA8` | modelos e imagens de cada mapa; as imagens `0x7F89`, `0x7F21`, `0x7F22`, `0x829A` e `0x8004` mudam de arquivo conforme o mapa |
| `0x0163A103` | folha, floco e chuva: `World{n}\leaf01`, `leaf02`; chuva própria só nos mapas 95, 96, 110, 111, 143 e 144 |

### Loja do jogo (`CNewUIInGameShop`, base Part 1-1)

| Endereço (VA) | O que é |
| :--- | :--- |
| `0x00C95E00`–`0x00C9B800` | Classe inteira: criação, desenho e botões, em grade 640 x 480 |
| `0x00C96625` | Ações dos botões (não lido) |
| `0xABD6CA`, `0xABEC30`, `0xAC0252`, `0xAC1462` | Caixas de compra (não lidas por dentro) |
| `0xAC2CBA`, `0xAC3F45`, `0xAC4EFB`, `0xAC5991` | Lista B, presente, uso e lista A (não lidas por dentro) |

Medidas (x, y, largura x altura): zonas (95,0) 76x23; categorias (13,31) 73x27, passo 33; itens em grade 3x3 com passo 122x121, nome y=40, modelo (102,51) 108x58, preço y=113, comprar (162,126) 52x26; páginas (231,397) e (307,397); baú com abas em (486,122) 49x20, busca (486,319) 90x17 e usar (572,396). Imagens `0x8043` a `0x8058`. Textos 2883 a 2959.

### Nix (protocolo 0x76) — `unpacked_main.exe`, base Part 1-1

| VA | O que é |
| :--- | :--- |
| `0x0088EAD7` | envia 76:02 (entrar na toca do Nix) |
| `0x0088EA36` | envia 76:03 (resposta ao convite do grupo) |
| `0x0088BAB6`, `0x0088BAC9` | chamadas das duas, no tratador das perguntas |
| `0x01038B51` | uso do texto 5029 ("You can enter the boss monster Nix's Haven...") |

Não localizado: o envio de 76:01 e o ponto do mapa 113 que o dispara.

### Obeliscos do Acheron e corpos do Crywolf (extração por emulação, `web-poc/tools/monstros.cjs`)

- `0x00B0AB53`: cria os obeliscos nos mapas 92 e 96. 598/627 → modelo `0x88E` (`Monster230.bmd`, fogo); 599/628 → `0x88F` (`Monster231`, água); 600/629 → `0x890` (`Monster232`, terra); 601/630 → `0x891` (`Monster233`, vento); 602/631 → `0x892` (`Monster234`, trevas).
- `0x00B07EFF` (chama `0x00B0D4EC`) pergunta se o mapa é da classe, numa lista montada ao abrir o programa (`this+8`); na emulação ela está vazia e é preciso responder por fora.
- `0x00B0898A`: usa o modelo `0x59B` (`Monster/ObeliskSmall.bmd`), o pilar pequeno das auras da Arca, como efeito.
- `0x00B4A99C`, mapa 96: 637 a 641 → `Monster243` a `Monster247`.
- Mapa 34: 340 → `Monster93`, 344 → `Monster92`, 345 → `Monster94`, 348 → `Monster100`, 349 → `Monster90`.

### Mapas da Arca (92 e 96)

- `0x00B07DB3`: pasta do cenário; para os mapas da lista da classe da Arca (92 e 96) devolve o número do mapa menos 1, então 92 usa `World92`/`Object92` (Acheron) e 96 usa `World96`/`Object96` (Debenter). Chamado dentro de `0x01641294`.
- `0x00B07D9F`: guarda o mapa de base no campo `+0x1C` da classe (vtable `0x01D7D8BC`). `0x00B089D1`, `0x00B08A7D`, `0x00B08AD4`, `0x00B08C96` e `0x00B0AB06` (posições `+0x2C` a `+0x3C`) cuidam só dos obeliscos (modelos `0x88E` a `0x892` e `0x59B`) e repassam os outros objetos à classe do mapa de base.

### Labirinto das Dimensões (mapa 115) — `unpacked_main.exe`, base Part 1-1

- `0x00BB03F8`: carrega a sala. O mapa 115 não tem `EncTerrain116.map` próprio: o terreno de cada área vem de outro mapa (o número da sala no pacote).
- `0x00BB08B4`, `0x00BB0EB0`, `0x00BB1530`, `0x00BB17CD`: recortes de camadas, alfa, altura e atributos a partir do canto da sala.
- `0x00BB10E7`: recorte dos objetos com as constantes 14 (`0x01D55CC0`), 7 (`0x01D53E78`), 0,5 (`0x01D53ECC`) e 100 (`0x01D53E7C`): margem de 14 casas em x e 7 em y, centro da casa (+0,5) e 100 unidades por casa. `0x00BB1C20` testa se o objeto está dentro da caixa e `0x00BB1CAB` subtrai o canto mínimo. Reproduzido em `web-poc/src/world.cpp` (`world_clip`).
- Paredes (`EncTerrain116.att`) e luz (`TerrainLight`) são sempre as de `World116`.
- `0x0149A115`: no clique em NPC, o tipo `0x2F6` (758, Portal das Dimensões) abre `winLabyrinthReboot` (via `0x00FD4D17`).
- Vtables: `CGMLabyrinthOfDimension` `0x01D81E9C`, entrada `0x01D81CC8`, informação `0x01D93A30`. Tratador do pacote 77:01 perto de `0x0102FAF6`.
- Criação dos monstros (`0x00BAEB0F`, emulada por `web-poc/tools/monstros.cjs`): 754 → `Monster304`, 755 → `Monster305`, 756 → `Monster306` (escala 1,1), 757 Duende → `Monster273` (escala 0,75).
- Constantes da interface (GFx): estado da missão NONE 0 / IN_PROGRESS 1 / FAILED 2 / COMPLETE 3; portões N 0, S 1, O 2, L 3; fundo ENTRANCE 1 / NORMAL 3; ícone GOAL 3; liga com 5 linhas; 41 andares.

### Tormented Square (mapas 102 a 106): `unpacked_main.exe`, base Part 1-1

- `0x00811E61` em diante: a criação das telas guarda cada uma em um campo do gerenciador (`0x0080E58C` devolve o gerenciador):
  - `OrdealSquareEnterMenu` em `+0x1B0`;
  - `BattleCoreDialog` (três);
  - `OrdealSquareBattleEnter` em `+0x1D4` (`0x008122EC`).
- Resposta de conversa com NPC (S2C `0xC5`, tratador `0x0104CBBD`):
  - o tipo de janela 0x21..0x39 passa pela tabela `0x0104DA09`;
  - a janela `0x34` (enviada por `NpcLevine`, NPC 695) chama `0x0104D74A`, que abre `+0x1D4` = `OrdealSquareBattleEnter`.
- `0x01039F42`: tratador da resposta do horário do torneio (DB:00). Com resultado 0 em `+5`, preenche `OrdealSquareEnterMenu` (`+0x1B0`) pelos bytes `+6`, `+7` e pelos dados a partir de `+8` (`0x008A6D9B`).
- Os mapas 102 a 106 usam todos o cenário de `World103` (já em `web-poc/web/pastas.js`).
- Criação dos monstros (`web-poc/tools/monstros.cjs`):
  - Goblins dourados: 652 → `Monster20` (escala 0,8), 653 → `Monster40` (1,8), 654 → `Monster43` (1,8), 655 → `monster257` (2,0);
  - Goblins do Caos: 709 → `Monster270`, 710 → `Monster271`, 711 → `Monster272`, 712 → `Monster273`, todos com escala 0,5;
  - Levine (695) → `NPC_LIVAIN` (escala 1,19).
- Telas GFx (decompiladas):
  - `OrdealSquareBattleEnter`: `SetText(título, diálogo)`, `SetIndexBtnText(i, texto, ativo)` com 8 vagas (`btnSelect0..3` na tela), retorno `onClickIndexBtn(i, uid)`;
  - `OrdealSquareBattleCnt`: `SetText(título, principal, secundário, ok, cancelar)`, `SetTimer(n)`, que ao zerar chama `onCancelBtnClick`; retornos `onOkBtnClick` e `onCancelBtnClick`;
  - `OrdealSquareScore`: quatro quadros, com a própria equipe no quadro 2 (`HeroParty_Slot_Index`); `SetPartyNameInfo(equipe, nome)`, `SetPartyRank/SetPartyRank2(quadro, equipe, lugar, pontos)` (equipe −1 limpa o quadro); `SetMatchInfo(rodada, tempo, estado)` só escreve o tempo com estado 1;
  - `OrdealSquareResult`: `InitText`, `SetResultInfo(lugar, equipe, pontos)`, `SetResultExplain`, `SetHeroRankPosition`;
  - o fechar chama `CloseWindow`.

### Inventário expandido, dividir, juntar, desmontar e segunda página do baú (`unpacked_main.exe`, base Part 1-1)

Leitura estática: as strings vieram das telas GFx `InventoryFrame`, `ExtensionBagFrame`, `DivideWindow` e `StorageInven`, e cada endereço abaixo é o ponto do código que usa a string.

| String (VA da string) | Uso em código | Observação |
| :--- | :--- | :--- |
| `SetRepairMode` (`0x01D66340`) | `0x008F0943` | Modo do inventário: 1 consertar, 2 desmontar (`ItemDecomposition`), 3 dividir (`CGOverlapItemSplitRequest`) |
| `SetBtnBundleIntervalDisable` (`0x01D66458`) | `0x008F2E66` | Botão Juntar (`CGBundleItemInventory`), com intervalo entre cliques |
| `SetExtensionBagNumber` (`0x01D6393C`) | `0x008C64EB` | `ExtensionBagFrame`: 4 bolsas de 32 casas. O servidor S22 libera 2 (`m_InventoryExpansion`, item 14,162) |
| `OnClickDivide` (`0x01D623C0`) | `0x008A909C` | `DivideWindow`: `SetText`, `SetItemInfo(max)`, `OnClickDivide(n)`, `OnClickCancel` |
| `SetExtend` (`0x01D70CB0`) | `0x009A2CDA` | Segunda cópia de `StorageInven` para as casas 120 a 239 do baú (item 14,163) |

Mapeamento web: `web-poc/web/inventory.js`, `web-poc/web/storage.js` e `web-poc/server/satchel.mjs` (docs, seção 42).

### Artefatos (`ArtifactFrame`, base Part 1-1)

- `UpdateBG` (`0x01D5F398`), usado em `0x00877FC8`:
  - percorre as casas do tabuleiro (objeto em `this+0x98`);
  - manda uma lista de `{Index, State}`; o `Index` é `y*10+x` (`imul $0xa`);
  - antes disso, se a linha da casa e a linha da peça forem as duas ímpares, o x anda +1 (o deslocamento da grade hexagonal).
- `SetSlotData`: `0x01D5F320`, usado em `0x0087730F`.
- `OnClickSlotBoard`: `0x01D5F464`, usado em `0x00879D73`.
- Tela `ArtifactFrame` (GFx), lida em AS2:
  - pede `SetSlotInfo(index, x, y, w, h)` para cada uma das 105 casas;
  - x, y são o centro da casa, em relação a `mcArtifactFrame`;
  - as linhas ímpares não têm a casa x = 9.
- Chamadas que a tela faz para fora: `OnClickSlotBoard`, `OnClickRSlotBoard` (via `onReleaseAux` com `buttonIdx` 1), `OnOverSlotBoard`, `OnOutSlotBoard`, `OnClickExpand` e `OnExpandContractNode(form, type)`.
- O que a tela recebe:
  - `SetSlotData([{Index}])`, só as casas válidas;
  - `UpdateBG([{Index, State}])`, com os estados NONE 0, ENABLED 1, DISABLED 2 e FULLSET 3;
  - `SetFullsetEffect(bool)`, `SetOptionText(html)`, `SetOptionListData(árvore)`, `SetCurrentPage(i, n)` e `InitText({Title, OptionListTitle})`.
- O índice da tela é o mesmo `pos` do servidor (`pos % 10` linha, `pos / 10` coluna). Os 22 índices válidos (`Spider_Slot.mab`) são 22, 27, 32 a 36, 44, 45, 52 a 56, 64, 65, 72, 73, 75, 76, 82 e 87.
- Classes que existem no `main.exe` e não foram abertas: `MUArtifactEnchantPage`, `MUArtifactRankUpgradePage`, `MUArtifactRankUpgradePopup`, `ArtifactPackManager` e `ArtifactManager`.

### Mineração e fogos (`unpacked_main.exe`, base Part 1-1)

- Ação 416: passo de 0,29 (`0x01642BCF`, constante em `0x01DA68FC`), 46 quadros. A rotina de passo vai de `0x01641C59` a `0x01642BCA`; leitura em `0x00AB2CF1`.
- Batidas nos quadros 7, 16, 25, 34 a 34,5 e 43 a 43,5.
- `CreateEffect`: `0x011A46C8`. `PlayBuffer`: `0x007B2019`.
- Efeitos: `0x5B2`, `0x5B3` e `0x5B4` são os buracos (subtipo 1 a 3 é a cor); `0x5B8` é a faísca da picareta (escala 0,5, cor 0,8/0,2/0, 110 à frente); `0x7FCA` subtipo 0 é o foguete, com os sons `0x58` e `0x59`, e se abre em 80 pedaços (`0x0125C84A`).
- `ProtocolCore`: tabela de saltos em `0x0105BD9C` (salto em `0x010550C3`). Recebimento da mineração: `0x0102B8B0`; gerente: `0x00A809CF`; resultado no fim do gesto: `0x00A811B4`.
- Textos: 3745 a 3748, 3764, 3814 a 3825, 4017 a 4019 e 4140.

### Telas de caça (`HuntRecord`, `AutomaticMacro`, `RebuyList`)

Observado nos arquivos GFx do cliente, ao executá-los na versão web:

- `HuntRecord`: o clipe raiz se chama `scene` e a tela se procura em `_root.scene`. Ela avisa que nasceu chamando `HuntRecord` no próprio construtor, e não `UIInit`. É preciso chamar `noTest()`; sem isso aparece a bancada de teste do estúdio (`_TestController`).
- `HuntRecord.close()` esconde `_root` inteiro, e avisa antes com `closeWindow` (inicial minúscula).
- `setMiniInfo` recebe os totais da sessão: a tela divide pelo tempo.
- `AutomaticMacro`: o clipe não tem nome de instância; a classe registrada é `g_mcAutomaticMacro`. `SetVisible` chama `CancelAutoStart` quando a espera está ligada.
- `RebuyList` pede a peça `MUGremoryItemRenderer_004`, exportada como `MuGremoryItemRenderer_004`: nomes de peça não diferenciam maiúsculas.
- `NpcShop.SetVisibleRepair(true)` esconde `mcRetract`, onde fica `btnRebuy`: a recompra só aparece em loja que não conserta.

### Season Pass (`SeasonPass`, base Part 1-1)

- O nome da tela é carregado em `0x0081401F` (texto em `0x01D5A748`). A classe começa em `0x0097A4AF`.
- Textos da tela: `0x0097A4E6` a `0x0097AB73` (6158 a 6183 e 6269 a 6276). Confirmação de receber (`OpenCaution2`, texto 6252): `0x0097D1D6`.
- Chamadas da tela para o programa: registradas entre `0x0097D700` e `0x0097DC00`.
- Data de fim (texto 6166): `0x0097C19C`.
- A tela se procura em `_root.mcSeasonPass`: o clipe precisa ter esse nome.
- Estados dos prêmios: 0 recebido, 1 pode receber, 2 desligado, 3 falta nível. Cabem 6 missões por página. O botão do Passe Especial começa escondido.
- A tecla que abre a tela não foi localizada.

### Torneios de Mait (`EventInfo`, `OrdealSquareEnterMenu`, `StrongestMatch*`): `unpacked_main.exe`, base Part 1-1

- `0x01498D11`: o clique no NPC 643 (`0x283`, Mait) abre `EventInfo` (gerente `+0x188`) com `0x008BF86D(5)` e depois `SetSelectMatch(3)` (`0x008BFA73`).
- Estados (`MATCH_INFO_STATE_*`): -1 nenhum, 0 fora, 1 pedir prêmio, 2 líder, 3 membro, 4 lista de prêmios, 5 escolher torneio. Os estados 2 e 3 ligam o relógio de 30 segundos (`0x008BF8DA`).
- Criação das telas: `EventInfo` em `0x00813753` (alinhamento 0), `StrongestMatchMenu` em `0x0081182B`, `StrongestMatchRank` em `0x008118AD` e `StrongestMatchResult` em `0x00811932` (alinhamento 9). `OrdealSquareEnterMenu` fica em `+0x1B0` (nome usado em `0x00811E62`).
- Pacotes do menu: `AF:03` (Survival) e `DB:00` (Tormented Square). No Survival, `AF:05` entra e `AF:07` pede a classificação (tipo 1 eliminatória, 2 semifinal).
- Textos do pedido de entrada em dupla: `0x008C08AE` a `0x008C0E46` (4399 a 4405 e 4413). Recusas de `AF:05`: a partir de `0x01036225` (4041 a 4045, 4056 e 4065 a 4069).
- Contagens do Survival (`0x92`, tipos `0x16` a `0x19`): `0x0071DBC0` (textos 824, 4052, 826 e 827).

### Movimento, ajudas no corpo e subida de nível

| Endereço | O que é |
| :--- | :--- |
| `0x011713BA` / `0x011731FB` | SetPlayerWalk / SetPlayerStop: ação conforme arma, asa, mapa e contador de corrida (corre a partir de 40) |
| `0x01641C39` | Tabela de velocidade das ações do Player; SetPlayerWalk regrava as de 50 a 60 e de 79 a 90, com valores próprios para a classe 6 |
| `0x014A86B9` | Mapa debaixo d'água: 7, 24 a 29, 36, 128 a 130 |
| `0x00B92B59` | Mapa em que todos voam: 132 |
| `0x0117F026` | 1 arco, 2 besta |
| `0x00FDFABC` / `0x00FDB952` | Cria / apaga os efeitos de uma ajuda (número, objeto) |
| `0x01063585` / `0x0106331E` / `0x01063449` | Tem / põe / tira a ajuda (this = objeto + 0x358) |
| `0x01141C87` | RenderCharacter; o que cada ajuda desenha por quadro está entre `0x01150000` e `0x01154100` |
| `0x0160464C` | Cor do corpo com veneno (0,3 1 0,5), gelo e atordoado (0,3 0,5 1) e outros; escreve em corpo + 0x54 |
| `0x012FD476` | RenderEffectShadows: círculos no chão |
| `0x00FF9BA0` / `0x01018960` | Efeito de subir de nível (dos outros / próprio) |
| `0x0117EFFE` | 1 da terceira classe em diante (`0x0117E59E` dá a evolução pelos 16 bits altos) |

Subir de nível: até a segunda classe, 15 fitas `0x7F78` sub 0 e o círculo `0x7F84`; da terceira em diante, uma fita sub 0x2D e 19 sub 0x2E, sem círculo. Som `0x98` nos dois. Campo do objeto `+0x3B`: tipo (1 = jogador).
Evidência: leitura estática e execução das rotinas no emulador (`web-poc/tools/emu.cjs`, `tools/magias/ajudas.cjs`).

### `MUDefines` nas telas GFx

A classe `Common.Global.MUDefines` vem copiada em 37 arquivos `.ozg`, com 311 a 424 constantes, e cada cópia só se registra se a classe ainda não existe. Alguns valores também mudam entre versões (`MACRO_MAIN_ARRAY_MAX` 34 ou 36; `SKILL_TREE_4TH_LINK_STATE_NONE` 5 ou 7; `MYQUEST_INFO_TYPE_JOB_CHANGE` 1 ou 2). Quem reunir as telas num único `_global` precisa tratar a ordem de carga.

### NPC 257 (Shadow Phantom Soldier)

Leitura estática e execução emulada de `MuClient/unpacked_main.exe`.

| VA | O que faz |
| --- | --- |
| `0x0117D571` | Monta a elfa: asa `0x22F0` (12,3) em `+0x21AC`; peças `0x1905`, `0x1B05`, `0x1D05`, `0x1F05`, `0x2105` (conjunto 24) com nível 13; escala 1; classe 18 convertida por `0x01181E95`; altura +70. Chamada só em `0x01164A42` |
| `0x01173397` | SetPlayerStop: `+0x14E == 257` entra sempre no ramo de voo (elfa: ação 25) |
| `0x01188BE6` | Único outro teste direto do número 257 em `+0x14E` (texto/som 0x723) |

## Minigames e avisos (`unpacked_main.exe`, leitura estática; portado em `web-poc/`)

| VA | O que faz |
| --- | --- |
| `0x005637E0` | `Math.max` do GFx: `a > b ? a : b`; com NaN devolve o segundo |
| `0x00563850` | `Math.min` do GFx: `a < b ? a : b`; com NaN devolve o segundo |
| `0x01DEBD30` | Tabela de funções de Math (nome, função) |
| `0x009C1331`, `0x0092A09A`, `0x009DDE00` | Código das janelas dos minigames |
| `0x01D69A94`, `0x01D604AC`, `0x01D6354C`, `0x01D69384` | Vtables das janelas dos minigames |

Tipos de aviso em AlarmFrame (`AddBanner`): 7 MU Rummy, 8 bombas, 9 Jewel Bingo, 11 bolas. O tipo 0 é o desenho "Event Inventory", usado quando a lista vem sem tipo.

Listas de JewelBingo.ozg, sem elemento inicial de sobra: `SetTile` [resultado, 25 casas, 6 contagens]; `SetJewel` [resultado, joia, sorteios, 12 linhas, 25 casas, caixa]; `GameResult` [25 casas, 12 linhas, centro, comuns, joias].

## Battle Soccer e guerra de guildas (`unpacked_main.exe`, leitura estática; portado em `web-poc/`)

| Endereço | O que é |
| :--- | :--- |
| `0x01D85864` | Vtable de `CNewUIBattleSoccerScore`; construtor em `0x00C4F277`, criação em `0x00CC41E0` na posição (509, 359) |
| `0x00C4F3BA`, `0x00C4F46F`, `0x00C4F4BD` | Desenho do placar: entrada, moldura de 131 x 70 (`newui_Figure_ground`) e conteúdo |
| `0x0748468A`, `0x0748468B` | Em guerra; em Battle Soccer |
| `0x0748468F` | Time: 0 vermelho (255, 60, 0), outro azul (0, 150, 255) |
| `0x074846BA` | Há um Battle Soccer para quem assiste |
| `0x074847DC`, `0x074847E8` | Nome da guilda rival; os dois pontos |
| `0x074847F4` | Nomes dos dois times para quem assiste, 9 bytes cada |
| `0x01009DB0` | Recebe o começo da guerra (textos 526 e 533) |
| `0x0104B9C9`, `0x0104BAEF` | Ponto de uma guilda (texto 534); placar para todos |
| `0x01145D5F` | Cor da capa por time: (1; 0,2; 0) e (0; 0,2; 1) |
| `0x01141AAB`, `0x0113664C` | Desenha a capa de pano; monta a capa. No futebol ela é simulada, com 10 x 10 pontos, no osso 19 |

## Monster Soul, Moss, desmontagem, marca elemental e corvo (`unpacked_main.exe`, leitura estática; portado em `web-poc/`)

| Endereço | O que é |
| :--- | :--- |
| `0x00938EB0`, `0x009390FE`, `0x009391AA` | MonsterSoulReward: textos, título e botões |
| `0x009395A0` | MonsterSoulReward: pergunta antes de trocar |
| `0x00EED962` | Lista de prêmios por nível do conversor |
| `0x0091DB00` a `0x00922800` | `CGFxMBoxShop`, loja do Moss (textos 5207 a 5215); global em `0x07476138`; os quatro prêmios à mostra vêm de `mboxshop(kor).txt` |
| `0x008F0CB5` | Único pedido de desmontagem: modo 1, sempre manual |
| `0x008F3FEC`, `0x008F4473` | Pacote da desmontagem |
| `0x008F1440` a `0x008F1718` | O que não pode ser desmontado |
| `0x00984080` | Marca elemental do pentagrama: campo `+0x80`, textos 4767 a 4790 |
| `0x00A00A70` | Envio das ordens do corvo, magias `0x96` a `0x99` |
| `0x00A00D0C` | Descrição das ordens, textos `0x4C3` a `0x4CA` |
| `0x008A2D78`, `0x008A2AA8` | Janela de comandos: Seguir é a ação 9 |
| `0x008A271B` | Escolha de pessoa: outro jogador (`+0x3297` = 1) a até 2 casas em X e em Y (`0x008A2808`, `0x008A280E`); não vale para as classes `0x3EA`–`0x3EC`. Objeto: `+0x78` ação, `+0x7C` ponteiro (9), `+0x80` pessoa sob o ponteiro, `+0x81` ao alcance |
| `0x008A2E6D`, `0x008A29FA` | Qualquer clique devolve o ponteiro e encerra a escolha |
| `0x008A2EDF` | Placa 128x32 (imagem `0x7D63`, `newui_cursorid_wnd.jpg`) no ponteiro +5, nome centrado em +69, +12: branco ao alcance, vermelho fora. `CursorID.tga` carregado em `0x01630C26` |

Papai Noel (NPC 465) no mapa 62: modelo 2662, `Npc/npcsanta`, escala 1,7, lido de `0x0115F7EF` por `web-poc/tools/monstros.cjs`.

## Capas de pano, magias dos monstros e efeitos do Castle Siege (`unpacked_main.exe`, leitura estática e emulação; portado em `web-poc/`)

| Endereço | O que é |
| :--- | :--- |
| `0x00D722D6` | `CPhysicsCloth`: criação (vtable `0x01D89E70`) |
| `0x00D72F7A`, `0x00D732F1` | Prende os pontos do pano ao osso |
| `0x00D737FC`, `0x00D7383D` | Move2(0,005; 5) e um passo; chamado de `0x01141937` |
| `0x00D73BD9`, `0x00D73EE9` | Molas; limite de estiramento |
| `0x00D71E88` | Bola que afasta o pano |
| `0x00D741CB` a `0x00D7471A` | Desenho |
| `0x00D76417`, `0x02279054` | Vento |
| `0x01182597` | AttackEffect dos monstros, chamado por `0x0118A926` enquanto `char+0x29` > 0 |
| `0x00C3D474`, `0x00C3B7EE` | Repassam às classes de mapa (vtable de 31 entradas) |
| vtable `+0x4C`, `+0x54`, `+0x58`, `+0x5C` | MoveMonsterVisual, RenderMonsterVisual, AttackEffectMonster, SetCurrentAction |
| `0x01D7FD88`, `0x01D82350`, `0x01D84060`, `0x01D8561C` | Classes dos mapas de Ferea, Nix, Lord Silvester e Selupan |
| `0x01083DBC` | PlayAnimation: grava PriorAction (`obj+0x2C`) quando o quadro inteiro muda |
| `0x0102E876` | Pacote `0x69`, magia de monstro |
| `0x01619DEC` | Carrega as imagens dos monstros |
| `0x00B1F582` | Portão (modelo `0x7F2`) e estátua (`0x7F3`) quebram; chamado de `0x011916C5` |
| `0x00C5C03F` | Dispara a pedra da máquina: efeito `0x48E` (tipo 1) ou `0x48F` (tipo 2), do chão + 500 até a altura 100; som `0x1EC` |
| `0x00C5C23D` | A mesma pedra, vinda de um ponto fixo |

### Luz dos modelos (Observado: disassembly e emulação de `unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x01085439`, `0x010854D7` | `BMD::Transform`: duas intensidades por normal. A primeira, com (1.3, 0, 2) e os valores recebidos (0,4; 0,8; mínimo 0,2), vai ao buffer pedido; a segunda, com (1.3, -0.5, 1.8), sempre a `0x07489848` |
| `0x0209A028` | escolhe a direção (1.3, 0, 2); vale 1 e só é lido |
| objeto `+0x3B`, modelo `+0xCB` | tipo: 1 jogador, 2 monstro, 4 NPC, 8 armadilha, 128 outros; copiado em `0x01579329` |
| `0x0115D829`, `0x0119BC33` | personagem nasce com tipo 1; tipo de cada número de monstro |
| `0x0108897D`–`0x01088B33` | `RenderMesh`: tipos 1 e 4 usam BodyLight x segunda intensidade + 0,2 |
| `0x01088B38` | `RenderMesh`: os outros usam BodyLight x primeira intensidade |
| modelo `+0x50` | LightEnable; 0 usa BodyLight sem direção |
| `0x0108D34A`, `0x014D95BA` | `RenderLinkObject` e cristais do +15 desligam LightEnable |
| peça `+0x24` | objeto próprio da asa ou arma (tipo 0); a cor vem de `personagem + 0x1C0` |
| `0x016305EA`–`0x0163074A` | carga dos ponteiros: conserto `0x7543`, desmontar `0x754C`, não se desmonta `0x754D`, dividir `0x754E` |
| `0x014B1634`, `0x008F1731` | escolha do ponteiro ao desmontar; 0 = o item se desmonta |

### Botão "Ir agora" das missões (Observado: disassembly de `unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x009441A9`, `0x009442EF` | cliques `onClickbtnLeaveGuideQuestImmediately` e `onClickbtnLeaveQuestImmediately` |
| `0x00ACCBE5` | missão guia: mesmo mapa e com caminho, anda; senão envia F6:54 (`0x00ACC9E0`) |
| `0x00AD1131` | missão comum: cumprida vai a `0x00AD17B4` (F6:7D, `0x00AD1A94`, se veio de NPC); senão `0x00AD13ED`, igual à guia, com F6:7A (`0x00AD19E2`) |
| `0x0209A5CC` | número do mapa atual |
| `[0x0A857CD4]` `+0x188`, `+0x18C` | casa X e Y do personagem |
| missão guia `+0x24`, `+0x28`, `+0x2C` / comum `+0x20`, `+0x24`, `+0x28` | mapa, X e Y do objetivo |
| `0x0106A56F` | guarda o destino e procura o caminho (1º argumento: 1 guarda para depois da viagem, 2 anda já); devolve 1 se achou |
| `0x014B65B2` | envia a caminhada |

### Voz da pessoa (Observado: disassembly de `unpacked_main.exe`)

| Endereço | O que é |
| :--- | :--- |
| `0x01170FFF`–`0x011710B6` | `SetPlayerShock`: sons 105 a 107 (homem), 109 e 110 (mulher), 454 (Dark Lord, 4 em 5) |
| `0x01170DFD` | no Fenrir (`0x1A25` = 13,37): 1 em 3, sons 700 e 701 |
| `0x011757C8`–`0x0117581A` | `SetPlayerDie`: 108 (homem), 110 (mulher), 455 (Dark Lord); `0x01175834` soma o 697 no Fenrir |
| `0x011756FC` | mapa de Chaos Castle (`0x0071BFB0`: 18 a 23, 53 e 97): sons 94 e 95 no lugar do grito |
| `0x008F432F` | é mulher: classes 2, 5, 7, 8, 9, 12 e 14 |

### Magias 47 e 59, velocidade na ficha e textos das magias (Observado: disassembly e emulação de `unpacked_main.exe`)

| Endereço / arquivo | O que é |
|---|---|
| `0x00E15C13` | gesto por magia: 49 → ação 245, 62 → 244, 76; a 47 (Impale) não aparece e usa o golpe comum da lança (121 a 125) |
| `0x00894102` | ficha: classes 0, 5 e 8 mostram a velocidade de magia, as outras a física; o texto 4286 leva também o limite da classe |
| magia 59 | combo: cria o modelo `Skill/combo`, 60 fitas `Effect/flare01.jpg` no alvo e toca `eCombo.wav` |
| `Local/skilltooltiptext.bmd` | 592 registros de 808 bytes a partir do byte 4, XOR `FC CF AB`, textos em EUC-KR |
| `Local/skill.bmd` | 750 registros (0 a 749), arquivo antigo; byte 97 do registro: arma pedida (1 corpo a corpo, 2 espada, 4 lança, 5 arco, 7 punho) |

### Itens fora do corpo e malhas ocultas (Observado: disassembly e emulação de `unpacked_main.exe`)

| Endereço | O que é |
|---|---|
| `MODEL+0xA5` | 1 = fora do corpo; ligado em `0x015F2FCD` pelo 10º argumento de `0x015F2F08` (bolsa `0x014C46BD` e `0x014C4A21`, chão `0x015F6844`: 1; vestido `0x014D8980`: 0) |
| `0x01088149`–`0x010887BA` | RenderMesh: com a marca, pula as texturas `0x7725` (skin, level), `0x77C7`, `0x7818`, `0x7869` (HQskin, 2, 3), `0x7776` (hair), `0x78BA` (HQhair) e `0x791C` (face); `0x791A` (hid) nunca é desenhada |
| `MODEL+0x3C` | tipo da malha: 1 `nude_` (some fora do corpo), 2 `cotton_`, 3 `cotton2_` |
| `0x00A43F60`–`0x00A445F6` | texturas dos itens: `%sTexture\%s`; prefixos `skin_`, `level`, `hid`, `hair_`, `HQskin`, `HQlevel`, `field_` (na bolsa entra `X.tga`) |
| `0x00A031DB` | textura já carregada com o mesmo nome, usada quando falta na pasta |
| `0x0162FC32`, `0x0162FF8C` | outro carregador: pasta, mesmo nome já carregado, `Data\Item\`, `Data\Item\Texture\`; regras de nome (`ski`, `hai`, `face_`...) |
| `0x014C33B7` | modelo da bolsa: 8,59 e 8,83 → `Armor_inventory60`; 8,60 e 8,136 → `ArmorMale61_inventory`; 8,61 → `ArmorMale62_inventory`; 8,73 → `ArmorMale74_inven` |
| `0x793F+i`, `0x7948+i` | `InvenArmorMale40+i` e `InvenPantsMale40+i` (i de 0 a 5); `0x7945`/`0x794E` e `0x7946`/`0x794F`: `LuckyItem/65` e `70`; `0x7950`/`0x7951`: succubus |
| `0x0108CCDA` | índice da malha pelo nome da textura (exato, com maiúsculas; -1 se não há) |
| `0x00A44B5F` | variante dos conjuntos novos pelo índice (0 a 5; tabelas `0x00A44BEF` e `0x00A44BD3`); escolhe as malhas de Imperial e Dominion em `0x01570297`–`0x015740AA` |
| `0x0108AB80`, `0x0108B336` | RenderBody pula as malhas com marca de oculta (`0x0108CFEE`, `+1`) |
| `0x01088D9A`, `0x01088DBA` | cromo pula malhas com `N` na marca e texturas `0x7724` a `0x7909` |
| camada `0x80000` | cromo com a normal direta na imagem (`0x01089700`); sem imagem usa `0x800B` = `Effect\2.jpg` (`0x01089CF4`); corre `(t % 10000) × 0,0003` (`0x01500D80`) |
| `0x016184CF` | Papais Noéis 468 a 475: textura `xmassanta` + (modelo − `0xA59`) |

### Dica dos itens: linhas e números (Observado: arquivos do cliente e disassembly de `unpacked_main.exe`)

| Endereço / arquivo | O que é |
| :--- | :--- |
| `Data/Local/itemtooltip.bmd` | 11264 registros de 136 bytes + 4 de CRC; XOR `FC CF AB` recomeça a cada registro; grupo u16, índice u16, nome de 64 bytes (EUC-KR); do byte 76 ao 135, 15 pares i16 (número do texto, cor), -1 = nada |
| `Data/Local/itemtooltiptext.bmd` | contagem u32 e registros de 260 bytes; XOR `FC CF AB` e `F1`; número u16, texto de 256 bytes, código do valor u16 (65535 = sem valor) |
| `0x00CAA5C0` (tabela `0x00CAD288`), `0x00CAA5EF` (bytes `0x00CAD41C`, tabela `0x00CAD2E0`) | escolha do valor pelo código: 0 a 21 e de 102 em diante |
| códigos 11, 12, 19, 20, 21, 122 | poder mágico (`item+0x28`), dano da magia (a até 1,5a), dano mágico da arma, defesa elemental do escudo, taxa de acerto (`item+0x30`), poder de combate (`item+0x2C`) |
| códigos 114, 123, 124 | fórmulas 17, 52 e 53 do bloco `Character` do `FormulaData.xml` |
| `0x00A3CCA2`–`0x00A3CFD9` | poder mágico: metade do poder + 2 × nível; cetro (KindB 6) só a metade |

### Efeitos do corpo e vozes dos monstros

| Endereço | O que faz |
| :--- | :--- |
| `0x01195037` | rotina central por modelo (tipo em `obj+0x5C`), chamada a cada passo; tabelas em `0x0119B4B7` e `0x0119B4E7` |
| `0x01490F8C`, `0x01490E13` (lista em `0x0A8947C8`) | brilhos refeitos a cada quadro, presos aos ossos |
| funções virtuais 19, 20 e 21 dos mapas | movimento, efeito e desenho do corpo por mapa |
| tipo `0x7C5` (Poison 39, Shadow 36) | 42 `Effect/Shiny02` de 80 × 160, mistura 4 (escurece), um por osso |
| `0x0165DAE7`-`0x0165DBBC` | `RenderSprite`: imagem de 3 canais usa `glColor3fv`; de 4, opacidade = vermelho, menos `0x7F49` (sangue) e `0x7DF3` (Hit) |
| `0x011756FC`-`0x01175841` | som da morte: Chaos Castle explode (94 e 95); modelo próprio usa `modelo+0xBE`; corpo de personagem usa 108, 110 (mulher, `0x008F432F`) ou 455 (Dark Lord) |
| `0x01180F87` | corpo de personagem que mesmo assim usa o som do modelo: `obj+0x60` em `0x422`, `0x423`, `0x424`, `0x426`, `0x427`, `0x428` |
| função virtual 28 dos mapas; `0x00AE80E6`, `0x00B3F74F`, `0x00B8BD97`, `0x00C125CC`, `0x00C18814`, `0x00BFC943` | sons por ação dos monstros de cada mapa |
| `0x00B8152A`, `0x00B80ED4` | morte do Kundun: `mKundunDestory` (478), depois `mKundunShudder` (477) |
| `0x0119AC1C`, `0x0119A84D`, `0x0119AC75` | morte do Golden Erohim (528), do Golden Hell Maine (610) e do Goblin do Labirinto (1103) |
