# IGC.ChatServer.exe

Documentação técnica do servidor próprio de salas de conversa da lista de amigos (`IGC.ChatServer.exe`), alinhado ao `DataServer` (ExDB) e ao `main.exe 1.21.28.0`.

---

## Metadados do Binário

- **Arquivo gerado:** `C:\MuServer\7. ChatServer\IGC.ChatServer.exe`
- **Versão / Build:** `Season 22` (projeto próprio)
- **Arquitetura / ABI:** `x64` / `/MT` (`MultiThreaded`), `/W4`, `/sdl`, `SubSystem=Windows`
- **Image Base:** `0x140000000` *(padrão PE x64)*
- **Projeto C++ correspondente:** `zSources/ChatServer/ChatServer.vcxproj` (`ChatCore.h`, `ChatServer.cpp`, `ChatUI.cpp`)
- **Configuração / Dados:** `MuServer/7. ChatServer/config.ini` (UTF-8 sem BOM), `MuServer/7. ChatServer/Data/Languages/English.ini`, `ProhibitedWordsPath` (default `Data\ProhibitedWords.xml`, configurado como `..\Data\ProhibitedWords.xml`)

---

## Protocolo e Fluxo de Rede

### Lado ExDB (`DataServer`, porta padrão `56906`)

| Struct | `sizeof` | Alinhamento / Offsets Chave | Opcode | Descrição |
| :--- | :--- | :--- | :--- | :--- |
| `ExdbLogin` | `0x50` | `#pragma pack(1)`, `ServerCode` em `+0x38` | `0xC1:00` | Login do ChatServer (`Type = 2`) |
| `ExdbCreateReq` | `0x20` | `#pragma pack(1)` | `0xC1:A0` (in) | Requisição de criação de sala (`Name`, `FriendName`, `Number`, `ServerId`, `FriendNumber`, `FriendServerId`) |
| `ExdbCreateResult` | `0x2C` | `#pragma pack(1)`, `Ticket` em `+0x20` | `0xC1:A0` (out) | Resposta de criação (`Result = 1` sucesso, `Result = 0` falha) |
| `ExdbInviteReq` | `0x16` | `#pragma pack(1)` | `0xC1:A1` (in) | Convite para sala existente (ignora se membro já está online na sala) |
| `ExdbInviteResult` | `0x14` | `#pragma pack(1)`, `Ticket` em `+0x10` | `0xC1:A2` (out) | Ticket gerado para o convidado |

### Lado Cliente (`main.exe 1.21.28.0`, porta padrão `56980`)

| Direção / Opcode | Função (`ChatServer.cpp`) | Paridade (`unpacked_main.exe 1.21.28.0`) | Observações |
| :--- | :--- | :--- | :--- |
| C2S `0xC1:00` | `TryJoin` / `ReadTicket` | `0x0070D1FC` (16B, XOR32 + `Xor3`) | Ticket validado `1..0xFFFFFFFF`, único por sala, uso único |
| S2C `0xC1:00` | `OnClientPacket` | `0x00FED147` | Envia `{ 0xC1, 0x04, 0x00, 0x00 }` em falha (exibe erro `0x422`) |
| C2S `0xC1:01` | `OnClientPacket` | `0x0070D37A` | Desconecta e dispara `S2C 0x01:01` |
| S2C `0xC1:01` | `SendMemberEvent` | `0x00FED51F` | `sub=0` entrou / `sub=1` saiu (`15B`) |
| S2C `0xC2:02` | `SendMemberList` | `0x008CF1DA` | Header `8B`, stride `0x0B`, limite `count < 255` e `size <= 65535` |
| C2S / S2C `0xC1:04` | `OnChatMessage` | `0x0070DAF5` / `0x008CFC33` | Limite estrito `1..100` bytes (`0x008CFC63: cmp eax, 0x64`), `FilterWords`, `out[4] = length`, log SQL assíncrono |
| C2S `0xC1:05` | `OnClientPacket` | `0x0070D9CF` | Keepalive |

---

## Banco de Dados (Log Assíncrono via ODBC)

- **Tabela:** `dbo.IGC_ChatServer_MessageLog` (`RoomID int`, `Sender varchar(10)`, `Receiver varchar(10)`, `Message nvarchar(1024)`, `SentAt datetime`)
- **Configuração em `config.ini`:** `[General] LogMessagesToDatabase`, `MessageLogCleanerSaveLastDays` (executa limpeza inicial + a cada 24h) e `[Database] Name`, `Address`, `Port`, `User`, `Password`.
- **Resiliência:** ignora silenciosamente se valores forem placeholders (`SQL_INSTANCE\IP`, `DB_USER`, `DB_PASSWD`); thread dedicada (`MAX_SQL_QUEUE = 2000`); fallback de drivers (`ODBC Driver 18 for SQL Server`, `ODBC Driver 17 for SQL Server`, `SQL Server Native Client 11.0`, `SQL Server`).

---

## Notas de Comportamento e Correções Aplicadas

- **Rede:** `SplitPackets` exige `minSize = 4` para `0xC2`/`0xC4`; `Flush` só desconecta em `sent < 0 && err != WSAEWOULDBLOCK`; conclusão do `connect()` não-bloqueante ao ExDB verifica `getsockopt(..., SO_ERROR, ...)`; clientes mortos tentam um `Flush` final antes de `closesocket`.
- **Salas / Tickets:** `NewTicket()` verifica retorno de `BCryptGenRandom` com fallback determinístico/misturado; `NewUniqueTicket` garante unicidade na sala; `TryJoin` limpa `m.conn->room = -1` na conexão substituída e evita evento de entrada duplicado ao reconectar.
- **Filtro XML:** `LoadWords()` lê `ProhibitedWordsPath` (fallback `Data\ProhibitedWords.xml`) e remove comentários `<!-- ... -->`.
- **UI (`ChatUI.cpp`):** `Wide()` tenta UTF-8 (`MB_ERR_INVALID_CHARS`) com fallback CP 1252; `BTN_LOGDIR` cria `LOG\` antes de abrir; `WM_MOUSEMOVE` só invalida quando o hover muda; `WM_DESTROY` chama `KillTimer(hWnd, 1)`; `wWinMain` valida `if (!hWnd)`.
- **ExDB (`DataServer/Fprotocol.cpp`):** `FriendChatRoomInvitationReq` valida `this->GetChatServer() == -1` antes de aceitar convites.
