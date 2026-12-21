//////////////////////////////////////////////////////////////////////
// DevilSquare.h
// ------------------------------
// Decompiled by Deathway
// Date : 2007-05-09
// ------------------------------
#ifndef DEVILSQUARE_H
#define DEVILSQUARE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "DevilSquareGround.h"
#include "EventSchedule.h"
#include "user.h"

// Original

enum eDevilSquareState
{
	DevilSquare_CLOSE = 0x0,
	DevilSquare_OPEN = 0x1,
	DevilSquare_PLAYING = 0x2,
	DevilSquare_NONE = 0x3
};

#define MAX_DEVILSQUARE_USER	10

#define DS_MAP_RANGE(map) ( ( ((map)) == MAP_INDEX_DEVILSQUARE  )?TRUE:( ((map)) == MAP_INDEX_DEVILSQUARE2  )?TRUE:FALSE  )
#define DS_LEVEL_RANGE(level) ( ( ((level)) < 0  )?FALSE:( ((level)) > MAX_DEVILSQUARE_GROUND-1  )?FALSE:TRUE)

struct DEVILSQUARE_TIME
{
	int m_iHOUR;
	int m_iMINUTE;
	EVENT_SCHEDULE_DATE Date;	// S22 Year/Month/Day/DayOfWeek/Second
};

struct DEVILSQUARE_MONSTER_POSITION
{
	WORD m_Type;
	BYTE m_MapNumber;
	BYTE m_Dis;
	BYTE m_X;
	BYTE m_Y;
	BYTE m_W;
	BYTE m_H;
	BYTE m_Dir;
	BYTE m_Count;
};

class CDevilSquare
{

public:

	CDevilSquare();
	virtual ~CDevilSquare();

	void Init();
	void SetState(enum eDevilSquareState eState);
	enum eDevilSquareState GetState(){return this->m_eState;};	// line : 93
	void Run();
	int GetRemainTime();	// dump 14039A000: minutes to the opening (closed) or to the next schedule
	void SetMonster();
	void ClearMonstr();
	void gDevilSquareMonsterRegen(LPOBJ lpObj);
	void DieProcDevilSquare(LPOBJ lpObj);
	UINT64 gObjMonsterExpSingle(LPOBJ lpObj, LPOBJ lpTargetObj, int dmg, int tot_dmg);
	void gObjExpParty(LPOBJ lpObj, LPOBJ lpTargetObj, int AttackDamage, int MSBFlag);
	void gObjMonsterScoreDivision(LPOBJ lpMonObj, LPOBJ lpObj, int AttackDamage, int MSBFlag);
	void Load(LPSTR filename);
	void LoadMonster(LPSTR filename);
	void CalcScore();
	void SetClose();
	int GetUserLevelToEnter(int iUserIndex);	// square index or -1 (dump 140399DE0)
	BOOL AddUser(BYTE cSquareNumber, int iUserIndex);
	int CheckEnterLevel(int iUserIndex, int iSquareNumber);	// -1 under, 0 ok, 1 over, 2 error (dump 140399D50)
	int GetEntryLevelIndex(int iMinLevel, int iMaxLevel);	// dump 140399E70: square whose entry range holds [min, max], -1 if none
	static int GetMoveGate(int iSquareNumber);	// dump 14039B950
	BOOL DelUser(BYTE cSquareNumber, int iUserIndex);
	int GetObjCount(BYTE cSquareNumber);	// dump 14039B920
	void CheckUsersOnConnect(BYTE cSquareNumber);	// dump 14039B6D0
	BOOL EnterReservedUser(BYTE cSquareNumber, int aIndex);	// dump 14039B6F0
	BOOL ReserveEnter(BYTE cSquareNumber, char * szAccountID, char * szName);	// dump 14039B720

