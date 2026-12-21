//////////////////////////////////////////////////////////////////////
// GsPanelData.cpp - reads the server state for the main window (read only) and runs its buttons.
// Everything runs on the window thread, once per second (WM_LOG_PAINT).
#include "stdafx.h"
#define PSAPI_VERSION 2		// GetProcessMemoryInfo from kernel32, no extra library
#include <psapi.h>
#include <shellapi.h>
#include "GsPanel.h"
#include "resource.h"
#include "GameServer.h"
#include "GameMain.h"
#include "user.h"
#include "configread.h"
#include "TLog.h"
#include "TServerInfoDisplayer.h"
#include "TNotice.h"
#include "BloodCastle.h"
#include "DevilSquare.h"
#include "ChaosCastle.h"
#include "IllusionTempleEvent_Renewal.h"
#include "EventManagement.h"
#include "CastleSiege.h"
#include "CastleSiegeSync.h"
#include "CastleDeepEvent.h"
#include "Crywolf.h"
#include "CrywolfSync.h"
#include "Kanturu.h"
#include "Raklion.h"
#include "ArcaBattle.h"
#include "ExpManager.h"
#include "OfflineLevelling.h"
#include "RingAttackEvent.h"
#include "AcheronGuardianEvent.h"
#include "BossBattleEvent.h"
#include "LastManStanding.h"
#include "DevilSquareNormal.h"
#include "GodOfDarkness.h"
#include "DoppelGanger.h"
#include "Ferea.h"
#include "NixiesLake.h"
#include <algorithm>

namespace
{
	GspData g_Data;
	bool g_bReady = false;
	bool g_bClassic = false;
	time_t g_tStart = 0;

	HDC g_hMemDC = NULL;
	HBITMAP g_hBitmap = NULL;
	int g_iWidth = 0, g_iHeight = 0;

	HWND g_hEdit = NULL;
	HFONT g_hEditFont = NULL;
	HBRUSH g_hEditBrush = NULL;
	COLORREF g_EditBrushColor = 0;
	WNDPROC g_pEditProc = NULL;
	RECT g_rcEdit;

	void Wide(const char * s, wchar_t * out, int cap)
	{
		out[0] = 0;
		if (s != NULL && MultiByteToWideChar(CP_ACP, 0, s, -1, out, cap) == 0) out[cap - 1] = 0;
	}

	GspRow & Add(GspTable & t, const wchar_t * c1, const wchar_t * c2 = L"", int kind = GSP_NORMAL)
	{
		static GspRow dummy;
		GspRow & r = t.n < GSP_ROWS ? t.r[t.n++] : dummy;
		memset(&r, 0, sizeof(r));
		wcsncpy_s(r.c1, c1, _TRUNCATE);
		wcsncpy_s(r.c2, c2, _TRUNCATE);
		r.kind = kind;
		r.value = -1;
		r.sec = -1;
		return r;
	}

	// ------------------------------------------------------------ events
	// 0 open or running, 1 preparing, 2 waiting with a known time, 3 waiting, 4 disabled or other server
	int Rank(const GspRow & r)
	{
		return r.kind == GSP_OK ? 0 : r.kind == GSP_WARN ? 1 : r.kind == GSP_DIM ? 4 : r.sec >= 0 ? 2 : 3;
	}

	bool Before(const GspRow & a, const GspRow & b)
	{
		int ra = Rank(a), rb = Rank(b);
		if (ra != rb) return ra < rb;
		return ra == 2 && a.sec < b.sec;
	}

	void EventRow(const wchar_t * name, const wchar_t * state, int kind, int cmd, long long sec = -1)
	{
		GspRow & r = Add(g_Data.events, name, state, kind);
		r.cmd = cmd;
		r.sec = sec;
	}

	// state / next time of the events that have no reload entry in the menu (cmd 0)
	void Timed(const wchar_t * name, bool enabled, const wchar_t * state, int kind, bool hasTime, int iSec, int cmd = 0)
	{
		if (!enabled) EventRow(name, L"Desligado", GSP_DIM, cmd);
		else EventRow(name, state, kind, cmd, hasTime ? iSec : -1);
	}

