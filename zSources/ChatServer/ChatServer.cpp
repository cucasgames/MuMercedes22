// IGC.ChatServer - salas de conversa da lista de amigos (MU Online S22, projeto proprio).
//
// Liga em dois lados:
//   ExDB (DataServer, porta 56906): recebe A0 (criar sala) e A1 (convidar), responde A0 e A2.
//     Formatos tirados de DataServer\Fprotocol.h / EDSprotocol.h.
//   Cliente (porta 56980): formato base do chat do MU (C1 00 entrar, C1 01 sair, C1 04 mensagem,
//     C1 05 keepalive; servidor envia C2 02 lista e C1 01 00/01 entrou/saiu).
//     O lado do cliente ainda precisa ser confirmado com o main: tudo que nao for reconhecido vai
//     para o log em hexadecimal.
//
// Uma thread so, com select(). Sem acesso a banco, sem comandos, sem conexoes alem do ExDB.
#define WIN32_LEAN_AND_MEAN
#define FD_SETSIZE 1024
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
#include <bcrypt.h>
#include <cstdio>
#include <cstdarg>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <string>
#include <vector>
#include <map>
#include <memory>
#include <mutex>
#include <atomic>
#include <algorithm>
#include "ChatCore.h"

#pragma comment(lib, "ws2_32.lib")
#pragma comment(lib, "bcrypt.lib")

// ---------------------------------------------------------------------------------------------- limites
static const int    MAX_CLIENTS            = 900;
static const int    MAX_CLIENTS_PER_IP     = 20;
static const int    MAX_ROOM_MEMBERS       = 30;
static const size_t MAX_IN_BUFFER          = 8192;
static const size_t MAX_OUT_BUFFER         = 65536;
static const ULONGLONG AUTH_TIMEOUT_MS     = 15000;
static const ULONGLONG IDLE_TIMEOUT_MS     = 10 * 60 * 1000;
static const ULONGLONG ROOM_UNUSED_MS      = 10 * 60 * 1000;

// ---------------------------------------------------------------------------------------------- pacotes ExDB
struct Head { BYTE c, size, head; };

struct ExdbLogin            { Head h; BYTE Type; BYTE unused1[0x34]; WORD ServerCode; BYTE unused2[0x16]; };
struct ExdbCreateReq        { Head h; char Name[10]; char FriendName[10]; BYTE pad; short Number; short ServerId; short FriendNumber; short FriendServerId; };
struct ExdbCreateResult     { Head h; BYTE Result; WORD RoomNumber; char Name[10]; char FriendName[10]; short Number; short ServerId; BYTE pad1[2]; DWORD Ticket; DWORD Trash; BYTE Type; BYTE pad2[3]; };
struct ExdbInviteReq        { Head h; BYTE pad; WORD RoomNumber; char Name[10]; short Number; short ServerId; BYTE Type; BYTE pad2; };
struct ExdbInviteResult     { Head h; BYTE pad; WORD RoomNumber; char Name[10]; DWORD Ticket; };

static_assert(sizeof(ExdbLogin) == 0x50, "ExdbLogin");
static_assert(sizeof(ExdbCreateReq) == 0x20, "ExdbCreateReq");
static_assert(sizeof(ExdbCreateResult) == 0x2C, "ExdbCreateResult");
static_assert(sizeof(ExdbInviteReq) == 0x16, "ExdbInviteReq");
static_assert(sizeof(ExdbInviteResult) == 0x14, "ExdbInviteResult");

// ---------------------------------------------------------------------------------------------- log
static FILE* g_log = NULL;
static int g_logDay = -1;

// estado compartilhado com a interface
static std::mutex g_shared;
static std::vector<LogLine> g_pendingLog;
static ChatStatus g_status;
static std::vector<int> g_closeRequests;
static bool g_reloadRequest = false;
static std::atomic<bool> g_stop(false);
static unsigned long long g_messages = 0;

static LogLevel LevelOf(const char* text)
{
	if (strstr(text, "ERRO")) return LOG_ERROR;
	if (strstr(text, "recusada") || strstr(text, "desconectado") || strstr(text, "invalid") || strstr(text, "nao ") || strstr(text, "inexistente")) return LOG_WARN;
	if (strstr(text, "aceitou") || strstr(text, "conectado em") || strstr(text, "entrou") || strstr(text, "criada")) return LOG_OK;
	return LOG_INFO;
}

