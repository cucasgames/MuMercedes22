//////////////////////////////////////////////////////////////////////
// DevilSquareNormal.h
// S22 Tormented Square Battle (dump object CDevilSquareNormal 1412CFC80, 31112 bytes; Webzen S12 DevilSquareNormal.cpp):
// BattleCore event of 4 rooms (maps 103..106), party teams or solo users (20 teams / 20 users per room), 6 rounds with
// points, Chaos Goblin (709..712) that teleports by life, doors opened before the start. It runs only with ServerType 4
// (Proc_DSN 140332CF0); the other servers only announce the doors (Proc_NormalServer_SendNoti 140337DD0).
// Client head DD: 01 enter request (140617D70), 02 accept (140618240).
#ifndef DEVILSQUARENORMAL_H
#define DEVILSQUARENORMAL_H

#pragma once

#include "prodef.h"

#define MAX_DSN_OPEN_SCHEDULE_INFO	24
#define MAX_DSN_MONSTER_REGEN_INFO	200
#define MAX_DSN_ROOM				4
#define MAX_DSN_ROUND				6
#define MAX_DSN_USER				20
#define MAX_DSN_TEAM				20
#define MAX_DSN_TELEPORT_RULE		6	// ChaosGoblinTeleportSettings (dump +31056, 8 bytes each)

#define DSN_MAP_RANGE(map) ( ((map) >= MAP_INDEX_TORMENTED_SQUARE_BATTLE1) && ((map) <= MAP_INDEX_TORMENTED_SQUARE_BATTLE4) )

enum DSN_CUR_STATE
{
	DSN_CUR_STATE_NONE = 0,
	DSN_CUR_STATE_READY = 1,
	DSN_CUR_STATE_PLAYING = 2,
	DSN_CUR_STATE_END = 3,
	DSN_CUR_STATE_ROUNDBREAK = 4,
	DSN_CUR_STATE_CLEAR = 5,	// only sent (DD:04) when the 6th round ends
};

enum
{
	DSN_MSG_BEFORE_PLAY = 27,	// 0x92 type: countdown of the last 20 seconds of READY
};

enum DSN_ENTER_ERROR	// DD:01 / DD:02 result
{
	DSN_ENTER_ERROR_OK = 0,
	DSN_ENTER_ERROR_NOPARTY = 1,	// kicked with the party
	DSN_ENTER_ERROR_ONLYPARTYLEADER = 3,
	DSN_ENTER_ERROR_NOTTIMING = 8,
	DSN_ENTER_ERROR_USINGINTERFACE = 11,
	DSN_ENTER_ERROR_PKMAN = 12,
	DSN_ENTER_ERROR_PARTYERROR = 13,	// level out of the room range
	DSN_ENTER_ERROR_FULLSLOT = 14,
	DSN_ENTER_ERROR_DUELLING = 15,
	DSN_ENTER_ERROR_GUILDWAR = 16,
	DSN_ENTER_ERROR_ALREADYREQ = 20,
	DSN_ENTER_ERROR_ENTER_CANCEL = 24,
	DSN_ERROR_NOTENOUGH_USER = 26,
	DSN_ENTER_ERROR_MAXOVER_LIMIT_ENTERUSER = 27,
	DSN_ENTER_ERROR_INTERNAL = 0xFF,
};

#pragma pack (1)
struct PMSG_REQ_DSN_ENTER	// C1 DD:01 client -> GS (dump 140617D70)
{
	PBMSG_HEAD2 h;
	int nRoomIndex;	// 4
};

struct PMSG_ANS_DSN_ENTER	// C1 DD:01 GS -> client
{
	PBMSG_HEAD2 h;
	BYTE btResult;	// 4 - DSN_ENTER_ERROR
	char Name[MAX_ACCOUNT_LEN + 1];	// 5
};

struct PMSG_REQ_DSN_ACCEPTENTER	// C1 DD:02 client -> GS (dump 140618240)
{
	PBMSG_HEAD2 h;
	BYTE btEnterOK;	// 4 - 0 accept, other cancel
};