	bool IsEventEnable() { return this->m_bEventEnable; }
	bool PanelNextOpen(int & iSec)	// window only: seconds to the next scheduled start
	{
		int iHour = 0, iMin = 0;
		return m_vtDevilSquareTime.empty() == false && EventScheduleFindNext(m_vtDevilSquareTime, &DEVILSQUARE_TIME::m_iHOUR, &DEVILSQUARE_TIME::m_iMINUTE, 0, iSec, iHour, iMin);
	}
	void SetEventEnable(bool bEnable) { this->m_bEventEnable = bEnable; }
	int GetMaxUserInSquare() { return this->m_nMaxUserInSquare; }
	void SetMaxUserInSquare(int nVal) { this->m_nMaxUserInSquare = nVal; }
	int GetEyeDropRate() { return this->m_nEyeDropRate; }
	void SetEyeDropRate(int nVal) { this->m_nEyeDropRate = nVal; }
	int GetKeyDropRate() { return this->m_nKeyDropRate; }
	void SetKeyDropRate(int nVal) { this->m_nKeyDropRate = nVal; }
	int GetCloseTime() { return this->m_iCloseTime; }
	int GetOpenTime() { return this->m_iOpenTime; }
	int GetPlayTime() { return this->m_iPlaytime; }

	DEVILSQUARE_MONSTER_POSITION * GetMonsterPosData(int iPosNum, int iSquareNumber);

	void PanelOpenSoon()	// window button: entry in 60 s. Unlike SetCheatOpenTime it also restarts the reference time
	{
		this->m_iRemainTime = 1;
		this->m_iremainTimeSec = 60;
		this->m_iTime = GetTickCount64();
		this->m_bSendTimeCount = FALSE;
	}

	void SetCheatOpenTime(int nMin)
	{
		this->m_iRemainTime = nMin;
		this->m_iremainTimeSec = nMin * 60;
	}

	BOOL GetPosition(int TableNum, int iEventLevel, short MapNumber, short & x, short & y);

private:

	void SetOpen();
	void SetPlaying();
	void SetNone();
	void ProcClose();
	void ProcOpen();
	void ProcPlaying();
	void ProcNone();
	void SendEventStartMsg();
	void ItemClear();
	void CheckSync();
	void gObjScoreClear();
	void CheckInvalidUser();

private:

	enum eDevilSquareState m_eState;	// 4
	ULONGLONG m_iTime;	// 8
	LONGLONG m_iRemainTime;	// C
	LONGLONG m_iremainTimeSec;	// 10
	BOOL m_bSendTimeCount;	// 14
	BOOL m_bQuit;	// 18
	BOOL m_bFlag;	// 1C
	int m_iCloseTime;	// 24
	int m_iOpenTime;	// 28
	int m_iPlaytime;	// 2C
	CDevilSquareGround m_DevilSquareGround[MAX_DEVILSQUARE_GROUND];	// 30
	int m_BonusScoreTable[MAX_TYPE_PLAYER][MAX_DEVILSQUARE_GROUND];	// 1BA8
	std::vector<DEVILSQUARE_TIME> m_vtDevilSquareTime;
	bool m_bEventEnable;
	int m_nMaxUserInSquare;
	int m_nEyeDropRate;
	int m_nKeyDropRate;
	DEVILSQUARE_MONSTER_POSITION m_DSMP[MAX_DEVILSQUARE_GROUND][10];
	int m_DSMP_CNT[MAX_DEVILSQUARE_GROUND];
};

extern CDevilSquare g_DevilSquare;

struct EVENT_LEVEL_LIMITATION_EX
{
	int NormalCharacterMinLevel; // Dark Knight, Dark Wizard, Elf
	int NormalCharacterMaxLevel; // Dark Knight, Dark Wizard, Elf
	int SpecialCharacterMinLevel; // Magic Gladiator, Dark Lord
	int SpecialCharacterMaxLevel; // Magic Gladitor, Dark Lord
	int MoveGate;	// Dest Gate
};

static EVENT_LEVEL_LIMITATION_EX g_sttDEVILSQUARE_LEVEL[MAX_DEVILSQUARE_GROUND] =
{
	// Devil Square 1
	15, 130, // DK, DW, Elf
	10, 110, // MG, DL
	58,	// Gate

	// Devil Square 2
	131, 180, // DK, DW, Elf
	111, 160, // MG, DL
	59,	// Gate

	// Devil Square 3
	181, 230, // DK, DW, Elf
	161, 210, // MG, DL
	60,	// Gate

	// Devil Square 4
	231, 280, // DK, DW, Elf
	211, 260, // MG, DL
	61,	// Gate

	// Devil Square 5
	281, 330, // DK, DW, Elf
	261, 310, // MG, DL
	111,	// Gate

	// Devil Square 6
	331, 400, // DK, DW, Elf
	311, 400, // MG, DL
	112,	// Gate

	1,	400,
	1,	400,
	270
};

#endif

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