static void Log(const char* format, ...)
{
	SYSTEMTIME t;
	GetLocalTime(&t);
	if (t.wDay != g_logDay)
	{
		if (g_log) fclose(g_log);
		CreateDirectoryA("LOG", NULL);
		char name[MAX_PATH];
		sprintf_s(name, "LOG\\%02d.%02d.%04d_ChatServer.log", t.wDay, t.wMonth, t.wYear);
		g_log = _fsopen(name, "a", _SH_DENYNO);
		g_logDay = t.wDay;
	}

	char text[1200];
	va_list args;
	va_start(args, format);
	_vsnprintf_s(text, sizeof(text), _TRUNCATE, format, args);
	va_end(args);

	{
		char line[1240];
		sprintf_s(line, "[%02d:%02d:%02d] %s", t.wHour, t.wMinute, t.wSecond, text);
		std::lock_guard<std::mutex> lock(g_shared);
		if (g_pendingLog.size() < 2000) g_pendingLog.push_back({ line, LevelOf(text) });
	}

	if (g_log)
	{
		fprintf(g_log, "[%02d:%02d:%02d] %s\n", t.wHour, t.wMinute, t.wSecond, text);
		fflush(g_log);
	}
}

static std::string Hex(const BYTE* data, size_t size)
{
	std::string text;
	char item[4];
	for (size_t i = 0; i < size && i < 96; i++)
	{
		sprintf_s(item, "%02X ", data[i]);
		text += item;
	}
	if (size > 96) text += "...";
	return text;
}

// ---------------------------------------------------------------------------------------------- cifras do MU
static const BYTE g_xor32[32] =
{
	0xAB, 0x11, 0xCD, 0xFE, 0x18, 0x23, 0xC5, 0xA3, 0xCA, 0x33, 0xC1, 0xCC, 0x66, 0x67, 0x21, 0xF3,
	0x32, 0x12, 0x15, 0x35, 0x29, 0xFF, 0xFE, 0x1D, 0x44, 0xEF, 0xCD, 0x41, 0x26, 0x3C, 0x4E, 0x4D,
};

static void Xor3(BYTE* data, size_t size)
{
	static const BYTE key[3] = { 0xFC, 0xCF, 0xAB };
	for (size_t i = 0; i < size; i++) data[i] ^= key[i % 3];
}

// desfaz o XOR32 do pacote C1/C2 (tudo depois do codigo do pacote)
static void Unxor32(std::vector<BYTE>& packet)
{
	size_t first = (packet[0] == 0xC1) ? 3 : 4;
	for (size_t i = packet.size(); i-- > first; )
		packet[i] ^= packet[i - 1] ^ g_xor32[i % 32];
}

// ---------------------------------------------------------------------------------------------- conexoes
struct Conn
{
	SOCKET s = INVALID_SOCKET;
	bool connecting = false;
	std::string ip;
	std::vector<BYTE> in, out;
	ULONGLONG created = 0, lastSeen = 0;
	bool dead = false;
	// cliente
	int room = -1;
	int index = -1;
	bool xor32 = false;
};

struct Member
{
	std::string name;
	DWORD ticket = 0;
	int index = 0;
	Conn* conn = NULL;
};

struct Room
{
	int number = 0;
	std::vector<Member> members;
	ULONGLONG lastUsed = 0;
};

static std::vector<std::unique_ptr<Conn>> g_clients;
static std::map<int, Room> g_rooms;
static Conn g_exdb;
static int g_nextRoom = 1;
static std::vector<std::string> g_words;

static void Send(Conn& c, const void* data, size_t size)
{
	if (c.dead || c.s == INVALID_SOCKET) return;
	if (c.out.size() + size > MAX_OUT_BUFFER) { c.dead = true; return; }
	const BYTE* p = (const BYTE*)data;
	c.out.insert(c.out.end(), p, p + size);
}

static std::string Name10(const char* field)
{
	return std::string(field, strnlen(field, 10));
}

static void PutName(char* field, const std::string& name)
{
	memset(field, 0, 10);
	memcpy(field, name.c_str(), name.size() > 10 ? 10 : name.size());
}

static DWORD NewTicket()
{
	DWORD value = 0;
	do
	{
		BCryptGenRandom(NULL, (PUCHAR)&value, sizeof(value), BCRYPT_USE_SYSTEM_PREFERRED_RNG);
		value &= 0x7FFFFFFF;
	} while (value < 100000);
	return value;
}