struct PMSG_ANS_DSN_ACCEPTENTER	// C1 DD:02 GS -> client
{
	PBMSG_HEAD2 h;
	BYTE btError;	// 4 - DSN_ENTER_ERROR
	char Name[MAX_ACCOUNT_LEN + 1];	// 5
};

struct PMSG_DSN_STATE	// C1 DD:04 GS -> client (dump 140332C20)
{
	PBMSG_HEAD2 h;
	BYTE btDSNState;	// 4 - DSN_CUR_STATE
};

struct PMSG_DSN_PLAY_STATE	// C1 DD:05 GS -> client (dump 140336B90)
{
	PBMSG_HEAD2 h;
	WORD wRemainSec;	// 4
	BYTE btPad[2];	// 6
	int nTeamPoint[MAX_DSN_TEAM];	// 8
	BYTE btMyTeam;	// 88
	BYTE btPad2[3];	// 89
};

struct PMSG_DSN_RESULT	// C1 DD:06 GS -> client (dump 140336E00)
{
	PBMSG_HEAD2 h;
	int nTeamPoint[MAX_DSN_TEAM];	// 4
	int nRoomIndex;	// 84
};

struct PMSG_DSN_TEAM_USERNAME	// C2 DD:07 GS -> client (dump 1403320D0), followed by nPartyCount PMSG_DSN_TEAM_USERNAME_ENTRY
{
	PWMSG_HEAD2 h;
	BYTE btPad[3];	// 5
	int nPartyCount;	// 8
	BYTE btResult;	// 12 - 0 teams, 100 none
	BYTE btPad2[3];	// 13
};

struct PMSG_DSN_TEAM_USERNAME_ENTRY
{
	int iTeamIndex;	// 0
	char szUserName1[MAX_ACCOUNT_LEN + 1];	// 4 - UBF real names
	char szUserName2[MAX_ACCOUNT_LEN + 1];	// 15
	char szUserName3[MAX_ACCOUNT_LEN + 1];	// 26
	char szUserName4[MAX_ACCOUNT_LEN + 1];	// 37
	char szUserName5[MAX_ACCOUNT_LEN + 1];	// 48
	BYTE btPad;	// 59
	int iTeamLevel;	// 60 - level + master level of the 5 members
};

struct PMSG_DSN_REGEN_GOBLIN	// C1 DD:08 GS -> client (dump 140334410): the Chaos Goblin appeared
{
	PBMSG_HEAD2 h;
};
#pragma pack ()

static_assert(sizeof(PMSG_REQ_DSN_ENTER) == 8, "PMSG_REQ_DSN_ENTER must be 8 bytes");
static_assert(sizeof(PMSG_ANS_DSN_ENTER) == 16, "PMSG_ANS_DSN_ENTER must be 16 bytes");
static_assert(sizeof(PMSG_REQ_DSN_ACCEPTENTER) == 5, "PMSG_REQ_DSN_ACCEPTENTER must be 5 bytes");
static_assert(sizeof(PMSG_ANS_DSN_ACCEPTENTER) == 16, "PMSG_ANS_DSN_ACCEPTENTER must be 16 bytes");
static_assert(sizeof(PMSG_DSN_STATE) == 5, "PMSG_DSN_STATE must be 5 bytes");
static_assert(sizeof(PMSG_DSN_PLAY_STATE) == 92, "PMSG_DSN_PLAY_STATE must be 92 bytes");
static_assert(sizeof(PMSG_DSN_RESULT) == 88, "PMSG_DSN_RESULT must be 88 bytes");
static_assert(sizeof(PMSG_DSN_TEAM_USERNAME) == 16, "PMSG_DSN_TEAM_USERNAME must be 16 bytes");
static_assert(sizeof(PMSG_DSN_TEAM_USERNAME_ENTRY) == 64, "PMSG_DSN_TEAM_USERNAME_ENTRY must be 64 bytes");
static_assert(sizeof(PMSG_DSN_REGEN_GOBLIN) == 4, "PMSG_DSN_REGEN_GOBLIN must be 4 bytes");