	void CollectMoreEvents(int type)
	{
		int iSec = 0;
		bool has;

		has = g_DevilSquareNormal.PanelNextOpen(iSec);
		Timed(L"Tormented Square", g_DevilSquareNormal.IsEnable(), L"Programado", GSP_NORMAL, has, iSec);

		{
			int s = g_AcheronGuardianEvent.GetProcState();
			has = g_AcheronGuardianEvent.PanelNextOpen(iSec);
			EventRow(L"Acheron Guardian", s == 4 ? L"Em andamento" : s == 3 ? L"Preparando" : s == 5 || s == 6 ? L"Terminando" : L"Fechado",
				s == 4 ? GSP_OK : s == 3 || s == 5 || s == 6 ? GSP_WARN : GSP_NORMAL, ID_EVENTS_RELOADACHERONGUARDIAN, has ? iSec : -1);
		}

		{
			int s = g_BossBattleEvent.GetState();
			has = g_BossBattleEvent.PanelNextOpen(iSec);
			Timed(L"Boss Battle", g_BossBattleEvent.PanelEnabled(), s == BOSSBATTLE_STATE_PLAYING ? L"Em andamento" : s == BOSSBATTLE_STATE_READY ? L"Preparando" : L"Fechado",
				s == BOSSBATTLE_STATE_PLAYING ? GSP_OK : s == BOSSBATTLE_STATE_READY ? GSP_WARN : GSP_NORMAL, has, iSec);
		}

		has = g_LastManStanding.PanelNextOpen(iSec);
		Timed(L"Last Man Standing", g_LastManStanding.PanelEnabled(), L"Fechado", GSP_NORMAL, has, iSec, ID_EVENTS_RELOADLASTMANSTANDING);

		{
			int s = g_GodOfDarkness.GetState();
			bool playing = s == GOD_OF_DARKNESS_STAGE1 || s == GOD_OF_DARKNESS_STAGE2;
			Timed(L"God of Darkness", g_GodOfDarkness.PanelEnabled(), playing ? L"Em andamento" : s == GOD_OF_DARKNESS_END ? L"Terminando" : L"Aguardando",
				playing ? GSP_OK : s == GOD_OF_DARKNESS_END ? GSP_WARN : GSP_NORMAL, false, 0);
		}
		Timed(L"Ferea (chefe)", g_FereaBossZone.IsEnable(), L"Ligado", GSP_NORMAL, false, 0);
		Timed(L"Nixies Lake (chefe)", g_NixiesLakeBossZone.IsEnable(), L"Ligado", GSP_NORMAL, false, 0);
		Timed(L"Doppelganger", g_DoppelGanger.IsEventEnable(), L"Entrada livre", GSP_NORMAL, false, 0);

		if (type != SERVER_INSTANCE) EventRow(L"Imperial Guardian", L"roda no Instance", GSP_DIM, ID_EVENTS_RELOADIF);
		else EventRow(L"Imperial Guardian", L"Entrada livre", GSP_NORMAL, ID_EVENTS_RELOADIF);

		if (type != SERVER_CASTLE) EventRow(L"Castle Deep", L"roda no Siege", GSP_DIM, ID_EVENTS_RELOADDEEPEVENT);
		else
		{
			int s = g_CastleDeepEvent.GetEventState();
			Timed(L"Castle Deep", s != CD_STATE_NONE, s == CD_STATE_PLAYING ? L"Em andamento" : L"Fechado", s == CD_STATE_PLAYING ? GSP_OK : GSP_NORMAL,
				s == CD_STATE_CLOSED && g_CastleDeepEvent.m_iTIME_MSEC_REMAIN > 0, g_CastleDeepEvent.m_iTIME_MSEC_REMAIN / 1000, ID_EVENTS_RELOADDEEPEVENT);
		}
	}

