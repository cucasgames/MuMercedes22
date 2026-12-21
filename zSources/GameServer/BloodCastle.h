//////////////////////////////////////////////////////////////////////
// BloodCastle.h
// ------------------------------
// Decompiled by Deathway
// Date : 2007-05-09
// ------------------------------
#ifndef BLOODCASTLE_H
#define BLOODCASTLE_H

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "user.h"
#include "EventSchedule.h"
#include <list>

#define MAX_BLOOD_CASTLE_LEVEL 8
#define MAX_BLOOD_CASTLE_SUB_BRIDGE 10
#define MAX_BLOOD_CASTLE_BOSS_MONSTER	20
#define MAX_CLOACK_LEVEL	(MAX_BLOOD_CASTLE_LEVEL+1)

#define BC_STATE_NONE		0
#define BC_STATE_CLOSED		1
#define BC_STATE_PLAYING	2
#define BC_STATE_PLAYEND	3

#define BC_MAP_RANGE(map) (((map) < MAP_INDEX_BLOODCASTLE1)?0:((map) > MAP_INDEX_BLOODCASTLE7)?(((map) == MAP_INDEX_BLOODCASTLE8)?1:0):1)
#define BC_TIME_RANGE(x) ( (((x))<0)?FALSE:(((x))>1)?FALSE:TRUE  )
#define BC_STATUE_RANGE(x) ( (((x))<0)?FALSE:(((x))>2)?FALSE:TRUE  )
#define BC_WEAPON_LEVEL_RANGE(x) ( (((x))<0)?FALSE:(((x))>2)?FALSE:TRUE  )
// S22: bridges played, 0..6 on the maps 11..17 (dump CBloodCastle::Run 1402F3850 loops 7, GetBridgeMapNumber 1402FA980 /
// GetBridgeIndex 1402FAA00 only know maps 11..17 and every bridge function checks 0..6). The tables keep MAX_BLOOD_CASTLE_LEVEL
// (8) entries; the 8th castle (map 52) is not played
#define MAX_BLOOD_CASTLE_BRIDGE 7
#define BC_BRIDGE_RANGE(x) ( ((x)<0)?FALSE:((x)>MAX_BLOOD_CASTLE_BRIDGE-1)?FALSE:TRUE  )
#define BC_SUB_BRIDGE_RANGE(x) ( ((x)<0)?FALSE:((x)>MAX_BLOOD_CASTLE_SUB_BRIDGE-1)?FALSE:TRUE  )
#define BC_CLOACK_LEVEL_RANGE(x)  (  ((x)<0)?FALSE:((x)>MAX_CLOACK_LEVEL-1)?FALSE:TRUE )

struct PMSG_SETMAPATTR_COUNT
{
	PBMSG_HEAD h;	// C1:46
	BYTE btType;	// 3
	BYTE btMapAttr;	// 4
	BYTE btMapSetType;	// 5
	BYTE btCount;	// 6
};

struct PMSG_SETMAPATTR
{
	BYTE btX;	// 0
	BYTE btY;	// 1
};

// state of the reservation of a place of the bridge. S22 (dump 1402F5880 / 1402F5710 / 1402F6010, bridge data +0x30, 0x40 bytes
// a place): the place is first reserved with the account and the name of the user (local entry of the market server or FD:03 of
// another server, 30 seconds to arrive) and then taken by the user index
enum BLOODCASTLE_RESERVE_STATE
{
	BC_RESERVE_FREE = -1,	// no reservation
	BC_RESERVE_TAKEN = 0,	// the user arrived (m_iIndex)
	BC_RESERVE_WAITING = 1,	// reserved for m_szAccountID / m_szName since m_i64ReserveTick
};

