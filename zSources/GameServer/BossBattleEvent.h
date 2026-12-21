//////////////////////////////////////////////////////////////////////
// BossBattleEvent.h
// S22 Boss Battle Together (dump CBossBattleEvent, BossBattleEvent.cpp 1402C32E0..1402C6500, Events\BossBattleTogether.xml):
// scheduled event on map 139 (entry gate 681, ticket (20,109)), 2 random bosses, the damage done to them is ranked and the
// rewards of the 3 missions go to the Gremory Case
#ifndef BOSSBATTLEEVENT_H
#define BOSSBATTLEEVENT_H

#include "prodef.h"
#include <vector>

#define BOSSBATTLE_MAP				139
#define BOSSBATTLE_ENTER_GATE		681
#define BOSSBATTLE_EXIT_GATE		17
#define BOSSBATTLE_MAX_USER			100
#define BOSSBATTLE_MAX_BOSS			2
#define BOSSBATTLE_TICKET			ITEMGET(20,109)
#define BOSSBATTLE_ENTRY_PASS		ITEMGET(13,479)	// extra entry over the daily limit
#define BOSSBATTLE_EVENT_TYPE		8	// event state type (90:00)

enum BOSSBATTLE_STATE	// dump 1402C4330
{
	BOSSBATTLE_STATE_NONE = 0,
	BOSSBATTLE_STATE_CLOSED = 1,	// waiting the schedule, entry open ToOpen seconds before the start
	BOSSBATTLE_STATE_READY = 2,
	BOSSBATTLE_STATE_PLAYING = 3,
	BOSSBATTLE_STATE_END = 4,
};

enum BOSSBATTLE_MISSION	// BossBattleTogether.xml RewardList Mission
{
	BOSSBATTLE_MISSION_DAMAGE = 0,	// DamageToSuccess reached
	BOSSBATTLE_MISSION_TOP_DAMAGE = 1,
	BOSSBATTLE_MISSION_LAST_HIT = 2,
	BOSSBATTLE_MAX_MISSION = 3,
};

struct BOSSBATTLE_SCHEDULE
{
	int iYear;
	int iMonth;
	int iDay;
	int iDayOfWeek;	// 1 = Sunday
	int iHour;
	int iMinute;
	int iSecond;
};

struct BOSSBATTLE_REWARD
{
	bool bLoaded;
	int iItemCode[3];
	int iCount[3];
};

struct BOSSBATTLE_USER	// 24 bytes in the dump (CBossBattleEvent +88)
{
	int iIndex;
	int iLevel;
	int iDamage;	// Accumulated damage, capped at 2,000,000,000; transmitted as int32 in rankings.
	bool bLastHit;
	time_t tSuccess;	// time DamageToSuccess was reached
};

#pragma pack (1)
struct PMSG_ANS_BOSSBATTLE_ENTER	// C1 71:FB, 8 bytes (dump GCAnsBossBattleEventEnter)
{
	PBMSG_HEAD2 h;
	int iResult;	// 4 - 0 ok, -1 gate, -2 user list, -3 entry closed, -4 state, -5 max user, -6 no 4th class, -7 zen,
					// -8 PK / self defense, -9 ticket, -10 personal store, -11 entry count not loaded, -12 entry limit
};

struct PMSG_BOSSBATTLE_RANKING	// C1 71:00, 100 bytes (dump 1402C5590)
{
	PBMSG_HEAD2 h;
	int iBossClass1;	// 4
	int iBossIndex1;	// 8
	float fBossMaxLife1;	// 12
	float fBossLife1;	// 16
	int iBossClass2;	// 20
	int iBossIndex2;	// 24
	float fBossMaxLife2;	// 28
	float fBossLife2;	// 32
	int iRank;	// 36
	char szTopName[MAX_ACCOUNT_LEN + 1];	// 40
	char szPrevName[MAX_ACCOUNT_LEN + 1];	// 51
	char szName[MAX_ACCOUNT_LEN + 1];	// 62
	char szNextName[MAX_ACCOUNT_LEN + 1];	// 73
	int iTopDamage;	// 84
	int iPrevDamage;	// 88
	int iDamage;	// 92
	int iNextDamage;	// 96
};