	void CollectEvents(int type)
	{
		int iSec = 0;

		{
			bool playing = false;
			for (int i = 0; i < MAX_BLOOD_CASTLE_LEVEL; i++) playing = playing || g_BloodCastle.GetCurrentState(i) == BC_STATE_PLAYING;
			if (!g_BloodCastle.IsEventEnable()) EventRow(L"Blood Castle", L"Desligado", GSP_DIM, ID_EVENTS_RELOADBC);
			else EventRow(L"Blood Castle", playing ? L"Em andamento" : L"Fechado", playing ? GSP_OK : GSP_NORMAL, ID_EVENTS_RELOADBC,
				g_BloodCastle.PanelNextOpen(iSec) ? iSec : -1);
		}

		if (!g_DevilSquare.IsEventEnable()) EventRow(L"Devil Square", L"Desligado", GSP_DIM, ID_EVENTS_RELOADDS);
		else
		{
			eDevilSquareState s = g_DevilSquare.GetState();
			EventRow(L"Devil Square", s == DevilSquare_OPEN ? L"Entrada aberta" : s == DevilSquare_PLAYING ? L"Em andamento" : L"Fechado",
				s == DevilSquare_OPEN || s == DevilSquare_PLAYING ? GSP_OK : GSP_NORMAL, ID_EVENTS_RELOADDS,
				g_DevilSquare.PanelNextOpen(iSec) ? iSec : -1);
		}

		{
			bool playing = false;
			for (int i = 0; i < MAX_CHAOSCASTLE_LEVEL; i++) playing = playing || g_ChaosCastle.GetCurrentState(i) == CC_STATE_PLAYING;
			if (!g_ChaosCastle.IsEventEnabled()) EventRow(L"Chaos Castle", L"Desligado", GSP_DIM, ID_EVENTS_RELOADCC);
			else EventRow(L"Chaos Castle", playing ? L"Em andamento" : L"Fechado", playing ? GSP_OK : GSP_NORMAL, ID_EVENTS_RELOADCC,
				g_ChaosCastle.PanelNextOpen(iSec) ? iSec : -1);
		}

		if (type != SERVER_MARKET) EventRow(L"Illusion Temple", L"roda no Market", GSP_DIM, ID_EVENTS_RELOADIT);
		else if (!g_IT_Event.IsEventEnable()) EventRow(L"Illusion Temple", L"Desligado", GSP_DIM, ID_EVENTS_RELOADIT);
		else
		{
			bool playing = g_IT_Event.PanelState() != 0;
			EventRow(L"Illusion Temple", playing ? L"Em andamento" : L"Fechado", playing ? GSP_OK : GSP_NORMAL, ID_EVENTS_RELOADIT,
				g_IT_Event.PanelNextOpen(iSec) ? iSec : -1);
		}

		if (type == SERVER_CASTLE) EventRow(L"Kanturu", L"não roda no Siege", GSP_DIM, ID_KANTURU_RELOAD);
		else
		{
			static const wchar_t * const names[] = { L"Parado", L"Preparando", L"Batalha contra Maya", L"Batalha Nightmare", L"Torre aberta", L"Terminando" };
			int s = g_Kanturu.GetKanturuState();
			EventRow(L"Kanturu", (s >= 0 && s <= 5) ? names[s] : L"?", s > 0 ? GSP_WARN : GSP_NORMAL, ID_KANTURU_RELOAD);
		}

		if (type != SERVER_CASTLE) EventRow(L"Crywolf", L"roda no Siege", GSP_DIM, ID_EVENTS_RELOADCRYWOLF);
		else
		{
			static const wchar_t * const names[] = { L"Sem ataque", L"Aviso", L"Aviso", L"Preparando", L"Ataque em andamento", L"Terminando", L"Fim do ciclo" };
			int s = g_Crywolf.GetCrywolfState();
			EventRow(L"Crywolf", (s >= 0 && s <= 6) ? names[s] : L"?", s > 0 ? GSP_WARN : GSP_NORMAL, ID_EVENTS_RELOADCRYWOLF);
		}

		{
			int s = g_Raklion.GetRaklionState();
			EventRow(L"Raklion", s == RAKLION_STATE_IDLE ? L"Esperando Selupan" : s == RAKLION_STATE_START_BATTLE ? L"Em batalha" : s == RAKLION_STATE_END ? L"Terminando" : L"Preparando",
				s == RAKLION_STATE_IDLE ? GSP_NORMAL : GSP_WARN, ID_EVENTS_RELOADRAKLION);
		}

		{
			int s = g_ArcaBattle.GetState();
			EventRow(L"Arca Battle", s == ARCA_STATE_PLAYING ? L"Em andamento" : s == ARCA_STATE_MASTER_REG || s == ARCA_STATE_MEMBER_REG ? L"Inscrição aberta" :
				s == ARCA_STATE_READY || s == ARCA_STATE_MAKE_PARTY ? L"Preparando" : s == ARCA_STATE_RESULT ? L"Resultado" : L"Fechado",
				s >= ARCA_STATE_MASTER_REG && s <= ARCA_STATE_PLAYING ? GSP_OK : GSP_NORMAL, ID_EVENTS_RELOADARCA);
		}

		CollectMoreEvents(type);
		std::stable_sort(g_Data.events.r, g_Data.events.r + g_Data.events.n, Before);

		// names as in Events\InvasionManager.xml
		static const struct { int kind; const wchar_t * name; } inv[] = { { 0, L"Red Dragon" }, { 1, L"Skeleton King" }, { 2, L"Golden" },
			{ 3, L"White Wizard" }, { 4, L"Santa" } };

		for (int i = 0; i < _countof(inv); i++)
		{
			int iMin = g_EventManager.PanelNextMinutes(inv[i].kind);

			// the White Wizard also has its own times (Events\WhiteWizardAttack.xml)
			int iRingSec = 0;
			if (inv[i].kind == 3 && g_RingAttackEvent.PanelNextOpen(iRingSec) && (iMin < 0 || iRingSec / 60 < iMin)) iMin = iRingSec / 60;
			if (iMin < 0) continue;
			GspRow & r = Add(g_Data.invasions, inv[i].name);	// minute precision: "10h 38min" reads better than a clock
			r.cmd = inv[i].kind + 1;	// used by "Soltar agora"
			if (iMin >= 60) swprintf_s(r.c3, L"%dh %02dmin", iMin / 60, iMin % 60);
			else swprintf_s(r.c3, L"%d min", iMin);
		}
		if (g_Data.invasions.n == 0) Add(g_Data.invasions, L"Nenhuma marcada", L"", GSP_DIM);
	}

	// ------------------------------------------------------------ Castle Siege
	const wchar_t * const CS_STATE[10] = { L"Aguardando", L"Inscrição das guilds", L"Pausa da inscrição", L"Entrega de Mark of Lord",
		L"Pausa das marks", L"Anúncio das atacantes", L"Preparação", L"Guerra", L"Guerra termina", L"Fim do ciclo" };

	long long FileSeconds(const SYSTEMTIME & st)
	{
		FILETIME ft;
		if (!SystemTimeToFileTime(&st, &ft)) return 0;
		ULARGE_INTEGER u;
		u.LowPart = ft.dwLowDateTime;
		u.HighPart = ft.dwHighDateTime;
		return (long long)(u.QuadPart / 10000000ULL);
	}