typedef struct _BLOODCASTLE_USER
{
	// dump 1402F60AC: the reservation fields back to free
	void ClearReserve()
	{
		this->m_iReserveState = BC_RESERVE_FREE;
		memset(this->m_szAccountID, 0x00, sizeof(this->m_szAccountID));
		memset(this->m_szName, 0x00, sizeof(this->m_szName));
		this->m_i64ReserveTick = 0;
	};

	int m_iIndex;	// 0 - dump +0x28
	int m_iEXP;	// 4
	int m_iScore;	// 8
	int m_iUserState;	// C
	bool m_bSendQuitMsg;	// 10
	bool m_bLiveWhenDoorBreak;	// 11
	int m_iReserveState;	// dump +0x00 - BLOODCASTLE_RESERVE_STATE
	char m_szAccountID[MAX_ACCOUNT_LEN+1];	// dump +0x04
	char m_szName[MAX_ACCOUNT_LEN+1];	// dump +0x0F
	ULONGLONG m_i64ReserveTick;	// dump +0x20 - GetTickCount64 of the reservation

} BLOODCASTLE_USER, * LPBLOODCASTLE_USER;

struct BLOODCASTLE_START_TIME
{
	int m_iHour;	// 0
	int m_iMinute;	// 4
	EVENT_SCHEDULE_DATE Date;	// S22 Year/Month/Day/DayOfWeek/Second
};

struct BLOODCASTLE_MONSTER_POSITION
{
	BLOODCASTLE_MONSTER_POSITION()
	{
		this->Init();
	}

	void Init()
	{
		this->m_Type		= -1;
		this->m_MapNumber	= -1;
		this->m_Dis			= -1;
		this->m_X			= -1;
		this->m_Y			= -1;
		this->m_Dir			= -1;
	}

	WORD m_Type;
	BYTE m_MapNumber;
	BYTE m_Dis;
	BYTE m_X;
	BYTE m_Y;
	BYTE m_Dir;
};

// sizeof ( _BLOODCASTLE_DATA ) == 0x1FC
typedef struct _BLOODCASTLE_BRIDGE
{
	CRITICAL_SECTION m_critUserData;	// 0
	BLOODCASTLE_USER m_UserData[MAX_BLOOD_CASTLE_SUB_BRIDGE];	// 18

	int m_iTOTAL_EXP;	// 138
	int m_iMapNumber;	// 13C
	int m_iBridgeIndex;	// 140
	int m_iMISSION_SUCCESS;	// 144
	BOOL m_bCASTLE_DOOR_LIVE;	// 148
	int m_iBC_STATE;	// 14C
	LONGLONG m_i64_BC_REMAIN_MSEC;	// 150
	LONGLONG m_i64_BC_TICK_COUNT;	// 154
	int m_iBC_NOTIFY_COUNT;	// 158
	bool m_bBC_MONSTER_KILL_COMPLETE;	// 15C
	bool m_bBC_BOSS_MONSTER_KILL_COMPLETE;	// 15D
	bool m_bBC_DOOR_TERMINATE_COMPLETE;	// 15E
	bool m_bBC_CAN_ENTER;	// 15F
	bool m_bBC_CAN_PARTY;	// 160
	bool m_bBC_PLAY_START;	// 161
	bool m_bBC_REWARDED;	// 162
	bool m_bBC_MSG_BEFORE_ENTER;	// 163
	bool m_bBC_MSG_BEFORE_PLAY;	// 164
	bool m_bBC_MSG_BEFORE_END;	// 165
	bool m_bBC_MSG_BEFORE_QUIT;	// 166
	float m_iCastleStatueHealth;	// 168
	float m_iCastleDoorHealth;	// 16C
	int m_iBC_MONSTER_MAX_COUNT;	// 170
	int m_iBC_MONSTER_KILL_COUNT;	// 174
	int m_iBC_MONSTER_SUCCESS_MSG_COUNT;	// 178
	ULONGLONG m_i64_BC_TICK_DOOR_OPEN;	// 17C
	int m_iBC_BOSS_MONSTER_MAX_COUNT;	// 180
	int m_iBC_BOSS_MONSTER_KILL_COUNT;	// 184
	int m_iBC_BOSS_MONSTER_SUCCESS_MSG_COUNT;	// 188
	UINT64 m_nBC_QUESTITEM_SERIAL;	// 18C
	int m_iBC_QUEST_ITEM_USER_INDEX;	// 190
	BYTE m_btBC_QUEST_ITEM_NUMBER;	// 194
	int m_iExtraEXP_Kill_Door_Party;	// 19C
	int m_iExtraEXP_Kill_Door_Index;	// 1A0
	char m_szKill_Door_AccountID[11];	// 1A4
	char m_szKill_Door_CharName[11];	// 1AF
	int m_iExtraEXP_Kill_Statue_Party;	// 1BC
	int m_iExtraEXP_Kill_Statue_Index;	// 1C0
	char m_szKill_Status_CharName[11];	// 1C4
	char m_szKill_Status_AccountID[11];	// 1CF
	int m_iExtraEXP_Win_Quest_Party;	// 1DC
	int m_iExtraEXP_Win_Quest_Index;	// 1E0
	char m_szWin_Quest_CharName[11];	// 1E4
	char m_szWin_Quest_AccountID[11];	// 1EF
	int m_iBC_COMPLETE_USER_INDEX;	// 1FC
	int m_iBC_DOOR_MONSTER_INDEX; // 200
	float m_iBC_REWARD_EXP; //208
	int m_iBC_CASTLE_BLOCK_INFO;

} BLOODCASTLE_BRIDGE, * LPBLOODCASTLE_BRIDGE;	

