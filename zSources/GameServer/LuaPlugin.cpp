//////////////////////////////////////////////////////////////////////
// LuaPlugin.cpp
// S22 Lua API plugin (Data\Plugins\LuaAPI). Dump: LuaManager (strings 140A032C0..140A035B8) loads
// "\Plugins\LuaAPI\Main.lua" in its own context, timers call onTimerProcessSecond / Minute / Hour / DayChange
// (sub_14034EAE0), the game code calls the Callbacks.lua functions through MULua lambdas (async) or the
// sub_140319070 family (sync, the return value decides). Plugin only tables: Timer (TimerMonitor), Scheduler
// (LuaSchedulerLoadFromXML), EventMonsterTracker, DB (DataServer FD / JoinServer FC LuaQuery), UI / Net (FA:31 / FA:32).
#include "stdafx.h"
#include "LuaPlugin.h"
#include "LuaApi.h"
#include "TLog.h"
#include "configread.h"
#include "user.h"
#include "GameMain.h"
#include "protocol.h"
#include "MoveCommand.h"
#include "zzzitem.h"
#include "winutil.h"
#include "MuCrypto.h"
#include <algorithm>

CLuaPlugin g_LuaPlugin;

int LuaApi_AddMonster(int iClass, int iMap, int iBeginX, int iBeginY, int iEndX, int iEndY, int iElement, int iDir);

// ---------------------------------------------------------------- Timer (dump LuaTimerManager 1410AE320)
// The dump keeps map<int ID, timer> (+0x00), map<name, ID> (+0x10), the next ID (+0x20) and a mutex (+0x28); the runs are queued
// under the mutex and called after it (sub_1400B8FC0 -> sub_1400B8A70). Here the plugin Lua lock (CLuaPlugin::TimerProc) covers
// both steps; the queue keeps its own reference of each callback, as the dump copies the sol::protected_function.

#define LUA_TIMER_SLOW_CALLBACK		50	// ms (dump 1400B8ED4)
#define LUA_TIMER_SLOW_QUEUE		50	// ms (dump 1400B8B0F)
#define LUA_TIMER_SLOW_BATCH		100	// ms (dump 1400B8F2E)
#define LUA_TIMER_SLOW_WARNING		10.0	// % of slow callbacks (dump 140A746B0)
#define LUA_TIMER_AVERAGE_WARNING	20.0	// ms (dump 140A746C8)





static std::map<int, LUA_TIMER> g_LuaTimers;
static std::map<std::string, int> g_LuaTimerNames;
static int g_LuaTimerNextID = 1;
static LUA_TIMER_PERF g_LuaTimerPerf;

static LUA_TIMER * LuaTimer_Find(int iID)
{
	std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.find(iID);

	return (it != g_LuaTimers.end()) ? &it->second : NULL;
}

static LUA_TIMER * LuaTimer_FindByName(const char * szName)
{
	std::map<std::string, int>::iterator it = g_LuaTimerNames.find(szName);

	return (it != g_LuaTimerNames.end()) ? LuaTimer_Find(it->second) : NULL;
}

// erases a timer and its name, returns the next iterator
static std::map<int, LUA_TIMER>::iterator LuaTimer_Erase(lua_State * L, std::map<int, LUA_TIMER>::iterator it)
{
	if (it->second.iRef != LUA_NOREF)
	{
		luaL_unref(L, LUA_REGISTRYINDEX, it->second.iRef);
	}

	std::map<std::string, int>::iterator itName = g_LuaTimerNames.find(it->second.szName);

	if (itName != g_LuaTimerNames.end() && itName->second == it->first)
	{
		g_LuaTimerNames.erase(itName);
	}

	return g_LuaTimers.erase(it);
}