	void CollectCastle()
	{
		Wide(g_CastleSiegeSync.GetCastleOwnerGuild(), g_Data.owner, 32);

		int s = g_Data.siege ? g_CastleSiege.m_iCastleSiegeState : g_CastleSiegeSync.GetCastleState();
		g_Data.csStep = -1;
		g_Data.csSec = -1;
		g_Data.phases.r[0].cmd = ID_CASTLESIEGE_RELOAD;

		if (s >= 0 && s <= 9)
		{
			static const int step[10] = { -1, 0, 0, 1, 1, 2, 3, 4, 5, 5 };	// 0 = waiting: nothing lit
			wcscpy_s(g_Data.csPhase, CS_STATE[s]);
			g_Data.csStep = step[s];
		}
		else wcscpy_s(g_Data.csPhase, L"Aguardando o GS Siege");

		if (!g_Data.siege) return;

		if (!g_CastleSiege.m_bFileDataLoadOK || !g_CastleSiege.m_bDbDataLoadOK)
		{
			wcscpy_s(g_Data.csWhen, L"Dados do cerco ainda não carregados.");
			return;
		}

		// calendar: cycle start date + day offset of each phase
		SYSTEMTIME now, start = g_CastleSiege.m_tmStartDate;
		GetLocalTime(&now);
		start.wHour = start.wMinute = start.wSecond = start.wMilliseconds = 0;

		EnterCriticalSection(&g_CastleSiege.m_critScheduleData);
		for (int state = 1; state <= 9; state++)
		{
			for (size_t i = 0; i < g_CastleSiege.m_vtScheduleData.size(); i++)
			{
				const _CS_SCHEDULE_DATA & sd = g_CastleSiege.m_vtScheduleData[i];
				if (sd.m_iSTATE != state) continue;

				SYSTEMTIME day;
				EventScheduleAddDays(start, sd.m_iADD_DAY, day);
				day.wHour = sd.m_iADD_HOUR;
				day.wMinute = sd.m_iADD_MIN;

				wchar_t when[48];
				swprintf_s(when, L"%02d/%02d %02d:%02d", day.wDay, day.wMonth, day.wHour, day.wMinute);
				GspRow & r = Add(g_Data.phases, CS_STATE[state], when, state < s ? GSP_DIM : GSP_NORMAL);
				wcscpy_s(r.c3, state < s ? L"feito" : state == s ? L"agora" : L"");
				r.cmd = ID_CASTLESIEGE_RELOAD;

				if (state == CASTLESIEGE_STATE_STARTSIEGE)
				{
					long long left = FileSeconds(day) - FileSeconds(now);
					if (left >= 0) g_Data.csSec = left;
					swprintf_s(g_Data.csWhen, L"Guerra em %02d/%02d/%04d às %02d:%02d", day.wDay, day.wMonth, day.wYear, day.wHour, day.wMinute);
				}
				break;
			}
		}
		LeaveCriticalSection(&g_CastleSiege.m_critScheduleData);

		// gates and statues
		int gate = 0, statue = 0;
		EnterCriticalSection(&g_CastleSiege.m_critNpcData);
		for (size_t i = 0; i < g_CastleSiege.m_vtNpcData.size(); i++)
		{
			const _CS_NPC_DATA & n = g_CastleSiege.m_vtNpcData[i];
			if (!n.m_bIN_USE || (n.m_iNPC_NUM != 277 && n.m_iNPC_NUM != 283)) continue;

			double hp = n.m_iNPC_HP, max = n.m_iNPC_MAXHP;
			int obj = n.m_iNPC_OBJINDEX;
			if (obj >= 0 && obj < g_ConfigRead.server.GetObjectStartUserIndex() && gObj[obj].Class == n.m_iNPC_NUM && gObj[obj].Connected > PLAYER_EMPTY)
			{
				hp = gObj[obj].Life;
				max = gObj[obj].MaxLife + gObj[obj].AddLife;
			}

			wchar_t name[32];
			if (n.m_iNPC_NUM == 277) swprintf_s(name, L"Portão %d", ++gate);
			else swprintf_s(name, L"Estátua %d", ++statue);

			GspRow & r = Add(g_Data.npc, name);
			r.value = max > 0 ? (int)(hp * 100.0 / max) : 0;
			if (r.value < 0) r.value = 0;
			wcscpy_s(r.c3, hp > 0 ? L"de pé" : L"caiu");
		}
		LeaveCriticalSection(&g_CastleSiege.m_critNpcData);

		EnterCriticalSection(&g_CastleSiege.m_critCsTotalGuildInfo);
		for (std::map<std::string, _CS_TOTAL_GUILD_DATA>::iterator it = g_CastleSiege.m_mapCsTotalGuildInfo.begin();
			it != g_CastleSiege.m_mapCsTotalGuildInfo.end(); ++it)
		{
			if (!it->second.m_bGuildInvolved) continue;
			wchar_t name[48];
			Wide(it->first.c_str(), name, 48);
			Add(g_Data.guilds, name, it->second.m_iCsGuildID == 1 ? L"defende o castelo" : L"ataca");
		}
		LeaveCriticalSection(&g_CastleSiege.m_critCsTotalGuildInfo);

		wchar_t v[48];
		Add(g_Data.info, L"Ocupação do Crywolf", L"");
		swprintf_s(g_Data.info.r[g_Data.info.n - 1].c2, L"%d", g_CrywolfSync.GetOccupationState());
		int deep = g_CastleDeepEvent.m_iTIME_MSEC_REMAIN > 0 ? g_CastleDeepEvent.m_iTIME_MSEC_REMAIN / 60000 : 0;
		swprintf_s(v, L"em %dh %02dmin", deep / 60, deep % 60);
		Add(g_Data.info, L"Castle Deep", v);
		swprintf_s(v, L"%d%%", g_CastleSiege.m_iTaxRateChaos); Add(g_Data.info, L"Imposto Chaos Machine", v);
		swprintf_s(v, L"%d%%", g_CastleSiege.m_iTaxRateStore); Add(g_Data.info, L"Imposto das lojas", v);
		swprintf_s(v, L"%d Zen", g_CastleSiege.m_iTaxHuntZone); Add(g_Data.info, L"Entrada Land of Trials", v);
	}