// S22 IGC.GameServer_R_dump.exe sub_1402F78A0/sub_1402F8460 result.
// Row size24, two rows on wire; only row0 contains the player reward.
struct ST_BC_SCORE	// size == 0x18
{
	char CharName[MAX_ACCOUNT_LEN];	// +0 name, ten bytes
	int  iSCORE;	// +0x0C score
	int  iEXP;	// +0x10 experience
	int  iZEN;	// +0x14 Zen


};

#pragma pack(1)

struct GCS_BC_GIVE_REWARD	// Native1402F78A0/1402F8460: Count0xFF, winner flag and score rows
{
	PBMSG_HEAD PHeader; // C1:93 GS -> client; 53 bytes transmitted
	bool bWinner;
	BYTE btType;
	ST_BC_SCORE m_stBCCharScore[MAX_BLOOD_CASTLE_SUB_BRIDGE+1];
};

#pragma pack()

// C1:BD:01 GameServer -> ExDataServer, Ranking (IGC_SaveBloodCastleRanking)
#pragma pack (1)
struct PMSG_ANS_BLOODCASTLESCORE_5TH
{
	PBMSG_HEAD2 h;	// C1:BD:01
	char AccountID[11];	// 4
	char GameID[11];	// F
	BYTE unk1A[2];
	int ServerCode;	// 1C
	INT64 Score;	// 20
	int Class;	// 28 - class << 4
	int BridgeNum;	// 2C - bridge + 1
	int iLeftTime;	// 30
	int iAlivePartyCount;	// 34
};
#pragma pack ()

struct NOTICE_LANG;

class CBloodCastle
{

public:

