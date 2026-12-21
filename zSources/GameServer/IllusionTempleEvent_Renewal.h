//////////////////////////////////////////////////////////////////////
// IllusionTempleEvent_Renewal.h
#ifndef ITR_EVENT_H
#define ITR_EVENT_H

#include "IllusionTempleProcess_Renewal.h"
#include "EventSchedule.h"
#include "user.h"
#include <list>

#define MAX_ITR_NPC_POSITION		55	// dump Load_ITR_NPC_Position 1404C0D60 / AddNpcPosNum 1404C1CA0 (0x37 entries)
#define MAX_ITR_MONSTER_POSITION	160	// dump Load_ITR_Monster_Position 1404C0F80 / AddMonsterPosNum 1404C1D70 (0xA0 entries)
#define MAX_ITR_TEMPLE_MONSTER		32	// dump AddITRMonsterInfo 1404D0E70: monsters of one temple

// S22 IllusionTemple_Renewal_NPC.xml <NPC> / IllusionTemple_Renewal_Monster.xml <Monster> (dump: 8 bytes, map as WORD)
struct ITR_NPC_POSITION
{
	WORD wNpcType;
	WORD wMapNumber;	// Native config record+2; validate45..49 before the BYTE process API.
	BYTE byDistance;
	BYTE byX;
	BYTE byY;
	BYTE byDir;
};

struct _ITR_STARTTIME
{
	BYTE nHour;
	BYTE nMin;
	EVENT_SCHEDULE_DATE Date;	// S22 Year/Month/Day/DayOfWeek/Second
};

#pragma once
class CIllusionTempleEvent_Renewal
{
public:
	CIllusionTempleEvent_Renewal();
	virtual ~CIllusionTempleEvent_Renewal();

	int ITR_EventInit();
	int Load_ITR_EventInfo();
	void Load_ITR_NPC_Position(char* filename);
	void Load_ITR_Script(char* filename);
	void ITR_NPC_Add();

	void ITR_Run();

	void SetRelicsInventoryPos(BYTE btMapNumber, int aIndex, BYTE btPos);
	void SendRelicsUserInfo(OBJECTSTRUCT* lpObj);

	int Enter_ITR(int aIndex, BYTE byTempleIndex, BYTE bySlotNum);
	int Leave_ITR(int aIndex, BYTE btMapNumber);

	void ActRelicsGetOrRegister(OBJECTSTRUCT *lpNpc, OBJECTSTRUCT *lpObj, BYTE byMapNumber, BYTE byPrePacket, BYTE byAct, WORD wNpcType);
	void CancleStoneState(WORD wNpcType, BYTE byState, BYTE mapnumber);
	void DropRelicsItem(BYTE btMapNumber, int nIndex);

	BYTE GetIllusionTempleState(BYTE btMapNumber);
	void AddNpcPosNum();
	void AddMonsterPosNum();
	void ResetPosNum();

	BYTE GetUserTeam(BYTE btMapNumber, int nIndex);
	void SetStatusRegenTime(BYTE btMapNumber);

	void ITR_USeSkill(int iIndex, WORD MagicNumber, int wTargetObjIndex, BYTE btDis);
	void EventSkillProc(OBJECTSTRUCT* lpObj);

	void IllusionTempleUserDie(OBJECTSTRUCT *lpObj);
	void IllusionTempleUserDieRegen(OBJECTSTRUCT *lpObj);

	void SetMirageIndex(int nIndex);

	BOOL CheckWearingMOPH(int nUserIndex);
	BOOL CheckChangeRing(int nType);
	BOOL CheckRelics(int nIndex);
	void ReqEventReward(int nIndex);

	int GetRemainTime();

	BOOL CheckSkillProdection(int iIllusionTempleIndex, BYTE btMapNumber);
	BOOL CheckSkillRestraint(int iIllusionTempleIndex, BYTE btMapNumber);
	bool IsCanEnterTiming();
	void IncreaseKillCount(int nIndex, BYTE byMapNumber, BYTE byObjectType);

	int CheckEnterLevel(int nIndex);
	int m_iEntryLevelCount;	// Loaded S22 EntryLevel::Temple rows; at most five active temples.
	int m_iEntryMinLevel[6];
	int m_iEntryMaxLevel[6];

	BYTE Find_EmptySlot(int PartyIndex, BYTE &byEmptySlot, int nEnterIllusionIndex);
	BYTE Update_PartyInfo(BYTE byMapNumber, BYTE bySlotNumber, int PartyIndex, int nUserIndex);
	BYTE Delete_PartyInfo(int nPartyIndex);
	BYTE Find_ExistingPartyInfo(int partyinfo, BYTE &byMapNum, BYTE &bySlotNum);

	void Load_ITR_Monster_Position(char * filename);	// dump: [ ITR ] IllusionTemple_Renewal_Monster.xml
	void SetEventEnable(BOOL bEnable) { this->m_bITR_Event = bEnable; }
	bool IsEventEnable() { return this->m_bITR_Event; }
	BYTE PanelState() { return this->m_cITR_Proc[0].GetIllusionTempleState(); }
	bool PanelNextOpen(int & iSec)	// window only: seconds to the next scheduled start
	{
		int iHour = 0, iMin = 0;
		return m_lstALLITR_TIME.empty() == false && EventScheduleFindNext(m_lstALLITR_TIME, &_ITR_STARTTIME::nHour, &_ITR_STARTTIME::nMin, 0, iSec, iHour, iMin);
	}

	int m_nITROpenTime;
	int m_nITRReadyTime;
	int m_nITRPlayTime;
	int m_nITREndTime;
	int m_iITR_MinUserInParty;
	int m_iITR_StatueSpawnRateReductionPerPoint;	// S22
	bool m_bITR_SaveRankingPoint;	// S22: BD:03 to the ExDataServer at the result (IGC_SaveIllusionTempleRanking)
	bool m_bITR_AlternativeMode;	// S22: users enter alone, the two parties are formed when the game starts
	int m_iITR_WinContributeReward;	// S22: gens contribution of the winners (dump DropITR_RewardBox)
	bool m_bITR_SpawnMonster;	// S22: monsters of IllusionTemple_Renewal_Monster.xml during the game
	ITR_NPC_POSITION m_ITR_Monster[MAX_ITR_MONSTER_POSITION];	// IllusionTemple_Renewal_Monster.xml (checked by AddMonsterPosNum)
	int m_iITR_MonsterCount;
	bool m_bITR_RequireInvitation;	// S22, AlternativeMode only
	std::list<_ITR_STARTTIME> m_lstALLITR_TIME;

private:
	// Local SDK parse results: failed reload cannot keep old enabled data.
	bool m_bNpcLoaded;
	bool m_bMonsterLoaded;
	bool m_bScriptLoaded;

	CIllusionTempleProcess_Renewal m_cITR_Proc[6];
	int m_nMirageIndex;
	int m_bITR_Event;
	ITR_NPC_POSITION m_ITR_NPC[MAX_ITR_NPC_POSITION];
	int m_iITR_NPCCount;	// loaded entries of IllusionTemple_Renewal_NPC.xml
};

extern CIllusionTempleEvent_Renewal g_IT_Event;

#endif

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