	// ------------------------------------------------------------ bosses
	void CollectBosses()
	{
		static const struct { int cls; const wchar_t * name; } boss[] = { { 275, L"Kundun" }, { 459, L"Selupan" }, { 561, L"Medusa" } };
		static int index[_countof(boss)] = { -1, -1, -1 };
		static int rescan = 0;
		int monsters = g_ConfigRead.server.GetObjectStartUserIndex();

		if (rescan-- <= 0)
		{
			rescan = 10;
			for (int b = 0; b < _countof(boss); b++) index[b] = -1;
			for (int i = 0; i < monsters; i++)
			{
				if (gObj[i].Type != OBJ_MONSTER || gObj[i].Connected == PLAYER_EMPTY) continue;
				for (int b = 0; b < _countof(boss); b++) if (index[b] < 0 && gObj[i].Class == boss[b].cls) index[b] = i;
			}
		}

		for (int b = 0; b < _countof(boss); b++)
		{
			int i = index[b];
			if (i < 0 || gObj[i].Class != boss[b].cls || gObj[i].Connected == PLAYER_EMPTY) continue;

			double max = gObj[i].MaxLife + gObj[i].AddLife;
			GspRow & r = Add(g_Data.bosses, boss[b].name);
			r.value = max > 0 && gObj[i].Life > 0 ? (int)(gObj[i].Life * 100.0 / max) : 0;
			swprintf_s(r.c3, gObj[i].Live ? L"mapa %d" : L"morto", gObj[i].MapNumber);
		}
	}

	// ------------------------------------------------------------ everything
	void ConfigRow(const wchar_t * label, const char * file, int cmd)
	{
		wchar_t w[48];
		Wide(file, w, 48);
		Add(g_Data.config, label, w).cmd = cmd;
	}

	void Collect()
	{
		int type = g_ConfigRead.server.GetServerType();
		g_Data.siege = type == SERVER_CASTLE;

		wchar_t name[64];
		Wide(g_ConfigRead.server.GetServerName(), name, 64);
		swprintf_s(g_Data.sub, L"%s · código %d · porta %d", name, g_ConfigRead.server.GetGameServerCode(), g_ConfigRead.server.GetGameServerPort());

		g_Data.maxPlayers = g_ConfigRead.server.GetObjectMaxOnlineUser();
		for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
		{
			if (gObj[n].Type != OBJ_USER || gObj[n].Connected == PLAYER_EMPTY) continue;
			if (gObj[n].Connected >= PLAYER_LOGGED && gObj[n].m_bInLoginQueue == true) g_Data.queue++;
			else if (gObj[n].Connected >= PLAYER_LOGGED) g_Data.players++;
		}

		g_Data.offLevel = g_OffLevel.GetOffLevelerCount();
		g_Data.offTrade = gObjGetOffTradeUsercount();
		g_Data.monsters = gObjTotalMonster;
		g_Data.maxMonsters = g_ConfigRead.server.GetObjectMaxMonster();
		g_Data.items = gItemLoop;
		g_Data.upSec = g_tStart ? (long long)(time(NULL) - g_tStart) : 0;

		PROCESS_MEMORY_COUNTERS pmc = { sizeof(pmc) };
		if (GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) g_Data.memMB = (int)(pmc.WorkingSetSize / (1024 * 1024));

		CollectEvents(type);
		CollectCastle();
		CollectBosses();

		struct { const wchar_t * name; float v; } exp[] = { { L"Normal", g_ExpManager.GetStaticExp() }, { L"Master", g_ExpManager.GetStaticMLExp() },
			{ L"Majestic", g_ExpManager.GetStaticMJExp() }, { L"Quest", g_ExpManager.GetQuestExp() }, { L"Extra de evento", g_ExpManager.GetEventExp() } };
		for (int i = 0; i < _countof(exp); i++) swprintf_s(Add(g_Data.exp, exp[i].name).c3, L"%.1fx", exp[i].v);

		ConfigRow(L"Experiência", "ExpSystem.xml", ID_RELOADMISCDATA_EXPMANAGER);
		ConfigRow(L"Drop de itens", "Items\\Drop\\ItemDropRateControl.ini", ID_RELOADMAINDATA_ITEMDROP);
		ConfigRow(L"Lojas dos NPCs", "ShopList.xml", ID_RELOADMAINDATA_SHOPS);
		if (g_Data.siege) ConfigRow(L"Castle Siege", "Events\\CastleSiege.xml", ID_CASTLESIEGE_RELOAD);
		ConfigRow(L"Invasões", "Events\\InvasionManager.xml", ID_RELOADMAINDATA_EVENTMANAGER);
		ConfigRow(L"Comandos do chat", "Commands.ini", ID_RELOADMISCDATA_COMMANDS);
	}