	bool AddExperience(int iIndex, int iEXP);
	int CalcSendRewardEXP(int iIndex, int iEXP);
	int CalcSendRewardZEN(int iIndex, int iZEN);
	void DropReward(int iIndex);
	void SendRewardScore(int iIndex, int iSCORE, int iLeftTime, int iAlivePartyCount);
	void GiveReward_Win(int iIndex, int iBridgeIndex);
	void GiveReward_Fail(int iBridgeIndex);
	void SearchUserDeleteQuestItem(int iIndex);
	void SearchUserDropQuestItem(int iIndex);
	void SetUserState(int iIndex, int iState);
	void SendCastleEntranceBlockInfo(int iBridgeIndex, bool bLive);
	void SendCastleBridgeBlockInfo(int iBridgeIndex, bool bLive);
	void SendCastleDoorBlockInfo(int iBridgeIndex, bool bLive);
	void SendAllUserAnyMsg(LPBYTE lpMsg, int iSize);
	void SendBridgeAnyMsg(LPBYTE lpMsg, int iSize, int iBridgeIndex);
	void SendAllUserNoticeLang(NOTICE_LANG * lpNotice);	// SendAllUserAnyMsg in the language of each user
	void SendBridgeNoticeLang(NOTICE_LANG * lpNotice, int iBridgeIndex);	// SendBridgeAnyMsg in the language of each user
	void SendNoticeMessage(int iBridgeIndex, char* lpszMSG);
	void SendNoticeMessageLang(int iBridgeIndex, int iTextID, ...);	// Lang text in the language of each user
	void SendNoticeState(int iBridgeIndex, int iPlayState);
	bool CheckUserBridgeMember(int iBridgeIndex, int iIndex);
	void BlockCastleEntrance(int iBridgeIndex);
	void ReleaseCastleEntrance(int iBridgeIndex);
	void BlockCastleBridge(int iBridgeIndex);
	void ReleaseCastleBridge(int iBridgeIndex);
	void BlockCastleDoor(int iBridgeIndex);
	void ReleaseCastleDoor(int iBridgeIndex);
	void SetMonsterKillCount(int iBridgeIndex);
	bool CheckMonsterKillCount(int iBridgeIndex);
	bool CheckMonsterKillSuccess(int iBridgeIndex);
	bool CheckBossKillCount(int iBridgeIndex);
	bool CheckBossKillSuccess(int iBridgeIndex);
	bool CheckEveryUserDie(int iBridgeIndex);
	bool CheckAngelKingExist(int iBridgeIndex);
	int GetWhoGotUltimateWeapon(int iBridgeIndex);
	int GetCurrentLiveUserCount(int iBridgeIndex);
	BOOL DropItemDirectly(int iBridgeIndex, int iIndex, int iItemType, int iItemPos);
	void ClearMonster(int iBridgeIndex, bool bClearCastleDoor);
	void SetMonster(int iBridgeIndex);
	void SetBossMonster(int iBridgeIndex);
	void SetSaintStatue(int iBridgeIndex);
	//void __thiscall LoadBossMonster(int, int, int, int, int, int, int, int);
	int EnterUserBridge(int iBridgeIndex, int iUserIndex);	// dump 1402F5710: the place reserved for the user
	bool ReserveEnter(int iBridgeIndex, char * szAccountID, char * szName);	// dump 1402F5880
	UINT64 LevelUp(int iIndex, UINT64 iAddExp);
	void CheckUsersOnConnect(int iBridgeIndex);	// dump 1402F6010: frees left users and expired reservations
	int GetCurrentState(int iBridgeIndex);
	bool PanelNextOpen(int & iSec)	// window only: seconds to the next scheduled start
	{
		int iHour = 0, iMin = 0;
		return m_listBloodCastleOpenTime.empty() == false && EventScheduleFindNext(m_listBloodCastleOpenTime, &BLOODCASTLE_START_TIME::m_iHour, &BLOODCASTLE_START_TIME::m_iMinute, 0, iSec, iHour, iMin);
	}
	int GetRemainTime(int iBridgeIndex);
	LONGLONG GetCurrentRemainSec(int iBridgeIndex);
	//int __thiscall GetExcelItemDropRate();
	//int __thiscall GetNormalItemDropRate();
	int CheckEnterLevel(int iIndex, int iLevel);
	int GetEntryLevelIndex(int iMinLevel, int iMaxLevel);	// dump 1402F4980: castle whose entry range holds [min, max], -1 if none
	bool CheckEnterFreeTicket(int iIndex);
	int CheckEnterItem(int iIndex);	// dump 1402F4A20: -1 none, 0 cloak, 10 free ticket
	int GetUserBridgeIndex(LPOBJ lpObj);	// dump 1402F49B0: castle of the entry level, -1 none
	int GetCurEnteredUser(int iBridgeIndex);	// dump 1402F59F0: used user slots of the castle (0..6), 0 out of range
	int CheckQuestItem(int iIndex);
	bool CheckCanEnter(int iBridgeIndex);
	bool CheckPlayStart(int iBridgeIndex);
	bool CheckQuestItemSerial(int iBridgeIndex, CMapItem* lpItem);
	bool CheckWinnerExist(int iBridgeIndex);
	bool CheckWinnerValid(int iBridgeIndex);
	bool CheckUserWinnerParty(int iBridgeIndex, int iIndex);
	bool CheckPartyExist(int iIndex);
	bool CheckWinnerPartyComplete(int iBridgeIndex);
	bool SetBridgeWinner(int iBridgeIndex, int iIndex);
	int GetWinnerPartyCompleteCount(int iBridgeIndex);
	int GetWinnerPartyCompletePoint(int iBridgeIndex);
	void ChangeMonsterState(int iBridgeIndex, int iIndex);
	void FixUsersPlayStateWin(int iBridgeIndex);
	void FixUsersPlayStateFail(int iBridgeIndex);