static Member* FindMember(Room& room, const std::string& name)
{
	for (auto& m : room.members)
		if (m.name == name) return &m;
	return NULL;
}

static Member& AddMember(Room& room, const std::string& name)
{
	Member* old = FindMember(room, name);
	if (old) { old->ticket = NewTicket(); return *old; }

	Member m;
	m.name = name;
	m.ticket = NewTicket();
	for (int index = 0;; index++)
	{
		bool used = false;
		for (auto& other : room.members) if (other.index == index) used = true;
		if (!used) { m.index = index; break; }
	}
	room.members.push_back(m);
	return room.members.back();
}

static int NewRoomNumber()
{
	for (int tries = 0; tries < 65000; tries++)
	{
		int number = g_nextRoom;
		g_nextRoom = (g_nextRoom >= 65000) ? 1 : g_nextRoom + 1;
		if (g_rooms.find(number) == g_rooms.end()) return number;
	}
	return 0;
}

// ---------------------------------------------------------------------------------------------- ExDB
static void SendCreateResult(int room, const std::string& name, const std::string& friendName, short number, short serverId, DWORD ticket, BYTE type)
{
	ExdbCreateResult r = {};
	r.h.c = 0xC1; r.h.size = sizeof(r); r.h.head = 0xA0;
	r.Result = 1;
	r.RoomNumber = (WORD)room;
	PutName(r.Name, name);
	PutName(r.FriendName, friendName);
	r.Number = number;
	r.ServerId = serverId;
	r.Ticket = ticket;
	r.Type = type;
	Send(g_exdb, &r, sizeof(r));
}

static void OnExdbPacket(const std::vector<BYTE>& p)
{
	if (p[0] != 0xC1) { Log("[ExDB] pacote ignorado: %s", Hex(&p[0], p.size()).c_str()); return; }

	switch (p[2])
	{
	case 0x00:
		Log("[ExDB] DataServer aceitou o ChatServer");
		break;

	case 0xA0:
	{
		if (p.size() < sizeof(ExdbCreateReq)) return;
		const ExdbCreateReq* q = (const ExdbCreateReq*)&p[0];
		std::string name = Name10(q->Name), friendName = Name10(q->FriendName);
		if (name.empty() || friendName.empty() || name == friendName) return;

		int number = NewRoomNumber();
		if (number == 0) return;

		Room& room = g_rooms[number];
		room.number = number;
		room.lastUsed = GetTickCount64();
		DWORD ticketOwner = AddMember(room, name).ticket;
		DWORD ticketFriend = AddMember(room, friendName).ticket;

		// um resultado para quem abriu (tipo 0) e outro para o amigo (tipo 1)
		SendCreateResult(number, name, friendName, q->Number, q->ServerId, ticketOwner, 0);
		SendCreateResult(number, friendName, name, q->FriendNumber, q->FriendServerId, ticketFriend, 1);
		Log("Sala %d criada: %s e %s", number, name.c_str(), friendName.c_str());
		break;
	}

	case 0xA1:
	{
		if (p.size() < sizeof(ExdbInviteReq)) return;
		const ExdbInviteReq* q = (const ExdbInviteReq*)&p[0];
		std::string name = Name10(q->Name);
		auto it = g_rooms.find(q->RoomNumber);
		if (it == g_rooms.end() || name.empty()) { Log("[ExDB] convite para sala inexistente %d", q->RoomNumber); return; }

		Room& room = it->second;
		if (!FindMember(room, name) && (int)room.members.size() >= MAX_ROOM_MEMBERS) return;

		ExdbInviteResult r = {};
		r.h.c = 0xC1; r.h.size = sizeof(r); r.h.head = 0xA2;
		r.RoomNumber = q->RoomNumber;
		PutName(r.Name, name);
		r.Ticket = AddMember(room, name).ticket;
		room.lastUsed = GetTickCount64();
		Send(g_exdb, &r, sizeof(r));
		Log("Sala %d: convite para %s", room.number, name.c_str());
		break;
	}

	default:
		Log("[ExDB] codigo nao tratado: %s", Hex(&p[0], p.size()).c_str());
		break;
	}
}

// ---------------------------------------------------------------------------------------------- cliente
static void SendMemberEvent(Conn& to, BYTE sub, const Member& member)
{
	BYTE p[15] = { 0xC1, 15, 0x01, sub, (BYTE)member.index };
	PutName((char*)&p[5], member.name);
	Send(to, p, sizeof(p));
}