	void CollectGuarded()
	{
		// a problem while reading a value must never take the server down
		__try
		{
			Collect();
		}
		__except (EXCEPTION_EXECUTE_HANDLER)
		{
			static bool bOnce = false;
			if (!bOnce)
			{
				bOnce = true;
				g_Log.Add("[GsPanel] error while reading server data (window only, server keeps running)");
			}
		}
	}

	void Update()
	{
		memset(&g_Data, 0, sizeof(g_Data));
		g_Data.ready = g_bReady;
		g_Data.csStep = -1;
		g_Data.csSec = -1;
		swprintf_s(g_Data.brand, L"IGC SERVER %S %S", GAMESERVER_VERSION, GAMESERVER_BUILD);
		g_Data.js = wsJServerCli.GetSocket() != INVALID_SOCKET;
		g_Data.ds = wsDataCli.GetSocket() != INVALID_SOCKET;
		g_Data.exds = g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || wsExDbCli.GetSocket() != INVALID_SOCKET;
		g_Data.logging = g_ConfigRead.server.IsLogCreate();

		if (g_bReady) CollectGuarded();
	}

	// ------------------------------------------------------------ window
	void SendNotice()
	{
		if (g_hEdit == NULL || !g_bReady) return;

		wchar_t w[96];
		if (GetWindowTextW(g_hEdit, w, 91) <= 0) return;

		char text[192];
		memset(text, 0, sizeof(text));
		WideCharToMultiByte(CP_ACP, 0, w, -1, text, sizeof(text) - 1, NULL, NULL);
		TNotice::AllSendServerMsg(text);
		g_Log.Add("[GsPanel] aviso enviado a todos: %s", text);

		char line[256];
		SYSTEMTIME st;
		GetLocalTime(&st);
		_snprintf_s(line, sizeof(line), _TRUNCATE, "%02d:%02d [Aviso] %s", st.wHour, st.wMinute, text);
		GspChatAdd(line);
		SetWindowTextW(g_hEdit, L"");
	}

