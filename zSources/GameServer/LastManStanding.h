//////////////////////////////////////////////////////////////////////
// LastManStanding.h
// S22 CLastManStanding (dump 1404F97B0..1404FCAC0, Events\LastManStanding.xml): up to 20 rooms by level / resets /
// grand resets, registration at the NPC (party, same IP / HWID, item, zen), the rooms run the schedule together:
// registration (Time minutes), start notice (players moved to the reborn area of the room), battle (Duration minutes)
// until one player is left or the time is over, then the rewards (EventBag in the Gremory Case and Gens contribution
// by score range, winner or looser) and back to town after TownSpawn seconds. Damage between the players of a room is
// reduced (DamageReduction, by kill score with DRMultiplyByKillPoint, never below DamageReductionLimit). Each player
// that leaves goes to the event ranking of the ExDataServer (BD:04).
#ifndef LASTMANSTANDING_H
#define LASTMANSTANDING_H

#pragma once

#include "prodef.h"
#include "user.h"

#define LMS_MAX_ROOMS			20
#define LMS_MAX_USER_PER_ROOM	50
#define LMS_MAX_REWARD			50
#define LMS_GATE_TOWN			17

enum LMS_STATE
{
	LMS_STATE_NONE = 0,
	LMS_STATE_REG_OPEN = 1,
	LMS_STATE_START_NOTICE = 2,
	LMS_STATE_BATTLE = 3,
	LMS_STATE_END = 4,
};

struct LMS_USER	// 16 bytes in the dump
{
	int iIndex;	// 0 = free
	int iScore;	// kills
	bool bWinner;
	bool bRewarded;	// +9, never set in the dump
	int iDeaths;
};

struct LMS_ROOM	// 80 bytes in the dump
{
	int iState;
	int iKickDieCount;
	int iDamageReduction;
	bool bDRMultiplyByKillPoint;
	BYTE btX1, btY1, btX2, btY2;	// room (cage) area
	BYTE btRebornX1, btRebornY1, btRebornX2, btRebornY2;
	int iMinLevel;
	int iMaxLevel;
	int iMinReset;
	int iMaxReset;
	int iMinGrandReset;
	int iMaxGrandReset;
	int iRegCount;
	int iLiveCount;
	LMS_USER User[LMS_MAX_USER_PER_ROOM];
};

struct LMS_REWARD	// RewardSettings::Room::Reward
{
	int iMinScore;
	int iMaxScore;
	int iLooserEventBagID;
	int iWinnerEventBagID;
	int iLooserCP;
	int iWinnerCP;
};

#pragma pack (1)
struct PMSG_REQ_LMS_RANKING_SAVE	// C1 BD:04, 48 bytes to the ExDataServer (dump 1404FB960)
{
	PBMSG_HEAD2 h;
	char szAccountID[MAX_ACCOUNT_LEN + 1];	// 4
	char szName[MAX_ACCOUNT_LEN + 1];	// 15
	BYTE btPad[2];
	int iServerCode;	// 28
	int iDbClass;	// 32
	int iScore;	// 36
	int iDeaths;	// 40
	int iWinner;	// 44
};
#pragma pack ()

class CLastManStanding
{
public:
	bool PanelEnabled() { return this->m_bEnable; }
	bool PanelNextOpen(int & iSec)	// window only
	{
		SYSTEMTIME st;
		GetLocalTime(&st);
		int iNow = st.wHour * 3600 + st.wMinute * 60 + st.wSecond, iBest = -1;

		for (size_t i = 0; i < this->m_vtStartTime.size(); i++)
		{
			int iDiff = (this->m_vtStartTime[i].first) * 3600 + (this->m_vtStartTime[i].second) * 60 - iNow;
			if (iDiff <= 0) iDiff += 86400;
			if (iBest < 0 || iDiff < iBest) iBest = iDiff;
		}
		if (iBest < 0) return false;
		iSec = iBest;
		return true;
	}
	CLastManStanding();
	virtual ~CLastManStanding();

	void LoadConfig(LPSTR lpszFileName);
	void Init();
	void SpawnRegNPC();
	void Run();	// dump 1404FAC40 (TimerProcQueue)