static void SendMemberList(Conn& to, Room& room)
{
	std::vector<BYTE> p(8, 0);
	BYTE count = 0;
	for (auto& m : room.members)
	{
		if (!m.conn) continue;
		p.push_back((BYTE)m.index);
		char name[10];
		PutName(name, m.name);
		p.insert(p.end(), name, name + 10);
		count++;
	}
	p[0] = 0xC2;
	p[1] = HIBYTE(p.size());
	p[2] = LOBYTE(p.size());
	p[3] = 0x02;
	p[6] = count;
	Send(to, &p[0], p.size());
}

// o ticket volta como texto decimal com XOR de 3 bytes
static bool ReadTicket(const std::vector<BYTE>& p, DWORD& ticket)
{
	BYTE token[11] = { 0 };
	memcpy(token, &p[6], 10);
	Xor3(token, 10);

	int digits = 0;
	while (digits < 10 && token[digits] >= '0' && token[digits] <= '9') digits++;
	if (digits == 0) return false;
	for (int i = digits; i < 10; i++)
		if (token[i] != 0) return false;

	ticket = strtoul((const char*)token, NULL, 10);
	return true;
}

static bool TryJoin(Conn& c, const std::vector<BYTE>& p)
{
	DWORD ticket = 0;
	if (p.size() != 16 || !ReadTicket(p, ticket)) return false;

	int wanted = p[4] | (p[5] << 8);
	auto it = g_rooms.find(wanted);
	if (it == g_rooms.end()) return false;

	Room& room = it->second;
	for (auto& m : room.members)
	{
		if (m.ticket != ticket) continue;

		if (m.conn && m.conn != &c) m.conn->dead = true;
		m.conn = &c;
		m.ticket = 0;                       // ticket vale uma vez
		c.room = room.number;
		c.index = m.index;
		room.lastUsed = GetTickCount64();

		SendMemberList(c, room);
		for (auto& other : room.members)
			if (other.conn && other.conn != &c) SendMemberEvent(*other.conn, 0x00, m);

		Log("Sala %d: %s entrou (%s%s)", room.number, m.name.c_str(), c.ip.c_str(), c.xor32 ? ", xor32" : "");
		return true;
	}
	return false;
}

static void LeaveRoom(Conn& c)
{
	auto it = g_rooms.find(c.room);
	c.room = -1;
	if (it == g_rooms.end()) return;

	Room& room = it->second;
	for (auto& m : room.members)
	{
		if (m.conn != &c) continue;
		m.conn = NULL;
		room.lastUsed = GetTickCount64();
		Log("Sala %d: %s saiu", room.number, m.name.c_str());
		for (auto& other : room.members)
			if (other.conn) SendMemberEvent(*other.conn, 0x01, m);
		break;
	}
}

static void FilterWords(BYTE* text, size_t size)
{
	for (const std::string& word : g_words)
	{
		if (word.empty() || word.size() > size) continue;
		for (size_t i = 0; i + word.size() <= size; i++)
			if (_strnicmp((const char*)text + i, word.c_str(), word.size()) == 0)
				memset(text + i, '*', word.size());
	}
}

static void OnChatMessage(Conn& c, std::vector<BYTE>& p)
{
	if (c.room < 0 || p.size() < 5) return;
	size_t length = p[4];
	if (length == 0 || 5 + length > p.size()) { Log("Mensagem com tamanho invalido: %s", Hex(&p[0], p.size()).c_str()); return; }

	auto it = g_rooms.find(c.room);
	if (it == g_rooms.end()) return;

	Xor3(&p[5], length);
	FilterWords(&p[5], length);
	Xor3(&p[5], length);

	std::vector<BYTE> out(p.begin(), p.begin() + 5 + length);
	out[0] = 0xC1;
	out[1] = (BYTE)out.size();
	out[2] = 0x04;
	out[3] = (BYTE)c.index;

	for (auto& m : it->second.members)
		if (m.conn) Send(*m.conn, &out[0], out.size());

	g_messages++;
}