	LRESULT CALLBACK EditProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		if (msg == WM_KEYDOWN && wParam == VK_RETURN) { SendNotice(); return 0; }
		if (msg == WM_KEYDOWN && wParam == VK_F2) { GspToggleClassic(GetParent(hWnd)); return 0; }
		if (msg == WM_CHAR && wParam == VK_RETURN) return 0;
		return CallWindowProcW(g_pEditProc, hWnd, msg, wParam, lParam);
	}

	void PlaceEdit(HWND hWnd)
	{
		RECT rc;
		if (!GspGetNoticeRect(rc) || g_bClassic)
		{
			if (g_hEdit != NULL) ShowWindow(g_hEdit, SW_HIDE);
			SetRectEmpty(&g_rcEdit);
			return;
		}

		if (g_hEdit == NULL)
		{
			g_hEdit = CreateWindowExW(0, L"EDIT", L"", WS_CHILD | ES_AUTOHSCROLL, 0, 0, 10, 10, hWnd, NULL, GetModuleHandle(NULL), NULL);
			if (g_hEdit == NULL) return;
			g_hEditFont = CreateFontW(-12, 0, 0, 0, FW_NORMAL, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, L"Segoe UI");
			SendMessageW(g_hEdit, WM_SETFONT, (WPARAM)g_hEditFont, TRUE);
			SendMessageW(g_hEdit, EM_SETLIMITTEXT, 90, 0);
			g_pEditProc = (WNDPROC)SetWindowLongPtrW(g_hEdit, GWLP_WNDPROC, (LONG_PTR)EditProc);
		}

		if (!EqualRect(&rc, &g_rcEdit))
		{
			g_rcEdit = rc;
			MoveWindow(g_hEdit, rc.left, rc.top + 1, rc.right - rc.left, rc.bottom - rc.top - 2, TRUE);
			ShowWindow(g_hEdit, SW_SHOWNA);
		}
	}

	bool Canvas(HWND hWnd, HWND hStatusBar, HDC hdc)
	{
		RECT rc, rs = { 0 };
		GetClientRect(hWnd, &rc);
		if (hStatusBar != NULL) GetWindowRect(hStatusBar, &rs);
		int w = rc.right, h = rc.bottom - (rs.bottom - rs.top);
		if (w <= 0 || h <= 0) return false;

		if (g_hMemDC == NULL || w != g_iWidth || h != g_iHeight)
		{
			// the frame buffer is kept between ticks and only recreated when the window changes size
			if (g_hMemDC != NULL) { DeleteDC(g_hMemDC); DeleteObject(g_hBitmap); }
			g_hMemDC = CreateCompatibleDC(hdc);
			g_hBitmap = CreateCompatibleBitmap(hdc, w, h);
			if (g_hMemDC == NULL || g_hBitmap == NULL) return false;
			SelectObject(g_hMemDC, g_hBitmap);
			g_iWidth = w;
			g_iHeight = h;
		}
		return true;
	}

	void Present(HWND hWnd, HWND hStatusBar)
	{
		HDC hdc = GetDC(hWnd);		// the window has WS_CLIPCHILDREN: the edit box and the status bar are not painted over
		if (Canvas(hWnd, hStatusBar, hdc))
		{
			GspDraw(g_hMemDC, g_iWidth, g_iHeight, g_Data);
			PlaceEdit(hWnd);
			BitBlt(hdc, 0, 0, g_iWidth, g_iHeight, g_hMemDC, 0, 0, SRCCOPY);
		}
		ReleaseDC(hWnd, hdc);
	}

	// ------------------------------------------------------------ "open now"
	void Tell(HWND hWnd, const wchar_t * text)
	{
		MessageBoxW(hWnd, text, L"GameServer", MB_OK | MB_ICONINFORMATION);
	}

	bool Ask(HWND hWnd, const wchar_t * text)
	{
		return MessageBoxW(hWnd, text, L"GameServer", MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES;
	}

	// one start per minute for each button target, against double clicks
	bool JustOpened(int slot)
	{
		static DWORD last[16];
		DWORD now = GetTickCount();
		if (slot < 0 || slot >= 16 || (last[slot] != 0 && now - last[slot] < 60000)) return true;
		last[slot] = now ? now : 1;
		return false;
	}

	// Blood Castle, Devil Square and Chaos Castle: the same fields the GM commands 408 / 409 / 410 set.
	// Only while closed: during a game the remaining time is the game time.
	const wchar_t * EventBlocked(int which)
	{
		if (which == 0)
		{
			if (!g_BloodCastle.IsEventEnable()) return L"O Blood Castle está desligado neste servidor.";
			for (int i = 0; i < MAX_BLOOD_CASTLE_LEVEL; i++)
				if (g_BloodCastle.GetCurrentState(i) != BC_STATE_CLOSED) return L"O Blood Castle está em andamento. Espere terminar.";
		}
		else if (which == 1)
		{
			if (!g_DevilSquare.IsEventEnable()) return L"O Devil Square está desligado neste servidor.";
			if (g_DevilSquare.GetState() != DevilSquare_CLOSE) return L"O Devil Square já está aberto ou em andamento.";
		}
		else
		{
			if (!g_ChaosCastle.IsEventEnabled()) return L"O Chaos Castle está desligado neste servidor.";
			for (int i = 0; i < MAX_CHAOSCASTLE_LEVEL; i++)
				if (g_ChaosCastle.GetCurrentState(i) != CC_STATE_CLOSED) return L"O Chaos Castle está em andamento. Espere terminar.";
		}
		return NULL;
	}

	void OpenEvent(HWND hWnd)
	{
		static const wchar_t * const names[3] = { L"Blood Castle", L"Devil Square", L"Chaos Castle" };
		static const wchar_t * const ask[3] = {
			L"Abrir o Blood Castle agora?\n\nA entrada abre em cerca de 1 minuto e o jogo começa em cerca de 6.",
			L"Abrir o Devil Square agora?\n\nA entrada abre em 1 minuto.",
			L"Abrir o Chaos Castle agora?\n\nA entrada abre em cerca de 1 minuto e o jogo começa em cerca de 6." };

		int which = -1;
		for (int i = 0; i < 3; i++) if (wcscmp(GspSelectedEvent(), names[i]) == 0) which = i;

		if (which < 0)
		{
			Tell(hWnd, L"Clique primeiro em Blood Castle, Devil Square ou Chaos Castle na lista.\n\nSó esses três podem ser abertos por este botão.");
			return;
		}

		const wchar_t * blocked = EventBlocked(which);
		if (blocked != NULL) { Tell(hWnd, blocked); return; }
		if (!Ask(hWnd, ask[which])) return;

		blocked = EventBlocked(which);	// the state may have changed while the question was open
		if (blocked != NULL) { Tell(hWnd, blocked); return; }
		if (JustOpened(which)) { Tell(hWnd, L"Esse evento acabou de ser aberto. Espere um minuto."); return; }

		if (which == 0) g_BloodCastle.SetCheatEventOpen(350000);
		else if (which == 1) g_DevilSquare.PanelOpenSoon();
		else g_ChaosCastle.PanelOpenSoon(350000);

		g_Log.Add("[GsPanel] Event opened by the server window: %s", which == 0 ? "Blood Castle" : which == 1 ? "Devil Square" : "Chaos Castle");
	}

	void OpenInvasion(HWND hWnd)
	{
		for (int i = 0; i < g_Data.invasions.n; i++)
		{
			const GspRow & r = g_Data.invasions.r[i];
			if (r.cmd == 0 || wcscmp(r.c1, GspSelectedInvasion()) != 0) continue;

			int kind = r.cmd - 1;
			wchar_t name[48], text[160];
			wcsncpy_s(name, r.c1, _TRUNCATE);	// the list is rebuilt while the question is open
			swprintf_s(text, L"Soltar a invasão %s agora?", name);
			if (!Ask(hWnd, text)) return;
			if (JustOpened(8 + kind)) { Tell(hWnd, L"Essa invasão acabou de ser solta. Espere um minuto."); return; }

			g_EventManager.PanelRequest(kind);
			g_Log.Add("[GsPanel] Invasion started by the server window (kind %d)", kind);
			return;
		}
		Tell(hWnd, L"Clique primeiro em uma invasão na lista.");
	}

	bool Confirm(HWND hWnd, const wchar_t * what)
	{
		wchar_t text[128];
		swprintf_s(text, L"Recarregar %s agora?", what);
		return MessageBoxW(hWnd, text, L"GameServer", MB_YESNO | MB_ICONQUESTION | MB_DEFBUTTON2) == IDYES;
	}
}

// ---------------------------------------------------------------------------- public

void GspServerStarted()
{
	g_bReady = true;
	g_tStart = time(NULL);
}

