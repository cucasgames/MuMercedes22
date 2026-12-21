//////////////////////////////////////////////////////////////////////
// user.cpp
// ------------------------------
// Decompiled by Deathway
// Date : 2007-05-09
// ------------------------------
// GS-N 0.99.60T 0x004B1200
/*	GS-N	1.00.18	JPN	0x004CF4C0	-	Completed
	void gObjSpriteDamage(LPOBJ lpObj, int damage)	-	Wierd Compilation - Status OK
	void gObjTradeCancel(int aIndex)	-	Wierd Compilation - Status OK
	BOOL gObjJoominCheck(int aIndex, char* szInJN)	-	strcmpi comflict symbols
	void SkillFrustrum()	-	Wrong Symbol NAmes of the zzmath functions
*/
#include "stdafx.h"
#include "LoginQueue.h"
#include "CustomBuffSystem.h"
#include "EGSetBonus.h"
#include "ItemUpgradeRestriction.h"
#include "UseItemSystem.h"
#include "IceWindValley.h"
#include "NoticeSystem.h"
#include "ConfusionStone.h"
#include "MonsterSoul.h"
#include "CoreMagriffi.h"
#include "Ferea.h"
#include "NixiesLake.h"
#include "Labyrinth.h"
#include "CAntiAFK.h"
#include "QuestSystem.h"
#include "ClassQuestZone.h"
#include "HarmonyOptionRenewal.h"
#include "InstanceSystem.h"
#include "SkillTree4th.h"
#include "WingVoucherMng.h"
#include "WingGradedOption.h"
#include "EarringAttribute.h"
#include "LevelUpCompensation.h"
#include "LevelUpReward.h"
#include "BlessingBoxEvent.h"
#include "GodOfDarkness.h"
#include "MuHelperPlus.h"
#include "RegenSpawnZone.h"
#include "MonsterRegenSpanTime.h"
#include "MapPenalty.h"
#include "FormulaData.h"
#include "AnniversaryEvent.h"
#include "PlayTimeEvent.h"
#include "ItemDropControl.h"
#include "user.h"
#include "AbilityCard.h"
#include "BossBattleEvent.h"
#include "MonsterKillCount.h"
#include "TLog.h"
#include "LogToFile.h"
#include "GameServer.h"
#include "GameMain.h"
#include "DoppelGanger.h"
#include "MapServerManager.h"
#include "gObjMonster.h"
#include "EvoMon.h"
#include "ObjCalCharacter.h"
#include "ObjUseSkill.h"
#include "DarkSpirit.h"
#include "DSProtocol.h"
#include "DevilSquare.h"
#include "protocol.h"
#include "ImperialGuardian.h"
#include "MonsterAttr.h"
#include "SendNPCInfo.h"
#include "ChaosBox.h"
#include "PacketChecksum.h"
#include "QuestInfo.h"
#include "EledoradoEvent.h"
#include "TNotice.h"
#include "GMMng.h"
#include "MonsterStatCalc.h"
#include "zzzmathlib.h"
#include "Gate.h"
#include "ObjAttack.h"
#include "SProtocol.h"
#include "MultiAttackHAckCheck.h"
#include "BattleSoccer.h"
#include "BattleSoccerManager.h"
#include "TUnion.h"
#include "TMonsterAIElement.h"
#include "winutil.h"
#include "Weapon.h"
#include "CrywolfSync.h"
#include "Kanturu.h"
#include "CashShop.h"
#include "Mercenary.h"
#include "KalimaGate.h"
#include "KanturuBattleUserMng.h"
#include "Guardian.h"
#include "MoveCommand.h"
#include "StatMng.h"
#include "SetItemOption.h"
#include "SkillAdditionInfo.h"
#include "PeriodItemEx.h"
#include "ItemAddOption.h"
#include "TMonsterSkillManager.h"
#include "IllusionTempleEvent_Renewal.h"
#include "IllusionTempleLeagueEvent.h"
#include "BuffEffect.h"
#include "BuffEffectSlot.h"
#include "MasterSkillSystem.h"
#include "PentagramMixSystem.h"
#include "MasterLevelSkillTreeSystem.h"
//Added by HermeX
#include "Crywolf.h"
#include "CrywolfStatue.h"
#include "CrywolfAltar.h"
#include "LifeStone.h"
#include "GuardianStatue.h"
#include "CannonTower.h"
#include "CastleCrown.h"
#include "CastleCrownSwitch.h"
#include "CastleSiegeSync.h"
#include "Raklion.h"
#include "RaklionUtil.h"
#include "RaklionBattleUserMng.h"
#include "RaklionMonsterMng.h"
#include "ItemSocketOptionSystem.h"
#include "ChaosCastle.h"
#include "configread.h"
#include "LastManStanding.h"
#include "EDSProtocol.h"
#include "MapAttribute.h"
#include "GensSystem.h"
#include "NewPVP.h"
#include "VipSys.h"
#include "ExpManager.h"
#include "LuckyItemManager.h"
#include "PentagramSystem.h"
#include "WingCoreSystem.h"
#include "ArtifactSystem.h"
#include "MuunSystem.h"
#include "ChaosCastleFinal.h"// directions
#include "MuRummyMng.h"
#include "MineSystem.h"
#include "Shop.h"
#include "PersonalStore.h"
#include "LargeRand.h"
#include "AcheronGuardianEvent.h"
#include "ItemOptionTypeMng.h"
#include "BonusEvent.h"
#include "DevilSquareFinal.h"
#include "DevilSquareNormal.h"
#include "BotSystem.h"
#include "OfflineLevelling.h"
#include "ItemRestriction.h"
#include "StarterInventory.h"
#include "StaticOptionSystem.h"
#include "LuaPlugin.h"
#include "EventMapPoint.h"
#include "ResetSystem.h"
#include "ResetCommand.h"
#include "PathSystem.h"
#include "BondSkill.h"
#include "CoinStealSystem.h"
#include "CharacterStatInfo.h"
#include "CollectItemCount.h"
#include "ItemAutoExchange.h"
#include "LegendaryItem.h"

inline bool ObjectMaxRange(int Index)
{
	if (Index < 0 || Index > g_ConfigRead.server.GetObjectMax() - 1)
		return false;

	return true;
}

// dump 140430CC0: aIndex is a summoned-monster slot of gObj ([ObjectMaxMonster, ObjectStartUserIndex), as gObjAddCallMon)
bool gObjIsCallMonIndex(int aIndex)
{
	return aIndex >= g_ConfigRead.server.GetObjectMaxMonster() && aIndex < g_ConfigRead.server.GetObjectStartUserIndex();
}

USER_DATA::USER_DATA()
{
	InitializeCriticalSection(&this->AgiCheckCriti);
	InitializeCriticalSection(&this->m_OverlapItemCriti);
	this->m_pCMuRummyInfo = new CMuRummyInfo;
	this->m_lpImperialGuardian = new CImperialGuardianInfo;	// dump USER_DATA ctor 140651E90

	g_ArtifactSystem.ClearPage(&this->m_ArtifactPage);	// dump 140652416: the board starts cleared (slots 0xFF) before Init

	this->Init();
}

USER_DATA::~USER_DATA()
{
	DeleteCriticalSection(&this->AgiCheckCriti);
	DeleteCriticalSection(&this->m_OverlapItemCriti);

	if (this->m_pCMuRummyInfo != NULL)
	{
		delete this->m_pCMuRummyInfo;
		this->m_pCMuRummyInfo = NULL;
	}

	if (this->m_lpImperialGuardian != NULL)
	{
		delete this->m_lpImperialGuardian;
		this->m_lpImperialGuardian = NULL;
	}

}

void USER_DATA::Init(bool VipReset)
{
	memset(this->m_RealNameOfUBF, 0, sizeof (this->m_RealNameOfUBF));
	memset(this->GuildName, 0, sizeof (this->GuildName));
	this->GuildNumber = 0;
	this->iGuildUnionTimeStamp = 0;
	this->lpGuild = NULL;	
	this->GuildStatus = -1;
	this->SantaCount = 0;
	this->RegisterdLMS = 0;
	this->RegisteredLMSRoom = -1;
	this->MoveGate = -1;
	g_kJewelOfHarmonySystem.InitEffectValue(&this->m_JewelOfHarmonyEffect);
	g_kItemSystemFor380.InitEffectValue(&this->m_ItemOptionExFor380);
	this->m_iResets = 0;
	this->m_iCustomBuffRange = -1;	// dump 1406538EE
	this->m_iCustomMapStayTime = 0;
	this->m_iCustomBuffDmgIncPvP = 0;
	this->m_iCustomBuffDmgIncPvE = 0;
	this->m_iCustomBuffDefInc = 0;
	this->m_iCustomBuffHPInc = 0;
	this->m_iDailyResets = 0;
	this->m_i64PkClearEpoch = 0;	// dump 140653364
	this->m_btValueLimitKind = 0;
	this->m_iValueLimit = 0;
	this->m_iFruitAddPoint = 0;
	this->m_bOpenHuntingLog = false;
	this->m_iStatGP = 0;
	this->m_iStatCoin = 0;
	this->m_i4thSkillPoint = 0;
	this->m_i4thSkillPointUsed = 0;	// dump 1406531E0
	this->m_wAddStrength = 0;
	this->m_wAddDexterity = 0;
	this->m_wAddVitality = 0;
	this->m_wAddEnergy = 0;
	this->m_wAddLeadership = 0;
	this->m_iGrandResets = 0;
	memset(this->m_iGrandResetReward, 0, sizeof(this->m_iGrandResetReward));
	this->m_bShopCommand = false;
	this->m_iMonStat = 0;
	this->m_iPCR = 0;
	this->m_iLVLB = 0;
	this->m_iBuffSavedDefense = 0;
	this->m_iEGSetBonusScore = 0;
	this->m_iAge = 0;
	this->m_iCJL = 0;
	this->m_btStarterInventory = 0;
	this->m_btWingCoreType = 0;
	this->m_btWingCoreLevel = 0;
	this->m_i64LastFreePotionUseTime = 0;
	this->m_btWingVoucherPos = 0xFF;
	this->m_iLastUseSkill = 0;
	this->m_iBloodSkillCount = 0;
	this->m_iRunePhraseCount = 0;
	memset(this->m_fAbilityCardOption, 0, sizeof(this->m_fAbilityCardOption));
	this->m_btExtraAbilityNuke = 0;
	this->m_btExtraAbilityBolt = 0;
	this->m_btExtraAbilityWideArea = 0;
	this->m_dwMagicCircleTime = 0;
	this->m_iMagicCircleSkill = 0;
	this->m_iMagicCircleIndex = -1;
	this->m_bUserWatchTrace = false;	// dump 14065340C
	this->m_fBerserkerMagicDamage = 0.0f;
	this->m_fBerserkerAttackSpeed = 0.0f;
	this->m_fDarknessCurseDamage = 0.0f;
	this->m_fDarknessDefense = 0.0f;
	this->m_btSetSkillAttackAdd = 0;
	this->m_btSetSkillDefenseAdd = 0;
	this->m_btSetSkillBlessAdd = 0;
	this->m_wSetSolidProtectionAttack = 0;
	this->m_wSetSolidProtectionLife = 0;
	this->m_wSetHealAdd = 0;
	this->m_wSetPartyHealAdd = 0;
	this->m_wSetOpAddDefense2 = 0;
	this->m_wSetOpAddMagic = 0;
	this->m_wSetOpAddMagicCurse = 0;
	this->m_btSetOpTripleDamage = 0;
	this->m_wSetSolidProtectionDefense = 0;
	this->m_wSetExtraCriticalRate = 0;
	this->m_wSetExtraExcellentRate = 0;
	this->m_wSetExtraDoubleRate = 0;
	this->m_wSetExtraAdditionalRate = 0;
	this->m_wSetExtraAttack = 0;
	this->m_wSetExtraDefense = 0;
	this->m_wSet4thSkillDamage = 0;
	this->m_wSet5thSkillDamage = 0;
	this->m_wSetElementalBuffAdd = 0;
	this->m_wChannelMoveArea = 0xFFFF;
	this->m_btChannelMoveX = 0xFF;
	this->m_btChannelMoveY = 0xFF;
	this->m_iChannelMoveData = -1;
	this->m_dwChannelChangeTick = 0;
	memset(this->m_iLegendaryExtraAttack, 0, sizeof(this->m_iLegendaryExtraAttack));
	this->m_wLegendaryElementalDefense = 0;
	this->m_wLegendaryObsidian = 0;
	this->m_btGuildBuffStatus = 0;	// dump 140653D72
	this->m_sGuildBuffLevel = 0;
	this->m_btGuildBuffExp = 0;
	this->m_wPlayGuideLv = 0;
	this->m_iCharacterDbNumber = 0;
	this->m_i64ImperialGuardianTalkTick = 0;
	this->m_bIceWindHidden = false;
	this->m_bCharacterItemDropLoaded = false;
	this->m_mapCharacterItemDrop.clear();
	this->m_bEventMapEnterLoaded = false;
	memset(this->m_btEventMapEnterCount, 0, sizeof(this->m_btEventMapEnterCount));
	this->m_iEventMapPoint = 0;	// dump 140652A00
	this->m_mapMonsterKillCount.clear();
	this->m_mapMuQuest.clear();
	this->m_bMuQuestLoaded = false;
	this->m_i64MuQuestCheckTick = 0;
	this->m_wMuQuestMove = 0;
	this->m_bGuideQuestMove = false;
	this->m_mapGuideQuest.clear();
	this->m_bGuideQuestLoaded = false;
	this->m_wGuideQuestCurrent = 0;
	this->m_bDeathExpLoaded = false;
	this->m_iDeathExpCount = 0;
	memset(this->m_DeathExp, 0, sizeof(this->m_DeathExp));
	for (int i = 0; i < MAX_HUNTING_RECORD_DATA; i++)
	{
		this->m_HuntingRecordData[i].Clear();
		this->m_HuntingRecordAccrueData[i].Clear();
	}
	this->m_HuntingRecordCacheData.Clear();
	this->m_btHuntingRecordInfoUserOpen = 0xFF;
	this->m_bHuntingRecordWndOpen = false;
	this->m_wHuntingRecordReqMapIndex = 0;
	this->m_wHuntingRecordWndOpenMapIndex = 0;
	this->m_bHuntingRecordMacroStart = false;
	this->m_iHuntingRecordSecond = 0;
	this->m_ui64HuntingRecordTickStart = 0;
	this->m_ui64HuntingRecordTickProcess = 0;
	this->m_bMonsterKillCountLoaded = false;
	this->m_bMonsterKillCountChanged = false;
	this->m_tMonsterKillCountSaveTime = 0;
	this->m_bPlayGuideCK = false;

	this->LastAuthTime = 0;	
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		this->m_bKanturuEntranceByNPC = FALSE;
	}

	this->SetOpAddMaxAttackDamage = 0;
	this->SetOpAddMinAttackDamage = 0;
	this->SetOpAddDamage = 0;
	this->SetOpIncAGValue = 0;
	this->SetOpAddCriticalDamageSuccessRate = 0;
	this->SetOpAddCriticalDamage = 0;
	this->SetOpAddExDamageSuccessRate = 0;
	this->SetOpAddExDamage = 0;
	this->SetOpAddSkillAttack = 0;	
	this->SetOpAddAttackDamage = 0;
	this->SetOpAddDefence = 0;
	this->SetOpAddMagicPower = 0;
	this->SetOpAddDefenceRate = 0;
	this->SetOpIgnoreDefense = 0;
	this->SetOpDoubleDamage = 0;
	this->SetOpTwoHandSwordImproveDamage = 0;
	this->SetOpImproveSuccessAttackRate = 0;
	this->SetOpReflectionDamage = 0;
	this->SetOpImproveSheldDefence = 0;
	this->SetOpDecreaseAG = 0;
	this->SetOpImproveItemDropRate = 0;
	this->IsFullSetItem = false;
	this->m_sEquipFlagPos = -1;	
	this->m_ReqWarehouseOpen = 0;	
	this->m_MuBotEnable = false;
	this->m_MuBotTotalTime = 0;
	this->m_iMuHelperPlusState = 0;
	this->m_iMuHelperPlusArea = -1;
	this->m_btMuHelperPlusDeaths = 0;
	this->m_btMuHelperPlusMaxDeaths = 0;
	this->m_bMuHelperPlusWaitParty = false;
	this->m_iMuHelperPlusPartyCount = 0;
	this->m_bMuHelperPlusRecruit = false;
	this->m_bMuHelperPartySaved = false;
	this->m_bMonsterSoulLoaded = false;
	this->m_iMonsterSoulPurchases = 0;
	memset(this->m_MonsterSoulConverter, 0, sizeof(this->m_MonsterSoulConverter));
	memset(this->m_szMuHelperPartyTitle, 0, sizeof(this->m_szMuHelperPartyTitle));
	memset(this->m_szMuHelperPartyPassword, 0, sizeof(this->m_szMuHelperPartyPassword));
	this->m_wMuHelperPartyMinLevel = 0;
	this->m_wMuHelperPartyMaxLevel = 0;
	this->m_btMuHelperPartyUsePassword = 0;
	this->m_btMuHelperPartyAcceptType = 0;
	this->m_btMuHelperPartyEnergyElfRequire = 0;
	this->m_WCoinC = 0.0;
	this->m_WCoinP = 0.0;
	this->m_GoblinPoint = 0.0;
	this->m_iGensInfoLoad = false;
	this->m_iQuestInfoLoad = false;
	this->m_iPeriodItemEffectIndex = -1;
	this->SkillHellFire2State = 0;
	this->SkillHellFire2Count = 0;
	this->SkillStrengthenHellFire2State = 0;
	this->SkillStrengthenHellFire2Count = 0;
	this->PacketsPerSecond = 0;
	this->SwearWarning = 0;
	this->PlusStatQuestClear = false;
	this->ComboSkillquestClear = false;
	memset(this->m_Quest, (BYTE)-1, sizeof(this->m_Quest));
	this->m_SendQuestInfo = 0;
	this->m_QuestKillInfo.bLoaded = false;
	this->m_QuestKillInfo.Clear();
	this->m_HarmonyRenewalPending.Clear();
	memset(this->m_wHarmonyRenewalEffect, 0, sizeof(this->m_wHarmonyRenewalEffect));
	this->BlessSkillCast = false;
	this->RFSkillCount = 0;
	this->DarkSideCount = 0;
	this->m_btSculptPos = 0;
	this->m_btCharmPos = 0;
	this->m_btArtifactPos = 0;
	memset(&this->m_ArtifactPage, 0, sizeof(this->m_ArtifactPage));
	this->m_bArtifactLoaded = false;
	this->m_bWingCoreLoaded = false;
	this->m_bQuestSystemLoaded = false;
	g_BombGameMng.InitInfo(&this->m_BombGameInfo);

	// S22 IGC.GameServer_R_dump.exe sub_140658010 (1406590E6): the Jewel Bingo board takes CJewelBingoMng::InitInfo (1404E89E0):
	// free cells 0xFF, matched center, 4 jewels of each kind left (a plain memset left a board of zeros)
	memset(&this->m_JewelBingoInfo, 0, sizeof(this->m_JewelBingoInfo));
	g_JewelBingoMng.InitInfo(&this->m_JewelBingoInfo);

	g_BaseBallMng.InitInfo(&this->m_BaseBallInfo);
	this->m_btExpUpCharmPos = 0;
	this->MasterLevel = 0;
	this->MasterExperience = 0;
	this->MasterNextExp = 0;
	this->MasterPoint = 0;
	this->MasterPointUsed = 0;	// dump 140652C28
	this->m_GensInfluence = NONE_INFLUENCE;
	this->m_GensClass = 0;
	this->m_GensRanking = 0;
	this->m_GensAbusingTick = 0;
	this->m_ContributePoint = 0;
	this->m_NextContributePoint = 0;
	this->PentagramInfoLoad = 0;
	this->AgilityCheckDelay = GetTickCount();
	this->AgilityCheckCount = 0;
	this->ISBOT = false;
	this->wBotIndex = -1;
	for(int i=0;i<MAX_DARKSIDE_TARGET;i++)
	{
		this->DarkSideTarget[i] = 10000;
	}
	
	for (int i=0;i<250;i++)
	{
		this->m_PentagramJewelInfo_Inven[i].Clear();
	}

	for (int i=0;i<250;i++)
	{
		this->m_PentagramJewelInfo_Warehouse[i].Clear();
	}

	this->m_bPentagramJewelInvenLoaded = false;	// dump 140652A00 (PD+53562 word)
	this->m_bPentagramJewelWarehouseLoaded = false;

	for (int i = 0; i < MAX_WINGCORE_INFO; i++)
	{
		this->m_WingCoreInfo_Inven[i].Clear();
		this->m_WingCoreInfo_Warehouse[i].Clear();
	}

	memset(this->m_iWingCoreOption, 0, sizeof(this->m_iWingCoreOption));



	memset(this->m_i64PotionDelayTick, 0, sizeof(this->m_i64PotionDelayTick));
	this->m_btWalkCheckX = 0;
	this->m_btWalkCheckY = 0;
	this->m_wWalkCheckMap = 0;
	this->m_btWalkCheckCount = 0;
	this->m_i64WalkCheckIgnoreTick = 0;
	this->m_btRushPositionX = 0;
	this->m_btRushPositionY = 0;
	this->m_bRushPositionPending = false;
	this->m_AttackSpeedState.Clear();
	this->m_iBeAttackMagicCount = 0;
	this->m_iBeAttackDurationKeyCount = 0;
	this->m_i64BeAttackCheckTick = 0;
	this->m_bGiantMountQuest = false;	// dump 140652A00: WORD +85268 = 0, +85270 = 0
	this->m_btGiantMountGrade = 0;
	this->m_bGiantMountRide = false;
	this->m_bComboSkillHit = false;
	memset(this->m_ExtOptionEffect, 0, sizeof(this->m_ExtOptionEffect));	// dump 140652A00
	this->m_iExtOptComboDamageDecrease = 0;
	this->m_fExtOptComboDamage = 0.0f;
	this->m_iExtOptStunRate = 0;
	this->m_iExtOptSkillDamage = 0;
	this->m_iExtOptParalyzeTime = 0;
	this->m_dwParalyzeTime = 0;
	this->m_iExtOptElementalDefense = 0;
	this->m_btStarterInventoryPending = 0;
	this->m_iCustomRank = -1;
	this->m_bCustomRankHidden = false;
	this->m_bCustomRankOff = false;
	this->m_bItemBankLoad = false;
	this->m_DailyReward.Clear();
	this->m_HuntPoint.Clear();
	this->m_dAddDamagePercent = 0.0;
	this->m_iElementalDamagePercent = 0;
	this->m_iDecreaseDamagePercent = 0;
	this->m_wSetOpAddElementalDefense = 0;

	for (int i = 0; i < MAX_ITEM_BANK; i++)
	{
		this->m_ItemBankInfo[i].Clear();
	}

	this->m_btMapMoveNpcState = 0;
	this->m_i64MapMoveNpcTick = 0;
	this->m_iMapMoveNpcNumber = -1;
	this->m_dwMSBFlagAttackDisable = GetTickCount();
	this->m_bUsePolymorphSkin = false;
	this->LastSkillUseCount = 0;
	this->LastSkillUseTick = GetTickCount64();
	this->PentagramMixMoney = 0;
	this->PentagramMixSuccessRate = 0;
	this->m_PentagramMixLock = FALSE;
	this->m_bPentagramMixCompleted = false;
	this->m_btPentagramSpecialMode = 0;
	this->m_bAutoMove = false;
	this->m_SeasonPass.Clear();
	this->m_bUsePartyMatching = false;
	this->m_bPartyMatchingLeader = false;
	this->m_nServerChannel = -1;
	this->m_nPartyMatchingIndex = -1;
	this->m_nPartyMatchingMemberCount = 0;
	this->m_bUseGuildMatching = false;
	this->m_bSendNpcPos = FALSE;
	this->m_bSendMemberPos = FALSE;
	this->m_Resistance_Perfect = 0;
	this->m_Resistance_SD = 0;
	this->m_Resistance_Stun = 0;
	this->m_Resistance_Double = 0;
	this->m_Resistance_Critical = 0;
	this->m_Resistance_Excellent = 0; 
	this->m_EnableUseChangeSkin = 0;
	this->m_iViewSkin = -1;	// dump 140653074
	gObjChatBlockClear(this->m_ChatBlock);
	this->m_bPlayTimeLoaded = false;
	this->m_btPlayTimeComplete = 0;
	this->m_btPlayTimeReceived = 0;
	this->m_iPlayTime = 0;
	this->m_dwPlayTimeTick = 0;
	this->m_dwPlayTimeSaveTick = 0;
	this->m_bAnniversaryQuestLoaded = false;
	this->m_bAnniversaryRewardLoaded = false;

	for (int i = 0; i < 30; i++)
	{
		this->m_AnniversaryQuest[i].btQuest = 0xFF;
		this->m_AnniversaryQuest[i].iCount = 0;
		this->m_AnniversaryQuest[i].bDirty = false;
	}

	for (int i = 0; i < 31; i++)
	{
		this->m_AnniversaryReward[i].iLevel = -1;
		this->m_AnniversaryReward[i].btState = 0;
		this->m_AnniversaryReward[i].bDirty = false;
	}
	this->AntiHackCheckTime = 0;	// dump 14065331E: the check starts with the first FA:11 (CGReqAntihackCheck)
	this->m_dwMapMoveKeyValue = 0;
	this->m_bRestoreItemLoaded = false;
	this->m_bRestoreItemOpen = false;
	this->m_bRestoreItemRequest = false;
	this->m_bPStoreOpen = false;
	this->m_bPStoreLoaded = false;
	this->m_bPStoreTransaction = false;
	memset(this->m_szPStoreTitle, 0, sizeof(this->m_szPStoreTitle));
	memset(this->m_iPStoreViewport, 0, sizeof(this->m_iPStoreViewport));
	this->m_wPStoreViewportCount = 0;
	this->m_bPStoreViewportReset = false;
	this->m_bGremoryCaseDBInfo = false;
	this->m_bGremoryCaseWaitItem = false;
	this->m_ui64GremoryCasePeriodTick = 0;
	this->m_JoinUnityBattle = false;
	this->m_nServerCodeOfHomeWorld = -1;
	this->SkillDelay.Init();
	this->m_dwGensHitTeleportDelay = 0;
	this->m_ui64GensCombatTime = 0;
	this->m_iMonsterStatGain = 0;
	this->bActiveSetParty = false;
	this->dwOpenWareCnt = 0;
	this->dwCloseWareCnt = 0;
	this->bHasSameSerialItem = false;
	this->Ruud = 0;

	this->dwHitHackCounter1 = 0;
	this->dwHitHackCounter2 = 0;

	memset(this->dwLastHitHackValue1,0,sizeof(this->dwLastHitHackValue1));
	memset(this->dwLastHitHackValue2,0,sizeof(this->dwLastHitHackValue2));

	this->dwLastHitHackTick = GetTickCount64();
	this->dwLastFPSCheckTick = GetTickCount64();	// dump 140652A00
	this->m_bClientPause = false;
	this->m_bCustomQuestLoaded = false;
	this->m_iCustomQuestIndex = 0;
	this->m_iCustomQuestState = 0;
	this->m_iCustomQuestCount = 0;
	this->m_iCustomQuestSavePoints = 0;
	this->m_iAntiAFKState = -1;
	this->m_dwAntiAFKTime = 0;
	this->m_dwAntiAFKNoticeTime = 0;
	this->m_strAntiAFKPassword.clear();
	this->m_iQuestSystemIndex = 0;
	this->m_iQuestSystemState = 0;
	this->m_iQuestSystemKills = 0;
	this->m_iQuestSystemStats = 0;

	for (int i = 0; i < MAX_STATS_SYSTEM_SECTION; i++)	// dump 1406538F8 (memset of the 8 vectors)
	{
		this->m_vtStatsSystem[i].clear();
	}

	memset(&this->m_AutoStat, 0, sizeof(this->m_AutoStat));
	this->m_bAutoReset = false;	// dump 140652A00
	this->m_tAutoResetStart = 0;
	this->m_bBuffOverride = false;
	this->m_bAutoStatCmd = false;
	memset(this->m_iAutoStatCmdPercent, 0, sizeof(this->m_iAutoStatCmdPercent));
	this->m_iAutoStatCmdMinPoints = -1;

	memset(this->PartyPassword, 0x00, sizeof(this->PartyPassword));

	for (int i = 0; i < MAX_RESTORE_ITEM; i++)
	{
		this->m_RestoreItem[i].Clear();
	}

	for (int i = 0; i < MAX_GREMORYCASE_ITEMS; i++)
	{
		this->m_GremoryCase[i].Clear();
	}

	for (int i = 0; i < MAX_GREMORYCASE_STORAGE_TYPES; i++)
	{
		this->m_iGremoryCaseCount[i] = 0;
	}

	if (VipReset == true)
	{
		this->VipType = 0;
		this->VipEffect = VIP_EFFECT_NONE;

		// the item lock (ILC) is of the account, set by JGPGetCharList before the character is chosen: the character load
		// (gObjCharZeroSet -> Init(false)) cleared it and every NPC buy / sell / trade was refused (text 521)
		this->m_bItemLockCheck = false;
		this->m_iItemLockCode = 0;
	}

	// dump 1406531AB..1406531BB: on the instance server (type 5) the Labyrinth state of the character is cleared (140449900)
	if (g_ConfigRead.server.GetServerType() == SERVER_INSTANCE)
	{
		this->m_LabyrinthInfo.Init();
	}
}

//Y
//|-------
//||6|5|4|
//||7|9|3|
//||8|1|2|
//|------- X

int ChangeCount; 
int lOfsChange;
int GuildUserCount;
int GuildUserOfs;
int GuildInfoCount;
int GuildInfoOfs;
int GensInfoOfs;
int GensInfoCount;
int gDisconnect;
int gObjTotalUser;
int gObjTotalMonster;
int gItemLoopMax;
int gItemLoop;
int gItemLoop2;

int MaxViewportMonster = 20;

CViewportGuild ViewGuildMng;	// line : 130
OBJECTSTRUCT * gObj;
int gObjCount;
int gObjMonCount;
int gObjCallMonCount;
MessageStateMachine ** gSMMsg;	
ExMessageStateMachine ** gSMAttackProcMsg;
BILL_CLASS * m_ObjBill;	// line : 193
static CRaklionUtil RAKLION_UTIL;
static CLogToFile * CharSaveLog;
CItem * pTempInventory; 
BYTE * pTempInventoryMap;

BYTE GuildInfoBuf[10000];
BYTE GuildUserBuf[10000];
BYTE GensInfoBuf[10000];
BYTE GensUserBuf[10000];
BYTE SendGBufChange[15000];	// dump 140D88940: 15000 bytes as the other viewport buffers of gObjViewportListProtocol




short RoadPathTable[MAX_ROAD_PATH_TABLE] = { -1, -1, 0, -1, 1, -1, 1, 0, 1, 1, 0, 1, -1, 1, -1, 0 };	// THIS VARIABLE HAS SOME STRANGE THINGS ONT ITS UBICATION
BOOL g_EnergyCheckOff=1; // THIS VARIABLE HAS SOME STRANGE THINGS ONT ITS UBICATION


// S22 IGC.GameServer_R_dump.exe sub_140653EA0: second-based Remedy/LordSummon counters, skill-element/event consumers and blocking18 deadline.
// OBJECT+950 stores the blocking QWORD deadline here (140654076..140654088); summon owners use the same native member as a duration. Local SDK handle validation.
void gObjSkillUseProc(LPOBJ lpObj)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE)
	{
		return;
	}

	if (lpObj->m_SkillInfo.RemedyOfLoveTime > 0)
	{
		lpObj->m_SkillInfo.RemedyOfLoveTime--;

		if (lpObj->m_SkillInfo.RemedyOfLoveTime <= 0)
		{
			lpObj->m_SkillInfo.RemedyOfLoveEffect = 0;
			lpObj->m_SkillInfo.RemedyOfLoveTime = 0;
		}
	}

	if (lpObj->m_SkillInfo.LordSummonTime != 0 && lpObj->Type == OBJ_USER)
	{
		lpObj->m_SkillInfo.LordSummonTime--;

		if (lpObj->m_SkillInfo.LordSummonTime <= 0)
		{
			lpObj->m_SkillInfo.LordSummonTime = 0;

			int m_check1 = gMoveCommand.CheckMainToMove(lpObj);
			int m_check2 = gMoveCommand.CheckEquipmentToMove(lpObj, lpObj->m_SkillInfo.LordSummonMapNumber, false); // own text 146 below
			int m_check3 = false;

			// Native140653F3F..140653F51: interface validation follows both preceding successful checks.
			if (m_check1 != false && m_check2 != false)
			{
				m_check3 = gMoveCommand.CheckInterfaceToMove(lpObj);
			}

			if (m_check1 == false || m_check2 == false || m_check3 == false)
			{
				char szMsg[256];
				wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID, 146));

				GSProtocol.GCServerMsgStringSend(szMsg, lpObj->m_Index, 1);
			}
			else
			{
				gObjRecall(lpObj->m_Index, lpObj->m_SkillInfo.LordSummonMapNumber, lpObj->m_SkillInfo.LordSummonX, lpObj->m_SkillInfo.LordSummonY);
			}
			// season4 add-on (fix)
			lpObj->m_SkillInfo.LordSummonMapNumber = 0;
			lpObj->m_SkillInfo.LordSummonTime = 0;
			lpObj->m_SkillInfo.LordSummonX = 0;
			lpObj->m_SkillInfo.LordSummonY = 0;
		}
		else if (lpObj->m_SkillInfo.LordSummonTime <= 5 && lpObj->m_SkillInfo.LordSummonTime != 0)
		{
			char szMsg[256];
			wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID, 135), lpObj->m_SkillInfo.LordSummonTime);

			GSProtocol.GCServerMsgStringSend(szMsg, lpObj->m_Index, 1);
		}
	}

	TMonsterSkillElementInfo::CheckSkillElementInfoProc(lpObj);

	if (ITL_MAP_RANGE(lpObj->MapNumber)) // season 2.5 add-on
	{
		if (lpObj->m_nITLIndex != -1)
		{
			g_IllusionTempleLeagueEvent.EventSkillProc(lpObj);
		}
	}

	if (IT_MAP_RANGE(lpObj->MapNumber)) // season 2.5 add-on
	{
		if (lpObj->m_nITR_Index != -1)
		{
			g_IT_Event.EventSkillProc(lpObj);
		}
	}

	if (lpObj->m_SkillNumber < 1)
	{
		return;
	}

	if (lpObj->m_SkillNumber == 18)
	{
		if (GetTickCount64() > lpObj->m_SkillTime)
		{
			lpObj->m_SkillNumber = 0;
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1406540C0 (caller14065462B): Nova charge clocks are QWORD milliseconds; BYTE count truncates before clamp12.
// Base40 alone releases after LastMoveTime>start (1406541A4); native local packets are zeroed. Local SDK handle validation precedes callbacks.
void gObjSkillUseProcTime500(LPOBJ lpObj)
{
	if (lpObj == NULL)
	{
		return;
	}

	if (ObjectMaxRange(lpObj->m_Index) == FALSE || lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	if (lpObj->m_PlayerData->SkillHellFire2State != 0)
	{
		ULONGLONG ui64CurrentTick = GetTickCount64();
		lpObj->m_PlayerData->SkillHellFire2Count = (ui64CurrentTick - lpObj->m_PlayerData->SkillHellFire2Time) / 500;

		if (lpObj->m_PlayerData->SkillHellFire2Count > 12)
		{
			lpObj->m_PlayerData->SkillHellFire2Count = 12;
		}

		if (ui64CurrentTick >= lpObj->m_PlayerData->SkillHellFire2Time + 6000 || lpObj->m_LastMoveTime > lpObj->m_PlayerData->SkillHellFire2Time)
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, AT_SKILL_EXPHELL);

			if (lpMagic)
			{
				gObjUseSkill.RunningSkill(lpObj->m_Index, 0, lpMagic, 0);
			}
		}
		else
		{
			int mana = MagicDamageC.SkillGetMana(AT_SKILL_EXPHELL);
			mana = mana * 20 / 100;
			BOOL bSuccess = TRUE;

			if (mana > lpObj->Mana)
			{
				bSuccess = FALSE;
				int count = 0;

				while (true)
				{
					count++;

					if (gObjIsConnected(lpObj) == FALSE)
					{
						g_Log.Add("[CHECK_LOG_INFINITY] gObjIsConnected() error %s %d", __FILE__, __LINE__);
						break;
					}

					if (count > 100)
					{
						g_Log.Add("[CHECK_LOG_INFINITY] ( _count > 100 ) error %s %d", __FILE__, __LINE__);
						break;
					}

					int pos = gObjGetManaItemPos(lpObj->m_Index);

					if (pos == -1)
					{
						break;
					}

					PMSG_USEITEM pMsg{};
					pMsg.inventoryPos = pos;
					pMsg.invenrotyTarget = 0;
					GSProtocol.CGUseItemRecv(&pMsg, lpObj->m_Index);

					if (mana <= lpObj->Mana)
					{
						bSuccess = TRUE;
						break;
					}
				}
			}

			if (bSuccess == FALSE)
			{
				CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, AT_SKILL_EXPHELL);

				if (lpMagic)
				{
					gObjUseSkill.RunningSkill(lpObj->m_Index, 0, lpMagic, 0);
				}
			}
			else
			{
				lpObj->Mana -= mana;

				if (lpObj->Mana < 0.0f)
				{
					lpObj->Mana = 0.0f;
				}

				GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, -1, 0, lpObj->BP);
				PMSG_EX_SKILL_COUNT pMsg{};
				PHeadSetB((LPBYTE)&pMsg, 0xBA, sizeof(pMsg));
				pMsg.Type = AT_SKILL_EXPHELL;
				pMsg.Count = lpObj->m_PlayerData->SkillHellFire2Count;
				pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
				pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);

				IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pMsg, pMsg.h.size);
				GSProtocol.MsgSendV2(lpObj, (UCHAR*)&pMsg, pMsg.h.size);
			}
		}
	}

	if (lpObj->m_PlayerData->SkillStrengthenHellFire2State != 0)
	{
		ULONGLONG ui64CurrentTick = GetTickCount64();
		lpObj->m_PlayerData->SkillStrengthenHellFire2Count = (ui64CurrentTick - lpObj->m_PlayerData->SkillStrengthenHellFire2Time) / 500;

		if (lpObj->m_PlayerData->SkillStrengthenHellFire2Count > 12)
		{
			lpObj->m_PlayerData->SkillStrengthenHellFire2Count = 12;
		}

		if (ui64CurrentTick >= (lpObj->m_PlayerData->SkillStrengthenHellFire2Time + 6000))
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, 392);

			if (lpMagic)
			{
				gObjUseSkill.RunningSkill(lpObj->m_Index, 0, lpMagic, 0);
			}
		}
		else
		{
			int mana = MagicDamageC.SkillGetMana(392);
			mana = mana * 20 / 100;
			BOOL bSuccess = TRUE;

			if (mana > lpObj->Mana)
			{
				bSuccess = FALSE;
				int count = 0;

				while (true)
				{
					count++;

					if (gObjIsConnected(lpObj) == FALSE)
					{
						g_Log.Add("[CHECK_LOG_INFINITY] gObjIsConnected() error %s %d", __FILE__, __LINE__);
						break;
					}

					if (count > 100)
					{
						g_Log.Add("[CHECK_LOG_INFINITY] ( _count > 100 ) error %s %d", __FILE__, __LINE__);
						break;
					}

					int pos = gObjGetManaItemPos(lpObj->m_Index);

					if (pos == -1)
					{
						break;
					}

					PMSG_USEITEM pMsg{};
					pMsg.inventoryPos = pos;
					pMsg.invenrotyTarget = 0;
					GSProtocol.CGUseItemRecv(&pMsg, lpObj->m_Index);

					if (mana <= lpObj->Mana)
					{
						bSuccess = TRUE;
						break;
					}
				}
			}

			if (bSuccess == FALSE)
			{
				CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, 392);

				if (lpMagic)
				{
					gObjUseSkill.RunningSkill(lpObj->m_Index, 0, lpMagic, 0);
				}
			}
			else
			{
				lpObj->Mana -= mana;

				if (lpObj->Mana < 0.0f)
				{
					lpObj->Mana = 0.0f;
				}

				GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, -1, 0, lpObj->BP);
				PMSG_EX_SKILL_COUNT pMsg{};
				PHeadSetB((LPBYTE)&pMsg, 0xBA, sizeof(pMsg));
				pMsg.Type = 392;
				pMsg.Count = lpObj->m_PlayerData->SkillStrengthenHellFire2Count;
				pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
				pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);

				IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pMsg, pMsg.h.size);
				GSProtocol.MsgSendV2(lpObj, (UCHAR*)&pMsg, pMsg.h.size);
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1406545C0; attack-queue consumer at1406546DD..1406547AB.
// Local original-defect correction frees the consumed attack row before a continuation callback can reuse it.
void MonsterAndMsgProc()
{

	if (g_ConfigRead.data.common.PathSystem == true) // dump 1406545CA
	{
		g_PathSight.Mark();
	}

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		LPOBJ lpObj = &gObj[n];

		if (lpObj->Connected == PLAYER_PLAYING)
		{
			if (lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
			{
				if (lpObj->m_iCurrentAI != 0)
				{
					continue;
				}
				gObjMonsterProcess(lpObj);
			}

			else if (lpObj->Type == OBJ_USER)
			{
				gObjSkillUseProcTime500(lpObj);
				gObjMsgProc(lpObj);
				CreateFrustrum(lpObj->X, lpObj->Y, n);
			}

			if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && n >= g_ConfigRead.server.GetObjectStartUserIndex())
			{
				gDarkSpirit[n - g_ConfigRead.server.GetObjectStartUserIndex()].Run();
			}

			gObjCheckBuffEffectTickDamage(lpObj); // dump 140654687: Bleeding (effect 90) damage every 500 ms
		}
		else if (lpObj->Connected >= PLAYER_LOGGED)
		{
			if (lpObj->Type == OBJ_USER)
			{
				gObjMsgProc(lpObj);

				if (lpObj->Connected == PLAYER_PLAYING)
				{
					CreateFrustrum(lpObj->X, lpObj->Y, n);
				}
			}
		}

		else
		{
			gObjMsgProc(lpObj);
		}
	}

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		LPOBJ lpObj = &gObj[n];

		if (lpObj->Connected == PLAYER_PLAYING)
		{
			ExMessageStateMachine* lpQueue = gSMAttackProcMsg[n];

			for (int i = 0; i < MAX_MONSTER_SEND_ATTACK_MSG; i++)
			{
				ExMessageStateMachine* lpMessage = &lpQueue[i];

				if (lpMessage->MsgCode < 0 || GetTickCount64() <= lpMessage->MsgTime)
				{
					continue;
				}

				int iMsgCode = lpMessage->MsgCode;
				int iSendUser = lpMessage->SendUser;
				int iSubCode = lpMessage->SubCode;
				int iSubCode2 = lpMessage->SubCode2;
				BYTE HitIndex = lpMessage->HitIndex;
				BYTE HitCount = lpMessage->HitCount;

				// Release before a multi-hit continuation can enqueue another attack into a full queue.
				lpMessage->MsgCode = -1;
				gObjStateAttackProc(lpObj, iMsgCode, iSendUser, iSubCode, iSubCode2, HitIndex, HitCount);
			}
		}
	}
	TMonsterSkillManager::MonsterSkillProc();
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_140647E20/sub_1406547D0: preserve the QWORD PathTime domain in this existing producer/consumer.
// S22 IGC.GameServer_R_dump.exe sub_140655430: common movement loop; step execution remains sub_1406547D0 in gObjMoveStep.
// PathSystem only adds sight rebasing; both modes use the same original stepper instead of the legacy manual branch.
void MoveMonsterProc()
{
	bool bPathSystem = g_ConfigRead.data.common.PathSystem;

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (ObjectMaxRange(n) == FALSE)
		{
			continue;
		}

		LPOBJ lpObj = &gObj[n];

		if (lpObj->m_iCurrentAI != 0 && (lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC))
		{
			continue;
		}

		if (DG_MAP_RANGE(lpObj->MapNumber) != FALSE || lpObj->Connected != PLAYER_PLAYING)
		{
			continue;
		}

		if (lpObj->Type == OBJ_MONSTER)
		{
			bool bFixedMonster = lpObj->m_Attribute >= 51 && lpObj->m_Attribute <= 58;

			if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
			{
				bFixedMonster = bFixedMonster || lpObj->Class == 277 || lpObj->Class == 278 || lpObj->Class == 283 || lpObj->Class == 288 ||
					(lpObj->Class >= 216 && lpObj->Class <= 219) || lpObj->Class == 204 || (lpObj->Class >= 205 && lpObj->Class <= 209);
			}
			else
			{
				bFixedMonster = bFixedMonster || lpObj->Class == EVOMON_EFFECT_SUCCESS || lpObj->Class == EVOMON_EFFECT_FAIL || lpObj->Class == MONSTER_PARALYZE_BARRIER;
			}

			if (bFixedMonster == true)
			{
				CreateFrustrum(lpObj->X, lpObj->Y, n);
				continue;
			}
		}

		if (lpObj->m_State != 2)
		{
			continue;
		}

		if (bPathSystem == true)
		{
			gObjPathApplySight(lpObj);
		}

		if (lpObj->PathCount != 0)
		{
			gObjMoveStep(lpObj);
		}

		CreateFrustrum(lpObj->X, lpObj->Y, n);
	}
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_140647E20/sub_1406547D0: preserve the QWORD PathTime domain in this existing producer/consumer.
void gObjInit()
{
	try
	{
		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
		{
			MaxViewportMonster = 75;
		}

		gObj = new OBJECTSTRUCT[g_ConfigRead.server.GetObjectMax()];
		m_ObjBill = new BILL_CLASS[g_ConfigRead.server.GetObjectMaxUser()];
		// memory: users only (10 KB each; it was reserved for every monster too, 220 MB with 21600 objects), indexed from
		// GetObjectStartUserIndex
		gMultiAttackHackCheck = new CMultiAttackHackCheck[g_ConfigRead.server.GetObjectMaxUser()];

		gDarkSpirit = new CDarkSpirit[g_ConfigRead.server.GetObjectMaxUser()];
		gObjCount = g_ConfigRead.server.GetObjectStartUserIndex();
		gObjMonCount = 0;
		gObjCallMonCount = g_ConfigRead.server.GetObjectMaxMonster();

		gSMMsg = new MessageStateMachine*[g_ConfigRead.server.GetObjectMax()];
		gSMAttackProcMsg = new ExMessageStateMachine*[g_ConfigRead.server.GetObjectMax()];

		for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
		{
			gSMMsg[n] = new MessageStateMachine[MAX_MONSTER_SEND_MSG];
			gSMAttackProcMsg[n] = new ExMessageStateMachine[MAX_MONSTER_SEND_ATTACK_MSG];
		}

		pTempInventory = new CItem[INVENTORY_SIZE];
		pTempInventoryMap = new BYTE[INVENTORY_MAP_SIZE];

		for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
		{
			LPOBJ lpObj = &gObj[n];

			memset(lpObj, 0, sizeof(OBJECTSTRUCT));
			lpObj->Type = (BYTE)OBJ_EMPTY;
			lpObj->m_socket = INVALID_SOCKET;
			lpObj->PathTime = GetTickCount64();
			lpObj->m_RecallMon = -1;
			lpObj->m_iSkillSummonOwner = -1;
			lpObj->m_iDoppelGangerRoom = -1;
			lpObj->m_iDoppelGangerParty = -1;
			// memory: the skill backup is used only by gObjInventoryTrans / gObjInventoryRollback (users); monsters keep NULL
			lpObj->m_lpMagicBack = (n >= g_ConfigRead.server.GetObjectStartUserIndex()) ? new CMagicInf[MAGIC_SIZE] : NULL;
			// memory: 450 skills for the user slots and 20 for monsters / NPCs / summons (the dump limit of a non player,
			// gObjGetMagicSearch 14068EACC); every loop over Magic uses m_iMagicSize. It was 18 KB for each of the monsters
			lpObj->m_iMagicSize = (n >= g_ConfigRead.server.GetObjectStartUserIndex()) ? MAGIC_SIZE : MAX_MONSTER_MAGIC;
			lpObj->Magic = new CMagicInf[lpObj->m_iMagicSize];
			lpObj->VpPlayer = new VIEWPORT_STRUCT[MAX_VIEWPORT];
			lpObj->VpPlayer2 = new VIEWPORT_PLAYER_STRUCT[MAX_VIEWPORT];
			lpObj->DurMagicKeyChecker = new TDurMagicKeyChecker;
			lpObj->sHD = new HITDAMAGE_STRUCT[MAX_ST_HIT_DAMAGE];
			lpObj->m_Agro = new TMonsterAIAgro;
			lpObj->MapNumber = MAP_INDEX_RORENCIA;

			if (n >= g_ConfigRead.server.GetObjectStartUserIndex())
			{
				lpObj->m_PlayerData = new USER_DATA();
				lpObj->Inventory1 = new CItem[INVENTORY_SIZE];
				lpObj->Inventory2 = new CItem[INVENTORY_SIZE];
				lpObj->InventoryMap1 = new BYTE[INVENTORY_MAP_SIZE];
				lpObj->InventoryMap2 = new BYTE[INVENTORY_MAP_SIZE];
				lpObj->pMuunInventory1 = new CItem[MUUN_INVENTORY_SIZE];
				lpObj->pMuunInventory2 = new CItem[MUUN_INVENTORY_SIZE];
				lpObj->pEventInventory1 = new CItem[EVENT_INVENTORY_SIZE];
				lpObj->pEventInventory2 = new CItem[EVENT_INVENTORY_SIZE];
				lpObj->pEventInventoryMap1 = new BYTE[EVENT_INVENTORY_MAP_SIZE];
				lpObj->pEventInventoryMap2 = new BYTE[EVENT_INVENTORY_MAP_SIZE];
				lpObj->pAbilityCardInventory = new CItem[ABILITY_CARD_INVENTORY_SIZE];
			}

			else
			{
				lpObj->Inventory1 = pTempInventory;
				lpObj->Inventory2 = pTempInventory;
				lpObj->pMuunInventory1 = pTempInventory;
				lpObj->pMuunInventory2 = pTempInventory;
				lpObj->pEventInventory1 = pTempInventory;
				lpObj->pEventInventory2 = pTempInventory;
				lpObj->InventoryMap1 = pTempInventoryMap;
				lpObj->InventoryMap2 = pTempInventoryMap;
				lpObj->pEventInventoryMap1 = pTempInventoryMap;
				lpObj->pEventInventoryMap2 = pTempInventoryMap;
			}

			if (n >= g_ConfigRead.server.GetObjectStartUserIndex())
			{
				lpObj->Trade = new CItem[TRADE_BOX_SIZE];
				lpObj->TradeMap = new BYTE[TRADE_BOX_MAP_SIZE];
				lpObj->pWarehouse = new CItem[WAREHOUSE_SIZE];
				lpObj->pWarehouseMap = new BYTE[WAREHOUSE_SIZE];
				lpObj->pChaosBox = new CItem[CHAOS_BOX_SIZE];
				lpObj->pChaosBoxMap = new BYTE[CHAOS_BOX_MAP_SIZE];
			}

			lpObj->WarehouseCount = 0;
			lpObj->m_bGMSummon = false;
			lpObj->m_btOpenWarehouse = FALSE;

			if (n >= g_ConfigRead.server.GetObjectStartUserIndex())
			{
				lpObj->PerSocketContext = new _PER_SOCKET_CONTEXT;
			}
		}
	}

	catch (std::exception e)
	{
		g_Log.MsgBox("%s", e.what());
		return;
	}

	InitFrustrumEx();
}

void gObjEnd()
{
	gObjAllDisconnect();
	gObjAllLogOut();

	for (int n=0; n<g_ConfigRead.server.GetObjectMax(); n++)
	{
		delete [] gSMMsg[n];
		delete [] gSMAttackProcMsg[n];
	}

	delete [] gSMMsg;
	delete [] gSMAttackProcMsg;
	delete [] m_ObjBill;
	delete [] gDarkSpirit;
	delete [] gMultiAttackHackCheck;
	delete [] pTempInventory;
	delete [] pTempInventoryMap;
	delete CharSaveLog;
	
	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		delete[] gObj[n].m_lpMagicBack;
		delete[] gObj[n].Magic;
		delete[] gObj[n].VpPlayer;
		delete[] gObj[n].VpPlayer2;
		delete[] gObj[n].DurMagicKeyChecker;
		delete[] gObj[n].sHD;
		delete[] gObj[n].m_Agro;

		if (gObj[n].m_PlayerData != NULL)
		{
			delete gObj[n].m_PlayerData;
			gObj[n].m_PlayerData = NULL;
		}

		if (n >= g_ConfigRead.server.GetObjectStartUserIndex())
		{
			delete[] gObj[n].pChaosBox;
			delete[] gObj[n].pChaosBoxMap;
			delete[] gObj[n].Inventory1;
			delete[] gObj[n].Inventory2;
			delete[] gObj[n].InventoryMap1;
			delete[] gObj[n].InventoryMap2;
			delete gObj[n].PerSocketContext;
			delete[] gObj[n].Trade;
			delete[] gObj[n].TradeMap;
			delete[] gObj[n].pWarehouse;
			delete[] gObj[n].pWarehouseMap;
			delete[] gObj[n].pMuunInventory1;
			delete[] gObj[n].pMuunInventory2;
			delete[] gObj[n].pEventInventory1;
			delete[] gObj[n].pEventInventory2;
			delete[] gObj[n].pEventInventoryMap1;
			delete[] gObj[n].pEventInventoryMap2;
			delete[] gObj[n].pAbilityCardInventory;
		}

	}
	delete [] gObj;
}

void gObjClearViewportOfMine(LPOBJ lpObj)
{
	for (int i=0;i<MAX_VIEWPORT;i++)
	{
		lpObj->VpPlayer[i].state =0;
		lpObj->VpPlayer[i].number =-1;
	}

	lpObj->VPCount=0;
}

void gObjClearViewport(LPOBJ lpObj)
{
	for (int i=0;i<MAX_VIEWPORT;i++)
	{
		lpObj->VpPlayer[i].state=0;
		lpObj->VpPlayer[i].number =-1;
		lpObj->VpPlayer2[i].state=0;
		lpObj->VpPlayer2[i].number=-1;
	}

	lpObj->VPCount = 0;
	lpObj->VPCount2 = 0;
}
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14066E5C0: consume MySelfDefenseTime in the same QWORD monotonic clock domain.
void gObjCloseSet(int aIndex, int Flag)
{
	if (aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax() - 1)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->CloseCount > 0)
	{
		return;
	}

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (lpObj->Connected == PLAYER_PLAYING)
	{

		if (BC_MAP_RANGE(lpObj->MapNumber))
		{
			g_BloodCastle.SearchUserDropQuestItem(aIndex);
		}

		if (ITL_MAP_RANGE(lpObj->MapNumber))
		{
			g_IllusionTempleLeagueEvent.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
			g_IllusionTempleLeagueEvent.Leave_ITL(lpObj->m_Index, lpObj->MapNumber);

			if (lpObj->m_nITLRelicsTick > 0 || lpObj->m_wITLNpcType > 0 || lpObj->m_byStoneState != 99 || lpObj->m_bRegisteringRelics == true || lpObj->m_bGettingRelics == true)
			{
				g_IllusionTempleLeagueEvent.CancleStoneState(lpObj->m_wITLNpcType, lpObj->m_byStoneState, lpObj->MapNumber);
				lpObj->m_nITLRelicsTick = 0;
				lpObj->m_wITLNpcType = 0;
				lpObj->m_byStoneState = 99;
				lpObj->m_bRegisteringRelics = false;
				lpObj->m_bGettingRelics = false;
			}
		}

		if (IT_MAP_RANGE(lpObj->MapNumber))
		{
			g_IT_Event.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
			g_IT_Event.Leave_ITR(lpObj->m_Index, lpObj->MapNumber);

			if (lpObj->m_nITR_RelicsTick > 0 || lpObj->m_wITR_NpcType > 0 || lpObj->m_byITR_StoneState != 99 || lpObj->m_bITR_RegisteringRelics == true || lpObj->m_bITR_GettingRelics == true)
			{
				g_IT_Event.CancleStoneState(lpObj->m_wITR_NpcType, lpObj->m_byITR_StoneState, lpObj->MapNumber);
				lpObj->m_nITR_RelicsTick = 0;
				lpObj->m_wITR_NpcType = 0;
				lpObj->m_byITR_StoneState = 99;
				lpObj->m_bITR_RegisteringRelics = false;
				lpObj->m_bITR_GettingRelics = false;
			}
		}

		if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
		{
			g_DevilSquareFinal.Leave_DSF(lpObj->m_Index);
		}

		if (lpObj->MapNumber == BOSSBATTLE_MAP) // dump 140657CB3
		{
			g_BossBattleEvent.LeaveUser(lpObj->m_Index);
		}

		g_DevilSquareNormal.UserClose(lpObj); // dump 140657B00: Leave_DSN / LeaveWaitingDSN
		gObjLeaveInstanceContents(lpObj);	  // dump 140657D1F

		if (lpObj->MapNumber == MAP_INDEX_SWAMP_OF_DARKNESS && g_GodOfDarkness.IsZoneUser(lpObj->m_Index) == true) // dump 140657DC1
		{
			g_GodOfDarkness.UserLeave(lpObj->m_Index);
		}

		if (DG_MAP_RANGE(lpObj->MapNumber))
		{
			g_DoppelGanger.UserLeave(lpObj, true);
		}

		if ((GetTickCount64() - lpObj->MySelfDefenseTime) < 60000)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 42), lpObj->m_Index, 1);
			GSProtocol.GCCloseMsgSend(lpObj->m_Index, -1);
			return;
		}

		if ((lpObj->m_IfState.use != 0) && ((lpObj->m_IfState.type == 1) || (lpObj->m_IfState.type == 6) || (lpObj->m_IfState.type == 13) || (lpObj->m_IfState.type == 7)))
		{
			gObjSaveChaosBoxItemList(lpObj);
			switch (lpObj->m_IfState.type)
			{
				case 1:
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 43), lpObj->m_Index, 1);
					break;

				case 6:
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 44), lpObj->m_Index, 1);
					break;

				case 7:
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 59), lpObj->m_Index, 1);
					break;

				case 13:
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 145), lpObj->m_Index, 1);
					break;
			}
			return;
		}
	}

	lpObj->CloseCount = g_ConfigRead.data.common.CloseGameDelayTime; // dump 140657F53: Common.ini [Custom] CloseGameDelayTime
	lpObj->CloseType = Flag;
	lpObj->bEnableDelCharacter = 1;
	lpObj->m_PlayerData->m_iEventMapPoint = 0; // dump 140657B00
}

void gObjCharTradeClear(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->m_PlayerData->ISBOT == true && lpObj->m_PlayerData->bt_BotType != 1 )
	{
		return;
	}

	memset(lpObj->TradeMap, 0xFF , TRADE_BOX_SIZE);

	for ( int i=0 ; i< TRADE_BOX_SIZE ; i++)
	{
		lpObj->Trade[i].Clear();
	}

	lpObj->TradeMoney = 0;
	lpObj->TradeOk = false;
}

void gObjCharZeroSet(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	memset( lpObj->Name, 0, MAX_ACCOUNT_LEN);
	lpObj->m_nZoneIndex = -1;
	lpObj->m_nIGOwner = -1;

	if ( lpObj->Type == OBJ_USER )
	{
		g_SocketOptionSystem.ClearUserData(lpObj);
		g_MasterLevelSkillTreeSystem.InitPassiveSkillData(lpObj);
	}

	lpObj->m_Option = 3;
	lpObj->m_iScriptMaxLife = 0;
	lpObj->Level = 0;

	memset( lpObj->BackName,0,sizeof(lpObj->BackName));

	lpObj->Life = 0;
	lpObj->MaxLife = 0;
	lpObj->AddLife = 0;
	lpObj->AddMana = 0;
	lpObj->Live = FALSE;
	lpObj->Dir = 0;
	lpObj->X = 0;
	lpObj->Y = 0;
	lpObj->TX = 0;
	lpObj->TY = 0;
	lpObj->MTX = 0;
	lpObj->MTY = 0;
	lpObj->MapNumber = MAP_INDEX_RORENCIA;
	lpObj->RegenTime = 0;
	lpObj->RegenOk = 0;
	lpObj->m_bInvasionEventMonster = false;	// local init: gObj is allocated without zeroing, the dump only clears it in gObjDel
	lpObj->lpAttackObj = 0;
	lpObj->PartyTargetUser = -1;
	lpObj->CloseCount = -1;
	lpObj->CloseType = -1;

	// S22 IGC.GameServer_R_dump.exe sub_140658010 (1406580FB): gObjSetIfState(0, 0, 0) (1406A2DA0); the old state / type -1 is gone
	gObjSetIfState(aIndex, 0, 0, 0, "gObjCharZeroSet");
	lpObj->m_InterfaceTime = 0;
	lpObj->m_ActionNumber = 0;
	lpObj->m_State = 0;
	lpObj->m_Rest = 0;
	lpObj->m_ViewState = 0;
	lpObj->DieRegen = 0;
	lpObj->iMaxShield = 0;
	lpObj->iShield = 0;
	lpObj->iAddShield = 0;
	lpObj->iFillShield = 0;
	lpObj->iFillShieldMax = 0;
	lpObj->iFillShieldCount = 0;
	lpObj->dwShieldAutoRefillTimer = 0;
	lpObj->WinDuels = 0;
	lpObj->LoseDuels = 0;
	lpObj->m_SkillInfo.Clear();
	lpObj->m_Attribute = 0;
	lpObj->m_iMonsterBattleDelay = 0;
	lpObj->m_cKalimaGateExist = FALSE;
	lpObj->m_iKalimaGateIndex = -1;
	lpObj->m_cKalimaGateEnterCount = 0;
	lpObj->TradeOk = false;
	lpObj->sHDCount = 0;
	lpObj->PathCount = 0;
	lpObj->PathCur = 0;
	lpObj->PathStartEnd = 0;
	lpObj->VPCount = 0;
	lpObj->VPCount2 = 0;
	lpObj->m_ShopTime = 0;
	lpObj->m_ManaFillCount = 0;
	lpObj->FillLife = 0;
	lpObj->iObjectSecTimer = 0;
	lpObj->m_FriendServerOnline = FALSE;
	lpObj->AddStrength = 0;
	lpObj->AddDexterity = 0;
	lpObj->AddVitality = 0;
	lpObj->AddEnergy = 0;

	lpObj->m_CurseSpell = 0;
	memset( lpObj->m_AddResistance, 0, sizeof(lpObj->m_AddResistance));
	lpObj->DamageMinus = 0;
	lpObj->DamageReflect = 0;
	lpObj->MonsterDieGetMoney = 0;
	lpObj->MonsterDieGetLife = 0;
	lpObj->MonsterDieGetMana = 0;
	lpObj->m_CriticalDamage = 0;
	lpObj->m_ExcelentDamage = 0;
	lpObj->UseMagicNumber = 0;
	lpObj->UseMagicTime = 0;
	lpObj->UseMagicCount = 0;
	lpObj->OSAttackSerial = -1;
	lpObj->SASCount = 0;
	lpObj->SkillAttackTime = GetTickCount();
	lpObj->m_LastAttackTick = GetTickCount();
	lpObj->m_LastAttackNumber = 0;
	lpObj->m_AttackSpeed = 0;
	lpObj->m_MagicSpeed = 0;
	lpObj->m_TotalAttackTime = GetTickCount();
	lpObj->m_TotalAttackCount = 0;
	lpObj->CheckSumTime = GetTickCount() + 10000;
	lpObj->CheckSumTableNum = -1;
	if(g_ConfigRead.antihack.MainCRC != 0)
	{
		lpObj->CrcCheckTime = GetTickCount();
	}
	else
	{
		lpObj->CrcCheckTime = 0 ;
	}
	lpObj->m_SumLastAttackTime = 0;
	lpObj->m_DetectCount = 0;
	lpObj->m_DetectSpeedHackTime = 0.00;
	lpObj->m_SpeedHackPenalty = 0;
	lpObj->m_CurseDamageMin = 0;
	lpObj->m_CurseDamageMax = 0;
	lpObj->m_DetectedHackKickCount = 0;
	lpObj->IsInBattleGround = false;
	lpObj->m_dwPKTimer = GetTickCount();
	lpObj->CheckTickCount = 0;
	lpObj->m_AttackSpeedHackDetectedCount = 0;

	for (int n =0;n<MAX_VIEWPORT ;n++)
	{
		lpObj->VpPlayer[n].state = 0;
		lpObj->VpPlayer2[n].state = 0;
		lpObj->VpPlayer[n].number = -1;
		lpObj->VpPlayer2[n].number = -1;
	}

	lpObj->PartyNumber = -1;
	lpObj->PartyTargetUser = -1;
	lpObj->Authority = 0;
	lpObj->AuthorityCode = 0;
	lpObj->Penalty = 0;
	lpObj->m_RecallMon = -1;
	lpObj->m_iSkillSummonOwner = -1;
	lpObj->m_iDoppelGangerRoom = -1;
	lpObj->m_iDoppelGangerParty = -1;
	lpObj->m_iSkillSummonDuration = 0;
	lpObj->m_dwSkillSummonTime = 0;
	lpObj->m_dwSkillSummonActTime = 0;
	lpObj->m_iSolidProtector = -1;
	lpObj->m_iSolidProtectionLife = 0;
	lpObj->m_iSolidProtectionShieldDefense = 0;
	lpObj->m_iSolidProtectionDefense = 0;
	lpObj->m_fStrongBeliefDefense = 0.0f;
	lpObj->m_fFixedFireMagicDamage = 0.0f;
	lpObj->m_iLugardFieldIndex = -1;
	lpObj->m_iLugardFieldSkill = 0;
	lpObj->m_dwLugardFieldTime = 0;
	lpObj->m_Change = -1;

	lpObj->LastAttackerID = -1;
	lpObj->m_cChaosCastleIndex= -1;
	lpObj->m_cChaosCastleSubIndex = -1;
	lpObj->m_iChaosCastleBlowTime = 0;
	lpObj->m_cKillUserCount = 0;
	lpObj->m_cKillMonsterCount = 0;
	memset( lpObj->CharSet, 0, sizeof(lpObj->CharSet));

	for (int i =0; i<MAX_SELF_DEFENSE;i++)
	{
		lpObj->SelfDefense[i] = -1;
		lpObj->SelfDefenseTime[i] = 0;
	}

	lpObj->MySelfDefenseTime = 0;
	lpObj->m_MagicDefense = 0;
	lpObj->LoadWareHouseInfo = false;
	lpObj->m_bAttackerKilled = false;
	lpObj->m_MoveOtherServer = 0;
	lpObj->m_BossGoldDerconMapNumber = -1;
	lpObj->TargetNumber =	0;
	lpObj->TargetNpcNumber = -1;
	lpObj->WarehouseMoney = 0;
	lpObj->WarehouseLock = -1;
	lpObj->WarehouseCount = 0;
	lpObj->WarehouseSaveLock = 0;
	lpObj->WarehousePW = 0;
	lpObj->WarehouseID = 0;
	lpObj->WarehouseTick = 0;
	lpObj->WarehouseUnfailLock = 0;
	lpObj->m_bDevilSquareAuth = false;
	lpObj->m_TimeCount = 0;
	lpObj->EventChipCount = 0;
	lpObj->MutoNumber = 0;
	lpObj->HaveWeaponInHand = false;

	lpObj->iStoneCount = 0;
	lpObj->m_iDuelUserReserved = -1;
	lpObj->m_iDuelUserRequested = -1;
	lpObj->m_iDuelUser = -1;
	lpObj->m_btDuelScore = 0;
	lpObj->m_iDuelTickCount = 0;
	lpObj->m_MaxLifePower = 0;
	lpObj->AddBP = 0;
	lpObj->m_CheckLifeTime = 0;
	gPacketCheckSum.ClearCheckSum(lpObj->m_Index);
	lpObj->m_LastTeleportTime = 0;
	lpObj->m_ClientHackLogCount = 0;
	lpObj->UseEventServer = FALSE;
	lpObj->SaveX = 0;
	lpObj->SaveY = 0;
	lpObj->SaveMapNumber = -1;
	lpObj->DieX = 0;
	lpObj->DieY = 0;
	lpObj->DieMapNumber = -1;
	lpObj->m_wMineCount = 0;
	lpObj->m_btMiningLevel = 0;
	lpObj->ChatBlockTime = 0;
	lpObj->m_PostCMDLastUseTick = GetTickCount()-10000; // so you can post as soon as you enter game instead waiting 10 sec
	gObjClearBuffEffect(lpObj, CLEAR_TYPE_LOGOUT);

	if ( lpObj->Type == OBJ_USER && (lpObj->m_PlayerData->ISBOT == false && lpObj->m_PlayerData->bt_BotType != 1) )
	{
		memset(lpObj->pWarehouseMap, (BYTE)-1, WAREHOUSE_SIZE);
		memset(lpObj->TradeMap, (BYTE)-1, TRADE_BOX_SIZE);
		memset(lpObj->pChaosBoxMap, (BYTE)-1, CHAOS_BOX_MAP_SIZE);
	}

	for (int i=0;i<lpObj->m_iMagicSize ; i++)
	{
		lpObj->Magic[i].Clear();
	}

	lpObj->MagicCount = 0;

	for (int i=0;i<MAX_MONSTER_SEND_MSG;i++)
	{
		gSMMsg[lpObj->m_Index][i].MsgCode = -1;
	}

	lpObj->m_bIsInMonsterHerd = false;
	lpObj->m_bIsMonsterAttackFirst = true;
	lpObj->m_lpMonsterHerd = NULL;

	if ( (lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()) >= 0 )
	{
		for (int i=0;i<MAX_MONSTER_SEND_ATTACK_MSG;i++)
		{
			gSMAttackProcMsg[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()][i].MsgCode = -1;
		}
	}

	lpObj->Leadership = 0;
	lpObj->AddLeadership = 0;
	lpObj->ChatLimitTime = 0;
	lpObj->ChatLimitTimeSec = 0;
	lpObj->SkillLongSpearChange = false;

	lpObj->bEnableDelCharacter = 1;

	if ( lpObj->Type == OBJ_USER && (lpObj->m_PlayerData->ISBOT == false && lpObj->m_PlayerData->bt_BotType != 1) )
	{
		for (int i=0;i<WAREHOUSE_SIZE;i++)
		{
			lpObj->pWarehouse[i].Clear();
		}

		for (int i=0;i<CHAOS_BOX_SIZE;i++)
		{
			lpObj->pChaosBox[i].Clear();
		}
	}

	if (lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())	// allocated for the users only (gObjInit)
	{
		::gMultiAttackHackCheck[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].Init();
	}

	lpObj->pTransaction = 0;
	::gObjMonsterHitDamageInit(lpObj);
	::gObjSetInventory1Pointer(lpObj);
	::gObjSetEventInventory1Pointer(lpObj);
	::gObjSetMuunInventory1Pointer(lpObj);

	if ( lpObj->Type == OBJ_USER && (lpObj->m_PlayerData->ISBOT == false && lpObj->m_PlayerData->bt_BotType != 1) )
	{
		memset(lpObj->pInventoryMap, (BYTE)-1, INVENTORY_MAP_SIZE);
	}

	gObjCharTradeClear(lpObj);

	if ( lpObj->Type == OBJ_USER && (lpObj->m_PlayerData->ISBOT == false && lpObj->m_PlayerData->bt_BotType != 1) )
	{
		for (int i=0;i<WAREHOUSE_SIZE;i++)
		{
			lpObj->pWarehouse[i].Clear();
		}

		for (int i=0;i<INVENTORY_SIZE;i++)
		{
			lpObj->Inventory1[i].Clear();
		}

		for (int i=0;i<INVENTORY_SIZE;i++)
		{
			lpObj->Inventory2[i].Clear();
		}

		for (int i=0;i<TRADE_BOX_SIZE;i++)
		{
			lpObj->Trade[i].Clear();
		}

		for (int i = 0; i < MUUN_INVENTORY_SIZE; i++)
		{
			lpObj->pMuunInventory1[i].Clear();
			lpObj->pMuunInventory2[i].Clear();
		}

		for (int i = 0; i < MAX_MUUN_EFFECT_LIST; i++)
		{
			lpObj->m_MuunEffectList[i].Clear();
			lpObj->m_btMuunConditionStatus[i] = -1;	// dump 140658E95
		}

		lpObj->bMuunInventoryLoad = false;
		lpObj->bMuunInfoLoad = false;

		if (lpObj->m_PlayerData != NULL)
		{
			lpObj->m_PlayerData->m_bArtifactLoaded = false;
			lpObj->m_PlayerData->m_bWingCoreLoaded = false;
			lpObj->m_PlayerData->m_bQuestSystemLoaded = false;
			g_BombGameMng.InitInfo(&lpObj->m_PlayerData->m_BombGameInfo);
			g_JewelBingoMng.InitInfo(&lpObj->m_PlayerData->m_JewelBingoInfo);	// S22 dump 1406590E6 (1404E89E0)
			g_BaseBallMng.InitInfo(&lpObj->m_PlayerData->m_BaseBallInfo);
		}
		lpObj->bAbilityCardInventoryLoad = false;

		if (lpObj->pAbilityCardInventory != NULL)
		{
			for (int i = 0; i < ABILITY_CARD_INVENTORY_SIZE; i++)
			{
				lpObj->pAbilityCardInventory[i].Clear();
			}
		}
		lpObj->dwCheckMuunItemTime = 0;
		memset(lpObj->pEventInventoryMap1, -1, EVENT_INVENTORY_MAP_SIZE);
		memset(lpObj->pEventInventoryMap2, -1, EVENT_INVENTORY_MAP_SIZE);

		for (int i = 0; i < EVENT_INVENTORY_SIZE; i++)
		{
			lpObj->pEventInventory1[i].Clear();
			lpObj->pEventInventory2[i].Clear();
		}

		lpObj->EventInventoryLoad = false;

		CMuRummyInfo * pCMuRummyInfo = lpObj->m_PlayerData->m_pCMuRummyInfo;

		if (!pCMuRummyInfo)
		{
			g_Log.Add("[MuRummy][Error] pCMuRummyInfo is NULL [%s][%s] [%s, %d]", lpObj->AccountID, lpObj->Name, __FILE__, __LINE__);
		}

		else
		{
			pCMuRummyInfo->Clear();
		}

		lpObj->m_wMuunItem = -1;
		lpObj->m_wMuunSubItem = -1;
		lpObj->m_wMuunRideItem = -1;
		lpObj->m_wInvenPet = -1;
		lpObj->m_btInvenPetPos = 0;
		lpObj->m_btDarkSpiritPos = 0;
		lpObj->m_btDarkHorsePos = 0;
		lpObj->m_btGuardianPetPos = 0;
		lpObj->m_btMuunDisplayOption = 0;
		lpObj->m_wDisplayPetItem = -1;
		lpObj->m_i64PetRideTick = 0;
		lpObj->m_i64ComboTick = 0;
		lpObj->bSubEquip = 0;
		lpObj->m_nDSFIndex = -1;
		lpObj->m_nDSNIndex = -1;
		lpObj->m_PlayerData->Init(false);
	}

	lpObj->m_nDSNRoundForMonster = -1;
	lpObj->m_nDSNRoomIndexForMonster = -1;
	lpObj->m_nChaosGoblinTeleportCnt = 0;
	lpObj->bIsChaosMixCompleted = false;
	lpObj->m_bMapSvrMoveQuit = false;
	lpObj->m_iCsNpcExistVal = 0;
	lpObj->m_btCsNpcType = 0;
	lpObj->m_btCsGateOpen = 0;
	lpObj->m_iCsGateLeverLinkIndex = -1;
	lpObj->m_btCsNpcDfLevel = 0;
	lpObj->m_btCsNpcRgLevel = 0;
	lpObj->m_btCsJoinSide = 0;
	lpObj->m_bCsGuildInvolved = false;
	lpObj->m_bIsCastleNPCUpgradeCompleted = 0;
	lpObj->m_btWeaponState = 0;
	lpObj->m_bCsGuildInvolved = false;
	lpObj->m_iAccumulatedDamage = 0;
	lpObj->m_iAccumulatedCrownAccessTime = 0;
	lpObj->m_MonsterSkillElementInfo.Reset();
	lpObj->m_iCrywolfMVPScore = 0;
	lpObj->m_iSkillDistanceErrorCount = 0;
	lpObj->m_dwSkillDistanceErrorTick = 0;
	memset(lpObj->MarryName, 0x00, sizeof(lpObj->MarryName));
	lpObj->Married = 0;
	lpObj->MarryRequested = 0;
	lpObj->MarryRequestIndex = -1;
	lpObj->MarryRequestTime = 0;
	lpObj->BufferIndex = -1;
	lpObj->BuffId = -1;
	lpObj->BuffPlayerIndex = -1;
	
	lpObj->m_ActionTime = 0;
	lpObj->m_ActionCount = 0;
	lpObj->m_ChatFloodCount = 0;
	lpObj->m_ChatFloodTime = 0;
	lpObj->m_bOff = false;
	lpObj->m_bOffLevel = false;
	lpObj->m_iPentagramAttributePattern = 0;
	lpObj->m_iPentagramDefense = 0;
	lpObj->m_iPentagramDamageMax = 0;
	lpObj->m_iPentagramDamageMin = 0;
	lpObj->m_iPentagramDamageOrigin = 1;
	lpObj->m_iPentagramDefensePvP = 0;
	lpObj->m_iPentagramAttackMinPvP = 0;
	lpObj->m_iPentagramAttackMaxPvP = 0;
	lpObj->m_iPentagramAttackRatingPvP = 0;
	lpObj->m_iPentagramDefenseRatingPvP = 0;
	lpObj->m_iPentagramCriticalRate = 0;
	lpObj->m_iPentagramExcellentRate = 0;

	lpObj->m_bBlind = false;

	lpObj->m_iCreatedActivationTime = 0;
	lpObj->m_btLifeStoneCount = 0;
	lpObj->m_btNpcType = 0;
	lpObj->m_bGMSummon = false;
	lpObj->m_Disappear_Monster = 0;
	lpObj->m_Disappear_NewYearMonster = 0;
	lpObj->m_SummonCharDBNum = 0;
	g_EvoMonRenewal.ClearUserInfo(lpObj);
	lpObj->m_bIsHelpMon = false;

	lpObj->m_nITR_Index = -1;
	lpObj->m_nITR_RelicsTick = 0;
	lpObj->m_bITR_GettingRelics = 0;
	lpObj->m_bITR_RegisteringRelics = 0;
	lpObj->m_wITR_NpcType = 0;
	lpObj->m_byITR_StoneState = 99;
	lpObj->m_nITLIndex = -1;
	lpObj->m_bITL_ScheduleInfoSend = false;
	lpObj->m_bITL_GuildRankInfoSend = false;
	lpObj->m_bITL_TournamentInfoSend = false;
	lpObj->m_nITLRelicsTick = 0;
	lpObj->m_bGettingRelics = false;
	lpObj->m_bRegisteringRelics = false;
	lpObj->m_wITLNpcType = 0;
	lpObj->m_byStoneState = 99;
	lpObj->m_byEnterITLCount = 0;
	lpObj->m_bEnterCountLoad = false;
	lpObj->m_byEnterITLUserCount = 0;
	lpObj->m_dwDCTimer = 0;
	lpObj->m_dwOffTime = 0;
	memset(&lpObj->m_BotBuffs,0,sizeof(lpObj->m_BotBuffs));
	lpObj->m_nPhaseLordSilvester = 0;
	lpObj->m_nCoreMagriffiRealIllusion = -1;
	lpObj->m_nCoreMagriffiFakeIllusion = -1;
	lpObj->m_nCoreMagriffiBossMatching = -1;
	lpObj->m_enCoreMagriffiStatus = EN_CORE_MAGRIFFI_STATUS_NONE;
	lpObj->m_bCoreMagriffiFirstBelowLife20Per = false;
	lpObj->m_nRegenGroupNumber = -1;	// dump gObjCharZeroSet 140659592: obj+0x1340 / +0x1344 = -1
	lpObj->m_nRegenGroupSlot = -1;
	lpObj->m_btOpenWarehouse = FALSE;
	for (int k = 0; k < 3; k++)
		lpObj->m_nRecallMonIndex[k] = -1;

	gObjClearViewport(lpObj);
}

void gObjSetTradeOption( int aIndex, int option)
{
	if ( gObjIsConnected(aIndex) == TRUE )
	{
		if ( option == 0 )
		{
			gObj[aIndex].m_Option = 0;
			GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,33), aIndex, 1);
		}
		else
		{
			gObj[aIndex].m_Option |= 1;
			GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,32), aIndex, 1);
		}
	}
}

bool IsDuelEnable(int aIndex)
{
	if ( ObjectMaxRange(aIndex ) == FALSE)
	{
		return false;
	}

	if ( gObjIsConnected(aIndex) == TRUE )
	{
		if ( (gObj[aIndex].m_Option&2) == 2 )
		{
			return true;
		}
	}

	return false;
}

bool IsOnDuel(int aIndex1, int aIndex2)
{
	if( !CHECK_LIMIT(aIndex1, g_ConfigRead.server.GetObjectMax())  || !CHECK_LIMIT(aIndex2, g_ConfigRead.server.GetObjectMax())  )	return false;
	if( gObj[aIndex1].Type != OBJ_USER || gObj[aIndex2].Type != OBJ_USER ) return false;
	if( gObj[aIndex1].m_iDuelUser == aIndex2 && gObj[aIndex2].m_iDuelUser == aIndex1 ) return true;
	return false;
}

void gObjSetDuelOption(int aIndex, int option)
{
	if ( gObjIsConnected(aIndex) == TRUE )
	{
		if ( option == 0 )
		{
			gObj[aIndex].m_Option = 0;
		}
		else
		{
			gObj[aIndex].m_Option |= 2;
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140659E10: DbItemSetInByte (the wing voucher / harmony / restricted item requests of its end
// are sent by the caller gObjSetCharacter)
void DbItemSetInByte(LPOBJ lpObj, struct SDHP_DBCHAR_INFORESULT* lpMsg, bool* bAllItemExist)
{
	int itype;
	int _type;
	CItem item;
	BYTE OptionData;
	WORD hiWord;
	WORD loWord;
	int check;
	bool bIsItemExist = true;

	for(int n = DB_INVENTORY_SIZE; n < INVENTORY_SIZE; n++)
	{
		lpObj->pInventory[n].Clear();
	}

	for(int n = 0; n < DB_INVENTORY_SIZE;n++)
	{
		bIsItemExist = true;
		lpObj->pInventory[n].Clear();
		itype = lpMsg->dbInventory[n*MAX_DBITEM_INFO];

		if(lpMsg->dbInventory[n*MAX_DBITEM_INFO] == 0xFF
			&& (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_NOPTION_DATA] & 0x80) == 0x80
			&& (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION380_DATA] & 0xF0) == 0xF0)
		{
			continue;
		}
		

		itype |= (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION380_DATA] & 0xF0) * 32;
		itype |= DBI_GET_TYPE_BIT13(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION380_DATA]);
		itype |= (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_NOPTION_DATA] & 0x80) * 2;
		_type = itype;

		if(lpMsg->dbInventory[n*MAX_DBITEM_INFO] == 0xFF
			&& (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_NOPTION_DATA] & 0x80) == 0x80
			&& (lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION380_DATA] & 0xF0) == 0xF0)
		{
			itype = -1;
		}

		if(_type == -1)
		{
			continue;
		}

		if(IsItem(_type) == false)
		{
			bIsItemExist = false;

			if(bAllItemExist != 0)
			{
				*bAllItemExist = 0;
			}
		}

		if(bIsItemExist == false)
		{
			lpObj->pInventory[n].m_bItemExist = 0;
			
			g_Log.Add("error-L2 : Unknown Item found [%s][%s] (Type:%d, LEV:%d, DUR:%d OP1:%d, OP2:%d, OP3:%d, NEWOP:%d, SET:%d)",
				lpObj->AccountID,lpObj->Name,lpObj->pInventory[n].m_Type,lpObj->pInventory[n].m_Level,
				lpObj->pInventory[n].m_Durability,lpObj->pInventory[n].m_Option1,
				lpObj->pInventory[n].m_Option2,lpObj->pInventory[n].m_Option3,
				lpObj->pInventory[n].m_NewOption,lpObj->pInventory[n].m_SetOption);

			lpObj->pInventory[n].Clear();
			continue;
		}

		if(_type == ITEMGET(14,17) || _type == ITEMGET(14,18))
		{
			if(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_DUR]==0)
			{
				itype = -1;
			}
		}

		if(_type == ITEMGET(13,49) || _type == ITEMGET(13,50))
		{
			if(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_DUR]==0)
			{
				itype = -1;
			}
		}

		if(_type == ITEMGET(14,19))
		{
			if(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_DUR]==(BYTE)-1)
			{
				itype = -1;
			}
		}

		if(itype != -1)
		{
			item.m_Level = DBI_GET_LEVEL(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION_DATA]);

			if(_type != ITEMGET(14,11))
			{
				if(item.m_Level > 15)
				{
					item.m_Level = 0;
				}
			}
			
			OptionData = lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION_DATA];
			item.m_Option1 = DBI_GET_SKILL(OptionData);
			item.m_Option2 = DBI_GET_LUCK(OptionData);
			item.m_Option3 = DBI_GET_OPTION(OptionData);
			item.m_Option3 |= DBI_GET_OPTION16(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_NOPTION_DATA]) >> 4;

			item.m_Durability = lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_DUR];
			item.m_JewelOfHarmonyOption = lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_JOH_DATA];
			item.m_ItemOptionEx = DBI_GET_380OPTION(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_OPTION380_DATA]);

			if(item.m_ItemOptionEx)
			{
				item.m_Type = itype;

				if(g_kItemSystemFor380.Is380Item(&item)==false)
				{
					item.m_ItemOptionEx = 0;
					g_Log.Add("[380Item][%s][%s] Invalid 380 Item Option in Inventory pos[%d]",
						lpObj->AccountID,lpObj->Name,n);
				}
			}

			BYTE SocketOption[5];
			BYTE SocketOptionIndex = 0xFF;
			memset(&SocketOption, 0xFF, 5);

			// dump 14065A17C: socket, pentagram, errtel, 2.5 wing (KindB 76), ride pet (79), artifact and wing core items keep the five
			// socket bytes and the bonus index; a mithril only the bonus index; the other items (earring, graded wing, guardian, legendary
			// options and the S22 excellent option numbers 6.. live there) keep the bytes with 0 read as empty (0xFF) and bonus 0.
			// CItem::Convert then keeps them by item kind
			if (g_SocketOptionSystem.IsEnableSocketItem(itype) == true || g_PentagramSystem.IsKindPentagram(itype) == true || g_PentagramSystem.IsErrtel(itype) == true ||
				GetItemKindB(itype) == ITEM_KIND_B_WING_2_5 || GetItemKindB(itype) == ITEM_KIND_B_RIDE_PET || g_ArtifactSystem.IsArtifactItem(itype) == true ||
				g_WingCoreSystem.IsCoreWing(itype) == true || g_WingCoreSystem.IsWingCoreItem(itype) == true)
			{
				for (int i = 0; i < 5; i++)
				{
					SocketOption[i] = lpMsg->dbInventory[((n*MAX_DBITEM_INFO) + DBI_SOCKET_1) + i];
				}

				SocketOptionIndex = lpMsg->dbInventory[n*MAX_DBITEM_INFO + DBI_JOH_DATA];
			}
			else if (g_PentagramSystem.IsMithril(itype) == true)
			{
				SocketOptionIndex = lpMsg->dbInventory[n*MAX_DBITEM_INFO + DBI_JOH_DATA];
			}
			else
			{
				for (int i = 0; i < 5; i++)
				{
					BYTE btSocket = lpMsg->dbInventory[((n*MAX_DBITEM_INFO) + DBI_SOCKET_1) + i];
					SocketOption[i] = btSocket != 0 ? btSocket : 0xFF;
				}

				SocketOptionIndex = 0;
			}

			// dump 14065A331: the event tickets (13,16..18 / 13,49..51 / 14,17..19) are loaded without level
			if ((itype >= ITEMGET(13,16) && itype <= ITEMGET(13,18)) || (itype >= ITEMGET(13,49) && itype <= ITEMGET(13,51)) || (itype >= ITEMGET(14,17) && itype <= ITEMGET(14,19)))
			{
				item.m_Level = 0;
			}

			// dump 14065A36D: the old jewel bundles are loaded as stacked jewels, durability (level + 1) * 10, level 0
			int iBundleJewel = -1;

			switch (itype)
			{
				case ITEMGET(12,30):
					iBundleJewel = ITEMGET(14,13);
					break;
				case ITEMGET(12,31):
					iBundleJewel = ITEMGET(14,14);
					break;
				case ITEMGET(12,136):
					iBundleJewel = ITEMGET(14,16);
					break;
				case ITEMGET(12,137):
					iBundleJewel = ITEMGET(14,22);
					break;
				case ITEMGET(12,138):
					iBundleJewel = ITEMGET(14,31);
					break;
				case ITEMGET(12,139):
					iBundleJewel = ITEMGET(14,41);
					break;
				case ITEMGET(12,140):
					iBundleJewel = ITEMGET(14,42);
					break;
				case ITEMGET(12,141):
					iBundleJewel = ITEMGET(12,15);
					break;
				case ITEMGET(12,142):
					iBundleJewel = ITEMGET(14,43);
					break;
				case ITEMGET(12,143):
					iBundleJewel = ITEMGET(14,44);
					break;
			}

			if (iBundleJewel != -1)
			{
				item.m_Durability = (float)(item.m_Level * 10 + 10);
				item.m_Level = 0;
				itype = iBundleJewel;
				_type = iBundleJewel;
			}

			// dump 14065A42F: common jewels (KindB 56) and refine stones (59) with durability 0 count as one
			if ((GetItemKindB(_type) == ITEM_KIND_B_COMMON_JEWEL || GetItemKindB(_type) == ITEM_KIND_B_JEWELOFHARMONY_REFINE_STONE) && item.m_Durability == 0.0f)
			{
				item.m_Durability = 1.0f;
			}

			// dump 14065A45B: the divine spirits always have their skill
			int iSpiritType = gObjGetSpiritPetType(itype);

			if (iSpiritType >= SPIRIT_PET_FIRE_DIVINE_SPIRIT && iSpiritType <= SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT)
			{
				item.m_Option1 = 1;
			}

			item.m_PeriodItemOption = (lpMsg->dbInventory[n*MAX_DBITEM_INFO + DBI_OPTION380_DATA] & 6) >> 1;

			item.Convert(itype,item.m_Option1,item.m_Option2,item.m_Option3,DBI_GET_NOPTION(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_NOPTION_DATA]),lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SOPTION_DATA],item.m_ItemOptionEx, SocketOption, SocketOptionIndex, item.m_PeriodItemOption, CURRENT_DB_VERSION);
			for (int iExt = 0; iExt < MAX_ITEM_EXTOPTION; iExt++)
			{
				item.m_ExtOption[iExt] = lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_EXTOPTION_1+iExt];
			}

			if(_type == ITEMGET(14,7))
			{

			}

			else
			{
				if (_type >= ITEMGET(14, 0) && _type <= ITEMGET(14, 8)
					|| _type >= ITEMGET(14, 38) && _type <= ITEMGET(14, 40))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}
				//Begin CashShop Items
				else if (_type == ITEMGET(14, 70) || _type == ITEMGET(14, 71))//cashshop
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}

				if (_type == ITEMGET(14, 78) || _type == ITEMGET(14, 79)
					|| _type == ITEMGET(14, 80) || _type == ITEMGET(14, 81)
					|| _type == ITEMGET(14, 82))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}

				if (_type == ITEMGET(14, 63) || _type == ITEMGET(14, 64))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}
				//End CashShop Fucntions
				else if (_type >= ITEMGET(14, 46) && _type <= ITEMGET(14, 50))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}
				else if (_type >= ITEMGET(14, 35) && _type <= ITEMGET(14, 37))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}

				else if (_type == ITEMGET(13, 51))
				{
					if (item.m_Durability == 0.0f)
					{
						item.m_Durability = 1.0f;
					}
				}

				// dump 14065A5D1: every item above also gets the level 3 limit below; 13,70 with durability 1 gets its base durability
				if (_type == ITEMGET(13, 70))
				{
					if (item.m_Durability == 1.0f)
					{
						item.m_Durability = item.m_BaseDurability;
					}
				}

				else if (_type != ITEMGET(13, 10) && _type != ITEMGET(14, 29) && _type != ITEMGET(14, 21))
				{
					if (item.m_Level == 3)
					{
						if (item.m_Durability > item.m_BaseDurability && bIsItemExist == 1)
						{
							item.m_Durability = item.m_BaseDurability;
						}
					}
				}
			}

			int iMaxOverlap = IsOverlapItem(item.m_Type);

			if (iMaxOverlap != 0)
			{
				if (item.m_Durability > iMaxOverlap)
				{
					item.m_Durability = iMaxOverlap;
				}
			}

			lpObj->pInventory[n].m_Option1 = item.m_Option1;
			lpObj->pInventory[n].m_Option2 = item.m_Option2;
			lpObj->pInventory[n].m_Option3 = item.m_Option3;
			lpObj->pInventory[n].m_JewelOfHarmonyOption = item.m_JewelOfHarmonyOption;
			lpObj->pInventory[n].m_ItemOptionEx = item.m_ItemOptionEx;

			DWORD hidword = MAKE_NUMBERDW(MAKE_NUMBERW(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL1], lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL2]), MAKE_NUMBERW(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL3], lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL4]));
			DWORD lodword = MAKE_NUMBERDW(MAKE_NUMBERW(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL5], lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL6]), MAKE_NUMBERW(lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL7], lpMsg->dbInventory[n*MAX_DBITEM_INFO+DBI_SERIAL8]));
			item.m_Number = MAKEQWORD(hidword, lodword);

			gObjInventoryInsertItemPos(lpObj->m_Index,item,n,0);

			if(item.m_Type == ITEMGET(14,64))
			{
				gObjInventoryDeleteItem(lpObj->m_Index, n);
			}
			if(item.m_Type == ITEMGET(13,107) && item.m_Durability <= 0.0f)
			{
				gObjInventoryDeleteItem(lpObj->m_Index, n);
			}
		}
	}
	gObjRequestPetItemInfo(lpObj->m_Index, 0);
}

// S22 IGC.GameServer_R_dump.exe sub_14065AFC0; final stats feed CalcAbilityGauge.
// Local validation binds the object once before consulting its player data.
void gObjSetBP(int aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	int Strength = g_CharacterStatInfo.GetAddStat(lpObj, 0, 3);
	int Dexterity = g_CharacterStatInfo.GetAddStat(lpObj, 1, 3);
	int Vitality = g_CharacterStatInfo.GetAddStat(lpObj, 2, 3);
	int Energy = g_CharacterStatInfo.GetAddStat(lpObj, 3, 3);
	int Leadership = g_CharacterStatInfo.GetAddStat(lpObj, 4, 3);

	// S22 dump 14065AFC0: MaxBP = CalcCharacter.lua CalcAbilityGauge(Class, Str, Dex, Vit, Ene, Cmd, Level, MasterLevel)
	// (the stats are the totals, 1406A13C0 type 3), 0 when the Lua call fails; the dump has no per class formula
	gObjCalCharacter.CalcAbilityGauge(lpObj, Strength, Dexterity, Vitality, Energy, Leadership);
}

// S22 IGC.GameServer_R_dump.exe sub_14065B0F0: full character load, native/protected ranges through 140661AAA.
// Local integration: terminate the BattleCore display name explicitly; conversion lookup semantics remain original.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
// Local SDK clock integration of S22 sub_140697800/sub_140697B90: preserve the shared QWORD recovery clock producers without changing eligibility.
bool gObjSetCharacter(LPBYTE lpdata, int aIndex)
{
	WORD itype;
	int n;
	char szCharName[MAX_ACCOUNT_LEN + 1];
	SDHP_DBCHAR_INFORESULT* lpMsg = (SDHP_DBCHAR_INFORESULT*)lpdata;

	// Check in position
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected < PLAYER_LOGGED)
	{
		return FALSE;
	}

	if (lpObj->Connected == PLAYER_PLAYING)
	{
		g_Log.AddC(TColor::Red, "error-L1: (%s/%s)Received reconnect message while playing game. Forced to disconnect", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	// S22 (dump 14065B0F0): evolution bits 0/1/3/7/15, classes that start on the second evolution 0/2/6/14
	int iDbClass = lpMsg->Class >> 4;
	int iDbEvo = lpMsg->Class & 0x0F;

	if (iDbClass == CLASS_MAGUMSA || iDbClass == CLASS_DARKLORD || iDbClass == CLASS_RAGEFIGHTER || iDbClass == CLASS_GROWLANCER)
	{
		if (iDbEvo != 0 && iDbEvo != 2 && iDbEvo != 6 && iDbEvo != 14)
		{
			return FALSE;
		}
	}
	else if (iDbEvo != 0 && iDbEvo != 1 && iDbEvo != 3 && iDbEvo != 7 && iDbEvo != 15)
	{
		return FALSE;
	}

	gObjCharZeroSet(aIndex);

	if (g_MixSystem.ChaosBoxInit(lpObj) == FALSE)
	{
		g_Log.Add("error-L1 : ChaosBox Init error %s %d", __FILE__, __LINE__);
	}

	lpObj->m_PosNum = 0;
	lpObj->Level = lpMsg->Level;
	lpObj->m_PlayerData->LevelUpPoint = lpMsg->LevelUpPoint;
	lpObj->m_PlayerData->DbClass = lpMsg->Class;
	lpObj->Class = lpMsg->Class >> 4;
	// S22 DbClass: class << 4 | evolution bits (1 = 2nd, 3 = 3rd, 7 = 4th, 15 = 5th); ChangeUP keeps the 9.5 meaning (evolution level 0..4)
	lpObj->m_PlayerData->ChangeUP = ((lpMsg->Class & 0x01) != 0) + ((lpMsg->Class & 0x02) != 0) + ((lpMsg->Class & 0x04) != 0) + ((lpMsg->Class & 0x08) != 0);

	szCharName[MAX_ACCOUNT_LEN] = 0;
	memcpy(szCharName, lpMsg->Name, MAX_ACCOUNT_LEN);
	strcpy(lpObj->Name, szCharName);

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		std::string tmpCmpName;
		tmpCmpName.insert(0, lpObj->Name, MAX_ACCOUNT_LEN);

		const char* lpRealName = lpObj->m_PlayerData->m_NameConvertOfUBF.ConvertNameToRealName(tmpCmpName.c_str());

		strncpy(lpObj->m_PlayerData->m_RealNameOfUBF, lpRealName, MAX_ACCOUNT_LEN);
		lpObj->m_PlayerData->m_RealNameOfUBF[MAX_ACCOUNT_LEN] = 0;
		lpObj->m_PlayerData->m_nServerCodeOfHomeWorld = lpObj->m_PlayerData->m_NameConvertOfUBF.FindServerCodeAtCharacterName(tmpCmpName.c_str());
	}

	if (lpObj->Level < 1)
	{
		g_Log.AddC(TColor::Red, "error : %s Level Zero", lpMsg->Name);
		return FALSE;
	}

	lpObj->X = lpMsg->MapX;
	lpObj->Y = lpMsg->MapY;
	lpObj->StartX = lpObj->X;
	lpObj->StartY = lpObj->Y;

	// Validate the WORD from the DB before narrowing it to the SDK's BYTE map slot.
	if (MAX_MAP_RANGE(lpMsg->MapNumber) == FALSE)
	{
		g_Log.Add("error : Map Number max over. %s %d", __FILE__, __LINE__);
		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}
	else
	{
		lpObj->MapNumber = (BYTE)lpMsg->MapNumber;
	}

	if (lpObj->Level < 6)
	{
		if (lpObj->Class == 2)
		{
			lpObj->MapNumber = MAP_INDEX_NORIA;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
		}
		else if (lpObj->Class == 5)
		{
			short sX;
			short sY;
			short sLVL;
			unsigned char btMAPNUM = lpObj->MapNumber;
			unsigned char btDIR;

			int iMapNumber = gGateC.GetGate(267, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

			if (iMapNumber >= 0)
			{
				lpObj->MapNumber = btMAPNUM;
				lpObj->X = sX;
				lpObj->Y = sY;
			}
		}
		else
		{
			lpObj->MapNumber = MAP_INDEX_RORENCIA;
			MapC[lpObj->MapNumber].GetLevelPos(lpObj->Level, lpObj->X, lpObj->Y);
		}
	}

	if (DS_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	if (BC_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
		lpObj->m_cBloodCastleIndex = -1;
		lpObj->m_cBloodCastleSubIndex = -1;
		lpObj->m_iBloodCastleEXP = 0;
		lpObj->m_bBloodCastleComplete = 0;
	}

	else
	{
		lpObj->m_cBloodCastleIndex = -1;
		lpObj->m_cBloodCastleSubIndex = -1;
		lpObj->m_iBloodCastleEXP = 0;
		lpObj->m_bBloodCastleComplete = 0;
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		}
		else
		{
			lpObj->MapNumber = MAP_INDEX_DEVIAS;
		}

		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	lpObj->m_bCCF_UI_Using = 0;
	lpObj->m_nCCF_BlowTime = 0;
	lpObj->m_byCCF_CanEnter = 0;
	lpObj->m_nCCF_CertiTick = 0;
	lpObj->m_nCCF_UserIndex = -1;
	lpObj->m_nCCF_BlowTime = 0;
	lpObj->m_byKillUserCount = 0;
	lpObj->m_byKillMobCount = 0;
	lpObj->m_bCCF_Quit_Msg = 0;

	if (lpObj->MapNumber == MAP_INDEX_REFUGEE)
	{
		lpObj->MapNumber = MAP_INDEX_BARRACKS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	if (lpObj->MapNumber == MAP_INDEX_FEREA &&
		(g_FereaBossZone.IsUserFereaBossBattles(lpObj->X, lpObj->Y) == true || g_FereaBossZone.IsUserFereaBossBattlesNearTheDoor(lpObj->X, lpObj->Y) == true))
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = MAP_INDEX_FEREA;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(509, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_NIXIES_LAKE && g_NixiesLakeBossZone.IsBossZone(lpObj->X, lpObj->Y) == true)
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = MAP_INDEX_NIXIES_LAKE;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(522, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_ACHERON || lpObj->MapNumber == MAP_INDEX_DEBENTER)
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = MAP_INDEX_ACHERON;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(417, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_SANTAVILLAGE && gGateC.CheckGateLevel(aIndex, 22) == false) // season4 add-on
	{
		if (lpObj->Class == CLASS_ELF)
		{
			lpObj->MapNumber = MAP_INDEX_NORIA;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
		}
		else if (lpObj->Class == CLASS_SUMMONER)
		{
			lpObj->MapNumber = MAP_INDEX_ELBELAND;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
		}
		else
		{
			lpObj->MapNumber = MAP_INDEX_RORENCIA;
			MapC[lpObj->MapNumber].GetLevelPos(lpObj->Level, lpObj->X, lpObj->Y);
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_ARCA_WAR || lpObj->MapNumber == MAP_INDEX_DEBENTER_ARCA_WAR)
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = MAP_INDEX_NORIA;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(27, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (IMPERIAL_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	if (CC_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	// dump 14065D666: Common.ini [Kalima] KalimaLeaveMode 1, a character entering in Kalima (another channel) goes to Devias
	if (KALIMA_MAP_RANGE(lpObj->MapNumber) != FALSE && g_ConfigRead.data.common.KalimaLeaveMode == true)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	lpObj->m_cChaosCastleIndex = -1;
	lpObj->m_cChaosCastleSubIndex = -1;
	lpObj->m_iChaosCastleBlowTime = 0;
	lpObj->m_cKillUserCount = 0;
	lpObj->m_cKillMonsterCount = 0;

	if (ITL_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		}

		else
		{
			lpObj->MapNumber = MAP_INDEX_ELBELAND;
		}

		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	if (IT_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		}

		else
		{
			lpObj->MapNumber = MAP_INDEX_ELBELAND;
		}

		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
		lpObj->m_cIllusionTempleIndex = -1;
	}

	else
	{
		lpObj->m_cIllusionTempleIndex = -1;
	}

	if (DG_MAP_RANGE(lpObj->MapNumber) != FALSE)
	{
		lpObj->MapNumber = MAP_INDEX_ELBELAND;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		if (lpObj->MapNumber == MAP_INDEX_KANTURU_BOSS)
		{
			short sX;
			short sY;
			short sLVL;
			BYTE btMAPNUM = lpObj->MapNumber;
			BYTE btDIR;

			int iMapNumber = gGateC.GetGate(137, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

			if (iMapNumber >= 0)
			{
				lpObj->MapNumber = btMAPNUM;
				lpObj->X = sX;
				lpObj->Y = sY;
			}
		}
	}

	else
	{
		if (lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
		{
			if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
			{
				short sX;
				short sY;
				short sLVL;
				BYTE btMAPNUM = lpObj->MapNumber;
				BYTE btDIR;

				int iMapNumber = gGateC.GetGate(100, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

				if (iMapNumber >= 0)
				{
					lpObj->MapNumber = btMAPNUM;
					lpObj->X = sX;
					lpObj->Y = sY;
					lpObj->m_sDestMapNumber = btMAPNUM;
					lpObj->m_btDestX = sX;
					lpObj->m_btDestY = sY;
				}
			}
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_CASTLEHUNTZONE)
	{
		short sX;
		short sY;
		short sLVL;
		BYTE btMAPNUM = lpObj->MapNumber;
		BYTE btDIR;

		int iMapNumber = gGateC.GetGate(106, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
			lpObj->m_sDestMapNumber = btMAPNUM;
			lpObj->m_btDestX = sX;
			lpObj->m_btDestY = sY;
		}
	}

	if (lpObj->m_bMapSvrMoveReq == true)
	{
		short sSVR_CODE = ::g_MapServerManager.CheckMoveMapSvr(lpObj->m_Index, lpObj->m_sDestMapNumber, lpObj->m_sPrevMapSvrCode, lpObj->m_wMapSvrMoveData);

		if (sSVR_CODE == g_ConfigRead.server.GetGameServerCode())
		{
			lpObj->MapNumber = lpObj->m_sDestMapNumber;
			lpObj->X = lpObj->m_btDestX;
			lpObj->Y = lpObj->m_btDestY;
			lpObj->StartX = lpObj->X;
			lpObj->StartY = lpObj->Y;
		}

		else
		{
			g_Log.AddC(TColor::Red, "[MapServerMng] Dest Map Server doesn't have Map [%s][%s] : %d",
					   lpObj->AccountID, lpObj->Name, lpObj->m_sDestMapNumber);
			gObjDel(lpObj->m_Index);

			return FALSE;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_LORENMARKET)
	{
		BYTE btAttr = MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y);

		if ((btAttr & 1) != 1)
		{
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
			lpObj->StartX = lpObj->X;
			lpObj->StartY = lpObj->Y;
		}
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		BYTE btAttr = MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y);

		if ((btAttr & 1) != 1)
		{
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
			lpObj->StartX = lpObj->X;
			lpObj->StartY = lpObj->Y;
		}
	}

	if (g_MapAttr.CheckVIP(lpObj->MapNumber) > lpObj->m_PlayerData->VipType)
	{
		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetLevelPos(lpObj->Level, lpObj->X, lpObj->Y);
	}

	BYTE attr = MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y);
	int result;
	short x;
	short y;
	BYTE mapNumber;
	BYTE dir;
	short level;
	int gt;
	int userlevel;

	if ((attr & 4) == 4 || (attr & 8) == 8)
	{
		g_Log.Add("error: Invalid place to be located causes modifying location");
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	// dump 14065CA76: on the Last Man Standing map while a room is active, the character starts at the start gate of its class
	if (lpObj->MapNumber == g_LastManStanding.GetMapNumber() && g_LastManStanding.IsAnyRoomActive() == true)
	{
		short sX;
		short sY;
		short sLVL;
		BYTE btMAPNUM = lpObj->MapNumber;
		BYTE btDIR;

		if (gGateC.GetGate(DCInfo.DefClass[lpObj->Class].GateNumber, sX, sY, btMAPNUM, btDIR, sLVL) >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	// dump 14065CB8C: on a hunt point battle map while the battle is enabled, the character starts in Devias
	if (g_HuntPointSystem.IsEnable() == true && g_HuntPointSystem.IsBattleEnable() == true && g_HuntPointSystem.IsBattleMap(lpObj->MapNumber) == true &&
		lpObj->m_bMapSvrMoveReq == false)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
	}

	mapNumber = MAP_INDEX_RORENCIA;
	userlevel = lpObj->Level;
	x = lpObj->X;
	y = lpObj->Y;
	dir = lpObj->Dir;
	level = lpObj->Level;
	mapNumber = lpObj->MapNumber;
	gt = 0;

	if (g_MapAttr.CheckBlockEntry(lpObj->MapNumber) == true)
	{
		g_Log.Add("[%s][Forced Move From %s to Lorencia] (%s)(%s) (BeforeMap:%d(%d/%d))",
				  Lang.GetMap(0, lpObj->MapNumber), Lang.GetMap(0, lpObj->MapNumber), lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);

		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	if (g_ConfigRead.server.IsNonPvP() == TRUE && (g_NewPVP.IsVulcanusMap(lpObj->MapNumber) || g_NewPVP.IsPKFieldMap(lpObj->MapNumber)))
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = lpObj->MapNumber;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(17, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (g_ConfigRead.server.IsNonPvP() == FALSE && g_NewPVP.IsPKFieldMap(lpObj->MapNumber))
	{
		short sX;
		short sY;
		short sLVL;
		unsigned char btMAPNUM = lpObj->MapNumber;
		unsigned char btDIR;

		int iMapNumber = gGateC.GetGate(17, (short&)sX, (short&)sY, (BYTE&)btMAPNUM, (BYTE&)btDIR, (short&)sLVL);

		if (iMapNumber >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_HATCHERY &&
		(g_Raklion.GetRaklionState() == RAKLION_STATE_CLOSE_DOOR ||
		 g_Raklion.GetRaklionState() == RAKLION_STATE_ALL_USER_DIE ||
		 g_Raklion.GetRaklionState() == RAKLION_STATE_NOTIFY_4 ||
		 g_Raklion.GetRaklionState() == RAKLION_STATE_END)) // season4 add-on
	{
		gt = 286;
	}

	if (lpObj->MapNumber == MAP_INDEX_RAKLION) // season4 add-on
	{
		g_RaklionUtil.NotifyRaklionCurrentState(lpObj->m_Index, g_Raklion.GetRaklionState(), g_Raklion.GetRaklionStateDetail());
	}

	if (lpObj->MapNumber == MAP_INDEX_DEVIAS)
	{
		gt = 22;
	}
	else if (lpObj->MapNumber == MAP_INDEX_NORIA)
	{
		gt = 27;
	}
	else if (lpObj->MapNumber == MAP_INDEX_LOSTTOWER)
	{
		gt = 42;
	}

	if (gt > 0)
	{
		result = gGateC.GetGate(gt, x, y, mapNumber, dir, level);

		if (result >= 0)
		{
			if (lpObj->Class == CLASS_DARKLORD || lpObj->Class == CLASS_MAGUMSA ||
				lpObj->Class == CLASS_RAGEFIGHTER || lpObj->Class == CLASS_GROWLANCER)
			{
				if (level > 0)
				{
					level = level / 3 * 2;
				}
			}

			if (level != 0 && lpObj->Level < level)
			{
				if (lpObj->Class == CLASS_ELF) // Elf
				{
					lpObj->MapNumber = MAP_INDEX_NORIA;
					MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, lpObj->X, lpObj->Y);
				}
				else if (lpObj->Class == CLASS_SUMMONER)
				{
					lpObj->MapNumber = MAP_INDEX_ELBELAND;
					MapC[lpObj->MapNumber].GetLevelPos(lpObj->Level, lpObj->X, lpObj->Y);
				}
				else
				{
					lpObj->MapNumber = MAP_INDEX_RORENCIA;
					MapC[lpObj->MapNumber].GetLevelPos(lpObj->Level, lpObj->X, lpObj->Y);
				}
			}
		}
		else
		{
			g_Log.Add("error : %d (%s %d)", result, __FILE__, __LINE__);
		}
	}

	// dump 14065D7E9: a map with MoveToGate (MapAttribute.xml) sends the character to that gate when it enters the game
	int iMoveToGate = g_MapAttr.GetMoveToGate(lpObj->MapNumber);

	if (iMoveToGate > 0)
	{
		short sX;
		short sY;
		short sLVL;
		BYTE btMAPNUM = lpObj->MapNumber;
		BYTE btDIR;

		if (gGateC.GetGate(iMoveToGate, sX, sY, btMAPNUM, btDIR, sLVL) >= 0)
		{
			lpObj->MapNumber = btMAPNUM;
			lpObj->X = sX;
			lpObj->Y = sY;
			lpObj->m_sDestMapNumber = btMAPNUM;
			lpObj->m_btDestX = (BYTE)sX;
			lpObj->m_btDestY = (BYTE)sY;
		}
	}

	// dump 14065D8F0: in Devias while the Ice Wind Valley battle is playing, the character starts outside the castle
	if (lpObj->MapNumber == MAP_INDEX_DEVIAS && g_IceWindValley.IsEnabled() == true && g_IceWindValley.GetState() == ICEWIND_STATE_PLAYING)
	{
		lpObj->X = 197 + rand() % 10;
		lpObj->Y = 35 + rand() % 10;
	}

	lpMsg->MapX = lpObj->X;
	lpMsg->MapY = lpObj->Y;
	lpObj->TX = lpMsg->MapX;
	lpObj->TY = lpMsg->MapY;
	lpObj->m_OldX = lpObj->X;
	lpObj->m_OldY = lpObj->Y;
	lpObj->m_PlayerData->Experience = lpMsg->Exp;

	if (lpMsg->mlNextExp == NULL && lpMsg->mLevel == NULL && lpMsg->mlExp == NULL)
	{
		g_MasterLevelSkillTreeSystem.InitData(lpObj);
	}

	else
	{
		lpObj->m_PlayerData->MasterLevel = lpMsg->mLevel;
		g_MasterLevelSkillTreeSystem.SetLoadedExp(lpObj, lpMsg->mlExp, lpMsg->mlNextExp); // per level master exp (legacy cumulative rows converted)
		lpObj->m_PlayerData->MasterPoint = lpMsg->mlPoint;
	}

	lpObj->m_PlayerData->Strength = lpMsg->Str;
	lpObj->m_PlayerData->Dexterity = lpMsg->Dex;
	lpObj->m_PlayerData->Vitality = lpMsg->Vit;
	lpObj->m_PlayerData->Energy = lpMsg->Energy;
	lpObj->Life = lpMsg->Life;
	// lpObj->Life /= 10.0f;
	lpObj->MaxLife = lpMsg->MaxLife;
	// lpObj->MaxLife /= 10.0f;
	lpObj->Mana = lpMsg->Mana;
	// lpObj->Mana /= 10.0f;
	lpObj->MaxMana = lpMsg->MaxMana;
	// lpObj->MaxMana /= 10.0f;
	lpObj->m_PlayerData->Money = lpMsg->Money;
	lpObj->Leadership = lpMsg->Leadership;
	lpObj->ChatLimitTime = lpMsg->ChatLitmitTime;
	lpObj->m_PlayerData->iFruitPoint = lpMsg->FruitDecPoint;
	lpObj->m_PlayerData->m_iFruitAddPoint = lpMsg->FruitAddPoint;
	lpObj->m_PlayerData->m_bOpenHuntingLog = lpMsg->OpenHuntingLog != 0;
	lpObj->m_PlayerData->m_iStatGP = lpMsg->StatGP;
	lpObj->m_PlayerData->m_iStatCoin = lpMsg->StatCoin;
	lpObj->m_PlayerData->m_i4thSkillPoint = lpMsg->i4thSkillPoint;
	lpObj->m_PlayerData->m_wAddStrength = lpMsg->AddStrength;
	lpObj->m_PlayerData->m_wAddDexterity = lpMsg->AddDexterity;
	lpObj->m_PlayerData->m_wAddVitality = lpMsg->AddVitality;
	lpObj->m_PlayerData->m_wAddEnergy = lpMsg->AddEnergy;
	lpObj->m_PlayerData->m_wAddLeadership = lpMsg->AddLeadership;
	lpObj->m_PlayerData->m_iGrandResets = lpMsg->GrandResets;
	lpObj->m_PlayerData->m_iMonStat = lpMsg->MonStat;
	lpObj->m_PlayerData->m_iPCR = lpMsg->PCR;
	lpObj->m_PlayerData->m_iLVLB = lpMsg->LVLB;
	lpObj->m_PlayerData->m_iAge = lpMsg->Age;
	lpObj->m_PlayerData->m_iCJL = lpMsg->CJL;
	lpObj->m_PlayerData->m_btStarterInventory = lpMsg->StarterInventory;
	lpObj->m_PlayerData->m_btWingCoreType = lpMsg->WingCoreType;
	lpObj->m_PlayerData->m_btWingCoreLevel = lpMsg->WingCoreLevel;
	// the dump load is virtualized; the save (GJSetCharacterInfo 1403B5C40) writes PlayerData+85269 / +85270 to these columns
	lpObj->m_PlayerData->m_btGiantMountGrade = lpMsg->GiantMountType;
	lpObj->m_PlayerData->m_bGiantMountRide = lpMsg->GiantMountWear != 0 && lpMsg->GiantMountType != 0;
	lpObj->m_PlayerData->m_bGiantMountQuest = lpMsg->GiantMountType != 0;
	lpObj->m_PlayerData->m_i64LastFreePotionUseTime = lpMsg->LastFreePotionUseTime;
	lpObj->m_PlayerData->m_iCharacterDbNumber = lpMsg->DbNumber;
	lpObj->m_PlayerData->m_iResets = lpMsg->resets;
	lpObj->WinDuels = lpMsg->WinDuels;
	lpObj->LoseDuels = lpMsg->LoseDuels;
	lpObj->GameMaster = lpMsg->GmCode;
	lpObj->PenaltyMask = lpMsg->PenaltyMask;
	lpObj->m_PlayerData->AgilityCheckDelay = GetTickCount();
	lpObj->m_PlayerData->AgilityCheckCount = 0;

	if (lpObj->m_PlayerData->Strength > g_MaxStrength)
	{
		lpObj->m_PlayerData->Strength = g_MaxStrength;
		lpMsg->Str = g_MaxStrength;
	}

	if (lpObj->m_PlayerData->Dexterity > g_MaxAgility)
	{
		lpObj->m_PlayerData->Dexterity = g_MaxAgility;
		lpMsg->Dex = g_MaxAgility;
	}

	if (lpObj->m_PlayerData->Vitality > g_MaxVitality)
	{
		lpObj->m_PlayerData->Vitality = g_MaxVitality;
		lpMsg->Vit = g_MaxVitality;
	}

	if (lpObj->m_PlayerData->Energy > g_MaxEnergy)
	{
		lpObj->m_PlayerData->Energy = g_MaxEnergy;
		lpMsg->Energy = g_MaxEnergy;
	}

	if (lpObj->Leadership > g_MaxCommand)
	{
		lpObj->Leadership = g_MaxCommand;
		lpMsg->Leadership = g_MaxCommand;
	}

	if (lpObj->Mana < 1.0f)
	{
		lpObj->Mana = 1.0f;
	}

	if (lpObj->Life < 1.0f)
	{
		lpObj->Life = 1.0f;
	}

	lpObj->MaxLife = DCInfo.DefClass[lpObj->Class].Life + ((lpObj->Level + lpObj->m_PlayerData->MasterLevel) - 1) * DCInfo.DefClass[lpObj->Class].LevelLife + ((lpObj->m_PlayerData->Vitality - DCInfo.DefClass[lpObj->Class].Vitality) * DCInfo.DefClass[lpObj->Class].VitalityToLife);
	lpObj->MaxMana = DCInfo.DefClass[lpObj->Class].Mana + ((lpObj->Level + lpObj->m_PlayerData->MasterLevel) - 1) * DCInfo.DefClass[lpObj->Class].LevelMana + ((lpObj->m_PlayerData->Energy - DCInfo.DefClass[lpObj->Class].Energy) * DCInfo.DefClass[lpObj->Class].EnergyToMana);

	if (lpObj->Life > lpObj->MaxLife)
	{
		lpObj->Life = lpObj->MaxLife;
	}

	if (lpObj->Mana > lpObj->MaxMana)
	{
		lpObj->Mana = lpObj->MaxMana;
	}

	lpObj->VitalityToLife = DCInfo.DefClass[lpObj->Class].VitalityToLife;
	lpObj->EnergyToMana = DCInfo.DefClass[lpObj->Class].EnergyToMana;

	gObjSetBP(aIndex);
	lpObj->BP = lpObj->MaxBP / 2;
	::gObjCalcMaxLifePower(lpObj->m_Index);
	lpObj->m_PK_Count = lpMsg->PkCount;
	lpObj->m_PK_Level = lpMsg->PkLevel;
	lpObj->m_PK_Time = lpMsg->PkTime;

	lpObj->m_PlayerData->m_InventoryExpansion = lpMsg->InventoryExpansion;
	lpObj->m_PlayerData->m_WarehouseExpansion = lpMsg->WarehouseExpansion;

	if (lpObj->m_PK_Level == 3)
	{
		lpObj->m_PK_Count = 0;
		lpObj->m_PK_Time = 0;
	}

	lpObj->MaxRegenTime = 4000; // Resurrection of the player if die
	lpObj->m_MoveSpeed = 1000;

	memcpy(lpObj->m_PlayerData->m_Quest, lpMsg->dbQuest, sizeof(lpObj->m_PlayerData->m_Quest));

	if (lpObj->m_PlayerData->m_Quest[0] == 0)
	{
		memset(lpObj->m_PlayerData->m_Quest, (BYTE)-1, sizeof(lpObj->m_PlayerData->m_Quest));
	}

	if (::g_QuestInfo.GetQuestState(lpObj, 2) == 2) // Ring of Honor
	{
		if (lpObj->Level < /*QUEST_MINLEVEL_PLUSSTAT*/ 1) // Repair Bug of Marlon Before
		{
			::g_QuestInfo.ReSetQuestState(lpObj, 2);
			g_Log.Add("[%s][%s] Find Invalid QuestInfo (%d)",
					  lpObj->AccountID, lpObj->Name, 2);
		}
		else
		{
			lpObj->m_PlayerData->PlusStatQuestClear = true;
		}
	}

	if (::g_QuestInfo.GetQuestState(lpObj, 3) == 2) // Dark Stone
	{
		if (lpObj->Level < /*QUEST_MINLEVEL_PLUSSTAT*/ 1) // Repair Bug of Marlon After
		{
			::g_QuestInfo.ReSetQuestState(lpObj, 3);
			g_Log.Add("[%s][%s] Find Invalid QuestInfo (%d)",
					  lpObj->AccountID, lpObj->Name, 3);
		}
		else
		{
			lpObj->m_PlayerData->ComboSkillquestClear = true;
		}
	}

	if (::g_QuestInfo.GetQuestState(lpObj, 14) == 2) // dump 14065F5D5: 5th Class - Giant Mount (2)
	{
		if (lpObj->Level < 1)
		{
			::g_QuestInfo.ReSetQuestState(lpObj, 14);
			g_Log.Add("[%s][%s] Find Invalid QuestInfo (%d)", lpObj->AccountID, lpObj->Name, 14);
		}
		else
		{
			lpObj->m_PlayerData->m_bGiantMountQuest = true; // dump PlayerData+0x14D14
		}
	}

	// dump 14065F651: the class quest progress bytes 21, 22 and 24 above 20 are invalid and restart
	int iQuestProgress[] = {21, 22, 24};

	for (int i = 0; i < _countof(iQuestProgress); i++)
	{
		if (lpObj->m_PlayerData->m_Quest[iQuestProgress[i]] > 20)
		{
			lpObj->m_PlayerData->m_Quest[iQuestProgress[i]] = 0;
		}
	}

	g_StarterInventory.SetQuest(lpObj); // dump 14065F70E: Character.SIC, quests of the start evolution, Marlon and giant mount

	::gObjSetInventory1Pointer(lpObj);
	lpObj->m_PlayerData->GuildNumber = 0;
	lpObj->m_PlayerData->lpGuild = NULL;

	for (int i = 0; i < lpObj->m_iMagicSize; i++)
	{
		lpObj->Magic[i].Clear();
	}

	// dump 14065FAF5: the items are set before the skills (DbItemSetInByte, then the MagicList)
	bool bAllItemExist = true;

	DbItemSetInByte(lpObj, lpMsg, &bAllItemExist);
	g_WingVoucherMng.GDReqLoad(lpObj);													   // dump: end of DbItemSetInByte
	g_HarmonyOptionRenewal.GDReqLoad(lpObj->m_Index, 0);								   // dump: end of DbItemSetInByte -> 1403CEBC0
	g_ItemRestriction.GDReqRestrictedItemList(lpObj->m_Index, ITEM_RESTRICTION_INVENTORY); // dump: end of DbItemSetInByte -> 1403CFD00

	{
		BOOL bEnergyBall = TRUE;
		BOOL bForceSkill = TRUE;
		BOOL bSkill240 = TRUE;		// S22 dump gObjSetCharacter 14065FE09: skill 240 for RW / LW / LM / AC
		BOOL bCircleShield = FALSE; // S22 dump 14065FE53: Circle Shield (272) restored from the DB
		BOOL IsGetInitinityArrowSkill = FALSE;

		gObjMagicAddEnergyCheckOnOff(0);

		for (n = 0; n < DB_MAGIC_SIZE; n++)
		{
			BYTE* lpDbMagic = &lpMsg->dbMagicList[n * MAX_MAGIC_INFO];
			itype = MAKEWORD(lpDbMagic[DBM_SKILL_L], lpDbMagic[DBM_SKILL_H]);

			if (itype == 0xFFFF || itype == 0) // dump 14065FBCA / 14065FBDA
			{
				continue;
			}

			BYTE level = lpDbMagic[DBM_LEVEL]; // dump: the level byte as is for every kind (no & 0xF)
			int i4thGroup = (lpDbMagic[DBM_4TH_GROUP] == 0xFF) ? -1 : lpDbMagic[DBM_4TH_GROUP];
			int i4thLink = (lpDbMagic[DBM_4TH_LINK] == 0xFF) ? -1 : lpDbMagic[DBM_4TH_LINK];

			if (g_SkillTree4th.IsTreeSkill(itype) == true || g_SkillTree4th.IsSideSkill(itype) == true) // dump 14065FBF0..14065FCB7: 4th tree / side skills first
			{
				if (gObjMagicAdd(lpObj, itype, level, i4thGroup, i4thLink) > -1)
				{
					lpObj->m_PlayerData->m_i4thSkillPointUsed += level; // dump 14065FCA5
				}
			}

			else if (g_MasterLevelSkillTreeSystem.CheckMasterLevelSkill(itype))
			{
				if (gObjMagicAdd(lpObj, itype, level) > -1) // dump 14065FCF8: no 4th tree group / link (0xFF)
				{
					lpObj->m_PlayerData->MasterPointUsed += level;
					g_MasterLevelSkillTreeSystem.CalcPassiveSkillData(lpObj, itype, level);
				}
			}

			// dump 14065FD64..14065FDBA: a card tree skill (CAbilityCard::IsTreeSkill 1402897E0, use type 13 / 14) is added only when
			// CAbilityCard::IsEquippedCardSkill (140289680) finds one of the 3 equipped cards giving it, else it is dropped. As the dump
			// (decision of the user, 27/10/2026): the card inventory is requested later (JGGetCharacterInfo 1403B50FC) and its load
			// (140285B50) adds no skill, so at login the check is false and the card skills are lost (the next save removes them).
			// The dump passes the low byte of a local set in VM code (rsp+0x78, 14065FDA4) as the level; that add never runs at login,
			// the port passes the DB level
			else if (g_AbilityCard.IsTreeSkill(itype) == true)
			{
				if (g_AbilityCard.IsEquippedCardSkill(lpObj, itype) == true)
				{
					gObjMagicAdd(lpObj, itype, level); // dump 14065FDB4: no 4th tree group / link (0xFF)
				}
			}

			else
			{
				if (itype == 17)
				{
					bEnergyBall = FALSE;
				}

				if (itype == 60)
				{
					bForceSkill = FALSE;
				}

				if (itype == 240)
				{
					bSkill240 = FALSE;
				}

				if (itype == 272)
				{
					bCircleShield = TRUE;
				}

				if (itype == 77)
				{
					IsGetInitinityArrowSkill = 1;
					gObjMagicAdd(lpObj, itype, level); // dump 14065FE30: level as is, no 4th tree group / link
				}

				// S22 dump 14065FE83: skills not restored from the DB (223..225 are restored now, 298 is not). The dump adds 77 and
				// 272 a second time here (not in the list); gObjMagicAdd refuses the repeated skill, so the else keeps one call
				else if (itype != 18 && itype != 19 && itype != 20 && itype != 21 && itype != 22 && itype != 23 && itype != 24 && itype != 25 && itype != 49 && itype != 56 && itype != 62 && itype != 76 && itype != 54 && itype != 260 && itype != 261 && itype != 270 && itype != 298)
				{
					gObjMagicAdd(lpObj, itype, level); // dump 14065FF55
				}
			}
		}

		if (lpObj->Class == CLASS_WIZARD) // Wizard
		{
			if (bEnergyBall == TRUE)
			{
				gObjMagicAdd(lpObj, 17, 0);
				bEnergyBall = FALSE;
			}
		}

		if (lpObj->Class == CLASS_DARKLORD) // Dark Lord
		{
			if (bForceSkill == TRUE)
			{
				gObjMagicAdd(lpObj, 60, 0);
				bForceSkill = FALSE;
			}
		}

		// S22 dump 14065FFEF: skill 240 for Rune Wizard, Light Wizard, Lemuria Mage and Alchemist
		if (bSkill240 == TRUE && (lpObj->Class == CLASS_RUNEWIZARD || lpObj->Class == CLASS_LIGHTWIZARD || lpObj->Class == CLASS_LEMURIAMAGE ||
								  lpObj->Class == CLASS_ALCHEMIST))
		{
			gObjMagicAdd(lpObj, 240, 0);
			bSkill240 = FALSE;
		}

		if (IsGetInitinityArrowSkill == 0 && lpObj->Class == CLASS_ELF)
		{
			if (lpObj->Level >= g_SkillAdditionInfo.GetInfinityArrowUseLevel())
			{
				// dump 1406600E4 asks ChangeUP == 1: an elf that starts on the 3rd or a later class (StarterInventory Evo 3..5) would
				// never get the 2nd class skill; every class from the 2nd on keeps it
				if (lpObj->m_PlayerData->ChangeUP >= 1)
				{
					int iAddSkillPosition = gObjMagicAdd(lpObj, 77, 0);

					if (iAddSkillPosition > 0)
					{
						g_Log.Add("[%s][%s] Add Infinity Arrow Skill (Character Level : %d)(ChangeUp: %d)",
								  lpObj->AccountID, lpObj->Name, lpObj->Level, lpObj->m_PlayerData->ChangeUP);
					}
				}
			}
		}

		// S22 dump 140660164: Grow Lancer with the combo skill quest (PlayerData +0xA876, set by CQuestInfo::QuestClear reward 0xCB) gets
		// Circle Shield (272)
		if (bCircleShield == FALSE && lpObj->Class == CLASS_GROWLANCER && lpObj->m_PlayerData->ComboSkillquestClear == true)
		{
			if (gObjMagicAdd(lpObj, 272, 0) > 0)
			{
				g_Log.Add("[%s][%s] Add Circle Shield Skill (Character Level : %d)(ChangeUp: %d)",
						  lpObj->AccountID, lpObj->Name, lpObj->Level, lpObj->m_PlayerData->ChangeUP);
			}
		}

		// S22 dump 14066021A: default skills by class (Gun Crusher, Light Wizard, Lemuria Mage and Alchemist get none)
		if (lpObj->Class == CLASS_WIZARD || lpObj->Class == CLASS_SUMMONER || lpObj->Class == CLASS_RUNEWIZARD)
		{
			gObjMagicAdd(lpObj, 45, 0);
		}
		else if (lpObj->Class == CLASS_KNIGHT || lpObj->Class == CLASS_SLAYER || lpObj->Class == CLASS_ILLUSIONKNIGHT)
		{
			gObjMagicAdd(lpObj, 44, 0);
		}
		else if (lpObj->Class == CLASS_ELF)
		{
			gObjMagicAdd(lpObj, 46, 0);
		}
		else if (lpObj->Class == CLASS_MAGUMSA) // Magic Gladiator
		{
			gObjMagicAdd(lpObj, 57, 0);
			gObjMagicAdd(lpObj, 73, 0);
		}

		else if (lpObj->Class == CLASS_DARKLORD || lpObj->Class == CLASS_CRUSADER) // Dark Lord, S22 Crusader (dump 140660323)
		{
			gObjMagicAdd(lpObj, 74, 0); // Fire Blast
										// gObjMagicAdd(lpObj, 75, 0);	// Sacrifice - BUG Apply Fix in Skill.vtm coz is not created
		}

		else if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			gObjMagicAdd(lpObj, 269, 0);
		}

		else if (lpObj->Class == CLASS_GROWLANCER)
		{
			gObjMagicAdd(lpObj, 275, 0);
		}

		static const WORD s_wSiegeSkills[6] = { 67, 68, 69, 70, 71, 72 };
		for (int i = 0; i < 6; ++i)
		{
			if (MagicDamageC.SkillGetRequireClass(lpObj->Class, lpObj->m_PlayerData->ChangeUP, s_wSiegeSkills[i]) >= 1)
			{
				gObjMagicAdd(lpObj, s_wSiegeSkills[i], 0);
			}
		}

		::gObjMagicAddEnergyCheckOnOff(TRUE);
	}

	lpObj->Live = TRUE;
	lpObj->Type = OBJ_USER;
	lpObj->TargetNumber = -1;
	lpObj->Connected = PLAYER_PLAYING;
	lpObj->m_PlayerData->AgilityCheckDelay = GetTickCount();
	lpObj->m_PlayerData->AgilityCheckCount = 0;
	lpObj->AgiCheckTime = GetTickCount();
	gObjFindInventoryEquipment(aIndex);
	::gObjMakePreviewCharSet(lpObj->m_Index);
	CreateFrustrum(lpObj->X, lpObj->Y, lpObj->m_Index);
	MapC[lpObj->MapNumber].SetStandAttr(lpObj->X, lpObj->Y);
	lpObj->m_OldX = lpObj->X;
	lpObj->m_OldY = lpObj->Y;
	lpMsg->NextExp = lpObj->m_PlayerData->NextExp;
	lpObj->m_PlayerData->LivePacketTime = 0;
	lpObj->m_PlayerData->LiveCheckDetectCount = 0;
	lpObj->m_PlayerData->Ruud = lpMsg->Ruud;

	if (lpObj->Life == 0.0f)
	{
		lpObj->Live = TRUE;
		lpObj->m_State = 4;
		lpObj->DieRegen = TRUE;
		lpObj->RegenTime = GetTickCount64();
	}
	else
	{
		lpObj->m_State = 1;
	}

	if ((lpMsg->CtlCode & 8) == 8 && lpMsg->GmCode != 0)
	{
		lpObj->Authority = 2;
		gObjAddBuffEffect(lpObj, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
		g_Log.AddC(TColor::Red, "[%s][%s] Administrator setting", lpObj->AccountID, lpObj->Name);
		cManager.ManagerAdd(lpObj->Name, lpObj->m_Index);
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 408), lpMsg->GmExpDays);
	}

	else
	{
		lpObj->Authority = 1;
	}

	if ((lpMsg->CtlCode & 0x20) == 0x20 && lpMsg->GmCode != 0)
	{
		lpObj->Authority = 0x20;
		gObjAddBuffEffect(lpObj, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
		g_Log.AddC(TColor::Red, "(%s)(%s) Set Event GM", lpObj->AccountID, lpObj->Name);
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 409), lpMsg->GmExpDays);
	}

	// dump gObjSetCharacter 140661119: Common.ini [SwitchUI] Enable and IsFree, the switch scroll buff without time limit
	if (g_ConfigRead.data.common.SwitchUIEnable == true && g_ConfigRead.data.common.SwitchUIIsFree == true)
	{
		gObjAddBuffEffect(lpObj, BUFFTYPE_SWITCH_SCROLL, 0, 0, 0, 0, -10);
	}

	lpObj->Penalty = 0;

	if (lpObj->m_cAccountItemBlock != 0)
	{
		lpObj->Penalty |= 8;
	}

	if ((lpMsg->CtlCode & 2) == 2)
	{
		lpObj->Penalty |= 4;
		g_Log.AddC(TColor::Blue, "Penalty : Item Don't touch  %s %s", lpObj->AccountID, lpObj->Name);
	}

	if ((lpObj->PenaltyMask & 1) == 1)
	{
		lpObj->Penalty |= 2;
		lpObj->ChatBlockTime = lpMsg->ChatBlockTime;
		MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID, 410));
	}

	gObjAuthorityCodeSet(lpObj);
	g_Log.Add("(%d)(%s)(%s) Character select", lpObj->m_Index, lpObj->AccountID, lpObj->Name);

	BYTE weather = MapC[lpObj->MapNumber].GetWeather();

	if ((weather >> 4) > 0)
	{
		GSProtocol.CGWeatherSend(lpObj->m_Index, weather);
	}

	if (DragonEvent->GetState() > 0)
	{
		if (DragonEvent->GetMapNumber() == lpObj->MapNumber)
		{
			::GSProtocol.GCMapEventStateSend(lpObj->MapNumber, 1, 1);
		}
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
	{
		GSProtocol.GCAnsCsNotifyStart(lpObj->m_Index, CASTLESIEGEREADY(g_CastleSiege.GetCastleState()));

		if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
		{
			g_CastleSiege.NotifyCsSelfLeftTime(lpObj->m_Index);
		}
	}

	::gEledoradoEvent.CheckGoldDercon(lpObj->MapNumber);
	//::GSProtocol.GCCheckMainExeKeySend(lpObj->m_Index);

	if (lpObj->MapNumber == MAP_INDEX_FEREA)
	{
		g_FereaBossZone.SendBossZoneStatus(lpObj->m_Index);
	}

	if (lpMsg->Married == 1)
	{
		memcpy(lpObj->MarryName, lpMsg->MarryName, 10);
		lpObj->Married = 1;
	}
	else
	{
		lpObj->Married = 0;
	}

	if (m_ObjBill[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() >= 0 && m_ObjBill[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() < 3)
	{
		gLCount[m_ObjBill[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify()].Add();
	}

	if (bAllItemExist == false)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx((TNotice*)&pNotice, 1, Lang.GetText(lpObj->m_iLangID, 411));
		IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pNotice, pNotice.h.size);
	}

	if (lpObj->Level <= g_iCharacterRecuperationMaxLevel)
	{
		lpObj->m_iAutoRecuperationTime = GetTickCount64();
	}
	else
	{
		lpObj->m_iAutoRecuperationTime = 0;
	}

	lpObj->dwShieldAutoRefillTimer = GetTickCount64();

	g_Log.Add("[ShieldSystem][CalcSDPoint] [%s][%s] user SD Gage : %d",
			  lpObj->AccountID, lpObj->Name, lpObj->iMaxShield + lpObj->iAddShield);

	if (g_ConfigRead.SeasonX == true)
	{
		g_Log.Add("[Ruud Currency] [%s][%s] Ruud:%d", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ruud);
	}

	g_CashShop.AddUser(lpObj);
	g_PeriodItemEx.AddPeriodInfo(lpObj);
	g_CMuunSystem.AddMuunItemPeriodInfo(lpObj);
	g_LevelUpReward.CheckReward(lpObj);	   // dump 14066147E: Plugins\LevelUpReward.xml, the rewards of the levels reached and not given yet
	lpObj->m_PlayerData->m_iViewSkin = -1; // dump 140661587

	if (lpObj->Class == CLASS_DARKLORD && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
	{
		gDarkSpirit[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].SetMode(CDarkSpirit::ePetItem_Mode::PetItem_Mode_Normal, -1);
	}

	// dump 140661576: Plugins\AutoExchange.xml switch restored from the quest byte saved with the character (and its notice)
	g_ItemAutoExchange.SetSwitch(lpObj->m_Index, lpObj->m_PlayerData->m_Quest[AUTO_EXCHANGE_QUEST_BYTE]);

	return TRUE;
}

int gObjCanItemTouch(LPOBJ lpObj, int type)
{
	if ( (lpObj->Penalty &4) == 4 )
	{
		return false;
	}

	if ( (lpObj->Penalty &8) == 8 )
	{
		if ( type == 6 || type == 8 )
		{
			return true;
		}
		return false;
	}
	return true;
}

void gObjMagicTextSave(LPOBJ lpObj)
{
	int total=0;

	for ( int n=0;n<lpObj->m_iMagicSize;n++)
	{
		if ( lpObj->Magic[n].IsMagic() == TRUE )
		{
			CharSaveLog->Output("[%s][%s] Skill Save Complete %d %d", lpObj->AccountID, lpObj->Name, n, lpObj->Magic[n].m_Skill);
			total++;
		}
	}
}

// S22 (dump 140661C20): one byte per excellent option, buf of MAX_EXOPTION_SIZE (20). The m_NewOption bits are 0..5, the options
// 6..12 kept in the sockets 0..2 of the items that use the sockets for nothing else (not socket, pentagram, errtel, muun,
// evolution stone, ride pet, core wing or wing core items)
void ItemIsBufExOption(BYTE * buf, CItem * lpItem)
{
	memset(buf, 0, MAX_EXOPTION_SIZE);

	if ( (lpItem->m_NewOption & 0x20) == 0x20 )
	{
		buf[0] = TRUE;
	}

	if ( (lpItem->m_NewOption & 0x10) == 0x10 )
	{
		buf[1] = TRUE;
	}

	if ( (lpItem->m_NewOption & 8) == 8 )
	{
		buf[2] = TRUE;
	}

	if ( (lpItem->m_NewOption & 4) == 4 )
	{
		buf[3] = TRUE;
	}

	if ( (lpItem->m_NewOption & 2) == 2 )
	{
		buf[4] = TRUE;
	}

	if ( (lpItem->m_NewOption & 1) == 1 )
	{
		buf[5] = TRUE;
	}

	int iType = lpItem->m_Type;

	if (g_SocketOptionSystem.IsEnableSocketItem(iType) == true || g_PentagramSystem.IsKindPentagram(iType) == true || g_PentagramSystem.IsErrtel(iType) == true ||
		g_CMuunSystem.IsMuunItem(iType) == true || g_CMuunSystem.IsStoneofEvolution(iType) == true || GetItemKindB(iType) == ITEM_KIND_B_RIDE_PET ||
		g_WingCoreSystem.IsCoreWing(iType) == true || g_WingCoreSystem.IsWingCoreItem(iType) == true)
	{
		return;
	}

	for (int i = 0; i < 3; i++)	// 140661CF9..140661E11
	{
		BYTE btOption = lpItem->m_SocketOption[i];

		if (btOption >= 6 && btOption <= 12)
		{
			buf[btOption] = TRUE;
		}
	}
}

void gObjStatTextSave(LPOBJ lpObj)
{
	CharSaveLog->Output("[%s][%s] CharInfoSave : Class=%d Level=%d LVPoint=%d Exp=%d Str=%d Dex=%d Vit=%d Energy=%d Leadership:%d Map=%d Pk=%d",
		lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->DbClass,lpObj->Level, lpObj->m_PlayerData->LevelUpPoint, lpObj->m_PlayerData->Experience, 
		lpObj->m_PlayerData->Strength, lpObj->m_PlayerData->Dexterity, lpObj->m_PlayerData->Vitality, lpObj->m_PlayerData->Energy, lpObj->Leadership, lpObj->MapNumber,
		lpObj->m_PK_Level);
}
 
void gObjItemTextSave(LPOBJ lpObj)
{
	BYTE NewOption[MAX_EXOPTION_SIZE];
	int n;

	for ( n=0;n<INVENTORY_SIZE;n++)
	{
		if ( lpObj->pInventory[n].IsItem() == TRUE )
		{
			if ( lpObj->pInventory[n].m_serial != 0 )
			{
				ItemIsBufExOption(NewOption, &lpObj->pInventory[n]);
				CharSaveLog->Output("[%s][%s] SI[%d,%s,%d,%d,%d,%d]serial:[%I64d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name, n, lpObj->pInventory[n].GetName(),
					lpObj->pInventory[n].m_Level, lpObj->pInventory[n].m_Option1,
					lpObj->pInventory[n].m_Option2, lpObj->pInventory[n].m_Option3,
					lpObj->pInventory[n].m_Number, (BYTE)lpObj->pInventory[n].m_Durability,
					NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6],
					lpObj->pInventory[n].m_SetOption,lpObj->pInventory[n].m_ItemOptionEx >> 7,g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pInventory[n]),g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pInventory[n]),
					lpObj->pInventory[n].m_BonusSocketOption);
			}
		}
	}

	g_Log.Add("[%s][%s] Item Save Complete. Money [ %d ]", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Money);
}

void gObjWarehouseTextSave(LPOBJ lpObj)
{
	BYTE NewOption[MAX_EXOPTION_SIZE];
	int n;

	for ( n=0;n<WAREHOUSE_SIZE;n++)
	{
		if ( lpObj->pWarehouse[n].IsItem() == TRUE )
		{
			if ( lpObj->pWarehouse[n].m_serial != 0 )
			{
				ItemIsBufExOption(NewOption, &lpObj->pWarehouse[n]);
				CharSaveLog->Output("[%s][%s] SW [%d,%s,%d,%d,%d,%d]serial:[%I64d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name, n, lpObj->pWarehouse[n].GetName(),
					lpObj->pWarehouse[n].m_Level, lpObj->pWarehouse[n].m_Option1,
					lpObj->pWarehouse[n].m_Option2, lpObj->pWarehouse[n].m_Option3,
					lpObj->pWarehouse[n].m_Number, (BYTE)lpObj->pWarehouse[n].m_Durability,
					NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6],
					lpObj->pWarehouse[n].m_SetOption, lpObj->pWarehouse[n].m_ItemOptionEx>>7,
					g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pWarehouse[n]),
					g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pWarehouse[n]),
					lpObj->pWarehouse[n].m_BonusSocketOption);
			}
		}
	}

	g_Log.Add("[%s][%s] Store Save Complete. wMoney[%d]", lpObj->AccountID, lpObj->Name, lpObj->WarehouseMoney);
}

void gObjAuthorityCodeSet(LPOBJ lpObj)
{
	if ( (lpObj->Authority&1) == 1 )
	{
		return;
	}

	if ( (lpObj->Authority&2)== 2 )
	{
		lpObj->AuthorityCode = -1;
		return;
	}

	if ( (lpObj->Authority&4) == 4 )
	{
		return;
	}

	if ( (lpObj->Authority&8) == 8 )
	{
		lpObj->AuthorityCode |= 1;
		lpObj->AuthorityCode |= 2;
		lpObj->AuthorityCode |= 4;
		lpObj->AuthorityCode |= 8;
		lpObj->AuthorityCode |= 16;
		lpObj->AuthorityCode |= 32;

		return;
	}

	if ( (lpObj->Authority&16) == 16 )
	{
		return;
	}

	if ( (lpObj->Authority&32) == 32 )
	{
		lpObj->AuthorityCode |= 1;
		lpObj->AuthorityCode |= 2;
		lpObj->AuthorityCode |= 4;
		lpObj->AuthorityCode |= 8;
		lpObj->AuthorityCode |= 16;
		lpObj->AuthorityCode |= 32;

		return;
	}

	if ( (lpObj->PenaltyMask&1) == 1 )
	{
		lpObj->Penalty |= 2;
	}

}

// S22 IGC.GameServer_R_dump.exe sub_140662820..140662A65: spawn coordinates,
// direction, movement anchors and element. Reject unused SDK table entries.
int gObjSetPosMonster(int aIndex, int PosTableNum)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	if (PosTableNum < 0 || PosTableNum >= gMSetBase.m_Count || gMSetBase.m_Mp == NULL)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	LPOBJ lpObj = &gObj[aIndex];
	LPMONSTER_POSITION lpPos = &gMSetBase.m_Mp[PosTableNum];

	lpObj->m_PosNum = PosTableNum;
	lpObj->X = lpPos->m_X;
	lpObj->Y = lpPos->m_Y;
	lpObj->MapNumber = lpPos->m_MapNumber;
	lpObj->TX = lpObj->X;
	lpObj->TY = lpObj->Y;
	lpObj->m_OldX = lpObj->X;
	lpObj->m_OldY = lpObj->Y;
	lpObj->Dir = lpPos->m_Dir;
	lpObj->StartX = lpObj->X;
	lpObj->StartY = lpObj->Y;

	if (gMSetBase.GetPosition(PosTableNum, lpObj->MapNumber, lpObj->X, lpObj->Y) == FALSE)
	{
		g_Log.Add("[Invalid Monster Location]: Class: %d MAP: %d X: %d Y: %d POSTABNUM: %d", lpPos->m_Type, lpObj->MapNumber, lpPos->m_X, lpPos->m_Y, PosTableNum);
		g_Log.Add("error: Monster location setting error %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	lpObj->TX = lpObj->X;
	lpObj->TY = lpObj->Y;
	lpObj->m_OldX = lpObj->X;
	lpObj->m_OldY = lpObj->Y;
	lpObj->Dir = lpPos->m_Dir;
	lpObj->StartX = lpObj->X;
	lpObj->StartY = lpObj->Y;
	int iPentagramMainAttribute = 0;

	gMSetBase.GetPentagramMainAttribute(PosTableNum, &iPentagramMainAttribute);

	if (iPentagramMainAttribute != 0)
	{
		lpObj->m_iPentagramMainAttribute = iPentagramMainAttribute;
	}

	return TRUE;
}

// S22 IGC.GameServer_R_dump.exe sub_140662A70: classes refused per server type, NPC type and Type (class list or MonsterList
// IsNpc), invasion monsters set again stay dead, the stats of MonsterList, the element and the monster skills
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
int gObjSetMonster(int aIndex, int MonsterClass)
{
	int Level;

	if (ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];

	lpObj->ConnectCheckTime = GetTickCount64();

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		if (MonsterClass > 547)
		{
			if (MonsterClass == 651 || MonsterClass == 669 || (MonsterClass >= 719 && MonsterClass <= 725)) // dump 140662B07
			{
				return FALSE;
			}
		}

		else if (MonsterClass >= 545 || (MonsterClass == 240 || MonsterClass == 385 || MonsterClass == 540))
		{
			return FALSE;
		}
	}

	else
	{
		if ((MonsterClass >= 683 && MonsterClass <= 688) || MonsterClass == 695) // dump 140662B56
		{
			return FALSE;
		}
	}

	// dump 140662B97: the attribute is read before the NPC type (MonsterList IsNpc / NpcType)
	LPMONSTER_ATTRIBUTE lpm = gMAttr.GetAttr(MonsterClass);

	if (lpm == NULL)
	{
		g_Log.MsgBox("Warning! Cannot find monster attribute %d (%s %d)", MonsterClass, __FILE__, __LINE__);
		return false;
	}

	lpObj->TargetNumber = -1;
	lpObj->m_RecallMon = -1;
	lpObj->m_iSkillSummonOwner = -1;
	lpObj->m_iDoppelGangerRoom = -1;
	lpObj->m_iDoppelGangerParty = -1;
	lpObj->m_iSkillSummonDuration = 0;
	lpObj->m_dwSkillSummonTime = 0;
	lpObj->m_dwSkillSummonActTime = 0;
	lpObj->m_iSolidProtector = -1;
	lpObj->m_iSolidProtectionLife = 0;
	lpObj->m_iSolidProtectionShieldDefense = 0;
	lpObj->m_iSolidProtectionDefense = 0;
	lpObj->m_fStrongBeliefDefense = 0.0f;
	lpObj->m_fFixedFireMagicDamage = 0.0f;
	lpObj->m_iLugardFieldIndex = -1;
	lpObj->m_iLugardFieldSkill = 0;
	lpObj->m_dwLugardFieldTime = 0;

	if (MonsterClass == 200)
	{
		gBSGround[0]->m_BallIndex = lpObj->m_Index;
	}

	if (MonsterClass == 240)
	{
		lpObj->m_btNpcType = NPC_TYPES::NPC_WAREHOUSE;
	}

	else if (MonsterClass == 238 || MonsterClass == 450 || MonsterClass == 478 || MonsterClass == 368 || MonsterClass == 369 || MonsterClass == 370 || MonsterClass == 452 || MonsterClass == 453 ||
			 MonsterClass == 873) // dump 140662C43
	{
		lpObj->m_btNpcType = NPC_TYPES::NPC_CHAOSMIX;
	}

	else if (MonsterClass == 236)
	{
		lpObj->m_btNpcType = NPC_TYPES::NPC_GOLDARCHER; // dump 140662C53 (it was a comparison here)
	}

	else if (MonsterClass == 582)
	{
		lpObj->m_btNpcType = NPC_TYPES::NPC_PENTAGRAMMIX;
	}

	else if (lpm->m_btIsNpc == 1) // dump 140662C63: MonsterList NpcType
	{
		lpObj->m_btNpcType = lpm->m_btNpcType;
	}

	else
	{
		lpObj->m_btNpcType = NPC_TYPES::NPC_NONE;
	}

	lpObj->Connected = PLAYER_PLAYING;

	// dump 140662C8B: an invasion monster (Eledorado / Dragon / Attack event, m_bInvasionEventMonster) set again stays dead
	if (lpObj->m_bInvasionEventMonster == true &&
		(gEledoradoEvent.IsEledoradoMonster(MonsterClass) == true || DragonEvent->IsDragonEventMonster(MonsterClass) == true || AttackEvent->IsAttackEventMonster(MonsterClass) == true))
	{
		lpObj->Live = FALSE;
		lpObj->m_State = 0;
	}
	else
	{
		lpObj->Live = TRUE;
		lpObj->m_State = 1;
	}

	if ((MonsterClass >= 204 && MonsterClass <= 259) || (MonsterClass >= 368 && MonsterClass <= 370) ||
		MonsterClass == 367 ||
		MonsterClass == 375 || MonsterClass == 376 || MonsterClass == 377 || MonsterClass == 379 || MonsterClass == 406 || MonsterClass == 407 || MonsterClass == 408 ||
		MonsterClass == 415 || MonsterClass == 416 || MonsterClass == 417 || MonsterClass == 465 ||
		MonsterClass == 467 || MonsterClass == 468 || MonsterClass == 469 || MonsterClass == 470 ||
		MonsterClass == 471 || MonsterClass == 472 || MonsterClass == 473 || MonsterClass == 474 ||
		MonsterClass == 475 || MonsterClass == 478 || MonsterClass == 371 || MonsterClass == 479 || MonsterClass == 540 || MonsterClass == 492 ||
		MonsterClass == 522 || MonsterClass == 464 || MonsterClass == 450 || MonsterClass == 451 || MonsterClass == 452 || MonsterClass == 453 ||
		MonsterClass == 543 || MonsterClass == 544 || MonsterClass == 385 || MonsterClass == 381 || MonsterClass == 382 || MonsterClass == 380 || MonsterClass == 383 || MonsterClass == 384 || MonsterClass == 541 || MonsterClass == 542 || MonsterClass == 546 || MonsterClass == 545 || MonsterClass == 547 || MonsterClass == 566 || MonsterClass == 567 || MonsterClass == 568 || MonsterClass == 577 || MonsterClass == 578 || MonsterClass == 579 ||
		MonsterClass == 583 || MonsterClass == 580 || MonsterClass == 581 || MonsterClass == 582 || MonsterClass == 584 || MonsterClass == 603 || MonsterClass == 604 || MonsterClass == 643 || MonsterClass == 651 || MonsterClass == 658 || MonsterClass == 659 || MonsterClass == 660 || MonsterClass == 661 || MonsterClass == 662 || MonsterClass == 663 || MonsterClass == 664 || MonsterClass == 665 || MonsterClass == 666 || MonsterClass == 667 ||
		MonsterClass == 668 || MonsterClass == 682 || MonsterClass == 683 || MonsterClass == 684 || MonsterClass == 685 || MonsterClass == 686 || MonsterClass == 687 || MonsterClass == 688 ||
		MonsterClass == 695 || (MonsterClass >= 719 && MonsterClass <= 725) || MonsterClass == 748 || (MonsterClass >= 764 && MonsterClass <= 766) ||
		MonsterClass == 873 || MonsterClass == 874 || MonsterClass == 891 || (MonsterClass >= 939 && MonsterClass <= 941) ||
		lpm->m_btIsNpc == 1) // dump 140662CD3..140662DBD: the S22 NPC classes and MonsterList IsNpc
	{
		lpObj->Type = OBJ_NPC;
	}
	else
	{
		lpObj->Type = OBJ_MONSTER;
	}

	if (lpObj->Type == OBJ_NPC && MonsterClass == 722) // dump 140662FF3: the S22 Mirage of the Illusion Temple is 722
	{
		g_IT_Event.SetMirageIndex(lpObj->m_Index);
	}

	if (MonsterClass >= 523 && MonsterClass <= 528)
	{
		lpObj->Type = OBJ_MONSTER;
	}

	lpObj->Class = MonsterClass;
	Level = lpObj->Level;

	strncpy(lpObj->Name, lpm->m_Name, 10);

	if (lpm->m_Level == 0)
	{
		g_Log.Add("Monster level can't be 0, Class: %d, %s %d", lpObj->Class, __FILE__, __LINE__);
	}

	lpObj->Level = lpm->m_Level;
	lpObj->m_AttackSpeed = lpm->m_AttackSpeed;
	lpObj->m_AttackDamageMin = lpm->m_DamageMin;
	lpObj->m_AttackDamageMax = lpm->m_DamageMax;
	lpObj->m_Defense = lpm->m_Defense;
	lpObj->m_MagicDefense = lpm->m_MagicDefense;
	lpObj->m_AttackRating = lpm->m_AttackRating;
	lpObj->m_SuccessfulBlocking = lpm->m_Successfulblocking;
	lpObj->Life = lpm->m_Hp;
	lpObj->MaxLife = lpm->m_Hp;
	lpObj->Mana = lpm->m_Mp;
	lpObj->MaxMana = lpm->m_Mp;
	lpObj->m_MoveRange = lpm->m_MoveRange;
	lpObj->m_AttackSpeed = lpm->m_AttackSpeed;
	lpObj->m_MoveSpeed = lpm->m_MoveSpeed;
	lpObj->MaxRegenTime = (INT64)(int)((DWORD)lpm->m_RegenTime * 1000);
	lpObj->m_AttackRange = lpm->m_AttackRange;
	lpObj->m_ViewRange = lpm->m_ViewRange;
	lpObj->m_Attribute = lpm->m_Attribute;
	lpObj->m_AttackType = lpm->m_AttackType;
	lpObj->m_ItemRate = lpm->m_ItemRate;
	lpObj->m_MoneyRate = lpm->m_MoneyRate;

	lpObj->m_iScriptMaxLife = lpm->m_iScriptHP;
	lpObj->m_iBasicAI = lpm->m_iAINumber;
	lpObj->m_iCurrentAI = lpm->m_iAINumber;
	lpObj->m_iCurrentAIState = 0;
	lpObj->m_iLastAIRunTime = 0;
	lpObj->m_iGroupNumber = 0;
	lpObj->m_iSubGroupNumber = 0;
	lpObj->m_iGroupMemberGuid = -1;
	lpObj->m_iRegenType = 0;

	lpObj->m_Agro->ResetAll();

	lpObj->m_iLastAutomataRuntime = 0;
	lpObj->m_iLastAutomataDelay = 0;

	lpObj->m_btExpType = lpm->m_btExpType;
	lpObj->m_iExpLevel = lpm->m_iExpLevel;
	lpObj->m_btCriticalDamageRes = lpm->m_btCriticalDamageRes;
	lpObj->m_btExcellentDamageRes = lpm->m_btExcellentDamageRes;
	lpObj->m_wDebuffApplyRes = lpm->m_wDebuffApplyRes;
	lpObj->m_btDamageAbsorption = lpm->m_btDamageAbsorption;
	lpObj->m_btEliteMonster = lpm->m_btEliteMonster;
	lpObj->m_btPunishImmune = lpm->m_btPunishImmune;
	lpObj->m_btIsTrap = lpm->m_btIsTrap;
	lpObj->m_iExtraDefense = lpm->m_iExtraDefense;
	lpObj->m_iExtraDamageMin = lpm->m_iExtraDamageMin;
	lpObj->m_iExtraDamageMax = lpm->m_iExtraDamageMax;
	lpObj->m_iDamageCorrection = lpm->m_iDamageCorrection;

	// dump 140662FD6: the element starts clear; the labyrinth maps use the element of the run (1410ADF88), the others the
	// MonsterList one unless the spawn table of the position has its own (14054A5B0); 6 = random
	int iPentagramMainAttribute = 0;

	lpObj->m_iPentagramMainAttribute = 0;

	if (IsLabyrinthInstanceMap(lpObj->MapNumber) == true)
	{
		iPentagramMainAttribute = g_iLabyrinthMonsterElement;
	}
	else
	{
		iPentagramMainAttribute = lpm->m_PentagramMainAttribute;

		if (lpObj->m_PosNum >= 0)
		{
			gMSetBase.GetPentagramMainAttribute(lpObj->m_PosNum, &iPentagramMainAttribute);
		}
	}

	if (iPentagramMainAttribute == 6)
	{
		switch (rand() % 5)
		{
			case 0:
				lpObj->m_iPentagramMainAttribute = EL_FIRE;
				break;
			case 1:
				lpObj->m_iPentagramMainAttribute = EL_WATER;
				break;
			case 2:
				lpObj->m_iPentagramMainAttribute = EL_EARTH;
				break;
			case 3:
				lpObj->m_iPentagramMainAttribute = EL_WIND;
				break;
			case 4:
				lpObj->m_iPentagramMainAttribute = EL_DARKNESS;
				break;
		}
	}

	else if (iPentagramMainAttribute > 0)
	{
		lpObj->m_iPentagramMainAttribute = iPentagramMainAttribute;
	}

	lpObj->m_iPentagramAttributePattern = lpm->m_PentagramAttributePattern;
	lpObj->m_iPentagramDefense = lpm->m_PentagramDefense;
	lpObj->m_iPentagramAttackMin = lpm->m_PentagramAttackMin;
	lpObj->m_iPentagramAttackMax = lpm->m_PentagramAttackMax;
	lpObj->m_iPentagramAttackRating = lpm->m_PentagramAttackRating;
	lpObj->m_iPentagramDefense = lpm->m_PentagramDefense;

	lpObj->pInventoryCount[0] = 0;
	memcpy(lpObj->m_Resistance, lpm->m_Resistance, MAX_RESISTENCE_TYPE);
	gObjSetInventory1Pointer(lpObj);

	if (lpObj->m_AttackType != 0)
	{
		if (DG_MAP_RANGE(lpObj->MapNumber) == TRUE && lpObj->Type == OBJ_MONSTER)
		{
			gObjMonsterMagicAdd(lpObj, lpObj->m_AttackType, 1);
		}

		else if (lpObj->Class != 918 && lpObj->m_AttackType >= 100) // dump 1406631A0: class 918 keeps its AttackType
		{
			gObjMonsterMagicAdd(lpObj, lpObj->m_AttackType - 100, 1);
		}
		else
		{
			gObjMonsterMagicAdd(lpObj, lpObj->m_AttackType, 1);
		}

		if (lpObj->Class == 144 || lpObj->Class == 174 || lpObj->Class == 182 || lpObj->Class == 190 || lpObj->Class == 260 || lpObj->Class == 268 || lpObj->Class == 334)
		{
			gObjMonsterMagicAdd(lpObj, 17, 1);
		}

		if (lpObj->Class == 145 || lpObj->Class == 175 || lpObj->Class == 183 || lpObj->Class == 191 || lpObj->Class == 261 || lpObj->Class == 269 || lpObj->Class == 146 || lpObj->Class == 176 || lpObj->Class == 184 || lpObj->Class == 192 || lpObj->Class == 262 || lpObj->Class == 270 || lpObj->Class == 147 || lpObj->Class == 177 || lpObj->Class == 185 || lpObj->Class == 193 || lpObj->Class == 263 || lpObj->Class == 271 || lpObj->Class == 148 || lpObj->Class == 178 || lpObj->Class == 186 || lpObj->Class == 194 || lpObj->Class == 264 || lpObj->Class == 272 || lpObj->Class == 160 || lpObj->Class == 180 || lpObj->Class == 188 || lpObj->Class == 196 || lpObj->Class == 266 || lpObj->Class == 274 || lpObj->Class == 332 || lpObj->Class == 333 || lpObj->Class == 336 || lpObj->Class == 337)
		{
			gObjMonsterMagicAdd(lpObj, 17, 1);
		}

		if (lpObj->Class == 161 || lpObj->Class == 181 || lpObj->Class == 189 || lpObj->Class == 197 || lpObj->Class == 267 || lpObj->Class == 275 || lpObj->Class == 919) // 919: dump 1406632C1
		{
			gObjMonsterMagicAdd(lpObj, 200, 1);
			gObjMonsterMagicAdd(lpObj, 17, 1);
			gObjMonsterMagicAdd(lpObj, 1, 1);
			gObjMonsterMagicAdd(lpObj, 201, 1);
			gObjMonsterMagicAdd(lpObj, 202, 1);
			gObjMonsterMagicAdd(lpObj, 55, 1);
		}

		if (lpObj->Class == 149 || lpObj->Class == 179 || lpObj->Class == 187 || lpObj->Class == 195 || lpObj->Class == 265 || lpObj->Class == 273 || lpObj->Class == 335)
		{
			gObjMonsterMagicAdd(lpObj, 17, 1);
			gObjMonsterMagicAdd(lpObj, 1, 1);
		}

		if (lpObj->Class == 66 || lpObj->Class == 73 || lpObj->Class == 77 || lpObj->Class == 89 || lpObj->Class == 95 || lpObj->Class == 112 || lpObj->Class == 118 || lpObj->Class == 124 || lpObj->Class == 130 || lpObj->Class == 143 || lpObj->Class == 163 || lpObj->Class == 165 || lpObj->Class == 167 || lpObj->Class == 169 || lpObj->Class == 171 || lpObj->Class == 173 || lpObj->Class == 427)
		{
			gObjMonsterMagicAdd(lpObj, 17, 1);
		}

		if (lpObj->Class == 89 || lpObj->Class == 95 || lpObj->Class == 112 || lpObj->Class == 118 || lpObj->Class == 124 || lpObj->Class == 130 || lpObj->Class == 143 || lpObj->Class == 433)
		{
			gObjMonsterMagicAdd(lpObj, 3, 1);
		}

		if (lpObj->Class == 561 || lpObj->Class == 921) // dump 140662A70
		{
			gObjMonsterMagicAdd(lpObj, 238, 1);
			gObjMonsterMagicAdd(lpObj, 237, 1);
			gObjMonsterMagicAdd(lpObj, 38, 1);
			gObjMonsterMagicAdd(lpObj, 9, 1);
		}

		if (lpObj->Class == 673)
		{
			gObjMonsterMagicAdd(lpObj, 622, 1);
		}

		if (lpObj->Class == 707) // dump 140662A70
		{
			gObjMonsterMagicAdd(lpObj, 13, 1);
		}
	}

	if (g_ConfigRead.data.common.IsGlory == true) // Common.ini [Custom] IsGlory: Monsters\MonsterStatCalcCustom.xml (dump 140662A70)
	{
		g_MonsterStatCalc.ConvertMonsterStatCustom(lpObj);
	}

	CreateFrustrum(lpObj->X, lpObj->Y, lpObj->m_Index);

	MapC[lpObj->MapNumber].SetStandAttr(lpObj->X, lpObj->Y);
	lpObj->m_OldX = lpObj->X;
	lpObj->m_OldY = lpObj->Y;
	lpObj->LastAttackerID = -1;

	LuaPlugin_OnMonsterSpawn(lpObj->m_Index); // Plugins\LuaAPI (dump gObjSetMonster, lambda 86a1ef8e)
	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_140663550 (CIOCP::IocpServerWorker 1402E080F): a free user slot from gObjCount on.
// The limit is the whole user slot count (server+0x54 = OnlinePlayerCount + QueuePlayerCount, 14135CFDC): the
// QueuePlayerCount slots take the accounts of the login queue (CLoginQueue, OnlinePlayerCount). The dump only closes the
// socket of a full server (the caller logs "error-L2"); the port keeps its F1 result 4 (server full) to the client first
short gObjAddSearch(SOCKET aSocket, char* ip)
{
	int count;
	int totalcount = 0;

	if ( gDisconnect == 1 )
	{
		return -1;
	}

	if (gObjTotalUser > g_ConfigRead.server.GetObjectMaxUser())	// dump 140663567
	{
		GSProtocol.GCJoinSocketResult(4, aSocket);
		return -1;
	}

	count = gObjCount;
	
	while ( true )
	{
		if ( gObj[count].Connected == PLAYER_EMPTY )
		{
			return count;
		}

		count++;

		if ( count >= g_ConfigRead.server.GetObjectMax() )
		{
			count = g_ConfigRead.server.GetObjectStartUserIndex();
		}
		totalcount++;
		if ( totalcount >= g_ConfigRead.server.GetObjectMaxUser() )
		{
			break;
		}
	}
	return -1;
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
short gObjAdd(SOCKET aSocket, char* ip, int aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return -1;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected != PLAYER_EMPTY)
	{
		return -1;
	}

	gObjCharZeroSet(aIndex);
	lpObj->LoginMsgSnd = FALSE;
	lpObj->LoginMsgCount = 0;
	lpObj->m_bInLoginQueue = false;
	memset(lpObj->AccountID, 0, sizeof(lpObj->AccountID) - 1);
	lpObj->m_Index = aIndex;
	lpObj->m_socket = aSocket;
	lpObj->ConnectCheckTime = GetTickCount64();
	lpObj->AutoSaveTime = (DWORD)lpObj->ConnectCheckTime;
	lpObj->Connected = PLAYER_CONNECTED;
	lpObj->CheckSpeedHack = false;
	lpObj->LoginMsgCount = 0;
	lpObj->EnableCharacterCreate = 0;
	lpObj->Type = OBJ_USER;
	lpObj->m_PlayerData->m_SerialCheck.Reset();				 // dump gObjAdd 14066364C
	lpObj->m_iLangID = Lang.GetDefaultLangID();				 // set again by the login packet
	lpObj->m_dwJoinKey = (GetLargeRand() % 1000000) + 99725; // dump gObjAdd 14066365A..140663684
	m_ObjBill[aIndex - g_ConfigRead.server.GetObjectStartUserIndex()].Init();
	strcpy(lpObj->m_PlayerData->Ip_addr, ip);
	g_Log.Add("Connection Accept : [%d][%s]", aIndex, ip);
	gObjCount++;

	if (gObjCount >= g_ConfigRead.server.GetObjectMax())
	{
		gObjCount = g_ConfigRead.server.GetObjectStartUserIndex();
	}

	return aIndex;
}

short gObjAddMonster(int iMapNumber)
{
	bool bCheckCanMove = true;

	if (g_ConfigRead.server.GetServerType() == SERVER_MARKET || g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		if (IT_MAP_RANGE(iMapNumber) || ITL_MAP_RANGE(iMapNumber) || iMapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL || iMapNumber == MAP_INDEX_DEVILSQUARE_FINAL || CC_MAP_RANGE(iMapNumber))
		{
			bCheckCanMove = false;
		}
	}

	if (bCheckCanMove == true)
	{
		if (g_MapServerManager.CheckMapCanMove(iMapNumber) == FALSE)
		{
			return -1;
		}
	}

	int count;
	int totalcount=0;

	count = gObjMonCount;

	while ( true )
	{
		if ( gObj[count].Connected == PLAYER_EMPTY )
		{
			gObjCharZeroSet(count);
			gObj[count].m_Index = count;
			gObj[count].Connected = PLAYER_CONNECTED;
			gObj[count].MapNumber = iMapNumber;
			gObjMonCount++;

			if ( gObjMonCount >= g_ConfigRead.server.GetObjectMaxMonster() )
			{
				gObjMonCount = 0;
			}
			
		return count;

		}

		count ++;
		
		if ( count >= g_ConfigRead.server.GetObjectMaxMonster() )
		{
			count = 0;
		}

		totalcount++;

		if ( totalcount >= g_ConfigRead.server.GetObjectMaxMonster() )
		{
			g_Log.Add("error: Cannnot add any more. %s %d", __FILE__, __LINE__ );
			return -1;
		}
	}
	return -1;
}





short gObjAddCallMon()
{
	int count;
	int totalcount = 0;

	count = gObjCallMonCount;

	while ( true )
	{
		if ( gObj[count].Connected == PLAYER_EMPTY )
		{
			gObjCharZeroSet(count);
			gObj[count].m_Index = count;
			gObj[count].Connected = PLAYER_CONNECTED;
			gObjCallMonCount++;

			if ( gObjCallMonCount >= g_ConfigRead.server.GetObjectStartUserIndex() )
			{
				gObjCallMonCount = g_ConfigRead.server.GetObjectMaxMonster();

			}
			return count;
		}

		count++;

		if ( count >= g_ConfigRead.server.GetObjectStartUserIndex() )
		{
			count = g_ConfigRead.server.GetObjectMaxMonster();
		}

		totalcount++;

		if ( totalcount >= g_ConfigRead.server.GetObjectMaxCallMonster() )
		{
			g_Log.Add("error: Cannnot add any more %s %d", __FILE__, __LINE__);
			return -1;
		}
	}

	return -1;

}





// S22 IGC.GameServer_R_dump.exe sub_140663A40: FA:A5 (no reconnection, 140615C60), then the 6 second close of type 0
void gObjUserKill(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	GSProtocol.GCSendDisableReconnectSystem(aIndex);

	if ( lpObj->CloseCount < 1 )
	{
		lpObj->CloseCount = 6;
		lpObj->CloseType = 0;
	}
}




void gObjAllLogOut()
{
	gDisconnect = 1;
	gObjAllDisconnect();
	Sleep(1000);
	g_Log.AddC(TColor::Red, "Whole connection closed");
}




void gObjAllDisconnect()
{
	// Plugins\LuaAPI (dump 140663AC0): gObjAllLogOut sets gDisconnect first
	if ( gDisconnect == 1 )
	{
		LuaPlugin_OnDisconnectAllPlayers();
	}
	else
	{
		LuaPlugin_OnLogOutAllPlayers();
	}

	for ( int n= g_ConfigRead.server.GetObjectStartUserIndex(); n< g_ConfigRead.server.GetObjectMax(); n++)
	{
		if ( gObj[n].Connected > PLAYER_EMPTY )
		{
			if ( gObj[n].Type == OBJ_USER )
			{
				if(gObj[n].m_bOff != false)
				{
					GJSetCharacterInfo(&gObj[n], n, FALSE);
					gObj[n].m_bOff = false;
					gObjDel(n);
					
				}
				
				if (gDisconnect == TRUE)
				{
					GSProtocol.GCSendDisableReconnect(n);
				}
				else
				{
					IOCP.CloseClient(n);
				}
			}
		}
	}
}




void gObjTradeSave(LPOBJ lpObj, int index)
{
	if ( lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 1 )
	{
		int tObjNum = lpObj->TargetNumber;

		if ( tObjNum > 0 )
		{
			char szTemp[256];

			GSProtocol.CGTradeResult(tObjNum, 0);
			wsprintf(szTemp, Lang.GetText(gObj[tObjNum].m_iLangID,14), lpObj->Name);
			GSProtocol.GCServerMsgStringSend((char*)szTemp, tObjNum, 1);
			gObjTradeCancel(tObjNum);
			g_Log.Add("Opposite canceled trade: [%s][%s]", gObj[tObjNum].AccountID, gObj[tObjNum].Name);
		}

		gObjTradeCancel( index );
		g_Log.Add("Cancel trade: [%s][%s]", lpObj->AccountID, lpObj->Name);
	}
}




void gObjBillRequest(LPOBJ lpObj)
{
	char szMsg[128];

	// dump 140664083: on an equality server (VIPServers AccessType -2) the VIP text 109 replaces the account / VIP info
	if (g_VipSystem.GetServerAccessType() == VIP_ACCESS_EQUALITY)
	{
		char * szText = Lang.GetVipText(lpObj->m_iLangID, 109);

		if (szText != NULL)
		{
			GSProtocol.GCServerMsgStringSend(szText, lpObj->m_Index, 1);
		}

		return;
	}

	if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetPayCode() == 0 )
	{
		if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() == 0 )
		{
			wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,22));
		}

		else if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() == 1 )
		{
			if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndTime() != 0 )
			{
				wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,23), m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndTime(), g_VipSystem.GetVipName(lpObj->m_iLangID, lpObj->m_PlayerData->VipType));
			}
		}
	}
	else if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetPayCode() == 1 )
	{
		char szTemp[20];
		szTemp[4] = 0;
		strncpy(szTemp, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays(), 4);
		int Day = atoi(szTemp);

		strncpy(szTemp, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+4, 2);
		szTemp[2] = 0;
		int Month = atoi(szTemp);

		strncpy(szTemp, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+6, 2);
		szTemp[2] = 0;
		int Year = atoi(szTemp);

		if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() == 0 )	// Account Based
		{
			wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,24), Day, Month, Year, g_VipSystem.GetVipName(lpObj->m_iLangID, lpObj->m_PlayerData->VipType));
		}
		else if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() == 1 )	// IP Based
		{
			wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,25), Day, Month, Year, g_VipSystem.GetVipName(lpObj->m_iLangID, lpObj->m_PlayerData->VipType));
		}
	}
	else if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetPayCode() == 3)
	{
		char szYear[5] = "";
		char szMonth[3] = "";
		char szDay[3] = "";
		char szHour[3] = "";
		char szMin[3] = "";

		strncpy(szYear, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays(), 4);
		strncpy(szMonth, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+4, 2);
		strncpy(szDay, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+6, 2);
		strncpy(szHour, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+8, 2);
		strncpy(szMin, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+10, 2);

		wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,148), m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndTime(), szYear, szMonth,
			szDay, szHour, szMin);

		g_Log.Add("[%s][%s] BillType : (Time) RemainPoint : (%d)",
			lpObj->AccountID, lpObj->Name, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndTime(), g_VipSystem.GetVipName(0, lpObj->m_PlayerData->VipType));
	}
	else if ( m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetPayCode() == 4)
	{
		char szYear[5] = "";
		char szMonth[3] = "";
		char szDay[3] = "";

		strncpy(szYear, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays(), 4);
		strncpy(szMonth, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+4, 2);
		strncpy(szDay, m_ObjBill[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].GetEndsDays()+6, 2);

		wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,149),  szYear, szMonth,	szDay, g_VipSystem.GetVipName(lpObj->m_iLangID, lpObj->m_PlayerData->VipType));

		g_Log.Add("[%s][%s] BillType : (Date) RemainDate : (%s-%s-%s)",
			lpObj->AccountID, lpObj->Name, szYear, szMonth, szDay);
	}
	else if ( m_ObjBill[lpObj->m_Index-g_ConfigRead.server.GetObjectStartUserIndex()].GetPayCode() == 5)		// FREE
	{
		wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,150));
		g_Log.Add("[%s][%s] BillType : (NoCharge)", lpObj->AccountID, lpObj->Name);
	}
	else	// Pospaid Account
	{
		wsprintf(szMsg, Lang.GetText(lpObj->m_iLangID,26), g_VipSystem.GetVipName(lpObj->m_iLangID, lpObj->m_PlayerData->VipType));
	}

	g_Log.Add(szMsg);
	GSProtocol.GCServerMsgStringSend(szMsg, lpObj->m_Index, 1);
}




short gObjMemFree(int index)
{
	int i = 0;
	LPOBJ lpObj;

	if ( gDisconnect == TRUE )
	{
		return -1;
	}

	if ( index < 0 || index > g_ConfigRead.server.GetObjectMax() )
	{
		g_Log.Add("(%s)(%d) = index over error (%d)", __FILE__, __LINE__, index);
		return false;
	}

	lpObj = &gObj[index];

	if ( lpObj->Connected < PLAYER_CONNECTED )
	{
		return false;
	}

	gObjTradeSave(lpObj, index);

	if ( lpObj->Connected >= PLAYER_LOGGED )
	{
		if ( lpObj->Type == OBJ_USER )
		{
			if ( lpObj->Connected == PLAYER_PLAYING )
			{
				if ( BC_MAP_RANGE(lpObj->MapNumber) )
				{
					g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
				}

				if (ITL_MAP_RANGE(lpObj->MapNumber))
				{
					g_IllusionTempleLeagueEvent.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
					g_IllusionTempleLeagueEvent.Leave_ITL(lpObj->m_Index, lpObj->MapNumber);
					
					if (lpObj->m_nITLRelicsTick > 0 || lpObj->m_wITLNpcType > 0 || lpObj->m_byStoneState != 99 || lpObj->m_bRegisteringRelics == true || lpObj->m_bGettingRelics == true)
					{
						g_IllusionTempleLeagueEvent.CancleStoneState(lpObj->m_wITLNpcType, lpObj->m_byStoneState, lpObj->MapNumber);
						lpObj->m_nITLRelicsTick = 0;
						lpObj->m_wITLNpcType = 0;
						lpObj->m_byStoneState = 99;
						lpObj->m_bRegisteringRelics = false;
						lpObj->m_bGettingRelics = false;
					}
				}

				if (IT_MAP_RANGE(lpObj->MapNumber))
				{
					g_IT_Event.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
					g_IT_Event.Leave_ITR(lpObj->m_Index, lpObj->MapNumber);
					
					if (lpObj->m_nITR_RelicsTick > 0 || lpObj->m_wITR_NpcType > 0 || lpObj->m_byITR_StoneState != 99 || lpObj->m_bITR_RegisteringRelics == true || lpObj->m_bITR_GettingRelics == true)
					{
						g_IT_Event.CancleStoneState(lpObj->m_wITR_NpcType, lpObj->m_byITR_StoneState, lpObj->MapNumber);
						lpObj->m_nITR_RelicsTick = 0;
						lpObj->m_wITR_NpcType = 0;
						lpObj->m_byITR_StoneState = 99;
						lpObj->m_bITR_RegisteringRelics = false;
						lpObj->m_bITR_GettingRelics = false;
					}
				}

				if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
				{
					g_DevilSquareFinal.Leave_DSF(lpObj->m_Index);
				}

				if (lpObj->MapNumber == BOSSBATTLE_MAP)	// dump 1406648AF
				{
					g_BossBattleEvent.LeaveUser(lpObj->m_Index);
				}

				g_DevilSquareNormal.UserClose(lpObj);	// dump 1406646D0: Leave_DSN / LeaveWaitingDSN

				if (lpObj->MapNumber == MAP_INDEX_SWAMP_OF_DARKNESS && g_GodOfDarkness.IsZoneUser(lpObj->m_Index) == true)	// dump 14066491B
				{
					g_GodOfDarkness.UserLeave(lpObj->m_Index);
				}

				if ( DG_MAP_RANGE(lpObj->MapNumber) )
				{
					g_DoppelGanger.UserLeave(lpObj, true);
				}

				gObjLeaveInstanceContents(lpObj);	// dump 140664980

				GJSetCharacterInfo(lpObj, index, 0);
			}
			
			GJPUserClose(lpObj);
		}
	}

	gObjViewportClose(lpObj);
	lpObj->Connected = PLAYER_EMPTY;
	return 1;
}





// Local SDK close integration for requests of S22 sub_1403EB090/
// sub_1403EB370: retire pending ownership before the original close work.
// The configured object maximum is exclusive; unrelated close flow is kept.
BOOL gObjGameClose(int aIndex)
{
	if ( aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || aIndex >= g_ConfigRead.server.GetObjectMax() )	// Deathway fix
	{
		g_Log.Add("(%s)(%d) = index over error (%d)", __FILE__, __LINE__, aIndex);

		return FALSE;
	}

	LPOBJ lpObj = &gObj[aIndex];
	g_EventMapPoint.ClearEnterRequest(aIndex);

	if ( lpObj->Connected != PLAYER_PLAYING )
	{
		if (lpObj->Type == OBJ_USER)	// not playing: nothing to save, only the Monster Soul data is released
		{
			g_MonsterSoul.DelUser(lpObj);
		}

		return FALSE;
	}

	if ( lpObj->Type != OBJ_USER )
	{
		g_Log.Add("Invalid character type causes failure to close (%s/%s)", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	if ( lpObj->m_RecallMon >= 0 )
	{
		gObjMonsterCallKill(lpObj->m_Index);
	}

	gObjMagicTextSave(lpObj);
	g_PersonalStore.ClearBuyRequest(aIndex);
	g_PersonalStore.CloseStore(aIndex);

	if (lpObj->MapNumber == BOSSBATTLE_MAP)
	{
		g_BossBattleEvent.LeaveUser(aIndex);
	}

	if ( (   (lpObj->m_IfState.use != 0 )
		&&  (lpObj->m_IfState.type == 7 )) 
		|| ((lpObj->m_IfState.use != 0)  
		&& (lpObj->m_IfState.type == 13)))
	{
		if ( lpObj->bIsChaosMixCompleted == true || lpObj->m_bIsCastleNPCUpgradeCompleted == true)
		{
			gObjInventoryCommit(aIndex);
		}
		else
		{
			gObjInventoryRollback(aIndex);
		}
	}

	if ( lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 21 )	// the Adniel window (dump gObjGameClose 140664A90)
	{
		if ( lpObj->m_PlayerData->m_bPentagramMixCompleted == true )
		{
			gObjInventoryCommit(aIndex);
		}
		else
		{
			gObjInventoryRollback(aIndex);
		}
	}

	gObjTradeSave(lpObj, aIndex);

	LPOBJ lpNpc = NULL;

	if(ObjectMaxRange(lpObj->TargetNpcNumber) != FALSE)
	{
		lpNpc = &gObj[lpObj->TargetNpcNumber];
	}

	if ( (lpObj->m_IfState.use != 0 ) && (lpObj->m_IfState.type == 10))
	{
		if (lpNpc != NULL && lpNpc->Class == 229)
		{
			gQeustNpcTeleport.TalkRefDel();
		}
	}

	if ( lpObj->m_IfState.use != 0)
	{
		if (lpNpc != NULL && lpNpc->Class == 568)
		{
			gQuestExpNpcTeleport.TalkRefDel();
		}
	}

	if ( (lpObj->Authority&2) == 2 )
	{
		cManager.ManagerDel(lpObj->Name);
	}

	g_NewPVP.Reset(*lpObj);
	gObjResetDuel(lpObj);
	g_EventMapPoint.ResetPoint(lpObj);	// dump gObjGameClose

	if ( lpObj->PartyNumber >= 0 )
	{
		int iPartyIndex= gParty.GetIndex(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber);

		if ( iPartyIndex >= 0 )
		{
			PMSG_PARTYDELUSER pMsg{};

			pMsg.Number = iPartyIndex;
			memcpy(pMsg.szTargetName, lpObj->Name, MAX_ACCOUNT_LEN + 1);
			GSProtocol.CGPartyDelUser(&pMsg, lpObj->m_Index, 0);
		}
	}

	if ( lpObj->m_PlayerData->GuildNumber > 0 )
	{
		if ( lpObj->m_PlayerData->lpGuild->WarState == 1 )
		{
			gObjGuildWarMasterClose(lpObj);
		}

		GDCharClose(0, lpObj->m_PlayerData->lpGuild->Name, lpObj->Name);
	}
	else
	{
		GDCharClose(1, NULL, lpObj->Name);
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		lpObj->m_bCCF_UI_Using = false;
		lpObj->m_byCCF_CanEnter = 0;
		lpObj->m_nCCF_CertiTick = 0;
		lpObj->m_nCCF_UserIndex = -1;
		lpObj->m_nCCF_BlowTime = 0;
		lpObj->m_byKillUserCount = 0;
		lpObj->m_byKillMobCount = 0;
		lpObj->m_bCCF_Quit_Msg = false;
	}

	if ( DS_MAP_RANGE(lpObj->MapNumber) )
	{
		g_DevilSquare.DelUser(lpObj->m_bDevilSquareIndex, aIndex);	
	}

	if ( BC_MAP_RANGE(lpObj->MapNumber) )
	{
		g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
	}

	if ( ITL_MAP_RANGE(lpObj->MapNumber) )
	{
		g_IllusionTempleLeagueEvent.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
		g_IllusionTempleLeagueEvent.Leave_ITL(lpObj->m_Index, lpObj->MapNumber);

		if (lpObj->m_nITLRelicsTick > 0 || lpObj->m_wITLNpcType > 0 || lpObj->m_byStoneState != 99 || lpObj->m_bRegisteringRelics == true || lpObj->m_bGettingRelics == true)
		{
			g_IllusionTempleLeagueEvent.CancleStoneState(lpObj->m_wITLNpcType, lpObj->m_byStoneState, lpObj->MapNumber);
			lpObj->m_nITLRelicsTick = 0;
			lpObj->m_wITLNpcType = 0;
			lpObj->m_byStoneState = 99;
			lpObj->m_bRegisteringRelics = false;
			lpObj->m_bGettingRelics = false;
		}
	}

	if ( IT_MAP_RANGE(lpObj->MapNumber) )
	{
		g_IT_Event.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
		g_IT_Event.Leave_ITR(lpObj->m_Index, lpObj->MapNumber);

		if (lpObj->m_nITR_RelicsTick > 0 || lpObj->m_wITR_NpcType > 0 || lpObj->m_byITR_StoneState != 99 || lpObj->m_bITR_RegisteringRelics == true || lpObj->m_bITR_GettingRelics == true)
		{
			g_IT_Event.CancleStoneState(lpObj->m_wITR_NpcType, lpObj->m_byITR_StoneState, lpObj->MapNumber);
			lpObj->m_nITR_RelicsTick = 0;
			lpObj->m_wITR_NpcType = 0;
			lpObj->m_byITR_StoneState = 99;
			lpObj->m_bITR_RegisteringRelics = false;
			lpObj->m_bITR_GettingRelics = false;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
	{
		g_DevilSquareFinal.Leave_DSF(lpObj->m_Index);
	}

	g_DevilSquareNormal.UserClose(lpObj);	// dump gObjGameClose: Leave_DSN / LeaveWaitingDSN

	if (lpObj->MapNumber == MAP_INDEX_SWAMP_OF_DARKNESS && g_GodOfDarkness.IsZoneUser(lpObj->m_Index) == true)	// dump 140664FAF
	{
		g_GodOfDarkness.UserLeave(lpObj->m_Index);
	}

	if ( DG_MAP_RANGE(lpObj->MapNumber) )
	{
		g_DoppelGanger.UserLeave(lpObj, true);
	}

	gObjLeaveInstanceContents(lpObj);	// dump 140665014

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->RegisterdLMS == 1)	// dump gObjGameClose -> 1404FAA30
	{
		g_LastManStanding.UserQuit(lpObj->m_Index);
	}

	gObjSaveChaosBoxItemList(lpObj);

	if ( gObjFixInventoryPointer(aIndex) == false )
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	g_PeriodItemEx.RemovePeriodInfo(lpObj);
	g_CMuunSystem.RemoveMuunItemPeriodInfo(lpObj);
	g_CMuRummyMng.GDReqMuRummyInfoUpdate(lpObj);

	if (lpObj->m_PlayerData->m_bIsMining)
	{
		g_MineSystem.CheckIsUPTUserWhenDisconnected(aIndex);
	}

	g_HuntPointSystem.UserClose(aIndex);	// dump gObjGameClose: leaves the hunt battle (1402CCFC0 type 1)

	// dump 14066514F / 140665187: leaving with an active self-defense (own, or of another user against the character) on a map
	// with SelfDefenseActive bans the account <SelfDefenseActive BanMinutes> minutes (GDReqBanUser 14063DE50 -> GJ 0xFD).
	// The dump checks both lists and may send the same ban twice; one request is enough
	if (lpObj->Type == OBJ_USER && g_ConfigRead.pk.iSelfDefenseBanMinutes > 0 && g_MapAttr.IsSelfDefenseActive(lpObj->MapNumber) == true &&
		(gObjGetSelfDefenseTarget(lpObj) > 0 || gObjGetSelfDefenseAttacker(lpObj) > 0))
	{
		GJReqAccountBanUpdate(lpObj->AccountID, 1, 0, g_ConfigRead.pk.iSelfDefenseBanMinutes * 60);
	}

	g_AnniversaryEvent.GDReqSave(aIndex);
	// MuQuest / GuideQuest / DeathExpPotion / SeasonPass are saved by GJSetCharacterInfo below, as the dump does (1403B5C40)
	g_HuntingRecord.MacroEnd(aIndex);	// saves the records of a running helper
	g_EvoMonRenewal.GDReqEvolutionMonsterInfoSave(aIndex);	// dump 1403F5580
	if (gObjGensCombatPenalty(lpObj) == true)	// dump 1406651BC: left in the middle of a gens fight
	{
		GJReqAccountBanUpdate(lpObj->AccountID, 1, 0, g_ConfigRead.data.common.GensPvPProtectionBanTime);
	}

	GJSetCharacterInfo(lpObj, aIndex, 0);
	gObjViewportClose(lpObj);
	g_Log.Add("(%d)(%s)(%s) Character closed", lpObj->m_Index, lpObj->AccountID, lpObj->Name);
	g_MonsterSoul.DelUser(lpObj);	// dump 1406652B1: after the last save of GJSetCharacterInfo (140665250)

	if(lpObj->Name)
	{
		WhisperCash.DelCash(lpObj->Name);
	}

	gObjClearBuffEffect(lpObj, CLEAR_TYPE_LOGOUT);

	g_StatsSystem.GDReqSaveUserData(lpObj);	// Plugins\StatsSystem.xml counters (dump gObjGameClose 1406652C1)

	memcpy(lpObj->BackName, lpObj->Name, sizeof(lpObj->Name)-1);
	lpObj->BackName[10] = 0;

	lpObj->Connected = PLAYER_LOGGED;
	lpObj->m_PlayerData->m_bUsePartyMatching = false;
	lpObj->m_PlayerData->m_bPartyMatchingLeader = false;
	lpObj->m_PlayerData->m_bUseGuildMatching = false;
	lpObj->m_PlayerData->m_bSendNpcPos = FALSE;

	if ( m_ObjBill[aIndex- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() >= 0 && m_ObjBill[aIndex- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify() < 3)
	{
		gLCount[m_ObjBill[aIndex- g_ConfigRead.server.GetObjectStartUserIndex()].GetCertify()].Delete();
	}

	lpObj->m_nPhaseLordSilvester = 0;
	lpObj->m_nCoreMagriffiRealIllusion = -1;
	lpObj->m_nCoreMagriffiFakeIllusion = -1;
	lpObj->m_nCoreMagriffiBossMatching = -1;
	lpObj->m_enCoreMagriffiStatus = EN_CORE_MAGRIFFI_STATUS_NONE;
	lpObj->m_bCoreMagriffiFirstBelowLife20Per = false;

	for (int k = 0; k < 3; k++)
	{
		lpObj->m_nRecallMonIndex[k] = -1;
	}

	return TRUE;
}





// Local SDK correction of S22 IGC.GameServer_R_dump.exe sub_140665450: reject the exclusive capacity before object access.
// The original prefix also uses >; SDK allocation and ObjectMaxRange(sub_140651E70) admit only indices0..capacity-1.
short gObjDel(int index)
{
	int i = 0;

	if (index < 0 || index >= g_ConfigRead.server.GetObjectMax())
	{
		g_Log.Add("(%s)(%d) = index over error (%d)", __FILE__, __LINE__, index);
		return 0;
	}

	LPOBJ lpObj = &gObj[index];

	if (lpObj->Connected < PLAYER_CONNECTED)
	{
		return 0;
	}

	g_SkillTree4th.MagicCircleDelete(lpObj); // dump 14069FD60
	gObjUseSkill.LugardFieldDelete(lpObj);	 // dump 14069FD60

	if (MAX_MAP_RANGE(lpObj->MapNumber))
	{
		MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
		MapC[lpObj->MapNumber].ClearStandAttr(lpObj->X, lpObj->Y);
	}

	if (IMPERIAL_MAP_RANGE(lpObj->MapNumber) == TRUE)
	{
		g_Log.Add("[IMPERIALGUARDIAN_TEST] gObjDel() => Class:%d, Index:%d", lpObj->Class, index);
	}

	int UserConnectState = lpObj->Connected;

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_bOff == false)
	{
		LuaPlugin_OnPlayerDisconnect(index); // Plugins\LuaAPI (dump gObjDel -> 1406A8A90)
		gObjGameClose(index);

		if (UserConnectState >= PLAYER_LOGGED)
		{
			if (lpObj->m_bMapSvrMoveQuit == false && lpObj->m_bOff == false)
			{
				GJPUserClose(lpObj);
				g_Log.Add("(%d)Logout Request : %s [%s]", index, lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
			}
			else
			{
				g_Log.Add("[MapServerMng] User Quit without JoinServer logout-send [%s][%s]",
						  lpObj->AccountID, lpObj->Name);
			}

			memset(lpObj->AccountID, 0, sizeof(lpObj->AccountID) - 1);
			memset(lpObj->m_PlayerData->Password, 0, sizeof(lpObj->m_PlayerData->Password));
			memset(lpObj->m_PlayerData->HWID, 0, sizeof(lpObj->m_PlayerData->HWID));
		}
		if (lpObj->m_bInLoginQueue == true) // dump 140665708: out of the login queue
		{
			g_LoginQueue.Delete(index);
		}

		g_Log.Add("(%d)Disconnected : %s [%s]", index, lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_bOff == false)
	{
		lpObj->Connected = PLAYER_EMPTY;
	}

	else
	{
		lpObj->Connected = PLAYER_EMPTY;
	}

	if (lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->m_bUsePartyMatching = false;
		lpObj->m_PlayerData->m_bPartyMatchingLeader = false;
		lpObj->m_PlayerData->m_nServerChannel = -1;
		lpObj->m_PlayerData->m_nPartyMatchingIndex = -1;
		lpObj->m_PlayerData->m_bSendNpcPos = FALSE;
		lpObj->m_PlayerData->VipType = 0;
		lpObj->m_PlayerData->m_bPStoreOpen = false;
		if (g_OffLevel.FindUser(i) != -1)
		{
			g_OffLevel.DeleteUser(lpObj->m_Index);
		}

		lpObj->m_PlayerData->m_iEventMapPoint = 0; // dump gObjDel
	}

	lpObj->m_bGMSummon = false;
	lpObj->m_nPhaseLordSilvester = 0;
	lpObj->m_nCoreMagriffiRealIllusion = -1;
	lpObj->m_nCoreMagriffiFakeIllusion = -1;
	lpObj->m_nCoreMagriffiBossMatching = -1;
	lpObj->m_enCoreMagriffiStatus = EN_CORE_MAGRIFFI_STATUS_NONE;
	lpObj->m_bCoreMagriffiFirstBelowLife20Per = false;
	lpObj->m_nRegenGroupNumber = -1;		// dump gObjDel 140665A84: obj+0x1340
	lpObj->m_nRegenGroupSlot = -1;			// dump gObjDel 140665A8E: obj+0x1344
	lpObj->m_btSpawnEliteMark = 0;			// dump gObjDel 140665450: obj+4936
	lpObj->m_bInvasionEventMonster = false; // dump gObjDel 140665AA2: obj+4937

	for (int k = 0; k < 3; k++)
	{
		lpObj->m_nRecallMonIndex[k] = -1;
	}

	return 1;
}








BOOL gObjIsGamePlaing(LPOBJ lpObj)
{
	if ( lpObj->Connected != PLAYER_PLAYING )
	{
		return false;
	}

	return TRUE;
}



BOOL gObjIsConnectedGP(int aIndex)
{
	if (aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1 )
	{
		return FALSE;
	}
	
	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( gObj[aIndex].Connected != PLAYER_PLAYING )
	{
		return FALSE;
	}

	if ( gObj[aIndex].CloseCount > 0 )
	{
		return FALSE;
	}

	return TRUE;
}



BOOL gObjIsConnectedGP(int aIndex, char * CharName)
{
	if (aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1 )
	{
		return FALSE;
	}
	
	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( gObj[aIndex].Connected != PLAYER_PLAYING )
	{
		return FALSE;
	}

	if ( gObj[aIndex].CloseCount > 0 )
	{
		return FALSE;
	}

	if ( strcmp(gObj[aIndex].Name, CharName) != 0 )
	{
		return FALSE;
	}

	return TRUE;
}





BOOL gObjIsConnected(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->Connected != PLAYER_PLAYING )
	{
		return FALSE;
	}

	if ( lpObj->CloseCount > 0 )
	{
		return FALSE;
	}

	return TRUE;
}





BOOL gObjIsConnected(int aIndex) 
{
	if ( aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return FALSE;
	}
	if ( gObj[aIndex].Connected != PLAYER_PLAYING )
	{
		return FALSE;
	}

	return TRUE;
}




BOOL gObjIsConnected(LPOBJ lpObj, int dbnumber)
{
	if (lpObj->Connected < PLAYER_PLAYING)
	{
		return 0;
	}

	if (lpObj->DBNumber != dbnumber)
	{
		return 0;
	}

	return 1;
}

BOOL gObjIsConnectedEx(int aIndex)
{
	if( aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1 ) return FALSE;
	LPOBJ lpObj = &gObj[aIndex];
	if( lpObj->Type != OBJ_USER)	return FALSE;
	if( lpObj->Connected != PLAYER_PLAYING ) return FALSE;
	if( lpObj->CloseCount >= 0 )	return FALSE;
	return TRUE;
}

BOOL gObjIsAccontConnect(int aIndex, char* accountid)
{
	if (aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return 0;
	}

	if (gObj[aIndex].Connected < PLAYER_CONNECTED)
	{
		return 0;
	}

	if (strlen(&gObj[aIndex].AccountID[0]) < 1 )
	{
		return 0;
	}

	if ( strcmp(accountid, &gObj[aIndex].AccountID[0]) != 0)
	{
		return 0;
	}
	return 1;
}






BOOL gObjPasswordCheck(int aIndex, char* szInPassword)
{
	if(gObj[aIndex].Type != OBJ_USER)
	{
		return FALSE;
	}

	if(strcmp(gObj[aIndex].m_PlayerData->Password, szInPassword) == 0)
	{
		return TRUE;
	}

	else
	{
		return FALSE;
	}
}

BOOL gObjCheckXYMapTile(LPOBJ lpObj, int iDbgName)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return false;
	}

	if ( (lpObj->Authority&2 ) == 2 )
	{
		return FALSE;
	}

	if ( CC_MAP_RANGE(lpObj->MapNumber) )
	{
		if ( g_ChaosCastle.GetCurrentState(g_ChaosCastle.GetChaosCastleIndex(lpObj->MapNumber)) == 2 )
		{
			return FALSE;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
		{
			if (g_ChaosCastleFinal.GetCurrentState() == 2)
			{
				return FALSE;
			}
		}
	}

	int x = lpObj->X;
	int y = lpObj->Y;
	int mapnumber = lpObj->MapNumber;

	if ( mapnumber > MAX_NUMBER_MAP-1 )
	{
		mapnumber = MAP_INDEX_RORENCIA;
	}

	if ( lpObj->MapNumber != MAP_INDEX_LORENMARKET && (lpObj->MapNumber != MAP_INDEX_ARCA_WAR || lpObj->MapNumber != MAP_INDEX_DEBENTER_ARCA_WAR || g_ArcaBattle.IsArcaBattleServer() == FALSE) && lpObj->MapNumber != MAP_INDEX_ACHERON && lpObj->MapNumber != MAP_INDEX_DEBENTER )
	{
		if ( lpObj->Class == 2 && lpObj->Level < 10 )
		{
			if ( lpObj->MapNumber != MAP_INDEX_NORIA )
			{
				g_Log.Add("%s %d %d %d Invalid location causes to force to move", lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				PMSG_TELEPORT pMsg;
				pMsg.MoveNumber = 27;
				gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
			}
		}
		
		else
		{
			if ( lpObj->Level < 0 )
			{
				g_Log.Add("%s %d %d %d Invalid location causes to force to move", lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				PMSG_TELEPORT pMsg;
				pMsg.MoveNumber = 17;
				gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
			}
		}
	}

	BYTE attr = MapC[mapnumber].GetAttr(x, y);

	if ( (attr&4) == 4 || (attr&8) == 8 )
	{
		BYTE attr2 = MapC[mapnumber].GetAttr(x+2, y);
		BYTE attr3 = MapC[mapnumber].GetAttr(x, y+2);
		BYTE attr4 = MapC[mapnumber].GetAttr(x-2, y);
		BYTE attr5 = MapC[mapnumber].GetAttr(x, y-2);

		if ( attr2 > 1 && attr3 > 1 && attr4 > 1 && attr5 > 1 )
		{
			g_Log.Add("[ CHECK POSITION ] DbgName[%d] [%s][%s] Map[%d]-(%d,%d) Invalid location causes to force to move",iDbgName,lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			
			PMSG_TELEPORT pMsg;

			if (ITL_MAP_RANGE(lpObj->MapNumber))
			{
				if (g_IllusionTempleLeagueEvent.GetIllusionTempleLeagueState(lpObj->MapNumber) == 2)
				{
					BYTE btTeam = g_IllusionTempleLeagueEvent.GetUserTeam(lpObj->MapNumber, lpObj->m_Index);

					if (btTeam == 0xFF)
					{
						pMsg.MoveNumber = 333;
					}

					else if (btTeam == 1)
					{
						pMsg.MoveNumber = lpObj->MapNumber + 350;
					}

					else if (btTeam == 0)
					{
						pMsg.MoveNumber = lpObj->MapNumber + 348;
					}

					else
					{
						pMsg.MoveNumber = 333;
					}
				}

				else
				{
					pMsg.MoveNumber = 333;
				}

				gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
				return TRUE;
			}

			if (IT_MAP_RANGE(lpObj->MapNumber))
			{
				if (g_IT_Event.GetIllusionTempleState(lpObj->MapNumber) == 2)
				{
					BYTE btTeam = g_IT_Event.GetUserTeam(lpObj->MapNumber, lpObj->m_Index);

					if (btTeam == 0xFF)
					{
						pMsg.MoveNumber = 17;
					}

					else if (btTeam == 1)
					{
						pMsg.MoveNumber = lpObj->MapNumber + 109;
					}

					else if (btTeam == 0)
					{
						pMsg.MoveNumber = lpObj->MapNumber + 103;
					}

					else
					{
						pMsg.MoveNumber = 17;
					}
				}

				else
				{
					pMsg.MoveNumber = 17;
				}

				gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
				return TRUE;
			}

			else if (DSN_MAP_RANGE(lpObj->MapNumber))	// dump gObjCheckXYMapTile
			{
				int nRoomIndex = g_DevilSquareNormal.GetRoomIndex(lpObj->m_Index);

				if (nRoomIndex < 0 || nRoomIndex >= MAX_DSN_ROOM)
				{
					gObjMoveGate(lpObj->m_Index, 17);
					return TRUE;
				}

				if (g_DevilSquareNormal.GetState(nRoomIndex) == DSN_CUR_STATE_PLAYING)
				{
					pMsg.MoveNumber = (g_DevilSquareNormal.GetUserTeam(lpObj->m_Index) != 0xFF) ? g_DevilSquareNormal.GetGateNumber(nRoomIndex) : 17;
					gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
				}

				return TRUE;
			}

			else if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL && g_DevilSquareFinal.m_btDSFCurState == 2)
			{
				// dump 14066620E calls the team lookup (sub_1403A1A00, BYTE 0xFF without team) and always uses gate 474, what a
				// BYTE compared with -1 (never true) compiles to. A player without team
				// goes to town instead of into the running final
				if (g_DevilSquareFinal.GetUserTeam(lpObj->m_Index) == 0xFF)
				{
					pMsg.MoveNumber = 17;
				}

				else
				{
					pMsg.MoveNumber = 474;
				}

				gObjMoveGate(lpObj->m_Index, pMsg.MoveNumber);
				return TRUE;
			}

			else
			{
				gObjMoveGate(lpObj->m_Index, 17);
				return TRUE;
			}
		}
	}

	return FALSE;
}

BOOL gObjSetAccountLogin(int aIndex, char * szId, int aUserNumber, int aDBNumber, char* Password)
{
	if ( !ObjectMaxRange(aIndex) )
	{
		g_Log.Add("error: %s %d", __FILE__, __LINE__);
		return 0;
	}

	if ( gObj[aIndex].Connected != PLAYER_CONNECTED )
	{
		g_Log.Add("error-L2: [%d] User(%s) is not connected. DBNumber: %d %s %d", aIndex, szId, aDBNumber, __FILE__, __LINE__);
		return 0;
	}

	if ( strcmp(gObj[aIndex].AccountID, szId) != 0 )
	{
		g_Log.Add("error: %s did not request to authenticate.", szId);
		return 0;
	}

	for(int i=g_ConfigRead.server.GetObjectStartUserIndex();i<g_ConfigRead.server.GetObjectMax();i++)
	{
		if(!strcmpi(szId,gObj[i].AccountID))
		{
			if(gObj[i].m_bOff)
			{
				gObj[i].m_bOff = false;
				gObjDel(i);
				break;
			}
		}
	}

	gObj[aIndex].UserNumber = aUserNumber;
	gObj[aIndex].DBNumber = aDBNumber;
	gObj[aIndex].Connected = PLAYER_LOGGED;
	strcpy(gObj[aIndex].m_PlayerData->Password, Password);

	GSProtocol.GCJoinBillCheckSend(gObj[aIndex].AccountID, aIndex);
	return TRUE;

}













// gObj Address 653DBF8
char* gObjGetAccountId(int aIndex)
{
	if ( aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		g_Log.Add("error : %s %d",__FILE__, __LINE__);
		return 0;
	}

	if ( gObj[aIndex].Connected == 2)
	{
		return &gObj[aIndex].AccountID[0];
	}
	return 0;
}





int gObjGetIndex(char* szId)
{
	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (gObj[n].Connected >= PLAYER_PLAYING)
		{
			if (gObj[n].Name[0] == *szId)
			{
				if (strcmp(&gObj[n].Name[0], szId) == 0)
				{
					return n;
				}
			}
		}
	}
	return -1;
}





BOOL gObjUserIdConnectCheck(char* szId,int index)
{
	if ( index < 0 || index > g_ConfigRead.server.GetObjectMax())	// Deathway Fix Here
	{
		g_Log.Add("error : index error !! %s %d",__FILE__, __LINE__);
		return 0;
	}

	if ( gObj[index].Connected != PLAYER_PLAYING )
	{
		return 0;
	}

	if (gObj[index].Name[0] != *szId)
	{
		return 0;
	}

	if ( strcmp(gObj[index].Name , szId) == 0)
	{
		return 1;
	}
	return 0;
}





BYTE GetPathPacketDirPos(int px, int py)
{
	BYTE pos = 0;

	if (px <= -1 && py <= -1)
	{
		pos=0;
	}
	else if (px <= -1 && py == 0)
	{
		pos=7;
	}
	else if ( px <= -1 && py >= 1)
	{
		pos=6;
	}
	else if ( px == 0 && py <= -1)
	{
		pos= 1;
	}
	else if ( px == 0 && py >= 1)
	{
		pos = 5;
	}
	else if ( px >= 1 && py <=-1)
	{
		pos=2;
	}
	else if ( px >= 1 && py == 0)
	{
		pos = 3;
	}
	else if ( px >=1  && py >= 1)
	{
		pos = 4;
	}

	return pos;
}





int  gObjCalDistance(LPOBJ lpObj1, LPOBJ lpObj2)
{
	if ( lpObj1 == NULL || lpObj2 == NULL )
	{
		return 0;
	}

	if ( lpObj1->X == lpObj2->X && lpObj1->Y == lpObj2->Y )
	{
		return 0;
	}

	float tx = lpObj1->X - lpObj2->X;
	float ty = lpObj1->Y - lpObj2->Y;

	return sqrt( (tx*tx)+(ty*ty) );
}





BOOL gObjPositionCheck(LPOBJ lpObj)
{
	int ix = lpObj->m_OldX - lpObj->TX;
	int iy = lpObj->m_OldY - lpObj->TY;

	if ( ix <= -15 ||  ix >= 15 )
	{
		return FALSE;
	}

	if ( iy <= -15 ||  iy >= 15 )
	{
		return FALSE;
	}

	return TRUE;
}





BOOL gObjCheckTileArea(int aIndex, int x, int y, int dis)
{
	LPOBJ lpObj = & gObj[aIndex];

	if ( x < (lpObj->X - dis) || x > (lpObj->X + dis) || y < (lpObj->Y - dis) || y > (lpObj->Y + dis) )
	{
		return FALSE;
	}
	return TRUE;
}





BOOL ExtentCheck(int x, int y, int w, int h)
{
	if ( (x >=0) && (x<w) && (y >=0) && (y<h) )
	{
		return 1;
	}
	return 0;
}

//00566240	-> 100% (1.01.00) [NEW]
BOOL InventoryExtentCheck(int x, int y, int w, int h)
{
	int nEndOfRange, nStartOfRange;
	// ----
	if (y < 0)
	{
		return false;
	}
	// ----
	if (y >= 8)	//-> Need rewrite too)
	{
		if (y >= 12)
		{
			if (y >= 16)
			{
				if (y >= 20)
				{
					if (y >= 24)
					{
						if (y >= 28)
						{
							return false;
						}
						// ----
						nStartOfRange = 24;
						nEndOfRange = 28;
					}
					else
					{
						nStartOfRange = 20;
						nEndOfRange = 24;
					}
				}
				else
				{
					nStartOfRange = 16;
					nEndOfRange = 20;
				}
			}
			else
			{
				nStartOfRange = 12;
				nEndOfRange = 16;
			}
		}
		else
		{
			nStartOfRange = 8;
			nEndOfRange = 12;
		}
	}
	else
	{
		nStartOfRange = 0;
		nEndOfRange = 8;
	}
	// ----
	if (nEndOfRange > h)
	{
		nEndOfRange = h;
	}
	// ----
	return x >= 0 && x < w && y >= nStartOfRange && y < nEndOfRange;
}

//00566370	-> 100% (1.01.00) [NEW]
BOOL CheckOutOfInventory(int aIndex, int sy, int height)
{
	int nEndofItemY = sy + height - 1;
	// ----

	if ( sy >= 4 * gObj[aIndex].m_PlayerData->m_InventoryExpansion + 8 && (sy < 24 || sy > 27) )
	{
		return -1;
	}

	if (sy < 0)
	{
		return false;
	}
	// ----
	if (sy >= 8) //-> Need rewrite xD
	{
		if (sy >= 12)
		{
			if (sy >= 16)
			{
				if (sy >= 20)
				{
					if (sy >= 24)
					{
						if (sy >= 28)
						{
							return false;
						}
						// ----
						if (nEndofItemY >= 28)
						{
							return false;
						}
					}
					else
					{
						if (nEndofItemY >= 24)
						{
							return false;
						}
					}
				}
				else
				{
					if (nEndofItemY >= 20)
					{
						return false;
					}
				}
			}
			else
			{
				if (nEndofItemY >= 16)
				{
					return false;
				}
			}
		}
		else
		{
			if (nEndofItemY >= 12)
			{
				return false;
			}
		}
	}
	else
	{
		if (nEndofItemY >= 8)
		{
			return false;
		}
	}
	// ----
	return true;
}

//005664f0	-> 100% (1.01.00) [NEW]
BOOL CheckOutOfWarehouse(int aIndex, int sy, int height)
{
	if (sy >= 15 * gObj[aIndex].m_PlayerData->m_WarehouseExpansion + 15)
	{
		return false;
	}
	// ----
	int nEndofItemY = sy + height - 1;
	// ----
	if (sy < 0)
	{
		return false;
	}
	// ----
	if (sy >= 15)
	{
		if (sy >= 30)
		{
			return false;
		}
		// ----
		if (nEndofItemY >= 30)
		{
			return false;
		}
	}
	else
	{
		if (nEndofItemY >= 15)
		{
			return false;
		}
	}
	// ----
	return true;
}

//00566440	-> 100% (1.01.00) [NEW]
BOOL WarehouseExtentCheck(int x, int y, int w, int h)
{
	int nEndOfRange, nStartOfRange;
	// ----
	if (y < 0)
	{
		return false;
	}
	// ----
	if (y >= 15)
	{
		if (y >= 30)
		{
			return false;
		}
		// ----
		nStartOfRange = 15;
		nEndOfRange = 30;
	}
	else
	{
		nStartOfRange = 0;
		nEndOfRange = 15;
	}
	// ----
	if (nEndOfRange > h)
	{
		nEndOfRange = h;
	}
	// ----
	return x >= 0 && x < w && y >= nStartOfRange && y < nEndOfRange;
}



void gObjSetInventory1Pointer(LPOBJ lpObj)
{
	lpObj->pInventory = lpObj->Inventory1;
	lpObj->pInventoryMap = lpObj->InventoryMap1;
	lpObj->pInventoryCount  = &lpObj->InventoryCount1;
}



void gObjSetInventory2Pointer(LPOBJ lpObj)
{
	lpObj->pInventory = lpObj->Inventory2;
	lpObj->pInventoryMap = lpObj->InventoryMap2;
	lpObj->pInventoryCount  = &lpObj->InventoryCount2;
}

// S22 IGC.GameServer_R_dump.exe sub_140666D00; the native specialization receives Msg3/SubCode0.
// Preserve the existing generic SDK API; its sole current caller supplies those original constants.
void gObjAddMsgSend(LPOBJ lpObj, int aMsgCode, int aIndex, INT64 SubCode)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE)
	{
		return;
	}

	MessageStateMachine* lpQueue = gSMMsg[lpObj->m_Index];
	int iPosition = -1;

	for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
	{
		if (lpQueue[n].MsgCode < 0)
		{
			iPosition = n;
			break;
		}
	}

	if (iPosition < 0)
	{
		for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
		{
			if (lpQueue[n].MsgCode == 2 || lpQueue[n].MsgCode == 6 || lpQueue[n].MsgCode == 7)
			{
				iPosition = n;
				break;
			}
		}
	}

	if (iPosition < 0)
	{
		return;
	}

	MessageStateMachine* lpMessage = &lpQueue[iPosition];

	lpMessage->MsgCode = aMsgCode;
	lpMessage->MsgTime = GetTickCount64();
	lpMessage->SendUser = aIndex;
	lpMessage->SubCode = SubCode;
}




// S22 IGC.GameServer_R_dump.exe sub_140666DF0; free/replacement/visibility/death priorities and signed delay.
// Replacement entries remain immediate as in the original; the payload is signed64 through the user consumer.
void gObjAddMsgSendDelay(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, INT64 SubCode)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE)
	{
		return;
	}

	MessageStateMachine* lpQueue = gSMMsg[lpObj->m_Index];
	int iPosition = -1;
	bool bFreePosition = true;
	bool bCoreMagriffi = lpObj->Class == CORE_MAGRIFFI_CLASS || lpObj->Class == CORE_MAGRIFFI_REAL_ILLUSION || lpObj->Class == CORE_MAGRIFFI_FAKE_ILLUSION;

	for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
	{
		if (lpQueue[n].MsgCode < 0)
		{
			iPosition = n;
			break;
		}
	}

	if (iPosition < 0)
	{
		bFreePosition = false;

		for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
		{
			if (lpQueue[n].MsgCode == 2 || lpQueue[n].MsgCode == 6 || lpQueue[n].MsgCode == 7)
			{
				iPosition = n;
				break;
			}
		}
	}

	if (iPosition < 0 && lpObj->Type == OBJ_MONSTER)
	{
		// S22 visibility messages of Core716 and illusions717/718 may replace a non-death row.
		if (bCoreMagriffi && (aMsgCode == 67 || aMsgCode == 68))
		{
			for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
			{
				if (lpQueue[n].MsgCode != 1)
				{
					iPosition = n;
					break;
				}
			}
		}

		if (iPosition < 0 && aMsgCode == 1)
		{
			iPosition = 0;
		}
	}

	if (iPosition < 0)
	{
		return;
	}

	MessageStateMachine* lpMessage = &lpQueue[iPosition];

	lpMessage->MsgCode = aMsgCode;
	lpMessage->MsgTime = GetTickCount64() + (bFreePosition ? delay : 0);
	lpMessage->SendUser = aIndex;
	lpMessage->SubCode = SubCode;

	if (lpObj->Type == OBJ_MONSTER && bCoreMagriffi && (aMsgCode == 67 || aMsgCode == 68))
	{
		g_Log.Add("[COREMAGRIFFI][MSG_IN] (%d)(%d)(%d: %d)", lpObj->m_Index, lpObj->Class, iPosition, aMsgCode);
	}
}



// S22 IGC.GameServer_R_dump.exe sub_140667080; original callers use Msg1/SubCode0/position0.
// Preserve the SDK slot API and original immediate timing; unused native-specialized arguments are not inferred as bugs.
void gObjAddMsgSendDelayInSpecificQPos(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, INT64 SubCode, int iQPosition)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE || iQPosition < 0 || iQPosition >= MAX_MONSTER_SEND_MSG)
	{
		return;
	}

	MessageStateMachine* lpMessage = &gSMMsg[lpObj->m_Index][iQPosition];

	// Native specialized death enqueue is immediate; the SDK caller retains its unused delay800.
	lpMessage->MsgCode = aMsgCode;
	lpMessage->MsgTime = GetTickCount64();
	lpMessage->SendUser = aIndex;
	lpMessage->SubCode = SubCode;
}




// S22 IGC.GameServer_R_dump.exe sub_1406670E0; monsters use the ordinary20-slot queue, others the100-slot attack queue.
// ExMessageStateMachine retains two32-bit subcodes and separate hit-index/count bytes.
void gObjAddAttackProcMsgSendDelay(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, int SubCode, int SubCode2, BYTE HitIndex, BYTE HitCount)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE)
	{
		return;
	}

	if (lpObj->Type == OBJ_MONSTER)
	{
		gObjAddMsgSendDelay(lpObj, aMsgCode, aIndex, delay, SubCode);
		return;
	}

	ExMessageStateMachine* lpQueue = gSMAttackProcMsg[lpObj->m_Index];

	for (int n = 0; n < MAX_MONSTER_SEND_ATTACK_MSG; n++)
	{
		ExMessageStateMachine* lpMessage = &lpQueue[n];

		if (lpMessage->MsgCode < 0)
		{
			lpMessage->MsgCode = aMsgCode;
			lpMessage->MsgTime = GetTickCount64() + delay;
			lpMessage->SendUser = aIndex;
			lpMessage->SubCode = SubCode;
			lpMessage->SubCode2 = SubCode2;
			lpMessage->HitIndex = HitIndex;
			lpMessage->HitCount = HitCount;
			return;
		}
	}
}



// S22 IGC.GameServer_R_dump.exe sub_1406671E0; strict expiry, monster32/user64 dispatch.
// Restore the Core visibility log and correct callback requeue loss; no timer units or new packet are introduced.
void gObjMsgProc(LPOBJ lpObj)
{
	if (lpObj == NULL || ObjectMaxRange(lpObj->m_Index) == FALSE)
	{
		return;
	}

	MessageStateMachine* lpQueue = gSMMsg[lpObj->m_Index];

	for (int n = 0; n < MAX_MONSTER_SEND_MSG; n++)
	{
		MessageStateMachine* lpMessage = &lpQueue[n];

		if (lpMessage->MsgCode < 0 || GetTickCount64() <= lpMessage->MsgTime)
		{
			continue;
		}

		int iMsgCode = lpMessage->MsgCode;
		int iSendUser = lpMessage->SendUser;
		INT64 iSubCode = lpMessage->SubCode;
		bool bCoreMagriffi = lpObj->Class == CORE_MAGRIFFI_CLASS || lpObj->Class == CORE_MAGRIFFI_REAL_ILLUSION || lpObj->Class == CORE_MAGRIFFI_FAKE_ILLUSION;

		if (bCoreMagriffi && (iMsgCode == 67 || iMsgCode == 68))
		{
			g_Log.Add("[COREMAGRIFFI][MSG_PROC] (%d)(%d)(%d: %d)", lpObj->m_Index, lpObj->Class, n, iMsgCode);
		}

		// Local original-defect correction: release before the callback can enqueue its retry (StateProc1002).
		lpMessage->MsgCode = -1;

		if (lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
		{
			gObjMonsterStateProc(lpObj, iMsgCode, iSendUser, (int)iSubCode);
		}
		else
		{
			gObjStateProc(lpObj, iMsgCode, iSendUser, iSubCode);
		}
	}
}




// S22 IGC.GameServer_R_dump.exe sub_140667340; ordinary signed64 payload, including heal16 at140667660.
// Reverse17, independent54/58, direct59 and no-op65 follow the original; fixed damage10/12/17/54/58 stays signed64 into the attack core.
void gObjStateProc(LPOBJ lpObj, int aMsgCode, int aIndex, INT64 SubCode)
{
	if (lpObj == NULL)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return;
	}

	if (ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpTarget = &gObj[aIndex];

	switch (aMsgCode)
	{
		case 66: // EvoMon awakening result
			if (lpObj->Connected == PLAYER_PLAYING)
			{
				g_EvoMonRenewal.MakeMsgEvolutionMonster((SubCode == EVOMON_STATE_LEVELUP) ? 1 : 2, lpObj, NULL, NULL);
			}
			break;
		case 2:
			gObjBackSpring(lpObj, lpTarget);
			break;

		case 3:
			gObjMonsterDieLifePlus(lpObj, lpTarget);
			break;

		case 1000:
			gObjBillRequest(lpObj);
			break;

		case 1001:
			gObjReqMapSvrAuth(lpObj);
			break;

		case 1002: // party move (BF:54 / BF:56) that changed channel: ask the member position again (dump 140667340)
			if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32 || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_PlayerData->m_bGremoryCaseDBInfo == false)
			{
				gObjAddMsgSendDelay(lpObj, 1002, aIndex, 1000, 0);
			}

			else
			{
				GDReqPartyMemberMove(lpObj->m_Index, lpObj->m_PlayerData->m_wChannelMoveArea, lpObj->m_PlayerData->m_btChannelMoveX, lpObj->m_PlayerData->m_btChannelMoveY);
			}
			break;

		case 1004: // ManualPlay server login (DGAnsManualPlayTimeLoad, dump 140667340): the play time left
			gObjManualPlayTimeNotice(lpObj);
			GSProtocol.GCManualPlayTimeSend(lpObj->m_Index);
			break;

		case 4:
			if (lpObj->Type == OBJ_USER && lpObj->Connected == 3)
			{
				if (lpObj->m_PlayerData->lpGuild != NULL && lpObj->m_PlayerData->lpGuild->lpTargetGuildNode != NULL)
				{
					gObjGuildWarEnd(lpObj->m_PlayerData->lpGuild, lpObj->m_PlayerData->lpGuild->lpTargetGuildNode);
				}
			}
			break;

		case 5:
			if (lpObj->Type == OBJ_USER && lpObj->Connected == 3)
			{
				if (lpObj->m_PlayerData->lpGuild != NULL && lpObj->m_PlayerData->lpGuild->WarState != NULL && lpObj->m_PlayerData->lpGuild->WarType == 1)
				{
					BattleSoccerGoalStart(0);
				}
			}
			break;

		case 7:
			if (lpObj->Type == OBJ_USER && lpObj->Connected == 3)
			{
				if (lpObj->m_PlayerData->lpGuild != NULL && lpObj->m_PlayerData->lpGuild->WarState != NULL && lpObj->m_PlayerData->lpGuild->WarType == 1)
				{
					if (lpObj->m_PlayerData->lpGuild->BattleGroundIndex >= 0)
					{
						GSProtocol.GCManagerGuildWarEnd(lpObj->m_PlayerData->lpGuild->Name);
					}
				}
			}
			break;

		case 10:
			// S22: also the extended option 19 (full rebound) of a player (dump 140667340)
			if (lpObj->DamageReflect != 0 || (lpObj->Type == OBJ_USER && g_ExtendedOptionSystem.GetRate(lpObj, EXTOPT_PVP_FULL_REBOUND) != 0.0f))
			{
				gObjAttack(lpObj, lpTarget, 0, 0, 0, SubCode, 0, 0, 1);
			}
			break;
		case 12:
			gObjAttack(lpObj, lpTarget, 0, 0, 0, SubCode, 0, 0, 1);
			break;
		case 13:
			lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
			break;
		case 14:
			lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
			GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, -1, 0, lpObj->BP);
			break;
		case 15:
			lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;
			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
			break;
		case 16:
			lpObj->Life += SubCode;
			if (lpObj->Life > lpObj->AddLife + lpObj->MaxLife)
			{
				lpObj->Life = lpObj->AddLife + lpObj->MaxLife;
			}
			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, 0xFF, 0, lpObj->iShield);
			break;
		case 17:
			gObjAttack(lpTarget, lpObj, NULL, FALSE, 0, SubCode, FALSE, 0, 0);
			break;
		case 54:
			if (lpObj->Live)
			{
				CMagicInf* lpMagic = &DefMagicInf[79];
				gObjAttack(lpObj, lpTarget, lpMagic, 1, 0, SubCode, 0, 0, 0);
			}
			break;
		case 58: // Eletric Surge
			if (lpObj->Live)
			{
				CMagicInf* lpMagic = &DefMagicInf[216]; // Eletrict Surge
				gObjAttack(lpObj, lpTarget, lpMagic, 1, 0, SubCode, 0, 0, 0);
			}
			break;
		case 59:
			if (lpObj->Live)
			{
				CMagicInf* lpMagic = &DefMagicInf[225];
				BYTE PosX = (BYTE)SubCode;
				BYTE PosY = (BYTE)(SubCode >> 8);

				gObjUseSkill.NewSkillProc(lpObj->m_Index, lpMagic, PosX, PosY, aIndex, 0, FALSE);
			}
			break;
		case 65:
			// S22 default branch: no continuation attack is generated for this message.
			break;
	}
}





// S22 IGC.GameServer_R_dump.exe sub_140667970: delayed attack dispatch.
// Original1406679DD rejects the dead caster produced by1403B00A0. Permit only
// the queued Double Goer533 / suicide239 / message50 on its room map, and
// do not run its death callbacks twice. Other messages retain their policy.
void gObjStateAttackProc(LPOBJ lpObj, int aMsgCode, int aIndex, int SubCode, int SubCode2, BYTE HitIndex, BYTE HitCount)
{
	if(ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpTarget = &gObj[aIndex];

	switch(aMsgCode)
	{
	case 50:
	{
		bool bDoppelExplosion = lpObj->Type == OBJ_MONSTER && lpObj->Class == 533 && SubCode == AT_SKILL_SUICIDE && DG_MAP_RANGE(lpObj->MapNumber) && lpTarget->Type == OBJ_USER && lpObj->MapNumber == lpTarget->MapNumber && lpObj->m_iDoppelGangerRoom >= 0 && lpObj->m_iDoppelGangerRoom < MAX_DOPPELGANGER_ROOM && lpObj->m_iDoppelGangerRoom == lpTarget->m_iDoppelGangerRoom;
		if(lpObj->Live != FALSE || bDoppelExplosion)
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, SubCode);

			if(lpMagic == NULL)
			{
				return;
			}

			gObjAttack(lpObj, lpTarget, lpMagic, 0, 1, 0, SubCode2, 0, 0);

			if(lpMagic->m_Skill == AT_SKILL_SUICIDE && lpObj->Live != FALSE)
			{
				lpObj->m_PosNum = -1;
				lpObj->Life = 0.0;

				gObjLifeCheck(lpObj, lpTarget, 0, 1, 0, 0, 0, 0, 0);
			}
		}
	}
	break;
	case 53:
		if(lpObj->Live)
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, SubCode);

			if(lpMagic != NULL)
			{
				gObjAttack(lpObj, lpTarget, lpMagic, 1, 1, 0, 0, 0, 0);
			}
		}
		break;
	case 51:
		if(lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
		{
			gDarkSpirit[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].Attack(lpObj, lpTarget, NULL, SubCode, SubCode2);
		}
		break;
	case 60:
		if(lpObj->Live != FALSE)
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, SubCode);

			if(lpMagic != NULL)
			{
				gObjAttack(lpObj, lpTarget, lpMagic, 1, 1, 0, SubCode2, 0, 0);
			}
		}
		break;
	case 61:
	{
		CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, SubCode);

		if(lpMagic != NULL)
		{
			if(lpMagic->m_Skill == 263)
			{
				gObjUseSkill.SkillMonkBarrageJustOneTarget(lpObj->m_Index, lpMagic, SubCode2);
			}

			else if(lpMagic->m_Skill == 559 || lpMagic->m_Skill == 563)
			{
				g_MasterLevelSkillTreeSystem.MLS_SkillMonkBarrageJustOneTarget(lpObj->m_Index, lpMagic, SubCode2);
			}

			else if(lpMagic->m_Skill == 2036) // Oversting (dump 140667970)
			{
				gObjUseSkill.SkillBarrageOneTarget(lpObj->m_Index, lpMagic, SubCode2, HitIndex);
			}

			else if(lpMagic->m_Skill == 1113) // Dark Side enhancement
			{
				g_SkillTree4th.SkillDarkSideBarrage(lpObj->m_Index, lpMagic, SubCode2);
			}

			else if(lpMagic->m_Skill == 2061) // Dark Side of Saturation (dump 140667C99)
			{
				g_AbilityCard.FusionMonkBarrageJustOneTarget(lpObj->m_Index, lpMagic, SubCode2);
			}

			else if(lpMagic->m_Skill == 894) // Oversting Mastery (dump 140667D00)
			{
				g_MasterLevelSkillTreeSystem.MLS_SkillLancerBarrage(lpObj->m_Index, lpMagic, SubCode2, HitIndex);
			}

			else if(lpMagic->m_Skill == 1235) // Oversting enhancement
			{
				g_SkillTree4th.SkillBarrageOneTarget(lpObj->m_Index, lpMagic, SubCode2, HitIndex);
			}

			else if(lpMagic->m_Skill == 2065) // Oversting of Saturation (dump 140667D6B)
			{
				g_AbilityCard.FusionSkillBarrageJustOneTarget(lpObj->m_Index, lpMagic, SubCode2, HitIndex);
			}
		}
	}
	break;
	case 63:
		g_CMuunSystem.Attack(lpObj, lpTarget, 0, SubCode, SubCode2);
		break;
	case 64: // S22 delayed hit of a multi-hit skill (dump 140667970)
		if(lpObj->Live != FALSE)
		{
			CMagicInf* lpMagic = gObjGetMagicSearch(lpObj, SubCode);

			if(lpMagic != NULL)
			{
				gObjAttack(lpObj, lpTarget, lpMagic, HitIndex == 0, 1, 0, SubCode2, HitIndex, 0, TRUE, HitCount); // dump 140667E3A
			}
		}
		break;
	}
}




BOOL gObjBackSpring(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	int tdir;
	int x;
	int y;
	BYTE attr;
	PMSG_POSISTION_SET pMove;

	if (MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	if (lpObj->Type == OBJ_USER)
	{
		if (lpObj->m_LastTeleportTime > 0)
		{
			return FALSE;
		}
	}

	// dump 140667E90: CalcCharacter.ini [Custom] DisableKnockBack (users) / DisableKnockBackPVE (monsters)
	if ((lpObj->Type == OBJ_USER && g_ConfigRead.calc.DisableKnockBack == true) || (lpObj->Type == OBJ_MONSTER && g_ConfigRead.calc.DisableKnockBackPVE == true))
	{
		return FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Type == OBJ_USER)
		{
			if ((lpObj->Authority & 0x02) == 2)
			{
				return FALSE;
			}
		}
	}

	if (lpObj->Class >= 131 && lpObj->Class <= 134)
	{
		return FALSE;
	}

	if (lpObj->Class >= 523 && lpObj->Class <= 528)
	{
		return FALSE;
	}

	if (lpObj->Class >= 598 && lpObj->Class <= 602)
	{
		return FALSE;
	}

	if (lpObj->Class >= 627 && lpObj->Class <= 631)
	{
		return FALSE;
	}

	if (lpObj->Class == 275 || lpObj->Class == 657 || lpObj->Class == 673)
	{
		return FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Class == 277 || //castle siege ??
			lpObj->Class == 283 ||
			lpObj->Class == 288 ||
			lpObj->Class == 278 ||
			lpObj->Class == 215 ||
			lpObj->Class == 216 ||
			lpObj->Class == 217 ||
			lpObj->Class == 218 ||
			lpObj->Class == 219)
		{
			return FALSE;
		}

		if (g_CastleSiege.GetCrownUserIndex() == lpObj->m_Index)
		{
			if (lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type == ITEMGET(13, 4))
			{
				return FALSE;
			}
		}

		if (g_Crywolf.GetCrywolfState() == 4 || g_Crywolf.GetCrywolfState() == 3)
		{
			if (lpObj->Type == OBJ_USER)
			{
				for (int i = 205; i <= 209; i++)//crywolf altar
				{
					int iAltarIndex = g_CrywolfNPC_Altar.GetAltarUserIndex(i);

					if (iAltarIndex != -1)
					{
						if (iAltarIndex == lpObj->m_Index)
						{
							return FALSE;
						}
					}
				}
			}
		}

		if (CRYWOLF_ALTAR_CLASS_RANGE(lpObj->Class) || CHECK_CLASS(204, lpObj->Class) != FALSE) //HermeX Fix
		{
			return FALSE;
		}
		if (lpObj->Class == 348)//balista
		{
			return FALSE;
		}
	}

	if (lpObj->Class == 204)
	{
		return FALSE;
	}

	//Season 4.0 add-on
	if (lpObj->Class == 459 ||
		lpObj->Class == 460 ||
		lpObj->Class == 461 ||
		lpObj->Class == 462)
	{
		return FALSE;
	}

	//Season 4.0 add-on
	if (lpObj->Class == 459 ||
		lpObj->Class == 460 ||
		lpObj->Class == 461 ||
		lpObj->Class == 462)
	{
		return FALSE;
	}

	int EffectID = -1;
	for (int i = 0; i < MAX_BUFFEFFECT; i++) //season4 add-on
	{
		EffectID = lpObj->m_BuffEffectList[i].BuffIndex;

		if (EffectID == BUFFTYPE_STONE ||
			EffectID == BUFFTYPE_STUN ||
			EffectID == BUFFTYPE_RESTRICTION ||
			EffectID == BUFFTYPE_FREEZE_2 ||
			EffectID == BUFFTYPE_EARTH_BINDS)
		{
			return FALSE;
		}
	}

	if ((rand() % 3) == 0)
	{
		if (lpTargetObj->Dir < 4)
		{
			tdir = lpTargetObj->Dir + 4;
		}
		else
		{
			tdir = lpTargetObj->Dir - 4;
		}

		tdir *= 2;
	}
	else
	{
		tdir = lpTargetObj->Dir * 2;
	}

	x = lpObj->X;
	y = lpObj->Y;
	x += RoadPathTable[tdir];
	y += RoadPathTable[1 + tdir];
	attr = MapC[lpObj->MapNumber].GetAttr(x, y);

	if ((attr & 1) == 1 ||
		(attr & 2) == 2 ||
		(attr & 4) == 4 ||
		(attr & 8) == 8 || 
		(attr&16)== 16 
		)
	{
		return FALSE;
	}

	pMove.h.c = 0xC1;
	pMove.h.headcode = 0x11;
	pMove.h.size = sizeof(pMove);
	pMove.X = x;
	pMove.Y = y;

	lpObj->m_Rest = 0;
	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(x, y);
	lpObj->m_OldX = x;
	lpObj->m_OldY = y;
	GSProtocol.RecvPositionSetProc(&pMove, lpObj->m_Index);

	if ( lpObj->Type == OBJ_USER )
	{
		lpObj->PathCount = 0;
	}

	return TRUE;
}





BOOL BackSpringCheck(int & x, int & y, int & dir, BYTE map)
{
	BYTE attr;
	int tx = x;
	int ty = y;
	int tdir = dir / 2;

	tx = tx + RoadPathTable[dir];
	ty = ty + RoadPathTable[1 + dir];

	attr = MapC[map].GetAttr(tx, ty);

	if ((attr & 1) == 1 ||
		(attr & 4) == 4 ||
		(attr & 8) == 8 || 
		(attr & 16) == 16
		)
	{
		tdir += 4;

		if (tdir > 7)
		{
			tdir -= 8;
		}

		dir = tdir * 2;
		return FALSE;
	}

	x = tx;
	y = ty;

	return TRUE;
}

BOOL gObjBackSpring2(LPOBJ lpObj, LPOBJ lpTargetObj, int count)
{
	int tdir;

	if ( MAX_MAP_RANGE(lpObj->MapNumber) == FALSE )
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	// dump 140668380: CalcCharacter.ini [Custom] DisableKnockBack / DisableKnockBackPVE
	if ((lpObj->Type == OBJ_USER && g_ConfigRead.calc.DisableKnockBack == true) || (lpObj->Type == OBJ_MONSTER && g_ConfigRead.calc.DisableKnockBackPVE == true))
	{
		return FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Type == OBJ_USER)
		{
			if ((lpObj->Authority & 0x02) == 2)
			{
				return FALSE;
			}
		}
	}

	if ( lpObj->Class == 287 || lpObj->Class == 286 )
	{
		return FALSE;
	}

	if ( lpObj->Class >= 131 && lpObj->Class <= 134 )
	{
		return FALSE;
	}

	if ( lpObj->Class >= 523 && lpObj->Class <= 528 )
	{
		return FALSE;
	}

	if ( lpObj->Class >= 598 && lpObj->Class <= 602 )
	{
		return FALSE;
	}

	if (lpObj->Class >= 627 && lpObj->Class <= 631)
	{
		return FALSE;
	}

	if (lpObj->Class == 275 || lpObj->Class == 657 || lpObj->Class == 673)
	{
		return FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Class == 278)
		{
			return FALSE;
		}

		if (lpObj->Class == 277 ||//castle siege ??
			lpObj->Class == 283 ||
			lpObj->Class == 288 ||
			lpObj->Class == 278 ||
			lpObj->Class == 215 ||
			lpObj->Class == 216 ||
			lpObj->Class == 217 ||
			lpObj->Class == 218 ||
			lpObj->Class == 219)
		{
			return FALSE;
		}

		if (g_CastleSiege.GetCrownUserIndex() == lpObj->m_Index)
		{
			if (lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type == ITEMGET(13, 4))
			{
				return FALSE;
			}
		}

		if (g_Crywolf.GetCrywolfState() == 4 || g_Crywolf.GetCrywolfState() == 3)
		{
			if (lpObj->Type == OBJ_USER)
			{
				for (int i = 205; i <= 209; i++)//crywolf altar
				{
					int iAltarIndex = g_CrywolfNPC_Altar.GetAltarUserIndex(i);

					if (iAltarIndex != -1)
					{
						if (iAltarIndex == lpObj->m_Index)
						{
							return FALSE;
						}
					}
				}
			}
		}

		if (CRYWOLF_ALTAR_CLASS_RANGE(lpObj->Class) || CHECK_CLASS(204, lpObj->Class) != FALSE) //HermeX Fix
		{
			return FALSE;
		}
		if (lpObj->Class == 348)//balista
		{
			return FALSE;
		}
	}
	
	if(lpObj->Class == 275) //Season 2.5 add-on (Kundun Fix)
	{
		return FALSE;
	}

	if( lpObj->Class == 204 )
	{
		return FALSE;
	}

	//Season 4.0 add-on
	if(lpObj->Class == 459 ||
		lpObj->Class == 460 ||
		lpObj->Class == 461 ||
		lpObj->Class == 462)
	{
		return FALSE;
	}

	int EffectID = -1;

	for (int i = 0; i < MAX_BUFFEFFECT; i++) //season4 add-on
	{
		EffectID = lpObj->m_BuffEffectList[i].BuffIndex;

		if (EffectID == BUFFTYPE_STONE ||
			EffectID == BUFFTYPE_STUN ||
			EffectID == BUFFTYPE_RESTRICTION ||
			EffectID == BUFFTYPE_FREEZE_2 ||
			EffectID == BUFFTYPE_EARTH_BINDS)
		{
			return FALSE;
		}
	}

	tdir = GetPathPacketDirPos(lpObj->X - lpTargetObj->X, lpObj->Y - lpTargetObj->Y) * 2;

	int x = lpObj->X;
	int y = lpObj->Y;

	for ( int n=0;n<count;n++)
	{
		if ( n >= 2 )
		{
			if ( lpObj->Class == 4 || lpObj->Class == 3 || lpObj->Class == 1 )
			{
				BackSpringCheck(x, y, tdir, lpObj->MapNumber);
			}
		}
		else
		{
			BackSpringCheck(x, y, tdir, lpObj->MapNumber);
		}
	}

	PMSG_POSISTION_SET pMove;

	pMove.h.c = 0xC1;
	pMove.h.headcode = 0x11;
	pMove.h.size = sizeof(pMove);
	pMove.X = x;
	pMove.Y = y;

	lpObj->m_Rest = 0;
	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(x, y);
	lpObj->m_OldX = x;
	lpObj->m_OldY = y;
	GSProtocol.RecvPositionSetProc(&pMove, lpObj->m_Index);

	return TRUE;
}





// dump gObjLevelUp 1406687C0. S22 adds the experience HERE (14066884B; MasterLevelUp 140527C9D for the master level): the
// callers pass the gained experience and do not add it themselves. One level per call: the experience over NextExp is lost
// (only the ExpPotionMultipleLevelUp potions loop over several levels, dump 1406A3C00 / gObjExpPotionLevelUp 1406A3FE0).
// Returns true when no level up happened (the caller sends the 9C exp packet), false after a level up or at the max level.
bool gObjLevelUp(LPOBJ lpObj, UINT64 addexp, int iMonsterType, const char * szEventType)
{
	if(g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) == true)	// dump 1406687DE
	{
		return g_MasterLevelSkillTreeSystem.MasterLevelUp(lpObj, addexp, iMonsterType, szEventType);
	}

	lpObj->m_PlayerData->Experience += addexp;	// dump 14066884B

	g_Log.Add("[%s] Experience : Map[%s]-(%d,%d) [%s][%s](%d) Experience: %I64d + %I64d  MonsterClass : %d",
		szEventType, Lang.GetMap(0, lpObj->MapNumber),lpObj->X,lpObj->Y,lpObj->AccountID,lpObj->Name,lpObj->Level,lpObj->m_PlayerData->Experience - addexp,addexp,iMonsterType);

	if ( lpObj->Level >= g_ConfigRead.data.common.UserMaxLevel && lpObj->m_PlayerData->Experience >= gLevelExperience[lpObj->Level] )
	{
		lpObj->m_PlayerData->Experience = gLevelExperience[lpObj->Level];

		if (g_ConfigRead.data.common.MaxLevelReachedText == true)	// Common.ini MaxLevelReachedText (dump gObjLevelUp 140668901)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,45), lpObj->m_Index, 1);
		}

		return false;
	}

	gObjSetExpPetItem(lpObj->m_Index, addexp);
	if ( lpObj->m_PlayerData->Experience < lpObj->m_PlayerData->NextExp )
	{
		return true;
	}

	lpObj->m_PlayerData->Experience = lpObj->m_PlayerData->NextExp;
	lpObj->Level ++;
	g_LevelUpReward.CheckReward(lpObj);	// dump 14066896F: Plugins\LevelUpReward.xml (1403491A0)
	g_MuQuest.LevelUp(lpObj->m_Index);	// dump 140668977 StartLevelQuests (+ the level objective of 140668D2C)
	g_AnniversaryEvent.AddProgress(lpObj->m_Index, -1, ANNIVERSARY_OBJ_NONE, -1);	// dump 140668997
	g_AnniversaryEvent.AddProgress(lpObj->m_Index, -1, ANNIVERSARY_OBJ_LEVEL, -1);	// dump 1406689B7
	g_LevelUpCompensation.LevelUp(lpObj->m_Index);	// dump 140347D10
	g_SeasonPassMng.MissionProgress(lpObj->m_Index, SEASONPASS_MISSION_LEVEL_UP, 1);	// dump 1406689D7

	// dump 1406689DC: Common.ini [ResetCMD] BlockLevelUpPointAfterResetCount
	if ( g_ResetCommand.IsLevelUpPointBlocked(lpObj->m_PlayerData->m_iResets) == false )
	{
		lpObj->m_PlayerData->LevelUpPoint += g_ConfigRead.calc.LevelUpPoint[lpObj->Class];	// CalcCharacter.ini <class>LevelUpPoint

		if ( lpObj->m_PlayerData->PlusStatQuestClear != false )
		{	
			lpObj->m_PlayerData->LevelUpPoint += 1;
			g_Log.Add("[%s][%s] LevelUp PlusStatQuest Clear AddStat %d",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->LevelUpPoint);
		}
	}

	// dump 140668A53: CalcCharacter.ini [Custom] WCoinPerLevel / GPPerLevel (CoinMng, Lang 793) / RuudPerLevel (D0:F1)
	if (g_ConfigRead.calc.WCoinPerLevel > 0)
	{
		cManager.CoinAdd(lpObj->m_Index, 0, g_ConfigRead.calc.WCoinPerLevel, "gObjLevelUp", 793);
	}

	if (g_ConfigRead.calc.GPPerLevel > 0)
	{
		cManager.CoinAdd(lpObj->m_Index, 1, g_ConfigRead.calc.GPPerLevel, "gObjLevelUp", 793);
	}

	if (g_ConfigRead.calc.RuudPerLevel > 0)
	{
		lpObj->m_PlayerData->Ruud += g_ConfigRead.calc.RuudPerLevel;
		GSProtocol.GCSendRuud(lpObj->m_Index, lpObj->m_PlayerData->Ruud, g_ConfigRead.calc.RuudPerLevel, true);
	}

	// dump 140668B25: a character of the account reached the DailyReward.xml MinCharacterLevel
	if (lpObj->m_PlayerData->m_DailyReward.bLevelCheck == false &&
		lpObj->Level + lpObj->m_PlayerData->MasterLevel >= g_DailyRewards.GetMinCharacterLevel())
	{
		lpObj->m_PlayerData->m_DailyReward.bLevelCheck = true;
	}

	gObjAutoStatCommandDistribute(lpObj, false);	// dump gObjLevelUp 1406687C0 (1406A7250, /autostat)
	gObjAutoStatDistribute(lpObj, false);	// dump gObjLevelUp 1406687C0 (14009A880)
	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	g_CMuunSystem.CheckMuunItemConditionLevelUp(lpObj);
	lpObj->MaxLife += DCInfo.DefClass[ lpObj->Class ].LevelLife;
	lpObj->MaxMana += DCInfo.DefClass[ lpObj->Class ].LevelMana;
	lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
	lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
	
	gObjCalCharacter.CalcShieldPoint(lpObj);
	lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;
	GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);

	gObjNextExpCal(lpObj);	
	g_Log.Add("Level Up [%s][%s][%d]", lpObj->AccountID, lpObj->Name, lpObj->Level);

	if(lpObj->Class == CLASS_ELF)
	{
		if(lpObj->Level >= g_SkillAdditionInfo.GetInfinityArrowUseLevel() && lpObj->m_PlayerData->ChangeUP >= 1)
		{
			int iAddSkillPosition = gObjMagicAdd(lpObj,0x4D,0);

			if(iAddSkillPosition >= 0)
			{
				GSProtocol.GCMagicListOneSend(lpObj->m_Index,iAddSkillPosition,0x4D,g_SkillAdditionInfo.GetInfinityArrowUseLevel(),0,0);	// dump 140668CBA: level = InfinityArrowUseLevel
				g_Log.Add("[%s][%s] Add Infinity Arrow Skill (Character Level : %d)(ChangeUp: %d)",
					lpObj->AccountID,lpObj->Name,lpObj->Level,lpObj->m_PlayerData->ChangeUP);
			}
			else
			{
				g_Log.Add("[%s][%s] Fail - Add Infinity Arrow Skill (Character Level : %d)(ChangeUp: %d)",
					lpObj->AccountID,lpObj->Name,lpObj->Level,lpObj->m_PlayerData->ChangeUP);
			}
		}
	}

	gObjSetBP(lpObj->m_Index);
	GSProtocol.GCLevelUpMsgSend(lpObj->m_Index, 1);
	GSProtocol.GCKillPlayerExpSend(lpObj->m_Index, -1, 0, 0, 0, 0, 0, iMonsterType);	// dump 140668D70: 9C without experience
	GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 0xFF, 0, lpObj->BP);	// dump 140668D8F
	gObjCalcMaxLifePower(lpObj->m_Index);
	GCSendExpBonusInfo(lpObj->m_Index);	// dump 140668D9E: C2 FA:1A exp breakdown

	if (lpObj->m_PlayerData->ChangeUP >= 2)	// dump 140668DAA: C1 41:23 for a 3rd class character (ThirdChangeUP)
	{
		g_MasterLevelSkillTreeSystem.SendMLData(lpObj);
	}

	LuaPlugin_OnPlayerLevelUp(lpObj->m_Index);	// Plugins\LuaAPI (dump 1406687C0)

	// dump 140668ADE: ProcessReset(auto) / DoAutoReset run BEFORE the stats refresh above; the port runs them last so the
	// reset is not followed by the level up life / mana / packets of the old level
	if (g_ResetSystem.IsEnable() == true)	// dump 1406687C0: ProcessReset(auto) after the level up
	{
		if (lpObj->m_PlayerData->m_bAutoReset == true)
		{
			g_ResetSystem.Reset(lpObj->m_Index, true);
		}
	}

	else
	{
		g_ResetCommand.AutoReset(lpObj->m_Index);	// dump CGMMng::DoAutoReset, legacy [ResetCMD] / [AutoReset]
	}

	return false;
}

// EXP potions of CGUseItemRecv (GenericItemSettings.xml). Dump 1406A10D0 (normal) / 1406A1200 (master): one gObjLevelUp /
// MasterLevelUp with the potion experience (one level at most) and the 9C packet without a level up. With
// ExpPotionMultipleLevelUp the dump (1406A3C00 / 1406A3D80) spends the experience over several levels and applies them
// at once in gObjExpPotionLevelUp 1406A3FE0 / gObjMasterExpPotionLevelUp 1406A45F0; the port spends it level by level
// through gObjLevelUp / MasterLevelUp (the same points and refills, one level up packet set per level). Dump bugs fixed:
// the normal loop does not add the rest of the experience below the next level and runs past UserMaxLevel, the master
// loop subtracts the previous level gap instead of the current experience after the first level.
// bFullMasterLevel: Common.ini [Custom] IsMasterExpPotionLevelUp with 14,280 (dump 1406A125B / 1406A3DC9): one master level.
void gObjExpPotionUse(LPOBJ lpObj, UINT64 ui64Exp, bool bMaster, bool bFullMasterLevel)
{
	const char * szEventType = bMaster ? "Master EXP Potion" : "Normal EXP Potion";

	if (bFullMasterLevel == true)
	{
		lpObj->m_PlayerData->MasterExperience = lpObj->m_PlayerData->MasterNextExp;	// dump 1406A1295
		g_MasterLevelSkillTreeSystem.MasterLevelUp(lpObj, 0, -1, szEventType);
		return;
	}

	if (g_ConfigRead.data.item.ExpPotionMultipleLevelUp == false)
	{
		if (gObjLevelUp(lpObj, ui64Exp, -1, szEventType) == true)
		{
			GSProtocol.GCKillPlayerExpSend(lpObj->m_Index, -1, ui64Exp, 0, 0);	// dump 1406A11D2 / 1406A1384 (9C for both)
		}

		return;
	}

	UINT64 ui64Left = ui64Exp;

	while (ui64Left > 0)
	{
		if (g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) != bMaster)
		{
			break;
		}

		int iLevel = bMaster ? lpObj->m_PlayerData->MasterLevel : lpObj->Level;
		int iMaxLevel = bMaster ? (g_MasterLevelSkillTreeSystem.Is4thClassReady(lpObj) ? g_ConfigRead.data.common.MLUserMaxLevel : g_ConfigRead.data.common.MLMaxLevelFor3rdClass) :
			g_ConfigRead.data.common.UserMaxLevel;
		UINT64 ui64Cur = bMaster ? lpObj->m_PlayerData->MasterExperience : lpObj->m_PlayerData->Experience;
		UINT64 ui64Next = bMaster ? lpObj->m_PlayerData->MasterNextExp : lpObj->m_PlayerData->NextExp;
		UINT64 ui64Need = (ui64Next > ui64Cur) ? ui64Next - ui64Cur : 0;

		if (iLevel >= iMaxLevel || ui64Left < ui64Need)
		{
			if (gObjLevelUp(lpObj, ui64Left, -1, szEventType) == true)
			{
				GSProtocol.GCKillPlayerExpSend(lpObj->m_Index, -1, ui64Left, 0, 0);	// dump 1406A3D36 / 1406A3F40
			}

			break;
		}

		ui64Left -= ui64Need;
		gObjLevelUp(lpObj, ui64Need, -1, szEventType);

		if ((bMaster ? lpObj->m_PlayerData->MasterLevel : lpObj->Level) <= iLevel)	// no level up (or an auto reset)
		{
			break;
		}
	}
}






bool gObjIsClientPaused(int aIndex)
{
	return ObjectMaxRange(aIndex) == true && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_PlayerData != NULL &&
		gObj[aIndex].m_PlayerData->m_bClientPause == true;
}

#pragma pack (1)
struct PMSG_AUTOSTAT_POINT	// C1 FA:90, 15 bytes (dump 1406A7250, same layout as PMSG_LEVELUP_POINT)
{
	PBMSG_HEAD2 h;
	BYTE btStatType;	// 4
	WORD wStatValue;	// 5 - points added
	int iLevelUpPoint;	// 7
	BYTE btReserved[4];	// B
};
#pragma pack ()

// dump 1406A7250: Commands.ini AutoStatCMD (/autostat, Common.ini [AutoStatDistributionCMD]): % of the free points to each
// stat once they reach the minimum, up to the max stats of CalcCharacter.ini; command only for the Dark Lord
void gObjAutoStatCommandDistribute(LPOBJ lpObj, bool bNoCalc)
{
	if (g_ConfigRead.data.cmd.bAutoStatEnable == false || lpObj->m_PlayerData == NULL || lpObj->m_PlayerData->m_bAutoStatCmd == false)
	{
		return;
	}

	int iFreePoints = lpObj->m_PlayerData->LevelUpPoint;

	if (iFreePoints <= 0 || iFreePoints < lpObj->m_PlayerData->m_iAutoStatCmdMinPoints)
	{
		return;
	}

	WORD * lpStat[MAX_AUTOSTAT_STAT] = { &lpObj->m_PlayerData->Strength, &lpObj->m_PlayerData->Dexterity, &lpObj->m_PlayerData->Vitality,
		&lpObj->m_PlayerData->Energy, &lpObj->Leadership };
	int iMaxStat[MAX_AUTOSTAT_STAT] = { g_MaxStrength, g_MaxAgility, g_MaxVitality, g_MaxEnergy, g_MaxCommand };
	static const char * szFormat[MAX_AUTOSTAT_STAT] = { "Str: +%d%s, ", "Agi: +%d%s, ", "Vit: +%d%s, ", "Ene: +%d%s", ", Cmd: +%d%s" };
	char szLog[1024] = { 0 };
	char szBuffer[256];
	bool bNotified = false;

	for (int i = 0; i < MAX_AUTOSTAT_STAT; i++)
	{
		if (i == MAX_AUTOSTAT_STAT - 1 && lpObj->Class != CLASS_DARKLORD)
		{
			break;
		}

		int iPercent = lpObj->m_PlayerData->m_iAutoStatCmdPercent[i];

		if (iPercent <= 0)
		{
			continue;
		}

		int iPoints = iFreePoints * iPercent / 100;

		if (iPoints <= 0)
		{
			continue;
		}

		int iRoom = iMaxStat[i] - *lpStat[i];

		if (iRoom <= 0)
		{
			continue;
		}

		int iAdd = (iRoom < iPoints) ? iRoom : iPoints;

		if (bNotified == false)
		{
			int * lpPercent = lpObj->m_PlayerData->m_iAutoStatCmdPercent;

			MsgOutput(lpObj->m_Index, Lang.GetSectionText(0, LANG_SECTION_AUTOSTAT, 15));
			MsgOutput(lpObj->m_Index, Lang.GetSectionText(0, LANG_SECTION_AUTOSTAT, 8), lpPercent[0], lpPercent[1], lpPercent[2], lpPercent[3], lpPercent[4]);
			bNotified = true;
		}

		lpObj->m_PlayerData->LevelUpPoint -= iAdd;
		*lpStat[i] += iAdd;

		sprintf(szBuffer, szFormat[i], iAdd, (iAdd >= iPoints) ? "" : Lang.GetSectionText(0, LANG_SECTION_AUTOSTAT, 24));
		strncat(szLog, szBuffer, sizeof(szLog) - strlen(szLog) - 1);
		MsgOutput(lpObj->m_Index, Lang.GetSectionText(0, LANG_SECTION_AUTOSTAT, 17 + i), iAdd);

		PMSG_AUTOSTAT_POINT pMsg;

		memset(&pMsg, 0, sizeof(pMsg));
		PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x90, sizeof(pMsg));
		pMsg.btStatType = i;
		pMsg.wStatValue = iAdd;
		pMsg.iLevelUpPoint = lpObj->m_PlayerData->LevelUpPoint;
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pMsg, sizeof(pMsg));
	}

	if (bNoCalc == false)
	{
		gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	}

	if (szLog[0] != 0)
	{
		MsgOutput(lpObj->m_Index, Lang.GetSectionText(0, LANG_SECTION_AUTOSTAT, 16), iFreePoints, lpObj->m_PlayerData->LevelUpPoint);
		g_Log.Add("[AutoStat][%s][%s] AutoStat Processed, FreeLevelUp Point (before/after): %d/%d, %s",
			lpObj->AccountID, lpObj->Name, iFreePoints, lpObj->m_PlayerData->LevelUpPoint, szLog);
	}
}

// dump 14009A880: free points of the mobile client distributed by its AB settings (values or % of the free points over
// wFreePointsMin, optional targets, the max stats of CalcCharacter.ini), FA:90 for every changed stat
void gObjAutoStatDistribute(LPOBJ lpObj, bool bNoCalc)
{
	if (lpObj->m_iHandshakePlatform != 1 || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	AUTOSTAT_DATA & AutoStat = lpObj->m_PlayerData->m_AutoStat;

	if (AutoStat.bLoaded == false || AutoStat.btEnable == 0 || lpObj->m_PlayerData->LevelUpPoint <= AutoStat.wFreePointsMin)
	{
		return;
	}

	WORD * lpStat[MAX_AUTOSTAT_STAT] = { &lpObj->m_PlayerData->Strength, &lpObj->m_PlayerData->Dexterity, &lpObj->m_PlayerData->Vitality,
		&lpObj->m_PlayerData->Energy, &lpObj->Leadership };
	int iMaxStat[MAX_AUTOSTAT_STAT] = { g_MaxStrength, g_MaxAgility, g_MaxVitality, g_MaxEnergy, g_MaxCommand };
	int iPoints = lpObj->m_PlayerData->LevelUpPoint - AutoStat.wFreePointsMin;
	int iLeft = iPoints;
	bool bChanged = false;

	for (int i = 0; i < MAX_AUTOSTAT_STAT && iLeft > 0; i++)
	{
		if (i == 4 && lpObj->Class != CLASS_DARKLORD)
		{
			continue;
		}

		int iAdd = AutoStat.iValue[i];
		int iValue = *lpStat[i];

		if (iAdd == 0)
		{
			continue;
		}

		if ((AutoStat.btStopAtTarget != 0 && AutoStat.iTarget[i] != 0 && iValue >= AutoStat.iTarget[i]) || iMaxStat[i] - iValue <= 0)
		{
			continue;
		}

		if (AutoStat.btPercent != 0)
		{
			iAdd = iPoints * iAdd / 100;
		}

		if (iAdd <= 0)
		{
			continue;
		}

		if (AutoStat.btStopAtTarget != 0 && AutoStat.iTarget[i] != 0 && AutoStat.iTarget[i] - iValue < iAdd)
		{
			iAdd = AutoStat.iTarget[i] - iValue;
		}

		if (iMaxStat[i] - iValue < iAdd)
		{
			iAdd = iMaxStat[i] - iValue;
		}

		if (iLeft < iAdd)
		{
			iAdd = iLeft;
		}

		if (iAdd <= 0)
		{
			continue;
		}

		iLeft -= iAdd;
		lpObj->m_PlayerData->LevelUpPoint -= iAdd;
		*lpStat[i] += iAdd;
		GSProtocol.GCLevelUpPointSend(lpObj->m_Index, i);
		bChanged = true;
	}

	if (bChanged == true && bNoCalc == false)
	{
		gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	}
}

BOOL gObjLevelUpPointAdd(BYTE type, LPOBJ lpObj)	// type : [1:Strength][2:Agility][3:Vitality][4:Energy][5:Leadership]
{
	if ( lpObj->Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red, "error-L1: LevelUp point value error %s %s %s %d", lpObj->AccountID, lpObj->Name, __FILE__, __LINE__);
		return FALSE;
	}

	if ( lpObj->m_PlayerData->LevelUpPoint < 1 )
	{
		return FALSE;
	}

	switch ( type )
	{
		case 0:
			if(lpObj->m_PlayerData->Strength < g_MaxStrength)
			{
				lpObj->m_PlayerData->Strength++;
			}
			else
				return false;
			break;

		case 1:
			if(lpObj->m_PlayerData->Dexterity < g_MaxAgility)
			{
				lpObj->m_PlayerData->Dexterity++;
			}
			else
				return false;
			break;

		case 2:
			if(lpObj->m_PlayerData->Vitality < g_MaxVitality)
			{
				lpObj->m_PlayerData->Vitality++;

				lpObj->MaxLife += lpObj->VitalityToLife;
				gObjCalcMaxLifePower(lpObj->m_Index);
			}
			else
				return false;
			break;

		case 3:
			if(lpObj->m_PlayerData->Energy < g_MaxEnergy)
			{
				lpObj->m_PlayerData->Energy++;
				lpObj->MaxMana += lpObj->EnergyToMana;
			}
			else
				return false;
			break;

		case 4:
			if(lpObj->Leadership < g_MaxCommand)
			{
				lpObj->Leadership++;
			}
			else
				return false;
			break;
	}

	lpObj->m_PlayerData->LevelUpPoint--;
	gObjCalCharacter.CalcCharacter(lpObj->m_Index);

	return TRUE;
}

BOOL gObjGuildMasterCapacityTest(LPOBJ lpObj)
{
	if (lpObj->Level < g_ConfigRead.data.common.GuildCreateLevel)
	{
		return 0;
	}
	return 1;
}

void gObjNextExpCal(LPOBJ lpObj)
{
	if(lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->NextExp = gLevelExperience[lpObj->Level];
	}
}

int  retResistance(LPOBJ lpObj, int Resistance_Type)
{
	BYTE r = lpObj->m_Resistance[Resistance_Type];

	if( r == 0xFF)
	{
		return 1;
	}

	if ( r > 0 && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_SOUL_POTION) != NULL && (Resistance_Type == 2 || Resistance_Type == 0 ))
	{
		r += r * 50 / 100;
	}

	if ( r  == 0 )
	{
		return 0;
	}

	if (  (rand()%(r+1)) == 0 )
	{
		return 0;
	}

	return 1;
}




BOOL retCalcSkillResistance(LPOBJ lpTargetObj, BOOL isDouble)
{
	if ( isDouble != FALSE )
	{
		if ( (rand()%100) < 45 )
		{
			return TRUE;
		}
	}
	else
	{
		if ( (rand()%100) < 40 )
		{
			return TRUE;
		}
	}

	return FALSE;
}




// S22 (dump 1406692D0): may a debuff field touch lpObj (4th tree magic circles 1400953F0 / 140095920 / 140095E10, Weakness /
// Enervation 14069FD27, both before gObjAttackQ): no GM (hidden or not), no NPC of the market server Illusion Temple maps, no
// object in battle delay, no trap and none of the special classes below
BOOL gObjIsFieldSkillTarget(LPOBJ lpObj)
{
	if ( (lpObj->Authority & 2) != 0 )
	{
		return FALSE;
	}

	if ( (lpObj->Authority & 0x20) != 0 && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_INVISABLE) == TRUE )
	{
		return FALSE;
	}

	if ( lpObj->Class == 704 || lpObj->Class == 705 || lpObj->Class == 708 )
	{
		return FALSE;
	}

	if ( g_ConfigRead.server.GetServerType() == SERVER_MARKET )	// 14066932A
	{
		if ( lpObj->Type == OBJ_NPC && ((lpObj->MapNumber >= 45 && lpObj->MapNumber <= 49) || lpObj->MapNumber == 98 || lpObj->MapNumber == 99) )
		{
			return FALSE;
		}
	}
	else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE )	// 14066949F
	{
		if ( (lpObj->Class == 277 || lpObj->Class == 283) && g_CastleSiege.GetCastleState() != CASTLESIEGE_STATE_STARTSIEGE )
		{
			return FALSE;
		}

		if ( lpObj->Class == 221 || lpObj->Class == 222 || (lpObj->Class == 277 && lpObj->m_btCsGateOpen == 1) )
		{
			return FALSE;
		}
	}

	if ( (lpObj->Class >= 605 && lpObj->Class <= 607) || lpObj->m_iMonsterBattleDelay > 0 || lpObj->Class == 200 || (lpObj->Class >= 523 && lpObj->Class <= 528) )
	{
		return FALSE;
	}

	if ( lpObj->Type == OBJ_USER && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_INVISIBLE2) == TRUE )
	{
		return FALSE;
	}

	if ( (lpObj->Class >= 152 && lpObj->Class <= 158) || (lpObj->Class >= 204 && lpObj->Class <= 209) || (lpObj->Class >= 598 && lpObj->Class <= 603) ||
		(lpObj->Class >= 627 && lpObj->Class <= 631) || (lpObj->Class >= 658 && lpObj->Class <= 668) || lpObj->Class == 707 || lpObj->Class == 735 ||
		lpObj->Class == 747 || lpObj->Class == 890 || lpObj->Class == 918 || lpObj->Class == 962 || lpObj->m_btIsTrap == 1 || lpObj->Class == 349 )
	{
		return FALSE;
	}

	return TRUE;
}

BOOL gObjAttackQ(LPOBJ lpObj)
{
	if ( lpObj->Type == OBJ_MONSTER && lpObj->m_btIsTrap == 1 && lpObj->Class >= 851 && lpObj->Class <= 853 )	// magic circles: not in the dump
	{	// gObjAttackQ 1406690E0; kept as the circles are left out by m_btIsTrap where the dump checks it
		return FALSE;
	}

	if ( ATTRIBUTE_RANGE(lpObj->m_Attribute) )
	{
		return FALSE;
	}

	if ( lpObj->Class == 221 || lpObj->Class == 222 )
	{
		return FALSE;
	}

	if ( g_MineSystem.IsTwinkle(lpObj->Class) == TRUE )
	{
		return FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Class == 277 || lpObj->Class == 283)
		{
			if (g_CastleSiege.GetCastleState() != CASTLESIEGE_STATE_STARTSIEGE)
			{
				return FALSE;
			}
		}

		if (lpObj->Class == 221 || lpObj->Class == 222) //HermeX Decompilation
		{
			return FALSE;
		}

		if (lpObj->Class == 277)
		{
			if (lpObj->m_btCsGateOpen == 1)
			{
				return FALSE;
			}
		}
	}

	if ( BC_MAP_RANGE(lpObj->MapNumber) )
	{
		if ( lpObj->Type >= OBJ_MONSTER )
		{
			int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpObj->MapNumber);

			if ( lpObj->Class == 131 && g_BloodCastle.CheckMonsterKillSuccess(iBridgeIndex) == false)
			{
				return FALSE;
			}

			if ( (((lpObj->Class - 132) < 0)?FALSE:((lpObj->Class-132) > 2)?FALSE:TRUE) !=FALSE && g_BloodCastle.CheckBossKillSuccess(iBridgeIndex) == false )
			{
				return FALSE;
			}

		}
	}

	if ((lpObj->Class >= 100 && lpObj->Class <= 110) || lpObj->Class == 523 || lpObj->Class == 247 || lpObj->Class == 249)
	{
		return FALSE;
	}

	if (lpObj->Class == 689)
	{
		return FALSE;
	}
 
	if (lpObj->m_State != 2 && lpObj->m_bOffLevel == false)
	{
		return FALSE;
	}

	if (lpObj->Live == false)
	{
		return false;
	}

	if (lpObj->Teleport == 1)
	{
		return FALSE;
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == true)	// dump 1406690E0: the bots can not be attacked
	{
		return FALSE;
	}

	if (g_ConfigRead.antihack.EnableAttackBlockInSafeZone == TRUE)
	{
		BYTE btAttr = MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y);

		if ((btAttr & 1) == 1)
		{
			return FALSE;
		}
	}

	return TRUE;
}

// S22 IGC.GameServer_R_dump.exe sub_140669500: recalculate and send maximum
// life/shield before the revival, called by683D70 when the user reaches state8.
void gObjReady4Relife(LPOBJ lpObj)
{
	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->MaxLife + lpObj->AddLife, 0xFE, 0, lpObj->iMaxShield + lpObj->iAddShield);
}

// S22 (dump gObjLifeCheck): Common.ini BossKillRewardUserType, 0 last hit, 1 most damage
int gObjGetBossRewardUser(LPOBJ lpMonster, LPOBJ lpKiller)
{
	if (g_ConfigRead.data.common.BossKillRewardUserType == 1)
	{
		int iMaxHitUser = gObjMonsterTopHitDamageUser(lpMonster);

		if (iMaxHitUser != -1)
		{
			return iMaxHitUser;
		}
	}

	return lpKiller->m_Index;
}

void gObjPlayerKiller(LPOBJ lpObj, LPOBJ lpTargetObj, int MSBDamage)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	g_HuntPointSystem.BattleKill(lpTargetObj->m_Index, lpObj->m_Index);	// dump 1402CD4A0

	// dump 1406695E1: a player of another gens family (the raw family of the user data, 0 included)
	if (lpTargetObj->Type == OBJ_USER && lpObj->m_PlayerData->m_GensInfluence != lpTargetObj->m_PlayerData->m_GensInfluence)
	{
		if (g_ConfigRead.data.common.GensKillFirework == true)	// 1403E4960: C1 41:53 type 0 (fireworks) to the killer and the viewport
		{
			PMSG_SERVERCMD pFirework;
			PHeadSubSetB((LPBYTE)&pFirework, S2C_CHARACTER, S2C_CHARACTER_SERVER_CMD, sizeof(pFirework));
			pFirework.CmdType = 0;
			pFirework.X = (BYTE)lpObj->X;
			pFirework.Y = (BYTE)lpObj->Y;
			GSProtocol.MsgSendV2(lpObj, (LPBYTE)&pFirework, sizeof(pFirework));
			IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pFirework, sizeof(pFirework));
		}

		if (g_ConfigRead.data.common.GensKillNotice == true)	// Lang 718 with the map name; the dump builds it in the 6 languages
		{
			TNotice::AllSendServerMsgLang(718, Lang.GetMap(0, lpObj->MapNumber), lpObj->Name, lpTargetObj->Name);
		}
	}

	ReqSavePlayerKiller(lpObj->m_Index, lpTargetObj->m_Index);

	g_CoinStealSystem.CoinSteal(lpObj, lpTargetObj);	// Plugins\CoinStealSystem.xml (dump 14066968B, right after C1:FE:10 1403C7870)

	// dump 140669690: kill / death rankings of the ExDataServer, the killer gets a kill and the victim a death
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpTargetObj->MapNumber == MAP_INDEX_CASTLESIEGE &&
		g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
	{
		GDReqSaveKillRanking(lpObj->m_Index, 0x06, false);
		GDReqSaveKillRanking(lpTargetObj->m_Index, 0x06, true);
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_ARCA && g_ArcaBattle.GetState() == ARCA_STATE_PLAYING)
	{
		GDReqSaveKillRanking(lpObj->m_Index, 0x05, false);
		GDReqSaveKillRanking(lpTargetObj->m_Index, 0x05, true);
	}

	// dump 1406696F2: Common.ini [Custom] PVPExpSteal, between players of different gens families (GensSystem::GetGensInfluence);
	// the dump takes the whole amount from the victim even below 0, the port at most the experience it has
	if (g_ConfigRead.data.common.PVPExpSteal > 0 && lpTargetObj->Type == OBJ_USER &&
		g_GensSystem.GetGensInfluence(lpObj) != g_GensSystem.GetGensInfluence(lpTargetObj))
	{
		UINT64 ui64Steal = min((UINT64)g_ConfigRead.data.common.PVPExpSteal, lpTargetObj->m_PlayerData->Experience);
		lpObj->m_PlayerData->Experience += ui64Steal;
		GSProtocol.GCKillPlayerExpSend(lpObj->m_Index, lpTargetObj->m_Index, ui64Steal, 0, 0);
		lpTargetObj->m_PlayerData->Experience -= ui64Steal;
	}

	// dump 14066976E: Common.ini [Custom] IsKimgyeson, the killer takes [PVPMinReward, PVPMaxReward) Goblin Points from the victim
	// (at most what it has, Lang 705 to both) and the kill goes to the servers of the group (Lang 743, red); without a range the
	// dump leaves gObjPlayerKiller here. Otherwise the NoticeSystem.xml PvP notice
	if (g_ConfigRead.data.common.IsKimgyeson == 1)
	{
		int iRange = g_ConfigRead.data.common.PVPMaxReward - g_ConfigRead.data.common.PVPMinReward;

		if (iRange <= 0)
		{
			return;
		}

		int iReward = rand() % iRange + g_ConfigRead.data.common.PVPMinReward;

		if (cManager.CoinCheck(lpTargetObj->m_Index, 1, iReward, false) == false)
		{
			iReward = lpTargetObj->m_PlayerData->m_GoblinPoint;
		}

		cManager.CoinCharge(lpTargetObj->m_Index, 1, iReward, "gObjPlayerKiller", 0);
		MsgOutput(lpTargetObj->m_Index, Lang.GetText(lpTargetObj->m_iLangID,705), -iReward, Lang.GetText(lpTargetObj->m_iLangID,647));
		cManager.CoinAdd(lpObj->m_Index, 1, iReward, "gObjPlayerKiller", 0);
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,705), iReward, Lang.GetText(lpObj->m_iLangID,647));

		char szNotice[256];
		BYTE btRGB[3] = { 255, 0, 0 };
		sprintf(szNotice, Lang.GetText(Lang.GetDefaultLangID(),743), lpObj->Name, lpTargetObj->Name, Lang.GetMap(Lang.GetDefaultLangID(), lpObj->MapNumber));	// dump 140669550: the default language
		GDReqSystemMessageMultiCast(lpObj->m_Index, szNotice, btRGB);
	}
	else
	{
		g_NoticeSystem.SendPlayerKillNotice(lpObj, lpTargetObj);	// Plugins\\NoticeSystem.xml PvPNotice (dump gObjPlayerKiller)
	}

	if (g_StatsSystem.IsEnable() == true)	// Plugins\StatsSystem.xml player kills (dump 140669A2F)
	{
		g_StatsSystem.AddCount(lpObj->m_Index, STATS_SECTION_PLAYER_KILL, 0);
	}

	// dump 140669A48: every player kill delays the next /pkclear by PKDelayPKClearAfterPKSec (kept by the DataServer, C3:30)
	if (g_ConfigRead.data.cmd.iPKDelayPKClearAfterPKSec > 0)
	{
		__int64 i64Now = time(NULL);

		if (i64Now > lpObj->m_PlayerData->m_i64PkClearEpoch ||
			lpObj->m_PlayerData->m_i64PkClearEpoch - i64Now < g_ConfigRead.data.cmd.iPKDelayPKClearAfterPKSec)
		{
			lpObj->m_PlayerData->m_i64PkClearEpoch = i64Now + g_ConfigRead.data.cmd.iPKDelayPKClearAfterPKSec;
		}
	}

	if (lpObj->m_PlayerData->RegisterdLMS == 1 && lpTargetObj->m_PlayerData->RegisterdLMS == 1 &&	// dump 140669550: both registered (PD+264)
		g_LastManStanding.IsInRoomArea(lpObj->m_Index) == true && g_LastManStanding.IsInRoomArea(lpTargetObj->m_Index) == true &&
		g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)	// dump gObjPlayerKiller: no PK in the Last Man Standing
	{
		return;
	}

	if (g_IceWindValley.IsBattleEnemy(lpObj, lpTargetObj) == true)	// dump gObjPlayerKiller: no PK in the Ice Wind battle
	{
		return;
	}

	if (gObjGetRelationShip(lpObj, lpTargetObj) == 2)
	{
		if (lpObj->m_PlayerData->lpGuild != NULL && lpTargetObj->m_PlayerData->lpGuild != NULL)
		{
			g_Log.Add("[U.System][Rival][Player Kill] ( Killer [%s][%s] / %s / U:%d / R:%d ) vs ( Victim [%s][%s] / %s / U:%d / R:%d )",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->lpGuild->Name, lpObj->m_PlayerData->lpGuild->iGuildUnion, lpObj->m_PlayerData->lpGuild->iGuildRival,
				lpTargetObj->AccountID, lpTargetObj->Name, lpTargetObj->m_PlayerData->lpGuild->Name, lpTargetObj->m_PlayerData->lpGuild->iGuildUnion, lpTargetObj->m_PlayerData->lpGuild->iGuildRival);
		}
		else
		{
			g_Log.Add("[U.System][Rival][Player Kill][ERROR : Can't find GuildInfo] (  [%s][%s] ) vs ( [%s][%s] )",
				lpObj->AccountID, lpObj->Name, lpTargetObj->AccountID, lpTargetObj->Name);
		}
		return;
	}

	if (g_DoppelGanger.IsTeamBattle(lpObj, lpTargetObj) == true)	// DoppelGanger team battle (dump 699035)
	{
		return;
	}

	if (CC_MAP_RANGE(lpTargetObj->MapNumber))
	{
		if (g_ChaosCastle.GetCurrentState(g_ChaosCastle.GetChaosCastleIndex(lpTargetObj->MapNumber)) == 2)
		{
			return;
		}
	}

	if (lpTargetObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		if (g_ChaosCastleFinal.GetCurrentState() == 2)
		{
			return;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL || lpTargetObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
	{
		return;
	}

	// dump 140669CB4: nor in the Tormented Square battle maps (103..106) of either player, nor with the killer in the Boss Battle (139)
	if ((lpObj->MapNumber >= MAP_INDEX_TORMENTED_SQUARE_BATTLE1 && lpObj->MapNumber <= MAP_INDEX_TORMENTED_SQUARE_BATTLE4) ||
		(lpTargetObj->MapNumber >= MAP_INDEX_TORMENTED_SQUARE_BATTLE1 && lpTargetObj->MapNumber <= MAP_INDEX_TORMENTED_SQUARE_BATTLE4) ||
		lpObj->MapNumber == MAP_INDEX_BOSS_BATTLE)
	{
		return;
	}

	// dump 140669CE6: on the castle server a killer of the siege (m_btCsJoinSide) in the siege map, a castle owner union member with
	// Y > 113 elsewhere (CheckCastleOwnerUnionMember 140327810), and any victim with PK level 6 or more do not raise the PK
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpTargetObj->MapNumber == MAP_INDEX_CASTLESIEGE)
		{
			if (lpObj->m_btCsJoinSide != 0)
			{
				return;
			}
		}
		else if (lpObj->Y > 113 && g_CastleSiege.CheckCastleOwnerUnionMember(lpObj->m_Index, true) == TRUE)
		{
			return;
		}

		if (lpTargetObj->m_PK_Level >= 6)
		{
			return;
		}
	}

	if((lpObj->Authority & 16) || (lpTargetObj->Authority & 16))
	{
		return;
	}

	if ( (IT_MAP_RANGE(lpObj->MapNumber) || ITL_MAP_RANGE(lpObj->MapNumber)) || (IT_MAP_RANGE(lpTargetObj->MapNumber) || ITL_MAP_RANGE(lpTargetObj->MapNumber)) )
	{
		return;
	}

	if ( g_GensSystem.IsMapBattleZone(lpObj->MapNumber) && g_GensSystem.IsMapBattleZone(lpTargetObj->MapNumber) )
	{
		return;
	}

	if (g_ArcaBattle.IsArcaBattleServer() == TRUE)
	{
		return;
	}

	if (g_MapAttr.CheckPkInc(lpObj->MapNumber) == FALSE)
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,412));
		return;
	}

	if (g_ConfigRead.pk.IsPKFreeArea(lpObj->MapNumber, lpObj->X, lpObj->Y) == true)	// PlayerKillSystem.xml PKFreeArea of the killer (dump 140669E7D)
	{
		return;
	}

	g_GensSystem.SendPKPenaltyDebuff(lpObj);

	for ( int n=0;n<MAX_SELF_DEFENSE;n++)
	{
		if ( lpTargetObj->SelfDefense[n] >= 0 )
		{
			if ( lpTargetObj->SelfDefense[n] == lpObj->m_Index )
			{
				return;
			}
		}
	}

	if(lpTargetObj->m_PK_Level >= 5)
	{
		return;
	}

	int iOriginPkLevel = lpObj->m_PK_Level;
	int iOriginPkCount = lpObj->m_PK_Count;

	if(MSBDamage == 4) //season3 add-on
	{
		return;
	}

	if(g_ConfigRead.pk.bPkLevelIncreaseOff == true)
	{
		return;
	}

	BYTE btDefaultPartyPkLevel = 3; //Season 2.5 add-on
	
	if(lpTargetObj->PartyNumber >= 0) //Season 2.5 add-on
	{
		if( gParty.GetPKPartyPenalty(lpTargetObj->PartyNumber) >= 5 )
		{
			btDefaultPartyPkLevel = gParty.GetPKPartyPenalty(lpTargetObj->PartyNumber);
		}
		else
		{
			btDefaultPartyPkLevel = lpTargetObj->m_PK_Level;
		}
	}
	else
	{
		btDefaultPartyPkLevel = lpTargetObj->m_PK_Level;
	}

	if ( lpObj->m_PK_Level == 3 )
	{
		if( ((char)btDefaultPartyPkLevel) == 3 ) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else if(((char)btDefaultPartyPkLevel) < 3) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else if(((char)btDefaultPartyPkLevel) == 4) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else
		{
			if(((char)btDefaultPartyPkLevel) >= 6 && lpTargetObj->Level > 20) //Season 2.5 changed
			{
				lpObj->m_PK_Count--;

				if(lpObj->m_PK_Count < -3)
				{
					lpObj->m_PK_Count = (BYTE)-3;
					return;
				}
			}
			else
			{
				return;
			}
		}
	}
	else if( lpObj->m_PK_Level > 3)
	{
		if(((char)btDefaultPartyPkLevel) <= 4) //Season 2.5 changed
		{
			lpObj->m_PK_Count++;
		//	if(lpObj->m_PK_Count > 100)
		//	{
			//	lpObj->m_PK_Count = 100;
		//	}
		}
		else
		{
			return;
		}
	}
	else if( lpObj->m_PK_Level < 3)
	{
		if(((char)btDefaultPartyPkLevel) == 3) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else if(((char)btDefaultPartyPkLevel) < 3) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else if(((char)btDefaultPartyPkLevel) == 4) //Season 2.5 changed
		{
			lpObj->m_PK_Count = 1;
		}
		else
		{
			if(((char)btDefaultPartyPkLevel) >= 6 && lpTargetObj->Level > 20) //Season 2.5 changed
			{
				lpObj->m_PK_Count--;

				if(lpObj->m_PK_Count < -3)
				{
					lpObj->m_PK_Count = -3;
				}
			}
			else
			{
				return;
			}
		}
	}

	if(lpObj->m_PK_Count == 0)
	{
		lpObj->m_PK_Level = 3;
		lpObj->m_PK_Time = 0;
	}
	else if(lpObj->m_PK_Count == 1)
	{
		lpObj->m_PK_Level = 4;
		lpObj->m_PK_Time = 0;
	}
	else if(lpObj->m_PK_Count == 2)
	{
		lpObj->m_PK_Level = 5;
		lpObj->m_PK_Time = 0;

		if(lpObj->PartyNumber >= 0) //Season 2.5 add-on
		{
			gParty.UpdatePKUserInfo(lpObj->PartyNumber,lpObj->m_Index,lpObj->DBNumber,lpObj->m_PK_Level);
			gParty.UpdatePKPartyPanalty(lpObj->PartyNumber);
		}
	}
	else if(lpObj->m_PK_Count >= 3)
	{
		lpObj->m_PK_Level = 6;
		lpObj->m_PK_Time = 0;

		if(lpObj->PartyNumber >= 0) //Season 2.5 add-on
		{
			gParty.UpdatePKUserInfo(lpObj->PartyNumber,lpObj->m_Index,lpObj->DBNumber,lpObj->m_PK_Level);
			gParty.UpdatePKPartyPanalty(lpObj->PartyNumber);
		}
	}
	else if(lpObj->m_PK_Count <= -3)
	{
		lpObj->m_PK_Level = 1;
		lpObj->m_PK_Time = 0;
	}
	
	GSProtocol.GCPkLevelSend(lpObj->m_Index, lpObj->m_PK_Level);

	if ( lpObj->m_PK_Level == 4 )
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,46), lpObj->m_Index, 1);
	}

	// dump 14066A0A9: with the PK penalty on, a murderer (PK level > 3) leaves the guild matching and, unless PlayerKillSystem.xml
	// LiftPKPartyRestriction, its matching party through CGPartyDelUser (nType 1, btDelType 2), which also answers the matching
	if (g_ConfigRead.pk.bPkPenaltyDisable == false)
	{
		if (lpObj->m_PlayerData->m_bUseGuildMatching == true && lpObj->m_PK_Level > 3)
		{
			if (lpObj->m_PlayerData->GuildNumber > 0)
			{
				GDReqDelMatchingList(lpObj->m_Index, lpObj->m_PlayerData->GuildNumber);
			}
			else
			{
				GDReqCancelJoinGuildMatching(lpObj->m_Index, lpObj->Name, 0);
			}
		}

		if (g_ConfigRead.pk.bLiftPKPartyRestriction == false && lpObj->m_PlayerData->m_bUsePartyMatching == true && lpObj->m_PK_Level > 3)
		{
			int iPartyIndex = gParty.GetIndex(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber);

			if (iPartyIndex >= 0)
			{
				PMSG_PARTYDELUSER pMsg{};

				pMsg.Number = iPartyIndex;
				memcpy(pMsg.szTargetName, lpObj->Name, MAX_ACCOUNT_LEN + 1);

				GSProtocol.CGPartyDelUser(&pMsg, lpObj->m_Index, 1, 2);
			}
		}
	}

	g_Log.Add("[%s][%s] PK Info Set (Killed Player) Origin(PkLevel:%d, PkCount:%d) Changed(PkLevel:%d, PkCount:%d)",
		lpObj->AccountID, lpObj->Name, iOriginPkLevel, iOriginPkCount, lpObj->m_PK_Level, lpObj->m_PK_Count);
	

}

void gObjUserDie(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	int count = 76;
	int itemdrop = 0;
	int number = 0;
	int dropresult = 0;

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	gObjSetKillCount(lpObj->m_Index,0);

	gObjRemoveBuffEffect(lpObj, CLEAR_TYPE_NON_PCS_ITEM_EFFECT);

	// dump 14066A262: the MuHelper stop request (CGReqMuBotUse 140530C60 with status 1)
	PMSG_MUBOT_SWITCH pMuBot;
	memset(&pMuBot, 0, sizeof(pMuBot));
	pMuBot.Status = 1;
	GSProtocol.CGReqMuBotUse(lpObj->m_Index, &pMuBot);

	if(gObjTargetGuildWarCheck(lpObj,lpTargetObj) == 1)
	{
		return;
	}

	// dump 14066A27B..14066A29C: an open in-game shop (interface 19) gets the close request of CGCashShopOpen
	if (lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 19)
	{
		PMSG_REQ_INGAMESHOPOPEN pShop;
		memset(&pShop, 0, sizeof(pShop));
		pShop.btShopOpenType = 1;
		g_CashShop.CGCashShopOpen(lpObj, &pShop);
	}

	g_OffLevel.PlayerDie(lpObj);

	if(DS_MAP_RANGE(lpObj->MapNumber))
	{
		if(lpTargetObj->Type == OBJ_MONSTER)
		{

			LPMONSTER_ATTRIBUTE mAttr = gMAttr.GetAttr(lpTargetObj->Class);

			if(mAttr != 0)
			{
				g_Log.Add("[DevilSquare] Dead In DevilSquare [%s][%s][%s]",lpObj->AccountID,lpObj->Name,mAttr->m_Name);
			}
		}

		return;
	}

	if(lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
	{
		g_DevilSquareFinal.DSFUserDie(lpObj);
	}

	if (DSN_MAP_RANGE(lpObj->MapNumber))	// dump gObjUserDie
	{
		g_DevilSquareNormal.DSNUserDie(lpObj);
	}
	
	if(lpObj->MapNumber >= MAP_INDEX_BLOODCASTLE1 && lpObj->MapNumber <= MAP_INDEX_BLOODCASTLE7)	// dump 14066A36A: maps 11..17
	{
		g_BloodCastle.SetUserState(lpObj->m_Index,1);

		int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpObj->MapNumber);

		if(g_BloodCastle.GetCurrentState(iBridgeIndex+1) == BC_STATE_PLAYING)
		{
			g_Log.Add("[Blood Castle] (%d) Try to drop Ultimate Weapon [%s][%s]",iBridgeIndex+1,lpObj->AccountID,lpObj->Name);
			g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
		}
		else
		{
			g_Log.Add("[Blood Castle] (%d) Try to delete Ultimate Weapon [%s][%s]",iBridgeIndex+1,lpObj->AccountID,lpObj->Name);
			g_BloodCastle.SearchUserDeleteQuestItem(lpObj->m_Index);
		}

		if(lpTargetObj->Type == OBJ_MONSTER)
		{
			LPMONSTER_ATTRIBUTE mAttr = gMAttr.GetAttr(lpTargetObj->Class);

			if(mAttr != 0)
			{
				g_Log.Add("[Blood Castle] (%d) Dead In Blood Castle, Killed by Monster [%s][%s][%s]",iBridgeIndex+1,lpObj->AccountID,lpObj->Name,mAttr->m_Name);
				g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
			}
		}
		else if(lpTargetObj->Type == OBJ_USER)
		{
			g_Log.Add("[Blood Castle] (%d) Dead In Blood Castle, Killed by Other User [%s][%s][%s]",iBridgeIndex+1,lpObj->AccountID,lpObj->Name,lpTargetObj->Name);
			g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
		}
		return;
	}
	
	// dump 14066A464..14066A4C0: both users registered (PlayerData +0x108) and in the room: only the LMS death (1404FB680)
	if (lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER && lpObj->m_PlayerData->RegisterdLMS == 1 && lpTargetObj->m_PlayerData->RegisterdLMS == 1 &&
		g_LastManStanding.IsInRoomArea(lpObj->m_Index) == true && g_LastManStanding.IsInRoomArea(lpTargetObj->m_Index) == true)
	{
		g_LastManStanding.UserDie(lpObj->m_Index, lpTargetObj->m_Index);
		return;
	}

	if (g_AcheronGuardianEvent.IsPlayStart() == true)
	{
		return;
	}

	if(g_ArcaBattle.IsArcaBattleServer() == TRUE && g_ArcaBattle.GetState() == 7) 
	{
		g_ArcaBattle.AddContributePoint(lpTargetObj, lpObj);
		g_ArcaBattle.AddKillPoint(lpTargetObj, lpObj);
		return;
	}

	if (lpObj->MapNumber == MAP_INDEX_BOSS_BATTLE)	// dump 14066A514: no penalty on the boss battle map
	{
		return;
	}

	if (lpObj->MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && lpObj->MapNumber <= MAP_INDEX_ILLUSIONTEMPLE1 + 4)	// dump 14066A51D: maps 45..49
	{
		g_IT_Event.IllusionTempleUserDie(lpObj);
	}

	if(ITL_MAP_RANGE(lpObj->MapNumber))	// dump 14066A564
	{
		g_IllusionTempleLeagueEvent.IllusionTempleLeagueUserDie(lpObj);
	}

	else if(CC_MAP_RANGE(lpObj->MapNumber))
	{
		return;
	}

	else if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
		{
			if (g_CastleSiege.CastleSiegeResetAccumulationAfterKill == TRUE)
			{
				lpObj->m_iAccumulatedCrownAccessTime = 0;

				if (g_CastleSiege.GetCrownUserIndex() == lpObj->m_Index)	// dump 14066A5A0
				{
					g_CastleSiege.ResetCrownAccessTickCount();	// dump 14066A5AF (140328720)
				}
			}

			if (g_StatsSystem.IsEnable() == true)	// Plugins\StatsSystem.xml deaths in the siege (dump 14066A5B4)
			{
				g_StatsSystem.AddCount(lpObj->m_Index, STATS_SECTION_SIEGE_DEATH, 0);
			}

			return;
		}
	}

	if((lpObj->Authority & 0x10) || (lpTargetObj->Authority & 0x10))
	{
		return;
	}

	if(lpTargetObj->Type == OBJ_MONSTER)
	{
		GSProtocol.ChatTargetSend(lpTargetObj, Lang.GetText(lpObj->m_iLangID,335), lpObj->m_Index);
		g_Log.Add("[%s][%s] Killed [%s][%s] Pos:(%d,%d,%d)","Monster", lpTargetObj->Name, lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
	}
	else
	{
		g_Log.Add("[%s][%s] (PkLevel = %d) Killed [%s][%s] (PkLevel = %d) Pos:(%d,%d,%d)",lpTargetObj->AccountID,lpTargetObj->Name,lpTargetObj->m_PK_Level,lpObj->AccountID,lpObj->Name,lpObj->m_PK_Level,lpObj->MapNumber,lpObj->X,lpObj->Y);
		g_Log.Add("Killed by User State Victim:[%s][%s], Murderer:[%s][%s], Dead State (Duel:%d, GuildWar:%d, SeldDefense:%d, GensWar:%d)",lpObj->AccountID,lpObj->Name,lpTargetObj->AccountID,lpTargetObj->Name,!!IsOnDuel(lpTargetObj->m_Index,lpObj->m_Index),!!gObjTargetGuildWarCheck(lpObj,lpTargetObj),!!gObjIsSelfDefense(lpTargetObj,lpObj->m_Index), g_GensSystem.IsMapBattleZone(lpObj->MapNumber));
	}

	g_GensSystem.CalcContributePoint(lpTargetObj, lpObj);

	if (IsInstanceSystemServer() == TRUE && (IsLabyrinthInstanceMap(lpObj->MapNumber) == true || Is4thQuestInstanceMap(lpObj->MapNumber) == true))	// dump 14066A789: no item / exp / zen penalty
	{
		return;
	}

	lpObj->DieMapNumber = lpObj->MapNumber;
	lpObj->DieX = lpObj->X;
	lpObj->DieY = lpObj->Y;

	int iItemDropRate = g_ConfigRead.pk.GetItemDropRate(lpObj->m_PK_Level, (lpTargetObj->Type == 1 && lpObj->Type == 1));

	if (rand()%100 < iItemDropRate)
	{
		itemdrop = TRUE;
	}

	if(gObjCanItemTouch(lpObj, 0)==0)
	{
		itemdrop = FALSE;
	}

	if(lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER)
	{
		if(IsOnDuel(lpObj->m_Index,lpTargetObj->m_Index))
		{
			itemdrop = FALSE;
		}
	}

	if(gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_PROTECTITEM) != 0)
	{
		itemdrop = FALSE;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (g_Crywolf.GetCrywolfState() == 4)
		{
			if (CRYWOLF_MAP_RANGE(lpObj->MapNumber))
			{
				itemdrop = FALSE;
			}
		}
	}

	if ( lpTargetObj->Type == OBJ_USER )
	{
		if ( g_GensSystem.IsMapBattleZone(lpTargetObj->MapNumber) && 
			g_GensSystem.IsMapBattleZone(lpObj->MapNumber) )
		{
			return;
		}

		else
		{
			g_GensSystem.PkPenaltyDropInvenItem(lpObj);
		}
	}

	// dump 14066A909: PlayerKillSystem.xml <PKCustomItemDrop> on a MapAttribute.xml PKCustomItemDropEnable map, DropFromSlotsRate % of
	// the death drops come from the <Slot> list (instead of the equipment of PK 4+)
	bool bPKCustomDrop = false;

	if (g_ConfigRead.pk.bPKCustomItemDrop == true && g_MapAttr.IsPKCustomItemDrop(lpObj->MapNumber) == true)
	{
		bPKCustomDrop = rand() % 100 < g_ConfigRead.pk.sPKCustomDropFromSlotsRate;
	}

	if (itemdrop == TRUE && bPKCustomDrop == true)
	{
		dropresult = gObjPKCustomItemDrop(lpObj);
	}
	else if(itemdrop == TRUE)
	{
		if(lpObj->m_PK_Level >= 4)
		{
			count = 24;

			while(count-- != 0)
			{
				number = rand()%12;

				if(lpObj->pInventory[number].IsItem()==1 && lpObj->pInventory[number].m_Level < g_ConfigRead.pk.iPkMaxLevelItemDrop)
				{
					// dump 14066A9E4: ItemKindB 71 does not drop
					if(g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(&lpObj->pInventory[number])==0 && IsCashItem(lpObj->pInventory[number].m_Type)==0 &&
						GetItemKindB(lpObj->pInventory[number].m_Type) != ITEM_KIND_B_LUCKY_BOX)
					{
						PMSG_ITEMTHROW lpMsg;
						lpMsg.Ipos = number;
						lpMsg.px = lpObj->X;
						lpMsg.py = lpObj->Y;
						if(GSProtocol.CGItemDropRequest(&lpMsg,lpObj->m_Index,1)==1)
						{
							dropresult = 1;
							break;
						}
					}
				}
			}
		}

	}

	if (itemdrop == TRUE && dropresult == 0)
	{
		{
			count = INVENTORY_MAP_SIZE;

			while(count-- != 0)
			{
				number = rand()%INVENTORY_MAP_SIZE + 12;

				if(lpObj->pInventory[number].IsItem()==1 && lpObj->pInventory[number].m_Level <= g_ConfigRead.pk.iPkMaxLevelItemDrop)
				{
					if(g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(&lpObj->pInventory[number])==0 && IsCashItem(lpObj->pInventory[number].m_Type)==0)
					{
						if(lpObj->pInventory[number].m_Type == ITEMGET(13,20) && (lpObj->pInventory[number].m_Level >= 1 && lpObj->pInventory[number].m_Level <= 2 ))
						{
							continue;
						}

						// dump 14066AC73..14066ACB8: pentagrams by kind, errtels, mithril, core wings and ItemKindB 71 do not drop
						int iDropType = lpObj->pInventory[number].m_Type;

						if (g_PentagramSystem.IsKindPentagram(iDropType) == true || g_PentagramSystem.IsErrtel(iDropType) == true ||
							g_PentagramSystem.IsMithril(iDropType) == true || g_WingCoreSystem.IsCoreWing(iDropType) == true ||
							GetItemKindB(iDropType) == ITEM_KIND_B_LUCKY_BOX)
						{
							continue;
						}

						// dump 14066ACCF..14066AD35: the HarmonyOptionRenewal options of the dropped item are removed. The dump clears
						// them before CGItemDropRequest and keeps them cleared when the drop fails (the item stays without its
						// options); they are restored here when the item is not dropped
						BYTE btHarmonyOption[3];
						WORD wHarmonyValue[3];
						bool bHarmonyCleared = g_HarmonyOptionRenewal.HasOptions(&lpObj->pInventory[number]);

						for (int k = 0; k < 3; k++)
						{
							btHarmonyOption[k] = lpObj->pInventory[number].m_btHarmonyOption[k];
							wHarmonyValue[k] = lpObj->pInventory[number].m_wHarmonyValue[k];

							if (bHarmonyCleared == true)
							{
								lpObj->pInventory[number].m_btHarmonyOption[k] = 0xFF;
								lpObj->pInventory[number].m_wHarmonyValue[k] = 0xFFFF;
							}
						}

						PMSG_ITEMTHROW lpMsg;
						lpMsg.Ipos = number;
						lpMsg.px = lpObj->X;
						lpMsg.py = lpObj->Y;

						if(GSProtocol.CGItemDropRequest(&lpMsg,lpObj->m_Index,1)==1)
						{
							dropresult = 1;
							g_Log.Add("[%s][%s] User Die Item Drop, ItemName:%s",lpObj->AccountID,lpObj->Name,lpObj->pInventory[number].GetName());
							break;
						}

						if (bHarmonyCleared == true && lpObj->pInventory[number].IsItem() == TRUE)
						{
							for (int k = 0; k < 3; k++)
							{
								lpObj->pInventory[number].m_btHarmonyOption[k] = btHarmonyOption[k];
								lpObj->pInventory[number].m_wHarmonyValue[k] = wHarmonyValue[k];
							}
						}
					}
				}
			}
		}
	}

	// dump 14066ADC9..14066ADEC: only a duel death skips the experience / money loss (any other PvP death has it)
	if(lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER && IsOnDuel(lpObj->m_Index, lpTargetObj->m_Index))
	{
		g_NewPVP.SetScore(*lpTargetObj);
		return;
	}

	UINT64 minexp = gLevelExperience[lpObj->Level - 1];
	UINT64 maxexp = gLevelExperience[lpObj->Level];

	if(g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) == TRUE)
	{
		// dump 14066AE19: the master experience is kept per level (0 .. table[ML+1] - table[ML])
		minexp = 0;
		maxexp = g_MasterLevelSkillTreeSystem.gObjNextMLExpCal(lpObj);
	}

	boost::multiprecision::int128_t subexp = 0;
	boost::multiprecision::int128_t decexp = 0;
	DWORD decexprate = 0;

	BYTE btDefaultPartyPkLevel = 3; //Season 2.5 add-on

	if(lpObj->PartyNumber >= 0) //Season 2.5 add-on
	{
		if( (gParty.GetPKPartyPenalty(lpObj->PartyNumber)) >= 5 )
		{
			btDefaultPartyPkLevel = gParty.GetPKPartyPenalty(lpObj->PartyNumber);
		}
		else
		{
			btDefaultPartyPkLevel = lpObj->m_PK_Level;
		}
	}
	else
	{
		btDefaultPartyPkLevel = lpObj->m_PK_Level;
	}

	if (lpObj->Level > 10)
	{
		decexprate = g_ConfigRead.pk.GetExpDecreaseRate(btDefaultPartyPkLevel, lpObj->Level+lpObj->m_PlayerData->MasterLevel);
	}

	decexp = 0;

	if(decexprate > 0)
	{
		decexp = ((maxexp - minexp)*decexprate)/1000;
	}	

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (g_Crywolf.GetCrywolfState() == 4)
		{
			if (lpObj->MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE)
			{
				decexp = 0;
			}
		}
	}

	// dump 14066AF56..14066AFDC: the experience less decexp, at least the level minimum; with the guardian charm it is kept
	UINT64 * lpExp = g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) != FALSE ? &lpObj->m_PlayerData->MasterExperience : &lpObj->m_PlayerData->Experience;
	UINT64 ui64Lost = 0;

	subexp = *lpExp;

	if(gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_GUARDIAN) == 0)
	{
		subexp = *lpExp - decexp;

		if(subexp < minexp)
		{
			subexp = minexp;
		}

		// original defect: the dump records min(experience, decexp) for the recovery potion even when the experience stops at the
		// level minimum (the potion would give back more than was lost); the port records what was lost
		ui64Lost = (*lpExp > subexp.convert_to<UINT64>()) ? *lpExp - subexp.convert_to<UINT64>() : 0;
	}

	g_Log.Add("[%s][%s] Death reduces Experience [Total Exp]:%I64d [SUBEXP] %I64d [DECEXP] %I64d [MINEXP] %I64d [MAXEXP] %I64d", lpObj->AccountID, lpObj->Name,
		lpObj->m_PlayerData->Experience, subexp.convert_to<UINT64>(), decexp.convert_to<INT64>(), minexp, maxexp);	// dump 14066B016

	// dump 14066B034..14066B13A: Gens zen drop and the zen loss of the PK level (above level 10, logged only when there is a loss)
	if(lpObj->m_PlayerData->Money > 0 && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_GUARDIAN) == 0)
	{
		if (g_GensSystem.IsGensMuBlueMode() == true)
		{
			g_GensSystem.PkPenaltyDropZen(lpObj);	// dump 14066B05E
		}

		if (lpObj->Level > 10)
		{
			int iMoneyLevel = g_ConfigRead.pk.GetZenLossRate(lpObj->m_PK_Level, (lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER));

			if (iMoneyLevel > 0)
			{
				int submoney = (lpObj->m_PlayerData->Money / 100) * iMoneyLevel;	// dump 14066B0C9

				lpObj->m_PlayerData->Money -= submoney;

				if(lpObj->m_PlayerData->Money < 0)
				{
					lpObj->m_PlayerData->Money = 0;
				}

				g_Log.Add("[%s][%s] Death reduces money %d - %d",lpObj->AccountID,lpObj->Name,lpObj->m_PlayerData->Money,submoney);
			}
		}
	}

	// dump 14066B13F..14066B21C: the warehouse zen, saved (1403B78E0 = GDSetWarehouseMoney) and logged only when there is a loss
	if(lpObj->WarehouseMoney > 0 && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_GUARDIAN) == 0 && lpObj->Level > 10)
	{
		int iMoneyLevel = g_ConfigRead.pk.GetZenLossRate(lpObj->m_PK_Level, (lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER));

		if(iMoneyLevel > 0)
		{
			int submoney = (lpObj->WarehouseMoney / 100) * iMoneyLevel;

			lpObj->WarehouseMoney -= submoney;

			if(lpObj->WarehouseMoney < 0)
			{
				lpObj->WarehouseMoney = 0;
			}

			GDSetWarehouseMoney(lpObj->m_Index);

			g_Log.Add("[%s][%s] Death reduces money in Warehouse %I64d - %d",lpObj->AccountID,lpObj->Name,(INT64)lpObj->WarehouseMoney,submoney);
		}
	}

	*lpExp = subexp.convert_to<UINT64>();	// dump 14066B25A / 14066B260

	if (ui64Lost > 0)
	{
		g_DeathExpPotionMng.AddEntry(lpObj, ui64Lost);	// dump 14066B285 (1400A21F0): recoverable with the experience recovery potion
	}

	// Plugins\LuaAPI (dump gObjUserDie: lambdas d1e50c68 / 5cbfa45a)
	LuaPlugin_OnPlayerDie(lpObj->m_Index, lpTargetObj->m_Index);
	LuaPlugin_OnPlayerKill(lpTargetObj->m_Index, lpObj->m_Index);
}




void gObjInterfaceTimeCheck(LPOBJ lpObj)
{
	int tObjNum;
	BOOL TimeCheck = FALSE;

	if ( lpObj->m_IfState.use == 0 )
	{
		return;
	}

	if ( (GetTickCount() - lpObj->m_InterfaceTime) < 5000 )
	{
		return;
	}

	if ( lpObj->m_IfState.state == 1 )
	{
		return;
	}

	tObjNum = lpObj->TargetNumber;

	if ( tObjNum < 0 )
	{
		return;
	}

	if ( lpObj->m_IfState.type == 1 )
	{
		GSProtocol.CGTradeResult(lpObj->m_Index, 3);
		GSProtocol.CGTradeResult(tObjNum, 3);

		GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[tObjNum].m_iLangID,47), tObjNum, 1);
		TimeCheck = TRUE;
	}
	else
	{
		if ( lpObj->m_IfState.type == 2 )
		{
			lpObj->PartyTargetUser = -1;
			gObj[tObjNum].PartyTargetUser = -1;
			GSProtocol.GCResultSend(tObjNum, S2C_PARTY_REQUEST_RESULT, FALSE );
			TimeCheck = TRUE;
		}
	}

	if ( TimeCheck != FALSE )
	{
		lpObj->m_IfState.use = 0;
		lpObj->TargetNumber = -1;
		gObj[tObjNum].m_IfState.use = 0;
		gObj[tObjNum].TargetNumber = -1;
	}

}




void gObjPkDownTimeCheck(LPOBJ lpObj, int TargetLevel)
{
	if (lpObj->m_PK_Level == 3)
	{
		return;
	}

	if (TargetLevel >= 2)
	{
		lpObj->m_PK_Time += TargetLevel / g_ConfigRead.pk.iPKPointDeductionDivisor;
	}

	else
	{
		lpObj->m_PK_Time++;
	}

	if (lpObj->m_PK_Level >= 3)
	{
		if (lpObj->m_PK_Level > 3)
		{
			if (lpObj->m_PK_Count <= 3)
			{
				if (lpObj->m_PK_Count == 3)
				{
					if (lpObj->m_PK_Time > g_ConfigRead.pk.GetPKReqPoint(5))
					{
						lpObj->m_PK_Time = 0;
						lpObj->m_PK_Count--;

						if (lpObj->m_PK_Count > 0)
						{
							if (lpObj->m_PK_Count == 2)
							{
								lpObj->m_PK_Level = 5;
							}

							else if (lpObj->m_PK_Count == 1)
							{
								lpObj->m_PK_Level = 4;
							}
						}

						else
						{
							lpObj->m_PK_Count = 0;
							lpObj->m_PK_Level = 3;
						}

						if (lpObj->m_PK_Level <= 5)
						{
							GSProtocol.GCPkLevelSend(lpObj->m_Index, lpObj->m_PK_Level);
						}

						if (lpObj->m_PK_Level == 4)
						{
							GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,46), lpObj->m_Index, 1);

							if (lpObj->PartyNumber >= 0)
							{
								gParty.UpdatePKUserInfo(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber, lpObj->m_PK_Level);
								gParty.UpdatePKPartyPanalty(lpObj->PartyNumber);
								GSProtocol.CGPartyListAll(lpObj->PartyNumber);
							}
						}
					}
				}

				else if (lpObj->m_PK_Time > g_ConfigRead.pk.GetPKReqPoint(4))
				{
					lpObj->m_PK_Time = 0;
					lpObj->m_PK_Count--;

					if (lpObj->m_PK_Count > 0)
					{
						if (lpObj->m_PK_Count == 2)
						{
							lpObj->m_PK_Level = 5;
						}

						else if (lpObj->m_PK_Count == 1)
						{
							lpObj->m_PK_Level = 4;
						}
					}

					else
					{
						lpObj->m_PK_Count = 0;
						lpObj->m_PK_Level = 3;
					}

					if (lpObj->m_PK_Level <= 5)
					{
						GSProtocol.GCPkLevelSend(lpObj->m_Index, lpObj->m_PK_Level);
					}

					if (lpObj->m_PK_Level == 4)
					{
						GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,46), lpObj->m_Index, 1);

						if (lpObj->PartyNumber >= 0)
						{
							gParty.UpdatePKUserInfo(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber, lpObj->m_PK_Level);
							gParty.UpdatePKPartyPanalty(lpObj->PartyNumber);
							GSProtocol.CGPartyListAll(lpObj->PartyNumber);
						}
					}
				}
			}

			else if (lpObj->m_PK_Time > g_ConfigRead.pk.iPKPointIncForMurderer)
			{
				lpObj->m_PK_Time = 0;
				lpObj->m_PK_Count--;

				if (lpObj->m_PK_Count > 0)
				{
					if (lpObj->m_PK_Count == 2)
					{
						lpObj->m_PK_Level = 5;
					}

					else if (lpObj->m_PK_Count == 1)
					{
						lpObj->m_PK_Level = 4;
					}
				}

				else
				{
					lpObj->m_PK_Count = 0;
					lpObj->m_PK_Level = 3;
				}

				if (lpObj->m_PK_Level <= 5)
				{
					GSProtocol.GCPkLevelSend(lpObj->m_Index, lpObj->m_PK_Level);
				}

				if (lpObj->m_PK_Level == 4)
				{
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,46), lpObj->m_Index, 1);
					
					if (lpObj->PartyNumber >= 0)
					{
						gParty.UpdatePKUserInfo(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber, lpObj->m_PK_Level);
						gParty.UpdatePKPartyPanalty(lpObj->PartyNumber);
						GSProtocol.CGPartyListAll(lpObj->PartyNumber);
					}
				}
			}
		}
	}

	else if (lpObj->m_PK_Time > g_ConfigRead.pk.iPKPointIncForMurderer)
	{
		lpObj->m_PK_Time = 0;
		lpObj->m_PK_Count++;
		lpObj->m_PK_Level++;

		GSProtocol.GCPkLevelSend(lpObj->m_Index, lpObj->m_PK_Level);
	}
}




BOOL gObjAngelSprite(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->pInventory[8].IsItem() == FALSE )
	{
		return FALSE;
	}

	CItem * Angel = &lpObj->pInventory[8];

	if ( Angel->m_Type == ITEMGET(13,0) && Angel->m_Durability > 0.0f )
	{
		return TRUE;
	}

	return FALSE;
}

BOOL gObjSatanSprite(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->pInventory[8].IsItem() == FALSE )
	{
		return FALSE;
	}

	CItem * Satan = &lpObj->pInventory[8];

	if ( Satan->m_Type == ITEMGET(13,1) && Satan->m_Durability > 0.0f )
	{
		return TRUE;
	}

	return FALSE;
}

BOOL gObjDemonSprite(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->pInventory[8].IsItem() == FALSE )
	{
		return FALSE;
	}

	CItem * Demon = &lpObj->pInventory[8];

	if ( Demon->m_Type == ITEMGET(13,64) && Demon->m_Durability > 0.0f )
	{
		return TRUE;
	}

	return FALSE;
}

BOOL gObjSafeGuardSprite(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	if (lpObj->pInventory[8].IsItem() == FALSE)
	{
		return FALSE;
	}

	CItem * SafeGuard = &lpObj->pInventory[8];

	if (SafeGuard->m_Type == ITEMGET(13, 65) && SafeGuard->m_Durability > 0.0f)
	{
		return TRUE;
	}

	return FALSE;
}

// S22 obj+4069: inventory Dark Horse / Divine Horse. The dump keeps it apart from the ride pet (obj+4065);
// here the horse is still ridden through m_btInvenPetPos (ObjCalCharacter reads it there) and m_btDarkHorsePos
// mirrors it for the viewport, buffs, walk speed and gObjDarkHorse (dump 1405777C7).
// The dump (CGInventoryEquipment 140607FF0) refuses the horse while obj+4065 rides and the ride pet while obj+4069 is set
// (texts 615 / 617), so one slot plus this mirror behaves the same; the consumers stay on m_btInvenPetPos
void gObjSetDarkHorsePos(LPOBJ lpObj)
{
	lpObj->m_btDarkHorsePos = 0;

	BYTE btPos = lpObj->m_btInvenPetPos;

	if ( btPos < INVETORY_WEAR_SIZE || btPos >= MAIN_INVENTORY_SIZE || lpObj->pInventory[btPos].IsItem() == FALSE ||
		lpObj->pInventory[btPos].m_JewelOfHarmonyOption != 1 )
	{
		return;
	}

	int iSpiritType = gObjGetSpiritPetType(lpObj->pInventory[btPos].m_Type);

	if ( iSpiritType == SPIRIT_PET_DARK_HORSE || iSpiritType == SPIRIT_PET_DIVINE_HORSE )
	{
		lpObj->m_btDarkHorsePos = btPos;
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14069F930: items switched on in the inventory with durability 254 (255 = off): 13,100..102,
// 13,128..134, 13,177..179 and 20,200..210 (gObjInventoryMoveItem, gObjInventoryTradeMove, CPersonalStore::CGReqAddOffer,
// gObjSetInventoryEquipment)
bool IsActivatableItem(int iItemType)
{
	if ( (iItemType >= ITEMGET(13,100) && iItemType <= ITEMGET(13,102)) || (iItemType >= ITEMGET(13,128) && iItemType <= ITEMGET(13,134)) ||
		(iItemType >= ITEMGET(13,177) && iItemType <= ITEMGET(13,179)) || (iItemType >= ITEMGET(20,200) && iItemType <= ITEMGET(20,210)) )
	{
		return true;
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_14069F900: ride pets 13,2..13,4 and 13,37, activated in the inventory with
// m_JewelOfHarmonyOption 1 (same callers plus CGInventoryEquipment and gObjInventoryInsertItemPos)
bool IsRideablePetItem(int iItemType)
{
	if ( (iItemType >= ITEMGET(13,2) && iItemType <= ITEMGET(13,4)) || iItemType == ITEMGET(13,37) )
	{
		return true;
	}

	return false;
}

BOOL gObjFindInventoryEquipment(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	for ( int i = INVETORY_WEAR_SIZE; i < MAIN_INVENTORY_SIZE; i++ )
	{
		gObjSetInventoryEquipment(lpObj, i);
	}

	return TRUE;
}

BOOL gObjSetInventoryEquipment(LPOBJ lpObj, BYTE btPos)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->pInventory[btPos].IsItem() == FALSE )
	{
		return FALSE;
	}

	// dump 14066B900..14066B9F0: an item the class can not use is turned off (activatable item 254 -> 255, ride pet
	// m_JewelOfHarmonyOption 1 -> 0) and not equipped
	if ( lpObj->pInventory[btPos].IsClass(lpObj->Class, lpObj->m_PlayerData->DbClass) == FALSE )
	{
		if ( IsActivatableItem(lpObj->pInventory[btPos].m_Type) == true && lpObj->pInventory[btPos].m_Durability == 254.0f )
		{
			lpObj->pInventory[btPos].m_Durability = 255.0f;
		}

		if ( IsRideablePetItem(lpObj->pInventory[btPos].m_Type) == true && lpObj->pInventory[btPos].m_JewelOfHarmonyOption == 1 )
		{
			lpObj->pInventory[btPos].m_JewelOfHarmonyOption = 0;
		}

		return FALSE;
	}

	// S22 dump 14066B830: guardian mounts (ItemList KindB 79; the dump lists the same 15 item codes) in obj+4070
	if ( GetItemKindB(lpObj->pInventory[btPos].m_Type) == ITEM_KIND_B_RIDE_PET )
	{
		if ( lpObj->pInventory[btPos].m_JewelOfHarmonyOption == 1 && (lpObj->m_btGuardianPetPos < INVETORY_WEAR_SIZE || lpObj->m_btGuardianPetPos >= MAIN_INVENTORY_SIZE) )
		{
			lpObj->m_btGuardianPetPos = btPos;
			g_Log.Add("[GuardianPet][InvenPet][SearchRidePet][%s][%s] [Success] PetIndex:[%d], Pos:[%d]",
				lpObj->AccountID, lpObj->Name, lpObj->pInventory[btPos].m_Type, btPos);
		}
		else
		{
			g_Log.Add("[GuardianPet][InvenPet][SearchRidePet][%s][%s] [Fail] Not Use InvenPet",
				lpObj->AccountID, lpObj->Name);
		}

		return TRUE;
	}

	// equipped flag (ItemKindA 22, PlayerData+85272). S22: the dump (CGInventoryEquipment 140607FF0) jumps into virtualized code (1447C87D3) for ItemKindA 22;
// the flag is toggled like the sculpts / charms (254 = equipped, 255 = off), which is what gObjInventoryEquipment 14066C340 checks
	if ( GetItemKindA(lpObj->pInventory[btPos].m_Type) == ITEM_KIND_A_FLAG )
	{
		short sFlagPos = lpObj->m_PlayerData->m_sEquipFlagPos;

		if ( lpObj->pInventory[btPos].m_Durability == 254.0f && (sFlagPos < INVETORY_WEAR_SIZE || sFlagPos >= MAIN_INVENTORY_SIZE) )
		{
			lpObj->m_PlayerData->m_sEquipFlagPos = btPos;
		}

		return TRUE;
	}

	switch ( gObjGetSpiritPetType(lpObj->pInventory[btPos].m_Type) )
	{
		case SPIRIT_PET_DARK_RAVEN:
		case SPIRIT_PET_FIRE_DIVINE_SPIRIT:
		case SPIRIT_PET_ICE_DIVINE_SPIRIT:
		case SPIRIT_PET_HOLY_DIVINE_SPIRIT:
		case SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT:
			// dump 14066B830: the summoned raven of the Dark Lord is an inventory pet in obj+4068
			if ( lpObj->pInventory[btPos].m_JewelOfHarmonyOption == 1 && (lpObj->m_btDarkSpiritPos < INVETORY_WEAR_SIZE || lpObj->m_btDarkSpiritPos >= MAIN_INVENTORY_SIZE) )
			{
				lpObj->m_btDarkSpiritPos = btPos;
				lpObj->pInventory[btPos].m_IsValidItem = true;	// dump 14066B830: CItem+220
				g_Log.Add("[DarkSpirit][InvenPet][SearchDarkSpirit][%s][%s] [Success] PetIndex:[%d], Pos:[%d]",
					lpObj->AccountID, lpObj->Name, lpObj->pInventory[btPos].m_Type, btPos);
			}
			else
			{
				g_Log.Add("[DarkSpirit][InvenPet][SearchDarkSpirit][%s][%s] [Fail] Not Use InvenPet",
					lpObj->AccountID, lpObj->Name);
			}

			return TRUE;
	}

	switch ( lpObj->pInventory[btPos].m_Type )
	{
		case ITEMGET(13,128):
		case ITEMGET(13,129):
			if ( lpObj->pInventory[btPos].m_Durability == 254.0 && (lpObj->m_PlayerData->m_btSculptPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btSculptPos >= MAIN_INVENTORY_SIZE) )
				lpObj->m_PlayerData->m_btSculptPos = btPos;
			break;
		case ITEMGET(13,130):
		case ITEMGET(13,131):
		case ITEMGET(13,132):
		case ITEMGET(13,133):
			if ( lpObj->pInventory[btPos].m_Durability == 254.0 && (lpObj->m_PlayerData->m_btCharmPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btCharmPos >= MAIN_INVENTORY_SIZE) )
				lpObj->m_PlayerData->m_btCharmPos = btPos;
			break;
		case ITEMGET(13, 134):
			if ( lpObj->pInventory[btPos].m_Durability == 254.0 && (lpObj->m_PlayerData->m_btArtifactPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btArtifactPos >= MAIN_INVENTORY_SIZE) )
				lpObj->m_PlayerData->m_btArtifactPos = btPos;
			break;
		case ITEMGET(13,177):
		case ITEMGET(13,178):
		case ITEMGET(13,179):
			if ( lpObj->pInventory[btPos].m_Durability == 254.0 && (lpObj->m_PlayerData->m_btExpUpCharmPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btExpUpCharmPos >= MAIN_INVENTORY_SIZE) )
				lpObj->m_PlayerData->m_btExpUpCharmPos = btPos;
			break;
		case ITEMGET(13,2):
		case ITEMGET(13,3):
		case ITEMGET(13,4):
		case ITEMGET(20,247):
		case ITEMGET(13,37):
			if ( lpObj->pInventory[btPos].m_JewelOfHarmonyOption == 1 && (lpObj->m_btInvenPetPos < 12 || lpObj->m_btInvenPetPos >= 204) )
			{
				lpObj->m_btInvenPetPos = btPos;
				gObjSetDarkHorsePos(lpObj);

				if (lpObj->pInventory[btPos].m_Type == ITEMGET(13,4) || lpObj->pInventory[btPos].m_Type == ITEMGET(20,247))
				{
					lpObj->pInventory[btPos].m_IsValidItem = true;	// dump 14066B830 (SearchDarkHorse, obj+4069): CItem+220
				}

				g_Log.Add("[CRenewal][InvenPet][SearchRidePet][%s][%s] [Success] PetIndex:[%d], Pos:[%d]",
					lpObj->AccountID, lpObj->Name, lpObj->pInventory[btPos].m_Type, btPos);
			}

			else
			{
				g_Log.Add("[CRenewal][InvenPet][SearchRidePet][%s][%s] [Fail] Not Use InvenPet",
					lpObj->AccountID, lpObj->Name);
			}
			break;
	}

	return TRUE;
}

BOOL gObjInventoryEquipment(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->m_PlayerData->m_btSculptPos >= INVETORY_WEAR_SIZE && lpObj->m_PlayerData->m_btSculptPos < MAIN_INVENTORY_SIZE )
	{
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpObj->pInventory[lpObj->m_PlayerData->m_btSculptPos].m_Type);

		if(lpEffect == NULL) return FALSE;

		if ( lpObj->pInventory[lpObj->m_PlayerData->m_btSculptPos].m_Durability == 254.0 )
		{
			gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);
		}

		else
		{
			lpObj->m_PlayerData->m_btSculptPos = 0;
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);
		}
	}

	if ( lpObj->m_PlayerData->m_btCharmPos >= INVETORY_WEAR_SIZE && lpObj->m_PlayerData->m_btCharmPos < MAIN_INVENTORY_SIZE )
	{
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpObj->pInventory[lpObj->m_PlayerData->m_btCharmPos].m_Type);

		if(lpEffect == NULL) return FALSE;

		if ( lpObj->pInventory[lpObj->m_PlayerData->m_btCharmPos].m_Durability == 254.0 )
		{
			gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);
		}

		else
		{
			lpObj->m_PlayerData->m_btCharmPos = 0;
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);
		}
	}

	if ( lpObj->m_PlayerData->m_btArtifactPos >= INVETORY_WEAR_SIZE && lpObj->m_PlayerData->m_btArtifactPos < MAIN_INVENTORY_SIZE )
	{
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpObj->pInventory[lpObj->m_PlayerData->m_btArtifactPos].m_Type);

		if(lpEffect == NULL) return FALSE;

		if ( lpObj->pInventory[lpObj->m_PlayerData->m_btArtifactPos].m_Durability == 254.0 )
		{
			gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);
		}

		else
		{
			lpObj->m_PlayerData->m_btArtifactPos = 0;
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);
		}
	}

	if ( lpObj->m_PlayerData->m_btExpUpCharmPos >= INVETORY_WEAR_SIZE && lpObj->m_PlayerData->m_btExpUpCharmPos < MAIN_INVENTORY_SIZE )
	{
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpObj->pInventory[lpObj->m_PlayerData->m_btExpUpCharmPos].m_Type);

		if(lpEffect == NULL) return FALSE;

		if ( lpObj->pInventory[lpObj->m_PlayerData->m_btExpUpCharmPos].m_Durability == 254.0 )
		{
			gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);
		}

		else
		{
			lpObj->m_PlayerData->m_btExpUpCharmPos = 0;
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);
		}
	}

	// dump 14066C340: equipped flag (PlayerData+85272), dropped when it is no longer 254 or expired.
	// The dump only does it when sub_1402B2070(off_1410F9420, 30) is set (unknown content switch, always on here)
	short sFlagPos = lpObj->m_PlayerData->m_sEquipFlagPos;

	if ( sFlagPos >= INVETORY_WEAR_SIZE && sFlagPos < MAIN_INVENTORY_SIZE )
	{
		CItem * lpFlag = &lpObj->pInventory[sFlagPos];

		if ( lpFlag->IsItem() == FALSE || GetItemKindA(lpFlag->m_Type) != ITEM_KIND_A_FLAG )
		{
			lpObj->m_PlayerData->m_sEquipFlagPos = -1;
		}
		else
		{
			LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpFlag->m_Type);
			bool bEquipped = lpFlag->m_Durability == 254.0f && (lpFlag->IsPeriodItem() == FALSE || lpFlag->IsPeriodItemExpire() == FALSE);

			if ( bEquipped == false )
			{
				lpObj->m_PlayerData->m_sEquipFlagPos = -1;
			}

			if ( lpEffect != NULL )
			{
				if ( bEquipped == true )
				{
					gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);
				}
				else
				{
					gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);
				}
			}
		}
	}

	if ( lpObj->m_btInvenPetPos >= INVETORY_WEAR_SIZE && lpObj->m_btInvenPetPos < MAIN_INVENTORY_SIZE )
	{
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type);

		g_Log.Add("[CRenewal][InvenPet][InvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d]",
			lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type, lpObj->m_btInvenPetPos);

		if(lpEffect == NULL)
		{
			g_Log.Add("[CRenewal][InvenPet][InvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Fail] lpBuffData is Null",
				lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type, lpObj->m_btInvenPetPos);
			return FALSE;
		}

		CItem * lpItem = &lpObj->pInventory[lpObj->m_btInvenPetPos];

		if ( lpItem->m_JewelOfHarmonyOption == 1 )
		{
			if ( lpObj->m_wInvenPet == (WORD)-1 || GetItemKindB(lpObj->m_wInvenPet) == ITEM_KIND_B_RIDE_PET )
			{
				gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);

				g_Log.Add("[CRenewal][InvenPet][ReqInvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Success] Register InvenPet Buff",
					lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btInvenPetPos);

				if ( lpItem->m_Option1 )
				{
					int addskill = gObjWeaponMagicAdd(lpObj, lpItem->m_Special[0], lpItem->m_Level);

					if ( addskill >= 0)
					{
						GSProtocol.GCMagicListOneSend(lpObj->m_Index, addskill, lpItem->m_Special[0], lpItem->m_Level, 0, 0);
					}
				}

				// dump 14066C340: the Divine Horse also teaches skill 2099
				if ( gObjGetSpiritPetType(lpItem->m_Type) == SPIRIT_PET_DIVINE_HORSE )
				{
					int addskill = gObjWeaponMagicAdd(lpObj, 2099, lpItem->m_Level);

					if ( addskill >= 0 )
					{
						GSProtocol.GCMagicListOneSend(lpObj->m_Index, addskill, 2099, lpItem->m_Level, 0, 0);
					}
				}

				lpObj->m_wInvenPet = lpItem->m_Type;
			}
		}

		else
		{
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);

			g_Log.Add("[CRenewal][InvenPet][RemoveInvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Success] Remove InvenPet Buff",
				lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btInvenPetPos);

			int result = gObjMagicDel(lpObj, lpItem->m_Special[0], lpItem->m_Level);

			if ( result >= 0 )
			{
				GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, result, lpItem->m_Special[0], lpItem->m_Level, 0, 0);
			}

			if ( gObjGetSpiritPetType(lpItem->m_Type) == SPIRIT_PET_DIVINE_HORSE )
			{
				result = gObjMagicDel(lpObj, 2099, lpItem->m_Level);

				if ( result >= 0 )
				{
					GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, result, 2099, lpItem->m_Level, 0, 0);
				}
			}

			lpObj->m_btInvenPetPos = 0;
		}
	}

	gObjSetDarkHorsePos(lpObj);

	// dump 14066C340: guardian mount (obj+4070), also the shown ride pet (obj+4066) and the movement speed buff 308
	if ( lpObj->m_btGuardianPetPos >= INVETORY_WEAR_SIZE && lpObj->m_btGuardianPetPos < MAIN_INVENTORY_SIZE )
	{
		CItem * lpItem = &lpObj->pInventory[lpObj->m_btGuardianPetPos];
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpItem->m_Type);

		if ( lpEffect == NULL )
		{
			g_Log.Add("[CRenewal][InvenPet][InvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Fail] lpBuffData is Null",
				lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btGuardianPetPos);
			return FALSE;
		}

		if ( lpItem->m_JewelOfHarmonyOption == 1 )
		{
			gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);

			g_Log.Add("[GuardianPet][InvenPet][ReqInvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Success] Register InvenPet Buff",
				lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btGuardianPetPos);

			if ( lpItem->m_Option1 )
			{
				int addskill = gObjWeaponMagicAdd(lpObj, lpItem->m_Special[0], lpItem->m_Level);

				if ( addskill >= 0 )
				{
					GSProtocol.GCMagicListOneSend(lpObj->m_Index, addskill, lpItem->m_Special[0], lpItem->m_Level, 0, 0);
				}
			}

			gObjAddBuffEffect(lpObj, BUFFTYPE_MOVEMENT_SPEED_INCREASE, 0, 0, 0, 0, -10);
			lpObj->m_wInvenPet = lpItem->m_Type;
		}
		else
		{
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);

			g_Log.Add("[GuardianPet][InvenPet][RemoveInvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Success] Remove InvenPet Buff",
				lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btGuardianPetPos);

			int result = gObjMagicDel(lpObj, lpItem->m_Special[0], lpItem->m_Level);

			if ( result >= 0 )
			{
				GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, result, lpItem->m_Special[0], lpItem->m_Level, 0, 0);
			}

			gObjRemoveBuffEffect(lpObj, BUFFTYPE_MOVEMENT_SPEED_INCREASE);
			lpObj->m_btGuardianPetPos = 0;
		}
	}

	// dump 14066C340: Dark Raven / divine spirits (obj+4068); the divine spirits also teach skill 2098
	if ( lpObj->m_btDarkSpiritPos >= INVETORY_WEAR_SIZE && lpObj->m_btDarkSpiritPos < MAIN_INVENTORY_SIZE )
	{
		CItem * lpItem = &lpObj->pInventory[lpObj->m_btDarkSpiritPos];
		LPBUFF_EFFECT_DATE lpEffect = g_BuffEffectSlot.GetEffectDataFromItemCode(lpItem->m_Type);

		if ( lpEffect == NULL )
		{
			g_Log.Add("[DarkSpirit][InvenPet][InvenPetBuff][%s][%s] PetIndex:[%d], Pos:[%d] [Fail] lpBuffData is Null",
				lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpObj->m_btDarkSpiritPos);
			return FALSE;
		}

		int iSpiritType = gObjGetSpiritPetType(lpItem->m_Type);
		bool bDivineSpirit = iSpiritType >= SPIRIT_PET_FIRE_DIVINE_SPIRIT && iSpiritType <= SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT;

		if ( lpItem->m_JewelOfHarmonyOption == 1 )
		{
			if ( gObjCheckUsedBuffEffect(lpObj, lpEffect->BuffIndex) == false )
			{
				gObjAddBuffEffect(lpObj, lpEffect->BuffIndex);

				if ( bDivineSpirit == true )
				{
					int addskill = gObjWeaponMagicAdd(lpObj, 2098, lpItem->m_Level);

					if ( addskill >= 0 )
					{
						GSProtocol.GCMagicListOneSend(lpObj->m_Index, addskill, 2098, lpItem->m_Level, 0, 0);
					}
				}
			}
		}
		else
		{
			gObjRemoveBuffEffect(lpObj, lpEffect->BuffIndex);

			if ( bDivineSpirit == true )
			{
				int result = gObjMagicDel(lpObj, 2098, lpItem->m_Level);

				if ( result >= 0 )
				{
					GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, result, 2098, lpItem->m_Level, 0, 0);
				}
			}

			lpObj->m_btDarkSpiritPos = 0;
		}
	}

	g_UseItemSystem.ApplyBuffs(lpObj);	// dump gObjInventoryEquipment: Plugins\UseInventoryItem.xml
	return TRUE;
}

BOOL gObjWingSprite(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return FALSE;
	}

	if ( lpObj->pInventory[7].IsItem() == FALSE )
	{
		return FALSE;
	}

	CItem * Wing = &lpObj->pInventory[7];

	if (GetWingType(lpObj->pInventory[7].m_Type, WCF_ITEMNUMBER) != NONE_WING)
	{
		if ( Wing->m_Durability > 0.0f )
		{
			return TRUE;
		}
	}
	
	return FALSE;
}




BOOL gObjUniriaSprite(LPOBJ lpObj)
{
	if ( lpObj->m_btInvenPetPos == 0 || lpObj->m_wInvenPet == (WORD)-1 )
	{
		return FALSE;
	}

	CItem * Uniria = & lpObj->pInventory[lpObj->m_btInvenPetPos];

	if ( Uniria->m_Type == ITEMGET(13,2) && Uniria->m_Durability > 0.0f )
	{
		return TRUE;
	}

	return FALSE;
}

// dump 14066CFF0 / 140577760 / 140577820 / 1405777C0: the ride pet in its slot with durability left
bool gObjRidePetAlive(LPOBJ lpObj, int iItemType)
{
	if ( lpObj->Type != OBJ_USER || lpObj->m_btInvenPetPos == 0 || lpObj->m_wInvenPet == (WORD)-1 )
	{
		return false;
	}

	CItem * lpPet = &lpObj->pInventory[lpObj->m_btInvenPetPos];

	return lpPet->m_Type == iItemType && lpPet->m_Durability > 0.0f;
}

// dump CObjAttack::Attack 140561A80 / CDarkSpirit::Attack 140395E40: a player hit for 5 or more that passed the
// CalcCharacter.ini <class>DamageStuckRate roll gets stuck (MSB) unless Common.ini IsKimgyeson, or with SkillSettings.ini
// RemoveReflectFlinchAllPets any pet, otherwise riding Uniria / Dinorant (and Fenrir / Dark Horse for the dark spirit)
bool gObjDamageStuck(LPOBJ lpTargetObj, bool bDarkSpirit)
{
	if ( g_ConfigRead.data.common.IsKimgyeson == 1 )
	{
		return false;
	}

	if ( gObjUseSkill.m_SkillData.RemoveReflectFlinchAllPets == true )
	{
		return lpTargetObj->m_wDisplayPetItem == (WORD)-1 && lpTargetObj->m_wInvenPet == (WORD)-1;
	}

	if ( gObjRidePetAlive(lpTargetObj, ITEMGET(13,2)) == true || gObjRidePetAlive(lpTargetObj, ITEMGET(13,3)) == true )
	{
		return false;
	}

	if ( bDarkSpirit == true && (gObjRidePetAlive(lpTargetObj, ITEMGET(13,37)) == true || gObjRidePetAlive(lpTargetObj, ITEMGET(13,4)) == true) )
	{
		return false;
	}

	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_14066D040; signed64 damage is tested and converted at the original point.
void gObjSpriteDamage(LPOBJ lpObj, INT64 damage)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	int send_dur = 0;

	if (lpObj->pInventory[8].IsItem() == FALSE)
	{
		return;
	}

	if (lpObj->pInventory[8].IsPeriodItem() == TRUE || damage <= 0)
	{
		return;
	}

	float fN = 10.0f;
	CItem* lpPet = &lpObj->pInventory[8];
	float fDamage = damage;

	if (lpPet->m_Type == ITEMGET(13, 64) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_DEMON] == false)
	{
		fDamage = (damage * 3) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 106) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_UNICORN] == false)
	{
		fDamage = (damage * 3) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 123) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_SKELETON] == false)
	{
		fDamage = (damage * 3) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 65) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_SPIRIT_ANGEL] == false)
	{
		fDamage = (damage * 2) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 67) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_RUDOLF] == false)
	{
		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = (fDamage * 3) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 80) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_PANDA] == false)
	{
		fDamage = (damage * 2) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Type == ITEMGET(13, 0) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_ANGEL] == false) // angel
	{
		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		// S22 14066D157..14066D176: retain the master-skill divisor before the Angel multiplier.
		fDamage = (fDamage * 3) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}
	else if (lpPet->m_Type == ITEMGET(13, 1) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_SATAN] == false)
	{
		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = (fDamage * 2) / 10.0f;
		fDamage /= fN;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	if (lpPet->m_Durability < 0.0f)
	{
		lpPet->m_Durability = 0.0f; // fixed durability error (previously gs was sending negative values)
	}

	if (send_dur != FALSE)
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, 8, lpPet->m_Durability, 0);

		if (lpPet->m_Durability < 1.0f)
		{
			int itemnum = lpPet->m_Type;

			g_Log.Add("[%s][%s] %s+%d Item is broken because durability is exhausted", lpObj->AccountID, lpObj->Name,
					  lpObj->pInventory[8].GetName(), lpObj->pInventory[8].m_Level);
			gObjInventoryDeleteItem(lpObj->m_Index, 8);
			GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, 8, 1); // flag changed ( 0 -> 1 )
			gObjMakePreviewCharSet(lpObj->m_Index);
			GSProtocol.GCEquipmentChange(lpObj->m_Index, 8);

			if (BC_MAP_RANGE(lpObj->MapNumber) || CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
			{
				if (itemnum == ITEMGET(13, 0) || itemnum == ITEMGET(13, 1))
				{
					int pos = -1;

					for (int i = MAX_PLAYER_EQUIPMENT; i < MAIN_INVENTORY_SIZE; i++)
					{
						if (lpObj->pInventory[i].IsItem() == TRUE)
						{
							if (lpObj->pInventory[i].m_Type == itemnum)
							{
								pos = i;
								break;
							}
						}
					}

					if (pos != -1)
					{
						BYTE ItemInfo[MAX_ITEM_INFO];
						BOOL DurSend;
						BOOL DurTargetSend;

						ItemByteConvert(ItemInfo, lpObj->pInventory[pos]);
						gObjInventoryMoveItem(lpObj->m_Index, pos, 8, DurSend, DurTargetSend, 0, 0, ItemInfo);
						GSProtocol.GCItemMoveResultSend(lpObj->m_Index, 0, 8, ItemInfo);
						GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, pos, 0);
						GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 82), lpObj->m_Index, 1);
					}
				}
			}

			if (lpObj->MapNumber == MAP_INDEX_ICARUS && itemnum == ITEMGET(13, 3) || lpObj->MapNumber == MAP_INDEX_ICARUS && itemnum == ITEMGET(13, 37))
			{
				int pos = -1;

				for (int i = MAX_PLAYER_EQUIPMENT; i < MAIN_INVENTORY_SIZE; i++)
				{
					if (lpObj->pInventory[i].IsItem() == TRUE)
					{
						if (lpObj->pInventory[i].m_Type == ITEMGET(13, 3))
						{
							pos = i;
							break;
						}
					}
				}

				if (pos == -1)
				{
					if (lpObj->pInventory[7].IsItem() == FALSE)
					{
						gObjMoveGate(lpObj->m_Index, 22);
					}
				}
				else
				{
					BYTE ItemInfo[MAX_ITEM_INFO];
					BOOL DurSend;
					BOOL DurTargetSend;

					ItemByteConvert(ItemInfo, lpObj->pInventory[pos]);
					gObjInventoryMoveItem(lpObj->m_Index, pos, 8, DurSend, DurTargetSend, 0, 0, ItemInfo);
					GSProtocol.GCItemMoveResultSend(lpObj->m_Index, 0, 8, ItemInfo);
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, pos, 0);
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 82), lpObj->m_Index, 1);
				}
			}

			GCItemListSend(lpObj->m_Index); // with this, user CAN NOT bug uniria
			g_PeriodItemEx.OnRequestPeriodItemList(lpObj);
		}
	}
}




void gObjSecondDurDown(LPOBJ lpObj)
{
	lpObj->m_TimeCount +=1;

	int ret = 0;
	int reCalCharacter = 0;
	int	item_num[5];
	item_num[0] = 2;
	item_num[1] = 3;
	item_num[2] = 4;
	item_num[3] = 5;
	item_num[4] = 6;
	if(lpObj->m_Change >= 0)
	{
		gObjChangeDurProc(lpObj);
	}

	BYTE attr = MapC[lpObj->MapNumber].GetAttr(lpObj->X,lpObj->Y);

	for (int i = 0; i < 5; i++)
	{
		CItem * DurItem = &lpObj->pInventory[item_num[i]];
		ret = 0;
		// ----
		if (g_LuckyItemManager.IsLuckyItemEquipment(DurItem->m_Type))
		{
			ret = DurItem->LuckyItemArmorDurabilityDown(1, lpObj->m_Index);
			// ----
			if (ret != 0)
			{
				GSProtocol.GCItemDurSend2(lpObj->m_Index, (BYTE)item_num[i], (int)DurItem->m_Durability, 0);
			}
			// ----
			if (ret == 2)
			{
				reCalCharacter = 1;
			}
		}
	}

	if(lpObj->m_TimeCount % 10 != 0)
	{
		return;
	}

	if(lpObj->pInventory[7].IsItem() == 1 && lpObj->pInventory[7].IsPeriodItem() == FALSE)	// dump 14066D8C8
	{
		ret = lpObj->pInventory[7].DurabilityDown(1,lpObj->m_Index);
		
		if(ret != 0)
		{
			GSProtocol.GCItemDurSend2(lpObj->m_Index,7,lpObj->pInventory[7].m_Durability,0);
		}

		if(ret == 2)
		{
			reCalCharacter = 1;
		}
	}

	if((attr&1)==0)
	{
		if(lpObj->pInventory[10].IsItem() == 1 && lpObj->pInventory[10].IsPeriodItem() == FALSE)	// dump 14066D95F
		{
			if((lpObj->pInventory[10].m_Type == ITEMGET(13,20) && lpObj->pInventory[10].m_Level == 0) ||
			   (lpObj->pInventory[10].m_Type == ITEMGET(13,107) && lpObj->pInventory[10].m_Level == 0))
			{
				// dump 14066D99F: Common.ini DisableDurDownWizardRing
				ret = (g_ConfigRead.data.common.DisableDurDownWizardRing == true) ? 0 : lpObj->pInventory[10].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			else if(lpObj->pInventory[10].m_Type == ITEMGET(13,38))
			{
				ret = lpObj->pInventory[10].DurabilityDown(63,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}
			}

			else if(lpObj->pInventory[10].m_Type == ITEMGET(13,169))
			{
				ret = lpObj->pInventory[10].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			else if(lpObj->pInventory[10].m_Type == ITEMGET(13,170))
			{
				ret = lpObj->pInventory[10].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			else if(lpObj->pInventory[10].m_Type == ITEMGET(13,268))
			{
				ret = lpObj->pInventory[10].DurabilityDown(1,lpObj->m_Index);	// dump 14066DA53: 1, not 70
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			// dump 14066DA89..14066DA96: the transformation ring and 13,39..13,42 keep their durability
			else if(lpObj->pInventory[10].m_Type != ITEMGET(13,10) && (lpObj->pInventory[10].m_Type < ITEMGET(13,39) || lpObj->pInventory[10].m_Type > ITEMGET(13,42)))
			{
				ret = lpObj->pInventory[10].DurabilityDown(1,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,10,lpObj->pInventory[10].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}
		}

		if(lpObj->pInventory[11].IsItem() == 1 && lpObj->pInventory[11].IsPeriodItem() == FALSE)	// dump 14066D95F
		{
			if((lpObj->pInventory[11].m_Type == ITEMGET(13,20) && lpObj->pInventory[11].m_Level == 0) ||
			   (lpObj->pInventory[11].m_Type == ITEMGET(13,107) && lpObj->pInventory[11].m_Level == 0))
			{
				// dump 14066DB3C: Common.ini DisableDurDownWizardRing
				ret = (g_ConfigRead.data.common.DisableDurDownWizardRing == true) ? 0 : lpObj->pInventory[11].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}
			else if(lpObj->pInventory[11].m_Type == ITEMGET(13,38))
			{
				ret = lpObj->pInventory[11].DurabilityDown(63,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}
			}

			else if(lpObj->pInventory[11].m_Type == ITEMGET(13,169))
			{
				ret = lpObj->pInventory[11].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			else if(lpObj->pInventory[11].m_Type == ITEMGET(13,170))
			{
				ret = lpObj->pInventory[11].DurabilityDown(70,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			else if(lpObj->pInventory[11].m_Type == ITEMGET(13,268))
			{
				ret = lpObj->pInventory[11].DurabilityDown(1,lpObj->m_Index);	// dump 14066DA53: 1, not 70
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}

			// dump 14066DA89..14066DA96: the transformation ring and 13,39..13,42 keep their durability
			else if(lpObj->pInventory[11].m_Type != ITEMGET(13,10) && (lpObj->pInventory[11].m_Type < ITEMGET(13,39) || lpObj->pInventory[11].m_Type > ITEMGET(13,42)))
			{
				ret = lpObj->pInventory[11].DurabilityDown(1,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,11,lpObj->pInventory[11].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}
		}

		if(lpObj->pInventory[9].IsItem() == 1 && lpObj->pInventory[9].IsPeriodItem() == FALSE)
		{
			if(lpObj->pInventory[9].m_Type != ITEMGET(13,10))
			{
				ret = lpObj->pInventory[9].DurabilityDown(1,lpObj->m_Index);

				if(ret != 0)
				{
					GSProtocol.GCItemDurSend2(lpObj->m_Index,9,lpObj->pInventory[9].m_Durability,0);
				}

				if(ret == 2)
				{
					reCalCharacter = 1;
				}
			}
		}
	}

	if(reCalCharacter != 0)
	{
		gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	}
}

void gObjChangeDurProc(LPOBJ lpObj) //season 4.5 add-on
{
	if (g_ConfigRead.data.common.DisableDurDownTransfRing == true)	// Common.ini DisableDurDownTransfRing (dump 14066DCBB)
	{
		return;
	}

	if(lpObj->pInventory[10].IsItem() == 1 && lpObj->pInventory[10].IsPeriodItem() == FALSE)
	{
		if(lpObj->pInventory[10].m_Type == ITEMGET(13,10))
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		else if(lpObj->pInventory[10].m_Type == ITEMGET(13,39))
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		//Second Edition
		else if(lpObj->pInventory[10].m_Type == ITEMGET(13,40))
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		//Season 2.5 add-on
		else if(lpObj->pInventory[10].m_Type == ITEMGET(13,41)) //Season 2.5 Santa Girl Ring
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		else if(lpObj->pInventory[10].m_Type == ITEMGET(13,68)) //Season 4.0 XMas Ring
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		else if((lpObj->pInventory[10].m_Type == ITEMGET(13,76) || lpObj->pInventory[10].m_Type == ITEMGET(13,77) || lpObj->pInventory[10].m_Type == ITEMGET(13,78))
			&& lpObj->pInventory[10].m_PeriodItemOption == 0) //Season 4.6 Panda Ring
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
		else if(lpObj->pInventory[10].m_Type == ITEMGET(13,122) && lpObj->pInventory[10].m_PeriodItemOption == 0) //Season 5.0 Skeleton Ring
		{
			int m_Durability = lpObj->pInventory[10].m_Durability;

			lpObj->pInventory[10].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[10].m_Durability)
			{
				if(lpObj->pInventory[10].m_Durability < 1)
				{
					lpObj->pInventory[10].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[10].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,10,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[10].m_Level,dur);
					lpObj->pInventory[10].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,10,0);
				}
			}
		}
	}

	if(lpObj->pInventory[11].IsItem() == 1 && lpObj->pInventory[11].IsPeriodItem() == FALSE)
	{
		if(lpObj->pInventory[11].m_Type == ITEMGET(13,10))
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[10].GetName(),lpObj->pInventory[11].m_Level,dur); //wz bug
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}
		else if(lpObj->pInventory[11].m_Type == ITEMGET(13,39))
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}
		//Second Edition
		else if(lpObj->pInventory[11].m_Type == ITEMGET(13,40))
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}
		//Season 2.5 add-on
		else if(lpObj->pInventory[11].m_Type == ITEMGET(13,41)) //Season 2.5 Santa Girl Ring
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}

		else if(lpObj->pInventory[11].m_Type == ITEMGET(13,68)) //Season 4.0 XMas Ring
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}

		else if((lpObj->pInventory[11].m_Type == ITEMGET(13,76) || lpObj->pInventory[11].m_Type == ITEMGET(13,77) || lpObj->pInventory[11].m_Type == ITEMGET(13,78))
			&& lpObj->pInventory[11].m_PeriodItemOption == 0) //Season 4.6 Panda Ring
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}

		else if(lpObj->pInventory[11].m_Type == ITEMGET(13,122) && lpObj->pInventory[11].m_PeriodItemOption == 0) //Season 5.0 Skeleton Ring
		{
			int m_Durability = lpObj->pInventory[11].m_Durability;

			lpObj->pInventory[11].m_Durability -= (float)0.02;

			if(m_Durability > (int)lpObj->pInventory[11].m_Durability)
			{
				if(lpObj->pInventory[11].m_Durability < 1)
				{
					lpObj->pInventory[11].m_Durability = 0;
				}

				BYTE dur = lpObj->pInventory[11].m_Durability;

				GSProtocol.GCItemDurSend(lpObj->m_Index,11,dur,0);

				if(dur == 0)
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
					g_Log.Add("[%s][%s] %s+%d %d Item broken because durability exhausted",lpObj->AccountID,lpObj->Name,lpObj->pInventory[11].GetName(),lpObj->pInventory[11].m_Level,dur);
					lpObj->pInventory[11].Clear();
					GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index,11,0);
				}
			}
		}
	}
}





void gObjWeaponDurDown(LPOBJ lpObj, LPOBJ lpTargetObj, int type)
{
	if(lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
	{
		return;
	}

	if(gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_PROTECTITEM) != 0)
	{
		return;
	}

	if (g_MineSystem.IsEquipPickax(lpObj->m_Index))
	{
		return;
	}

	int itargetdefence = 0;
	CItem * Right = &lpObj->pInventory[0];
	CItem * Left = &lpObj->pInventory[1];
	int ret = 0;
	int iOption1, idefense = 0;
	if(type == 0)
	{
		itargetdefence = lpTargetObj->m_Defense;

		// dump 14066E2F2: the dual weapon classes (+ Slayer and Gun Crusher) with weapons of the groups 0..3 in both hands, one of them
		// at random; else the right hand only: bow / crossbow (ItemKindB 8 / 9, 1406BD760), weapon of the groups 0..3 or staff
		if((lpObj->Class == CLASS_KNIGHT || lpObj->Class == CLASS_MAGUMSA || lpObj->Class == CLASS_DARKLORD || lpObj->Class == CLASS_SLAYER || lpObj->Class == CLASS_GUNCRUSHER)
			&& (Right->m_Type >= 0 && Right->m_Type < ITEMGET(4,0)
				&& Left->m_Type >= 0 && Left->m_Type < ITEMGET(4,0)))
		{
			if(rand()%2==0)
			{
				ret = Left->NormalWeaponDurabilityDown(itargetdefence,lpObj->m_Index);
				
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend(lpObj->m_Index,1,Left->m_Durability,0);
					if(ret == 2)
					{
						gObjCalCharacter.CalcCharacter(lpObj->m_Index);
					}
				}
			}
			else
			{
				ret = Right->NormalWeaponDurabilityDown(itargetdefence,lpObj->m_Index);
				if(ret != 0)
				{
					GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);
					if(ret==2)
					{
						gObjCalCharacter.CalcCharacter(lpObj->m_Index);
					}
				}
			}

			return;
		}
		else if(GetItemKindB(Right->m_Type) == ITEM_KIND_B_BOW || GetItemKindB(Right->m_Type) == ITEM_KIND_B_CROSSBOW)
		{
			ret = Right->BowWeaponDurabilityDown(itargetdefence,lpObj->m_Index);

			if(ret != 0)
			{
				GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);
				if(ret==2)
				{
					gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				}
			}
		}
		else if(Right->m_Type >= ITEMGET(0,0) && Right->m_Type < ITEMGET(4,0))
		{
			ret = Right->NormalWeaponDurabilityDown(itargetdefence,lpObj->m_Index);

			if(ret != 0)
			{
				GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);
				if(ret==2)
				{
					gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				}
			}
		}
		else if(Right->m_Type >= ITEMGET(5,0) && Right->m_Type < ITEMGET(6,0))
		{
			ret = Right->StaffWeaponDurabilityDown(itargetdefence,lpObj->m_Index);

			if(ret != 0)
			{
				GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);
				if(ret==2)
				{
					gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				}
			}
		}
	return;
	}

	if(lpTargetObj->Type == OBJ_MONSTER || lpTargetObj->Type == OBJ_NPC)
	{
		itargetdefence = lpTargetObj->m_MagicDefense;
	}
	else
	{
		itargetdefence = lpTargetObj->m_Defense;
	}

	if(Right->m_Type >= ITEMGET(5,0) && Right->m_Type < ITEMGET(6,0))
	{
		ret = Right->StaffWeaponDurabilityDown(itargetdefence,lpObj->m_Index);
		if(ret != 0)
		{
			GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);
			if(ret==2)
			{
				gObjCalCharacter.CalcCharacter(lpObj->m_Index);
			}
		}
	}
}




void gObjArmorRandomDurDown(LPOBJ lpObj, LPOBJ lpAttackObj)
{
	int item_num[7] = {0,1,2,3,4,5,6};
	int item_pos = rand()%7;

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	if(gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_CHARM_PROTECTITEM) != 0)
	{
		return;
	}

	CItem * DurItem = &lpObj->pInventory[item_num[item_pos]];
	int damagemin = lpAttackObj->m_AttackDamageMin;
	int ret;

	if(item_pos < 2)
	{
		if(DurItem->m_Type >= ITEMGET(6,0) && DurItem->m_Type < ITEMGET(7,0))
		{
			ret = DurItem->ArmorDurabilityDown(damagemin,lpObj->m_Index);

			if(ret != 0)
			{
				GSProtocol.GCItemDurSend(lpObj->m_Index,item_num[item_pos],DurItem->m_Durability,0);
				if(ret == 2)
				{
					gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				}
			}
			return;
		}
	}
	else
	{
		if(DurItem->m_Type != ITEMGET(4,7) && DurItem->m_Type != ITEMGET(4,15))
		{
			ret = DurItem->ArmorDurabilityDown(damagemin,lpObj->m_Index);

			if(ret != 0)
			{
				GSProtocol.GCItemDurSend(lpObj->m_Index,item_num[item_pos],DurItem->m_Durability,0);
				if(ret == 2)
				{
					gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				}
			}
		}
	}
}




// S22 IGC.GameServer_R_dump.exe sub_14066E570: seven forward self-defense entries, valid target index only.
bool gObjIsSelfDefense(LPOBJ lpObj, int aTargetIndex)
{
	if (!ObjectMaxRange(aTargetIndex))
	{
		return false;
	}

	for (int n = 0; n < MAX_SELF_DEFENSE; n++)
	{
		if (lpObj->SelfDefense[n] >= 0)
		{
			if (lpObj->SelfDefense[n] == aTargetIndex)
			{
				return true;
			}
		}
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_1406A4EE0 (gObjGameClose): the first non-negative entry of the own self-defense list
// (obj+0x95C), 0 when the list is empty
int gObjGetSelfDefenseTarget(LPOBJ lpObj)
{
	for (int n = 0; n < MAX_SELF_DEFENSE; n++)
	{
		if (lpObj->SelfDefense[n] >= 0)
		{
			return lpObj->SelfDefense[n];
		}
	}

	return 0;
}

// S22 IGC.GameServer_R_dump.exe sub_1406A4F10 (gObjGameClose): the first non-negative entry of the list of the users that
// have self-defense against lpObj (obj+0x978, filled by gObjCheckSelfDefense 14066E6DD on the target and cleared by
// gObjTimeCheckSelfDefense 14066E94F). Integration: the port keeps no reverse list, the self-defense lists of the
// connected users give the same set
int gObjGetSelfDefenseAttacker(LPOBJ lpObj)
{
	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		LPOBJ lpUser = &gObj[n];

		if (lpUser->Connected < PLAYER_PLAYING || lpUser->Type != OBJ_USER || n == lpObj->m_Index)
		{
			continue;
		}

		for (int i = 0; i < MAX_SELF_DEFENSE; i++)
		{
			if (lpUser->SelfDefense[i] == lpObj->m_Index)
			{
				return n;
			}
		}
	}

	return 0;
}


// S22 IGC.GameServer_R_dump.exe sub_14066E5C0: self-defense of lpObj against the target. The dump also writes lpObj into the
// reverse list of the target (+0x978), which the port does not keep (gObjGetSelfDefenseAttacker scans the users instead).
// The text 27 goes to each one in his language, in a 128 byte buffer as the dump
// S22 IGC.GameServer_R_dump.exe sub_14066E5C0: seven slots, QWORD deadline and last-new-defense clock in milliseconds.
// Local correction: incoming defense is derived from forward lists, avoiding the original reverse[attacker_slot] collision at14066E6DD.
void gObjCheckSelfDefense(LPOBJ lpObj, int aTargetIndex)
{
	if (!ObjectMaxRange(aTargetIndex))
	{
		return;
	}

	LPOBJ lpTarget = &gObj[aTargetIndex];

	if (lpTarget->m_PK_Level > 4)
	{
		return;
	}

	for (int n = 0; n < MAX_SELF_DEFENSE; n++)
	{
		if (lpTarget->SelfDefense[n] >= 0)
		{
			if (lpTarget->SelfDefense[n] == lpObj->m_Index)
			{
				return;
			}
		}
	}

	int blank = -1;

	for (int n = 0; n < MAX_SELF_DEFENSE; n++)
	{
		if (lpObj->SelfDefense[n] >= 0)
		{
			if (lpObj->SelfDefense[n] == aTargetIndex)
			{
				lpObj->SelfDefenseTime[n] = GetTickCount64() + 60000;
				return;
			}
		}
		else
		{
			blank = n;
		}
	}

	if (blank < 0)
	{
		g_Log.Add("Self-defense count exceeds");
		return;
	}

	lpObj->MySelfDefenseTime = GetTickCount64();
	lpObj->SelfDefense[blank] = aTargetIndex;
	lpObj->SelfDefenseTime[blank] = GetTickCount64() + 60000;

	char szTemp[128];

	wsprintf(szTemp, Lang.GetText(lpObj->m_iLangID, 27), lpObj->Name, lpTarget->Name);
	GSProtocol.GCServerMsgStringSend(szTemp, lpObj->m_Index, 1);

	wsprintf(szTemp, Lang.GetText(lpTarget->m_iLangID, 27), lpObj->Name, lpTarget->Name);
	GSProtocol.GCServerMsgStringSend(szTemp, aTargetIndex, 1);

	g_Log.Add("[%s][%s] Set SelfDefence [%s][%s]", lpObj->AccountID, lpObj->Name, lpTarget->AccountID, lpTarget->Name);
}




// S22 IGC.GameServer_R_dump.exe sub_14066E810: the text 28 goes to each one in his own language (14066E883 / 14066E8CE) in a 128 byte
// buffer; the dump also clears the reverse list of the attacker (+0x978), which the port does not keep (gObjGetSelfDefenseAttacker)
// S22 IGC.GameServer_R_dump.exe sub_14066E810: strict now64 > deadline, two localized notices, seven entries.
// Local corrections: validate stale indices before binding; derive incoming links instead of clearing another attacker's reverse slot at14066E94F.
void gObjTimeCheckSelfDefense(LPOBJ lpObj)
{
	char szTemp[128];

	for (int n = 0; n < MAX_SELF_DEFENSE; n++)
	{
		int iTargetIndex = lpObj->SelfDefense[n];

		if (iTargetIndex < 0)
		{
			continue;
		}

		if (ObjectMaxRange(iTargetIndex) == FALSE)
		{
			lpObj->SelfDefense[n] = -1;
			continue;
		}

		if (GetTickCount64() <= lpObj->SelfDefenseTime[n])
		{
			continue;
		}

		LPOBJ lpTarget = &gObj[iTargetIndex];

		wsprintf(szTemp, Lang.GetText(lpObj->m_iLangID, 28), lpObj->Name);
		GSProtocol.GCServerMsgStringSend(szTemp, lpObj->m_Index, 1);
		wsprintf(szTemp, Lang.GetText(lpTarget->m_iLangID, 28), lpObj->Name);
		GSProtocol.GCServerMsgStringSend(szTemp, iTargetIndex, 1);

		g_Log.Add("[%s][%s] ReSet SelfDefence [%s][%s]", lpObj->AccountID, lpObj->Name, lpTarget->AccountID, lpTarget->Name);
		lpObj->SelfDefense[n] = -1;
	}
}




// S22 IGC.GameServer_R_dump.exe sub_14066E9B0 (11 arguments): signed64 fixed damage; RFAttack = hit index, HitCount = hits of the skill, iAttackType = monster skill element;
// byPentagramAttack is local (no pentagram on fixed damage, CoreMagriffi)
BOOL gObjAttack(LPOBJ lpObj, LPOBJ lpTargetObj, CMagicInf * lpMagic, BOOL magicsend, BYTE MSBFlag, INT64 AttackDamage, BOOL bCombo, BYTE RFAttack, BYTE byReflect, BYTE byPentagramAttack, BYTE HitCount, int iAttackType)
{
	return gclassObjAttack.Attack(lpObj, lpTargetObj, lpMagic, magicsend, MSBFlag, AttackDamage, bCombo, RFAttack, byReflect, byPentagramAttack, HitCount, iAttackType);
}

void gObjMonsterExpDivision(LPOBJ lpMonObj, LPOBJ lpObj, int AttackDamage, int MSBFlag)
{
	gObjMonsterHitDamageUserDel(lpMonObj);
	lpMonObj->MonsterMoneyDrop = 0;

	int tObjNum;
	UINT64 exp;
	UINT64 nDropZen = 0;
	LPOBJ lpTargetObj;

	for(int n = 0; n < MAX_ST_HIT_DAMAGE;n++)
	{
		if(lpMonObj->sHD[n].number >= 0)
		{
			tObjNum = lpMonObj->sHD[n].number;
			lpTargetObj = &gObj[tObjNum];

			if(lpMonObj->sHD[n].HitDamage > 0)
			{
				bool bSendExp = 1;

				exp = gObjMonsterExpSingle(lpTargetObj,lpMonObj,(int)lpMonObj->sHD[n].HitDamage,lpMonObj->MaxLife,bSendExp, nDropZen);

				if(exp > 0)
				{
					if(bSendExp == 1)
					{
						if(lpTargetObj->m_Index == lpObj->m_Index)
						{
							if(g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj))
							{
								GSProtocol.GCKillPlayerMasterExpSend(lpTargetObj->m_Index,lpMonObj->m_Index,exp,AttackDamage,MSBFlag);
							}

							else
							{
								GSProtocol.GCKillPlayerExpSend(lpTargetObj->m_Index,lpMonObj->m_Index,exp,AttackDamage,MSBFlag);
							}
						}
					}
				}

				if (g_ItemDropControl.IsZenDropActive(lpMonObj->MapNumber) == true)
				{
					DWORD dwZenDropMoney = g_ItemDropControl.GetZenAmount(lpMonObj->MapNumber, lpMonObj->Level);

					if (dwZenDropMoney > 0)
					{
						lpMonObj->MonsterMoneyDrop = dwZenDropMoney;
					}
				}

				else
				{
					lpMonObj->MonsterMoneyDrop = nDropZen;
				}

				if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,76) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
					lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,76) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
				{
					lpMonObj->MonsterMoneyDrop *= 1.5;
				}

				else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,77) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
					lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,77) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
				{
					lpMonObj->MonsterMoneyDrop *= 1.5;
				}

				else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,78) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
					lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,78) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
				{
					lpMonObj->MonsterMoneyDrop *= 1.5;
				}

				else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,166) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
					lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,166) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
				{
					lpMonObj->MonsterMoneyDrop *= 1.5;
				}

				else if (lpObj->pInventory[8].IsItem() == TRUE && lpObj->pInventory[8].m_Type == ITEMGET(13, 106) && lpObj->pInventory[8].m_Durability > 0.0)
				{
					lpMonObj->MonsterMoneyDrop *= 1.5;
				}
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14066EB40: prune expired hit contributors, group their signed64 damage and distribute experience; DS point at14066F3E8..14066F42E.
void gObjMonsterExpDivisionRenewal(LPOBJ lpMonObj, LPOBJ lpObj, int AttackDamage, int MSBFlag)
{
	gObjMonsterHitDamageUserDel(lpMonObj);

	_stHitPartyInfo stHitParty[40];

	bool bSendExp;
	bool bIsPartyDamage = false;
	UINT64 nDropZen = 0;

	for (int n = 0; n < MAX_ST_HIT_DAMAGE; n++)
	{
		if (lpMonObj->sHD[n].number >= 0)
		{
			int iHitterIndex = lpMonObj->sHD[n].number;

			if (ObjectMaxRange(iHitterIndex) == false)
			{
				continue;
			}

			LPOBJ lpHitter = &gObj[iHitterIndex];

			bool bFindPartySlot = false;
			int nZeroIndex = -1;
			bool bIsFindZeroIndex = false;

			if (g_ConfusionStone.CanGetExp(lpMonObj, lpHitter) == false)	// ConfusionStone.xml GiveExpMode
			{
				continue;
			}

			if (lpHitter->PartyNumber < 0)
			{
				bSendExp = true;
				UINT64 nTempDropZen = gObjMonsterExpSingleRenewal(lpHitter, lpMonObj, lpMonObj->sHD[n].HitDamage, (INT64)lpMonObj->MaxLife, bSendExp, AttackDamage, MSBFlag);	// dump 14066EF60

				if (lpObj->m_Index == lpMonObj->TargetNumber)
				{
					nDropZen = nTempDropZen;
				}
			}

			else
			{
				for (int k = 0; k < 40; k++)
				{
					if (stHitParty[k].nPartyNumber == lpHitter->PartyNumber)
					{
						stHitParty[k].nHitDamage += lpMonObj->sHD[n].HitDamage;
						stHitParty[k].nPartyNumber = lpHitter->PartyNumber;
						bFindPartySlot = true;
					}

					if (stHitParty[k].nPartyNumber == -1)
					{
						if (bIsFindZeroIndex == false)
						{
							nZeroIndex = k;
							bIsFindZeroIndex = true;
						}
					}
				}

				if (bFindPartySlot == false)
				{
					if (nZeroIndex >= 0 && nZeroIndex < MAX_ST_HIT_DAMAGE)
					{
						stHitParty[nZeroIndex].nHitDamage = lpMonObj->sHD[n].HitDamage;
						stHitParty[nZeroIndex].nPartyNumber = lpHitter->PartyNumber;
					}
				}

				bIsPartyDamage = true;
			}
		}
	}

	if (bIsPartyDamage)
	{
		for (int i = 0; i < 40; i++)
		{
			if (stHitParty[i].nPartyNumber >= 0)
			{
				UINT64 nTempDropZen = gObjExpPartyRenewal(stHitParty[i].nPartyNumber, lpObj->m_Index, lpMonObj, stHitParty[i].nHitDamage, (INT64)lpMonObj->MaxLife, MSBFlag, AttackDamage);	// dump 14066EFE7

				if (nTempDropZen > 0)
				{
					nDropZen = nTempDropZen;
				}
			}
		}
	}

	if (lpMonObj->Type == OBJ_MONSTER)
	{
		if (g_ItemDropControl.IsZenDropActive(lpMonObj->MapNumber) == true)
		{
			DWORD dwZenDropMoney = g_ItemDropControl.GetZenAmount(lpMonObj->MapNumber, lpMonObj->Level);

			if (dwZenDropMoney > 0)
			{
				lpMonObj->MonsterMoneyDrop = dwZenDropMoney;
			}
		}

		else
		{
			lpMonObj->MonsterMoneyDrop = nDropZen;
		}

		if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,76) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			(lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,76) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE))
		{
			lpMonObj->MonsterMoneyDrop *= 1.5;
		}

		if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,77) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			(lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,77) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE))
		{
			lpMonObj->MonsterMoneyDrop *= 1.5;
		}

		if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,78) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			(lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,78) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE))
		{
			lpMonObj->MonsterMoneyDrop *= 1.5;
		}
	}

	// S22 14066F3E8..14066F42E: the killer's DS integration point belongs to this distribution.
	if (DS_MAP_RANGE(lpObj->MapNumber))
	{
		g_EventMapPoint.AddPoint(lpObj->m_Index, EVENTMAP_POINT_DEVILSQUARE, 1);
	}
}



UINT64 gObjMonsterExpSingle(LPOBJ lpObj, LPOBJ lpTargetObj, int dmg, int tot_dmg, bool& bSendExp, UINT64& nDropZen)
{
	if(lpObj->Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red, "[ERROR] lpObj->Type != OBJ_USER (%s)(%d)", __FILE__, __LINE__);
		return 0;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE) // exp is disabled on BattleCore
	{
		return 0;
	}

	if (g_MasterLevelSkillTreeSystem.CheckMLGetExp(lpObj, lpTargetObj) == FALSE)
	{
		bSendExp = false;
		return 0;
	}

	if(DS_MAP_RANGE(lpObj->MapNumber))
	{
		nDropZen = g_DevilSquare.gObjMonsterExpSingle(lpObj,lpTargetObj,dmg,tot_dmg);
		return nDropZen;
	}

	UINT64 exp;
	UINT64 maxexp = 0;

	int level = (lpTargetObj->Level+25)*lpTargetObj->Level/3;
	int userlevel = lpObj->Level;
	
	if (g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) == TRUE)
	{
		userlevel += lpObj->m_PlayerData->MasterLevel;
	}

	if((lpTargetObj->Level+10) < userlevel)
	{
		level = level*(lpTargetObj->Level+10)/userlevel;
	}

	if(lpTargetObj->Level >= 65)
	{
		level += (lpTargetObj->Level-64)*(lpTargetObj->Level/4);
	}

	if(level > 0)
	{
		maxexp = level/2;
	}

	else
	{
		level = 0;
	}

	if(maxexp < 1)
	{
		exp = level;
	}
	else
	{
		exp = maxexp / 2 + level;
	}

	exp = dmg * exp / tot_dmg;

	if (BC_MAP_RANGE(lpObj->MapNumber))
	{
		exp = exp * 50 / 100;
	}

	if(CC_MAP_RANGE(lpObj->MapNumber))
	{
		exp *= g_ChaosCastle.GetExperienceBonus(lpObj->m_cChaosCastleIndex);
	}

	UINT64 dwDefaultExp = exp;
	nDropZen = exp;

	exp = (UINT64)((float)exp * (float)g_ExpManager.GetUserExpRate(lpObj));	// dump 14066F64A..14066F8D8 (majestic / master / normal: ExpSystemCalc with VIP, BonusEvent, MapAttribute, misc)

	if (g_CrywolfSync.GetOccupationState() == 1 && g_CrywolfSync.GetApplyPenalty() == TRUE)
	{
		exp =  (exp * g_CrywolfSync.GetGettingExpPenaltyRate()) / 100;
	}

	if (DG_MAP_RANGE(lpObj->MapNumber))
	{
		exp *= g_ExpManager.GetDoppelGangerExpRate(lpObj);	// dump 140670771: majestic / master / normal rate
	}

	if (exp > 0)
	{
		CheckItemOptForGetExpExRenewal(lpObj, lpTargetObj, exp, dwDefaultExp, false);

		// the experience is added by gObjLevelUp / MasterLevelUp (dump 14066884B / 140527C9D)

		if (gObjLevelUp(lpObj, exp, lpTargetObj->Class, "Single") == 0)
		{
			bSendExp = 0;
		}
	}

	return exp;
}

// S22 base experience of a monster: FormulaData type 0, formula 0 (TotalLevel, TotalLevel, ExpLevel, TotalLevel) while the
// character level is not above the monster level, formula 1 (ExpLevel, TotalLevel, ExpLevel, TotalLevel) above, formula 5 when
// the truncated result is not positive, its result as it is (dump sub_14066F450 14066F57F, party 14067014B; a result below 0
// gives 0 here, the dump goes on with a negative exp that gains nothing)
UINT64 gObjGetMonsterBaseExp(int iTotalLevel, LPOBJ lpMonObj)
{
	int iExpLevel = (lpMonObj->m_iExpLevel > 0) ? lpMonObj->m_iExpLevel : lpMonObj->Level * 4;
	double dExp = 0.0;
	bool bResult;

	if (iTotalLevel <= lpMonObj->Level)
	{
		double dArgs[4] = { (double)iTotalLevel, (double)iTotalLevel, (double)iExpLevel, (double)iTotalLevel };
		bResult = g_FormulaData.GetValue(FORMULA_TYPE_EXP, 0, dArgs, 4, dExp);
	}
	else
	{
		double dArgs[4] = { (double)iExpLevel, (double)iTotalLevel, (double)iExpLevel, (double)iTotalLevel };
		bResult = g_FormulaData.GetValue(FORMULA_TYPE_EXP, 1, dArgs, 4, dExp);
	}

	if (bResult == false)	// no FormulaData.xml: the 9.5 renewal formula
	{
		int iMonsterLevel = lpMonObj->Level * 4;
		int iLevel = (iTotalLevel > iMonsterLevel) ? iMonsterLevel : iTotalLevel;
		dExp = (15 * iLevel) + (15 * iTotalLevel) * 0.3 / 200.0 * (iMonsterLevel - iTotalLevel);
	}

	INT64 i64Exp = (INT64)dExp;

	if (i64Exp <= 0)
	{
		double dArgs[2] = { (double)iTotalLevel, (double)iExpLevel };

		if (g_FormulaData.GetValue(FORMULA_TYPE_EXP, 5, dArgs, 2, dExp) == false)	// no FormulaData.xml
		{
			dExp = 1.0;
		}

		i64Exp = (INT64)dExp;
	}

	return (i64Exp > 0) ? (UINT64)i64Exp : 0;
}

// iAttackDamage / iMSBFlag: the damage and the MSB flag of the kill, shown in the 9C packet (dump 14066FC44)
// dmg / tot_dmg: the INT64 damage of the hit table and the MaxLife of the monster (dump 14066F5AA)
UINT64 gObjMonsterExpSingleRenewal(LPOBJ lpObj, LPOBJ lpTargetObj, INT64 dmg, INT64 tot_dmg, bool &bSendExp, int iAttackDamage, int iMSBFlag)
{
	if (!lpObj || !lpTargetObj)
	{
		return 0;
	}

	if (lpObj->Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red, "[ERROR] lpObj->Type != OBJ_USER (%s)(%d)", __FILE__, __LINE__);
		return 0;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE) // exp is disabled on BattleCore
	{
		return 0;
	}

	UINT64 nExp = 0;
	int nTotalLevel = lpObj->Level + lpObj->m_PlayerData->MasterLevel;
	int nMonsterLevel = lpTargetObj->Level;

	if (g_MasterLevelSkillTreeSystem.CheckMLGetExp(lpObj, lpTargetObj) == FALSE)
	{
		bSendExp = false;
		return 0;
	}

	nExp = gObjGetMonsterBaseExp(nTotalLevel, lpTargetObj);

	if (dmg > tot_dmg)
	{
		dmg = tot_dmg;
	}

	nExp = dmg * nExp / tot_dmg;

	if (BC_MAP_RANGE(lpObj->MapNumber))
	{
		nExp = nExp * 50 / 100;
	}

	UINT64 dwDefaultExp = nExp;
	UINT64 nDropZen = nExp;

	nExp = (UINT64)((float)nExp * (float)g_ExpManager.GetUserExpRate(lpObj));	// dump 14066F64A..14066F8D8 (majestic / master / normal: ExpSystemCalc with VIP, BonusEvent, MapAttribute, misc)

	if (g_CrywolfSync.GetOccupationState() == 1 && g_CrywolfSync.GetApplyPenalty() == TRUE)
	{
		nExp = (nExp * g_CrywolfSync.GetGettingExpPenaltyRate()) / 100;
	}

	if (nExp > 0)
	{
		CheckItemOptForGetExpExRenewal(lpObj, lpTargetObj, nExp, dwDefaultExp, false);
		nExp = g_MapPenalty.CalcExp(lpObj, lpTargetObj, nExp);	// MapPenalty.xml ExpPenaltyCalc after the item bonuses (dump 14066F9D9, audit fix: was before the rate)
		g_HuntingRecord.LevelUpExp(lpObj, lpTargetObj->Class, nExp, dwDefaultExp);	// dump 14066F450 -> 14043C530
		g_Labyrinth.LevelUpExp(lpObj, nExp);

		// the experience is added by gObjLevelUp / MasterLevelUp (dump 14066884B / 140527C9D)

		if (gObjLevelUp(lpObj, nExp, lpTargetObj->Class, "Single") == 0)
		{
			bSendExp = 0;
		}
	}

	if (bSendExp)
	{
		GSProtocol.GCKillPlayerMasterExpSend(lpObj->m_Index, lpTargetObj->m_Index, nExp, iAttackDamage, iMSBFlag, nExp - dwDefaultExp, dwDefaultExp);
	}

	return nDropZen;
}

void gObjExpParty(LPOBJ lpObj, LPOBJ lpTargetObj, int AttackDamage, int MSBFlag)
{
	if (DS_MAP_RANGE(lpObj->MapNumber))
	{
		g_DevilSquare.gObjExpParty(lpObj, lpTargetObj, AttackDamage, MSBFlag);
		return;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE) // exp is disabled on BattleCore
	{
		return;
	}

	UINT64 exp;
	UINT64 maxexp = 0;
	UINT64 totalexp;
	int level = (lpTargetObj->Level + 25)*lpTargetObj->Level / 3;
	int number;
	int partynum = lpObj->PartyNumber;
	int totallevel = 0;
	int partylevel;
	int partycount;
	int dis[5];
	int viewplayer = 0;
	int viewpercent = 100;
	int bApplaySetParty = 0;
	BYTE bCheckSetParty[MAX_TYPE_PLAYER];
	int toplevel = 0;

	// dump gObjExpParty 14066FD63: Common.ini PartyMaxLevelGap, a member on the map of the monster whose level + master level is
	// more than the gap below the one of another member on that map gets no exp and does not count for the party (level, set party).
	// The dump also excludes the higher member of the pair, which leaves the whole party without exp: only the lower one is excluded
	bool bLevelGapExcluded[MAX_USER_IN_PARTY] = { false };
	int iMaxLevelGap = g_ConfigRead.data.common.PartyMaxLevelGap;

	if (iMaxLevelGap > 0 && ObjectMaxRange(partynum))
	{
		for (int i = 0; i < MAX_USER_IN_PARTY; i++)
		{
			int iMember = gParty.m_PartyS[partynum].Number[i];

			if (iMember < 0 || gObj[iMember].Connected != PLAYER_PLAYING || gObj[iMember].MapNumber != lpTargetObj->MapNumber)
			{
				continue;
			}

			for (int j = 0; j < MAX_USER_IN_PARTY; j++)
			{
				int iOther = gParty.m_PartyS[partynum].Number[j];

				if (iOther < 0 || iOther == iMember || gObj[iOther].Connected != PLAYER_PLAYING || gObj[iOther].MapNumber != lpTargetObj->MapNumber)
				{
					continue;
				}

				int iGap = (gObj[iMember].Level + gObj[iMember].m_PlayerData->MasterLevel) - (gObj[iOther].Level + gObj[iOther].m_PlayerData->MasterLevel);

				if (iGap < -iMaxLevelGap)
				{
					bLevelGapExcluded[i] = true;
					break;
				}
			}
		}
	}

	for (int n = 0; n < MAX_USER_IN_PARTY; n++)
	{
		number = gParty.m_PartyS[partynum].Number[n];

		if (bLevelGapExcluded[n] == true)	// Common.ini PartyMaxLevelGap
		{
			continue;
		}

		if (number >= 0)
		{
			LPOBJ lpPartyObj = &gObj[number];

			int dis = gObjCalDistance(lpTargetObj, lpPartyObj); //Season 2.5 add-on

			if (dis <= g_ExpManager.GetPartyExpGainRange()) //Season 2.5 add-on
			{
				if (lpPartyObj->Level > toplevel)
				{
					toplevel = lpPartyObj->Level;
				}
			}

			if (dis <= g_ExpManager.GetPartyExpGainRange()) //Season 3.0 add-on
			{
				if (lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel > toplevel)
				{
					toplevel = lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel;
				}
			}
		}
	}

	if (!ObjectMaxRange(partynum))
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return;
	}

	memset(bCheckSetParty, 0, sizeof(bCheckSetParty));

	partycount = gParty.m_PartyS[partynum].Count;

	for (int n = 0; n < MAX_USER_IN_PARTY; n++)
	{
		number = gParty.m_PartyS[partynum].Number[n];

		if (bLevelGapExcluded[n] == true)	// Common.ini PartyMaxLevelGap
		{
			continue;
		}

		if (number >= 0)
		{
			LPOBJ lpPartyObj = &gObj[number];

			if (lpTargetObj->MapNumber == lpPartyObj->MapNumber)
			{
				dis[n] = gObjCalDistance(lpTargetObj, &gObj[number]);

				if (dis[n] <= g_ExpManager.GetPartyExpGainRange())
				{
					lpPartyObj = &gObj[number];

					if (toplevel >= (lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel + 200))
					{
						totallevel += lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel + 200;
					}
					else
					{
						totallevel += lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel;
					}
					viewplayer += 1;
					bCheckSetParty[lpPartyObj->Class] = 1;
				}
			}
		}
	}

	if ((bCheckSetParty[0] != 0 && bCheckSetParty[1] != 0 && bCheckSetParty[2] != 0) ||
		(bCheckSetParty[3] != 0 && bCheckSetParty[4] != 0 && bCheckSetParty[5] != 0) ||
		(bCheckSetParty[4] != 0 && bCheckSetParty[5] != 0 && bCheckSetParty[6] != 0) ||
		(bCheckSetParty[0] != 0 && bCheckSetParty[2] != 0 && bCheckSetParty[7] != 0))
	{
		bApplaySetParty = 1;
	}

	if (viewplayer > 1)
	{
		if (bApplaySetParty != 0)
		{
			if (viewplayer == 3)
			{
				viewpercent = gSetPartyExp3;
			}
			else if (viewplayer == 4)
			{
				viewpercent = gSetPartyExp4;
			}
			else if (viewplayer >= 5)
			{
				viewpercent = gSetPartyExp5;
			}
			else
			{
				viewpercent = gSetPartyExp2;
			}
		}
		else
		{
			if (viewplayer == 2)
			{
				viewpercent = gPartyExp2;
			}
			else if (viewplayer == 3)
			{
				viewpercent = gPartyExp3;
			}
			else if (viewplayer == 4)
			{
				viewpercent = gPartyExp4;
			}
			else if (viewplayer >= 5)
			{
				viewpercent = gPartyExp5;
			}
			else
			{
				viewpercent = gPartyExp1;
			}
		}

		partylevel = totallevel / viewplayer;
	}
	else
	{
		partylevel = totallevel;
	}

	if ((lpTargetObj->Level + 10) < partylevel)
	{
		level = level * (lpTargetObj->Level + 10) / partylevel;
	}

	if (lpTargetObj->Level >= 65)
	{
		level = level + (lpTargetObj->Level - 64)*(lpTargetObj->Level / 4);
	}

	if (level > 0)
	{
		maxexp = level / 2;
	}
	else
	{
		level = 0;
	}

	if (maxexp < 1)
	{
		totalexp = level;
	}
	else
	{
		totalexp = maxexp / 2 + level;
	}

	if (lpTargetObj->Type == OBJ_MONSTER)
	{
		if (g_ItemDropControl.IsZenDropActive(lpTargetObj->MapNumber) == true)
		{
			DWORD dwZenDropMoney = g_ItemDropControl.GetZenAmount(lpTargetObj->MapNumber, lpTargetObj->Level);
			
			if (dwZenDropMoney > 0)
			{
				lpTargetObj->MonsterMoneyDrop = dwZenDropMoney;
			}
		}

		else
		{
			lpTargetObj->MonsterMoneyDrop = totalexp;
		}

		if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,76) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,76) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
		{
			lpTargetObj->MonsterMoneyDrop *= 1.5;
		}

		else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,77) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,77) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
		{
			lpTargetObj->MonsterMoneyDrop *= 1.5;
		}

		else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13,78) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13,78) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
		{
			lpTargetObj->MonsterMoneyDrop *= 1.5;
		}

		else if ((lpObj->pInventory[10].IsItem() == TRUE && lpObj->pInventory[10].m_Type == ITEMGET(13, 166) && lpObj->pInventory[10].IsPeriodItemExpire() == FALSE) ||
			lpObj->pInventory[11].IsItem() == TRUE && lpObj->pInventory[11].m_Type == ITEMGET(13, 166) && lpObj->pInventory[11].IsPeriodItemExpire() == FALSE)
		{
			lpTargetObj->MonsterMoneyDrop *= 1.5;
		}
	}

	for (int n = 0; n < MAX_USER_IN_PARTY; n++)
	{
		number = gParty.m_PartyS[partynum].Number[n];

		if (bLevelGapExcluded[n] == true)	// Common.ini PartyMaxLevelGap
		{
			continue;
		}

		if (number >= 0)
		{
			LPOBJ lpPartyObj = &gObj[number];

			if (lpTargetObj->MapNumber == lpPartyObj->MapNumber && dis[n] <= g_ExpManager.GetPartyExpGainRange())
			{
				UINT64 mymaxexp;

				if (!g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpPartyObj))
				{
					mymaxexp = gLevelExperience[lpPartyObj->Level];
				}

				else
				{
					mymaxexp = lpPartyObj->m_PlayerData->MasterNextExp;
				}

				exp = (totalexp * viewpercent * (lpPartyObj->Level + lpPartyObj->m_PlayerData->MasterLevel)) / totallevel / 100;

				if (g_MasterLevelSkillTreeSystem.CheckMLGetExp(lpPartyObj, lpTargetObj) == FALSE)
				{
					exp = 0;
				}

				if (BC_MAP_RANGE(lpPartyObj->MapNumber))
				{
					exp = exp * 50 / 100;
				}

				if (exp > mymaxexp)
				{
					exp = mymaxexp;
				}

				if (lpPartyObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER)
				{
					exp = 0;
				}

				UINT64 dwDefaultExp = exp;

				exp = (UINT64)((float)exp * (float)g_ExpManager.GetUserExpRate(lpPartyObj));	// dump 14066F64A..14066F8D8 (majestic / master / normal: ExpSystemCalc with VIP, BonusEvent, MapAttribute, misc)

				if (g_CrywolfSync.GetOccupationState() == 1 && g_CrywolfSync.GetApplyPenalty() == TRUE)
				{
					exp = (exp * g_CrywolfSync.GetGettingExpPenaltyRate()) / 100;
				}

				if (DG_MAP_RANGE(lpPartyObj->MapNumber))
				{
					exp *= g_ExpManager.GetDoppelGangerExpRate(lpPartyObj);	// dump 140670771: majestic / master / normal rate
				}

				if (exp > 0)
				{
					CheckItemOptForGetExpExRenewal(lpPartyObj, lpTargetObj, exp, dwDefaultExp, false);
					g_HuntingRecord.LevelUpExp(lpPartyObj, lpTargetObj->Class, exp, dwDefaultExp);	// dump 14066FC80 -> 14043C530

					// the experience is added by gObjLevelUp / MasterLevelUp (dump 14066884B / 140527C9D)

					if (gObjLevelUp(lpPartyObj, exp, lpTargetObj->Class, "Party") == 0)
					{
						continue;
					}

					GSProtocol.GCKillPlayerMasterExpSend(lpPartyObj->m_Index, lpTargetObj->m_Index, exp, AttackDamage, MSBFlag, exp - dwDefaultExp, dwDefaultExp);
				}
			}
		}
	}
}

// S22 party experience (dump 14066FC80): AttackDamage is the damage of the party, iLastAttackDamage the damage of the kill,
// shown in the 9C packet of the last attacker only
UINT64 gObjExpPartyRenewal(int nPartyNumber, int nLastAttackUserIndex, LPOBJ lpTargetObj, INT64 AttackDamage, INT64 nTotalDamage, int MSBFlag, int iLastAttackDamage)
{
	if (lpTargetObj == NULL)
	{
		return 0;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE) // exp is disabled on BattleCore
	{
		return 0;
	}

	int nMonsterLevel = lpTargetObj->Level;
	bool bApplaySetParty = 0;
	int nNumber = 0;
	int nTotalLevel = 0;
	int nTopLevel = 0;
	int nPartyCount = 0;
	int nViewPlayer = 0;
	UINT64 nDropZen = 0;
	UINT64 nTempExp = 0;
	std::vector<int> vtPartyClass;
	int dis[5];

	if (!lpTargetObj)
	{
		return 0;
	}

	if (!ObjectMaxRange(nPartyNumber))
	{
		return 0;
	}

	// dump 14066FDF5: Common.ini [General] BlockPartySameIP, the members of the IP of the killer leave the party (text 828)
	if (g_ConfigRead.data.common.BlockPartySameIP == true && ObjectMaxRange(nLastAttackUserIndex) && gObj[nLastAttackUserIndex].Type == OBJ_USER &&
		gObj[nLastAttackUserIndex].Connected == PLAYER_PLAYING && gObj[nLastAttackUserIndex].MapNumber == lpTargetObj->MapNumber)
	{
		for (int i = 0; i < MAX_USER_IN_PARTY; i++)
		{
			int iMember = gParty.m_PartyS[nPartyNumber].Number[i];

			if (iMember < 0 || iMember == nLastAttackUserIndex || gObj[iMember].Connected != PLAYER_PLAYING ||
				strcmp(gObj[nLastAttackUserIndex].m_PlayerData->Ip_addr, gObj[iMember].m_PlayerData->Ip_addr) != 0)
			{
				continue;
			}

			PMSG_PARTYDELUSER pDelMsg;
			pDelMsg.Number = i;
			memcpy(pDelMsg.szTargetName, gObj[iMember].Name, MAX_ACCOUNT_LEN + 1);
			bool bMatching = gObj[iMember].m_PlayerData->m_bUsePartyMatching;
			GSProtocol.CGPartyDelUser(&pDelMsg, iMember, bMatching == true ? 1 : 0, bMatching == true ? 2 : 0);
			GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[iMember].m_iLangID, 828), iMember, 1);
		}
	}

	// dump gObjExpPartyRenewal 14066FD63: Common.ini PartyMaxLevelGap (the live party exp; audit fix, it was only in the legacy
	// gObjExpParty). A member on the map of the monster whose level + master level is more than the gap below the one of another
	// member on that map gets no exp and does not count (level, set party). The dump also excludes the higher member of the pair,
	// which leaves the whole pair without exp: only the lower one is excluded, as Common.ini documents
	bool bLevelGapExcluded[MAX_USER_IN_PARTY] = { false };
	int iMaxLevelGap = g_ConfigRead.data.common.PartyMaxLevelGap;

	if (iMaxLevelGap > 0)
	{
		for (int i = 0; i < MAX_USER_IN_PARTY; i++)
		{
			int iMember = gParty.m_PartyS[nPartyNumber].Number[i];

			if (iMember < 0 || gObj[iMember].Connected != PLAYER_PLAYING || gObj[iMember].MapNumber != lpTargetObj->MapNumber)
			{
				continue;
			}

			for (int j = 0; j < MAX_USER_IN_PARTY; j++)
			{
				int iOther = gParty.m_PartyS[nPartyNumber].Number[j];

				if (iOther < 0 || iOther == iMember || gObj[iOther].Connected != PLAYER_PLAYING || gObj[iOther].MapNumber != lpTargetObj->MapNumber)
				{
					continue;
				}

				if ((gObj[iMember].Level + gObj[iMember].m_PlayerData->MasterLevel) - (gObj[iOther].Level + gObj[iOther].m_PlayerData->MasterLevel) < -iMaxLevelGap)
				{
					bLevelGapExcluded[i] = true;
					break;
				}
			}
		}
	}

	for (int n = 0; n < MAX_USER_IN_PARTY; n++)
	{
		nNumber = gParty.m_PartyS[nPartyNumber].Number[n];

		if (nNumber >= 0 && bLevelGapExcluded[n] == false)	// Common.ini PartyMaxLevelGap (dump 140670022)
		{
			if (gObj[nNumber].Connected == PLAYER_PLAYING)
			{
				if (lpTargetObj->MapNumber == gObj[nNumber].MapNumber)
				{
					dis[n] = gObjCalDistance(lpTargetObj, &gObj[nNumber]);

					if (dis[n] <= g_ExpManager.GetPartyExpGainRange())
					{
						LPOBJ lpPartyObj = &gObj[nNumber];

						nViewPlayer++;
						vtPartyClass.push_back(gObj[nNumber].Class);	// dump 14067004A
						nTotalLevel += lpPartyObj->m_PlayerData->MasterLevel + lpPartyObj->Level;

						if (lpPartyObj->m_PlayerData->MasterLevel + lpPartyObj->Level > nTopLevel)
						{
							nTopLevel = lpPartyObj->m_PlayerData->MasterLevel + lpPartyObj->Level;
						}
					}
				}
			}
		}
	}

	nTempExp = gObjGetMonsterBaseExp(nTopLevel, lpTargetObj);

	if (AttackDamage > nTotalDamage)
	{
		AttackDamage = nTotalDamage;
	}

	// dump 14067018F: FormulaData type 0 formula 3 (SoloExp, AttackDamage, TotalDamage)
	double dShareArgs[3] = { (double)nTempExp, (double)AttackDamage, (double)nTotalDamage };
	double dShareExp;

	if (g_FormulaData.GetValue(FORMULA_TYPE_EXP, 3, dShareArgs, 3, dShareExp) == true)
	{
		nTempExp = (dShareExp > 0.0) ? (UINT64)dShareExp : 0;
	}
	else	// no FormulaData.xml
	{
		nTempExp = AttackDamage * nTempExp / nTotalDamage;
	}

	nPartyCount = gParty.m_PartyS[nPartyNumber].Count;
	float fPartyCntAddExp;

	// dump 1406701DF: a set party has at least 3 different classes among the members in range
	std::sort(vtPartyClass.begin(), vtPartyClass.end());

	if (std::unique(vtPartyClass.begin(), vtPartyClass.end()) - vtPartyClass.begin() >= 3)
	{
		bApplaySetParty = true;
	}

	// dump 14067024B / 140670286: ExpSystem.xml PartySetAddExp / PartyRegAddExp by the members in range (gPartyExp* in percent)
	if (bApplaySetParty)
	{
		switch (nViewPlayer)
		{
		case 3:
			fPartyCntAddExp = gSetPartyExp3 / 100.0f;
			break;
		case 4:
			fPartyCntAddExp = gSetPartyExp4 / 100.0f;
			break;
		case 5:
			fPartyCntAddExp = gSetPartyExp5 / 100.0f;
			break;
		default:
			fPartyCntAddExp = gSetPartyExp2 / 100.0f;
			break;
		}
	}

	else
	{
		switch (nViewPlayer)
		{
		case 2:
			fPartyCntAddExp = gPartyExp2 / 100.0f;
			break;
		case 3:
			fPartyCntAddExp = gPartyExp3 / 100.0f;
			break;
		case 4:
			fPartyCntAddExp = gPartyExp4 / 100.0f;
			break;
		case 5:
			fPartyCntAddExp = gPartyExp5 / 100.0f;
			break;
		default:
			fPartyCntAddExp = gPartyExp1 / 100.0f;
			break;
		}
	}

	for (int i = 0; i < MAX_USER_IN_PARTY; i++)
	{
		nNumber = gParty.m_PartyS[nPartyNumber].Number[i];

		if (nNumber >= 0 && bLevelGapExcluded[i] == false)	// Common.ini PartyMaxLevelGap (dump 140670353)
		{
			if (gObj[nNumber].Connected == PLAYER_PLAYING)
			{
				LPOBJ lpPartyObj = &gObj[nNumber];
				int nMemberLevel = lpPartyObj->m_PlayerData->MasterLevel + lpPartyObj->Level;

				if (lpTargetObj->MapNumber == lpPartyObj->MapNumber)
				{
					if (dis[i] <= g_ExpManager.GetPartyExpGainRange())	// dump 14067035E (9.5: < 10)
					{
						UINT64 nExp;

						if (g_MasterLevelSkillTreeSystem.CheckMLGetExp(lpPartyObj, lpTargetObj) == FALSE)
						{
							nExp = 0;
						}

						else
						{
							UINT64 i64MyMaxExp;

							if (!g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpPartyObj))
							{
								i64MyMaxExp = gLevelExperience[lpPartyObj->Level];
							}

							else
							{
								i64MyMaxExp = lpPartyObj->m_PlayerData->MasterNextExp;
							}

							// dump 1406703A1: FormulaData type 0 formula 4 (SoloExp, PartyAddExp, MembLevel, TotalLevel)
							double dMemberArgs[4] = { (double)nTempExp, (double)fPartyCntAddExp, (double)nMemberLevel, (double)nTotalLevel };
							double dMemberExp;

							if (g_FormulaData.GetValue(FORMULA_TYPE_EXP, 4, dMemberArgs, 4, dMemberExp) == true)
							{
								nExp = (dMemberExp > 0.0) ? (UINT64)dMemberExp : 0;
							}
							else	// no FormulaData.xml
							{
								nExp = nTempExp * fPartyCntAddExp * nMemberLevel / nTotalLevel;
							}

							if (BC_MAP_RANGE(lpPartyObj->MapNumber))
							{
								nExp = nExp * 50 / 100;
							}

							if (lpPartyObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER)
							{
								nExp = 0;
							}

							if (g_ConfusionStone.CanGetExp(lpTargetObj, lpPartyObj) == false)	// dump 140670410: ConfusionStone.xml GiveExpMode per member
							{
								nExp = 0;
							}

							UINT64 dwDefaultExp = nExp;

							if (nLastAttackUserIndex == lpPartyObj->m_Index)
							{
								nDropZen = nExp;
							}

							nExp = (UINT64)((float)nExp * (float)g_ExpManager.GetUserExpRate(lpPartyObj));	// dump 14066F64A..14066F8D8 (majestic / master / normal: ExpSystemCalc with VIP, BonusEvent, MapAttribute, misc)

							if (g_CrywolfSync.GetOccupationState() == 1 && g_CrywolfSync.GetApplyPenalty() == TRUE)
							{
								nExp = (nExp * g_CrywolfSync.GetGettingExpPenaltyRate()) / 100;
							}

							if (DG_MAP_RANGE(lpPartyObj->MapNumber))
							{
								nExp *= g_ExpManager.GetDoppelGangerExpRate(lpPartyObj);	// dump 140670771: majestic / master / normal rate
							}

							if (nExp > 0)
							{
								CheckItemOptForGetExpExRenewal(lpPartyObj, lpTargetObj, nExp, dwDefaultExp, false);
								nExp = g_MapPenalty.CalcExp(lpPartyObj, lpTargetObj, nExp);	// MapPenalty.xml ExpPenaltyCalc (dump 1406707F1, audit fix: missing in the party exp)
								g_HuntingRecord.LevelUpExp(lpPartyObj, lpTargetObj->Class, nExp, dwDefaultExp);	// dump 14066FC80 -> 14043C530

								// the experience is added by gObjLevelUp / MasterLevelUp (dump 14066884B / 140527C9D)

								if (gObjLevelUp(lpPartyObj, nExp, lpTargetObj->Class, "Party") == 0)
								{
									continue;
								}
							}

							GSProtocol.GCKillPlayerMasterExpSend(lpPartyObj->m_Index, lpTargetObj->m_Index, nExp, (lpPartyObj->m_Index == nLastAttackUserIndex) ? iLastAttackDamage : 0, MSBFlag, nExp - dwDefaultExp, dwDefaultExp);	// dump 140670929
						}
					}
				}
			}
		}
	}

	return nDropZen;
}

void gObjMonsterDieLifePlus(LPOBJ lpObj, LPOBJ lpTartObj)
{
	if(lpTartObj->Level < 0 || lpTartObj->Level > 255)
	{
		return;
	}

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	lpObj->Life += lpTartObj->Level;

	int iDieLifeValue = g_ItemOptionTypeMng.GetMonsterDieRecoveryValue(false);
	int iDieManaValue = g_ItemOptionTypeMng.GetMonsterDieRecoveryValue(true);

	if(lpObj->MonsterDieGetLife != 0 && iDieLifeValue > 0)
	{
		lpObj->Life += (lpObj->MaxLife + lpObj->AddLife) / iDieLifeValue * lpObj->MonsterDieGetLife;
	}

	if(lpObj->MonsterDieGetMana != 0 && iDieManaValue > 0)
	{
		lpObj->Mana += (lpObj->MaxMana + lpObj->AddMana) / iDieManaValue * lpObj->MonsterDieGetMana;
	}

	if (lpObj->m_PlayerData->m_wSocketOptionMonsterDieGetHp > 0) //season4 add-on
	{
		lpObj->Life += lpObj->m_PlayerData->m_wSocketOptionMonsterDieGetHp;
	}

	if (lpObj->m_PlayerData->m_wSocketOptionMonsterDieGetMana > 0) //season4 add-on
	{
		lpObj->Mana += lpObj->m_PlayerData->m_wSocketOptionMonsterDieGetMana;
	}

	if (lpObj->Class == CLASS_RAGEFIGHTER)
	{
		if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife_Monk > 0.0)
		{
			lpObj->Life = lpObj->Life + ((lpObj->MaxLife + lpObj->AddLife) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife_Monk);
		}
	}

	else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife > 0.0)
	{
		lpObj->Life = lpObj->Life + ((lpObj->MaxLife + lpObj->AddLife) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife);
	}

	if (lpObj->Class == CLASS_RAGEFIGHTER)
	{
		if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana_Monk > 0.0)
		{
			lpObj->Mana = lpObj->Mana + ((lpObj->MaxMana + lpObj->AddMana) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana_Monk);
		}
	}

	else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana > 0.0)
	{
		lpObj->Mana = lpObj->Mana + ((lpObj->MaxMana + lpObj->AddMana) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana);
	}

	if (lpObj->Class == CLASS_RAGEFIGHTER)
	{
		if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD_Monk > 0.0)
		{
			lpObj->iShield = lpObj->iShield + ((lpObj->iMaxShield + lpObj->iAddShield) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD_Monk);
		}
	}

	else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD > 0.0)
	{
		lpObj->iShield = lpObj->iShield + ((lpObj->iMaxShield + lpObj->iAddShield) / lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD);
	}
	
	if(lpObj->Life > (lpObj->MaxLife + lpObj->AddLife))
	{
		lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
	}

	if(lpObj->iShield > (lpObj->iMaxShield + lpObj->iAddShield))
	{
		lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;
	}

	GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);

	if(lpObj->MonsterDieGetMana != 0 || lpObj->m_PlayerData->m_wSocketOptionMonsterDieGetMana != 0 || lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana != 0.0 ||
		lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana_Monk != 0.0)
	{
		if(lpObj->Mana > (lpObj->MaxMana + lpObj->AddMana))
		{
			lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
		}

		GSProtocol.GCManaSend(lpObj->m_Index,lpObj->Mana,255,0,lpObj->BP);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140670B20: damage is signed64 through hit history and boss score.
// Damage/SD packets, hunting/labyrinth and experience death-blow display use the original lowDWORD boundary; SD and flags stay32.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_140670B20: final reward dispatch at140672483..1406724FE; BattleCore exclusion, positive ExpLevel and shared Renewal distribution.
void gObjLifeCheck(LPOBJ lpTargetObj, LPOBJ lpObj, INT64 AttackDamage, int DamageSendType, int MSBFlag, int MSBDamage, WORD Skill, int iShieldDamage, int iElementalDamage)
{
	if (lpObj->Connected < PLAYER_PLAYING)
	{
		return;
	}

	if (ATTRIBUTE_RANGE(lpObj->m_Attribute) || ATTRIBUTE_RANGE(lpTargetObj->m_Attribute))
	{
		return;
	}

	if (lpObj->Class == 689) // Uruk Mountain Traps
	{
		return;
	}

	LPOBJ lpCallObj = lpObj;

	if (lpObj->Type == OBJ_MONSTER)
	{
		if (lpObj->m_RecallMon >= 0 && ObjectMaxRange(lpObj->m_RecallMon) == true)
		{
			lpCallObj = &gObj[lpObj->m_RecallMon];
		}

		// dump 140670BF5: the caster of a skill object (Angel Homunculus, Confusion Stone, ...) is the attacker
		if (lpObj->m_iSkillSummonOwner >= 0 && ObjectMaxRange(lpObj->m_iSkillSummonOwner) == true)
		{
			lpCallObj = &gObj[lpObj->m_iSkillSummonOwner];
		}
	}

	// dump 140670C3D: the damage the hit table records (gObjMonsterSetHitDamage output, what is left of MaxLife after the
	// recorded damage), added to the EvoMon damage score of the death blow and of a sent hit
	INT64 i64HitDamage = 0;

	if (AttackDamage != 0 && lpTargetObj->Type == OBJ_MONSTER)
	{
		if (lpTargetObj->m_RecallMon >= 0)
		{
			GSProtocol.GCRecallMonLife(lpTargetObj->m_RecallMon, lpTargetObj->MaxLife, lpTargetObj->Life);
		}

		gObjMonsterSetHitDamage(lpTargetObj, lpCallObj->m_Index, AttackDamage, i64HitDamage);
	}

	// dump 140670C6C: every hit (1402C5B20 keeps only the damage of a player to a boss)
	if (lpCallObj->MapNumber == BOSSBATTLE_MAP && lpTargetObj->MapNumber == BOSSBATTLE_MAP)
	{
		g_BossBattleEvent.OnDamage(lpCallObj->m_Index, lpTargetObj->m_Index, AttackDamage);
	}

	if (lpTargetObj->Life <= 0 && lpTargetObj->Live != 0)
	{
		// dump 140670C96: the death blow ignores DamageSendType; a MSBDamage with 0x10/0x20 is sent as 0x20
		if ((MSBDamage & 0x30) != 0)
		{
			MSBDamage = (MSBDamage & ~0x10) | 0x20;
		}

		if (iElementalDamage != 0) // dump 140670CC6: the elemental packet carries the element in MSBDamage, the kill counts no damage
		{
			GSProtocol.GCElementalDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBDamage, 0);
			AttackDamage = 0;
		}
		else // dump 140670CF6
		{
			GSProtocol.GCDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBFlag, MSBDamage, iShieldDamage, 0);
		}

		if (lpTargetObj->Type == OBJ_MONSTER && AttackDamage > 0) // dump 140670D17: the hunting record of the death blow (GCDamageSend counts it too)
		{
			g_HuntingRecord.AddNormalDamage(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage);

			// dump 140670D1C: the labyrinth damage mission of the death blow (GCDamageSend counts it too)
			if (IsInstanceSystemServer() == TRUE && IsLabyrinthInstanceMap(lpCallObj->MapNumber) == true && lpCallObj->Type == OBJ_USER)
			{
				g_Labyrinth.CheckPlayMission(lpCallObj->m_Index, (int)AttackDamage, LAB_MISSION_DAMAGE);

				if (lpTargetObj->Class == 757) // dump 140670D62: the labyrinth goblin was killed (goblin point of the clear)
				{
					lpCallObj->m_PlayerData->m_LabyrinthInfo.m_bGoblinKilled = true;
				}
			}

			// dump 140670D7F: the monster of a Confusion Stone (962) frees the stone, which counts its respawn from now
			g_ConfusionStone.MonsterDie(lpTargetObj);
		}

		if (lpCallObj->MapNumber == BOSSBATTLE_MAP && lpTargetObj->MapNumber == BOSSBATTLE_MAP) // dump 140670DF5, after the damage packet
		{
			g_BossBattleEvent.OnMonsterDie(lpCallObj->m_Index, lpTargetObj->m_Index);
		}

		if (lpCallObj->Type == OBJ_MONSTER)
		{
			gObjAddMsgSend(lpCallObj, 3, lpTargetObj->m_Index, 0);
			CreateFrustrum(lpCallObj->X, lpCallObj->Y, lpCallObj->m_Index);
			lpTargetObj->KillerType = 1;
		}

		if (lpCallObj->Type == OBJ_USER && lpCallObj->m_PlayerData->ISBOT == false && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
		{
			gDarkSpirit[lpCallObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].ReSetTarget(lpTargetObj->m_Index);
			g_CMuunSystem.ReSetTarget(lpObj, lpTargetObj->m_Index);
		}

		if (lpCallObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER)
		{
			gObjSetKillCount(lpCallObj->m_Index, 1);

			if (DG_MAP_RANGE(lpCallObj->MapNumber) && DG_MAP_RANGE(lpTargetObj->MapNumber)) // dump gObjLifeCheck
			{
				g_EventMapPoint.AddUserPoint(lpCallObj, g_EventMapPoint.GetPoint(EVENTMAP_PNT_DG_PLAYERKILL), "Dopple][PCKill");
			}
		}

		if (ITL_MAP_RANGE(lpCallObj->MapNumber))
		{
			if (g_IllusionTempleLeagueEvent.GetIllusionTempleLeagueState(lpCallObj->MapNumber) == 2)
			{
				g_IllusionTempleLeagueEvent.IncreaseKillCount(lpCallObj->m_Index, lpCallObj->MapNumber, 1);

				g_Log.Add("[ ITL ] [IncreaseKillCount] Map:%d, (%s)(%s) Kill User TargetInfo (%s)(%s)",
						  lpCallObj->MapNumber - MAP_INDEX_ILLUSIONTEMPLE7 + 1, lpCallObj->AccountID, lpCallObj->Name, lpTargetObj->AccountID, lpTargetObj->Name);
			}
		}

		if (g_ConfigRead.data.common.GensPvPProtection == true) // dump 140670FDF: the fight is over for both
		{
			gObjGensCombatEnd(lpCallObj, true);
			gObjGensCombatEnd(lpTargetObj, true);
		}

		if (IT_MAP_RANGE(lpCallObj->MapNumber))
		{
			if (g_IT_Event.GetIllusionTempleState(lpCallObj->MapNumber) == 2)
			{
				g_IT_Event.IncreaseKillCount(lpCallObj->m_Index, lpCallObj->MapNumber, 1);

				g_Log.Add("[ ITR ] [IncreaseKillCount] Map:%d, (%s)(%s) Kill User TargetInfo (%s)(%s)",
						  lpCallObj->MapNumber - 44, lpCallObj->AccountID, lpCallObj->Name, lpTargetObj->AccountID, lpTargetObj->Name);
			}
		}

		if (lpTargetObj->Type == OBJ_MONSTER)
		{
			if (lpCallObj->Type == OBJ_USER)
			{
				g_CMuunSystem.CheckMuunItemConditionMonsterKill(lpCallObj, lpTargetObj->Class); // dump 140558400
			}

			if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
			{
				if (lpTargetObj->Class == 275 || lpTargetObj->Class == 295 || lpTargetObj->MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE || lpTargetObj->MapNumber == MAP_INDEX_HATCHERY || lpTargetObj->Class == 561 || lpTargetObj->Class == 43 || lpTargetObj->Class == 44 || lpTargetObj->Class == 53 || lpTargetObj->Class == 54 || lpTargetObj->Class == 55 || lpTargetObj->Class == 56 || lpTargetObj->Class == 78 || lpTargetObj->Class == 79 || lpTargetObj->Class == 80 || lpTargetObj->Class == 81 || lpTargetObj->Class == 82 || lpTargetObj->Class == 83 || lpTargetObj->Class == 493 || lpTargetObj->Class == 494 || lpTargetObj->Class == 495 || lpTargetObj->Class == 496 || lpTargetObj->Class == 497 || lpTargetObj->Class == 498 || lpTargetObj->Class == 499 || lpTargetObj->Class == 500 || lpTargetObj->Class == 501 || lpTargetObj->Class == 502)
				{
					gObjAddMsgSendDelayInSpecificQPos(lpTargetObj, 1, lpCallObj->m_Index, 800, 0, 0);
				}
				else
				{
					gObjAddMsgSendDelay(lpTargetObj, 1, lpCallObj->m_Index, 800, 0);
				}

				g_Crywolf.CrywolfMonsterDieProc(lpTargetObj->m_Index, lpCallObj->m_Index);
			}

			else
			{
				if (lpTargetObj->Class == 275 || lpTargetObj->Class == 295 || lpTargetObj->Class == 561 || lpTargetObj->Class == 43 || lpTargetObj->Class == 44 || lpTargetObj->Class == 53 || lpTargetObj->Class == 54 || lpTargetObj->Class == 55 || lpTargetObj->Class == 56 || lpTargetObj->Class == 78 || lpTargetObj->Class == 79 || lpTargetObj->Class == 80 || lpTargetObj->Class == 81 || lpTargetObj->Class == 82 || lpTargetObj->Class == 83 || lpTargetObj->Class == 493 || lpTargetObj->Class == 494 || lpTargetObj->Class == 495 || lpTargetObj->Class == 496 || lpTargetObj->Class == 497 || lpTargetObj->Class == 498 || lpTargetObj->Class == 499 || lpTargetObj->Class == 500 || lpTargetObj->Class == 501 || lpTargetObj->Class == 502 || lpTargetObj->Class == 627 || lpTargetObj->Class == 628 || lpTargetObj->Class == 629 || lpTargetObj->Class == 630 || lpTargetObj->Class == 631 || lpTargetObj->Class == 627 || lpTargetObj->Class == 628 || lpTargetObj->Class == 629 || lpTargetObj->Class == 630 || lpTargetObj->Class == 631 || lpTargetObj->Class == 459 || lpTargetObj->Class == 673 || lpTargetObj->Class == 716 || lpTargetObj->Class == 794) // Boss monsters, fixed for bug which boss sometimes doesn't drop item if he is killed by one hit
				{
					int iMaxHitUser = gObjGetBossRewardUser(lpTargetObj, lpCallObj); // Common.ini BossKillRewardUserType

					gObjAddMsgSendDelayInSpecificQPos(lpTargetObj, 1, iMaxHitUser, 800, 0, 0);

					if (g_ConfigRead.data.common.BossKillMessage == true && g_NoticeSystem.IsMonsterKillNotice(lpTargetObj->Class) == false)
					{
						LPMONSTER_ATTRIBUTE lpm = gMAttr.GetAttr(lpTargetObj->Class);

						if (ObjectMaxRange(iMaxHitUser) == true)
						{
							LPOBJ lpRewardUser = &gObj[iMaxHitUser];

							TNotice::AllSendServerMsgLang(581, lpm->m_Name, lpRewardUser->Name);
						}
					}
				}
				else
				{
					gObjAddMsgSendDelay(lpTargetObj, 1, lpCallObj->m_Index, 800, 0);
				}
			}

			if (g_NoticeSystem.IsMonsterKillNotice(lpTargetObj->Class) == true) // Plugins\\NoticeSystem.xml (dump 140465160)
			{
				int iRewardUser = gObjGetBossRewardUser(lpTargetObj, lpCallObj);

				if (ObjectMaxRange(iRewardUser) == true)
				{
					LPOBJ lpRewardUser = &gObj[iRewardUser];

					g_NoticeSystem.SendMonsterKillNotice(lpRewardUser, lpTargetObj);
				}
			}

			if (g_StatsSystem.IsEnable() == true) // Plugins\StatsSystem.xml monster kills by class (dump 140671418)
			{
				g_StatsSystem.AddCount(lpCallObj->m_Index, STATS_SECTION_MONSTER_KILL, lpTargetObj->Class);
			}

			g_QuestSystem.MonsterKill(lpTargetObj, lpCallObj); // Plugins\CustomQuest.xml (dump gObjLifeCheck 140471F60)

			if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
			{
				if (lpTargetObj->m_Attribute == 62)
				{
					switch (lpTargetObj->Class)
					{
						case 300: // Hero Mobs
						case 301:
						case 302:
						case 303:
						{
							ItemSerialCreateSend(lpCallObj->m_Index, GetItemCreateMapNumber(lpCallObj->MapNumber), lpCallObj->X, lpCallObj->Y, ItemGetNumberMake(14, 13), 0, 0, 0, 0, 0, lpCallObj->m_Index, 0, 0, 0, 0, 0);

							if (gObjIsConnected(lpCallObj->m_Index))
							{
								TNotice::AllSendServerMsgLang(216, lpTargetObj->Name, lpCallObj->Name);
								g_Log.Add("[CastleDeep Event] [%s][%s] Boss Monster Killed : %s", lpCallObj->AccountID, lpCallObj->Name, lpTargetObj->Name);
							}
							else
							{
								TNotice::AllSendServerMsgLang(217, lpTargetObj->Name);
								g_Log.Add("[CastleDeep Event] Boss Monster Killed : %s", lpTargetObj->Name);
							}
						}
						break;

						case 295: // Erohim
						{
							if (gObjIsConnected(lpCallObj->m_Index))
							{
								TNotice::AllSendServerMsgLang(218, lpCallObj->Name);
								g_Log.Add("[CastleDeep Event] [%s][%s] Boss Monster Killed : %s", lpCallObj->AccountID, lpCallObj->Name, lpTargetObj->Name);
							}
							else
							{
								TNotice::AllSendServerMsgLang(219);
								g_Log.Add("[CastleDeep Event] Boss Monster Killed : %s", lpTargetObj->Name);
							}
						}
						break;
					}
				}
			}

			else
			{
				g_Kanturu.KanturuMonsterDieProc(lpTargetObj->m_Index, lpCallObj->m_Index);
			}

			if (lpTargetObj->Class >= 678 && lpTargetObj->Class <= 680)
			{
				KillLordSilvesterRecallMon(lpTargetObj->m_RecallMon, lpTargetObj->m_Index);
			}

			if (lpTargetObj->Class == CORE_MAGRIFFI_REAL_ILLUSION || lpTargetObj->Class == CORE_MAGRIFFI_FAKE_ILLUSION)
			{
				g_CoreMagriffi.DieCoreMagriffiIllusionMonster(lpTargetObj);
			}

			// S22 IGC.GameServer_R_dump.exe 1406717B3 (sub_14064B3D0): the dead Core Magriffi drops its monster skill elements
			if (lpTargetObj->Class == CORE_MAGRIFFI_CLASS)
			{
				lpTargetObj->m_MonsterSkillElementInfo.Reset();
			}

			// dump 14067168F: any attacker; the dump credits lpObj (the object that hit, not the owner lpCallObj)
			if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpTargetObj->Class) == true)
			{
				if (g_EvoMonRenewal.IsSpecialEvolutionMonster(lpTargetObj->Class) == true) // golden EvoMon hunted
				{
					GS_GDReqMapSvrMsgMultiCastLang(g_MapServerManager.GetMapSvrGroup(), 729, lpObj->Name);
				}

				g_EvoMonRenewal.SetEvolutionMonsterKillByUser(lpObj, lpTargetObj, false); // dump 1403F3E30
				g_EvoMonRenewal.AddDamageScore(lpObj, i64HitDamage);					  // dump 14067173F: the damage score of the death blow
			}

			if (BC_MAP_RANGE(lpTargetObj->MapNumber))
			{
				int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpTargetObj->MapNumber);

				if (lpTargetObj->Class == 131)
				{
					g_BloodCastle.DestroyCastleDoor(iBridgeIndex, lpTargetObj);
				}

				if (BC_STATUE_RANGE(lpTargetObj->Class - 132))
				{
					g_BloodCastle.DestroySaintStatue(iBridgeIndex, lpTargetObj);
				}

				g_EventMapPoint.AddBloodCastleKillPoint(lpObj->m_Index, lpTargetObj->Class); // dump gObjLifeCheck
			}

			if (g_ArcaBattle.IsArcaBattleServer() == TRUE && lpTargetObj->Type >= OBJ_MONSTER && g_ArcaBattle.GetState() == 7)
			{
				if (lpObj->m_Attribute == 100)
				{
					if (ObjectMaxRange(lpObj->m_RecallMon) == false)
					{
						g_Log.Add("[ArcaBattle] Error gObjLifeCheck()");
						return;
					}

					LPOBJ lpOwner = &gObj[lpObj->m_RecallMon];

					if (lpOwner->Type != OBJ_USER)
					{
						g_Log.Add("[ArcaBattle] Error gObjLifeCheck()");
						return;
					}
				}

				g_ArcaBattle.IsOccupyObelisk(lpObj, lpTargetObj->Class);

				if (lpTargetObj->Class == 592 || lpTargetObj->Class == 593 || lpTargetObj->Class == 594 || lpTargetObj->Class == 595 || lpTargetObj->Class == 596 || lpTargetObj->Class == 611 || lpTargetObj->Class == 612 || lpTargetObj->Class == 613 || lpTargetObj->Class == 614 || lpTargetObj->Class == 615)
				{
					g_ArcaBattle.AddContributePoint(lpObj, lpTargetObj);
				}

				g_ArcaBattle.AddKillPoint(lpObj, lpTargetObj);
			}

			if (CC_MAP_RANGE(lpTargetObj->MapNumber))
			{
				if (rand() % 100 < 50)
				{
					g_ChaosCastle.SearchNBlowObjs(lpTargetObj->MapNumber, lpTargetObj->X, lpTargetObj->Y);
				}

				g_ChaosCastle.DelMonsterList(g_ChaosCastle.GetChaosCastleIndex(lpTargetObj->MapNumber), lpTargetObj->m_Index);

				int TopHitUser = gObjMonsterTopHitDamageUser(lpTargetObj);

				if (ObjectMaxRange(TopHitUser) == true)
				{
					LPOBJ lpTopHitter = &gObj[TopHitUser];

					if (CC_MAP_RANGE(lpTopHitter->MapNumber))
					{
						if (gObjIsConnected(TopHitUser))
						{
							lpTopHitter->m_cKillMonsterCount += 1;
							g_EventMapPoint.AddUserPoint(lpTopHitter, g_EventMapPoint.GetPoint(EVENTMAP_PNT_CC_MONSTERKILL), "CC][MobKill"); // dump gObjLifeCheck
							g_MuQuest.Event(TopHitUser, -1, MUQUEST_KIND_CC_KILL_MONSTER, 0);

							int KillMonsterCount = lpTopHitter->m_cKillMonsterCount;
							int CCIndex = g_ChaosCastle.GetChaosCastleIndex(lpTopHitter->MapNumber);
						}
					}
				}
			}

			if (lpTargetObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
			{
				if (rand() % 100 < 50)
				{
					g_ChaosCastleFinal.SearchNBlowObjs(lpTargetObj->MapNumber, lpTargetObj->X, lpTargetObj->Y);
				}

				g_ChaosCastleFinal.DelMonsterList(lpTargetObj->m_Index);

				int nMaxHitterIndex = gObjMonsterTopHitDamageUser(lpTargetObj);

				if (ObjectMaxRange(nMaxHitterIndex) == true)
				{
					LPOBJ lpTopHitter = &gObj[nMaxHitterIndex];

					if (lpTopHitter->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL && gObjIsConnected(nMaxHitterIndex))
					{
						lpTopHitter->m_byKillMobCount++;
					}
				}
			}

			if (DG_MAP_RANGE(lpTargetObj->MapNumber))
			{
				// the kill count is added with the killer in gObjMonsterStateProc message 1 (dump 140428AFA)
				g_DoppelGanger.MonsterDie(lpTargetObj); // dump gObjLifeCheck 704940
			}

			if (DSN_MAP_RANGE(lpTargetObj->MapNumber) && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE && lpObj->Type == OBJ_USER) // dump gObjLifeCheck
			{
				int nPoint = g_DevilSquareNormal.MonsterKillPoint(lpTargetObj);
				g_DevilSquareNormal.MonsterKillPointCalc(lpObj->m_Index, lpTargetObj->m_Index, nPoint);
			}

			if (lpTargetObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE && lpObj->Type == OBJ_USER)
			{
				int nPoint = g_DevilSquareFinal.MonsterKillPoint(lpTargetObj->Class);
				g_DevilSquareFinal.MonsterKillPointCalc(lpObj->m_Index, nPoint); // dump 140671CCD (the reward drop is SearchDSFNDropMonsterItem in gObjMonsterDieGiveItem)

				g_Log.Add("[DSF][MonsterKill][%s][%s][%s][%d] MonsterType:%d, KillPoint:%d",
						  lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
						  lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld,
						  lpTargetObj->Class, nPoint);
			}

			gObjPkDownTimeCheck(lpCallObj, lpTargetObj->Level);

			// dump 140671D63..140671E0F: on the instance server the attacking player (lpObj) of a labyrinth map gets the kill
			// mission, the kill count and the goblin kill (Labyrinth::MonsterDie, SendGoblinKill 140448200), and on a 4th / 5th class quest map the
			// killer gets the quest kill (140083CE0 / 140098D50); here at the kill, not in gObjMonsterDieGiveItem (top hitter, later)
			if (IsInstanceSystemServer() == TRUE && lpObj->Type == OBJ_USER)
			{
				if (IsLabyrinthInstanceMap(lpObj->MapNumber) == true)
				{
					g_Labyrinth.MonsterDie(lpTargetObj, lpObj);
				}

				if (Is4thQuestInstanceMap(lpObj->MapNumber) == true)
				{
					g_4thClassQuest.MonsterDie(lpCallObj->m_Index, lpTargetObj->Class);
				}

				if (Is5thQuestInstanceMap(lpObj->MapNumber) == true)
				{
					g_5thClassQuest.MonsterDie(lpCallObj->m_Index, lpTargetObj->Class);
				}
			}

			if (lpCallObj->Type == OBJ_USER)
			{
				gObjAddMsgSendDelay(lpCallObj, 3, lpTargetObj->m_Index, 2000, 0);
			}

			// Plugins\LuaAPI (dump gObjLifeCheck: lambdas 9849cf73 / c50e89c4)
			LuaPlugin_OnMonsterDie(lpCallObj->m_Index, lpTargetObj->m_Index);
			LuaPlugin_OnMonsterKill(lpCallObj->m_Index, lpTargetObj->m_Index);
		}
		else if (lpTargetObj->Type == OBJ_USER)
		{
			if (BC_MAP_RANGE(lpTargetObj->MapNumber))
			{
				g_BloodCastle.SetUserState(lpTargetObj->m_Index, 1);
				g_BloodCastle.SearchUserDropQuestItem(lpTargetObj->m_Index);
			}

			if (ITL_MAP_RANGE(lpTargetObj->MapNumber))
			{
				g_IllusionTempleLeagueEvent.DropRelicsItem(lpTargetObj->MapNumber, lpTargetObj->m_Index);
			}

			if (IT_MAP_RANGE(lpTargetObj->MapNumber))
			{
				g_IT_Event.DropRelicsItem(lpTargetObj->MapNumber, lpTargetObj->m_Index);
			}

			if (CC_MAP_RANGE(lpTargetObj->MapNumber))
			{
				g_ChaosCastle.SetUserState(lpTargetObj->m_Index, 1);

				if (CC_MAP_RANGE(lpCallObj->MapNumber))
				{
					if (gObjIsConnected(lpCallObj->m_Index))
					{
						lpCallObj->m_cKillUserCount += 1;
						g_EventMapPoint.AddUserPoint(lpCallObj, g_EventMapPoint.GetPoint(EVENTMAP_PNT_CC_PLAYERKILL), "CC][PCKill"); // dump gObjLifeCheck
						g_MuQuest.Event(lpCallObj->m_Index, -1, MUQUEST_KIND_CC_KILL_USER, 0);

						int KillUserCount = lpObj->m_cKillUserCount;
						int CCIndex = g_ChaosCastle.GetChaosCastleIndex(lpObj->MapNumber);
					}
				}

				g_ChaosCastle.SendFailMessage(g_ChaosCastle.GetChaosCastleIndex(lpTargetObj->MapNumber), lpTargetObj->m_Index);

				g_Log.Add("[Chaos Castle] (%d) [%s][%s] User Dead In Chaos Castle : Killed by [%s][%s]", g_ChaosCastle.GetChaosCastleIndex(lpTargetObj->MapNumber) + 1, lpTargetObj->AccountID, lpTargetObj->Name, lpCallObj->AccountID, lpCallObj->Name);
			}

			if (lpTargetObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
			{
				g_ChaosCastleFinal.SetUserState(lpTargetObj->m_Index, 1);

				if (lpCallObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL && gObjIsConnected(lpObj) == TRUE)
				{
					lpCallObj->m_byKillUserCount++;
				}

				g_ChaosCastleFinal.SendFailMessage(lpTargetObj->m_Index);

				g_Log.Add("[Chaos Castle Survival] [%s][%s] User Dead In Chaos Castle Survival : Killed by [%s][%s]", lpTargetObj->AccountID, lpTargetObj->Name, lpCallObj->AccountID, lpCallObj->Name);
				g_Log.Add("[Chaos Castle Survival] [gObjLifeCheck] NAME :%s, Index :%d ", lpTargetObj->Name, lpTargetObj->m_Index);
			}

			lpTargetObj->KillerType = 0;

			gObjUserDie(lpTargetObj, lpCallObj);

			int iGuildWar = gObjGuildWarCheck(lpCallObj, lpTargetObj);
			int iDuel = gObjDuelCheck(lpCallObj, lpTargetObj);

			if (iGuildWar == 0 && iDuel == 0)
			{
				if (lpTargetObj->m_bAttackerKilled == 0)
				{
					gObjPlayerKiller(lpCallObj, lpTargetObj, MSBDamage);
				}
			}

			lpTargetObj->m_bAttackerKilled = 0;

			if (lpTargetObj->m_RecallMon >= 0)
			{
				gObjMonsterCallKill(lpTargetObj->m_Index);
			}

			if (lpTargetObj->m_btEvoMonRewardState == EVOMON_USER_STATE_REWARDING)
			{
				g_EvoMonRenewal.SelectRewardBoxItem(lpTargetObj, 0xFE);
			}
		}

		lpTargetObj->Live = 0;
		lpTargetObj->m_State = 4;
		lpTargetObj->RegenTime = GetTickCount64();
		lpTargetObj->DieRegen = 1;
		lpTargetObj->PathCount = 0;

		g_MonsterRegenSpanTime.SetRegenTime(lpTargetObj); // MonsterRegenSpanTime.xml

		if (gObjTargetGuildWarCheck(lpTargetObj, lpCallObj) == 1)
		{
			lpTargetObj->KillerType = 2;
		}

		if (gObjDuelCheck(lpCallObj, lpTargetObj) == TRUE)
		{
			lpTargetObj->KillerType = 3;
			g_NewPVP.CheckScore(*lpCallObj, *lpTargetObj);
		}

		if (lpTargetObj->Teleport == 1)
		{
			lpTargetObj->Teleport = 0;
		}

		GSProtocol.GCDiePlayerSend(lpTargetObj, lpTargetObj->m_Index, Skill, lpCallObj->m_Index);

		if (lpTargetObj->Class >= 524 && lpTargetObj->Class <= 528 && lpTargetObj->Class != 526)
		{
			g_ImperialGuardian.DestroyGate(lpTargetObj->m_nIGOwner, lpTargetObj->m_nZoneIndex, lpTargetObj->m_Index, lpObj->m_Index);
		}

		if (lpObj->Class == 523)
		{
			g_Log.Add("[IMPERIALGUARDIAN] Player Killed by Trap [AccountID]:%s, [NAME]:%s, [ZONE]:%d",
					  lpTargetObj->AccountID, lpTargetObj->Name, lpObj->m_nZoneIndex + 1);
		}

		if (lpObj->Class >= 504 && lpObj->Class <= 521)
		{
			g_Log.Add("[IMPERIALGUARDIAN] Player Dead [Zone]:%d [AccountID]:%s, [NAME]:%s by Monster => %s(%d)",
					  lpObj->m_nZoneIndex + 1, lpTargetObj->AccountID, lpTargetObj->Name, lpObj->Name, lpObj->m_Index);
		}

		if (lpTargetObj->Class >= 504 && lpTargetObj->Class <= 521)
		{
			g_Log.Add("[IMPERIALGUARDIAN] Monster Dead [TYPE]: %d,[NAME]: %s, [ZONE]:%d",
					  lpTargetObj->Class, lpTargetObj->Name, lpTargetObj->m_nZoneIndex + 1);
		}

		if (lpTargetObj->MapNumber == MAP_INDEX_HATCHERY) // season4 add-on
		{
			if (lpTargetObj->Type >= OBJ_MONSTER)
			{
				if (lpTargetObj->Class == 460 ||
					lpTargetObj->Class == 461 ||
					lpTargetObj->Class == 462)
				{
					g_Raklion.BossEggDieDecrease();
					g_RaklionUtil.NotifyRaklionUserMonsterCount(g_Raklion.GetBossEggDieCount(), 0);
				}
			}
		}

		if (lpTargetObj->Class == 79)
		{
			gEledoradoEvent.m_BossGoldDerconMapNumber[lpTargetObj->m_BossGoldDerconMapNumber] = -1;
			gEledoradoEvent.CheckGoldDercon(lpCallObj->MapNumber);
		}

		if (lpTargetObj->m_RecallMon >= 0)
		{
			return;
		}

		if (lpTargetObj->Class == 340 || lpTargetObj->Class == 348 || lpTargetObj->Class == 349)
		{
			return;
		}

		if (lpTargetObj->Class == 287 || lpTargetObj->Class == 286)
		{
			return;
		}

		if (lpTargetObj->Class == 275)
		{
			return;
		}

		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
		{
			if (lpTargetObj->Class == 288)
			{
				return;
			}
		}

		if (lpTargetObj->Class == 295)
		{
			return;
		}

		if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
		{
			if (lpTargetObj->Class == 362 || lpTargetObj->Class == 363 || lpTargetObj->Class == 361)
			{
				return;
			}
		}

		if (lpTargetObj->Class == 412) // Season 2.5 Dark Elf Hero
		{
			return;
		}

		if (lpTargetObj->Class >= 524 && lpTargetObj->Class <= 528 && lpTargetObj->Class != 526)
		{
			return;
		}

		if (lpTargetObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL || DSN_MAP_RANGE(lpTargetObj->MapNumber))
		{
			return;
		}

		// S22 140672483: BattleCore ends here before experience and herd rewards.
		if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
		{
			return;
		}

		if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpTargetObj->Class) == true)
		{
			return;
		}

		if (lpCallObj->Type == OBJ_USER)
		{
			// S22 1406724BD..1406724D8: positive MonsterList ExpLevel enables the common distribution, including DS.
			if (lpTargetObj->m_iExpLevel > 0)
			{
				gObjMonsterExpDivisionRenewal(lpTargetObj, lpCallObj, (int)AttackDamage, MSBFlag);
			}

			if (lpTargetObj->Type == OBJ_MONSTER && DS_MAP_RANGE(lpTargetObj->MapNumber))
			{
				g_DevilSquare.gObjMonsterScoreDivision(lpTargetObj, lpCallObj, (int)AttackDamage, MSBFlag);

			}
		}

		if (lpTargetObj->Type == OBJ_MONSTER)
		{
			if (lpTargetObj->m_bIsInMonsterHerd != 0 && lpTargetObj->m_lpMonsterHerd != 0)
			{
				lpTargetObj->m_lpMonsterHerd->MonsterDieAction(lpTargetObj);
			}
		}
	}
	else
	{
		if (lpTargetObj->Class == 735)
		{
			g_FereaBossZone.CheckCrystalBallLife(lpTargetObj);
		}

		if (lpTargetObj->Class == 734)
		{
			g_FereaBoss.CheckFereaBossLife(lpTargetObj);
		}

		if (lpTargetObj->Class == 673)
		{
			if (!lpTargetObj->m_nPhaseLordSilvester && lpTargetObj->MaxLife * 0.7 >= lpTargetObj->Life)
			{
				gObjMonsterSummonSkillForLordSilvester(lpTargetObj);
			}
			if (lpTargetObj->m_nPhaseLordSilvester == 1 && lpTargetObj->MaxLife * 0.5 >= lpTargetObj->Life)
			{
				gObjMonsterSummonSkillForLordSilvester(lpTargetObj);
			}
			if (lpTargetObj->m_nPhaseLordSilvester == 2 && lpTargetObj->MaxLife * 0.2 >= lpTargetObj->Life)
			{
				gObjMonsterSummonSkillForLordSilvester(lpTargetObj);
			}
		}

		// dump 1406725E4: no damage packet for a target without life, nor for an EvoMon that is no longer alive
		bool bSendDamage = lpTargetObj->Life > 0;

		if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpTargetObj->Class) == true && lpTargetObj->Live == 0)
		{
			bSendDamage = false;
		}

		if (bSendDamage == true)
		{
			if (iElementalDamage == TRUE) // dump 14067263E
			{
				GSProtocol.GCElementalDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBDamage, 0);
			}
			else if (DamageSendType == 0) // dump 14067264C: the dump asks a stub that always answers 0 first
			{
				GSProtocol.GCDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBFlag, MSBDamage, iShieldDamage);
			}
			else if (DamageSendType == 1)
			{
				GSProtocol.GCDamageSendPoison(lpTargetObj->m_Index, (int)AttackDamage, iShieldDamage);
			}
			else if (DamageSendType == 2)
			{
				GSProtocol.GCDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBFlag, 5, iShieldDamage);
			}
			else if (DamageSendType == 3)
			{
				GSProtocol.GCDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBFlag, 6, iShieldDamage);
			}
			else if (DamageSendType == 4) // dump 1406726CE: the extra hit repeated by legendary set option 300, flag 1
			{
				if (iElementalDamage != 0) // dump 1406726EF: the elemental packet first, damage type 1
				{
					GSProtocol.GCElementalDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBDamage, 1);
				}

				GSProtocol.GCDamageSend(lpCallObj->m_Index, lpTargetObj->m_Index, (int)AttackDamage, MSBFlag, MSBDamage, iShieldDamage, 1);
			}

			if (lpTargetObj->Type == OBJ_MONSTER) // dump 140672723: the life of the monster to the players that see it
			{
				for (int i = 0; i < MAX_VIEWPORT; i++)
				{
					if (lpTargetObj->VpPlayer[i].type == OBJ_USER)
					{
						GSProtocol.GCObjectLifeInfo(lpTargetObj->VpPlayer[i].number, lpTargetObj->m_Index, lpTargetObj->MaxLife + lpTargetObj->AddLife, lpTargetObj->Life);
					}
				}
			}

			if (lpTargetObj->Class == 746) // dump 14067277A: and to the second viewport of class 746
			{
				for (int i = 0; i < MAX_VIEWPORT; i++)
				{
					if (lpTargetObj->VpPlayer2[i].type == OBJ_USER)
					{
						GSProtocol.GCObjectLifeInfo(lpTargetObj->VpPlayer2[i].number, lpTargetObj->m_Index, lpTargetObj->MaxLife + lpTargetObj->AddLife, lpTargetObj->Life);
					}
				}
			}

			if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpTargetObj->Class) == true) // dump 1406727DC: the damage score of a sent hit (lpObj, 140672800)
			{
				g_EvoMonRenewal.AddDamageScore(lpObj, i64HitDamage);
			}
		}
	}
}



BOOL gObjInventoryTrans(int aIndex)
{
	if ( ((aIndex< 0)?FALSE:(aIndex > g_ConfigRead.server.GetObjectMax()-1)?FALSE:TRUE) == FALSE )
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	if ( gObj[aIndex].pTransaction == 1 && gObj[aIndex].m_PlayerData->ISBOT == FALSE )
	{
		g_Log.Add("[%s][%s] error-L3 : pTransaction(%d) status error %s %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name,
			gObj[aIndex].pTransaction, __FILE__, __LINE__);
		return FALSE;
	}

	if ( gObj[aIndex].m_lpMagicBack == NULL )	// only the users have the skill backup (gObjInit)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return FALSE;
	}

	for ( int n=0;n<gObj[aIndex].m_iMagicSize;n++)
	{
		gObj[aIndex].m_lpMagicBack[n] = gObj[aIndex].Magic[n];
	}

	for (int n=0;n<INVENTORY_SIZE;n++)
	{
		gObj[aIndex].Inventory2[n] = gObj[aIndex].Inventory1[n];
	}
	
	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		gObj[aIndex].pEventInventory2[n] = gObj[aIndex].pEventInventory1[n];
	}

	memcpy(gObj[aIndex].InventoryMap2, gObj[aIndex].InventoryMap1, INVENTORY_MAP_SIZE); 
	memcpy(gObj[aIndex].pEventInventoryMap2, gObj[aIndex].pEventInventoryMap1, EVENT_INVENTORY_MAP_SIZE);

	gObj[aIndex].InventoryCount2 = gObj[aIndex].InventoryCount1;
	gObjSetInventory2Pointer(&gObj[aIndex]);
	gObjSetEventInventory2Pointer(&gObj[aIndex]);
	gObj[aIndex].pTransaction = 1;
	
	g_Log.Add("Trade Transaction (%s)", gObj[aIndex].Name);

	return TRUE;
}

// CMagicInf::operator= 4c4d90




int gObjInventoryCommit(int aIndex)
{

	if(!ObjectMaxRange(aIndex))
	{
		g_Log.Add("error : gObjInventoryCommit() - aIndex out of bound %s %d",__FILE__,__LINE__);
		return false;
	}

	if(gObj[aIndex].pTransaction != 1)
	{
		g_Log.Add("[%s][%s] error-L3 : pTransaction(%d) status2",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].pTransaction);
		return false;
	}

	for(int n = 0; n < INVENTORY_SIZE; n++)
	{
		gObj[aIndex].Inventory1[n] = gObj[aIndex].Inventory2[n];
	}

	memcpy(gObj[aIndex].InventoryMap1,gObj[aIndex].InventoryMap2,INVENTORY_MAP_SIZE);

	gObj[aIndex].InventoryCount1 = gObj[aIndex].InventoryCount2;

	gObjSetInventory1Pointer(&gObj[aIndex]);

	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		gObj[aIndex].pEventInventory1[n] = gObj[aIndex].pEventInventory2[n];
	}

	memcpy(gObj[aIndex].pEventInventoryMap1, gObj[aIndex].pEventInventoryMap2, EVENT_INVENTORY_MAP_SIZE);

	gObjSetEventInventory1Pointer(&gObj[aIndex]);

	gObj[aIndex].pTransaction = 2;

	g_Log.Add("Trade Commit (%s)",gObj[aIndex].Name);

	return true;
}




int gObjInventoryRollback(int aIndex)
{
	if(!ObjectMaxRange(aIndex))
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return false;
	}

	if(gObj[aIndex].pTransaction != 1)
	{
		g_Log.Add("[%s][%s] error-L3 : pTransaction(%d) status2",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].pTransaction);
		return false;
	}

	for(int n = 0; n < gObj[aIndex].m_iMagicSize; n++)
	{
		gObj[aIndex].Magic[n] = gObj[aIndex].m_lpMagicBack[n];
	}

	for(int n = 0; n < INVENTORY_SIZE; n++)
	{
		gObj[aIndex].Inventory2[n].Clear();
	}

	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		gObj[aIndex].pEventInventory2[n].Clear();
	}

	gObjSetInventory1Pointer(&gObj[aIndex]);
	gObjSetEventInventory1Pointer(&gObj[aIndex]);

	gObj[aIndex].pTransaction = 3;

	g_Log.Add("Trade Rollback (%s)",gObj[aIndex].Name);

	return true;
}




void gObjInventoryItemSet(int aIndex, int itempos, BYTE set_byte)
{
	int width;
	int height;
	if(itempos < INVETORY_WEAR_SIZE || itempos == 236)
	{
		return;
	}
	else if(itempos > (INVENTORY_SIZE-1))
	{
		return;
	}

	if(gObj[aIndex].pInventory[itempos].GetSize((int&)width,(int &)height)==0)
	{
		g_Log.Add("error: Item does not exist %s %d",__FILE__,__LINE__);
		return;
	}

	gObjInventoryItemBoxSet(aIndex,itempos,width,height,set_byte);
}


void gObjInventoryItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = (itempos - INVETORY_WEAR_SIZE) % 8;
	int itemposy = (itempos - INVETORY_WEAR_SIZE) / 8;

	int xx, yy;

	if (!CheckOutOfInventory(aIndex, itemposy, yl))	//OK
	{
		return;
	}

	for (int y = 0; y < yl; y++)
	{
		yy = itemposy + y;

		for (int x = 0; x < xl; x++)
		{
			xx = itemposx + x;

			if (InventoryExtentCheck(xx, yy, 8, MAX_INVENTORY_H2))
			{
				*(BYTE*)(gObj[aIndex].pInventoryMap + (itemposy + y) * 8 + (itemposx + x)) = set_byte;
			}

			else
			{
				return;
			}
		}
	}
}

bool gObjFixInventoryPointer(int aIndex)
{

	if(gObjIsConnected(aIndex)==0)
	{
		g_Log.Add("[Fix Inv.Ptr] [%s][%s] - disconnected",gObj[aIndex].AccountID,gObj[aIndex].Name);
		return false;
	}

	if(gObj[aIndex].pInventory == gObj[aIndex].Inventory1)
	{
		return true;
	}

	if(gObj[aIndex].pInventory == gObj[aIndex].Inventory2)
	{
		if(gObj[aIndex].pTransaction == 1)
		{
			g_Log.Add("[Fix Inv.Ptr] [%s][%s] - Transaction == 1, Do not change Pointer",gObj[aIndex].AccountID,gObj[aIndex].Name);
			return false;
		}
		else
		{
			g_Log.Add("[Fix Inv.Ptr] [%s][%s] - Inventory Pointer was 2",gObj[aIndex].AccountID,gObj[aIndex].Name);

			for(int n = 0; n < INVENTORY_SIZE; n++)
			{
				gObj[aIndex].Inventory2[n].Clear();
			}
		}
	}
	else
	{
		g_Log.Add("[Fix Inv.Ptr] [%s][%s] - Inventory Pointer was Wrong",gObj[aIndex].AccountID,gObj[aIndex].Name);
	}

	gObjSetInventory1Pointer(&gObj[aIndex]);

	return false;
}

BYTE gObjInventoryDeleteItem(int aIndex ,int itempos)
{
	if(itempos < INVETORY_WEAR_SIZE || itempos == 236)
	{
		int MagicDel = gObjMagicDel(&gObj[aIndex],gObj[aIndex].pInventory[itempos].m_Special[0],gObj[aIndex].pInventory[itempos].m_Level);

		if(MagicDel >= 0)
		{
			GSProtocol.GCMagicListOneDelSend(aIndex,MagicDel,
				gObj[aIndex].pInventory[itempos].m_Special[0],
				gObj[aIndex].pInventory[itempos].m_Level,0,0);
		}

		gObj[aIndex].pInventory[itempos].Clear();
	}
	else
	{
		gObjInventoryItemSet(aIndex,itempos,255);
		gObj[aIndex].pInventory[itempos].Clear();
	}

	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_140675D40
BYTE gObjWarehouseDeleteItem(int aIndex, int itempos)
{
	gObjWarehouseItemSet(aIndex, itempos, -1);
	gObj[aIndex].pWarehouse[itempos].Clear();

	return true;
}

BYTE gObjChaosBoxDeleteItem(int aIndex, int itempos)
{
	gObjChaosItemSet(aIndex, itempos, -1);
	gObj[aIndex].pChaosBox[itempos].Clear();

	return true;
}

BYTE gObjInventoryInsertItem(int aIndex, int item_num)
{
	int w,h,map_num,iwidth,iheight;
	BYTE blank;

	blank = 0;
	map_num = gObj[aIndex].MapNumber;

	if(MapC[map_num].m_cItem[item_num].live == 0)
	{
		return -1;
	}

	if(MapC[map_num].m_cItem[item_num].GetSize((int &)iwidth,(int &)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d",__FILE__,__LINE__);
		return -1;
	}

	for(h = 0; h < 8; h++)
	{
		for(w = 0; w < 8; w++)
		{
			if(*(BYTE*)(gObj[aIndex].pInventoryMap+h*8+w) == 255)
			{
				blank = gObjOnlyInventoryRectCheck(aIndex,w,h,iwidth,iheight);

				if(blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if(blank != 255)
				{
					gObj[aIndex].pInventory[blank] = MapC[map_num].m_cItem[item_num];
					gObjInventoryItemSet(aIndex,blank,gObj[aIndex].pInventory[blank].m_Type);
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;

}

BYTE gObjInventoryInsertItem(int aIndex, CItem item)
{
	int w,h,iwidth,iheight;
	BYTE blank = 0;

	if(item.GetSize((int&)iwidth,(int&)iheight)==0)
	{
		g_Log.Add("error: Item does not exist %s %d",__FILE__,__LINE__);
		return -1;
	}

	for(h = 0; h < MAX_INVENTORY_H; h++)
	{
		for( w = 0; w < 8; w++)
		{
			if(*(BYTE*)(gObj[aIndex].pInventoryMap+h*8+w) == 255)
			{
				blank = gObjInventoryRectCheck(aIndex,w,h,iwidth,iheight);

				if(blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if(blank != 255)
				{
					// dump 140675EFC: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
					if(gObjInventorySearchSerialNumber(&gObj[aIndex],item.m_Number) == 0)
					{
						return -1;
					}

					gObj[aIndex].pInventory[blank] = item;

					gObjInventoryItemSet(aIndex,blank,gObj[aIndex].pInventory[blank].m_Type);
					LuaPlugin_OnInventoryInsertItem(aIndex, blank, item.m_Type);	// Plugins\LuaAPI (dump 140675DE0 -> 1406A9DF0)
					return blank;
				}
			}
		}
	}

GOTO_EndFunc:
	return -1;
}

// dump 140676070 (name not recovered): the item is inserted only at btPos, the slot of the main inventory (rows 0..23) whose
// gObjOnlyInventoryRectCheck result is that position; 255 when it does not fit there or the serial is already in the inventory
BYTE gObjInventoryInsertItemAtPos(int aIndex, CItem item, BYTE btPos)
{
	int iwidth, iheight;

	if (item.GetSize((int&)iwidth, (int&)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	LPOBJ lpObj = &gObj[aIndex];

	for (int h = 0; h < 24; h++)
	{
		for (int w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pInventoryMap + h * 8 + w) != 255)
			{
				continue;
			}

			BYTE blank = gObjOnlyInventoryRectCheck(aIndex, w, h, iwidth, iheight);

			if (blank == 254)
			{
				return -1;
			}

			if (blank == 255 || blank != btPos)
			{
				continue;
			}

			if (gObjInventorySearchSerialNumber(lpObj, item.m_Number) == 0)
			{
				return -1;
			}

			lpObj->pInventory[blank] = item;
			gObjInventoryItemSet(aIndex, blank, lpObj->pInventory[blank].m_Type);
			return blank;
		}
	}

	return -1;
}

BYTE gObjInventoryInsertItem(int aIndex, CMapItem * item)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	CItem copyitem;

	if (item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		return -1;
	}

	for (h = 0; h < MAX_INVENTORY_H; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(gObj[aIndex].pInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjOnlyInventoryRectCheck(aIndex, w, h, iwidth, iheight);
				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					copyitem.m_Level = item->m_Level;
					copyitem.m_Durability = item->m_Durability;

					copyitem.Convert(item->m_Type, item->m_Option1, item->m_Option2, item->m_Option3, item->m_NewOption, item->m_SetOption, item->m_ItemOptionEx, item->m_SocketOption, item->m_BonusSocketOption, 0, CURRENT_DB_VERSION);
					copyitem.SetPetItemInfo(item->m_PetItem_Level, item->m_PetItem_Exp);

					copyitem.m_Number = item->m_Number;

					gObj[aIndex].pInventory[blank] = copyitem;

					gObjInventoryItemSet(aIndex, blank, gObj[aIndex].pInventory[blank].m_Type);
					return blank;
				}
			}
		}
	}

GOTO_EndFunc:
	return -1;
}




// dump 1406764E0: the stack of the same type and level may grow up to the overlap limit of the item (9.5: 3)
BOOL gObjSearchItem(LPOBJ lpObj, int item_type, int add_dur, int nLevel)
{
	for(int n = INVETORY_WEAR_SIZE; n < MAIN_INVENTORY_SIZE; n++)
	{
		if(lpObj->pInventory[n].IsItem() == 1)
		{
			if(lpObj->pInventory[n].m_Type == item_type)
			{
				if(lpObj->pInventory[n].m_Level == nLevel)
				{
					if((int)lpObj->pInventory[n].m_Durability + add_dur <= IsOverlapItem(item_type))
					{
						lpObj->pInventory[n].m_Durability += add_dur;
						GSProtocol.GCItemDurSend(lpObj->m_Index,n,lpObj->pInventory[n].m_Durability,0);
						return true;
					}
				}
			}
		}
	}
	return false;
}




BOOL gObjSearchItemMinus(LPOBJ lpObj, int pos, int m_dur)
{
	int n = pos;
	if(n < 0 || n > (MAIN_INVENTORY_SIZE-1))
	{
		g_Log.Add("error-L4 : %s %d",__FILE__,__LINE__);
		return 1;
	}

	if(lpObj->pInventory[n].IsItem() == 1)
	{
		if((int)lpObj->pInventory[n].m_Durability - m_dur > 0)
		{
			lpObj->pInventory[n].m_Durability -= m_dur;
			GSProtocol.GCItemDurSend(lpObj->m_Index,n,lpObj->pInventory[n].m_Durability,1);
			return 1;
		}
	}
	return 0;
}



BYTE gObjShopBuyInventoryInsertItem(int aIndex, CItem item)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (item.GetSize(iwidth, iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < MAX_INVENTORY_H; h++)	//24
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(gObj[aIndex].pInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjOnlyInventoryRectCheck(aIndex, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					gObj[aIndex].pInventory[blank] = item;
					gObj[aIndex].pInventory[blank].m_Number = 0;

					gObjInventoryItemSet(aIndex, blank, gObj[aIndex].pInventory[blank].m_Type);
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;
}

BYTE gObjInventoryInsertItemTemp(LPOBJ lpObj, CMapItem * Item)
{
	CItem item;
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (Item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < MAX_INVENTORY_H; h++)	//24
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjInventoryRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;
}

BYTE gObjInventoryRectCheck(int aIndex, int sx, int sy, int width, int height)
{
	int x, y;
	int blank = 0;

	if (sx + width > 8)
	{
		return -1;
	}

	if (sy + height > MAX_INVENTORY_H2)	//28
	{
		return -2;
	}
	// ----
	bool bResult = CheckOutOfInventory(aIndex, sy, height);
	// ----
	if (!bResult)
	{
		if (bResult == -1)
		{
			return -2;
		}
		// ----
		return -1;
	}
	// ----
	int xx, yy;

	for (y = 0; y < height; y++)
	{

		yy = sy + y;

		for (x = 0; x < width; x++)
		{
			xx = sx + x;

			if (InventoryExtentCheck(xx, yy, 8, MAX_INVENTORY_H2))
			{
				if (*(BYTE*)(gObj[aIndex].pInventoryMap + (sy + y) * 8 + (sx + x)) != 255)
				{
					blank += 1;
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d", __FILE__, __LINE__);
				return -1;
			}
		}
	}

	if (blank == 0)
	{
		return sx + sy * 8 + 12;	//strange
	}
	return  -1;
}




BYTE gObjOnlyInventoryRectCheck(int aIndex, int sx, int sy, int width, int height)
{
	int x, y;
	int blank = 0;

	if (sx + width > 8)
	{
		return -1;
	}

	if (sy + height > 4 * gObj[aIndex].m_PlayerData->m_InventoryExpansion + 8)
	{
		return -2;
	}

	int nInventoyHeightofCurUser = CheckOutOfInventory(aIndex, sy, height);
	if (!nInventoyHeightofCurUser)
	{
		if (nInventoyHeightofCurUser == -1)
		{
			return -2;
		}
		return -1;
	}

	int xx, yy;

	for (y = 0; y < height; y++)
	{

		yy = sy + y;

		for (x = 0; x < width; x++)
		{
			xx = sx + x;

			if (InventoryExtentCheck(xx, yy, 8, MAX_INVENTORY_H))	//24
			{
				if (*(BYTE*)(gObj[aIndex].pInventoryMap + (sy + y) * 8 + (sx + x)) != 255)
				{
					blank += 1;
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d", __FILE__, __LINE__);
				return -1;
			}
		}
	}

	if (blank == 0)
	{
		return sx + sy * 8 + 12;	//strange again
	}
	return  -1;
}

BOOL CheckInventoryEmptySpace(LPOBJ lpObj, int iItemHeight, int iItemWidth)
{
	int h = 0;
	int w = 0;
	BYTE blank = 0;

	for (h = 0; h<MAX_INVENTORY_H; h++)	//24
	{
		for (w = 0; w<8; w++)
		{
			if (*(BYTE*)(lpObj->pInventoryMap + (h)* 8 + (w)) == 255)
			{
				blank = gObjOnlyInventoryRectCheck(lpObj->m_Index, w, h, iItemWidth, iItemHeight);

				if (blank == 0xFE)
					return FALSE;

				if (blank != 0xFF)
					return TRUE;
			}
		}
	}

	return FALSE;
}

// socket slots of a socket item (dump 1404E4AF0): slots other than SOCKET_SLOT_NONE among the 3 (ITEMGET(0,20)) / 5 of the item
static int gObjGetItemSocketSlots(CItem * lpItem)
{
	if (lpItem->IsItem() == FALSE || g_SocketOptionSystem.IsEnableSocketItem(lpItem) == false)
	{
		return 0;
	}

	int iCount = 0;
	int iSlotLimit = g_SocketOptionSystem.GetSocketSlotLimit(lpItem);

	for (int i = 0; i < iSlotLimit; i++)
	{
		if (g_SocketOptionSystem.GetSocketSlot(lpItem, i) != SOCKET_SLOT_NONE)
		{
			iCount++;
		}
	}

	return iCount;
}

// S22 IGC.GameServer_R_dump.exe sub_140676CB0: equip check of an item at a body slot (users only); the hands by ItemKindB (arrow,
// bolt, quiver), the requirements with the base stats plus the master passive (CCharacterStatInfo::GetAddStat iType 1, sub_1406A13C0),
// the reset items (sub_1406BDE00), the change rings by ItemKindB on the event maps and the groups 20 / 21 above 14,0
BOOL gObjIsItemPut(LPOBJ lpObj, CItem * lpItem, int pos )
{
	if (lpObj->Type != OBJ_USER)
	{
		return false;
	}

	int iKindB = GetItemKindB(lpItem->m_Type);
	bool bAmmunition = (iKindB == ITEM_KIND_B_ARROW || iKindB == ITEM_KIND_B_BOLT || iKindB == ITEM_KIND_B_QUIVER);

	// dump 140676CDB..140676D4C tests the kind of lpItem (a two-handed item is never an arrow / bolt / quiver), so the dump refuses a
	// two-handed bow next to its quiver; the port keeps the intended check on the item already held in that hand
	if (lpItem->m_TwoHand == 1)
	{
		if (pos == 0 || pos == 1)
		{
			for (int n = 0; n < 2; n++)
			{
				if (lpObj->pInventory[n].IsItem() == 1)
				{
					int iHandKindB = GetItemKindB(lpObj->pInventory[n].m_Type);

					if (iHandKindB != ITEM_KIND_B_ARROW && iHandKindB != ITEM_KIND_B_BOLT && iHandKindB != ITEM_KIND_B_QUIVER)
					{
						return false;
					}
				}
			}
		}
	}

	if (pos == 1)
	{
		if (lpObj->pInventory[0].IsItem() == 1)
		{
			if (bAmmunition == false && lpObj->pInventory[0].m_TwoHand)
			{
				return false;
			}
		}
	}

	if(lpItem->m_Part != pos)
	{
		if(pos == 1 || pos == 0)
		{
			if(lpItem->m_Part == 1 || lpItem->m_Part == 0)
			{

			}
			else
			{
				return false;
			}
		}
		else if(pos == 11)
		{
			if(lpItem->m_Part == 10)
			{

			}
			else
			{
				return false;
			}
		}
		else
		{
			return false;
		}
	}

	// dump 140676E42: the socket slots of both hands up to SocketSystem.xml TotalWeaponSocketLimit (682)
	if ( (pos == 0 || pos == 1) && lpObj->pInventory[pos ^ 1].IsItem() == TRUE &&
		gObjGetItemSocketSlots(lpItem) + gObjGetItemSocketSlots(&lpObj->pInventory[pos ^ 1]) > g_SocketOptionSystem.m_TotalWeaponSocketLimit )
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,682), g_SocketOptionSystem.m_TotalWeaponSocketLimit);
		return false;
	}

	// dump 140676DB9: the knight swords of mastery and the shields of mastery / legendary ask the strength or the energy
	int iKindA = GetItemKindA(lpItem->m_Type);
	bool bStrengthOrEnergy = ((iKindA == ITEM_KIND_A_MASTERY_WEAPON && iKindB == ITEM_KIND_B_SWORD_KNIGHT) ||
		(iKindA == ITEM_KIND_A_MASTERY_SHIELD && iKindB == ITEM_KIND_B_SHIELD) ||
		(iKindA == ITEM_KIND_A_LEGENDARY_SHIELD && iKindB == ITEM_KIND_B_SHIELD));

	bool bStrength = (g_CharacterStatInfo.GetAddStat(lpObj, 0, 1) >= (lpItem->m_RequireStrength - lpItem->m_HJOpStrength));
	bool bEnergy = (g_CharacterStatInfo.GetAddStat(lpObj, 3, 1) >= lpItem->m_RequireEnergy);

	if (bStrengthOrEnergy == true)
	{
		if (bStrength == false && bEnergy == false)
		{
			return false;
		}
	}

	else
	{
		if (bStrength == false || bEnergy == false)
		{
			return false;
		}
	}

	if (g_CharacterStatInfo.GetAddStat(lpObj, 1, 1) < (lpItem->m_RequireDexterity - lpItem->m_HJOpDexterity))
	{
		return false;
	}

	if (g_CharacterStatInfo.GetAddStat(lpObj, 2, 1) < lpItem->m_RequireVitality)
	{
		return false;
	}

	if (g_CharacterStatInfo.GetAddStat(lpObj, 4, 1) < lpItem->m_RequireLeaderShip)
	{
		return false;
	}

	if (lpItem->IsPeriodItemExpire() == TRUE)
	{
		return false;
	}

	if (CheckCanWearResetItem(lpObj->m_Index, lpItem->m_Type) == false)	// dump 140676FC1
	{
		return false;
	}

	// dump 140676FCE: the only required level check, Level plus the master level unless CalcCharacter.ini NotAddMasterLevelToLevel
	if(lpObj->Level + (g_ConfigRead.calc.NotAddMasterLevelToLevel == true ? 0 : lpObj->m_PlayerData->MasterLevel) < lpItem->m_RequireLevel)
	{
		return false;
	}

	// dump 140677004: no other level check for wings or the helpers 13,0..15 (only the ring 13,10 and the map of 13,2 / 13,3)
	if(lpItem->m_Type >= ITEMGET(13,0) && lpItem->m_Type <= ITEMGET(13,15))
	{
		if(lpItem->m_Type == ITEMGET(13,10))
		{
			if(lpItem->m_Level <= 2)
			{
				if(lpObj->Level < 20)
				{
					return false;
				}
			}
			else
			{
				if(lpObj->Level < 50)
				{
					return false;
				}
			}
		}
		else if(lpItem->m_Type == ITEMGET(13,2))
		{
			if(lpObj->MapNumber == 7)
			{
				return false;
			}
		}
		else if(lpItem->m_Type == ITEMGET(13,3))
		{
			if(lpObj->MapNumber == 7)
			{
				return false;
			}
		}
	}

	if(lpItem->m_Type == ITEMGET(13,20) && lpItem->m_Level == 0)
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index,13,20,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,107) && lpItem->m_Level == 0)
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index,13,107,0);

		if(count != 0)
		{
			return false;
		}
	}

	// dump 1406770BE..1406771D5: the change rings (ItemKindB 32 / 33 / 61) and the Fenrir out of the Chaos Castle maps, the change
	// rings of sub_1404C2180 out of the Illusion Temple maps (the dump tests 45..49 and leaves out the 6th temple, map 50: the port
	// keeps all the temples)
	if (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		if (iKindB == ITEM_KIND_B_EVENT_CHANGE_RING || iKindB == ITEM_KIND_B_COMMON_CHANGE_RING || iKindB == ITEM_KIND_B_DECORATION_RING || lpItem->m_Type == ITEMGET(13,37))
		{
			return false;
		}
	}

	if (IT_MAP_RANGE(lpObj->MapNumber) || ITL_MAP_RANGE(lpObj->MapNumber))
	{
		if (g_IT_Event.CheckChangeRing(lpItem->m_Type))
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,38))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index,13,38,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,39))
	{
		int count = 0;

		for(int n = 0; n < 7; n++)
		{
			count = gObjGetItemCountInEquipment(lpObj->m_Index,13,10,n);

			if(count != 0)
			{
				return false;
			}
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,39,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,40,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,41,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,42,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,40))
	{
		int count = 0;

		for(int n = 0; n < 7; n++)
		{
			count = gObjGetItemCountInEquipment(lpObj->m_Index,13,10,n);

			if(count != 0)
			{
				return false;
			}
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,39,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,40,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,41,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,42,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,130))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 132, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,131))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 133, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,132))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 130, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,133))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 131, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,128))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 129, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,129))
	{
		int count = gObjGetItemCountInEquipment(lpObj->m_Index, 13, 128, 0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,41))
	{
		int count = 0;

		for(int n = 0; n < 7; n++)
		{
			count = gObjGetItemCountInEquipment(lpObj->m_Index,13,10,n);

			if(count != 0)
			{
				return false;
			}
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,39,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,40,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,41,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,42,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,42))
	{
		int count = 0;

		for(int n = 0; n < 7; n++)
		{
			count = gObjGetItemCountInEquipment(lpObj->m_Index,13,10,n);

			if(count != 0)
			{
				return false;
			}
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,39,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,40,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,41,0);

		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,42,0);

		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,10))
	{
		int count = 0;

		for(int n = 0; n < 7; n ++)
		{
			count = gObjGetItemCountInEquipment(lpObj->m_Index,13,10,n);

			if(count != 0)
			{
				return false;
			}
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,39,0);
		
		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,40,0);
		
		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,41,0);
		
		if(count != 0)
		{
			return false;
		}

		count = gObjGetItemCountInEquipment(lpObj->m_Index,13,42,0);
		
		if(count != 0)
		{
			return false;
		}
	}

	if(lpItem->m_Type == ITEMGET(13,169) || lpItem->m_Type == ITEMGET(13,170))
	{
		if (gObjGetItemCountInEquipment(lpObj->m_Index, 13, 169, 0) > 0 ||
			gObjGetItemCountInEquipment(lpObj->m_Index, 13, 170, 0) > 0)
		{
			return false;
		}
	}

	if (g_PentagramSystem.IsKindPentagram(lpItem->m_Type) == true)	// dump 140677591 (1405BC520)
	{
		BYTE btMainAttribute = lpItem->m_BonusSocketOption & 0x0F;

		if (btMainAttribute != 1 &&
			btMainAttribute != 2 &&
			btMainAttribute != 3 &&
			btMainAttribute != 4 &&
			btMainAttribute != 5)
		{
			return false;
		}
	}

	// dump 1406775BB: above 14,0 only the groups 20 and 21 are equipment
	else if(lpItem->m_Type >= ITEMGET(14,00) && (lpItem->m_Type < ITEMGET(20,0) || lpItem->m_Type >= ITEMGET(22,0)))
	{
		return false;
	}

	return true;
}




BYTE gObjWerehouseRectCheck(int aIndex, int sx, int sy, int width, int height)
{
	int x, y;
	int blank = 0;

	if (sx + width > 8)
	{
		return -1;
	}

	if (sx + width < 0)
	{
		return -1;
	}

	if (!CheckOutOfWarehouse(aIndex, sy, height))
	{
		return -1;
	}

	int xx, yy;

	LPOBJ lpObj = &gObj[aIndex];

	for (y = 0; y < height; y++)
	{

		yy = sy + y;

		for (x = 0; x < width; x++)
		{
			xx = sx + x;

			if (WarehouseExtentCheck(xx, yy, 8, MAX_WAREHOUSE_H))
			{
				if (*(BYTE*)(gObj[aIndex].pWarehouseMap + (sy + y) * 8 + (sx + x)) != 255)
				{
					blank += 1;
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d", __FILE__, __LINE__);
				return -1;
			}
		}
	}

	if (blank == 0)
	{
		return sx + sy * 8;
	}
	return  -1;
}




BYTE gObjMapRectCheck(BYTE * lpMapBuf, int sx, int sy, int ex, int ey, int width, int height)
{
	int x,y;
	int blank = 0;

	if(sx + width > ex || sx + width < 0)
	{
		return -1;
	}

	if(sy + height > ey || sy + height < 0)
	{
		return -1;
	}

	int xx,yy;

	for(y = 0; y < height; y++)
	{
		yy = sy + y;

		for(x = 0; x < width; x++)
		{
			xx = sx + x;

			if(ExtentCheck(xx,yy,ex,ey)==1)
			{
				if(*(BYTE*)(lpMapBuf + (sy + y)*ex + (sx+x)) != 255)
				{
					blank += 1;
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d",__FILE__,__LINE__);
				return -1;
			}
		}
	}

	if(blank == 0)
	{
		return sy*ex+sx;
	}
	return  -1;

	return -1;
}




void gObjWarehouseItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = (itempos) % 8;
	int itemposy = (itempos) / 8;

	int xx, yy;

	if (!CheckOutOfWarehouse(aIndex, itemposy, yl))
	{
		return;
	}

	for (int y = 0; y < yl; y++)
	{
		yy = itemposy + y;

		for (int x = 0; x < xl; x++)
		{
			xx = itemposx + x;

			if (WarehouseExtentCheck(xx, yy, 8, MAX_WAREHOUSE_H))
			{
				*(BYTE*)(gObj[aIndex].pWarehouseMap + (itemposy + y) * 8 + (itemposx + x)) = set_byte;
			}
			else
			{
				g_Log.Add("error : %d/%d  %s %d", xx, yy, __FILE__, __LINE__);
				return;
			}
		}
	}
}




void gObjWarehouseItemSet(int aIndex, int itempos, BYTE set_byte)
{
	int width;
	int height;
	if(itempos < 0)
	{
		return;
	}
	else if(itempos > (WAREHOUSE_SIZE-1))
	{
		return;
	}

	if(gObj[aIndex].pWarehouse[itempos].GetSize((int&)width,(int &)height)==0)
	{
		g_Log.Add("error: Item does not exist %s %d",__FILE__,__LINE__);
		return;
	}

	gObjWarehouseItemBoxSet(aIndex,itempos,width,height,set_byte);
}




void gObjChaosItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = (itempos)%8;
	int itemposy = (itempos)/8;

	int xx,yy;

	for(int y = 0; y < yl; y ++)
	{
		yy = itemposy + y;

		for(int x = 0; x < xl; x++)
		{
			xx = itemposx + x;

			if(ExtentCheck(xx,yy,8,4)==1)
			{
				*(BYTE*)(gObj[aIndex].pChaosBoxMap + (itemposy + y)*8+(itemposx + x)) = set_byte;
			}
			else
			{
				g_Log.Add("error : %d/%d  %s %d",xx,yy,__FILE__,__LINE__);
				return;
			}
		}
	}
}




void gObjChaosItemSet(int aIndex, int itempos, BYTE set_byte)
{
	int width;
	int height;

	if(itempos < 0)
	{
		return;
	}

	else if(itempos > (CHAOS_BOX_SIZE-1))
	{
		return;
	}

	if(gObj[aIndex].pChaosBox[itempos].GetSize((int&)width,(int &)height)==0)
	{
		g_Log.Add("error: Item does not exist %s %d",__FILE__,__LINE__);
		return;
	}

	gObjChaosItemBoxSet(aIndex,itempos,width,height,set_byte);
}




BYTE gObjChaosBoxInsertItemPos(int aIndex, CItem item, int pos, int source)
{

	LPOBJ lpObj;
	BYTE TempMap[CHAOS_BOX_MAP_SIZE];

	int w,h,iwidth,iheight;

	int blank,useClass;

	if(pos < 0 || pos > (CHAOS_BOX_SIZE-1))
	{
		return -1;
	}

	useClass = 0;

	lpObj = &gObj[aIndex];

	if(lpObj->pChaosBox[pos].IsItem() == 1)
	{
		return -1;
	}

	if(item.IsItem() == 0)
	{
		return -1;
	}

	w = pos%8;
	h = pos/8;

	if(ExtentCheck(w,h,8,4) == 0)
	{
		return -1;
	}

	item.GetSize((int &)iwidth,(int &)iheight);

	if(source >= 0)
	{
		memcpy(TempMap,lpObj->pChaosBoxMap,CHAOS_BOX_MAP_SIZE);
		gObjChaosItemBoxSet(lpObj->m_Index,source,iwidth,iheight,255);
	}

	if(*(BYTE*)(lpObj->pChaosBoxMap + h * 8 + w) != 255)
	{
		if(source >= 0)
		{
			memcpy(lpObj->pChaosBoxMap,TempMap,CHAOS_BOX_MAP_SIZE);
		}
		return -1;
	}

	blank = gObjMapRectCheck(lpObj->pChaosBoxMap,w,h,8,4,iwidth,iheight);

	if(blank == 255)
	{
		if(source >= 0)
		{
			memcpy(lpObj->pChaosBoxMap,TempMap,CHAOS_BOX_MAP_SIZE);
		}
		return -1;
	}

	lpObj->pChaosBox[pos] = item;
	return pos;
}




BYTE gObjWarehouseInsertItemPos(int aIndex, CItem item, int pos, int source)
{
	LPOBJ lpObj;
	BYTE TempMap[WAREHOUSE_SIZE];

	int w, h, iwidth, iheight;

	int blank, useClass;

	if (pos < 0 || pos >(WAREHOUSE_SIZE - 1))	//OK
	{
		return -1;
	}

	useClass = 0;

	lpObj = &gObj[aIndex];

	if (lpObj->pWarehouse[pos].IsItem() == 1)
	{
		return -1;
	}

	if (item.IsItem() == 0)
	{
		return -1;
	}

	w = pos % 8;
	h = pos / 8;

	if (!WarehouseExtentCheck(w, h, 8, MAX_WAREHOUSE_H))
	{
		return -1;
	}

	item.GetSize((int &)iwidth, (int &)iheight);

	if (source >= 0)
	{
		memcpy(TempMap, lpObj->pWarehouseMap, WAREHOUSE_SIZE);
		gObjWarehouseItemBoxSet(lpObj->m_Index, source, iwidth, iheight, 255);
	}

	if (*(BYTE*)(lpObj->pWarehouseMap + h * 8 + w) != 255)
	{
		if (source >= 0)
		{
			memcpy(lpObj->pWarehouseMap, TempMap, WAREHOUSE_SIZE);
		}
		return -1;
	}

	blank = gObjWerehouseRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

	if (blank == 255)
	{
		if (source >= 0)
		{
			memcpy(lpObj->pWarehouseMap, TempMap, WAREHOUSE_SIZE);
		}
		return -1;
	}

	lpObj->pWarehouse[pos] = item;
	return pos;
}




BYTE gObjInventoryInsertItemPos(int aIndex, CItem item, int pos, BOOL RequestCheck)
{
	if (pos < 0 || pos > INVENTORY_SIZE)	//236 from 6.2
	{
		return -1;
	}

	LPOBJ lpObj;
	BYTE TempInventoryMap[INVENTORY_MAP_SIZE];

	int w, h, iwidth, iheight;

	int blank, useClass = 0;

	lpObj = &gObj[aIndex];

	if (lpObj->pInventory[pos].IsItem() == 1)
	{
		return -1;
	}

	if (item.IsItem() == 0)
	{
		return -1;
	}

	if (pos < 12 || pos == 236)
	{
		useClass = item.IsClass(lpObj->Class, lpObj->m_PlayerData->DbClass);

		if (useClass == 0)
		{
			g_Log.Add("error-L2: It is not his class");
			return -1;
		}

		if (RequestCheck != 0)
		{
			if (gObjIsItemPut(lpObj, &item, pos) == 0)
			{
				return -1;
			}
		}
	}
	else
	{
		w = (pos - 12) % 8;
		h = (pos - 12) / 8;

		item.GetSize((int &)iwidth, (int &)iheight);

		bool bResult = CheckOutOfInventory(aIndex, h, iheight);
		// ----
		if (!bResult)
		{
			if (bResult == -1)
			{
				return -2;
			}
			// ----
			return -1;
		}
		// ----
		if (!InventoryExtentCheck(w, h, 8, MAX_INVENTORY_H2))	//OK
		{
			return -1;
		}

		memcpy(TempInventoryMap, lpObj->pInventoryMap, INVENTORY_MAP_SIZE);	//OK

		if (*(BYTE*)(lpObj->pInventoryMap + h * 8 + w) != 255)
		{
			memcpy(lpObj->pInventoryMap, TempInventoryMap, INVENTORY_MAP_SIZE);	//OK
			return -1;
		}

		blank = gObjInventoryRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

		if (blank >= 254)
		{
			memcpy(lpObj->pInventoryMap, TempInventoryMap, INVENTORY_MAP_SIZE);	//OK
			return -1;
		}
	}

	lpObj->pInventory[pos] = item;

	if (pos > 11)
	{
		gObjInventoryItemSet(aIndex, pos, 1);
	}

	if (pos < 12 || pos == 236)
	{
		CItem * lpItem = &lpObj->pInventory[pos];

		if (lpItem->m_Option1)
		{
			int result = gObjWeaponMagicAdd(lpObj, lpItem->m_Special[0], lpItem->m_Level);

			if (result >= 0)
			{
				GSProtocol.GCMagicListOneSend(lpObj->m_Index, result, lpItem->m_Special[0], lpItem->m_Level, 0, 0);
			}
		}
	}
	return pos;
}

BOOL gObjInventorySearchSerialNumber(LPOBJ lpObj, UINT64 serial)
{
	UINT64 s_num;
	int count = 0;

	if(gItemSerialCheck == 0)
	{
		return true;
	}

	if(serial == 0 || serial == (UINT64)-1)
	{
		return true;
	}

	for(int n = 0; n < INVENTORY_SIZE; n++)
	{
		s_num = lpObj->pInventory[n].GetNumber();

		if (s_num != 0 && s_num == serial && s_num != (UINT64)-1)
		{
			count++;
		}
	}

	if(count <= 1)
	{
		return true;
	}

	for(int n = 0; n < INVENTORY_SIZE; n++)
	{
		s_num = lpObj->pInventory[n].GetNumber();

		if (s_num != 0 && s_num == serial && s_num != (UINT64)-1)
		{
			g_Log.Add("error-L1: CopyItem Id[%s] Char[%s] Item[%s] InventoryPos[%d] serial[%I64d]",lpObj->AccountID,lpObj->Name,lpObj->pInventory[n].GetName(),n,s_num);
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,15),lpObj->m_Index,1);
			gObjUserKill(lpObj->m_Index);
		}
	}

	return false;
}




BOOL gObjWarehouseSearchSerialNumber(LPOBJ lpObj, UINT64 sirial)
{
	UINT64 s_num;
	int count = 0;

	if(gItemSerialCheck == 0)
	{
		return true;
	}

	if (sirial == 0 || sirial == (UINT64)-1)
	{
		return true;
	}

	for(int n = 0; n < WAREHOUSE_SIZE; n++)
	{
		s_num = lpObj->pWarehouse[n].GetNumber();

		if (s_num != 0 && s_num == sirial && s_num != (UINT64)-1)
		{
			count++;
		}
	}

	if(count <= 1)
	{
		return true;
	}

	for(int n = 0; n < WAREHOUSE_SIZE; n++)
	{
		s_num = lpObj->pWarehouse[n].GetNumber();

		if (s_num != 0 && s_num == sirial && s_num != (UINT64)-1)
		{
			g_Log.Add("error-L1: CopyItem Id[%s] Char[%s] Item[%s] warehousepos[%d] serial[%I64d]",lpObj->AccountID,lpObj->Name,lpObj->pWarehouse[n].GetName(),n,s_num);
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,15),lpObj->m_Index,1);
			gObjUserKill(lpObj->m_Index);
		}
	}

	return false;
}




// S22 body slots of gObjInventoryMoveItem (dump 1406789E0 tests pos <= 11 || (BYTE)(pos + 20) <= 2): the 12 wear slots, the
// pentagram 236 and the earrings 237 / 238
static bool IsMoveItemBodySlot(int iPos)
{
	return iPos < INVETORY_WEAR_SIZE || (iPos >= INVENTORY_PENTAGRAM && iPos < INVENTORY_SIZE);
}

BYTE gObjInventoryMoveItem(int aIndex, unsigned char source, unsigned char target, int& durSsend, int& durTsend, unsigned char sFlag, unsigned char tFlag, unsigned char* siteminfo)
{
	LPOBJ lpObj;
	BYTE TempInventoryMap[225];
	int size = 225;
	int w,h;
	int iwidth,iheight;
	int blank;
	UINT64 s_num;

	CItem * sitem;
	CItem * titem;


	durSsend = 0;
	durTsend = 0;

	lpObj = &gObj[aIndex];

	if ( lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_State == 32 )
	{
		g_Log.AddC(TColor::Red, "[gObjInventoryMoveItem] Can't move item in inventory - MapServerMove");
		return -1;
	}

	int useClass = 0;
	bool bReplaceWear = false;
	__try
	{
		if(sFlag == 2 || tFlag == 2)
		{
			if(lpObj->m_IfState.type != 6)
			{
				g_Log.Add("He is not using warehouse [%s][%s]",lpObj->AccountID,lpObj->Name);
				return -1;
			}

			if(lpObj->m_IfState.state == 0)
			{
				g_Log.Add("He is not using warehouse [%s][%s]",lpObj->AccountID,lpObj->Name);
				return -1;
			}
		}

		switch(sFlag)
		{
		case 0:
			if(source > (MAIN_INVENTORY_SIZE-1) && IsMoveItemBodySlot(source) == false)	// dump 140678B65 / 140678B71: 0..203 and 236..238
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			if(lpObj->pInventory[source].IsItem() == 0)
			{
				g_Log.Add("Item does not exist [%s][%s] %d",lpObj->AccountID,lpObj->Name,__LINE__);
				return -1;
			}

			sitem = &lpObj->pInventory[source];

			// dump 140678BDC..140678C4F: an activated ride pet (m_JewelOfHarmonyOption 1) or activatable item (durability 254) is not moved
			if((IsRideablePetItem(sitem->m_Type) == true && sitem->m_JewelOfHarmonyOption == 1) ||
				(IsActivatableItem(sitem->m_Type) == true && sitem->m_Durability == 254.0f))
			{
				GSProtocol.GCServerMsgStringSend("You cannot move used item.", lpObj->m_Index, 1);
				return -1;
			}

			if(lpObj->MapNumber == MAP_INDEX_ICARUS || lpObj->MapNumber == MAP_INDEX_RED_SMOKE_ICARUS)	// dump 140678C5B / 140678C66: Icarus and Red Smoke Icarus
			{
				if(source == 8)
				{
					if(sitem->m_Type == ITEMGET(13,3))
					{
						if(lpObj->pInventory[7].IsItem() == 0)
						{
							return -1;
						}
					}
					else if(sitem->m_Type == ITEMGET(13,37))
					{
						if(lpObj->pInventory[7].IsItem() == 0)
						{
							return -1;
						}
					}

					else if (sitem->m_Type == ITEMGET(13, 4)) //season4 add-on
					{
						if (lpObj->pInventory[7].IsItem() == 0)
						{
							return -1;
						}
					}
				}
				else if (source == 7) //OK
				{
					if (lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type != ITEMGET(13, 3) &&
						//season4 add-on
						lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type != ITEMGET(13, 37) &&
						lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type != ITEMGET(13, 4))
					{
						return -1;
					}
				}
			}

			break;
		case 2:
			if(source < 0 || source > (WAREHOUSE_SIZE-1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			if(lpObj->pWarehouse[source].IsItem() == 0)
			{
				g_Log.Add("Item does not exist [%s][%s] %d",lpObj->AccountID,lpObj->Name,__LINE__);
				return -1;
			}

			sitem = &lpObj->pWarehouse[source];
			break;
		case 3:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 19:
		case 20:
		case 27:
			if(source < 0 || source > (CHAOS_BOX_SIZE -1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			if(lpObj->pChaosBox[source].IsItem() == 0)
			{
				g_Log.Add("Item does not exist [%s][%s] %d",lpObj->AccountID,lpObj->Name,__LINE__);
				return -1;
			}

			sitem = &lpObj->pChaosBox[source];
			break;
		case 22:	// dump 140678EBC: the Muun inventory, only towards the bags of the inventory (Common.ini [Custom] EnabledMuunTradePStore)
			if (source < 0 || source > (MUUN_INVENTORY_SIZE - 1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			if (lpObj->pMuunInventory[source].IsItem() == 0)
			{
				g_Log.Add("Item does not exist [%s][%s] %d",lpObj->AccountID,lpObj->Name,__LINE__);
				return -1;
			}

			// the dump also lets the equipped Muuns (0..2) leave without taking their effect off: the port keeps them
			if (g_ConfigRead.data.common.EnabledMuunTradePStore == 0 || tFlag != 0 || source < MAX_MUUN_EFFECT_LIST ||
				IsMoveItemBodySlot(target) == true)
			{
				return -1;
			}

			sitem = &lpObj->pMuunInventory[source];
			break;
		case 4:	// the 9.5 in-world personal store area is not used in S22 (the dump refuses flag 4 too, 1406789E0 jump table)
			return -1;
		default: return -1;
		}

		BYTE level;
		BYTE op1;
		BYTE op2;
		BYTE op3;
		BYTE dur;
		int type;

		BufferItemtoConvert3(siteminfo,type,level,op1,op2,op3,dur);

		if(sitem->m_Type != type || sitem->m_Level != level || sitem->m_Option1 != op1 || sitem->m_Option2 != op2 || sitem->m_Option3 != op3)
		{
			g_Log.AddC(TColor::Red, "Item information does not match. %x %x %x %x %x/ %x %x %x %x %x",type,level,op1,op2,op3,sitem->m_Type,sitem->m_Level,sitem->m_Option1,sitem->m_Option2,sitem->m_Option3);
			return -1;
		}

		switch(tFlag)
		{
		case 0:
			if(target > (MAIN_INVENTORY_SIZE - 1) && IsMoveItemBodySlot(target) == false)	// dump 140678FE6 / 140678FEE: 0..203 and 236..238
			{
				g_Log.Add("error-L1: %s %d",__FILE__,__LINE__);
				return -1;
			}

			titem = &lpObj->pInventory[target];
			break;
		case 2:
			if(target < 0 || target > (WAREHOUSE_SIZE - 1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			if(sitem->IsPeriodItem() == TRUE)
			{
				return -1;
			}

			titem = &lpObj->pWarehouse[target];
			break;
		case 3:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 19:
		case 20:
		case 27:
			if(target < 0 || target > (CHAOS_BOX_SIZE -1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			titem = &lpObj->pChaosBox[target];

			if(sFlag == 0)
			{
				// dump 140679122..14067A1F2: per window. The chaos machine (3) and the windows 11..14 take any item except lucky,
				// bound (IsSetDropExcluded, groups 5/6) and period items; the item list of the S22 mixes is only window 27
				if(tFlag == 3 || (tFlag >= 11 && tFlag <= 14))
				{
					if(g_LuckyItemManager.IsLuckyItemEquipment(sitem->m_Type) != FALSE)	// dump 140679134 / 14067974D / 140679840 / 140679933 / 140679A26
					{
						return -1;
					}

					if(IsSetDropExcluded(sitem->m_Type) == true)	// dump 140679150 / 14067976F / 140679862 / 140679955 / 140679A48
					{
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 14067916B
					{
						return -1;
					}
				}
				else if(tFlag == 5)
				{
					if(sitem->IsPeriodItem() == TRUE)	// dump 1406791FF
					{
						return -1;
					}

					if(sitem->m_Type == ITEMGET(12,15)	||
						sitem->m_Type == ITEMGET(14,13) ||
						sitem->m_Type == ITEMGET(14,14) ||
						sitem->m_Type == ITEMGET(14,16) ||
						sitem->m_Type == ITEMGET(14,22) ||
						sitem->m_Type == ITEMGET(13,31) ||
						sitem->m_Type == ITEMGET(14,53) ||
						//Season4.5 add-on
						sitem->m_Type == ITEMGET(13, 83) ||
						sitem->m_Type == ITEMGET(13, 84) ||
						sitem->m_Type == ITEMGET(13, 85) ||
						sitem->m_Type == ITEMGET(13, 86) ||
						sitem->m_Type == ITEMGET(13, 87) ||
						sitem->m_Type == ITEMGET(13, 88) ||
						sitem->m_Type == ITEMGET(13, 89) ||
						sitem->m_Type == ITEMGET(13, 90) ||
						sitem->m_Type == ITEMGET(13, 91) ||
						sitem->m_Type == ITEMGET(13, 92) ||
						//6.2
						sitem->m_Type == ITEMGET(14, 103) ||
						sitem->m_Type == ITEMGET(14, 104) ||
						sitem->m_Type == ITEMGET(14, 105) ||
						sitem->m_Type == ITEMGET(14, 106) ||
						sitem->m_Type == ITEMGET(14, 107) ||
						sitem->m_Type == ITEMGET(14, 108) ||
						sitem->m_Type == ITEMGET(14, 121) ||
						sitem->m_Type == ITEMGET(14, 122) ||
						sitem->m_Type == ITEMGET(14, 112) ||
						sitem->m_Type == ITEMGET(14, 113))
					{

					}
					else
					{
						return -1;
					}
				}
				else if(tFlag == 6)
				{
					if(g_kJewelOfHarmonySystem.IsJewelOfHarmonyOriginal(sitem->m_Type) == 0)
					{
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 140679327
					{
						return -1;
					}
				}
				else if(tFlag == 7)
				{
					if(g_kJewelOfHarmonySystem.IsEnableToMakeSmeltingStoneItem(sitem) == 0)
					{
						GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,278),lpObj->m_Index,1);
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 14067940E
					{
						return -1;
					}

					// dump 140679493 / 14067949F: the bound items (IsSetDropExcluded, groups 5/6, wider than the 9.5 IsJumpingEventItem) with Lang 278
					if(IsSetDropExcluded(sitem->m_Type) == true)
					{
						GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,278),lpObj->m_Index,1);
						return -1;
					}
				}
				else if(tFlag == 8)
				{
					if(g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(sitem) == 0)
					{
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 14067951A
					{
						return -1;
					}
				}
				else if(tFlag == 9)
				{
					if(sitem->m_Type != ITEMGET(14,54) && sitem->m_Type != ITEMGET(14,92) && sitem->m_Type != ITEMGET(14,93) && sitem->m_Type != ITEMGET(14,95))
					{
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 1406795DD
					{
						return -1;
					}
				}
				else if(tFlag == 10)
				{
					if(sitem->m_Type != ITEMGET(14,88) && sitem->m_Type != ITEMGET(14,89) && sitem->m_Type != ITEMGET(14,90))
					{
						return -1;
					}

					if(sitem->IsPeriodItem() == TRUE)	// dump 1406796B2
					{
						return -1;
					}
				}
				else if(tFlag == 15)
				{
					for (int i=0;i<CHAOS_BOX_SIZE;i++)
					{
						if(gObj[aIndex].pChaosBox[i].IsItem())
						{
							return -1;
						}
					}
					if(sitem->m_Type == ITEMGET(13,137) || sitem->m_Type == ITEMGET(13,142))
					{
						if(lpObj->Class == CLASS_MAGUMSA)
						{
							MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,608));
							return -1;
						}
					}
					if(sitem->m_Type == ITEMGET(13,143) || sitem->m_Type == ITEMGET(13,138))
					{
						if(lpObj->Class == CLASS_RAGEFIGHTER)
						{
							MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,609));
							return -1;
						}
					}
				}
				else if(tFlag == 16)
				{
					for (int i=0;i<CHAOS_BOX_SIZE;i++)
					{
						if(gObj[aIndex].pChaosBox[i].IsItem())
						{
							return -1;
						}
					}
				}

				else if (tFlag == 19)
				{
					if(sitem->IsPeriodItem() == TRUE)	// dump 140679CCB / 140679CD9
					{
						return -1;
					}
				}

				else if(tFlag == 20)
				{
					if(sitem->IsPeriodItem() == TRUE)	// dump 140679D67
					{
						return -1;
					}

					if(sitem->m_Type != ITEMGET(14,21) || sitem->m_Level != 3)
					{
						return -1;
					}
				}

				else	// window 27 (dump 140678FE4 jump table: 27 goes with the chaos box windows)
				{
					if(sitem->IsPeriodItem() == TRUE)	// dump 140679E12
					{
						return -1;
					}

					// dump 140679E8F..14067A16C: the S22 list (no 12,26 / 12,30 / 12,31; adds 12,279..282, 13,351..402, 13,407 and the MasteryItemMix materials)
					if(sitem->m_Level < 4 && sitem->m_Option3*4 < 4)
					{
						if(sitem->m_Type == ITEMGET(12,15) || sitem->m_Type == ITEMGET(14,13) || sitem->m_Type == ITEMGET(14,14) || sitem->m_Type == ITEMGET(14,16) || sitem->m_Type == ITEMGET(14,22) || sitem->m_Type == ITEMGET(13,14))
						{
							
						}
						else if(sitem->m_Type >= ITEMGET(12,0) && sitem->m_Type <= ITEMGET(12,2))
						{

						}
						else if(sitem->m_Type >= ITEMGET(12,36) && sitem->m_Type <= ITEMGET(12,43))
						{

						}
						else if(sitem->m_Type >= ITEMGET(12,262) && sitem->m_Type <= ITEMGET(12,265))
						{

						}
						else if(sitem->m_Type >= ITEMGET(12,279) && sitem->m_Type <= ITEMGET(12,282))	// dump 140679F3E
						{

						}
						else if(sitem->m_Type == ITEMGET(12,49) || sitem->m_Type <= ITEMGET(12,50))
						{

						}
						else if(sitem->m_Type == ITEMGET(14,17) || sitem->m_Type == ITEMGET(14,18))
						{

						}
						else if(sitem->m_Type == ITEMGET(13,49) || sitem->m_Type == ITEMGET(13,50))
						{

						}
						else if(sitem->m_Type == ITEMGET(13,2) && sitem->m_Durability == 255.0f)
						{

						}
						else if(sitem->m_Type == ITEMGET(13,16) || sitem->m_Type == ITEMGET(13,17))
						{

						}

						else if(sitem->m_Type == ITEMGET(14,31))
						{

						}

						else if(sitem->m_Type == ITEMGET(12,136))
						{

						}

						else if(sitem->m_Type == ITEMGET(13,276))
						{

						}

						else if(sitem->m_Type == ITEMGET(13,277))
						{

						}

						else if(
							sitem->m_Type == ITEMGET(13,32) ||
							sitem->m_Type == ITEMGET(13,33) ||
							sitem->m_Type == ITEMGET(13,34) ||
							sitem->m_Type == ITEMGET(13,35) ||
							sitem->m_Type == ITEMGET(13,36) ||
							sitem->m_Type == ITEMGET(13,37) ||
							sitem->m_Type == ITEMGET(13,51) ||
							sitem->m_Type == ITEMGET(13,52) ||
							sitem->m_Type == ITEMGET(13,53) ||
							sitem->m_Type == ITEMGET(12,140) ||
							sitem->m_Type == ITEMGET(12,137) ||
							sitem->m_Type == ITEMGET(13,147) 
							)
						{

						}
						else if(sitem->m_Type == ITEMGET(14,3) || sitem->m_Type == ITEMGET(14,38) || sitem->m_Type == ITEMGET(14,39))
						{

						}
						else if(g_kJewelOfHarmonySystem.IsJewelOfHarmonyPurity(sitem->m_Type) == 1)
						{

						}
						else if(sitem->m_Type == ITEMGET(13,51))
						{

						}
						else if(sitem->m_Type == ITEMGET(13,52))
						{

						}
						else if(sitem->m_Type == ITEMGET(13,53))
						{

						}
						else if(sitem->m_Type >= ITEMGET(13,83) && sitem->m_Type <= ITEMGET(13,92))
						{

						}
						else if(sitem->m_Type == ITEMGET(12,140))
						{

						}
						else if(sitem->m_Type == ITEMGET(12,137))
						{

						}
						else if(sitem->m_Type == ITEMGET(14,31))
						{

						}
						else if(sitem->m_Type == ITEMGET(14,53))
						{

						}
						else if(sitem->m_Type == ITEMGET(14,96))
						{
						
						}
						else if(sitem->m_Type >= ITEMGET(14,112) && sitem->m_Type <= ITEMGET(14,113))
						{

						}
						else if(sitem->m_Type >= ITEMGET(14,121) && sitem->m_Type <= ITEMGET(14,122))
						{

						}
						else if(sitem->m_Type >= ITEMGET(14,103) && sitem->m_Type <= ITEMGET(14,108))
						{

						}

						else if(sitem->m_Type >= ITEMGET(14,176) && sitem->m_Type <= ITEMGET(14,180))
						{

						}

						else if(sitem->m_Type >= ITEMGET(14,181) && sitem->m_Type <= ITEMGET(14,190))
						{

						}

						else if(sitem->m_Type >= ITEMGET(14,191) && sitem->m_Type <= ITEMGET(14,202))
						{

						}

						else if (sitem->m_Type >= ITEMGET(14, 210) && sitem->m_Type <= ITEMGET(14, 212))
						{

						}
						else if (sitem->m_Type >= ITEMGET(13, 351) && sitem->m_Type <= ITEMGET(13, 402))	// dump 14067A13F
						{

						}
						else if (sitem->m_Type == ITEMGET(13, 407))	// dump 14067A15C
						{

						}
						else if (g_MixSystem.IsMasteryItemMixMaterial(sitem->m_Type) == true)	// dump 14067A16C (sub_140360A40)
						{

						}
						else
						{
							return -1;
						}
					}
					else if(sitem->m_Type == ITEMGET(14,11))	// dump 14067A190
					{
						return -1;
					}
					else if(IsSetDropExcluded(sitem->m_Type) == true)	// dump 14067A1B5 / 14067A1D8 (groups 5/6, wider than the 9.5 IsJumpingEventItem)
					{
						return -1;
					}
				}
			}
			break;
		case 22:
			// dump 14067A233: the Muun inventory as the target (0..102, else error-L1 14067DD2E). The move itself copies only from the
			// source flag 4 (14067CF69), which the source table refuses (14067DE53): nothing moves, the checks below still run and the
			// move answers 0 (14067DD27)
			if(target > (MUUN_INVENTORY_SIZE - 1))
			{
				g_Log.Add("error-L1 : %s %d",__FILE__,__LINE__);
				return -1;
			}

			titem = &lpObj->pMuunInventory[target];
			break;
		case 4:	// the 9.5 in-world personal store area is not used in S22
			return -1;
		default: return -1;
		}

		s_num = sitem->GetNumber();

		// dump 14067A253..14067A291: the inventory and warehouse serial searches, S22 has no serial-0 item check (9.5 SerialZeroCheck)
		if(gObjInventorySearchSerialNumber(lpObj,s_num) == 0)
		{
			return -1;
		}

		if(gObjWarehouseSearchSerialNumber(lpObj,s_num) == 0)
		{
			return -1;
		}

		// dump 14067A2E4..14067A33B: an occupied target0..11 / 236..238 (any target flag) is not stacked; with [Settings]
		// ReplaceWearItem the worn item is replaced later (14067B27A), else the move fails
		if (titem->IsItem() == 1 && sFlag == 0 && IsMoveItemBodySlot(target) == true)
		{
			if (g_bReplaceWearItem == false)
			{
				return -1;
			}

			if (gObjCanReplaceWearItem(lpObj, source) == false)
			{
				return -1;
			}

			bReplaceWear = true;
		}
		else if (titem->IsItem() == 1)
		{
			if (sFlag != 0)
			{
				return -1;
			}

			if (sitem->m_Type != titem->m_Type)
			{
				return -1;
			}

			if (sitem->m_Level != titem->m_Level)
			{
				return -1;
			}

			int max_count = IsOverlapItem(titem->m_Type);

			if (max_count == 0)
			{
				return -1;
			}

			int t_dur = titem->m_Durability;

			if (t_dur < max_count)
			{
				int dif_dur = max_count - int(titem->m_Durability);

				if (dif_dur > sitem->m_Durability)
				{
					dif_dur = sitem->m_Durability;
				}

				titem->m_Durability += dif_dur;
				sitem->m_Durability -= dif_dur;

				if (titem->m_Type == ITEMGET(14, 29) && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(14, 28), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				if (titem->m_Type == ITEMGET(14, 110) && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(14, 111), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				if (titem->m_Type == ITEMGET(12, 144) && max_count <= titem->m_Durability && titem->m_BonusSocketOption == sitem->m_BonusSocketOption)
				{
					titem->m_Durability -= max_count;

					BYTE btMainAttribute = titem->m_BonusSocketOption;

					if (titem->m_Durability == 0)
					{
						gObjInventoryDeleteItem(aIndex, target);
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					// dump 14067A888: the full stack of Mithril Fragments gives a Mithril (12,145) with its element
					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(12, 145), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, sitem->m_BonusSocketOption);
				}

				if (titem->m_Type == ITEMGET(12, 146) && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(12, 149), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				if (titem->m_Type == ITEMGET(13, 145) && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(13, 146), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				if (titem->m_Type == ITEMGET(14, 101) && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(14, 102), sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				// dump 14067A58D / 14067AC13 / 14067AD2B: Guardian Elite Opt Change Pcs (14,469) -> Seal (14,470), Elemental Powder
				// (14,290) -> Elemental Capsule (14,293) and the guild charm fragments (KindA 24) -> their charm. The dump also
				// takes a full stack of a KindA 24 item without a charm and creates nothing (item -1): those stay untouched here
				int iFullStackItem = -1;

				if (titem->m_Type == ITEMGET(14, 469))
				{
					iFullStackItem = ITEMGET(14, 470);
				}
				else if (titem->m_Type == ITEMGET(14, 290))
				{
					iFullStackItem = ITEMGET(14, 293);
				}
				else if (GetItemKindA(titem->m_Type) == ITEM_KIND_A_GUILD_CHARM_FRAGMENT)
				{
					if (titem->m_Type >= ITEMGET(20, 43) && titem->m_Type <= ITEMGET(20, 49))
					{
						iFullStackItem = titem->m_Type + 7;	// (20,50)..(20,56)
					}
					else if (titem->m_Type == ITEMGET(20, 81) || titem->m_Type == ITEMGET(20, 87) || titem->m_Type == ITEMGET(20, 162))
					{
						iFullStackItem = titem->m_Type + 1;	// (20,82) / (20,88) / (20,163)
					}
				}

				if (iFullStackItem != -1 && max_count <= titem->m_Durability)
				{
					titem->m_Durability -= max_count;

					if (titem->m_Durability == 0)
					{
						gObjInventoryItemSet(aIndex, target, 255);
						gObj[aIndex].pInventory[target].Clear();
						GSProtocol.GCInventoryItemDeleteSend(aIndex, target, 1);
						durTsend = 0;
					}
					else
					{
						durTsend = 1;
					}

					ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, iFullStackItem, sitem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
				}

				if (sitem->m_Durability > 0)
				{
					durSsend = 1;
					durTsend = 1;
				}
				else
				{
					switch (sFlag)
					{
					case 0:
						gObjInventoryDeleteItem(aIndex, source);
						GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, source, 1);
						durTsend = 1;
					default:	return 0;
					}
				}
			}
			return -1;
		}

		// dump 14067A387 / 14067AF7A: the relic of the Illusion Temple (1404C1970, "[ITR]") then of the league (1404C35B0, "[ITL]")
		if (IT_MAP_RANGE(lpObj->MapNumber) == TRUE)
		{
			if (lpObj->pInventory[source].m_Type == ITEMGET(14, 223))
			{
				g_IT_Event.SetRelicsInventoryPos(lpObj->MapNumber, aIndex, target);
				g_Log.Add("[ITR][gObjInventoryMoveItem]Name:%s,Index:%d,target:%d", lpObj->Name, aIndex, target);
			}
		}

		if (ITL_MAP_RANGE(lpObj->MapNumber) == TRUE)
		{
			if (lpObj->pInventory[source].m_Type == ITEMGET(14, 223))
			{
				g_IllusionTempleLeagueEvent.SetRelicsInventoryPos(lpObj->MapNumber, aIndex, target);
				g_Log.Add("[ITL][gObjInventoryMoveItem]Name:%s,Index:%d,target:%d", lpObj->Name, aIndex, target);
			}
		}

		switch(tFlag)
		{
		case 0:
		case 4:
			if(IsMoveItemBodySlot(target) == true)	// dump 14067AFC8 / 14067AFD0: the earrings 237 / 238 too, not the inventory grid
			{
				if(lpObj->MapNumber == MAP_INDEX_ICARUS || lpObj->MapNumber == MAP_INDEX_RED_SMOKE_ICARUS)	// dump 14067AFE7 / 14067AFF1
				{
					if(target == 10)
					{
						if(lpObj->pInventory[source].m_Type == ITEMGET(13,10))
						{
							return -1;
						}
					}
					else if(target == 11)
					{
						if(lpObj->pInventory[source].m_Type == ITEMGET(13,10))
						{
							return -1;
						}
					}
					if(target == 10)
					{
						if(lpObj->pInventory[source].m_Type == ITEMGET(13,40))
						{
							return -1;
						}
					}
					else if(target == 11)
					{
						if(lpObj->pInventory[source].m_Type == ITEMGET(13,40))
						{
							return -1;
						}
					}
				}

				if(IsMoveItemBodySlot(target) == true)	// dump 14067B000 / 14067B006
				{
					if(lpObj->MapNumber == MAP_INDEX_ICARUS || lpObj->MapNumber == MAP_INDEX_KANTURU_BOSS || lpObj->MapNumber == MAP_INDEX_RED_SMOKE_ICARUS)	// dump 14067B019..14067B025
					{
						if(target == 10)
						{
							if(lpObj->pInventory[source].m_Type == ITEMGET(13,39) || lpObj->pInventory[source].m_Type == ITEMGET(13,40) ||
								lpObj->pInventory[source].m_Type == ITEMGET(13,10))
							{
								return -1;
							}
						}
						else if(target == 11)
						{
							if(lpObj->pInventory[source].m_Type == ITEMGET(13,39) || lpObj->pInventory[source].m_Type == ITEMGET(13,40) ||
								lpObj->pInventory[source].m_Type == ITEMGET(13,10))
							{
								return -1;
							}
						}
					}
				}

				if (g_MineSystem.IsPickax(lpObj->pInventory[source].m_Type) == TRUE && lpObj->m_PlayerData->m_bPStoreOpen)
					return -1;

				useClass = sitem->IsClass(lpObj->Class, lpObj->m_PlayerData->DbClass);

				if(useClass == 0)
					return -1;

				// dump 1406789E0: gObjIsItemPut also checks the reset items (sub_1406BDE00), not called again here
				if(gObjIsItemPut(lpObj,sitem,target) == 0)
					return -1;

				// dump 14067B26F..14067B2D0: the occupied body slot, the item takes the place of the worn one (answer 0)
				if(bReplaceWear == true)
				{
					if(g_bReplaceWearItem == false)
						return -1;

					if(gObjReplaceWearItem(lpObj, source) == false)
						return -1;

					return 0;
				}

			}
			else 
			{
				if(target >= MAIN_INVENTORY_SIZE)	// dump 14067B2D5: the grid branch, never a body slot
				{
					if(lpObj->pInventory[source].m_Type == ITEMGET(12,26))
					{
						if(lpObj->pInventory[source].m_Level == 1 ||
							lpObj->pInventory[source].m_Level == 2 ||
							lpObj->pInventory[source].m_Level == 3 ||
							lpObj->pInventory[source].m_Level == 4 ||
							lpObj->pInventory[source].m_Level == 5)
						{
							return -1;
						}
					}	
				}

				w = (target - INVETORY_WEAR_SIZE)%8;
				h = (target - INVETORY_WEAR_SIZE)/8;

				if (!InventoryExtentCheck(w, h, 8, MAX_INVENTORY_H2))
				{
					return -1;
				}

				sitem->GetSize((int &)iwidth,(int &)iheight);
				memcpy(TempInventoryMap,lpObj->pInventoryMap,size);

				switch(sFlag)
				{
				case 0:
				case 4:
					if(IsMoveItemBodySlot(source) == false)	// dump 14067B406 / 14067B40A
					{
						gObjInventoryItemBoxSet(lpObj->m_Index,source,iwidth,iheight,255);
					}
					break;
				default: break;
				}
			
			if(*(BYTE*)(gObj[aIndex].pInventoryMap + h * 8 + w) != 255)
			{
				memcpy(lpObj->pInventoryMap,TempInventoryMap,size);
				return -1;
			}

			blank = gObjInventoryRectCheck(lpObj->m_Index,w,h,iwidth,iheight);

			if(blank >= 254)
			{
				memcpy(lpObj->pInventoryMap,TempInventoryMap,size);
				return -1;
			}
			}

			s_num = sitem->GetNumber();
			titem = sitem;
			BOOL bSendEquip;

				switch(sFlag)
				{
				case 0:
				case 4:
					lpObj->pInventory[target] = lpObj->pInventory[source];

					bSendEquip = FALSE;

					if ((source == 11 || source == 10)
						&& (sitem->m_Type == ITEMGET(13, 169) || sitem->m_Type == ITEMGET(13, 170))
						|| (target == 11 || target == 10)
						&& (titem->m_Type == ITEMGET(13, 169) || titem->m_Type == ITEMGET(13, 170)))
						bSendEquip = TRUE;

					gObjInventoryDeleteItem(aIndex,source);

					if (bSendEquip)
					{
						GSProtocol.GCEquipmentSend(aIndex);
					}

					gObjSetInventoryEquipment(lpObj, target);

					if (target > 12 && g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[target].m_Type))
					{
						CItem * lpItem = &lpObj->pInventory[target];
						g_LuckyItemManager.GDReqLuckyItemInsert(lpItem, lpObj->m_Index);
					}
					break;
				case 2:
					// dump 14067B763..14067B92D: the pentagram jewels go to the inventory list first (a failed switch, the list full, cancels
					// the move), then the core of a core wing (14067B912, a failed switch, only for a non-user, cancels it too); each one
					// resends its list and the item
					if(g_PentagramSystem.IsPentagramItem(&lpObj->pWarehouse[source]) == true)
					{
						if (g_PentagramSystem.SwitchPentagramJewel(aIndex, &lpObj->pWarehouse[source], 0) == false)
						{
							return -1;
						}

						g_PentagramSystem.GCPentagramJewelInfo(aIndex, 0);
						g_PentagramSystem.GCPentagramJewelInfo(aIndex, 1);

						CItem Item;
						memcpy(&Item, &lpObj->pWarehouse[source], sizeof(Item));
						ItemByteConvert(siteminfo, Item);
					}

					if (g_WingCoreSystem.IsCoreWing(&lpObj->pWarehouse[source]) == true)
					{
						if (g_WingCoreSystem.SwitchWingCore(aIndex, &lpObj->pWarehouse[source], WINGCORE_POS_INVENTORY) == false)
						{
							return -1;
						}

						g_WingCoreSystem.GCWingCoreInfo(aIndex);

						CItem Item;
						memcpy(&Item, &lpObj->pWarehouse[source], sizeof(Item));
						ItemByteConvert(siteminfo, Item);
					}

					lpObj->pInventory[target] = lpObj->pWarehouse[source];
					gObjWarehouseDeleteItem(aIndex,source);

					if (target > 12 && g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[target].m_Type))
					{
						CItem * lpItem = &lpObj->pInventory[target];
						g_LuckyItemManager.GDReqLuckyItemInsert(lpItem, lpObj->m_Index);
					}
					break;
					break;
				case 3:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
				case 12:
				case 13:
				case 14:
				case 15:
				case 16:
				case 19:
				case 20:
				case 27:
					lpObj->pInventory[target] = lpObj->pChaosBox[source];
					gObjChaosBoxDeleteItem(aIndex,source);
					break;
				case 22:	// dump: copy, then gObjMuunInventoryDeleteItem (14069A7E0)
					lpObj->pInventory[target] = lpObj->pMuunInventory[source];
					gObjMuunInventoryDeleteItem(aIndex, source);
					break;
				default : break;
				}

				if(IsMoveItemBodySlot(target) == false)	// dump 14067BB43 / 14067BB47
				{
					gObjInventoryItemSet(aIndex,target,1);
				}

				if(IsMoveItemBodySlot(target) == true)	// dump 14067BB5A / 14067BB64
				{
					// dump 14067BB7A..14067BE73: a Blessed Archangel weapon (ItemList Type 8) gives Archangel's Will (740) and the skill option
					// its skill. Without the skill option only 740; with the same skill in both hands (target 0 / 1) only 740, when a hand
					// has the skill change option (CItem+216); otherwise, not for a ride pet (14069F900), 740 and then the skill
					CItem * lpItem = &lpObj->pInventory[target];
					bool bBlessedArchangel = (ItemAttribute[lpItem->m_Type].ItemCategory == ITEMTYPE_BLESSED_ARCHANGEL);
					bool bArchangelWill = false;
					bool bItemSkill = false;

					if (lpItem->m_Option1 == 0)
					{
						bArchangelWill = bBlessedArchangel;
					}
					else if (target <= 1 && lpObj->pInventory[0].m_Special[0] == lpObj->pInventory[1].m_Special[0])
					{
						bArchangelWill = bBlessedArchangel && (lpObj->pInventory[0].m_SkillChange == true || lpObj->pInventory[1].m_SkillChange == true);
					}
					else if (IsRideablePetItem(lpItem->m_Type) == false)
					{
						bArchangelWill = bBlessedArchangel;
						bItemSkill = true;
					}

					if (bArchangelWill == true)
					{
						int s_pos = gObjWeaponMagicAdd(&gObj[aIndex], 740, lpItem->m_Level);

						if (s_pos >= 0)
						{
							GSProtocol.GCMagicListOneSend(aIndex, s_pos, 740, lpItem->m_Level, 0, 0);
						}
					}

					if (bItemSkill == true)
					{
						int s_pos = gObjWeaponMagicAdd(&gObj[aIndex],lpItem->m_Special[0],lpItem->m_Level);

						if(s_pos >= 0)
						{
							GSProtocol.GCMagicListOneSend(aIndex,s_pos,lpItem->m_Special[0],lpItem->m_Level,0,0);
						}
					}
				}
			break;
		case 2:
			BYTE res_1;
				switch(sFlag)
				{
				case 0:
					if(lpObj->pInventory[source].m_Type == ITEMGET(13,20) || lpObj->pInventory[source].m_Type == ITEMGET(13,107))
					{
						if(lpObj->pInventory[source].m_Level == 0 ||
							lpObj->pInventory[source].m_Level == 1)
						{
							return -1;
						}
					}

					if(lpObj->pInventory[source].m_Type == ITEMGET(14,11))
					{
						if(lpObj->pInventory[source].m_Level == 13)
						{
							return -1;
						}
					}

					if(lpObj->pInventory[source].m_Type == ITEMGET(12,26))
					{
						if(lpObj->pInventory[source].m_Level == 1 ||
							lpObj->pInventory[source].m_Level == 2 ||
							lpObj->pInventory[source].m_Level == 3 ||
							lpObj->pInventory[source].m_Level == 4 ||
							lpObj->pInventory[source].m_Level == 5)
						{
							return -1;
						}
					}

					if(lpObj->pInventory[source].m_Type == ITEMGET(13,39))
					{
						return -1;
					}

					if (lpObj->pInventory[source].m_Type == ITEMGET(13, 42)) //Season 2.5 add-on
					{
						return -1;
					}

					if (lpObj->pInventory[source].m_QuestItem && !false ) //Season 2.5 add-on
					{
						return -1;
					}

					if (lpObj->pInventory[source].m_Type == ITEMGET(13, 70)) //Season 4 add-on
					{
						if (lpObj->pInventory[source].m_Durability == 1.0f) //??
						{
							return -1;
						}
					}

					if (lpObj->pInventory[source].IsPeriodItem())
					{
						return -1;
					}

					if (!IsStoreWarehouseItem(lpObj->pInventory[source].m_Type) && (lpObj->pInventory[source].m_Type != ITEMGET(14, 21) || lpObj->pInventory[source].m_Level != 3))
					{
						return -1;
					}

					if (lpObj->pInventory[source].m_Type == ITEMGET(14, 163))
					{
						return -1;
					}

					res_1 = gObjWarehouseInsertItemPos(aIndex,lpObj->pInventory[source],target,-1);
					break;
				case 2:
					res_1 = gObjWarehouseInsertItemPos(aIndex,lpObj->pWarehouse[source],target,source);
					break;
				default : break;
				}

				if(res_1 == 255)
				{
					return -1;
				}

				switch(sFlag)
				{
				case 0:
					// dump 14067C31E..14067C4CE: the pentagram jewels go to the warehouse list first, then the core of a core wing (14067C4B3,
					// as the warehouse -> inventory move). Original defect guarded: a failed jewel or core switch returns with the item already
					// put in the warehouse (14067C21F) and still in the inventory, a copy; the port takes it out of the warehouse again
					if(g_PentagramSystem.IsPentagramItem(&lpObj->pInventory[source]) == true)
					{
						if (g_PentagramSystem.SwitchPentagramJewel(aIndex, &lpObj->pInventory[source], 1) == false)
						{
							gObjWarehouseDeleteItem(aIndex, target);
							return -1;
						}

						g_PentagramSystem.GCPentagramJewelInfo(aIndex, 0);
						g_PentagramSystem.GCPentagramJewelInfo(aIndex, 1);

						CItem Item;
						memcpy(&Item, &lpObj->pInventory[source], sizeof(Item));
						ItemByteConvert(siteminfo, Item);
					}

					if (g_WingCoreSystem.IsCoreWing(&lpObj->pInventory[source]) == true)
					{
						if (g_WingCoreSystem.SwitchWingCore(aIndex, &lpObj->pInventory[source], WINGCORE_POS_WAREHOUSE) == false)
						{
							gObjWarehouseDeleteItem(aIndex, target);
							return -1;
						}

						g_WingCoreSystem.GCWingCoreInfo(aIndex);

						CItem Item;
						memcpy(&Item, &lpObj->pInventory[source], sizeof(Item));
						ItemByteConvert(siteminfo, Item);
					}

					lpObj->pWarehouse[target] = lpObj->pInventory[source];
					gObjInventoryDeleteItem(aIndex,source);
					break;
				case 2:
					lpObj->pWarehouse[target] = lpObj->pWarehouse[source];
					gObjWarehouseDeleteItem(aIndex,source);
					break;
				default : break;
				}

				gObjWarehouseItemSet(aIndex,target,1);

				if(sFlag == 0)
				{
					if(IsMoveItemBodySlot(source) == true)	// dump 14067C6CB / 14067C6D1
					{
						if(source == 10 || source == 11)
						{
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,10))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,40))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,41))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,42))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,68))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,76))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,77))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,166))	// dump 14067C7F6
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,78))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if(lpObj->pWarehouse[target].m_Type == ITEMGET(13,122))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(13, 163))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(13, 164))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(13, 165))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(13, 268))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(12, 465))	// dump 14067C910
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pWarehouse[target].m_Type == ITEMGET(12, 466))	// dump 14067C93A
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
						}

						gObjMakePreviewCharSet(aIndex);
						GSProtocol.GCEquipmentChange(aIndex,source);
					}
				}
			return 2;
		case 3:
		case 5:
		case 6:
		case 7:
		case 8:
		case 9:
		case 10:
		case 11:
		case 12:
		case 13:
		case 14:
		case 15:
		case 16:
		case 19:
		case 20:
		case 27:
			BYTE res_2;
				switch(sFlag)
				{
				case 0:
					res_2 = gObjChaosBoxInsertItemPos(aIndex,lpObj->pInventory[source],target,-1);
					break;
				case 3:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
				case 12:
				case 13:
				case 14:
				case 15:
				case 16:
				case 19:
				case 20:
				case 27:
					res_2 = gObjChaosBoxInsertItemPos(aIndex,lpObj->pChaosBox[source],target,source);
					break;
				default : break;
				}

				if(res_2 == 255)
				{
					return -1;
				}

				switch(sFlag)
				{
				case 0:
					lpObj->pChaosBox[target] = lpObj->pInventory[source];
					gObjInventoryDeleteItem(aIndex,source);
					break;
				case 3:
				case 5:
				case 6:
				case 7:
				case 8:
				case 9:
				case 10:
				case 11:
				case 12:
				case 13:
				case 14:
				case 15:
				case 16:
				case 19:
				case 20:
				case 27:
					lpObj->pChaosBox[target] = lpObj->pChaosBox[source];
					gObjChaosBoxDeleteItem(aIndex,source);
					break;
				default : break;
				}

				gObjChaosItemSet(aIndex,target,1);
				GSProtocol.GCChaosMachinePriceSend(aIndex);
				if(sFlag == 0)
				{
					if(IsMoveItemBodySlot(source) == true)	// dump 14067CC82 / 14067CC88
					{
						if(source == 10 || source == 11)
						{
							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,10))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,39))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,40))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,41))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,42))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,68))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,76))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,77))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,166))	// dump 14067CDDB
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,78))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}

							if(lpObj->pChaosBox[target].m_Type == ITEMGET(13,122))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(13, 163))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(13, 164))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(13, 165))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(13, 268))
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(12, 465))	// dump 14067CEF5
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
							if (lpObj->pChaosBox[target].m_Type == ITEMGET(12, 466))	// dump 14067CF1F
							{
								gObjUseSkill.SkillChangeUse(aIndex);
							}
						}

						gObjMakePreviewCharSet(aIndex);
						GSProtocol.GCEquipmentChange(aIndex,source);
					}
				}
			return tFlag;

		default: break;
		}

		if(sFlag == 0 && IsMoveItemBodySlot(source) == true)	// dump 14067D050 / 14067D056
		{
			if(lpObj->pInventory[source].IsItem() == 1)
			{
				if(lpObj->pInventory[source].m_Type == ITEMGET(13,10))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,39))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,40))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,41))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,42))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,68))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,76))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,77))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,166))	// dump 14067D393
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,78))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}

				if(lpObj->pInventory[source].m_Type == ITEMGET(13,122))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d",gObj[aIndex].Name,lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(13, 163))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(13, 164))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(13, 165))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(13, 268))
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(12, 465))	// dump 14067D674
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
				if (lpObj->pInventory[source].m_Type == ITEMGET(12, 466))	// dump 14067D6DF
				{
					gObjUseSkill.SkillChangeUse(aIndex);
					g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[source].m_Level);
				}
			}
			else
			{
				if(source == 10 || source == 11)
				{
					if(lpObj->pInventory[target].m_Type == ITEMGET(13,10))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,39))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,40))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,41))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,42))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,68))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,76))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,77))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,166))	// dump 14067D875
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,78))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}

					if(lpObj->pInventory[target].m_Type == ITEMGET(13,122))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(13, 163))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(13, 164))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(13, 165))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(13, 268))
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(12, 465))	// dump 14067D98F
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
					if (lpObj->pInventory[target].m_Type == ITEMGET(12, 466))	// dump 14067D9B9
					{
						gObjUseSkill.SkillChangeUse(aIndex);
					}
				}
			}

			gObjMakePreviewCharSet(aIndex);
			GSProtocol.GCEquipmentChange(aIndex,source);
		}

		if (tFlag == 0 && IsMoveItemBodySlot(target) == true)	// dump 14067DA1E / 14067DA24
		{
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 10))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 39))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 40))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 41))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 42))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 68))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13,76))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13,77))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13,166))	// dump 14067DB8B
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13,78))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 122))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 163))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 164))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 165))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 268))
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(12, 465))	// dump 14067DC9B
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(12, 466))	// dump 14067DCBF
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			g_Log.Add("Using transformation ring: %s : %d", gObj[aIndex].Name, lpObj->pInventory[target].m_Level);
			gObjMakePreviewCharSet(aIndex);
			GSProtocol.GCEquipmentChange(aIndex, target);
		}
	}
	__finally
	{
	}
	return false;
}




BYTE gObjTradeRectCheck(int aIndex, int sx, int sy, int width, int height )
{
	int x;
	int y;
	int blank = 0;
	int xx;
	int yy;

	if ( ( sx + width) > 8 )
	{
		return -1;
	}

	if ( (sy + height) > 4 )
	{
		return -1;
	}

	for ( y=0;y<height;y++)
	{
		yy = sy + y;
		
		for ( x=0;x<width;x++)
		{
			xx = sx + x;

			if ( ::ExtentCheck(xx, yy, 8, 4) == TRUE )
			{
				if ( *(BYTE*)(gObj[aIndex].TradeMap + yy * 8 + xx) != (BYTE)-1)
				{
					blank++;
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d", __FILE__ ,__LINE__);
				return -1;
			}
		}
	}

	if ( blank == 0 )
	{
		return (sy * 8 + sx);
	}

	return -1;
}




BOOL gObjTradeItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = (itempos)%8;
	int itemposy = (itempos)/8;

	int xx,yy;

	for(int y = 0; y < yl; y ++)
	{
		yy = itemposy + y;

		for(int x = 0; x < xl; x++)
		{
			xx = itemposx + x;

			if(ExtentCheck(xx,yy,8,4)==1)
			{
				*(BYTE*)(gObj[aIndex].TradeMap + yy*8+xx) = set_byte;
			}
			else
			{
				g_Log.Add("error : %s %d",__FILE__,__LINE__);
				return false;
			}
		}
	}
	return true;
}




// S22 IGC.GameServer_R_dump.exe sub_14067E250
BYTE gObjTradeInventoryMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	int iwidth, iheight;
	UINT64 s_num;
	if(source > TRADE_BOX_SIZE)
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return -1;
	}

	if(target > MAIN_INVENTORY_SIZE && IsMoveItemBodySlot(target) == false)	// dump 14067E29C..14067E2AB: 0..204 and 236..238
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return -1;
	}

	if(lpObj->TargetNumber < 0)
	{
		return -1;
	}

	if(lpObj->Trade[source].IsItem() == 0)
	{
		return -1;
	}

	if(lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 1)
	{
		return -1;
	}

	if (IsEventItem(lpObj->Trade[source]) == TRUE)
	{
		return -1;
	}

	if(gObjInventoryInsertItemPos(lpObj->m_Index,lpObj->Trade[source],target,1) == 255)
	{
		return -1;
	}

	s_num = 0;
	s_num = lpObj->Trade[source].m_Number;

	lpObj->Trade[source].GetSize((int &)iwidth,(int &)iheight);

	gObjTradeItemBoxSet(lpObj->m_Index,source,iwidth,iheight,255);
	lpObj->Trade[source].Clear();

	GSProtocol.GCTradeOtherDel(lpObj->TargetNumber,source);
	if(gObj[lpObj->TargetNumber].m_PlayerData->ISBOT == true && g_BotSystem.GetBotType(lpObj->TargetNumber) == BOT_TRADE)
	{
		g_BotSystem.CheckAlchemist(lpObj->m_Index, lpObj->TargetNumber);	// dump 14067E4C5: the bot object index
	}

	// dump 14067E4D0: the serial search right after the bot check (no serial 0 list check in S22)
	if(gObjInventorySearchSerialNumber(lpObj,s_num) == 0)
	{
		return -1;
	}

	if(IsMoveItemBodySlot(target) == true)	// dump 14067E4E5 / 14067E4EB: the earrings 237 / 238 too
	{
		if(lpObj->pInventory[target].IsItem() == 1)
		{
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,10))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,39))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,40))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,41))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,42))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,68))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,76))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,77))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,166))	// dump 14067E764
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,78))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if(lpObj->pInventory[target].m_Type == ITEMGET(13,122))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d",lpObj->Name,lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 163))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 164))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 165))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(13, 268))
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(12, 465))	// dump 14067E96A
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
			if (lpObj->pInventory[target].m_Type == ITEMGET(12, 466))	// dump 14067E9B4
			{
				gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				g_Log.Add("Using transformation ring: %s : %d", lpObj->Name, lpObj->pInventory[target].m_Level);
			}
		}

		gObjMakePreviewCharSet(lpObj->m_Index);
		GSProtocol.GCEquipmentChange(lpObj->m_Index,target);
	}

	return false;
}




BYTE gObjInventoryTradeMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	int h,w,iwidth,iheight,blank;
	UINT64 s_num;

	if(source > MAIN_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return -1;
	}

	if(lpObj->pInventory[source].IsItem() == 0)
	{
		return -1;
	}

	if(lpObj->TargetNumber < 0)
	{
		return -1;
	}

	if(lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 1)
	{
		return -1;
	}

	if(gObj[lpObj->TargetNumber].m_PlayerData->bt_BotType == 1)
	{
		//check for item

	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,20))
	{
		if(lpObj->pInventory[source].m_Level == 0 ||
			lpObj->pInventory[source].m_Level == 1)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,20))
	{
		if(lpObj->pInventory[source].m_Level == 2)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,107))
	{
		if(lpObj->pInventory[source].m_Level == 0 ||
			lpObj->pInventory[source].m_Level == 1)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,107))
	{
		if(lpObj->pInventory[source].m_Level == 2)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].IsPeriodItem() == TRUE)
	{
		return -1;
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(14,11))
	{
		if(lpObj->pInventory[source].m_Level == 13)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(12,26))
	{
		if(lpObj->pInventory[source].m_Level == 1 ||
			lpObj->pInventory[source].m_Level == 2 ||
			lpObj->pInventory[source].m_Level == 3 ||
			lpObj->pInventory[source].m_Level == 4 ||
			lpObj->pInventory[source].m_Level == 5)
		{
			return -1;
		}
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,38))
	{
		return -1;
	}

	if(lpObj->pInventory[source].m_Type == ITEMGET(13,39))
	{
		return -1;
	}

	// dump 14067EBEC..14067EC43: an activated ride pet (m_JewelOfHarmonyOption 1) or activatable item (durability 254) is not traded
	if ((IsRideablePetItem(lpObj->pInventory[source].m_Type) == true && lpObj->pInventory[source].m_JewelOfHarmonyOption == 1) ||
		(IsActivatableItem(lpObj->pInventory[source].m_Type) == true && lpObj->pInventory[source].m_Durability == 254.0f))
	{
		GSProtocol.GCServerMsgStringSend("You cannot move used item.", lpObj->m_Index, 1);
		return -1;
	}

	if (!IsTransactionItem(lpObj->pInventory[source].m_Type))
	{
		if (!(lpObj->pInventory[source].m_Type == ITEMGET(14, 21) && lpObj->pInventory[source].m_Level == 3))
		{
			return -1;
		}
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[source], g_ItemRestriction.m_bAllowTrade) == true)	// dump 14067EA40
	{
		return -1;
	}

	lpObj->pInventory[source].GetSize((int &)iwidth,(int &)iheight);
	s_num = lpObj->pInventory[source].GetNumber();

	// dump 14067ECDF: the serial search right after the size and serial (no serial 0 list check in S22)
	if(gObjInventorySearchSerialNumber(lpObj,s_num) == 0)
	{
		return -1;
	}

	w = target % 8;
	h = target >> 3;

	if(ExtentCheck(w,h,8,4) == 0)
	{
		return -1;
	}

	if(*(BYTE*)(lpObj->TradeMap + h * 8 + w) == 255)
	{
		BYTE itembuf[13];
		blank = gObjTradeRectCheck(lpObj->m_Index,w,h,iwidth,iheight);

		if(blank == 255)
		{
			return -1;
		}

		lpObj->Trade[blank] = lpObj->pInventory[source];
		gObjInventoryDeleteItem(lpObj->m_Index,source);
		gObjTradeItemBoxSet(lpObj->m_Index,blank,iwidth,iheight,lpObj->Trade[blank].m_Type);
		ItemByteConvert(itembuf,lpObj->Trade[blank]);
		GSProtocol.GCTradeOtherAdd(lpObj->TargetNumber,blank,itembuf);
		g_HarmonyOptionRenewal.GCSendTradeItemOption(lpObj->TargetNumber, lpObj->m_Index, blank);	// dump 1403451D0
		if(gObj[lpObj->TargetNumber].m_PlayerData->ISBOT == true && g_BotSystem.GetBotType(lpObj->TargetNumber) == BOT_TRADE)
		{
			g_BotSystem.CheckAlchemist(lpObj->m_Index, lpObj->TargetNumber);	// dump 14067E4C5: the bot object index
		}
		/*if(lpObj->m_PlayerData->ISBOT == TRUE && g_BotSystem.GetBotType(lpObj->m_Index) == BOT_TRADE)
		{
			g_BotSystem.CheckAlchemist(gObj[aIndex].TargetNumber,aIndex);
		}*/
		g_PentagramSystem.GCTransPentagramJewelViewInfo(lpObj->m_Index, &lpObj->Trade[blank]);

		if(source < INVETORY_WEAR_SIZE)	// dump 14067EF76: the wear slots only (the source is 0..204)
		{
			if(source == 10 || source == 11)
			{
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,10))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,39))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,40))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,41))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,42))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,68))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,76))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,77))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,166))	// dump 14067F0E9
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,78))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if(lpObj->Trade[blank].m_Type == ITEMGET(13,122))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if (lpObj->Trade[blank].m_Type == ITEMGET(13, 163))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if (lpObj->Trade[blank].m_Type == ITEMGET(13, 164))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if (lpObj->Trade[blank].m_Type == ITEMGET(13, 165))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
				if (lpObj->Trade[blank].m_Type == ITEMGET(13, 268))
				{
					gObjUseSkill.SkillChangeUse(lpObj->m_Index);
				}
			}
			gObjMakePreviewCharSet(lpObj->m_Index);
			GSProtocol.GCEquipmentChange(lpObj->m_Index,source);
		}
		return true;
	}
	return -1;
}




BYTE gObjTradeTradeMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	int h,w;
	int iwidth,iheight;
	BYTE TempTradeMap[TRADE_BOX_MAP_SIZE];
	int blank;

	if(source > TRADE_BOX_SIZE)
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return -1;
	}
	if(source == target)
	{
		g_Log.Add("error : %s %d",__FILE__,__LINE__);
		return -1;
	}
	if(lpObj->Trade[source].IsItem() == 0)
	{
		return -1;
	}
	if(lpObj->Trade[target].IsItem() == 1)
	{
		return -1;
	}
	if(lpObj->TargetNumber < 0)
	{
		return -1;
	}
	if(lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 1)
	{
		return -1;
	}

	lpObj->Trade[source].GetSize((int &)iwidth,(int &)iheight);
	memcpy(TempTradeMap,lpObj->TradeMap,TRADE_BOX_MAP_SIZE);
	gObjTradeItemBoxSet(lpObj->m_Index,source,iwidth,iheight,255);

	w = target % 8;
	h = target / 8;

	if(ExtentCheck(w,h,8,4) == 0)
	{
		memcpy(lpObj->TradeMap,TempTradeMap,TRADE_BOX_MAP_SIZE);
		return -1;
	}

	if(*(BYTE*)(lpObj->TradeMap + h * 8 + w) == 255)
	{
		BYTE itembuf[13];
		blank = gObjTradeRectCheck(lpObj->m_Index,w,h,iwidth,iheight);

		if(blank == 255)
		{
			memcpy(lpObj->TradeMap,TempTradeMap,TRADE_BOX_MAP_SIZE);
			return -1;
		}

		lpObj->Trade[blank] = lpObj->Trade[source];
		lpObj->Trade[source].Clear();
		GSProtocol.GCTradeOtherDel(lpObj->TargetNumber,source);
		gObjTradeItemBoxSet(lpObj->m_Index,blank,iwidth,iheight,lpObj->Trade[blank].m_Type);
		ItemByteConvert(itembuf,lpObj->Trade[blank]);
		GSProtocol.GCTradeOtherAdd(lpObj->TargetNumber,blank,itembuf);
		g_HarmonyOptionRenewal.GCSendTradeItemOption(lpObj->TargetNumber, lpObj->m_Index, blank);	// dump 1403451D0
		g_PentagramSystem.GCTransPentagramJewelViewInfo(lpObj->m_Index, &lpObj->Trade[blank]);
		return true;
	}

	memcpy(lpObj->TradeMap,TempTradeMap,TRADE_BOX_MAP_SIZE);
	return -1;
}




void gObjTradeCancel(int aIndex)
{
	if(ObjectMaxRange(aIndex) == 0)
	{
		g_Log.Add("error : index error %s %d", __FILE__, __LINE__);
		return;
	}
	if(gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected != PLAYER_PLAYING)
	{
		g_Log.Add("Return, because trade canceled while game is not working [%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}
	// dump 14067F681 / 14067F695: not in a trade, the log and the inventory committed (14067F6C0, the trade copy is not kept)
	if(gObj[aIndex].m_IfState.use != 1)
	{
		g_Log.Add("Return, because trade canceled while it is not [in-trade1] [%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		gObjInventoryCommit(aIndex);
		return;
	}
	if(gObj[aIndex].m_IfState.type != 1)
	{
		g_Log.Add("Return, because trade canceled while it is not [in-trade2] [%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		gObjInventoryCommit(aIndex);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	gObjInventoryRollback(aIndex);
	g_MixSystem.ChaosBoxInit(lpObj);
	Check_SameSerialItemTrade(aIndex, lpObj->TargetNumber);	// S22 dump gObjTradeCancel 14067F704
	gObj[aIndex].TargetNumber = -1;
	gObjSetIfState(aIndex, 0, 0, 0, "gObjTradeCancel");	// dump 14067F72C: use, state and type cleared (the 9.5 port kept the type)
	gObjCharTradeClear(&gObj[aIndex]);
	GSProtocol.GCMoneySend(aIndex,gObj[aIndex].m_PlayerData->Money);
	GCItemListSend(aIndex);
	GSProtocol.GCEventInventoryItemListSend(aIndex);
	GSProtocol.GCEquipmentSend(aIndex);
	g_PeriodItemEx.OnRequestPeriodItemList(&gObj[aIndex]);
	g_MonsterSoul.GCSendInventoryList(lpObj);	// dump 14067F796: the monster soul inventory restored too
	GSProtocol.GCMagicListMultiSend(&gObj[aIndex],0);
	gObjUseSkill.SkillChangeUse(aIndex);

	if(gObj[aIndex].m_PlayerData->GuildNumber > 0)
	{
		GSProtocol.GCGuildViewportNowPaint(aIndex,gObj[aIndex].m_PlayerData->GuildName,0,0);
		gObjNotifyUpdateUnionV1(&gObj[aIndex]);
		gObjNotifyUpdateUnionV2(&gObj[aIndex]);
	}
	g_Log.Add("Cancel trade: [%s][%s]", gObj[aIndex].AccountID,gObj[aIndex].Name);
}




void gObjTempInventoryItemBoxSet(BYTE * TempMap, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = (itempos - INVETORY_WEAR_SIZE) % 8;
	int itemposy = (itempos - INVETORY_WEAR_SIZE) / 8;

	for(int y = 0 ; y < yl ; y++)
	{
		for(int x = 0; x < xl; x++)
		{
			*(BYTE*)(TempMap + (itemposy +y) * 8 + (itemposx + x)) = set_byte;
		}
	}
}




BYTE gObjTempInventoryRectCheck(int aIndex, BYTE * TempMap, int sx, int sy, int width, int height)
{
	int x, y, blank = 0;

	if (sx + width > 8)
	{
		return -1;
	}
	if (sy + height > MAX_INVENTORY_H)	//24
	{
		return -2;
	}
	// ----
	bool bResult = CheckOutOfInventory(aIndex, sy, height);
	// ----
	if (!bResult)
	{
		if (bResult == -1)
		{
			return -2;
		}
		// ----
		return -1;
	}
	// ----
	for (y = 0; y < height; y++)
	{
		for (x = 0; x < width; x++)
		{
			if (InventoryExtentCheck(sx + x, sy + y, 8, MAX_INVENTORY_H) && *(BYTE*)(TempMap + (sy + y) * 8 + (sx + x)) != 255)
			{
				blank += 1;
				return -1;
			}
		}
	}
	if (blank == 0)
	{
		return sx + sy * 8 + INVETORY_WEAR_SIZE;
	}
	return -1;
}




BYTE gObjTempInventoryInsertItem(LPOBJ lpObj, CItem item, BYTE * TempMap)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (item.GetSize(iwidth, iheight) == 0)
	{
		g_Log.Add("Item does not exist [%s][%d] %d", __FILE__, __LINE__, item.m_Type);
		return -1;
	}

	for (h = 0; h < 4 * lpObj->m_PlayerData->m_InventoryExpansion + 8; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(TempMap + h * 8 + w) == 255)
			{
				blank = gObjTempInventoryRectCheck(lpObj->m_Index, TempMap, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}
				if (blank != 255)
				{
					gObjTempInventoryItemBoxSet(TempMap, blank, iwidth, iheight, item.m_Type);
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;
}




BOOL TradeItemInventoryPutTest(int aIndex)
{
	BYTE TempInventoryMap[INVENTORY_MAP_SIZE];
	BYTE TempEventInventoryMap[EVENT_INVENTORY_MAP_SIZE];

	int number,result = 1;
	number = gObj[aIndex].TargetNumber;

	if(gObjIsConnected(number) == 0)
	{
		return false;
	}

	memcpy(TempInventoryMap, gObj[aIndex].pInventoryMap, INVENTORY_MAP_SIZE);
	memcpy(TempEventInventoryMap, gObj[aIndex].pEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);

	for(int n = 0; n < TRADE_BOX_SIZE; n++)
	{
		if(gObj[number].Trade[n].IsItem() == 1)
		{
			if (IsEventItem(gObj[number].Trade[n].m_Type))
			{
				if (gObjTempEventInventoryInsertItem(&gObj[aIndex], gObj[number].Trade[n], TempEventInventoryMap) == 255)
				{
					return false;
				}
			}

			else
			{
				if (gObjTempInventoryInsertItem(&gObj[aIndex], gObj[number].Trade[n], TempInventoryMap) == 255)
				{
					return false;
				}
			}

			result = 1;
		}
	}

	if(result == 1)
	{
		return true;
	}

	return false;
}




BOOL TradeitemInventoryPut(int aIndex)
{
	int number;
	BYTE insert;
	char szItemName[50] = "Item";
	BYTE ExOption[MAX_EXOPTION_SIZE];

	number = gObj[aIndex].TargetNumber;

	if(gObjIsConnected(number) == 0)
	{
		return false;
	}

	for(int n = 0; n < TRADE_BOX_SIZE; n++)
	{
		if(gObj[number].Trade[n].IsItem() == 1)
		{
			if (g_PentagramSystem.IsPentagramItem(&gObj[number].Trade[n]) == true)
			{
				gObj[number].Trade[n].m_Durability -= 1.0;
			}

			if (IsEventItem(gObj[number].Trade[n].m_Type))
			{
				insert = gObjEventInventoryInsertItem(aIndex, gObj[number].Trade[n]);
			}

			else
			{
				insert = gObjInventoryInsertItem(aIndex, gObj[number].Trade[n]);
			}

			if(insert != 255)
			{
				if (g_PentagramSystem.IsPentagramItem(&gObj[number].Trade[n]) == true)
				{
					int nJewelCount = 0;
					gTransPentagramJewelInfo(aIndex, insert, number, gObj[number].Trade[n], &nJewelCount);
					g_Log.Add("[Trade Item] [%s][%s] Result Trade Count - %d --> %d, JewelCount = %d",
						gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[number].Trade[n].m_Durability + 1.0, gObj[number].Trade[n].m_Durability, nJewelCount);
				}

				if (g_WingCoreSystem.IsCoreWing(&gObj[number].Trade[n]) == true)	// dump TradeitemInventoryPut 140680131
				{
					gTransWingCoreInfo(aIndex, insert, number, &gObj[number].Trade[n]);
				}

				strcpy(szItemName,gObj[number].Trade[n].GetName());
				ItemIsBufExOption(ExOption,&gObj[number].Trade[n]);

				g_Log.Add("[%s][%s][%s] (%d,%d,%d) Trade Item  Opposite :[%s][%s][%s] (%d,%d,%d) (Item:%s/Serial:%I64d [%d][%d][%d][%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] E:[%d]",
					gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,gObj[number].MapNumber,gObj[number].X,gObj[number].Y,
					gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[aIndex].MapNumber,gObj[aIndex].X,gObj[aIndex].Y,
					szItemName,gObj[number].Trade[n].m_Number,gObj[number].Trade[n].m_Level,gObj[number].Trade[n].m_Option1,gObj[number].Trade[n].m_Option2,gObj[number].Trade[n].m_Option3,
					ExOption[0],ExOption[1],ExOption[2],ExOption[3],ExOption[4],ExOption[5],ExOption[6],gObj[number].Trade[n].m_SetOption,gObj[number].Trade[n].m_BonusSocketOption);

				TradeLog->Output("[%s][%s][%s] (%d,%d,%d) Trade Item  Opposite :[%s][%s][%s] (%d,%d,%d) (Item:%s/Serial:%I64d [%d][%d][%d][%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] E:[%d]",
					gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,gObj[number].MapNumber,gObj[number].X,gObj[number].Y,
					gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[aIndex].MapNumber,gObj[aIndex].X,gObj[aIndex].Y,
					szItemName,gObj[number].Trade[n].m_Number,gObj[number].Trade[n].m_Level,gObj[number].Trade[n].m_Option1,gObj[number].Trade[n].m_Option2,gObj[number].Trade[n].m_Option3,
					ExOption[0],ExOption[1],ExOption[2],ExOption[3],ExOption[4],ExOption[5],ExOption[6],gObj[number].Trade[n].m_SetOption,gObj[number].Trade[n].m_BonusSocketOption);

			}
			else
			{
				g_Log.Add("[%s][%s][%s] (%d,%d,%d) Trade Item  Opposite :[%s][%s][%s] (%d,%d,%d) (Item:%s/Serial:%I64d [%d][%d][%d][%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] E:[%d]",
					gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,gObj[number].MapNumber,gObj[number].X,gObj[number].Y,
					gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[aIndex].MapNumber,gObj[aIndex].X,gObj[aIndex].Y,
					szItemName,gObj[number].Trade[n].m_Number,gObj[number].Trade[n].m_Level,gObj[number].Trade[n].m_Option1,gObj[number].Trade[n].m_Option2,gObj[number].Trade[n].m_Option3,
					ExOption[0],ExOption[1],ExOption[2],ExOption[3],ExOption[4],ExOption[5],ExOption[6],gObj[number].Trade[n].m_SetOption,gObj[number].Trade[n].m_BonusSocketOption);
				g_Log.Add("error : Trade FAIL %s %d", __FILE__, __LINE__);

				TradeLog->Output("[%s][%s][%s] (%d,%d,%d) Trade Item  Opposite :[%s][%s][%s] (%d,%d,%d) (Item:%s/Serial:%I64d [%d][%d][%d][%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] E:[%d]",
					gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,gObj[number].MapNumber,gObj[number].X,gObj[number].Y,
					gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[aIndex].MapNumber,gObj[aIndex].X,gObj[aIndex].Y,
					szItemName,gObj[number].Trade[n].m_Number,gObj[number].Trade[n].m_Level,gObj[number].Trade[n].m_Option1,gObj[number].Trade[n].m_Option2,gObj[number].Trade[n].m_Option3,
					ExOption[0],ExOption[1],ExOption[2],ExOption[3],ExOption[4],ExOption[5],ExOption[6],gObj[number].Trade[n].m_SetOption,gObj[number].Trade[n].m_BonusSocketOption);
				TradeLog->Output("error : Trade FAIL %s %d", __FILE__, __LINE__);
				return false;
			}
		}
	}
	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_140680AF0: Common CanTradeFullExcItem 0, an item of the trade box with as many excellent
// options as its kind can get (GetWingExcOptionMaxCount 1404DFEF0 for the wings, GetExcOptionMaxCount 1404DFE40 for the rest;
// kinds without options do not count). The old test m_NewOption == 63 missed the S22 options kept in the socket bytes
bool gObjTradeFullExcItemCheck(int aIndex)
{
	if (g_ConfigRead.data.common.TradeExcItemLimit == true)
	{
		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];

	for (int i = 0; i < TRADE_BOX_SIZE; i++)
	{
		CItem * lpItem = &lpObj->Trade[i];

		if (lpItem->IsItem() == FALSE)
		{
			continue;
		}

		if (gObjItemFullExcOptionCheck(lpItem) == true)
		{
			return true;
		}
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_140680AF0 / sub_1405DF070 (1405DF9AB..1405DFB5B): the excellent options of the item reach the
// maximum of its kind (GetWingExcOptionMaxCount 1404DFEF0 for the wings, GetExcOptionMaxCount 1404DFE40 for the rest; a kind
// without options, maximum 0, never counts)
bool gObjItemFullExcOptionCheck(CItem * lpItem)
{
	int iCount = GetItemExcellentOptionCount(lpItem);
	int iMaxCount = (ItemAttribute[lpItem->m_Type].ItemKindA == ITEM_KIND_A_WING) ? g_ItemOptionTypeMng.GetWingExcOptionMaxCount(lpItem->m_Type) : g_ItemOptionTypeMng.GetExcOptionMaxCount(lpItem->m_Type);

	return iMaxCount != 0 && iCount >= iMaxCount;
}

// dump 140680BE0 / 140680C80 / 140680D40 (trade), CGSellRequestRecv, 14046CA00 (personal store): earrings (ItemKindB 77) and
// 4th / 5th wings with more options than CanSellTradeMaxOpt* while the flag of the mode (0 trade, 1 personal store, 2 sell to
// shop) is 0. Returns the text of the shop sell answer (868 / 869 / 870), 0 = allowed.
int gObjItemOptionLimitCheck(CItem * lpItem, int iMode)
{
	if (lpItem->IsItem() == FALSE)
	{
		return 0;
	}

	int iKindB = ItemAttribute[lpItem->m_Type].ItemKindB;
	int iKind = 0;
	int iCount = 0;

	if (iKindB == 77)
	{
		iKind = 0;
		iCount = g_EarringAttribute.GetOptionCount(lpItem->m_SocketOption);
	}
	else if (iKindB == WING_GRADED_KINDB_4TH || iKindB == WING_GRADED_KINDB_5TH)
	{
		iKind = (iKindB == WING_GRADED_KINDB_4TH) ? 1 : 2;
		iCount = g_WingGradedOption.GetOptionCount(lpItem->m_SocketOption, lpItem->m_ExtOption, iKindB);
	}
	else
	{
		return 0;
	}

	if (g_ConfigRead.data.common.FullOptionItemAllow[iKind][iMode] == true || iCount <= g_ConfigRead.data.common.FullOptionItemMaxOpt[iKind])
	{
		return 0;
	}

	return 868 + iKind;
}

bool gObjTradeOptionLimitCheck(int aIndex)
{
	for (int i = 0; i < TRADE_BOX_SIZE; i++)
	{
		if (gObjItemOptionLimitCheck(&gObj[aIndex].Trade[i], 0) != 0)
		{
			return true;
		}
	}

	return false;
}

// dump 140680E00: Common.ini SocketOptionLimitTrade, a socket item with at least that many sockets in the trade box
bool gObjTradeSocketLimitCheck(int aIndex)
{
	int iLimit = g_ConfigRead.data.common.SocketOptionLimit[1];

	if (iLimit == 0)
	{
		return false;
	}

	for (int i = 0; i < TRADE_BOX_SIZE; i++)
	{
		CItem * lpItem = &gObj[aIndex].Trade[i];

		if (lpItem->IsItem() == TRUE && g_SocketOptionSystem.IsSocketItem(lpItem) == true && GetItemSocketSlotCount(lpItem) >= iLimit)
		{
			return true;
		}
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_140680EA0: false while the block flag (14135D209) is set, true for a trade item with serial -1
bool gObjTradeItemSerialFFFFFFFFCheck(int aIndex)
{
	if(g_ConfigRead.data.common.BlockTradeFFFFFFFFItems == true)
		return false;

	for(int i=0;i<TRADE_BOX_SIZE;i++)
	{
		if(gObj[aIndex].Trade[i].IsItem())
		{
			if (gObj[aIndex].Trade[i].m_Number == (UINT64)-1)
				return true;
		}
	}

	return false;
}



void gObjTradeOkButton(int aIndex)
{
	BYTE result = 1;
	int number = gObj[aIndex].TargetNumber;

	if(number < 0)
	{
		return;
	}

	if(gObjIsConnected(number) == 0)
	{
		return;
	}

	if(gObj[number].TargetNumber != aIndex)
	{
		g_Log.Add("error: The opposite to trade is not me [%s][%s] Target:[%d] [%d]" ,gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[number].TargetNumber,gObj[number].TargetNumber);
		return;
	}

	if(gObj[aIndex].TradeOk != 1 || gObj[number].TradeOk != 1)
	{
		return;
	}

	if(TradeItemInventoryPutTest(aIndex) == 1)
	{
		if(TradeItemInventoryPutTest(number) == 1)
		{
			result = 1;
		}
		else
		{
			result = 2;
		}
	}
	else
	{
		result = 2;
	}

	if(gObjCheckMaxZen(aIndex,gObj[number].TradeMoney) == 0)
	{
		result = 5;
	}

	if(gObjCheckMaxZen(number,gObj[aIndex].TradeMoney) == 0)
	{
		result = 5;
	}

	if(g_kJewelOfHarmonySystem.IsEnableToTrade(&gObj[number]) == 0 || g_kJewelOfHarmonySystem.IsEnableToTrade(&gObj[aIndex]) == 0)
	{
		result = 4;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex,result);
		GSProtocol.CGTradeResult(number,result);
		return;
	}

	if (g_PentagramSystem.IsEnableToTradePentagramItem(&gObj[number]) == 0 || g_PentagramSystem.IsEnableToTradePentagramItem(&gObj[aIndex]) == 0)
	{
		result = 6;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex, result);
		GSProtocol.CGTradeResult(number, result);
		return;
	}

	if (g_PentagramSystem.IsEnableTransPentagramJewelInfo(aIndex, number) == false ||
		g_WingCoreSystem.IsEnableTransWingCoreInfo(aIndex, number) == false)	// dump gObjTradeOkButton 140681094
	{
		result = 7;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex, result);
		GSProtocol.CGTradeResult(number, result);
		return;
	}

	if(gObjTradeFullExcItemCheck(number) == true || gObjTradeFullExcItemCheck(aIndex) == true ||
		gObjTradeOptionLimitCheck(number) == true || gObjTradeOptionLimitCheck(aIndex) == true)
	{
		result = 4;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex,result);
		GSProtocol.CGTradeResult(number,result);
		return;
	}

	if(gObjTradeSocketLimitCheck(number) == true || gObjTradeSocketLimitCheck(aIndex) == true ||	// dump gObjTradeOkButton 140681119
		gObjTradeItemSerialFFFFFFFFCheck(number) == true || gObjTradeItemSerialFFFFFFFFCheck(aIndex) == true)
	{
		result = 4;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex,result);
		GSProtocol.CGTradeResult(number,result);
		return;
	}

	if(result == 1)
	{
		TradeitemInventoryPut(aIndex);
		TradeitemInventoryPut(number);
		gObjInventoryCommit(aIndex);
		gObjInventoryCommit(number);
		gObjMakePreviewCharSet(aIndex);
		gObjMakePreviewCharSet(number);

		gObj[aIndex].m_PlayerData->Money -= gObj[aIndex].TradeMoney;
		if(gObj[aIndex].m_PlayerData->Money < 0)
		{
			gObj[aIndex].m_PlayerData->Money = 0;
		}
		gObj[number].m_PlayerData->Money -= gObj[number].TradeMoney;
		if(gObj[number].m_PlayerData->Money < 0)
		{
			gObj[number].m_PlayerData->Money = 0;
		}

		gObj[aIndex].m_PlayerData->Money += gObj[number].TradeMoney;
		gObj[number].m_PlayerData->Money += gObj[aIndex].TradeMoney;

		g_Log.Add("[%s][%s],[%s][%s] Money Trade (%d) (%d)", gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[number].AccountID,gObj[number].Name,gObj[aIndex].TradeMoney,gObj[number].TradeMoney);
		GJSetCharacterInfo(&gObj[aIndex],aIndex,0);
		GJSetCharacterInfo(&gObj[number],number,0);
	}
	else
	{
		result = 2;
		gObjTradeCancel(aIndex);
		gObjTradeCancel(number);
		GSProtocol.CGTradeResult(aIndex,result);
		GSProtocol.CGTradeResult(number,result);
		return;
	}

	gObj[aIndex].TargetNumber = -1;
	gObjSetIfState(aIndex, 0, 0, 0, "gObjTradeOkButton");	// dump 1406812B2 / 1406812D9: use, state and type cleared (the 9.5 port only use)
	gObj[number].TargetNumber = -1;
	gObjSetIfState(number, 0, 0, 0, "gObjTradeOkButton");
	gObj[aIndex].TradeOk = 0;
	gObj[number].TradeOk = 0;
	gObj[aIndex].TradeMoney = 0;
	gObj[number].TradeMoney = 0;

	GSProtocol.GCMoneySend(aIndex,gObj[aIndex].m_PlayerData->Money);
	GSProtocol.GCMoneySend(number,gObj[number].m_PlayerData->Money);
	GSProtocol.CGTradeResult(aIndex,result);
	GSProtocol.CGTradeResult(number,result);

	GCItemListSend(aIndex);
	GCItemListSend(number);

	GSProtocol.GCEventInventoryItemListSend(aIndex);
	GSProtocol.GCEventInventoryItemListSend(number);

	g_PeriodItemEx.OnRequestPeriodItemList(&gObj[aIndex]);
	g_PeriodItemEx.OnRequestPeriodItemList(&gObj[number]);

	g_MonsterSoul.GCSendInventoryList(&gObj[aIndex]);	// dump 1406813AD / 1406813C3
	g_MonsterSoul.GCSendInventoryList(&gObj[number]);

	for(int n = 0; n < TRADE_BOX_SIZE; n++)
	{
		gObj[aIndex].Trade[n].Clear();
		gObj[number].Trade[n].Clear();
	}

	gObjNotifyUpdateUnionV1(&gObj[aIndex]);
	gObjNotifyUpdateUnionV2(&gObj[aIndex]);

	Check_SameSerialItemTrade(aIndex, number);	// S22 dump gObjTradeOkButton 140681426
}




BYTE LevelSmallConvert(int aIndex, int inventoryindex)
{
	int level = gObj[aIndex].pInventory[inventoryindex].m_Level;

	if(level == 15)
	{
		return 7;
	}

	if(level >= 12 && level <= 14)
	{
		return 6;
	}

	if(level == 11)
	{
		return 5;
	}

	if(level >= 9 && level <= 10)
	{
		return 4;
	}

	if(level >= 7 && level <= 8)
	{
		return 3;
	}

	if(level >= 5 && level <= 6)
	{
		return 2;
	}

	if(level >= 3 && level <= 4)
	{
		return 1;
	}
	
	return 0;
}




BYTE LevelSmallConvert(int level)
{
	if(level == 15)
	{
		return 7;
	}

	if(level >= 12 && level <= 14)
	{
		return 6;
	}

	if(level == 11)
	{
		return 5;
	}

	if(level >= 9 && level <= 10)
	{
		return 4;
	}

	if(level >= 7 && level <= 8)
	{
		return 3;
	}

	if(level >= 5 && level <= 6)
	{
		return 2;
	}

	if(level >= 3 && level <= 4)
	{
		return 1;
	}
	
	return 0;
}







// S22 - dump 1406815C0 (23-byte CharSet, see CS_S22_* in user.h)
void gObjMakePreviewCharSet(int aIndex)
{
	if ( !ObjectMaxRange(aIndex ))
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	BYTE* CharSet = (BYTE*)lpObj->CharSet;
	bool bBot = lpObj->m_PlayerData->ISBOT;

	memset(lpObj->CharSet, 0, sizeof(lpObj->CharSet));

	// Class + ChangeUp flags
	CharSet[CHARSET_CLASS] = (BYTE)lpObj->Class;

	WORD wFlags = 0;

	if ( lpObj->m_PlayerData->ChangeUP >= 1 )	wFlags |= CHARSET_FLAG_CHANGEUP1;
	if ( lpObj->m_PlayerData->ChangeUP >= 2 )	wFlags |= CHARSET_FLAG_CHANGEUP2;
	if ( lpObj->m_PlayerData->ChangeUP >= 3 )	wFlags |= CHARSET_FLAG_CHANGEUP3;
	if ( lpObj->m_PlayerData->ChangeUP >= 4 )	wFlags |= CHARSET_FLAG_CHANGEUP4;

	if ( lpObj->m_ActionNumber == 0x80 )
	{
		wFlags |= CHARSET_FLAG_ACTION_80;
	}
	else if ( lpObj->m_ActionNumber == 0x81 )
	{
		wFlags |= CHARSET_FLAG_ACTION_81;
	}

	*(WORD*)&CharSet[CHARSET_FLAGS] = wFlags;

	// Right / left hand: index low byte + bits 8..11 of the item number in the high nibble
	if ( lpObj->pInventory[0].m_Type < ITEMGET(0,0) )
	{
		CharSet[CS_INDEX(CS_WEAPON1_DATA)] |= 0xF0;
		CharSet[CS_INDEX(CS_WEAPON1_TYPE)] = 0xFF;
	}
	else
	{
		CharSet[CS_INDEX(CS_WEAPON1_DATA)] |= (lpObj->pInventory[0].m_Type >> 4) & 0xF0;
		CharSet[CS_INDEX(CS_WEAPON1_TYPE)] = (BYTE)lpObj->pInventory[0].m_Type;
	}

	if ( lpObj->pInventory[1].m_Type < ITEMGET(0,0) )
	{
		CharSet[CS_INDEX(CS_WEAPON2_DATA)] |= 0xF0;
		CharSet[CS_INDEX(CS_WEAPON2_TYPE)] = 0xFF;
	}
	else
	{
		CharSet[CS_INDEX(CS_WEAPON2_DATA)] |= (lpObj->pInventory[1].m_Type >> 4) & 0xF0;
		CharSet[CS_INDEX(CS_WEAPON2_TYPE)] = (BYTE)lpObj->pInventory[1].m_Type;
	}

	// Armor parts (bots always show their fixed set)
	int iHelmet = bBot ? ITEMGET(7,59) : lpObj->pInventory[2].m_Type;
	int iArmor = bBot ? ITEMGET(8,59) : lpObj->pInventory[3].m_Type;
	int iPants = bBot ? ITEMGET(9,59) : lpObj->pInventory[4].m_Type;
	int iGloves = bBot ? ITEMGET(10,59) : lpObj->pInventory[5].m_Type;
	int iBoots = bBot ? ITEMGET(11,59) : lpObj->pInventory[6].m_Type;

	if ( iHelmet < 0 )	iHelmet = -1;
	if ( iArmor < 0 )	iArmor = -1;
	if ( iPants < 0 )	iPants = -1;
	if ( iGloves < 0 )	iGloves = -1;
	if ( iBoots < 0 )	iBoots = -1;

	CharSet[CS_INDEX(CS_HELMET1)] |= CS_SET_HELMET1(iHelmet);
	CharSet[CS_INDEX(CS_HELMET2)] |= CS_SET_HELMET2(iHelmet);
	CharSet[CS_INDEX(CS_HELMET3)] |= CS_SET_HELMET3(iHelmet);

	CharSet[CS_INDEX(CS_ARMOR1)] |= CS_SET_ARMOR1(iArmor);
	CharSet[CS_INDEX(CS_ARMOR2)] |= CS_SET_ARMOR2(iArmor);
	CharSet[CS_INDEX(CS_ARMOR3)] |= CS_SET_ARMOR3(iArmor);

	CharSet[CS_INDEX(CS_PANTS1)] |= CS_SET_PANTS1(iPants);
	CharSet[CS_INDEX(CS_PANTS2)] |= CS_SET_PANTS2(iPants);
	CharSet[CS_INDEX(CS_PANTS3)] |= CS_SET_PANTS3(iPants);

	CharSet[CS_INDEX(CS_GLOVES1)] |= CS_SET_GLOVES1(iGloves);
	CharSet[CS_INDEX(CS_GLOVES2)] |= CS_SET_GLOVES2(iGloves);
	CharSet[CS_INDEX(CS_GLOVES3)] |= CS_SET_GLOVES3(iGloves);

	CharSet[CS_INDEX(CS_BOOTS1)] |= CS_SET_BOOTS1(iBoots);
	CharSet[CS_INDEX(CS_BOOTS2)] |= CS_SET_BOOTS2(iBoots);
	CharSet[CS_INDEX(CS_BOOTS3)] |= CS_SET_BOOTS3(iBoots);

	// Helper
	BYTE index = 3;

	if ( lpObj->pInventory[8].m_Type > 0 )
	{
		if ( lpObj->pInventory[8].m_Type == ITEMGET(13,67) || lpObj->pInventory[8].m_Type == ITEMGET(13,123) )
		{
			index = 2;
		}
		else
		{
			index = lpObj->pInventory[8].m_Type & 3;
		}
	}

	CharSet[CS_INDEX(5)] |= index;

	// Small levels
	int levelindex = CS_SET_SMALLLEVEL_RH(LevelSmallConvert(aIndex, 0));
	levelindex |= CS_SET_SMALLLEVEL_LH(LevelSmallConvert(aIndex, 1));

	if ( bBot == false )
	{
		levelindex |= CS_SET_SMALLLEVEL_HELMET(LevelSmallConvert(aIndex, 2));
		levelindex |= CS_SET_SMALLLEVEL_ARMOR(LevelSmallConvert(aIndex, 3));
		levelindex |= CS_SET_SMALLLEVEL_PANTS(LevelSmallConvert(aIndex, 4));
		levelindex |= CS_SET_SMALLLEVEL_GLOVES(LevelSmallConvert(aIndex, 5));
		levelindex |= CS_SET_SMALLLEVEL_BOOTS(LevelSmallConvert(aIndex, 6));
	}
	else
	{
		levelindex |= CS_SET_SMALLLEVEL_HELMET(7);
		levelindex |= CS_SET_SMALLLEVEL_ARMOR(7);
		levelindex |= CS_SET_SMALLLEVEL_PANTS(7);
		levelindex |= CS_SET_SMALLLEVEL_GLOVES(7);
		levelindex |= CS_SET_SMALLLEVEL_BOOTS(7);
	}

	CharSet[CS_INDEX(6)] = CS_SET_SMALLLEVEL1(levelindex);
	CharSet[CS_INDEX(7)] = CS_SET_SMALLLEVEL2(levelindex);
	CharSet[CS_INDEX(8)] = CS_SET_SMALLLEVEL3(levelindex);

	// Excellent items
	static const BYTE s_PartBits[7][2] = { {2,0x80}, {3,0x40}, {4,0x20}, {5,0x10}, {6,0x08}, {0,0x04}, {1,0x02} };

	CharSet[CS_INDEX(10)] = 0;
	CharSet[CS_INDEX(11)] = 0;

	for ( int i = 0; i < 7; i++ )
	{
		if ( lpObj->pInventory[s_PartBits[i][0]].IsExtItem() != FALSE )
			CharSet[CS_INDEX(10)] |= s_PartBits[i][1];

		if ( lpObj->pInventory[s_PartBits[i][0]].IsSetItem() != FALSE )
			CharSet[CS_INDEX(11)] |= s_PartBits[i][1];
	}

	gObjCalCharacter.CalcCharacter(aIndex);
	g_StaticOptionSystem.ApplyItemBuffs(lpObj);	// dump 140340450
	g_ExtendedOptionSystem.ApplyItemBuffs(lpObj);	// dump 1400A7380

	if ( lpObj->m_PlayerData->IsFullSetItem != false )
		CharSet[CS_INDEX(11)] |= 0x01;

	if ( (lpObj->pInventory[8].m_Type & 0x03) != 0 && lpObj->pInventory[8].m_Type > 0 )
	{
		CharSet[CS_INDEX(10)] |= 0x01;
	}

	if ( lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type == ITEMGET(13,4) )	// Dark Horse
	{
		CharSet[CS_INDEX(12)] |= 0x01;
	}

	for ( int iRing = 10; iRing <= 11; iRing++ )
	{
		CItem* lpRing = &lpObj->pInventory[iRing];

		if ( lpRing->IsItem() == TRUE && (lpRing->m_Type == ITEMGET(13,169) || lpRing->m_Type == ITEMGET(13,170)) && lpRing->m_Durability > 0.0f )
		{
			CharSet[CS_INDEX(12)] |= 0x08;
		}
	}

	CItem* lpPet = &lpObj->pInventory[lpObj->m_btInvenPetPos];

	if ( lpPet->m_Type == ITEMGET(13,37) )	// Fenrir
	{
		CharSet[CS_INDEX(10)] &= ~0x01;
		CharSet[CS_INDEX(16)] = 0;
		CharSet[CS_INDEX(17)] = 0;
		CharSet[CS_INDEX(12)] = (CharSet[CS_INDEX(12)] & 0xFA) | 0x04;

		if ( lpPet->IsFenrirIncLastAttackDamage() != FALSE )
			CharSet[CS_INDEX(16)] = 0x01;

		if ( lpPet->IsFenrirDecLastAttackDamage() != FALSE )
			CharSet[CS_INDEX(16)] |= 0x02;

		if ( lpPet->IsGoldFenrir() == true )	// dump 140681E90 -> 1406BA790
		{
			CharSet[CS_INDEX(17)] = 0x01;
		}
	}

	// Wings: one code (dump 1406820C0) split over three places + wing level
	int iWingCode = GetWingCharSetCode(lpObj->pInventory[7].m_Type, lpObj->pInventory[7].m_Level);

	CharSet[CS_INDEX(16)] |= 4 * (iWingCode & 7);
	CharSet[CS_INDEX(5)] |= 4 * ((iWingCode >> 6) & 3);
	CharSet[CS_INDEX(9)] |= (iWingCode >> 3) & 7;
	CharSet[CHARSET_WING_LEVEL] |= lpObj->pInventory[7].m_Level & 0x0F;

	// Equipped flag
	CharSet[CHARSET_FLAG_ITEM] = 0xFF;

	short sFlagPos = lpObj->m_PlayerData->m_sEquipFlagPos;

	if ( sFlagPos > 0 && sFlagPos < INVENTORY_SIZE && lpObj->pInventory[sFlagPos].IsItem() == TRUE )
	{
		int iFlagType = lpObj->pInventory[sFlagPos].m_Type;

		if ( ItemAttribute[iFlagType].ItemKindA == ITEM_KIND_A_FLAG )
		{
			CharSet[CHARSET_FLAG_ITEM] = (BYTE)(iFlagType % MAX_SUBTYPE_ITEMS);
		}
	}

	// Pets drawn through the CharSet
	switch ( lpObj->pInventory[8].m_Type )
	{
		case ITEMGET(13,0):
		case ITEMGET(13,1):
		case ITEMGET(13,2):
		case ITEMGET(13,3):
			CharSet[CS_INDEX(10)] |= 0x01;
			break;
		case ITEMGET(13,64):
			CharSet[CS_INDEX(16)] |= 0x20;
			break;
		case ITEMGET(13,65):
			CharSet[CS_INDEX(16)] |= 0x40;
			break;
		case ITEMGET(13,67):
			CharSet[CS_INDEX(10)] |= 0x01;
			CharSet[CS_INDEX(16)] |= 0x80;
			break;
		case ITEMGET(13,80):
			CharSet[CS_INDEX(16)] |= 0xE0;
			break;
		case ITEMGET(13,106):
			CharSet[CS_INDEX(16)] |= 0xA0;
			break;
		case ITEMGET(13,123):
			CharSet[CS_INDEX(16)] |= 0x60;
			break;
		default:
			break;
	}
}

// S22 - viewport creation stores m_ViewState in the high 3 bits of CharSet[20] (dump gObjViewportListProtocol 14068A220)
void gObjSetCharSetViewState(LPOBJ lpObj)
{
	lpObj->CharSet[CHARSET_VIEWSTATE] &= 0x1F;
	lpObj->CharSet[CHARSET_VIEWSTATE] |= (lpObj->m_ViewState & 0x07) << 5;
}

// S22 - the 0x45 (transformed) viewport entry carries CharSet[0] + CharSet[2..22] (dump 14068A220)
void gObjMakeViewportCharSetChange(BYTE* lpDest, LPOBJ lpObj)
{
	lpDest[0] = lpObj->CharSet[0];
	memcpy(&lpDest[1], &lpObj->CharSet[2], MAX_CHARSET_SIZE - 2);
}

// S22 - dump 1406BE9A0: spirit pet kind of the inventory Dark Horse / Dark Raven items, -1 = none
int gObjGetSpiritPetType(int iItemCode)
{
	switch ( iItemCode )
	{
		case ITEMGET(13,5):		return SPIRIT_PET_DARK_RAVEN;
		case ITEMGET(13,4):		return SPIRIT_PET_DARK_HORSE;
		case ITEMGET(20,247):	return SPIRIT_PET_DIVINE_HORSE;
		case ITEMGET(20,248):	return SPIRIT_PET_FIRE_DIVINE_SPIRIT;
		case ITEMGET(20,249):	return SPIRIT_PET_ICE_DIVINE_SPIRIT;
		case ITEMGET(20,250):	return SPIRIT_PET_HOLY_DIVINE_SPIRIT;
		case ITEMGET(20,256):	return SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT;
	}

	return -1;
}

// S22: inventory slot of the Dark Raven (m_btDarkSpiritPos, CGInventoryEquipment BF/20); 9.5 data may still keep it on the left hand (slot 1). -1 = none
int gObjGetDarkRavenPos(LPOBJ lpObj)
{
	int iPos = lpObj->m_btDarkSpiritPos;

	if ( iPos >= INVETORY_WEAR_SIZE && iPos < MAIN_INVENTORY_SIZE && lpObj->pInventory[iPos].IsItem() == TRUE && lpObj->pInventory[iPos].m_Type == ITEMGET(13,5) )
	{
		return iPos;
	}

	if ( lpObj->pInventory[1].IsItem() == TRUE && lpObj->pInventory[1].m_Type == ITEMGET(13,5) )
	{
		return 1;
	}

	return -1;
}

// S22 - dump 1406A6F80: Dark Lord raven look sent in the viewport (1..3 by raven level, 10..13 divine spirits, 0 = none)
BYTE gObjGetDarkSpiritViewType(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER || lpObj->Class != CLASS_DARKLORD )
	{
		return 0;
	}

	if ( CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL )
	{
		return 0;
	}

	int iPos = lpObj->m_btDarkSpiritPos;

	if ( iPos == 0 && lpObj->pInventory[1].IsItem() == TRUE && lpObj->pInventory[1].m_Type == ITEMGET(13,5) )
	{
		iPos = 1; // 9.5 data: raven still on the left hand
	}
	else if ( iPos < INVETORY_WEAR_SIZE || iPos >= MAIN_INVENTORY_SIZE )
	{
		return 0;
	}

	switch ( gObjGetSpiritPetType(lpObj->pInventory[iPos].m_Type) )
	{
		case SPIRIT_PET_DARK_RAVEN:
			break;
		case SPIRIT_PET_FIRE_DIVINE_SPIRIT:			return 10;
		case SPIRIT_PET_ICE_DIVINE_SPIRIT:			return 11;
		case SPIRIT_PET_HOLY_DIVINE_SPIRIT:			return 12;
		case SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT:	return 13;
		default:
			return 0;
	}

	int iLevel = lpObj->pInventory[iPos].m_PetItem_Level;

	if ( iLevel < 20 )	return 1;
	if ( iLevel < 40 )	return 2;
	return 3;
}

// S22 - dump gObjViewportListProtocol 14068A220: MonsterList resistances and the elite mark of a monster entry
static void gObjViewportFillMonsterExt(PMSG_MONSTER_VIEWPORTCREATE& pMsg, LPOBJ lpObj)
{
	pMsg.CriticalDamageRes = lpObj->m_btCriticalDamageRes;
	pMsg.ExcellentDamageRes = lpObj->m_btExcellentDamageRes;
	pMsg.DebuffApplyResH = SET_NUMBERH(lpObj->m_wDebuffApplyRes);
	pMsg.DebuffApplyResL = SET_NUMBERL(lpObj->m_wDebuffApplyRes);
	pMsg.DamageAbsorption = lpObj->m_btDamageAbsorption;
	pMsg.EliteMark = ( lpObj->m_btEliteMonster == 1 || lpObj->m_btSpawnEliteMark == 1 ) ? 1 : 0;
}

// S22 - dump 14068A220: PlayerData+84924/84925 (core type / level, dump 1404BBE80) when the worn wing holds a core
static WORD gObjGetGrowthWingValue(LPOBJ lpObj)
{
	if ( g_WingCoreSystem.IsCoreWing(lpObj->pInventory[7].m_Type) == false )
	{
		return 0xFFFF;
	}

	return MAKEWORD(lpObj->m_PlayerData->m_btWingCoreType, lpObj->m_PlayerData->m_btWingCoreLevel);
}

// S22: the viewport shows the item code of the three equipped muuns, slots 0..2 (dump obj+4040)
static WORD gObjGetMuunViewportItem(LPOBJ lpObj, int iSlot)
{
	if ( lpObj->pMuunInventory != NULL && lpObj->pMuunInventory[iSlot].IsItem() == TRUE )
	{
		return lpObj->pMuunInventory[iSlot].m_Type;
	}

	return 0xFFFF;
}

static void gObjViewportFillMuun(BYTE& btMuunLevel, BYTE& btSubLevel, BYTE& btRideLevel, LPOBJ lpObj)
{
	BYTE* lpLevels[3] = { &btMuunLevel, &btSubLevel, &btRideLevel };

	for ( int i = 0; i < 3; i++ )
	{
		*lpLevels[i] = 0;

		if ( lpObj->pMuunInventory != NULL && lpObj->pMuunInventory[i].IsItem() == TRUE )
		{
			*lpLevels[i] = lpObj->pMuunInventory[i].m_Level; // dump: obj+4046+slot
		}
	}
}

static WORD gObjGetDisplayPetItem(LPOBJ lpObj)
{
	return lpObj->m_wDisplayPetItem;	// C2S 4E:11 (CMuunSystem::CGReqRideSelect)
}

static BYTE gObjGetViewportFlags(LPOBJ lpObj)
{
	// dump: 2 * (PlayerData+85269 & 0x1F) | 0x80 when PlayerData+85270 (giant mount)
	BYTE btFlags = 2 * (lpObj->m_PlayerData->m_btGiantMountGrade & 0x1F);

	if (lpObj->m_PlayerData->m_bGiantMountRide == true)
	{
		btFlags |= 0x80;
	}

	return btFlags;
}

void gObjViewportFill(PMSG_VIEWPORTCREATE& pMsg, LPOBJ lpObj)
{
	gObjViewportFillMuun(pMsg.MuunItemLevel, pMsg.MuunSubItemLevel, pMsg.MuunRideItemLevel, lpObj);
	pMsg.MuunDisplayOption = lpObj->m_btMuunDisplayOption;

	WORD wDisplayPet = gObjGetDisplayPetItem(lpObj);

	if ( CC_MAP_RANGE(lpObj->MapNumber) )
	{
		wDisplayPet = (WORD)-1;
		pMsg.DarkSpiritViewType = 0;
	}
	else
	{
		pMsg.DarkSpiritViewType = gObjGetDarkSpiritViewType(lpObj);
	}

	pMsg.DisplayPetItemH = SET_NUMBERH(wDisplayPet);
	pMsg.DisplayPetItemL = SET_NUMBERL(wDisplayPet);
	pMsg.Flags = gObjGetViewportFlags(lpObj);
	pMsg.wGrowthWingValue = gObjGetGrowthWingValue(lpObj);
	pMsg.Pad70[0] = 0;
	pMsg.Pad70[1] = 0;
}

void gObjViewportFill(PMSG_VIEWPORTCREATE_CHANGE& pMsg, LPOBJ lpObj)
{
	gObjViewportFillMuun(pMsg.MuunItemLevel, pMsg.MuunSubItemLevel, pMsg.MuunRideItemLevel, lpObj);
	pMsg.MuunDisplayOption = lpObj->m_btMuunDisplayOption;

	WORD wDisplayPet = gObjGetDisplayPetItem(lpObj);

	pMsg.DisplayPetItemH = SET_NUMBERH(wDisplayPet);
	pMsg.DisplayPetItemL = SET_NUMBERL(wDisplayPet);
	pMsg.DarkSpiritViewType = gObjGetDarkSpiritViewType(lpObj);
	pMsg.Pad65 = 0;
	pMsg.Flags = gObjGetViewportFlags(lpObj);
	pMsg.Pad70[0] = 0;
	pMsg.Pad70[1] = 0;
}

// Converts a 9.5 18-byte CharSet (bot builder) to the S22 layout
void gObjConvertCharSet(LPOBJ lpObj, const BYTE* lpOldCharSet)
{
	BYTE* CharSet = (BYTE*)lpObj->CharSet;
	memset(lpObj->CharSet, 0, sizeof(lpObj->CharSet));

	CharSet[CHARSET_CLASS] = (BYTE)lpObj->Class;

	WORD wFlags = 0;

	if ( lpObj->m_PlayerData->ChangeUP >= 1 )	wFlags |= CHARSET_FLAG_CHANGEUP1;
	if ( lpObj->m_PlayerData->ChangeUP >= 2 )	wFlags |= CHARSET_FLAG_CHANGEUP2;
	if ( lpObj->m_PlayerData->ChangeUP >= 3 )	wFlags |= CHARSET_FLAG_CHANGEUP3;

	*(WORD*)&CharSet[CHARSET_FLAGS] = wFlags;

	memcpy(&CharSet[CS_INDEX(1)], &lpOldCharSet[1], MAX_CHARSET_SIZE_OLD - 1);
	CharSet[CHARSET_FLAG_ITEM] = 0xFF;
}

// hdc: the memory DC of the WM_LOG_PAINT double buffer (GameServer.cpp). The port took a window DC here and a second one
// in the map view (gCurPaintType 1) but released only one: a DC leaked every second while the map view was shown
void gObjCountTotals()
{
	int count = 0;
	int totalplayer = 0;

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (gObj[n].Type == OBJ_USER && gObj[n].Connected != PLAYER_EMPTY && gObj[n].m_PlayerData->ISBOT == false)
		{
			totalplayer++;
		}
		else if (gObj[n].Connected != PLAYER_EMPTY)
		{
			count++;
		}
	}

	gObjTotalUser = totalplayer;
	gObjTotalMonster = count;
}

void gObjViewportPaint(HWND hWnd, HDC hdc)
{

	int n;
	char szTemp[256];
	int count = 0;
	int count2 = 0;
	int count3 = 0;
	int playerc = 0;
	int totalplayer = 0;

	for ( n=0;n<g_ConfigRead.server.GetObjectMax();n++)
	{
		if ( gObj[n].Live != FALSE )
		{
			if ( gObj[n].Connected != PLAYER_EMPTY )
			{
				if ( gCurPaintMapNumber == gObj[n].MapNumber )
				{
					if ( gObj[n].Type == OBJ_USER && gObj[n].m_PlayerData->ISBOT == false )
					{
						playerc++;
					}
				}
			}
		}

		if ( gObj[n].Type == OBJ_USER && gObj[n].Connected != PLAYER_EMPTY && gObj[n].m_PlayerData->ISBOT == false )
		{
			totalplayer++;
		}
		else if ( gObj[n].Connected != PLAYER_EMPTY )
		{
			count++;
		}
	}				

	if ( gCurPaintType == 1 )
	{
		RECT rect;
		int iStartX = 150;
		int iStartY = 100;
		int iWidth	= 1;
		int iHeight	= 1;
		int iMagnifying = 3;
		int x;
		int y;

		HBRUSH hCharacterBrush = CreateSolidBrush(RGB(255, 0, 0));
		HBRUSH hMonsterBrush = CreateSolidBrush(RGB(255, 128, 0));
		HBRUSH hNpcBrush = CreateSolidBrush(RGB(0, 255, 255));
		HBRUSH hItemBrush = CreateSolidBrush(RGB(0, 0, 255));
		HBRUSH hCrywolfMovePath = CreateSolidBrush(RGB(0, 255, 0));
		int iOldBkMode = SetBkMode(hdc,TRANSPARENT);
		
		// Set a Gray backgraound on non-walkable areas
		if ( MapC[gCurPaintMapNumber].m_attrbuf != NULL )
		{
			for ( y=0;y<255;y++)
			{
				for (x=0;x<255;x++)
				{
					if ( (MapC[gCurPaintMapNumber].m_attrbuf[y*256+x] & 4) ==4 || (MapC[gCurPaintMapNumber].m_attrbuf[y*256+x]&8) == 8)
					{
						rect.left = iStartX+y*iWidth*iMagnifying;
						rect.right = (iStartX+y*iWidth*iMagnifying) + (iWidth*iMagnifying);
						rect.top = iStartY+x*iHeight*iMagnifying;
						rect.bottom = (iStartY+x*iHeight*iMagnifying) + (iHeight*iMagnifying);

						FillRect(hdc, &rect, (HBRUSH)GetStockObject(LTGRAY_BRUSH));
					}
				}
			}
		}
//#error message("put else if gObjViewportPaint")
		//27F1C
		if ( TMonsterAIElement::s_MonsterAIMovePath[MAP_INDEX_CRYWOLF_FIRSTZONE].m_bDataLoad != FALSE && gCurPaintMapNumber == 34)
		{
			TMonsterAIMovePath & MovePath = TMonsterAIElement::s_MonsterAIMovePath[MAP_INDEX_CRYWOLF_FIRSTZONE];

			for ( int i=0;i<MovePath.m_iMovePathSpotCount;i++)
			{
				rect.left = iStartX+MovePath.m_MovePathInfo[i].m_iPathY*iWidth*iMagnifying;
				rect.right = (iStartX+MovePath.m_MovePathInfo[i].m_iPathY*iWidth*iMagnifying) + (iWidth*iMagnifying);
				rect.top = iStartY+MovePath.m_MovePathInfo[i].m_iPathX*iHeight*iMagnifying;
				rect.bottom = (iStartY+MovePath.m_MovePathInfo[i].m_iPathX*iHeight*iMagnifying) + (iHeight*iMagnifying);

				FillRect(hdc, &rect, hCrywolfMovePath);

				wsprintf(szTemp, "(%d,%d)", MovePath.m_MovePathInfo[i].m_iPathX, MovePath.m_MovePathInfo[i].m_iPathY);
			}
		}

		for ( n=0;n<g_ConfigRead.server.GetObjectMax();n++)
		{
			if ( gObj[n].Live != FALSE )
			{
				if ( gObj[n].Connected != PLAYER_EMPTY )
				{
					if ( gCurPaintMapNumber == gObj[n].MapNumber )
					{
						if ( gObj[n].Type == OBJ_USER )
						{
							rect.left = iStartX+gObj[n].Y*iWidth*iMagnifying;
							rect.right = (iStartX+gObj[n].Y*iWidth*iMagnifying) + ((iWidth+2)*iMagnifying);
							rect.top = iStartY+gObj[n].X*iHeight*iMagnifying;
							rect.bottom = (iStartY+gObj[n].X*iHeight*iMagnifying) + ((iHeight+2)*iMagnifying);

							FillRect(hdc, &rect, hCharacterBrush);

							wsprintf(szTemp, "%s (%d,%d)", gObj[n].Name, gObj[n].X, gObj[n].Y); 
							TextOut(hdc, rect.left, rect.bottom, szTemp, strlen(szTemp));
						}
						else if ( gObj[n].Type == OBJ_MONSTER )
						{
							rect.left = iStartX+gObj[n].Y*iWidth*iMagnifying;
							rect.right = (iStartX+gObj[n].Y*iWidth*iMagnifying) + ((iWidth)*iMagnifying);
							rect.top = iStartY+gObj[n].X*iHeight*iMagnifying;
							rect.bottom = (iStartY+gObj[n].X*iHeight*iMagnifying) + ((iHeight)*iMagnifying);

							FillRect(hdc, &rect, hMonsterBrush);

							if ( gObj[n].m_iCurrentAI != 0 )
							{
								if ( gObj[n].m_iGroupMemberGuid == 0 )
								{
									FillRect(hdc, &rect, hCharacterBrush);

									wsprintf(szTemp, "%s (%d,%d) HP(%f/%f)", gObj[n].Name, gObj[n].m_iGroupNumber, gObj[n].m_iGroupMemberGuid, gObj[n].Life, gObj[n].MaxLife );
									TextOut(hdc, rect.left, rect.bottom, szTemp, strlen(szTemp));
								}
							}
						}
					}
				}
			}
		}

		for ( int n=0;n<g_ConfigRead.server.GetObjectMaxItem();n++)
		{
			if ( MapC[gCurPaintMapNumber].m_cItem[n].IsItem() )
			{
				rect.left = iStartX+MapC[gCurPaintMapNumber].m_cItem[n].py*iWidth*iMagnifying;
				rect.right = (iStartX+MapC[gCurPaintMapNumber].m_cItem[n].py*iWidth*iMagnifying) + (iWidth*iMagnifying);
				rect.top = iStartY+MapC[gCurPaintMapNumber].m_cItem[n].px*iHeight*iMagnifying;
				rect.bottom = (iStartY+MapC[gCurPaintMapNumber].m_cItem[n].px*iHeight*iMagnifying) + (iHeight*iMagnifying);

				FillRect(hdc, &rect, hItemBrush);

				wsprintf(szTemp, "%s", MapC[gCurPaintMapNumber].m_cItem[n].GetName());
				TextOut(hdc, rect.left, rect.bottom, szTemp, strlen(szTemp));
			}
		}

		DeleteObject((HGDIOBJ)hCharacterBrush);
		DeleteObject((HGDIOBJ)hMonsterBrush);
		DeleteObject((HGDIOBJ)hNpcBrush);
		DeleteObject((HGDIOBJ)hItemBrush);
		DeleteObject((HGDIOBJ)hCrywolfMovePath);
		SetBkMode(hdc, iOldBkMode);
	}

	gObjTotalUser = totalplayer;
	gObjTotalMonster = count;
}
		


static int FrustrumX[MAX_ARRAY_FRUSTRUM];
static int FrustrumY[MAX_ARRAY_FRUSTRUM];

void InitFrustrumEx() // 1.01.10B GS KOR, changed values
{
	float CameraViewFar = 3200.f;
	float CameraViewNear = CameraViewFar*0.19f;
	float CameraViewTarget = CameraViewFar*0.53f;
	float WidthFar = 1390.f;
	float WidthNear = 750.f;

	vec3_t p[4];
	Vector(-WidthFar, CameraViewFar - CameraViewTarget, 0.f, p[0]);
	Vector(WidthFar, CameraViewFar - CameraViewTarget, 0.f, p[1]);
	Vector(WidthNear, CameraViewNear - CameraViewTarget, 0.f, p[2]);
	Vector(-WidthNear, CameraViewNear - CameraViewTarget, 0.f, p[3]);
	vec3_t Angle;
	float Matrix[3][4];
	Vector(0.f, 0.f, 45.f, Angle);
	AngleMatrix(Angle, Matrix);
	vec3_t Frustrum[4];
	for (int i = 0; i<4; i++)
	{
		VectorRotate(p[i], Matrix, Frustrum[i]);
		FrustrumX[i] = (int)(Frustrum[i][0] * 0.01f);
		FrustrumY[i] = (int)(Frustrum[i][1] * 0.01f);
	}
}




void CreateFrustrum(int x, int y, int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	for ( int i=0;i<MAX_ARRAY_FRUSTRUM;i++)
	{
		lpObj->FrustrumX[i] = FrustrumX[i] + x;
		lpObj->FrustrumY[i] = FrustrumY[i] + y;
	}
}





BOOL gObjCheckViewport(int aIndex, int x, int y)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iRange = g_MapAttr.GetViewRange(lpObj->MapNumber);

	if (x < lpObj->X - iRange || x > lpObj->X + iRange || y < lpObj->Y - iRange || y > lpObj->Y + iRange)
	{
		return false;
	}

	if (lpObj->m_bBlind == true)
	{
		if (x < lpObj->X - 2 || x > lpObj->X + 2 || y < lpObj->Y - 2 || y > lpObj->Y + 2)
		{
			return 2;
		}
	}

	int j = 3;

	for (int i = 0; i < MAX_ARRAY_FRUSTRUM; j = i, i++)
	{
		int frustrum = (lpObj->FrustrumX[i] - x) * (lpObj->FrustrumY[j] - y) - (lpObj->FrustrumX[j] - x) * (lpObj->FrustrumY[i] - y);
		if (frustrum < 0)
		{
			return false;
		}
	}
	return true;
}


void gObjViewportClose(LPOBJ lpObj)
{
	int tObjNum,i;
	int MVL = MAX_VIEWPORT;

	if(lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	if(lpObj->Connected == PLAYER_PLAYING)
	{
		for(int n = 0; n < MVL; n++)
		{
			if(lpObj->VpPlayer2[n].state != 0)
			{
				if(lpObj->VpPlayer2[n].type != 5)
				{
					tObjNum = lpObj->VpPlayer2[n].number;

					i = 0;

					while( true )
					{
						if(gObj[tObjNum].VpPlayer[i].number == lpObj->m_Index)
						{
							if(gObj[tObjNum].VpPlayer[i].type == lpObj->Type)
							{
								gObj[tObjNum].VpPlayer[i].state = 3;
								break;
							}
						}

						if(i < MVL-1)
						{
							i++;
						}
						else
						{
							break;
						}
					}

					i = 0;

					while( true )
					{
						if(gObj[tObjNum].VpPlayer2[i].number == lpObj->m_Index)
						{
							if(gObj[tObjNum].VpPlayer2[i].type == lpObj->Type)
							{
								gObj[tObjNum].VpPlayer2[i].state = 0;
								break;
							}
						}

						if(i < MVL-1)
						{
							i++;
						}
						else
						{
							break;
						}
					}
				}
			}
		}
	}
	gObjClearViewport(lpObj);
}




// S22 IGC.GameServer_R_dump.exe sub_140682F80; local correctness fixes are recorded in SessionFlow/CharacterLoad.
inline void gObjViewportListCreate(short aIndex)
{
	int result;

	int mapnum;

	if (ObjectMaxRange(aIndex) == 0)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected != PLAYER_PLAYING || MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
	{
		return;
	}

	if (lpObj->RegenOk > 0)
	{
		return;
	}

	mapnum = lpObj->MapNumber;
	gItemLoop2 = 0;

	if (lpObj->Type == OBJ_USER)
	{
		MapClass *lpMap = &MapC[mapnum];

		for (int n = 0; n < g_ConfigRead.server.GetObjectMaxItem(); n++)
		{
			if (lpMap->m_cItem[n].live)
			{
				gItemLoop2++;

				if (lpMap->m_cItem[n].m_State == 1 || lpMap->m_cItem[n].m_State == 2)
				{
					if (gObjCheckViewport(aIndex, lpMap->m_cItem[n].px, lpMap->m_cItem[n].py) == 1)
					{
						result = ViewportAdd(aIndex, n, 5);
					}
				}
			}
		}
	}

	if (aIndex == 0)
	{
		gItemLoopMax = gItemLoop2;
		gItemLoop = gItemLoop2;
	}

	if (lpObj->Type == OBJ_USER || gObjIsCallMonIndex(lpObj->m_Index) == true) // dump 1406830CB / 1406830D7: users and summoned monsters see every object
	{

		for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
		{
			LPOBJ lpTarget = &gObj[n];

			if (lpTarget->Connected == PLAYER_PLAYING && aIndex != n)
			{
				if (lpTarget->m_State == 1 || lpTarget->m_State == 2)
				{
					if (mapnum == lpTarget->MapNumber)
					{
						int iViewport = gObjCheckViewport(aIndex, lpTarget->X, lpTarget->Y);
						bool bForceView = iViewport <= 0 && lpTarget->Class == NIXIES_BOSS_CLASS && lpTarget->Type == OBJ_MONSTER && g_NixiesLakeBossZone.IsAbleNixiesBossViewPort(lpObj) == true;

						if ((iViewport > 0 || bForceView == true) && g_ConfusionStone.IsVisible(lpObj, lpTarget) == true) // dump 140682AC0: the stone only for the caster and his party
						{
							// S22 14068327F: blind-view result2 keeps reverse membership and callbacks without a new forward entry.
							if (iViewport == 1 || bForceView == true)
							{
								result = ViewportAdd(aIndex, n, lpTarget->Type);
							}

							// S22 14068329B..1406832C2: attribute65 fields do not enter the reverse viewport, except890.
							if (bForceView == true || lpObj->m_Attribute != 65 || lpObj->Class == MONSTER_ANGEL_HOMUNCULUS)
							{
								result = ViewportAdd2(n, aIndex, lpObj->Type);
							}

							// S22 1406832C7..140683393: the homunculus acts here after a nearby candidate, not from normal AI.
							if (bForceView == false && lpObj->Class == MONSTER_ANGEL_HOMUNCULUS)
							{
								gObjUseSkill.UnleashMarvelProcess(lpObj);
							}
						}
					}
				}
			}
		}
	}
	else if (lpObj->Type == OBJ_MONSTER) // dump 1406830E4: only monsters take the reduced loop, a NPC builds none here (VpPlayer2 by the users)
	{

		for (int n = g_ConfigRead.server.GetObjectMaxMonster(); n < g_ConfigRead.server.GetObjectMax(); n++)
		{
			LPOBJ lpTarget = &gObj[n];

			if (lpTarget->Connected == PLAYER_PLAYING && aIndex != n)
			{
				if (lpTarget->m_State == 1 || lpTarget->m_State == 2)
				{
					if (mapnum == lpTarget->MapNumber)
					{
						int iViewport = gObjCheckViewport(aIndex, lpTarget->X, lpTarget->Y);

						if (iViewport > 0)
						{
							if (iViewport == 1)
							{
								result = ViewportAdd(aIndex, n, lpTarget->Type);
							}

							result = ViewportAdd2(n, aIndex, lpObj->Type);
						}
					}
				}
			}
		}
	}
}



// dump 140683740: the class filter does not apply to map items (type 5)
int  ViewportAdd(int aIndex, int aAddIndex, int aType)
{
	int blank = -1;
	LPOBJ lpObj = &gObj[aIndex];

	if (aType != 5 && (gObj[aAddIndex].Class == 523 || gObj[aAddIndex].Class == 603))
	{
		return -1;
	}

	int MVL = MAX_VIEWPORT;

	if (lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	for (int n = 0; n < MVL; n++)
	{
		if (lpObj->VpPlayer[n].state != 0)
		{
			if (lpObj->VpPlayer[n].number == aAddIndex && lpObj->VpPlayer[n].type == aType)
			{
				return -1;
			}
		}
		else if (blank < 0)
		{
			blank = n;
		}
	}

	if (blank < 0)
	{
		return -1;
	}

	lpObj->VpPlayer[blank].state = 1;
	lpObj->VpPlayer[blank].number = aAddIndex;
	lpObj->VpPlayer[blank].type = aType;
	lpObj->VPCount++;

	if ((lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC) && aType == 1 && lpObj->m_iCurrentAI != 0)
	{
		lpObj->m_Agro->SetAgro(aAddIndex, 1000);
	}

	return blank;
}




int  ViewportAdd2(int aIndex, int aAddIndex, int aType)
{
	int blank = -1;
	int count = 0;
	LPOBJ lpObj = &gObj[aIndex];
	int MVL = MAX_VIEWPORT;

	if(lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	for(int n = 0; n < MVL; n++)
	{
		if(lpObj->VpPlayer2[n].state != 0)
		{
			if(lpObj->VpPlayer2[n].number == aAddIndex)
			{
				if(lpObj->VpPlayer2[n].type == aType)
				{
					return -1;
				}
			}
		}
		else
		{
			if(blank < 0)
			{
				blank = n;
			}
		}
	}

	if(blank < 0)
	{
		return -1;
	}

	lpObj->VpPlayer2[blank].state = 1;
	lpObj->VpPlayer2[blank].number = aAddIndex;
	lpObj->VpPlayer2[blank].type = aType;
	lpObj->VPCount2 ++;

	// dump 14068395E: a monster seen by its first real player (not off-level) keeps what the client creates
	if (g_ConfigRead.data.common.PathSystem == true && aType == OBJ_USER && lpObj->Type == OBJ_MONSTER &&
		(ObjectMaxRange(aAddIndex) == false || gObj[aAddIndex].Type != OBJ_USER || gObj[aAddIndex].m_bOffLevel == false))	// 14053AA80
	{
		bool bSeen = false;

		for (int n = 0; n < MVL; n++)
		{
			if (n == blank || lpObj->VpPlayer2[n].state == 0 || lpObj->VpPlayer2[n].type != OBJ_USER)
			{
				continue;
			}

			int number = lpObj->VpPlayer2[n].number;

			if (ObjectMaxRange(number) == false || gObj[number].Type != OBJ_USER || gObj[number].m_bOffLevel == false)
			{
				bSeen = true;
				break;
			}
		}

		if (bSeen == false)
		{
			gObjPathSightSnapshot(lpObj);
		}
	}

	return blank;
}













void gObjViewportListDestroy(short aIndex)
{
	short tObjNum;
	int n;
	LPOBJ lpObj;
	int MVL;

	if(ObjectMaxRange(aIndex) == 0)
	{
		return;
	}

	if(gObj[aIndex].Connected != PLAYER_PLAYING)
	{
		return;
	}

	lpObj = &gObj[aIndex];
	MVL = MAX_VIEWPORT;

	if(lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	for(n = 0; n < MVL; n++)
	{
		int mapnum;

		// dump 140683A40: on the instance server an entry is skipped while the map is not a valid instance map (14043D400)
		if (g_ConfigRead.server.GetServerType() == SERVER_INSTANCE && MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
		{
			continue;
		}

		if(lpObj->VpPlayer[n].state == 1 || lpObj->VpPlayer[n].state == 2)
		{
			tObjNum = lpObj->VpPlayer[n].number;

			if (ObjectMaxRange(tObjNum) == false)
			{
				continue;
			}

			switch(lpObj->VpPlayer[n].type)
			{
			case 5:
				mapnum = lpObj->MapNumber;

				if(MapC[mapnum].m_cItem[tObjNum].IsItem() == 1)
				{
					if(MapC[mapnum].m_cItem[tObjNum].m_State == 8)
					{
						lpObj->VpPlayer[n].state = 3;
					}
					else
					{
						if(gObjCheckViewport(aIndex,MapC[mapnum].m_cItem[tObjNum].px,MapC[mapnum].m_cItem[tObjNum].py) == 0)
						{
							lpObj->VpPlayer[n].state = 3;
						}
					}
				}
				else
				{
					if(MapC[mapnum].m_cItem[tObjNum].live == 0 || MapC[mapnum].m_cItem[tObjNum].Give == 0)
					{
						lpObj->VpPlayer[n].state = 3;
					}
					else
					{
						lpObj->VpPlayer[n].state = 3;
					}
				}
				break;
			default : 
				if(gObj[tObjNum].m_State == 1)
				{
					if(gObj[tObjNum].Live == 0)
					{
						lpObj->VpPlayer[n].state = 3;
					}
				}

				if(gObj[tObjNum].Connected  == PLAYER_EMPTY ||
					gObj[tObjNum].m_State == 8 ||
					gObj[tObjNum].Teleport != 0 ||
					gObj[tObjNum].m_State == 32)
				{
					lpObj->VpPlayer[n].state = 3;
				}
				else
				{
					bool bDelete = false;

					if (lpObj->m_bBlind == true)
					{
						if (gObjCheckViewport(aIndex, gObj[tObjNum].X, gObj[tObjNum].Y) != 1)
						{
							bDelete = true;
						}
					}

					else if (!gObjCheckViewport(aIndex, gObj[tObjNum].X, gObj[tObjNum].Y))
					{
						bDelete = true;
					}

					// dump 140683B36: the Nixies boss stays in the viewport of the zone in both modes, whatever its object type
					if (gObj[tObjNum].Class == NIXIES_BOSS_CLASS && g_NixiesLakeBossZone.IsAbleNixiesBossViewPort(lpObj) == true)
					{
						bDelete = false;
					}

					if(bDelete)
					{
						lpObj->VpPlayer[n].state = 3;

						if(lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
						{
							if(gObj[tObjNum].Type == OBJ_USER)
							{
								if(lpObj->m_iCurrentAI != 0)
								{
									lpObj->m_Agro->DelAgro(tObjNum);
								}
							}
						}
					}
				}
				break;
			}
		}

		if(lpObj->VpPlayer2[n].state == 1 || lpObj->VpPlayer2[n].state == 2)
		{
			tObjNum = lpObj->VpPlayer2[n].number;

			if (ObjectMaxRange(tObjNum) == false)
			{
				continue;
			}

			if(gObj[tObjNum].Connected < PLAYER_PLAYING)
			{
				lpObj->VpPlayer2[n].state = 0;
				lpObj->VpPlayer2[n].number = -1;
				lpObj->VPCount2 --;
			}
			else
			{
				if(gObjCheckViewport(tObjNum,lpObj->X,lpObj->Y) == 0 &&
					(lpObj->Class != NIXIES_BOSS_CLASS || lpObj->Type != OBJ_MONSTER || g_NixiesLakeBossZone.IsAbleNixiesBossViewPort(&gObj[tObjNum]) == false))
				{
					lpObj->VpPlayer2[n].state = 0;
					lpObj->VpPlayer2[n].number = -1;
					lpObj->VPCount2 --;
				}
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140683D70: die regen, teleport end (users: only alive and not regenerating) and the map regen of a
// user (Ferea party buff 247, Uruk boss room, Ice Wind Valley timer)
// S22 IGC.GameServer_R_dump.exe sub_140683D70: captured QWORD clock, QWORD regen/timeout/teleport consumers; destination map is WORD.
void gObjStateSetCreate(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false) // dump 140683D7B
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected < PLAYER_PLAYING)
	{
		return;
	}

	ULONGLONG ui64NowTick = GetTickCount64();

	if (lpObj->DieRegen == 1)
	{
		if (ui64NowTick - lpObj->RegenTime > lpObj->MaxRegenTime + 1000)
		{
			gObjClearBuffEffect(lpObj, CLEAR_TYPE_NON_PCS_ITEM_EFFECT);
			lpObj->DieRegen = 2;
			lpObj->m_State = 8;
		}
	}

	if (lpObj->Type == OBJ_USER)
	{
		if (lpObj->m_State == 8)
		{
			gObjReady4Relife(lpObj);
		}
		else
		{
			gObjCheckTimeOutValue(lpObj, ui64NowTick);
		}
	}

	if (lpObj->Teleport == 1)
	{
		if (lpObj->DieRegen != 0)
		{
			lpObj->Teleport = 0;
		}
		else if (GetTickCount64() - lpObj->TeleportTime > 100)
		{
			lpObj->Teleport = 2;
		}
	}

	else if (lpObj->Teleport == 2)
	{
		lpObj->Teleport = 3;

		if (lpObj->Type == OBJ_USER && (lpObj->DieRegen != 0 || lpObj->Live != 1)) // dump 140683E87: no teleport end while regenerating or dead
		{
			lpObj->Teleport = 0;
		}
		else if (lpObj->Type == OBJ_USER)
		{
			lpObj->TX = lpObj->X;
			lpObj->TY = lpObj->Y;

			CreateFrustrum(lpObj->X, lpObj->Y, aIndex);
			GSProtocol.GCTeleportSend(lpObj, 0, lpObj->MapNumber, lpObj->X, lpObj->Y, lpObj->Dir);
			GCItemListSend(aIndex); // avoid making copy of item in inventory after teleport (dump 140683F11: before the viewport)
			gObjViewportListProtocolCreate(lpObj);

			if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
			{
				if (lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
				{
					if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
					{
						g_CastleSiege.NotifySelfCsJoinSide(aIndex);
						g_CastleSiege.NotifyCsSelfLeftTime(aIndex);
					}
				}
			}

			lpObj->Teleport = 0;
		}

		else if (lpObj->Type == OBJ_NPC && lpObj->Class == 229)
		{
			int x = lpObj->X;
			int y = lpObj->Y;

			lpObj->X = x;
			lpObj->Y = y;

			lpObj->TX = lpObj->X;
			lpObj->TY = lpObj->Y;

			CreateFrustrum(lpObj->X, lpObj->Y, aIndex);

			lpObj->m_State = 1;
			lpObj->PathStartEnd = 0;
		}
		else if (lpObj->Type == OBJ_MONSTER)
		{
			lpObj->TX = lpObj->X;
			lpObj->TY = lpObj->Y;

			CreateFrustrum(lpObj->X, lpObj->Y, aIndex);

			gObjViewportListCreate(lpObj->m_Index);
			gObjViewportListProtocolCreate(lpObj);

			lpObj->Teleport = 0;
			lpObj->PathStartEnd = 0;
			lpObj->PathCur = 0;
			lpObj->PathCount = 0;
		}
		else
		{
			int x, y;

			if (lpObj->m_RecallMon >= 0)
			{
				x = lpObj->X;
				y = lpObj->Y;
			}
			else
			{
				x = lpObj->X + rand() % 6 - 3;
				y = lpObj->Y + rand() % 6 - 3;
			}

			lpObj->X = x;
			lpObj->Y = y;

			lpObj->TX = lpObj->X;
			lpObj->TY = lpObj->Y;

			if (lpObj->m_RecallMon >= 0)
			{
				gObjViewportListProtocolCreate(lpObj);
				lpObj->PathStartEnd = 0;
			}
		}
	}

	if (lpObj->RegenOk == 2 && lpObj->Type == OBJ_USER)
	{
		g_Log.Add("[gObjStateSetCreate] Regenok [%s][%s], %d", lpObj->AccountID, lpObj->Name, 2); // dump 1406840C9

		lpObj->m_State = 1;
		lpObj->RegenOk = 3;
		lpObj->X = lpObj->RegenMapX;
		lpObj->Y = lpObj->RegenMapY;
		lpObj->MapNumber = lpObj->RegenMapNumber;

		lpObj->TX = lpObj->X;
		lpObj->TY = lpObj->Y;

		gObjSetWalkCheckPosition(lpObj, lpObj->RegenMapX, lpObj->RegenMapY, lpObj->RegenMapNumber); // dump 140684131

		CreateFrustrum(lpObj->X, lpObj->Y, aIndex);

		if (DragonEvent->GetState() > 0)
		{
			if (DragonEvent->GetMapNumber() == lpObj->MapNumber)
			{
				GSProtocol.GCMapEventStateSend(lpObj->MapNumber, 1, 1);
			}
		}

		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
		{
			if (lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
			{
				GSProtocol.GCAnsCsNotifyStart(lpObj->m_Index, CASTLESIEGECHECKSTATE(g_CastleSiege.GetCastleState()));

				if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
				{
					g_CastleSiege.NotifySelfCsJoinSide(lpObj->m_Index);
					g_CastleSiege.NotifyCsSelfLeftTime(lpObj->m_Index);
				}
			}
		}

		gEledoradoEvent.CheckGoldDercon(lpObj->MapNumber);

		if (lpObj->MapNumber == MAP_INDEX_FEREA)
		{
			g_FereaBossZone.SendBossZoneStatus(lpObj->m_Index);

			LPPERIOD_BUFF_EFFECT_INFO lpPeriBuff = g_BuffEffectSlot.GetPeriodBuffInfo(BUFFTYPE_FEREA_PARTY_EXP_BUFF); // dump 140684203: the Ferea party buff inside Ferea

			if (lpPeriBuff != NULL)
			{
				gObjAddBuffEffect(lpObj, BUFFTYPE_FEREA_PARTY_EXP_BUFF, 0, lpPeriBuff->wEffectValue1, 0, lpPeriBuff->wEffectValue2, -10);
			}
		}
		else if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_FEREA_PARTY_EXP_BUFF) == TRUE) // dump 140684241: removed out of Ferea
		{
			gObjRemoveBuffEffect(lpObj, BUFFTYPE_FEREA_PARTY_EXP_BUFF);
		}

		if (lpObj->MapNumber == MAP_INDEX_URUK_MOUNTAIN)
		{
			GCUrukBossRoomAttrSendUser(lpObj->m_Index); // dump 140684268: Lord Silvester boss room state
		}

		if (lpObj->MapNumber == MAP_INDEX_DEVIAS && g_IceWindValley.GetState() == ICEWIND_STATE_PLAYING && g_IceWindValley.IsParticipant(lpObj) == true) // dump 14068426D
		{
			g_IceWindValley.SendTimer(lpObj);
		}
	}
}
// Local SDK split of S22 IGC.GameServer_R_dump.exe sub_1406842B0,
// user destination selection140684C0E..140686B4E. Existing event owners perform
// their cleanup; false keeps only this user's failed regen pending.
// Native normal-map dispatcher uses seven BC grades, five IT grades, Ferea
// gate511 and no Calmness273 override. Other event routing is retained.
bool gObjSetUserRegenPosition(LPOBJ lpObj)
{
	if (lpObj->KillerType == 3)
	{
		if (!g_NewPVP.IsDuel(*lpObj))
		{
			MapC[lpObj->MapNumber].GetRandomLengthPos(lpObj->X, lpObj->Y, 18);
		}
	}

	else if (lpObj->KillerType == 2)
	{
		int w_Type = 0;

		if (lpObj->m_PlayerData->lpGuild != 0)
		{
			if (lpObj->m_PlayerData->lpGuild->WarType == 1)
			{
				w_Type = 1;
			}
		}

		if (w_Type == 0)
		{
			MapC[lpObj->MapNumber].GetRandomLengthPos((short&)lpObj->X, (short&)lpObj->Y, 18);
		}
		else if (lpObj->m_PlayerData->lpGuild->WarState)
		{
			int BattleGroundIndex = lpObj->m_PlayerData->lpGuild->BattleGroundIndex;
			gBattleGetTeamPosition(BattleGroundIndex, lpObj->m_PlayerData->lpGuild->BattleTeamCode, (short&)lpObj->X, (short&)lpObj->Y);
		}
	}

	else if (g_LastManStanding.IsRegistered(lpObj->m_Index) == true && g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true) // dump gObjSetState
	{
		if (g_LastManStanding.KickCheck(lpObj->m_Index) == true)
		{
			short sX, sY, sLVL;
			BYTE btMAPNUM = lpObj->MapNumber, btDIR;

			if (gGateC.GetGate(LMS_GATE_TOWN, sX, sY, btMAPNUM, btDIR, sLVL) >= 0)
			{
				lpObj->MapNumber = btMAPNUM;
				lpObj->X = sX;
				lpObj->Y = sY;
			}
		}
		else
		{
			g_LastManStanding.RegenUser(lpObj->m_Index);
		}
	}

	else if (g_RegenSpawnZone.IsRegenMap(lpObj->MapNumber) == true) // RegenSpawnZone.xml
	{
		g_RegenSpawnZone.SetRegenPosition(lpObj);
	}

	else if (g_MapAttr.CheckUserRegen(lpObj->MapNumber) == true)
	{
	}

	else if (lpObj->MapNumber == MAP_INDEX_RORENCIA || lpObj->MapNumber == MAP_INDEX_DUNGEON)
	{
		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}
	else if (DS_MAP_RANGE(lpObj->MapNumber))
	{
		g_DevilSquare.DieProcDevilSquare(lpObj);

		short sX, sY, sLevel;
		BYTE btMap = lpObj->MapNumber, btDir;

		if (gGateC.GetGate(503, sX, sY, btMap, btDir, sLevel) >= 0)
		{
			lpObj->MapNumber = btMap;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}
	else if (lpObj->MapNumber == MAP_INDEX_ICARUS || lpObj->MapNumber == MAP_INDEX_RED_SMOKE_ICARUS)
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	else if (lpObj->MapNumber >= MAP_INDEX_BLOODCASTLE1 && lpObj->MapNumber <= MAP_INDEX_BLOODCASTLE7)
	{
		short sX, sY, sLevel;
		BYTE btMap = lpObj->MapNumber, btDir;

		if (gGateC.GetGate(503, sX, sY, btMap, btDir, sLevel) >= 0)
		{
			lpObj->MapNumber = btMap;
			lpObj->X = sX;
			lpObj->Y = sY;
		}
	}

	else if (CC_MAP_RANGE(lpObj->MapNumber) && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	else if (CC_MAP_RANGE(lpObj->MapNumber))
	{
		short sX, sY, sLevel;
		BYTE btMap = lpObj->MapNumber, btDir;

		if (gGateC.GetGate(503, sX, sY, btMap, btDir, sLevel) >= 0)
		{
			lpObj->MapNumber = btMap;
			lpObj->X = sX;
			lpObj->Y = sY;
		}

		// out of Chaos Castle: the guild buff level again (dump 140686A05, after the regen by the gate 503 of the dump)
		if (lpObj->m_PlayerData->GuildStatus >= 0)
		{
			GDReqGuildBuffInfo(lpObj->m_Index);
		}
	}
	else if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}
	else if (KALIMA_MAP_RANGE(lpObj->MapNumber))
	{
		lpObj->MapNumber = MAP_INDEX_DEVIAS;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}
	else if (lpObj->MapNumber == MAP_INDEX_AIDA)
	{
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	else if (lpObj->MapNumber == MAP_INDEX_BARRACKS || lpObj->MapNumber == MAP_INDEX_REFUGEE)
	{
		int mgt = 118;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;
		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_BATTLESOCCER && lpObj->IsInBattleGround == false)
	{
		int mgt = 50;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;
		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLEHUNTZONE)
	{
		int mgt = 106;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
	{
		int mgt;
		short x, y, level;

		if (!g_CsNPC_LifeStone.SetReSpawnUserXY(lpObj->m_Index))
		{
			mgt = 100;

			if (lpObj->m_btCsJoinSide == 1)
			{
				mgt = 105;
			}
			else
			{
				mgt = 100;
			}

			BYTE map = lpObj->MapNumber, dir;
			int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

			if (result >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}
		}
	}

	else if (lpObj->MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && lpObj->MapNumber <= MAP_INDEX_ILLUSIONTEMPLE5)
	{
		BYTE btTeam = g_IT_Event.GetUserTeam(lpObj->MapNumber, lpObj->m_Index);

		if (btTeam == 0xFF)
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}

		else if (btTeam == 0)
		{
			int mgt = lpObj->MapNumber + 103;
			short x, y, level;
			BYTE map = lpObj->MapNumber, dir;
			int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

			if (result >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}

			g_IT_Event.IllusionTempleUserDieRegen(lpObj); // dump 1406842B0 -> 1404C1FD0: protection while playing
		}

		else if (btTeam == 1)
		{
			int mgt = lpObj->MapNumber + 109;
			short x, y, level;
			BYTE map = lpObj->MapNumber, dir;
			int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

			if (result >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}

			g_IT_Event.IllusionTempleUserDieRegen(lpObj); // dump 1406842B0 -> 1404C1FD0: protection while playing
		}

		else
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}

		if (lpObj->m_nITR_RelicsTick > 0 || lpObj->m_wITR_NpcType > 0 || lpObj->m_byITR_StoneState != 99 || lpObj->m_bITR_RegisteringRelics == true || lpObj->m_bITR_GettingRelics == true)
		{
			g_IT_Event.CancleStoneState(lpObj->m_wITR_NpcType, lpObj->m_byITR_StoneState, lpObj->MapNumber);
			lpObj->m_nITR_RelicsTick = 0;
			lpObj->m_wITR_NpcType = 0;
			lpObj->m_byITR_StoneState = 99;
			lpObj->m_bITR_RegisteringRelics = 0;
			lpObj->m_bITR_GettingRelics = 0;
		}
	}
	else if (ITL_MAP_RANGE(lpObj->MapNumber))
	{
		BYTE btTeam = g_IllusionTempleLeagueEvent.GetUserTeam(lpObj->MapNumber, lpObj->m_Index);

		if (btTeam == 0xFF)
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}

		else if (btTeam == 0)
		{
			int mgt = lpObj->MapNumber + 348;
			short x, y, level;
			BYTE map = lpObj->MapNumber, dir;
			int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

			if (result >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}

			g_IllusionTempleLeagueEvent.IllusionTempleLeagueUserDieRegen(lpObj);
		}

		else if (btTeam == 1)
		{
			int mgt = lpObj->MapNumber + 350;
			short x, y, level;
			BYTE map = lpObj->MapNumber, dir;
			int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

			if (result >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}

			g_IllusionTempleLeagueEvent.IllusionTempleLeagueUserDieRegen(lpObj);
		}

		else
		{
			lpObj->MapNumber = MAP_INDEX_LORENMARKET;
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}

		if (lpObj->m_nITLRelicsTick > 0 || lpObj->m_wITLNpcType > 0 || lpObj->m_byStoneState != 99 || lpObj->m_bRegisteringRelics == true || lpObj->m_bGettingRelics == true)
		{
			g_IllusionTempleLeagueEvent.CancleStoneState(lpObj->m_wITLNpcType, lpObj->m_byStoneState, lpObj->MapNumber);
			lpObj->m_nITLRelicsTick = 0;
			lpObj->m_wITLNpcType = 0;
			lpObj->m_byStoneState = 99;
			lpObj->m_bRegisteringRelics = 0;
			lpObj->m_bGettingRelics = 0;
			lpObj->m_byEnterITLCount = 0;
			lpObj->m_bEnterCountLoad = false;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL || DSN_MAP_RANGE(lpObj->MapNumber)) // dump gObjSetState: 102 / 103..106 -> 79
	{
		lpObj->MapNumber = MAP_INDEX_LORENMARKET;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	else if (g_Labyrinth.IsLabyrinthMap(lpObj->MapNumber) == true) // dump 1406866A0: died in the labyrinth, it stays there (entrance zone after the regen)
	{
	}

	else if (g_4thClassQuest.IsQuestMap(lpObj->MapNumber) == true || g_5thClassQuest.IsQuestMap(lpObj->MapNumber) == true) // died in a class quest area: to its lobby
	{
		CClassQuestZone* lpZone = (g_4thClassQuest.IsQuestMap(lpObj->MapNumber) == true) ? (CClassQuestZone*)&g_4thClassQuest : (CClassQuestZone*)&g_5thClassQuest;

		lpZone->LeaveUser(lpObj->m_Index);

		BYTE btMapNumber = 0, dir;
		short x, y, level;
		int result = gGateC.GetGate(lpZone->GetMoveGate(), x, y, btMapNumber, dir, level);

		if (result >= 0)
		{
			lpObj->MapNumber = btMapNumber;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_FEREA)
	{
		BYTE btMapNumber = lpObj->MapNumber, dir;
		short x, y, level;
		int result = gGateC.GetGate(511, x, y, btMapNumber, dir, level);

		if (result >= 0)
		{
			lpObj->MapNumber = btMapNumber;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (IMPERIAL_MAP_RANGE(lpObj->MapNumber)) // dump gObjSetState: out of the instance, to the entrance
	{
		g_ImperialGuardian.LeaveUser(lpObj->m_Index);
		lpObj->m_PlayerData->m_iEventMapPoint = 0;

		BYTE btMapNumber = lpObj->MapNumber, dir;
		short x, y, level;
		int result = gGateC.GetGate(IG_ENTRANCE_GATE, x, y, btMapNumber, dir, level);

		if (result >= 0)
		{
			lpObj->MapNumber = btMapNumber;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_ARCA_WAR || lpObj->MapNumber == MAP_INDEX_DEBENTER_ARCA_WAR)
	{
		if (g_ArcaBattle.IsArcaBattleServer() == TRUE && g_AcheronGuardianEvent.GetProcState() == 1)
		{
			_tagPeriodBuffInfo BuffInfo;
			LPPERIOD_BUFF_EFFECT_INFO lpPeriBuff = g_BuffEffectSlot.GetPeriodBuffInfo(184);

			if (!lpPeriBuff)
			{
				return false;
			}

			if (gObjAddPeriodBuffEffect(lpObj, lpPeriBuff, lpPeriBuff->dwDuration) == TRUE)
			{
				BuffInfo.wBuffIndex = 184;
				BuffInfo.btEffectType1 = 20;
				BuffInfo.btEffectType2 = 0;
				BuffInfo.lDuration = lpPeriBuff->dwDuration;

				g_BuffEffect.RequestPeriodBuffInsert(lpObj, &BuffInfo);
				g_Log.Add("[ArcaBattle] ArcaBattle Die Penalty [%s][%s]", lpObj->AccountID, lpObj->Name);
			}
		}

		int mgt = 426;
		BYTE map = lpObj->MapNumber;
		BYTE dir;
		short x, y, level;
		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}
	else if (lpObj->MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE)
	{
		if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
		{
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}

		else
		{
			if (g_Crywolf.GetCrywolfState() == 4)
			{
				int mgt = 118;
				short x, y, level;
				BYTE map = lpObj->MapNumber, dir;

				int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

				if (result >= 0)
				{
					lpObj->MapNumber = map;
					lpObj->X = x;
					lpObj->Y = y;
				}
				else // 1st JMP
				{
					MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
				}
			}
			else // 2nd JMP
			{
				MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
			}
		}
	}

	else if (lpObj->MapNumber == BOSSBATTLE_MAP && g_BossBattleEvent.IsEventUser(lpObj->m_Index) == true) // dump gObjSetState
	{
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		if (gGateC.GetGate(BOSSBATTLE_ENTER_GATE, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level) >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == BOSSBATTLE_MAP) // dump 14068628E: out of the event, to Lorencia
	{
		lpObj->MapNumber = MAP_INDEX_RORENCIA;
		MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
	}

	else if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_KANTURU_BOSS)
	{
		int mgt = 137;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;
		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}

		g_KanturuBattleUserMng.DeleteUserData(lpObj->m_Index);
	}

	else if (lpObj->MapNumber == MAP_INDEX_KANTURU1)
	{
		int mgt = 138;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}
	else if (lpObj->MapNumber == MAP_INDEX_KANTURU2)
	{
		int mgt = 139;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}


	else if (lpObj->MapNumber == MAP_INDEX_RAKLION)
	{
		int mgt = 287;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_HATCHERY)
	{
		int mgt = 287;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
		g_RaklionBattleUserMng.DeleteUserData(lpObj->m_Index);
	}

	else if (DG_MAP_RANGE(lpObj->MapNumber))
	{
		g_Log.Add("[Doppelganger] UserDie MoveMap [%s][%s]",
				  lpObj->AccountID, lpObj->Name);

		g_DoppelGanger.UserLeave(lpObj, true); // dump gObjSetState 720208

		int mgt = DOPPELGANGER_GATE_EXIT;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_VULCAN)
	{
		int mgt = 294;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_KALRUTAN1 || lpObj->MapNumber == MAP_INDEX_KALRUTAN2)
	{
		int mgt = 335;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else if (lpObj->MapNumber == MAP_INDEX_ACHERON || lpObj->MapNumber == MAP_INDEX_DEBENTER || lpObj->MapNumber == MAP_INDEX_URUK_MOUNTAIN ||
			 lpObj->MapNumber == MAP_INDEX_NARS) // dump 140685AE6: 91 / 95 / 100 and Nars 110
	{
		int mgt = 417;
		short x, y, level;
		BYTE map = lpObj->MapNumber, dir;

		int result = gGateC.GetGate(mgt, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level);

		if (result >= 0)
		{
			lpObj->MapNumber = map;
			lpObj->X = x;
			lpObj->Y = y;
		}
	}

	else
	{
		// dump 140685B80..14068669B: the S22 maps respawn at their warp gate (Deep Dungeon 1..5 at 561..565), the others in
		// their own map; a death in the Swamp of Darkness also leaves the God of Darkness zone
		static const USER_REGEN_GATE s_RespawnGate[] =
			{
				{MAP_INDEX_NIXIES_LAKE, 522}, {MAP_INDEX_4TH_QUEST, 537}, {MAP_INDEX_SWAMP_OF_DARKNESS, 567}, {MAP_INDEX_KUBERA_MINE1, 591}, {MAP_INDEX_KUBERA_MINE2, 591}, {MAP_INDEX_KUBERA_MINE3, 591}, {MAP_INDEX_KUBERA_MINE4, 591}, {MAP_INDEX_KUBERA_MINE5, 591}, {MAP_INDEX_ABYSS_OF_ATLANS1, 617}, {MAP_INDEX_ABYSS_OF_ATLANS2, 618}, {MAP_INDEX_ABYSS_OF_ATLANS3, 619}, {MAP_INDEX_SCORCHED_CANYON, 620}, {MAP_INDEX_ARENIL_TEMPLE, 634}, {MAP_INDEX_ASHY_AIDA, 643}, {MAP_INDEX_OLD_KETHOTUM, 648}, {MAP_INDEX_BLAZE_KETHOTUM, 659}, {MAP_INDEX_KANTURU_UNDERGROUNDS, 670}, {MAP_INDEX_VOLCANO_IGNIS, 675}, {MAP_INDEX_BLOODY_TARKAN, 682}, {MAP_INDEX_TORMENTA_ISLAND, 694}, {MAP_INDEX_TWISTED_KARUTAN, 699}, {MAP_INDEX_KARDAMAHAL_UNDERGROUND_TEMPLE, 704}, {MAP_INDEX_SWAMP_OF_DESTRUCTION, 713}, {MAP_INDEX_AQUILAS_TEMPLE, 718}, {MAP_INDEX_RAKLION_OF_OBLIVION, 728}};

		int iRespawnGate = -1;

		if (lpObj->MapNumber >= MAP_INDEX_DEEP_DUNGEON1 && lpObj->MapNumber <= MAP_INDEX_DEEP_DUNGEON5)
		{
			iRespawnGate = lpObj->MapNumber + 445;
		}

		for (int i = 0; i < _countof(s_RespawnGate) && iRespawnGate == -1; i++)
		{
			if (s_RespawnGate[i].btMapNumber == lpObj->MapNumber)
			{
				iRespawnGate = s_RespawnGate[i].sGate;
			}
		}

		if (iRespawnGate == -1)
		{
			MapC[lpObj->MapNumber].GetMapPos(lpObj->MapNumber, (short&)lpObj->X, (short&)lpObj->Y);
		}
		else
		{
			bool bSwampOfDarkness = lpObj->MapNumber == MAP_INDEX_SWAMP_OF_DARKNESS;
			short x, y, level;
			BYTE map = lpObj->MapNumber, dir;

			if (gGateC.GetGate(iRespawnGate, (short&)x, (short&)y, (BYTE&)map, (BYTE&)dir, (short&)level) >= 0)
			{
				lpObj->MapNumber = map;
				lpObj->X = x;
				lpObj->Y = y;
			}

			if (bSwampOfDarkness == true && g_GodOfDarkness.IsZoneUser(lpObj->m_Index) == true) // dump 140685D52
			{
				g_GodOfDarkness.UserLeave(lpObj->m_Index);
			}
		}
	}

	return true;
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1406842B0:707 creation wait140684355..14068437F and707/918 terminal cleanup14068477D..1406847B2.
// Existing SDK field managers own their attr65 deletion; preserve unrelated Type comparisons/event regeneration. The separate Evolution State1 clock is not changed here.
// Local SDK clock integration of S22 sub_140697800/sub_140697B90: preserve the shared QWORD recovery clock producers without changing eligibility.
// S22 sub_1406842B0 destination selection is integrated below through its local
// split; C3:41:51 retains the exact48-byte body and original resource boundaries.
void gObjSetState()
{
	int n;
	LPOBJ lpObj;

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		lpObj = &gObj[n];

		if (lpObj->Connected > PLAYER_LOGGED)
		{
			if (lpObj->m_State == 1)
			{
				// Native140684355..14068437F: Illusion707 keeps its creation state until more than2000ms have passed.
				if (lpObj->Class != MONSTER_ILLUSION_OF_DARK_WIZARD || GetTickCount64() - lpObj->m_Disappear_Monster > 2000)
				{
					lpObj->m_State = 2;
				}
				if (lpObj->RegenOk == 3)
				{
					lpObj->RegenOk = 0;

					// dump 140684418: arrival of a MuQuest / GuideQuest move -> C1 F6:56 for each
					if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData != NULL)
					{
						if (lpObj->m_PlayerData->m_wMuQuestMove != 0)
						{
							GCQuestMoveArrived(lpObj->m_Index);
							lpObj->m_PlayerData->m_wMuQuestMove = 0;
						}

						if (lpObj->m_PlayerData->m_bGuideQuestMove == true)
						{
							GCQuestMoveArrived(lpObj->m_Index);
							lpObj->m_PlayerData->m_bGuideQuestMove = false;
						}
					}
				}
			}

			if (lpObj->Teleport == 3)
			{
				lpObj->Teleport = 0;
			}

			if (lpObj->DieRegen == 2)
			{
				if (lpObj->m_bGMSummon)
				{
					gObjDel(lpObj->m_Index);
					continue;
				}

				int mapnum = lpObj->MapNumber;
				int x = lpObj->X;
				int y = lpObj->Y;

				lpObj->m_bAttackerKilled = 0;

				if (DS_MAP_RANGE(lpObj->MapNumber))
				{
					if (lpObj->Type >= OBJ_MONSTER)
					{
						g_DevilSquare.gDevilSquareMonsterRegen(lpObj);
						continue;
					}
				}

				if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
				{
					if (lpObj->Type >= OBJ_MONSTER)
					{
						g_DevilSquareFinal.DSFMonsterRegen(lpObj);
						continue;
					}
				}

				if (DSN_MAP_RANGE(lpObj->MapNumber)) // dump gObjSetState
				{
					if (lpObj->Type >= OBJ_MONSTER)
					{
						g_DevilSquareNormal.DSNMonsterRegen(lpObj);
						continue;
					}
				}

				if (lpObj->m_iCurrentAI != 0 && lpObj->m_iRegenType != 0)
				{
					continue;
				}

				if (lpObj->MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE)
				{
					if (g_CrywolfSync.GetCrywolfState() == 3 && lpObj->Type >= OBJ_MONSTER)
					{
						continue;
					}
				}

				if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
				{
					if (lpObj->MapNumber == MAP_INDEX_KANTURU_BOSS && lpObj->Type == OBJ_MONSTER)
					{
						continue;
					}
				}

				if (lpObj->m_iCurrentAI != 0 && lpObj->m_iRegenType != 0)
				{
					continue;
				}

				if (lpObj->Type >= 586 && lpObj->Type <= 602)
				{
					if (g_ArcaBattle.IsArcaBattleServer() == TRUE)
					{
						continue;
					}
				}

				if (lpObj->Type >= 627 && lpObj->Type <= 641)
				{
					if (g_ArcaBattle.IsArcaBattleServer() == TRUE)
					{
						continue;
					}
				}

				if (lpObj->Type >= 504 && lpObj->Type <= 521)
				{
					continue;
				}

				if (lpObj->Type >= 523 && lpObj->Type <= 528)
				{
					continue;
				}

				if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpObj->Class) == true &&
					(lpObj->m_btEvoMonState == EVOMON_STATE_SPECIAL_MONSTER ||
					 (lpObj->m_btEvoMonState != EVOMON_STATE_LEVELUP && g_EvoMonRenewal.CheckAvailableRegenTime(lpObj->Class) == false)))
				{
					continue;
				}

				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if (lpObj->MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE)
					{
						if (g_CrywolfSync.GetCrywolfState() == 3)
						{
							if (lpObj->Type >= OBJ_MONSTER)
							{
								continue;
							}
						}
					}
				}

				if (lpObj->m_bIsInMonsterHerd != 0)
				{
					if (lpObj->m_lpMonsterHerd != 0)
					{
						lpObj->m_lpMonsterHerd->MonsterRegenAction(lpObj);
					}
					continue;
				}

				if (BC_MAP_RANGE(lpObj->MapNumber) && lpObj->Type >= OBJ_MONSTER)
				{
					int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpObj->MapNumber);

					if (lpObj->Type == OBJ_MONSTER)
					{
						if (lpObj->Class != 131 && BC_STATUE_RANGE(lpObj->Class - 132) == 0)
						{
							g_BloodCastle.ChangeMonsterState(iBridgeIndex, lpObj->m_Index);
						}

						else
						{
							gObjDel(lpObj->m_Index);
							continue;
						}
					}
				}

				if (lpObj->Class == 541 || lpObj->Class == 542)
				{
					g_DoppelGanger.DelTreasureBox(lpObj->m_Index, lpObj->Class);
					continue;
				}

				if (lpObj->m_Attribute == 60)
				{
					gObjDel(lpObj->m_Index);
					continue;
				}

				if (g_BlessingBoxEvent.IsBlessingBoxMonster(lpObj->Class) == true) // spawned once by the DataServer flag
				{
					gObjDel(lpObj->m_Index);
					continue;
				}

				if (g_GodOfDarkness.DeleteSummonMonster(lpObj->m_Index) == true) // Pet of Swamp summoned by the Swamp Monster
				{
					continue;
				}

				if (lpObj->Class >= 678 && lpObj->Class <= 680)
				{
					gObjDel(lpObj->m_Index);
					continue;
				}

				// Native14068477D..1406847B2: paired summons terminate through their owner's recall link, before normal regen.
				if (lpObj->Class == MONSTER_ILLUSION_OF_DARK_WIZARD || lpObj->Class == MONSTER_ILLUSION_AVATAR)
				{
					gObjMonsterCallKill(lpObj->m_RecallMon);
					continue;
				}

				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if (lpObj->m_Attribute == 61)
					{
						gObjDel(lpObj->m_Index);
						continue;
					}

					if (lpObj->m_Attribute == 62)
					{
						switch (lpObj->Class)
						{
							case 295:
							case 300:
							case 301:
							case 302:
							case 303:
								gObjDel(lpObj->m_Index);
								continue;
						}

						if (lpObj->m_dwLastCheckTick + 600000 < GetTickCount64())
						{
							gObjDel(lpObj->m_Index);
							continue;
						}
					}
				}

				if (lpObj->Type >= OBJ_MONSTER)
				{
					if (lpObj->Class == 287 || lpObj->Class == 286)
					{
						g_CsNPC_Mercenary.DeleteMercenary(lpObj->m_Index);
						gObjDel(lpObj->m_Index);
						continue;
					}
				}

				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if (lpObj->Type >= OBJ_MONSTER)
					{
						if (lpObj->Class == 278)
						{
							g_CsNPC_LifeStone.DeleteLifeStone(lpObj->m_Index);
							gObjDel(lpObj->m_Index);
							continue;
						}
					}
				}

				int State = 1;

				if (lpObj->Type >= OBJ_MONSTER)
				{
					if ((lpObj->Class >= 504 && lpObj->Class <= 521) || (lpObj->Class >= 523 && lpObj->Class <= 528))
					{
						State = 0;
						lpObj->Life = lpObj->MaxLife;
						lpObj->DieRegen = 0;
					}

					if (lpObj->Class >= 586 && lpObj->Class <= 602 && g_ArcaBattle.IsArcaBattleServer() == TRUE)
					{
						State = 0;
						lpObj->DieRegen = 0;
					}

					if (lpObj->Class >= 627 && lpObj->Class <= 641 && g_ArcaBattle.IsArcaBattleServer() == TRUE)
					{
						State = 0;
						lpObj->DieRegen = 0;
					}

					if (lpObj->Class >= 560 && lpObj->Class <= 561)
					{
						State = 0;
						lpObj->DieRegen = 0;
					}
				}

				PMSG_CHARREGEN pMsg{};

				if (State != 0)
				{
					lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
					lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
					lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;

					lpObj->Live = 1;

					gObjRemoveBuffEffect(lpObj, BUFFTYPE_POISON);
					gObjRemoveBuffEffect(lpObj, BUFFTYPE_FREEZE);
					gObjRemoveBuffEffect(lpObj, BUFFTYPE_STONE);

					lpObj->Teleport = 0;
					lpObj->m_ViewState = 0;

					for (int i = 0; i < MAX_SELF_DEFENSE; i++)
					{
						lpObj->SelfDefenseTime[i] = 0;
					}

					gObjTimeCheckSelfDefense(lpObj);

					gObjClearBuffEffect(lpObj, CLEAR_TYPE_NON_PCS_ITEM_EFFECT);
					gObjClearViewport(lpObj);

					if (g_ConfigRead.data.common.GensPvPProtection == true) // dump 140684B63: revived, out of the fight
					{
						gObjGensCombatEnd(lpObj, false);
					}

					if (lpObj->Type == OBJ_USER)
					{
						g_HuntPointSystem.UserRegen(lpObj->m_Index); // dump 1402CBC50

						if (g_iUseCharacterAutoRecuperationSystem != 0 && lpObj->Level <= g_iCharacterRecuperationMaxLevel)
						{
							lpObj->m_iAutoRecuperationTime = GetTickCount64();
						}
						else
						{
							lpObj->m_iAutoRecuperationTime = 0;
						}

						lpObj->dwShieldAutoRefillTimer = GetTickCount64();

						if (lpObj->m_PlayerData->ISBOT == false && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
						{
							gDarkSpirit[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].SetMode(CDarkSpirit::ePetItem_Mode::PetItem_Mode_Normal, -1);
						}

						if (gObjSetUserRegenPosition(lpObj) == false)
						{
							continue;
						}
						g_MuHelperPlus.UserRegen(lpObj); // death count / SafeZoneGate of the MuHelper Plus

						// dump 140687235: a party member respawns while the leader runs the MuHelper Plus, the leader calls the party to
						// his position (CGPartyHelperMoveRequest 14061EC60 -> GDReqPartySummon)
						if (lpObj->PartyNumber >= 0 && gParty.IsParty(lpObj->PartyNumber) == TRUE &&
							gParty.Isleader(lpObj->PartyNumber, lpObj->m_Index, lpObj->DBNumber) == FALSE)
						{
							int iLeader = gParty.m_PartyS[lpObj->PartyNumber].Number[0];

							if (ObjectMaxRange(iLeader) == true && gObjIsConnectedGP(iLeader) == TRUE)
							{
								LPOBJ lpLeader = &gObj[iLeader];

								if (lpLeader->m_PlayerData->m_iMuHelperPlusState == MUHELPERPLUS_STATE_RUNNING &&
									gParty.Isleader(lpLeader->PartyNumber, iLeader, lpLeader->DBNumber) != FALSE)
								{
									GDReqPartySummon(iLeader, lpLeader->MapNumber, (BYTE)lpLeader->X, (BYTE)lpLeader->Y);
								}
							}
						}

						short m_Result = g_MapServerManager.CheckMoveMapSvr(lpObj->m_Index, lpObj->MapNumber, lpObj->m_sPrevMapSvrCode, lpObj->m_wMapSvrMoveData);

						if (IsInstanceSystemServer() == TRUE && (IsLabyrinthInstanceMap(lpObj->MapNumber) == true ||
																 Is4thQuestInstanceMap(lpObj->MapNumber) == true || IsGaionInstanceMap(lpObj->MapNumber) == true)) // dump 140686B78: no server move from these instances
						{
							m_Result = g_ConfigRead.server.GetGameServerCode();
						}

						if (m_Result != g_ConfigRead.server.GetGameServerCode())
						{
							if (m_Result == -1)
							{
								g_Log.AddC(TColor::Red, "[MapServerMng] Map Server Move Fail : CheckMoveMapSvr() == -1 [%s][%s] (%d)", lpObj->AccountID, lpObj->Name, lpObj->m_Index);
								continue;
							}

							int _map = lpObj->MapNumber;
							int _x = lpObj->X;
							int _y = lpObj->Y;

							lpObj->MapNumber = mapnum;
							lpObj->X = x;
							lpObj->Y = y;

							GJReqMapSvrMove(lpObj->m_Index, m_Result, _map, _x, _y);
							g_Log.Add("[MapServerMng] Request to Move Map Server : (%d) - [%s][%s] (%d)", m_Result, lpObj->AccountID, lpObj->Name, lpObj->m_Index);
							continue;
						}

						lpObj->TX = lpObj->X;
						lpObj->TY = lpObj->Y;

						CreateFrustrum(lpObj->X, lpObj->Y, n);

						memset(&pMsg, 0, sizeof(pMsg));
						pMsg.h.c = 0xC3;
						pMsg.h.headcode = S2C_CHARACTER;
						pMsg.h.size = sizeof(pMsg);
						pMsg.h.subcode = S2C_CHARACTER_REGEN;
						pMsg.Dir = lpObj->Dir;
						pMsg.MapX = lpObj->X;
						pMsg.MapY = lpObj->Y;
						pMsg.Life = lpObj->Life;
						pMsg.Mana = lpObj->Mana;
						UINT64 Experience = lpObj->m_PlayerData->Experience;

						if (g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) == TRUE)
						{
							Experience = lpObj->m_PlayerData->MasterExperience;
						}

						pMsg.ExpHHH = SET_NUMBERH(SET_NUMBERHW(HIDWORD(Experience)));
						pMsg.ExpHHL = SET_NUMBERL(SET_NUMBERHW(HIDWORD(Experience)));
						pMsg.ExpHLH = SET_NUMBERH(SET_NUMBERLW(HIDWORD(Experience)));
						pMsg.ExpHLL = SET_NUMBERL(SET_NUMBERLW(HIDWORD(Experience)));
						pMsg.ExpLHH = SET_NUMBERH(SET_NUMBERHW(LODWORD(Experience)));
						pMsg.ExpLHL = SET_NUMBERL(SET_NUMBERHW(LODWORD(Experience)));
						pMsg.ExpLLH = SET_NUMBERH(SET_NUMBERLW(LODWORD(Experience)));
						pMsg.ExpLLL = SET_NUMBERL(SET_NUMBERLW(LODWORD(Experience)));

						pMsg.MapNumber = GetClientMapNumber(lpObj->MapNumber);
						pMsg.Money = lpObj->m_PlayerData->Money;
						pMsg.wShield = lpObj->iShield;
						pMsg.BP = lpObj->BP;

						pMsg.IGCLife = lpObj->Life;
						pMsg.IGCMana = lpObj->Mana;
						pMsg.IGCShield = lpObj->iShield;
						pMsg.IGCBP = lpObj->BP;

						lpObj->PathCount = 0;
						gObjSetWalkCheckPosition(lpObj, lpObj->X, lpObj->Y, lpObj->MapNumber); // dump 140686DF9

						IOCP.DataSend(n, (unsigned char*)&pMsg, pMsg.h.size);

						gObjViewportListProtocolCreate(lpObj);

						g_SendNPCInfo.SendNpcCoordinate(lpObj->m_Index, lpObj->MapNumber, 0);
						g_SendNPCInfo.SendPortalCoordinate(lpObj->m_Index, lpObj->MapNumber);
						GCSendExpBonusInfo(lpObj->m_Index); // dump 140686E6C: C2 FA:1A exp breakdown

						if (DragonEvent->GetState())
						{
							if (DragonEvent->GetMapNumber() == lpObj->MapNumber)
							{
								GSProtocol.GCMapEventStateSend(lpObj->MapNumber, 1, 1);
							}
						}

						gEledoradoEvent.CheckGoldDercon(lpObj->MapNumber);

						// dump 140686EAB: EGSetBonus [SetBonus] enabled and a score above 0, its buff 97 mark again after the regen
						if (g_EGSetBonus.IsSetBonusEnabled() == true && lpObj->m_PlayerData->m_iEGSetBonusScore > 0)
						{
							gObjAddBuffEffect(lpObj, BUFFTYPE_SANTA_LUCKY, 0, 0, 0, 0, -10);
						}

						if (lpObj->m_PlayerData->m_sGuildBuffLevel > 0) // dump 140686EF7: the guild buff mark again after the regen
						{
							gObjAddBuffEffect(lpObj, BUFFTYPE_GUILD_BUFF, 0, 0, 0, 0, -10);
						}

						if (g_CustomBuffSystem.IsEnabled() == true && lpObj->m_PlayerData->m_iCustomBuffRange >= 0) // dump 140686F3B
						{
							gObjAddBuffEffect(lpObj, BUFFTYPE_MUBLUE_MINIMUMVITALITY, 0, 0, 0, 0, -10);
						}

						if (lpObj->MapNumber == MAP_INDEX_FEREA)
						{
							g_FereaBossZone.SendToUserBossZoneDoorBlockInfo(lpObj->m_Index);
						}

						if (g_DevilSquareFinal.m_bEVENT_ENABLE == TRUE && lpObj->MapNumber == MAP_INDEX_LORENMARKET &&
							g_DevilSquareFinal.m_nDSF_TYPE != 0 && g_DevilSquareFinal.m_nUserCount == 0)
						{
							g_DevilSquareFinal.SendDSFResult(lpObj->m_Index);
						}

						if (lpObj->Authority == 32) // season4 add-on
						{
							gObjAddBuffEffect(lpObj, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
						}

						// dump 140686FF6: Common.ini [SwitchUI] Enable and IsFree, the free switch scroll buff again after the regen
						if (g_ConfigRead.data.common.SwitchUIEnable == true && g_ConfigRead.data.common.SwitchUIIsFree == true &&
							gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_SWITCH_SCROLL) == false)
						{
							gObjAddBuffEffect(lpObj, BUFFTYPE_SWITCH_SCROLL, 0, 0, 0, 0, -10);
						}

						if (IsInstanceSystemServer() == TRUE && IsLabyrinthInstanceMap(lpObj->MapNumber) == true) // dump 140687049: to the entrance zone of its path
						{
							LabyrinthInfo* lpLabInfo = &lpObj->m_PlayerData->m_LabyrinthInfo;
							int nZoneNumber = -1;

							g_Labyrinth.FindEntranceZone(lpLabInfo->m_nConfigNum, nZoneNumber);
							g_Labyrinth.MoveLabyrinthZone(lpObj->m_Index, lpLabInfo->m_nConfigNum, nZoneNumber);
							g_Labyrinth.SendCurrentZoneMissionInfo(lpObj->m_Index, nZoneNumber);
							g_Labyrinth.SendZonePath(lpObj->m_Index);
						}

						if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE)
						{
							GSProtocol.GCAnsCsNotifyStart(lpObj->m_Index, CASTLESIEGEREADY(g_CastleSiege.GetCastleState()));

							if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
							{
								g_CastleSiege.NotifySelfCsJoinSide(lpObj->m_Index);
								g_CastleSiege.NotifyCsSelfLeftTime(lpObj->m_Index);
							}
						}

						LuaPlugin_OnPlayerRespawn(lpObj->m_Index); // Plugins\LuaAPI (dump gObjSetState, lambda bc780a13)
					}
					else
					{
						if (gObjMonsterRegen(lpObj) == 0)
						{
							continue;
						}

						CreateFrustrum(lpObj->X, lpObj->Y, n);
						LuaPlugin_OnMonsterRespawn(lpObj->m_Index); // Plugins\LuaAPI (dump gObjSetState, lambda adcb2c34)

						if (IT_MAP_RANGE(lpObj->MapNumber) && lpObj->Class == 380)
						{
							g_Log.Add("[Illusion Temple] (%d) Status Regen OK (%d: %d/%d)",
									  lpObj->MapNumber - 44, lpObj->MapNumber,
									  lpObj->X, lpObj->Y);
						}
					}

					lpObj->DieRegen = 0;
					lpObj->m_State = 1;
				}
			}
		}
	}

	for (int n = 0; n < MAX_MAP_SLOT; n++)
	{
		MapC[n].StateSetDestroy();
	}

	// dump 140687419: the instance maps once a second here (viewport timer), not in TimerProcQueue
	if (g_ConfigRead.server.GetServerType() == SERVER_INSTANCE && g_InstanceSystemMgr != NULL)
	{
		g_InstanceSystemMgr->StateSetInstanceMap(); // dump 140687422
	}
}

// S22 dump 1406A3980 (gObjSecondProc after the Bond check): exclusive equipment buffs of the Light Wizard and the Lemuria Mage.
// Light Wizard: pentagram (12,208) / (12,209) / (12,214) -> buff 376, staff (5,11) in either hand -> buff 384.
// Lemuria Mage: pentagram (12,307) -> buff 376. The buff is added (no options, duration -10 = permanent) when missing and removed
// when the item is gone, recalculating the character after each change.
static void gObjExclusiveEquipBuffSet(LPOBJ lpObj, int iBuffIndex, bool bEquipped)
{
	if (bEquipped == true)
	{
		if (gObjCheckUsedBuffEffect(lpObj, iBuffIndex) == TRUE)
		{
			return;
		}

		gObjAddBuffEffect(lpObj, iBuffIndex, 0, 0, 0, 0, -10);
	}
	else
	{
		if (gObjCheckUsedBuffEffect(lpObj, iBuffIndex) != TRUE)
		{
			return;
		}

		gObjRemoveBuffEffect(lpObj, iBuffIndex);
	}

	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
}

void gObjExclusiveEquipBuffProc(LPOBJ lpObj)
{
	if (gObjIsConnected(lpObj) == FALSE)
	{
		return;
	}

	int iPentagram = lpObj->pInventory[INVENTORY_PENTAGRAM].m_Type;

	if (lpObj->Class == CLASS_LIGHTWIZARD)
	{
		bool bPentagram = (iPentagram == ITEMGET(12,208) || iPentagram == ITEMGET(12,209) || iPentagram == ITEMGET(12,214));
		bool bWeapon = (lpObj->pInventory[0].m_Type == ITEMGET(5,11) || lpObj->pInventory[1].m_Type == ITEMGET(5,11));

		gObjExclusiveEquipBuffSet(lpObj, BUFFTYPE_EXCLUSIVE_EQUIPMENT_ADDITIONAL_EFFECT_PENTAGRAM, bPentagram);
		gObjExclusiveEquipBuffSet(lpObj, BUFFTYPE_EXCLUSIVE_EQUIPMENT_ADDITIONAL_EFFECT_WEAPON, bWeapon);
	}
	else if (lpObj->Class == CLASS_LEMURIAMAGE)
	{
		gObjExclusiveEquipBuffSet(lpObj, BUFFTYPE_EXCLUSIVE_EQUIPMENT_ADDITIONAL_EFFECT_PENTAGRAM, iPentagram == ITEMGET(12,307));
	}
}

// dump 1406A8080: the play time left on a ManualPlay server, Lang 876 with hours and minutes (the dump formats it into a 32 byte
// buffer, the text is longer)
void gObjManualPlayTimeNotice(LPOBJ lpObj)
{
	if (lpObj->Connected < PLAYER_LOGGED)
	{
		return;
	}

	INT64 i64Minutes = 0;

	if (lpObj->m_i64ManualPlayTime <= g_ConfigRead.data.common.ManualPlayMaxTime)
	{
		i64Minutes = (g_ConfigRead.data.common.ManualPlayMaxTime - lpObj->m_i64ManualPlayTime) / 60;
	}

	char szMsg[256];
	sprintf_s(szMsg, Lang.GetText(lpObj->m_iLangID, 876), (int)(i64Minutes / 60), (int)(i64Minutes % 60));
	GSProtocol.GCServerMsgStringSend(szMsg, lpObj->m_Index, 1);
}

// dump 1406A8180: a safe zone cell outside the event maps (Devil Square, Blood / Chaos Castle, Kanturu boss, Illusion Temple, the
// Boss Battle map), where a ManualPlay server does not count the play time
static bool gObjIsManualPlayRestArea(int iMapNumber, int x, int y)
{
	if (iMapNumber < MAP_INDEX_BLOODCASTLE1)
	{
		if (iMapNumber == MAP_INDEX_DEVILSQUARE)
		{
			return false;
		}
	}

	else if (iMapNumber <= MAP_INDEX_CHAOSCASTLE6 || iMapNumber == MAP_INDEX_CHAOSCASTLE7 || iMapNumber == MAP_INDEX_DEVILSQUARE2)
	{
		return false;
	}

	if (iMapNumber == MAP_INDEX_KANTURU_BOSS || (iMapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && iMapNumber <= MAP_INDEX_ILLUSIONTEMPLE5) ||
		iMapNumber == MAP_INDEX_ILLUSIONTEMPLE7 || iMapNumber == MAP_INDEX_ILLUSIONTEMPLE8 || iMapNumber == MAP_INDEX_BOSS_BATTLE)
	{
		return false;
	}

	return (MapC[iMapNumber].GetAttr(x, y) & 1) != 0;
}

// dump gObjSecondProc 140539A30 (ManualPlay server): the play time of the logged accounts, counted by the second except for a GM
// or a player in a rest area; BF:53 and EE:01 every 10 minutes, Lang 877 with 5 minutes left, Lang 878 and out to the server
// select at MaxPlayTime. The day change to ResetDayOfWeek clears every play time the next second
static void gObjManualPlayTimeProc()
{
	static bool s_bReset = false;	// byte_142B256F0
	static int s_iDay = 0;	// dword_142B256F4

	if (g_ConfigRead.server.GetServerEventType() != SERVER_EVENT_MANUALPLAY)
	{
		return;
	}

	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		LPOBJ lpObj = &gObj[n];

		if (lpObj->Connected < PLAYER_LOGGED || lpObj->m_bManualPlayTimeLoaded != true)
		{
			continue;
		}

		if (s_bReset == true)
		{
			lpObj->m_i64ManualPlayTime = 0;
			lpObj->m_ui64ManualPlayTick = GetTickCount64();
			lpObj->m_bManualPlayTimeWarned = false;
			lpObj->m_bManualPlayTimeOut = false;
			GSProtocol.GCManualPlayTimeSend(n);
			continue;
		}

		if (GetTickCount64() - lpObj->m_ui64ManualPlaySaveTick > 600000)
		{
			lpObj->m_ui64ManualPlaySaveTick = GetTickCount64();
			GSProtocol.GCManualPlayTimeSend(n);
			GDReqManualPlayTimeSave(lpObj);
		}

		if (lpObj->Connected == PLAYER_PLAYING && (lpObj->Authority == 32 || gObjIsManualPlayRestArea(lpObj->MapNumber, lpObj->X, lpObj->Y) == true))
		{
			lpObj->m_ui64ManualPlayTick = GetTickCount64();
			continue;
		}

		ULONGLONG ui64Seconds = (GetTickCount64() - lpObj->m_ui64ManualPlayTick) / 1000;

		if (ui64Seconds != 0)
		{
			lpObj->m_ui64ManualPlayTick += 1000 * ui64Seconds;
			lpObj->m_i64ManualPlayTime += ui64Seconds;
		}

		if ((UINT64)(g_ConfigRead.data.common.ManualPlayMaxTime - lpObj->m_i64ManualPlayTime) <= 300 && lpObj->m_bManualPlayTimeWarned == false)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 877), n, 1);
			lpObj->m_bManualPlayTimeWarned = true;
		}

		if (lpObj->m_i64ManualPlayTime < g_ConfigRead.data.common.ManualPlayMaxTime || lpObj->m_bManualPlayTimeOut == true)
		{
			continue;
		}

		g_Log.Add("[ManualPlayServer][Timer] User Play Time out %s, (%I64d)", lpObj->AccountID, lpObj->m_i64ManualPlayTime);
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 878), n, 1);
		lpObj->m_bManualPlayTimeOut = true;
		gObjCloseSet(n, 2);

		if (lpObj->Connected < PLAYER_PLAYING)
		{
			GDReqManualPlayTimeSave(lpObj);
		}
	}

	s_bReset = false;

	time_t tNow = time(NULL);
	tm tmNow;

	if (localtime_s(&tmNow, &tNow) == 0 && s_iDay != tmNow.tm_wday + 1)
	{
		s_iDay = tmNow.tm_wday + 1;

		if (s_iDay == g_ConfigRead.data.common.ManualPlayResetDayOfWeek)
		{
			s_bReset = true;
		}
	}
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_140687460, 140687D73..140687E44 only: expire the Illusion707 produced by14051F7A0.
// Existing SDK callbacks, queue order and unrelated clock consumers remain their own scoped integrations; the death-state cleanup is a coordinated dependency.
void gObjSecondProc()
{
	if (CharSaveLog == NULL)
	{
		CharSaveLog = new CLogToFile("CHAR_SAVE_LOG", g_ConfigRead.server.GetUserSaveLogPath(), g_ConfigRead.server.GetLogMaxFileSize(),
									 g_ConfigRead.server.IsLogChannelCreate(LOG_CHANNEL_CHARSAVE));
	}

	if (gDisconnect == 1)
	{
		return;
	}

	LPOBJ lpObj;

	for (int n = 0; n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		lpObj = &gObj[n];

		if (!ObjectMaxRange(lpObj->m_Index))
		{
			gObjDel(n);
			continue;
		}

		if (lpObj->Connected > PLAYER_LOGGED)
		{
			if (lpObj->m_bMapSvrMoveQuit == 1)
			{
				if (GetTickCount() - lpObj->m_dwMapSvrQuitTick > 30000)
				{
					gObjDel(lpObj->m_Index);
					continue;
				}
			}

			gObjSkillUseProc(lpObj);
			gObjCheckBuffEffectList(lpObj);

			if (lpObj->Type == OBJ_USER)
			{
				g_EvoMonRenewal.UserSecondProc(lpObj);
				g_ResetSystem.CheckAutoResetTime(lpObj); // dump gObjSecondProc -> 14047B290
				g_CMuunSystem.CheckMuunItemPeriodData(lpObj);
				g_GremoryCase.CheckGCPeriodProc(lpObj); // dump 14068758D
				g_KillCountMng.Run(lpObj);
				g_BondSkill.SecondProc(lpObj);		 // dump 1406A2FF0 (Bond buffs 339..341)
				gObjExclusiveEquipBuffProc(lpObj);	 // dump 1406A3980 (LW / LM buffs 376 / 384)
				gObjUseSkill.LugardBuffCheck(lpObj); // dump 1406A8210
				g_IceWindValley.UserSecondProc(lpObj);

				// dump 1406876E4: an open personal store (or off-trade store) out of the zones it is allowed in is closed, text 804
				if (lpObj->m_PlayerData->m_bPStoreOpen == true && g_PersonalStore.CheckOffTradeZone(lpObj->m_Index, (lpObj->m_bOff == true) ? 1 : 0) == false)
				{
					MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 804));
					g_PersonalStore.CloseStore(lpObj->m_Index);
				}
			}

			if (lpObj->Type == OBJ_NPC && lpObj->Class == 229)
			{
				gQeustNpcTeleport.Run(n);
			}

			if (lpObj->Type == OBJ_NPC && lpObj->Class == 568)
			{
				gQuestExpNpcTeleport.Run(n);
			}

			if (lpObj->Type == OBJ_MONSTER)
			{
				if (lpObj->Class == 275 || lpObj->Class == 657) // Common.ini [Kundun]: Kundun and Gold Kundun
				{
					gObjRefillMonsterHP(lpObj, giKundunRefillHPSec);
				}

				if (g_SkillTree4th.IsMagicCircle(lpObj) == true)
				{
					g_SkillTree4th.MagicCircleProcess(lpObj);
					continue;
				}

				if (gObjUseSkill.IsLugardField(lpObj) == true)
				{
					gObjUseSkill.LugardFieldProcess(lpObj); // dump gObjSecondProc_2
					continue;
				}

				if (gObjUseSkill.IsUnleashMarvel(lpObj) == true)
				{
					gObjUseSkill.UnleashMarvelTimeout(lpObj); // dump gObjSecondProc_2
					continue;
				}

				if (gObjUseSkill.IsSummonerField(lpObj) == true)
				{
					gObjUseSkill.SummonerFieldProcess(lpObj); // dump gObjSecondProc_2 / 140682F80
					continue;
				}

				g_EvoMonRenewal.EvolutionMonsterSecondProc(lpObj);

				// S22 140687D73..140687E44: Illusion707 expires by its duration in seconds, without the attribute65 test of other fields.
				if (lpObj->Class == MONSTER_ILLUSION_OF_DARK_WIZARD && lpObj->Live == TRUE && GetTickCount64() - lpObj->m_Disappear_Monster > lpObj->m_SkillTime * 1000)
				{
					lpObj->Live = FALSE;
					lpObj->m_State = 4;
					lpObj->RegenTime = GetTickCount64();
					lpObj->DieRegen = 1;
					lpObj->PathCount = 0;
					lpObj->m_Disappear_Monster = 0;
					lpObj->Life = 0.0;

					GSProtocol.GCDiePlayerSend(lpObj, lpObj->m_Index, 0, 0);

					// Local SDK boundary: notify only a valid owner slot.
					if (ObjectMaxRange(lpObj->m_RecallMon) != FALSE)
					{
						GSProtocol.GCRecallMonLife(lpObj->m_RecallMon, 60, 0);
					}

					g_Log.Add("[MSrenewal][IllusionObj_Timeout] Class : [%d], Index : [%d], Map[%d], X[%d], Y[%d]", lpObj->Class, lpObj->m_Index, lpObj->MapNumber, lpObj->X, lpObj->Y);
				}

				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if (lpObj->Class == 283)
					{
						g_CsNPC_GuardianStatue.GuardianStatueAct(lpObj->m_Index);
						continue;
					}

					if (lpObj->Class == 278)
					{
						g_CsNPC_LifeStone.LifeStoneAct(lpObj->m_Index);
						continue;
					}
				}

				if (lpObj->Class == 285)
				{
					g_CsNPC_Guardian.GuardianAct(lpObj->m_Index);
					continue;
				}

				if (IsNewYearMonster(lpObj->Class) == true)
				{
					if (lpObj->Live == TRUE && GetTickCount() - lpObj->m_Disappear_NewYearMonster > 600000)
					{
						lpObj->Live = FALSE;
						lpObj->m_State = 4;
						lpObj->RegenTime = GetTickCount64();
						lpObj->DieRegen = 1;
						lpObj->PathCount = 0;
						lpObj->m_Disappear_NewYearMonster = 0;
						gObjDel(lpObj->m_Index);
					}
				}

				if (lpObj->Class == 653 || lpObj->Class == 654 || lpObj->Class == 655 || lpObj->Class == 656 || lpObj->Class == 657)
				{
					if (lpObj->Live == TRUE && GetTickCount64() - lpObj->m_Disappear_Monster > 1800000)
					{
						lpObj->Live = FALSE;
						lpObj->m_State = 4;
						lpObj->RegenTime = GetTickCount64();
						lpObj->DieRegen = 1;
						lpObj->PathCount = 0;
						lpObj->m_Disappear_Monster = 0;

						g_Log.Add("[ColossusEvent][GoldMonsterTimeout] MonsterClass : [%d], MonsterIndex : [%d], Map[%d], X[%d], Y[%d]",
								  lpObj->Class, lpObj->m_Index, lpObj->MapNumber, lpObj->X, lpObj->Y);

						gObjDel(lpObj->m_Index);
					}
				}

				if (lpObj->Class == 674 || lpObj->Class == 675 || lpObj->Class == 676 || lpObj->Class == 677)
				{
					if (lpObj->Live == TRUE && lpObj->m_Attribute == 60 && GetTickCount64() - lpObj->m_Disappear_Monster > 1800000)
					{
						lpObj->Live = FALSE;
						lpObj->m_State = 4;
						lpObj->RegenTime = GetTickCount64();
						lpObj->DieRegen = 1;
						lpObj->PathCount = 0;
						lpObj->m_Disappear_Monster = 0;

						g_Log.Add("[PetEvent][GoldMonsterTimeout] MonsterClass : [%d], MonsterIndex : [%d], Map[%d], X[%d], Y[%d]",
								  lpObj->Class, lpObj->m_Index, lpObj->MapNumber, lpObj->X, lpObj->Y);

						gObjDel(lpObj->m_Index);
					}
				}

				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if (lpObj->Class == 288)
					{
						g_CsNPC_CannonTower.CannonTowerAct(lpObj->m_Index);
						continue;
					}
					g_Crywolf.CrywolfMonsterAct(lpObj->m_Index);
				}
			}

			if (lpObj->Type == OBJ_NPC)
			{
				if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
				{
					if ((lpObj->Class < 204) ? FALSE : (lpObj->Class > 209) ? FALSE : TRUE)
					{
						g_Crywolf.CrywolfNpcAct(lpObj->m_Index);
					}

					if (lpObj->Class == 216)
					{
						g_CsNPC_CastleCrown.CastleCrownAct(lpObj->m_Index);
						continue;
					}

					if (CASTLE_CROWNSWITCH_CLASS_RANGE(lpObj->Class))
					{
						g_CsNPC_CastleCrownSwitch.CastleCrownSwitchAct(lpObj->m_Index);
						continue;
					}
				}

				if (lpObj->Class == 221 || lpObj->Class == 222)
				{
					g_CsNPC_Weapon.WeaponAct(lpObj->m_Index);
				}
			}

			if (lpObj->Type == OBJ_USER)
			{
				gObjManaPotionFill(lpObj);
				gObjRestPotionFill(lpObj);

				// gObjCheckXYMapTile(lpObj,3);

				if (lpObj->ChatLimitTime > 0)
				{
					lpObj->ChatLimitTimeSec++;

					if (lpObj->ChatLimitTimeSec > 60)
					{
						lpObj->ChatLimitTimeSec = 0;
						lpObj->ChatLimitTime--;

						if (lpObj->ChatLimitTime < 1)
						{
							lpObj->ChatLimitTime = 0;
							MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 49));
						}
					}
				}
				// dump 140539EB7: 5 seconds after FA:A5 the server sends FA:A7 and closes the socket itself; logged after 10 seconds
				if (lpObj->m_dwDCTimer > 0)
				{
					if ((GetTickCount64() - lpObj->m_dwDCTimer) > 5000)
					{
						GSProtocol.GCSendDisableReconnectSystem(lpObj->m_Index);
						IOCP.ResponErrorCloseClient(lpObj->m_Index);
					}

					if ((GetTickCount64() - lpObj->m_dwDCTimer) > 10000)
					{
						g_Log.AddC(TColor::Red, "(%d)[%s][%s][%s] User did not disconnect upon request. Modified client?", lpObj->m_Index, lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name);
					}
				}
				if (g_iUseCharacterAutoRecuperationSystem != 0)
				{
					if (lpObj->Level <= g_iCharacterRecuperationMaxLevel)
					{
						gProcessAutoRecuperation(lpObj);
					}
				}

				if (lpObj->Type == OBJ_USER)
				{
					gObjShieldAutoRefill(lpObj);
				}

				if (lpObj->Type == OBJ_USER && lpObj->m_LastTeleportTime > 0)
				{
					lpObj->m_LastTeleportTime--;
				}

				// dump 140688209: the gens fight ends GensPvPProtectionTime seconds after it started
				if (lpObj->Type == OBJ_USER && g_ConfigRead.data.common.GensPvPProtection == true && lpObj->m_PlayerData->m_ui64GensCombatTime != 0 &&
					GetTickCount64() - lpObj->m_PlayerData->m_ui64GensCombatTime > 1000ULL * g_ConfigRead.data.common.GensPvPProtectionTime)
				{
					gObjGensCombatEnd(lpObj, false);
				}

				if ((GetTickCount() - lpObj->m_PlayerData->PacketTime) > 1000)
				{
					lpObj->m_PlayerData->PacketsPerSecond = 0;
					lpObj->m_PlayerData->PacketTime = GetTickCount();
				}

				gObjDelayLifeCheck(n);
				gObjSecondDurDown(lpObj);

				if (lpObj->PartyNumber >= 0)
				{
					gParty.PartyMemberLifeSend(lpObj->PartyNumber);

					if (lpObj->Type == OBJ_USER)
					{
						if (lpObj->m_PlayerData->m_bSendMemberPos)
						{
							GSProtocol.GCPartyMemberPosition(n);
						}
					}
				}

				if (lpObj->m_ShopTime >= 1 && lpObj->m_ShopTime < 255)
				{
					lpObj->m_ShopTime++;
				}

				int BattleGround = 1;
				int m_BattleTimer = gCheckBattleGroundTimer();

				if ((lpObj->Authority & 2) == 2)
				{
					BattleGround = 0;
					GSProtocol.GCTimeViewSend(lpObj->m_Index, m_BattleTimer);
				}

				if ((lpObj->Penalty & 2) == 2)
				{
				}

				if (lpObj->MapNumber == MAP_INDEX_BATTLESOCCER && BattleGround == 1)
				{
					BattleGround = 1;

					if (lpObj->m_PlayerData->lpGuild != 0)
					{
						if (lpObj->m_PlayerData->lpGuild->WarState != 0)
						{
							int CheckBattleGround = gCheckBattleGround(lpObj);

							if (CheckBattleGround != lpObj->m_PlayerData->lpGuild->BattleGroundIndex)
							{
								if (lpObj->m_PlayerData->lpGuild->WarType == 1)
								{
									BattleGround = 0;
								}
								else
								{
									BattleGround = 0;
								}
							}
							else
							{
								BattleGround = 0;
							}
						}
					}
					else
					{
						BattleGround = 1;
					}

					if (BattleGround != 0)
					{
						int CheckBattleGround = gCheckBattleGround(lpObj);

						if (CheckBattleGround >= 0)
						{
							if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
							{
								gObjMoveGate(lpObj->m_Index, 333);
							}

							else
							{
								gObjMoveGate(lpObj->m_Index, 17);
							}
						}
					}
				}
			}
		}

		if (lpObj->Connected >= PLAYER_LOGGED &&
			lpObj->Type == OBJ_USER &&
			lpObj->CloseCount > 0)
		{
			if (lpObj->CloseCount == 1)
			{
				if (lpObj->CloseType == 1)
				{
					if (gObjGameClose(lpObj->m_Index) == 1)
					{
						GSProtocol.GCCloseMsgSend(lpObj->m_Index, 1);
						GJUpdateMatchDBUserCharacters(lpObj);
					}
				}
				else if (lpObj->CloseType == 0)
				{
					GSProtocol.GCCloseMsgSend(lpObj->m_Index, 0);
					IOCP.CloseClient(lpObj->m_Index);
				}
				else if (lpObj->CloseType == 2)
				{
					GSProtocol.GCCloseMsgSend(lpObj->m_Index, 2);
				}
			}
			else
			{
				char Msg[128];
				wsprintf(Msg, Lang.GetText(lpObj->m_iLangID, 29), lpObj->CloseCount - 1);
				GSProtocol.GCServerMsgStringSend(Msg, lpObj->m_Index, 1);
			}
			lpObj->CloseCount--;
		}
		if (lpObj->Connected > PLAYER_LOGGED &&
			lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false)
		{
			if (GetTickCount() - lpObj->AutoSaveTime > 600000)
			{
				GJSetCharacterInfo(lpObj, n, 0);
				lpObj->AutoSaveTime = GetTickCount();
			}

			if ((lpObj->Penalty & 2) == 2 && lpObj->ChatBlockTime > 0)
			{
				time_t currtime = time(NULL);

				if (currtime > lpObj->ChatBlockTime)
				{
					lpObj->PenaltyMask &= ~1;
					lpObj->Penalty &= ~2;
					lpObj->ChatBlockTime = 0;
				}
			}

			if (lpObj->m_PlayerData->AntiHackCheckTime > 0 && GetTickCount() - lpObj->m_PlayerData->AntiHackCheckTime > 180000 && lpObj->m_bOff == false)
			{
				g_Log.AddC(TColor::Red, "[%s][%s][%s][%s] AntiHack breach -> No response",
						   lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);

				AntiHackLog->Output("[%s][%s][%s][%s] AntiHack breach -> No response",
									lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);

				if (g_ConfigRead.antihack.AntiHackBreachDisconnectUser == true)
				{
					GSProtocol.GCSendDisableReconnect(lpObj->m_Index);
					// IOCP.CloseClient(lpObj->m_Index);
				}
			}

			if (g_ConfigRead.data.common.bHitHackDetection)
			{
				if (lpObj->m_PlayerData->dwLastHitHackTick > 0 && GetTickCount64() - lpObj->m_PlayerData->dwLastHitHackTick > 180000 && lpObj->m_bOff == false)
				{
					g_Log.AddC(TColor::Red, "[%s][%s][%s][%s] AntiHack breach #2 -> No response",
							   lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);

					if (g_ConfigRead.antihack.AntiHackBreachDisconnectUser == true)
					{
						GSProtocol.GCSendDisableReconnect(lpObj->m_Index);
						// IOCP.CloseClient(lpObj->m_Index);
					}
				}
			}

			if (g_ConfigRead.antihack.EnableFPSHackDetection == true) // FA:F0 reports (dump 140687460)
			{
				if (lpObj->m_PlayerData->dwLastFPSCheckTick > 0 && GetTickCount64() - lpObj->m_PlayerData->dwLastFPSCheckTick > 180000 && lpObj->m_bOff == false)
				{
					g_Log.AddC(TColor::Red, "[%s][%s][%s][%s] AntiHack breach #3 -> No response",
							   lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);

					if (g_ConfigRead.antihack.AntiHackBreachDisconnectUser == true)
					{
						GSProtocol.GCSendDisableReconnect(lpObj->m_Index);
					}
				}
			}

			if (lpObj->m_bOff == true && lpObj->m_bOffLevel == false) // dump gObjSecondProc 140687460: OffTrade MaxTime
			{
				if (g_ConfigRead.offtrade.MaxTime != -1 && lpObj->m_dwOffTime != 0 &&
					(INT64)(GetTickCount64() - lpObj->m_dwOffTime) >= (INT64)60000 * g_ConfigRead.offtrade.MaxTime)
				{
					g_Log.Add("[Off-Trade] (%s)(%s) Exceed Max Time of using OffTrade", lpObj->AccountID, lpObj->Name);
					GJSetCharacterInfo(lpObj, n, FALSE);
					lpObj->m_bOff = false;
					IOCP.CloseClient(n);
					gObjDel(n);
					continue;
				}
			}

			if (!lpObj->m_bOff)
			{
				gObjWalkSpeedCheck(n); // dump 1406A2640

				if (lpObj->CheckSumTime > 0 && GetTickCount() - lpObj->CheckSumTime > 3000)
				{
					// IOCP.CloseClient(n);
				}

				if (lpObj->CrcCheckTime > 0 && GetTickCount() - lpObj->CrcCheckTime > 30000)
				{
					g_Log.AddC(TColor::Red, "[CRC] [%s][%s] No response - DC", lpObj->AccountID, lpObj->Name);
					GSProtocol.GCSendDisableReconnect(n);
					// IOCP.CloseClient(n);
				}

				if (lpObj->AgiCheckTime > 0 && GetTickCount() - lpObj->AgiCheckTime > 180000)
				{
					if (g_ConfigRead.antihack.EnabledAgiCheck == true)
					{
						// IOCP.CloseClient(lpObj->m_Index);
					}

					else
					{
						lpObj->AgiCheckTime = GetTickCount();
					}
				}

				gObjInterfaceTimeCheck(lpObj);
				gObjTimeCheckSelfDefense(lpObj);
			}
		}

		if (lpObj->Connected == PLAYER_CONNECTED ||
			lpObj->Connected == PLAYER_LOGGED ||
			lpObj->Connected == PLAYER_PLAYING)
		{
			if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_bOff == false)
			{

				if (lpObj->Connected >= PLAYER_LOGGED)
				{
					if (GetTickCount64() - lpObj->ConnectCheckTime > 60000)
					{
						IOCP.ResponErrorCloseClient(n);
						g_Log.Add("Game working response error causes conclusion [%d][%s][%s][%s]", lpObj->m_Index, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
					}
				}
				else
				{
					if (GetTickCount64() - lpObj->ConnectCheckTime > 30000)
					{
						IOCP.ResponErrorCloseClient(n);
						g_Log.Add("Response error after connection causes conclusion [%d][%s][%s][%s]", lpObj->m_Index, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
					}
				}
			}

			if (lpObj->Connected == PLAYER_PLAYING && lpObj->Type == OBJ_USER) // dump 140683D70: guide quest objectives checked every second
			{
				// dump 1406889E8: the 60 s kill missions of a labyrinth zone (Labyrinth::Run before)
				if (IsInstanceSystemServer() == TRUE && IsLabyrinthInstanceMap(lpObj->MapNumber) == true)
				{
					g_Labyrinth.CheckPlayMission(n, 0, LAB_MISSION_TIME_LIMIT); // dump 140688A29
				}

				g_GuideQuest.LevelUp(n);
				g_GuideQuest.ClassicQuestChange(n);
				g_GuideQuest.ItemChange(n);
				g_HuntingRecord.MacroProc(n);	   // dump 140530900
				g_MuQuest.CheckRepeatCycle(lpObj); // dump 14045F8E0

				if (lpObj->m_PlayerData->m_MuBotEnable == true)
				{
					g_SeasonPassMng.MissionProgress(n, SEASONPASS_MISSION_MUHELPER, 1);
					g_Labyrinth.CheckPlayMission(n, 1, LAB_MISSION_HELPER_TIME); // dump 140530900
				}

				if (IsInstanceSystemServer() == TRUE && IsLabyrinthInstanceMap(lpObj->MapNumber) == true && g_Labyrinth.IsPlayLimitTime() == true &&
					lpObj->m_PlayerData->m_LabyrinthInfo.IsPlaying() == true) // dump 140688A59
				{
					g_Log.Add("[LABYRINTH] [%s][%s](%d) labyrinth is closed(play time limit). playing user is moved event map.", lpObj->AccountID, lpObj->Name, lpObj->MapNumber);
					gObjMoveGate(n, 503);
				}
			}

			if (lpObj->Connected == PLAYER_PLAYING && lpObj->Type == OBJ_USER &&
				lpObj->m_PlayerData->m_MuBotEnable == true)
			{
				if (GetTickCount() - lpObj->m_PlayerData->m_MuBotTick > 60000)
				{
					gObjMuBotPayForUse(lpObj);
				}
			}
		}
	}

	gObjManualPlayTimeProc();
}




// S22 IGC.GameServer_R_dump.exe sub_140688B50: mana and AG of the automatic recovery every 3 ticks, stopped by buff 240;
// the amounts come from CCharacterStatInfo GetManaRecovery (1405886B0) / GetAGRecovery (140588BF0), the ones the stat window shows
void gObjManaPotionFill(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE)
	{
		return;
	}

	lpObj->m_ManaFillCount++;

	if (lpObj->m_ManaFillCount <= 2)
	{
		return;
	}

	lpObj->m_ManaFillCount = 0;

	int ChangeMana = 0;
	double MaxMana = lpObj->MaxMana + lpObj->AddMana;

	if (MaxMana > lpObj->Mana)
	{
		float tmana = (float)lpObj->Mana + g_CharacterStatInfo.GetManaRecovery(lpObj);

		if (tmana > MaxMana)
		{
			tmana = (float)MaxMana;
		}

		lpObj->Mana = tmana;
		ChangeMana = 1;
	}

	int MaxBP = lpObj->MaxBP + lpObj->AddBP;

	if (lpObj->BP < MaxBP)
	{
		int CurBP = lpObj->BP + g_CharacterStatInfo.GetAGRecovery(lpObj);

		lpObj->BP = (CurBP > MaxBP) ? MaxBP : CurBP;
		ChangeMana = 1;
	}

	if (ChangeMana != 0)
	{
		GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 255, 0, lpObj->BP);
	}
}




// S22 IGC.GameServer_R_dump.exe sub_140688D40: resting = life every 5 ticks (GetLifeRecovery with m_Rest) and mana every tick;
// not resting = life every 7 ticks when GetLifeRecovery (1405886B0 / 140588850) gives an amount; then the SD and life potion fill.
// Defect of the original fixed: the resting mana started from Mana + AddMana (the +max bonus added on each tick), it starts from Mana
void gObjRestPotionFill(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (lpObj->m_Rest != 0)
	{
		lpObj->m_LifeFillCount++;

		if (lpObj->m_LifeFillCount > 4)
		{
			lpObj->m_LifeFillCount = 0;

			double MaxLife = lpObj->MaxLife + lpObj->AddLife;
			float tlife = (float)lpObj->Life + g_CharacterStatInfo.GetLifeRecovery(lpObj, lpObj->m_Rest);

			if (tlife > MaxLife)
			{
				tlife = (float)MaxLife;
			}

			lpObj->Life = tlife;

			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
		}

		double MaxMana = lpObj->MaxMana + lpObj->AddMana;
		float tmana = (float)lpObj->Mana + g_CharacterStatInfo.GetManaRecovery(lpObj);

		if (tmana > MaxMana)
		{
			tmana = (float)MaxMana;
		}

		lpObj->Mana = tmana;

		GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 255, 0, lpObj->BP);
	}

	else
	{
		float fLife = g_CharacterStatInfo.GetLifeRecovery(lpObj, 0);

		if (fLife != 0.0f)
		{
			lpObj->m_LifeFillCount++;

			if (lpObj->m_LifeFillCount > 6)
			{
				lpObj->m_LifeFillCount = 0;

				double MaxLife = lpObj->MaxLife + lpObj->AddLife;
				float tlife = (float)lpObj->Life + fLife;

				if (tlife > MaxLife)
				{
					tlife = (float)MaxLife;
				}

				lpObj->Life = tlife;

				GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
			}
		}
	}

	if(lpObj->iFillShield > 0)
	{
		int iFillSDPoint = 0;
		if(lpObj->iFillShieldCount <= 0)
		{
			lpObj->iFillShieldCount = 1;
		}

		iFillSDPoint = lpObj->iFillShieldMax / lpObj->iFillShieldCount;

		lpObj->iShield += iFillSDPoint;

		lpObj->iFillShield -= iFillSDPoint;

		if(lpObj->iFillShield < iFillSDPoint)
		{
			iFillSDPoint = lpObj->iFillShield;
			lpObj->iFillShield = 0;

			if(iFillSDPoint < 0)
			{
				iFillSDPoint = 0;
			}
		}

		if(lpObj->iShield > (lpObj->iMaxShield + lpObj->iAddShield))
		{
			lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;

			lpObj->iFillShield = 0;
			lpObj->iFillShieldMax = 0;
		}

		GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
	}

	if(lpObj->FillLife > 0)
	{
		float cur = lpObj->FillLifeMax * 34.0f / 100.0f;

		if(lpObj->FillLifeCount == 2)
		{
			cur = lpObj->FillLifeMax * 54.0f / 100.0f;
		}

		if(lpObj->FillLifeCount == 4)
		{
			cur = lpObj->FillLifeMax * 25.0f / 100.0f;
		}

		if(lpObj->FillLife < cur)
		{
			cur = lpObj->FillLife;
			lpObj->FillLife = 0;

			if(cur < 0)
			{
				cur = 0;
			}
		}
		else
		{
			lpObj->FillLife -= cur;
		}

		lpObj->Life += cur;

		if((lpObj->MaxLife + lpObj->AddLife) < lpObj->Life)
		{
			lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
			lpObj->FillLife = 0;
		}

		GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
	}
}




void gObjUseDrink(LPOBJ lpObj, int level)
{
	int time;

	if ( level == 2 )
	{
		time = 90;
		GSProtocol.GCItemUseSpecialTimeSend(lpObj->m_Index, 1, time);
		lpObj->m_SkillInfo.RemedyOfLoveEffect = 1;
		lpObj->m_SkillInfo.RemedyOfLoveTime = 90;
	}
	else if ( level == 1 )
	{
		time = 180;
		GSProtocol.GCItemUseSpecialTimeSend(lpObj->m_Index, 0, time);
	}
	else if ( level == 0x4D )
	{
		time = 60;
		GSProtocol.GCItemUseSpecialTimeSend(lpObj->m_Index, 2, time);
	}
	else
	{
		time = 80;
		GSProtocol.GCItemUseSpecialTimeSend(lpObj->m_Index, 0, time);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1406890E0; local correctness fixes are recorded in SessionFlow/CharacterLoad.
void gObjViewportListProtocolDestroy(LPOBJ lpObj)
{
	if (lpObj->Authority == 2 || ((lpObj->Authority & 0x20) != 0 && gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_INVISABLE) == TRUE))
	{
		return;
	}

	PMSG_VIEWPORTDESTROY pMsgDestroy{};
	BYTE sendBuf[255];
	int lOfs, count;
	count = 0;
	lOfs = 4;

	PBMSG_COUNT pCount{};
	PBMSG_COUNT2 pCount2{};

	pMsgDestroy.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsgDestroy.NumberL = SET_NUMBERL(lpObj->m_Index);

	memcpy(&sendBuf[lOfs], &pMsgDestroy, 2);

	lOfs += 2;
	count += 1;

	pCount.h.c = 0xC1;
	pCount.h.headcode = 0x14;
	pCount.h.size = lOfs;
	pCount.count = count;

	memcpy(sendBuf, &pCount, sizeof(pCount));

	if (count < 1)
	{
		return;
	}

	GSProtocol.MsgSendV2(lpObj, sendBuf, lOfs);
}

// S22 IGC.GameServer_R_dump.exe sub_140689170; local correctness fixes are recorded in SessionFlow/CharacterLoad.
void gObjViewportListProtocolCreate(LPOBJ lpObj)
{
	PMSG_VIEWPORTCREATE pMsgViewport{};
	PMSG_VIEWPORTCREATE_CHANGE pMsgChange{};
	PMSG_MONSTER_VIEWPORTCREATE pMsgMonster{};
	PMSG_CALLMONSTER_VIEWPORTCREATE pMsgSummon{};
	int n, tObjNum;
	BYTE sendBuf[5000];
	int lOfs, count, moncount;
	PWMSG_COUNT pwCount{};
	BYTE GuildInfoBuf[10000];
	int GuildInfoOfs = 0;

	count = 0;
	moncount = 0;
	int iViewportSize = 0;
	lOfs = sizeof(pwCount);

	int MVL = MAX_VIEWPORT;

	if (lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	if (lpObj->Type == OBJ_USER)
	{
		if (gObjIsChangeViewport(lpObj) == true) // dump 14069DCE0
		{
			pMsgChange.NumberH = HIBYTE(lpObj->m_Index);
			pMsgChange.NumberL = LOBYTE(lpObj->m_Index);

			pMsgChange.NumberH |= (0x01 << 7);

			pMsgChange.X = (BYTE)lpObj->X;
			pMsgChange.Y = (BYTE)lpObj->Y;
			pMsgChange.TX = (BYTE)lpObj->TX;
			pMsgChange.TY = (BYTE)lpObj->TY;
			pMsgChange.SkinH = HIBYTE(LOWORD(gObjGetViewSkin(lpObj))); // dump 14069DCB0
			pMsgChange.SkinL = LOBYTE(LOWORD(gObjGetViewSkin(lpObj)));
			if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_GM_MARK) == true)
			{
				gObjAddBuffEffect(lpObj, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
			}
			pMsgChange.DirAndPkLevel = lpObj->Dir << 4;

			if (lpObj->m_PlayerData->RegisterdLMS == 1 && g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true && g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)
			{
				pMsgChange.DirAndPkLevel |= (6 & 0x0F);
			}
			else
			{
				pMsgChange.DirAndPkLevel |= (lpObj->m_PK_Level & 0x0F);
			}

			pMsgChange.PentagramMainAttribute = lpObj->m_iPentagramMainAttribute;
			pMsgChange.MuunItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 0));
			pMsgChange.MuunItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 0));
			pMsgChange.MuunSubItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 1));
			pMsgChange.MuunSubItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 1));
			pMsgChange.MuunRideItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 2));
			pMsgChange.MuunRideItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 2));

			gObjViewportFill(pMsgChange, lpObj); // S22: muun levels, display pet, dark spirit, flags

			pMsgChange.LevelH = SET_NUMBERH(lpObj->Level);
			pMsgChange.LevelL = SET_NUMBERL(lpObj->Level);
			pMsgChange.MaxLifeHH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 24;
			pMsgChange.MaxLifeHL = (int)(lpObj->AddLife + lpObj->MaxLife) >> 8;
			pMsgChange.MaxLifeLH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 16;
			pMsgChange.MaxLifeLL = (int)(lpObj->AddLife + lpObj->MaxLife);
			pMsgChange.CurLifeHH = (int)lpObj->Life >> 24;
			pMsgChange.CurLifeHL = (int)lpObj->Life >> 8;
			pMsgChange.CurLifeLH = (int)lpObj->Life >> 16;
			pMsgChange.CurLifeLL = (int)lpObj->Life;

			gObjSetCharSetViewState(lpObj);

			gObjMakeViewportCharSetChange(pMsgChange.CharSet, lpObj);

			if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
			{
				memcpy(pMsgChange.Id, lpObj->m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
				pMsgChange.nServerCodeOfHomeWorld = lpObj->m_PlayerData->m_nServerCodeOfHomeWorld;
			}

			else
			{
				memcpy(pMsgChange.Id, lpObj->Name, MAX_ACCOUNT_LEN);
				pMsgChange.nServerCodeOfHomeWorld = 0;
			}

			if (pMsgChange.Id[0] == 0)
			{
				g_Log.Add("[UBF][gObjViewportListProtocolCreate][Name Setting Failed] (%d) ID : %s, Name: %s)",
						  lpObj->m_Index, lpObj->AccountID, lpObj->Name);
			}

			pMsgChange.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpObj, pMsgChange.BuffEffectList);

			memcpy((sendBuf + lOfs), (char *)&pMsgChange, VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE_CHANGE, iViewportSize));
			lOfs += VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE_CHANGE, iViewportSize);
			count++;

			if (count < 1)
			{
				return;
			}
			pwCount.h.headcode = 0x45;
		}
		else
		{
			pMsgViewport.NumberH = HIBYTE(lpObj->m_Index);
			pMsgViewport.NumberL = LOBYTE(lpObj->m_Index);

			gObjSetCharSetViewState(lpObj);

			if (lpObj->m_Change < 0)
			{
				lpObj->m_PlayerData->m_EnableUseChangeSkin = false;
			}

			else
			{
				if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_GM_MARK) == TRUE)
				{
					gObjAddBuffEffect(lpObj, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
				}
			}

			if (lpObj->m_State == 1)
			{
				if (!lpObj->Teleport)
				{
					pMsgViewport.NumberH |= (0x01 << 7);
				}
			}

			pMsgViewport.X = (BYTE)lpObj->X;
			pMsgViewport.Y = (BYTE)lpObj->Y;
			pMsgViewport.TX = (BYTE)lpObj->TX;
			pMsgViewport.TY = (BYTE)lpObj->TY;
			pMsgViewport.DirAndPkLevel = lpObj->Dir << 4;

			if (lpObj->m_PlayerData->RegisterdLMS == 1 && g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true && g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)
			{
				pMsgViewport.DirAndPkLevel |= (6 & 0x0F);
			}
			else
			{
				pMsgViewport.DirAndPkLevel |= (lpObj->m_PK_Level & 0x0F);
			}

			memcpy(pMsgViewport.CharSet, lpObj->CharSet, sizeof(pMsgViewport.CharSet));

			if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
			{
				memcpy(pMsgViewport.Id, lpObj->m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
				pMsgViewport.nServerCodeOfHomeWorld = lpObj->m_PlayerData->m_nServerCodeOfHomeWorld;
			}

			else
			{
				memcpy(pMsgViewport.Id, lpObj->Name, MAX_ACCOUNT_LEN);
				pMsgViewport.nServerCodeOfHomeWorld = 0;
			}

			if (pMsgViewport.Id[0] == 0)
			{
				g_Log.Add("[UBF][gObjViewportListProtocolCreate_2][Name Setting Failed] (%d) ID : %s, Name: %s)",
						  lpObj->m_Index, lpObj->AccountID, lpObj->Name);
			}

			pMsgViewport.PentagramMainAttribute = lpObj->m_iPentagramMainAttribute;
			pMsgViewport.MuunItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 0));
			pMsgViewport.MuunItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 0));
			pMsgViewport.MuunSubItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 1));
			pMsgViewport.MuunSubItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 1));
			pMsgViewport.MuunRideItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpObj, 2));
			pMsgViewport.MuunRideItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpObj, 2));

			gObjViewportFill(pMsgViewport, lpObj); // S22: muun levels, display pet, dark spirit, flags

			pMsgViewport.LevelH = SET_NUMBERH(lpObj->Level);
			pMsgViewport.LevelL = SET_NUMBERL(lpObj->Level);
			pMsgViewport.MaxLifeHH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 24;
			pMsgViewport.MaxLifeHL = (int)(lpObj->AddLife + lpObj->MaxLife) >> 8;
			pMsgViewport.MaxLifeLH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 16;
			pMsgViewport.MaxLifeLL = (int)(lpObj->AddLife + lpObj->MaxLife);
			pMsgViewport.CurLifeHH = (int)lpObj->Life >> 24;
			pMsgViewport.CurLifeHL = (int)lpObj->Life >> 8;
			pMsgViewport.CurLifeLH = (int)lpObj->Life >> 16;
			pMsgViewport.CurLifeLL = (int)lpObj->Life;
			pMsgViewport.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpObj, pMsgViewport.BuffEffectList);

			memcpy((sendBuf + lOfs), (char *)&pMsgViewport, VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE, iViewportSize));
			lOfs += VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE, iViewportSize);
			count++;

			if (count < 1)
			{
				return;
			}

			pwCount.h.headcode = 0x12;
		}

		pwCount.h.c = 0xC2;
		pwCount.h.sizeH = SET_NUMBERH(lOfs);
		pwCount.h.sizeL = SET_NUMBERL(lOfs);
		pwCount.count = count;

		memcpy(sendBuf, &pwCount, sizeof(pwCount));

		IOCP.DataSend(lpObj->m_Index, sendBuf, lOfs);

		if (lpObj->m_PlayerData->GuildNumber != 0 && lpObj->m_PlayerData->lpGuild != NULL)
		{
			GuildInfoOfs = 0;
			GuildInfoOfs = 5;

			PMSG_SIMPLE_GUILDVIEWPORT pGuild;

			pGuild.GuildNumber = lpObj->m_PlayerData->lpGuild->Number;
			pGuild.NumberH = SET_NUMBERH(lpObj->m_Index) & 0x7F;
			pGuild.NumberL = SET_NUMBERL(lpObj->m_Index);

			if (strcmp(lpObj->m_PlayerData->lpGuild->Names[0], lpObj->Name) == 0)
			{
				pGuild.NumberH |= 0x80;
			}

			pGuild.btGuildType = lpObj->m_PlayerData->lpGuild->btGuildType;
			pGuild.btGuildStatus = lpObj->m_PlayerData->GuildStatus;

			if (g_CastleSiegeSync.CheckCastleOwnerMember(lpObj->m_Index) == TRUE || // season 4 add-on
				g_CastleSiegeSync.CheckCastleOwnerUnionMember(lpObj->m_Index) == TRUE)
			{
				pGuild.btOwnerStatus = 1;
			}
			else
			{
				pGuild.btOwnerStatus = 0;
			}

			memcpy(&GuildInfoBuf[GuildInfoOfs], &pGuild, sizeof(pGuild));

			GuildInfoOfs += sizeof(pGuild);

			PMSG_SIMPLE_GUILDVIEWPORT_COUNT pwCount;

			pwCount.h.c = 0xC2;
			pwCount.h.headcode = 0x65;
			pwCount.h.sizeH = SET_NUMBERH(GuildInfoOfs);
			pwCount.h.sizeL = SET_NUMBERL(GuildInfoOfs);
			pwCount.Count = 1;

			memcpy(GuildInfoBuf, &pwCount, sizeof(pwCount));

			IOCP.DataSend(lpObj->m_Index, GuildInfoBuf, GuildInfoOfs);
		}

		g_GensSystem.SendGensInfo(lpObj);

		for (int n = 0; n < MVL; n++)
		{
			if (lpObj->VpPlayer2[n].state != 0)
			{
				tObjNum = lpObj->VpPlayer2[n].number;

				if (ObjectMaxRange(tObjNum) != FALSE)
				{
					if (lpObj->VpPlayer2[n].type == OBJ_USER)
					{
						IOCP.DataSend(tObjNum, sendBuf, lOfs);

						if (lpObj->m_PlayerData->GuildNumber != 0 && lpObj->m_PlayerData->lpGuild != NULL)
						{
							IOCP.DataSend(tObjNum, GuildInfoBuf, GuildInfoOfs);
						}
					}
				}
			}
		}

		g_GensSystem.GensViewportListProtocol(lpObj);
	}
	else
	{
		count = 0;

		if ((lpObj->m_RecallMon >= 0 && (lpObj->Class < 678 || lpObj->Class > 680) && lpObj->Class != CONFUSION_STONE_CLASS) || g_EvoMonRenewal.IsCallMonViewport(lpObj) == true)
		{
			pMsgSummon.NumberH = HIBYTE(lpObj->m_Index);
			pMsgSummon.NumberL = LOBYTE(lpObj->m_Index);
			if (lpObj->m_State == 1)
			{
				pMsgSummon.NumberH |= (0x01 << 7);
			}

			pMsgSummon.Type_HI = HIBYTE(lpObj->Class);
			pMsgSummon.Type_LO = LOBYTE(lpObj->Class);
			pMsgSummon.X = (BYTE)lpObj->X;
			pMsgSummon.Y = (BYTE)lpObj->Y;
			pMsgSummon.TX = (BYTE)lpObj->TX;
			pMsgSummon.TY = (BYTE)lpObj->TY;
			pMsgSummon.Path = lpObj->Dir << 4;
			pMsgSummon.PentagramMainAttribute = lpObj->m_iPentagramMainAttribute;
			memset(pMsgSummon.CharSet, 0, sizeof(pMsgSummon.CharSet));

			if (lpObj->Class == 707) // Native 140689E5F..140689E9B, Illusion of Dark Wizard.
			{
				memcpy(pMsgSummon.CharSet, lpObj->CharSet, sizeof(pMsgSummon.CharSet));
			}
			pMsgSummon.SummonType = 1;
			pMsgSummon.Pad55 = 0;
			pMsgSummon.LevelH = SET_NUMBERH(lpObj->Level);
			pMsgSummon.LevelL = SET_NUMBERL(lpObj->Level);
			pMsgSummon.MaxLifeHH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 24;
			pMsgSummon.MaxLifeHL = (int)(lpObj->AddLife + lpObj->MaxLife) >> 8;
			pMsgSummon.MaxLifeLH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 16;
			pMsgSummon.MaxLifeLL = (int)(lpObj->AddLife + lpObj->MaxLife);
			pMsgSummon.CurLifeHH = (int)lpObj->Life >> 24;
			pMsgSummon.CurLifeHL = (int)lpObj->Life >> 8;
			pMsgSummon.CurLifeLH = (int)lpObj->Life >> 16;
			pMsgSummon.CurLifeLL = (int)lpObj->Life;

			if (ObjectMaxRange(lpObj->m_RecallMon) != FALSE)
			{
				LPOBJ lpOwner = &gObj[lpObj->m_RecallMon];
				memcpy(pMsgSummon.Id, lpOwner->Name, MAX_ACCOUNT_LEN);
			}
			else
			{
				memset(pMsgSummon.Id, 0, MAX_ACCOUNT_LEN);
			}

			if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpObj->Class) == true)
			{
				pMsgSummon.SummonType = 2;
				pMsgSummon.LevelH = SET_NUMBERH(lpObj->m_wEvoMonLevel);
				pMsgSummon.LevelL = SET_NUMBERL(lpObj->m_wEvoMonLevel);
				memcpy(pMsgSummon.Id, lpObj->m_szEvoMonAuthUserName, MAX_ACCOUNT_LEN);
			}

			pMsgSummon.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpObj, pMsgSummon.BuffEffectList);

			memcpy((sendBuf + lOfs), (char *)&pMsgSummon, VIEWPORT_ENTRY_SIZE(PMSG_CALLMONSTER_VIEWPORTCREATE, iViewportSize));
			lOfs += VIEWPORT_ENTRY_SIZE(PMSG_CALLMONSTER_VIEWPORTCREATE, iViewportSize);
			count++;
		}
		else
		{
			pMsgMonster.NumberH = HIBYTE(lpObj->m_Index);
			pMsgMonster.NumberL = LOBYTE(lpObj->m_Index);
			if (lpObj->m_State == 1 && lpObj->Teleport == 0)
			{
				pMsgMonster.NumberH |= (0x01 << 7);
				pMsgMonster.NumberH |= (0x01 << 6);
			}
			pMsgMonster.Type_HI = HIBYTE(lpObj->Class);
			pMsgMonster.Type_LO = LOBYTE(lpObj->Class);
			pMsgMonster.X = (BYTE)lpObj->X;
			pMsgMonster.Y = (BYTE)lpObj->Y;
			pMsgMonster.TX = (BYTE)lpObj->TX;
			pMsgMonster.TY = (BYTE)lpObj->TY;
			pMsgMonster.Path = lpObj->Dir << 4;
			pMsgMonster.PentagramMainAttribute = lpObj->m_iPentagramMainAttribute;
			gObjViewportFillMonsterExt(pMsgMonster, lpObj);
			pMsgMonster.Pad27 = 0;
			pMsgMonster.LevelH = SET_NUMBERH(lpObj->Level);
			pMsgMonster.LevelL = SET_NUMBERL(lpObj->Level);
			pMsgMonster.MaxLifeHH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 24;
			pMsgMonster.MaxLifeHL = (int)(lpObj->AddLife + lpObj->MaxLife) >> 8;
			pMsgMonster.MaxLifeLH = (int)(lpObj->AddLife + lpObj->MaxLife) >> 16;
			pMsgMonster.MaxLifeLL = (int)(lpObj->AddLife + lpObj->MaxLife);
			pMsgMonster.CurLifeHH = (int)lpObj->Life >> 24;
			pMsgMonster.CurLifeHL = (int)lpObj->Life >> 8;
			pMsgMonster.CurLifeLH = (int)lpObj->Life >> 16;
			pMsgMonster.CurLifeLL = (int)lpObj->Life;
			pMsgMonster.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpObj, pMsgMonster.BuffEffectList);
			memcpy((sendBuf + lOfs), (char *)&pMsgMonster, VIEWPORT_ENTRY_SIZE(PMSG_MONSTER_VIEWPORTCREATE, iViewportSize));
			lOfs += VIEWPORT_ENTRY_SIZE(PMSG_MONSTER_VIEWPORTCREATE, iViewportSize);
			moncount++;
		}

		if (count > 0)
		{
			PWMSG_COUNT pwCount;

			pwCount.h.c = 0xC2;
			pwCount.h.headcode = 0x1F;
			pwCount.h.sizeH = SET_NUMBERH(lOfs);
			pwCount.h.sizeL = SET_NUMBERL(lOfs);
			pwCount.count = count;

			memcpy(sendBuf, &pwCount, sizeof(pwCount));
			GSProtocol.MsgSendV2(lpObj, sendBuf, lOfs);
		}

		if (moncount > 0)
		{
			PWMSG_COUNT pwCount;

			pwCount.h.c = 0xC2;
			pwCount.h.headcode = 0x13;
			pwCount.h.sizeH = SET_NUMBERH(lOfs);
			pwCount.h.sizeL = SET_NUMBERL(lOfs);
			pwCount.count = moncount;

			memcpy(sendBuf, &pwCount, sizeof(pwCount));
			GSProtocol.MsgSendV2(lpObj, sendBuf, lOfs);
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14068A220; local correctness fixes are recorded in SessionFlow/CharacterLoad.
void gObjViewportListProtocol(short aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected < PLAYER_PLAYING)
	{
		return;
	}

	PMSG_VIEWPORTCREATE pMsgViewport{};
	PMSG_VIEWPORTCREATE_CHANGE pMsgChange{};
	PMSG_VIEWPORTDESTROY pMsgDestroy{};
	PMSG_MONSTER_VIEWPORTCREATE pMsgMonster{};
	PMSG_CALLMONSTER_VIEWPORTCREATE pMsgSummon{};
	PWMSG_COUNT pMsgItemCount{};
	PMSG_ITEMVIEWPORTCREATE pMsgItem{};
	PMSG_VIEWPORTDESTROY pMsgItemDestroy{};
	PBMSG_COUNT pCount{};
	PBMSG_COUNT2 pCount2{};

	int lOfs_Item, count_Item, ItemStructSize = sizeof(PMSG_ITEMVIEWPORTCREATE), lOfs, MonlOfs, callMonlOfs;
	int pMsgSize;
	short tObjNum;
	BYTE count, monstercount, callmonstercount;

	// dump 14068A220: 15000-byte buffers (15008 on its stack); a full viewport of players with buffs passes 5000 bytes
	BYTE GuildInfoBuf[10000];
	BYTE GuildUserBuf[10000];
	BYTE GensInfoBuf[10000];
	BYTE SendGBufChange[15000];
	int GuildInfoOfs, GuildInfoCount, GensInfoOfs, GensInfoCount, GuildUserOfs, GuildUserCount, ChangeCount, lOfsChange;
	BYTE sendBuf[15000];
	BYTE MonstersendBuf[15000];
	BYTE callMonstersendBuf[15000];
	BYTE ItemBuf[15000];

	GuildInfoOfs = 0;
	GuildInfoCount = 0;
	GensInfoOfs = 0;
	GensInfoCount = 0;
	GuildUserOfs = 0;
	GuildUserCount = 0;
	ChangeCount = 0;
	GuildInfoOfs = 5;
	GuildUserOfs = 5;
	GensInfoOfs = 6;
	lOfsChange = 5;

	lOfs = 4;
	lOfs_Item = 5;
	count = 0;
	int iViewportSize = 0;
	count_Item = 0;

	if (lpObj->Type == OBJ_USER)
	{
		for (int n = 0; n < MAX_VIEWPORT; n++)
		{
			if (lpObj->VpPlayer[n].state == 3)
			{
				tObjNum = lpObj->VpPlayer[n].number;

				if (tObjNum >= 0)
				{
					switch (lpObj->VpPlayer[n].type)
					{
					case 1:
					case 2:
					case 3:
						pMsgDestroy.NumberH = SET_NUMBERH(tObjNum);
						pMsgDestroy.NumberL = SET_NUMBERL(tObjNum);

						memcpy(&sendBuf[lOfs], &pMsgDestroy, sizeof(pMsgDestroy));
						lOfs += sizeof(pMsgDestroy);
						count += 1;
						break;
					case 5:
						pMsgItemDestroy.NumberH = SET_NUMBERH(tObjNum);
						pMsgItemDestroy.NumberL = SET_NUMBERL(tObjNum);

						memcpy(&ItemBuf[lOfs_Item], &pMsgItemDestroy, sizeof(pMsgItemDestroy));

						lOfs_Item += sizeof(pMsgItemDestroy);
						count_Item += 1;
						break;
					}
				}

				lpObj->VpPlayer[n].state = 0;
				lpObj->VpPlayer[n].number = -1;
				lpObj->VPCount -= 1;
			}
		}
	}

	else if (lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
	{
		for (int n = 0; n < MaxViewportMonster; n++)
		{
			if (lpObj->VpPlayer[n].state == 3)
			{
				lpObj->VpPlayer[n].state = 0;
				lpObj->VpPlayer[n].number = -1;
				lpObj->VPCount -= 1;
			}
		}
	}

	if (lpObj->Type == OBJ_USER)
	{
		if (count > 0)
		{
			pCount.h.c = 0xC1;
			pCount.h.headcode = 0x14;
			pCount.h.size = lOfs;
			pCount.count = count;

			memcpy(sendBuf, &pCount, sizeof(pCount));
			IOCP.DataSend(aIndex, sendBuf, lOfs);
		}

		if (count_Item > 0)
		{
			pMsgItemCount.h.c = 0xC2;
			pMsgItemCount.h.headcode = 0x21;
			pMsgItemCount.h.sizeH = SET_NUMBERH(lOfs_Item);
			pMsgItemCount.h.sizeL = SET_NUMBERL(lOfs_Item);
			pMsgItemCount.count = count_Item;

			memcpy(ItemBuf, &pMsgItemCount, sizeof(pMsgItemCount));
			IOCP.DataSend(aIndex, ItemBuf, lOfs_Item);
		}
	}

	if (lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
	{
		for (int n = 0; n < MaxViewportMonster; n++)
		{
			if (lpObj->VpPlayer[n].state == 1)
			{
				lpObj->VpPlayer[n].state = 2;
			}
		}
	}
	else
	{
		count = 0;
		monstercount = 0;
		count_Item = 0;
		callmonstercount = 0;
		lOfs = 5;
		MonlOfs = lOfs;
		callMonlOfs = MonlOfs;
		lOfs_Item = 5;
		pMsgSize = 44;

		if (lpObj->Type == OBJ_USER)
		{
			for (int n = 0; n < MAX_VIEWPORT; n++)
			{
				if (lpObj->VpPlayer[n].state == 1)
				{
					tObjNum = lpObj->VpPlayer[n].number;

					if (tObjNum >= 0)
					{
						LPOBJ lpTarget = NULL;

						if (lpObj->VpPlayer[n].type == 5)
						{
							if (tObjNum >= g_ConfigRead.server.GetObjectMaxItem() || MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
							{
								continue;
							}
						}
						else
						{
							if (ObjectMaxRange(tObjNum) == FALSE)
							{
								continue;
							}

							lpTarget = &gObj[tObjNum];

							if (gObjCheckUsedBuffEffect(lpTarget, BUFFTYPE_INVISABLE) || g_NewPVP.IsObserver(*lpTarget) == TRUE)
							{
								continue;
							}
						}

						switch (lpObj->VpPlayer[n].type)
						{
						case 1:
							if (gObjIsChangeViewport(lpTarget) == true) // dump 14069DCE0
							{
								pMsgChange.NumberH = SET_NUMBERH(tObjNum);
								pMsgChange.NumberL = SET_NUMBERL(tObjNum);

								gObjSetCharSetViewState(lpTarget);

								if ((lpTarget->Authority & 0x20) == 0x20)
								{
									gObjAddBuffEffect(lpTarget, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
								}

								if (lpTarget->m_PlayerData->m_sGuildBuffLevel > 0) // dump 14068B1FC
								{
									gObjAddBuffEffect(lpTarget, BUFFTYPE_GUILD_BUFF, 0, 0, 0, 0, -10);
								}

								if (lpTarget->m_State == 1 && lpTarget->Teleport == 0)
								{
									pMsgChange.NumberH |= 0x80;
								}

								pMsgChange.X = lpTarget->X;
								pMsgChange.Y = lpTarget->Y;
								pMsgChange.TX = lpTarget->TX;
								pMsgChange.TY = lpTarget->TY;
								pMsgChange.SkinH = SET_NUMBERH(gObjGetViewSkin(lpTarget) & 0xFFFF); // dump 14069DCB0
								pMsgChange.SkinL = SET_NUMBERL(gObjGetViewSkin(lpTarget) & 0xFFFF);
								pMsgChange.DirAndPkLevel = lpTarget->Dir << 4;

								if (lpTarget->m_PlayerData->RegisterdLMS == 1 && g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true && g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)
								{
									pMsgChange.DirAndPkLevel |= (6 & 0x0F);
								}
								else if (g_IceWindValley.IsViewportEnemy(lpObj, lpTarget) == true) // dump 14068B2E3
								{
									pMsgChange.DirAndPkLevel |= (6 & 0x0F);
								}
								else
								{
									pMsgChange.DirAndPkLevel |= (lpTarget->m_PK_Level & 0x0F);
								}

								gObjSetCharSetViewState(lpObj);

								pMsgChange.PentagramMainAttribute = lpTarget->m_iPentagramMainAttribute;
								pMsgChange.MuunItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 0));
								pMsgChange.MuunItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 0));
								pMsgChange.MuunSubItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 1));
								pMsgChange.MuunSubItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 1));
								pMsgChange.MuunRideItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 2));
								pMsgChange.MuunRideItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 2));

								gObjViewportFill(pMsgChange, lpTarget); // S22: muun levels, display pet, dark spirit, flags

								pMsgChange.LevelH = SET_NUMBERH(lpTarget->Level);
								pMsgChange.LevelL = SET_NUMBERL(lpTarget->Level);
								pMsgChange.MaxLifeHH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 24;
								pMsgChange.MaxLifeHL = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 8;
								pMsgChange.MaxLifeLH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 16;
								pMsgChange.MaxLifeLL = (int)(lpTarget->AddLife + lpTarget->MaxLife);
								pMsgChange.CurLifeHH = (int)lpTarget->Life >> 24;
								pMsgChange.CurLifeHL = (int)lpTarget->Life >> 8;
								pMsgChange.CurLifeLH = (int)lpTarget->Life >> 16;
								pMsgChange.CurLifeLL = (int)lpTarget->Life;

								gObjMakeViewportCharSetChange(pMsgChange.CharSet, lpTarget); // New for Fix Rings of Transformation

								if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
								{
									memcpy(pMsgChange.Id, lpTarget->m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
									pMsgChange.nServerCodeOfHomeWorld = lpTarget->m_PlayerData->m_nServerCodeOfHomeWorld;
								}

								else
								{
									memcpy(pMsgChange.Id, lpTarget->Name, sizeof(pMsgChange.Id));
									pMsgChange.nServerCodeOfHomeWorld = 0;
								}

								if (pMsgChange.Id[0] == 0)
								{
									g_Log.Add("[UBF][gObjViewportListProtocol][Name Setting Failed] (%d) ID : %s, Name: %s)",
											  lpObj->m_Index, lpObj->AccountID, lpObj->Name);
								}

								pMsgChange.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpTarget, pMsgChange.BuffEffectList);

								// Keep all entries: send the full packet before starting the next one.
								if (lOfsChange + VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE_CHANGE, iViewportSize) > (int)sizeof(SendGBufChange))
								{
									PWMSG_COUNT pMsgCount{};
									pMsgCount.h.c = 0xC2;
									pMsgCount.h.headcode = 0x45;
									pMsgCount.h.sizeH = SET_NUMBERH(lOfsChange);
									pMsgCount.h.sizeL = SET_NUMBERL(lOfsChange);
									pMsgCount.count = ChangeCount;
									memcpy(SendGBufChange, &pMsgCount, sizeof(pMsgCount));
									IOCP.DataSend(aIndex, SendGBufChange, lOfsChange);
									lOfsChange = sizeof(pMsgCount);
									ChangeCount = 0;
								}
								memcpy((SendGBufChange + lOfsChange), (char *)&pMsgChange, VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE_CHANGE, iViewportSize));
								lOfsChange += VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE_CHANGE, iViewportSize);
								ChangeCount++;
							}
							else
							{
								pMsgViewport.NumberH = SET_NUMBERH(tObjNum);
								pMsgViewport.NumberL = SET_NUMBERL(tObjNum);

								gObjSetCharSetViewState(lpTarget);

								if (lpTarget->m_Change < 0)
								{
									lpTarget->m_PlayerData->m_EnableUseChangeSkin = false;
								}

								else
								{
									if (gObjCheckUsedBuffEffect(lpTarget, BUFFTYPE_GM_MARK) == TRUE)
									{
										gObjAddBuffEffect(lpTarget, BUFFTYPE_GM_MARK, 0, 0, 0, 0, -10);
									}
								}

								if (lpTarget->m_PlayerData->m_sGuildBuffLevel > 0) // dump 14068B6D9
								{
									gObjAddBuffEffect(lpTarget, BUFFTYPE_GUILD_BUFF, 0, 0, 0, 0, -10);
								}

								if (lpTarget->m_State == 1 && lpTarget->Teleport == 0)
								{
									pMsgViewport.NumberH |= 0x80;
								}

								pMsgViewport.X = lpTarget->X;
								pMsgViewport.Y = lpTarget->Y;
								pMsgViewport.TX = lpTarget->TX;
								pMsgViewport.TY = lpTarget->TY;

								pMsgViewport.DirAndPkLevel = lpTarget->Dir << 4;
								if (lpObj->m_PlayerData->RegisterdLMS == 1 && g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true && g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)
								{
									pMsgViewport.DirAndPkLevel |= (6 & 0x0F);
								}
								else if (g_IceWindValley.IsViewportEnemy(lpObj, lpTarget) == true) // dump 14068B7A4
								{
									pMsgViewport.DirAndPkLevel |= (6 & 0x0F);
								}
								else
								{
									pMsgViewport.DirAndPkLevel |= (lpTarget->m_PK_Level & 0x0F);
								}

								pMsgViewport.PentagramMainAttribute = lpTarget->m_iPentagramMainAttribute;
								pMsgViewport.MuunItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 0));
								pMsgViewport.MuunItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 0));
								pMsgViewport.MuunSubItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 1));
								pMsgViewport.MuunSubItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 1));
								pMsgViewport.MuunRideItemH = SET_NUMBERH(gObjGetMuunViewportItem(lpTarget, 2));
								pMsgViewport.MuunRideItemL = SET_NUMBERL(gObjGetMuunViewportItem(lpTarget, 2));

								gObjViewportFill(pMsgViewport, lpTarget); // S22: muun levels, display pet, dark spirit, flags
								pMsgViewport.LevelH = SET_NUMBERH(lpTarget->Level);
								pMsgViewport.LevelL = SET_NUMBERL(lpTarget->Level);
								pMsgViewport.MaxLifeHH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 24;
								pMsgViewport.MaxLifeHL = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 8;
								pMsgViewport.MaxLifeLH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 16;
								pMsgViewport.MaxLifeLL = (int)(lpTarget->AddLife + lpTarget->MaxLife);
								pMsgViewport.CurLifeHH = (int)lpTarget->Life >> 24;
								pMsgViewport.CurLifeHL = (int)lpTarget->Life >> 8;
								pMsgViewport.CurLifeLH = (int)lpTarget->Life >> 16;
								pMsgViewport.CurLifeLL = (int)lpTarget->Life;

								memcpy(pMsgViewport.CharSet, lpTarget->CharSet, sizeof(pMsgViewport.CharSet));

								if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
								{
									memcpy(pMsgViewport.Id, lpTarget->m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
									pMsgViewport.nServerCodeOfHomeWorld = lpTarget->m_PlayerData->m_nServerCodeOfHomeWorld;
								}

								else
								{
									memcpy(pMsgViewport.Id, lpTarget->Name, sizeof(pMsgViewport.Id));
									pMsgViewport.nServerCodeOfHomeWorld = 0;
								}

								if (pMsgViewport.Id[0] == 0)
								{
									g_Log.Add("[UBF][gObjViewportListProtocol_2][Name Setting Failed] (%d) ID : %s, Name: %s)",
											  lpObj->m_Index, lpObj->AccountID, lpObj->Name);
								}

								pMsgViewport.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpTarget, pMsgViewport.BuffEffectList);

								// Keep all entries: send the full packet before starting the next one.
								if (lOfs + VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE, iViewportSize) > (int)sizeof(sendBuf))
								{
									PWMSG_COUNT pMsgCount{};
									pMsgCount.h.c = 0xC2;
									pMsgCount.h.headcode = 0x12;
									pMsgCount.h.sizeH = SET_NUMBERH(lOfs);
									pMsgCount.h.sizeL = SET_NUMBERL(lOfs);
									pMsgCount.count = count;
									memcpy(sendBuf, &pMsgCount, sizeof(pMsgCount));
									IOCP.DataSend(aIndex, sendBuf, lOfs);
									lOfs = sizeof(pMsgCount);
									count = 0;
								}
								memcpy((sendBuf + lOfs), (char *)&pMsgViewport, VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE, iViewportSize));
								lOfs += VIEWPORT_ENTRY_SIZE(PMSG_VIEWPORTCREATE, iViewportSize);
								count++;
							}

							if (lpObj->Type == OBJ_USER)
							{
								if (lpTarget->m_PlayerData->lpGuild != 0)
								{
									PMSG_SIMPLE_GUILDVIEWPORT pGuild;

									pGuild.GuildNumber = lpTarget->m_PlayerData->lpGuild->Number;
									pGuild.NumberH = SET_NUMBERH(lpTarget->m_Index) & 0x7F;
									pGuild.NumberL = SET_NUMBERL(lpTarget->m_Index);

									pGuild.btGuildStatus = lpTarget->m_PlayerData->GuildStatus;
									pGuild.btGuildType = lpTarget->m_PlayerData->lpGuild->btGuildType;

									if (lpObj->m_PlayerData->lpGuild != 0)
									{
										pGuild.btGuildRelationShip = gObjGetRelationShip(lpObj, lpTarget);
									}
									else
									{
										pGuild.btGuildRelationShip = 0;
									}

									if (strcmp(lpTarget->m_PlayerData->lpGuild->Names[0], lpTarget->Name) == 0)
									{
										pGuild.NumberH |= 0x80;
									}

									if (g_CastleSiegeSync.CheckCastleOwnerMember(lpTarget->m_Index) == TRUE || // season 4 add-on
										g_CastleSiegeSync.CheckCastleOwnerUnionMember(lpTarget->m_Index) == TRUE)
									{
										pGuild.btOwnerStatus = 1;
									}
									else
									{
										pGuild.btOwnerStatus = 0;
									}

									memcpy(&GuildInfoBuf[GuildInfoOfs], &pGuild, sizeof(pGuild));
									GuildInfoOfs += sizeof(pGuild);
									GuildInfoCount += 1;
								}

								if (false)
								{

									PMSG_GUILDVIEWPORT_USER pGuildUserViewport;

									if (ViewGuildMng.Add(lpTarget->m_PlayerData->GuildNumber, lpTarget->m_Index) == 1 && lpTarget->m_PlayerData->lpGuild != 0)
									{
										PMSG_GUILDVIEWPORT pGuildViewport;

										pGuildViewport.NumberH = SET_NUMBERH(lpTarget->m_PlayerData->lpGuild->Number);
										pGuildViewport.NumberL = SET_NUMBERL(lpTarget->m_PlayerData->lpGuild->Number);

										strcpy(pGuildViewport.GuildName, lpTarget->m_PlayerData->lpGuild->Name);
										memcpy(pGuildViewport.Mark, lpTarget->m_PlayerData->lpGuild->Mark, sizeof(pGuildViewport.Mark));
										memcpy(&GuildInfoBuf[GuildInfoOfs], &pGuildViewport, sizeof(pGuildViewport));

										GuildInfoOfs += sizeof(pGuildViewport);
										GuildInfoCount += 1;
									}

									pGuildUserViewport.NumberH = SET_NUMBERH(lpTarget->m_Index) & 0x7F;
									pGuildUserViewport.NumberL = SET_NUMBERL(lpTarget->m_Index);

									if (lpTarget->m_PlayerData->lpGuild != 0 && strcmp(lpTarget->m_PlayerData->lpGuild->Names[0], lpTarget->Name) == 0)
									{
										pGuildUserViewport.NumberH |= 0x80;
									}

									if (lpTarget->m_PlayerData->lpGuild != 0)
									{
										pGuildUserViewport.GNumberH = SET_NUMBERH(lpTarget->m_PlayerData->lpGuild->Number);
										pGuildUserViewport.GNumberL = SET_NUMBERL(lpTarget->m_PlayerData->lpGuild->Number);

										memcpy(&GuildUserBuf[GuildUserOfs], &pGuildUserViewport, sizeof(pGuildUserViewport));

										GuildUserOfs += sizeof(pGuildUserViewport);
										GuildUserCount += 1;
									}
								}

								if (g_GensSystem.GetGensInfluence(lpTarget))
								{
									_tagPMSG_GENS_MEMBER_VIEWPORT_INFO pGensMsg;

									pGensMsg.btInfluence = g_GensSystem.GetGensInfluence(lpTarget);
									pGensMsg.NumberH = SET_NUMBERH(lpTarget->m_Index);
									pGensMsg.NumberL = SET_NUMBERL(lpTarget->m_Index);
									pGensMsg.iGensRanking = lpTarget->m_PlayerData->m_GensRanking;
									pGensMsg.iGensClass = lpTarget->m_PlayerData->m_GensClass;
									pGensMsg.iContributePoint = lpTarget->m_PlayerData->m_ContributePoint;

									memcpy(&GensInfoBuf[GensInfoOfs], &pGensMsg, sizeof(pGensMsg));

									GensInfoOfs += sizeof(pGensMsg);
									GensInfoCount += 1;
								}
							}
							break;
						case 2:
						case 3:
							if (lpObj->Type == OBJ_USER)
							{
								if ((lpTarget->m_RecallMon >= 0 && (lpTarget->Class < 678 || lpTarget->Class > 680) && lpTarget->Class != CONFUSION_STONE_CLASS) || g_EvoMonRenewal.IsCallMonViewport(lpTarget) == true)
								{
									pMsgSummon.NumberH = SET_NUMBERH(tObjNum);
									pMsgSummon.NumberL = SET_NUMBERL(tObjNum);

									if (lpTarget->m_State == 1)
									{
										pMsgSummon.NumberH |= 0x80;
									}

									pMsgSummon.Type_HI = SET_NUMBERH(lpTarget->Class);
									pMsgSummon.Type_LO = SET_NUMBERL(lpTarget->Class);

									pMsgSummon.X = lpTarget->X;
									pMsgSummon.Y = lpTarget->Y;
									pMsgSummon.TX = lpTarget->TX;
									pMsgSummon.TY = lpTarget->TY;
									pMsgSummon.Path = lpTarget->Dir << 4;

									pMsgSummon.PentagramMainAttribute = lpTarget->m_iPentagramMainAttribute;
									memset(pMsgSummon.CharSet, 0, sizeof(pMsgSummon.CharSet));

									if (lpTarget->Class == 707) // dump 14068ABD2..14068AC0E: the CharSet (obj+2744) of the 707 summon
									{
										memcpy(pMsgSummon.CharSet, lpTarget->CharSet, sizeof(pMsgSummon.CharSet));
									}
									pMsgSummon.SummonType = 1;
									pMsgSummon.Pad55 = 0;
									pMsgSummon.LevelH = SET_NUMBERH(lpTarget->Level);
									pMsgSummon.LevelL = SET_NUMBERL(lpTarget->Level);
									pMsgSummon.MaxLifeHH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 24;
									pMsgSummon.MaxLifeHL = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 8;
									pMsgSummon.MaxLifeLH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 16;
									pMsgSummon.MaxLifeLL = (int)(lpTarget->AddLife + lpTarget->MaxLife);
									pMsgSummon.CurLifeHH = (int)lpTarget->Life >> 24;
									pMsgSummon.CurLifeHL = (int)lpTarget->Life >> 8;
									pMsgSummon.CurLifeLH = (int)lpTarget->Life >> 16;
									pMsgSummon.CurLifeLL = (int)lpTarget->Life;

									if (ObjectMaxRange(lpTarget->m_RecallMon) != FALSE)
									{
										LPOBJ lpOwner = &gObj[lpTarget->m_RecallMon];
										memcpy(pMsgSummon.Id, lpOwner->Name, sizeof(pMsgSummon.Id));
									}
									else
									{
										memset(pMsgSummon.Id, 0x00, sizeof(pMsgSummon.Id));
									}

									if (g_EvoMonRenewal.IsAnyEvolutionMonster(lpTarget->Class) == true)
									{
										pMsgSummon.SummonType = 2;
										pMsgSummon.LevelH = SET_NUMBERH(lpTarget->m_wEvoMonLevel);
										pMsgSummon.LevelL = SET_NUMBERL(lpTarget->m_wEvoMonLevel);
										memcpy(pMsgSummon.Id, lpTarget->m_szEvoMonAuthUserName, MAX_ACCOUNT_LEN);
									}

									pMsgSummon.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpTarget, pMsgSummon.BuffEffectList);

									// Keep all entries: send the full packet before starting the next one.
									if (callMonlOfs + VIEWPORT_ENTRY_SIZE(PMSG_CALLMONSTER_VIEWPORTCREATE, iViewportSize) > (int)sizeof(callMonstersendBuf))
									{
										PWMSG_COUNT pMsgCount{};
										pMsgCount.h.c = 0xC2;
										pMsgCount.h.headcode = 0x1F;
										pMsgCount.h.sizeH = SET_NUMBERH(callMonlOfs);
										pMsgCount.h.sizeL = SET_NUMBERL(callMonlOfs);
										pMsgCount.count = callmonstercount;
										memcpy(callMonstersendBuf, &pMsgCount, sizeof(pMsgCount));
										IOCP.DataSend(aIndex, callMonstersendBuf, callMonlOfs);
										callMonlOfs = sizeof(pMsgCount);
										callmonstercount = 0;
									}
									memcpy((callMonstersendBuf + callMonlOfs), (char *)&pMsgSummon, VIEWPORT_ENTRY_SIZE(PMSG_CALLMONSTER_VIEWPORTCREATE, iViewportSize));
									callMonlOfs += VIEWPORT_ENTRY_SIZE(PMSG_CALLMONSTER_VIEWPORTCREATE, iViewportSize);
									callmonstercount++;
								}
								else
								{
									pMsgMonster.NumberH = SET_NUMBERH(tObjNum);
									pMsgMonster.NumberL = SET_NUMBERL(tObjNum);

									if (lpTarget->m_State == 1)
									{
										pMsgMonster.NumberH |= 0x80;

										if (lpTarget->Teleport != 0)
										{
											pMsgMonster.NumberH |= 0x40;
										}
									}

									// dump 14068ADB1..14068ADD4: the monsters 709..712 (1403374C0) in state 2 with Teleport set
									if (lpTarget->m_State == 2 && lpTarget->Class >= 709 && lpTarget->Class <= 712 && lpTarget->Teleport != 0)
									{
										pMsgMonster.NumberH |= 0x40;
									}

									pMsgMonster.Type_HI = SET_NUMBERH(lpTarget->Class);
									pMsgMonster.Type_LO = SET_NUMBERL(lpTarget->Class);

									pMsgMonster.PentagramMainAttribute = lpTarget->m_iPentagramMainAttribute;
									gObjViewportFillMonsterExt(pMsgMonster, lpTarget);
									pMsgMonster.Pad27 = 0;

									// dump 14068ADFD..14068AE42: the level field is the MapPenalty level of the map (0 without one); a mobile client
									// (obj+0x1428 m_iHandshakePlatform 1) gets the monster level
									int iMonsterViewLevel = g_MapPenalty.GetPenaltyLevel(lpTarget->MapNumber);

									if (iMonsterViewLevel < 0)
									{
										iMonsterViewLevel = 0;
									}

									if (lpObj->m_iHandshakePlatform == 1)
									{
										iMonsterViewLevel = lpTarget->Level;
									}

									pMsgMonster.LevelH = SET_NUMBERH(iMonsterViewLevel);
									pMsgMonster.LevelL = SET_NUMBERL(iMonsterViewLevel);
									pMsgMonster.MaxLifeHH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 24;
									pMsgMonster.MaxLifeHL = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 8;
									pMsgMonster.MaxLifeLH = (int)(lpTarget->AddLife + lpTarget->MaxLife) >> 16;
									pMsgMonster.MaxLifeLL = (int)(lpTarget->AddLife + lpTarget->MaxLife);
									pMsgMonster.CurLifeHH = (int)lpTarget->Life >> 24;
									pMsgMonster.CurLifeHL = (int)lpTarget->Life >> 8;
									pMsgMonster.CurLifeLH = (int)lpTarget->Life >> 16;
									pMsgMonster.CurLifeLL = (int)lpTarget->Life;

									if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
									{
										if (lpTarget->Class == 278)
										{
											if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
											{
												if (lpObj->m_btCsJoinSide == lpTarget->m_btCsJoinSide)
												{
													pMsgMonster.Type_HI |= 0x80;
												}
											}

											if (lpObj->m_PlayerData->lpGuild && lpTarget->m_PlayerData->lpGuild)
											{
												if (lpObj->m_PlayerData->lpGuild == lpTarget->m_PlayerData->lpGuild)
												{
													pMsgMonster.Type_HI |= 0x80;
												}
											}

											pMsgMonster.Type_HI |= ((lpTarget->m_btCreationState << 4) & 0x70);
										}
									}

									pMsgMonster.X = lpTarget->X;
									pMsgMonster.Y = lpTarget->Y;
									pMsgMonster.TX = lpTarget->TX;
									pMsgMonster.TY = lpTarget->TY;
									pMsgMonster.Path = lpTarget->Dir << 4;

									if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
									{
										if (lpTarget->Class == 277)
										{
											if (lpTarget->m_btCsGateOpen == 0)
											{
												gObjRemoveBuffEffect(lpTarget, BUFFTYPE_CASTLE_DOOR_STATE);
											}
											else
											{
												gObjAddBuffEffect(lpTarget, BUFFTYPE_CASTLE_DOOR_STATE);
											}
										}

										if (lpTarget->Class == 216)
										{
											if (g_CastleSiege.GetRegCrownAvailable() == FALSE)
											{
												gObjRemoveBuffEffect(lpTarget, 20);
											}
											else
											{
												gObjAddBuffEffect(lpTarget, 20);
											}
										}
									}

									pMsgMonster.BuffEffectCount = iViewportSize = gObjMakeViewportState(lpTarget, pMsgMonster.BuffEffectList);

									// Keep all entries: send the full packet before starting the next one.
									if (MonlOfs + VIEWPORT_ENTRY_SIZE(PMSG_MONSTER_VIEWPORTCREATE, iViewportSize) > (int)sizeof(MonstersendBuf))
									{
										PWMSG_COUNT pMsgCount{};
										pMsgCount.h.c = 0xC2;
										pMsgCount.h.headcode = 0x13;
										pMsgCount.h.sizeH = SET_NUMBERH(MonlOfs);
										pMsgCount.h.sizeL = SET_NUMBERL(MonlOfs);
										pMsgCount.count = monstercount;
										memcpy(MonstersendBuf, &pMsgCount, sizeof(pMsgCount));
										IOCP.DataSend(aIndex, MonstersendBuf, MonlOfs);
										MonlOfs = sizeof(pMsgCount);
										monstercount = 0;
									}
									memcpy((MonstersendBuf + MonlOfs), (char *)&pMsgMonster, VIEWPORT_ENTRY_SIZE(PMSG_MONSTER_VIEWPORTCREATE, iViewportSize));
									MonlOfs += VIEWPORT_ENTRY_SIZE(PMSG_MONSTER_VIEWPORTCREATE, iViewportSize);
									monstercount++;

									if (g_ConfigRead.data.common.PathSystem == true) // dump 14068B105: the rest of its path (FA:5A)
									{
										gObjPathSendToViewer(lpTarget, aIndex);
									}
								}
							}
							break;
						case 5:
							if (lpObj->Type == OBJ_USER)
							{
								pMsgItem = {};
								pMsgItem.NumberH = SET_NUMBERH(tObjNum);
								pMsgItem.NumberL = SET_NUMBERL(tObjNum);
								if (lpObj->m_bOffLevel && g_OffLevel.m_PickItemSettings.bPickUpItems)
								{
									g_OffLevel.CheckAndPickUpItem(aIndex, &MapC[lpObj->MapNumber].m_cItem[tObjNum], tObjNum);
								}
								if (MapC[lpObj->MapNumber].m_cItem[tObjNum].m_State == 1)
								{
									pMsgItem.NumberH |= 0x80;
								}

								pMsgItem.px = MapC[lpObj->MapNumber].m_cItem[tObjNum].px;
								pMsgItem.py = MapC[lpObj->MapNumber].m_cItem[tObjNum].py;

								if (MapC[lpObj->MapNumber].m_cItem[tObjNum].m_Type == ITEMGET(14, 15))
								{
									WORD MoneyHW = SET_NUMBERHW(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_BuyMoney);
									WORD MoneyLW = SET_NUMBERLW(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_BuyMoney);

									pMsgItem.ItemInfo[0] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_Type) % 255;
									pMsgItem.ItemInfo[1] = SET_NUMBERL(MoneyHW);
									pMsgItem.ItemInfo[2] = SET_NUMBERH(MoneyLW);
									pMsgItem.ItemInfo[4] = SET_NUMBERL(MoneyLW);
									pMsgItem.ItemInfo[3] = 0;
									pMsgItem.ItemInfo[5] = (MapC[lpObj->MapNumber].m_cItem[tObjNum].m_Type & 0x1E00) >> 5;
									pMsgItem.ItemInfo[6] = 0;
									pMsgItem.ItemInfo[7] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_SocketOption[0]);
									pMsgItem.ItemInfo[8] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_SocketOption[1]);
									pMsgItem.ItemInfo[9] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_SocketOption[2]);
									pMsgItem.ItemInfo[10] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_SocketOption[3]);
									pMsgItem.ItemInfo[11] = BYTE(MapC[lpObj->MapNumber].m_cItem[tObjNum].m_SocketOption[4]);
									memcpy(&ItemBuf[lOfs_Item], &pMsgItem, sizeof(pMsgItem));
									lOfs_Item += ItemStructSize;
								}
								else
								{
									ItemByteConvert(pMsgItem.ItemInfo, (MapC[lpObj->MapNumber].m_cItem[tObjNum]));
									memcpy(&ItemBuf[lOfs_Item], &pMsgItem, sizeof(pMsgItem));
									lOfs_Item += ItemStructSize;
								}

								count_Item += 1;
							}
							break;
						}
					}
					lpObj->VpPlayer[n].state = 2;
				}
			}
		}
		if (lpObj->Type == OBJ_USER)
		{
			if (count > 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.c = 0xC2;
				pCount.h.headcode = 0x12;
				pCount.h.sizeH = SET_NUMBERH(lOfs);
				pCount.h.sizeL = SET_NUMBERL(lOfs);
				pCount.count = count;

				memcpy(sendBuf, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&sendBuf, lOfs);
			}

			if (ChangeCount > 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.c = 0xC2;
				pCount.h.headcode = 0x45;
				pCount.h.sizeH = SET_NUMBERH(lOfsChange);
				pCount.h.sizeL = SET_NUMBERL(lOfsChange);
				pCount.count = ChangeCount;

				memcpy(SendGBufChange, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&SendGBufChange, lOfsChange);
			}

			if (monstercount > 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.c = 0xC2;
				pCount.h.headcode = 0x13;
				pCount.h.sizeH = SET_NUMBERH(MonlOfs);
				pCount.h.sizeL = SET_NUMBERL(MonlOfs);
				pCount.count = monstercount;

				memcpy(MonstersendBuf, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&MonstersendBuf, MonlOfs);
			}

			if (callmonstercount > 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.c = 0xC2;
				pCount.h.headcode = 0x1F;
				pCount.h.sizeH = SET_NUMBERH(callMonlOfs);
				pCount.h.sizeL = SET_NUMBERL(callMonlOfs);
				pCount.count = callmonstercount;

				memcpy(callMonstersendBuf, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&callMonstersendBuf, callMonlOfs);
			}

			if (count_Item > 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.c = 0xC2;
				pCount.h.headcode = 0x20;
				pCount.count = count_Item;
				pCount.h.sizeH = SET_NUMBERH(lOfs_Item);
				pCount.h.sizeL = SET_NUMBERL(lOfs_Item);

				memcpy(ItemBuf, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&ItemBuf, lOfs_Item);
			}

			if (GuildInfoCount != 0)
			{
				PWMSG_COUNT pCount;

				pCount.h.headcode = 0x65;
				pCount.h.c = 0xC2;
				pCount.h.sizeH = SET_NUMBERH(GuildInfoOfs);
				pCount.h.sizeL = SET_NUMBERL(GuildInfoOfs);
				pCount.count = GuildInfoCount;

				memcpy(GuildInfoBuf, &pCount, sizeof(pCount));
				IOCP.DataSend(aIndex, (unsigned char *)&GuildInfoBuf, GuildInfoOfs);
			}

			if (GensInfoCount != 0)
			{
				_tagPMSG_SEND_GENS_MEMBER_VIEWPORT pGensCount;
				pGensCount.h.c = 0xC2;
				pGensCount.h.headcode = 0xF8;
				pGensCount.h.subcode = 0x05;
				pGensCount.h.sizeH = SET_NUMBERH(GensInfoOfs);
				pGensCount.h.sizeL = SET_NUMBERL(GensInfoOfs);
				pGensCount.Count = GensInfoCount;

				memcpy(GensInfoBuf, &pGensCount, sizeof(pGensCount));
				IOCP.DataSend(aIndex, (unsigned char *)&GensInfoBuf, GensInfoOfs);
			}
		}
	}
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
void gObjTeleportMagicUse(int aIndex, BYTE x, BYTE y) // Check if x and y are BYTE
{

	LPOBJ lpObj = &gObj[aIndex];

	if (MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
	{
		return;
	}

	if (lpObj->Teleport != 0)
	{
		return;
	}

	lpObj->TeleportTime = GetTickCount64();
	lpObj->PathCount = 0;
	lpObj->Teleport = 1;
	lpObj->m_ViewState = 1;

	lpObj->X = x;
	lpObj->Y = y;
	lpObj->TX = x;
	lpObj->TY = y;

	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(lpObj->TX, lpObj->TY);

	lpObj->m_OldX = lpObj->TX;
	lpObj->m_OldY = lpObj->TY;

	// dump 14068C200: a player stops charging Hellfire 2, his own 4th tree magic circle leaves his viewport (C1:14 with that
	// index), then the walk check position and the MuHelper position
	if (lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->SkillHellFire2State = 0;
		lpObj->m_PlayerData->SkillStrengthenHellFire2State = 0;

		if (ObjectMaxRange(lpObj->m_PlayerData->m_iMagicCircleIndex) == true)
		{
			BYTE sendBuf[sizeof(PBMSG_COUNT) + sizeof(PMSG_VIEWPORTDESTROY)];
			PBMSG_COUNT pCount;
			PMSG_VIEWPORTDESTROY pDestroy;

			pCount.h.c = 0xC1;
			pCount.h.headcode = 0x14;
			pCount.h.size = sizeof(sendBuf);
			pCount.count = 1;
			pDestroy.NumberH = SET_NUMBERH(lpObj->m_PlayerData->m_iMagicCircleIndex);
			pDestroy.NumberL = SET_NUMBERL(lpObj->m_PlayerData->m_iMagicCircleIndex);

			memcpy(sendBuf, &pCount, sizeof(pCount));
			memcpy(&sendBuf[sizeof(pCount)], &pDestroy, sizeof(pDestroy));
			IOCP.DataSend(aIndex, sendBuf, sizeof(sendBuf));
		}

		gObjSetWalkCheckPosition(lpObj, x, y, lpObj->MapNumber);		// 14068C283
		g_MuHelperPlus.UserPositionSet(aIndex, lpObj->MapNumber, x, y); // 14068C2B0
	}

	gObjViewportListProtocolDestroy(lpObj);
	LuaPlugin_OnTeleportMagicUse(aIndex, x, y); // Plugins\LuaAPI (dump 14068C0F0)
}




// local integration of the leave chain of dump gObjCloseSet 140657D1F, gObjMemFree 140664980, gObjGameClose 140665014,
// gObjMoveGate 14068D789 and CGMMng::ManagementProc 14040ACB4 / 14040B782: on the instance server the user leaves the contents
// of its instance map (Labyrinth, 4th quest, Imperial Guardian, 5th quest); iGMMoveMap >= 0 logs the GM map move to that map
void gObjLeaveInstanceContents(LPOBJ lpObj, int iGMMoveMap)
{
	if (IsInstanceSystemServer() == FALSE || lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (IsLabyrinthInstanceMap(lpObj->MapNumber) == true)
	{
		g_Labyrinth.LeaveLabyrinth(lpObj->m_Index);

		if (iGMMoveMap >= 0)
		{
			g_Log.Add("[LABYRINTH_GM_MAP_MOVE][%d] %s", iGMMoveMap, lpObj->Name);
		}
	}

	if (Is4thQuestInstanceMap(lpObj->MapNumber) == true)
	{
		g_4thClassQuest.LeaveUser(lpObj->m_Index);

		if (iGMMoveMap >= 0)
		{
			g_Log.Add("[4THQUEST_GM_MAP_MOVE][%d] %s", iGMMoveMap, lpObj->Name);
		}
	}

	if (IsGaionInstanceMap(lpObj->MapNumber) == true)
	{
		g_ImperialGuardian.LeaveUser(lpObj->m_Index);

		if (iGMMoveMap >= 0)
		{
			g_Log.Add("[IMPERIALGUARDIAN_GM_MAP_MOVE][%d] %s", iGMMoveMap, lpObj->Name);
		}
	}

	if (Is5thQuestInstanceMap(lpObj->MapNumber) == true)
	{
		g_5thClassQuest.LeaveUser(lpObj->m_Index);

		if (iGMMoveMap >= 0)
		{
			g_Log.Add("[5THQUEST_GM_MAP_MOVE][%d] %s", iGMMoveMap, lpObj->Name);
		}
	}
}

// dump obj+5024 (Common.ini [Custom] GensPvPProtection): end of the gens fight, text 867; bBattleZone = only in a battle zone
void gObjGensCombatEnd(LPOBJ lpObj, bool bBattleZone)
{
	if (lpObj->Type != OBJ_USER || lpObj->m_PlayerData->m_ui64GensCombatTime == 0)
	{
		return;
	}

	if (bBattleZone == true && g_GensSystem.IsMapBattleZone(lpObj->MapNumber) == FALSE)
	{
		return;
	}

	lpObj->m_PlayerData->m_ui64GensCombatTime = 0;
	GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 867), lpObj->m_Index, 1);
}

// leaving a gens fight (logout, channel change, warp) while it lasts: GensPvPProtectionContributionReduction % of the
// contribution (GensSystem::SubContributePoint, dump 1402DDAD0); true when it applied
bool gObjGensCombatPenalty(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER || g_ConfigRead.data.common.GensPvPProtection == false ||
		GetTickCount64() - lpObj->m_PlayerData->m_ui64GensCombatTime >= 1000ULL * g_ConfigRead.data.common.GensPvPProtectionTime)
	{
		return false;
	}

	int iPoint = g_ConfigRead.data.common.GensPvPProtectionContributionReduction * lpObj->m_PlayerData->m_ContributePoint / 100;
	g_GensSystem.SubContributePoint(lpObj, iPoint);
	return true;
}

// gObjMoveGate refusals that keep the player in place (dump 14068C5C2..14068C66B, the block repeated for every such refusal): the
// regen point is the current position and the gate is answered with the current map
static BOOL gObjMoveGateStay(LPOBJ lpObj, int gt)
{
	lpObj->RegenMapNumber = lpObj->MapNumber;
	lpObj->RegenMapX = lpObj->X;
	lpObj->RegenMapY = lpObj->Y;

	gObjClearViewport(lpObj);
	GSProtocol.GCTeleportSend(lpObj, gt, lpObj->MapNumber, lpObj->X, lpObj->Y, lpObj->Dir);

	if (lpObj->m_Change >= 0)
	{
		gObjViewportListProtocolCreate(lpObj);
	}

	lpObj->RegenOk = 1;
	return FALSE;
}

// the same refusal with the own viewport cleared after the answer (dump 14068D21F..14068D2C5)
static BOOL gObjMoveGateStayOwnView(LPOBJ lpObj, int gt)
{
	lpObj->RegenMapNumber = lpObj->MapNumber;
	lpObj->RegenMapX = lpObj->X;
	lpObj->RegenMapY = lpObj->Y;

	GSProtocol.GCTeleportSend(lpObj, gt, lpObj->MapNumber, lpObj->X, lpObj->Y, lpObj->Dir);
	gObjClearViewportOfMine(lpObj);

	if (lpObj->m_Change >= 0)
	{
		gObjViewportListProtocolCreate(lpObj);
	}

	lpObj->RegenOk = 1;
	return FALSE;
}

// a Dinorant / Fenrir, any wing (ItemKindA 6) or one of the transformation rings (both ring slots); Icarus also takes the Dark Horse
// and ring 13,41 (dump 14068D136..14068D1F1 / 14068D709..14068D77C)
static bool gObjMoveGateCanFly(LPOBJ lpObj, bool bIcarus)
{
	int iPet = lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type;
	int iRing1 = lpObj->pInventory[10].m_Type;
	int iRing2 = lpObj->pInventory[11].m_Type;

	if (iPet == ITEMGET(13,3) || iPet == ITEMGET(13,37) || GetItemKindA(lpObj->pInventory[7].m_Type) == ITEM_KIND_A_WING)
	{
		return true;
	}

	if (bIcarus == true && lpObj->pInventory[lpObj->m_btDarkHorsePos].m_Type == ITEMGET(13,4))
	{
		return true;
	}

	if (iRing1 == ITEMGET(13,10) || iRing2 == ITEMGET(13,10) || iRing1 == ITEMGET(13,39) || iRing2 == ITEMGET(13,39) ||
		iRing1 == ITEMGET(13,40) || iRing2 == ITEMGET(13,40))
	{
		return true;
	}

	return bIcarus == true && (iRing1 == ITEMGET(13,41) || iRing2 == ITEMGET(13,41));
}

// S22 IGC.GameServer_R_dump.exe gObjMoveGate (14068C350): the checks in the order of the dump; a refusal answers the gate with the
// current map (the helpers above), a failed requirement (level, open interface, regen) takes the failure answer at the end, a move
// to another map server asks the JoinServer and returns TRUE
BOOL gObjMoveGate(int aIndex, int gt)
{
	if(!ObjectMaxRange(aIndex))
		return FALSE;

	LPOBJ lpObj = &gObj[aIndex];

	int result;
	short x,y;
	BYTE mapNumber = 0,dir;
	short level;
	int userlevel = lpObj->Level;
	int movefail = 0;

	if(lpObj->m_SkillInfo.LordSummonTime != 0)
	{
		char szMsg[255];
		lpObj->m_SkillInfo.LordSummonTime = 0;
		wsprintf(szMsg,Lang.GetText(lpObj->m_iLangID,146));
		GSProtocol.GCServerMsgStringSend(szMsg,aIndex,1);
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
	{
		gDarkSpirit[lpObj->m_Index- g_ConfigRead.server.GetObjectStartUserIndex()].SetMode(CDarkSpirit::ePetItem_Mode::PetItem_Mode_Normal,-1);
	}

	// dump 14068C434: Blood Castle 1..7 (not the 8th map 52)
	if(lpObj->MapNumber >= MAP_INDEX_BLOODCASTLE1 && lpObj->MapNumber <= MAP_INDEX_BLOODCASTLE7)
	{
		int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpObj->MapNumber);

		if(g_BloodCastle.GetCurrentState(iBridgeIndex) == BC_STATE_PLAYING)
		{
			g_BloodCastle.SearchUserDropQuestItem(lpObj->m_Index);
		}
		else
		{
			g_BloodCastle.SearchUserDeleteQuestItem(lpObj->m_Index);
		}
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->m_bIsMining)
	{
		g_MineSystem.CheckMoveMapWhileMining(aIndex);
	}

	// dump 14068C48A (again 14068CF59 on map 122): a God of Darkness user leaves the zone, but for the gates 588 / 589 of the zone
	if (g_GodOfDarkness.IsZoneUser(aIndex) == true && gt != 588 && gt != 589)
	{
		g_GodOfDarkness.UserLeave(aIndex);
	}

	if(lpObj->RegenOk != 0)
	{
		g_Log.Add("Regen OK %s %d",__FILE__,__LINE__);

		lpObj->RegenMapNumber = lpObj->MapNumber;
		lpObj->RegenMapX = lpObj->X;
		lpObj->RegenMapY = lpObj->Y;

		gObjClearViewport(lpObj);
		GSProtocol.GCTeleportSend(lpObj,gt,lpObj->MapNumber,lpObj->X,lpObj->Y,lpObj->Dir);

		if(lpObj->m_Change >= 0)
		{
			gObjViewportListProtocolCreate(lpObj);
		}

		lpObj->RegenOk = 1;
		return FALSE;
	}

	if(gGateC.IsGate(gt) == false)
	{
		g_Log.Add("Cannnot find gate number %d (%s %d)",gt,__FILE__,__LINE__);
		return gObjMoveGateStay(lpObj, gt);
	}

	if(gt >= 58 && gt <= 61)
	{
		if(lpObj->m_bDevilSquareAuth == 0)
		{
			g_Log.Add("[DevilSquare] [%s][%s] Not Used DevilSquare Invitation In DevilSquare",lpObj->AccountID,lpObj->Name);
			return FALSE;
		}

		lpObj->m_bDevilSquareAuth = 0;
	}

	result = gGateC.GetGate(gt,(short &)x,(short &)y,(BYTE &)mapNumber,(BYTE &)dir,(short &)level);

	bool bCastleOwnerGuildMaster = g_ConfigRead.server.GetServerType() == SERVER_CASTLE && result == 97 &&
		lpObj->Type == OBJ_USER && lpObj->m_PlayerData != NULL &&
		g_CastleSiege.CheckCastleOwnerMember(aIndex) == TRUE && lpObj->m_PlayerData->GuildStatus == GUILD_MASTER;

	// dump 14068C6F5..14068C724: a destination from map 147 up only from an instance area of the instance server (the flag 141E7CCB2
	// that would allow it has no writer and is 0 in the dump); refused with no answer
	if (mapNumber >= 147 && (g_ConfigRead.server.GetServerType() != SERVER_INSTANCE || IS_INSTANCE_MAP(lpObj->MapNumber) == false))
	{
		return FALSE;
	}

	// dump 14068C72A..14068C79E: during the Ice Wind Valley battle the Devias 3 gate, the lord map for others than the owner guild
	if (g_IceWindValley.IsMoveBlocked(lpObj, gt, mapNumber) == true)
	{
		return gObjMoveGateStay(lpObj, gt);
	}

	if(result < 0)
	{
		g_Log.Add("error : %d (%s %d)",result,__FILE__,__LINE__);

		x = lpObj->X;
		y = lpObj->Y;
		mapNumber = lpObj->MapNumber;
		dir = lpObj->Dir;

		movefail = 1;
	}

	// dump 14068C7E4..14068C815: the occupy zone answer on Acheron / Debenter, the Arca buff 187 leaves on the other maps
	if ( mapNumber == MAP_INDEX_ACHERON || mapNumber == MAP_INDEX_DEBENTER )
	{
		g_ArcaBattle.SendArcaBattleOccupyZone(lpObj, gt);
	}
	else if (gObjCheckUsedBuffEffect(lpObj, 187))
	{
		gObjRemoveBuffEffect(lpObj, 187);
	}

	if ( mapNumber == MAP_INDEX_FEREA )	// dump 14068C81A: before the battle zone delay
	{
		g_FereaBossZone.SendBossZoneStatus(aIndex);
	}
	else if ( mapNumber == GOD_OF_DARKNESS_MAP )	// dump 14068C831 (140431F00): C1 76:25 on entering the Swamp of Darkness
	{
		g_GodOfDarkness.SendState(aIndex);
	}

	if ( g_GensSystem.IsMapBattleZone(lpObj->MapNumber) == TRUE && lpObj->Type == OBJ_USER && GetTickCount() - lpObj->m_PlayerData->m_dwGensHitTeleportDelay < (g_GensSystem.GetGensAttackWarpDelay() * 1000) )
	{
		return gObjMoveGateStay(lpObj, gt);
	}

	if (lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->m_dwGensHitTeleportDelay = 0;
	}

	// dump 14068C8BE..14068C8D7: a battle zone destination (IsMapBattleZone of the gate map) needs IsUserBattleZoneEnable and the entry type of
	// the family (GetEntryAllowType 1402DFD20, which reads the map the player leaves, guarded in GensSystem with the destination); a refusal
	// sends text 414 (14068C8EB) and teleports the player back on his map
	if ( g_GensSystem.IsMapBattleZone(mapNumber) && (g_GensSystem.IsUserBattleZoneEnable(lpObj) == FALSE || g_GensSystem.GetEntryAllowType(lpObj, mapNumber) == false) )
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,414), aIndex, 1);
		return gObjMoveGateStay(lpObj, gt);
	}

	if (lpObj->m_PlayerData->m_bPStoreOpen == 1 && ((lpObj->MapNumber == MAP_INDEX_CASTLESIEGE && mapNumber == MAP_INDEX_RORENCIA) ||
		(lpObj->MapNumber == MAP_INDEX_RORENCIA && mapNumber == MAP_INDEX_CASTLESIEGE)))
	{
		g_Log.Add("[PSHOP ITEM CLONNING] Move Failed : %d (%s %s)",result,lpObj->AccountID,lpObj->Name);
		return gObjMoveGateStay(lpObj, gt);
	}

	// dump 14068CAD3..14068CD82: the event maps (Blood Castle 1..7, Chaos Castle, Devil Square, Illusion Temple 1..5, DoppelGanger,
	// Illusion Temple League, Imperial Guardian, Chaos Castle Survival, Devil Square Final / Normal) take away the party and
	// skill buffs
	if ((mapNumber >= MAP_INDEX_BLOODCASTLE1 && mapNumber <= MAP_INDEX_BLOODCASTLE7) || CC_MAP_RANGE(mapNumber) || DS_MAP_RANGE(mapNumber) ||
		(mapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && mapNumber <= MAP_INDEX_ILLUSIONTEMPLE5) || DG_MAP_RANGE(mapNumber) || ITL_MAP_RANGE(mapNumber) ||
		IMPERIAL_MAP_RANGE(mapNumber) || mapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL || mapNumber == MAP_INDEX_DEVILSQUARE_FINAL ||
		DSN_MAP_RANGE(mapNumber))
	{
		static const int s_iEventMapBuff[] =
		{
			BUFFTYPE_ATTDEF_POWER_INC, BUFFTYPE_ATTACK_POWER_INC, BUFFTYPE_ATTACK_POWER_ENHANCEMENT_SKILL, BUFFTYPE_DEFENSE_POWER_INC,
			BUFFTYPE_DEFENSE_ENHANCEMENT_SKILL, BUFFTYPE_CRITICAL_DMG_INC, BUFFTYPE_CRITICAL_DMG_INC_STR, BUFFTYPE_HP_INC,
			BUFFTYPE_MELEE_DEFENSE_INC, BUFFTYPE_MELEE_DEFENSE_INC_STR, BUFFTYPE_HP_INC_STR, BUFFTYPE_HP_INC_MAS, BUFFTYPE_BLESS,
			BUFFTYPE_BLESSING, BUFFTYPE_BLESS_ENHANCEMENT_SKILL, BUFFTYPE_BEGINNER_S_BLESS, BUFFTYPE_ELEMENTAL_ATTACK_POWER_INCREASE,
			BUFFTYPE_ELEMENTAL_ATTACK_POWER_ENHANCEMENT_SKILL, BUFFTYPE_ELEMENTAL_DEFENSE_INCREASE, BUFFTYPE_ELEMENTAL_DEFENSE_ENHANCEMENT_SKILL,
			BUFFTYPE_CROWN_FORCE,
		};

		for (int i = 0; i < _countof(s_iEventMapBuff); i++)
		{
			if (gObjCheckUsedBuffEffect(lpObj, s_iEventMapBuff[i]) == TRUE)
			{
				gObjRemoveBuffEffect(lpObj, s_iEventMapBuff[i]);
			}
		}
	}

	// dump 14068CD87: Illusion Temple 1..5 to Loren Market on the market server
	if (lpObj->MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && lpObj->MapNumber <= MAP_INDEX_ILLUSIONTEMPLE5 &&
		g_ConfigRead.server.GetServerType() == SERVER_MARKET && mapNumber == MAP_INDEX_LORENMARKET)
	{
		g_IT_Event.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
		g_IT_Event.Leave_ITR(lpObj->m_Index, lpObj->MapNumber);

		if (lpObj->m_nITR_RelicsTick > 0 || lpObj->m_wITR_NpcType > 0 || lpObj->m_byITR_StoneState != 99 || lpObj->m_bITR_RegisteringRelics == true || lpObj->m_bITR_GettingRelics == true)
		{
			g_IT_Event.CancleStoneState(lpObj->m_wITR_NpcType, lpObj->m_byITR_StoneState, lpObj->MapNumber);
			lpObj->m_nITR_RelicsTick = 0;
			lpObj->m_wITR_NpcType = 0;
			lpObj->m_byITR_StoneState = 99;
			lpObj->m_bITR_RegisteringRelics = 0;
			lpObj->m_bITR_GettingRelics = 0;
		}
	}

	if (ITL_MAP_RANGE(lpObj->MapNumber) && g_ConfigRead.server.GetServerType() == SERVER_MARKET && mapNumber == MAP_INDEX_LORENMARKET)
	{
		g_IllusionTempleLeagueEvent.DropRelicsItem(lpObj->MapNumber, lpObj->m_Index);
		g_IllusionTempleLeagueEvent.Leave_ITL(lpObj->m_Index, lpObj->MapNumber);

		if (lpObj->m_nITLRelicsTick > 0 || lpObj->m_wITLNpcType > 0 || lpObj->m_byStoneState != 99 || lpObj->m_bRegisteringRelics == true || lpObj->m_bGettingRelics == true)
		{
			g_IllusionTempleLeagueEvent.CancleStoneState(lpObj->m_wITLNpcType, lpObj->m_byStoneState, lpObj->MapNumber);
			lpObj->m_nITLRelicsTick = 0;
			lpObj->m_wITLNpcType = 0;
			lpObj->m_byStoneState = 99;
			lpObj->m_bRegisteringRelics = 0;
			lpObj->m_bGettingRelics = 0;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE && mapNumber != MAP_INDEX_DEVILSQUARE_FINAL)
	{
		g_DevilSquareFinal.Leave_DSF(lpObj->m_Index);
	}

	if (DSN_MAP_RANGE(lpObj->MapNumber) && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE && !DSN_MAP_RANGE(mapNumber))	// dump 14068CF01
	{
		g_DevilSquareNormal.Leave_DSN(lpObj->m_Index, g_DevilSquareNormal.GetRoomIndex(lpObj->m_Index));
	}

	if (lpObj->MapNumber == GOD_OF_DARKNESS_MAP && g_GodOfDarkness.IsZoneUser(aIndex) == true && gt != 588 && gt != 589)	// dump 14068CF59
	{
		g_GodOfDarkness.UserLeave(aIndex);
	}

	if (lpObj->MapNumber == BOSSBATTLE_MAP)	// dump 14068CF84
	{
		g_BossBattleEvent.LeaveUser(aIndex);
	}

	if(DG_MAP_RANGE(lpObj->MapNumber) && mapNumber != lpObj->MapNumber)
	{
		g_DoppelGanger.UserLeave(lpObj, true);	// dump 14068CFB2 / 14068CFDD
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (result == 97)
		{
			if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
			{
				if (lpObj->m_btCsJoinSide != 1 && g_CastleSiege.GetCastleTowerAccessable() == FALSE)
				{
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,167), lpObj->m_Index, 1);
					return gObjMoveGateStay(lpObj, gt);
				}

				if (lpObj->m_btCsJoinSide == 0)
				{
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,168), lpObj->m_Index, 1);
					return gObjMoveGateStay(lpObj, gt);
				}
			}
			else if (bCastleOwnerGuildMaster == false && g_CastleSiege.CheckCastleOwnerUnionMember(lpObj->m_Index, false) == FALSE)	// S22 dump 14068D056: LiftAllyRequirement inside (9.5 TowerEntryWithoutAlliance let anyone in)
			{
				GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,169), lpObj->m_Index, 1);
				return gObjMoveGateStay(lpObj, gt);
			}
		}

		g_CastleSiege.ResetAccumulatedCrownTimeOnMove(aIndex);	// S22 ResetAccumulatedTimeAfterMove (dump 14068D067)
	}

	// dump 14068D0C0: Uniria / Dinorant in the pet slot cannot enter Atlans (text 3)
	if(mapNumber == MAP_INDEX_ATHLANSE && lpObj->m_btInvenPetPos != 0 && lpObj->m_wInvenPet != (WORD)-1 &&
		(lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type == ITEMGET(13,2) || lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type == ITEMGET(13,3)))
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,3),lpObj->m_Index,1);
		return gObjMoveGateStay(lpObj, gt);
	}

	// dump 14068D120: Icarus and Red Smoke Icarus need something to fly with; text 665
	if(mapNumber == MAP_INDEX_ICARUS || mapNumber == MAP_INDEX_RED_SMOKE_ICARUS)
	{
		if (gObjMoveGateCanFly(lpObj, true) == false)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,665),lpObj->m_Index,1);
			return gObjMoveGateStayOwnView(lpObj, gt);
		}

		if(lpObj->m_RecallMon >= 0)
		{
			GSProtocol.GCRecallMonLife(aIndex,60,0);
			gObjMonsterCallKill(aIndex);
		}
	}

	if (mapNumber == MAP_INDEX_HATCHERY)
	{
		if (g_Raklion.GetRaklionState() >= RAKLION_STATE_CLOSE_DOOR)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,297), lpObj->m_Index, 1);
			return gObjMoveGateStayOwnView(lpObj, gt);
		}

		if (gt == 290)
		{
			g_RaklionBattleUserMng.AddUserData(aIndex);
		}
	}

	if (mapNumber == MAP_INDEX_RAKLION)
	{
		if (gt == 292)
		{
			if (g_Raklion.GetRaklionState() >= RAKLION_STATE_CLOSE_DOOR)
			{
				GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,298), lpObj->m_Index, 1);
				return gObjMoveGateStayOwnView(lpObj, gt);
			}

			g_RaklionBattleUserMng.DeleteUserData(aIndex);
		}
		else
		{
			g_RaklionUtil.NotifyRaklionCurrentState(aIndex, g_Raklion.GetRaklionState(), g_Raklion.GetRaklionStateDetail());
		}
	}

	if(!KALIMA_MAP_RANGE(mapNumber) && KALIMA_MAP_RANGE(lpObj->MapNumber))
	{
		int iKalimaGateIndex = lpObj->m_iKalimaGateIndex;

		if(g_KalimaGate.DeleteKalimaGate(lpObj->m_Index))
		{
			g_Log.Add("[Kalima] [%s][%s] Kalima Gate Vanished - User MoveGate (SummonIndex:%d, EnterCount:%d)",lpObj->AccountID,lpObj->Name,iKalimaGateIndex,gObj[iKalimaGateIndex].m_cKalimaGateEnterCount);
		}
	}

	// dump 14068D575..14068D5A4: the VIP level of the map against the VIP level of the player (1404B65F0, -1 without a VipSystem entry)
	if(lpObj->Type == OBJ_USER && bCastleOwnerGuildMaster == false && g_MapAttr.CheckVIP(mapNumber) > g_VipSystem.GetVipLevel(lpObj->m_PlayerData->VipType))
	{
		MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID,415));
		return gObjMoveGateStayOwnView(lpObj, gt);
	}

	// dump 14068D5DD..14068D6EB: a player in the party matching cannot go to Chaos Castle, nor to a gens battle zone unless Gens
	// CanCreatePartyOnBattleZone; answered EF:09 -1 with no regen flag
	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->m_bUsePartyMatching == true &&
		(CC_MAP_RANGE(mapNumber) || (g_GensSystem.IsMapBattleZone(mapNumber) && g_GensSystem.CanGensCreatePartyOnBattleZone() == false)))
	{
		lpObj->RegenMapNumber = lpObj->MapNumber;
		lpObj->RegenMapX = lpObj->X;
		lpObj->RegenMapY = lpObj->Y;

		gObjClearViewport(lpObj);
		GSProtocol.GCTeleportSend(lpObj, gt, lpObj->MapNumber, lpObj->X, lpObj->Y, lpObj->Dir);

		PMSG_ANS_PARTYMATCHING_ERROR pMsg;
		PHeadSubSetB((LPBYTE)&pMsg, 0xEF, 0x09, sizeof(pMsg));

		pMsg.iResult = -1;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return FALSE;
	}

	// dump 14068D6F1: the Kanturu boss map outside the castle server; text 153
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE && mapNumber == MAP_INDEX_KANTURU_BOSS && gObjMoveGateCanFly(lpObj, false) == false)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,153),lpObj->m_Index,1);
		return gObjMoveGateStayOwnView(lpObj, gt);
	}

	if (lpObj->MapNumber != mapNumber)	// dump 14068D789: out of the instance contents before a move to another map
	{
		gObjLeaveInstanceContents(lpObj);
	}

	x = lpObj->X;
	y = lpObj->Y;
	mapNumber = lpObj->MapNumber;
	dir = lpObj->Dir;
	level = lpObj->Level;

	if(gGateC.GetGate(gt,(short &)x,(short &)y,(BYTE &)mapNumber,(BYTE &)dir,(short &)level) != -1 && g_MapAttr.CheckBlockEntry(mapNumber) == true)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,153),lpObj->m_Index,1);
		return gObjMoveGateStayOwnView(lpObj, gt);
	}

	// dump 14068D8B2..14068D99D: the gate level against the player level (no class reduction in S22), the master level added unless
	// CalcCharacter.ini NotAddMasterLevelToLevel; a lower player stays and his walk check position is reset
	if(level != 0)
	{
		if (lpObj->Type == OBJ_USER && g_ConfigRead.calc.NotAddMasterLevelToLevel == false)
		{
			userlevel += lpObj->m_PlayerData->MasterLevel;
		}

		if(userlevel < level)
		{
			char szTemp[256];
			wsprintf(szTemp,Lang.GetText(lpObj->m_iLangID,30),level);
			GSProtocol.GCServerMsgStringSend(szTemp,aIndex,1);

			movefail = 1;

			lpObj->RegenMapNumber = lpObj->MapNumber;
			lpObj->RegenMapX = lpObj->X;
			lpObj->RegenMapY = lpObj->Y;
			gObjSetWalkCheckPosition(lpObj, lpObj->X, lpObj->Y, lpObj->MapNumber);
		}
	}

	if(lpObj->m_IfState.use != 0 || lpObj->DieRegen != 0)
	{
		movefail = 1;
	}

	if (gObjGensCombatPenalty(lpObj) == true)	// dump 14068DA38: warped in the middle of a gens fight
	{
		GSProtocol.GCSendDisableReconnect(aIndex);
	}

	// dump 14068E30D: the failure answer with the current map, then Plugins\LuaAPI onMapTeleport (lambda ee578001)
	if (movefail != 0)
	{
		gObjViewportListProtocolDestroy(lpObj);
		GSProtocol.GCTeleportSend(lpObj, gt, lpObj->MapNumber, lpObj->X, lpObj->Y, lpObj->Dir);
		gObjViewportListProtocolCreate(lpObj);
		gObjClearViewport(lpObj);

		if (lpObj->m_Change >= 0)
		{
			gObjViewportListProtocolCreate(lpObj);
		}

		lpObj->RegenOk = 1;

		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE &&
			g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
		{
			g_CastleSiege.NotifySelfCsJoinSide(aIndex);
			g_CastleSiege.NotifyCsSelfLeftTime(aIndex);
		}

		LuaPlugin_OnMapTeleport(aIndex, gt);
		return FALSE;
	}

	if(gGateC.GetGate(gt,(short &)x,(short &)y,(BYTE &)mapNumber,(BYTE &)dir,(short &)level) != -1)
	{
		// the Illusion Temple transformations end out of Illusion Temple 1..5 and the league maps (dump 14068DAFE)
		if((lpObj->m_Change == 404 || lpObj->m_Change == 405) && (mapNumber < MAP_INDEX_ILLUSIONTEMPLE1 || mapNumber > MAP_INDEX_ILLUSIONTEMPLE5) &&
			!ITL_MAP_RANGE(mapNumber))
		{
			lpObj->m_Change = -1;
			gObjClearViewport(lpObj);
			gObjViewportListProtocolCreate(lpObj);
		}

		if(lpObj->MapNumber != mapNumber)
		{
			if(MAX_MAP_RANGE(mapNumber) == FALSE)
			{
				g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
				return FALSE;
			}

			short sSvrCode = g_MapServerManager.CheckMoveMapSvr(lpObj->m_Index,mapNumber,lpObj->m_sPrevMapSvrCode,lpObj->m_wMapSvrMoveData);

			// dump 14068DBBA..14068DC2B: the Chaos Castle, Blood Castle 1..7 and Devil Square maps are on the server of Loren Market, the
			// DoppelGanger maps on this server
			if (CC_MAP_RANGE(mapNumber) || (mapNumber >= MAP_INDEX_BLOODCASTLE1 && mapNumber <= MAP_INDEX_BLOODCASTLE7) || DS_MAP_RANGE(mapNumber))
			{
				sSvrCode = g_MapServerManager.CheckMoveMapSvr(lpObj->m_Index, MAP_INDEX_LORENMARKET, lpObj->m_sPrevMapSvrCode, lpObj->m_wMapSvrMoveData);
			}

			if (DG_MAP_RANGE(mapNumber))
			{
				sSvrCode = g_ConfigRead.server.GetGameServerCode();
			}

			if (sSvrCode != g_ConfigRead.server.GetGameServerCode())
			{
				if (sSvrCode == -1)
				{
					g_Log.AddC(TColor::Red, "[MapServerMng] Map Server Move Fail : CheckMoveMapSvr() == -1 [%s][%s] (%d)", lpObj->AccountID, lpObj->Name, lpObj->m_Index);
					return FALSE;
				}

				if (gGateC.CheckGateLevel(aIndex, gt) == 0)
				{
					gObjSetWalkCheckPosition(lpObj, lpObj->X, lpObj->Y, lpObj->MapNumber);
					gObjMoveGateStay(lpObj, gt);

					if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->MapNumber == MAP_INDEX_CASTLESIEGE &&
						g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
					{
						g_CastleSiege.NotifySelfCsJoinSide(aIndex);
						g_CastleSiege.NotifyCsSelfLeftTime(aIndex);
					}

					return FALSE;
				}

				if (lpObj->CloseType > 0)	// dump 14068DDA5
				{
					g_Log.Add("CloseType > 0 FALSE return [%s][%s]", lpObj->AccountID, lpObj->Name);
					GSProtocol.GCSendDisableReconnect(aIndex);
					return FALSE;
				}

				if (lpObj->MapNumber == MAP_INDEX_LORENMARKET && gt == 333)	// dump 14068DDD9
				{
					return FALSE;
				}

				GJReqMapSvrMove(lpObj->m_Index,sSvrCode,mapNumber,x,y);
				g_Log.Add("[MapServerMng] Request to Move Map Server : (%d) - [%s][%s] (%d)",sSvrCode,lpObj->AccountID,lpObj->Name,lpObj->m_Index);
				g_Log.Add("[MapServerMng] Request to Move Map Server : (%d / %d / %d)", mapNumber, x, y);
				return TRUE;
			}
		}

		// out of a Chaos Castle map or the duel room: the guild buff level again (dump 14068DE8B)
		if (lpObj->Type == OBJ_USER && IsGuildBuffBlockedMap(lpObj->MapNumber) == true && lpObj->m_PlayerData->GuildStatus >= 0)
		{
			GDReqGuildBuffInfo(lpObj->m_Index);
		}
	}

	if ( (mapNumber == MAP_INDEX_ARCA_WAR || mapNumber == MAP_INDEX_DEBENTER_ARCA_WAR) && g_ArcaBattle.IsArcaBattleServer() == TRUE && g_AcheronGuardianEvent.GetProcState() < 3)
	{
		if ( g_ArcaBattle.GetState() < 7 )
		{
			lpObj->RegenMapNumber = lpObj->MapNumber;
			lpObj->RegenMapX = lpObj->X;
			lpObj->RegenMapY = lpObj->Y;

			gObjClearViewportOfMine(lpObj);
			GSProtocol.GCTeleportSend(lpObj,gt,lpObj->MapNumber,lpObj->X,lpObj->Y,lpObj->Dir);

			if(lpObj->m_Change >= 0)
			{
				gObjViewportListProtocolCreate(lpObj);
			}

			lpObj->RegenOk = 1;
			return FALSE;
		}

		if (g_ArcaBattle.GetGuildMasterPos(lpObj, gt, x, y) == FALSE)
		{
			g_ArcaBattle.GetUserPos(gt, x, y);
		}

		g_ArcaBattle.SetUserMapInfo(lpObj, gt);
	}

	if(lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->MoveGate = gt;
	}

	lpObj->m_State = 32;

	WORD nCurrentMap = lpObj->MapNumber;

	g_Log.Add("[MoveMap][%s][%s] : (Before:Map:%d X:%d Y:%d) -> (New Map:%d X:%d Y:%d)",lpObj->AccountID,lpObj->Name,lpObj->MapNumber,lpObj->X,lpObj->Y,mapNumber,x,y);

	lpObj->X = x;
	lpObj->Y = y;
	lpObj->TX = x;
	lpObj->TY = y;
	lpObj->MapNumber = mapNumber;
	lpObj->Dir = dir;
	lpObj->PathCount = 0;
	lpObj->Teleport = 0;

	// dump 14068E0A7: into a DoppelGanger map the party matching ends (the leader cancels it, the others are answered EF:09 -2)
	if (lpObj->m_PlayerData->m_bUsePartyMatching && DG_MAP_RANGE(lpObj->MapNumber))
	{
		if (lpObj->m_PlayerData->m_bPartyMatchingLeader)
		{
			GDReqCancelPartyMatching(aIndex, 0);
		}
		else
		{
			PMSG_ANS_PARTYMATCHING_ERROR pMsg;

			PHeadSubSetB((LPBYTE)&pMsg, 0xEFu, 0x09, sizeof(pMsg));
			pMsg.iResult = -2;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		}
	}

	gObjViewportListProtocolDestroy(lpObj);
	GSProtocol.GCTeleportSend(lpObj, gt, mapNumber, lpObj->X, lpObj->Y, lpObj->Dir);
	gObjViewportListProtocolCreate(lpObj);
	gObjClearViewport(lpObj);

	if (lpObj->m_Change >= 0)
		gObjViewportListProtocolCreate(lpObj);

	lpObj->RegenMapNumber = mapNumber;
	lpObj->RegenMapX = x;
	lpObj->RegenMapY = y;
	lpObj->RegenOk = 1;

	if (nCurrentMap != mapNumber)
	{
		g_SendNPCInfo.SendNpcCoordinate(lpObj->m_Index, lpObj->MapNumber, 0);
		g_SendNPCInfo.SendPortalCoordinate(lpObj->m_Index, lpObj->MapNumber);
		GCSendExpBonusInfo(lpObj->m_Index);	// dump 14068E1FD: C2 FA:1A exp breakdown
	}

	if (g_DevilSquareFinal.m_bEVENT_ENABLE == true && lpObj->MapNumber == MAP_INDEX_DEVILSQUARE_FINAL &&
		g_DevilSquareFinal.m_nDSF_TYPE != 0 && g_DevilSquareFinal.m_bWinnerResultMsgSend == true)
	{
		g_DevilSquareFinal.SendDSFResult(lpObj->m_Index);
	}

	g_AntiAFK.CheckMap(aIndex);	// dump gObjMoveGate 14030E130
	g_CMuunSystem.CheckMuunItemMoveMapConditionMap(lpObj, mapNumber);	// dump gObjMoveGate 14068E249 (140554B20)
	gMSetBase.SendMapMonsterList(aIndex);	// dump 14068E257 (14054A600, C2 FA:A0)

	LuaPlugin_OnMoveMap(aIndex, mapNumber, x, y, gt);	// Plugins\LuaAPI onMoveMap (dump 14068E264..14068E2AF, lambda 0b57c2ef)

	if(lpObj->Type == OBJ_USER)
	{
		lpObj->m_LastTeleportTime = 10;

		g_NewPVP.Reset(*lpObj);

		if(gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_INVISABLE) != 0 && lpObj->MapNumber != MAP_INDEX_CASTLESIEGE)
		{
			gObjViewportListProtocolDestroy(lpObj);
		}
	}

	return TRUE;
}




void gObjTeleport(int aIndex, int map, int x, int y)
{

	if(aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax() - 1)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	gObjSetWalkCheckPosition(lpObj, x, y, map);	// dump 140695763

	// S22 IGC.GameServer_R_dump.exe sub_14068E450 (14068E49B): MAX_MAP_RANGE (140508A60), the instance maps are valid on the
	// instance server (MapNumberCheck refused every map from 200 up)
	if (MAX_MAP_RANGE(map) == FALSE)
	{
		g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
		return;
	}

	// dump 14068E4CD..14068E4F5: a map from 147 up only on the instance server and only an instance area (the flag 141E7CCB2 that
	// would allow any has no writer); refused with no log
	if (map >= 147 && (g_ConfigRead.server.GetServerType() != SERVER_INSTANCE || IS_INSTANCE_MAP(map) == false))
	{
		return;
	}

	if(gObj[aIndex].MapNumber != map)
	{
		short sSvrCode = g_MapServerManager.CheckMoveMapSvr(lpObj->m_Index,map,lpObj->m_sPrevMapSvrCode,lpObj->m_wMapSvrMoveData);

		if(sSvrCode != g_ConfigRead.server.GetGameServerCode())
		{
			if(sSvrCode == -1)
			{
				g_Log.AddC(TColor::Red, "[MapServerMng] Map Server Move Fail : CheckMoveMapSvr() == -1 [%s][%s] (%d)",lpObj->AccountID,lpObj->Name,lpObj->m_Index);
				return;
			}

			GJReqMapSvrMove(lpObj->m_Index,sSvrCode,map,x,y);
			g_Log.Add("[MapServerMng] Request to Move Map Server : (%d) - [%s][%s] (%d)",sSvrCode,lpObj->AccountID,lpObj->Name,lpObj->m_Index);
			return;
		}
	}

	if(lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 1)
	{
		GSProtocol.CGTradeCancelButtonRecv(lpObj->m_Index);
	}

	if(lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 6)
	{
		GSProtocol.CGWarehouseUseEnd(lpObj->m_Index);
	}

	// out of a Chaos Castle map or the duel room: the guild buff level again (dump 14068E647)
	if (lpObj->Type == OBJ_USER && IsGuildBuffBlockedMap(lpObj->MapNumber) == true && lpObj->m_PlayerData->GuildStatus >= 0)
	{
		GDReqGuildBuffInfo(aIndex);
	}

	g_CastleSiege.ResetAccumulatedCrownTimeOnMove(aIndex);	// S22 ResetAccumulatedTimeAfterMove (dump 140695782)

	int nCurrentMapNum = gObj[aIndex].MapNumber;

	lpObj->m_State = 32;
	gObj[aIndex].X = x;
	gObj[aIndex].Y = y;

	gObj[aIndex].TX = x;
	gObj[aIndex].TY = y;

	gObj[aIndex].MapNumber = map;
	gObj[aIndex].PathCount = 0;
	gObj[aIndex].Teleport = 0;

	// S22 IGC.GameServer_R_dump.exe sub_14068E450 (14068E6E6 / 14068E71C): a user leaves the mining state and the MU Helper Plus
	// gets the new position
	if (lpObj->Type == OBJ_USER)
	{
		if (lpObj->m_PlayerData->m_bIsMining)
		{
			g_MineSystem.CheckMoveMapWhileMining(aIndex);
		}

		g_MuHelperPlus.UserPositionSet(aIndex, map, x, y);
	}

	gObjViewportListProtocolDestroy(&gObj[aIndex]);
	GSProtocol.GCTeleportSend(&gObj[aIndex], 1, map, gObj[aIndex].X, gObj[aIndex].Y, gObj[aIndex].Dir);
	gObjViewportListProtocolCreate(&gObj[aIndex]);
	gObjClearViewport(&gObj[aIndex]);

	if(lpObj->m_Change >= 0)
	{
		gObjViewportListProtocolCreate(&gObj[aIndex]);
	}

	gObj[aIndex].RegenMapNumber = map;
	gObj[aIndex].RegenMapX = x;
	gObj[aIndex].RegenMapY = y;
	gObj[aIndex].RegenOk = 1;
	LuaPlugin_OnTeleport(aIndex, map, x, y);	// Plugins\LuaAPI (dump 14068E450, lambda f76399ec)
}




// dump 14068E870
// S22 IGC.GameServer_R_dump.exe sub_14068E870: loading acknowledgement and event indicators.
// Local correction: validate the playing user before changing its regeneration state.
void gObjMoveDataLoadingOK(int aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_PLAYING)
	{
		return;
	}

	g_Log.Add("[gObjMoveDataLoadingOK] Regenok [%s][%s] %d", lpObj->AccountID, lpObj->Name, lpObj->RegenOk);

	if(lpObj->RegenOk == 1)
	{
		lpObj->RegenOk = 2;
	}

	g_EventMapPoint.SendEventStates(aIndex);	// dump 14068E8DA: the open events of the group (90:00)
}




class CMagicInf* gObjGetMagic(LPOBJ lpObj, int mIndex)
{
	if ( mIndex < 0 || mIndex > lpObj->m_iMagicSize-1 )
	{
		g_Log.Add("Number of magic exceeds (%s %d)", __FILE__, __LINE__);
		return NULL;
	}

	if ( lpObj->Magic[mIndex].IsMagic() == FALSE )
	{
		return NULL;
	}

	return &lpObj->Magic[mIndex];
}

// dump 14068EA90: the skill of the object, checked against its energy and level requirement for a player (14068F700)
CMagicInf * gObjGetMagicSearch(LPOBJ lpObj, WORD skillnumber)
{
	if(skillnumber == 58)
	{
		skillnumber = 40;
	}

	if(skillnumber == 395)
	{
		skillnumber = 392;
	}

	int iMaxMagic = (lpObj->Type == OBJ_USER) ? MAGIC_SIZE : MAX_MONSTER_MAGIC;	// dump 14068EACC: 450 for a player, 20 for the rest

	if ( iMaxMagic > lpObj->m_iMagicSize )	// a user slot always has MAGIC_SIZE; never past the array of the object
	{
		iMaxMagic = lpObj->m_iMagicSize;
	}

	for(int n = 0; n < iMaxMagic; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 1)
		{
			if(lpObj->Magic[n].m_Skill == skillnumber)
			{
				if(gObjMagicEnergyCheck(lpObj, lpObj->Magic[n].m_Skill) == FALSE)
				{
					return NULL;
				}

				return &lpObj->Magic[n];
			}
		}
	}

	return NULL;
}




int	gObjMagicManaUse(LPOBJ lpObj, CMagicInf * lpMagic)
{
	float mana = lpObj->Mana;
	float DecreaseMana;

	if(lpObj->Type != OBJ_USER)
	{
		return false;
	}

	if(lpMagic == 0)
	{
		return false;
	}

	if (g_MasterLevelSkillTreeSystem.CheckMasterLevelSkill(lpMagic->m_Skill) == true)
	{
		DecreaseMana = MagicDamageC.SkillGetMana(lpMagic->m_Skill);
		DecreaseMana = (float)floor(DecreaseMana * g_MasterLevelSkillTreeSystem.GetMasterSkillManaIncRate(lpMagic->m_Level) + 0.5);	// S22 multiplier (dump 14051FAE0, as GetUseMana 14058E036)
	}

	else
	{
		DecreaseMana = MagicDamageC.SkillGetMana(lpMagic->m_Skill);
	}

	if (lpObj->Class == CLASS_RAGEFIGHTER)
	{
		DecreaseMana -= DecreaseMana * lpObj->m_PlayerData->m_MPSkillOpt.iMpsDecreaseMana_Monk / 100.0;
	}

	else
	{
		DecreaseMana -= DecreaseMana * lpObj->m_PlayerData->m_MPSkillOpt.iMpsDecreaseMana / 100.0;
	}

	if (DecreaseMana < 1.0)
		DecreaseMana = 1.0;

	mana -= DecreaseMana;

	if(mana < 0)
	{
		return -1;
	}

	g_SeasonPassMng.MissionProgress(lpObj->m_Index, SEASONPASS_MISSION_USE_MANA, (int)DecreaseMana);
	return mana;
}




// dump 14068EC90 (area UseSkill, teleports): in float the SkillGetBP + the Haste increase % (effect 110) - the socket AG reduction %
// (PlayerData+0x428), no master rate unlike CObjUseSkill::GetUseBP; the rest truncated to int, -1 when negative
int  gObjMagicBPUse(LPOBJ lpObj, CMagicInf * lpMagic)
{
	int bp = lpObj->BP;

	if(lpObj->Type != OBJ_USER)
	{
		return false;
	}

	if(lpMagic == 0)
	{
		return false;
	}

	float usebp = (float)MagicDamageC.SkillGetBP(lpMagic->m_Skill);

	usebp += (float)gObjGetTotalValueOfEffect(lpObj, EFFECTTYPE_HASTE_2) * (usebp / 100.0f);

	if (lpObj->m_PlayerData->m_btAGReduceRate != 0)
	{
		usebp -= usebp / 100.0f * (float)lpObj->m_PlayerData->m_btAGReduceRate;
	}

	bp = (int)((float)bp - usebp);

	if(bp < 0)
	{
		return -1;
	}

	return bp;
}

void gObjMagicAddEnergyCheckOnOff(int flag)
{
	g_EnergyCheckOff=flag;
}

// dump 14068ED70 (the skill of an orb / scroll, CGUseItemRecv): the required energy (10 less for the Dark Knight, 5 for the Elf
// and the Dark Lord) and command against the stats with the passives (GetAddStat type 1), the class, the master skill based on it
// and the SkillRequire table (CMagicDamage::IsRequireSkill 1405055A0)
int  gObjMagicAdd(LPOBJ lpObj, WORD Type, WORD Index, BYTE Level, WORD & SkillNumber)
{
	int skill = GetSkillNumberInex(Type,Index,Level);

	if(skill < 0)
	{
		g_Log.Add("Error: Unknown skill index (%s %d)", __FILE__, __LINE__);
		return -1;
	}

	if(g_EnergyCheckOff == 1)
	{
		int reqeng = MagicDamageC.SkillGetRequireEnergy(skill);

		if(reqeng < 0)
		{
			g_Log.Add("[%s][%s] Error: Not enough energy to use the skill [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Class, skill);
			return -1;
		}

		if(lpObj->Class == CLASS_KNIGHT)
		{
			reqeng -= 10;
		}
		else if(lpObj->Class == CLASS_ELF || lpObj->Class == CLASS_DARKLORD)
		{
			reqeng -= 5;
		}

		if(g_CharacterStatInfo.GetAddStat(lpObj, 3, 1) < max(reqeng, 0))
		{
			g_Log.Add("[%s][%s] Error: Not enough Energy to use the skill [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Class, skill);
			return -1;
		}
	}

	int reqleadership = MagicDamageC.GetskillRequireLeadership(skill);

	if(reqleadership < 0 || g_CharacterStatInfo.GetAddStat(lpObj, 4, 1) < reqleadership)
	{
		g_Log.Add("[%s][%s] Error: Not enough Command to use the skill [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Class, skill);
		return -1;
	}

	if(MagicDamageC.SkillGetRequireClass(lpObj->Class,lpObj->m_PlayerData->ChangeUP,skill) < 1)
	{
		g_Log.Add("[%s][%s] Error: The class is not allowed to use the skill [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Class, skill);
		return -1;
	}

	if(g_MasterLevelSkillTreeSystem.IsExistMLSBasedSkill(lpObj, skill) == TRUE )
	{
		return -1;
	}

	// dump 14068EF87: the skill needs its SkillRequire master skill at the required level (no log)
	if(MagicDamageC.IsRequireSkill(lpObj->m_Index, skill) < 0)
	{
		return -1;
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 1 && lpObj->Magic[n].m_Skill == skill)
		{
			g_Log.Add("[%s][%s] Error: Same skill already exists [%d][%d] (%s %d)", lpObj->AccountID, lpObj->Name, lpObj->Class, skill, __FILE__, __LINE__);
			return -1;
		}
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 0)
		{
			int iResult = lpObj->Magic[n].Set(Type,Index,Level);

			if(iResult < 0)
			{
				g_Log.Add("[%s][%s] Error: Same skill already exists [%d][%d] (%s %d)", lpObj->AccountID, lpObj->Name, lpObj->Class, iResult, __FILE__, __LINE__);
				return -1;
			}

			lpObj->MagicCount++;
			SkillNumber = iResult;
			return n;
		}
	}

	g_Log.Add("[%s][%s] Error: No space to add magic [%d][%d] (%s %d)", lpObj->AccountID, lpObj->Name, lpObj->Class, -1, __FILE__, __LINE__);
	return -1;
}




int  gObjMagicDel(LPOBJ lpObj, WORD aSkill, BYTE Level)
{
	if (g_MasterLevelSkillTreeSystem.MLS_WeaponSkillDel(lpObj, aSkill, Level) != FALSE) //season4 add-on
	{
		return -1;
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 1)
		{
			if(lpObj->Magic[n].m_Skill == aSkill)
			{
				lpObj->Magic[n].Clear();
				return n;
			}
		}
	}
	return -1;
}




int  gObjMagicAdd(LPOBJ lpObj, WORD aSkill, BYTE Level, int i4thGroup, int i4thLink)
{
	int skill = -1,n,reqeng;

	skill = -1;

	if(g_EnergyCheckOff == 1 && lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false)
	{
		reqeng = MagicDamageC.SkillGetRequireEnergy(aSkill);

		if(reqeng < 0)
		{
			g_Log.Add("error-L2: Skill energy not enough");
			return -1;
		}

		if((lpObj->m_PlayerData->Energy + lpObj->AddEnergy) < reqeng)
		{
			g_Log.Add("error-L2: Skill energy not enough");
			return -1;
		}
	}

	if(MagicDamageC.SkillGetRequireClass(lpObj->Class,lpObj->m_PlayerData->ChangeUP,aSkill) < 1 && lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false)
	{
		g_Log.Add("error-L2: His class is not allowed to use the skill [ID: %d]", aSkill);
		return -1;
	}

	if(g_MasterLevelSkillTreeSystem.IsExistMLSBasedSkill(lpObj, aSkill) == true)
	{
		return -1;
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 1)
		{
			if(lpObj->Magic[n].m_Skill == aSkill && lpObj->Magic[n].m_i4thGroup == i4thGroup && lpObj->Magic[n].m_i4thLink == i4thLink)
			{
				if (g_EnergyCheckOff == 0)
				{
					return -1;
				}

				g_Log.Add("Same skill already exists %d %d", lpObj->Magic[n].m_Skill,aSkill);
				return -1;
			}
		}
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 0)
		{
			skill = lpObj->Magic[n].Set(aSkill,Level);

			if(skill < 0)
			{
				g_Log.Add("Same magic already exists %s %d",__FILE__,__LINE__);
				return -1;
			}
			else
			{
				lpObj->Magic[n].m_i4thGroup = i4thGroup;
				lpObj->Magic[n].m_i4thLink = i4thLink;
				lpObj->MagicCount++;
				g_Log.Add("[gObjMagicAdd] (%s) %d - Skill:%d, Level:%d 4thGroup:%d 4thLink:%d", lpObj->Name, lpObj->MagicCount, aSkill, Level, i4thGroup, i4thLink);
				return n;
			}
		}
	}

	g_Log.Add("No space to add magic %s %d",__FILE__,__LINE__);
	return -1;
}




int gObjWeaponMagicAdd(LPOBJ lpObj, WORD aSkill, BYTE Level)
{
	int skill = -1,n;
	skill = -1;

	if(MagicDamageC.SkillGetRequireClass(lpObj->Class,lpObj->m_PlayerData->ChangeUP,aSkill) < 1)
	{
		return -1;
	}

	if(g_MasterLevelSkillTreeSystem.MLS_WeaponSkillAdd(lpObj, aSkill, Level) == true)
	{
		return -1;
	}

	for(int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		if(lpObj->Magic[n].IsMagic() == 0)
		{
			skill = lpObj->Magic[n].Set(aSkill,Level);
			if(skill < 0)
			{
				g_Log.Add("Same magic already exists %s %d",__FILE__,__LINE__);
				return -1;
			}
			else
			{
				lpObj->MagicCount++;
				g_Log.Add("[gObjWeaponMagicAdd] (%s) %d - Skill:%d, Level:%d", lpObj->Name, lpObj->MagicCount, aSkill, Level);
				return n;
			}
		}
	}
	g_Log.Add("No space to add magic %s %d",__FILE__,__LINE__);
	return -1;
}




int gObjMonsterMagicAdd(LPOBJ lpObj, WORD aSkill, BYTE Level)
{
	int skill = -1;
	for (int n=0; n<lpObj->m_iMagicSize ; n++)
	{
		if ( lpObj->Magic[n].IsMagic() == FALSE )
		{
			skill = lpObj->Magic[n].Set(aSkill, Level);

			if ( skill < 0 )
			{
				g_Log.Add("Same magic already exists %s %d",__FILE__, __LINE__);
				return -1;
			}

			lpObj->MagicCount++;
			return n;
		}
	}

	g_Log.Add("No space to add magic %s %d", __FILE__, __LINE__);
	return -1;
}




// dump 14068F700: a player needs the energy of the skill (10 less for a knight, 5 less for an elf and a dark lord) with
// the passive bonus (GetAddStat type 1) and its level, Level plus the master level unless NotAddMasterLevelToLevel
BOOL gObjMagicEnergyCheck(LPOBJ lpObj , WORD aSkill)
{
	if(lpObj->Type != OBJ_USER)
	{
		return TRUE;
	}

	int reqeng = MagicDamageC.SkillGetRequireEnergy(aSkill);

	if(reqeng < 0)
	{
		g_Log.Add("[%s][%s] Skill energy not enough %d", lpObj->AccountID, lpObj->Name, aSkill);
		return FALSE;
	}

	if(lpObj->Class == CLASS_KNIGHT)
	{
		reqeng -= 10;
	}
	else if(lpObj->Class == CLASS_ELF || lpObj->Class == CLASS_DARKLORD)
	{
		reqeng -= 5;
	}

	if(reqeng < 0)
	{
		reqeng = 0;
	}

	if(g_CharacterStatInfo.GetAddStat(lpObj, 3, 1) < reqeng)
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,147), reqeng);
		g_Log.Add("[%s][%s] Skill energy not enough %d", lpObj->AccountID, lpObj->Name, aSkill);
		return FALSE;
	}

	int reqlevel = MagicDamageC.SkillGetRequireLevel(aSkill);

	if(lpObj->Level + (g_ConfigRead.calc.NotAddMasterLevelToLevel == true ? 0 : lpObj->m_PlayerData->MasterLevel) < reqlevel)
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,666), reqlevel);
		g_Log.Add("[%s][%s] Skill level not enough %d", lpObj->AccountID, lpObj->Name, aSkill);
		return FALSE;
	}

	return TRUE;
}

BOOL gObjItemLevelUp(LPOBJ lpObj, int source, int target)
{
	if(source < 0 || source > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(target < 0 || target > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(lpObj->pInventory[source].IsItem() == 0)
	{
		return false;
	}

	if(lpObj->pInventory[source].m_Durability < 1.0f)	// dump 14068F895: a jewel stack without count is not used
	{
		return false;
	}

	if(lpObj->pInventory[target].IsItem() == 0)
	{
		return false;
	}

	BOOL bExceptionCheckResult = IsExceptionJewelOfBlessInchant(lpObj, source, target);

	if (bExceptionCheckResult)
	{
		return bExceptionCheckResult;
	}

	if (g_ItemUpgradeRestriction.IsAllowed(lpObj->pInventory[target].m_Type, ITEM_UPGRADE_BLESS) == false)	// dump 1400ACCE0
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,863));
		return false;
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[target], g_ItemRestriction.m_bAllowUseJewel) == true)	// dump 14068F935
	{
		return false;
	}

	// dump 14068F946: a pet (1406BE960) or a ride pet (KindB 79) with durability missing is repaired to its base durability instead
	// of levelled up; the ride pet counts for the SeasonPass mission 6 (repair guardian)
	CItem * lpTarget = &lpObj->pInventory[target];
	int iPetKind = ChaosMixGetPetItemType(lpTarget->m_Type);
	bool bRidePet = ItemAttribute[lpTarget->m_Type].ItemKindB == ITEM_KIND_B_RIDE_PET;

	if ((iPetKind != -1 || bRidePet == true) && lpTarget->m_BaseDurability > lpTarget->m_Durability)
	{
		lpTarget->m_Durability = (float)(int)lpTarget->m_BaseDurability;
		lpTarget->Convert(lpTarget->m_Type, lpTarget->m_Option1, lpTarget->m_Option2, lpTarget->m_Option3, lpTarget->m_NewOption,
			lpTarget->m_SetOption, lpTarget->m_ItemOptionEx, lpTarget->m_SocketOption, lpTarget->m_BonusSocketOption, lpTarget->m_PeriodItemOption, CURRENT_DB_VERSION);	// dump 14068F990: period flag CItem+0x106
		GSProtocol.GCItemDurSend(lpObj->m_Index, target, (BYTE)lpTarget->m_Durability, (iPetKind != 0) ? 0 : 0x7F);

		if (bRidePet == true)
		{
			g_SeasonPassMng.MissionProgress(lpObj->m_Index, SEASONPASS_MISSION_REPAIR_GUARDIAN, 1);
		}

		return true;
	}

	if (IsNotApplyJewelToItems(lpObj->pInventory[target].m_Type, lpObj->pInventory[target].IsSetItem(), -1, false) == TRUE)	// dump 14068FA81
	{
		return false;
	}

	if (g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[target].m_Type) && g_ConfigRead.data.common.LuckyItemAllowUseJewels == false)	//1.01.00
	{
		return false;
	}

	if (IsSetDropExcluded(lpObj->pInventory[target].m_Type) == true)	// dump 14068FAB0 / 14068FABF: the bound items take no Jewel of Bless
	{
		return false;
	}

	if(lpObj->pInventory[target].m_Level >= 6)
	{
		return false;
	}

	g_Log.Add("[%s][%s]Before using Jewel of Bless : (%s) serial:(%I64d)(%I64d)",lpObj->AccountID,lpObj->Name,lpObj->pInventory[target].GetName(),lpObj->pInventory[target].m_Number,lpObj->pInventory[target].m_Level);

	lpObj->pInventory[target].m_Level++;
	gObjMakePreviewCharSet(lpObj->m_Index);

	if(g_PentagramSystem.IsKindPentagram(lpObj->pInventory[target].m_Type) == false)
	{
		float levelitemdur = ItemGetDurability(lpObj->pInventory[target].m_Type,lpObj->pInventory[target].m_Level,lpObj->pInventory[target].IsExtItem(),lpObj->pInventory[target].IsSetItem());

		lpObj->pInventory[target].m_Durability = levelitemdur * lpObj->pInventory[target].m_Durability / lpObj->pInventory[target].m_BaseDurability;
	}

	lpObj->pInventory[target].Convert(
			lpObj->pInventory[target].m_Type,
			lpObj->pInventory[target].m_Option1,
			lpObj->pInventory[target].m_Option2,
			lpObj->pInventory[target].m_Option3,
			lpObj->pInventory[target].m_NewOption,
			lpObj->pInventory[target].m_SetOption,
			lpObj->pInventory[target].m_ItemOptionEx,
			lpObj->pInventory[target].m_SocketOption,
			lpObj->pInventory[target].m_BonusSocketOption,
			lpObj->pInventory[target].m_PeriodItemOption,	// dump 14068FBA5: period flag CItem+0x106
			CURRENT_DB_VERSION);

	g_Log.Add("[%s][%s]After using Jewel of Bless(%d) : (%s) serial:(%I64d)(%I64d)",lpObj->AccountID,lpObj->Name,lpObj->pInventory[source].m_Number,
			lpObj->pInventory[target].GetName(),lpObj->pInventory[target].m_Number,lpObj->pInventory[target].m_Level);
	return true;
}

BOOL gObjItemRandomLevelUp(LPOBJ lpObj, int source, int target)
{
	if(source < 0 || source > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(target < 0 || target > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(lpObj->pInventory[source].IsItem() == 0)
	{
		return false;
	}

	if(lpObj->pInventory[source].m_Durability < 1.0f)	// dump 14068FCD0: a jewel stack without count is not used
	{
		return false;
	}

	if(lpObj->pInventory[target].IsItem() == 0)
	{
		return false;
	}

	if (IsNotApplyJewelToItems(lpObj->pInventory[target].m_Type, lpObj->pInventory[target].IsSetItem(), -1, false) == TRUE)
	{
		return false;
	}

	if (g_ItemUpgradeRestriction.IsAllowed(lpObj->pInventory[target].m_Type, ITEM_UPGRADE_SOUL) == false)	// dump 1400ACCE0
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,863));
		return false;
	}

	if (g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[target].m_Type) && g_ConfigRead.data.common.LuckyItemAllowUseJewels == false)	// dump 14068FD6E
	{
		return false;
	}

	if (IsSetDropExcluded(lpObj->pInventory[target].m_Type) == true)	// dump 14068FD82 / 14068FD8D: the bound items (groups 5/6) take no Jewel of Soul
	{
		return false;
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[target], g_ItemRestriction.m_bAllowUseJewel) == true)	// dump 14068FD96..14068FDB6 (Lang 846), after the bound items
	{
		return false;
	}

	if(lpObj->pInventory[target].m_Level >= 9)
	{
		return false;
	}

	g_Log.Add("[%s][%s]Before using Jewel of Soul: (%s) serial:(%I64d)(%I64d)",
		lpObj->AccountID,lpObj->Name,lpObj->pInventory[target].GetName(),
		lpObj->pInventory[target].m_Number,lpObj->pInventory[target].m_Level);

	int _r = rand()%100;

	if(lpObj->pInventory[target].m_Option2)
	{
		if(_r < g_ConfigRead.data.common.SoulLuckRate)
		{
			lpObj->pInventory[target].m_Level++;
		}
		else
		{
			if(lpObj->pInventory[target].m_Level >= 7)
			{
				lpObj->pInventory[target].m_Level = 0;
			}
			else
			{
				lpObj->pInventory[target].m_Level--;

				if(lpObj->pInventory[target].m_Level < 0)
				{
					lpObj->pInventory[target].m_Level = 0;
				}
			}
		}
	}
	else
	{
		if(_r >= g_ConfigRead.data.common.SoulNoLuckRate)
		{
			if(lpObj->pInventory[target].m_Level >= 7)
			{
				lpObj->pInventory[target].m_Level = 0;
			}
			else
			{
				lpObj->pInventory[target].m_Level--;

				if(lpObj->pInventory[target].m_Level < 0)
				{
					lpObj->pInventory[target].m_Level = 0;
				}
			}
		}
		else
		{
			lpObj->pInventory[target].m_Level++;
		}
	}

	if(lpObj->pInventory[target].m_Level > 9)
	{
		lpObj->pInventory[target].m_Level = 9;
	}
	else
	{
		gObjMakePreviewCharSet(lpObj->m_Index);
	}

	// dump 14068FEC8: the pentagrams by item kind (IsKindPentagram 1405BC520, the mastery ones too) keep their durability
	if (g_PentagramSystem.IsKindPentagram(lpObj->pInventory[target].m_Type) == false)
	{
		float levelitemdur = ItemGetDurability(lpObj->pInventory[target].m_Type,lpObj->pInventory[target].m_Level,lpObj->pInventory[target].IsExtItem(),lpObj->pInventory[target].IsSetItem());

		lpObj->pInventory[target].m_Durability = levelitemdur * lpObj->pInventory[target].m_Durability / lpObj->pInventory[target].m_BaseDurability;
	}

	// dump 14068FF28..14068FFA0: Convert with the item's own sockets, bonus option and period flag (CItem+0x106)
	lpObj->pInventory[target].Convert(
			lpObj->pInventory[target].m_Type,
			lpObj->pInventory[target].m_Option1,
			lpObj->pInventory[target].m_Option2,
			lpObj->pInventory[target].m_Option3,
			lpObj->pInventory[target].m_NewOption,
			lpObj->pInventory[target].m_SetOption,
			lpObj->pInventory[target].m_ItemOptionEx,
			lpObj->pInventory[target].m_SocketOption,
			lpObj->pInventory[target].m_BonusSocketOption,
			lpObj->pInventory[target].m_PeriodItemOption,
			CURRENT_DB_VERSION);

	g_Log.Add("[%s][%s]After using Jewel of Soul(%d) : (%s) serial:(%I64d)(%I64d)",lpObj->AccountID,lpObj->Name,lpObj->pInventory[source].m_Number,
			lpObj->pInventory[target].GetName(),lpObj->pInventory[target].m_Number,lpObj->pInventory[target].m_Level);

	if(g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(&lpObj->pInventory[target])== 1)
	{
		if(g_kJewelOfHarmonySystem.IsActive(&lpObj->pInventory[target]) == 0)
		{
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,271),lpObj->m_Index,1);
		}
	}

	return true;
}

BOOL gObjItemRandomOption3Up(LPOBJ lpObj, int source, int target)
{
	if(source < 0 || source > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(target < 0 || target > MAIN_INVENTORY_SIZE -1)
	{
		return false;
	}

	if(lpObj->pInventory[source].IsItem() == 0)
	{
		return false;
	}

	if(lpObj->pInventory[source].m_Durability < 1.0f)	// dump 1406900DD: a jewel stack without count is not used
	{
		return false;
	}

	if(lpObj->pInventory[target].IsItem() == 0)
	{
		return false;
	}

	if (IsNotApplyJewelToItems(lpObj->pInventory[target].m_Type, lpObj->pInventory[target].IsSetItem(), -1, false) == TRUE)
	{
		return false;
	}

	// dump 140690133..140690148: no pentagram by item kind and no ItemKindB 80
	if (g_PentagramSystem.IsKindPentagram(lpObj->pInventory[target].m_Type) == true || GetItemKindB(lpObj->pInventory[target].m_Type) == ITEM_KIND_B_WING_POWER)
	{
		return false;
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[target], g_ItemRestriction.m_bAllowUseJewel) == true)	// dump 14069014A (before the upgrade restriction)
	{
		return false;
	}

	if (g_ItemUpgradeRestriction.IsAllowed(lpObj->pInventory[target].m_Type, ITEM_UPGRADE_LIFE) == false)	// dump 1406901B3 (1400ACCE0)
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,863));
		return false;
	}

	g_Log.Add("[%s][%s]Before using Jewel of Bless : (%s) serial:(%I64d)(%I64d)",
		lpObj->AccountID,lpObj->Name,
		lpObj->pInventory[target].GetName(),
		lpObj->pInventory[target].m_Number,
		lpObj->pInventory[target].m_Option3);

	int _r = rand() % 100 + 1;	// dump 14069022B: 1..100 (1406AFB90)
	char maxopt = g_ConfigRead.data.common.Is28Opt == true ? 7 : 4;	// 1404EBA30

	if (lpObj->pInventory[target].m_Option3 >= maxopt)
	{
		return false;
	}

	CItem * lpTarget = &lpObj->pInventory[target];

	if (_r > g_ConfigRead.data.common.LifeRate)	// dump 140690251
	{
		lpTarget->m_Option3 = 0;
	}
	else if (GetItemKindA(lpTarget->m_Type) == ITEM_KIND_A_WING && lpTarget->m_Option3 == 0)
	{
		// dump 14069025E..140690407: the first level of a wing sets its random wing options by ItemKindB
		int iKindB = GetItemKindB(lpTarget->m_Type);

		if (iKindB == ITEM_KIND_B_WING_2ND || iKindB == ITEM_KIND_B_RAGEFIGHTER_CAPE)
		{
			lpTarget->m_NewOption &= 0xDF;

			if ((rand() & 1) == 0)
			{
				lpTarget->m_NewOption |= 0x20;
			}
		}

		if (iKindB == ITEM_KIND_B_WING_3RD || iKindB == ITEM_KIND_B_WING_2_5 || iKindB == ITEM_KIND_B_WING_4TH)
		{
			lpTarget->m_NewOption &= 0xEF;
			lpTarget->m_NewOption &= 0xDF;

			if ((rand() & 1) == 0)
			{
				if (rand() % 1000 < 400)
				{
					lpTarget->m_NewOption |= 0x10;
				}
			}
			else
			{
				if (rand() % 1000 < 300)
				{
					lpTarget->m_NewOption |= 0x20;
				}
			}
		}
		else if (iKindB == ITEM_KIND_B_MONSTER_WING)
		{
			lpTarget->m_NewOption &= 0xEF;

			if ((rand() & 1) == 0)
			{
				lpTarget->m_NewOption |= 0x10;
			}
		}

		lpTarget->m_Option3++;
	}
	else
	{
		lpTarget->m_Option3++;
	}

	gObjMakePreviewCharSet(lpObj->m_Index);

	float levelitemdur = ItemGetDurability(lpObj->pInventory[target].m_Type,lpObj->pInventory[target].m_Level,lpObj->pInventory[target].IsExtItem(),lpObj->pInventory[target].IsSetItem());

	lpObj->pInventory[target].m_Durability = levelitemdur * lpObj->pInventory[target].m_Durability / lpObj->pInventory[target].m_BaseDurability;

	lpObj->pInventory[target].Convert(
			lpObj->pInventory[target].m_Type,
			lpObj->pInventory[target].m_Option1,
			lpObj->pInventory[target].m_Option2,
			lpObj->pInventory[target].m_Option3,
			lpObj->pInventory[target].m_NewOption,
			lpObj->pInventory[target].m_SetOption,
			lpObj->pInventory[target].m_ItemOptionEx,
			lpObj->pInventory[target].m_SocketOption,
			lpObj->pInventory[target].m_BonusSocketOption,
			lpObj->pInventory[target].m_PeriodItemOption,	// dump 140690489: period flag CItem+0x106
			CURRENT_DB_VERSION);

	g_Log.Add("[%s][%s]After using Jewel of Bless(%d) : (%s) serial:(%I64d)(%I64d)",lpObj->AccountID,lpObj->Name,lpObj->pInventory[source].m_Number,
			lpObj->pInventory[target].GetName(),lpObj->pInventory[target].m_Number,lpObj->pInventory[target].m_Option3);

	unsigned char NewOption[MAX_EXOPTION_SIZE];

	ItemIsBufExOption(NewOption,&lpObj->pInventory[target]);

	g_Log.Add("[%s][%s] JewelofLife Result [%d,%s,%d,%d,%d,%d]serial:[%I64d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d]",
			lpObj->AccountID,lpObj->Name,target,lpObj->pInventory[target].GetName(),
			lpObj->pInventory[target].m_Level,lpObj->pInventory[target].m_Option1,lpObj->pInventory[target].m_Option2,
			lpObj->pInventory[target].m_Option3,lpObj->pInventory[target].m_Number,
			BYTE(lpObj->pInventory[target].m_Durability),NewOption[0],NewOption[1],NewOption[2],NewOption[3],
			NewOption[4],NewOption[5],NewOption[6]);

	return true;
}







BOOL gObjTargetGuildWarCheck(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	if(lpObj->Type != OBJ_USER)
	{
		return false;
	}

	if(lpTargetObj->Type != OBJ_USER)
	{
		return false;
	}

	if(lpObj->m_PlayerData->GuildNumber < 1 || lpTargetObj->m_PlayerData->GuildNumber < 1)
	{
		return false;
	}

	if(lpObj->m_PlayerData->lpGuild->WarState != 1 || lpTargetObj->m_PlayerData->lpGuild->WarState != 1)
	{
		return false;
	}

	if(strcmp(lpObj->m_PlayerData->lpGuild->TargetGuildName,lpTargetObj->m_PlayerData->lpGuild->Name))
	{
		return false;
	}
	return true;
}




void gObjGuildWarEndSend(LPOBJ lpObj, BYTE Result1, BYTE Result2)
{
	if(lpObj == 0)
	{
		g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
		return;
	}

	if(lpObj->m_PlayerData->lpGuild == 0)
	{
		g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
		return;
	}

	if(lpObj->m_PlayerData->lpGuild->WarState != 1)
	{
		g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
		return;
	}

	if(lpObj->m_PlayerData->lpGuild->lpTargetGuildNode == 0)
	{
		g_Log.Add("error-L3 : %s %d",__FILE__,__LINE__);
		return;
	}

	if(Result1 == 1)
	{
		gObjGuildWarItemGive(lpObj->m_PlayerData->lpGuild,lpObj->m_PlayerData->lpGuild->lpTargetGuildNode);
	}
	else if(Result1 == 3)
	{
		gObjGuildWarItemGive(lpObj->m_PlayerData->lpGuild->lpTargetGuildNode,lpObj->m_PlayerData->lpGuild);
	}
	else if(Result1 == 1)
	{
		gObjGuildWarItemGive(lpObj->m_PlayerData->lpGuild->lpTargetGuildNode,lpObj->m_PlayerData->lpGuild);
	}

	for(int n = 0; n < MAX_USER_GUILD;n++)
	{
		if(lpObj->m_PlayerData->lpGuild->Use[n] && lpObj->m_PlayerData->lpGuild->Index[n] >= 0)
		{
			gObj[lpObj->m_PlayerData->lpGuild->Index[n]].IsInBattleGround = 0;
			GSProtocol.GCGuildWarEnd(lpObj->m_PlayerData->lpGuild->Index[n],Result1,lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Name);
		}
	}

	for(int n = 0; n < MAX_USER_GUILD;n++)
	{
		if(lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Use[n] && lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Index[n] >= 0)
		{
			gObj[lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Index[n]].IsInBattleGround = 0;
			GSProtocol.GCGuildWarEnd(lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Index[n],Result2,lpObj->m_PlayerData->lpGuild->Name);
		}
	}

	// dump 140690B63: the notice shows the PlayScore (+0x59D) of each guild, not the results
	TNotice::AllSendNoticeLang(0, 416, lpObj->m_PlayerData->lpGuild->Name, lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->Name,
		lpObj->m_PlayerData->lpGuild->PlayScore, lpObj->m_PlayerData->lpGuild->lpTargetGuildNode->PlayScore);
}

void gObjGuildWarEndSend(_GUILD_INFO_STRUCT * lpGuild1, _GUILD_INFO_STRUCT * lpGuild2, BYTE Result1, BYTE Result2)
{
	if(lpGuild1 == 0 || lpGuild2 == 0)
	{
		return;
	}

	if(lpGuild1->WarState != 1 || lpGuild2->WarState != 1)
	{
		return;
	}

	for(int n = 0; n < MAX_USER_GUILD;n++)
	{
		if(lpGuild1->Use[n] && lpGuild1->Index[n] >= 0)
		{
			gObj[lpGuild1->Index[n]].IsInBattleGround = 0;
			GSProtocol.GCGuildWarEnd(lpGuild1->Index[n],Result1,lpGuild2->Name);
		}
	}

	for(int n = 0; n < MAX_USER_GUILD;n++)
	{
		if(lpGuild2->Use[n] && lpGuild2->Index[n] >= 0)
		{
			gObj[lpGuild2->Index[n]].IsInBattleGround = 0;
			GSProtocol.GCGuildWarEnd(lpGuild2->Index[n],Result2,lpGuild1->Name);
		}
	}

	TNotice::AllSendNoticeLang(0, 416, lpGuild1->Name, lpGuild2->lpTargetGuildNode->Name, Result1, Result2);
}




void gObjGuildWarEnd(_GUILD_INFO_STRUCT * lpGuild, _GUILD_INFO_STRUCT * lpTargetGuild)
{
	if(lpGuild == 0 || lpTargetGuild == 0)
	{
		return;
	}

	lpGuild->WarDeclareState = 0;
	lpGuild->WarState = 0;

	if(lpTargetGuild != 0)
	{
		lpTargetGuild->WarDeclareState = 0;
		lpTargetGuild->WarState = 0;

		if(lpGuild->lpTargetGuildNode != 0)
		{
			_GUILD_INFO_STRUCT * lpTguild = lpGuild->lpTargetGuildNode;

			lpGuild->lpTargetGuildNode = 0;
			lpTguild->lpTargetGuildNode = 0;
		}
	}
	else
	{
		lpGuild->lpTargetGuildNode = 0;
	}
}




BOOL gObjGuildWarProc(_GUILD_INFO_STRUCT * lpGuild1, _GUILD_INFO_STRUCT * lpGuild2, int score)
{
	int totalscore;
	int n;
	int maxscore;
	char szTemp[0x100];

	if(lpGuild1 == 0 || lpGuild2 == 0)
	{
		return false;
	}

	totalscore = 1;
	maxscore = 20;

	lpGuild1->PlayScore += score;

	wsprintf(szTemp,"%s ( %d ) VS %s ( %d )",lpGuild1->Name,lpGuild1->PlayScore,lpGuild2->Name,lpGuild2->PlayScore);
	g_Log.Add(szTemp);

	if(lpGuild1->WarType == 1)
	{
		SetBattleTeamScore(lpGuild1->BattleGroundIndex,lpGuild1->BattleTeamCode,lpGuild1->PlayScore);
		maxscore = 100;
	}
	else
	{
		maxscore = 20;
	}

	cManager.BattleInfoSend(GetBattleTeamName(0,0),GetBattleTeamScore(0,0),GetBattleTeamName(0,1),GetBattleTeamScore(0,1));

	if(lpGuild1->PlayScore >= maxscore)
	{
		if(lpGuild1->PlayScore > maxscore && lpGuild2->PlayScore == 0)
		{
			totalscore = 3;
		}
		else if(lpGuild1->PlayScore > maxscore && lpGuild2->PlayScore <= 10)
		{
			totalscore = 2;
		}

		lpGuild1->TotalScore += totalscore;
		DGGuildScoreUpdate(lpGuild1->Name,lpGuild1->TotalScore);
		DGGuildScoreUpdate(lpGuild2->Name,lpGuild2->TotalScore);

		lpGuild1->PlayScore = 0;
		lpGuild2->PlayScore = 0;

		return true;
	}

	for(int n = 0; n < MAX_USER_GUILD; n++)
	{
		if(lpGuild1->Use[n] && lpGuild1->Index[n] >= 0)
		{
			GSProtocol.GCGuildWarScore(lpGuild1->Index[n]);
		}
	}

	for(int n = 0; n < MAX_USER_GUILD; n++)
	{
		if(lpGuild2->Use[n] && lpGuild2->Index[n] >= 0)
		{
			GSProtocol.GCGuildWarScore(lpGuild2->Index[n]);
		}
	}
	return false;
}




BOOL gObjGuildWarCheck(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	int score = 1;

	if(gObjTargetGuildWarCheck(lpObj,lpTargetObj)==0)
	{
		return false;
	}

	if(strcmp(lpTargetObj->Name,lpTargetObj->m_PlayerData->lpGuild->Names[0])==0)
	{
		score = 2;
	}

	_GUILD_INFO_STRUCT * lpGuild = lpObj->m_PlayerData->lpGuild;
	_GUILD_INFO_STRUCT * lpTargetGuild = lpTargetObj->m_PlayerData->lpGuild;

	if(gObjGuildWarProc(lpGuild,lpTargetGuild,score)==1)
	{
		if(lpGuild->WarType == 1)
		{
			gObjGuildWarEndSend(lpGuild,lpTargetGuild,1,0);
			gBattleGroundEnable(lpGuild->BattleGroundIndex,0);
			gObjGuildWarEnd(lpGuild,lpTargetGuild);
			cManager.BattleInfoSend(GetBattleTeamName(0,0),255,GetBattleTeamName(0,1),255);
		}
		else
		{
			gObjGuildWarEndSend(lpObj,1,0);
			gObjAddMsgSendDelay(lpObj,4,lpObj->m_Index,2000,0);
		}
	}
	return true;
}




BOOL gObjGuildWarMasterClose(LPOBJ lpObj)
{
	if(lpObj->m_PlayerData->GuildNumber < 1)
	{
		return false;
	}

	if(strcmp(lpObj->m_PlayerData->lpGuild->Names[0],lpObj->Name))
	{
		return false;
	}

	gObjGuildWarEndSend(lpObj,3,2);

	if(lpObj->m_PlayerData->lpGuild->WarType == 1 && lpObj->m_PlayerData->lpGuild->BattleGroundIndex < 1)
	{
		gBattleGroundEnable(lpObj->m_PlayerData->lpGuild->BattleGroundIndex,0);
		cManager.BattleInfoSend(GetBattleTeamName(0,0),255,GetBattleTeamName(0,1),255);
	}
	gObjGuildWarEnd(lpObj->m_PlayerData->lpGuild,lpObj->m_PlayerData->lpGuild->lpTargetGuildNode);
	return true;
}




int gObjGuildWarItemGive(_GUILD_INFO_STRUCT * lpWinGuild, _GUILD_INFO_STRUCT * lpLoseGuild)
{
	return true;
	int n;
	int r_userindex[MAX_USER_GUILD];
	int r_usercount;

	for(int n = 0; n < MAX_USER_GUILD; n++)
	{
		if(lpLoseGuild->Use[n] > 0)
		{
			r_userindex[r_usercount] = lpLoseGuild->Index[n];
			r_usercount++;
		}
	}

	if(r_usercount < 1)
	{
		g_Log.Add("error2: No user in the loser guild  is in game %s %d",__FILE__,__LINE__);
		return false;
	}

	int lose_user = r_userindex[rand()%r_usercount];

	if(lose_user < 0)
	{
		g_Log.Add("error2: No user in the loser guild  is in game %s %d",__FILE__,__LINE__);
		return false;
	}

	if(gObj[lose_user].Connected < PLAYER_PLAYING)
	{
		g_Log.Add("error2: No user in the loser guild  is in game %s %d",__FILE__,__LINE__);
		return false;
	}

	r_usercount = 0;

	for(int n = 0; n < MAX_USER_GUILD;n++)
	{
		if(lpWinGuild->Use[n] > 0)
		{
			r_userindex[r_usercount] = lpWinGuild->Index[n];
			r_usercount++;
		}
	}

	if(r_usercount < 1)
	{
		g_Log.Add("error2: No user in the winner guild is in game");
		return false;
	}

	int win_user = r_userindex[rand()%r_usercount];

	if(win_user < 0)
	{
		g_Log.Add("error2: No user in the winner guild is in game");
		return false;
	}

	if(gObj[win_user].Connected < PLAYER_PLAYING)
	{
		g_Log.Add("error2: No user in the winner guild is in game");
		return false;
	}

	LPOBJ lpObj = &gObj[lose_user];

	int count = 24;

	int number;

	while(count--)
	{
		number = rand()%12;

		if(lpObj->pInventory[number].IsItem()==1)
		{
			if(gObjInventoryInsertItem(win_user,lpObj->pInventory[number]) != 0xFF)
			{
				return true;
			}
			break;
		}
	}

	count = 64;

	while(count--)
	{
		number = rand()%64+12;

		if(lpObj->pInventory[number].IsItem()==1)
		{
			if(gObjInventoryInsertItem(win_user,lpObj->pInventory[number]) != 0xFF)
			{
				return true;
			}
			break;
		}
	}
	return true;
}




int gObjGetPkTime(LPOBJ lpObj, int& hour, int& min)
{
	int pktime = 0;

	if(lpObj->m_PK_Time > 0)
	{
		pktime = lpObj->m_PK_Time / 60;
	}

	if(lpObj->m_PK_Level == 4)
	{
		hour = (180 - pktime) / 60;
		min = (180 - pktime) % 60;
		return true;
	}

	if(lpObj->m_PK_Level == 5)
	{
		hour = (360 - pktime) / 60;
		min = (360 - pktime) % 60;
		return true;
	}

	if(lpObj->m_PK_Level >= 6)
	{
		hour = (((lpObj->m_PK_Count - 3) * 60 + 540) - pktime) / 60;
		min = (((lpObj->m_PK_Count - 3) * 60 + 540) - pktime) % 60;
		return true;
	}

	return false;
}







// S22 IGC.GameServer_R_dump.exe sub_1406914C0: index validation precedes owner lookup, then monster type and reciprocal recall ownership.
// Preserve the connected-only summon-link clear, owner-link clear and deletion order; local SDK binds each validated role once.
void gObjMonsterCallKill(int aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpOwner = &gObj[aIndex];

	g_Log.Add("[Summon Monster] [%s][%s] Try to Kill Summoned Monster", lpOwner->AccountID, lpOwner->Name);

	int iSummonIndex = lpOwner->m_RecallMon;

	if (ObjectMaxRange(iSummonIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpSummon = &gObj[iSummonIndex];

	if (lpSummon->Type != OBJ_MONSTER || lpSummon->m_RecallMon != aIndex)
	{
		return;
	}

	if (gObjIsConnected(iSummonIndex) == 1)
	{
		g_Log.Add("[Summon Monster] [%s][%s] Try to Kill Summoned Monster - Found Summoned Monster (SummonIndex:%d)", lpOwner->AccountID, lpOwner->Name, iSummonIndex);
		lpSummon->m_RecallMon = -1;
	}

	lpOwner->m_RecallMon = -1;
	gObjDel(iSummonIndex);

	g_Log.Add("[Summon Monster] [%s][%s] Try to Kill Summoned Monster - Finished to Kill Summoned Monster (SummonIndex:%d)", lpOwner->AccountID, lpOwner->Name, iSummonIndex);
}




// S22 IGC.GameServer_R_dump.exe sub_140691610: 8 tiles around the user, MAX_MAP_RANGE (instance maps on the instance server),
// not in an Imperial Guardian instance (1404DB140 IsGaionInstanceMap), free target tile and the user out of the safe zone.
// The port rejected every instance map and the Imperial Guardian base maps
BOOL gObjCheckTeleportArea(int aIndex, BYTE x, BYTE y)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (x < (lpObj->X - 8) || x > (lpObj->X + 8) || y < (lpObj->Y - 8) || y > (lpObj->Y + 8))
	{
		return false;
	}

	int mapnumber = lpObj->MapNumber;

	if (MAX_MAP_RANGE(mapnumber) == FALSE)
	{
		return false;
	}

	if (IsGaionInstanceMap(mapnumber) == true)
	{
		return false;
	}

	unsigned char attr = MapC[mapnumber].GetAttr(x,y);

	if(attr)
	{
		return false;
	}

	attr = MapC[mapnumber].GetAttr(lpObj->X,lpObj->Y);

	if(attr & 1)
	{
		return false;
	}

	return true;
}

// dump 140691730
bool gObjCheckMoveArea(int aIndex, int X, int Y, int iRange)
{
	if(!ObjectMaxRange(aIndex))
		return false;

	LPOBJ lpObj = &gObj[aIndex];

	int iXDiff = abs(lpObj->X - X);
	int iYDiff = abs(lpObj->Y - Y);

	if (iXDiff > iRange || iYDiff > iRange)
	{
		return false;
	}

	return true;
}

// S22 (dump CGUseItemRecv): Common.ini [Potions] rate, at most 100, a tenth with Paralysis (reduced effectiveness of potions)
int gObjGetPotionRecRate(LPOBJ lpObj, int iRate)
{
	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE)
	{
		iRate /= 10;
	}

	return iRate > 100 ? 100 : iRate;
}

// S22 IGC.GameServer_R_dump.exe sub_1406943A0: Elite healing / mana potion; 100 or more fills up (a tenth with Paralysis), a lower
// rate adds rate percent of the maximum. The dump (1406944DB) adds rate times the maximum without dividing by 100, so every rate
// from 1 to 99 fills up as well; ours applies the configured percent. The delay (0xFD), the Labyrinth missions 5 / 6 and the
// durability of the potion are done by the caller CGUseItemRecv
void gObjUseElitePotion(LPOBJ lpObj, int iRate, double & fValue, double fMax)
{
	if (iRate >= 100)
	{
		if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE)
		{
			int iValue = (int)(fMax / 10.0 + fValue);
			fValue = iValue <= fMax ? (double)iValue : fMax;
		}
		else
		{
			fValue = fMax;
		}

		return;
	}

	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE)
	{
		iRate /= 10;
	}

	fValue += (float)iRate * (float)fMax / 100.0f;

	if (fValue > fMax)
	{
		fValue = fMax;
	}
}

// S22 (dump 1406A2DA0): interface state of a user (use 2 bits, state 4 bits, type), logged with the caller name
void gObjSetIfState(int aIndex, BYTE btUse, BYTE btState, BYTE btType, const char * szFunction)
{
	LPOBJ lpObj = &gObj[aIndex];

	lpObj->m_IfState.use = btUse;
	lpObj->m_IfState.state = btState;
	lpObj->m_IfState.type = btType;

	if (lpObj->Type == OBJ_USER)
	{
		g_Log.AddC(TColor::LightPink, "[%s][%s] Set Use: [%d] State: [%d] Type: [%d]", szFunction, lpObj->Name, btUse, btState, btType);
	}
}

// S22 (dump 1406941A0): stat potions 14,78..82 (strength, agility, vitality, energy, command), a period buff of
// ItemAddOption.xml. The command potion is only for the Dark Lord. The time left is added up to less than 50 days. The dump
// only requests the period item insert (1405C4B90); here SetPeriodItemInfo also gives the buff, as the port did
void gObjUseStatBuffPotion(LPOBJ lpObj, int pos)
{
	if (lpObj == NULL || lpObj->Type != OBJ_USER)
	{
		return;
	}

	CItem * lpItem = &lpObj->pInventory[pos];

	if (lpItem->m_Type == ITEMGET(14,82) && lpObj->Class != CLASS_DARKLORD)
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, pos, lpItem->m_Durability, 1);
		return;
	}

	LPITEMEFFECT lpEffect = g_ItemAddOption.GetItemEffectData(lpItem->m_Type);
	LPBUFF_EFFECT_DATE lpBuffData = g_BuffEffectSlot.GetEffectDataFromItemCode(lpItem->m_Type);

	if (lpEffect == NULL || lpBuffData == NULL)
	{
		return;
	}

	int iDuration = lpEffect->iEffectValidTime;
	int iRemainTime = gObjGetItemBuffRemainTime(lpObj, lpItem->m_Type);	// 14030B910

	if (iRemainTime > 0)
	{
		iDuration += iRemainTime;

		if (iDuration >= 4320000)
		{
			GSProtocol.GCItemUseSpecialTimeSend(lpObj->m_Index, 3, 0);
			return;
		}
	}

	g_PeriodItemEx.SetPeriodItemInfo(lpObj, lpItem->m_Type, 0, iDuration);

	lpItem->m_Durability -= 1.0f;

	if (lpItem->m_Durability <= 0.0f)
	{
		gObjInventoryItemSet(lpObj->m_Index, pos, -1);
		lpItem->Clear();
		GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, pos, 1);
	}
	else
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, pos, lpItem->m_Durability, 1);
	}
}

// S22 (dump CGUseItemRecv): AntiHack.ini *PotionDelayTime between two potions of the same group
bool gObjCheckPotionDelay(LPOBJ lpObj, int iItemType)
{
	int iDelayType = -1;

	if (iItemType >= ITEMGET(14,0) && iItemType <= ITEMGET(14,3))
	{
		iDelayType = POTION_DELAY_HEALING;
	}
	else if (iItemType >= ITEMGET(14,4) && iItemType <= ITEMGET(14,6))
	{
		iDelayType = POTION_DELAY_MANA;
	}
	else if (iItemType >= ITEMGET(14,38) && iItemType <= ITEMGET(14,40))
	{
		iDelayType = POTION_DELAY_COMPLEX;
	}
	else if (iItemType >= ITEMGET(14,35) && iItemType <= ITEMGET(14,37))
	{
		iDelayType = POTION_DELAY_SD;
	}
	else if (iItemType == ITEMGET(14,70) || iItemType == ITEMGET(14,71) || iItemType == ITEMGET(14,94) || iItemType == ITEMGET(14,133))
	{
		iDelayType = POTION_DELAY_CASHSHOP;
	}

	if (iDelayType == -1)
	{
		return true;
	}

	ULONGLONG i64Tick = GetTickCount64();

	if (i64Tick - lpObj->m_PlayerData->m_i64PotionDelayTick[iDelayType] < g_ConfigRead.antihack.PotionDelayTime[iDelayType])
	{
		return false;
	}

	lpObj->m_PlayerData->m_i64PotionDelayTick[iDelayType] = i64Tick;
	return true;
}

// dump 1406A24E0: tiles a character may walk between two walk speed checks
int gObjGetWalkSpeedBase(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iBase;

	WORD wGuardian = lpObj->pInventory[lpObj->m_btGuardianPetPos].m_Type;
	WORD wPet = lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type;

	if (wGuardian == ITEMGET(12,471) || wGuardian == ITEMGET(12,483) || wGuardian == ITEMGET(12,484) ||	// Ghost Horse, Ice Dragon
		(wGuardian >= ITEMGET(12,51) && wGuardian <= ITEMGET(12,56)) || wGuardian == ITEMGET(12,71) || wGuardian == ITEMGET(12,72) ||	// Leviathan, Tauros, Rhino
		wGuardian == ITEMGET(12,79) || wGuardian == ITEMGET(12,80) || wGuardian == ITEMGET(12,93) || wGuardian == ITEMGET(12,94))	// Ur
	{
		iBase = 17;
	}
	else if (wPet == ITEMGET(13,2) || wPet == ITEMGET(13,3) || lpObj->pInventory[lpObj->m_btDarkHorsePos].m_Type == ITEMGET(13,4) ||
		wPet == ITEMGET(13,37))
	{
		iBase = 15;
	}
	else
	{
		iBase = GetItemKindA(lpObj->pInventory[7].m_Type) == ITEM_KIND_A_WING ? 10 : 8;

		if (lpObj->m_PlayerData->m_bGiantMountRide == true)
		{
			iBase = 17;
		}
	}

	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_DEX_BOOSTER) == TRUE)
	{
		double dArg = 0.0;
		double dAdd = 0.0;
		g_FormulaData.GetValue(FORMULA_TYPE_CHARACTER, 39, &dArg, 1, dAdd);
		iBase = (int)(dAdd + iBase);
	}

	return iBase;
}

// S22 local integration of the dump writes of PlayerData+0x11E10..0x11E14 (the reference of gObjWalkSpeedCheck 1406A2640): every
// position change of a player sets it to the new spot and restarts the 3 second count (RecvPositionSetProc 1405F3870, gObjTeleport
// 140695763, gObjTeleportMagicUse 14068C283, GCTeleportSend 1405F6F76, gObjSetState regen 140686DF9, gObjStateSetCreate RegenOk 2
// 140684131, JGGetCharacterInfo 1403B57C1, DoGrandReset 14042359E; the gObjMoveGate writes 14068D983 / 14068DCCB precede a
// GCTeleportSend to the same spot in every path of ours)
void gObjSetWalkCheckPosition(LPOBJ lpObj, BYTE x, BYTE y, WORD map)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	lpObj->m_PlayerData->m_btWalkCheckX = x;
	lpObj->m_PlayerData->m_btWalkCheckY = y;
	lpObj->m_PlayerData->m_wWalkCheckMap = map;
	lpObj->m_PlayerData->m_btWalkCheckCount = 0;
}

// dump 1406A2640, every second (gObjSecondProc): the distance walked in 3 seconds must fit gObjGetWalkSpeedBase
void gObjWalkSpeedCheck(int aIndex)
{
	if (g_ConfigRead.antihack.WalkSpeedCheck == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	USER_DATA * lpData = lpObj->m_PlayerData;

	if (lpObj->m_bMapSvrMoveQuit == false && lpObj->m_bMapSvrMoveReq_2 == false && lpObj->m_bMapSvrMoveReq == false && lpObj->m_State != 32 &&
		GetTickCount64() - lpData->m_i64WalkCheckIgnoreTick >= 60000 && lpData->m_wWalkCheckMap == lpObj->MapNumber)
	{
		if (lpData->m_btWalkCheckCount != 2)
		{
			lpData->m_btWalkCheckCount++;
			return;
		}

		int iXDiff = abs(lpData->m_btWalkCheckX - lpObj->X) & 0xFF;
		int iYDiff = abs(lpData->m_btWalkCheckY - lpObj->Y) & 0xFF;
		int iBase = gObjGetWalkSpeedBase(aIndex);
		int iMaxAllowed = iBase + g_ConfigRead.antihack.WalkSpeedErrorDistance;

		if (iXDiff > iMaxAllowed || iYDiff > iMaxAllowed)
		{
			if (g_ConfigRead.antihack.WalkSpeedCheckKick == true)
			{
				if (g_ConfigRead.antihack.WalkSpeedAutoBan == true)
				{
					GDReqBanUser(aIndex, 1, 1);
				}

				GSProtocol.GCSendDisableReconnect(aIndex);
			}

			g_Log.AddC(TColor::Red, "[ANTI-HACK] [%s][%s][%s] Walk Speed check FAILED [%d][%d][%d] - XDif: %d YDif: %d MaxAllowed: %d (Base: %d)",
				lpObj->AccountID, lpObj->Name, lpData->Ip_addr, lpObj->MapNumber, lpObj->X, lpObj->Y, iXDiff, iYDiff, iMaxAllowed, iBase);
			AntiHackLog->Output("[ANTI-HACK] [%s][%s][%s] Walk Speed check FAILED [%d][%d][%d] - XDif: %d YDif: %d MaxAllowed: %d (Base: %d)",
				lpObj->AccountID, lpObj->Name, lpData->Ip_addr, lpObj->MapNumber, lpObj->X, lpObj->Y, iXDiff, iYDiff, iMaxAllowed, iBase);
		}
	}

	lpData->m_btWalkCheckX = lpObj->X;
	lpData->m_btWalkCheckY = lpObj->Y;
	lpData->m_btWalkCheckCount = 0;
	lpData->m_wWalkCheckMap = lpObj->MapNumber;
}

// dump 1406A2920: a cast that sent more BeAttack packets than BeAttackEffectPositionCheckMaxCount
void gObjBeAttackSkillCheck(int aIndex, int iSkill)
{
	if (g_ConfigRead.antihack.BeAttackSkillCheck == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	USER_DATA * lpData = lpObj->m_PlayerData;

	if (GetTickCount64() - lpData->m_i64BeAttackCheckTick > (ULONGLONG)(1000 * g_ConfigRead.antihack.BeAttackSkillTimerReset))
	{
		lpData->m_iBeAttackMagicCount = 0;
		lpData->m_iBeAttackDurationKeyCount = 0;
		lpData->m_i64BeAttackCheckTick = GetTickCount64();
		return;
	}

	lpData->m_iBeAttackMagicCount++;

	if (lpData->m_iBeAttackMagicCount < g_ConfigRead.antihack.BeAttackMagicCountExcessLimit &&
		lpData->m_iBeAttackDurationKeyCount < g_ConfigRead.antihack.BeAttackDurationKeyExcessLimit)
	{
		return;
	}

	if (g_ConfigRead.antihack.BeAttackSkillCheckKick == false)
	{
		return;
	}

	if (g_ConfigRead.antihack.BeAttackSkillCheckBan == true)
	{
		GDReqBanUser(aIndex, 1, 1);
	}

	g_Log.AddC(TColor::Red, "[ANTI-HACK] [%s][%s][%s] BeAttack check FAILED [%d][%d][%d], SkillID: %d MagicCount: %d DurationKey: %d",
		lpObj->AccountID, lpObj->Name, lpData->Ip_addr, lpObj->MapNumber, lpObj->X, lpObj->Y, iSkill, lpData->m_iBeAttackMagicCount, lpData->m_iBeAttackDurationKeyCount);
	AntiHackLog->Output("[ANTI-HACK] [%s][%s][%s] BeAttack check FAILED [%d][%d][%d], SkillID: %d MagicCount: %d DurationKey: %d",
		lpObj->AccountID, lpObj->Name, lpData->Ip_addr, lpObj->MapNumber, lpObj->X, lpObj->Y, iSkill, lpData->m_iBeAttackMagicCount, lpData->m_iBeAttackDurationKeyCount);

	GSProtocol.GCSendDisableReconnect(aIndex);
}

// dump 1404F6E10 / 1404F6E50: the key of CGAttack, the client applies the same step to every attack
static const int g_AttackKeyStep[10][4] =	// dump 1409CC2C0: key * [0] - [2] / [3] + [1]
{
	{ 321, 37531879, 8734, 32 },
	{ 873, 64374332, 3546, 87 },
	{ 537, 24798765, 5798, 32 },
	{ 654, 32498765, 3573, 73 },
	{ 546, 98465432, 6459, 12 },
	{ 987, 24654876, 5616, 54 },
	{ 357, 34599876, 8764, 98 },
	{ 665, 78641332, 6547, 54 },
	{ 813, 85132165, 8421, 98 },
	{ 454, 57684216, 6875, 45 },
};

bool gObjCheckAttackKey(LPOBJ lpObj, DWORD dwKey)
{
	const int * lpStep = g_AttackKeyStep[lpObj->m_dwAttackKey % 10];
	DWORD dwNextKey = lpObj->m_dwAttackKey * (DWORD)lpStep[0] - (DWORD)(lpStep[2] / lpStep[3]) + (DWORD)lpStep[1];

	if (dwNextKey != dwKey)
	{
		return false;
	}

	lpObj->m_dwAttackKey = dwNextKey;
	return true;
}






BOOL gObjCheckattackAreaUsedViewPort(int aIndex, int TarObjIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[TarObjIndex];

	if(lpTargetObj->m_Index == lpObj->m_Index)
	{
		return true;
	}

	int MVL = MAX_VIEWPORT;

	if(lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	for(int n = 0; n < MVL;n++)
	{
		if(lpObj->VpPlayer[n].state)
		{
			if(lpObj->VpPlayer[n].number == lpTargetObj->m_Index)
			{
				return true;
			}
		}

		if(lpObj->VpPlayer2[n].state)
		{
			if(lpObj->VpPlayer2[n].number == lpTargetObj->m_Index)
			{
				return true;
			}
		}
	}
	return false;
}




int  gObjCheckAttackArea(int aIndex, int TarObjIndex)
{

	if(gObjCheckattackAreaUsedViewPort(aIndex,TarObjIndex)==0)
	{
		return 1;
	}

	// dump 140691820: a map from 200 up is accepted only on the instance server when it is an instance map
	// (14043D390 IsMapNumberInstanceArea; the port allocates the instance slots of MapC only there)
	bool bInstanceServer = g_ConfigRead.server.GetServerType() == SERVER_INSTANCE;

	int mapnumber = gObj[aIndex].MapNumber;

	if(mapnumber < 0 || (mapnumber >= MAX_NUMBER_MAP && (bInstanceServer == false || IS_INSTANCE_MAP(mapnumber) == false)))
	{
		return 2;
	}

	int tarmapnumber = gObj[TarObjIndex].MapNumber;

	if(tarmapnumber < 0 || (tarmapnumber >= MAX_NUMBER_MAP && (bInstanceServer == false || IS_INSTANCE_MAP(tarmapnumber) == false)))
	{
		return 3;
	}

	if(tarmapnumber != mapnumber)
	{
		return 4;
	}

	BYTE attr;

	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		attr = MapC[mapnumber].GetAttr(gObj[TarObjIndex].X, gObj[TarObjIndex].Y);

		if (attr && !(attr & 2))
		{
			return 5;
		}

	}

	else
	{
		attr = 0;
	}

	attr = MapC[mapnumber].GetAttr(gObj[aIndex].X,gObj[aIndex].Y);

	if(attr && !(attr&2))
	{
		return 6;
	}

	return false;
}




BOOL gUserFindDevilSquareInvitation(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	for(int n = 0; n < MAIN_INVENTORY_SIZE; n++)
	{
		if(lpObj->pInventory[n].IsItem() == 1)
		{
			if(lpObj->pInventory[n].m_Type == ITEMGET(14,19))
			{
				return true;
			}

			if(lpObj->pInventory[n].m_Type == ITEMGET(13,46))
			{
				return true;
			}
		}
	}
	return false;
}




BOOL gUserFindDevilSquareKeyEyes(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int bFindKey = 0;
	int bFindEyes = 0;

	for(int n = 0; n < MAIN_INVENTORY_SIZE; n++)
	{
		if(lpObj->pInventory[n].IsItem() == 1)
		{
			if(lpObj->pInventory[n].m_Type == ITEMGET(14,17))
			{
				bFindEyes = 1;
			}

			if(lpObj->pInventory[n].m_Type == ITEMGET(14,18))
			{
				bFindKey = 1;
			}
		}
	}

	if(bFindKey != 0 && bFindEyes != 0)
	{
		return true;
	}
	return false;
}




void gObjSendUserStatistic(int aIndex, int startLevel, int endLevel)
{
	if(gDisconnect == 1)
	{
		return;
	}

	if(endLevel < startLevel)
	{
		endLevel = g_ConfigRead.data.common.UserMaxLevel;
	}

	int n;
	LPOBJ lpObj;
	int sClassCount[MAX_TYPE_PLAYER + 1] = { 0 };	// S22: 16 classes (the 9.5 int[7] overflowed with the class index), total in [7] as 9.5

	sClassCount[CLASS_WIZARD] = 0;
	sClassCount[CLASS_KNIGHT] = 0;
	sClassCount[CLASS_ELF] = 0;
	sClassCount[CLASS_MAGUMSA] = 0;
	sClassCount[CLASS_DARKLORD] = 0;
	sClassCount[CLASS_SUMMONER] = 0;
	sClassCount[CLASS_RAGEFIGHTER] = 0;

	for(int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		lpObj = &gObj[n];

		if(lpObj->Connected > PLAYER_LOGGED)
		{
			if(lpObj->Level >= startLevel && lpObj->Level <= endLevel && lpObj->Class < CLASS_GROWLANCER)
			{
				sClassCount[lpObj->Class]++;	// classes 7..15 are not in the Lang 578 message, [7] is the total
			}

			sClassCount[7]++;
		}
	}

	MsgOutput(gObj[aIndex].m_Index,Lang.GetText(gObj[aIndex].m_iLangID,578),startLevel,endLevel,sClassCount[7],
		Lang.GetText(gObj[aIndex].m_iLangID,202),sClassCount[CLASS_WIZARD],
		Lang.GetText(gObj[aIndex].m_iLangID,203),sClassCount[CLASS_KNIGHT],
		Lang.GetText(gObj[aIndex].m_iLangID,204),sClassCount[CLASS_ELF],
		Lang.GetText(gObj[aIndex].m_iLangID,205),sClassCount[CLASS_MAGUMSA],
		Lang.GetText(gObj[aIndex].m_iLangID,206),sClassCount[CLASS_DARKLORD],
		Lang.GetText(gObj[aIndex].m_iLangID,207),sClassCount[CLASS_SUMMONER],
		Lang.GetText(gObj[aIndex].m_iLangID,208),sClassCount[CLASS_RAGEFIGHTER]);
}




LPOBJ gObjFind(char * targetcharname)
{
	if ( gDisconnect == TRUE )
	{
		return NULL;
	}

	int n;
	LPOBJ lpObj;

	for ( n = g_ConfigRead.server.GetObjectStartUserIndex() ; n<g_ConfigRead.server.GetObjectMax();n++)
	{
		lpObj = &gObj[n];

		if ( lpObj->Connected > PLAYER_LOGGED )
		{
			if ( lpObj->Name[0] == targetcharname[0] )
			{
				if ( strcmp(lpObj->Name, targetcharname) == 0 )
				{
					return lpObj;
				}
			}
		}
	}

	return NULL;

}




BOOL gObjFind10EventChip(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int count = 0;

	for(int n = 0; n < MAIN_INVENTORY_SIZE;n++)
	{
		if(lpObj->pInventory[n].IsItem() == 1)
		{
			if(lpObj->pInventory[n].m_Type == ITEMGET(14,21))
			{
				count++;

				if(count >= 10)
				{
					return true;
				}
			}
		}
	}
	return false;
}




BOOL gObjDelete10EventChip(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int count = 0;

	for(int n = 0; n < MAIN_INVENTORY_SIZE;n++)
	{
		if(lpObj->pInventory[n].IsItem() == 1)
		{
			if(lpObj->pInventory[n].m_Type == ITEMGET(14,21))
			{
				gObjInventoryDeleteItem(aIndex,n);
				GSProtocol.GCInventoryItemDeleteSend(aIndex,n,1);
				g_Log.Add("[EventChip] [%s][%s] Delete Rena (%d)",lpObj->AccountID,lpObj->Name,n);
				count++;

				if(count >= 10)
				{
					return true;
				}
			}
		}
	}
	return false;
}

void gObjSetPosition(int aIndex, int x, int y)
{
	if ( MAX_MAP_RANGE(gObj[aIndex].MapNumber) == FALSE )
		return;

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_POSISTION_SET pMove;

	pMove.h.c = 0xC1;
	pMove.h.headcode = S2C_POSITION_SET;
	pMove.h.size = sizeof(pMove);

	pMove.X = x;
	pMove.Y = y;

	lpObj->m_Rest = 0;

	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX,lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(x,y);

	lpObj->m_OldX = x;
	lpObj->m_OldY = y;

	GSProtocol.RecvPositionSetProc(&pMove,lpObj->m_Index);
}




int  gObjGetItemCountInEquipment(int aIndex, int itemtype, int itemindex, int itemlevel)
{
	LPOBJ lpObj = &gObj[aIndex];
	int count = 0;

	for ( int n =0;n<MAX_PLAYER_EQUIPMENT ; n++ )
	{
		if ( lpObj->pInventory[n].IsItem() == TRUE )
		{
			if ( lpObj->pInventory[n].m_Type == ((itemtype * MAX_SUBTYPE_ITEMS) + itemindex) )
			{
				if ( itemlevel != -1 )
				{
					if (  lpObj->pInventory[n].m_Level != itemlevel )
					{
						continue;
					}
				}
				
				count++;
			}
		}
	}

	return count;
}





// dump 1406925F0: slots 0..203 (equipment included); the Horn Crystals count their collect count, the stacks their durability
int  gObjGetItemCountInIventory(int aIndex, int itemtype, int itemindex, int itemlevel, bool bSkipRestricted)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iItemCode = (itemtype * MAX_SUBTYPE_ITEMS) + itemindex;
	int count = 0;

	for ( int n =0;n<MAIN_INVENTORY_SIZE ; n++ )
	{
		CItem * lpItem = &lpObj->pInventory[n];

		if ( lpItem->IsItem() != TRUE || (bSkipRestricted == true && lpItem->m_bRestricted == true) )
		{
			continue;
		}

		if ( lpItem->m_Type != iItemCode || (itemlevel != -1 && lpItem->m_Level != itemlevel) )
		{
			continue;
		}

		if ( GetItemKindA(iItemCode) == ITEM_KIND_A_HORN_CRYSTAL )	// dump 1406BE140
		{
			count += CCollectItemCount::GetCount(lpItem);
		}
		else if ( IsOverlapItem(iItemCode) > 0 )	// dump 1406BD490
		{
			count = (int)((float)count + lpItem->m_Durability);
		}
		else
		{
			count++;
		}
	}

	return count;
}




int gObjGetItemCountInIventory(int aIndex, int itemnum)
{
	LPOBJ lpObj = &gObj[aIndex];
	int count = 0;

	for ( int n=0;n<MAIN_INVENTORY_SIZE;n++)
	{
		if ( lpObj->pInventory[n].IsItem() == TRUE )
		{
			if ( lpObj->pInventory[n].m_Type == itemnum )
			{
				count++;
			}
		}
	}

	return count;

}




int  gObjGetManaItemPos(int aIndex)	// [Failure : -1]
{
	LPOBJ lpObj = &gObj[aIndex];
	int count = 0;
	
	for ( int n=0;n<MAIN_INVENTORY_SIZE;n++)
	{
		if ( lpObj->pInventory[n].IsItem() == TRUE )
		{
			if ( lpObj->pInventory[n].m_Type == ITEMGET(14,4) || lpObj->pInventory[n].m_Type == ITEMGET(14,5) || lpObj->pInventory[n].m_Type == ITEMGET(14,6) )
			{
				return n;
			}
		}
	}

	return -1;
}




// stack aware: overlapping items count their durability (dump 1406926D0)
int gObjGetItemOverlapCount(LPOBJ lpObj, int iItemCode)
{
	int iCount = 0;

	for (int n = INVETORY_WEAR_SIZE; n < MAIN_INVENTORY_SIZE; n++)
	{
		CItem * lpItem = &lpObj->pInventory[n];

		if (lpItem->IsItem() == TRUE && lpItem->m_Type == iItemCode)
		{
			iCount += ItemAttribute[iItemCode].ItemOverlap > 0 ? (int)lpItem->m_Durability : 1;
		}
	}

	return iCount;
}

// dump 1406927E0 / 1406929A0: iCount items of the type from iStartSlot to 203. Stacked items (IsOverlapItem) lose their count
// or go when the count reaches it, the others go one by one. bSkipRestricted leaves the ItemRestriction items. Each step is logged
// with szSystem
static void gObjDeleteItemCountFrom(LPOBJ lpObj, int iStartSlot, int iItemCode, int iCount, const char * szSystem, bool bSkipRestricted)
{
	for (int i = iStartSlot; i < MAIN_INVENTORY_SIZE; i++)
	{
		CItem * lpItem = &lpObj->pInventory[i];

		if (lpItem->IsItem() == FALSE || lpItem->m_Type != iItemCode)
		{
			continue;
		}

		if (lpItem->m_bRestricted == true && bSkipRestricted == true)
		{
			continue;
		}

		if (IsOverlapItem(iItemCode) > 0)
		{
			if ((float)iCount >= lpItem->m_Durability)
			{
				iCount = (int)((float)iCount - lpItem->m_Durability);
				gObjInventoryItemSet(lpObj->m_Index, i, -1);
				lpItem->Clear();
				GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, i, 1);
				g_Log.Add("[%s][DeleteItem] [%s][%s] Delete (%d,%d)(%d)", szSystem, lpObj->AccountID, lpObj->Name, ITEM_GET_TYPE(iItemCode), ITEM_GET_INDEX(iItemCode), i);
			}
			else
			{
				lpItem->m_Durability -= (float)iCount;
				GSProtocol.GCInventoryItemOneSend(lpObj->m_Index, i);
				iCount = 0;
				g_Log.Add("[%s][DeleteItem] [%s][%s] Minus Durability (%d,%d)(%d)", szSystem, lpObj->AccountID, lpObj->Name, ITEM_GET_TYPE(iItemCode), ITEM_GET_INDEX(iItemCode), i);
			}
		}
		else
		{
			gObjInventoryDeleteItem(lpObj->m_Index, i);	// 140675AC0
			GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, i, 1);
			iCount--;
			g_Log.Add("[%s][DeleteItem] [%s][%s] Delete (%d,%d)(%d)", szSystem, lpObj->AccountID, lpObj->Name, ITEM_GET_TYPE(iItemCode), ITEM_GET_INDEX(iItemCode), i);
		}

		if (iCount <= 0)
		{
			break;
		}
	}
}

// dump 1406927E0 (mixes, ability cards, personal store, map move NPC, death exp potion and others): slots 0..203, equipment included
void gObjDeleteItemCount(LPOBJ lpObj, int iItemCode, int iCount, const char * szSystem, bool bSkipRestricted)
{
	gObjDeleteItemCountFrom(lpObj, 0, iItemCode, iCount, szSystem, bSkipRestricted);
}

// dump 1406929A0 (CGReqQuestGroup): the bags only (slots 12..203), logged as MuQuest; the Muun exchange uses it too (see
// CMuunSystem::ChkAndDelItemMuunExchange)
void gObjDeleteItemOverlapCount(LPOBJ lpObj, int iItemCode, int iCount, const char * szSystem)
{
	gObjDeleteItemCountFrom(lpObj, INVETORY_WEAR_SIZE, iItemCode, iCount, szSystem, false);
}

// dump 140692540: items of a type and level range in slots 0..203 (equipment included), stacks count their durability
int gObjGetItemCountLevelRange(int aIndex, int iItemType, int iMinLevel, int iMaxLevel)
{
	int iCount = 0;

	for (int n = 0; n < MAIN_INVENTORY_SIZE; n++)
	{
		CItem * lpItem = &gObj[aIndex].pInventory[n];

		if (lpItem->IsItem() != TRUE || lpItem->m_Type != iItemType || lpItem->m_Level < iMinLevel || lpItem->m_Level > iMaxLevel)
		{
			continue;
		}

		if (ItemAttribute[iItemType].ItemOverlap > 0)	// dump 1406BD490
		{
			iCount = (int)((float)iCount + lpItem->m_Durability);
		}
		else
		{
			iCount++;
		}
	}

	return iCount;
}

// dump 140692B40: removes iCount items of a type and level range from slots 0..203, stacks lower their durability
void gObjDeleteItemCountLevelRange(int aIndex, int iItemType, int iMinLevel, int iMaxLevel, int iCount)
{
	LPOBJ lpObj = &gObj[aIndex];

	for (int n = 0; n < MAIN_INVENTORY_SIZE; n++)
	{
		CItem * lpItem = &lpObj->pInventory[n];

		if (lpItem->IsItem() != TRUE || lpItem->m_Type != iItemType || lpItem->m_Level < iMinLevel || lpItem->m_Level > iMaxLevel)
		{
			continue;
		}

		if (ItemAttribute[iItemType].ItemOverlap > 0)
		{
			// dump 140692C2C..140692C43: a stack that keeps items is sent whole (GCInventoryItemOneSend) and logged as "Minus durability".
			// The dump logs the level after the item is cleared (0); the level of the item is logged here
			int iLevel = lpItem->m_Level;

			if ((float)iCount >= lpItem->m_Durability)
			{
				iCount = (int)((float)iCount - lpItem->m_Durability);
				gObjInventoryDeleteItem(aIndex, n);
				GSProtocol.GCInventoryItemDeleteSend(aIndex, n, 1);
				g_Log.Add("[DeleteItem] [%s][%s] Delete (%s) +%d (%d)", lpObj->AccountID, lpObj->Name, ItemAttribute[iItemType].Name, iLevel, n);
			}
			else
			{
				lpItem->m_Durability -= (float)iCount;
				GSProtocol.GCInventoryItemOneSend(aIndex, n);
				iCount = 0;
				g_Log.Add("[DeleteItem] [%s][%s] Minus durability (%s) +%d (%d)", lpObj->AccountID, lpObj->Name, ItemAttribute[iItemType].Name, iLevel, n);
			}
		}
		else
		{
			gObjInventoryDeleteItem(aIndex, n);
			GSProtocol.GCInventoryItemDeleteSend(aIndex, n, 1);
			g_Log.Add("[DeleteItem] [%s][%s] Delete (%d)(%d)", lpObj->AccountID, lpObj->Name, iItemType, n);
			iCount--;
		}

		if (iCount <= 0)
		{
			break;
		}
	}
}

void gObjGetStatPointState(int aIndex, short& AddPoint, short& MaxAddPoint, short& MinusPoint, short& MaxMinusPoint)
{
	if(gObj[aIndex].Level <= 5)
	{
		AddPoint = 0;
		MaxAddPoint = 0;
	}

	if(gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	// dump 140692D20: AddPoint is the saved counter of the fruit points used (m_iFruitAddPoint, PlayerData+0x11D9C) and MinusPoint
	// the minus fruit counter. Our previous version derived AddPoint from the stats minus the level-up points, which counted as
	// fruit points every extra point given by resets, commands, cash shop or rewards
	AddPoint = lpObj->m_PlayerData->m_iFruitAddPoint;
	MaxAddPoint = gStatMng.GetMaxStat(lpObj->Level, lpObj->Class);
	MinusPoint = lpObj->m_PlayerData->iFruitPoint;
	MaxMinusPoint = gStatMng.GetMaxMinusStat(lpObj->Level, lpObj->Class);
}

// dump 140692DB0 (called by JGGetCharacterInfo while FruitAddPoint is -10, a character saved before the counter existed): the
// counter is rebuilt once from the stats: total stats + free points - base points - level-up points - quest reward points
void gObjCalcFruitAddPoint(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	int total_point = lpObj->m_PlayerData->Strength + lpObj->m_PlayerData->Dexterity + lpObj->m_PlayerData->Vitality + lpObj->m_PlayerData->Energy + lpObj->Leadership + lpObj->m_PlayerData->LevelUpPoint;
	int ori_point = DCInfo.GetDefPoint(lpObj->Class) + (lpObj->Level - 1) * g_ConfigRead.calc.LevelUpPoint[lpObj->Class];
	int iQuest[] = { 0, 1, 4, 5, 6, 7, 8, 9 };

	for (int i = 0; i < _countof(iQuest); i++)
	{
		if (g_QuestInfo.GetQuestState(lpObj, iQuest[i]) == 2)
		{
			ori_point += g_QuestInfo.GetQuestRewardStatPoint(lpObj, iQuest[i]);
		}
	}

	if (g_QuestInfo.GetQuestState(lpObj, 2) == 2)
	{
		ori_point += lpObj->Level - 220;
	}

	lpObj->m_PlayerData->m_iFruitAddPoint = total_point - ori_point;
}





BOOL gObjCheckStatPointUp(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	int total_point = lpObj->m_PlayerData->Strength + lpObj->m_PlayerData->Dexterity + lpObj->m_PlayerData->Vitality + lpObj->m_PlayerData->Energy + lpObj->Leadership + lpObj->m_PlayerData->LevelUpPoint;
	int ori_point;

	if(lpObj->Class == CLASS_DARKLORD || lpObj->Class == CLASS_MAGUMSA || lpObj->Class == CLASS_RAGEFIGHTER)
	{
		ori_point = DCInfo.GetDefPoint(lpObj->Class) + (lpObj->Level - 1) * 7;
	}
	else
	{
		ori_point = DCInfo.GetDefPoint(lpObj->Class) + (lpObj->Level - 1) * 5;
	}

	if(g_QuestInfo.GetQuestState(lpObj,0) == 2)
	{
		ori_point+= 10;
	}

	if(g_QuestInfo.GetQuestState(lpObj,1) == 2)
	{
		ori_point+= 10;
	}

	if(g_QuestInfo.GetQuestState(lpObj,2) == 2)
	{
		ori_point+= lpObj->Level - 220;
	}

	//Season3 Quest MaxPoint Calculation
	if(g_QuestInfo.GetQuestState(lpObj,4) == 2)
	{
		ori_point+= 20;
	}

	if(g_QuestInfo.GetQuestState(lpObj,5) == 2)
	{
		ori_point+= 20;
	}

	if(g_QuestInfo.GetQuestState(lpObj,6) == 2)
	{
		ori_point+= 30;
	}

	ori_point += gStatMng.GetMaxStat(lpObj->Level,lpObj->Class);

	if(total_point < ori_point)
	{
		return true;
	}
	return false;
}







void gObjUsePlusStatFruit(int aIndex,int pos)
{
	if(!ObjectMaxRange(aIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->Class > 15 || lpObj->Class < 0)	// dump 140692FC7: every S22 class (the 9.5 check stopped at 6)
	{
		return;
	}

	int iItemLevel = lpObj->pInventory[pos].m_Level;
	int iItemSerial = lpObj->pInventory[pos].m_Number;
	int iCharacterClass = lpObj->Class;

	PMSG_USE_STAT_FRUIT pResult;

	PHeadSetB((LPBYTE)&pResult,0x2C,sizeof(pResult));

	pResult.result = 2;
	pResult.btFruitType = iItemLevel;
	pResult.btStatValue = 0;

	if(lpObj->Level <= 9 || iItemLevel > 4)
	{
		pResult.result = 2;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	if(iItemLevel == 4 && lpObj->Class != 4)
	{
		pResult.result = 2;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	// dump 140693041: with joinmuFruitRequireUnWearItem nothing may be equipped: slots 0..11, the pentagram / earrings 236..238
	// and a Dark Raven placed in the inventory (obj+0xFE4)
	if (g_ConfigRead.data.common.joinmuFruitRequireUnWearItem == true)
	{
		bool bWearing = false;

		for(int iItemIndex = 0; iItemIndex < INVETORY_WEAR_SIZE; iItemIndex++)
		{
			if(lpObj->pInventory[iItemIndex].IsItem())
			{
				bWearing = true;
			}
		}

		for(int iItemIndex = 236; iItemIndex <= 238; iItemIndex++)
		{
			if(lpObj->pInventory[iItemIndex].IsItem())
			{
				bWearing = true;
			}
		}

		if (lpObj->m_btDarkSpiritPos >= 12 && lpObj->m_btDarkSpiritPos <= 203)
		{
			bWearing = true;
		}

		if (bWearing == true)
		{
			pResult.result = 16;
			IOCP.DataSend(aIndex, (unsigned char *)&pResult, pResult.h.size);
			return;
		}
	}

	short AddPoint;
	short MaxAddPoint;
	short MinusPoint;
	short MaxMinusPoint;

	// dump 140693104: the limit is the fruit points already used (m_iFruitAddPoint) against MaxAddPoint, before the item is used
	gObjGetStatPointState(aIndex,(short &)AddPoint,(short &)MaxAddPoint,(short &)MinusPoint,(short &)MaxMinusPoint);

	if(AddPoint >= MaxAddPoint)
	{
		pResult.result = 33;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	g_Log.Add("[StatUp] [%s][%s] Use StatUpItem Level:%d Pos:%d serial:%I64d",
		lpObj->AccountID,lpObj->Name,iItemLevel,pos,iItemSerial);

	gObjInventoryItemSet(aIndex,pos,0xFF);
	lpObj->pInventory[pos].Clear();
	GSProtocol.GCInventoryItemDeleteSend(aIndex,pos,1);

	int iSuccessRate = 0;

	if(AddPoint <= 10)
	{
		iSuccessRate = 100;
	}
	else if((AddPoint - 10) < (MaxAddPoint * (double)0.1))
	{
		iSuccessRate = 90;
	}
	else if((AddPoint - 10) < (MaxAddPoint * (double)0.3))
	{
		iSuccessRate = 80;
	}
	else if((AddPoint - 10) < (MaxAddPoint * (double)0.5))
	{
		iSuccessRate = 70;
	}
	else if((AddPoint - 10) < (MaxAddPoint * (double)0.8))
	{
		iSuccessRate = 60;
	}
	else
	{
		iSuccessRate = 50;
	}

	int iIncStat = 0;
	int bSuccess = 0;

	if(rand()%100 < iSuccessRate)
	{
		bSuccess = 1;
	}

	if(bSuccess != 0)
	{
		iSuccessRate = rand()%100;

		int AddStat = 0;

		if(iSuccessRate < 70)
		{
			AddStat = 1;
		}
		else if(iSuccessRate < 95)
		{
			AddStat = 2;
		}
		else
		{
			AddStat = 3;
		}

		if((AddStat + AddPoint) > MaxAddPoint)
		{
			AddStat = 1;
		}

		pResult.result = 0;
		pResult.btStatValue = AddStat;
		pResult.btFruitType = iItemLevel;

		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		iIncStat = AddStat;

		g_Log.Add("[StatUp] [%s][%s] Success [%d][%d] %d",
			gObj[aIndex].AccountID,gObj[aIndex].Name,iItemLevel,iIncStat,iItemSerial);
	}
	else
	{
		pResult.result = 1;
		pResult.btStatValue = 0;
		pResult.btFruitType = iItemLevel;

		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);

		g_Log.Add("[StatUp] [%s][%s] Fail [%d] %d",
			gObj[aIndex].AccountID,gObj[aIndex].Name,iItemLevel,iItemSerial);
		return;
	}

	switch(iItemLevel)
	{
	case 4: lpObj->Leadership += iIncStat;	break;
	case 3: lpObj->m_PlayerData->Strength += iIncStat;	break;
	case 2: lpObj->m_PlayerData->Dexterity += iIncStat;	break;
	case 1:
		lpObj->m_PlayerData->Vitality += iIncStat;
		lpObj->MaxLife += lpObj->VitalityToLife * iIncStat;
		break;
	case 0:
		lpObj->m_PlayerData->Energy += iIncStat;
		lpObj->MaxMana += lpObj->EnergyToMana * iIncStat;
		gObjSetBP(aIndex);
		break;
	default : break;
	}

	// dump 1406933DF: the fruit points used are counted (saved as Character.FruitAddPoint, shown by gObjGetStatPointState)
	int iOldFruitPoint = lpObj->m_PlayerData->m_iFruitAddPoint;

	lpObj->m_PlayerData->m_iFruitAddPoint += iIncStat;

	g_Log.Add("[StatUp] [%s][%s] AddStat[%d] -> FruitPoint Old(%d)/New(%d)",
		lpObj->AccountID, lpObj->Name, iIncStat, iOldFruitPoint, lpObj->m_PlayerData->m_iFruitAddPoint);

	gObjCalCharacter.CalcCharacter(aIndex);
	GSProtocol.GCReFillSend(aIndex,gObj[aIndex].MaxLife+gObj[aIndex].AddLife,0xFE,0,gObj[aIndex].iAddShield+gObj[aIndex].iMaxShield);
	gObjSetBP(aIndex);
	GSProtocol.GCManaSend(gObj[aIndex].m_Index,gObj[aIndex].MaxMana + gObj[aIndex].AddMana,0xFE,0,gObj[aIndex].MaxBP + gObj[aIndex].AddBP);
}


void gObjUseMinusStatFruit(int aIndex, int pos)
{
	if(!ObjectMaxRange(aIndex))
	{
		return;
	}

	if(gObj[aIndex].Class > 6 || gObj[aIndex].Class < 0)
	{
		return;
	}

	int iItemLevel = gObj[aIndex].pInventory[pos].m_Level;
	int iItemSerial = gObj[aIndex].pInventory[pos].m_Number;
	int iCharacterClass = gObj[aIndex].Class;

	PMSG_USE_STAT_FRUIT pResult;

	PHeadSetB((LPBYTE)&pResult,0x2C,sizeof(pResult));

	pResult.result = 5;
	pResult.btFruitType = iItemLevel;
	pResult.btStatValue = 0;

	if(gObj[aIndex].Level <= 9 || iItemLevel > 4)
	{
		pResult.result = 5;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	if(iItemLevel == 4 && gObj[aIndex].Class != 4)
	{
		pResult.result = 5;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	for(int iItemIndex = 0; iItemIndex < INVETORY_WEAR_SIZE; iItemIndex++)
	{
		if(gObj[aIndex].pInventory[iItemIndex].IsItem())
		{
			if (g_ConfigRead.data.common.joinmuFruitRequireUnWearItem == true)
			{
				pResult.result = 16;
				IOCP.DataSend(aIndex, (unsigned char *)&pResult, pResult.h.size);
				return;
			}
		}
	}

	int iDefaultStat = 0;
	int iPresentStat = 0;
	int bEnableUseFruit = 1;

	if(iItemLevel == 0)
	{
		iDefaultStat = DCInfo.DefClass[iCharacterClass].Energy;
		iPresentStat = gObj[aIndex].m_PlayerData->Energy;

		if(iPresentStat <= iDefaultStat)
		{
			bEnableUseFruit = 0;
		}
	}
	else if(iItemLevel == 1)
	{
		iDefaultStat = DCInfo.DefClass[iCharacterClass].Vitality;
		iPresentStat = gObj[aIndex].m_PlayerData->Vitality;

		if(iPresentStat <= iDefaultStat)
		{
			bEnableUseFruit = 0;
		}
	}
	else if(iItemLevel == 2)
	{
		iDefaultStat = DCInfo.DefClass[iCharacterClass].Dexterity;
		iPresentStat = gObj[aIndex].m_PlayerData->Dexterity;

		if(iPresentStat <= iDefaultStat)
		{
			bEnableUseFruit = 0;
		}
	}
	else if(iItemLevel == 3)
	{
		iDefaultStat = DCInfo.DefClass[iCharacterClass].Strength;
		iPresentStat = gObj[aIndex].m_PlayerData->Strength;

		if(iPresentStat <= iDefaultStat)
		{
			bEnableUseFruit = 0;
		}
	}
	else if(iItemLevel == 4)
	{
		iDefaultStat = DCInfo.DefClass[iCharacterClass].Leadership;
		iPresentStat = gObj[aIndex].Leadership;

		if(iPresentStat <= iDefaultStat)
		{
			bEnableUseFruit = 0;
		}
	}

	if(bEnableUseFruit == 0)
	{
		pResult.result = 38;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	short AddPoint;
	short MaxAddPoint;
	short MinusPoint;
	short MaxMinusPoint = 0;

	gObjGetStatPointState(aIndex,(short &)AddPoint,(short &)MaxAddPoint,(short &)MinusPoint,(short &)MaxMinusPoint);

	if(MinusPoint >= MaxMinusPoint || MinusPoint < 0)
	{
		pResult.result = 37;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		return;
	}

	g_Log.Add("[StatDown] [%s][%s] Use StatDownItem Level:%d Pos:%d serial:%I64d",
		gObj[aIndex].AccountID,gObj[aIndex].Name,iItemLevel,pos,iItemSerial);

	gObjInventoryItemSet(aIndex,pos,0xFF);
	gObj[aIndex].pInventory[pos].Clear();
	GSProtocol.GCInventoryItemDeleteSend(aIndex,pos,1);

	int iDecStat = 0;
	int bSuccess = 0;

	int iSuccessRate = 100 - gObj[aIndex].Level / 6;

	if(iSuccessRate < 0)
	{
		iSuccessRate = 0;
	}

	if(rand()%100 < iSuccessRate)
	{
		bSuccess = 1;
	}

	if(MinusPoint <= 10)
	{
		bSuccess = 1;
	}

	if(bSuccess != 0)
	{
		iSuccessRate = rand()%100;

		if(iSuccessRate < 50)
		{
			iDecStat = 1;
		}
		else if(iSuccessRate < 75)
		{
			iDecStat = 3;
		}
		else if(iSuccessRate < 91)
		{
			iDecStat = 5;
		}
		else if(iSuccessRate < 98)
		{
			iDecStat = 7;
		}
		else
		{
			iDecStat = 9;
		}

		if((MinusPoint + iDecStat) >= MaxMinusPoint)
		{
			iDecStat = MaxMinusPoint - MinusPoint;
		}

		if((iPresentStat - iDecStat) < iDefaultStat)
		{
			iDecStat = iPresentStat - iDefaultStat;
		}

		pResult.result = 3;
		pResult.btFruitType = iItemLevel;
		pResult.btStatValue = iDecStat;

		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		g_Log.Add("[StatDown] [%s][%s] Success [%d][%d] %d",
			gObj[aIndex].AccountID,gObj[aIndex].Name,iItemLevel,iDecStat,iItemSerial);
	}
	else
	{
		pResult.result = 4;
		pResult.btFruitType = iItemLevel;
		pResult.btStatValue = 0;
		IOCP.DataSend(aIndex,(unsigned char *)&pResult,pResult.h.size);
		g_Log.Add("[StatDown] [%s][%s] Fail [%d] %d",
			gObj[aIndex].AccountID,gObj[aIndex].Name,iItemLevel,iItemSerial);
		return;
	}

	switch(iItemLevel)
	{
	case 4:	gObj[aIndex].Leadership -= iDecStat;	break;
	case 3: gObj[aIndex].m_PlayerData->Strength -= iDecStat;	break;
	case 2: gObj[aIndex].m_PlayerData->Dexterity -= iDecStat;	break;
	case 1:

		gObj[aIndex].m_PlayerData->Vitality -= iDecStat;
		gObj[aIndex].MaxLife -= gObj[aIndex].VitalityToLife *iDecStat;
		break;

	case 0:
		gObj[aIndex].m_PlayerData->Energy -= iDecStat;
		gObj[aIndex].MaxMana -= gObj[aIndex].EnergyToMana * iDecStat;
		gObjSetBP(aIndex);
		break;

	default:
		break;
	}

	int iOldLevelUpPoint = gObj[aIndex].m_PlayerData->LevelUpPoint;
	gObj[aIndex].m_PlayerData->LevelUpPoint += iDecStat;

	int iOldFruitPoint = gObj[aIndex].m_PlayerData->LevelUpPoint;
	gObj[aIndex].m_PlayerData->iFruitPoint += iDecStat;

	g_Log.Add("[StatDown] [%s][%s] MinusStat[%d] -> LevelUpPoint Old(%d)/New(%d)  FruitPoint Old(%d)/New(%d)",
		gObj[aIndex].AccountID,gObj[aIndex].Name,iDecStat,iOldLevelUpPoint,gObj[aIndex].m_PlayerData->LevelUpPoint,iOldFruitPoint,gObj[aIndex].m_PlayerData->iFruitPoint);

	gObjCalCharacter.CalcCharacter(aIndex);
	GSProtocol.GCReFillSend(aIndex,gObj[aIndex].MaxLife+gObj[aIndex].AddLife,0xFE,0,gObj[aIndex].iAddShield+gObj[aIndex].iMaxShield);
	gObjSetBP(aIndex);
	GSProtocol.GCManaSend(gObj[aIndex].m_Index,gObj[aIndex].MaxMana + gObj[aIndex].AddMana,0xFE,0,gObj[aIndex].MaxBP);
}

// dump 140693C40: CashShop stat down fruit (items 6710..6714), durability x 10 points back to LevelUpPoint
void CashShopExMinusStatFruit(int aIndex, int pos)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->Class > 15 || lpObj->Class < 0)	// every S22 class (the 9.5 check stopped at 6)
	{
		return;
	}

	int iItemLevel = 0;

	switch(lpObj->pInventory[pos].m_Type)
	{
		case 6710:
			iItemLevel = 3;
			break;
		case 6711:
			iItemLevel = 2;
			break;
		case 6712:
			iItemLevel = 1;
			break;
		case 6713:
			iItemLevel = 0;
			break;
		case 6714:
			iItemLevel = 4;
			break;
	}

	UINT64 iItemSerial = lpObj->pInventory[pos].m_Number;
	int iCharacterClass = lpObj->Class;
	int iStatPoint = lpObj->pInventory[pos].m_Durability * 10.0;

	PMSG_USE_STAT_FRUIT pResult;
	PHeadSetB((LPBYTE)&pResult, 0x2C, sizeof(pResult));

	pResult.result = 8;
	pResult.btFruitType = iItemLevel;
	pResult.btStatValue = 0;

	// dump 140693D1D: with joinmuFruitRequireUnWearItem nothing may be equipped (slots 0..11, 236..238, a Dark Raven in the inventory)
	if (g_ConfigRead.data.common.joinmuFruitRequireUnWearItem == true)
	{
		bool bWearing = false;

		for(int iItemIndex = 0; iItemIndex < INVETORY_WEAR_SIZE; iItemIndex++)
		{
			if(lpObj->pInventory[iItemIndex].IsItem())
			{
				bWearing = true;
			}
		}

		for(int iItemIndex = 236; iItemIndex <= 238; iItemIndex++)
		{
			if(lpObj->pInventory[iItemIndex].IsItem())
			{
				bWearing = true;
			}
		}

		if (lpObj->m_btDarkSpiritPos >= 12 && lpObj->m_btDarkSpiritPos <= 203)
		{
			bWearing = true;
		}

		if (bWearing == true)
		{
			pResult.result = 16;
			IOCP.DataSend(aIndex, (unsigned char *)&pResult, pResult.h.size);
			return;
		}
	}

	// the stat must be above the default of the class. Defects of the previous version, fixed: it compared with == (a stat
	// below the default passed) and its command case was 5 with an assignment (lpObj->Leadership = ...), never reached
	int iDefaultStat = 0;
	int iPresentStat = 0;

	switch ( iItemLevel )
	{
		case 3:
			iDefaultStat = DCInfo.DefClass[iCharacterClass].Strength;
			iPresentStat = lpObj->m_PlayerData->Strength;
			break;
		case 2:
			iDefaultStat = DCInfo.DefClass[iCharacterClass].Dexterity;
			iPresentStat = lpObj->m_PlayerData->Dexterity;
			break;
		case 1:
			iDefaultStat = DCInfo.DefClass[iCharacterClass].Vitality;
			iPresentStat = lpObj->m_PlayerData->Vitality;
			break;
		case 0:
			iDefaultStat = DCInfo.DefClass[iCharacterClass].Energy;
			iPresentStat = lpObj->m_PlayerData->Energy;
			break;
		case 4:
			iDefaultStat = DCInfo.DefClass[iCharacterClass].Leadership;
			iPresentStat = lpObj->Leadership;
			break;
	}

	if (iPresentStat <= iDefaultStat)
	{
		pResult.result = 38;	// dump 140694023: only the answer
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (iPresentStat - iStatPoint < iDefaultStat)
	{
		iStatPoint = iPresentStat - iDefaultStat;
	}

	g_Log.Add("[CashShop][ExMinusStatPoint] [%s][%s] Use StatDownItem Level:%d,Pos:%d,Dur:%d,Serial:%I64d",
		lpObj->AccountID, lpObj->Name, lpObj->pInventory[pos].m_Level, pos, (int)lpObj->pInventory[pos].m_Durability, iItemSerial);

	gObjInventoryItemSet(aIndex,pos,0xFF);
	lpObj->pInventory[pos].Clear();
	GSProtocol.GCInventoryItemDeleteSend(aIndex,pos,1);

	pResult.result = 6;
	pResult.btFruitType = iItemLevel;
	pResult.btStatValue = iStatPoint;

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	switch(iItemLevel)
	{
		case 4:	lpObj->Leadership -= iStatPoint;	break;
		case 3: lpObj->m_PlayerData->Strength -= iStatPoint;	break;
		case 2: lpObj->m_PlayerData->Dexterity -= iStatPoint;	break;
		case 1:
			lpObj->m_PlayerData->Vitality -= iStatPoint;
			lpObj->MaxLife -= lpObj->VitalityToLife *iStatPoint;
			break;

		case 0:
			lpObj->m_PlayerData->Energy -= iStatPoint;
			lpObj->MaxMana -= lpObj->EnergyToMana * iStatPoint;
			gObjSetBP(aIndex);
			break;
	}

	int iOldLevelUpPoint = lpObj->m_PlayerData->LevelUpPoint;

	lpObj->m_PlayerData->LevelUpPoint += iStatPoint;

	g_Log.Add("[CashShop][ExMinusStatFruit] [%s][%s] MinusStat[%d] -> LevelUpPoint Old(%d)/New(%d)",
		lpObj->AccountID, lpObj->Name, iStatPoint, iOldLevelUpPoint, lpObj->m_PlayerData->LevelUpPoint);

	gObjCalCharacter.CalcCharacter(aIndex);
	GSProtocol.GCReFillSend(aIndex,lpObj->MaxLife+lpObj->AddLife,0xFE,0,lpObj->iAddShield+lpObj->iMaxShield);
	gObjSetBP(aIndex);
	GSProtocol.GCManaSend(lpObj->m_Index,lpObj->MaxMana + lpObj->AddMana,0xFE,0,lpObj->MaxBP + lpObj->AddBP);
}



void gObjCalcMaxLifePower(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	switch(lpObj->Class)
	{
	case CLASS_WIZARD:
			lpObj->m_MaxLifePower = lpObj->Level + lpObj->m_PlayerData->Vitality + 110;
		break;
	case CLASS_KNIGHT:
			lpObj->m_MaxLifePower = lpObj->Level*2 + lpObj->m_PlayerData->Vitality + 60;
		break;
	case CLASS_ELF:
			lpObj->m_MaxLifePower = lpObj->Level + lpObj->m_PlayerData->Vitality + 80;
		break;
	case CLASS_MAGUMSA:
	case CLASS_DARKLORD:
			lpObj->m_MaxLifePower = lpObj->Level + lpObj->m_PlayerData->Vitality + 110;
		break;
			
	default :
		lpObj->m_MaxLifePower = 0;
		break;
	}
}




void gObjDelayLifeCheck(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->m_CheckLifeTime > 0)
	{
		lpObj->m_CheckLifeTime--;

		if(lpObj->m_CheckLifeTime <= 0)
		{
			lpObj->m_CheckLifeTime = 0;

			if(lpObj->Life < 0)
			{
				lpObj->Life = 0;
			}

			if(lpObj->lpAttackObj != 0)
			{
				gObjLifeCheck(lpObj,lpObj->lpAttackObj,0,1,0,0,0,0,0);
			}
		}
	}
}

BOOL gObjDuelCheck(LPOBJ lpObj)
{
	BOOL bRetVal = FALSE;
	if( lpObj->Type == OBJ_USER )
	{
		int iDuelIndex = lpObj->m_iDuelUser;
		if( CHECK_LIMIT(iDuelIndex, g_ConfigRead.server.GetObjectMax()) )
		{
			bRetVal = TRUE;
		}
	}
	return bRetVal;
}

BOOL gObjDuelCheck(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	BOOL bRetVal = FALSE;
	if( lpObj->Type == OBJ_USER && lpTargetObj->Type == OBJ_USER)
	{
		if( lpObj->m_iDuelUser == lpTargetObj->m_Index && lpTargetObj->m_iDuelUser == lpObj->m_Index)
		{
			bRetVal = TRUE;
		}
	}
	return bRetVal;
}

void gObjResetDuel(LPOBJ lpObj)
{
	int iDuelIndex = lpObj->m_iDuelUser;

	if ( ObjectMaxRange(iDuelIndex))
	{
		lpObj->m_iDuelUser = -1;
		lpObj->m_iDuelUserReserved = -1;
		lpObj->m_btDuelScore = 0;
		lpObj->m_iDuelTickCount = 0;

		if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false && lpObj->m_Index >= g_ConfigRead.server.GetObjectStartUserIndex())
		{
			gDarkSpirit[lpObj->m_Index - g_ConfigRead.server.GetObjectStartUserIndex()].ReSetTarget(iDuelIndex);
			gDarkSpirit[iDuelIndex - g_ConfigRead.server.GetObjectStartUserIndex()].ReSetTarget(lpObj->m_Index);
			g_CMuunSystem.ReSetTarget(lpObj, iDuelIndex);
			g_CMuunSystem.ReSetTarget(&gObj[iDuelIndex], lpObj->m_Index);
		}

		gObj[iDuelIndex].m_iDuelUser = -1;
		gObj[iDuelIndex].m_iDuelUserReserved = -1;
		gObj[iDuelIndex].m_iDuelUserRequested = -1;
		gObj[iDuelIndex].m_iDuelTickCount = 0;
	}
}

void SkillFrustrum(BYTE bangle, int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	vec3_t p[4];
	Vector(-6, 6, 0, p[0]);
	Vector(6, 6, 0, p[1]);
	Vector(1, 0, 0, p[2]);
	Vector(-1, 0, 0, p[3]);

	vec3_t Angle;

	Vector(0.f, 0.f, (bangle * 360 / 255), Angle);

	float Matrix[3][4];

	AngleMatrix(Angle,Matrix);

	vec3_t vFrustrum[4];

	for(int i = 0; i < 4; i++)
	{
		VectorRotate(p[i],Matrix,vFrustrum[i]);

		lpObj->fSkillFrustrumX[i] = (int)vFrustrum[i][0] + lpObj->X;
		lpObj->fSkillFrustrumY[i] = (int)vFrustrum[i][1] + lpObj->Y;
	}
}




BOOL SkillTestFrustrum(int x, int y,int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	int j = 3;

	if(gObj[aIndex].m_bOffLevel)
		return true;

	for(int i = 0; i < MAX_ARRAY_FRUSTRUM; j = i,i++)
	{
		if((lpObj->fSkillFrustrumX[i]- x) * (lpObj->fSkillFrustrumY[j]-y) - (lpObj->fSkillFrustrumX[j]-x) * (lpObj->fSkillFrustrumY[i]-y) < 0.0f)
		{
			return false;
		}
	}
	return true;
}



BOOL gObjCheckMaxZen(int aIndex, int nAddZen)
{
	if ( !ObjectMaxRange(aIndex) )
		return FALSE;

	LPOBJ lpObj = &gObj[aIndex];
	
	__int64 _Money = 0;
	_Money = (__int64)lpObj->m_PlayerData->Money + (__int64)nAddZen;

	if ( _Money > (__int64)MAX_ZEN )
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,142), aIndex, 1);
		return FALSE;
	}

	return TRUE;
}




// dump 1406953F0 / 1406955F0: skill always, luck by AncItemLuckRate of ItemDropRateControl.ini, additional option 1..3
static void MakeSetItemOptions(int & Option1, int & Option2, int & Option3)
{
	int option3rand = rand() % 100;
	int optionc = rand() % 3;

	Option1 = 1;
	Option2 = (rand() % 100 < g_ItemDropControl.Get_AncItemLuckRate()) ? 1 : 0;
	Option3 = 0;

	switch (optionc)
	{
	case 0:
		if (option3rand < 4)
		{
			Option3 = 3;
		}
		break;
	case 1:
		if (option3rand < 8)
		{
			Option3 = 2;
		}
		break;
	case 2:
		if (option3rand < 12)
		{
			Option3 = 1;
		}
		break;
	default: break;
	}
}

static void FillSetItemReward(_stGremoryCaseItem & stItem, int itemnum, int Option1, int Option2, int Option3, int SetOption)
{
	stItem.wItemID = itemnum;
	stItem.btItemLevel = 0;
	stItem.btItemDurability = 0;
	stItem.btItemSkill = Option1;
	stItem.btItemLuck = Option2;
	stItem.btItemOption = Option3;
	stItem.btItemExcOption = 0;
	stItem.btItemSetOption = SetOption;
}

static void LogSetItemReward(int aIndex, int iRewardType, int itemnum, int Option1, int Option2, int Option3, int SetOption)
{
	g_Log.Add("[Reward][%s] [%s][%s] Set Item itemnum:[%d] skill:[%d] luck:[%d] option:[%d] SetOption:[%d]", iRewardType == 1 ? "KUNDUN" : "Etc",
		gObj[aIndex].AccountID, gObj[aIndex].Name, itemnum, Option1, Option2, Option3, SetOption);
}

void MakeRandomSetItem(int aIndex, bool bMasteryInclude)
{
	int itemnum = gSetItemOption.GenRandomItemNum(aIndex, bMasteryInclude);
	int SetOption = gSetItemOption.GenSetOption(itemnum);
	int Option1, Option2, Option3;
	MakeSetItemOptions(Option1, Option2, Option3);

	ItemSerialCreateSend(aIndex, GetItemCreateMapNumber(gObj[aIndex].MapNumber), gObj[aIndex].X, gObj[aIndex].Y, itemnum, 0, 0, Option1, Option2, Option3, aIndex, 0, SetOption, 0, 0, 0);
}

void MakeRandomSetItem(int aIndex, _stGremoryCaseItem & stItem, bool bMasteryInclude)
{
	int itemnum = gSetItemOption.GenRandomItemNum(aIndex, bMasteryInclude);
	int SetOption = gSetItemOption.GenSetOption(itemnum);
	int Option1, Option2, Option3;
	MakeSetItemOptions(Option1, Option2, Option3);

	FillSetItemReward(stItem, itemnum, Option1, Option2, Option3, SetOption);
}

// S22 IGC.GameServer_R_dump.exe sub_1406955F0: the random set item into a CItem (CBag::GetReadyItemToUse 1402ED37A): cleared, then
// type, skill, luck, additional option and set option; level and durability stay 0 as the dump
void MakeRandomSetItem(int aIndex, CItem & Item, bool bMasteryInclude)
{
	int itemnum = gSetItemOption.GenRandomItemNum(aIndex, bMasteryInclude);
	int SetOption = gSetItemOption.GenSetOption(itemnum);
	int Option1, Option2, Option3;
	MakeSetItemOptions(Option1, Option2, Option3);

	Item.Clear();
	Item.m_Type = itemnum;
	Item.m_Option1 = Option1;
	Item.m_Option2 = Option2;
	Item.m_Option3 = Option3;
	Item.m_SetOption = SetOption;
}

// iMapnumber 235 creates it in the inventory, 214 (BAG_RESULT_MAP_INVENTORY_BAG) as the inventory bag item of CInventoryBag
void MakeRewardSetItem(int aIndex, BYTE cDropX, BYTE cDropY, int iRewardType, int iMapnumber, bool bMasteryInclude)
{
	int itemnum = gSetItemOption.GenRandomItemNum(aIndex, bMasteryInclude);
	int SetOption = gSetItemOption.GenSetOption(itemnum);
	int Option1, Option2, Option3;
	MakeSetItemOptions(Option1, Option2, Option3);

	if (cDropX == 0 && cDropY == 0)
	{
		cDropX = gObj[aIndex].X;
		cDropY = gObj[aIndex].Y;
	}

	ItemSerialCreateSend(aIndex, iMapnumber, cDropX, cDropY, itemnum, 0, 0, Option1, Option2, Option3, aIndex, 0, SetOption, 0, 0, 0);
	LogSetItemReward(aIndex, iRewardType, itemnum, Option1, Option2, Option3, SetOption);
}

void MakeRewardSetItem(int aIndex, BYTE cDropX, BYTE cDropY, int iRewardType, int iMapnumber, _stGremoryCaseItem & stItem, bool bMasteryInclude)
{
	int itemnum = gSetItemOption.GenRandomItemNum(aIndex, bMasteryInclude);
	int SetOption = gSetItemOption.GenSetOption(itemnum);
	int Option1, Option2, Option3;
	MakeSetItemOptions(Option1, Option2, Option3);

	FillSetItemReward(stItem, itemnum, Option1, Option2, Option3, SetOption);
	LogSetItemReward(aIndex, iRewardType, itemnum, Option1, Option2, Option3, SetOption);
}



// S22 IGC.GameServer_R_dump.exe sub_140695720: the recall of the Dark Lord summon (gObjSkillUseProc). The walk check position
// and the crown time of the siege are reset first; to another map the viewport is destroyed, the teleport sent, the viewport
// created and cleared, and created again with a skin or a muun equipped
void gObjRecall(int aIndex, int mapnumber, int x, int y)
{
	LPOBJ lpObj = &gObj[aIndex];

	gObjSetWalkCheckPosition(lpObj, x, y, mapnumber);	// dump 140695763
	g_CastleSiege.ResetAccumulatedCrownTimeOnMove(aIndex);	// dump 140695782

	if(gObj[aIndex].MapNumber != mapnumber)
	{
		gObj[aIndex].X = x;
		gObj[aIndex].Y = y;

		gObj[aIndex].TX = x;
		gObj[aIndex].TY = y;

		gObj[aIndex].MapNumber = mapnumber;

		gObj[aIndex].PathCount = 0;
		gObj[aIndex].Teleport = 0;

		gObjViewportListProtocolDestroy(lpObj);	// dump 140695828
		GSProtocol.GCTeleportSend(&gObj[aIndex],-1,mapnumber,gObj[aIndex].X,gObj[aIndex].Y,gObj[aIndex].Dir);
		gObjViewportListProtocolCreate(lpObj);
		gObjClearViewport(lpObj);

		if(gObjGetViewSkin(lpObj) >= 0 || lpObj->m_wMuunItem != 0xFFFF || lpObj->m_wMuunSubItem != 0xFFFF)	// dump 140695892
		{
			gObjViewportListProtocolCreate(lpObj);
		}

		gObj[aIndex].RegenMapNumber = mapnumber;
		gObj[aIndex].RegenMapX = x;
		gObj[aIndex].RegenMapY = y;
		gObj[aIndex].RegenOk = 1;
	}
	else
	{
		PMSG_MAGICATTACK_RESULT pAttack;

		PHeadSetBE((unsigned char *)&pAttack,S2C_MAGIC_ATTACK,sizeof(pAttack));
		WORD MagicNumber = 6;
		
		pAttack.MagicNumberH = SET_NUMBERH(MagicNumber);
		pAttack.MagicNumberL = SET_NUMBERL(MagicNumber);
		pAttack.SourceNumberH = SET_NUMBERH(aIndex);
		pAttack.SourceNumberL = SET_NUMBERL(aIndex);
		pAttack.TargetNumberH = SET_NUMBERH(aIndex);
		pAttack.TargetNumberL = SET_NUMBERL(aIndex);

		IOCP.DataSend(aIndex,(unsigned char *)&pAttack,pAttack.h.size);
		GSProtocol.MsgSendV2(&gObj[aIndex],(unsigned char*)&pAttack,pAttack.h.size);

		gObjTeleportMagicUse(aIndex,x,y);
	}
}




// dump 140695980 (inlined per pet): give experience to one dark lord pet, btType is the horse (1) or the spirit (0)
static void gObjAddExpDLPet(LPOBJ lpObj, int iPos, UINT64 i64AddExp, BYTE btType)
{
	CItem * lpPet = &lpObj->pInventory[iPos];

	if (lpPet->AddPetItemExp(i64AddExp) == FALSE)
	{
		CDarkSpirit::SendLevelmsg(lpObj->m_Index, iPos, btType, 0);
		return;
	}

	if (gObjUseInvenPetCheck(lpObj, lpPet, 1) == FALSE)
	{
		lpPet->PetItemLevelDown(i64AddExp);
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, (btType == 1) ? 138 : 137));
		return;
	}

	g_Log.Add("[%s][%s][PetItemLevelUp] [%s] Level:[%d]Exp:[%I64d]AddExp:[%I64d]",
		lpObj->AccountID, lpObj->Name, lpPet->GetName(), lpPet->m_PetItem_Level, lpPet->m_PetItem_Exp, i64AddExp);

	CDarkSpirit::SendLevelmsg(lpObj->m_Index, iPos, btType, 0xFE);
	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
}

static bool IsDivineSpirit(int iType)
{
	return (iType >= ITEMGET(20, 248) && iType <= ITEMGET(20, 250)) || iType == ITEMGET(20, 256);
}

// dump 140695980: S22 dark lord pets (dark horse 13,4 / dark raven 13,5 / divine horse 20,247 / divine spirits 20,248..250 and
// 20,256), the percents come from PetSettings.ini [DLPets]
void gObjSetExpPetItem(int aIndex, UINT64 exp)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Class != CLASS_DARKLORD)
	{
		return;
	}

	exp = (UINT64)(exp * g_ConfigRead.pet.DLPetsExpMultiplier);

	int iHorsePos = lpObj->m_btDarkHorsePos;
	int iSpiritPos = lpObj->m_btDarkSpiritPos;
	int iHorseType = lpObj->pInventory[iHorsePos].m_Type;
	int iSpiritType = lpObj->pInventory[iSpiritPos].m_Type;

#define DLPET_EXP(fPercent) ((UINT64)(exp * (fPercent) / 100.0f))

	if (iHorseType == ITEMGET(13, 4))
	{
		if (iSpiritType == ITEMGET(13, 5))
		{
			gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DarkHorseAndDarkRavenExp), 0);
			gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DarkHorseAndDarkRavenExp), 1);
		}
		else
		{
			gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DarkHorseExp), 1);
		}
	}
	else if (iSpiritType == ITEMGET(13, 5))
	{
		gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DarkRavenExp), 0);
	}
	else if (iHorseType == ITEMGET(20, 247))
	{
		if (IsDivineSpirit(iSpiritType) == true)
		{
			gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DivineHorseAndDivineSpiritExp), 0);
			gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DivineHorseAndDivineSpiritExp), 1);
		}
		else
		{
			gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DivineHorseExp), 1);
		}
	}
	else if (IsDivineSpirit(iSpiritType) == true)
	{
		gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DivineSpiritExp), 0);
	}

	// mixed pairs (dump 1406963F5 / 1406966F8): checked after the first block, the types are read again because a pet can
	// break above
	iHorseType = lpObj->pInventory[iHorsePos].m_Type;
	iSpiritType = lpObj->pInventory[iSpiritPos].m_Type;

	if (iHorseType == ITEMGET(13, 4) && IsDivineSpirit(iSpiritType) == true)
	{
		gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DivineHorseAndDivineSpiritExp), 0);
		gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DarkHorseAndDarkRavenExp), 1);
	}

	iHorseType = lpObj->pInventory[iHorsePos].m_Type;
	iSpiritType = lpObj->pInventory[iSpiritPos].m_Type;

	if (iHorseType == ITEMGET(20, 247) && iSpiritType == ITEMGET(13, 5))
	{
		gObjAddExpDLPet(lpObj, iSpiritPos, DLPET_EXP(g_ConfigRead.pet.DarkHorseAndDarkRavenExp), 0);
		gObjAddExpDLPet(lpObj, iHorsePos, DLPET_EXP(g_ConfigRead.pet.DivineHorseAndDivineSpiritExp), 1);
	}

#undef DLPET_EXP
}

BOOL gObjGetRandomItemDropLocation(int iMapNumber, BYTE& cX, BYTE& cY, int iRangeX, int iRangeY, int iLoopCount)
{
	int iUX = cX;
	int iUY = cY;

	if ( iRangeX <= 0 )
	{
		iRangeX = 1;
	}

	if ( iRangeY <= 0 )
	{
		iRangeY = 1;
	}

	if ( iLoopCount <= 0 )
	{
		iLoopCount = 1;
	}

	while ( iLoopCount-- > 0 )
	{
		cX = ( rand() % (iRangeX+1) ) * (((rand()%2==0)?-1:1)) + iUX;
		cY = ( rand() % (iRangeY+1) ) * (((rand()%2==0)?-1:1)) + iUY;

		BYTE attr = MapC[iMapNumber].GetAttr(cX, cY);

		if ( (attr&4) != 4 && (attr&8) != 8)
		{
			return TRUE;
		}
	}

	return FALSE;
}





BOOL gObjGetRandomFreeLocation(int iMapNumber, BYTE &cX, BYTE & cY, int iRangeX, int iRangeY, int iLoopCount)
{
	int iUX = cX;
	int iUY = cY;

	if ( iRangeX <= 0 )
	{
		iRangeX = 1;
	}

	if ( iRangeY <= 0 )
	{
		iRangeY = 1;
	}

	if ( iLoopCount <= 0 )
	{
		iLoopCount = 1;
	}

	while ( iLoopCount-- > 0 )
	{
		cX = ( rand() % (iRangeX+1) ) * (((rand()%2==0)?-1:1)) + iUX;
		cY = ( rand() % (iRangeY+1) ) * (((rand()%2==0)?-1:1)) + iUY;

		BYTE attr = MapC[iMapNumber].GetAttr(cX, cY);

		if ( attr == 0 )
		{
			return TRUE;
		}
	}

	return FALSE;
}





int gObjCheckAttackTypeMagic(int iClass, int iSkill)
{
	if ( iSkill == 0 )
	{
		return 0;
	}

	return MagicDamageC.GetSkillType(iSkill);
}








void gObjGetGuildUnionName(LPOBJ lpObj, char* szUnionName, int iUnionNameLen)
{
	szUnionName[0] = 0;
	
	if ( lpObj->m_PlayerData->lpGuild == NULL )
	{
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild->iGuildUnion == 0 )
	{
		return;
	}

	TUnionInfo * pUnionInfo = UnionManager.SearchUnion(lpObj->m_PlayerData->lpGuild->iGuildUnion);

	if ( pUnionInfo != NULL )
	{
		memcpy(szUnionName, pUnionInfo->m_szMasterGuild, iUnionNameLen);
	}
}







int gObjGetRelationShip(LPOBJ lpObj, LPOBJ lpTargetObj)
{
	if ( lpObj == NULL || lpTargetObj == NULL )
	{
		return false;
	}

	if ( lpObj->m_PlayerData->lpGuild == NULL || lpTargetObj->m_PlayerData->lpGuild == NULL )
	{
		return 0;
	}

	int iUnion = (!lpObj->m_PlayerData->lpGuild->iGuildUnion) ? lpObj->m_PlayerData->lpGuild->Number : lpObj->m_PlayerData->lpGuild->iGuildUnion;

	return UnionManager.GetGuildRelationShip(iUnion, lpTargetObj->m_PlayerData->lpGuild->Number);
}

struct PMSG_UNION_VIEWPORT_NOTIFY_COUNT {

  // static data ------------------------------------

  // non-static data --------------------------------
  /*<thisrel this+0x0>*/ /*|0x4|*/ struct PWMSG_HEAD h;
  /*<thisrel this+0x4>*/ /*|0x1|*/ unsigned char btCount;

  // base classes -----------------------------------

  // friends ----------------------------------------

  // static functions -------------------------------

  // non-virtual functions --------------------------

  // virtual functions ------------------------------
};
// <size 0x5>

struct PMSG_UNION_VIEWPORT_NOTIFY {

  // static data ------------------------------------

  // non-static data --------------------------------
  /*<thisrel this+0x0>*/ /*|0x1|*/ unsigned char btNumberH;
  /*<thisrel this+0x1>*/ /*|0x1|*/ unsigned char btNumberL;
  /*<thisrel this+0x4>*/ /*|0x4|*/ int iGuildNumber;
  /*<thisrel this+0x8>*/ /*|0x1|*/ unsigned char btGuildRelationShip;
  /*<thisrel this+0x9>*/ /*|0x8|*/ char szUnionName[8];

  // base classes -----------------------------------

  // friends ----------------------------------------

  // static functions -------------------------------

  // non-virtual functions --------------------------

  // virtual functions ------------------------------
};
// <size 0x14>

void gObjNotifyUpdateUnionV1(LPOBJ lpObj)
{
	if(lpObj == 0)
	{
		return;
	}

	char cBUFFER_V1[6000];
	int iVp1Count = 0;

	memset(cBUFFER_V1,0x00,sizeof(cBUFFER_V1));

	PMSG_UNION_VIEWPORT_NOTIFY_COUNT * lpMsg = (PMSG_UNION_VIEWPORT_NOTIFY_COUNT *)&cBUFFER_V1;
	PMSG_UNION_VIEWPORT_NOTIFY * lpMsgBody = (PMSG_UNION_VIEWPORT_NOTIFY * )&cBUFFER_V1[sizeof(PMSG_UNION_VIEWPORT_NOTIFY_COUNT)];

	for(int n = 0; n < MAX_VIEWPORT; n++)
	{
		if(!ObjectMaxRange(lpObj->VpPlayer[n].number))
		{
			continue;
		}

		if(lpObj->VpPlayer[n].state == 2 && lpObj->VpPlayer[n].type == OBJ_USER)
		{
			LPOBJ lpTargetObj = &gObj[lpObj->VpPlayer[n].number];

			if(lpTargetObj == 0)
			{
				continue;
			}

			if(lpTargetObj->m_PlayerData->lpGuild == 0)
			{
				continue;
			}

			gObjGetGuildUnionName(lpTargetObj,lpMsgBody[iVp1Count].szUnionName,sizeof(lpMsgBody[iVp1Count].szUnionName));

			lpMsgBody[iVp1Count].btGuildRelationShip = gObjGetRelationShip(lpObj,lpTargetObj);
			lpMsgBody[iVp1Count].btNumberL = SET_NUMBERL(WORD(lpTargetObj->m_Index));
			lpMsgBody[iVp1Count].btNumberH = SET_NUMBERH(WORD(lpTargetObj->m_Index));
			lpMsgBody[iVp1Count].iGuildNumber = lpTargetObj->m_PlayerData->lpGuild->Number;
			iVp1Count++;
		}
	}

	if(iVp1Count > 0 && iVp1Count <= MAX_VIEWPORT)
	{
		lpMsg->btCount = iVp1Count;

		PHeadSetW((unsigned char *)lpMsg,0x67,iVp1Count * sizeof(PMSG_UNION_VIEWPORT_NOTIFY) + sizeof(PMSG_UNION_VIEWPORT_NOTIFY_COUNT));

		IOCP.DataSend(lpObj->m_Index,(unsigned char *)lpMsg,((lpMsg->h.sizeL & 0xFF) & 0xFF | ((lpMsg->h.sizeH & 0xFF) & 0xFF) << 8) & 0xFFFF);
	}
	else
	{
		if(iVp1Count != 0)
		{
			g_Log.Add("[Union ViewPort] ERROR : iVp1Count is OUT of BOUND: %d",iVp1Count);
		}
	}
}





void gObjNotifyUpdateUnionV2(LPOBJ lpObj)
{
	if(lpObj == 0)
	{
		return;
	}

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	if(lpObj->m_PlayerData->lpGuild == 0)
	{
		return;
	}

	char cBUFFER_V2[100] = {0};

	PMSG_UNION_VIEWPORT_NOTIFY_COUNT * lpMsg2 = (PMSG_UNION_VIEWPORT_NOTIFY_COUNT *)&cBUFFER_V2;
	PMSG_UNION_VIEWPORT_NOTIFY * lpMsgBody2 = (PMSG_UNION_VIEWPORT_NOTIFY *)&cBUFFER_V2[sizeof(PMSG_UNION_VIEWPORT_NOTIFY_COUNT)];

	gObjGetGuildUnionName(lpObj,lpMsgBody2->szUnionName,sizeof(lpMsgBody2->szUnionName));
	lpMsgBody2->btNumberL = SET_NUMBERL(WORD(lpObj->m_Index));
	lpMsgBody2->btNumberH = SET_NUMBERH(WORD(lpObj->m_Index));

	lpMsgBody2->iGuildNumber = lpObj->m_PlayerData->lpGuild->Number;
	lpMsgBody2->btGuildRelationShip = 0;
	lpMsg2->btCount = 1;

	PHeadSetW((unsigned char *)lpMsg2,0x67,sizeof(lpMsg2) + sizeof(lpMsgBody2[0])+1);

	IOCP.DataSend(lpObj->m_Index,(unsigned char *)lpMsg2,((lpMsg2->h.sizeL & 0xFF) & 0xFF | ((lpMsg2->h.sizeH & 0xFF) & 0xFF) << 8) & 0xFFFF);

	for(int n = 0; n < MAX_VIEWPORT; n++)
	{
		if(lpObj->VpPlayer2[n].type == OBJ_USER && lpObj->VpPlayer2[n].state != 0)
		{
			LPOBJ lpTargetObj = &gObj[lpObj->VpPlayer2[n].number];

			if(lpTargetObj->m_PlayerData->lpGuild != 0)
			{
				lpMsgBody2->btGuildRelationShip = gObjGetRelationShip(lpTargetObj,lpObj);
			}

			if(lpMsgBody2->btGuildRelationShip != 1)
			{
				IOCP.DataSend(lpObj->VpPlayer2[n].number,(unsigned char *)lpMsg2,((lpMsg2->h.sizeL & 0xFF) & 0xFF | ((lpMsg2->h.sizeH & 0xFF) & 0xFF) << 8) & 0xFFFF);
			}
		}
	}
}





void gObjUnionUpdateProc(int iIndex)
{

	if ( gObjIsConnected(iIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->RegenOk > 0 )
	{
		return;
	}

	if ( lpObj->CloseCount > -1 )
		return;

	if ( lpObj->m_PlayerData->lpGuild == NULL )
	{
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild->CheckTimeStamp(lpObj->m_PlayerData->iGuildUnionTimeStamp) != FALSE )
	{
		return;
	}

	lpObj->m_PlayerData->iGuildUnionTimeStamp = lpObj->m_PlayerData->lpGuild->GetTimeStamp();
	gObjNotifyUpdateUnionV1(lpObj);
	gObjNotifyUpdateUnionV2(lpObj);

}

// _GUILD_INFO_STRUCT 0x4e0a10





void gObjSetKillCount(int aIndex, int iOption)	// Option : [0 : SetToZero] [1 : Increase] [2 : Decrease]
{
	if ( gObjIsConnected(aIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( iOption== 1 )
	{
		if ( lpObj->m_btKillCount <= 254 )
		{
			lpObj->m_btKillCount++;
		}
	}
	else if ( iOption == 2 )
	{
		if ( lpObj->m_btKillCount > 0 )
		{
			lpObj->m_btKillCount--;
		}
	}
	else if ( iOption == 0 )
	{
		lpObj->m_btKillCount = 0;
	}

	PMSG_KILLCOUNT pMsg = {0};
	PHeadSubSetB((LPBYTE)&pMsg, 0xB8,0x01, sizeof(pMsg));
	pMsg.btKillCount = lpObj->m_btKillCount;
	
	IOCP.DataSend( aIndex, (UCHAR*)&pMsg, sizeof(pMsg));
}

// S22 - dump 140697130: 18/00 (was B7/02), sent to the players around the target point
#pragma pack (1)
struct PMSG_NOTIFY_REGION_OF_WEAPON
{
	struct PBMSG_HEAD2 h;	// 0
	BYTE btWeaponType;	// 4 - 1 Siege Weapon (221), 2 Defense Weapon (222)
	BYTE btPointX;	// 5
	BYTE btPointY;	// 6
};
#pragma pack ()

static_assert(sizeof(PMSG_NOTIFY_REGION_OF_WEAPON) == 7, "S22 PMSG_NOTIFY_REGION_OF_WEAPON must be 7 bytes");

#define MAX_WEAPON_VIEWPORT_BUFF	56	// S22: fixed 480 byte entries, room for 56 buffs
#define MAX_WEAPON_VIEWPORT_NOTIFY	75	// S22: the dump buffer holds 75 entries

// S22 - dump 140697130: C2 68 owner notify, count + fixed 480 byte entries
#pragma pack (1)
struct PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT
{
	struct PWMSG_HEAD h;	// 0
	BYTE btCount;	// 4
};

struct PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY
{
	BYTE btObjType;	// 0 - 1 user, 2 monster, 3 NPC
	BYTE btObjClassH;	// 1 - users: CharSet[0]
	BYTE btObjClassL;	// 2 - users: 0
	BYTE btObjIndexH;	// 3
	BYTE btObjIndexL;	// 4
	BYTE btX;	// 5
	BYTE btY;	// 6
	BYTE CharSet[MAX_CHARSET_SIZE - 1];	// 7 - users: CharSet[1..22], else 0
	BYTE btViewSkillStateCount;	// 29
	BYTE Pad30[2];
	PMSG_VIEWPORT_BUFF btViewSkillState[MAX_WEAPON_VIEWPORT_BUFF];	// 32
};
#pragma pack ()

static_assert(sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT) == 5, "S22 weapon notify head must be 5 bytes");
static_assert(sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY) == 480, "S22 weapon notify entry must be 480 bytes");
static_assert(MAX_BUFFEFFECT <= MAX_WEAPON_VIEWPORT_BUFF, "weapon notify entry too small for the buff list");

// S22 - dump 140697130
void gObjNotifyUseWeaponV1(LPOBJ lpOwnerObj, LPOBJ lpWeaponObj, int iTargetX, int iTargetY)
{
	if(lpOwnerObj == 0)
	{
		return;
	}

	if(lpWeaponObj == 0)
	{
		return;
	}

	PMSG_NOTIFY_REGION_OF_WEAPON pNotifyRegionMsg = {0};

	PHeadSubSetB((LPBYTE)&pNotifyRegionMsg,S2C_SIEGE_WEAPON,S2C_SIEGE_WEAPON_NOTIFY_USE,sizeof(pNotifyRegionMsg));

	pNotifyRegionMsg.btPointX = iTargetX;
	pNotifyRegionMsg.btPointY = iTargetY;

	if(lpWeaponObj->Class == 221)
	{
		pNotifyRegionMsg.btWeaponType = 1;
	}
	else if(lpWeaponObj->Class == 222)
	{
		pNotifyRegionMsg.btWeaponType = 2;
	}

	BYTE cBUFFER_V1[sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT) + MAX_WEAPON_VIEWPORT_NOTIFY * sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY)];
	int iVp1Count = 0;

	memset(cBUFFER_V1,0x00,sizeof(cBUFFER_V1));

	PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT * lpMsg = (PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT *)&cBUFFER_V1;
	PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY * lpMsgBody = (PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY *)&cBUFFER_V1[sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT)];

	for(int n = 0; n < g_ConfigRead.server.GetObjectMax();n++)
	{
		LPOBJ lpTargetObj = &gObj[n];

		if(gObjIsConnected(n) == 0)
		{
			continue;
		}

		if(lpOwnerObj->MapNumber != lpTargetObj->MapNumber)
		{
			continue;
		}

		if(abs(lpTargetObj->X - iTargetX) > 6)
		{
			continue;
		}

		if(abs(lpTargetObj->Y - iTargetY) > 6)
		{
			continue;
		}

		if(iVp1Count < MAX_WEAPON_VIEWPORT_NOTIFY)
		{
			PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY & Entry = lpMsgBody[iVp1Count];

			Entry.btObjClassH = SET_NUMBERH(lpTargetObj->Class);
			Entry.btObjClassL = SET_NUMBERL(lpTargetObj->Class);
			Entry.btObjIndexH = SET_NUMBERH(lpTargetObj->m_Index);
			Entry.btObjIndexL = SET_NUMBERL(lpTargetObj->m_Index);	// 9.5 wrote the low byte over btObjIndexH
			Entry.btX = lpTargetObj->X;
			Entry.btY = lpTargetObj->Y;
			Entry.btViewSkillStateCount = gObjMakeViewportState(lpTargetObj, Entry.btViewSkillState);

			if(lpTargetObj->Type == OBJ_USER)
			{
				Entry.btObjType = OBJ_USER;
				Entry.btObjClassH = lpTargetObj->CharSet[0];
				Entry.btObjClassL = 0;
				memcpy(Entry.CharSet, &lpTargetObj->CharSet[1], sizeof(Entry.CharSet));
			}
			else if(lpTargetObj->Type == OBJ_MONSTER)
			{
				Entry.btObjType = OBJ_MONSTER;
			}
			else
			{
				Entry.btObjType = OBJ_NPC;
			}

			iVp1Count++;
		}

		// dump: every player around the point gets 18/00 (9.5 also built a B7/03 target notify that was never sent)
		if(lpTargetObj->Type == OBJ_USER)
		{
			IOCP.DataSend(lpTargetObj->m_Index,(LPBYTE)&pNotifyRegionMsg,sizeof(pNotifyRegionMsg));
		}
	}

	if(iVp1Count > 0 && iVp1Count <= 100)
	{
		lpMsg->btCount = iVp1Count;
		int iSize = iVp1Count * sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY) + sizeof(PMSG_WEAPON_OWNER_VIEWPORT_NOTIFY_COUNT);
		PHeadSetW((LPBYTE)lpMsg,0x68,iSize);

		IOCP.DataSend(lpOwnerObj->m_Index,(LPBYTE)lpMsg,iSize);
	}
}





void gObjNotifyUseWeaponDamage(LPOBJ lpWeaponObj, int iTargetX, int iTargetY)
{
	if ( lpWeaponObj->Class == 221 || lpWeaponObj->Class == 222)
	{
		for ( int i=0;i<g_ConfigRead.server.GetObjectMax();i++)
		{
			LPOBJ lpObj = &gObj[i];

			if ( lpWeaponObj->MapNumber != lpObj->MapNumber )
			{
				continue;
			}

			if ( abs(lpObj->X - iTargetX) > 3 )
			{
				continue;
			}

			if ( abs(lpObj->Y - iTargetY) > 3 )
			{
				continue;
			}

			g_CsNPC_Weapon.AddWeaponDamagedTargetInfo(lpWeaponObj->m_Index, i, 100);
		}
	}

}





void gObjUseBlessAndSoulPotion(int aIndex, int iItemLevel)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( iItemLevel == 0 )	// Bless Potion
	{
		gObjAddBuffEffect(lpObj, BUFFTYPE_BLESS_POTION, 0, 0, 0, 0, 60);
	}
	else if ( iItemLevel == 1 ) // Soul Potion
	{
		gObjAddBuffEffect(lpObj, BUFFTYPE_SOUL_POTION, 0, 0, 0, 0, 60);
		gObjUseDrink(lpObj, 0x4D);
	}
}





void gObjWeaponDurDownInCastle(LPOBJ lpObj, LPOBJ lpTargetObj, int iDecValue)
{
	if(lpObj->Type == OBJ_MONSTER || lpObj->Type == OBJ_NPC)
	{
		return;
	}

	if (g_MineSystem.IsEquipPickax(lpObj->m_Index))
	{
		return;
	}

	int itargetdefence = 0;

	CItem * Right = &lpObj->pInventory[0];
	CItem * Left = &lpObj->pInventory[1];

	int bIsRightDurDown = 0;
	int bIsLeftDurDown = 0;

	if(lpObj->Class == 1 || lpObj->Class == 3 || lpObj->Class == 4 || lpObj->Class == 6)
	{
		if(Right->m_Type >= ITEMGET(0,0) && Right->m_Type < ITEMGET(4,0)
			&& Left->m_Type >= ITEMGET(0,0) && Left->m_Type < ITEMGET(4,0))
		{
			bIsRightDurDown = 1;
			bIsLeftDurDown = 1;
		}
	}

	if(Left->m_Type >= ITEMGET(4,0) && Left->m_Type < ITEMGET(4,7)
		|| Left->m_Type == ITEMGET(4,20)
		|| Left->m_Type == ITEMGET(4,21))
	{
		bIsLeftDurDown = 1;
	}
	else if(Right->m_Type >= ITEMGET(4,8) && Right->m_Type < ITEMGET(4,15) || Right->m_Type >= ITEMGET(4,16) && Right->m_Type < ITEMGET(5,0))
	{
		bIsRightDurDown = 1;
	}
	else if(Right->m_Type >= 0 && Right->m_Type < ITEMGET(4,0))
	{
		bIsRightDurDown = 1;
	}
	else if(Right->m_Type >= ITEMGET(5,0) && Right->m_Type < ITEMGET(6,0))
	{
		bIsRightDurDown = 1;
	}

	if(bIsRightDurDown != 0)
	{
		int iRet = Right->SimpleDurabilityDown(iDecValue);

		if(iRet != 0)
		{
			GSProtocol.GCItemDurSend(lpObj->m_Index,0,Right->m_Durability,0);

			if(iRet == 2)
			{
				gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				gObjCalCharacter.CalcMLSkillItemOption(lpObj);
			}
		}
	}

	if(bIsLeftDurDown != 0)
	{
		int iRet = Left->SimpleDurabilityDown(iDecValue);

		if(iRet != 0)
		{
			GSProtocol.GCItemDurSend(lpObj->m_Index,1,Left->m_Durability,0);

			if(iRet == 2)
			{
				gObjCalCharacter.CalcCharacter(lpObj->m_Index);
				gObjCalCharacter.CalcMLSkillItemOption(lpObj);
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140697730: unsigned QWORD elapsed >=1000 updates OBJECT+D98 from the captured QWORD clock.
void gObjCheckTimeOutValue(LPOBJ lpObj, ULONGLONG& rNowTick)
{
	if ((rNowTick - lpObj->m_dwLastCheckTick) < 1000)
	{
		return;
	}

	lpObj->m_dwLastCheckTick = rNowTick;
}



void MsgOutput(int aIndex, char* msg, ...) 
{
	char szBuffer[512]="";
	va_list pArguments;

	va_start(pArguments, msg );
	vsprintf(&szBuffer[0], msg, pArguments);
	va_end(pArguments);
	
	GSProtocol.GCServerMsgStringSend(&szBuffer[0], aIndex, 1);
}





// S22 IGC.GameServer_R_dump.exe sub_140697800: QWORD inactivity milliseconds; preserve independent samples and unsigned10/15/25second gates.
void gProcessAutoRecuperation(LPOBJ lpObj)
{
	if (lpObj->Life == (lpObj->MaxLife + lpObj->AddLife) && lpObj->Mana == (lpObj->MaxMana + lpObj->AddMana) && lpObj->BP == (lpObj->MaxBP + lpObj->AddBP))
	{
		lpObj->m_iAutoRecuperationTime = GetTickCount64();
		return;
	}

	if ((GetTickCount64() - lpObj->m_iAutoRecuperationTime) >= 10000 && (GetTickCount64() - lpObj->m_iAutoRecuperationTime) < 15000)
	{
		if (lpObj->Life < (lpObj->MaxLife + lpObj->AddLife))
		{
			lpObj->Life += 1.0f;

			if (lpObj->Life > (lpObj->MaxLife + lpObj->AddLife))
			{
				lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
			}

			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
		}

		if (lpObj->Mana < (lpObj->MaxMana + lpObj->AddMana) || lpObj->BP < (lpObj->MaxBP + lpObj->AddBP))
		{
			lpObj->Mana += 1.0f;

			if (lpObj->Mana > (lpObj->MaxMana + lpObj->AddMana))
			{
				lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
			}

			lpObj->BP += 1;

			if (lpObj->BP > (lpObj->MaxBP + lpObj->AddBP))
			{
				lpObj->BP = lpObj->MaxBP + lpObj->AddBP;
			}

			GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 0xFF, 0, lpObj->BP);
		}
	}
	else if ((GetTickCount64() - lpObj->m_iAutoRecuperationTime) >= 15000 && (GetTickCount64() - lpObj->m_iAutoRecuperationTime) < 25000)
	{
		if (lpObj->Life < (lpObj->MaxLife + lpObj->AddLife))
		{
			lpObj->Life += 5.0f;

			if (lpObj->Life > (lpObj->MaxLife + lpObj->AddLife))
			{
				lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
			}

			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
		}

		if (lpObj->Mana < (lpObj->MaxMana + lpObj->AddMana) || lpObj->BP < (lpObj->MaxBP + lpObj->AddBP))
		{
			lpObj->Mana += 5.0f;

			if (lpObj->Mana > (lpObj->MaxMana + lpObj->AddMana))
			{
				lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
			}

			lpObj->BP += 5;

			if (lpObj->BP > (lpObj->MaxBP + lpObj->AddBP))
			{
				lpObj->BP = lpObj->MaxBP + lpObj->AddBP;
			}

			GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 0xFF, 0, lpObj->BP);
		}
	}
	else if ((GetTickCount64() - lpObj->m_iAutoRecuperationTime) >= 25000)
	{
		if (lpObj->Life < (lpObj->MaxLife + lpObj->AddLife))
		{
			lpObj->Life += 10.0f;

			if (lpObj->Life > (lpObj->MaxLife + lpObj->AddLife))
			{
				lpObj->Life = lpObj->MaxLife + lpObj->AddLife;
			}

			GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
		}

		if (lpObj->Mana < (lpObj->MaxMana + lpObj->AddMana) || lpObj->BP < (lpObj->MaxBP + lpObj->AddBP))
		{
			lpObj->Mana += 10.0f;

			if (lpObj->Mana > (lpObj->MaxMana + lpObj->AddMana))
			{
				lpObj->Mana = lpObj->MaxMana + lpObj->AddMana;
			}

			lpObj->BP += 10;

			if (lpObj->BP > (lpObj->MaxBP + lpObj->AddBP))
			{
				lpObj->BP = lpObj->MaxBP + lpObj->AddBP;
			}

			GSProtocol.GCManaSend(lpObj->m_Index, lpObj->Mana, 0xFF, 0, lpObj->BP);
		}
	}
}

// dump 140697B90
// S22 IGC.GameServer_R_dump.exe sub_140697B90 with sub_140588D20 flag0: QWORD SD recovery milliseconds; flag1 tooltip remains independent of elapsed time.
void gObjShieldAutoRefill(LPOBJ lpObj)
{
	if (g_ShieldSystemOn == 0)
	{
		return;
	}

	if (g_ShieldAutoRefillOn == 0)
	{
		return;
	}

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE) // dump 140697BC3: no refill (and no timer reset) under buff 240
	{
		return;
	}

	// dump 140697BD0: outside the safe zone only with the 380 item refill option (PlayerData+0x13C OpRefillOn)
	if (g_ShieldAutoRefillOnSafeZone == 1)
	{
		bool bSafeZone = MAX_MAP_RANGE(lpObj->MapNumber) == TRUE && (MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y) & 1) != 0;

		if (bSafeZone == false && lpObj->m_PlayerData->m_ItemOptionExFor380.OpRefillOn == 0)
		{
			lpObj->dwShieldAutoRefillTimer = GetTickCount64();
			return;
		}
	}

	if (lpObj->iShield >= (lpObj->iMaxShield + lpObj->iAddShield))
	{
		lpObj->dwShieldAutoRefillTimer = GetTickCount64();
		return;
	}

	// dump 140588D20 (flag 0): the amount; the flag 1 form (the 15 seconds step) is CCharacterStatInfo::GetSDRecovery
	float fRefill = 0.0f;
	float fExpression = (float)((lpObj->iMaxShield + lpObj->iAddShield) / 30) * ((float)lpObj->m_PlayerData->m_ItemOptionExFor380.OpAddRefillSD + 100.0f) / 100.0f / 25.0f;
	ULONGLONG dwTick = GetTickCount64() - lpObj->dwShieldAutoRefillTimer;

	if (dwTick >= 10000)
	{
		float fValue;

		if (dwTick >= 25000)
		{
			fValue = fExpression * 3.0f;
		}
		else if (dwTick >= 15000)
		{
			fValue = (float)(fExpression * 2.5);
		}
		else
		{
			fValue = fExpression + fExpression;
		}

		fValue += 1.0f;

		if (fValue != 0.0f)
		{
			// master 306 / 584 SD recovery speed (PlayerData+0xAB74), the same field for every class
			float fMaster = lpObj->m_PlayerData->m_MPSkillOpt.iMpsSDSpeed + lpObj->m_PlayerData->m_MPSkillOpt.iMpsSDSpeed_Monk;

			fRefill = (float)((double)(fValue * fMaster) / 100.0 + (double)fValue);
		}
	}

	// dump 140697C4A: the refill packet goes out on every call, also with nothing added before the 10 seconds
	lpObj->iShield = (int)((float)lpObj->iShield + fRefill);

	if (lpObj->iShield > (lpObj->iMaxShield + lpObj->iAddShield))
	{
		lpObj->iShield = lpObj->iMaxShield + lpObj->iAddShield;
	}

	GSProtocol.GCReFillSend(lpObj->m_Index, lpObj->Life, -1, 0, lpObj->iShield);
}

int gObjCheckOverlapItemUsingDur(int iUserIndex, int iMaxOverlapped, int iItemType, int iItemLevel)
{
	for(int x = INVETORY_WEAR_SIZE; x < MAIN_INVENTORY_SIZE; x++)
	{
		if(gObj[iUserIndex].pInventory[x].IsItem() == 1
			&& gObj[iUserIndex].pInventory[x].m_Type == (short)iItemType
			&& gObj[iUserIndex].pInventory[x].m_Level == (short)iItemLevel)
		{
			int iITEM_DUR = gObj[iUserIndex].pInventory[x].m_Durability;

			if((((iITEM_DUR)<0)?FALSE:((iITEM_DUR)>iMaxOverlapped-1)?FALSE:TRUE ))
			{
				return x;
			}
		}
	}
return -1;
}

int gObjOverlapItemUsingDur(class CItem* lpItem, int iMapNumber, int iItemNumber, int iUserIndex, int iMaxOverlapped, int iItemType, int iItemLevel)
{
	for(int iLoop = 0; iLoop < MAIN_INVENTORY_SIZE; iLoop ++)
	{
		int iInventoryIndex = gObjCheckOverlapItemUsingDur(iUserIndex,iMaxOverlapped,iItemType,iItemLevel);
		if(MAIN_INVENTORY_RANGE(iInventoryIndex))
		{
			int iItemDur = gObj[iUserIndex].pInventory[iInventoryIndex].m_Durability + lpItem->m_Durability;

			if(iItemDur <= iMaxOverlapped)
			{
				if(MapC[iMapNumber].ItemGive(iUserIndex,iItemNumber,1) == 1)
				{
					return iInventoryIndex;
				}
			}
			else
			{
				lpItem->m_Durability = iItemDur - iMaxOverlapped;
				gObj[iUserIndex].pInventory[iInventoryIndex].m_Durability = iMaxOverlapped;

				GSProtocol.GCItemDurSend(iUserIndex,iInventoryIndex,gObj[iUserIndex].pInventory[iInventoryIndex].m_Durability,0);
			}
		}
		else
		{
			return -1;
		}
	}
	return -1;
}

// dump 140697E90: first event inventory stack of the type, level 0, durability 0..max-1
int gObjEventCheckOverlapItemUsingDur(int iUserIndex, int iMaxOverlapped, int iItemType)
{
	LPOBJ lpObj = &gObj[iUserIndex];

	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		CItem * lpStack = &lpObj->pEventInventory[n];

		if (lpStack->IsItem() == TRUE && lpStack->m_Type == iItemType && lpStack->m_Level == 0)
		{
			int iDur = (int)lpStack->m_Durability;

			if (iDur >= 0 && iDur <= iMaxOverlapped - 1)
			{
				return n;
			}
		}
	}

	return -1;
}

// dump 140697F20: the event inventory version of gObjOverlapItemUsingDur (an overflowing stack is filled and the rest stays
// with the item for the next stack)
int gObjEventOverlapItemUsingDur(class CItem* lpItem, int iMapNumber, int iItemNumber, int iUserIndex, int iMaxOverlapped, int iItemType)
{
	LPOBJ lpObj = &gObj[iUserIndex];

	for (int iLoop = 0; iLoop < EVENT_INVENTORY_SIZE; iLoop++)
	{
		int iInventoryIndex = gObjEventCheckOverlapItemUsingDur(iUserIndex, iMaxOverlapped, iItemType);

		if (iInventoryIndex < 0 || iInventoryIndex >= EVENT_INVENTORY_SIZE)
		{
			return -1;
		}

		int iItemDur = (int)(lpObj->pEventInventory[iInventoryIndex].m_Durability + lpItem->m_Durability);

		if (iItemDur <= iMaxOverlapped)
		{
			if (MapC[iMapNumber].ItemGive(iUserIndex, iItemNumber, 1) == 1)
			{
				return iInventoryIndex;
			}
		}
		else
		{
			lpItem->m_Durability = (float)(iItemDur - iMaxOverlapped);
			lpObj->pEventInventory[iInventoryIndex].m_Durability = (float)iMaxOverlapped;

			GSProtocol.GCEventItemDurSend(iUserIndex, iInventoryIndex, (int)lpObj->pEventInventory[iInventoryIndex].m_Durability);
		}
	}

	return -1;
}



BOOL gCheckSkillDistance(int aIndex, int aTargetIndex, int iSkillNum)
{
	if ( !g_iSkillDistanceCheck  )
		return TRUE;

	if ( iSkillNum == 40 )
		return TRUE;

	if ( iSkillNum == 392 )
		return TRUE;

	int iSkillDistance = MagicDamageC.GetSkillDistance(iSkillNum);

	if ( iSkillDistance == -1 )
		return FALSE;

	iSkillDistance += g_iSkillDistanceCheckTemp;
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( abs(lpObj->X - lpTargetObj->X) > iSkillDistance ||
		 abs(lpObj->Y - lpTargetObj->Y) > iSkillDistance )
	{
		g_Log.Add("[SKILL DISTANCE CHECK] [%s][%s] Invalid Skill attacker(%d, %d), defender(%d, %d), skillnum:%d skilldistance:%d",
			lpObj->AccountID, lpObj->Name,
			lpObj->X, lpObj->Y, 
			lpTargetObj->X, lpTargetObj->Y,
			iSkillNum, iSkillDistance);

		return FALSE;
	}

	return TRUE;
}

// S22 IGC.GameServer_R_dump.exe sub_140698320: logs every chaos box item, packs only the present items
// one after another (empty tail 0xFF) and sends C2:C4 to the DataServer; nothing is done on BattleCore.
// The dump also sends the packet with 0 items; the DataServer drops it (DSExt_MixLostItemInfo count < 1),
// so the early return keeps the same result without the useless packet.
void gObjSaveChaosBoxItemList(LPOBJ lpObj)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		return;
	}

	unsigned char ExOption[MAX_EXOPTION_SIZE];
	DSMSG_CHAOSMACHINE_LOSTITEMS pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetW((LPBYTE)&pMsg, 0xC4, sizeof(pMsg));
	memset(pMsg.btLostItems, 0xFF, sizeof(pMsg.btLostItems));

	for (int n = 0; n < CHAOS_BOX_SIZE; n++)
	{
		CItem * lpItem = &lpObj->pChaosBox[n];

		if (lpItem->IsItem() == TRUE)
		{
			ItemIsBufExOption(ExOption, lpItem);

			g_Log.Add("[ChaosBoxItemList][Lost ItemList] [%s][%s] [%d,%s,%d,%d,%d,%d] Serial:[%I64d][%d] Ex:[%d,%d,%d,%d,%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]",
				lpObj->AccountID, lpObj->Name, n, lpItem->GetName(), lpItem->m_Level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, lpItem->m_Number,
				(int)lpItem->m_Durability, ExOption[0], ExOption[1], ExOption[2], ExOption[3], ExOption[4], ExOption[5], ExOption[6], ExOption[7], ExOption[8], ExOption[9], ExOption[10], lpItem->m_SetOption,
				lpItem->m_ItemOptionEx >> 7, g_kJewelOfHarmonySystem.GetItemStrengthenOption(lpItem), g_kJewelOfHarmonySystem.GetItemOptionLevel(lpItem),
				lpItem->m_BonusSocketOption);

			ItemByteConvert32(&pMsg.btLostItems[pMsg.iLostItemCount * MAX_DBITEM_INFO], lpItem, 1);
			pMsg.iLostItemCount++;
		}
	}

	if (pMsg.iLostItemCount == 0)
	{
		return;
	}

	memcpy(pMsg.szAccountID, lpObj->AccountID, MAX_ACCOUNT_LEN);
	memcpy(pMsg.szName, lpObj->Name, MAX_ACCOUNT_LEN);

	wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

void gObjMuBotPayForUse(LPOBJ lpObj)
{
	if(lpObj->Type != OBJ_USER)
		return;

	if(!lpObj->m_PlayerData->m_MuBotEnable)
		return;

	// one minute of use (dump CMuHelperSystem 140530900)
	MUBOT_CONFIG & mubot = g_ConfigRead.data.mubot;
	int iTotalLevel = lpObj->Level + lpObj->m_PlayerData->MasterLevel;

	lpObj->m_PlayerData->m_MuBotTotalTime++;

	if (mubot.maxusetime > 0 && lpObj->m_PlayerData->m_MuBotTotalTime > (DWORD)mubot.maxusetime)
	{
		lpObj->m_PlayerData->m_MuBotTotalTime = mubot.maxusetime;
	}

	if (iTotalLevel < mubot.minlevel)
	{
		lpObj->m_PlayerData->m_MuBotTotalTime = 0;
	}

	DWORD dwTime = lpObj->m_PlayerData->m_MuBotTotalTime;

	if (mubot.chargeinterval > 0 && dwTime != 0 && (dwTime % mubot.chargeinterval) == 0)
	{
		float fRate = mubot.chargerate[MAX_MUBOT_CHARGE_RANGE - 1];

		for (int i = 0; i < MAX_MUBOT_CHARGE_RANGE; i++)
		{
			if ((int)dwTime >= mubot.rangemin[i] && (int)dwTime <= mubot.rangemax[i])
			{
				fRate = mubot.chargerate[i];
				break;
			}
		}

		int iMoney = (int)(fRate * mubot.generalmultiplier * iTotalLevel * mubot.discountmultiplier * mubot.eventmultiplier);
		BYTE btStatus = 0;

		if (iTotalLevel < mubot.minlevel)
		{
			iMoney = 0;
		}

		lpObj->m_PlayerData->Money -= iMoney;

		if (lpObj->m_PlayerData->Money < 0)
		{
			lpObj->m_PlayerData->Money = 0;
			btStatus = 2;
		}

		GSProtocol.GCMoneySend(lpObj->m_Index, lpObj->m_PlayerData->Money);
		g_Log.Add("MuHelper reduces Money : [%s/%s] Money[%d]:UseMoney[%d] Gage [%d]", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Money, iMoney, dwTime);
		GSProtocol.GCAnsMuBotUse(lpObj->m_Index, btStatus, dwTime, iMoney);
	}

	if (mubot.maxusetime <= 0 || dwTime < (DWORD)mubot.maxusetime)
	{
		lpObj->m_PlayerData->m_MuBotTick = GetTickCount();
	}
	else
	{
		g_Log.Add("[MuHelper] [%s][%s] stopped, Gage: %d, MaxTime %d", lpObj->AccountID, lpObj->Name, dwTime, mubot.maxusetime);
		GSProtocol.GCAnsMuBotUse(lpObj->m_Index, 1, dwTime, 0);
		lpObj->m_PlayerData->m_MuBotEnable = false;
	}
}

BOOL gObjGetRandomFreeArea(int iMapNumber, BYTE &cX, BYTE &cY, int iSX, int iSY, int iDX, int iDY, int iLoopCount)
{
	if (MAX_MAP_RANGE(iMapNumber) == FALSE)
	{
		return FALSE;
	}

	if( iSX <= 0 ) iSX = 1;
	if( iSY <= 0 ) iSY = 1;
	if( iDX <= 0 ) iDX = 1;
	if( iDY <= 0 ) iDY = 1;
	
	if( iSX >= 256 ) iSX = 255;
	if( iSY >= 256 ) iSY = 255;
	if( iDX >= 256 ) iDX = 255;
	if( iDY >= 256 ) iDY = 255;

	if( iLoopCount <= 0 ) iLoopCount = 1;

	while( iLoopCount-- > 0 )
	{
		cX = (rand() % (iDX-iSX)) + iSX;
		cY = (rand() % (iDY-iSY)) + iSY;

		BYTE btMapAttr = MapC[iMapNumber].GetAttr(cX, cY);

		if( btMapAttr == 0 )
			return TRUE;
	}
	return FALSE;
}

bool CheckAuthorityCondition(int AuthorityCode, LPOBJ lpObj) //0043F3E0 identical season4.5 add-on
{
	return ((lpObj->Authority&AuthorityCode) == lpObj->Authority)?true:false;
}

void gObjReqMapSvrAuth(LPOBJ lpObj)
{
	if ( lpObj->Connected != PLAYER_CONNECTED )
	{
		g_Log.Add("%s is not connected", lpObj->AccountID);
		IOCP.CloseClient(lpObj->m_Index);
		return;
	}

	GJReqMapSvrAuth(lpObj->m_Index, lpObj->AccountID, lpObj->m_MapServerAuthInfo.szCharName, 
		lpObj->m_MapServerAuthInfo.iJA1, lpObj->m_MapServerAuthInfo.iJA2,
		lpObj->m_MapServerAuthInfo.iJA3, lpObj->m_MapServerAuthInfo.iJA4);

	g_Log.Add("[MapServerMng] Map Server Join Send : [%s][%s](%d)",
		lpObj->AccountID, lpObj->m_MapServerAuthInfo.szCharName, lpObj->m_Index);

	// Keep the pending character name until JGAnsMapSvrAuth validates the reply.
	lpObj->m_MapServerAuthInfo.iJA1 = 0;
	lpObj->m_MapServerAuthInfo.iJA2 = 0;
	lpObj->m_MapServerAuthInfo.iJA3 = 0;
	lpObj->m_MapServerAuthInfo.iJA4 = 0;
}

int gGetLowHPMonster(int nZoneIndex, int nIndex, int nDistance)
{
	LPOBJ lpObj = &gObj[nIndex];
	int nTargetIndex = -1;
	int nTargetLife = 0;

	IG_ZONE_INFO * lpZone = g_ImperialGuardian.GetZoneInfo(lpObj->m_nIGOwner, nZoneIndex);

	if (lpZone == NULL)
	{
		return -1;
	}

	for (int i = 0; i < IG_MAX_ZONE_MONSTER; i++)
	{
		const IG_ZONE_MONSTER & Monster = lpZone->Monster[i];

		if (Monster.bUsed == false || Monster.bLive == false || ObjectMaxRange(Monster.iIndex) == false ||
			gObjCalDistance(lpObj, &gObj[Monster.iIndex]) >= nDistance)
		{
			continue;
		}

		int nTempTargetLife = gObj[Monster.iIndex].Life / gObj[Monster.iIndex].MaxLife * 100;

		if ((nTempTargetLife < nTargetLife || nTargetLife == 0) && nTempTargetLife != 100 && nTempTargetLife > 0)
		{
			nTargetLife = nTempTargetLife;
			nTargetIndex = Monster.iIndex;
		}
	}

	return nTargetIndex;
}

int gTransPentagramJewelInfo(int aIndex, BYTE madeItemPos, int targetIndex, CItem sourceItem, int *nJewelCount)
{
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[targetIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	if (lpTargetObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	BYTE btJewelPos;
	BYTE btItemType;
	WORD wItemIndex;
	BYTE btMainAttribute;
	BYTE btLevel;
	BYTE btRank1OptionNum;
	BYTE btRank1Level;
	BYTE btRank2OptionNum;
	BYTE btRank2Level;
	BYTE btRank3OptionNum;
	BYTE btRank3Level;
	BYTE btRank4OptionNum;
	BYTE btRank4Level;
	BYTE btRank5OptionNum;
	BYTE btRank5Level;
	BYTE btSetOption = 0xFF;
	BYTE btTargetDBJewelIndex = 0xFF;
	BOOL bSave = FALSE;
	*nJewelCount = 0;

	for (int i = 0; i < 5; i++)
	{
		if (sourceItem.m_SocketOption[i] < 0xFE)
		{
			for (int index = 0; index < 250; index++)
			{
				BOOL bIndexExist = FALSE;

				for (int j = 0; j < 250; j++)
				{
					if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex != 0xFF)
					{
						if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex == index)
						{
							bIndexExist = TRUE;
						}
					}
				}

				if (!bIndexExist)
				{
					btTargetDBJewelIndex = index;
					break;
				}
			}

			if (btTargetDBJewelIndex == 0xFF)
			{
				g_Log.Add("[TransPentagramJewelInfo][%s][%s] PentagramJewelIndex Area Not Exist!!", lpObj->AccountID, lpObj->Name);
				return FALSE;
			}

			bSave = TRUE;
			btJewelPos = 0xFF;
			*nJewelCount++;
			lpObj->pInventory[madeItemPos].m_SocketOption[i] = btTargetDBJewelIndex;

			for (int k = 0; k < 250; k++)
			{
				if (lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btJewelIndex == sourceItem.m_SocketOption[i])
				{
					btJewelPos = 0;
					btItemType = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btItemType;
					wItemIndex = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].wItemIndex;
					btMainAttribute = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btMainAttribute;
					btLevel = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btLevel;
					btRank1OptionNum = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank1OptionNum;
					btRank1Level = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank1Level;
					btRank2OptionNum = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank2OptionNum;
					btRank2Level = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank2Level;
					btRank3OptionNum = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank3OptionNum;
					btRank3Level = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank3Level;
					btRank4OptionNum = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank4OptionNum;
					btRank4Level = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank4Level;
					btRank5OptionNum = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank5OptionNum;
					btRank5Level = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank5Level;
					btSetOption = lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btSetOption;
					break;
				}
			}

			if (btJewelPos)
				return FALSE;

			for (int l = 0; l < 250; l++)
			{
				if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btJewelIndex == 0xFF)
				{
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btJewelPos = 0;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btJewelIndex = btTargetDBJewelIndex;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btItemType = btItemType;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].wItemIndex = wItemIndex;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btMainAttribute = btMainAttribute;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btLevel = btLevel;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank1OptionNum = btRank1OptionNum;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank1Level = btRank1Level;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank2OptionNum = btRank2OptionNum;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank2Level = btRank2Level;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank3OptionNum = btRank3OptionNum;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank3Level = btRank3Level;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank4OptionNum = btRank4OptionNum;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank4Level = btRank4Level;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank5OptionNum = btRank5OptionNum;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btRank5Level = btRank5Level;
					lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[l].btSetOption = btSetOption;
					break;
				}
			}

			g_PentagramSystem.DBREQ_InsertPentagramJewel(aIndex, btJewelPos, btTargetDBJewelIndex,
				btItemType, wItemIndex, btMainAttribute, btLevel, btRank1OptionNum, btRank1Level,
				btRank2OptionNum, btRank2Level, btRank3OptionNum, btRank3Level,
				btRank4OptionNum, btRank4Level, btRank5OptionNum, btRank5Level, btSetOption);

			g_Log.Add("[TransPentagramJewelInfo][%s][%s] PentagramJewel DB Save : DBIndex = %d, ItemType = %d, ItemIndex = %d, MainAttribute = %d, 1RankN/L = %d/%d, 2RankN/L = %d/%d, 3RankN/L = %d/%d, 4RankN/L = %d/%d, 5RankN/L = %d/%d ",
				lpObj->AccountID, lpObj->Name, btTargetDBJewelIndex, btItemType, wItemIndex, btMainAttribute, btRank1OptionNum, btRank1Level,
				btRank2OptionNum, btRank2Level, btRank3OptionNum, btRank3Level, btRank4OptionNum, btRank4Level, btRank5OptionNum, btRank5Level);

			for (int m = 0; m < 250; m++)
			{
				if (lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btJewelIndex == sourceItem.m_SocketOption[i])
				{
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btJewelPos = 0;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btJewelIndex = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btItemType = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].wItemIndex = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btMainAttribute = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btLevel = 0;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank1OptionNum = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank1Level = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank2OptionNum = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank2Level = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank3OptionNum = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank3Level = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank4OptionNum = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank4Level = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank5OptionNum = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btRank5Level = -1;
					lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btSetOption = -1;
					break;
				}
			}

			g_PentagramSystem.DBREQ_DelPentagramJewel(targetIndex, 0, sourceItem.m_SocketOption[i]);
		}
	}

	if (bSave)
	{
		g_PentagramSystem.GCPentagramJewelInfo(aIndex, 0);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1406995A0 (TradeitemInventoryPut 1406801C1): the core of a traded core wing moves from the
// inventory core list of the giver (targetIndex) to the one of the receiver (aIndex) under a new free index, saved in the DB
// (C8 add / C7 del) and sent to the receiver with C5:96. A core missing in the giver list leaves the new index on the wing (the next
// CheckItemCores clears it) and nothing is sent
int gTransWingCoreInfo(int aIndex, BYTE madeItemPos, int targetIndex, CItem * lpSourceItem)
{
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTarget = &gObj[targetIndex];

	if (lpObj->Type != OBJ_USER || lpTarget->Type != OBJ_USER)
	{
		return FALSE;
	}

	if (lpSourceItem->m_SocketOption[0] >= 0xFE)
	{
		return FALSE;
	}

	int iNewIndex = g_WingCoreSystem.GetFreeCoreIndex(aIndex, WINGCORE_POS_INVENTORY, NULL, 0);

	if (iNewIndex == -1)
	{
		g_Log.Add("[TransWingCoreInfo][%s][%s] WingCoreIndex Area Not Exist!!", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	lpObj->pInventory[madeItemPos].m_SocketOption[0] = iNewIndex;

	WINGCORE_INFO * lpInfo = g_WingCoreSystem.GetWingCoreInfo(targetIndex, WINGCORE_POS_INVENTORY, lpSourceItem->m_SocketOption[0]);

	if (lpInfo == NULL)
	{
		return FALSE;
	}

	WINGCORE_INFO Info = *lpInfo;

	// written in place, a full list gets no entry and the DataServer saves the row all the same (1406995A0)
	g_WingCoreSystem.InsertWingCoreInfo(lpObj, WINGCORE_POS_INVENTORY, iNewIndex, Info.wItemCode, Info.btLevel, Info.btOption1, Info.btOption2);
	g_WingCoreSystem.GDReqAddWingCoreInfo(lpObj, WINGCORE_POS_INVENTORY, iNewIndex, Info.wItemCode, Info.btLevel, Info.btOption1, Info.btOption2);

	g_Log.Add("[TransWingCoreInfo][%s][%s] WingCore DB Save : DBIndex = %d, ItemType = %d, ItemIndex = %d, 1N = %d, 2N = %d",
		lpObj->AccountID, lpObj->Name, iNewIndex, Info.wItemCode >> 9, Info.wItemCode & 0x1FF, Info.btOption1, Info.btOption2);

	// the giver entry is cleared in place with no log and the DataServer delete goes even when it is missing
	lpInfo = g_WingCoreSystem.GetWingCoreInfo(targetIndex, WINGCORE_POS_INVENTORY, Info.btCoreIndex);

	if (lpInfo != NULL)
	{
		lpInfo->Clear();
	}

	g_WingCoreSystem.GDReqDelWingCoreInfo(lpTarget, WINGCORE_POS_INVENTORY, Info.btCoreIndex);
	g_WingCoreSystem.GCWingCoreInfo(aIndex);
	return FALSE;	// the dump returns 0 in every path (the caller ignores it)
}

WING_TYPE GetWingType(WORD type, WING_CHECK_FLAG eFlag)
{
	if (eFlag == WING_CHECK_FLAG::WCF_ITEMNUMBER)
	{
		if (type == ITEMGET(12, 0) || type == ITEMGET(12, 1) || type == ITEMGET(12, 2) || type == ITEMGET(12, 41))
		{
			return WING_TYPE::FIRST_WING;
		}

		else if (type == ITEMGET(12, 3) || type == ITEMGET(12, 4) || type == ITEMGET(12, 5) || type == ITEMGET(12, 6)
			|| type == ITEMGET(13, 30) || type == ITEMGET(12, 42) || type == ITEMGET(12, 49) || type == ITEMGET(12,269))
		{
			return WING_TYPE::SECOND_WING;
		}

		else if (type == ITEMGET(12, 36) || type == ITEMGET(12, 37) || type == ITEMGET(12, 38) || type == ITEMGET(12, 39) || type == ITEMGET(12, 40) ||
			type == ITEMGET(12, 43) || type == ITEMGET(12, 50) || type == ITEMGET(12,268) || type == ITEMGET(12,270))
		{
			return WING_TYPE::THIRD_WING;
		}

		else if ((type >= ITEMGET(12, 130) && type <= ITEMGET(12, 135)) || type == ITEMGET(12,278))
		{
			return WING_TYPE::LITTLE_WING;
		}

		else if (type >= ITEMGET(12, 262) && type <= ITEMGET(12, 265))
		{
			return WING_TYPE::MONSTER_WRING;
		}

		else if (type == ITEMGET(12, 266))
		{
			return WING_TYPE::CHAOSCASTLE_WING;
		}

		else if (type == ITEMGET(12, 267))
		{
			return WING_TYPE::GOODANDDEVIL_WING;
		}

		else
		{
			return WING_TYPE::NONE_WING;
		}
	}

	else
	{
		if (type == 0 || type == 1 || type == 2 || type == 41)
		{
			return WING_TYPE::FIRST_WING;
		}

		else if (type == 3 || type == 4 || type == 5 || type == 6 || type == 30 || type == 42 || type == 49 || type == 269)
		{
			return WING_TYPE::SECOND_WING;
		}

		else if (type == 36 || type == 37 || type == 38 || type == 39 || type == 40 || type == 43 || type == 50 || type == 268 || type == 270)
		{
			return WING_TYPE::THIRD_WING;
		}

		else if ((type >= 130 && type <= 135) || type == 278)
		{
			return WING_TYPE::LITTLE_WING;
		}

		else if (type >= 262 && type <= 265)
		{
			return WING_TYPE::MONSTER_WRING;
		}

		else if (type == 266)
		{
			return WING_TYPE::CHAOSCASTLE_WING;
		}

		else if (type == 267)
		{
			return WING_TYPE::GOODANDDEVIL_WING;
		}

		else
		{
			return WING_TYPE::NONE_WING;
		}
	}

	return WING_TYPE::NONE_WING;
}

BYTE gObjMuunInventoryInsertItemPos(int aIndex, CItem item, int pos)
{
	if (pos < 0 || pos >= MUUN_INVENTORY_SIZE)	// dump 140699FD0: 0..102 (the port accepted 103, one past the array)
	{
		return -1;
	}

	LPOBJ lpObj = &gObj[aIndex];
		
	if (gObj[aIndex].pMuunInventory[pos].IsItem() == TRUE)
	{
		return -1;
	}

	if (item.IsItem() == FALSE)
	{
		return -1;
	}

	lpObj->pMuunInventory[pos] = item;
	return pos;
}

bool gObjFixMuunInventoryPointer(int aIndex)
{
	if (!gObjIsConnected(aIndex))
	{
		g_Log.Add("[Fix Muun Inv.Ptr] [%s][%s] - disconnected", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return false;
	}

	if (gObj[aIndex].pMuunInventory == gObj[aIndex].pMuunInventory1)
	{
		return true;
	}

	if (gObj[aIndex].pMuunInventory == gObj[aIndex].pMuunInventory2)
	{
		if (gObj[aIndex].pTransaction == 1)
		{
			g_Log.Add("[Fix Muun Inv.Ptr] [%s][%s] - Transaction == 1, Do not change Pointer", gObj[aIndex].AccountID, gObj[aIndex].Name);
			return false;
		}

		g_Log.Add("[Fix Muun Inv.Ptr] [%s][%s] - Muun Inventory Pointer was 2", gObj[aIndex].AccountID, gObj[aIndex].Name);

		for (int n = 0; n < MUUN_INVENTORY_SIZE; n++)
		{
			gObj[aIndex].pMuunInventory2[n].Clear();
		}
	}

	else
	{
		g_Log.Add("[Fix Muun Inv.Ptr] [%s][%s] - Muun Inventory Pointer was Wrong", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	gObjSetMuunInventory1Pointer(&gObj[aIndex]);
	return false;
}

void gObjSetMuunInventory1Pointer(LPOBJ lpObj)
{
	lpObj->pMuunInventory = lpObj->pMuunInventory1;
}

BYTE gObjChkMuunInventoryEmpty(OBJECTSTRUCT *lpObj)
{
	for (int i = MAX_MUUN_EFFECT_LIST; i < MUUN_INVENTORY_SIZE; ++i)
	{
		if (!lpObj->pMuunInventory[i].IsItem())
			return i;
	}
	return -1;
}

// dump 14069A230: lMuunExpireDate of a SetPeriod Muun, 0 starts its Duration now, -1 expired
BYTE gObjMuunInventoryInsertItem(int aIndex, CItem item, time_t lMuunExpireDate)
{
	CItem copyitem;
	int iwidth, iheight;

	if (item.GetSize(iwidth, iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	BYTE Ret = gObjChkMuunInventoryEmpty(&gObj[aIndex]);

	if (Ret == (BYTE)-1)
	{
		return (BYTE)-1;
	}

	if (gObj[aIndex].pMuunInventory[Ret].IsItem() == TRUE)
	{
		return -1;
	}

	memcpy(&gObj[aIndex].pMuunInventory[Ret], &item, sizeof(gObj[aIndex].pMuunInventory[Ret]));
	LuaPlugin_OnMuunInventoryInsertItem(aIndex, Ret, item.m_Type);	// Plugins\LuaAPI (dump 14069A230 -> 1406A9FE0)

	if (g_CMuunSystem.IsMuunItem(item.m_Type) == FALSE)
	{
		return Ret;
	}

	if (g_CMuunSystem.IsSetPeriodMuun(item.m_Type) == false)
	{
		if (g_CMuunSystem.IsMuunExpireDate(item.m_Type) == FALSE)
		{
			g_CMuunSystem.SetMuunItemAddPeriodData(&gObj[aIndex], item.m_Type, item.m_Number);
		}

		return Ret;
	}

	if (lMuunExpireDate == -1)
	{
		g_CMuunSystem.SetDisableMuunItemToExpire(&gObj[aIndex], Ret);
		GCMuunInventoryItemListSend(aIndex);
		g_CMuunSystem.GCSendMuunPeriodSetItemList(&gObj[aIndex]);
		return Ret;
	}

	DWORD dwItemDuration;

	if (lMuunExpireDate > 0)
	{
		g_CMuunSystem.SetMuunItemAddSetPeriodData(&gObj[aIndex], item.m_Type, item.m_Number, lMuunExpireDate);
		dwItemDuration = (DWORD)g_CMuunSystem.GetLeftDate(lMuunExpireDate);
	}

	else
	{
		dwItemDuration = g_CMuunSystem.GetMuunPeriodSetDuration(item.m_Type);
		lMuunExpireDate = g_CMuunSystem.GetExpireDate(dwItemDuration);
		g_CMuunSystem.SetMuunItemAddSetPeriodData(&gObj[aIndex], item.m_Type, item.m_Number, 0);
	}

	g_CMuunSystem.GDReqMuunPeriodItemInfoInsert(&gObj[aIndex], item.m_Type, item.m_Number, dwItemDuration, lMuunExpireDate);
	return Ret;
}

BYTE gObjMuunInventoryInsertItem(int aIndex, CMapItem *item)
{
	int iwidth, iheight;
	BYTE blank = 0;

	CItem copyitem;

	if (item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		return -1;
	}

	BYTE Ret = gObjChkMuunInventoryEmpty(&gObj[aIndex]);

	if (Ret == 0xFF)
	{
		return -1;
	}

	if (gObj[aIndex].pMuunInventory[Ret].IsItem() == TRUE)
	{
		return -1;
	}

	copyitem.m_Level = item->m_Level;
	copyitem.m_Durability = item->m_Durability;
				
	copyitem.Convert(item->m_Type, item->m_Option1, item->m_Option2, item->m_Option3, item->m_NewOption, item->m_SetOption, item->m_ItemOptionEx, item->m_SocketOption, item->m_BonusSocketOption, 0, 3);
				
	copyitem.m_Number = item->m_Number;
				
	gObj[aIndex].pMuunInventory[Ret] = copyitem;

	if (g_CMuunSystem.IsMuunItem(item->m_Type) == TRUE)	// dump 14069A550
	{
		if (g_CMuunSystem.IsSetPeriodMuun(item->m_Type) == true)
		{
			g_CMuunSystem.SetMuunItemAddSetPeriodData(&gObj[aIndex], item->m_Type, item->m_Number, 0);

			DWORD dwItemDuration = g_CMuunSystem.GetMuunPeriodSetDuration(item->m_Type);
			g_CMuunSystem.GDReqMuunPeriodItemInfoInsert(&gObj[aIndex], item->m_Type, item->m_Number, dwItemDuration, g_CMuunSystem.GetExpireDate(dwItemDuration));
		}

		else if (g_CMuunSystem.IsMuunExpireDate(item->m_Type) == FALSE)
		{
			g_CMuunSystem.SetMuunItemAddPeriodData(&gObj[aIndex], item->m_Type, item->m_Number);
		}
	}

	return Ret;
}

BYTE gObjMuunInventoryDeleteItem(int aIndex, int itempos)
 {
	 g_CMuunSystem.ClearPeriodMuunItemData(&gObj[aIndex],gObj[aIndex].pMuunInventory[itempos].m_Type,gObj[aIndex].pMuunInventory[itempos].m_Number);

	 if (g_CMuunSystem.IsSetPeriodMuun(gObj[aIndex].pMuunInventory[itempos].m_Type) == true)	// dump 14069A7E0
	 {
		 g_CMuunSystem.GDReqMuunPeriodItemInfoExpire(&gObj[aIndex], gObj[aIndex].pMuunInventory[itempos].m_Type, gObj[aIndex].pMuunInventory[itempos].m_Number);
	 }

	 gObj[aIndex].pMuunInventory[itempos].Clear();
	 return 1;
 }

// local integration of the equipped slot loop of 14069A890 / 14069AC60 (dump 14069A95E / 14069AD0E): the muun to equip can not be
// a copy or an evolution step of an equipped one (0xFF), and only one rank 4 muun within its period may be equipped, ITEMGET(16,477)
// excepted (0xFD). iSkipSlot is the equipped slot the muun leaves (-1 none)
static BYTE gObjCheckMuunEquipSlot(LPOBJ lpObj, CItem * lpMuun, int iSkipSlot)
{
	for (int i = 0; i < MAX_MUUN_EFFECT_LIST; i++)
	{
		CItem * lpEquip = &lpObj->pMuunInventory[i];

		if (lpEquip->IsItem() == FALSE || i == iSkipSlot)
		{
			continue;
		}

		if (lpEquip->m_Type == lpMuun->m_Type)
		{
			return 0xFF;
		}

		int iEvolution = g_CMuunSystem.GetEvolutionMuunItemIndex(lpEquip->m_Type);

		if (iEvolution == -1)
		{
			if (g_CMuunSystem.GetBeforeEvolutionMuunItemIndex(lpEquip->m_Type) == lpMuun->m_Type)
			{
				return 0xFF;
			}
		}
		else if (iEvolution == lpMuun->m_Type)
		{
			return 0xFF;
		}

		if (g_CMuunSystem.GetMuunRankOfMuunInfo(lpEquip->m_Type) == 4 && lpEquip->IsMuunItemPeriodExpire() == false &&
			g_CMuunSystem.GetMuunRankOfMuunInfo(lpMuun->m_Type) == 4 && lpMuun->IsMuunItemPeriodExpire() == false &&
			lpEquip->m_Type != ITEMGET(16,477) && lpMuun->m_Type != ITEMGET(16,477))
		{
			return 0xFD;
		}
	}

	return 0;
}

BYTE gObjMuunInvenMove(OBJECTSTRUCT *lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target, BYTE *siteminfo)
{
	// the port wrote "source < 0 > source > MUUN_INVENTORY_SIZE-1", always false: a slot past the Muun inventory was accepted
	if (source > MUUN_INVENTORY_SIZE - 1)
	{
		g_Log.Add("error : %d", __LINE__);
		return -1;
	}

	if (target > MUUN_INVENTORY_SIZE - 1)
	{
		g_Log.Add("error : %d", __LINE__);
		return -1;
	}

	if (source == target)
	{
		g_Log.Add("error : %d", __LINE__);
		return -1;
	}

	if (lpObj->pMuunInventory[source].IsItem() == FALSE)
	{
		return -1;
	}

	if (lpObj->pMuunInventory[target].IsItem() == TRUE)
	{
		return -1;
	}

	if (target < MAX_MUUN_EFFECT_LIST)
	{
		if (g_CMuunSystem.IsMuunItem(lpObj->pMuunInventory[source].m_Type) == FALSE)
		{
			return -1;
		}

		BYTE btCheck = gObjCheckMuunEquipSlot(lpObj, &lpObj->pMuunInventory[source], source);	// dump 14069A95E

		if (btCheck != 0)
		{
			return btCheck;
		}
	}

	lpObj->pMuunInventory[target] = lpObj->pMuunInventory[source];
	lpObj->pMuunInventory[source].Clear();

	ItemByteConvert(siteminfo, lpObj->pMuunInventory[target]);

	if (target < MAX_MUUN_EFFECT_LIST || source < MAX_MUUN_EFFECT_LIST)
	{
		LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(lpObj->pMuunInventory[target].m_Type);

		if (!pItemAttribute)
		{
			return -1;
		}

		if (pItemAttribute->ItemKindA != 12)
		{
			return -1;
		}

		if (pItemAttribute->ItemKindA == 12 && !pItemAttribute->ItemKindB)
		{
			return -1;
		}

		g_CMuunSystem.MuunItemEquipment(lpObj->m_Index, target, source);

		if (target && !source)
		{
			GSProtocol.GCMuunEquipmentChange(lpObj->m_Index, 0);
		}

		else
		{
			GSProtocol.GCMuunEquipmentChange(lpObj->m_Index, 0);
		}
	}

	return 22;
}

// S22 IGC.GameServer_R_dump.exe sub_14069AC60: a muun of the personal store back to the muun inventory (CGInventoryItemMove 4 -> 22
// with Common.ini [Custom] EnabledMuunTradePStore), answers 22 (0xFD a second rank 4 muun). Local corrections of the original: the
// dump accepts the positions 203..238 (main inventory, pentagram and earring slots too), takes any item into the slots 3.. and only
// clears the item (the personal store map stays set); here the personal store range, only muuns / Stones of Evolution, no change
// while the store is open, and gObjInventoryDeleteItem
BYTE gObjPShopMuunInventoryMove(LPOBJ lpObj, BYTE source, BYTE target, BYTE * siteminfo)
{
	if (source < PSHOP_START_RANGE || source >= PSHOP_END_RANGE || target >= MUUN_INVENTORY_SIZE)
	{
		g_Log.Add("error : %d", __LINE__);
		return -1;
	}

	if (lpObj->m_PlayerData->m_bPStoreOpen == true)
	{
		return -1;
	}

	CItem * lpItem = &lpObj->pInventory[source];

	if (lpItem->IsItem() == FALSE || lpObj->pMuunInventory[target].IsItem() == TRUE)
	{
		return -1;
	}

	if (g_CMuunSystem.IsMuunItem(lpItem->m_Type) == false && g_CMuunSystem.IsStoneofEvolution(lpItem->m_Type) == false)
	{
		return -1;
	}

	if (target < MAX_MUUN_EFFECT_LIST)
	{
		if (g_CMuunSystem.IsMuunItem(lpItem->m_Type) == false)
		{
			return -1;
		}

		BYTE btCheck = gObjCheckMuunEquipSlot(lpObj, lpItem, -1);	// dump 14069AD0E

		if (btCheck != 0)
		{
			return btCheck;
		}
	}

	lpObj->pMuunInventory[target] = *lpItem;
	gObjInventoryDeleteItem(lpObj->m_Index, source);
	ItemByteConvert(siteminfo, lpObj->pMuunInventory[target]);

	// dump 14069AF4C / 1405D9BBB: a muun put into an equipped slot
	if (target < MAX_MUUN_EFFECT_LIST)
	{
		LPITEM_ATTRIBUTE lpAttr = GetItemAttr(lpObj->pMuunInventory[target].m_Type);

		if (lpAttr == NULL || lpAttr->ItemKindA != 12 || lpAttr->ItemKindB == 0)
		{
			return -1;
		}

		g_CMuunSystem.MuunItemEquipment(lpObj->m_Index, target, source);
		GSProtocol.GCMuunEquipmentChange(lpObj->m_Index, 0);
	}

	return 22;
}

int gObjMuunInventorySearchSerialNumber(OBJECTSTRUCT *lpObj, UINT64 serial)
{
	int result;
	int count; 

	UINT64 s_num; 
	UINT64 s_numa;

	count = 0;
	if (gItemSerialCheck)
	{
		if (serial)
		{
			for (int n = 0; n < MUUN_INVENTORY_SIZE; ++n)
			{
				s_num = lpObj->pMuunInventory[n].GetNumber();
				if (s_num)
				{
					if (s_num == serial)
						++count;
				}
			}
			if (count > 1)
			{
				for (int na = 0; na < MUUN_INVENTORY_SIZE; ++na)
				{
					s_numa = lpObj->pMuunInventory[na].GetNumber();
					if (s_numa && s_numa == serial)
					{
						GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,565) , lpObj->m_Index, 1);
						g_Log.Add("MuunInventory CopyItem %s", lpObj->AccountID);
						gObjUserKill(lpObj->m_Index);
					}
				}
				result = 0;
			}
			else
			{
				result = 1;
			}
		}
		else
		{
			result = 1;
		}
	}
	else
	{
		result = 1;
	}
	return result;
}

void gObjEventInventoryItemSet(int aIndex, int itempos, BYTE set_byte)
{
	int width, height;

	if (itempos < 0 || itempos > EVENT_INVENTORY_SIZE - 1)
	{
		return;
	}

	if (gObj[aIndex].pEventInventory[itempos].GetSize(width, height) == 0)
	{
		g_Log.Add("error %s %d", __FILE__, __LINE__);
		return;
	}

	gObjEventInventoryItemBoxSet(aIndex, itempos, width, height, set_byte);
}

void gObjEventInventoryItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = itempos % 8;
	int itemposy = itempos / 8;

	for (int y = 0; y < yl; y++)
	{
		for (int x = 0; x < xl; x++)
		{
			if (ExtentCheck(x + itemposx, y + itemposy, 8, 4) == TRUE)
			{
				*(BYTE*)(gObj[aIndex].pEventInventoryMap + (itemposy + y) * 8 + (itemposx + x)) = set_byte;
			}

			else
			{
				g_Log.Add("error %s %d", __FILE__, __LINE__);
				return;
			}
		}
	}
}

bool gObjFixEventInventoryPointer(int aIndex)
{
	if (gObjIsConnected(aIndex) == 0)
	{
		g_Log.Add("[Fix Event Inv.Ptr] [%s][%s] - disconnected", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return false;
	}

	if (gObj[aIndex].pEventInventory == gObj[aIndex].pEventInventory1)
	{
		return true;
	}

	if (gObj[aIndex].pEventInventory == gObj[aIndex].pEventInventory2)
	{
		if (gObj[aIndex].pTransaction == 1)
		{
			g_Log.Add("[Fix Event Inv.Ptr] [%s][%s] - Transaction == 1, Do not change Pointer", gObj[aIndex].AccountID, gObj[aIndex].Name);
			return false;
		}
		else
		{
			g_Log.Add("[Fix Event Inv.Ptr] [%s][%s] - Event Inventory Pointer was 2", gObj[aIndex].AccountID, gObj[aIndex].Name);

			for (int n = 0; n < INVENTORY_SIZE; n++)
			{
				gObj[aIndex].pEventInventory2[n].Clear();
			}
		}
	}
	else
	{
		g_Log.Add("[Fix Event Inv.Ptr] [%s][%s] - Event Inventory Pointer was Wrong", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	gObjSetEventInventory1Pointer(&gObj[aIndex]);

	return false;
}

bool gObjEventInventoryDeleteItem(int aIndex, int itempos)
{
	gObjEventInventoryItemSet(aIndex, itempos, -1);
	gObj[aIndex].pEventInventory[itempos].Clear();

	return TRUE;
}

BYTE gObjEventInventoryInsertItemTemp(LPOBJ lpObj, CMapItem * Item)
{
	CItem item;
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (Item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pEventInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjEventInventoryRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;
}

BYTE gObjEventInventoryInsertItem(int aIndex, CMapItem * item)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	CItem copyitem;

	if (item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(gObj[aIndex].pEventInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjEventInventoryRectCheck(aIndex, w, h, iwidth, iheight);
				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					copyitem.m_Level = item->m_Level;
					copyitem.m_Durability = item->m_Durability;

					copyitem.Convert(item->m_Type, item->m_Option1, item->m_Option2, item->m_Option3, item->m_NewOption, item->m_SetOption, item->m_ItemOptionEx, item->m_SocketOption, item->m_BonusSocketOption, 0, CURRENT_DB_VERSION);
					copyitem.SetPetItemInfo(item->m_PetItem_Level, item->m_PetItem_Exp);

					copyitem.m_Number = item->m_Number;

					gObj[aIndex].pEventInventory[blank] = copyitem;

					// occupied mark 1 instead of the low byte of m_Type (0xFF for x,255 / x,511 left the cells free; original defect)
					gObjEventInventoryItemSet(aIndex, blank, 1);
					return blank;
				}
			}
		}
	}

GOTO_EndFunc:
	return -1;
}

BYTE gObjEventInventoryInsertItem(int aIndex, CItem item)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (item.GetSize((int&)iwidth, (int&)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(gObj[aIndex].pEventInventoryMap + h * 8 + w) == 255)
			{
				blank = gObjEventInventoryRectCheck(aIndex, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}

				if (blank != 255)
				{
					// dump 14069BB4C: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
					if (gObjEventInventorySearchSerialNum(&gObj[aIndex], item.m_Number) == 0)
					{
						return -1;
					}

					gObj[aIndex].pEventInventory[blank] = item;

					// occupied mark 1 instead of the low byte of m_Type (0xFF for x,255 / x,511 left the cells free; original defect)
					gObjEventInventoryItemSet(aIndex, blank, 1);
					LuaPlugin_OnEventInventoryInsertItem(aIndex, blank, item.m_Type);	// Plugins\LuaAPI (dump 14069BA30 -> 1406AA0A0)
					return blank;
				}
			}
		}
	}

GOTO_EndFunc:
	return -1;
}

// dump 14069B840 (name not recovered): gObjInventoryInsertItemAtPos on the event inventory (4 x 8)
BYTE gObjEventInventoryInsertItemAtPos(int aIndex, CItem item, BYTE btPos)
{
	int iwidth, iheight;

	if (item.GetSize((int&)iwidth, (int&)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	LPOBJ lpObj = &gObj[aIndex];

	for (int h = 0; h < 4; h++)
	{
		for (int w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pEventInventoryMap + h * 8 + w) != 255)
			{
				continue;
			}

			BYTE blank = gObjEventInventoryRectCheck(aIndex, w, h, iwidth, iheight);

			if (blank == 254)
			{
				return -1;
			}

			if (blank == 255 || blank != btPos)
			{
				continue;
			}

			if (gObjEventInventorySearchSerialNum(lpObj, item.m_Number) == 0)
			{
				return -1;
			}

			lpObj->pEventInventory[blank] = item;

			// S22 IGC.GameServer_R_dump.exe sub_14069B840 (14069BA0C): the dump marks the cells with the low byte of m_Type (original
			// defect): an item whose index ends in 0xFF (x,255 / x,511) left its cells "free" (0xFF) and allowed overlapping inserts.
			// The cells only mean occupied (!= 0xFF), so 1 is written as in the other event inventory set paths
			gObjEventInventoryItemSet(aIndex, blank, 1);
			return blank;
		}
	}

	return -1;
}

BYTE gObjEventInvenItemOverlap(LPOBJ lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target)
{
	CItem* sitem = &lpObj->pEventInventory[source];
	CItem* titem = &lpObj->pEventInventory[target];

	int max_count = 0;

	if (titem->IsItem() == FALSE)
	{
		return 0;
	}

	LPITEM_ATTRIBUTE pSItemAttribute = GetItemAttr(sitem->m_Type);
	LPITEM_ATTRIBUTE pTItemAttribute = GetItemAttr(titem->m_Type);

	if (!pSItemAttribute || !pTItemAttribute)
	{
		return 1;
	}

	if (pSItemAttribute->ItemKindA != 11 || pTItemAttribute->ItemKindA != 11)
	{
		return 1;
	}

	max_count = IsOverlapItem(sitem->m_Type);

	// S22 IGC.GameServer_R_dump.exe sub_14069BCC0 (gObjEventInvenMove): the moved amount is the room of the target, at most the
	// source durability (the 9.5 code took the target durability when the source had less, creating durability)
	if (max_count && titem->m_Type == sitem->m_Type && titem->m_Level == sitem->m_Level && titem->m_Durability < max_count)
	{
		int sdur = max_count - (int)titem->m_Durability;

		if ((float)sdur > sitem->m_Durability)
		{
			sdur = (int)sitem->m_Durability;
		}

		titem->m_Durability = sdur + titem->m_Durability;
		sitem->m_Durability -= sdur;

		// dump 14069BE0D / 14069BEC4: a full stack of (14,215) gives (14,216) and one of (14,278) gives (14,244), level of the source
		static const int s_iStackItem[2][2] = { { ITEMGET(14, 215), ITEMGET(14, 216) }, { ITEMGET(14, 278), ITEMGET(14, 244) } };

		for (int i = 0; i < 2; i++)
		{
			if (titem->m_Type != s_iStackItem[i][0] || titem->m_Durability < max_count)
			{
				continue;
			}

			titem->m_Durability -= max_count;

			if (titem->m_Durability == 0.0)
			{
				gObjEventInventoryItemSet(lpObj->m_Index, target, -1);
				lpObj->pEventInventory[target].Clear();
				GSProtocol.GCEventInventoryItemDeleteSend(lpObj->m_Index, target, TRUE);

				*durTsend = FALSE;
			}
			else
			{
				*durTsend = TRUE;
			}

			ItemSerialCreateSend(lpObj->m_Index, 226, lpObj->X, lpObj->Y, s_iStackItem[i][1], sitem->m_Level, 0, 0, 0, 0, lpObj->m_Index, 0, 0, 0, 0, 0);
		}

		// dump 14069BF96: the source used up is deleted and the new durability of the target is sent (the 9.5 code flagged the
		// deleted source instead)
		if (sitem->m_Durability <= 0.0)
		{
			gObjEventInventoryItemSet(lpObj->m_Index, source, -1);
			sitem->Clear();
			GSProtocol.GCEventInventoryItemDeleteSend(lpObj->m_Index, source, FALSE);
			*durTsend = TRUE;
			return 21;
		}

		// dump 14069BFEC flags only the source here; port fix: the target durability changed too and both are sent by
		// CGInventoryItemMove although the move result is 0xFF (the dump returns before sending them, leaving the client stale)
		*durSsend = TRUE;
		*durTsend = TRUE;
	}

	return -1;
}

BYTE gObjEventInvenMove(LPOBJ lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target)
{
	BYTE TempEventInventoryMap[32];

	if (source > EVENT_INVENTORY_SIZE - 1)
	{
		return -1;
	}

	if (target > EVENT_INVENTORY_SIZE - 1)
	{
		return -1;
	}

	if (source == target)
	{
		return -1;
	}

	BYTE btRet = gObjEventInvenItemOverlap(lpObj, durSsend, durTsend, source, target);

	if (btRet == 1)
	{
		return -1;
	}

	else if (btRet == 21 || btRet == 0xFF)
	{
		return btRet;
	}

	if (lpObj->pEventInventory[source].IsItem() == FALSE || lpObj->pEventInventory[target].IsItem() == TRUE)
	{
		return -1;
	}

	int width, height;

	lpObj->pEventInventory[source].GetSize(width, height);
	memcpy(&TempEventInventoryMap, lpObj->pEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);
	gObjEventInventoryItemBoxSet(lpObj->m_Index, source, width, height, -1);

	int w = target % 8;
	int h = target / 8;

	if (ExtentCheck(w, h, 8, 4) == FALSE)
	{
		// dump 14069C100 restores the saved map over pEventInventory (obj+0x1000), overwriting the first event item and leaving the
		// source cells free (original defect): the map is restored into pEventInventoryMap (obj+0x1018) as in the other paths
		memcpy(lpObj->pEventInventoryMap, TempEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);
		return -1;
	}

	if (*(BYTE*)(lpObj->pEventInventoryMap + h * 8 + w) != 0xFF)
	{
		memcpy(lpObj->pEventInventoryMap, TempEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);
		return -1;
	}

	BYTE blank = gObjEventInventoryRectCheck(lpObj->m_Index, w, h, width, height);

	if (blank == 0xFF)
	{
		memcpy(lpObj->pEventInventoryMap, TempEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);
		return -1;
	}

	memcpy(&lpObj->pEventInventory[blank], &lpObj->pEventInventory[source], sizeof(lpObj->pEventInventory[blank]));
	lpObj->pEventInventory[source].Clear();
	gObjEventInventoryItemBoxSet(lpObj->m_Index, blank, width, height, lpObj->pEventInventory[blank].m_Type);

	return 21;
}

BYTE gObjEventInventoryTradeMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	int h, w, iwidth, iheight, s_num, blank;

	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_State == 32)
	{
		g_Log.AddC(TColor::Red, "[gObjEventInventoryTradeMove] Can't move item in inventory - MapServerMove");
		return -1;
	}

	if (source > EVENT_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	if (lpObj->pEventInventory[source].IsItem() == 0)
	{
		return -1;
	}

	if (lpObj->TargetNumber < 0)
	{
		return -1;
	}

	if (lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 1)
	{
		return -1;
	}

	LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(lpObj->pEventInventory[source].m_Type);

	if (pItemAttribute == NULL)
	{
		return -1;
	}

	if (pItemAttribute->ItemKindA != 11)
	{
		return -1;
	}

	if (!IsTransactionItem(lpObj->pEventInventory[source].m_Type))
	{
		return -1;
	}

	lpObj->pEventInventory[source].GetSize((int &)iwidth, (int &)iheight);
	s_num = lpObj->pEventInventory[source].GetNumber();

	// dump 14069C38B: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
	if (gObjEventInventorySearchSerialNum(lpObj, s_num) == 0)
	{
		return -1;
	}

	w = target % 8;
	h = target / 8;

	if (ExtentCheck(w, h, 8, 4) == 0)
	{
		return -1;
	}

	if (*(BYTE*)(lpObj->TradeMap + h * 8 + w) == 255)
	{
		BYTE itembuf[13];
		blank = gObjTradeRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

		if (blank == 255)
		{
			return -1;
		}

		lpObj->Trade[blank] = lpObj->pEventInventory[source];
		gObjEventInventoryDeleteItem(lpObj->m_Index, source);
		gObjTradeItemBoxSet(lpObj->m_Index, blank, iwidth, iheight, lpObj->Trade[blank].m_Type);
		ItemByteConvert(itembuf, lpObj->Trade[blank]);
		GSProtocol.GCTradeOtherAdd(lpObj->TargetNumber, blank, itembuf);
		return true;
	}

	return -1;
}

BYTE gObjTradeEventInventoryMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	int iwidth, iheight;
	UINT64 s_num;
	BYTE itembuf[13];

	if (source > TRADE_BOX_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	if (target > EVENT_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	if (lpObj->TargetNumber < 0)
	{
		return -1;
	}

	if (lpObj->Trade[source].IsItem() == 0)
	{
		return -1;
	}

	if (IsEventItem(lpObj->Trade[source].m_Type) == FALSE)
	{
		return -1;
	}

	if (lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 1)
	{
		return -1;
	}

	if (gObjEventInventoryInsertItemPos(lpObj->m_Index, lpObj->Trade[source], target, 1) == 255)
	{
		return -1;
	}

	s_num = 0;
	s_num = lpObj->Trade[source].m_Number;

	lpObj->Trade[source].GetSize((int &)iwidth, (int &)iheight);

	gObjTradeItemBoxSet(lpObj->m_Index, source, iwidth, iheight, 255);
	lpObj->Trade[source].Clear();

	ItemByteConvert(itembuf, lpObj->Trade[source]);

	GSProtocol.GCTradeOtherDel(lpObj->TargetNumber, source);

	// dump 14069C78C: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
	if (gObjEventInventorySearchSerialNum(lpObj, s_num) == 0)
	{
		return -1;
	}

	return 21;
}

void gObjTempEventInventoryItemBoxSet(BYTE * TempMap, int itempos, int xl, int yl, BYTE set_byte)
{
	int itemposx = itempos % 8;
	int itemposy = itempos/ 8;

	for (int y = 0; y < yl; y++)
	{
		for (int x = 0; x < xl; x++)
		{
			*(BYTE*)(TempMap + (itemposy + y) * 8 + (itemposx + x)) = set_byte;
		}
	}
}

BYTE gObjTempEventInventoryRectCheck(int aIndex, BYTE * TempMap, int sx, int sy, int width, int height)
{
	int x, y, blank = 0;

	if (sx + width > 8)
	{		
		return -1;
	}

	if (sy + height > 4)
	{
		return -2;
	}

	for (y = 0; y < height; y++)
	{
		for (x = 0; x < width; x++)
		{
			if (ExtentCheck(sx + x, sy + y, 8, 4) && *(BYTE*)(TempMap + (sy + y) * 8 + (sx + x)) != 255)
			{
				return -1;
			}
		}
	}

	if (blank == 0)
	{
		return sx + sy * 8;
	}

	return -1;
}

BYTE gObjTempEventInventoryInsertItem(LPOBJ lpObj, CItem item, BYTE * TempMap)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (item.GetSize(iwidth, iheight) == 0)
	{
		g_Log.Add("Item does not exist [%s][%d] %d", __FILE__, __LINE__, item.m_Type);
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(TempMap + h * 8 + w) == 255)
			{
				blank = gObjTempEventInventoryRectCheck(lpObj->m_Index, TempMap, w, h, iwidth, iheight);

				if (blank == 254)
				{
					goto GOTO_EndFunc;
				}
				if (blank != 255)
				{
					gObjTempEventInventoryItemBoxSet(TempMap, blank, iwidth, iheight, item.m_Type);
					return blank;
				}
			}
		}
	}
GOTO_EndFunc:
	return -1;
}

BOOL CheckEventInventoryEmptySpace(LPOBJ lpObj, int iItemHeight, int iItemWidth)
{
	int h = 0;
	int w = 0;
	BYTE blank = 0;

	for (h = 0; h<4; h++)
	{
		for (w = 0; w<8; w++)
		{
			if (*(BYTE*)(lpObj->pEventInventoryMap + (h)* 8 + (w)) == 255)
			{
				blank = gObjEventInventoryRectCheck(lpObj->m_Index, w, h, iItemWidth, iItemHeight);

				if (blank == 0xFE)
					return FALSE;

				if (blank != 0xFF)
					return TRUE;
			}
		}
	}

	return FALSE;
}

BOOL IsEventItem(CItem item)
{
	LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(item.m_Type);

	if (!pItemAttribute)
	{
		return FALSE;
	}

	return pItemAttribute->ItemKindA == 11;
}

BOOL IsEventItem(int iType)
{
	LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(iType);

	if (!pItemAttribute)
	{
		return FALSE;
	}

	return pItemAttribute->ItemKindA == 11;
}

BYTE gObjEventInventoryRectCheck(int aIndex, int sx, int sy, int width, int height)
{
	int x, y;
	int blank = 0;

	if (sx + width > 8)
	{
		return -1;
	}

	if (sy + height > 4)
	{
		return -2;
	}

	int xx, yy;

	for (y = 0; y < height; y++)
	{
		yy = sy + y;

		for (x = 0; x < width; x++)
		{
			xx = sx + x;

			if (ExtentCheck(xx, yy, 8, 4))
			{
				if (*(BYTE*)(gObj[aIndex].pEventInventoryMap + (sy + y) * 8 + (sx + x)) != 255)
				{
					return -1;
				}
			}
			else
			{
				g_Log.Add("error : %s %d", __FILE__, __LINE__);
				return -1;
			}
		}
	}

	if (blank == 0)
	{
		return sx + sy * 8;
	}

	return  -1;
}

// dump 14069CDD0. Port fixes: the dump takes the position 32 (one past the event inventory) and answers 0 (the position 0) when
// the rect check fails, so the callers that test 0xFF took a refused item as inserted and deleted the source; 0xFF here
BYTE gObjEventInventoryInsertItemPos(int aIndex, CItem item, int pos, BOOL RequestCheck)
{
	if (pos < 0 || pos >= EVENT_INVENTORY_SIZE)
	{
		return -1;
	}

	LPOBJ lpObj;
	BYTE TempInventoryMap[EVENT_INVENTORY_MAP_SIZE];

	int w, h, iwidth, iheight;

	int blank, useClass = 0;

	lpObj = &gObj[aIndex];

	if (lpObj->pEventInventory[pos].IsItem() == 1)
	{
		return -1;
	}

	if (item.IsItem() == 0)
	{
		return -1;
	}

	w = pos % 8;
	h = pos / 8;

	item.GetSize((int &)iwidth, (int &)iheight);

	if (!ExtentCheck(w, h, 8, 4))
	{
		return -1;
	}

	memcpy(TempInventoryMap, lpObj->pEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);

	if (*(BYTE*)(lpObj->pEventInventoryMap + h * 8 + w) != 255)
	{
		memcpy(lpObj->pEventInventoryMap, TempInventoryMap, EVENT_INVENTORY_MAP_SIZE);
		return -1;
	}

	blank = gObjEventInventoryRectCheck(lpObj->m_Index, w, h, iwidth, iheight);

	if (blank >= 254)
	{
		memcpy(lpObj->pEventInventoryMap, TempInventoryMap, EVENT_INVENTORY_MAP_SIZE);
		return -1;
	}

	lpObj->pEventInventory[pos] = item;
	gObjEventInventoryItemSet(aIndex, pos, 1);

	return pos;
}

// S22 IGC.GameServer_R_dump.exe sub_14069D110: an event item (KindA 11) of the event inventory to the chaos box (CGInventoryItemMove
// 21 -> 3 / 10 / 27). The dump checks positions up to 32 and answers 10 also when the chaos box refuses the item, which leaves the
// client showing it moved: here the position is < 32 and a refused insert answers 0xFF
BYTE gObjEventInventoryChaosBoxMove(LPOBJ lpObj, BYTE source, BYTE target, LPBYTE siteminfo)
{
	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32 || lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.AddC(TColor::Red, "[gObjInventoryMoveItem] Can't move item in inventory - MapServerMove");
		return -1;
	}

	if (source >= EVENT_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	CItem * lpItem = &lpObj->pEventInventory[source];

	if (lpItem->IsItem() == FALSE)
	{
		return -1;
	}

	LPITEM_ATTRIBUTE lpAttr = GetItemAttr(lpItem->m_Type);

	if (lpAttr == NULL || lpAttr->ItemKindA != ITEM_KIND_A_EVENT_INVENTORY_ITEM)
	{
		return -1;
	}

	if (gObjEventInventorySearchSerialNum(lpObj, lpItem->GetNumber()) == FALSE)
	{
		return -1;
	}

	// dump 14069D24D: the item the client sees must be the one of the position
	int iType = 0;
	BYTE btLevel = 0;
	BYTE btOp1 = 0;
	BYTE btOp2 = 0;
	BYTE btOp3 = 0;
	BYTE btDur = 0;

	BufferItemtoConvert3(siteminfo, iType, btLevel, btOp1, btOp2, btOp3, btDur);

	if (lpItem->m_Type != iType || lpItem->m_Level != btLevel || lpItem->m_Option1 != btOp1 || lpItem->m_Option2 != btOp2 || lpItem->m_Option3 != btOp3)
	{
		g_Log.AddC(TColor::Red, "Item information does not match. %x %x %x %x %x/ %x %x %x %x %x", iType, btLevel, btOp1, btOp2, btOp3,
			lpItem->m_Type, lpItem->m_Level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3);
		return -1;
	}

	if (gObjChaosBoxInsertItemPos(lpObj->m_Index, *lpItem, target, -1) == 0xFF)
	{
		return -1;
	}

	gObjEventInventoryDeleteItem(lpObj->m_Index, source);	// dump 14069B420
	return 10;
}

// S22 IGC.GameServer_R_dump.exe sub_14069D410: an event item of the chaos box back to the event inventory (CGInventoryItemMove
// 3 / 10 / 27 -> 21), answers 21. The dump checks both positions up to 32, here < 32
BYTE gObjChaosBoxEventInventoryMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32 || lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.AddC(TColor::Red, "[gObjInventoryMoveItem] Can't move item in inventory - MapServerMove");
		return -1;
	}

	if (source >= CHAOS_BOX_SIZE || target >= EVENT_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	CItem * lpItem = &lpObj->pChaosBox[source];

	if (lpItem->IsItem() == FALSE || IsEventItem(lpItem->m_Type) == FALSE)
	{
		return -1;
	}

	if (gObjEventInventoryInsertItemPos(lpObj->m_Index, *lpItem, target, FALSE) == 0xFF)
	{
		return -1;
	}

	gObjChaosBoxDeleteItem(lpObj->m_Index, source);	// dump 140675D90
	return 21;
}

// S22 IGC.GameServer_R_dump.exe sub_14069D5A0: a muun or a Stone of Evolution of the chaos box back to the muun inventory
// (CGInventoryItemMove 10 / 27 -> 22), answers 22. The dump checks the positions up to 32 / 103, here < 32 / < 103
BYTE gObjChaosBoxMuunInventoryMove(LPOBJ lpObj, BYTE source, BYTE target)
{
	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32 || lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.AddC(TColor::Red, "[gObjInventoryMoveItem] Can't move item in inventory - MapServerMove");
		return -1;
	}

	if (source >= CHAOS_BOX_SIZE || target >= MUUN_INVENTORY_SIZE)
	{
		g_Log.Add("error : %s %d", __FILE__, __LINE__);
		return -1;
	}

	CItem * lpItem = &lpObj->pChaosBox[source];

	if (lpItem->IsItem() == FALSE || (g_CMuunSystem.IsMuunItem(lpItem->m_Type) == false && g_CMuunSystem.IsStoneofEvolution(lpItem->m_Type) == false))
	{
		return -1;
	}

	if (gObjMuunInventoryInsertItemPos(lpObj->m_Index, *lpItem, target) == 0xFF)	// dump 140699FD0
	{
		return -1;
	}

	gObjChaosBoxDeleteItem(lpObj->m_Index, source);	// dump 140675D90
	return 22;
}

BOOL gObjEventInventorySearchSerialNum(LPOBJ lpObj, UINT64 serial)
{
	UINT64 s_num;
	int count = 0;

	if (gItemSerialCheck == 0)
	{
		return true;
	}

	if (serial == 0 || serial == (UINT64)-1)
	{
		return true;
	}

	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		s_num = lpObj->pEventInventory[n].GetNumber();

		if (s_num != 0 && s_num == serial && s_num != (UINT64)-1)
		{
			count++;
		}
	}

	if (count <= 1)
	{
		return true;
	}

	for (int n = 0; n < EVENT_INVENTORY_SIZE; n++)
	{
		s_num = lpObj->pEventInventory[n].GetNumber();

		if (s_num != 0 && s_num == serial && s_num != (UINT64)-1)
		{
			g_Log.Add("error-L1: CopyItem Id[%s] Char[%s] Item[%s] InventoryPos[%d] serial[%I64d]", lpObj->AccountID, lpObj->Name, lpObj->pEventInventory[n].GetName(), n, s_num);
			GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,15), lpObj->m_Index, 1);
			gObjUserKill(lpObj->m_Index);
		}
	}

	return false;
}

void gObjSetEventInventory1Pointer(LPOBJ lpObj)
{
	lpObj->pEventInventory = lpObj->pEventInventory1;
	lpObj->pEventInventoryMap = lpObj->pEventInventoryMap1;
}

void gObjSetEventInventory2Pointer(LPOBJ lpObj)
{
	lpObj->pEventInventory = lpObj->pEventInventory2;
	lpObj->pEventInventoryMap = lpObj->pEventInventoryMap2;
}

// S22 IGC.GameServer_R_dump.exe sub_14069D720: the items a jewel does not apply to. bSetItem is CItem::IsSetItem of the target,
// iJewelType the jewel (-1 for Bless / Soul / Life and the bundles), bAllowEventWings [Jewels] AllowEnchantEventWings (14135D67F,
// only CJewelsManager::UseJewel passes it). The wing classes come from 140699EE0 (ItemKindA 6 + ItemKindB), not from the item number
BOOL IsNotApplyJewelToItems(WORD sItemType, BOOL bSetItem, int iJewelType, bool bAllowEventWings)
{
	if (sItemType == ITEMGET(4, 7) || sItemType == ITEMGET(4, 15))
	{
		return TRUE;
	}

	if (sItemType == ITEMGET(0, 41))
	{
		return TRUE;
	}

	// 14069D747: the ancient legendary weapons / armors only take the custom jewels 0x29F7..0x29FD (Excess .. ITEMGET(20,509))
	if (iJewelType < ITEMGET(20, 503) || iJewelType > ITEMGET(20, 509))
	{
		if (bSetItem != FALSE && (g_LegendaryItem.IsLegendaryWeapon(sItemType) == true || g_LegendaryItem.IsLegendaryArmor(sItemType) == true))
		{
			return TRUE;
		}
	}

	if (GetItemKindA(sItemType) == ITEM_KIND_A_WING)
	{
		int iKindB = GetItemKindB(sItemType);

		// 140699EE0 type 14 (small wings) always refused, 16 / 17 (the event wings) unless allowed
		if (iKindB == ITEM_KIND_B_SMALL_WING)
		{
			return TRUE;
		}

		if (iKindB == ITEM_KIND_B_CCF_WING || iKindB == ITEM_KIND_B_GOLDCOLOSSUS_WING)
		{
			return bAllowEventWings == false ? TRUE : FALSE;
		}

		// the other wing classes of 140699EE0 (types 11..13, 15, 18, 22..24) take jewels; a KindB it does not classify is type 10
		// and falls through to the group check below
		if (iKindB == ITEM_KIND_B_MONSTER_WING || sItemType == ITEMGET(12, 268) || iKindB == ITEM_KIND_B_WING_POWER ||
			(iKindB >= ITEM_KIND_B_WING_1ST && iKindB <= ITEM_KIND_B_RAGEFIGHTER_CAPE) || iKindB == ITEM_KIND_B_WING_2_5 || iKindB == ITEM_KIND_B_WING_4TH)
		{
			return FALSE;
		}
	}

	// 14069D79F: no wing class, the pentagrams take jewels, every other item from group 12 on does not
	if (g_PentagramSystem.IsKindPentagram(sItemType) == true)
	{
		return FALSE;
	}

	if (sItemType >= ITEMGET(12, 0))
	{
		return TRUE;
	}

	return FALSE;
}

BOOL UseBundleOfBlessJewel(LPOBJ lpObj, int source, int target)
{
	if (source < 0 || source > MAIN_INVENTORY_SIZE)
	{
		return FALSE;
	}

	if (target < 0 || target > MAIN_INVENTORY_SIZE)
	{
		return FALSE;
	}

	if (lpObj->pInventory[source].IsItem() == FALSE)
	{
		return FALSE;
	}

	if (lpObj->pInventory[target].IsItem() == FALSE)
	{
		return FALSE;
	}

	if (g_MineSystem.IsPickax(lpObj->pInventory[target].m_Type) == FALSE)
	{
		return FALSE;
	}

	CItem * ItemPickax = &lpObj->pInventory[target];
	short sRepairValue = g_MineSystem.GetRepairValueOfJewel(lpObj->pInventory[source].m_Type);

	if (sRepairValue < 0)
	{
		ItemPickax->m_Durability = 255.0;
	}

	if (ItemPickax->m_Durability + sRepairValue > 255.0)
	{
		return FALSE;
	}

	ItemPickax->m_Durability += sRepairValue;
	g_Log.Add("[MineSystem][PICKAX][BUNDLE_REPAIR][SUCCESS][%s][%s][Type:%d][Index:%d][Level:%d][Serial:%I64d] - %d/255 (+%d)",
		lpObj->AccountID, lpObj->Name, lpObj->pInventory[source].m_Type / 512, lpObj->pInventory[source].m_Type % 512, lpObj->pInventory[source].m_Level,
		lpObj->pInventory[source].m_Number, (int)lpObj->pInventory[source].m_Durability, sRepairValue);

	return TRUE;
}

// dump 14069D7C0: jewel of bless on a fenrir, a pickax or the dark transform ring (13,268). S22: the maximum durability is the
// m_BaseDurability of the item and the fenrir/ring values come from PetSettings.ini
BOOL IsExceptionJewelOfBlessInchant(LPOBJ lpObj, int source, int target)
{
	if (lpObj->pInventory[target].m_Type == ITEMGET(13, 37))
	{
		CItem * ItemFenrir = &lpObj->pInventory[target];
		float fMaxDur = ItemFenrir->m_BaseDurability;

		if (ItemFenrir->m_Durability >= fMaxDur)
		{
			return false;
		}

		if (ItemFenrir->IsPeriodItem() == TRUE)
		{
			return false;
		}

		if (rand() % 10000 < ItemFenrir->GetFenrirRepairRate())
		{
			int iAddDur = rand() % g_ConfigRead.pet.FenrirRandomRepairValue + g_ConfigRead.pet.FenrirStaticRepairValue;
			float fNewDur = ItemFenrir->m_Durability + iAddDur;

			ItemFenrir->m_Durability = (fNewDur > fMaxDur) ? fMaxDur : fNewDur;

			MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,257), int(ItemFenrir->m_Durability));

			g_Log.Add("[FENRIR REPAIR][SUCCESS] [%s][%s] - %d/%d (+%d)", lpObj->AccountID, lpObj->Name, (int)ItemFenrir->m_Durability, (int)fMaxDur, iAddDur);
		}
		else
		{
			MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,258));

			g_Log.Add("[FENRIR REPAIR][FAILED] [%s][%s] - %d/%d", lpObj->AccountID, lpObj->Name, (int)ItemFenrir->m_Durability, (int)fMaxDur);
		}

		return true;
	}

	else if (g_MineSystem.IsPickax(lpObj->pInventory[target].m_Type) == TRUE)
	{
		CItem * ItemPickax = &lpObj->pInventory[target];
		short sRepairValue = g_MineSystem.GetRepairValueOfJewel(lpObj->pInventory[source].m_Type);	// dump 14069D985 sub_14052D330: type only

		if (sRepairValue < 0)
		{
			return FALSE;
		}

		if (ItemPickax->m_Durability + sRepairValue > ItemPickax->m_BaseDurability)
		{
			return FALSE;
		}

		ItemPickax->m_Durability += sRepairValue;
		g_Log.Add("[MineSystem][PICKAX][REPAIR][SUCCESS][%s][%s][Type:%d][Index:%d][Level:%d][Serial:%I64d] - %d/%d (+%d)",
			lpObj->AccountID, lpObj->Name, lpObj->pInventory[source].m_Type / 512, lpObj->pInventory[source].m_Type % 512, lpObj->pInventory[source].m_Level,
			lpObj->pInventory[source].m_Number, (int)lpObj->pInventory[source].m_Durability, (int)ItemPickax->m_BaseDurability, sRepairValue);

		return TRUE;
	}

	else if (lpObj->pInventory[target].m_Type == ITEMGET(13, 268))
	{
		CItem * DSFRing = &lpObj->pInventory[target];
		float fMaxDur = DSFRing->m_BaseDurability;
		int iAddDur = g_ConfigRead.pet.DarkTransformRingDurRepairValue;

		if (DSFRing->m_Durability >= fMaxDur)
		{
			return false;
		}

		float fNewDur = DSFRing->m_Durability + iAddDur;

		DSFRing->m_Durability = (fNewDur > fMaxDur) ? fMaxDur : fNewDur;

		g_Log.Add("[DSF_REWARD][SUCCESS] [%s][%s] - %d/%d (+%d)", lpObj->AccountID, lpObj->Name, (int)DSFRing->m_Durability, (int)fMaxDur, iAddDur);

		return TRUE;
	}

	return FALSE;
}

BOOL IsTransformCharacterSkin(int pChange)
{
	switch (pChange)
	{
		case 2:
		case 7:
		case 8:
		case 9:
		case 14:
		case 41:
		case 372:
		case 373:
		case 374:
		case 378:
		case 477:
		case 503:
		case 548:
		case 616:
		case 617:
		case 625:
		case 626:
		case 642:
		case 646:
		case 706:
		case 806:	// dump 14069DAF0
		case 807:
			return TRUE;
		default:
			return FALSE;
	}
	return FALSE;
}

// dump 14069DCB0: the skin a player shows, the transformation (m_Change) or, when not transformed, PlayerData +53768
int gObjGetViewSkin(LPOBJ lpObj)
{
	if (lpObj->m_Change >= 0)
	{
		return lpObj->m_Change;
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData != NULL)
	{
		return lpObj->m_PlayerData->m_iViewSkin;
	}

	return -1;
}

// dump 14069DCE0: a player goes in the viewport as a skin (0x45) instead of as a character: it has a skin, it is not in
// Chaos Castle (18..23, 53, everyone shows the same there) and, for the transformation rings that the B7/12 view option
// hides (IsTransformCharacterSkin), only with the option on (PlayerData +53765)
bool gObjIsChangeViewport(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER || gObjGetViewSkin(lpObj) < 0)
	{
		return false;
	}

	if ((lpObj->MapNumber >= MAP_INDEX_CHAOSCASTLE1 && lpObj->MapNumber <= MAP_INDEX_CHAOSCASTLE6) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE7)
	{
		return false;
	}

	if (lpObj->m_Change < 0 || lpObj->m_PlayerData->m_EnableUseChangeSkin == true || IsTransformCharacterSkin(lpObj->m_Change) == FALSE)
	{
		return true;
	}

	return false;
}

int CheckInventoryEmptySpaceCount(LPOBJ lpObj, int iItemHeight, int iItemWidth)
{
	int nCount = 0;

	for (int h = 0; h < MAX_INVENTORY_H; h++)
	{
		for (int w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pInventoryMap + h * 8 + w) == 255)
			{
				BYTE blank = gObjOnlyInventoryRectCheck(lpObj->m_Index, w, h, iItemWidth, iItemHeight);

				if (blank != 255 && blank != 254)
				{
					nCount++;
				}
			}
		}
	}

	return nCount;
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
BOOL SummonGoldColossusMonster(LPOBJ lpObj, int monsterIndex, int nCount, int bIsHelpMon)
{
	if (nCount < 1)
	{
		nCount = 1;
	}

	if ((MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y) & 1) == 1)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 566), lpObj->m_Index, TRUE);
		return FALSE;
	}

	if (BC_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (CC_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (DS_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (DG_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (IMPERIAL_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (KALIMA_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_HATCHERY)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_ICARUS)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_VULCANROOM)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_ARCA_WAR || lpObj->MapNumber == MAP_INDEX_DEBENTER_ARCA_WAR)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_BARRACKS || lpObj->MapNumber == MAP_INDEX_REFUGEE)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_VULCAN)
	{
		return FALSE;
	}

	if (ITL_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	LPMONSTER_ATTRIBUTE lpMonsterAttr = 0;

	if (monsterIndex)
	{
		lpMonsterAttr = gMAttr.GetAttr(monsterIndex);
	}

	if (!lpMonsterAttr)
	{
		return FALSE;
	}

	for (int i = 0; i < nCount; i++)
	{
		int nResult = gObjAddMonster(lpObj->MapNumber);

		if (ObjectMaxRange(nResult) == FALSE)
		{
			return FALSE;
		}

		LPOBJ lpMonster = &gObj[nResult];

		lpMonster->m_Disappear_Monster = GetTickCount64();
		gObjSetMonster(nResult, lpMonsterAttr->m_Index);
		lpMonster->DieRegen = 0;
		lpMonster->m_bGMSummon = 1;
		lpMonster->m_PosNum = -1;
		lpMonster->X = lpObj->X;
		lpMonster->Y = lpObj->Y;
		lpMonster->MapNumber = lpObj->MapNumber;
		lpMonster->TX = lpMonster->X;
		lpMonster->TY = lpMonster->Y;
		lpMonster->m_OldX = lpMonster->X;
		lpMonster->m_OldY = lpMonster->Y;
		lpMonster->StartX = LOBYTE(lpMonster->X);
		lpMonster->StartY = LOBYTE(lpMonster->Y);
		lpMonster->Level = LOWORD(lpMonsterAttr->m_Level);
		lpMonster->m_Attribute = 60;
		lpMonster->MaxRegenTime = 5000;
		lpMonster->Dir = rand() % 8;
		lpMonster->m_SummonCharDBNum = lpObj->DBNumber;

		if (bIsHelpMon == 1)
		{
			lpMonster->m_bIsHelpMon = 1;
		}

		g_Log.Add("[ColossusEvent][SummonMonster][%s][%s] MonsterClass : [%d], MonsterIndex : [%d], Map[%d], X[%d], Y[%d]",
				  lpObj->AccountID, lpObj->Name, monsterIndex, nResult, lpMonster->MapNumber, lpMonster->X, lpMonster->Y);

		return TRUE;
	}
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14042B660/sub_140662A70/sub_140670B20/sub_140683D70: preserve their shared QWORD object clocks; unrelated legacy clock fields keep their existing contract.
BOOL SummonPetEventMonster(LPOBJ lpObj)
{
	if ((MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y) & 1) == 1)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 566), lpObj->m_Index, TRUE);
		return FALSE;
	}

	if (BC_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (CC_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (DS_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (DG_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (IMPERIAL_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (KALIMA_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_HATCHERY)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_ICARUS)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_VULCANROOM)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_ARCA_WAR || lpObj->MapNumber == MAP_INDEX_DEBENTER_ARCA_WAR)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_BARRACKS || lpObj->MapNumber == MAP_INDEX_REFUGEE)
	{
		return FALSE;
	}

	if (lpObj->MapNumber == MAP_INDEX_VULCAN)
	{
		return FALSE;
	}

	if (ITL_MAP_RANGE(lpObj->MapNumber))
	{
		return FALSE;
	}

	int nMonsterRate = GetLargeRand() % 10000;
	int monsterIndex;

	if (nMonsterRate >= g_ConfigRead.data.common.PetEventBookMoonRabbitSpawnRate)
	{
		if (nMonsterRate >= g_ConfigRead.data.common.PetEventBookLuckyBagSpawnRate + g_ConfigRead.data.common.PetEventBookMoonRabbitSpawnRate)
		{
			if (nMonsterRate >= g_ConfigRead.data.common.PetEventBookFireFlameSpawnRate + g_ConfigRead.data.common.PetEventBookLuckyBagSpawnRate + g_ConfigRead.data.common.PetEventBookMoonRabbitSpawnRate)
			{
				if (nMonsterRate >= g_ConfigRead.data.common.PetEventBookGoldGoblinSpawnRate + g_ConfigRead.data.common.PetEventBookFireFlameSpawnRate + g_ConfigRead.data.common.PetEventBookLuckyBagSpawnRate + g_ConfigRead.data.common.PetEventBookMoonRabbitSpawnRate)
				{
					return 0;
				}

				monsterIndex = 677;
			}

			else
			{
				monsterIndex = 676;
			}
		}

		else
		{
			monsterIndex = 675;
		}
	}

	else
	{
		monsterIndex = 674;
	}

	LPMONSTER_ATTRIBUTE lpMonsterAttr = 0;

	if (monsterIndex)
	{
		lpMonsterAttr = gMAttr.GetAttr(monsterIndex);
	}

	if (!lpMonsterAttr)
	{
		return FALSE;
	}

	int nResult = gObjAddMonster(lpObj->MapNumber);

	if (ObjectMaxRange(nResult) == FALSE)
	{
		return FALSE;
	}

	LPOBJ lpMonster = &gObj[nResult];

	lpMonster->m_Disappear_Monster = GetTickCount64();
	gObjSetMonster(nResult, lpMonsterAttr->m_Index);
	lpMonster->DieRegen = 0;
	lpMonster->m_bGMSummon = 1;
	lpMonster->m_PosNum = -1;
	lpMonster->X = lpObj->X;
	lpMonster->Y = lpObj->Y;
	lpMonster->MapNumber = lpObj->MapNumber;
	lpMonster->TX = lpMonster->X;
	lpMonster->TY = lpMonster->Y;
	lpMonster->m_OldX = lpMonster->X;
	lpMonster->m_OldY = lpMonster->Y;
	lpMonster->StartX = LOBYTE(lpMonster->X);
	lpMonster->StartY = LOBYTE(lpMonster->Y);
	lpMonster->Level = LOWORD(lpMonsterAttr->m_Level);
	lpMonster->m_Attribute = 60;
	lpMonster->MaxRegenTime = 5000;
	lpMonster->Dir = rand() % 8;

	g_Log.Add("[PetEvent][SummonMonster][%s][%s] MonsterClass : [%d], MonsterIndex : [%d], Map[%d], X[%d], Y[%d]",
			  lpObj->AccountID, lpObj->Name, monsterIndex, nResult, lpMonster->MapNumber, lpMonster->X, lpMonster->Y);

	return TRUE;
}

bool IsNewYearMonster(int iClass)
{
	for (int i = 0; i < 4; i++)
	{
		if (g_ConfigRead.data.common.NewYearMonsterType[i] == iClass)
		{
			return true;
		}
	}

	return false;
}

BOOL NewYearSummonMonster(LPOBJ lpObj, int monsterIndex)
{
	if ((MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y) & 1) == 1)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,566), lpObj->m_Index, TRUE);
		return FALSE;
	}

	// dump 14069E582..14069E62F: maps where it cannot be used (event maps, Kalima, ...; BC8 52 and the Imperial Guardian
	// maps are not in the list)
	switch (lpObj->MapNumber)
	{
		case 9: case 10: case 32: case 36: case 41: case 42: case 53: case 58: case 63: case 64:
		case 92: case 96: case 97: case 98: case 99: case 132: case 139:
			return FALSE;
	}

	if ((lpObj->MapNumber >= 11 && lpObj->MapNumber <= 29) || (lpObj->MapNumber >= 82 && lpObj->MapNumber <= 90))
	{
		return FALSE;
	}

	LPMONSTER_ATTRIBUTE lpMonsterAttr = 0;

	if (monsterIndex)
	{
		lpMonsterAttr = gMAttr.GetAttr(monsterIndex);
	}

	if (!lpMonsterAttr)
	{
		return FALSE;
	}

	int nResult = gObjAddMonster(lpObj->MapNumber);

	if (nResult < 0)
	{
		return FALSE;
	}

	gObj[nResult].m_Disappear_NewYearMonster = GetTickCount();
	gObjSetMonster(nResult, lpMonsterAttr->m_Index);
	gObj[nResult].DieRegen = 0;
	gObj[nResult].m_bGMSummon = 1;
	gObj[nResult].m_PosNum = -1;
	gObj[nResult].X = lpObj->X;
	gObj[nResult].Y = lpObj->Y;
	gObj[nResult].MapNumber = lpObj->MapNumber;
	gObj[nResult].TX = gObj[nResult].X;
	gObj[nResult].TY = gObj[nResult].Y;
	gObj[nResult].m_OldX = gObj[nResult].X;
	gObj[nResult].m_OldY = gObj[nResult].Y;
	gObj[nResult].StartX = LOBYTE(gObj[nResult].X);
	gObj[nResult].StartY = LOBYTE(gObj[nResult].Y);
	gObj[nResult].Level = LOWORD(lpMonsterAttr->m_Level);
	gObj[nResult].m_Attribute = 60;
	gObj[nResult].MaxRegenTime = 5000;
	gObj[nResult].Dir = rand() % 8;

	return TRUE;
}

int gObjGetOffTradeUsercount()
{
	int counter = 0;
	for(int i=g_ConfigRead.server.GetObjectStartUserIndex();i<g_ConfigRead.server.GetObjectMax();i++)
	{
		if(gObj[i].Connected == PLAYER_PLAYING && gObj[i].Type == OBJ_USER)
		{
			if(gObj[i].m_bOff && !gObj[i].m_bOffLevel)
				counter++;
		}
	}
	return counter;
}

void gObjDisconnectOffTraders()
{
	for ( int n= g_ConfigRead.server.GetObjectStartUserIndex(); n< g_ConfigRead.server.GetObjectMax(); n++)
	{
		if ( gObj[n].Connected > PLAYER_EMPTY )
		{
			if ( gObj[n].Type == OBJ_USER && gObj[n].m_bOff && !gObj[n].m_bOffLevel)
			{
					GJSetCharacterInfo(&gObj[n], n, FALSE);
					gObj[n].m_bOff = false;
					gObjDel(n);
					IOCP.CloseClient(n);
			}
		}
	}
}

void gObjDisconnectOffLevelers()
{
	for ( int n= g_ConfigRead.server.GetObjectStartUserIndex(); n< g_ConfigRead.server.GetObjectMax(); n++)
	{
		if ( gObj[n].Connected > PLAYER_EMPTY )
		{
			if ( gObj[n].Type == OBJ_USER && gObj[n].m_bOff && gObj[n].m_bOffLevel)
			{
					GJSetCharacterInfo(&gObj[n], n, FALSE);
					gObj[n].m_bOff = false;
					gObjDel(n);
					IOCP.CloseClient(n);
			}
		}
	}
}
void CNameConvert::InitData()
{
	for (int i = 0; i < 5; i++)
	{
		this->m_perCharacterInfo[i].Clear();
	}
}

void CNameConvert::InputData(int cnt, const char *name, const char *realNameOfUbf, WORD serverCode, int Length)
{
	if ( cnt > -1 && cnt < 5 )
	{
		memcpy(this->m_perCharacterInfo[cnt].szCharacterName, name, Length);
		this->m_perCharacterInfo[cnt].szCharacterName[Length] = 0;
		memcpy(this->m_perCharacterInfo[cnt].szCharacterNameOfUBF, realNameOfUbf, Length);
		this->m_perCharacterInfo[cnt].szCharacterNameOfUBF[Length] = 0;
		this->m_perCharacterInfo[cnt].nServerCodeOfHomeWorld = serverCode;
	}
}

char * CNameConvert::ConvertNameToRealName(const char *name)
{
	for (int i = 0; i < 5; i++)
	{
		if (!strcmp(this->m_perCharacterInfo[i].szCharacterName, name))
		{
			return this->m_perCharacterInfo[i].szCharacterNameOfUBF;
		}
	}

	return this->m_perCharacterInfo[0].szCharacterNameOfUBF;
}

char * CNameConvert::ConvertRealNameToName(const char *realName)
{
	for (int i = 0; i < 5; i++)
	{
		if (!strcmp(this->m_perCharacterInfo[i].szCharacterNameOfUBF, realName))
		{
			return this->m_perCharacterInfo[i].szCharacterName;
		}
	}

	return this->m_perCharacterInfo[0].szCharacterName;
}

WORD CNameConvert::FindServerCodeAtCharacterName(const char *name)
{
	for (int i = 0; i < 5; i++)
	{
		if (!strcmp(this->m_perCharacterInfo[i].szCharacterName, name))
		{
			return this->m_perCharacterInfo[i].nServerCodeOfHomeWorld;
		}
	}

	return 0;
}

// S22 IGC.GameServer_R_dump.exe sub_14069EB50; correction: the owner has five rows, not three.
char* CNameConvert::ConvertSlotIndexToName(int slotindex)
{
	if (slotindex < 0 || slotindex >= _countof(this->m_perCharacterInfo))
	{
		return NULL;
	}

	return this->m_perCharacterInfo[slotindex].szCharacterName;
}

// S22 IGC.GameServer_R_dump.exe sub_14069EBB0; correction: unused conversion rows are not characters.
int CNameConvert::IsDuplicationOfName()
{
	for (int i = 0; i < _countof(this->m_perCharacterInfo); i++)
	{
		if (this->m_perCharacterInfo[i].szCharacterName[0] == 0)
		{
			continue;
		}

		for (int j = i + 1; j < _countof(this->m_perCharacterInfo); j++)
		{
			if (this->m_perCharacterInfo[j].szCharacterName[0] != 0 && strcmp(this->m_perCharacterInfo[i].szCharacterNameOfUBF, this->m_perCharacterInfo[j].szCharacterNameOfUBF) == 0)
			{
				return TRUE;
			}
		}
	}

	return FALSE;
}

// S22 IGC.GameServer_R_dump.exe sub_14069ECE0; signed64 damage is tested and converted at the original point.
void gObjInvenPetDamage(LPOBJ lpObj, INT64 damage)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	BOOL send_dur = FALSE;

	if (lpObj->m_btInvenPetPos == 0)
	{
		return;
	}

	if (lpObj->m_wInvenPet == (WORD)-1)
	{
		return;
	}

	if (lpObj->pInventory[lpObj->m_btInvenPetPos].IsItem() == FALSE)
	{
		return;
	}

	if (lpObj->pInventory[lpObj->m_btInvenPetPos].IsPeriodItem() == TRUE || damage <= 0)
	{
		return;
	}

	float fN = 10.0f;
	CItem* lpPet = &lpObj->pInventory[lpObj->m_btInvenPetPos];
	float fDamage = damage;

	if (lpPet->m_Type == ITEMGET(13, 2) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_UNIRIA] == false)
	{
		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = (fDamage) / 10.0f;
		fDamage /= 10.0f;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	else if (lpPet->m_Type == ITEMGET(13, 3) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_DINORANT] == false)
	{
		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = (fDamage) / 10.0f;
		fDamage /= 10.0f;
		lpPet->m_Durability -= fDamage;
		send_dur = 1;
	}

	else if (lpPet->m_Type == ITEMGET(13, 4) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_DLHORSE] == false)
	{
		if (lpPet->m_Durability < 1.0f)
		{
			return;
		}

		fDamage = (damage * 2) / 10.0f;
		fDamage /= 10.0f;
		fDamage += 1.0f;
		lpPet->m_DurabilitySmall += (int)fDamage;
		int DurabilityVal = 1500 + lpObj->m_PlayerData->m_MPSkillOpt.iMpsPetDurDownSpeed;

		if (lpPet->m_DurabilitySmall > DurabilityVal)
		{
			lpPet->m_Durability -= 1.0f;
			lpPet->m_DurabilitySmall = 0;
			send_dur = 1;

			if (lpPet->m_Durability < 1.0f)
			{
				lpPet->m_Durability = 0;

				UINT64 iPetExperience = lpPet->m_PetItem_Exp;

				if (lpPet->DecPetItemExp(10) != FALSE)
				{
					g_Log.Add("[%s][%s][PetItemExpDown] [%s] Level:[%d]Exp:[%I64d]DecExp[%I64d]",
							  lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpObj->m_btInvenPetPos].GetName(),
							  lpObj->pInventory[lpObj->m_btInvenPetPos].m_PetItem_Level, lpObj->pInventory[lpObj->m_btInvenPetPos].m_PetItem_Exp,
							  iPetExperience - lpPet->m_PetItem_Exp);
					CDarkSpirit::SendLevelmsg(lpObj->m_Index, lpObj->m_btInvenPetPos, 1, (BYTE)-1);
				}

				g_Log.Add("[%s][%s] Dark Lord Pet is Broken because durability is exhausted [%I64d]",
						  lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpObj->m_btInvenPetPos].m_Number);
			}

			GSProtocol.GCItemDurSend(lpObj->m_Index, lpObj->m_btInvenPetPos, lpPet->m_Durability, 0);
		}

		return;
	}

	else if (lpPet->m_Type == ITEMGET(13, 37) && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_FENRIR] == false)
	{
		if (lpPet->m_Durability < 1.0f)
		{
			return;
		}

		// S22 (dump 14069EFF4): the limit is the [Pet] <Colour>FenrirDurabilityRate of the fenrir type, no class based limit
		int iMaxDurSmall = lpPet->GetFenrirDurabilityRate();
		int iMultipleDmg = 2;

		if (iMaxDurSmall < 0)
		{
			iMaxDurSmall = 0;
		}

		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = fDamage * iMultipleDmg / 10.0f;
		fDamage /= 10.0f;
		fDamage += 1.0f;

		lpPet->m_DurabilitySmall += (int)fDamage;

		if (lpPet->m_DurabilitySmall > iMaxDurSmall)
		{
			lpPet->m_Durability -= 1.0f;
			lpPet->m_DurabilitySmall = 0;

			if (lpPet->m_Durability < 1.0f)
			{
				lpPet->m_Durability = 0;
			}

			send_dur = 1;
		}
	}

	// S22 guardian mount (ItemKindB 79), dump 14069F05B: [Pet] DurDownDisable_Guardian / GuardianDurabilityRate
	else if (GetItemKindB(lpPet->m_Type) == ITEM_KIND_B_RIDE_PET && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_GUARDIAN] == false)
	{
		if (lpPet->m_Durability < 1.0f)
		{
			return;
		}

		if (lpObj->Class == CLASS_RAGEFIGHTER)
		{
			if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk > 0.0)
			{
				fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk;
			}
		}

		else if (lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 > 0.0)
		{
			fDamage = damage / lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;
		}

		fDamage = fDamage * 2 / 10.0f;
		fDamage /= 10.0f;
		fDamage += 1.0f;

		lpPet->m_DurabilitySmall += (int)fDamage;

		if (lpPet->m_DurabilitySmall > g_ConfigRead.pet.GuardianDurabilityRate)
		{
			lpPet->m_Durability -= 1.0f;
			lpPet->m_DurabilitySmall = 0;

			if (lpPet->m_Durability < 1.0f)
			{
				lpPet->m_Durability = 0;
			}

			send_dur = 1;
		}
	}

	if (lpPet->m_Durability < 0.0f)
	{
		lpPet->m_Durability = 0.0f; // fixed durability error (previously gs was sending negative values)
	}

	if (send_dur == TRUE)
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, lpObj->m_btInvenPetPos, lpPet->m_Durability, 0);

		if (lpPet->m_Durability < 1.0)
		{
			int itemnum = lpPet->m_Type;
			int iInvenPetPos = lpObj->m_btInvenPetPos;

			g_Log.Add("[%s][%s] %s+%d Item is broken because durability is exhausted", lpObj->AccountID, lpObj->Name,
					  lpObj->pInventory[iInvenPetPos].GetName(), lpObj->pInventory[iInvenPetPos].m_Level);

			g_Log.Add("[CRenewal][InvenPet][ZeroDur][%s][%s] PetIndex:[%d], Pos:[%d] InvenPet Durability is Zero. => Remove Inven Pet",
					  lpObj->AccountID, lpObj->Name, lpPet->m_Type, iInvenPetPos);

			_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM pMsg;
			pMsg.btItemPos = iInvenPetPos;
			pMsg.btValue = (BYTE)-1;

			GSProtocol.CGInventoryEquipment(&pMsg, lpObj->m_Index);
			gObjInventoryDeleteItem(lpObj->m_Index, iInvenPetPos);
			GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, iInvenPetPos, 0);

			if (lpObj->MapNumber == MAP_INDEX_ICARUS && itemnum == ITEMGET(13, 3) || lpObj->MapNumber == MAP_INDEX_ICARUS && itemnum == ITEMGET(13, 37))
			{
				int pos = -1;

				for (int i = MAX_PLAYER_EQUIPMENT; i < MAIN_INVENTORY_SIZE; i++)
				{
					if (lpObj->pInventory[i].IsItem() == TRUE)
					{
						if (lpObj->pInventory[i].m_Type == ITEMGET(13, 3) || lpObj->pInventory[i].m_Type == ITEMGET(13, 37))
						{
							if (lpObj->pInventory[i].m_Durability > 0.0)
							{
								pos = i;
								break;
							}
						}
					}
				}

				if (pos == -1)
				{
					if (lpObj->pInventory[7].IsItem() == FALSE)
					{
						gObjMoveGate(lpObj->m_Index, 22);
					}
				}

				else
				{
					_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM pMsg;
					pMsg.btItemPos = iInvenPetPos;
					pMsg.btValue = (BYTE)-2;

					GSProtocol.CGInventoryEquipment(&pMsg, lpObj->m_Index);
					GSProtocol.GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 82), lpObj->m_Index, 1);
				}
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14069F3A0 (called by gObjAttack 140561A80 after gObjInvenPetDamage when m_btGuardianPetPos is set
// and m_wInvenPet is not -1): durability of the guardian mount (ItemKindB 79) equipped at m_btGuardianPetPos, [Pet]
// DurDownDisable_Guardian / GuardianDurabilityRate. At 0 durability the guardian is only unequipped (CGInventoryEquipment 0xFF), it
// stays in the inventory
// S22 IGC.GameServer_R_dump.exe sub_14069F3A0; signed64 damage is tested and converted at the original point.
void gObjGuardianPetDamage(LPOBJ lpObj, INT64 damage)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (lpObj->m_btGuardianPetPos == 0 || lpObj->m_wInvenPet == (WORD)-1)
	{
		return;
	}

	CItem* lpGuardian = &lpObj->pInventory[lpObj->m_btGuardianPetPos];

	if (lpGuardian->IsItem() == FALSE || lpGuardian->IsPeriodItem() == TRUE || damage <= 0)
	{
		return;
	}

	BOOL bSendDur = FALSE;
	float fDamage = damage;

	if (GetItemKindB(lpGuardian->m_Type) == ITEM_KIND_B_RIDE_PET && g_ConfigRead.pet.DamageDisableForPet[DAMAGE_OFF_GUARDIAN] == false)
	{
		if (lpGuardian->m_Durability < 1.0f) // dump 14069F45D
		{
			return;
		}

		// dump 14069F471: one PlayerData field (+0xAA50), written by the master skills 312 and 590 (14050E710); the port keeps them in
		// iMpsDownDur3 / iMpsDownDur3_Monk
		float fDownDur = (lpObj->Class == CLASS_RAGEFIGHTER) ? lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk : lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3;

		if (fDownDur > 0.0f)
		{
			fDamage /= fDownDur;
		}

		fDamage = (fDamage + fDamage) / 10.0f;
		fDamage /= 10.0f;
		fDamage += 1.0f;

		lpGuardian->m_DurabilitySmall += (int)fDamage;

		if (lpGuardian->m_DurabilitySmall > g_ConfigRead.pet.GuardianDurabilityRate)
		{
			lpGuardian->m_Durability -= 1.0f;
			lpGuardian->m_DurabilitySmall = 0;

			if (lpGuardian->m_Durability < 1.0f)
			{
				lpGuardian->m_Durability = 0;
			}

			bSendDur = TRUE;
		}
	}

	if (lpGuardian->m_Durability < 0.0f)
	{
		lpGuardian->m_Durability = 0.0f;
	}

	if (bSendDur == TRUE)
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, lpObj->m_btGuardianPetPos, lpGuardian->m_Durability, 0); // dump 14069F500

		if (lpGuardian->m_Durability < 1.0f)
		{
			int iGuardianPos = lpObj->m_btGuardianPetPos;

			g_Log.Add("[%s][%s] %s+%d Item is broken because durability is exhausted", lpObj->AccountID, lpObj->Name,
					  lpObj->pInventory[iGuardianPos].GetName(), lpObj->pInventory[iGuardianPos].m_Level);

			g_Log.Add("[GuardianPet][InvenPet][ZeroDur][%s][%s] PetIndex:[%d], Pos:[%d] InvenPet Durability is Zero. => Remove Inven Pet",
					  lpObj->AccountID, lpObj->Name, lpGuardian->m_Type, iGuardianPos);

			_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM pMsg;
			pMsg.btItemPos = iGuardianPos;
			pMsg.btValue = (BYTE)-1;

			GSProtocol.CGInventoryEquipment(&pMsg, lpObj->m_Index); // dump 14069F5CC
		}
	}
}

// dump byte_1413602C2 (g_ConfigRead+0x3342): written by CConfigread::ReadConfig 14037C2B6 with the [Settings] ReplaceWearItem bool
// (default 0) of an ini object whose path is built in the VM-protected part of ReadConfig; read by gObjInventoryMoveItem 14067A2F9 /
// 14067B27A. Not read bythe port's configread yet: off, as the dump without the key
bool g_bReplaceWearItem = false;

// S22 IGC.GameServer_R_dump.exe sub_1406A7A70: the inventory item at btSource and the item worn at its ItemSlot have the same ItemSlot.
// In a map server move it logs and answers true, as the dump
bool gObjCanReplaceWearItem(LPOBJ lpObj, BYTE btSource)
{
	if (lpObj->m_bMapSvrMoveQuit == true || lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32)
	{
		g_Log.AddC(TColor::Red, "[gObjReplaceWearItem] Can't move item in inventory - MapServerMove");
		return true;
	}

	if (lpObj->pInventory[btSource].IsItem() == FALSE)
	{
		return false;
	}

	LPITEM_ATTRIBUTE lpSourceAttr = GetItemAttr(lpObj->pInventory[btSource].m_Type);

	if (lpSourceAttr == NULL)
	{
		return false;
	}

	// original defect: the dump reads pInventory[(BYTE)ItemSlot], past the inventory for an item without slot (-1)
	if (lpSourceAttr->ItemSlot < 0 || lpSourceAttr->ItemSlot >= INVENTORY_SIZE)
	{
		return false;
	}

	if (lpObj->pInventory[lpSourceAttr->ItemSlot].IsItem() == FALSE)
	{
		return false;
	}

	LPITEM_ATTRIBUTE lpWearAttr = GetItemAttr(lpObj->pInventory[lpSourceAttr->ItemSlot].m_Type);

	return lpWearAttr != NULL && lpWearAttr->ItemSlot == lpSourceAttr->ItemSlot;
}

// S22 IGC.GameServer_R_dump.exe sub_1406A7B30 (gObjInventoryMoveItem 14067B2A1, [Settings] ReplaceWearItem): the inventory item at
// btSource goes to its ItemSlot and the item worn there to the first free place of the inventory; without room the inventory is
// restored and the move fails
bool gObjReplaceWearItem(LPOBJ lpObj, BYTE btSource)
{
	if (lpObj->m_bMapSvrMoveQuit == true || lpObj->m_bMapSvrMoveReq == true || lpObj->m_State == 32)
	{
		g_Log.AddC(TColor::Red, "[gObjReplaceWearItem] Can't move item in inventory - MapServerMove");
		return true;
	}

	if (lpObj->pInventory[btSource].IsItem() == FALSE)
	{
		return false;
	}

	LPITEM_ATTRIBUTE lpSourceAttr = GetItemAttr(lpObj->pInventory[btSource].m_Type);

	if (lpSourceAttr == NULL)
	{
		return false;
	}

	// original defect: the dump reads pInventory[(BYTE)ItemSlot], past the inventory for an item without slot (-1)
	if (lpSourceAttr->ItemSlot < 0 || lpSourceAttr->ItemSlot >= INVENTORY_SIZE)
	{
		return false;
	}

	BYTE btWearPos = lpSourceAttr->ItemSlot;

	if (lpObj->pInventory[btWearPos].IsItem() == FALSE)
	{
		return false;
	}

	LPITEM_ATTRIBUTE lpWearAttr = GetItemAttr(lpObj->pInventory[btWearPos].m_Type);

	if (lpWearAttr == NULL || lpWearAttr->ItemSlot != lpSourceAttr->ItemSlot)
	{
		return false;
	}

	std::vector<CItem> vtBackup(lpObj->pInventory, lpObj->pInventory + INVENTORY_SIZE);	// dump: the 239 items on the stack
	CItem WearItem = lpObj->pInventory[btWearPos];
	CItem SourceItem = lpObj->pInventory[btSource];

	gObjInventoryDeleteItem(lpObj->m_Index, btWearPos);
	gObjInventoryInsertItemPos(lpObj->m_Index, SourceItem, btWearPos, FALSE);
	gObjInventoryDeleteItem(lpObj->m_Index, btSource);

	BYTE btPos = gObjInventoryInsertItem(lpObj->m_Index, WearItem);

	if (btPos != 0xFF)
	{
		GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, btWearPos, 1);
		GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, btSource, 1);
		GSProtocol.GCInventoryItemOneSend(lpObj->m_Index, btPos);
		return true;
	}

	for (int i = 0; i < INVENTORY_SIZE; i++)
	{
		lpObj->pInventory[i] = vtBackup[i];
	}

	// original defect: the dump restores the items but not the inventory map, the cells of btSource stay free and a later insert
	// overwrites that item
	gObjInventoryItemSet(lpObj->m_Index, btSource, 1);
	return false;
}

// dump 14066A95E / 1406A53A0:one random entry of <PKCustomItemDrop><Slot> (its Rate %), dropped with CGItemDropRequest; RecycleItemRate %
// marks it with CItem::m_btDropFlag first (the map item then can not be picked up). Slot ids 0..11 / 237 / 238 are the slot itself,
// 13..20 the pet, dark spirit, sculpture, charm, artifact, exp charm, guardian and dark horse slots; any other id reads slot 0 as the dump
BOOL gObjPKCustomItemDrop(LPOBJ lpObj)
{
	std::vector<PK_CUSTOM_DROP_SLOT> vtSlot;

	for (std::vector<PK_CUSTOM_DROP_SLOT>::iterator It = g_ConfigRead.pk.m_vtPKCustomDropSlot.begin(); It != g_ConfigRead.pk.m_vtPKCustomDropSlot.end(); It++)
	{
		if (It->sId == -1)
		{
			continue;
		}

		int iPos = 0;

		if (It->sId < INVETORY_WEAR_SIZE || It->sId == 237 || It->sId == 238)
		{
			iPos = It->sId;
		}
		else
		{
			switch (It->sId)
			{
				case 13: iPos = lpObj->m_btDarkSpiritPos; break;
				case 14: iPos = lpObj->m_btInvenPetPos; break;
				case 15: iPos = lpObj->m_PlayerData->m_btSculptPos; break;
				case 16: iPos = lpObj->m_PlayerData->m_btCharmPos; break;
				case 17: iPos = lpObj->m_PlayerData->m_btArtifactPos; break;
				case 18: iPos = lpObj->m_PlayerData->m_btExpUpCharmPos; break;
				case 19: iPos = lpObj->m_btGuardianPetPos; break;
				case 20: iPos = lpObj->m_btDarkHorsePos; break;
				default: iPos = -2; break;	// the dump reads slot 0
			}

			if (iPos == 0 || iPos == 0xFF)
			{
				continue;
			}

			if (iPos == -2)
			{
				iPos = 0;
			}
		}

		if (iPos < 0 || iPos >= INVENTORY_SIZE || lpObj->pInventory[iPos].IsItem() == FALSE)
		{
			continue;
		}

		PK_CUSTOM_DROP_SLOT Slot;
		Slot.sId = iPos;
		Slot.sRate = It->sRate;
		vtSlot.push_back(Slot);
	}

	if (vtSlot.empty() == true)
	{
		return FALSE;
	}

	PK_CUSTOM_DROP_SLOT & Slot = vtSlot[rand() % vtSlot.size()];

	if (Slot.sRate > 0 && rand() % 100 >= Slot.sRate)
	{
		return FALSE;
	}

	if (lpObj->pInventory[Slot.sId].IsItem() == FALSE)
	{
		return FALSE;
	}

	if (rand() % 100 < g_ConfigRead.pk.sPKCustomRecycleItemRate)
	{
		lpObj->pInventory[Slot.sId].m_btDropFlag = 1;
	}

	PMSG_ITEMTHROW pMsg;
	pMsg.Ipos = (BYTE)Slot.sId;
	pMsg.px = (BYTE)lpObj->X;
	pMsg.py = (BYTE)lpObj->Y;

	if (GSProtocol.CGItemDropRequest(&pMsg, lpObj->m_Index, 1) == FALSE)
	{
		return FALSE;
	}

	g_Log.Add("[%s][%s] User Die Item Drop (PKCustomItemDrop), Pos:%d", lpObj->AccountID, lpObj->Name, Slot.sId);
	return TRUE;
}

// S22 IGC.GameServer_R_dump.exe sub_1406906D0: Lock Magic Bell / Condor Magical Drops / Garuda Magical Bell (12,446..448) on
// [Bound] Magic Lock / Condor / Guarda (12,407 / 409 / 411) add the bell durability times EventItemDrop.ini [MagicSolution]
// *WingSolutionAddValue; at 255 the item is replaced by its Magic Complete version (12,408 / 410 / 412, ItemCreateEx 235)
BOOL gObjUseMagicSolution(LPOBJ lpObj, int iTargetPos, int iSourcePos)
{
	if (iTargetPos < 0 || iTargetPos >= MAIN_INVENTORY_SIZE || iSourcePos < 0 || iSourcePos >= MAIN_INVENTORY_SIZE)
	{
		return FALSE;
	}

	CItem * lpTarget = &lpObj->pInventory[iTargetPos];
	CItem * lpSource = &lpObj->pInventory[iSourcePos];

	if (lpTarget->IsItem() == FALSE || lpSource->IsItem() == FALSE)
	{
		return FALSE;
	}

	int iTarget = -1;

	switch (lpTarget->m_Type)
	{
		case ITEMGET(12,407): iTarget = 0; break;
		case ITEMGET(12,409): iTarget = 1; break;
		case ITEMGET(12,411): iTarget = 2; break;
	}

	int iSource = lpSource->m_Type - ITEMGET(12,446);

	if (iTarget == -1 || iSource != iTarget)
	{
		return FALSE;
	}

	int iAdd = g_ItemDropControl.GetWingSolutionAddValue(iSource) * (int)lpSource->m_Durability;

	if (iAdd <= 0)
	{
		return FALSE;
	}

	lpTarget->m_Durability += iAdd;

	if (lpTarget->m_Durability < 255.0f)
	{
		GSProtocol.GCItemDurSend(lpObj->m_Index, iTargetPos, (BYTE)lpTarget->m_Durability, 1);
		return TRUE;
	}

	int iCompleteType = lpTarget->m_Type + 1;

	gObjInventoryDeleteItem(lpObj->m_Index, iTargetPos);
	GSProtocol.GCInventoryItemDeleteSend(lpObj->m_Index, iTargetPos, 0);
	ItemSerialCreateSend(lpObj->m_Index, 235, 0, 0, iCompleteType, 0, 0, 0, 0, 0, lpObj->m_Index, 0, 0, 0, NULL, 0);
	return TRUE;
}

BOOL gObjUseInvenPetCheck(LPOBJ lpObj, CItem *lpItem, int flag)
{
	if (flag == 1)
	{
		if (!gObjInventorySearchSerialNumber(lpObj, lpItem->m_Number))
		{
			return FALSE;
		}

		if (!gObjWarehouseSearchSerialNumber(lpObj, lpItem->m_Number))
		{
			return FALSE;
		}

		if (lpItem->m_Durability <= 0.0)
		{
			return FALSE;
		}

		if (lpObj->m_Rest != 0)
		{
			return FALSE;
		}

		if (CC_MAP_RANGE(lpObj->MapNumber) == TRUE)
		{
			return FALSE;
		}

		if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
		{
			return FALSE;
		}

		int useClass = lpItem->IsClass(lpObj->Class, lpObj->m_PlayerData->DbClass);

		if (useClass == FALSE)
		{
			return FALSE;
		}

		// dump 14069F6C5: the stats with their passive bonus (GetAddStat type 1); vitality and energy only below 12,0
		if (g_CharacterStatInfo.GetAddStat(lpObj, 0, 1) < lpItem->m_RequireStrength - lpItem->m_HJOpStrength)
		{
			return FALSE;
		}

		if (g_CharacterStatInfo.GetAddStat(lpObj, 1, 1) < lpItem->m_RequireDexterity - lpItem->m_HJOpDexterity)
		{
			return FALSE;
		}

		if (lpItem->m_Type >= ITEMGET(0,0) && lpItem->m_Type < ITEMGET(12,0))
		{
			if (g_CharacterStatInfo.GetAddStat(lpObj, 2, 1) < lpItem->m_RequireVitality)
			{
				return FALSE;
			}

			if (g_CharacterStatInfo.GetAddStat(lpObj, 3, 1) < lpItem->m_RequireEnergy)
			{
				return FALSE;
			}
		}

		if (g_CharacterStatInfo.GetAddStat(lpObj, 4, 1) < lpItem->m_RequireLeaderShip)
		{
			return FALSE;
		}

		// dump 14069F77F: Level plus the master level unless CalcCharacter.ini NotAddMasterLevelToLevel
		if (lpObj->Level + (g_ConfigRead.calc.NotAddMasterLevelToLevel == true ? 0 : lpObj->m_PlayerData->MasterLevel) < lpItem->m_RequireLevel)
		{
			return FALSE;
		}

		if (lpItem->m_Type >= ITEMGET(13,0) && lpItem->m_Type < ITEMGET(13,15))
		{
			if (lpItem->m_Type == ITEMGET(13,2))
			{
				if (lpObj->MapNumber == MAP_INDEX_ICARUS || lpObj->MapNumber == MAP_INDEX_ATHLANSE)
				{
					return FALSE;
				}
			}
				
			else if (lpItem->m_Type == ITEMGET(13,3))
			{
				if (lpObj->MapNumber == MAP_INDEX_ICARUS)
				{
					return FALSE;
				}
			}
		}

		return TRUE;
	}

	else
	{
		if (lpObj->MapNumber == MAP_INDEX_ICARUS)
		{
			if ((lpItem->m_Type == ITEMGET(13,3) || lpItem->m_Type == ITEMGET(13,37)) && lpItem->m_Durability == 0.0)
			{
				return TRUE;
			}

			if (lpItem->m_Type == ITEMGET(13,3))
			{
				if (lpObj->pInventory[7].IsItem() == FALSE)
				{
					return FALSE;
				}
			}

			else if (lpItem->m_Type == ITEMGET(13,37))
			{
				if (lpObj->pInventory[7].IsItem() == FALSE)
				{
					return FALSE;
				}
			}

			else if (lpItem->m_Type == ITEMGET(13,4))
			{
				if (lpObj->pInventory[7].IsItem() == FALSE)
				{
					return FALSE;
				}
			}
		}

		return TRUE;
	}
}

BOOL IsInvenPet(WORD sIndex)
{
	return sIndex >= ITEMGET(13,2) && (sIndex <= ITEMGET(13,4) || sIndex == ITEMGET(13,37));
}

int gObjCalDistanceTX(LPOBJ lpObj1, LPOBJ lpObj2)
{
	if ( lpObj1 == NULL || lpObj2 == NULL )
	{
		return 0;
	}

	if ( lpObj1->TX == lpObj2->TX && lpObj1->TY == lpObj2->TY )
	{
		return 0;
	}

	float tx = lpObj1->TX - lpObj2->TX;
	float ty = lpObj1->TY - lpObj2->TY;

	return sqrt( (tx*tx)+(ty*ty) );
}

// S22 IGC.GameServer_R_dump.exe sub_140675A30: deletes from the inventory every item with the given serial
void gObjInventoryDeleteItemBySerial(int aIndex, UINT64 i64Serial)
{
	LPOBJ lpObj = &gObj[aIndex];

	for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
	{
		if (lpObj->pInventory[iPos].GetNumber() == i64Serial)
		{
			gObjInventoryDeleteItem(aIndex, iPos);
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14069FFB0 (called by gObjTradeCancel 14067F704 and gObjTradeOkButton 140681426):
// the inventories of both traders are checked together; every serial found twice is deleted from both and both are disconnected.
// Local corrections of two defects of the original: the duplicate log reads LVL / ItemName from the inventory item (the dump reads
// pWarehouse[iPos], +0xB98), and the last DISCONNECT line of g_Log names the target (the dump writes the first trader twice).
void Check_SameSerialItemTrade(int aIndex, int aTargetIndex)
{
	if (!ObjectMaxRange(aIndex) || gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	if (!ObjectMaxRange(aTargetIndex) || gObj[aTargetIndex].Type != OBJ_USER)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTarget = &gObj[aTargetIndex];

	std::set<UINT64> UserAllItemList;
	DWORD dwSameSerialItemCount = 0;
	DWORD dwInvenDeleteCnt = 0;

	for (int iUser = 0; iUser < 2; iUser++)
	{
		LPOBJ lpOwner = (iUser == 0) ? lpObj : lpTarget;

		for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
		{
			if (lpOwner->pInventory[iPos].IsItem() == FALSE)
			{
				continue;
			}

			UINT64 i64Serial = lpOwner->pInventory[iPos].GetNumber();

			if (i64Serial == 0)
			{
				continue;
			}

			if (UserAllItemList.insert(i64Serial).second == true)
			{
				continue;
			}

			SerialCheck->Output("[SERIAL CHECK] ~~~~~~ DUPLICATED ITEM FOUND [TRADE] - ITEM WILL BE DELETED ~~~~~~ ACC:[%s],Name:[%s],SERIAL:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
				lpOwner->AccountID, lpOwner->Name, i64Serial, iPos, lpOwner->pInventory[iPos].m_Level, lpOwner->pInventory[iPos].GetName());

			gObjInventoryDeleteItem(lpOwner->m_Index, iPos);
			dwInvenDeleteCnt++;
			dwSameSerialItemCount++;

			gObjInventoryDeleteItemBySerial(aIndex, i64Serial);
			gObjInventoryDeleteItemBySerial(aTargetIndex, i64Serial);
		}
	}

	if (dwSameSerialItemCount == 0)
	{
		return;
	}

	lpObj->m_PlayerData->bHasSameSerialItem = true;

	SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ FAILED ~~~~~~ ACC : [%s], CharName :[%s], AllCnt:[%d], InvenCnt:[%d],  , IP :[%s]",
		lpObj->AccountID, lpObj->Name, dwSameSerialItemCount, dwInvenDeleteCnt, lpObj->m_PlayerData->Ip_addr);
	SerialCheck->Output("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
	g_Log.Add("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

	SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ FAILED ~~~~~~ ACC : [%s], CharName :[%s], AllCnt:[%d], InvenCnt:[%d],  , IP :[%s]",
		lpTarget->AccountID, lpTarget->Name, dwSameSerialItemCount, dwInvenDeleteCnt, lpTarget->m_PlayerData->Ip_addr);
	SerialCheck->Output("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT", lpTarget->AccountID, lpTarget->Name, lpTarget->m_PlayerData->Ip_addr);
	g_Log.Add("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT", lpTarget->AccountID, lpTarget->Name, lpTarget->m_PlayerData->Ip_addr);

	GSProtocol.GCSendDisableReconnect(aIndex);
	GSProtocol.GCSendDisableReconnect(aTargetIndex);
}

void Check_SameSerialItem(int aIndex, BYTE bCase, bool & bCheckFail)
{
	if (!ObjectMaxRange(aIndex))
	{
		return;
	}
	
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	DWORD dwSameSerialItemCount = 0;
	UINT64 i64Serial = 0LL;

	std::set<UINT64> UserAllItemList;

	if (bCase == 1)
	{
		lpObj->m_PlayerData->dwOpenWareCnt++;
	}

	else if (bCase == 2)
	{
		lpObj->m_PlayerData->dwCloseWareCnt++;
	}

	DWORD dwInvenDeleteCnt = 0;
	DWORD dwWareDeleteCnt = 0;
	bool bNeedFullItemLog = false;

	if (lpObj->m_PlayerData->dwOpenWareCnt == 1 || lpObj->m_PlayerData->dwCloseWareCnt == 1)
	{
		bNeedFullItemLog = true;

		SerialCheck->Output("[SERIAL CHECK] Performing Serial Checking due to Open/Close WareHouse - ACC:[%s], NAME:[%s],Open:[%d], Close:[%d], case:[%d]",
			lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->dwOpenWareCnt, lpObj->m_PlayerData->dwCloseWareCnt, bCase);
	}

	if (bNeedFullItemLog == true)
	{
		DWORD dwAllWareCount = 0;
		DWORD dwNoneZeroItemCount = 0;

		for (int iPos = 0; iPos < WAREHOUSE_SIZE; iPos++)
		{
			if (lpObj->pWarehouse[iPos].IsItem() == false)
			{
				continue;
			}

			dwAllWareCount++;

			if (lpObj->pWarehouse[iPos].GetNumber())
			{
				SerialCheck->Output("[SERIAL CHECK] Warehouse Item Acc:[%s],Name:[%s],SR:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
					lpObj->AccountID, lpObj->Name, lpObj->pWarehouse[iPos].GetNumber(), iPos, lpObj->pWarehouse[iPos].m_Level, lpObj->pWarehouse[iPos].GetName());

				dwNoneZeroItemCount++;
			}
		}

		SerialCheck->Output("[SERIAL CHECK] Warehouse Item List Complete Acc:[%s],Name:[%s], CNT:[%d] NON-ZERO-CNT:[%d]",
			lpObj->AccountID, lpObj->Name, dwAllWareCount, dwNoneZeroItemCount);

		DWORD dwInvenCnt = 0;
		DWORD dwInvenNonZero = 0;

		for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
		{
			if (lpObj->pInventory[iPos].IsItem() == false)
			{
				continue;
			}

			dwInvenCnt++;

			if (lpObj->pInventory[iPos].GetNumber())
			{
				SerialCheck->Output("[SERIAL CHECK] Inventory Item Acc:[%s],Name:[%s],SR:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
					lpObj->AccountID, lpObj->Name, lpObj->pInventory[iPos].GetNumber(), iPos, lpObj->pInventory[iPos].m_Level, lpObj->pInventory[iPos].GetName());

				dwInvenNonZero++;
			}
		}

		SerialCheck->Output("[SERIAL CHECK] Inventory Item List Complete Acc:[%s],Name:[%s], CNT:[%d] NON-ZERO-CNT:[%d]",
			lpObj->AccountID, lpObj->Name, dwInvenCnt, dwInvenNonZero);

		for (int iPos = 0; iPos < WAREHOUSE_SIZE; iPos++)
		{
			if (lpObj->pWarehouse[iPos].IsItem() == false)
			{
				continue;
			}

			UINT64 i64Serial = lpObj->pWarehouse[iPos].GetNumber();

			if (i64Serial)
			{
				std::pair<std::set<UINT64>::iterator, bool> ret = UserAllItemList.insert(i64Serial);

				if (ret.second == false)
				{
					SerialCheck->Output("[SERIAL CHECK] ~~~~~~ DUPLICATED ITEM FOUND [WAREHOUSE] - ITEM WILL BE DELETED ~~~~~~ ACC:[%s],Name:[%s],SERIAL:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
						lpObj->AccountID, lpObj->Name, i64Serial, iPos, lpObj->pWarehouse[iPos].m_Level, lpObj->pWarehouse[iPos].GetName());

					gObjWarehouseDeleteItem(lpObj->m_Index, iPos);
					dwWareDeleteCnt++;
					dwSameSerialItemCount++;
				}
			}
		}

		for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
		{
			if (lpObj->pInventory[iPos].IsItem() == false)
			{
				continue;
			}

			UINT64 i64Serial = lpObj->pInventory[iPos].GetNumber();

			if (i64Serial)
			{
				std::pair<std::set<UINT64>::iterator, bool> ret = UserAllItemList.insert(i64Serial);

				if (ret.second == false)
				{
					SerialCheck->Output("[SERIAL CHECK] ~~~~~~ DUPLICATED ITEM FOUND [INVENTORY] - ITEM WILL BE DELETED ~~~~~~ ACC:[%s],Name:[%s],SERIAL:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
						lpObj->AccountID, lpObj->Name, i64Serial, iPos, lpObj->pInventory[iPos].m_Level, lpObj->pInventory[iPos].GetName());

					gObjInventoryDeleteItem(lpObj->m_Index, iPos);
					dwInvenDeleteCnt++;
					dwSameSerialItemCount++;
				}
			}
		}

		if (dwSameSerialItemCount)
		{
			lpObj->m_PlayerData->bHasSameSerialItem = true;
			bCheckFail = true;

			SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ FAILED ~~~~~~ ACC : [%s], CharName :[%s], AllCnt:[%d], Case : [%d] InvenCnt:[%d], WareCnt:[%d] , IP :[%s]",
				lpObj->AccountID, lpObj->Name, dwSameSerialItemCount, bCase, dwInvenDeleteCnt, dwWareDeleteCnt, lpObj->m_PlayerData->Ip_addr);

			SerialCheck->Output("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

			g_Log.Add("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

			GSProtocol.GCSendDisableReconnect(aIndex);
		}

		else
		{
			SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ SUCCESS ~~~~~~ ACC : [%s], CharName :[%s], Case : [%d], IP :[%s]",
				lpObj->AccountID, lpObj->Name, bCase, lpObj->m_PlayerData->Ip_addr);
		}
	}

	else if (bCase == 3)
	{
		SerialCheck->Output("[SERIAL CHECK] Performing Serial Checking due to JewelMixSystem - ACC:[%s], NAME:[%s], case:[%d]",
			lpObj->AccountID, lpObj->Name, bCase);

		DWORD dwInvenCnt = 0;
		DWORD dwInvenNonZero = 0;

		for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
		{
			if (lpObj->pInventory[iPos].IsItem() == false)
			{
				continue;
			}

			dwInvenCnt++;

			if (lpObj->pInventory[iPos].GetNumber())
			{
				SerialCheck->Output("[SERIAL CHECK] Inventory Item Acc:[%s],Name:[%s],SR:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
					lpObj->AccountID, lpObj->Name, lpObj->pInventory[iPos].GetNumber(), iPos, lpObj->pInventory[iPos].m_Level, lpObj->pInventory[iPos].GetName());

				dwInvenNonZero++;
			}
		}

		SerialCheck->Output("[SERIAL CHECK] Inventory Item List Complete Acc:[%s],Name:[%s], CNT:[%d] NON-ZERO-CNT:[%d]",
			lpObj->AccountID, lpObj->Name, dwInvenCnt, dwInvenNonZero);

		for (int iPos = 0; iPos < INVENTORY_SIZE; iPos++)
		{
			if (lpObj->pInventory[iPos].IsItem() == false)
			{
				continue;
			}

			UINT64 i64Serial = lpObj->pInventory[iPos].GetNumber();

			if (i64Serial)
			{
				std::pair<std::set<UINT64>::iterator, bool> ret = UserAllItemList.insert(i64Serial);

				if (ret.second == false)
				{
					SerialCheck->Output("[SERIAL CHECK] ~~~~~~ DUPLICATED ITEM FOUND [INVENTORY] - ITEM WILL BE DELETED ~~~~~~ ACC:[%s],Name:[%s],SERIAL:[%I64d],POS:[%d],LVL:[%d],ItemName:[%s]",
						lpObj->AccountID, lpObj->Name, i64Serial, iPos, lpObj->pInventory[iPos].m_Level, lpObj->pInventory[iPos].GetName());

					gObjInventoryDeleteItem(lpObj->m_Index, iPos);
					dwInvenDeleteCnt++;
					dwSameSerialItemCount++;
				}
			}
		}

		if (dwSameSerialItemCount)
		{
			lpObj->m_PlayerData->bHasSameSerialItem = true;
			bCheckFail = true;

			SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ FAILED ~~~~~~ ACC : [%s], CharName :[%s], AllCnt:[%d], Case : [%d] InvenCnt:[%d], IP :[%s]",
				lpObj->AccountID, lpObj->Name, dwSameSerialItemCount, bCase, dwInvenDeleteCnt, lpObj->m_PlayerData->Ip_addr);

			SerialCheck->Output("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

			g_Log.Add("[SERIAL CHECK] ACC:[%s],NAME:[%s],IP:[%s] - DISCONNECT",
				lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

			GSProtocol.GCSendDisableReconnect(aIndex);
		}

		else
		{
			SerialCheck->Output("[SERIAL CHECK][RESULT] ~~~~~~~ SUCCESS ~~~~~~ ACC : [%s], CharName :[%s], Case : [%d], IP :[%s]",
				lpObj->AccountID, lpObj->Name, bCase, lpObj->m_PlayerData->Ip_addr);
		}
	}
}

// Season X Mass Combination System
// Check for Empty space in inventory for multiple items
bool gObjChaosBoxPutItemTest(int aIndex, CItem Item, BYTE btCount)
{
	BYTE TempInventoryMap[INVENTORY_MAP_SIZE];
	BYTE TempEventInventoryMap[EVENT_INVENTORY_MAP_SIZE];

	int result = 1;

	memcpy(TempInventoryMap, gObj[aIndex].pInventoryMap, INVENTORY_MAP_SIZE);
	memcpy(TempEventInventoryMap, gObj[aIndex].pEventInventoryMap, EVENT_INVENTORY_MAP_SIZE);

	for (int n = 0; n < btCount; n++)
	{
		if (Item.IsItem() == 1)
		{
			if (IsEventItem(Item.m_Type))
			{
				if (gObjTempEventInventoryInsertItem(&gObj[aIndex], Item, TempEventInventoryMap) == 255)
				{
					return false;
				}
			}

			else
			{
				if (gObjTempInventoryInsertItem(&gObj[aIndex], Item, TempInventoryMap) == 255)
				{
					return false;
				}
			}

			result = 1;
		}
	}

	if (result == 1)
	{
		return true;
	}

	return false;
}

BYTE gObjChaosBoxInsertItemTemp(LPOBJ lpObj, CItem * Item)
{
	CItem item;
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (Item->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->pChaosBoxMap + h * 8 + w) == 255)
			{
				blank = gObjMapRectCheck(lpObj->pChaosBoxMap, w, h, 8, 4, iwidth, iheight);

				if (blank != 255)
				{
					return blank;
				}
			}
		}
	}

	return -1;
}

// S22 IGC.GameServer_R_dump.exe sub_1406A0F10: the first trade window position (8x4 TradeMap) where the item fits, 0xFF when none.
// Only searches, the caller places the item (CBotSystem::CheckAlchemist sub_140303200 / sub_140303800)
BYTE gObjTradeInsertItemTemp(LPOBJ lpObj, CItem * lpItem)
{
	int w, h, iwidth, iheight;
	BYTE blank = 0;

	if (lpItem->GetSize((int &)iwidth, (int &)iheight) == 0)
	{
		g_Log.Add("error: Item does not exist %s %d", __FILE__, __LINE__);
		return -1;
	}

	for (h = 0; h < 4; h++)
	{
		for (w = 0; w < 8; w++)
		{
			if (*(BYTE*)(lpObj->TradeMap + h * 8 + w) == 255)
			{
				blank = gObjMapRectCheck(lpObj->TradeMap, w, h, 8, 4, iwidth, iheight);

				if (blank != 255)
				{
					return blank;
				}
			}
		}
	}

	return -1;
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////


void gObjChatBlockClear(CHAT_BLOCK_ENTRY * lpList)
{
	for (int i = 0; i < MAX_CHAT_BLOCK; i++)
	{
		lpList[i].btUsed = 0;
		lpList[i].btIndex = 0xFF;
		memset(lpList[i].szName, 0, sizeof(lpList[i].szName));
	}
}

// dump 1406A1050
bool gObjIsChatBlocked(LPOBJ lpObj, const char * szName)
{
	if (lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL)
	{
		return false;
	}

	for (int i = 0; i < MAX_CHAT_BLOCK; i++)
	{
		if (lpObj->m_PlayerData->m_ChatBlock[i].btUsed == 1 && strncmp(lpObj->m_PlayerData->m_ChatBlock[i].szName, szName, MAX_ACCOUNT_LEN) == 0)
		{
			return true;
		}
	}

	return false;
}