static void OnClientPacket(Conn& c, std::vector<BYTE> p)
{
	if (p[0] != 0xC1)
	{
		Log("Pacote %02X nao suportado de %s: %s", p[0], c.ip.c_str(), Hex(&p[0], p.size()).c_str());
		return;
	}

	BYTE head = p[2];

	if (c.room < 0)
	{
		if (head == 0x00)
		{
			// o main pode ou nao aplicar XOR32 neste socket: testa as duas formas e guarda qual serviu
			c.xor32 = false;
			if (TryJoin(c, p)) return;
			std::vector<BYTE> decoded = p;
			Unxor32(decoded);
			c.xor32 = true;
			if (TryJoin(c, decoded)) return;
			c.xor32 = false;
		}
		Log("Entrada recusada de %s: %s", c.ip.c_str(), Hex(&p[0], p.size()).c_str());
		c.dead = true;
		return;
	}

	if (c.xor32) Unxor32(p);

	switch (head)
	{
	case 0x01: c.dead = true; break;
	case 0x04: OnChatMessage(c, p); break;
	case 0x05: break;
	default:
		Log("Codigo nao tratado de %s: %s", c.ip.c_str(), Hex(&p[0], p.size()).c_str());
		break;
	}
}

// ---------------------------------------------------------------------------------------------- rede
// separa os pacotes completos do buffer; devolve false se o fluxo for invalido
static bool SplitPackets(Conn& c, std::vector<std::vector<BYTE>>& packets)
{
	size_t offset = 0;
	while (c.in.size() - offset >= 3)
	{
		const BYTE* p = &c.in[offset];
		size_t size;
		if (p[0] == 0xC1 || p[0] == 0xC3) size = p[1];
		else if (p[0] == 0xC2 || p[0] == 0xC4) size = (p[1] << 8) | p[2];
		else return false;

		if (size < 3 || size > MAX_IN_BUFFER) return false;
		if (c.in.size() - offset < size) break;
		packets.emplace_back(p, p + size);
		offset += size;
	}
	c.in.erase(c.in.begin(), c.in.begin() + offset);
	return true;
}

static bool Receive(Conn& c, std::vector<std::vector<BYTE>>& packets)
{
	BYTE buffer[4096];
	int got = recv(c.s, (char*)buffer, sizeof(buffer), 0);
	if (got == 0) return false;
	if (got < 0) return WSAGetLastError() == WSAEWOULDBLOCK;
	if (c.in.size() + got > MAX_IN_BUFFER * 2) return false;
	c.in.insert(c.in.end(), buffer, buffer + got);
	c.lastSeen = GetTickCount64();
	return SplitPackets(c, packets);
}

static void Flush(Conn& c)
{
	if (c.out.empty()) return;
	int sent = send(c.s, (const char*)&c.out[0], (int)c.out.size(), 0);
	if (sent > 0) c.out.erase(c.out.begin(), c.out.begin() + sent);
	else if (WSAGetLastError() != WSAEWOULDBLOCK) c.dead = true;
}

static void NonBlocking(SOCKET s)
{
	u_long on = 1;
	ioctlsocket(s, FIONBIO, &on);
}

static void CloseExdb()
{
	if (g_exdb.s != INVALID_SOCKET) closesocket(g_exdb.s);
	g_exdb = Conn();
}

static void ConnectExdb(const char* host, int port)
{
	addrinfo hints = {}, *result = NULL;
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	if (getaddrinfo(host, std::to_string(port).c_str(), &hints, &result) != 0) return;

	g_exdb = Conn();
	g_exdb.s = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	NonBlocking(g_exdb.s);
	g_exdb.connecting = true;
	g_exdb.created = GetTickCount64();
	if (connect(g_exdb.s, result->ai_addr, (int)result->ai_addrlen) != 0 && WSAGetLastError() != WSAEWOULDBLOCK)
		CloseExdb();
	freeaddrinfo(result);
}

static void LoadWords()
{
	FILE* f = NULL;
	if (fopen_s(&f, "Data\\ProhibitedWords.xml", "rb") != 0 || !f) return;
	std::string text;
	char buffer[4096];
	size_t got;
	while ((got = fread(buffer, 1, sizeof(buffer), f)) > 0) text.append(buffer, got);
	fclose(f);

	size_t start = text.find("<ProhibitedWords");
	const std::string tag = "<Restrict Word=\"";
	for (size_t at = text.find(tag, start == std::string::npos ? 0 : start); at != std::string::npos; at = text.find(tag, at + 1))
	{
		size_t from = at + tag.size();
		size_t to = text.find('"', from);
		if (to != std::string::npos && to > from) g_words.push_back(text.substr(from, to - from));
	}
}