	//Season3 add-on
	int GetBridgeMapNumber(int iBridgeIndex);
	int GetBridgeIndex(int iMAP_NUM);
	int GetItemMapNumberFirst(int iMAP_NUM);
	int GetItemMapNumberSecond(int iMAP_NUM);

	void Run();
	void Init();

	void Load(LPSTR filename);
	void LoadMonster(LPSTR filename);

	void SetState(int iBridgeIndex, int iBC_STATE);

	void SetEventEnable(bool bEnable) { this->m_bBC_EVENT_ENABLE = bEnable; }
	bool IsEventEnable() { return this->m_bBC_EVENT_ENABLE; }

	bool SetCastleBlockInfo(int iBridgeIndex, int iCastleBlockInfo);

	// Fixes by Dudas

	bool SetQuestItemSerialNumber(int iBridgeIndex, UINT64 iQuestItemSerial);
	UINT64 GetQuestItemSerialNumber(int iBridgeIndex);

	void ThrowQuestItemByUser(int iBridgeIndex, UINT64 iQuestItemSerial);
	void CatchQuestItemByUser(int iBridgeIndex, int iUserIndex, int iItemLevel);

	bool NpcAngelKing(LPOBJ lpNpc, LPOBJ lpObj);

	void KillMonsterProc(int iBridgeIndex, LPOBJ lpMonsterObj);
	void DestroyCastleDoor(int iBridgeIndex, LPOBJ lpDoorObj);
	void DestroySaintStatue(int iBridgeIndex, LPOBJ lpStatueObj);
	
	bool CheckCastleDoorLive(int iBridgeIndex);

	BLOODCASTLE_MONSTER_POSITION * GetMonsterPosData(int iPosNum, int iBridgeIndex, int iMonsterType);

	int GetArchangelScrollDropRate() { return this->m_iArchangelScrollDropRate; }
	int GetBloodBoneDropRate() { return this->m_iBloodBoneDropRate; }

	void SetCheatEventOpen(LONGLONG i64RemainMsec)
	{
		for (int i = 0; i < MAX_BLOOD_CASTLE_LEVEL; i++)
		{
			this->m_BridgeData[i].m_i64_BC_REMAIN_MSEC = i64RemainMsec;
		}
	}

	int GetRemainSec(int iBridgeIndex);	// dump sub_1402F48D0 (bridge 0, CLimitedUseCommand::DGReqEventInfo)

	bool SetPosMonster(int iBridgeIndex, int iMonsterIndex, int iPosNum, int iMonsterClass);
	bool GetPosition(BLOODCASTLE_MONSTER_POSITION * lpPos, int iMapNumber, short & x, short & y);