// S22 IGC.GameServer_R_dump.exe sub_1400B89A0: A5:01 to the visual players of a timer, negative indexes skipped. The dump sends
// to any index; non users are skipped here (the index comes from the script)
static void LuaTimer_SendEventTimer(const std::vector<int> & vtPlayers, int iTime, BYTE btDisplayType, BYTE btCountUp, BYTE btStop)
{
	for (size_t i = 0; i < vtPlayers.size(); i++)
	{
		int aIndex = vtPlayers[i];

		if (aIndex < 0 || ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
		{
			continue;
		}

		GSProtocol.GCEventTimerSend(aIndex, iTime, btCountUp, btDisplayType, btStop);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1400B8A20: ms to the next run of an active timer, -1 stopped
static int LuaTimer_GetRemainingTime(const LUA_TIMER * lpTimer)
{
	if (lpTimer->bActive == false)
	{
		return -1;
	}

	DWORD64 dwElapsed = GetTickCount64() - lpTimer->dwLastTick;

	return (dwElapsed >= lpTimer->dwInterval) ? 0 : (int)(lpTimer->dwInterval - dwElapsed);
}

// dump 1400B95F2..1400B9793 / 1400BB6D4..1400BB777: a player index (>= 0) or a table of player indexes
static void LuaTimer_ReadPlayers(lua_State * L, int iArg, std::vector<int> & vtPlayers, bool bNumber)
{
	if (bNumber == true && lua_type(L, iArg) == LUA_TNUMBER)
	{
		int aIndex = (int)lua_tointeger(L, iArg);

		if (aIndex >= 0)
		{
			vtPlayers.push_back(aIndex);
		}

		return;
	}

	if (lua_istable(L, iArg) == 0)
	{
		return;
	}

	lua_pushnil(L);

	while (lua_next(L, iArg) != 0)
	{
		if (lua_type(L, -1) == LUA_TNUMBER)
		{
			int aIndex = (int)lua_tointeger(L, -1);

			if (aIndex >= 0)
			{
				vtPlayers.push_back(aIndex);
			}
		}

		lua_pop(L, 1);
	}
}

static BYTE LuaTimer_OptByte(lua_State * L, int iArg)	// sol::optional<BYTE>, 0 when missing
{
	return lua_isnoneornil(L, iArg) ? 0 : (BYTE)LuaApi_ToInt(L, iArg);
}

static __int64 LuaTimer_OptAliveTime(lua_State * L, int iArg)	// sol::optional<__int64>, -1 when missing
{
	return lua_isnoneornil(L, iArg) ? -1 : (__int64)lua_tonumber(L, iArg);
}

// dump 1400B9494..1400B94C7 (Create) / 1400BA1A0 (RepeatNTimes): the callback, the interval and the name
static bool LuaTimer_CheckArgs(lua_State * L, DWORD dwInterval, const char * szName, int iFunc, bool bCheckInterval)
{
	if (lua_isfunction(L, iFunc) == 0)
	{
		g_Log.AddC(TColor::Red, "[LuaTimerManager] Invalid callback function");
		return false;
	}

	if (bCheckInterval == true && dwInterval == 0)
	{
		g_Log.AddC(TColor::Red, "[LuaTimerManager] Invalid interval (0)");
		return false;
	}

	if (szName == NULL || szName[0] == 0)
	{
		g_Log.AddC(TColor::Red, "[LuaTimerManager] Timer name is required");
		return false;
	}

	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B8850: a timer with the same name is replaced ("GameServer automatically removes old
// timer with same name", TimerHelpers.lua); its visual players get no A5:01 stop
static void LuaTimer_ReplaceByName(lua_State * L, const char * szName)
{
	std::map<std::string, int>::iterator itName = g_LuaTimerNames.find(szName);

	if (itName == g_LuaTimerNames.end())
	{
		return;
	}

	int iID = itName->second;
	std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.find(iID);

	if (it != g_LuaTimers.end())
	{
		LuaTimer_Erase(L, it);
	}
	else
	{
		g_LuaTimerNames.erase(itName);
	}

	g_Log.Add("[LuaTimerManager] Replaced existing timer '%s' (ID: %d)", szName, iID);
}

// the common part of sub_1400B9440 / sub_1400B9C90 / sub_1400BA1A0: replace by name, then the new ID
static LUA_TIMER * LuaTimer_Add(lua_State * L, DWORD dwInterval, const char * szName, int iFunc, bool bRepeat, int iCount, __int64 i64AliveTime,
	int iPlayersArg, bool bPlayerNumber, BYTE btDisplayType, BYTE btCountUp)
{
	LuaTimer_ReplaceByName(L, szName);

	DWORD64 dwNow = GetTickCount64();
	LUA_TIMER Timer;

	Timer.iID = g_LuaTimerNextID++;
	Timer.szName = szName;
	Timer.dwLastTick = dwNow;
	Timer.dwCreateTick = dwNow;
	Timer.dwInterval = dwInterval;
	Timer.i64AliveTime = i64AliveTime;
	Timer.bActive = true;
	Timer.bRepeat = bRepeat;
	Timer.iCount = iCount;
	Timer.iCurrent = 0;
	Timer.btDisplayType = btDisplayType;
	Timer.btCountUp = btCountUp;

	lua_pushvalue(L, iFunc);
	Timer.iRef = luaL_ref(L, LUA_REGISTRYINDEX);

	LuaTimer_ReadPlayers(L, iPlayersArg, Timer.vtPlayers, bPlayerNumber);

	g_LuaTimers[Timer.iID] = Timer;
	g_LuaTimerNames[Timer.szName] = Timer.iID;

	return &g_LuaTimers[Timer.iID];
}

// S22 IGC.GameServer_R_dump.exe sub_1400BBE70 (binding) / sub_1400B9440: Timer.Create(interval, name, callback[, aliveTime[, players[,
// displayType[, countUp]]]]), one run. The visual players get A5:01 with the interval
static int LuaTimer_Create(lua_State * L)
{
	DWORD dwInterval = (DWORD)luaL_optinteger(L, 1, 0);
	const char * szName = lua_tostring(L, 2);
	__int64 i64AliveTime = LuaTimer_OptAliveTime(L, 4);
	BYTE btDisplayType = LuaTimer_OptByte(L, 6);
	BYTE btCountUp = LuaTimer_OptByte(L, 7);

	if (LuaTimer_CheckArgs(L, dwInterval, szName, 3, true) == false)
	{
		lua_pushinteger(L, -1);
		return 1;
	}

	LUA_TIMER * lpTimer = LuaTimer_Add(L, dwInterval, szName, 3, false, 0, i64AliveTime, 5, true, btDisplayType, btCountUp);
	int iID = lpTimer->iID;

	LuaTimer_SendEventTimer(lpTimer->vtPlayers, (int)dwInterval, btDisplayType, btCountUp, 0);

	if (i64AliveTime != -1)
	{
		g_Log.Add("[LuaTimerManager] Created timer '%s' (ID: %d, interval: %u ms, aliveTime: %llu ms)", szName, iID, dwInterval, (unsigned __int64)i64AliveTime);
	}
	else
	{
		g_Log.Add("[LuaTimerManager] Created timer '%s' (ID: %d, interval: %u ms)", szName, iID, dwInterval);
	}

	lua_pushinteger(L, iID);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BBFA0 (binding) / sub_1400B9C90: Timer.CreateRepeating(interval, name, callback[, aliveTime[,
// players[, displayType[, countUp]]]]). The visual players get A5:01 only with a display type, with the alive time when there is
// one. The dump checks nothing here and logs nothing: the callback and name checks of Create are applied (a nil callback failed on
// every run, a nameless timer was kept under the empty name); interval 0 stays allowed (a run on every 100 ms tick)
static int LuaTimer_CreateRepeating(lua_State * L)
{
	DWORD dwInterval = (DWORD)luaL_optinteger(L, 1, 0);
	const char * szName = lua_tostring(L, 2);
	__int64 i64AliveTime = LuaTimer_OptAliveTime(L, 4);
	BYTE btDisplayType = LuaTimer_OptByte(L, 6);
	BYTE btCountUp = LuaTimer_OptByte(L, 7);

	if (LuaTimer_CheckArgs(L, dwInterval, szName, 3, false) == false)
	{
		lua_pushinteger(L, -1);
		return 1;
	}

	LUA_TIMER * lpTimer = LuaTimer_Add(L, dwInterval, szName, 3, true, 0, i64AliveTime, 5, true, btDisplayType, btCountUp);

	if (lpTimer->vtPlayers.empty() == false && btDisplayType != 0)
	{
		LuaTimer_SendEventTimer(lpTimer->vtPlayers, (i64AliveTime != -1) ? (int)i64AliveTime : (int)dwInterval, btDisplayType, btCountUp, 0);
	}

	lua_pushinteger(L, lpTimer->iID);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BC0D0 (binding) / sub_1400BA1A0: Timer.RepeatNTimes(interval, name, count, callback[, players[,
// displayType[, countUp]]]): the callback gets (current, count), the timer is removed after the last run
static int LuaTimer_RepeatNTimes(lua_State * L)
{
	DWORD dwInterval = (DWORD)luaL_optinteger(L, 1, 0);
	const char * szName = lua_tostring(L, 2);
	int iCount = (int)luaL_optinteger(L, 3, 0);
	BYTE btDisplayType = LuaTimer_OptByte(L, 6);
	BYTE btCountUp = LuaTimer_OptByte(L, 7);

	if (LuaTimer_CheckArgs(L, dwInterval, szName, 4, true) == false)
	{
		lua_pushinteger(L, -1);
		return 1;
	}

	if (iCount <= 0)
	{
		g_Log.AddC(TColor::Red, "[LuaTimerManager] Invalid count (%d), must be > 0", iCount);
		lua_pushinteger(L, -1);
		return 1;
	}

	LUA_TIMER * lpTimer = LuaTimer_Add(L, dwInterval, szName, 4, true, iCount, -1, 5, true, btDisplayType, btCountUp);
	int iID = lpTimer->iID;

	LuaTimer_SendEventTimer(lpTimer->vtPlayers, (int)dwInterval, btDisplayType, btCountUp, 0);

	g_Log.Add("[LuaTimerManager] Created limited repeating timer '%s' (ID: %d, interval: %u ms, count: %d)", szName, iID, dwInterval, iCount);

	lua_pushinteger(L, iID);
	return 1;
}

// dump 1400BAC44..1400BACCD: the visual players get the A5:01 stop and the removal is logged
static void LuaTimer_RemoveTimer(lua_State * L, std::map<int, LUA_TIMER>::iterator it)
{
	int iID = it->first;
	std::string szName = it->second.szName;
	std::vector<int> vtPlayers = it->second.vtPlayers;
	BYTE btDisplayType = it->second.btDisplayType;
	BYTE btCountUp = it->second.btCountUp;

	LuaTimer_Erase(L, it);

	LuaTimer_SendEventTimer(vtPlayers, 0, btDisplayType, btCountUp, 1);

	g_Log.Add("[LuaTimerManager] Removed timer '%s' (ID: %d)", szName.c_str(), iID);
}

// S22 IGC.GameServer_R_dump.exe sub_1400BAAB0: Timer.Remove(id)
static int LuaTimer_Remove(lua_State * L)
{
	std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.find((int)luaL_checkinteger(L, 1));
	bool bResult = (it != g_LuaTimers.end());

	if (bResult == true)
	{
		LuaTimer_RemoveTimer(L, it);
	}

	lua_pushboolean(L, bResult);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BADC0: Timer.RemoveByName(name)
static int LuaTimer_RemoveByName(lua_State * L)
{
	std::map<std::string, int>::iterator itName = g_LuaTimerNames.find(luaL_checkstring(L, 1));
	bool bResult = false;

	if (itName != g_LuaTimerNames.end())
	{
		std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.find(itName->second);

		if (it != g_LuaTimers.end())
		{
			LuaTimer_RemoveTimer(L, it);
			bResult = true;
		}
	}

	lua_pushboolean(L, bResult);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB0B0: Timer.Exists(id)
static int LuaTimer_Exists(lua_State * L)
{
	lua_pushboolean(L, LuaTimer_Find((int)luaL_checkinteger(L, 1)) != NULL);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB140: Timer.ExistsByName(name)
static int LuaTimer_ExistsByName(lua_State * L)
{
	lua_pushboolean(L, LuaTimer_FindByName(luaL_checkstring(L, 1)) != NULL);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BA790: Timer.Start(id): active again with a whole interval from now (the dump keeps no
// remaining time of the Stop), the visual players get A5:01 with it
static int LuaTimer_Start(lua_State * L)
{
	LUA_TIMER * lpTimer = LuaTimer_Find((int)luaL_checkinteger(L, 1));

	if (lpTimer == NULL)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	lpTimer->bActive = true;
	lpTimer->dwLastTick = GetTickCount64();

	LuaTimer_SendEventTimer(lpTimer->vtPlayers, LuaTimer_GetRemainingTime(lpTimer), lpTimer->btDisplayType, lpTimer->btCountUp, 0);

	lua_pushboolean(L, true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BA930: Timer.Stop(id), the visual players get the A5:01 stop
static int LuaTimer_Stop(lua_State * L)
{
	LUA_TIMER * lpTimer = LuaTimer_Find((int)luaL_checkinteger(L, 1));

	if (lpTimer == NULL)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	lpTimer->bActive = false;

	LuaTimer_SendEventTimer(lpTimer->vtPlayers, 0, lpTimer->btDisplayType, lpTimer->btCountUp, 1);

	lua_pushboolean(L, true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB210: Timer.IsActive(id)
static int LuaTimer_IsActive(lua_State * L)
{
	LUA_TIMER * lpTimer = LuaTimer_Find((int)luaL_checkinteger(L, 1));

	lua_pushboolean(L, lpTimer != NULL && lpTimer->bActive == true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB2B0: Timer.GetRemaining(id): ms to the next run, -1 missing or stopped
static int LuaTimer_GetRemaining(lua_State * L)
{
	LUA_TIMER * lpTimer = LuaTimer_Find((int)luaL_checkinteger(L, 1));

	lua_pushinteger(L, (lpTimer != NULL) ? LuaTimer_GetRemainingTime(lpTimer) : -1);
	return 1;
}

static int LuaTimer_GetTick(lua_State * L)
{
	lua_pushnumber(L, (lua_Number)GetTickCount64());
	return 1;
}

static int LuaTimer_GetCount(lua_State * L)
{
	lua_pushinteger(L, (int)g_LuaTimers.size());
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB370: Timer.AddVisualPlayer(id, playerIndex): a new visual player of an active timer gets
// A5:01 with the remaining time (none when it is 0)
static int LuaTimer_AddVisualPlayer(lua_State * L)
{
	int iID = (int)luaL_checkinteger(L, 1);
	int aIndex = (int)luaL_checkinteger(L, 2);

	if (aIndex < 0)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	LUA_TIMER * lpTimer = LuaTimer_Find(iID);

	if (lpTimer == NULL)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	if (std::find(lpTimer->vtPlayers.begin(), lpTimer->vtPlayers.end(), aIndex) != lpTimer->vtPlayers.end())
	{
		lua_pushboolean(L, true);
		return 1;
	}

	lpTimer->vtPlayers.push_back(aIndex);

	int iRemaining = LuaTimer_GetRemainingTime(lpTimer);

	if (lpTimer->bActive == true && iRemaining != 0)
	{
		std::vector<int> vtPlayer(1, aIndex);

		LuaTimer_SendEventTimer(vtPlayer, iRemaining, lpTimer->btDisplayType, lpTimer->btCountUp != 0, 0);
	}

	lua_pushboolean(L, true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB4C0: Timer.RemoveVisualPlayer(id, playerIndex), the player gets the A5:01 stop
static int LuaTimer_RemoveVisualPlayer(lua_State * L)
{
	int iID = (int)luaL_checkinteger(L, 1);
	int aIndex = (int)luaL_checkinteger(L, 2);
	LUA_TIMER * lpTimer = LuaTimer_Find(iID);

	if (lpTimer == NULL)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	std::vector<int>::iterator it = std::find(lpTimer->vtPlayers.begin(), lpTimer->vtPlayers.end(), aIndex);

	if (it == lpTimer->vtPlayers.end())
	{
		lua_pushboolean(L, false);
		return 1;
	}

	lpTimer->vtPlayers.erase(it);

	std::vector<int> vtPlayer(1, aIndex);

	LuaTimer_SendEventTimer(vtPlayer, 0, lpTimer->btDisplayType, lpTimer->btCountUp != 0, 1);

	lua_pushboolean(L, true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BC2A0 (binding) / sub_1400BB5D0: Timer.SetVisualPlayers(id, { playerIndex, ... }): the list is
// replaced (the old players get no stop) and, on an active timer with time left, the new ones get A5:01
static int LuaTimer_SetVisualPlayers(lua_State * L)
{
	LUA_TIMER * lpTimer = LuaTimer_Find((int)luaL_checkinteger(L, 1));

	if (lpTimer == NULL)
	{
		lua_pushboolean(L, false);
		return 1;
	}

	lpTimer->vtPlayers.clear();
	LuaTimer_ReadPlayers(L, 2, lpTimer->vtPlayers, false);

	int iRemaining = LuaTimer_GetRemainingTime(lpTimer);

	if (lpTimer->bActive == true && iRemaining != 0)
	{
		LuaTimer_SendEventTimer(lpTimer->vtPlayers, iRemaining, lpTimer->btDisplayType, lpTimer->btCountUp, 0);
	}

	lua_pushboolean(L, true);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BBA80: count, active, repeating, without alive time, and the current tick
static void LuaTimer_GetStatsInfo(LUA_TIMER_STATS & Stats)
{
	Stats.iTotal = (int)g_LuaTimers.size();
	Stats.iActive = 0;
	Stats.iRepeating = 0;
	Stats.iUnlimited = 0;
	Stats.dwTick = GetTickCount64();

	for (std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.begin(); it != g_LuaTimers.end(); ++it)
	{
		if (it->second.bActive == true)
		{
			Stats.iActive++;
		}

		if (it->second.bRepeat == true)
		{
			Stats.iRepeating++;
		}

		if (it->second.i64AliveTime == -1)
		{
			Stats.iUnlimited++;
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1400BC340 (binding) / sub_1400BBA80: Timer.GetStats(), TimerMonitorStats { totalCount, activeCount,
// repeatingCount, unlimitedCount, lastProcessTime = the current tick }
static int LuaTimer_GetStats(lua_State * L)
{
	LUA_TIMER_STATS Stats;

	LuaTimer_GetStatsInfo(Stats);

	lua_createtable(L, 0, 5);
	lua_pushinteger(L, Stats.iTotal);
	lua_setfield(L, -2, "totalCount");
	lua_pushinteger(L, Stats.iActive);
	lua_setfield(L, -2, "activeCount");
	lua_pushinteger(L, Stats.iRepeating);
	lua_setfield(L, -2, "repeatingCount");
	lua_pushinteger(L, Stats.iUnlimited);
	lua_setfield(L, -2, "unlimitedCount");
	lua_pushnumber(L, (lua_Number)Stats.dwTick);
	lua_setfield(L, -2, "lastProcessTime");
	return 1;
}

// Timer.GetPerformanceStats(): TimerPerformanceStats { totalCallbacks, totalTime, slowCallbacks, avgTime, slowPercent }, ms
static int LuaTimer_GetPerformanceStats(lua_State * L)
{
	double dAvg = (g_LuaTimerPerf.i64Callbacks > 0) ? (double)g_LuaTimerPerf.i64TotalTime / (double)g_LuaTimerPerf.i64Callbacks : 0.0;
	double dSlow = (g_LuaTimerPerf.i64Callbacks > 0) ? (double)g_LuaTimerPerf.i64SlowCallbacks / (double)g_LuaTimerPerf.i64Callbacks * 100.0 : 0.0;

	lua_createtable(L, 0, 5);
	lua_pushnumber(L, (lua_Number)g_LuaTimerPerf.i64Callbacks);
	lua_setfield(L, -2, "totalCallbacks");
	lua_pushnumber(L, (lua_Number)g_LuaTimerPerf.i64TotalTime);
	lua_setfield(L, -2, "totalTime");
	lua_pushnumber(L, (lua_Number)g_LuaTimerPerf.i64SlowCallbacks);
	lua_setfield(L, -2, "slowCallbacks");
	lua_pushnumber(L, dAvg);
	lua_setfield(L, -2, "avgTime");
	lua_pushnumber(L, dSlow);
	lua_setfield(L, -2, "slowPercent");
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400BBC90: Timer.LogPerformanceStats(), nothing before the first callback; warnings over 10 %
// of slow callbacks or 20 ms of average
static int LuaTimer_LogPerformanceStats(lua_State * L)
{
	if (g_LuaTimerPerf.i64Callbacks == 0)
	{
		return 0;
	}

	double dAvg = (double)g_LuaTimerPerf.i64TotalTime / (double)g_LuaTimerPerf.i64Callbacks;
	double dSlow = (double)g_LuaTimerPerf.i64SlowCallbacks / (double)g_LuaTimerPerf.i64Callbacks * 100.0;

	g_Log.Add("[LuaTimerManager Stats] Callbacks: %llu, Avg: %.2fms, Slow: %llu (%.1f%%)", g_LuaTimerPerf.i64Callbacks, dAvg, g_LuaTimerPerf.i64SlowCallbacks, dSlow);

	if (dSlow > LUA_TIMER_SLOW_WARNING)
	{
		g_Log.AddC(TColor::Yellow, "[LuaTimerManager] WARNING: %.1f%% of callbacks are slow (>50ms) - optimize Lua code!", dSlow);
	}

	if (dAvg > LUA_TIMER_AVERAGE_WARNING)
	{
		g_Log.AddC(TColor::Yellow, "[LuaTimerManager] WARNING: Average callback time is %.2fms - consider optimization", dAvg);
	}

	return 0;
}

static int LuaTimer_ResetPerformanceStats(lua_State * L)
{
	memset(&g_LuaTimerPerf, 0, sizeof(g_LuaTimerPerf));
	return 0;
}

static const luaL_Reg LuaTimerFuncs[] =
{
	{ "Create",					LuaTimer_Create },
	{ "CreateRepeating",		LuaTimer_CreateRepeating },
	{ "RepeatNTimes",			LuaTimer_RepeatNTimes },
	{ "Remove",					LuaTimer_Remove },
	{ "RemoveByName",			LuaTimer_RemoveByName },
	{ "Exists",					LuaTimer_Exists },
	{ "ExistsByName",			LuaTimer_ExistsByName },
	{ "Start",					LuaTimer_Start },
	{ "Stop",					LuaTimer_Stop },
	{ "IsActive",				LuaTimer_IsActive },
	{ "GetRemaining",			LuaTimer_GetRemaining },
	{ "GetTick",				LuaTimer_GetTick },
	{ "GetCount",				LuaTimer_GetCount },
	{ "AddVisualPlayer",		LuaTimer_AddVisualPlayer },
	{ "RemoveVisualPlayer",		LuaTimer_RemoveVisualPlayer },
	{ "SetVisualPlayers",		LuaTimer_SetVisualPlayers },
	{ "GetStats",				LuaTimer_GetStats },
	{ "GetPerformanceStats",	LuaTimer_GetPerformanceStats },
	{ "LogPerformanceStats",	LuaTimer_LogPerformanceStats },
	{ "ResetPerformanceStats",	LuaTimer_ResetPerformanceStats },
	{ NULL,						NULL },
};

// S22 IGC.GameServer_R_dump.exe sub_1400B8A70: the queued runs, the callback gets (current, count) of a RepeatNTimes timer. Logs
// a run that waited over 50 ms, a callback error, a callback over 50 ms and a batch over 100 ms; the stats are in ms
static void LuaTimer_RunCalls(lua_State * L, std::vector<LUA_TIMER_CALL> & vtCalls)
{
	DWORD64 dwBatchTick = GetTickCount64();

	for (size_t i = 0; i < vtCalls.size(); i++)
	{
		LUA_TIMER_CALL & Call = vtCalls[i];
		DWORD64 dwStartTick = GetTickCount64();

		if (dwStartTick - Call.dwQueueTick > LUA_TIMER_SLOW_QUEUE)
		{
			g_Log.AddC(TColor::Yellow, "[LuaTimerManager] Timer '%s' queued for %llums before execution", Call.szName.c_str(), dwStartTick - Call.dwQueueTick);
		}

		lua_rawgeti(L, LUA_REGISTRYINDEX, Call.iRef);
		luaL_unref(L, LUA_REGISTRYINDEX, Call.iRef);

		int iArgs = 0;

		if (Call.iCount > 0)
		{
			lua_pushinteger(L, Call.iCurrent);
			lua_pushinteger(L, Call.iCount);
			iArgs = 2;
		}

		if (lua_pcall(L, iArgs, 0, 0) != LUA_OK)
		{
			g_Log.AddC(TColor::Red, "[LuaTimerManager] Callback error (Timer '%s', ID: %d): %s", Call.szName.c_str(), Call.iID, lua_tostring(L, -1));
			lua_pop(L, 1);
		}

		DWORD64 dwTime = GetTickCount64() - dwStartTick;

		g_LuaTimerPerf.i64TotalTime += dwTime;
		g_LuaTimerPerf.i64Callbacks++;

		if (dwTime > LUA_TIMER_SLOW_CALLBACK)
		{
			g_LuaTimerPerf.i64SlowCallbacks++;
			g_Log.AddC(TColor::Yellow, "[LuaTimerManager] SLOW CALLBACK: Timer '%s' took %llums - optimize this!", Call.szName.c_str(), dwTime);
		}
	}

	DWORD64 dwBatchTime = GetTickCount64() - dwBatchTick;

	if (dwBatchTime > LUA_TIMER_SLOW_BATCH)
	{
		g_Log.AddC(TColor::Yellow, "[LuaTimerManager] Batch of %d callbacks took %llums total", (int)vtCalls.size(), dwBatchTime);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1400B8FC0: every 100 ms. A timer past its alive time (from the creation) is removed without a run;
// an active one whose interval passed (from the last run / Start) is queued: a one shot timer and the last run of RepeatNTimes are
// removed at once (Exists is false inside their callback), the others restart the interval
static void LuaTimer_Process(lua_State * L)
{
	DWORD64 dwNow = GetTickCount64();
	std::vector<LUA_TIMER_CALL> vtCalls;

	for (std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.begin(); it != g_LuaTimers.end();)
	{
		LUA_TIMER & Timer = it->second;

		if (Timer.i64AliveTime != -1 && dwNow - Timer.dwCreateTick >= (DWORD64)Timer.i64AliveTime)
		{
			it = LuaTimer_Erase(L, it);
			continue;
		}

		if (Timer.bActive == false || dwNow - Timer.dwLastTick < Timer.dwInterval)
		{
			++it;
			continue;
		}

		LUA_TIMER_CALL Call;

		lua_rawgeti(L, LUA_REGISTRYINDEX, Timer.iRef);
		Call.iRef = luaL_ref(L, LUA_REGISTRYINDEX);
		Call.iID = Timer.iID;
		Call.szName = Timer.szName;
		Call.iCurrent = Timer.iCurrent + 1;
		Call.iCount = Timer.iCount;
		Call.dwQueueTick = dwNow;
		vtCalls.push_back(Call);

		if (Timer.bRepeat == true)
		{
			Timer.dwLastTick = dwNow;
			Timer.iCurrent++;

			if (Timer.iCount <= 0 || Timer.iCurrent < Timer.iCount)
			{
				++it;
				continue;
			}
		}

		it = LuaTimer_Erase(L, it);
	}

	if (vtCalls.empty() == false)
	{
		LuaTimer_RunCalls(L, vtCalls);
	}
}

// ---------------------------------------------------------------- Scheduler (Plugins\LuaAPI\Config\EventScheduler.xml)



static std::vector<LUA_SCHED_EVENT> g_LuaSchedEvents;

static LUA_SCHED_EVENT * LuaSched_Find(int iType)
{
	for (size_t i = 0; i < g_LuaSchedEvents.size(); i++)
	{
		if (g_LuaSchedEvents[i].iType == iType)
		{
			return &g_LuaSchedEvents[i];
		}
	}

	return NULL;
}

// the latest start time of a running event, 0 when none runs
static time_t LuaSched_GetStartTime(const LUA_SCHED_EVENT * lpEvent)
{
	time_t tStart = 0;

	for (size_t i = 0; i < lpEvent->vtStart.size(); i++)
	{
		tStart = max(tStart, lpEvent->vtStart[i].tStartTime);
	}

	return tStart;
}

// S22 IGC.GameServer_R_dump.exe sub_1400C48D0 (binding, GetPath) / sub_140282CB0: the list is cleared first; a missing or broken file is
// logged with a message box; an event without Type is skipped
static int LuaScheduler_LoadFromXML(lua_State * L)
{
	std::string szFile = std::string("\\") + luaL_checkstring(L, 1);
	std::string szPath = g_ConfigRead.GetPath((LPSTR)szFile.c_str());

	g_LuaSchedEvents.clear();

	if (GetFileAttributesA(szPath.c_str()) == INVALID_FILE_ATTRIBUTES)
	{
		g_Log.AddC(TColor::Red, "[LuaScheduler] XML file does not exist: %s", szPath.c_str());
		g_Log.MsgBox(MB_ICONERROR | MB_TOPMOST, "Error", "[LuaScheduler] XML file does not exist: %s", szPath.c_str());
		lua_pushboolean(L, false);
		return 1;
	}

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(szPath.c_str());

	if (res.status != pugi::status_ok)
	{
		g_Log.AddC(TColor::Red, "[LuaScheduler] Failed to parse XML file: %s (%s)", szPath.c_str(), res.description());
		g_Log.MsgBox(MB_ICONERROR | MB_TOPMOST, "Error", "[LuaScheduler] Failed to parse XML file: %s (%s)", szPath.c_str(), res.description());
		lua_pushboolean(L, false);
		return 1;
	}

	for (pugi::xml_node Event = file.child("EventScheduler").child("Event"); Event; Event = Event.next_sibling("Event"))
	{
		LUA_SCHED_EVENT Info;

		Info.iType = Event.attribute("Type").as_int(-1);
		Info.szName = Event.attribute("Name").as_string("");
		Info.iNoticePeriod = Event.attribute("NoticePeriod").as_int(0);
		Info.iDuration = Event.attribute("Duration").as_int(0);

		if (Info.iType == -1)
		{
			g_Log.AddC(TColor::Red, "[LuaScheduler] Skipping event with invalid type");
			continue;
		}

		for (pugi::xml_node Start = Event.child("Start"); Start; Start = Start.next_sibling("Start"))
		{
			LUA_SCHED_START Time;

			Time.iYear = Start.attribute("Year").as_int(-1);
			Time.iMonth = Start.attribute("Month").as_int(-1);
			Time.iDay = Start.attribute("Day").as_int(-1);
			Time.iDayOfWeek = Start.attribute("DayOfWeek").as_int(-1);
			Time.iHour = Start.attribute("Hour").as_int(-1);
			Time.iMinute = Start.attribute("Minute").as_int(-1);
			Time.iSecond = Start.attribute("Second").as_int(-1);
			Time.tLastStart = 0;
			Time.tLastNotice = 0;
			Time.tStartTime = 0;
			Info.vtStart.push_back(Time);
		}

		g_LuaSchedEvents.push_back(Info);
	}

	lua_pushboolean(L, true);
	return 1;
}

static int LuaScheduler_GetEventCount(lua_State * L)
{
	lua_pushinteger(L, (int)g_LuaSchedEvents.size());
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400C4950 (binding) / sub_1402835A0: { EventNotice { type, secondsRemaining } }. Each Start gives
// the date of today with its fields (Hour / Minute -1 keep the current ones, Second -1 is 0, DayOfWeek must be today); one in the
// next NoticePeriod seconds is noticed on every call (at most once per second), as a countdown
static int LuaScheduler_CheckEventNotices(lua_State * L)
{
	time_t tNow = time(NULL);
	int n = 0;

	lua_newtable(L);

	for (size_t i = 0; i < g_LuaSchedEvents.size(); i++)
	{
		LUA_SCHED_EVENT & Event = g_LuaSchedEvents[i];

		if (Event.iNoticePeriod <= 0)
		{
			continue;
		}

		for (size_t j = 0; j < Event.vtStart.size(); j++)
		{
			LUA_SCHED_START & Start = Event.vtStart[j];
			tm Time;

			localtime_s(&Time, &tNow);

			if (Start.iYear != -1)
			{
				Time.tm_year = Start.iYear - 1900;
			}

			if (Start.iMonth != -1)
			{
				Time.tm_mon = Start.iMonth - 1;
			}

			if (Start.iDay != -1)
			{
				Time.tm_mday = Start.iDay;
			}

			if (Start.iHour != -1)
			{
				Time.tm_hour = Start.iHour;
			}

			if (Start.iMinute != -1)
			{
				Time.tm_min = Start.iMinute;
			}

			Time.tm_sec = (Start.iSecond != -1) ? Start.iSecond : 0;

			if (Start.iDayOfWeek != -1 && Time.tm_wday != Start.iDayOfWeek)
			{
				continue;
			}

			double dRemaining = difftime(mktime(&Time), tNow);

			if (dRemaining <= 0.0 || (double)Event.iNoticePeriod < dRemaining || tNow - Start.tLastNotice < 1)
			{
				continue;
			}

			Start.tLastNotice = tNow;

			lua_createtable(L, 0, 2);
			lua_pushinteger(L, Event.iType);
			lua_setfield(L, -2, "type");
			lua_pushinteger(L, (int)dRemaining);
			lua_setfield(L, -2, "secondsRemaining");
			lua_rawseti(L, -2, ++n);

			g_Log.Add("[LuaScheduler] Event notice: Type=%d, Name='%s', TimeRemaining=%.0fs", Event.iType, Event.szName.c_str(), dRemaining);
		}
	}

	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400C4970 (binding) / sub_1402832A0: { type } of the Starts whose fields match the current time
// (-1 any). The dump keeps a matched Start out for one second only: a Start with Second -1 matched again on every call of its minute
// when another event asks second precision (the script then checks every second) and the event started up to 60 times. Such a
// Start is kept out for 60 seconds here
static int LuaScheduler_CheckEventStarts(lua_State * L)
{
	time_t tNow = time(NULL);
	tm Time;
	int n = 0;

	localtime_s(&Time, &tNow);
	lua_newtable(L);

	for (size_t i = 0; i < g_LuaSchedEvents.size(); i++)
	{
		LUA_SCHED_EVENT & Event = g_LuaSchedEvents[i];

		for (size_t j = 0; j < Event.vtStart.size(); j++)
		{
			LUA_SCHED_START & Start = Event.vtStart[j];

			if ((Start.iYear != -1 && Start.iYear != Time.tm_year + 1900) || (Start.iMonth != -1 && Start.iMonth != Time.tm_mon + 1) ||
				(Start.iDay != -1 && Start.iDay != Time.tm_mday) || (Start.iDayOfWeek != -1 && Start.iDayOfWeek != Time.tm_wday) ||
				(Start.iHour != -1 && Start.iHour != Time.tm_hour) || (Start.iMinute != -1 && Start.iMinute != Time.tm_min) ||
				(Start.iSecond != -1 && Start.iSecond != Time.tm_sec))
			{
				continue;
			}

			if (tNow - Start.tLastStart < ((Start.iSecond == -1) ? 60 : 1))
			{
				continue;
			}

			Start.tLastStart = tNow;
			Start.tStartTime = tNow;

			lua_pushinteger(L, Event.iType);
			lua_rawseti(L, -2, ++n);

			g_Log.Add("[LuaScheduler] Event started: Type=%d, Name='%s'", Event.iType, Event.szName.c_str());
		}
	}

	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400C49B0 (binding) / sub_140283480: { type } of the events with Duration whose running Start passed
// it; one end per event and call
static int LuaScheduler_CheckEventEnds(lua_State * L)
{
	time_t tNow = time(NULL);
	int n = 0;

	lua_newtable(L);

	for (size_t i = 0; i < g_LuaSchedEvents.size(); i++)
	{
		LUA_SCHED_EVENT & Event = g_LuaSchedEvents[i];

		if (Event.iDuration <= 0)
		{
			continue;
		}

		for (size_t j = 0; j < Event.vtStart.size(); j++)
		{
			LUA_SCHED_START & Start = Event.vtStart[j];

			if (Start.tStartTime <= 0)
			{
				continue;
			}

			double dElapsed = difftime(tNow, Start.tStartTime);

			if (dElapsed < (double)Event.iDuration)
			{
				continue;
			}

			lua_pushinteger(L, Event.iType);
			lua_rawseti(L, -2, ++n);

			g_Log.Add("[LuaScheduler] Event ended: Type=%d, Name='%s', Duration=%.0fs", Event.iType, Event.szName.c_str(), dElapsed);

			Start.tStartTime = 0;
			break;
		}
	}

	return 1;
}

static int LuaScheduler_GetEventName(lua_State * L)
{
	LUA_SCHED_EVENT * lpEvent = LuaSched_Find((int)luaL_checkinteger(L, 1));

	lua_pushstring(L, (lpEvent != NULL) ? lpEvent->szName.c_str() : "");
	return 1;
}

static int LuaScheduler_HasSecondPrecisionEvents(lua_State * L)
{
	bool bResult = false;

	for (size_t i = 0; i < g_LuaSchedEvents.size() && bResult == false; i++)
	{
		for (size_t j = 0; j < g_LuaSchedEvents[i].vtStart.size(); j++)
		{
			if (g_LuaSchedEvents[i].vtStart[j].iSecond != -1)
			{
				bResult = true;
				break;
			}
		}
	}

	lua_pushboolean(L, bResult);
	return 1;
}

// IsEventActive / GetElapsedTime / GetRemainingTime / GetProgress: sol2 lambdas of the virtualized registration (not located); by
// the running Starts of CheckEventStarts / CheckEventEnds
static int LuaScheduler_IsEventActive(lua_State * L)
{
	LUA_SCHED_EVENT * lpEvent = LuaSched_Find((int)luaL_checkinteger(L, 1));

	lua_pushboolean(L, lpEvent != NULL && LuaSched_GetStartTime(lpEvent) > 0);
	return 1;
}

static int LuaScheduler_GetElapsedTime(lua_State * L)
{
	LUA_SCHED_EVENT * lpEvent = LuaSched_Find((int)luaL_checkinteger(L, 1));
	time_t tStart = (lpEvent != NULL) ? LuaSched_GetStartTime(lpEvent) : 0;

	lua_pushinteger(L, (tStart > 0) ? (int)(time(NULL) - tStart) : -1);
	return 1;
}

static int LuaScheduler_GetRemainingTime(lua_State * L)
{
	LUA_SCHED_EVENT * lpEvent = LuaSched_Find((int)luaL_checkinteger(L, 1));
	time_t tStart = (lpEvent != NULL) ? LuaSched_GetStartTime(lpEvent) : 0;

	if (tStart <= 0 || lpEvent->iDuration <= 0)
	{
		lua_pushinteger(L, -1);
		return 1;
	}

	lua_pushinteger(L, max(0, (int)(tStart + lpEvent->iDuration - time(NULL))));
	return 1;
}

static int LuaScheduler_GetProgress(lua_State * L)
{
	LUA_SCHED_EVENT * lpEvent = LuaSched_Find((int)luaL_checkinteger(L, 1));
	time_t tStart = (lpEvent != NULL) ? LuaSched_GetStartTime(lpEvent) : 0;

	if (tStart <= 0 || lpEvent->iDuration <= 0)
	{
		lua_pushinteger(L, -1);
		return 1;
	}

	int iElapsed = (int)(time(NULL) - tStart);

	lua_pushinteger(L, min(100, max(0, iElapsed * 100 / lpEvent->iDuration)));
	return 1;
}

static const luaL_Reg LuaSchedulerFuncs[] =
{
	{ "LoadFromXML",				LuaScheduler_LoadFromXML },
	{ "GetEventCount",				LuaScheduler_GetEventCount },
	{ "CheckEventNotices",			LuaScheduler_CheckEventNotices },
	{ "CheckEventStarts",			LuaScheduler_CheckEventStarts },
	{ "CheckEventEnds",				LuaScheduler_CheckEventEnds },
	{ "GetEventName",				LuaScheduler_GetEventName },
	{ "HasSecondPrecisionEvents",	LuaScheduler_HasSecondPrecisionEvents },
	{ "IsEventActive",				LuaScheduler_IsEventActive },
	{ "GetElapsedTime",				LuaScheduler_GetElapsedTime },
	{ "GetRemainingTime",			LuaScheduler_GetRemainingTime },
	{ "GetProgress",				LuaScheduler_GetProgress },
	{ NULL,							NULL },
};

// ---------------------------------------------------------------- EventMonsterTracker (dump LuaEventMonsterTracker 1410AE2B8)
// The dump keeps unordered_map<eventType, unordered_map<index, { class, type }>> under a mutex (+0x40) and one "cleanup in progress"
// flag per event type (+0x70 + eventType, 200 of them)

#define LUA_TRACK_MONSTER	OBJ_MONSTER	// object types of Register (iObjectType)
#define LUA_TRACK_NPC		OBJ_NPC
#define LUA_TRACK_MAX_EVENT	200	// dump 1400B647B: eventType 0..199
#define LUA_TRACK_MAX_ERROR_LOG	5	// dump 1400B6A05: errors listed by CleanupEvent


static std::map<int, std::map<int, LUA_TRACKED_OBJECT> > g_LuaTracker;
static bool g_LuaTrackerCleanup[LUA_TRACK_MAX_EVENT];

static bool LuaTracker_FilterMatch(const LUA_TRACKED_OBJECT & Obj, int iFilter)
{
	return iFilter == -1 || Obj.iType == iFilter;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B5AA0: the entry of the index is set (replaced); a new event table is logged
static void LuaTracker_Register(int iEvent, int aIndex, int iClass, int iType)
{
	if (g_LuaTracker.find(iEvent) == g_LuaTracker.end())
	{
		g_LuaTracker[iEvent].clear();
		g_Log.Add("[LuaEventMonsterTracker] Created tracking table for eventType %d", iEvent);
	}

	LUA_TRACKED_OBJECT Obj;

	Obj.iClass = iClass;
	Obj.iType = iType;
	g_LuaTracker[iEvent][aIndex] = Obj;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B7800: EventMonsterTracker.Register(eventType, index, class, objectType)
static int LuaTracker_RegisterLua(lua_State * L)
{
	LuaTracker_Register((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2), (int)luaL_checkinteger(L, 3), (int)luaL_optinteger(L, 4, LUA_TRACK_MONSTER));
	return 0;
}

static int LuaTracker_RegisterNPC(lua_State * L)
{
	LuaTracker_Register((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2), (int)luaL_checkinteger(L, 3), LUA_TRACK_NPC);
	return 0;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B5D20: EventMonsterTracker.Unregister(eventType, index); the event table stays when empty
static int LuaTracker_Unregister(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int aIndex = (int)luaL_checkinteger(L, 2);
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator it = g_LuaTracker.find(iEvent);

	if (it == g_LuaTracker.end())
	{
		g_Log.Add("[LuaEventMonsterTracker] Unregister FAILED: No tracking table for eventType %d", iEvent);
		lua_pushboolean(L, false);
		return 1;
	}

	if (it->second.erase(aIndex) == 0)
	{
		g_Log.Add("[LuaEventMonsterTracker] Unregister FAILED: Object %d not found in eventType %d", aIndex, iEvent);
		lua_pushboolean(L, false);
		return 1;
	}

	lua_pushboolean(L, true);
	return 1;
}

static const LUA_TRACKED_OBJECT * LuaTracker_Get(int iEvent, int aIndex)
{
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator it = g_LuaTracker.find(iEvent);

	if (it == g_LuaTracker.end())
	{
		return NULL;
	}

	std::map<int, LUA_TRACKED_OBJECT>::iterator it2 = it->second.find(aIndex);

	return (it2 != it->second.end()) ? &it2->second : NULL;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B5EE0: EventMonsterTracker.IsTracked(eventType, index)
static int LuaTracker_IsTracked(lua_State * L)
{
	lua_pushboolean(L, LuaTracker_Get((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2)) != NULL);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B5FE0: TrackedObjectData { class, type }, -1 / -1 when not tracked
static int LuaTracker_GetObjectInfo(lua_State * L)
{
	const LUA_TRACKED_OBJECT * lpTracked = LuaTracker_Get((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2));

	lua_createtable(L, 0, 2);
	lua_pushinteger(L, (lpTracked != NULL) ? lpTracked->iClass : -1);
	lua_setfield(L, -2, "class");
	lua_pushinteger(L, (lpTracked != NULL) ? lpTracked->iType : -1);
	lua_setfield(L, -2, "type");
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6120: EventMonsterTracker.GetMonsterClass(eventType, index), -1 when not tracked
static int LuaTracker_GetMonsterClass(lua_State * L)
{
	const LUA_TRACKED_OBJECT * lpTracked = LuaTracker_Get((int)luaL_checkinteger(L, 1), (int)luaL_checkinteger(L, 2));

	lua_pushinteger(L, (lpTracked != NULL) ? lpTracked->iClass : -1);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6230: EventMonsterTracker.GetMonsters(eventType[, objectType])
static int LuaTracker_GetMonsters(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int iFilter = (int)luaL_optinteger(L, 2, -1);
	int n = 0;
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator it = g_LuaTracker.find(iEvent);

	lua_newtable(L);

	if (it == g_LuaTracker.end())
	{
		return 1;
	}

	for (std::map<int, LUA_TRACKED_OBJECT>::iterator it2 = it->second.begin(); it2 != it->second.end(); ++it2)
	{
		if (LuaTracker_FilterMatch(it2->second, iFilter) == true)
		{
			lua_pushinteger(L, it2->first);
			lua_rawseti(L, -2, ++n);
		}
	}

	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6340: EventMonsterTracker.GetCount(eventType[, objectType])
static int LuaTracker_GetCount(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int iFilter = (int)luaL_optinteger(L, 2, -1);
	int iCount = 0;
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator it = g_LuaTracker.find(iEvent);

	if (it != g_LuaTracker.end())
	{
		for (std::map<int, LUA_TRACKED_OBJECT>::iterator it2 = it->second.begin(); it2 != it->second.end(); ++it2)
		{
			if (LuaTracker_FilterMatch(it2->second, iFilter) == true)
			{
				iCount++;
			}
		}
	}

	lua_pushinteger(L, iCount);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6430 (LuaEventMonsterTracker::CleanupEvent): eventType 0..199, not while another cleanup of
// the same event runs (gObjDel can call the scripts back). The tracked objects of the filter that still exist (connected, same type
// and class) are deleted, the others are listed as verification errors (the first 5); all of them leave the tracking (filter -1:
// the whole event table). Returns the deleted count. The dump reads gObj[index] without a range check: an index out of range is a
// missing object here
static int LuaTracker_Cleanup(int iEvent, int iFilter)
{
	if ((unsigned int)iEvent >= LUA_TRACK_MAX_EVENT)
	{
		g_Log.AddC(TColor::Red, "[LuaEventMonsterTracker] Invalid eventType: %d", iEvent);
		return 0;
	}

	if (g_LuaTrackerCleanup[iEvent] == true)
	{
		g_Log.Add("[LuaEventMonsterTracker] Cleanup already in progress for event %d, skipping", iEvent);
		return 0;
	}

	g_LuaTrackerCleanup[iEvent] = true;

	std::vector<std::pair<int, LUA_TRACKED_OBJECT> > vtObjects;
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator itEvent = g_LuaTracker.find(iEvent);

	if (itEvent != g_LuaTracker.end())
	{
		for (std::map<int, LUA_TRACKED_OBJECT>::iterator it = itEvent->second.begin(); it != itEvent->second.end(); ++it)
		{
			if (LuaTracker_FilterMatch(it->second, iFilter) == true)
			{
				vtObjects.push_back(*it);
			}
		}
	}

	int iRemoved = 0;

	if (vtObjects.empty() == false)
	{
		std::vector<std::string> vtErrors;
		char szError[256];

		for (size_t i = 0; i < vtObjects.size(); i++)
		{
			int aIndex = vtObjects[i].first;
			const LUA_TRACKED_OBJECT & Tracked = vtObjects[i].second;

			if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Connected < PLAYER_PLAYING)
			{
				sprintf_s(szError, "[LuaEventMonsterTracker] Index %d: Object no longer exists", aIndex);
				vtErrors.push_back(szError);
				continue;
			}

			LPOBJ lpObj = &gObj[aIndex];

			if (lpObj->Type != Tracked.iType)
			{
				sprintf_s(szError, "[LuaEventMonsterTracker] Index %d: Type mismatch (expected %d, got %d)", aIndex, Tracked.iType, lpObj->Type);
				vtErrors.push_back(szError);
				continue;
			}

			if (lpObj->Class != Tracked.iClass)
			{
				sprintf_s(szError, "[LuaEventMonsterTracker] Index %d: Class mismatch (expected %d, got %d)", aIndex, Tracked.iClass, lpObj->Class);
				vtErrors.push_back(szError);
				continue;
			}

			gObjDel(aIndex);
			iRemoved++;
		}

		char szFilter[64] = { 0 };

		if (vtErrors.empty() == false)
		{
			if (iFilter != -1)
			{
				sprintf_s(szFilter, " (type filter: %d)", iFilter);
			}

			g_Log.Add("[LuaEventMonsterTracker] Event %d cleanup%s: %d errors during verification:", iEvent, szFilter, (int)vtErrors.size());

			for (size_t i = 0; i < vtErrors.size() && i < LUA_TRACK_MAX_ERROR_LOG; i++)
			{
				g_Log.Add("[LuaEventMonsterTracker]   - %s", vtErrors[i].c_str());
			}

			if (vtErrors.size() > LUA_TRACK_MAX_ERROR_LOG)
			{
				g_Log.Add("[LuaEventMonsterTracker]   ... and %d more errors", (int)vtErrors.size() - LUA_TRACK_MAX_ERROR_LOG);
			}
		}

		itEvent = g_LuaTracker.find(iEvent);

		if (itEvent != g_LuaTracker.end())
		{
			if (iFilter == -1)
			{
				g_LuaTracker.erase(itEvent);
			}
			else
			{
				for (size_t i = 0; i < vtObjects.size(); i++)
				{
					itEvent->second.erase(vtObjects[i].first);
				}
			}
		}

		if (vtErrors.empty() == false)
		{
			szFilter[0] = 0;

			if (iFilter != -1)
			{
				sprintf_s(szFilter, " (type %d)", iFilter);
			}

			g_Log.Add("[LuaEventMonsterTracker] Event %d cleanup%s: Removed %d objects, skipped %d (verification failed)", iEvent, szFilter, iRemoved, (int)vtErrors.size());
		}
	}

	g_LuaTrackerCleanup[iEvent] = false;
	return iRemoved;
}

// EventMonsterTracker.CleanupEvent(eventType[, objectType])
static int LuaTracker_CleanupEvent(lua_State * L)
{
	lua_pushinteger(L, LuaTracker_Cleanup((int)luaL_checkinteger(L, 1), (int)luaL_optinteger(L, 2, -1)));
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6ED0: EventMonsterTracker.CleanupMonsters(eventType) = CleanupEvent(eventType, 2)
static int LuaTracker_CleanupMonsters(lua_State * L)
{
	lua_pushinteger(L, LuaTracker_Cleanup((int)luaL_checkinteger(L, 1), LUA_TRACK_MONSTER));
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6EF0: EventMonsterTracker.CleanupNPCs(eventType) = CleanupEvent(eventType, 3)
static int LuaTracker_CleanupNPCs(lua_State * L)
{
	lua_pushinteger(L, LuaTracker_Cleanup((int)luaL_checkinteger(L, 1), LUA_TRACK_NPC));
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B6F10: EventMonsterTracker.CleanupDead(eventType[, objectType]): the tracked objects that are gone
// (not connected, other type or class, no life) leave the tracking without gObjDel; returns how many (range check as CleanupEvent)
static int LuaTracker_CleanupDead(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int iFilter = (int)luaL_optinteger(L, 2, -1);
	int iCount = 0;
	std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator itEvent = g_LuaTracker.find(iEvent);

	if (itEvent != g_LuaTracker.end())
	{
		for (std::map<int, LUA_TRACKED_OBJECT>::iterator it = itEvent->second.begin(); it != itEvent->second.end();)
		{
			if (LuaTracker_FilterMatch(it->second, iFilter) == false)
			{
				++it;
				continue;
			}

			int aIndex = it->first;
			bool bAlive = ObjectMaxRange(aIndex) == true && gObj[aIndex].Connected >= PLAYER_PLAYING && gObj[aIndex].Type == it->second.iType &&
				gObj[aIndex].Class == it->second.iClass && gObj[aIndex].Life != 0.0;

			if (bAlive == true)
			{
				++it;
				continue;
			}

			it = itEvent->second.erase(it);
			iCount++;
		}
	}

	lua_pushinteger(L, iCount);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B72F0: EventMonsterTracker.GetActiveEvents(), the event types with tracked objects
static int LuaTracker_GetActiveEvents(lua_State * L)
{
	int n = 0;

	lua_newtable(L);

	for (std::map<int, std::map<int, LUA_TRACKED_OBJECT> >::iterator it = g_LuaTracker.begin(); it != g_LuaTracker.end(); ++it)
	{
		if (it->second.empty() == false)
		{
			lua_pushinteger(L, it->first);
			lua_rawseti(L, -2, ++n);
		}
	}

	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B73B0: EventMonsterTracker.ClearAll(), returns and logs the event tables dropped
static int LuaTracker_ClearAll(lua_State * L)
{
	int iCount = (int)g_LuaTracker.size();

	g_LuaTracker.clear();
	g_Log.Add("[LuaEventMonsterTracker] Cleared %d events", iCount);

	lua_pushinteger(L, iCount);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B7430: EventMonsterTracker.SpawnAndRegister(eventType, class, map, x1, y1, x2, y2[, element[, dir]]),
// registered as a monster. The dump sets the class before the position, draws it in the box without the map attributes, ignores
// the element and does not check gObjSetMonster; the port keeps the placement of Object.AddMonster (LuaApi_AddMonster: walkable
// cell, class after the position, element, failure -1)
static int LuaTracker_SpawnAndRegister(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int iClass = (int)luaL_checkinteger(L, 2);
	int iIndex = LuaApi_AddMonster(iClass, (int)luaL_checkinteger(L, 3), (int)luaL_checkinteger(L, 4), (int)luaL_checkinteger(L, 5),
		(int)luaL_checkinteger(L, 6), (int)luaL_checkinteger(L, 7), (int)luaL_optinteger(L, 8, 0), (int)luaL_optinteger(L, 9, -1));

	if (iIndex != -1)
	{
		LuaTracker_Register(iEvent, iIndex, iClass, LUA_TRACK_MONSTER);
	}

	lua_pushinteger(L, iIndex);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400B7560: EventMonsterTracker.SpawnWaveAndRegister(eventType, class, count, map, x1, y1, x2, y2[, element[,
// dir]]), the indexes of the monsters created (placement as SpawnAndRegister)
static int LuaTracker_SpawnWaveAndRegister(lua_State * L)
{
	int iEvent = (int)luaL_checkinteger(L, 1);
	int iClass = (int)luaL_checkinteger(L, 2);
	int iCount = (int)luaL_checkinteger(L, 3);
	int n = 0;

	lua_newtable(L);

	for (int i = 0; i < iCount; i++)
	{
		int iIndex = LuaApi_AddMonster(iClass, (int)luaL_checkinteger(L, 4), (int)luaL_checkinteger(L, 5), (int)luaL_checkinteger(L, 6),
			(int)luaL_checkinteger(L, 7), (int)luaL_checkinteger(L, 8), (int)luaL_optinteger(L, 9, 0), (int)luaL_optinteger(L, 10, -1));

		if (iIndex == -1)
		{
			continue;
		}

		LuaTracker_Register(iEvent, iIndex, iClass, LUA_TRACK_MONSTER);
		lua_pushinteger(L, iIndex);
		lua_rawseti(L, -2, ++n);
	}

	return 1;
}

static const luaL_Reg LuaTrackerFuncs[] =
{
	{ "Register",				LuaTracker_RegisterLua },
	{ "Unregister",				LuaTracker_Unregister },
	{ "IsTracked",				LuaTracker_IsTracked },
	{ "GetObjectInfo",			LuaTracker_GetObjectInfo },
	{ "GetMonsterClass",		LuaTracker_GetMonsterClass },
	{ "GetMonsters",			LuaTracker_GetMonsters },
	{ "GetCount",				LuaTracker_GetCount },
	{ "CleanupEvent",			LuaTracker_CleanupEvent },
	{ "CleanupMonsters",		LuaTracker_CleanupMonsters },
	{ "CleanupNPCs",			LuaTracker_CleanupNPCs },
	{ "CleanupDead",			LuaTracker_CleanupDead },
	{ "GetActiveEvents",		LuaTracker_GetActiveEvents },
	{ "ClearAll",				LuaTracker_ClearAll },
	{ "SpawnAndRegister",		LuaTracker_SpawnAndRegister },
	{ "SpawnWaveAndRegister",	LuaTracker_SpawnWaveAndRegister },
	{ "RegisterNPC",			LuaTracker_RegisterNPC },
	{ NULL,						NULL },
};

// ---------------------------------------------------------------- DB (LuaQuery)

#define LUA_QUERY_ROW_DS	"LuaQueryResultDS"
#define LUA_QUERY_ROW_JS	"LuaQueryResultJS"

static bool LuaDB_AppendSqlArg(lua_State * L, int idx, std::string & out)
{
	int t = lua_type(L, idx);

	if (t == LUA_TNIL || t == LUA_TNONE)
	{
		out += "NULL";
		return true;
	}

	if (t == LUA_TBOOLEAN)
	{
		out += lua_toboolean(L, idx) ? "1" : "0";
		return true;
	}

	if (t == LUA_TNUMBER)
	{
		char szNum[64];

		if (lua_isinteger(L, idx))
		{
			_snprintf_s(szNum, sizeof(szNum), _TRUNCATE, "%lld", (long long)lua_tointeger(L, idx));
		}
		else
		{
			_snprintf_s(szNum, sizeof(szNum), _TRUNCATE, "%.6g", lua_tonumber(L, idx));
		}

		out += szNum;
		return true;
	}

	if (t == LUA_TSTRING)
	{
		size_t nLen = 0;
		const char * szVal = lua_tolstring(L, idx, &nLen);

		if (nLen > 256)
		{
			nLen = 256;
		}

		out.push_back('\'');

		for (size_t i = 0; i < nLen; i++)
		{
			if (szVal[i] == '\0')
			{
				break;
			}

			if (szVal[i] == '\'')
			{
				out.push_back('\'');
			}

			out.push_back(szVal[i]);
		}

		out.push_back('\'');
		return true;
	}

	return false;
}

static bool LuaDB_DispatchPacket(bool bJoinServer, int iUserIndex, int iQueryNumber, const std::string & sQuery)
{
	PMSG_REQ_LUA_QUERY pMsg;

	if (sQuery.empty() || sQuery.size() >= sizeof(pMsg.szQuery))
	{
		g_Log.Add("[Lua][DB] Query rejected (empty or exceeds %d bytes)", (int)sizeof(pMsg.szQuery) - 1);
		return false;
	}

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetW((LPBYTE)&pMsg, bJoinServer ? 0xFC : 0xFD, 0x00, sizeof(pMsg));
	pMsg.iUserIndex = iUserIndex;
	pMsg.iQueryNumber = iQueryNumber;
	memcpy(pMsg.szQuery, sQuery.c_str(), sQuery.size());
	pMsg.szQuery[sQuery.size()] = '\0';

	if (bJoinServer == true)
	{
		wsJServerCli.DataSend((char *)&pMsg, sizeof(pMsg));
	}
	else
	{
		wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
	}

	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_1403D0600 (DataServer C2 FD:00) / sub_14063FC60 (JoinServer C2 FC:00): the Lua query
static bool LuaDB_Send(lua_State * L, bool bJoinServer)
{
	int iUserIndex = (int)luaL_checkinteger(L, 1);
	int iQueryNumber = (int)luaL_checkinteger(L, 2);
	const char * szRaw = luaL_checkstring(L, 3);
	int iTop = lua_gettop(L);

	if (iTop <= 3)
	{
		return LuaDB_DispatchPacket(bJoinServer, iUserIndex, iQueryNumber, std::string(szRaw));
	}

	int iArgIdx = 4;
	int iMaxArg = (iTop < 19) ? iTop : 19; // up to 16 arguments
	bool bInQuote = false;
	std::string sQuery;
	sQuery.reserve(strlen(szRaw) + 128);

	for (const char * p = szRaw; *p != '\0'; p++)
	{
		if (*p == '\'')
		{
			bInQuote = !bInQuote;
			sQuery.push_back(*p);
		}
		else if (*p == '?' && !bInQuote && iArgIdx <= iMaxArg)
		{
			if (!LuaDB_AppendSqlArg(L, iArgIdx++, sQuery))
			{
				sQuery += "NULL";
			}
		}
		else
		{
			sQuery.push_back(*p);
		}
	}

	return LuaDB_DispatchPacket(bJoinServer, iUserIndex, iQueryNumber, sQuery);
}

static bool LuaDB_Call(lua_State * L, bool bJoinServer)
{
	int iUserIndex = (int)luaL_checkinteger(L, 1);
	int iQueryNumber = (int)luaL_checkinteger(L, 2);
	const char * szProc = luaL_checkstring(L, 3);

	if (szProc[0] == '\0')
	{
		return false;
	}

	for (const char * p = szProc; *p != '\0'; p++)
	{
		if (!((*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_'))
		{
			g_Log.Add("[Lua][DB] Invalid procedure name: %s", szProc);
			return false;
		}
	}

	std::string sQuery = "EXEC dbo.";
	sQuery += szProc;

	int iTop = lua_gettop(L);
	int iMaxArg = (iTop < 19) ? iTop : 19; // up to 16 arguments

	for (int i = 4; i <= iMaxArg; i++)
	{
		sQuery += (i == 4) ? " " : ", ";

		if (!LuaDB_AppendSqlArg(L, i, sQuery))
		{
			g_Log.Add("[Lua][DB] Unsupported argument type for %s (arg %d)", szProc, i - 3);
			return false;
		}
	}

	return LuaDB_DispatchPacket(bJoinServer, iUserIndex, iQueryNumber, sQuery);
}

// S22 IGC.GameServer_R_dump.exe sub_1400C45C0: DB.QueryDS(playerIndex, queryNumber, query, ...)
static int LuaDB_QueryDS(lua_State * L)
{
	lua_pushboolean(L, LuaDB_Send(L, false) ? 1 : 0);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1400C4610: DB.QueryJS(playerIndex, queryNumber, query, ...)
static int LuaDB_QueryJS(lua_State * L)
{
	lua_pushboolean(L, LuaDB_Send(L, true) ? 1 : 0);
	return 1;
}

// DB.CallDS(playerIndex, queryNumber, procName, ...)
static int LuaDB_CallDS(lua_State * L)
{
	lua_pushboolean(L, LuaDB_Call(L, false) ? 1 : 0);
	return 1;
}

// DB.CallJS(playerIndex, queryNumber, procName, ...)
static int LuaDB_CallJS(lua_State * L)
{
	lua_pushboolean(L, LuaDB_Call(L, true) ? 1 : 0);
	return 1;
}

static const luaL_Reg LuaDBFuncs[] =
{
	{ "QueryDS",	LuaDB_QueryDS },
	{ "QueryJS",	LuaDB_QueryJS },
	{ "CallDS",		LuaDB_CallDS },
	{ "CallJS",		LuaDB_CallJS },
	{ NULL,			NULL },
};

static int LuaQueryRow_GetColumnName(lua_State * L)
{
	LUA_QUERY_RESULT_VALUE * lpValue = (LUA_QUERY_RESULT_VALUE *)lua_touserdata(L, 1);
	char szName[sizeof(lpValue->szColumnName) + 1] = { 0 };

	if (lpValue != NULL)
	{
		memcpy(szName, lpValue->szColumnName, sizeof(lpValue->szColumnName));
	}

	lua_pushstring(L, szName);
	return 1;
}

static int LuaQueryRow_GetValue(lua_State * L)
{
	LUA_QUERY_RESULT_VALUE * lpValue = (LUA_QUERY_RESULT_VALUE *)lua_touserdata(L, 1);
	char szValue[sizeof(lpValue->szValue) + 1] = { 0 };

	if (lpValue != NULL)
	{
		memcpy(szValue, lpValue->szValue, sizeof(lpValue->szValue));
	}

	lua_pushstring(L, szValue);
	return 1;
}


static const luaL_Reg LuaQueryRowMethods[] =
{
	{ "GetColumnName",	LuaQueryRow_GetColumnName },
	{ "GetValue",		LuaQueryRow_GetValue },
	{ NULL,				NULL },
};

static int LuaQueryRow_Index(lua_State * L)	// ColumnType + methods
{
	LUA_QUERY_RESULT_VALUE * lpValue = (LUA_QUERY_RESULT_VALUE *)lua_touserdata(L, 1);
	const char * szKey = lua_tostring(L, 2);

	if (lpValue != NULL && szKey != NULL && strcmp(szKey, "ColumnType") == 0)
	{
		lua_pushinteger(L, lpValue->btColumnType);
		return 1;
	}

	for (int i = 0; szKey != NULL && LuaQueryRowMethods[i].name != NULL; i++)
	{
		if (strcmp(LuaQueryRowMethods[i].name, szKey) == 0)
		{
			lua_pushcfunction(L, LuaQueryRowMethods[i].func);
			return 1;
		}
	}

	lua_pushnil(L);
	return 1;
}

static void LuaDB_RegisterRowType(lua_State * L, const char * szType)
{
	luaL_newmetatable(L, szType);
	lua_pushcfunction(L, LuaQueryRow_Index);
	lua_setfield(L, -2, "__index");
	lua_pop(L, 1);
}

// S22 IGC.GameServer_R_dump.exe sub_1403D0690 -> sub_1403D0870 (DataServer FD) / sub_14063FCF0 -> sub_14063FED0 (JoinServer FC): one call per column per row,
// an empty result calls once with oRow = nil, a failed query (btResult 0) calls nothing
void CLuaPlugin::DGQueryResult(BYTE* lpData, bool bJoinServer)
{
	#if(GAMESERVER_UPDATE>=2201)
	PMSG_ANS_LUA_QUERY* lpMsg = reinterpret_cast<PMSG_ANS_LUA_QUERY*>(lpData);
	int iSize = MAKE_NUMBERW(lpMsg->h.sizeH, lpMsg->h.sizeL);

	// Local validation: a declared short prefix must not read row flags or
	// dispatch the empty-result callback from bytes outside that packet.
	if (iSize < static_cast<int>(sizeof(*lpMsg)))
	{
		return;
	}

	const char* lpszFunction = bJoinServer ? "onJSDBQueryReceive" : "onDSDBQueryReceive";

	if (this->m_bLoaded == false || lpMsg->btResult == 0)
	{
		return;
	}

	if (lpMsg->btRowCount == 0 || lpMsg->btColumnCount == 0)
	{
		this->Call(lpszFunction, "iibiiiO", lpMsg->iUserIndex, lpMsg->iQueryNumber, lpMsg->btIsLastPacket != 0, 0, lpMsg->btColumnCount, lpMsg->btCurrentPacket, -1);
		return;
	}

	int iCount = lpMsg->btRowCount * lpMsg->btColumnCount;

	if (iSize < static_cast<int>(sizeof(*lpMsg)) + iCount * static_cast<int>(sizeof(LUA_QUERY_RESULT_VALUE)))
	{
		g_Log.AddC(TColor::Red, "[Lua] %s: short packet (%d rows, %d columns, %d bytes)", lpszFunction, lpMsg->btRowCount, lpMsg->btColumnCount, iSize);
		return;
	}

	LUA_QUERY_RESULT_VALUE* lpValues = reinterpret_cast<LUA_QUERY_RESULT_VALUE*>(lpData + sizeof(*lpMsg));

	for (int iRow = 0; iRow < lpMsg->btRowCount; iRow++)
	{
		for (int iColumn = 0; iColumn < lpMsg->btColumnCount; iColumn++)
		{
			this->Call(lpszFunction, "iibiiiR", lpMsg->iUserIndex, lpMsg->iQueryNumber, lpMsg->btIsLastPacket != 0, iRow, lpMsg->btColumnCount, lpMsg->btCurrentPacket, &lpValues[iRow * lpMsg->btColumnCount + iColumn], bJoinServer ? LUA_QUERY_ROW_JS : LUA_QUERY_ROW_DS);
		}
	}
	#endif
}

// ---------------------------------------------------------------- UI / Net (FA:31, FA:32)

// S22 IGC.GameServer_R_dump.exe sub_1400C50B0 (binding) / sub_140623390: UI.SendWindowUse(iPlayerIndex, iWindowId, iParam, iResult, szData), C2 FA:31
static int LuaUI_SendWindowUse(lua_State * L)
{
	int aIndex = (int)luaL_checkinteger(L, 1);
	size_t iLen = 0;
	const char * lpData = lua_isstring(L, 5) ? lua_tolstring(L, 5, &iLen) : NULL;

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return 0;
	}

	iLen = min(iLen, (size_t)LUA_PLUGIN_MAX_PAYLOAD);

	BYTE btBuffer[sizeof(PMSG_ANS_LUA_WINDOW_USE) + LUA_PLUGIN_MAX_PAYLOAD];
	PMSG_ANS_LUA_WINDOW_USE * lpMsg = (PMSG_ANS_LUA_WINDOW_USE *)btBuffer;
	int iSize = sizeof(PMSG_ANS_LUA_WINDOW_USE) + (int)iLen;

	PHeadSubSetW(btBuffer, 0xFA, 0x31, iSize);
	lpMsg->wWindowId = (WORD)luaL_checkinteger(L, 2);
	lpMsg->dwParam = (DWORD)luaL_optinteger(L, 3, 0);
	lpMsg->btResult = (BYTE)luaL_optinteger(L, 4, 0);
	lpMsg->dwDataLen = (DWORD)iLen;

	if (iLen > 0)
	{
		memcpy(btBuffer + sizeof(PMSG_ANS_LUA_WINDOW_USE), lpData, iLen);
	}

	IOCP.DataSend(aIndex, btBuffer, iSize);
	return 0;
}

static const luaL_Reg LuaUIFuncs[] =
{
	{ "SendWindowUse",	LuaUI_SendWindowUse },
	{ NULL,				NULL },
};

// S22 IGC.GameServer_R_dump.exe sub_1400C5200 (binding) / sub_140623820: Net.SendPacket(iPlayerIndex, iOpcode, szData), FA:32, C1 when it fits
static int LuaNet_SendPacket(lua_State * L)
{
	int aIndex = (int)luaL_checkinteger(L, 1);
	WORD wOpcode = (WORD)luaL_checkinteger(L, 2);
	size_t iLen = 0;
	const char * lpData = lua_isstring(L, 3) ? lua_tolstring(L, 3, &iLen) : NULL;

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return 0;
	}

	iLen = min(iLen, (size_t)LUA_PLUGIN_MAX_PAYLOAD);

	BYTE btBuffer[sizeof(PMSG_LUA_PACKET_W) + LUA_PLUGIN_MAX_PAYLOAD];
	int iSize = sizeof(PMSG_LUA_PACKET_B) + (int)iLen;

	if (iSize <= 0xFF)
	{
		PMSG_LUA_PACKET_B * lpMsg = (PMSG_LUA_PACKET_B *)btBuffer;
		PHeadSubSetB(btBuffer, 0xFA, 0x32, iSize);
		lpMsg->wOpcode = wOpcode;
		memcpy(btBuffer + sizeof(PMSG_LUA_PACKET_B), lpData, iLen);
	}
	else
	{
		PMSG_LUA_PACKET_W * lpMsg = (PMSG_LUA_PACKET_W *)btBuffer;
		iSize = sizeof(PMSG_LUA_PACKET_W) + (int)iLen;
		PHeadSubSetW(btBuffer, 0xFA, 0x32, iSize);
		lpMsg->wOpcode = wOpcode;
		memcpy(btBuffer + sizeof(PMSG_LUA_PACKET_W), lpData, iLen);
	}

	IOCP.DataSend(aIndex, btBuffer, iSize);
	return 0;
}

static const luaL_Reg LuaNetFuncs[] =
{
	{ "SendPacket",	LuaNet_SendPacket },
	{ NULL,			NULL },
};

static bool LuaPlugin_CheckUser(int aIndex)
{
	return ObjectMaxRange(aIndex) && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].Connected == PLAYER_PLAYING;
}

// C1 FA:31: onLuaWindowOpen(oPlayer, windowId, iParam) decides, answer C1 FA:31 (dump 140622D50 / 140622FE0)
void CLuaPlugin::CGWindowOpen(BYTE * aRecv, int aIndex)
{
	PMSG_REQ_LUA_WINDOW_OPEN * lpMsg = (PMSG_REQ_LUA_WINDOW_OPEN *)aRecv;

	if (LuaPlugin_CheckUser(aIndex) == false || lpMsg->h.size < sizeof(PMSG_REQ_LUA_WINDOW_OPEN))
	{
		return;
	}

	int iResult = this->m_bLoaded ? this->Call("onLuaWindowOpen", "oii", aIndex, lpMsg->wWindowId, (int)lpMsg->dwParam) : 1;

	PMSG_ANS_LUA_WINDOW_OPEN pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x31, sizeof(pMsg));
	pMsg.wWindowId = lpMsg->wWindowId;
	pMsg.dwParam = lpMsg->dwParam;
	pMsg.btResult = (BYTE)iResult;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// S22 client sub_10D6B750 -> GS sub_140623050:15-byte request header.
// The old heuristic accepted raw data and could mistake its first DWORD for
// an optional length. Read the actual transmitted length and own its bytes.
void CLuaPlugin::CGWindowUse(BYTE* lpData, int iUserIndex)
{
	#if(GAMESERVER_UPDATE>=2201)
	PMSG_REQ_LUA_WINDOW_USE* lpMsg = reinterpret_cast<PMSG_REQ_LUA_WINDOW_USE*>(lpData);
	int iSize = MAKE_NUMBERW(lpMsg->h.sizeH, lpMsg->h.sizeL);

	if (this->m_bLoaded == false || LuaPlugin_CheckUser(iUserIndex) == false || iSize < static_cast<int>(sizeof(*lpMsg)))
	{
		return;
	}

	DWORD dwAvailable = static_cast<DWORD>(iSize - sizeof(*lpMsg));

	if (lpMsg->dwDataLen > dwAvailable || lpMsg->dwDataLen > LUA_PLUGIN_MAX_PAYLOAD)
	{
		return;
	}

	this->CallAsync("onLuaWindowUse", "oiid", iUserIndex, lpMsg->wWindowId, static_cast<int>(lpMsg->dwParam), lpData + sizeof(*lpMsg), static_cast<int>(lpMsg->dwDataLen));
	#endif
}

// C1 / C2 FA:32: onLuaPacket(oPlayer, opcode, data) (dump 140623500)
// S22 IGC.GameServer_R_dump.exe sub_140623500: select the actual C1/C2
// prefix, validate it before the opcode, then own the payload in an async job.
void CLuaPlugin::CGLuaPacket(BYTE* lpData, int iUserIndex)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (this->m_bLoaded == false || LuaPlugin_CheckUser(iUserIndex) == false)
	{
		return;
	}

	bool bShort = lpData[0] == 0xC1;
	int iHeader = bShort ? sizeof(PMSG_LUA_PACKET_B) : sizeof(PMSG_LUA_PACKET_W);
	int iSize = bShort ? lpData[1] : MAKE_NUMBERW(lpData[1], lpData[2]);

	if ((bShort == false && lpData[0] != 0xC2) || iSize < iHeader || iSize - iHeader > LUA_PLUGIN_MAX_PAYLOAD)
	{
		return;
	}

	WORD wOpcode = 0;

	memcpy(&wOpcode, lpData + iHeader - sizeof(wOpcode), sizeof(wOpcode));
	this->CallAsync("onLuaPacket", "oid", iUserIndex, wOpcode, lpData + iHeader, iSize - iHeader);
	#endif
}

// ---------------------------------------------------------------- LoadScript

// dump 1400CB2C0: LoadScript(path) runs 1400C5DA0 (the Lua state script loader) with the Data path, no return value. No file
// (fopen_s "r") logs in red and shows the MsgBox; else luaL_loadfilex "bt" + lua_pcall(0, LUA_MULTRET) and, when either fails,
// lua_error rethrows the error message to the caller (the script that called LoadScript, up to the protected load of Main.lua);
// the results of the chunk are dropped. The Lua library is C (longjmp): no C++ object is alive at lua_error
static int LuaPlugin_LoadScript(lua_State * L)	// LoadScript("Plugins\\LuaAPI\\...") relative to the Data folder
{
	char szPath[MAX_PATH];

	{
		std::string szFile = std::string("\\") + luaL_checkstring(L, 1);
		strncpy_s(szPath, g_ConfigRead.GetPath((LPSTR)szFile.c_str()), _TRUNCATE);
	}

	FILE * fp = NULL;

	if (fopen_s(&fp, szPath, "r") != 0 || fp == NULL)
	{
		g_Log.AddC(TColor::Red, "[Lua] File does not exist: %s", szPath);
		g_Log.MsgBox("[Lua] File does not exist: %s", szPath);
		return 0;
	}

	fclose(fp);

	int iTop = lua_gettop(L);

	if (luaL_loadfilex(L, szPath, "bt") != LUA_OK || lua_pcall(L, 0, LUA_MULTRET, 0) != LUA_OK)
	{
		return lua_error(L);
	}

	lua_settop(L, iTop);
	return 0;
}

// dump 1400CB340 -> 1400C5F20: the file is read ("rb") into a vector, decrypted by MuCrypto (1400C607F / 1400C6092, see
// MuCrypto.h) and run as a chunk; a missing file logs in red and shows the MsgBox (1400C654D / 1400C656D), a script error logs
// "[Lua] Script %s Error: %s" in red with the path and shows the MsgBox (1400C6346 / 1400C6380). No return value
static int LuaPlugin_LoadEncryptedScript(lua_State * L)
{
	std::string szFile = std::string("\\") + luaL_checkstring(L, 1);
	std::string szPath = g_ConfigRead.GetPath((LPSTR)szFile.c_str());
	FILE * fp = NULL;

	if (fopen_s(&fp, szPath.c_str(), "rb") != 0 || fp == NULL)
	{
		g_Log.AddC(TColor::Red, "[Lua] File does not exist: %s", szPath.c_str());
		g_Log.MsgBox("[Lua] File does not exist: %s", szPath.c_str());
		return 0;
	}

	fseek(fp, 0, SEEK_END);

	long lSize = ftell(fp);

	rewind(fp);

	std::vector<BYTE> vtData((lSize > 0) ? lSize : 0);

	vtData.resize(fread(vtData.data(), 1, vtData.size(), fp));
	fclose(fp);

	MuCrypto Crypto;

	Crypto.ModulusDecrypt(vtData);

	if (luaL_loadbuffer(L, (const char *)vtData.data(), vtData.size(), szPath.c_str()) != LUA_OK || lua_pcall(L, 0, LUA_MULTRET, 0) != LUA_OK)
	{
		const char * szError = lua_tostring(L, -1);

		g_Log.AddC(TColor::Red, "[Lua] Script %s Error: %s", szPath.c_str(), (szError != NULL) ? szError : "");
		g_Log.MsgBox("[Lua] Script %s Error: %s", szPath.c_str(), (szError != NULL) ? szError : "");
		lua_pop(L, 1);
	}

	return 0;
}

// ---------------------------------------------------------------- Helpers (GlobalFunctions.lua "Helpers Namespace")
// The same functions as Defines\Helpers.lua in C, registered before Main.lua (added while the port linked Lua 5.2;
// with Lua 5.4.8 Helpers.lua loads and its definitions replace these)

static int LuaHelpers_RGB(lua_State * L)
{
	lua_pushinteger(L, RGB(LuaApi_ToInt(L, 1) & 0xFF, LuaApi_ToInt(L, 2) & 0xFF, LuaApi_ToInt(L, 3) & 0xFF));
	return 1;
}

static int LuaHelpers_MakeItemId(lua_State * L)
{
	lua_pushinteger(L, LuaApi_ToInt(L, 1) * 512 + LuaApi_ToInt(L, 2));
	return 1;
}

static int LuaHelpers_GetItemType(lua_State * L)
{
	lua_pushinteger(L, LuaApi_ToInt(L, 1) / 512);
	return 1;
}

static int LuaHelpers_GetItemIndex(lua_State * L)
{
	lua_pushinteger(L, LuaApi_ToInt(L, 1) % 512);
	return 1;
}

static int LuaHelpers_TextLen(lua_State * L)	// characters, not bytes (UTF-8 continuation bytes are not counted)
{
	size_t iLen = 0;
	const char * szText = luaL_tolstring(L, 1, &iLen);
	int iCount = 0;

	for (size_t i = 0; i < iLen; i++)
	{
		BYTE b = (BYTE)szText[i];

		if (b < 128 || b > 191)
		{
			iCount++;
		}
	}

	lua_pushinteger(L, iCount);
	return 1;
}

static const luaL_Reg LuaHelpersFuncs[] =
{
	{ "RGB",			LuaHelpers_RGB },
	{ "MakeItemId",		LuaHelpers_MakeItemId },
	{ "GetItemType",	LuaHelpers_GetItemType },
	{ "GetItemIndex",	LuaHelpers_GetItemIndex },
	{ "TextLen",		LuaHelpers_TextLen },
	{ NULL,				NULL },
};

// ---------------------------------------------------------------- CLuaPlugin

CLuaPlugin::CLuaPlugin() : m_Lua(true)
{
	this->m_bLoaded = false;
	memset(&g_LuaTimerPerf, 0, sizeof(g_LuaTimerPerf));
}

// Local teardown of native LuaManager14034DAF0: executor precedes state.
CLuaPlugin::~CLuaPlugin()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->Shutdown();
	#endif
}

static void LuaPlugin_RegisterTable(lua_State * L, const char * szName, const luaL_Reg * lpFuncs)
{
	lua_newtable(L);
	luaL_setfuncs(L, lpFuncs, 0);
	lua_setglobal(L, szName);
}

// Local reload integration for native LuaManager context initialization.
// Stop asynchronous consumers before destroying refs/state; sync callers use
// a stable SDK owner lock across that transition, never a deleted VM mutex.
void CLuaPlugin::Load()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->Shutdown();
	std::unique_lock<std::recursive_mutex> Lock(this->m_StateLock);

	this->ClearTimers();
	this->m_Lua.Reinitialize();
	this->m_MissingFunctions.clear();
	lua_State* lpLua = this->m_Lua.GetLua();

	if (lpLua == NULL)
	{
		return;
	}

	this->m_Lua.Lock();
	LuaPlugin_RegisterTable(lpLua, "Timer", LuaTimerFuncs);
	LuaPlugin_RegisterTable(lpLua, "Scheduler", LuaSchedulerFuncs);
	LuaPlugin_RegisterTable(lpLua, "EventMonsterTracker", LuaTrackerFuncs);
	LuaPlugin_RegisterTable(lpLua, "DB", LuaDBFuncs);
	LuaPlugin_RegisterTable(lpLua, "UI", LuaUIFuncs);
	LuaPlugin_RegisterTable(lpLua, "Net", LuaNetFuncs);
	LuaPlugin_RegisterTable(lpLua, "Helpers", LuaHelpersFuncs);
	LuaDB_RegisterRowType(lpLua, LUA_QUERY_ROW_DS);
	LuaDB_RegisterRowType(lpLua, LUA_QUERY_ROW_JS);
	lua_register(lpLua, "LoadScript", LuaPlugin_LoadScript);
	lua_register(lpLua, "LoadEncryptedScript", LuaPlugin_LoadEncryptedScript);

	bool bLoaded = this->LoadScript(LUA_PLUGIN_MAIN_FILE);

	this->m_Lua.Unlock();

	if (bLoaded)
	{
		this->m_Executor.Start();
		this->m_bLoaded = true;
	}

	g_Log.Add("[LuaAPI] %s %s", LUA_PLUGIN_MAIN_FILE, bLoaded ? "loaded" : "failed to load");
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_14034ED30/34DAF0: complete active
// work and packet sends before IOCP/gObj or the Lua context is destroyed.
void CLuaPlugin::Shutdown()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->m_bLoaded = false;
	this->m_Executor.Stop();
	std::lock_guard<std::recursive_mutex> Lock(this->m_StateLock);
	#endif
}

// Main.lua (the dump loads it in its virtualized LuaManager code): the checks of 1400C5DA0, the script run protected so a script
// error (also one rethrown by LoadScript) is logged
bool CLuaPlugin::LoadScript(const char * szFile)
{
	lua_State * L = this->m_Lua.GetLua();
	std::string szPath = g_ConfigRead.GetPath((LPSTR)szFile);

	if (L == NULL)	// dump 1400C5DC1 / 1400C5DDD: state flag +0x38 not set
	{
		g_Log.AddC(TColor::Red, "[Lua] State not initialized");
		return false;
	}

	FILE * fp = NULL;

	if (fopen_s(&fp, szPath.c_str(), "r") != 0 || fp == NULL)	// dump 1400C5E02 / 1400C5ED2 / 1400C5EF2
	{
		g_Log.AddC(TColor::Red, "[Lua] File does not exist: %s", szPath.c_str());
		g_Log.MsgBox("[Lua] File does not exist: %s", szPath.c_str());
		return false;
	}

	fclose(fp);

	if (luaL_loadfilex(L, szPath.c_str(), "bt") != LUA_OK || lua_pcall(L, 0, 0, 0) != LUA_OK)
	{
		g_Log.AddC(TColor::Red, "[Lua] Script %s Error: %s", szPath.c_str(), lua_tostring(L, -1));
		lua_pop(L, 1);
		return false;
	}

	return true;
}

// Local callback-mode table from the supplied S22 Callbacks.lua/DB/UI
// contracts, matched to native LuaManager14034F6E0 versus1406242E0.
// Timers use native14034EAE0. No return-valued game decision is queued.
bool CLuaPlugin::IsAsyncFunction(const char* lpszFunction)
{
	#if(GAMESERVER_UPDATE>=2201)
	const char* Functions[] =
	{
		"onBloodCastleEnter",
		"onChaosCastleEnter",
		"onCharacterJoinMap",
		"onCharacterSelectEnter",
		"onCloseWarehouse",
		"onDSDBQueryReceive",
		"onDevilSquareEnter",
		"onDisconnectAllPlayers",
		"onDisconnectAllPlayersWithReconnect",
		"onEventInventoryInsertItem",
		"onEventInventoryMoveItem",
		"onEventItemGet",
		"onGameServerStart",
		"onInventoryInsertItem",
		"onInventoryMoveItem",
		"onItemEquip",
		"onItemGet",
		"onItemRepair",
		"onItemUnEquip",
		"onJSDBQueryReceive",
		"onLogOutAllPlayers",
		"onLuaPacket",
		"onLuaWindowUse",
		"onMapTeleport",
		"onMonsterDie",
		"onMonsterKill",
		"onMonsterRespawn",
		"onMonsterSpawn",
		"onMoveMap",
		"onMuunInventoryInsertItem",
		"onMuunInventoryMoveItem",
		"onMuunItemGet",
		"onOpenWarehouse",
		"onPlayerConnect",
		"onPlayerDie",
		"onPlayerDisconnect",
		"onPlayerKill",
		"onPlayerLevelUp",
		"onPlayerLogin",
		"onPlayerMasterLevelUp",
		"onPlayerRespawn",
		"onShopSellEventItem",
		"onTeleport",
		"onTeleportMagicUse",
		"onTimerProcessDayChange",
		"onTimerProcessHour",
		"onTimerProcessMinute",
		"onTimerProcessSecond",
	};

	for (const char* lpszAsync : Functions)
	{
		if (strcmp(lpszFunction, lpszAsync) == 0)
		{
			return true;
		}
	}
	#endif
	return false;
}

// Local SDK snapshot for S22 IGC.GameServer_R_dump.exe sub_14034F6E0 owning lambdas.
// Shield integers follow sub_140398920 / sub_1401D6CD0; strings, payloads and query columns own their buffers.
std::vector<LUA_PLUGIN_ARGUMENT> CLuaPlugin::CaptureArguments(const char* lpszSignature, va_list lpArguments, bool bAsync)
{
	std::vector<LUA_PLUGIN_ARGUMENT> Arguments;

	for (const char* lpType = lpszSignature; *lpType != 0; lpType++)
	{
		LUA_PLUGIN_ARGUMENT Argument{};

		Argument.Type = *lpType;

		switch (*lpType)
		{
			case 'o':
			case 'O':
			case 'i':
			case 'b':
			{
				Argument.iValue = va_arg(lpArguments, int);
				break;
			}

			case 'l':
			{
				Argument.i64Value = va_arg(lpArguments, INT64);
				break;
			}

			case 's':
			{
				const char* lpszValue = va_arg(lpArguments, const char*);

				Argument.Text = lpszValue != NULL ? lpszValue : "";
				break;
			}

			case 'I':
			{
				CItem* lpItem = va_arg(lpArguments, CItem*);

				if (bAsync && lpItem != NULL)
				{
					Argument.Item = std::make_shared<CItem>(*lpItem);
				}
				else
				{
					Argument.lpValue = lpItem;
				}

				break;
			}

			case 'W':
			case 'L':
			case 'N':
			{
				Argument.lpValue = va_arg(lpArguments, void*);
				break;
			}

			case 'd':
			{
				const BYTE* lpData = va_arg(lpArguments, const BYTE*);
				int iLength = va_arg(lpArguments, int);

				if (iLength > 0)
				{
					Argument.Data.assign(lpData, lpData + iLength);
				}

				break;
			}

			case 'R':
			{
				const LUA_QUERY_RESULT_VALUE* lpValue = va_arg(lpArguments, const LUA_QUERY_RESULT_VALUE*);
				const char* lpszType = va_arg(lpArguments, const char*);

				Argument.Text = lpszType;
				Argument.Data.assign(reinterpret_cast<const BYTE*>(lpValue), reinterpret_cast<const BYTE*>(lpValue) + sizeof(*lpValue));
				break;
			}
		}

		Arguments.push_back(std::move(Argument));
	}

	return Arguments;
}

// Local typed dispatch for S22 IGC.GameServer_R_dump.exe sub_1406242E0 (sync) and sub_14034F400 (queued).
// callback bodies. Keep one VM, restore its stack, and send after ALL owning
// locks have been released. Nested calls retain the outer thread-local batch.
int CLuaPlugin::DispatchArguments(const char* lpszFunction, const std::vector<LUA_PLUGIN_ARGUMENT>& Arguments)
{
	std::unique_lock<std::recursive_mutex> Lock(this->m_StateLock);

	if (this->m_bLoaded == false)
	{
		return 0;
	}

	this->m_Lua.Lock();
	bool bOuter = this->m_Executor.BeginBatch();
	lua_State* lpLua = this->m_Lua.GetLua();
	int iTop = lua_gettop(lpLua);
	int iResult = 0;

	try
	{
		lua_getglobal(lpLua, lpszFunction);

		if (lua_isfunction(lpLua, -1) == 0)
		{
			if (this->m_MissingFunctions.insert(lpszFunction).second)
			{
				g_Log.AddC(TColor::Red, "[Lua] Function '%s' not found", lpszFunction);
			}
		}
		else
		{
			for (const LUA_PLUGIN_ARGUMENT& Argument : Arguments)
			{
				switch (Argument.Type)
				{
					case 'o':
					{
						LuaApi_PushObject(lpLua, Argument.iValue);
						break;
					}

					case 'O':
					{
						if (Argument.iValue >= 0)
						{
							LuaApi_PushObject(lpLua, Argument.iValue);
						}
						else
						{
							lua_pushnil(lpLua);
						}

						break;
					}

					case 'i':
					{
						lua_pushinteger(lpLua, Argument.iValue);
						break;
					}

					case 'l':
					{
						lua_pushinteger(lpLua, Argument.i64Value);
						break;
					}

					case 'b':
					{
						lua_pushboolean(lpLua, Argument.iValue);
						break;
					}

					case 's':
					{
						lua_pushstring(lpLua, Argument.Text.c_str());
						break;
					}

					case 'I':
					{
						if (Argument.Item != NULL)
						{
							LuaApi_PushItemCopy(lpLua, Argument.Item.get());
						}
						else
						{
							LuaApi_PushItem(lpLua, static_cast<CItem*>(Argument.lpValue));
						}

						break;
					}

					case 'W':
					{
						LuaApi_PushWarpData(lpLua, Argument.lpValue);
						break;
					}

					case 'L':
					{
						LuaApi_PushCashShopItemList(lpLua, Argument.lpValue);
						break;
					}

					case 'N':
					{
						LuaApi_PushCashShopItemInfo(lpLua, Argument.lpValue);
						break;
					}

					case 'd':
					{
						lua_pushlstring(lpLua, Argument.Data.empty() ? "" : reinterpret_cast<const char*>(Argument.Data.data()), Argument.Data.size());
						break;
					}

					case 'R':
					{
						LuaApi_PushUserData(lpLua, Argument.Text.c_str(), Argument.Data.data(), Argument.Data.size());
						break;
					}

					default:
					{
						lua_pushnil(lpLua);
						break;
					}
				}
			}

			if (lua_pcall(lpLua, static_cast<int>(Arguments.size()), 1, 0) != LUA_OK)
			{
				const char* lpszError = lua_tostring(lpLua, -1);

				g_Log.AddC(TColor::Red, "[Lua] Error calling '%s': %s", lpszFunction, lpszError != NULL ? lpszError : "unknown");
			}
			else if (lua_isboolean(lpLua, -1))
			{
				iResult = lua_toboolean(lpLua, -1);
			}
			else if (lua_isnumber(lpLua, -1))
			{
				iResult = static_cast<int>(lua_tointeger(lpLua, -1));
			}
		}
	}
	catch (...)
	{
		lua_settop(lpLua, iTop);
		this->m_Lua.Unlock();
		Lock.unlock();
		this->m_Executor.EndBatch(bOuter);
		throw;
	}

	lua_settop(lpLua, iTop);
	this->m_Lua.Unlock();
	Lock.unlock();
	this->m_Executor.EndBatch(bOuter);
	return iResult;
}

// Local dispatch integration for S22 IGC.GameServer_R_dump.exe sub_14034F6E0 (async) and sub_1406242E0 (sync).
// Existing game hooks keep their local signatures and return contracts.
int CLuaPlugin::Call(const char* lpszFunction, const char* lpszSignature, ...)
{
	if (this->m_bLoaded == false)
	{
		return 0;
	}

	bool bAsync = CLuaPlugin::IsAsyncFunction(lpszFunction);
	va_list lpArguments;

	va_start(lpArguments, lpszSignature);
	std::vector<LUA_PLUGIN_ARGUMENT> Arguments = CLuaPlugin::CaptureArguments(lpszSignature, lpArguments, bAsync);
	va_end(lpArguments);

	if (bAsync)
	{
		std::string Function = lpszFunction;

		this->m_Executor.Submit([this, Function, Arguments]()
		{
			this->DispatchArguments(Function.c_str(), Arguments);
		});
		return 0;
	}

	return this->DispatchArguments(lpszFunction, Arguments);
}

// S22 IGC.GameServer_R_dump.exe sub_14034F6E0 owning callable queue.
// The receiver's bytes/strings/columns are copied before returning to IOCP.
void CLuaPlugin::CallAsync(const char* lpszFunction, const char* lpszSignature, ...)
{
	if (this->m_bLoaded == false)
	{
		return;
	}

	va_list lpArguments;

	va_start(lpArguments, lpszSignature);
	std::vector<LUA_PLUGIN_ARGUMENT> Arguments = CLuaPlugin::CaptureArguments(lpszSignature, lpArguments, true);
	va_end(lpArguments);
	std::string Function = lpszFunction;

	this->m_Executor.Submit([this, Function, Arguments]()
	{
		this->DispatchArguments(Function.c_str(), Arguments);
	});
}

// S22 IGC.GameServer_R_dump.exe sub_1405E2EF0: the queued repair callback
// resolves inventory[position] from the player at dispatch, rather than keeping
// a caller's CItem pointer. Reuse the same inventory owner and checked slot.
void CLuaPlugin::QueueItemRepair(int iUserIndex, CItem* lpItem)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (this->m_bLoaded == false || ObjectMaxRange(iUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[iUserIndex];

	if (lpObj->Type != OBJ_USER || lpObj->pInventory == NULL || lpItem == NULL)
	{
		return;
	}

	ULONG_PTR ulOffset = reinterpret_cast<ULONG_PTR>(lpItem) - reinterpret_cast<ULONG_PTR>(lpObj->pInventory);

	if (ulOffset % sizeof(CItem) != 0 || ulOffset / sizeof(CItem) >= INVENTORY_SIZE)
	{
		return;
	}

	int iPosition = static_cast<int>(ulOffset / sizeof(CItem));

	this->m_Executor.Submit([this, iUserIndex, iPosition]()
	{
		if (ObjectMaxRange(iUserIndex) == false)
		{
			return;
		}

		LPOBJ lpOwner = &gObj[iUserIndex];

		if (lpOwner->Type == OBJ_USER && lpOwner->pInventory != NULL)
		{
			std::vector<LUA_PLUGIN_ARGUMENT> Arguments(2);

			Arguments[0].Type = 'o';
			Arguments[0].iValue = iUserIndex;
			Arguments[1].Type = 'I';
			Arguments[1].lpValue = &lpOwner->pInventory[iPosition];
			this->DispatchArguments("onItemRepair", Arguments);
		}
	});
	#endif
}

// Local synchronization for native LuaTimerManager1400B8FC0/0B8A70.
// Timer callbacks share context0 with queued hooks; defer sends until unlock.
void CLuaPlugin::TimerProc()
{
	#if(GAMESERVER_UPDATE>=2201)
	std::unique_lock<std::recursive_mutex> Lock(this->m_StateLock);

	if (this->m_bLoaded == false)
	{
		return;
	}

	this->m_Lua.Lock();
	bool bOuter = this->m_Executor.BeginBatch();

	try
	{
		LuaTimer_Process(this->m_Lua.GetLua());
	}
	catch (...)
	{
		this->m_Lua.Unlock();
		Lock.unlock();
		this->m_Executor.EndBatch(bOuter);
		throw;
	}

	this->m_Lua.Unlock();
	Lock.unlock();
	this->m_Executor.EndBatch(bOuter);
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_14034F920: the minute TimerMonitor log (stats 1400BBA80: Unlimited = timers without alive time)
void CLuaPlugin::LogTimerMonitor()
{
	#if(GAMESERVER_UPDATE>=2201)
	std::lock_guard<std::recursive_mutex> Lock(this->m_StateLock);
	LUA_TIMER_STATS Stats;

	this->m_Lua.Lock();
	LuaTimer_GetStatsInfo(Stats);
	this->m_Lua.Unlock();

	if (Stats.iTotal <= 0)
	{
		return;
	}

	g_Log.Add("[TimerMonitor] Total: %d timers, Active: %d, Repeating: %d, Unlimited: %d", Stats.iTotal, Stats.iActive, Stats.iRepeating, Stats.iUnlimited);

	if (Stats.iTotal > 1000)
	{
		g_Log.AddC(TColor::Yellow, "[TimerMonitor] High timer count: %d (consider cleanup)", Stats.iTotal);
	}
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_1400BB980: every timer and name dropped, logged. No native caller in the dump (the script reload
// of the virtualized LuaManager menu); kept for that reload
void CLuaPlugin::ClearTimers()
{
	#if(GAMESERVER_UPDATE>=2201)
	std::lock_guard<std::recursive_mutex> Lock(this->m_StateLock);
	lua_State * L = this->m_Lua.GetLua();

	this->m_Lua.Lock();

	int iCount = (int)g_LuaTimers.size();

	for (std::map<int, LUA_TIMER>::iterator it = g_LuaTimers.begin(); it != g_LuaTimers.end();)
	{
		it = LuaTimer_Erase(L, it);
	}

	g_LuaTimerNames.clear();

	this->m_Lua.Unlock();

	g_Log.Add("[LuaTimerManager] Cleared %d timers", iCount);
	#endif
}

// dump sub_14034EAE0: 0 second (WM_SECOND_MSG_PROCESS), 1 minute (+ TimerMonitor log), 2 hour, 3 day change
void CLuaPlugin::TimerProcess(int iType)
{
	static const char * szFunc[] = { "onTimerProcessSecond", "onTimerProcessMinute", "onTimerProcessHour", "onTimerProcessDayChange" };

	if (this->m_bLoaded == false || iType < 0 || iType > 3)
	{
		return;
	}

	if (iType == 1)
	{
		this->LogTimerMonitor();
	}

	this->Call(szFunc[iType], "");
}

// ---------------------------------------------------------------- game callbacks

static bool LuaPlugin_IsUser(int aIndex)
{
	return g_LuaPlugin.IsLoaded() && ObjectMaxRange(aIndex) && gObj[aIndex].Type == OBJ_USER;
}

void LuaPlugin_OnCharacterSelectEnter(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onCharacterSelectEnter", "o", aIndex); }
void LuaPlugin_OnPlayerConnect(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerConnect", "o", aIndex); }
void LuaPlugin_OnPlayerLogin(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerLogin", "o", aIndex); }

void LuaPlugin_OnPlayerDisconnect(int aIndex)
{
	if (LuaPlugin_IsUser(aIndex))
	{
		g_LuaPlugin.Call("onPlayerDisconnect", "o", aIndex);
	}

	LuaApi_ClearActionTicks(aIndex);
}

void LuaPlugin_OnGameServerStart() { g_LuaPlugin.Call("onGameServerStart", ""); }
void LuaPlugin_OnDisconnectAllPlayers() { g_LuaPlugin.Call("onDisconnectAllPlayers", ""); }
void LuaPlugin_OnLogOutAllPlayers() { g_LuaPlugin.Call("onLogOutAllPlayers", ""); }

void LuaPlugin_OnOpenWarehouse(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onOpenWarehouse", "o", aIndex); }
void LuaPlugin_OnCloseWarehouse(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onCloseWarehouse", "o", aIndex); }

int LuaPlugin_OnTradeRequestSend(int aIndex, int aTargetIndex) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onTradeRequestSend", "oO", aIndex, aTargetIndex) : 0; }
int LuaPlugin_OnTradeResponseReceive(int aIndex, int aTargetIndex, bool bResponse) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onTradeResponseReceive", "oOb", aIndex, aTargetIndex, (int)bResponse) : 0; }
int LuaPlugin_OnTradeAccept(int aIndex, int aTargetIndex) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onTradeAccept", "oO", aIndex, aTargetIndex) : 0; }
int LuaPlugin_OnTradeCancel(int aIndex, int aTargetIndex) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onTradeCancel", "oO", aIndex, aTargetIndex) : 0; }

void LuaPlugin_OnBloodCastleEnter(int aIndex, int iEventLevel) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onBloodCastleEnter", "oi", aIndex, iEventLevel); }
void LuaPlugin_OnChaosCastleEnter(int aIndex, int iEventLevel) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onChaosCastleEnter", "oi", aIndex, iEventLevel); }
void LuaPlugin_OnDevilSquareEnter(int aIndex, int iEventLevel) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onDevilSquareEnter", "oi", aIndex, iEventLevel); }

void LuaPlugin_OnPlayerLevelUp(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerLevelUp", "o", aIndex); }
void LuaPlugin_OnPlayerMasterLevelUp(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerMasterLevelUp", "o", aIndex); }
int LuaPlugin_OnUseCommand(int aIndex, const char * szCmd) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onUseCommand", "os", aIndex, szCmd) : 0; }
void LuaPlugin_OnPlayerReset(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerReset", "o", aIndex); }

int LuaPlugin_OnNpcTalk(int aIndex, int aNpcIndex) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onNpcTalk", "oO", aIndex, aNpcIndex) : 0; }
int LuaPlugin_OnCloseWindow(int aIndex) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCloseWindow", "o", aIndex) : 0; }

// onItemUse(iResult, oPlayer, oItem, iItemSourcePos, iItemTargetPos): iResult is the result variable of the dump (0)
int LuaPlugin_OnItemUse(int aIndex, CItem * lpItem, int iSourcePos, int iTargetPos) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onItemUse", "ioIii", 0, aIndex, lpItem, iSourcePos, iTargetPos) : 0; }

void LuaPlugin_OnInventoryMoveItem(int aIndex, int iSourcePos, int iTargetPos, int iResult) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onInventoryMoveItem", "oiii", aIndex, iSourcePos, iTargetPos, iResult); }
void LuaPlugin_OnEventInventoryMoveItem(int aIndex, int iSourcePos, int iTargetPos, int iResult) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onEventInventoryMoveItem", "oiii", aIndex, iSourcePos, iTargetPos, iResult); }
void LuaPlugin_OnMuunInventoryMoveItem(int aIndex, int iSourcePos, int iTargetPos, int iResult) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMuunInventoryMoveItem", "oiii", aIndex, iSourcePos, iTargetPos, iResult); }

void LuaPlugin_OnItemGet(int aIndex, int iItemPos, int iType, int iLevel, int iDur, int iElement) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onItemGet", "oiiiii", aIndex, iItemPos, iType, iLevel, iDur, iElement); }
void LuaPlugin_OnEventItemGet(int aIndex, int iItemPos, int iType, int iLevel, int iDur, int iElement) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onEventItemGet", "oiiiii", aIndex, iItemPos, iType, iLevel, iDur, iElement); }
void LuaPlugin_OnMuunItemGet(int aIndex, int iItemPos, int iType, int iLevel, int iDur, int iElement) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMuunItemGet", "oiiiii", aIndex, iItemPos, iType, iLevel, iDur, iElement); }

void LuaPlugin_OnInventoryInsertItem(int aIndex, int iItemPos, int iType) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onInventoryInsertItem", "oii", aIndex, iItemPos, iType); }
void LuaPlugin_OnMuunInventoryInsertItem(int aIndex, int iItemPos, int iType) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMuunInventoryInsertItem", "oii", aIndex, iItemPos, iType); }
void LuaPlugin_OnEventInventoryInsertItem(int aIndex, int iItemPos, int iType) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onEventInventoryInsertItem", "oii", aIndex, iItemPos, iType); }

void LuaPlugin_OnItemEquip(int aIndex, int iSourcePos, int iTargetPos, int iResult) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onItemEquip", "oiii", aIndex, iSourcePos, iTargetPos, iResult); }
void LuaPlugin_OnItemUnEquip(int aIndex, int iSourcePos, int iTargetPos, int iResult) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onItemUnEquip", "oiii", aIndex, iSourcePos, iTargetPos, iResult); }
// Local game-hook adapter for native repair capture sub_1405E2EF0.
void LuaPlugin_OnItemRepair(int iUserIndex, CItem* lpItem)
{
	#if(GAMESERVER_UPDATE>=2201)
	g_LuaPlugin.QueueItemRepair(iUserIndex, lpItem);
	#endif
}

void LuaPlugin_OnCharacterJoinMap(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onCharacterJoinMap", "o", aIndex); }
void LuaPlugin_OnMoveMap(int aIndex, int iMapNumber, int iX, int iY, int iGateNumber) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMoveMap", "oiiii", aIndex, iMapNumber, iX, iY, iGateNumber); }
void LuaPlugin_OnMapTeleport(int aIndex, int iGateNumber) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMapTeleport", "oi", aIndex, iGateNumber); }
void LuaPlugin_OnTeleport(int aIndex, int iMapNumber, int iX, int iY) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onTeleport", "oiii", aIndex, iMapNumber, iX, iY); }
void LuaPlugin_OnTeleportMagicUse(int aIndex, int iX, int iY) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onTeleportMagicUse", "oii", aIndex, iX, iY); }

// oWarp: the MoveReq.xml entry asked for, nil for an index the file does not carry
int LuaPlugin_OnMapMoveRequest(int aIndex, int iMoveIndex)
{
	return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onMapMoveRequest", "oW", aIndex, (void *)gMoveCommand.GetMoveCommandData(iMoveIndex)) : 0;
}

void LuaPlugin_OnPlayerKill(int aIndex, int aTargetIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerKill", "oO", aIndex, aTargetIndex); }
void LuaPlugin_OnPlayerDie(int aIndex, int aKillerIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerDie", "oO", aIndex, aKillerIndex); }
void LuaPlugin_OnPlayerRespawn(int aIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onPlayerRespawn", "o", aIndex); }
void LuaPlugin_OnMonsterKill(int aIndex, int aMonsterIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMonsterKill", "oO", aIndex, aMonsterIndex); }
void LuaPlugin_OnMonsterDie(int aIndex, int aMonsterIndex) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onMonsterDie", "oO", aIndex, aMonsterIndex); }
void LuaPlugin_OnMonsterSpawn(int aIndex) { if (g_LuaPlugin.IsLoaded()) g_LuaPlugin.Call("onMonsterSpawn", "o", aIndex); }
void LuaPlugin_OnMonsterRespawn(int aIndex) { if (g_LuaPlugin.IsLoaded()) g_LuaPlugin.Call("onMonsterRespawn", "o", aIndex); }

// dump 140579F70: called for any attacker, monsters included
int LuaPlugin_OnCheckUserTarget(int aIndex, int aTargetIndex) { return (g_LuaPlugin.IsLoaded() && ObjectMaxRange(aIndex)) ? g_LuaPlugin.Call("onCheckUserTarget", "oO", aIndex, aTargetIndex) : 0; }
int LuaPlugin_OnUseDurationSkill(int aIndex, int aTargetIndex, int iSkill, int iX, int iY, int iDir) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onUseDurationSkill", "oiiiii", aIndex, aTargetIndex, iSkill, iX, iY, iDir) : 0; }
int LuaPlugin_OnUseNormalSkill(int aIndex, int aTargetIndex, int iSkill) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onUseNormalSkill", "oOi", aIndex, aTargetIndex, iSkill) : 0; }

// S22 IGC.GameServer_R_dump.exe sub_140398210, lambda sub_140398060 and typed pusher sub_140398920.
// The three signed64 amounts are pushed as Lua integers (1401CDAB0 -> 1401D6CD0 -> 1406F86A0), never as numbers.
int LuaPlugin_OnShieldEffectSend(int aIndex, int aTargetIndex, INT64 iAttackDamage, INT64 iReduceLife, INT64 iReduceShield, bool bReduceShieldGage)
{
	if (g_LuaPlugin.IsLoaded() == false || ObjectMaxRange(aTargetIndex) == false)
	{
		return 0;
	}

	return g_LuaPlugin.Call("onShieldEffectSend", "Oolllb", aIndex, aTargetIndex, iAttackDamage, iReduceLife, iReduceShield, (int)bReduceShieldGage);
}

// S22 IGC.GameServer_R_dump.exe sub_1406242E0 (sync call: context 0 under its mutex, or in place inside Lua; the sends of the script are
// kept in a thread local list and sent after the mutex, CIOCP::DataSend) / sub_1405DEF30: onShopBuyItem(oPlayer, oItem), the result
// is not used. Here the plugin lock is recursive and the script sends at once
int LuaPlugin_OnShopBuyItem(int aIndex, CItem * lpItem)
{
	return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onShopBuyItem", "oI", aIndex, lpItem) : 0;
}

// S22 IGC.GameServer_R_dump.exe sub_140624610 (sync call as onShopBuyItem) / sub_1405E1B20: onShopSellItem(oPlayer, oItem) after the sale,
// the result is not used
int LuaPlugin_OnShopSellItem(int aIndex, CItem * lpItem)
{
	return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onShopSellItem", "oI", aIndex, lpItem) : 0;
}
void LuaPlugin_OnShopSellEventItem(int aIndex, CItem * lpItem) { if (LuaPlugin_IsUser(aIndex)) g_LuaPlugin.Call("onShopSellEventItem", "oI", aIndex, lpItem); }
int LuaPlugin_OnMossMerchantUse(int aIndex, int iSectionId) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onMossMerchantUse", "oi", aIndex, iSectionId) : 0; }

int LuaPlugin_OnCashShopItemBuy(int aIndex, void * lpItemList, void * lpItemInfo) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCashShopItemBuy", "oLN", aIndex, lpItemList, lpItemInfo) : 0; }
int LuaPlugin_OnCashShopPackageBuy(int aIndex, void * lpItemList) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCashShopPackageBuy", "oL", aIndex, lpItemList) : 0; }
int LuaPlugin_OnCashShopItemGift(int aIndex, void * lpItemList, void * lpItemInfo, const char * szTargetName, const char * szMessage) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCashShopItemGift", "oLNss", aIndex, lpItemList, lpItemInfo, szTargetName, szMessage) : 0; }
int LuaPlugin_OnCashShopPackageGift(int aIndex, void * lpItemList, const char * szTargetName, const char * szMessage) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCashShopPackageGift", "oLss", aIndex, lpItemList, szTargetName, szMessage) : 0; }
int LuaPlugin_OnCashShopItemUse(int aIndex, int iUniqueCode, int iAuthCode, int iItemID) { return LuaPlugin_IsUser(aIndex) ? g_LuaPlugin.Call("onCashShopItemUse", "oiii", aIndex, iUniqueCode, iAuthCode, iItemID) : 0; }