static void Publish(bool listening, bool failed, int port, int exdbPort, ULONGLONG startTick)
{
	ChatStatus st;
	st.listening = listening;
	st.listenFailed = failed;
	st.exdb = g_exdb.s != INVALID_SOCKET && !g_exdb.connecting;
	st.port = port;
	st.exdbPort = exdbPort;
	st.clients = (int)g_clients.size();
	st.words = (int)g_words.size();
	st.messages = g_messages;
	st.startTick = startTick;

	for (auto& pair : g_rooms)
	{
		ChatRoomInfo info = { pair.first, "", 0, (int)pair.second.members.size() };
		for (auto& m : pair.second.members)
		{
			if (!info.members.empty()) info.members += ", ";
			info.members += m.name;
			if (m.conn) info.online++;
		}
		st.rooms.push_back(info);
	}

	std::lock_guard<std::mutex> lock(g_shared);
	g_status = st;
}

static void RunCommands()
{
	std::vector<int> close;
	bool reload = false;
	{
		std::lock_guard<std::mutex> lock(g_shared);
		close.swap(g_closeRequests);
		reload = g_reloadRequest;
		g_reloadRequest = false;
	}

	for (int number : close)
	{
		auto it = g_rooms.find(number);
		if (it == g_rooms.end()) continue;
		for (auto& m : it->second.members)
			if (m.conn) { m.conn->room = -1; m.conn->dead = true; m.conn = NULL; }
		g_rooms.erase(it);
		Log("Sala %d encerrada pelo painel", number);
	}

	if (reload)
	{
		g_words.clear();
		LoadWords();
		Log("Filtro recarregado: %u palavras", (unsigned)g_words.size());
	}
}

void ChatServerStop() { g_stop = true; }

ChatStatus ChatGetStatus()
{
	std::lock_guard<std::mutex> lock(g_shared);
	return g_status;
}

void ChatTakeLog(std::vector<LogLine>& lines)
{
	std::lock_guard<std::mutex> lock(g_shared);
	lines.insert(lines.end(), g_pendingLog.begin(), g_pendingLog.end());
	g_pendingLog.clear();
}

void ChatCommandCloseRoom(int number)
{
	std::lock_guard<std::mutex> lock(g_shared);
	g_closeRequests.push_back(number);
}

void ChatCommandReloadWords()
{
	std::lock_guard<std::mutex> lock(g_shared);
	g_reloadRequest = true;
}