struct PMSG_BOSSBATTLE_RESULT	// C1 71:12, 52 bytes (dump GCAnsBossBattleEventResult 1402C59B0)
{
	PBMSG_HEAD2 h;
	BYTE btPad[4];
	int iDamage;	// 8
	BYTE btPad2[4];
	char szTopDamageName[MAX_ACCOUNT_LEN + 1];	// 16
	char szName[MAX_ACCOUNT_LEN + 1];	// 27
	char szLastHitName[MAX_ACCOUNT_LEN + 1];	// 38
	BYTE btPad3[3];
};

struct PMSG_BOSSBATTLE_NOTICE	// C1 92, 4 bytes (dump 1402C5550)
{
	PBMSG_HEAD h;
	BYTE btCode;	// 3 - 30 entry closing, 31 ready, 32 start, 33 failed, 34 closing, 35 playing
};

#pragma pack ()

class CBossBattleEvent
{
public:
	CBossBattleEvent();
	virtual ~CBossBattleEvent();

	void Load(LPSTR szFile);
	void Init();
	void Run();
	int GetState() { return this->m_iState; }	// BOSSBATTLE_STATE
	bool PanelEnabled() { return this->m_bEnable; }
	bool PanelNextOpen(int & iSec)	// window only
	{
		time_t tNow = time(NULL);
		time_t tNext = this->GetNextStartTime(tNow);
		if (tNext <= tNow) return false;
		iSec = (int)(tNext - tNow);
		return true;
	}

	void CGReqEnter(int aIndex);
	// gObjLifeCheck supplies signed 64-bit damage; the event score and ranking packet stay capped int32.
	void OnDamage(int aIndex, int iTargetIndex, INT64 iDamage);
	void OnMonsterDie(int aIndex, int iTargetIndex);
	int LeaveUser(int aIndex);
	bool IsEventUser(int aIndex) { return this->GetUserSlot(aIndex) != -1; }
	int GetRemainMinutes();	// dump 1402C6500: minutes until the entry opens, or until the next scheduled start
	int GetToStart() { return this->m_iToStart; }	// <Time> minutes, sent in FA:A1
	int GetPlayDuration() { return this->m_iPlayDuration; }
	int GetToClose() { return this->m_iToClose; }

private:
	void SetState(int iState);
	void SetStateClosed();
	void SetStateReady();
	void SetStatePlaying();
	void SetStateEnd();
	void SyncStartTime();
	time_t GetNextStartTime(time_t tNow);	// the nearest start of the schedule after tNow, 0 if none
	bool TickSecond(int & iSeconds);
	void ClearUsers();
	void ClearMonster();
	void PickBosses();
	bool SetMonster();
	bool SetBossPosition(int iIndex);
	bool IsBossAlive();
	int AddUser(int aIndex);
	int GetUserSlot(int aIndex);
	int GetMissionUser(int iMission);
	void SortUsers(std::vector<BOSSBATTLE_USER *> & vtUsers);
	void SendNotice(BYTE btCode);
	void SendRanking();
	void SendResult();
	void GiveRewards();
	void GiveReward(int aIndex, int iMission);
	void SendEventState(int aIndex, BYTE btState);
	void BroadcastEventState(BYTE btState);

	bool m_bEnable;
	int m_iToOpen;
	int m_iToStart;
	int m_iPlayDuration;
	int m_iToClose;
	int m_iEnterMoney;	// dump +48, not in the xml
	int m_iMaxUser;
	int m_iDamageToSuccess;
	std::vector<BOSSBATTLE_SCHEDULE> m_vtSchedule;
	BOSSBATTLE_REWARD m_Reward[BOSSBATTLE_MAX_MISSION];

	int m_iState;
	int m_iUserCount;
	BOSSBATTLE_USER m_User[BOSSBATTLE_MAX_USER];
	bool m_bSuccess;
	bool m_bEntryOpen;
	int m_iMissionUser[BOSSBATTLE_MAX_MISSION];
	int m_iBossClass[BOSSBATTLE_MAX_BOSS];
	int m_iBossIndex[BOSSBATTLE_MAX_BOSS];
	__int64 m_i64Remain;	// seconds
	DWORD m_dwTick;
};

extern CBossBattleEvent g_BossBattleEvent;

#endif