	CBloodCastle();
	virtual ~CBloodCastle();

protected:

	void CheckSync(int iBridgeIndex);
	void ClearBridgeData(int iBridgeIndex);
	void ProcState_None(int iBridgeIndex);
	void ProcState_Closed(int iBridgeIndex);
	void ProcState_Playing(int iBridgeIndex);
	void ProcState_PlayEnd(int iBridgeIndex);
	void SetState_None(int iBridgeIndex);
	void SetState_Closed(int iBridgeIndex);
	void SetState_Playing(int iBridgeIndex);
	void SetState_PlayEnd(int iBridgeIndex);
	int GetAliveUserTotalEXP(int iBridgeIndex);
	
private:

	BLOODCASTLE_BRIDGE m_BridgeData[MAX_BLOOD_CASTLE_LEVEL];	// 4

	BLOODCASTLE_MONSTER_POSITION m_BCMP_SaintStatue[MAX_BLOOD_CASTLE_LEVEL];
	BLOODCASTLE_MONSTER_POSITION m_BCMP_CastleGate[MAX_BLOOD_CASTLE_LEVEL];
	BLOODCASTLE_MONSTER_POSITION m_BCMP_AngelKing[MAX_BLOOD_CASTLE_LEVEL];
	BLOODCASTLE_MONSTER_POSITION m_BCMP_BossMonster[MAX_BLOOD_CASTLE_LEVEL][20];
	BLOODCASTLE_MONSTER_POSITION m_BCMP_General[MAX_BLOOD_CASTLE_LEVEL][100];

	int							 m_iBC_BOSS_SCRIPT_CNT[MAX_BLOOD_CASTLE_LEVEL];
	int							 m_iBC_GENERAL_SCRIPT_CNT[MAX_BLOOD_CASTLE_LEVEL];

	bool m_bBC_EVENT_ENABLE;	// E04
	int m_iBC_TIME_MIN_OPEN;	// E08
	int m_iBC_TIME_MIN_PLAY;	// E0C
	int m_iBC_TIME_MIN_REST;	// E10
	int m_iBC_MONSTER_REGEN;	// E1C
	bool m_bBC_RESTRICT_FINISH_ENABLE;
	int m_iBC_RESTRICT_FINISH_TIME;
	int m_iBC_MONSTER_KILL_REQ_PER_PLAYER;	// S22 MonsterKillReqPerPlayer

	int m_iArchangelScrollDropRate;
	int m_iBloodBoneDropRate;

	std::list<BLOODCASTLE_START_TIME> m_listBloodCastleOpenTime; //season 4.5 add-on

};

static struct _BLOOODCASTLE_LEVEL
{
	int iLOWER_BOUND;	// 0
	int iUPPER_BOUND;	// 4
	int iLOWER_BOUND_MAGUMSA;	// 8
	int iUPPER_BOUND_MAGUMSA;	// C

} g_sttBLOODCASTLE_LEVEL[MAX_BLOOD_CASTLE_LEVEL] =
{
	// Blood Castle 1
	15, 80, // DK, DW, Elf
	10, 60, // MG, DL

	// Blood Castle 2
	81, 130, // DK, DW, Elf
	61, 110, // MG, DL

	// Blood Castle 3
	131, 180, // DK, DW, Elf
	111, 160, // MG, DL

	// Blood Castle 4
	181, 230, // DK, DW, Elf
	161, 210, // MG, DL

	// Blood Castle 5
	231, 280, // DK, DW, Elf
	211, 260, // MG, DL

	// Blood Castle 6
	281, 330, // DK, DW, Elf
	261, 310, // MG, DL

	// Blood Castle 7
	331, 400, // DK, DW, Elf
	311, 400, // MG, DL

	// Blood Castle 8
	400, 400,
	400, 400

};

extern CBloodCastle g_BloodCastle;

#endif

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