struct DSN_TIME_RULE_INFO	// dump +176 (TormentedSquare_Battle.xml Time)
{
	void Clear()
	{
		this->nBeforeEnterMinute = 0;
		this->nAfterEnterMinute = 0;
		this->nEachRoundMinute = 0;
		this->nAfterRoundSecond = 0;
		this->nAfterBossRoundSecond = 0;
		this->nCommentTime = 0;
	}

	int nBeforeEnterMinute;	// +176 StartIn: the doors open this many minutes before the start
	int nAfterEnterMinute;	// +180 WaitingArea: READY time
	int nEachRoundMinute;	// +184 Round
	int nAfterRoundSecond;	// +188 AfterRound: round break / END time
	int nAfterBossRoundSecond;	// +192 AfterBossRound (loaded, unused by the dump)
	int nCommentTime;	// +196 TownSpawn: the opening is announced this many minutes before the start
};

struct DSN_UNIT_INFO	// dump +96 + 20 * room (EntryLevel Square)
{
	void Clear()
	{
		this->nMonsterUnitNumber = 0;
		this->nMinUserCnt = 0;
		this->nMaxUserCnt = 0;
		this->nDSNEnterLevelMin = 0;
		this->nDSNEnterLevelMax = 0;
	}

	int nMonsterUnitNumber;	// +0 MaxMonsters
	int nMinUserCnt;	// +4 MinPlayers
	int nMaxUserCnt;	// +8 MaxPlayers
	int nDSNEnterLevelMin;	// +12 MinLevel (level + master level)
	int nDSNEnterLevelMax;	// +16 MaxLevel
};

struct DSN_EVENT_OPEN_SCHEDULE_INFO	// dump +200
{
	void Clear()
	{
		this->nHour = -1;
		this->nMinute = -1;
	}

	int nHour;
	int nMinute;
};

struct DSN_EVENT_MONSTER_RATE	// dump +392, 12 bytes (ChaosGoblinAppearanceRate Round)
{
	void Clear()
	{
		this->nRoundNum = 0;
		this->bAdvent = false;
		this->nRate = 0;
	}

	int nRoundNum;	// +0 Number - 1
	bool bAdvent;	// +4
	int nRate;	// +8 SpawnRate, n/100
};

struct DSN_MONSTER_INFO	// dump 44 bytes: event monsters +464, regular monsters +1520 ([room][round])
{
	void Clear()
	{
		this->nRoundNum = -1;
		this->nMonsterType = -1;
		this->nMonsterMaxNumber = -1;
		this->nMonsterKind = -1;
		this->nMonsterPoint = -1;
		this->nRegenBeginX = -1;
		this->nRegenEndX = -1;
		this->nRegenBeginY = -1;
		this->nRegenEndY = -1;
		this->nRegenMapNumber = -1;
		this->btAttribute = 0;
	}

	int nRoundNum;	// +0 order of the entry inside its Square
	int nMonsterType;	// +4 MonsterIndex
	int nMonsterMaxNumber;	// +8 RoundMaxMonster
	int nMonsterKind;	// +12
	int nMonsterPoint;	// +16 Point
	int nRegenBeginX;	// +20 StartX
	int nRegenEndX;	// +24 EndX
	int nRegenBeginY;	// +28 StartY
	int nRegenEndY;	// +32 EndY
	int nRegenMapNumber;	// +36 MapNumber
	BYTE btAttribute;	// +40 Respawn
};

struct DSN_GOBLIN_TELEPORT_RULE	// dump +31056 (ChaosGoblinTeleportSettings Teleport)
{
	int nTeleportCount;	// Number: teleports done so far
	int nMinimumHP;	// MinimumHP: the goblin teleports at this life or lower
};

struct DSN_USER	// dump room +5980, 56 bytes
{
	void Clear()
	{
		this->m_nIndex = -1;
		this->m_btTeam = 0xFF;
		this->m_bReward = FALSE;
		this->m_bEnterOk = FALSE;
		this->m_nPartyIdx = -1;
		this->m_nPoint = 0;
		this->m_nRoomIndex = -1;
		this->m_bInDsn = FALSE;
		memset(this->szPlayerName, 0, sizeof(this->szPlayerName));
		memset(this->szPlayerRealName, 0, sizeof(this->szPlayerRealName));
	}