void ChatServerRun()
{
	const ULONGLONG startTick = GetTickCount64();
	char exdbIp[64];
	GetPrivateProfileStringA("Network", "ExDB_IP", "127.0.0.1", exdbIp, sizeof(exdbIp), ".\\config.ini");
	int exdbPort = GetPrivateProfileIntA("Network", "ExDB_Port", 56906, ".\\config.ini");
	int port = GetPrivateProfileIntA("Network", "Port", 56980, ".\\config.ini");

	WSADATA wsa;
	WSAStartup(MAKEWORD(2, 2), &wsa);
	LoadWords();

	SOCKET listener = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	BOOL exclusive = TRUE;
	setsockopt(listener, SOL_SOCKET, SO_EXCLUSIVEADDRUSE, (const char*)&exclusive, sizeof(exclusive));
	sockaddr_in addr = {};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	addr.sin_port = htons((u_short)port);
	if (bind(listener, (sockaddr*)&addr, sizeof(addr)) != 0 || listen(listener, 64) != 0)
	{
		Log("ERRO: nao consegui abrir a porta %d (ja em uso?)", port);
		Publish(false, true, port, exdbPort, startTick);
		closesocket(listener);
		return;
	}
	NonBlocking(listener);
	Log("ChatServer na porta %d, ExDB em %s:%d, %u palavras no filtro", port, exdbIp, exdbPort, (unsigned)g_words.size());

	ULONGLONG nextExdbTry = 0;

	while (!g_stop)
	{
		RunCommands();
		Publish(true, false, port, exdbPort, startTick);

		ULONGLONG now = GetTickCount64();

		if (g_exdb.s == INVALID_SOCKET && now >= nextExdbTry)
		{
			nextExdbTry = now + 5000;
			ConnectExdb(exdbIp, exdbPort);
		}

		fd_set readSet, writeSet, errorSet;
		FD_ZERO(&readSet); FD_ZERO(&writeSet); FD_ZERO(&errorSet);
		FD_SET(listener, &readSet);

		if (g_exdb.s != INVALID_SOCKET)
		{
			if (g_exdb.connecting) { FD_SET(g_exdb.s, &writeSet); FD_SET(g_exdb.s, &errorSet); }
			else { FD_SET(g_exdb.s, &readSet); if (!g_exdb.out.empty()) FD_SET(g_exdb.s, &writeSet); }
		}

		for (auto& c : g_clients)
		{
			FD_SET(c->s, &readSet);
			if (!c->out.empty()) FD_SET(c->s, &writeSet);
		}

		timeval wait = { 0, 250000 };
		if (select(0, &readSet, &writeSet, &errorSet, &wait) == SOCKET_ERROR) { Sleep(100); continue; }
		now = GetTickCount64();

		// ExDB
		if (g_exdb.s != INVALID_SOCKET)
		{
			if (g_exdb.connecting)
			{
				if (FD_ISSET(g_exdb.s, &errorSet) || now - g_exdb.created > 10000) CloseExdb();
				else if (FD_ISSET(g_exdb.s, &writeSet))
				{
					g_exdb.connecting = false;
					ExdbLogin login = {};
					login.h.c = 0xC1; login.h.size = sizeof(login); login.h.head = 0x00;
					login.Type = 2;                 // 2 = ChatServer
					Send(g_exdb, &login, sizeof(login));
					Log("[ExDB] conectado em %s:%d", exdbIp, exdbPort);
				}
			}
			else
			{
				std::vector<std::vector<BYTE>> packets;
				if (FD_ISSET(g_exdb.s, &readSet) && !Receive(g_exdb, packets))
				{
					Log("[ExDB] desconectado, tentando de novo em 5 s");
					CloseExdb();
					nextExdbTry = now + 5000;
				}
				else
					for (auto& p : packets) OnExdbPacket(p);

				if (g_exdb.s != INVALID_SOCKET)
				{
					Flush(g_exdb);
					if (g_exdb.dead) { CloseExdb(); nextExdbTry = now + 5000; }
				}
			}
		}

		// clientes
		for (auto& c : g_clients)
		{
			std::vector<std::vector<BYTE>> packets;
			if (!c->dead && FD_ISSET(c->s, &readSet) && !Receive(*c, packets)) c->dead = true;
			for (auto& p : packets)
				if (!c->dead) OnClientPacket(*c, p);

			if (c->room < 0 && now - c->created > AUTH_TIMEOUT_MS) c->dead = true;
			if (now - c->lastSeen > IDLE_TIMEOUT_MS) c->dead = true;
		}

		for (auto& c : g_clients)
			if (!c->dead) Flush(*c);

		for (size_t i = 0; i < g_clients.size(); )
		{
			if (!g_clients[i]->dead) { i++; continue; }
			LeaveRoom(*g_clients[i]);
			closesocket(g_clients[i]->s);
			g_clients.erase(g_clients.begin() + i);
		}

		// novas conexoes
		if (FD_ISSET(listener, &readSet))
		{
			sockaddr_in from = {};
			int fromSize = sizeof(from);
			SOCKET s = accept(listener, (sockaddr*)&from, &fromSize);
			if (s != INVALID_SOCKET)
			{
				char ip[INET_ADDRSTRLEN] = "?";
				inet_ntop(AF_INET, &from.sin_addr, ip, sizeof(ip));
				int sameIp = 0;
				for (auto& c : g_clients) if (c->ip == ip) sameIp++;

				if ((int)g_clients.size() >= MAX_CLIENTS || sameIp >= MAX_CLIENTS_PER_IP) closesocket(s);
				else
				{
					NonBlocking(s);
					std::unique_ptr<Conn> c(new Conn());
					c->s = s;
					c->ip = ip;
					c->created = c->lastSeen = now;
					g_clients.push_back(std::move(c));
					Log("Cliente conectou: %s", ip);
				}
			}
		}

		// salas sem ninguem
		for (auto it = g_rooms.begin(); it != g_rooms.end(); )
		{
			bool anyone = false;
			for (auto& m : it->second.members) if (m.conn) anyone = true;
			if (!anyone && now - it->second.lastUsed > ROOM_UNUSED_MS) it = g_rooms.erase(it);
			else ++it;
		}
	}

	for (auto& c : g_clients) closesocket(c->s);
	g_clients.clear();
	CloseExdb();
	closesocket(listener);
}
