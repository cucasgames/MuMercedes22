//////////////////////////////////////////////////////////////////////
// GodOfDarkness.h
// God of Darkness boss zone of the Swamp of Darkness (map 122), dump CGodOfDarkness 140430FF0..140433080, Events\GodOfDarkness.xml.
// STANDBY -> (first user enters) STAGE1: Water Monster (AI group WaterMonster) with the Swamp Monster group -> at 8 % of the
// Water Monster life STAGE2: God of Darkness (AI group GodOfDarkness) for MainBossTime -> END: users go back after MoveTown,
// new STANDBY after a random RegenMinTime..RegenMaxTime. Up to 10 users in the zone, client 76:21 enter, 76:22..25 notices.
#ifndef GODOFDARKNESS_H
#define GODOFDARKNESS_H

#pragma once

#include <map>
#include "prodef.h"

#define GOD_OF_DARKNESS_MAP			122
#define GOD_OF_DARKNESS_MAX_USER	10
#define GOD_OF_DARKNESS_MAX_SPAWN	30
#define GOD_OF_DARKNESS_EXIT_GATE	567
#define GOD_OF_DARKNESS_SWAMP_MONSTER	790
// S22 classes791/792 are both named Swamp Summoned Beast in MonsterList.xml; regen140425D2E checks this inclusive pair.
#define GOD_OF_DARKNESS_SUMMON_BEAST_FIRST	791
#define GOD_OF_DARKNESS_SUMMON_BEAST_LAST	792
#define GOD_OF_DARKNESS_WATER_MONSTER	793
#define GOD_OF_DARKNESS_BOSS		794

enum GOD_OF_DARKNESS_STATE
{
	GOD_OF_DARKNESS_STANDBY = 0,
	GOD_OF_DARKNESS_STAGE1 = 1,
	GOD_OF_DARKNESS_STAGE2 = 2,
	GOD_OF_DARKNESS_END = 3,
};

struct GOD_OF_DARKNESS_SPAWN
{
	WORD wMonster;
	WORD wMapNumber;
	BYTE btX;
	BYTE btY;
	char btDir;
};

struct GOD_OF_DARKNESS_USER
{
	bool bUsed;
	int iIndex;
	int iClass;
};

struct OBJECTSTRUCT;

class CGodOfDarkness
{
public:
	int GetRegenRemainTime() { return this->m_iRegenRemainTime; }	// ms, LimitedUseCommand /eventinfo
	int GetState() { return this->m_iState; }	// dump 14198C07C (event panel 140622404)
	bool PanelEnabled() { return this->m_bEnable; }
	bool IsEnterable() { return this->m_bEnterable; }	// dump 14198C084 (event panel 1406223F2)
	CGodOfDarkness();
	virtual ~CGodOfDarkness();

	void Load(LPSTR szFile);
	void Run();	// every tick, dump 1404315B0
	void CGReqEnter(BYTE * aRecv, int aIndex);	// 76:21, dump 140431CB0
	void UserLeave(int aIndex);	// map change / close / death, dump 1404326A0
	bool IsZoneUser(int aIndex);	// dump 1404327C0
	bool IsZoneMonster(int iClass) { return iClass == GOD_OF_DARKNESS_SWAMP_MONSTER || iClass == GOD_OF_DARKNESS_WATER_MONSTER || iClass == GOD_OF_DARKNESS_BOSS; }
	void MonsterAttack(OBJECTSTRUCT * lpObj, int iTarget);	// AI attack element of 790 / 793 / 794, dump 140432140
	void WaterMonsterHeal(OBJECTSTRUCT * lpObj, int iHealRate);	// AI element 72, dump 1406456E0 (iHealRate: element X, percent of MaxLife)
	bool IsSummonMonster(int iIndex);	// local descriptive name for original140432ED0; registry membership only
	bool DeleteSummonMonster(int iIndex);	// a summoned Pet of Swamp died
	bool IsInZone(int x, int y) { return x >= 173 && x <= 195 && y >= 7 && y <= 30; }
	void SendState(int aIndex);	// 76:25, -1 every user of the map
	void SendSkillEffect(OBJECTSTRUCT * lpObj, int iType);	// 76:22 to the viewport (also TMonsterSkillManager, dump 14064C321)

private:
	void SetState(int iState);	// dump 140431600
	void SetStateStandby();
	void SetStateStage1();
	void SetStateStage2();
	void SetStateEnd();
	void ProcStage1();
	void ProcStage2();
	void ProcEnd();
	void CheckUsers();	// dump 140432AA0
	bool AddUser(int aIndex);	// dump 140432580
	int GetUserCount();
	void ClearUsers();
	void KickUsers();	// dump 140432950
	void SummonMonster();
	void DeleteAllSummonMonster();
	void SendStageNotice(int iMonster);	// 76:23
	void SendBossTime(int aIndex);	// 76:24
	void SendNoticeAll(int iText, const char * szName);

	bool m_bLoaded;
	bool m_bEnable;
	int m_iState;
	bool m_bEnterable;
	int m_iWaterMonsterTime;
	int m_iMainBossTime;
	int m_iMoveTownTime;
	int m_iRegenMinTime;
	int m_iRegenMaxTime;
	int m_iWaterGroup;
	int m_iSwampGroup;
	int m_iBossGroup;
	DWORD m_dwStage1Tick;
	DWORD m_dwBossTick;
	int m_iBossRemainTime;	// ms
	DWORD m_dwEndTick;
	DWORD m_dwMoveTownTick;
	int m_iRegenRemainTime;	// ms
	bool m_bRegenNoticeSent;
	DWORD m_dwKillAllTick;	// God of Darkness area skill, 0 none
	int m_iWaterAIOrder;
	int m_iSpawnCount;
	GOD_OF_DARKNESS_SPAWN m_Spawn[GOD_OF_DARKNESS_MAX_SPAWN];
	GOD_OF_DARKNESS_USER m_User[GOD_OF_DARKNESS_MAX_USER];
	std::map<int, int> m_mapSummon;	// object index -> spawn slot
	CRITICAL_SECTION m_criUser;
	CRITICAL_SECTION m_criSummon;	// protects every read/write of m_mapSummon; original has a separate registry lock
};

extern CGodOfDarkness g_GodOfDarkness;

#endif