	int m_nIndex;	// +0
	BYTE m_btTeam;	// +4
	BOOL m_bReward;	// +8
	BOOL m_bEnterOk;	// +12
	int m_nPartyIdx;	// +16
	int m_nPoint;	// +20
	int m_nRoomIndex;	// +24
	char szPlayerName[MAX_ACCOUNT_LEN + 1];	// +28
	char szPlayerRealName[MAX_ACCOUNT_LEN + 1];	// +39
	BOOL m_bInDsn;	// +52
};

struct DSN_PARTY	// dump room +460, 276 bytes (Clear = 140330BE0)
{
	void Clear()
	{
		this->bIsParty = false;
		this->bUse = false;
		this->nPartyNo = -1;

		for (int i = 0; i < 5; i++)
		{
			this->nUserIndex[i] = -1;
			this->nUserServerCode[i] = -1;
			this->nUserClass[i] = -1;
			this->nUserLevel[i] = 0;
		}

		memset(this->szUserID, 0, sizeof(this->szUserID));
		memset(this->szUserName, 0, sizeof(this->szUserName));
		memset(this->szUserRealName, 0, sizeof(this->szUserRealName));
		this->bRequest = false;
		this->bEntered = false;
		this->btDSNType = 0;
		this->btTeamIndex = 0xFF;
		this->nPoint = 0;
		this->nTeamUserCount = 0;
		this->btRank = 0xFF;
		this->nTotalLevel = 0;
	}

	bool bIsParty;	// +0
	bool bUse;	// +1
	int nPartyNo;	// +4
	int nUserIndex[5];	// +8 - [0] the requester (party leader or solo user)
	char szUserID[5][MAX_ACCOUNT_LEN + 1];	// +28
	char szUserName[5][MAX_ACCOUNT_LEN + 1];	// +83
	char szUserRealName[5][MAX_ACCOUNT_LEN + 1];	// +138
	int nUserServerCode[5];	// +196
	int nUserClass[5];	// +216
	int nUserLevel[5];	// +236 - level + master level
	bool bRequest;	// +256
	bool bEntered;	// +257
	BYTE btDSNType;	// +258
	BYTE btTeamIndex;	// +259
	int nPoint;	// +260
	int nTeamUserCount;	// +264
	BYTE btRank;	// +268
	int nTotalLevel;	// +272
};

struct DSN_ENTER_PLAYER_NAME	// dump room +144, 16 bytes
{
	void Clear()
	{
		this->EnteredIndex = -1;
		memset(this->PlayerName, 0, sizeof(this->PlayerName));
	}

	int EnteredIndex;
	char PlayerName[MAX_ACCOUNT_LEN + 1];
};

struct DSN_ROOM_INFO	// dump +2576 + 7120 * room
{
	void Clear()
	{
		this->btState = DSN_CUR_STATE_NONE;
		this->bGoblin = FALSE;
		this->bNotiBeforeEnterRamin5Minute = FALSE;
		this->bEntrance = FALSE;
		this->m_dwTickCount = 0;
		this->m_dwNextTimeMin = 0;
		this->m_nRemainTimeMSec = 0;
		this->m_nRemainTimeMin = 0;
		this->m_nEnventEndRemainTime = 0;
		this->m_nUserCount = 0;
		this->m_nUserCountForRewardCalc = 0;
		this->m_btDSNRound = 0;
		this->bAllKickUser = FALSE;
		memset(this->m_nTeamUserCount, 0, sizeof(this->m_nTeamUserCount));
		this->m_bGameStart = FALSE;
		this->m_bRoundBreak = FALSE;
		this->m_bWinnerResultMsgSend = FALSE;
		this->m_bResultPointSend = FALSE;
	}