	bool IsRegNpc(int aIndex) { return aIndex == this->m_iRegNpcIndex; }	// dump 1404FA700
	bool NpcTalk(LPOBJ lpNpc, LPOBJ lpObj);	// dump 1404FC0A0
	void UserQuit(int aIndex);	// dump 1404FAA30 (gObjGameClose)
	void UserDie(int aIndex, int aKillerIndex);	// dump 1404FB680
	bool KickCheck(int aIndex);	// dump 1404FB840 (gObjSetState)
	void RegenUser(int aIndex);	// dump 1404FC3C0 (gObjSetState)

	bool IsOnEventMap(int aIndex);	// dump 1404FBEF0
	bool IsRegistered(int aIndex);	// dump 1404FBF30
	int GetUserState(int aIndex);	// dump 1404FBF70: state of the room of the player
	bool IsInRoomArea(int aIndex);	// dump 1404FC570: in the area of a room on the event map
	bool IsBattle(LPOBJ lpObj, LPOBJ lpTargetObj);	// both registered in a room area, the damage reduction applies
	int GetDamageReduction(int aIndex);	// dump 1404FC890, % of the damage that stays
	int GetMapNumber() { return this->m_iMapNumber; }	// dump 14032E8B0
	bool IsAnyRoomActive();	// dump 1404FA710: a room with state >= 1

private:
	bool IsEnable();	// dump 1404FA580
	bool UpdateTime();	// dump 1404FAB70
	int FindRoom(LPOBJ lpObj);	// dump 1404FBFC0
	int AddUser(int aIndex);
	void DelUser(int aIndex);	// dump 1404FA850
	void SetState(int iRoom, int iState) { this->m_Room[iRoom].iState = iState; }
	void ProcNone(int iRoom);	// dump 1404FAD50
	void ProcRegOpen(int iRoom);	// dump 1404FAE70
	void ProcStartNotice(int iRoom);	// dump 1404FAFB0
	void ProcBattle(int iRoom);	// dump CLastManStanding::Run 1404FB0D0
	void ProcEnd(int iRoom);	// dump 1404FB310
	void MoveAllUser(int iRoom);	// dump 1404FB3B0
	void EndEvent(int iRoom);	// dump 1404FB930
	void ClearRoom(int iRoom);	// dump 1404FB550
	void KickOutOfCage();	// dump 1404FC600
	void RewardUser(const LMS_USER & User, int iRoom);	// dump 1404FBB60
	void GDReqSaveRanking(int aIndex, int iScore, int iDeaths, int iWinner);	// dump 1404FB960
	void SendNoticeToAll(int iTextID, ...);
	void SendRegNoticeToAll(int iTextID);	// texts 357 / 358 / 359 with the registration time and map name of each language
	bool IsTimeOver();	// dump 1404FC7B0
	int GetBestScoreUser(int iRoom);	// dump 1404FC7E0

	bool m_bEnable;
	bool m_bAllowSameIPUser;
	bool m_bAllowSameHWIDUser;
	int m_iDuration;	// minutes
	int m_iTownSpawn;	// seconds
	int m_iMapNumber;
	int m_iRegTime;	// minutes
	int m_iNPCIndex;
	int m_iRegMapNumber;
	int m_iRegX;
	int m_iRegY;
	int m_iRegDir;
	int m_iMinPlayers;
	int m_iMaxPlayers;
	bool m_bReqSpecialItem;
	int m_iItemCount;
	int m_iItemCode;
	int m_iItemLevel;
	int m_iReqMoney;
	bool m_bRewardOnTimeOver;
	int m_iMaxUsersToReward;
	bool m_bBestScoreWinner;
	int m_iDamageReductionLimit;

	LMS_ROOM m_Room[LMS_MAX_ROOMS];
	int m_iRoomCount;
	LMS_REWARD m_Reward[LMS_MAX_ROOMS][LMS_MAX_REWARD];
	std::vector<std::pair<BYTE, BYTE> > m_vtStartTime;	// hour, minute

	int m_iRegNpcIndex;
	bool m_bStarted;
	int m_iCurrentMinute;	// hour * 60 + minute
	int m_iStartMinute;
	ULONGLONG m_dwEndTick;
};

extern CLastManStanding g_LastManStanding;

#endif