void GspPaint(HWND hWnd, HWND hStatusBar)
{
	g_ServerInfoDisplayer.UpdateStatus();	// connection log and log size, as the old header did
	if (IsIconic(hWnd)) return;				// minimized: nothing to draw
	Update();
	Present(hWnd, hStatusBar);
}

void GspRepaint(HWND hWnd, HWND hStatusBar)
{
	if (!g_bClassic) Present(hWnd, hStatusBar);
}

void GspOnPaint(HWND hWnd)
{
	PAINTSTRUCT ps;
	HDC hdc = BeginPaint(hWnd, &ps);
	if (g_hMemDC != NULL && !g_bClassic) BitBlt(hdc, 0, 0, g_iWidth, g_iHeight, g_hMemDC, 0, 0, SRCCOPY);
	else FillRect(hdc, &ps.rcPaint, (HBRUSH)GetStockObject(BLACK_BRUSH));
	EndPaint(hWnd, &ps);
}

void GspOnClick(HWND hWnd, HWND hStatusBar, int x, int y)
{
	if (g_bClassic) return;

	int param = 0;
	switch (GspHitTest(x, y, param))
	{
	case GSPA_COMMAND:
		{
			const wchar_t * what = L"o Castle Siege";
			for (int i = 0; i < g_Data.config.n; i++) if (g_Data.config.r[i].cmd == param) what = g_Data.config.r[i].c1;
			if (param != 0 && g_bReady && Confirm(hWnd, what)) SendMessage(hWnd, WM_COMMAND, param, 0);	// same path as the menu
		}
		break;
	case GSPA_TAB:
		GspSetTab(param);
		break;
	case GSPA_SELECT_EVENT:
		if (param >= 0 && param < g_Data.events.n) GspSelectEvent(g_Data.events.r[param].c1);
		break;
	case GSPA_RELOAD_EVENT:
		{
			// by name: the list is sorted again every second
			for (int i = 0; g_bReady && i < g_Data.events.n; i++)
			{
				if (wcscmp(g_Data.events.r[i].c1, GspSelectedEvent()) != 0) continue;

				int cmd = g_Data.events.r[i].cmd;
				if (cmd == 0) MessageBoxW(hWnd, L"Este evento não tem recarregar separado. Use Data > Reload All Data.", L"GameServer", MB_OK);
				else if (Confirm(hWnd, GspSelectedEvent())) SendMessage(hWnd, WM_COMMAND, cmd, 0);
				break;
			}
		}
		break;
	case GSPA_OPEN_EVENT:
		if (g_bReady) OpenEvent(hWnd);
		break;
	case GSPA_SELECT_INVASION:
		if (param >= 0 && param < g_Data.invasions.n) GspSelectInvasion(g_Data.invasions.r[param].c1);
		break;
	case GSPA_OPEN_INVASION:
		if (g_bReady) OpenInvasion(hWnd);
		break;
	case GSPA_OPEN_FILE:
		if (param >= 0 && param < g_Data.config.n)
		{
			char file[96], quoted[MAX_PATH + 4];
			memset(file, 0, sizeof(file));
			WideCharToMultiByte(CP_ACP, 0, g_Data.config.r[param].c2, -1, file, sizeof(file) - 1, NULL, NULL);
			_snprintf_s(quoted, sizeof(quoted), _TRUNCATE, "\"%s\"", g_ConfigRead.GetPath(file));
			ShellExecuteA(hWnd, "open", "notepad.exe", quoted, NULL, SW_SHOWNORMAL);
		}
		break;
	case GSPA_SHOW_ERROR:
		{
			wchar_t text[400];
			if (GspErrorText(param, text, 400)) MessageBoxW(hWnd, text, L"Erro", MB_OK | MB_ICONWARNING);
		}
		break;
	case GSPA_SEND_NOTICE:
		SendNotice();
		break;
	case GSPA_THEME:
		GspToggleTheme();
		if (g_hEdit != NULL) InvalidateRect(g_hEdit, NULL, TRUE);
		break;
	case GSPA_CLASSIC:
		GspToggleClassic(hWnd);
		return;
	default:
		return;
	}

	GspRepaint(hWnd, hStatusBar);
}

bool GspClassic()
{
	return g_bClassic;
}

void GspToggleClassic(HWND hWnd)
{
	g_bClassic = !g_bClassic;
	if (g_bClassic && g_hEdit != NULL) ShowWindow(g_hEdit, SW_HIDE);
	SetRectEmpty(&g_rcEdit);
	InvalidateRect(hWnd, NULL, TRUE);
}

HBRUSH GspOnEditColor(HDC hDC)
{
	if (g_hEditBrush == NULL || g_EditBrushColor != GspEditBack())
	{
		if (g_hEditBrush != NULL) DeleteObject(g_hEditBrush);
		g_EditBrushColor = GspEditBack();
		g_hEditBrush = CreateSolidBrush(g_EditBrushColor);
	}
	SetBkColor(hDC, g_EditBrushColor);
	SetTextColor(hDC, GspEditText());
	return g_hEditBrush;
}

void GspShutdown()
{
	g_bReady = false;
	if (g_hMemDC != NULL) { DeleteDC(g_hMemDC); DeleteObject(g_hBitmap); g_hMemDC = NULL; }
}