	BYTE btState;	// +0
	BOOL bGoblin;	// +4
	BOOL bNotiBeforeEnterRamin5Minute;	// +8 - the doors schedule started
	BOOL bEntrance;	// +12 - doors open
	ULONGLONG m_dwTickCount;	// +16
	ULONGLONG m_dwNextTimeMin;	// +24
	int m_nRemainTimeMSec;	// +32
	int m_nRemainTimeMin;	// +36
	int m_nEnventEndRemainTime;	// +40
	int m_nUserCount;	// +44
	int m_nUserCountForRewardCalc;	// +48
	BYTE m_btDSNRound;	// +52
	BOOL bAllKickUser;	// +56
	int m_nTeamUserCount[MAX_DSN_TEAM];	// +60
	DSN_ENTER_PLAYER_NAME m_EnteredPlayerName[MAX_DSN_USER];	// +144
	DSN_PARTY m_PartyDataSave[MAX_DSN_TEAM];	// +460
	DSN_USER m_UserData[MAX_DSN_USER];	// +5980
	BOOL m_bGameStart;	// +7100
	BOOL m_bRoundBreak;	// +7104
	BOOL m_bWinnerResultMsgSend;	// +7108
	BOOL m_bResultPointSend;	// +7112
};

struct OBJECTSTRUCT;

class CDevilSquareNormal
{
public:
	CDevilSquareNormal();
	virtual ~CDevilSquareNormal();

	void Initialize_DSNSchedule();
	BOOL LoadDSNScheduleScript(char *pchFileName);
	void Initialize_DSNMonster();
	BOOL LoadDSNMonsterScript(char *pchFileName);
	BOOL DSNEventInit();

	void DSN_Run();

	BOOL CanStartDSNBattle(int nRoomIndex);
	void ClearUserData(int nRoomIndex, int nIndex);
	void DSN_ProcessInit(int nRoomIndex);
	void EndUserMove(int nRoomIndex);

	void Set_DSNState(BYTE btState, int nRoomIndex);
	void Set_DSNState_None(int nRoomIndex);
	void Set_DSNState_Ready(int nRoomIndex);
	void Set_DSNState_Playing(int nRoomIndex);
	void Set_DSNState_End(int nRoomIndex);
	void Set_DSNState_RoundBreak(int nRoomIndex);

	int GetMapNumber(int nRoomIndex);
	int GetGateNumber(int nRoomIndex);

	int SetMonster(int nRoomIndex);
	void ClearMonster(int nRoomIndex);
	void DSNMonsterRegen(OBJECTSTRUCT * lpObj);
	int GetGoblinType(int nRoomIndex);
	BOOL IsGoblinMonster(int nClass);
	void ChaosGoblinTeleport(OBJECTSTRUCT * lpObj, int aTargetIndex);

	int Enter_DSN(int nIndex, BYTE btSlotNum, int nRoomIndex);
	BOOL Leave_DSN(int nIndex, int nRoomIndex);

	BYTE Find_EmptyPartySlot(int nRoomIndex, BYTE &btSlotNum);
	BYTE Find_PartySlotForSolo(int nRoomIndex, int nUserIndex, BYTE &btSlotNum);
	BYTE Find_PartySlot(int nRoomIndex, int nPartyNumber, BYTE &btSlotNum);
	BYTE Find_EmptyUserSlotCount(int nRoomIndex);
	BYTE SetParty(int nRoomIndex, BYTE btSlotOrder, int nPartyIdx, int nUserIndex);

	int GetRoomIndex(int nUserIndex);
	BYTE GetUserTeam(int nIndex);
	int GetDsnIndex(int nRoomIndex, int nUserIndex);

	void DSNUserDie(OBJECTSTRUCT * lpObj);

	BYTE DeleteParty(int nRoomIndex, int nPartyNumber);
	BYTE DeletePartyForPartyArray(int nRoomIndex, int nArrayIndex);

	void CheckUsersOnConnect(int nRoomIndex);

	void MonsterKillPointCalc(int nIndex, int nTargetIndex, int nPoint);
	int MonsterKillPoint(OBJECTSTRUCT * lpTargetObj);

	void Send_DSN_PlayState(int nRoomIndex, BYTE btTeam);
	void SendDSNResult(int nRoomIndex);
	void SendDSNState(BYTE btDSNState, int nRoomIndex, int nIndex);

	void SearchDSNDropMonsterItem(int iMonsterIndex, int iMaxHitUserIndex);

	void CalcRank(int nRoomIndex);
	void GiveRewardItem(int nRoomIndex);
	void GD_Req_SaveDSNNormal_RewardInfomation_UBF(int nIndex);

