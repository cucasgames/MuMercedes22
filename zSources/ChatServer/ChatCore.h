// Ponte entre a rede (ChatServer.cpp, uma thread) e a interface (ChatUI.cpp).
// Tudo que atravessa passa por estas funcoes, que sao protegidas por mutex.
#pragma once
#include <string>
#include <vector>

enum LogLevel { LOG_INFO, LOG_OK, LOG_WARN, LOG_ERROR };

struct LogLine
{
	std::string text;
	LogLevel level;
};

struct ChatRoomInfo
{
	int number;
	std::string members;	// nomes separados por virgula
	int online;
	int total;
};

struct ChatStatus
{
	bool listening = false;
	bool listenFailed = false;
	bool exdb = false;
	int port = 0;
	int exdbPort = 0;
	int clients = 0;
	int words = 0;
	unsigned long long messages = 0;
	unsigned long long startTick = 0;
	std::vector<ChatRoomInfo> rooms;
};

void ChatServerRun();					// roda ate ChatServerStop
void ChatServerStop();
ChatStatus ChatGetStatus();
void ChatTakeLog(std::vector<LogLine>& lines);	// move as linhas novas para "lines"
void ChatCommandCloseRoom(int number);
void ChatCommandReloadWords();