	void KickPartyMember(int nRoomIndex, BYTE btTeamIndex);
	void KickPartyMemberWithoutMe(int nRoomIndex, BYTE btTeamIndex, int nIndex);

	void Proc_DSN(ULONGLONG dwCurTime);
	void Proc_DSNState_None(ULONGLONG dwCurTime, int nRoomIndex);
	void Proc_DSNState_Ready(ULONGLONG dwCurTime, int nRoomIndex);
	void Proc_DSNState_Playing(ULONGLONG dwCurTime, int nRoomIndex);
	void Proc_DSNState_End(ULONGLONG dwCurTime, int nRoomIndex);
	void Proc_DSNState_RoundBreak(ULONGLONG dwCurTime, int nRoomIndex);
	void Proc_NormalServer_SendNoti(ULONGLONG dwCurTime);

	void NotExistEventMapScoreZero(int nRoomIndex);

	// client head DD and the exits of a registered user
	void CGReqDSNEnter(PMSG_REQ_DSN_ENTER * lpMsg, int nIndex);
	void CGReqAcceptEnterDSN(PMSG_REQ_DSN_ACCEPTENTER * lpMsg, int nIndex);
	void LeaveWaitingDSN(int nIndex);
	void UserClose(OBJECTSTRUCT * lpObj);
	int SendDSNPartyResultMsg(int nPartyNumber, PMSG_ANS_DSN_ENTER * lpResult);
	BYTE EnterDSNCheckUser(int nIndex, int nRoomIndex);

	bool IsEnable() { return this->m_bEnable; }
	bool PanelNextOpen(int & iSec)	// window only
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		int iNow = st.wHour * 3600 + st.wMinute * 60 + st.wSecond, iBest = -1;

		for (int i = 0; i < MAX_DSN_OPEN_SCHEDULE_INFO; i++)
		{
			if (this->m_DSNOpenSchedule[i].nHour == -1 || this->m_DSNOpenSchedule[i].nMinute == -1) continue;
			int iDiff = (this->m_DSNOpenSchedule[i].nHour) * 3600 + (this->m_DSNOpenSchedule[i].nMinute) * 60 - iNow;
			if (iDiff <= 0) iDiff += 86400;
			if (iBest < 0 || iDiff < iBest) iBest = iDiff;
		}
		if (iBest < 0) return false;
		iSec = iBest;
		return true;
	}
	BYTE GetState(int nRoomIndex) { return this->m_DSRoomInfo[nRoomIndex].btState; }

private:
	void SendAllUserNotice(int iTextIndex, int iValue);
	void LogUserAndPartyData(const char * szFunc, int nRoomIndex);

	CRITICAL_SECTION m_criPartyData;	// +16
	CRITICAL_SECTION m_critUserData;	// +56
	bool m_bEnable;	// +8 - Enable (and the DSF flag of the server type event table)
	DSN_UNIT_INFO m_DSNUnitInfo[MAX_DSN_ROOM];	// +96
	DSN_TIME_RULE_INFO m_DSNTimeRuleInfo;	// +176
	DSN_EVENT_OPEN_SCHEDULE_INFO m_DSNOpenSchedule[MAX_DSN_OPEN_SCHEDULE_INFO];	// +200
	DSN_EVENT_MONSTER_RATE m_DSNEventMonsterRate[MAX_DSN_ROUND];	// +392
	DSN_MONSTER_INFO m_DSNEventMonsterInfo[MAX_DSN_ROOM][MAX_DSN_ROUND];	// +464
	DSN_MONSTER_INFO m_DSNMonsterInfo[MAX_DSN_ROOM][MAX_DSN_ROUND];	// +1520
	DSN_ROOM_INFO m_DSRoomInfo[MAX_DSN_ROOM];	// +2576
	DSN_GOBLIN_TELEPORT_RULE m_GoblinTeleportRule[MAX_DSN_TELEPORT_RULE];	// +31056
	int m_iGoblinTeleportRuleCount;
	BYTE m_btMode;	// +31104: 1 = test mode (event 2 minutes after now)
};

extern CDevilSquareNormal g_DevilSquareNormal;

#endif
