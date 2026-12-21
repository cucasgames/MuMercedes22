//////////////////////////////////////////////////////////////////////
// MasterLevelSkillTreeSystem.cpp
#include "stdafx.h"
#include "LuaSkill.h"
#include "FormulaData.h"
#include "MasterLevelSkillTreeSystem.h"
#include "MasterSkillSystem.h"
#include "TLog.h"
#include "GameMain.h"
#include "configread.h"
#include "ObjCalCharacter.h"
#include "BuffEffectSlot.h"
#include "BuffEffect.h"
#include "SkillAdditionInfo.h"
#include "ChaosCastle.h"
#include "ObjUseSkill.h"
#include "SkillTree4th.h"
#include "AbilityCard.h"
#include "SkillHitBox.h"
#include "zzzmathlib.h"
#include "GensSystem.h"
#include "ObjAttack.h"
#include "ArcaBattle.h"
#include "winutil.h"
#include "ConfusionStone.h"
#include "CharacterStatInfo.h"
#include "BotSystem.h"
#include "MapAttribute.h"

CMasterLevelSkillTreeSystem g_MasterLevelSkillTreeSystem;

MLST_Value_Table::MLST_Value_Table()
{
	this->fValueTable = NULL;
}

MLST_Value_Table::~MLST_Value_Table()
{
	if (this->fValueTable != NULL)
	{
		delete[] this->fValueTable;
		this->fValueTable = NULL;
	}
}

CMasterLevelSkillTreeSystem::CMasterLevelSkillTreeSystem(void)
{
	this->m_MLSValueTable = NULL;
}

CMasterLevelSkillTreeSystem::~CMasterLevelSkillTreeSystem(void)
{
	if ( this->m_MLSValueTable != NULL )
	{
		delete [] this->m_MLSValueTable;
		this->m_MLSValueTable = NULL;
	}
}

// dump 14050DF30 (called by CMasterLevelSkillTreeSystem::Load 14050E297, after MaxSkillLevel): clears the tree, then the value
// of every type for the points 1..MaxSkillLevel from FormulaData SkillTree (1403FCB60: every %d of the formula is the point,
// up to 6); a type without formula is -100 at every point, rounded to 2 decimals (14051EAD0)
void CMasterLevelSkillTreeSystem::LoadValueTable()
{
	memset(&this->m_MLSTable, 0x00, sizeof(this->m_MLSTable));

	if (this->m_MLSValueTable != NULL)
	{
		delete [] this->m_MLSValueTable;
		this->m_MLSValueTable = NULL;
	}

	this->m_MLSValueTable = new MLST_Value_Table[MAX_MASTER_SKILL_TYPE];

	for (int i = 0; i < MAX_MASTER_SKILL_TYPE; i++)
	{
		this->m_MLSValueTable[i].Init(this->GetMaxMasterSkillLevel());
		this->m_MLSValueTable[i].fValueTable[0] = 0.0;

		for (int iPoint = 1; iPoint <= this->GetMaxMasterSkillLevel(); iPoint++)
		{
			double dArgs[6] = { (double)iPoint, (double)iPoint, (double)iPoint, (double)iPoint, (double)iPoint, (double)iPoint };
			double dValue = 0.0;

			if (g_FormulaData.GetValue(FORMULA_TYPE_SKILL_TREE, i, dArgs, 6, dValue) == false)
			{
				dValue = -100.0;	// dump 1403FCC78: no formula
			}

			this->m_MLSValueTable[i].fValueTable[iPoint] = this->RoundValue(dValue, 2);
		}
	}
}

void CMasterLevelSkillTreeSystem::Load(const char *lpszFileName)
{
	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(lpszFileName);

	if ( res.status != pugi::status_ok )
	{
		g_Log.MsgBox("[MasterLevelSkillTreeSystem] - Can't Load %s (%s)", lpszFileName, res.description());
		return;
	}

	int iIndex = -1;
	int iTempIndex, iRank, iPos, iPoint, iMaxPoint, iParentSkill1, iParentSkill2, iSkillID;

	pugi::xml_node main = file.child("MasterSkillTree");

	this->m_wMaxMasterSkillLevel = main.attribute("MaxSkillLevel").as_int(20);
	this->LoadValueTable();	// dump 14050E297

	for (pugi::xml_node class_node = main.child("Class"); class_node; class_node = class_node.next_sibling())
	{
		int iClass = class_node.attribute("ID").as_int();

		for (pugi::xml_node tree = class_node.child("Tree"); tree; tree = tree.next_sibling())
		{
			int iTreeType = tree.attribute("Type").as_int();

			for (pugi::xml_node skill = tree.child("Skill"); skill; skill = skill.next_sibling())
			{
				iIndex = skill.attribute("Index").as_int();
				// dump 14050E38F: iIndex % 36 == 0 is the last cell (rank 8, pos 3). The 9.5 code computed rank 0 / pos -1 there and
				// wrote before m_MLSTable, over CMasterLevelSystem::gMasterExperience (the S22 trees use index 36/72/108):
				// SetExpTable then freed that garbage pointer and the process died with a heap corruption (C0000374).
				iTempIndex = iIndex % 36;
				if (iTempIndex == 0)
				{
					iRank = 8;
					iPos = 3;
				}
				else
				{
					iRank = (iTempIndex - 1) / 4;
					iPos = (iTempIndex - 1) % 4;
				}

				if (iIndex <= 0 || iTreeType < 0 || iTreeType >= MAX_TREE_TYPE || iRank < 0 || iRank >= MAX_MASTER_SKILL_RANK || iPos < 0 || iPos >= MAX_SKILL_POS)
				{
					g_Log.AddC(TColor::Red, "[MasterLevelSkillTreeSystem] wrong skill Index %d / Tree %d in %s, skipped", iIndex, iTreeType, lpszFileName);
					continue;
				}

				iPoint = skill.attribute("ReqMinPoint").as_int();
				iMaxPoint = skill.attribute("MaxPoint").as_int();
				iParentSkill1 = skill.attribute("ParentSkill1").as_int();
				iParentSkill2 = skill.attribute("ParentSkill2").as_int();
				iSkillID = skill.attribute("MagicNumber").as_int();
				BYTE btValueType = skill.attribute("ValueType").as_int();	// dump 14050E510: element +0x14

				for (int i = 0; i < MAX_TYPE_PLAYER; i++)
				{
					if (CHARACTER_CLASS_TABLE[i][0] & iClass)
					{
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_dwIndex = iIndex;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_byConsumePoint = iPoint;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_byMaxPoint = iMaxPoint;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_dwParentSkill1 = iParentSkill1;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_dwParentSkill2 = iParentSkill2;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_dwSkillID = iSkillID;
						this->m_MLSTable[CHARACTER_CLASS_TABLE[i][1]].iAbility[iTreeType].iElement[iRank][iPos].m_btValueType = btValueType;
					}
				}
			}
		}
	}

	g_Log.Add("[MasterLevelSkillTreeSystem] - %s file is Loaded", lpszFileName);
}

void CMasterLevelSkillTreeSystem::InitPassiveSkillData(LPOBJ lpObj)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	lpObj->m_PlayerData->m_MPSkillOpt.Clear();
}

void CMasterLevelSkillTreeSystem::CalcPassiveSkillData(LPOBJ lpObj, int iMLSkill, int iSkillLevel)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->m_PlayerData->Strength < MagicDamageC.GetRequireStrength(iMLSkill) )
	{
		return;
	}

	if ( lpObj->m_PlayerData->Dexterity < MagicDamageC.GetRequireDexterity(iMLSkill) )
	{
		return;
	}

	float iSkillValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(iMLSkill), iSkillLevel);

	// S22 ids of the new classes share the fields of the 9.5 ones (dump 14050E710: same PlayerData offset)
	switch ( this->GetBaseMasterLevelSkill(iMLSkill) )
	{
		case 325:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAttackSuccessRate = iSkillValue;
			break;
		case 347:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsPVPAttackDmgRate = iSkillValue;
			break;
		case 301:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsPVPBlockingRate = iSkillValue;
			break;
		case 300:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur1 = iSkillValue;
			lpObj->m_PlayerData->m_MPSkillOpt.btMpsDownDur1Level = iSkillLevel;
			break;
		case 305:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur2 = iSkillValue;
			break;
		case 312:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3 = iSkillValue;
			break;
		case 304:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistancePoison = iSkillValue;
			break;
		case 308:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistanceThunder = iSkillValue;
			break;
		case 311:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistanceIce = iSkillValue;
			break;
		case 307:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverLife = iSkillValue;
			break;
		case 313:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsBlockingSuccessRate = iSkillValue;
			break;
		case 309:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDefence = iSkillValue;
			break;
		case 334:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxHP = iSkillValue;
			break;
		case 338:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxMana = iSkillValue;
			break;
		case 341:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxBP = iSkillValue;
			break;
		case 362:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana = iSkillValue;
			break;
		case 359:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife = iSkillValue;
			break;
		case 358:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD = iSkillValue;
			break;
		case 303:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverMana = iSkillValue;
			break;
		case 310:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverAG = iSkillValue;
			break;
		case 302:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxSD = iSkillValue;
			break;
		case 306:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsSDSpeed = iSkillValue;
			break;
		case 364:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxAttackDamage = iSkillValue;
			break;
		case 361:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMinAttackDamage = iSkillValue;
			break;
		case 357:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDecreaseMana = iSkillValue;
			break;
		case 407:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxMagicDamage = iSkillValue;
			break;
		case 405:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMinMagicDamage = iSkillValue;
			break;
		case 535:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsPetDurDownSpeed = iSkillValue;
			break;
		case 335:
		case 485:
		case 513:
		case 557:
		case 689:
		case 789:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddPhysicDamage = iSkillValue;
			break;
		case 348:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandSwordAddDamage = iSkillValue;
			break;
		case 349:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsSwordAddDamage = iSkillValue;
			break;
		case 350:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsScultAddDamage = iSkillValue;
			break;
		case 351:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsSpearAddDamage = iSkillValue;
			break;
		case 352:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsPvPAttack = iSkillValue;
			break;
		case 353:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddAttackSpeed = iSkillValue;
			break;
		case 354:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddSturn = iSkillValue;
			break;
		case 355:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddDoubleDamage = iSkillValue;
			break;
		case 386:
		case 488:
		case 845:
		case 850:
		case 902:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMagicDamage = iSkillValue;
			break;
		case 397:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsStaffMagicPower = iSkillValue;
			break;
		case 398:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsMagicPower = iSkillValue;
			break;
		case 399:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncShield = iSkillValue;
			break;
		case 400:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsStaffAttackSpeed = iSkillValue;
			break;
		case 401:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsStaffManAttack = iSkillValue;
			break;
		case 402:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsShieldBlockRate = iSkillValue;
			break;
		case 435:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsBowAddDamage = iSkillValue;
			break;
		case 438:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsBowAddAttackSpeed = iSkillValue;
			break;
		case 436:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsBowAddDamage = iSkillValue;
			break;
		case 439:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsBowManAttack = iSkillValue;
			break;
		case 421:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsElfAddPhysicDamage = iSkillValue;
			break;
		case 415:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsCallMonHp = iSkillValue;
			break;
		case 419:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsCallMonDefense = iSkillValue;
			break;
		case 428:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsCallMonAttack = iSkillValue;
			break;
		case 442:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMinAttack = iSkillValue;
			break;
		case 443:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMaxAttack = iSkillValue;
			break;
		case 448:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDamageFireProper = iSkillValue;
			break;
		case 449:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDamageWindProper = iSkillValue;
			break;
		case 450:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDamageThunderProper = iSkillValue;
			break;
		case 451:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDotDamage = iSkillValue;
			break;
		case 452:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddSturn2 = iSkillValue;
			break;
		case 453:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddSpring = iSkillValue;
			break;
		case 457:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncMagicPower = iSkillValue;
			break;
		case 465:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMagicPowerStick = iSkillValue;
			break;
		case 466:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddCurseMagicBook = iSkillValue;
			break;
		case 467:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddManAttackStick = iSkillValue;
			break;
		case 468:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddAttackSpeedMagicBook = iSkillValue;
			break;
		case 471:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncMinMagicDamage = iSkillValue;
			break;
		case 526:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddDarkSpiritDamage = iSkillValue;
			break;
		case 530:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddCriticalDamageRate = iSkillValue;
			break;
		case 534:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddExcellentDamageRate = iSkillValue;
			break;
		case 527:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddCeptorDamage = iSkillValue;
			break;
		case 531:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncCeptorManAttack = iSkillValue;
			break;
		case 528:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddShieldDefense = iSkillValue;
			break;
		case 532:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddShieldBlockingRage = iSkillValue;
			break;
		case 529:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddPetAttack = iSkillValue;
			break;
		case 533:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddControlAttack = iSkillValue;
			break;
		case 556:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddBlockingRate_Monk = iSkillValue;
			break;
		case 568:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonkWeaponDamage = iSkillValue;
			break;
		case 571:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonkDoubleDamage = iSkillValue;
			break;
		case 574:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonkAddVitalToDefense = iSkillValue;
			break;
		case 599:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAttackSuccessRate_Monk = iSkillValue;
			break;
		case 603:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsPVPAttackDmgRate_Monk = iSkillValue;
			break;
		case 579:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsPVPBlockingRate_Monk = iSkillValue;
			break;
		case 578:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur1_Monk = iSkillValue;
			lpObj->m_PlayerData->m_MPSkillOpt.btMpsDownDur1Level_Monk = iSkillLevel;
			break;
		case 583:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur2_Monk = iSkillValue;
			break;
		case 590:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDownDur3_Monk = iSkillValue;
			break;
		case 582:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistancePoison_Monk = iSkillValue;
			break;
		case 586:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistanceThunder_Monk = iSkillValue;
			break;
		case 589:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsResistanceIce_Monk = iSkillValue;
			break;
		case 585:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverLife_Monk = iSkillValue;
			break;
		case 591:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsBlockingSuccessRate_Monk = iSkillValue;
			break;
		case 587:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDefence_Monk = iSkillValue;
			break;
		case 600:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxHP_Monk = iSkillValue;
			break;
		case 601:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxMana_Monk = iSkillValue;
			break;
		case 602:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxBP_Monk = iSkillValue;
			break;
		case 608:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetMana_Monk = iSkillValue;
			break;
		case 606:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetLife_Monk = iSkillValue;
			break;
		case 605:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonsterDieGetSD_Monk = iSkillValue;
			break;
		case 581:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverMana_Monk = iSkillValue;
			break;
		case 588:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAutoRecoverAG_Monk = iSkillValue;
			break;
		case 580:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsMaxSD_Monk = iSkillValue;
			break;
		case 584:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsSDSpeed_Monk = iSkillValue;
			break;
		case 609:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMaxAttack_Monk = iSkillValue;
			break;
		case 607:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMinAttack_Monk = iSkillValue;
			break;
		case 604:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDecreaseMana_Monk = iSkillValue;
			break;
		case 314:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsImmuneRate = iSkillValue;
			break;
		case 315:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncSetItemDefense = iSkillValue;
			break;
		case 316:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsReturnEnemyAttack = iSkillValue;
			break;
		case 317:
		case 814:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncEnergyStat = iSkillValue;
			break;
		case 318:
		case 815:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncVitalStat = iSkillValue;
			break;
		case 319:
		case 816:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDexStat = iSkillValue;
			break;
		case 320:
		case 817:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncPowerStat = iSkillValue;
			break;
		case 506:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncLeadershipStat = iSkillValue;
			break;
		case 321:
		case 374:
		case 409:
		case 445:
		case 475:
		case 504:
		case 548:
		case 684:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamageBlock = iSkillValue;
			break;
		case 322:
		case 375:
		case 410:
		case 446:
		case 476:
		case 505:
		case 549:
		case 685:
		case 754:
		case 785:
		case 818:
		case 837:
		case 840:
		case 890:
		case 897:
		case 917:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDefense = iSkillValue;
			break;
		case 324:
		case 377:
		case 412:
		case 447:
		case 478:
		case 507:
		case 550:
		case 686:
		case 755:
		case 786:
		case 819:
		case 838:
		case 841:
		case 891:
		case 898:
		case 918:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = iSkillValue;
			break;
		case 366:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncCriticalDamageRate = iSkillValue;
			break;
		case 367:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverManaRate = iSkillValue;
			break;
		case 368:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverHPRate = iSkillValue;
			break;
		case 369:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncExcellentDamageRate = iSkillValue;
			break;
		case 370:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDoubleDamageRate = iSkillValue;
			break;
		case 371:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncIgnoreEnemyBlock = iSkillValue;
			break;
		case 372:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverSDRate = iSkillValue;
			break;
		case 373:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncTripleDamageRate = iSkillValue;
			break;
		case 345:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsComboDamage = iSkillValue;
			break;
		case 473:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncMaxMagicDamage = iSkillValue;
			break;
		case 536:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDarkSpiritAttackSpeed = iSkillValue;
			break;
		case 538:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDarkSpiritDoubleDamageRate = iSkillValue;
			break;
		case 539:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsDarkSpiritIgnoreEnemyDefense = iSkillValue;
			break;
		case 592:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsImmuneRate_Monk = iSkillValue;
			break;
		case 593:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncSetItemDefense_Monk = iSkillValue;
			break;
		case 594:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsReturnEnemyAttack_Monk = iSkillValue;
			break;
		case 595:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncEnergyStat_Monk = iSkillValue;
			break;
		case 596:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncVitalStat_Monk = iSkillValue;
			break;
		case 597:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDexStat_Monk = iSkillValue;
			break;
		case 598:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncPowerStat_Monk = iSkillValue;
			break;
		case 610:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncCriticalDamageRate_Monk = iSkillValue;
			break;
		case 611:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverManaRate_Monk = iSkillValue;
			break;
		case 612:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverHPRate_Monk = iSkillValue;
			break;
		case 613:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncExcellentDamageRate_Monk = iSkillValue;
			break;
		case 614:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDoubleDamageRate_Monk = iSkillValue;
			break;
		case 615:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncIgnoreEnemyBlock_Monk = iSkillValue;
			break;
		case 616:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsRecoverSDRate_Monk = iSkillValue;
			break;
		case 617:
			lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncTripleDamageRate_Monk = iSkillValue;
			break;
		case 630:	// Battle Mind
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsBattleMind = iSkillValue;
			break;
		case 641:	// Grand Magic PowUp
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsGrandMagicPowUp = iSkillValue;
			break;
		case 650:	// Marksman
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMarksman = iSkillValue;
			break;
		case 660:	// Pain of Curse
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsPainOfCurse = iSkillValue;
			break;
		case 702:	// Lance PowUp (spear, right hand)
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsLanceAddDamage = iSkillValue;
			break;
		case 704:	// Shield PowUp (Grow Lancer), set only
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsShieldPowUp_GL = iSkillValue;
			break;
		case 705:	// Lance Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsLanceMastery = iSkillValue;
			break;
		case 707:	// Shield Mastery (Grow Lancer), set only
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsShieldMastery_GL = iSkillValue;
			break;
		case 711:	// Increases Retaliation DMG
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsRetaliationDamage = iSkillValue;
			break;
		case 712:	// Increases Rage DMG
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsRageDamage = iSkillValue;
			break;
		case 623: case 634: case 643: case 653: case 663: case 670: case 677: case 713: case 756:	// Protection Shield
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsProtectionShield = iSkillValue;
			break;
		case 624: case 635: case 644: case 654: case 664: case 671: case 678: case 714: case 757: case 791: case 888:	// Weapon Block
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsWeaponBlock = iSkillValue;
			break;
		case 625: case 636: case 645: case 655: case 665: case 672: case 679: case 715: case 758:	// Shield Block
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsShieldBlock = iSkillValue;
			break;
		case 626: case 637: case 646: case 656: case 666: case 673: case 680: case 716: case 759: case 790: case 839: case 842:
		case 889: case 899:	// Steel Armor
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsSteelArmor = iSkillValue;
			break;
		case 628: case 639: case 648: case 658: case 668: case 675: case 682: case 718: case 761:	// Absorb Life
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsAbsorbLife = iSkillValue;
			break;
		case 629: case 640: case 649: case 659: case 669: case 676: case 683: case 719: case 762:	// Absorb Shield
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsAbsorbShield = iSkillValue;
			break;
		case 743:	// Max HP Boost
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMaxHPBoost = iSkillValue;
			break;
		case 746:	// Elemental DEF Increase
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsElementalDefense = iSkillValue;
			break;
		case 752:	// Rune Mace Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsRuneMaceMagicPower = iSkillValue;
			break;
		case 753:	// Rune Mace Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsRuneMaceMastery = iSkillValue;
			break;
		case 783:	// Short Sword Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsShortSwordAddDamage = iSkillValue;
			break;
		case 784:	// Short Sword Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsShortSwordMastery = iSkillValue;
			break;
		case 831:	// Magic Gun Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicGunAddDamage = iSkillValue;
			break;
		case 832:	// Magic Gun Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicGunMastery = iSkillValue;
			break;
		case 871:	// Two-handed Sword Strengthener (Illusion Knight)
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandSword2AddDamage = iSkillValue;
			break;
		case 873:	// Two-handed Sword Mastery (Illusion Knight)
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandSword2Mastery = iSkillValue;
			break;
		case 872:	// Two-handed Staff Strengthener (Light Wizard)
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandStaff2MagicPower = iSkillValue;
			break;
		case 874:	// Two-handed Staff Mastery (Light Wizard)
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandStaff2Mastery = iSkillValue;
			break;
		case 859:	// Magic Book Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicBookAttackSpeed = iSkillValue;
			break;
		case 860:	// Magic Book Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicBookMastery = iSkillValue;
			break;
		case 864:	// Orb Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsOrbMagicPower = iSkillValue;
			break;
		case 875:	// Orb Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsOrbMastery = iSkillValue;
			break;
		case 892:	// Blade Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsBladeAddDamage = iSkillValue;
			break;
		case 893:	// Blade Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsBladeMastery = iSkillValue;
			break;
		case 907:	// Wand Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsWandMagicPower = iSkillValue;
			break;
		case 909:	// Elixir Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsElixirAttackSpeed = iSkillValue;
			break;
		case 910:	// Elixir Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsElixirMastery = iSkillValue;
			break;
		case 926:	// Hammer Strengthener
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsHammerAddDamage = iSkillValue;
			break;
		case 927:	// Hammer Mastery
			lpObj->m_PlayerData->m_MPSkillOpt.fMpsHammerMastery = iSkillValue;
			break;
		default:
			break;
	}

	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
}

int CMasterLevelSkillTreeSystem::CheckSkillCondition(LPOBJ lpObj, int iMLSkill, int iSkillLevel)
{
	if ( gObjIsConnected(lpObj) == FALSE )
	{
		GSProtocol.GCResultSend(lpObj->m_Index, 0x81 /* S2C_GUILD_RESULT */, 0x03);
		return 2;
	}

	if ( iMLSkill < 0 || iMLSkill > MAX_SKILL-1 )
	{
		g_Log.Add("error: %s %d", __FILE__, __LINE__);
		return 3;
	}

	if ( this->IsMasterLevelUser(lpObj) == false && g_ConfigRead.data.common.IsmrDoc == false )	// dump 14050F73B: Common.ini IsmrDoc
	{
		return 2;
	}

	if ( this->CheckMasterLevelSkill(iMLSkill) == false )
	{
		return 4;
	}

	if ( this->GetMaxPointOfMasterSkill(lpObj->Class, iMLSkill) < iSkillLevel )
	{
		return 4;
	}

	int iReqMLPoint = this->GetRequireMLPoint(lpObj->Class, iMLSkill);

	if ( iReqMLPoint < 0 )
	{
		return 4;
	}

	if ( lpObj->m_PlayerData->MasterPoint < iReqMLPoint )
	{
		return 4;
	}

	if ( iSkillLevel != 1 )
	{
		return 1;
	}

	if ( this->CheckCompleteBrandOfSkill(lpObj, iMLSkill) == false )
	{
		return 4;
	}

	if ( this->CheckPreviousRankSkill(lpObj, iMLSkill, 1) == false )
	{
		return 4;
	}
	
	return 1;
}

BOOL CMasterLevelSkillTreeSystem::CheckCompleteBrandOfSkill(LPOBJ lpObj, int iMLSkill)
{
	if ( MagicDamageC.GetSkillUseType(iMLSkill) == 4 )
	{
		int iBrandOfSkill = MagicDamageC.GetBrandOfSkill(iMLSkill);

		if ( iBrandOfSkill > 0 )
		{
			BOOL iCompleteSkill = FALSE;

			for ( int iCount = 0; iCount < lpObj->m_iMagicSize; iCount++ )
			{
				if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == iBrandOfSkill )
				{
					iCompleteSkill = TRUE;
					break;
				}
			}

			if ( iCompleteSkill == FALSE )
			{
				return FALSE;
			}
		}
	}

	std::pair<int,int>iBrandOfSkill = std::pair<int, int>(this->GetParentSkill1(lpObj->Class, iMLSkill), this->GetParentSkill2(lpObj->Class, iMLSkill));

	if ( iBrandOfSkill.first <= 0 )
	{
		return TRUE;
	}

	BOOL iCompleteSkill1 = FALSE;
	BOOL iCompleteSkill2 = FALSE;

	if ( iBrandOfSkill.first > 0 )
	{
		for (  int i=0;i<lpObj->m_iMagicSize;i++ )
		{
			if ( lpObj->Magic[i].IsMagic() == TRUE &&
				lpObj->Magic[i].m_Skill == iBrandOfSkill.first &&
				lpObj->Magic[i].m_Level >= 10 )
			{
				iCompleteSkill1 = TRUE;
				break;
			}
		}
	}

	if ( iBrandOfSkill.second > 0 )
	{
		for (  int i=0;i<lpObj->m_iMagicSize;i++ )
		{
			if ( lpObj->Magic[i].IsMagic() == TRUE &&
				lpObj->Magic[i].m_Skill == iBrandOfSkill.second &&
				lpObj->Magic[i].m_Level >= 10 )
			{
				iCompleteSkill2 = TRUE;
				break;
			}
		}
	}

	if ( (iBrandOfSkill.first + iBrandOfSkill.second) == iBrandOfSkill.first )
	{
		if ( iCompleteSkill1 == TRUE )
		{
			return TRUE;
		}
	}

	else if ( (iBrandOfSkill.first + iBrandOfSkill.second) == iBrandOfSkill.second )
	{
		if ( iCompleteSkill2 == TRUE )
		{
			return TRUE;
		}
	}

	else if ( iCompleteSkill1 == TRUE && iCompleteSkill2 == TRUE )
	{
		return TRUE;
	}

	return FALSE;
}

BOOL CMasterLevelSkillTreeSystem::CheckMasterLevelSkill(int iMLSkill)
{
	int iSkillUseType = MagicDamageC.GetSkillUseType(iMLSkill);

	return iSkillUseType == 3 || iSkillUseType == 4;
}

BOOL CMasterLevelSkillTreeSystem::IsExistMLSBasedSkill(LPOBJ lpObj, int iSkill)
{
	for ( int iCount=0; iCount<lpObj->m_iMagicSize;iCount++ )
	{
		if ( lpObj->Magic[iCount].IsMagic() == TRUE &&
			this->CheckMasterLevelSkill(lpObj->Magic[iCount].m_Skill) == true &&
			iSkill == MagicDamageC.GetBrandOfSkill(lpObj->Magic[iCount].m_Skill) )
		{
			return TRUE;
		}
	}

	return FALSE;
}

int CMasterLevelSkillTreeSystem::GetBaseMasterLevelSkill(int iMLSkill)
{
	if (iMLSkill < 0 || iMLSkill > MAX_SKILL - 1)
	{
		return -1;
	}

	if ( this->CheckMasterLevelSkill(iMLSkill) == true )
	{
		return iMLSkill;
	}

	return -1;
}

int CMasterLevelSkillTreeSystem::gObjMagicAdd_MLS(OBJECTSTRUCT *lpObj, int iMLSkill, int iSkillLevel)
{
	if ( g_EnergyCheckOff == TRUE )
	{
		int reqeng = MagicDamageC.SkillGetRequireEnergy(iMLSkill);

		if(reqeng < 0)
		{
			g_Log.Add("error-L2: Skill energy not enough");
			return -1;
		}

		if ( lpObj->Class == CLASS_KNIGHT)
			reqeng -= 10;
		if ( lpObj->Class == CLASS_ELF )
			reqeng -= 5;
		if ( lpObj->Class == CLASS_DARKLORD )
			reqeng -= 5;

		if ( reqeng < 0 )
		{
			reqeng = 0;
		}

		// dump 14050FB27 / 14050FB44: the energy of the points and the master passive (GetAddStat type 1), message 147 with the needed energy
		if ( g_CharacterStatInfo.GetAddStat(lpObj, 3, 1) < reqeng )
		{
			MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 147), reqeng);
			g_Log.Add("error-L2: Skill energy not enough");
			return -1;
		}
	}

	if(MagicDamageC.SkillGetRequireClass(lpObj->Class,lpObj->m_PlayerData->ChangeUP, iMLSkill) < 1 && lpObj->Type == OBJ_USER && lpObj->m_PlayerData->ISBOT == false)
	{
		g_Log.Add("error-L2: His class is not allowed to use the skill [ID: %d]", iMLSkill);
		return -1;
	}

	for ( int n=0;n<lpObj->m_iMagicSize;n++ )
	{
		if ( lpObj->Magic[n].IsMagic() == TRUE && lpObj->Magic[n].m_Skill == iMLSkill && lpObj->Magic[n].m_Level == iSkillLevel )
		{
			g_Log.Add("Same skill already exists %d %d", lpObj->Magic[n].m_Skill,iMLSkill);
			return -1;
		}
	}

	if ( MagicDamageC.GetSkillUseType(iMLSkill) == 3 )
	{
		if ( iSkillLevel > 1 )
		{
			for ( int n=0;n<lpObj->m_iMagicSize;n++ )
			{
				if ( lpObj->Magic[n].IsMagic() == TRUE && lpObj->Magic[n].m_Skill == iMLSkill && lpObj->Magic[n].m_Level == iSkillLevel-1 )
				{
					if ( lpObj->Magic[n].UpdateMasterSkill(iMLSkill, iSkillLevel) < 0 )
					{
						return -1;
					}

					else
					{
						return n;
					}
				}
			}
		}
	}

	else if ( MagicDamageC.GetSkillUseType(iMLSkill) == 4 ) 
	{
		int iBrand = MagicDamageC.GetBrandOfSkill(iMLSkill);

		for ( int n=0;n<lpObj->m_iMagicSize;n++ )
		{
			if ( lpObj->Magic[n].IsMagic() == TRUE )
			{
				if ( lpObj->Magic[n].m_Skill == iBrand )
					lpObj->Magic[n].m_Pass = 1;
				if ( lpObj->Magic[n].m_Skill == iMLSkill )
				{
					if ( lpObj->Magic[n].UpdateMasterSkill(iMLSkill, iSkillLevel) < 0 )
					{
						return -1;
					}

					else
					{
						return n;
					}
				}
			}
		}
	}

	else
	{
		return -1;
	}

	for ( int n=0;n<lpObj->m_iMagicSize;n++ )
	{
		if ( lpObj->Magic[n].IsMagic() == FALSE )
		{
			if ( lpObj->Magic[n].Set(iMLSkill, iSkillLevel) >= 0 )
			{
				lpObj->MagicCount++;

				if ( MagicDamageC.GetSkillUseType(iMLSkill) == 4 && !MagicDamageC.GetBrandOfSkill(iMLSkill) )
				{
					GSProtocol.GCMagicListOneSend(lpObj->m_Index, n, lpObj->Magic[n].m_Skill, lpObj->Magic[n].m_Level, 0, 0);
				}

				return n;
			}

			else
			{
				g_Log.Add("Same magic already exists %s %d",__FILE__,__LINE__);
				return -1;
			}
		}
	}

	g_Log.Add("No space to add magic %s %d",__FILE__,__LINE__);
	return -1;
}

void CMasterLevelSkillTreeSystem::CGReqGetMasterLevelSkillTree(int aIndex)
{
	if ( gObjIsConnected(aIndex) == FALSE )
	{
		GSProtocol.GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex); // lol
		return;
	}

	BYTE sendbuf[3072];
	PMSG_MASTERLEVELSKILLTREE_COUNT pCountMsg;
	PMSG_MASTERLEVELSKILLTREE pElementMsg;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSubSetW((LPBYTE)&pCountMsg, S2C_CHARACTER, S2C_CHARACTER_MASTER_SKILL_TREE, sizeof(pCountMsg));

	int nCount = 0;
	memset(sendbuf, 0x00, sizeof(sendbuf));
	int lOfs = 12;

	for ( int i=0;i<lpObj->m_iMagicSize;i++ )
	{
		if ( lpObj->Magic[i].IsMagic() == TRUE && this->CheckMasterLevelSkill(lpObj->Magic[i].m_Skill) == true )
		{
			pElementMsg.btMasterSkillUIIndex = this->GetMasterSkillUIIndex(lpObj->Class, lpObj->Magic[i].m_Skill);
			pElementMsg.btMasterSkillLevel = lpObj->Magic[i].m_Level;

			if ( this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[i].m_Skill), lpObj->Magic[i].m_Level) <= 0.0 )
			{
				pElementMsg.fMasterSkillCurValue = -1.0;
			}

			else
			{
				pElementMsg.fMasterSkillCurValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[i].m_Skill), lpObj->Magic[i].m_Level);
			}

			if ( this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[i].m_Skill), lpObj->Magic[i].m_Level + 1) <= 0.0 )
			{
				pElementMsg.fMasterSkillNextValue = -1.0;
			}

			else
			{
				pElementMsg.fMasterSkillNextValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[i].m_Skill), lpObj->Magic[i].m_Level + 1);
			}

			pElementMsg.btUnk = this->GetSkillValueType(lpObj->Class, lpObj->Magic[i].m_Skill);	// dump 14050FE70: 14051CA30
			nCount++;
			memcpy(&sendbuf[lOfs], &pElementMsg, sizeof(pElementMsg));
			lOfs += sizeof(pElementMsg);
		}
	}
	
	pCountMsg.count = nCount;
	pCountMsg.h.sizeH = HIBYTE(lOfs);
	pCountMsg.h.sizeL = LOBYTE(lOfs);

	memcpy(sendbuf, &pCountMsg, sizeof(pCountMsg));

	IOCP.DataSend(aIndex, sendbuf, lOfs);
}

void CMasterLevelSkillTreeSystem::CGReqGetMasterLevelSkill(PMSG_REQ_MASTERLEVEL_SKILL *lpMsg, int aIndex)
{
	if ( !gObjIsConnected(aIndex) )
	{
		GSProtocol.GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	PMSG_ANS_MASTERLEVELSKILLTREE pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	LPOBJ lpObj = &gObj[aIndex];
	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_MASTER_SKILL, sizeof(pMsg));

	pMsg.btResult = 0;
	pMsg.wMasterLevelPoint = lpObj->m_PlayerData->MasterPoint;
	pMsg.dwMasterSkillIndex = -1;
	pMsg.dwMasterSkillLevel = 0;

	if ( lpObj->m_IfState.use && lpObj->m_IfState.type == 1 )
	{
		g_Log.Add("[MasterSkill] [%s][%s] Fail(Use Trade Interface) - Add Magic List", lpObj->AccountID, lpObj->Name);

		pMsg.btResult = 6;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	int iCurSkillLevel = this->CheckSkillLevel(lpObj, lpMsg->iMasterLevelSkill);
	int iSkillLevel = this->GetRequireMLPoint(lpObj->Class, lpMsg->iMasterLevelSkill) + iCurSkillLevel;
	int iResult = this->CheckSkillCondition(lpObj, lpMsg->iMasterLevelSkill, iSkillLevel);

	if ( iResult != TRUE )
	{
		g_Log.Add("[MasterSkill] [%s][%s] Fail - Result:%d, Skill:%d Level:%d MLPoint:%d",
			lpObj->AccountID, lpObj->Name, iResult, lpMsg->iMasterLevelSkill, iSkillLevel, lpObj->m_PlayerData->MasterPoint);
		pMsg.btResult = iResult;
	}

	else
	{
		if ( this->gObjMagicAdd_MLS(lpObj, lpMsg->iMasterLevelSkill, iSkillLevel) < 0 )
		{
			g_Log.Add("[MasterSkill] [%s][%s] Fail - Add Magic List, Skill:%d Level:%d", lpObj->AccountID, lpObj->Name, lpMsg->iMasterLevelSkill, iSkillLevel);
		}

		else
		{
			int iReqMLPoint = this->GetRequireMLPoint(lpObj->Class, lpMsg->iMasterLevelSkill);

			if ( iReqMLPoint < 0 ) 
			{
				return;
			}

			lpObj->m_PlayerData->MasterPoint -= iReqMLPoint;
			lpObj->m_PlayerData->MasterPointUsed += iReqMLPoint;

			pMsg.btResult = TRUE;
			pMsg.wMasterLevelPoint = lpObj->m_PlayerData->MasterPoint;
			pMsg.btMasterSkillUIIndex = this->GetMasterSkillUIIndex(lpObj->Class, lpMsg->iMasterLevelSkill);
			pMsg.dwMasterSkillIndex = lpMsg->iMasterLevelSkill;
			pMsg.dwMasterSkillLevel = iSkillLevel;

			if ( this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMsg->iMasterLevelSkill), iSkillLevel) <= 0.0 )
			{
				pMsg.fMasterSkillCurValue = -1.0;
			}

			else
			{
				pMsg.fMasterSkillCurValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMsg->iMasterLevelSkill), iSkillLevel);
			}

			if ( this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMsg->iMasterLevelSkill), iSkillLevel + 1) <= 0.0 )
			{
				pMsg.fMasterSkillNextValue = -1.0;
			}

			else
			{
				pMsg.fMasterSkillNextValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMsg->iMasterLevelSkill), iSkillLevel + 1);
			}

			pMsg.btValueType = this->GetSkillValueType(lpObj->Class, lpMsg->iMasterLevelSkill);	// dump 1405103DB

			this->CalcPassiveSkillData(lpObj, lpMsg->iMasterLevelSkill, iSkillLevel);

			g_Log.Add("[MasterSkill] [%s][%s] Success - Add Magic List, Skill:%d Level:%d MLPoint:%d",
				lpObj->AccountID, lpObj->Name, lpMsg->iMasterLevelSkill, iSkillLevel, lpObj->m_PlayerData->MasterPoint);
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 140510460: dir is the client angle (0xFF without one)
BOOL CMasterLevelSkillTreeSystem::RunningSkill_MLS(OBJECTSTRUCT *lpObj, int aTargetIndex, CMagicInf *lpMagic, BOOL bCombo, BYTE x, BYTE y, BYTE aTargetPos, BYTE dir)
{
	if ( !lpObj || !lpMagic )
	{
		return FALSE;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	switch ( lpMagic->m_Skill )
	{
		case 403:
			this->MLS_WizardMagicDefense(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 413:
			this->MLS_Healing(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 330:
		case 332:
		case 481:
		case 811:
			this->MLS_Wheel(lpObj, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 360:
			this->MLS_SkillFulKnightSkillAddLife(lpObj, lpMagic);
			return 1;
		case 356:
			this->MLS_KnightSkillAddLife(lpObj, lpMagic);
			return 1;
		case 512:
			this->MLS_DarkHorseAttack(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 508:
			this->MLS_FireBurst(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 391:
			this->MLS_SuddenIce(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 331:
		case 333:
		case 812:
			this->MLS_SkillBlowOfFury(lpObj->m_Index, lpMagic, x, y, aTargetIndex, bCombo);
			return 1;
		case 417:
			this->MLS_SkillDefense(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 420:
			this->MLS_SkillAttack(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 482:
			this->MLS_PowerSlash(lpObj->m_Index, lpMagic, x, y, aTargetPos, aTargetIndex);
			return 1;
		case 454:
			this->MLS_SkillSleep(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 455:
			this->MLS_SkillChainLightning(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 456:
			this->MLS_SkillLightningShock(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 458:
			this->MLS_SkillDrainLife(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 326:
			this->MLS_SkillSword4(lpObj, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 479:
			this->MLS_SkillSword4_Magumsa(lpObj, lpMagic, aTargetIndex, 0);
			return 1;
		case 327:
			this->MLS_SkillSword5(lpObj, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 328:
			this->MLS_SkillSword1(lpObj, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 329:
			this->MLS_SkillSword2(lpObj, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 337:
		case 807:
		case 809:
			this->MLS_SkillStrengthenDesruction(lpObj, lpMagic, x, y, aTargetIndex, bCombo);
			return 1;
		case 380:
		case 383:
			this->MLS_SkillExpansionOfWizardry(lpObj, lpMagic);
			return 1;
		case 379:
		case 480:
			this->MLS_SkillStrengthenThunder(lpObj, lpMagic, aTargetIndex);
			return 1;
		case 387:
			this->MLS_SkillStrengthenExPoison(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 389:
		case 489:
			this->MLS_SkillStrengthenIce(lpObj, lpMagic, aTargetIndex);
			return 1;
		case 404:
			this->MLS_SkillWizardMagicDefense(lpObj, lpMagic, aTargetIndex);
			return 1;
		case 422:
			this->MLS_SkillStrenghtenAttack(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 423:
			this->MLS_SkillStrengthenDefense(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 441:
			this->MLS_SkillInfinityArrow(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 469:
			this->MLS_SkillStrengthenBerserker(lpObj->m_Index, lpMagic);
			return 1;
		case 470:
			this->MLS_SkillSkillfulBerserker(lpObj->m_Index, lpMagic);
			return 1;
		case 511:
			this->MLS_SkillStrendthenAddCriticalDamage(lpObj->m_Index, lpMagic);
			return 1;
		case 509:
			this->MLS_SkillStrengthenSpear(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 424:
			gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 0, 0, 0, 0, 0);
			return 1;
		case 551:
		case 552:
		case 554:
		case 555:
		case 558:		
			this->MLS_SkillMonkBarrageJustOneTarget(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 559:
		case 563:
			gObjUseSkill.SkillDarkSide(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 560:
			this->MLS_SkillStrengthenDragonRoar(lpObj->m_Index, lpMagic, 0, 0, aTargetIndex, 3, TRUE, 0);	// dump 140510D76: (aIndex, lpMagic, aTargetIndex), the target position is read after validating it
			return 1;
		case 569:
			this->MLS_SkillStrengthenBlockRate(lpObj->m_Index, lpMagic);
			return 1;
		case 572:
			this->MLS_SkillMasteryBlockRate(lpObj->m_Index, lpMagic);
			return 1;
		case 573:
			this->MLS_SkillStrengthenIncVital(lpObj->m_Index, lpMagic);
			return 1;
		case 575:
			this->MLS_SkillStrengthenIgnoreEnemyDefense(lpObj->m_Index, lpMagic);
			return 1;
		case 344:
		case 346:
			this->MLS_SkillBloodStorm(lpObj, lpMagic, x, y, aTargetIndex, bCombo);
			return 1;
		case 495:
		case 497:
			this->MLS_SkillEarthPrison(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 425:
			this->MLS_SkillCure(lpObj, lpMagic, aTargetIndex);
			return 1;
		case 432:
			this->MLS_SkillMonsterCall(lpObj->m_Index, 597, lpObj->X-1, lpObj->Y+1);
			return 1;
		case 426:
		case 429:
			this->MLS_SkillPartyHealing(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 430:
			this->MLS_SkillBless(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 803:
		case 804:
		case 805:	// not handled by the dump function
		case 806:
			gObjUseSkill.SkillSolidProtection(lpObj->m_Index, lpMagic);
			return 1;
		case 787:
		case 788:
			gObjUseSkill.SkillDemolish(lpObj->m_Index, lpMagic);	// dump 140522A80
			return 1;
		case 770:
		case 771:
			gObjUseSkill.SkillDarkness(lpObj->m_Index, lpMagic);	// dump 1405222E0 / 1405223B0
			return 1;
		case 801:
		case 802:
			gObjUseSkill.SkillSwordsFury(lpObj->m_Index, lpMagic);	// dump 1405A2BD0
			return 1;
		case 810:
			gObjUseSkill.SkillStrongBelief(lpObj->m_Index, lpMagic);	// dump 1405A2D10
			return 1;
		case 928:
			gObjUseSkill.SkillLugardProtection(lpObj->m_Index, lpMagic);	// dump 140527150
			return 1;
		case 433:
			this->MLS_SkillStrengthenBless(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 461:
			this->MLS_SkillBlind(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 565:
			this->MLS_SkillBloodHowling(lpObj, aTargetIndex, lpMagic);
			return 1;
		case 392:
			this->MLS_SkillHellBust(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 390:
			gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 0, 0, 0, 0, 0);
			return 1;
		case 411:
			this->MLS_SkillStrengthenMultiShot(lpObj->m_Index, lpMagic, aTargetPos, aTargetIndex);
			return 1;
		case 363:
			this->MLS_MasteryKnightSkillAddLife(lpObj, lpMagic);
			break;
		case 406:
			this->MLS_SkillMasteryWizardMagicDefense(lpObj, lpMagic, aTargetIndex);
			break;
		case 459:	// dump MLS_SkillStrengthenWeakness 140519D70
		case 460:	// MLS_SkillStrengthenEnervation 14051A0E0
		case 772:	// MLS_SkillMasteryWeakness 14051A440
		case 773:	// MLS_SkillMasteryEnervation 14051A7E0
			gObjUseSkill.SkillSummonerField(lpObj->m_Index, lpMagic);
			return 1;
		case 492:
			this->MLS_SkillStrengthenFlameStrike(lpObj->m_Index, lpMagic, aTargetPos, aTargetIndex);
			return 1;
		case 496:
			this->MLS_SkillGiganticStorm(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 519:
			this->MLS_SkillStrengthenElectricSpark(lpObj->m_Index, lpMagic, x, y, aTargetPos, aTargetIndex);
			return 1;
		case 523:
			this->MLS_SkillStrengthenchaoticDesair(lpObj->m_Index, lpMagic, aTargetPos, aTargetIndex);
			return 1;
		case 564:
			gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 0, 0, 0, 0, 0);
			return 1;
		case 567:
			this->MLS_SkillStrengthenBloodHowling(lpObj, aTargetIndex, lpMagic);
			return 1;
		// S22: master skills of the S10+ skills, mostly the area of their base skill
		case 631:	// Rush (Rage Fighter)
		case 813:	// Rush (Dark Knight)
			if (ObjectMaxRange(aTargetIndex) == true)
			{
				gObjAttack(lpObj, lpTargetObj, lpMagic, TRUE, 1, 0, FALSE, 0, 0);
			}
			return 1;
		case 687:	// Spin Step Strengthener (dump 1405203F0)
		case 690:	// Spin Step Mastery
			gObjUseSkill.SkillSpinStep(lpObj->m_Index, aTargetIndex, lpMagic);
			return 1;
		case 696:	// Breche Strengthener (dump 140520280)
		case 698:	// Breche Mastery
			gObjUseSkill.SkillBreche(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 699:	// Shining Peak Strengthener (dump 14059F6E0)
			gObjUseSkill.SkillShiningPeak(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 781:	// Bat Flock Strengthener (dump 1405228D0)
		case 782:	// Bat Flock Mastery
			gObjUseSkill.SkillBatFlock(lpObj->m_Index, lpMagic, dir, aTargetIndex);
			return 1;
		case 794:	// Detection Strengthener (dump 1405A1860)
			gObjUseSkill.SkillDetection(lpObj->m_Index, lpMagic);
			return 1;
		case 823:	// Ice Break Strengthener (dump 140522EE0)
		case 824:	// Ice Break Mastery
			gObjUseSkill.SkillIceBreak(lpObj->m_Index, lpMagic, aTargetIndex, false);
			return 1;
		case 825:	// Death Fire Strengthener (dump 1405230B0)
		case 826:	// Death Fire Mastery
		case 835:	// Death Ice Strengthener
		case 836:	// Death Ice Mastery
			gObjUseSkill.SkillDeathFire(lpObj->m_Index, lpMagic, aTargetIndex, dir);
			return 1;
		case 894:	// Oversting Strengthener (dump 14059BAF0)
			gObjUseSkill.SkillOversting(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 896:	// Wild Breath Strengthener (dump 1405207B0)
			gObjUseSkill.SkillWildBreath(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 900:	// Angel Homunculus Strengthener (dump 140524F90)
		case 901:	// Angel Homunculus Mastery (140525260)
			gObjUseSkill.SkillAngelHomunculus(lpObj->m_Index, lpMagic, aTargetIndex, aTargetPos);
			return 1;
		case 903:	// Ignition Bomber Strengthener (dump 140525530)
		case 904:	// Ignition Bomber Mastery (140525750)
			gObjUseSkill.SkillIgnitionBomber(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 911:	// Spirit Blast Strengthener (dump 140523500): circle of 6 around the caster, 2 hits, 8 targets
			GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
			gObjUseSkill.SkillAreaShapeAttackList(lpObj->m_Index, lpMagic, aTargetIndex, lpObj->m_Index, 6, 6, 0, 2, 0, 8);
			return 1;
		case 916:	// Runic Spear Strengthener (dump 140526460): circle of 7 around the target, 2 hits, 6 targets
			if (ObjectMaxRange(aTargetIndex) == true)
			{
				gObjUseSkill.SkillAreaShapeAttackList(lpObj->m_Index, lpMagic, aTargetIndex, aTargetIndex, 7, 6, 0, 2, 0, 6);
			}
			return 1;
		case 919:	// Divine Fall Strengthener (dump 140526750)
		case 920:	// Divine Fall Mastery (140526940)
			gObjUseSkill.SkillDivineFall(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 923:	// Secred Impact Strengthener (dump 140526E50)
			gObjUseSkill.SkillSacredImpact(lpObj->m_Index, lpMagic, aTargetIndex);
			return 1;
		case 929:	// Fire Blow Strengthener (dump 1405275C0)
		case 930:	// Fire Blow Mastery (1405278A0)
			gObjUseSkill.SkillFireBlow(lpObj->m_Index, lpMagic, aTargetIndex, bCombo);
			return 1;
		case 748:	// Magic Arrow Strengthener (dump 140520910): projectile, the hits come by the multi-target attack
		case 749:	// Magic Arrow Mastery
		case 750:	// Plasma Ball Strengthener
		case 751:	// Plasma Ball Mastery
		case 779:	// Sword Inertia Strengthener
		case 780:	// Sword Inertia Mastery
		case 820:	// Dark Plasma Strengthener
		case 821:	// Dark Plasma Proficiency
		case 822:	// Dark Plasma Mastery
			gObjUseSkill.SkillProjectileSend(lpObj->m_Index, lpMagic, x, y, dir);
			return 1;
		case 642:	// Illusion
			this->MLS_SkillIllusion(lpObj->m_Index, x, y);
			return 1;
		case 651:	// Shadow Step
			this->MLS_SkillShadowStep(lpObj->m_Index, lpMagic);
			return 1;
		case 652:	// Evasion
			this->MLS_SkillEvasion(lpObj->m_Index, lpMagic);
			return 1;
		case 688:	// Harsh Strike Strengthener
		case 691:	// Harsh Strike Mastery
		case 692:	// Magic Pin Strengthener (dump 140520740)
		case 695:	// Magic Pin Mastery
			if (ObjectMaxRange(aTargetIndex) == true)
			{
				this->MLS_SkillLancerBarrage(lpObj->m_Index, lpMagic, aTargetIndex);
				GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
			}
			return 1;
		case 693:	// Obsidian Strengthener (dump 14051FDE0)
			gObjUseSkill.SkillObsidian(lpObj->m_Index, lpMagic);
			return 1;
		case 700:	// Burst (Armor Breaker)
		case 701:	// Burst PowUp
			this->MLS_SkillArmorBreaker(lpObj->m_Index, lpMagic);
			return 1;
		case 703:	// Circle Shield PowUp (dump 140520630)
		case 706:	// Circle Shield Mastery
			gObjUseSkill.SkillCircleShield(lpObj->m_Index, lpMagic);
			return 1;
		case 744:	// Enhance Phoenix Shot: around the target
		case 745:	// Phoenix Shot Mastery
			if (ObjectMaxRange(aTargetIndex) == true)
			{
				this->MLS_SkillAreaBoxAttack(lpObj->m_Index, lpMagic, (BYTE)lpTargetObj->X, (BYTE)lpTargetObj->Y, aTargetIndex);
			}
			return 1;
		case 765:	// Burst Strengthener (dump 140521090)
		case 766:	// Burst Mastery (140521220)
			gObjUseSkill.SkillBurst(lpObj->m_Index, lpMagic);
			return 1;
		case 768:	// Haste Strengthener (dump 1405213C0)
		case 769:	// Haste Mastery (140521B50)
			gObjUseSkill.SkillHaste(lpObj->m_Index, lpMagic);
			return 1;
		case 774:	// Explosion Strengthener
		case 775:	// Requiem Strengthener
			gObjUseSkill.SkillBookExplosion(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 776:	// Pollution Strengthener (dump 140522710): around (x, y)
		case 777:
		case 778:	// Pollution Mastery
			GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
			this->MLS_SkillAreaBoxAttack(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		case 895:	// Wrath Strengthener (dump 140520480)
			gObjUseSkill.SkillWrath(lpObj->m_Index, lpMagic);
			return 1;
		case 905:	// Confusion Stone Strengthener (dump 140525970)
		case 906:	// Confusion Stone Mastery (140525ED0)
			g_ConfusionStone.UseSkill(lpObj->m_Index, lpMagic);
			return 1;
		case 912:	// Crown Force Strengthener (dump 140524030)
			gObjUseSkill.SkillCrownForce(lpObj->m_Index, lpMagic);
			return 1;
		case 913:	// Divine Force Strengthener (dump 1405245B0)
		case 914:	// Divine Aura Strengthener (dump 140524AA0)
			gObjUseSkill.SkillDivineBuff(lpObj->m_Index, lpMagic);
			return 1;
		case 915:	// Battle Glory Strengthener (dump 140523ED0)
			gObjUseSkill.SkillBattleGlory(lpObj->m_Index, lpMagic);
			return 1;
		case 921:	// Holly Sweep Strengthener
			this->MLS_SkillHollySweep(lpObj->m_Index, lpMagic, x, y, aTargetIndex);
			return 1;
		// 661 / 662 (MLS_SkillParalyze, dump 14051F380) are not in the S22 SkillList
		// dump 140510460: 336, 339, 340, 342, 343, 384, 393, 394, 427, 431, 434, 463, 491, 494, 514..517, 521, 522, 524, 561, 562 and 566
		// go to the default (no action, 1): those master skills (Proficiency / Mastery of a chain) are learned like the 9.5 (base
		// skill hidden with m_Pass, dump gObjMagicAdd_MLS 14050FAB0) and the client casts them, but their hits come only by the
		// multi-target attack (CGBeattackRecv, IsBeattackSkill 1405F7040); running them here too hit twice
		default:
			return 1;
	}

	return TRUE;
}

// 403 Soul Barrier Strengthener (dump 140511890): invalid target logged; Dark Wizard or Magic Gladiator on a party member, buff 4
// (effects 21 / 28) of SoulBarrierStrengthener + its master value
void CMasterLevelSkillTreeSystem::MLS_WizardMagicDefense(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_WizardMagicDefense][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->m_RecallMon != -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_WIZARD && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	if ( lpObj->PartyNumber != lpTargetObj->PartyNumber )
	{
		return;
	}

	double fEffectValue = 0.0;
	int iSkillTime = 0;

	g_LuaSkill.Call(lpObj->Class, "SoulBarrierStrengthener", "uu>di", lpObj, lpTargetObj, &fEffectValue, &iSkillTime);

	float fSkillValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MELEE_DEFENSE_INC, EFFECTTYPE_IMPROVE_MELEE_DEFENSE, fEffectValue + fSkillValue, EFFECTTYPE_MELEE_DEFENSE_DOWN_MANA, g_SkillAdditionInfo.GetSoulBarrierManaRate_Level(lpMagic->m_Level), iSkillTime);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

void CMasterLevelSkillTreeSystem::MLS_Healing(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER && lpTargetObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_ELF )
	{
		return;
	}

	if ((CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) && lpObj->m_Index != lpTargetObj->m_Index)
	{
		return;
	}

	double fAddLife = 0.0;

	g_LuaSkill.CallSkill(lpObj->Class, lpMagic->m_Skill, "uu>d", lpObj, &gObj[aTargetIndex], &fAddLife);

	float fSkillValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	if ( fSkillValue > 0.0 )
	{
		fAddLife = ((fAddLife * fSkillValue) / 100.0) + fAddLife;
	}

	g_HuntingRecord.AddHealValue(lpObj->m_Index, (int)fAddLife);	// dump 140511A50 -> 14043BFA0
	lpTargetObj->Life += fAddLife;

	if ( ( lpTargetObj->MaxLife + lpTargetObj->AddLife ) < lpTargetObj->Life )
	{
		lpTargetObj->Life = lpTargetObj->MaxLife + lpTargetObj->AddLife;
	}

	if ( lpTargetObj->Type == OBJ_USER )
	{
		GSProtocol.GCReFillSend(lpTargetObj->m_Index, lpTargetObj->Life, 0xFF, 0, lpTargetObj->iShield);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);

		for (int n = 0; n < MAX_VIEWPORT; n++)
		{
			if ( lpObj->VpPlayer2[n].type == OBJ_MONSTER && lpObj->VpPlayer2[n].state != 0 )
			{
				LPOBJ lpMonster = &gObj[lpObj->VpPlayer2[n].number];

				if ( lpMonster->m_iCurrentAI != 0 )
				{
					lpMonster->m_Agro->IncAgro(lpObj->m_Index,(lpObj->m_PlayerData->Energy / 5)/40);
				}
			}
		}
	}

	else if ( lpTargetObj->m_RecallMon >= 0 )
	{
		GSProtocol.GCRecallMonLife(lpTargetObj->m_RecallMon,lpTargetObj->MaxLife,lpTargetObj->Life);
	}
}

// 330 / 481 Twisting Slash Strengthener, 332 Mastery, 811 Tornado Strengthener (dump 140511D10): the MLS area targets (dump
// 140514DD0) within the skill distance of the caster, one hit each with the combo of the caller
void CMasterLevelSkillTreeSystem::MLS_Wheel(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( gObjCalDistance(lpObj, lpTargetObj) > MagicDamageC.GetSkillDistance(lpMagic->m_Skill) )
		{
			continue;
		}

		gObjAttack(lpObj, lpTargetObj, lpMagic, FALSE, TRUE, 0, isCombo, 0, 0);
	}
}

// 326 Sword4 Strengthener (dump 140511E20): invalid target logged; Dark Knight or Slayer. The S22 skills pass no combo
// (bCombo 0 of gObjAttack, dump 14066E9B0): the combo comes from ComboSkill (CObjAttack::Attack)
void CMasterLevelSkillTreeSystem::MLS_SkillSword4(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillSword4][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER || (lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_SLAYER) )
	{
		return;
	}

	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);
}

// 479 Sword4 Strengthener (Magic Gladiator) (dump 140511ED0): invalid target logged, no combo
void CMasterLevelSkillTreeSystem::MLS_SkillSword4_Magumsa(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillSword4_Magumsa][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER || lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);
}

// 327 Sword5 Strengthener (dump 140511F80): invalid target logged; Dark Knight or Slayer, no combo
void CMasterLevelSkillTreeSystem::MLS_SkillSword5(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillSword5][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER || (lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_SLAYER) )
	{
		return;
	}

	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);
}

// 328 Sword1 Strengthener (dump 140512030): invalid target logged; Dark Knight or Slayer, no combo
void CMasterLevelSkillTreeSystem::MLS_SkillSword1(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillSword1][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER || (lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_SLAYER) )
	{
		return;
	}

	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);
}

// 329 Sword2 Strengthener (dump 1405120E0): invalid target logged; Dark Knight, Grow Lancer or Slayer, no combo
void CMasterLevelSkillTreeSystem::MLS_SkillSword2(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex, BOOL isCombo)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillSword2][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER || (lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_GROWLANCER && lpObj->Class != CLASS_SLAYER) )
	{
		return;
	}

	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);
}

// 337 / 807 Strike of Destruction Strengthener, 809 Mastery (dump 1405121A0): (x, y) within the skill distance of the caster (809:
// +1); the MLS area targets within 3 of (x, y), the first 4 always and then half of them up to 8; with combo one hit and the combo
// effect, else 2 hits 500 ms later (attack proc 64)
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenDesruction(LPOBJ lpObj, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex, int isCombo)
{
	int iDistance = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);

	if ( lpMagic->m_Skill == 809 )
	{
		iDistance++;
	}

	if ( this->MLS_CalDistance(lpObj->X, lpObj->Y, x, y) > iDistance )
	{
		return;
	}

	int nHitCount = 0;

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( lpTargetObj->X < x - 3 || lpTargetObj->X > x + 3 || lpTargetObj->Y < y - 3 || lpTargetObj->Y > y + 3 )
		{
			continue;
		}

		nHitCount++;
		lpTargetObj->lpAttackObj = lpObj;

		if ( nHitCount > 4 && rand() % 2 == 0 )
		{
			continue;
		}

		if ( nHitCount > 8 )
		{
			continue;
		}

		if ( isCombo != FALSE )
		{
			gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, isCombo, 1, 0, TRUE, 2);	// dump: hit 1 of a hit count of 2
			GSProtocol.GCMagicAttackNumberSend(lpObj, AT_SKILL_COMBO, lpObj->m_Index, TRUE);
		}
		else
		{
			for ( int i = 0; i < 2; i++ )
			{
				gObjAddAttackProcMsgSendDelay(lpObj, 64, tObjNum, 500, lpMagic->m_Skill, 0, i, 2);
			}
		}
	}
}

// 356 Swell Life Strengthener (dump 1405123F0): Dark Knight or Magic Gladiator; party members on the map within PartySkillRange
// (the caster alone without a party); SwellLifeStrengthener lua (caster, target, party bonus) for each target + the master value:
// buff 8, max HP %
void CMasterLevelSkillTreeSystem::MLS_KnightSkillAddLife(LPOBJ lpObj, CMagicInf * lpMagic)
{
	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;
	int viewplayer = 0;
	int viewpercent = 0;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
				viewplayer++;
			}
		}
	}

	if ( viewplayer > 1 )
	{
		if ( viewplayer == 2 )
		{
			viewpercent = 1;
		}
		else if ( viewplayer == 3 )
		{
			viewpercent = 2;
		}
		else if ( viewplayer == 4 )
		{
			viewpercent = 3;
		}
		else
		{
			viewpercent = 4;
		}
	}

	// without a party the dump makes the same calls on the caster alone (1405126A4..140512707)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = lpObj->m_Index;
	}

	double fAddValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	double faddLifepower = 0.0;
	int iLifeTime = 0;

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		g_LuaSkill.Call(lpObj->Class, "SwellLifeStrengthener", "uui>di", lpObj, lpTargetObj, viewpercent, &faddLifepower, &iLifeTime);
		faddLifepower += fAddValue;

		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_HP_INC, EFFECTTYPE_HP, (int)(lpTargetObj->MaxLife * faddLifepower / 100.0), 0, 0, iLifeTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpTargetObj->m_Index, TRUE);
	}
}

// 360 Swell Life Proficiency (dump 140512B90): Dark Knight or Magic Gladiator; party members on the map within PartySkillRange
// (the caster alone without a party); SwellLifeProficiency lua for each target (with a parent skill only when it is learned, + its
// master value); 360 also mana % = party bonus + its master value: buff 135, max HP / max mana %
void CMasterLevelSkillTreeSystem::MLS_SkillFulKnightSkillAddLife(LPOBJ lpObj, CMagicInf * lpMagic)
{
	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;
	int viewplayer = 0;
	int viewpercent = 0;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
				viewplayer++;
			}
		}
	}

	if ( viewplayer > 1 )
	{
		if ( viewplayer == 2 )
		{
			viewpercent = 1;
		}
		else if ( viewplayer == 3 )
		{
			viewpercent = 2;
		}
		else if ( viewplayer == 4 )
		{
			viewpercent = 3;
		}
		else
		{
			viewpercent = 4;
		}
	}

	// without a party the dump makes the same calls on the caster alone (140512E23..140512F72)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = lpObj->m_Index;
	}

	double faddLifepower = 0.0;
	double faddManapower = 0.0;
	int iLifeTime = 0;
	int iPreSkill = this->GetParentSkill1(lpObj->Class, lpMagic->m_Skill);

	if ( lpMagic->m_Skill == 360 )
	{
		faddManapower = viewpercent + this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	}

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		if ( iPreSkill <= 0 )
		{
			g_LuaSkill.Call(lpObj->Class, "SwellLifeProficiency", "uui>di", lpObj, lpTargetObj, viewpercent, &faddLifepower, &iLifeTime);
		}
		else
		{
			int iPreLevel = this->GetCurSkillLevel(lpObj, iPreSkill);

			if ( iPreLevel > 0 )
			{
				g_LuaSkill.Call(lpObj->Class, "SwellLifeProficiency", "uui>di", lpObj, lpTargetObj, viewpercent, &faddLifepower, &iLifeTime);
				faddLifepower += this->GetMasterSkillValue(MagicDamageC.SkillGet(iPreSkill), iPreLevel);
			}
		}

		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_HP_INC_STR, EFFECTTYPE_HP, (int)(lpTargetObj->MaxLife * faddLifepower / 100.0), EFFECTTYPE_MANA, (int)(lpTargetObj->MaxMana * faddManapower / 100.0), iLifeTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpTargetObj->m_Index, TRUE);
	}
}

// 363 Swell Life Mastery (dump 140513170): Dark Knight or Magic Gladiator; party members on the map within PartySkillRange (the
// caster alone without a party); with a parent skill SwellLifeMastery lua for each target (+ the master value of the grandparent
// skill when learned), mana % = party bonus (+ the parent master value when learned); max BP % = its own master value: buff 136
void CMasterLevelSkillTreeSystem::MLS_MasteryKnightSkillAddLife(LPOBJ lpObj, CMagicInf * lpMagic)
{
	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_KNIGHT && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;
	int viewplayer = 0;
	int viewpercent = 0;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
				viewplayer++;
			}
		}
	}

	if ( viewplayer > 1 )
	{
		if ( viewplayer == 2 )
		{
			viewpercent = 1;
		}
		else if ( viewplayer == 3 )
		{
			viewpercent = 2;
		}
		else if ( viewplayer == 4 )
		{
			viewpercent = 3;
		}
		else
		{
			viewpercent = 4;
		}
	}

	// without a party the dump makes the same calls on the caster alone (1405133C2..14051350F)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = lpObj->m_Index;
	}

	double faddLifepower = 0.0;
	double faddManapower = 0.0;
	int iLifeTime = 0;
	int iPreSkill = this->GetParentSkill1(lpObj->Class, lpMagic->m_Skill);

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		if ( iPreSkill <= 0 )
		{
			faddManapower = viewpercent;
		}
		else
		{
			int iPrePreSkill = this->GetParentSkill1(lpObj->Class, iPreSkill);
			int iPrePreLevel = (iPrePreSkill > 0) ? this->GetCurSkillLevel(lpObj, iPrePreSkill) : 0;

			g_LuaSkill.Call(lpObj->Class, "SwellLifeMastery", "uui>di", lpObj, lpTargetObj, viewpercent, &faddLifepower, &iLifeTime);

			if ( iPrePreLevel > 0 )
			{
				faddLifepower += this->GetMasterSkillValue(MagicDamageC.SkillGet(iPrePreSkill), iPrePreLevel);
			}

			int iPreLevel = this->GetCurSkillLevel(lpObj, iPreSkill);

			if ( iPreLevel > 0 )
			{
				faddManapower = viewpercent + this->GetMasterSkillValue(MagicDamageC.SkillGet(iPreSkill), iPreLevel);
			}
		}

		lpTargetObj->m_PlayerData->m_MPSkillOpt.iMpsIncMaxBP = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_HP_INC_MAS, EFFECTTYPE_HP, (int)(lpTargetObj->MaxLife * faddLifepower / 100.0), EFFECTTYPE_MANA, (int)(lpTargetObj->MaxMana * faddManapower / 100.0), iLifeTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpTargetObj->m_Index, TRUE);
	}
}

// 380 Expansion of Wizardry Power Up (dump 140513820) / 383 Mastery (1405139A0): a character of a class of the skill without
// buff 138 / 139; Scripts\Skills (MagicDamageMax, master value; the mastery its parent value and keeps its own as the critical
// damage rate, PlayerData+0xAB38) gives the wizardry and the max wizardry % (effects 33 / 34) and the seconds
void CMasterLevelSkillTreeSystem::MLS_SkillExpansionOfWizardry(LPOBJ lpObj, CMagicInf* lpMagic)
{
	bool bMastery = lpMagic->m_Skill == 383;
	int iBuff = bMastery ? BUFFTYPE_MAGIC_POWER_INC_MAS : BUFFTYPE_MAGIC_POWER_INC_STR;

	if (lpObj->Type != OBJ_USER || MagicDamageC.SkillGetRequireClass(lpObj->Class, lpObj->m_PlayerData->ChangeUP, lpMagic->m_Skill) < 1 ||
		gObjCheckUsedBuffEffect(lpObj, iBuff) == TRUE)
	{
		return;
	}

	float fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	if (bMastery == true)
	{
		lpObj->m_PlayerData->m_MPSkillOpt.iMpsCriticalRateInc = fValue;
		fValue = 0.0f;
		this->SetPassiveFromSkill(lpObj, 380, fValue);
	}

	double dEffect1 = 0.0;
	double dEffect2 = 0.0;
	int iTime = 0;
	g_LuaSkill.Call(lpObj->Class, bMastery ? "ExpansionOfWizardryMastery" : "ExpansionOfWizardryPowerUp", "uid>ddi", lpObj, lpObj->m_MagicDamageMax, (double)fValue,
		&dEffect1, &dEffect2, &iTime);

	gObjAddBuffEffect(lpObj, iBuff, EFFECTTYPE_MAGICPOWER_INC, (int)dEffect1, EFFECTTYPE_MAGICPOWERMAX_INC, (int)dEffect2, iTime);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpObj->m_Index, TRUE);
}


// 379 / 480 Lightning Strengthener (dump 140513B40): invalid target logged
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenThunder(OBJECTSTRUCT *lpObj, CMagicInf *lpMagic, int aTargetIndex)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenThunder][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	gObjAttack(lpObj, &gObj[aTargetIndex], lpMagic, TRUE, 0, 0, FALSE, 0, 0);
}

// 387 Decay Strengthener (dump 140513BD0): (x, y) in reach of the caster; the MLS area targets within 4 of (x, y), one hit after
// up to 500 ms
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenExPoison(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER || gObjUseSkill.CheckSkillTargetPosition(lpObj, lpMagic->m_Skill, x, y, 0) == false )
	{
		return;
	}

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( this->MLS_CalDistance(x, y, gObj[tObjNum].X, gObj[tObjNum].Y) >= 4 )
		{
			continue;
		}

		gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, rand() % 500, lpMagic->m_Skill, 0);
	}
}

// 389 / 489 Ice Strengthener (dump 140513D60): invalid target logged
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenIce(OBJECTSTRUCT *lpObj, CMagicInf *lpMagic, int aTargetIndex)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenIce][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	gObjAttack(lpObj, &gObj[aTargetIndex], lpMagic, TRUE, 0, 0, FALSE, 0, 0);
}

// 404 Soul Barrier Proficiency (dump 140513DF0): invalid target logged; as 403 with the Strengthener master value added to the
// defense and its own master value to the seconds
void CMasterLevelSkillTreeSystem::MLS_SkillWizardMagicDefense(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillWizardMagicDefense][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->m_RecallMon != -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_WIZARD && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	if ( lpObj->PartyNumber != lpTargetObj->PartyNumber )
	{
		return;
	}

	double fDefenseValue = 0.0;
	int iSkillTime = 0;

	int iPreSkill = this->GetParentSkill1(lpObj->Class, lpMagic->m_Skill);

	if ( iPreSkill <= 0 )
	{
		g_LuaSkill.Call(lpObj->Class, "SoulBarrierProficiency", "uu>di", lpObj, lpTargetObj, &fDefenseValue, &iSkillTime);
	}
	else
	{
		int iPreLevel = this->GetCurSkillLevel(lpObj, iPreSkill);

		if ( iPreLevel > 0 )
		{
			g_LuaSkill.Call(lpObj->Class, "SoulBarrierProficiency", "uu>di", lpObj, lpTargetObj, &fDefenseValue, &iSkillTime);
			fDefenseValue += this->GetMasterSkillValue(MagicDamageC.SkillGet(iPreSkill), iPreLevel);
		}
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MELEE_DEFENSE_INC, EFFECTTYPE_IMPROVE_MELEE_DEFENSE, fDefenseValue, EFFECTTYPE_MELEE_DEFENSE_DOWN_MANA, g_SkillAdditionInfo.GetSoulBarrierManaRate_Level(lpMagic->m_Level), iSkillTime + this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level));
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpTargetObj->m_Index, TRUE);
}

// 441 Infinity Arrow Strengthener (dump 140514050): Elf with a class evolution on herself, buff 143 while it is not active, its
// master value goes to fInfinityArrowIncRate
void CMasterLevelSkillTreeSystem::MLS_SkillInfinityArrow(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER || lpObj->Class != CLASS_ELF || lpObj->m_PlayerData->ChangeUP == FALSE || lpObj->m_Index != aTargetIndex )
	{
		return;
	}

	if ( gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_INFINITY_ARROW_STR) == TRUE )
	{
		return;
	}

	lpObj->m_SkillInfo.fInfinityArrowIncRate = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	gObjAddBuffEffect(lpObj, BUFFTYPE_INFINITY_ARROW_STR, 0, 0, 0, 0, -10);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpObj->m_Index, TRUE);

	g_Log.Add("[%s][%s] Use Infinity Arrow Skill (Character Level: %d)(ChangeUp: %d)", lpObj->AccountID, lpObj->Name, lpObj->Level, lpObj->m_PlayerData->ChangeUP);
}

// 469 Berserker Strengthener (dump 140514180): toggle buff 150, its master value goes to the Berserker wizardry formula
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenBerserker(int aIndex, CMagicInf *lpMagic)
{
	if ( !ObjectMaxRange(aIndex) )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->m_fBerserkerMagicDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	}

	gObjAddBuffEffect(lpObj, BUFFTYPE_BERSERKER_STR, 0, 0, 0, 0, -10);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aIndex, TRUE);
}

// 470 Berserker Proficiency (dump 140514250): toggle buff 152 (no life cost), wizardry from the 469 value and attack speed
// from its own master value
void CMasterLevelSkillTreeSystem::MLS_SkillSkillfulBerserker(int aIndex, CMagicInf *lpMagic)
{
	if ( !ObjectMaxRange(aIndex) )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type == OBJ_USER)
	{
		lpObj->m_PlayerData->m_fBerserkerMagicDamage = g_SkillTree4th.GetBrandSkillValue(lpObj, lpMagic->m_Skill, 1);
		lpObj->m_PlayerData->m_fBerserkerAttackSpeed = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	}

	gObjAddBuffEffect(lpObj, BUFFTYPE_BERSERKER_PRO, 0, 0, 0, 0, -10);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aIndex, TRUE);
}

// 511 Lord Dignity Strengthener (dump 1405237A0): Dark Lord or a bot with a valid buffed player; LordDignityStrengthener lua (value
// as double, time) + the master value; buff 148 (effects 55 and 56, same value) with the time message on the caster without a party,
// on the buffed player of a bot (bot skill time) or on the party members on the map within PartySkillRange
void CMasterLevelSkillTreeSystem::MLS_SkillStrendthenAddCriticalDamage(int aIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_DARKLORD && lpObj->m_PlayerData->ISBOT == false )
	{
		return;
	}

	if ( lpObj->m_PlayerData->ISBOT == true && ObjectMaxRange(lpObj->BuffPlayerIndex) == false )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
			}
		}
	}

	double dValue = 0.0;
	int iTime = 0;

	g_LuaSkill.Call(lpObj->Class, "LordDignityStrengthener", "u>di", lpObj, &dValue, &iTime);
	dValue += this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	if ( partynum == -1 && lpObj->m_PlayerData->ISBOT == false )
	{
		gObjAddBuffEffect(lpObj, BUFFTYPE_CRITICAL_DMG_INC_STR, EFFECTTYPE_CRITICALDAMAGE, (int)dValue, EFFECTTYPE_EXCELLENTDAMAGE, (int)dValue, iTime);
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, 134), iTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpObj->m_Index, TRUE);
	}

	else if ( lpObj->m_PlayerData->ISBOT == true )
	{
		LPOBJ lpBuffObj = &gObj[lpObj->BuffPlayerIndex];

		iTime = g_BotSystem.GetSkillTime(lpObj->m_Index, lpMagic->m_Skill);

		gObjAddBuffEffect(lpBuffObj, BUFFTYPE_CRITICAL_DMG_INC_STR, EFFECTTYPE_CRITICALDAMAGE, (int)dValue, EFFECTTYPE_EXCELLENTDAMAGE, (int)dValue, iTime);
		MsgOutput(lpObj->BuffPlayerIndex, Lang.GetText(gObj[lpObj->BuffPlayerIndex].m_iLangID, 134), iTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpObj->m_Index, TRUE);
	}

	else
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			if ( ApplyPartyIndex[n] == -1 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[ApplyPartyIndex[n]];

			gObjAddBuffEffect(lpPartyObj, BUFFTYPE_CRITICAL_DMG_INC_STR, EFFECTTYPE_CRITICALDAMAGE, (int)dValue, EFFECTTYPE_EXCELLENTDAMAGE, (int)dValue, iTime);
			MsgOutput(lpPartyObj->m_Index, Lang.GetText(lpPartyObj->m_iLangID, 134), iTime);
			GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpPartyObj->m_Index, TRUE);
		}
	}
}

// 512 Earth-Shake Strengthener (dump 140514340): Dark Horse or Divine Horse (20,247, dump 1405778F0); the MLS area targets within
// 5 of the caster, one hit 500 ms later
void CMasterLevelSkillTreeSystem::MLS_DarkHorseAttack(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( gObjDarkHorse(lpObj) == FALSE &&
		(lpObj->m_btDarkHorsePos == 0 || lpObj->m_wInvenPet == (WORD)-1 || lpObj->pInventory[lpObj->m_btDarkHorsePos].m_Type != ITEMGET(20,247) ||
		lpObj->pInventory[lpObj->m_btDarkHorsePos].m_Durability <= 0.0f) )
	{
		return;
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, lpObj->m_Index, TRUE);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( gObjCalDistance(lpObj, &gObj[tObjNum]) >= 5 )
		{
			continue;
		}

		gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 500, lpMagic->m_Skill, 0);
	}
}

// 508 Fire Burst Strengthener (dump 140514480): invalid target logged; the target, then the area skill targets of the viewport
// within 3 of the target (not of the caster) 500..799 ms later
void CMasterLevelSkillTreeSystem::MLS_FireBurst(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_FireBurst][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
	gObjAttack(lpObj, lpTargetObj, lpMagic, 0, 1, 0, FALSE, 0, 0);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( gObjCalDistance(lpTargetObj, &gObj[tObjNum]) < 3 )
		{
			gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, (rand()*17)%300 + 500, lpMagic->m_Skill, 0);
		}
	}
}

// 509 Spear Strengthener (dump 140514650): invalid target logged; without the long spear only the target, with it the area skill
// targets of the viewport inside the 1 x 4 frustrum of the target direction (MLS_SkillFrustrum3, angle in 1/255 turns)
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenSpear(int aIndex, int aTargetIndex, CMagicInf *lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenSpear][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);

	if ( lpObj->SkillLongSpearChange == false )
	{
		gObjAttack(lpObj, &gObj[aTargetIndex], lpMagic, 0, 1, 0, FALSE, 0, 0);
		return;
	}

	int iangle = this->MLS_GetAngle(lpObj->X, lpObj->Y, gObj[aTargetIndex].X, gObj[aTargetIndex].Y);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		this->MLS_SkillFrustrum3(aIndex, (BYTE)(iangle * 255 / 360), 1.0f, 4.0f, 1.0f, 0.0f);

		if ( SkillTestFrustrum(gObj[tObjNum].X, gObj[tObjNum].Y, aIndex) == TRUE )
		{
			gObjAttack(lpObj, &gObj[tObjNum], lpMagic, 0, 1, 0, FALSE, 0, 0);
		}
	}
}

// 391 Ice Storm Strengthener (dump 140514C50): (x, y) in reach of the caster; the MLS area targets within 2 of (x, y), one hit
void CMasterLevelSkillTreeSystem::MLS_SuddenIce(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( gObjUseSkill.CheckSkillTargetPosition(lpObj, lpMagic->m_Skill, x, y, 0) == false )
	{
		return;
	}

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( this->MLS_CalDistance(x, y, lpTargetObj->X, lpTargetObj->Y) > 2 )
		{
			continue;
		}

		gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 1, 0, FALSE, 0, 0);
	}
}

int CMasterLevelSkillTreeSystem::MLS_CalDistance(int x, int y, int x1, int y1)
{
	if(x == x1 && y == y1)
	{
		return 0;
	}

	float tx = x - x1;
	float ty = y - y1;

	return sqrt(tx*tx + ty*ty);
}

int CMasterLevelSkillTreeSystem::MLS_GetAngle(int x, int y, int tx, int ty)
{
	double diffX = x - tx;
	double diffY = y - ty;

	double rad = atan2(diffY,diffX);

	int angle = rad * 180 / 3.141592741012573 + 90;

	if(angle < 0)
	{
		angle += 360;
	}

	return angle;
}

void CMasterLevelSkillTreeSystem::MLS_SkillFrustrum(int aIndex, float fangle, float tx, float ty)
{
	LPOBJ lpObj = &gObj[aIndex];

	vec3_t p[4];

	Vector(-tx ,ty , 0.f, p[0]);
	Vector( tx ,ty , 0.f, p[1]);
	Vector( 1.0f, 0.f, 0.f, p[2]);
	Vector(-1.0f, 0.f, 0.f, p[3]);

	vec3_t Angle;

	Vector(0.f, 0.f, fangle, Angle);

	float Matrix[3][4];

	vec3_t vFrustrum[4];

	AngleMatrix(Angle,Matrix);

	for(int i = 0; i < 4; i++)
	{
		VectorRotate(p[i],Matrix,vFrustrum[i]);

		lpObj->fSkillFrustrumX[i] = (int)vFrustrum[i][0] + lpObj->X;
		lpObj->fSkillFrustrumY[i] = (int)vFrustrum[i][1] + lpObj->Y;
	}
}

// 331 / 812 Anger Blow Strengthener, 333 Mastery (dump 1405150C0): the MLS area targets within the skill distance of the caster,
// one hit 500 ms later with the combo of the caller, which also shows the combo effect on each of them
void CMasterLevelSkillTreeSystem::MLS_SkillBlowOfFury(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex, BOOL isCombo)
{
	LPOBJ lpObj = &gObj[aIndex];

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( gObjCalDistance(lpObj, lpTargetObj) > MagicDamageC.GetSkillDistance(lpMagic->m_Skill) )
		{
			continue;
		}

		gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 500, lpMagic->m_Skill, isCombo);

		if ( isCombo != FALSE )
		{
			GSProtocol.GCMagicAttackNumberSend(lpObj, AT_SKILL_COMBO, lpTargetObj->m_Index, TRUE);
		}
	}
}

// 417 Defense Increase Strengthener (dump 140515200): invalid target logged; Elf on a player or a summon (Chaos Castle: only
// herself), DefenseIncreaseStrengthener + % of its master value and of the set option Greater Defense of the caster
void CMasterLevelSkillTreeSystem::MLS_SkillDefense(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillDefense][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER && lpTargetObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_ELF )
	{
		return;
	}

	if ( (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) && lpObj->m_Index != lpTargetObj->m_Index )
	{
		return;
	}

	double skill_defense = 0.0;
	double skill_time = 0.0;

	g_LuaSkill.Call(lpObj->Class, "DefenseIncreaseStrengthener", "uu>dd", lpObj, lpTargetObj, &skill_defense, &skill_time);

	float fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	skill_defense += ((float)lpObj->m_PlayerData->m_btSetSkillDefenseAdd + fValue) * skill_defense / 100.0;

	if ( gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_INC, (int)skill_defense, 0) == true )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_INC, EFFECTTYPE_IMPROVE_DEFENSE, (int)skill_defense, 0, 0, (int)skill_time);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_MONSTER && lpObj->VpPlayer2[n].state != 0 && ObjectMaxRange(lpObj->VpPlayer2[n].number) == true )
		{
			LPOBJ lpMonster = &gObj[lpObj->VpPlayer2[n].number];

			if ( lpMonster->m_iCurrentAI != 0 )
			{
				lpMonster->m_Agro->IncAgro(lpObj->m_Index, (int)skill_defense / 10);
			}
		}
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 420 Attack Increase Strengthener (dump 140515480): invalid target logged; Elf on a player or a summon (Chaos Castle: only
// herself), AttackIncreaseStrengthener + % of its master value and of the set option Greater Damage of the caster; a stronger
// buff 1 or Beginner's ATK Increase (346) fails it, reported as Greater Damage (28) as the dump does
void CMasterLevelSkillTreeSystem::MLS_SkillAttack(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillAttack][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER && lpTargetObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_ELF )
	{
		return;
	}

	if ( (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) && lpObj->m_Index != lpTargetObj->m_Index )
	{
		return;
	}

	double skill_attack = 0.0;
	double skill_time = 0.0;

	g_LuaSkill.Call(lpObj->Class, "AttackIncreaseStrengthener", "uu>dd", lpObj, lpTargetObj, &skill_attack, &skill_time);

	float fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	skill_attack += ((float)lpObj->m_PlayerData->m_btSetSkillAttackAdd + fValue) * skill_attack / 100.0;

	if ( gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_ATTACK_POWER_INC, (int)skill_attack, 0) == true || gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_BEGINNER_S_ATK_INCREASE, (int)skill_attack, 0) == true )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, AT_SKILL_ATTACK, lpTargetObj->m_Index, FALSE);
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_ATTACK_POWER_INC, EFFECTTYPE_IMPROVE_DAMAGE, (int)skill_attack, 0, 0, (int)skill_time);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_MONSTER && lpObj->VpPlayer2[n].state != 0 && ObjectMaxRange(lpObj->VpPlayer2[n].number) == true )
		{
			LPOBJ lpMonster = &gObj[lpObj->VpPlayer2[n].number];

			if ( lpMonster->m_iCurrentAI != 0 )
			{
				lpMonster->m_Agro->IncAgro(lpObj->m_Index, (int)skill_attack / 10);
			}
		}
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 422 Attack Increase Mastery (dump 140515720): invalid target logged; as 420 with the Strengthener master value added to the %
// and its own master value to the seconds
void CMasterLevelSkillTreeSystem::MLS_SkillStrenghtenAttack(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenAttack][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER && lpTargetObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_ELF )
	{
		return;
	}

	if ( (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) && lpObj->m_Index != lpTargetObj->m_Index )
	{
		return;
	}

	float aMLSkillValue = 0.0f;

	int iPreSkill = this->GetParentSkill1(lpObj->Class, lpMagic->m_Skill);

	if ( iPreSkill > 0 )
	{
		int iPreLevel = this->GetCurSkillLevel(lpObj, iPreSkill);

		if ( iPreLevel > 0 )
		{
			aMLSkillValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(iPreSkill), iPreLevel);
		}
	}

	aMLSkillValue = (float)lpObj->m_PlayerData->m_btSetSkillAttackAdd + aMLSkillValue;

	float fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	double skill_attack = 0.0;
	double skill_time = 0.0;

	g_LuaSkill.Call(lpObj->Class, "AttackIncreaseMastery", "uu>dd", lpObj, lpTargetObj, &skill_attack, &skill_time);

	skill_attack += (aMLSkillValue + fValue) * skill_attack / 100.0;

	if ( gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_ATTACK_POWER_INC, (int)skill_attack, 0) == true || gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_BEGINNER_S_ATK_INCREASE, (int)skill_attack, 0) == true )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, AT_SKILL_ATTACK, lpTargetObj->m_Index, FALSE);
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_ATTACK_POWER_INC, EFFECTTYPE_IMPROVE_DAMAGE, (int)skill_attack, 0, 0, (int)(skill_time + fValue));

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_MONSTER && lpObj->VpPlayer2[n].state != 0 && ObjectMaxRange(lpObj->VpPlayer2[n].number) == true )
		{
			LPOBJ lpMonster = &gObj[lpObj->VpPlayer2[n].number];

			if ( lpMonster->m_iCurrentAI != 0 )
			{
				lpMonster->m_Agro->IncAgro(lpObj->m_Index, (int)skill_attack / 10);
			}
		}
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 423 Defense Increase Mastery (dump 140515A10): invalid target logged; as 417 with the Strengthener master value added to the %
// and its own master value to the seconds
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenDefense(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenDefense][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER && lpTargetObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_ELF )
	{
		return;
	}

	if ( (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) && lpObj->m_Index != lpTargetObj->m_Index )
	{
		return;
	}

	float aMLSkillValue = 0.0f;

	int iPreSkill = this->GetParentSkill1(lpObj->Class, lpMagic->m_Skill);

	if ( iPreSkill > 0 )
	{
		int iPreLevel = this->GetCurSkillLevel(lpObj, iPreSkill);

		if ( iPreLevel > 0 )
		{
			aMLSkillValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(iPreSkill), iPreLevel);
		}
	}

	aMLSkillValue = (float)lpObj->m_PlayerData->m_btSetSkillDefenseAdd + aMLSkillValue;

	float fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	double skill_defense = 0.0;
	double skill_time = 0.0;

	g_LuaSkill.Call(lpObj->Class, "DefenseIncreaseMastery", "uu>dd", lpObj, lpTargetObj, &skill_defense, &skill_time);

	skill_defense += (aMLSkillValue + fValue) * skill_defense / 100.0;
	skill_time += fValue;

	if ( gObjCheckPowerfulEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_INC, (int)skill_defense, 0) == true )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_INC, EFFECTTYPE_IMPROVE_DEFENSE, (int)skill_defense, 0, 0, (int)skill_time);

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_MONSTER && lpObj->VpPlayer2[n].state != 0 && ObjectMaxRange(lpObj->VpPlayer2[n].number) == true )
		{
			LPOBJ lpMonster = &gObj[lpObj->VpPlayer2[n].number];

			if ( lpMonster->m_iCurrentAI != 0 )
			{
				lpMonster->m_Agro->IncAgro(lpObj->m_Index, (int)skill_defense / 10);
			}
		}
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 490 Defense Down of the Magic Gladiator (dump 140515D00): no player target on a GetPvPState 1 map, no friendly target, 45% and
// not on a target in a safe zone: buff 58 defense -10 for 10 s
void CMasterLevelSkillTreeSystem::MLS_MaGumSkillDefenseDown(int aIndex, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type == OBJ_USER && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	if ( !ObjectMaxRange(aTargetIndex) )
	{
		return;
	}

	if ( g_MapAttr.GetPvPState(lpTargetObj->MapNumber) == 1 && lpTargetObj->Type == OBJ_USER )	// 140515D58
	{
		return;
	}

	if ( gObjUseSkill.IsFriendlyTarget(lpObj, lpTargetObj) == true )
	{
		return;
	}

	if ( retCalcSkillResistance(lpTargetObj, 1) == FALSE )
	{
		return;
	}

	if ( (MapC[lpTargetObj->MapNumber].GetAttr(lpTargetObj->X, lpTargetObj->Y) & 1) != 0 )	// 140515DD0
	{
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_DEC, EFFECTTYPE_DECREASE_DEFENSE, 10, 0, 0, 10);
	GSProtocol.GCMagicAttackNumberSend(lpObj, 490, aTargetIndex, TRUE);
}

void CMasterLevelSkillTreeSystem::MLS_PowerSlash(int aIndex, CMagicInf* lpMagic, BYTE x, BYTE y, BYTE Targetangle, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iSkillDis = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);

	this->MLS_SkillFrustrum(aIndex, (360 * Targetangle / 255), iSkillDis + 1.0, iSkillDis + 1.0);

	int count = 0;
	int HitCount = 0;
	int DuelIndex = lpObj->m_iDuelUser;
	int tObjNum;
	BOOL EnableAttack;
	BOOL bAttack;

	while ( true )
	{
		if ( lpObj->VpPlayer2[count].state != 0 )
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if ( tObjNum >= 0 )
			{
				EnableAttack = FALSE;

				if ( lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0 )
				{
					EnableAttack = TRUE;
				}

				else if ( tObjNum == aTargetIndex || DuelIndex == tObjNum )
				{
					EnableAttack = TRUE;
				}

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->VpPlayer2[count].type != OBJ_NPC && gObj[tObjNum].MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
				{
					EnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if ( gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0 )
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if ( gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex]) == TRUE )
					{
						EnableAttack = TRUE;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}

				if ( EnableAttack == TRUE )
				{
					if ( SkillTestFrustrum(gObj[tObjNum].X, gObj[tObjNum].Y, aIndex) == TRUE )
					{
						if ( gObjCalDistance(lpObj, &gObj[tObjNum]) <= iSkillDis )
						{
							bAttack = FALSE;

							if ( HitCount > 10 )
								bAttack = FALSE;
							if ( HitCount < 5)
								bAttack = TRUE;
							else
								bAttack = rand()%2;

							if ( bAttack == TRUE )
							{
								gObjAttack(lpObj, &gObj[tObjNum], lpMagic, TRUE, TRUE, 0, 0, 0, 0);
							}

							HitCount++;
						}
					}
				}
			}
		}

		count++;
		
		if ( count > MAX_VIEWPORT-1 )
			break;
	}						
}

void CMasterLevelSkillTreeSystem::MLS_FireScream(int aIndex, int aTargetIndex, CMagicInf *lpMagic)
{
	if(g_SkillAdditionInfo.GetFireScreamSkill() == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == false && gObjIsConnected(lpTargetObj->m_Index) == false )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->Class != CLASS_DARKLORD )
	{
		return;
	}

	gObjAttack(lpObj,lpTargetObj,lpMagic,0,0,0,0,0,0);
}

// dump 1405160B0: the master barrages on the picked target (IsFriendlyTarget, master IsAreaSkillTarget, skill distance from the
// caster, + master value / 10 for 563): 4 hits for 551 / 554 / 558, 2 for 552 / 555 / 559 / 563 (the others none here); 551 attack
// down 5 and 552 defense down 10 at 10%, 554 / 555 the same at master value + 10 %, 558 cold at 40% out of a safe zone (the caster is
// told), all for 10 s
void CMasterLevelSkillTreeSystem::MLS_SkillMonkBarrageJustOneTarget(int aIndex, CMagicInf* lpMagic, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == FALSE )
	{
		g_Log.Add("[InvalidTargetIndex][MLS_SkillMonkBarrageJustOneTarget] Index :%d , AccountID : %s", aIndex, gObj[aIndex].AccountID);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjUseSkill.IsFriendlyTarget(lpObj, lpTargetObj) == true )
	{
		return;
	}

	int nDistance = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);

	if ( lpMagic->m_Skill == 563 )
	{
		nDistance += (int)this->GetMasterSkillValue(MagicDamageC.SkillGet(563), lpMagic->m_Level) / 10;
	}

	if ( gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, aTargetIndex, true) == false )
	{
		return;
	}

	if ( this->MLS_CalDistance(lpObj->X, lpObj->Y, lpTargetObj->X, lpTargetObj->Y) > nDistance )
	{
		return;
	}

	int nHitCount = 0;

	switch ( lpMagic->m_Skill )
	{
		case 551:
		case 554:
		case 558:
			nHitCount = 4;
			break;
		case 552:
		case 555:
		case 559:
		case 563:
			nHitCount = 2;
			break;
	}

	switch ( lpMagic->m_Skill )
	{
		case 551:
			if ( rand()%100 <= 10 )
			{
				gObjAddBuffEffect(lpTargetObj, BUFFTYPE_CURSED_ATTACK_DOWN, EFFECTTYPE_CURSED_ATTACKDOWN, 5, 0, 0, 10);
			}
			break;
		case 552:
			if ( rand()%100 <= 10 )
			{
				gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_DEC, EFFECTTYPE_DECREASE_DEFENSE, 10, 0, 0, 10);
			}
			break;
		case 554:
			if ( (float)(rand()%100) <= this->GetMasterSkillValue(MagicDamageC.SkillGet(554), lpMagic->m_Level) + 10.0f )
			{
				gObjAddBuffEffect(lpTargetObj, BUFFTYPE_CURSED_ATTACK_DOWN, EFFECTTYPE_CURSED_ATTACKDOWN, 5, 0, 0, 10);
			}
			break;
		case 555:
			if ( (float)(rand()%100) <= this->GetMasterSkillValue(MagicDamageC.SkillGet(555), lpMagic->m_Level) + 10.0f )
			{
				gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DEFENSE_POWER_DEC, EFFECTTYPE_DECREASE_DEFENSE, 10, 0, 0, 10);
			}
			break;
		case 558:
			if ( rand()%100 <= 40 && (MapC[lpTargetObj->MapNumber].GetAttr(lpTargetObj->X, lpTargetObj->Y) & 1) == 0 )
			{
				lpTargetObj->lpAttackObj = lpObj;
				lpTargetObj->DelayActionTime = 1000;
				lpTargetObj->DelayLevel = 1;

				gObjAddBuffEffect(lpTargetObj, BUFFTYPE_COLD, EFFECTTYPE_REDUCE_MOVE_SPEED, 0, 0, 0, 10, lpObj->m_Index);
			}
			break;
	}

	for ( int i = 0; i < nHitCount; i++ )	// 140516470
	{
		gObjAttack(lpObj, lpTargetObj, lpMagic, i == 0, 1, 0, 0, i, 0, TRUE, nHitCount);
	}
}

// 560 Dragon Roar Strengthener (dump 140516520; 561 has no case in S22): invalid target logged; around the target (+-3), the
// caster within the skill distance of it, the area skill targets of the viewport, the first 4 always and then half of them up to
// 8, 4 hits each (hit count 4). x, y, aDistance, bPVP and nDelay are not used:
// the dump reads the target position after validating it
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenDragonRoar(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex, int aDistance, BOOL bPVP, int nDelay)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillStrengthenDragonRoar][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	BYTE btX = (BYTE)gObj[aTargetIndex].X;
	BYTE btY = (BYTE)gObj[aTargetIndex].Y;
	int nHitCount = 0;

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( this->MLS_CalDistance(lpObj->X, lpObj->Y, btX, btY) > MagicDamageC.GetSkillDistance(lpMagic->m_Skill) )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( lpTargetObj->X < btX - 3 || lpTargetObj->X > btX + 3 || lpTargetObj->Y < btY - 3 || lpTargetObj->Y > btY + 3 )
		{
			continue;
		}

		nHitCount++;
		lpTargetObj->lpAttackObj = lpObj;

		if ( nHitCount > 8 || (nHitCount > 4 && rand() % 2 != 1) )
		{
			continue;
		}

		if ( lpMagic->m_Skill == 560 )
		{
			for ( int i = 0; i < 4; i++ )
			{
				gObjAttack(lpObj, lpTargetObj, lpMagic, i == 0, 1, 0, FALSE, i, 0, TRUE, 4);
			}
		}
		else
		{
			gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 0, 0, FALSE, 0, 0);
		}
	}
}

// 569 Defense Success Rate Increase Strengthener (dump 140516840): Rage Fighter; party members on the map within PartySkillRange (the
// caster alone without a party); DefenseSuccessRateIncreasePowUp lua (caster, target) for each target + the master value: buff 153
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenBlockRate(int aIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_RAGEFIGHTER )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
			}
		}
	}

	// without a party the dump makes the same calls on the caster alone (140516B65..140516C05)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = aIndex;
	}

	int iValue = 0;
	int iTime = 0;

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		g_LuaSkill.Call(lpObj->Class, "DefenseSuccessRateIncreasePowUp", "uu>ii", lpObj, lpTargetObj, &iValue, &iTime);
		iValue = (int)((float)iValue + this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level));

		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MONK_INCREASE_DEFENSE_RATE_STR, EFFECTTYPE_IMPROVE_DEFENSE_RATE, iValue, 0, 0, iTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, ApplyPartyIndex[i], TRUE);
	}
}

// 572 Defense Success Rate Increase Mastery (dump 140516FA0): Rage Fighter; party members on the map within PartySkillRange (the
// caster alone without a party); DefSuccessRateIncreaseMastery lua (caster, target) for each target + the parent master value,
// defense + its own master value: buff 154
void CMasterLevelSkillTreeSystem::MLS_SkillMasteryBlockRate(int aIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_RAGEFIGHTER )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
			}
		}
	}

	// without a party the dump makes the same calls on the caster alone (1405171F0..14051728A)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = aIndex;
	}

	int iValue = 0;
	int iTime = 0;
	float fDefenseValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		g_LuaSkill.Call(lpObj->Class, "DefSuccessRateIncreaseMastery", "uu>ii", lpObj, lpTargetObj, &iValue, &iTime);
		iValue = (int)((float)iValue + this->GetBrandOfMasterSkillValue(lpObj, lpMagic->m_Skill, 1));

		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MONK_INCREASE_DEFENSE_RATE_MAS, EFFECTTYPE_IMPROVE_DEFENSE_RATE, iValue, EFFECTTYPE_IMPROVE_DEFENSE, (int)fDefenseValue, iTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, ApplyPartyIndex[i], TRUE);
	}
}

// 573 Stamina Increase Strengthener (dump 1405176E0): Rage Fighter; party members on the map within PartySkillRange (the caster alone
// without a party); StaminaIncreaseStrengthener lua (caster, target) for each target + the master value: buff 155, character recalculated
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenIncVital(int aIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER && lpObj->m_RecallMon == -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_RAGEFIGHTER )
	{
		return;
	}

	int ApplyPartyIndex[MAX_USER_IN_PARTY];
	int partynum = lpObj->PartyNumber;

	memset(ApplyPartyIndex, -1, sizeof(ApplyPartyIndex));

	if ( partynum != -1 )
	{
		for ( int n = 0; n < MAX_USER_IN_PARTY; n++ )
		{
			int number = gParty.m_PartyS[partynum].Number[n];

			if ( number < 0 )
			{
				continue;
			}

			LPOBJ lpPartyObj = &gObj[number];

			if ( lpObj->MapNumber == lpPartyObj->MapNumber && gObjCalDistance(lpObj, lpPartyObj) <= gObjUseSkill.m_SkillData.PartySkillRange )
			{
				ApplyPartyIndex[n] = lpPartyObj->m_Index;
			}
		}
	}

	// without a party the dump makes the same calls on the caster alone (140517CBB..140517E4F)
	if ( partynum == -1 )
	{
		ApplyPartyIndex[0] = aIndex;
	}

	int iValue = 0;
	int iTime = 0;

	for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
	{
		if ( ApplyPartyIndex[i] == -1 )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[ApplyPartyIndex[i]];

		g_LuaSkill.Call(lpObj->Class, "StaminaIncreaseStrengthener", "uu>ii", lpObj, lpTargetObj, &iValue, &iTime);
		iValue = (int)((float)iValue + this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level));

		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MONK_INCREASE_HEALTH_STR, EFFECTTYPE_MONK_VITALITY, iValue, 0, 0, iTime);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, ApplyPartyIndex[i], TRUE);
		gObjCalCharacter.CalcCharacter(ApplyPartyIndex[i]);
	}
}

// 575 Ignore Defense Strengthener (dump 140517E90), Rage Fighter: buff 129 with effect 72 of (total energy - 404) / 100 + 3 (max 10)
// and effect 76 of the master value, for energy / 5 + 60 s
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenIgnoreEnemyDefense(int aIndex, CMagicInf *lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER || lpObj->Class != CLASS_RAGEFIGHTER || lpMagic == NULL )
	{
		return;
	}

	int nEffectValue = (int)(((lpObj->m_PlayerData->Energy + lpObj->AddEnergy) - 404) / 100.0 + 3.0);	// dump: 1406A13C0 (energy, type 3)

	if ( nEffectValue > 10 )
	{
		nEffectValue = 10;
	}

	gObjAddBuffEffect(lpObj, BUFFTYPE_MONK_IGNORE_ENEMY_DEFENSE, EFFECTTYPE_IGNORE_OPPONENT_DEFENSE, nEffectValue, EFFECTTYPE_MONK_DECREASE_DEFENSE,
		(int)this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level), lpObj->m_PlayerData->Energy / 5 + 60);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aIndex, TRUE);
}

// eX700 skills

// 344 Blood Storm, 346 Strengthener (dump 140517FD0): (x, y) within the skill distance of the caster; the MLS area targets within 2
// of (x, y), the first 4 always and then half of them up to 8, attack procs 60 (1000 ms, with combo) and 50 (1500 ms)
void CMasterLevelSkillTreeSystem::MLS_SkillBloodStorm(LPOBJ lpObj, CMagicInf* lpMagic, BYTE x, BYTE y, int aTargetIndex, BOOL isCombo)
{
	if ( this->MLS_CalDistance(lpObj->X, lpObj->Y, x, y) > MagicDamageC.GetSkillDistance(lpMagic->m_Skill) )
	{
		return;
	}

	int nHitCount = 0;
	BOOL bAttack = FALSE;

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if ( lpTargetObj->X < x - 2 || lpTargetObj->X > x + 2 || lpTargetObj->Y < y - 2 || lpTargetObj->Y > y + 2 )
		{
			continue;
		}

		nHitCount++;
		lpTargetObj->lpAttackObj = lpObj;

		if ( nHitCount <= 4 )
		{
			bAttack = TRUE;
		}
		else if ( rand() % 2 != 0 )
		{
			bAttack = TRUE;
		}

		if ( nHitCount > 8 )
		{
			bAttack = FALSE;
		}

		if ( bAttack == TRUE )
		{
			gObjAddAttackProcMsgSendDelay(lpObj, 60, tObjNum, 1000, lpMagic->m_Skill, isCombo);
			gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 1500, lpMagic->m_Skill, 0);
		}
	}
}

// 495 Earth Prison, 497 Strengthener (dump 1405181C0): the first 10 MLS area targets within 3 of the caster, attack procs 60
// (1200 ms) and 50 (1500 ms)
void CMasterLevelSkillTreeSystem::MLS_SkillEarthPrison(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	int nHitCount = 0;

	for ( int n = 0; n < MAX_VIEWPORT; n++ )
	{
		if ( lpObj->VpPlayer2[n].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( gObjCalDistance(lpObj, &gObj[tObjNum]) > 3 )
		{
			continue;
		}

		nHitCount++;

		if ( nHitCount > 10 )
		{
			continue;
		}

		gObjAddAttackProcMsgSendDelay(lpObj, 60, tObjNum, 1200, lpMagic->m_Skill, 0);
		gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 1500, lpMagic->m_Skill, 0);
	}
}

// 425 Cure (dump 1405182F0): invalid target logged; nothing on yourself in Chaos Castle; CureSuccessRate % (SkillSettings.ini
// [SkillInfo], 1..100 roll of dump 1406AFB90) to remove the oldest debuff, the packet is sent either way
void CMasterLevelSkillTreeSystem::MLS_SkillCure(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		g_Log.Add("[UseSkill][MLS_SkillCure][%s][%s] Invalid TargetIndex : %d", lpObj->AccountID, lpObj->Name, aTargetIndex);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjIsConnected(lpObj->m_Index) == FALSE && gObjIsConnected(lpTargetObj->m_Index) == FALSE )
	{
		return;
	}

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->m_Index == lpTargetObj->m_Index && (CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL) )
	{
		return;
	}

	if ( rand() % 100 + 1 <= gObjUseSkill.m_SkillData.CureSuccessRate )	// 1406AFB90(1, 100)
	{
		gObjRemoveOneDebuffEffect(lpTargetObj);
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 432 Summon Satyros (dump 1405183F0): not in Icarus (10 / 132), Chaos Castle or Chaos Castle Survival; a summon already out is
// killed, else monster 597 next to the caster with the master bonus of life, defense and attack
void CMasterLevelSkillTreeSystem::MLS_SkillMonsterCall(int aIndex, int MonsterType, int x, int y)
{
	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[aIndex].MapNumber == MAP_INDEX_ICARUS || gObj[aIndex].MapNumber == MAP_INDEX_RED_SMOKE_ICARUS )
	{
		return;
	}

	if ( CC_MAP_RANGE(gObj[aIndex].MapNumber) || gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL )
	{
		return;
	}

	if ( gObj[aIndex].m_RecallMon >= 0 )
	{
		GSProtocol.GCRecallMonLife(aIndex, 60, 0);
		gObjMonsterCallKill(aIndex);
		return;
	}

	int result = gObjAddCallMon();

	if ( result < 0 )
	{
		return;
	}

	gObj[result].X = x;
	gObj[result].Y = y;
	gObj[result].MTX = x;
	gObj[result].MTY = y;
	gObj[result].Dir = 2;
	gObj[result].MapNumber = gObj[aIndex].MapNumber;
	gObjSetMonster(result, MonsterType);
	gObj[result].m_RecallMon = aIndex;
	gObj[result].m_Attribute = 100;
	gObj[result].TargetNumber = -1;
	gObj[result].m_ActState.Emotion = 0;
	gObj[result].m_ActState.Attack = 0;
	gObj[result].m_ActState.EmotionCount = 0;
	gObj[result].PathCount = 0;

	gObj[aIndex].m_RecallMon = result;
	gObj[result].m_MoveRange = 15;

	if ( gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonHp > 0.0 )
	{
		gObj[result].Life += gObj[result].Life * gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonHp / 100.0;
		gObj[result].MaxLife += gObj[result].MaxLife * gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonHp / 100.0;
	}

	if ( gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonDefense > 0.0 )
	{
		gObj[result].m_Defense += gObj[result].m_Defense * gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonDefense / 100.0;
	}

	if ( gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonAttack > 0.0 )
	{
		gObj[result].m_AttackDamageMin += gObj[result].m_AttackDamageMin * gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonAttack / 100.0;
		gObj[result].m_AttackDamageMax += gObj[result].m_AttackDamageMax * gObj[aIndex].m_PlayerData->m_MPSkillOpt.iMpsCallMonAttack / 100.0;
	}

	GSProtocol.GCRecallMonLife(gObj[result].m_RecallMon, gObj[result].MaxLife, gObj[result].Life);
}

#pragma pack (1)
struct PMSG_MLS_PARTY_HEAL	// C1 BF:18 (dump 1405188B1): the caster and the healed targets
{
	PBMSG_HEAD2 h;
	BYTE SkillH;	// 4
	BYTE SkillL;	// 5
	WORD wIndex;	// 6
	BYTE btCount;	// 8
	BYTE btReserved;	// 9
	WORD wTarget[MAX_USER_IN_PARTY];	// 10
};
#pragma pack ()

// 426 Party Healing / 429 Strengthener (dump 1405186E0, both skills): caster and target players; the caster (also the target of
// the 41 packet) and up to 4 party members on the target's map within 10 of the target, C1 BF:18 to the caster and the viewport;
// PartyHealingStrengthener lua, then for each target (cumulative, as the dump) 429 adds its master value in % and the set party
// heal bonus (set option 306, PlayerData+43038) is added; hunting record and the heal 200 ms later
void CMasterLevelSkillTreeSystem::MLS_SkillPartyHealing(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aIndex) == false || ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type != OBJ_USER || lpTargetObj->Type != OBJ_USER )
	{
		return;
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aIndex, TRUE);	// dump 1405187C1

	int iTargets[MAX_USER_IN_PARTY] = { aIndex, -1, -1, -1, -1 };
	int iCount = 1;

	if ( lpObj->PartyNumber > -1 )
	{
		for ( int i = 0; i < MAX_USER_IN_PARTY; i++ )
		{
			int number = gParty.m_PartyS[lpObj->PartyNumber].Number[i];

			if ( number < 0 || number == aIndex )
			{
				continue;
			}

			// dump 140518821: the distance of the member to the target
			if ( gObj[number].MapNumber != lpTargetObj->MapNumber || gObjCalDistance(&gObj[number], lpTargetObj) > 10 )
			{
				continue;
			}

			iTargets[iCount++] = number;

			if ( iCount >= MAX_USER_IN_PARTY )
			{
				break;
			}
		}
	}

	PMSG_MLS_PARTY_HEAL pMsg;
	int iSize = sizeof(pMsg) - sizeof(pMsg.wTarget) + sizeof(WORD) * iCount;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x18, iSize);
	pMsg.SkillH = SET_NUMBERH(lpMagic->m_Skill);
	pMsg.SkillL = SET_NUMBERL(lpMagic->m_Skill);
	pMsg.wIndex = aIndex;
	pMsg.btCount = iCount;

	for ( int i = 0; i < iCount; i++ )
	{
		pMsg.wTarget[i] = iTargets[i];
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, iSize);
	GSProtocol.MsgSendV2(lpObj, (LPBYTE)&pMsg, iSize);

	int iHeal = 0;

	g_LuaSkill.Call(lpObj->Class, "PartyHealingStrengthener", "u>i", lpObj, &iHeal);	// dump 14051892A

	for ( int i = 0; i < iCount; i++ )
	{
		if ( ObjectMaxRange(iTargets[i]) == false )
		{
			continue;
		}

		if ( lpMagic->m_Skill == 429 )
		{
			iHeal = (int)((double)iHeal + (double)(this->GetMasterSkillValue(MagicDamageC.SkillGet(429), lpMagic->m_Level) * (float)iHeal) / 100.0);
		}

		iHeal += lpObj->m_PlayerData->m_wSetPartyHealAdd;	// dump 1405189DB

		g_HuntingRecord.AddHealValue(aIndex, iHeal);	// dump 1405189EC (14043BFA0)
		gObjAddMsgSendDelay(&gObj[iTargets[i]], 16, iTargets[i], 200, iHeal);
	}
}

// 430 Bless (dump 140518A90), on a player: removes Bless and Bless Enhancement (402); Scripts\Skills Bless (caster, target) while the
// added stats of the caster (dump 1406A13C0 type 2) plus that value stay inside CalcCharacter.ini Max*; set option 190 adds to it;
// buff 142 (effect 77) for the skill keep time
void CMasterLevelSkillTreeSystem::MLS_SkillBless(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	if ( gObjCheckUsedBuffEffect(lpTargetObj, BUFFTYPE_BLESS) == TRUE )
	{
		gObjRemoveBuffEffect(lpTargetObj, BUFFTYPE_BLESS);
	}

	if ( gObjCheckUsedBuffEffect(lpTargetObj, BUFFTYPE_BLESS_ENHANCEMENT_SKILL) == TRUE )
	{
		gObjRemoveBuffEffect(lpTargetObj, BUFFTYPE_BLESS_ENHANCEMENT_SKILL);
	}

	int iEffectValue = 0;

	g_LuaSkill.Call(lpObj->Class, "Bless", "uu>i", lpObj, lpTargetObj, &iEffectValue);

	if ( g_CharacterStatInfo.GetAddStat(lpObj, 0, 2) + iEffectValue > g_MaxStrength || g_CharacterStatInfo.GetAddStat(lpObj, 1, 2) + iEffectValue > g_MaxAgility ||
		g_CharacterStatInfo.GetAddStat(lpObj, 2, 2) + iEffectValue > g_MaxVitality || g_CharacterStatInfo.GetAddStat(lpObj, 3, 2) + iEffectValue > g_MaxEnergy ||
		g_CharacterStatInfo.GetAddStat(lpObj, 4, 2) + iEffectValue > g_MaxCommand )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	if ( lpObj->m_PlayerData->m_btSetSkillBlessAdd != 0 )
	{
		iEffectValue += lpObj->m_PlayerData->m_btSetSkillBlessAdd;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_BLESS, EFFECTTYPE_ELF_BLESS, iEffectValue, 0, 0, MagicDamageC.GetSkillKeepTime(lpMagic->m_Skill));
	gObjCalCharacter.CalcCharacter(aTargetIndex);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 433 Bless Strengthener (dump 140518CF0): Bless with Scripts\Skills BlessStrengthener plus the master value, buff 142 (effect 77)
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenBless(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpTargetObj->Type != OBJ_USER )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	if ( gObjCheckUsedBuffEffect(lpTargetObj, BUFFTYPE_BLESS) == TRUE )
	{
		gObjRemoveBuffEffect(lpTargetObj, BUFFTYPE_BLESS);
	}

	if ( gObjCheckUsedBuffEffect(lpTargetObj, BUFFTYPE_BLESS_ENHANCEMENT_SKILL) == TRUE )
	{
		gObjRemoveBuffEffect(lpTargetObj, BUFFTYPE_BLESS_ENHANCEMENT_SKILL);
	}

	int iEffectValue = 0;

	g_LuaSkill.Call(lpObj->Class, "BlessStrengthener", "uu>i", lpObj, lpTargetObj, &iEffectValue);
	iEffectValue = (int)((float)iEffectValue + this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level));

	if ( g_CharacterStatInfo.GetAddStat(lpObj, 0, 2) + iEffectValue > g_MaxStrength || g_CharacterStatInfo.GetAddStat(lpObj, 1, 2) + iEffectValue > g_MaxAgility ||
		g_CharacterStatInfo.GetAddStat(lpObj, 2, 2) + iEffectValue > g_MaxVitality || g_CharacterStatInfo.GetAddStat(lpObj, 3, 2) + iEffectValue > g_MaxEnergy ||
		g_CharacterStatInfo.GetAddStat(lpObj, 4, 2) + iEffectValue > g_MaxCommand )
	{
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, FALSE);
		return;
	}

	if ( lpObj->m_PlayerData->m_btSetSkillBlessAdd != 0 )
	{
		iEffectValue += lpObj->m_PlayerData->m_btSetSkillBlessAdd;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_BLESS, EFFECTTYPE_ELF_BLESS, iEffectValue, 0, 0, MagicDamageC.GetSkillKeepTime(lpMagic->m_Skill));
	gObjCalCharacter.CalcCharacter(aTargetIndex);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 461 Blind (dump 140518F60): not on a friendly target; (total energy / 200 + 5) % of buff 144 (effect 78 of 50) for the skill keep
// time, the viewport of the target is rebuilt and one hit
void CMasterLevelSkillTreeSystem::MLS_SkillBlind(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( gObjUseSkill.IsFriendlyTarget(lpObj, lpTargetObj) == true )
	{
		return;
	}

	int iRate = (lpObj->m_PlayerData->Energy + lpObj->AddEnergy) / 200 + 5;	// dump: 1406A13C0 (energy, type 3)

	if ( rand() % 100 <= iRate )
	{
		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_BLIND_2, EFFECTTYPE_BLIND, 50, 0, 0, MagicDamageC.GetSkillKeepTime(lpMagic->m_Skill));
		gObjViewportListCreate(lpTargetObj->m_Index);
		gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 1, 0, FALSE, 0, 0);
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

void CMasterLevelSkillTreeSystem::MLS_SkillBloodHowling(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_BLOOD_HOWL, 0, 0, 0, 0, MagicDamageC.GetSkillKeepTime(lpMagic->m_Skill));
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenBloodHowling(LPOBJ lpObj, int aTargetIndex, CMagicInf* lpMagic)
{
	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if (lpTargetObj->Type != OBJ_USER)
	{
		return;
	}

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_BLOOD_HOWL_STR, 0, 0, 0, 0, MagicDamageC.GetSkillKeepTime(lpMagic->m_Skill));
	lpTargetObj->m_PlayerData->m_MPSkillOpt.iMpsIncDamageBloodHowling = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// 411 Multi-Shot Strengthener (dump 140519240): 5 frustum lines of the shot (as before); each live viewport object accepted by the
// area skill target check (dump 140514DD0, same as IsAreaSkillTarget 14059C120) gets a hit for each line that crosses it
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenMultiShot(int aIndex, CMagicInf *lpMagic, BYTE bAngle, int aTargetIndex)
{
	LPOBJECTSTRUCT lpObj = (LPOBJECTSTRUCT)&gObj[aIndex];

	this->MLS_SkillFrustrum3(aIndex, bAngle, 6.0f, 7.0f, 1.0f, 0);

	vec3_t p;
	Vector(0.f, 6.0f, 0.f, p);
	
	vec3_t Angle[4];
	float Matrix[3][4];
	vec3_t vLine[5];

	Vector(0.f, 0.f, 40.0f, Angle[0]);
	Vector(0.f, 0.f, 20.0f, Angle[1]);
	Vector(0.f, 0.f, 340.0f, Angle[2]);
	Vector(0.f, 0.f, 320.0f, Angle[3]);

	AngleMatrix(Angle[0], Matrix);
	VectorRotate(p, Matrix, vLine[0]);
	AngleMatrix(Angle[1], Matrix);
	VectorRotate(p, Matrix, vLine[1]);
	Vector(0.f, 6.0f, 0.f, vLine[2]);

	AngleMatrix(Angle[2], Matrix);
	VectorRotate(p, Matrix, vLine[3]);
	AngleMatrix(Angle[3], Matrix);
	VectorRotate(p, Matrix, vLine[4]);
	Vector(0.f, 0.f, (bAngle*360/(BYTE)255), Angle[0]);

	AngleMatrix((float*)Angle,Matrix);

	int vSkillLineX[5];
	int vSkillLineY[5];

	vec3_t vFrustrum[5];

	for(int i = 0; i < 5; i++)
	{
		VectorRotate(vLine[i], Matrix, vFrustrum[i]);
		vSkillLineX[i] = (int)vFrustrum[i][0]+lpObj->X;
		vSkillLineY[i] = (int)vFrustrum[i][1]+lpObj->Y;
	}

	for ( int count = 0; count < MAX_VIEWPORT; count++ )
	{
		if ( lpObj->VpPlayer2[count].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[count].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		for ( int i = 0; i < 5; i++ )
		{
			int nResult = ((vSkillLineX[i] - lpObj->X) * (lpTargetObj->Y - lpObj->Y)) - ((vSkillLineY[i] - lpObj->Y) * (lpTargetObj->X - lpObj->X));

			if ( SkillTestFrustrum(lpTargetObj->X, lpTargetObj->Y, aIndex) && nResult > -5 && nResult < 5 )
			{
				gObjAttack(lpObj, lpTargetObj, lpMagic, 1, 0, 0, FALSE, 0, 0);
			}
		}
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillHellBust(int aIndex, int aTargetIndex, CMagicInf *lpMagic)
{
	if ( aTargetIndex == 395 )
	{
		this->MLS_SkillHellBustStart(aIndex, lpMagic);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->m_PlayerData->SkillStrengthenHellFire2State == 0)
	{
		g_Log.Add("[%s][%s] [MLS] Nova skill didn't cast",lpObj->AccountID,lpObj->Name); //HermeX Fix
		return;
	}

	lpObj->m_PlayerData->SkillStrengthenHellFire2State = 0;
	int count = 0;
	lpObj->m_PlayerData->SkillStrengthenHellFire2Time = 0;

	LPOBJ lpTargetObj = &gObj[aTargetIndex];
	int DuelIndex = lpObj->m_iDuelUser;
	BOOL EnableAttack = FALSE;
	int tObjNum;

	while ( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if(tObjNum >= 0)
			{
				EnableAttack = 0;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0)
				{
					EnableAttack = 1;
				}
				else if(aTargetIndex == tObjNum || DuelIndex == tObjNum)
				{
					EnableAttack = 1;
				}

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->VpPlayer2[count].type != OBJ_NPC && gObj[tObjNum].MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
				{
					EnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if(gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0)
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if(gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex])==1)
					{
						EnableAttack = 1;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}

				if(EnableAttack != 0)
				{
					if(gObjCalDistance(lpObj,&gObj[tObjNum]) <= MagicDamageC.GetSkillDistance(lpMagic->m_Skill))
					{
						gObjAddAttackProcMsgSendDelay(lpObj,50,tObjNum,600,lpMagic->m_Skill,0);
					}
				}
			}
		}

		count++;
		if(count > MAX_VIEWPORT -1)
		{
			break;
		}
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj,lpMagic->m_Skill,lpObj->m_Index,1);
}

// S22 IGC.GameServer_R_dump.exe sub_140519AB0: QWORD millisecond charge clock; the395 request starts it but the result sends58 (140519B20).
// Main100613D consumes base58 as the Nova cast. Restoring the native result does not claim a separately demonstrated visual failure for395.
void CMasterLevelSkillTreeSystem::MLS_SkillHellBustStart(int aIndex, CMagicInf* lpMagic)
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

	if (lpObj->m_PlayerData->SkillStrengthenHellFire2State != 0)
	{
		g_Log.Add("[%s][%s] [MLS] Nova skill already casted", lpObj->AccountID, lpObj->Name);
		return;
	}

	lpObj->m_PlayerData->SkillStrengthenHellFire2Time = GetTickCount64();
	lpObj->m_PlayerData->SkillStrengthenHellFire2State = 1;
	lpObj->m_PlayerData->SkillStrengthenHellFire2Count = 0;

	GSProtocol.GCMagicAttackNumberSend(lpObj, AT_SKILL_EXPHELL_START, aIndex, 1);
}

void CMasterLevelSkillTreeSystem::MLS_SkillMasteryWizardMagicDefense(LPOBJ lpObj, CMagicInf *lpMagic, int aTargetIndex)
{
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if (lpTargetObj->Type != OBJ_USER)
	{
		return;
	}

	if ( lpObj->m_RecallMon != -1 )
	{
		return;
	}

	if ( lpObj->Class != CLASS_WIZARD && lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	if ( lpObj->PartyNumber != lpTargetObj->PartyNumber )
	{
		return;
	}

	double fDefenseValue = 0.0;
	double fSkillValidTime = 0.0;
	
	g_LuaSkill.CallSkill(lpObj->Class, lpMagic->m_Skill, "uu>dd", lpObj, &gObj[aTargetIndex], &fDefenseValue, &fSkillValidTime);
	
	fDefenseValue += this->GetBrandOfMasterSkillValue(lpObj, lpMagic->m_Skill, 2);
	fSkillValidTime += this->GetBrandOfMasterSkillValue(lpObj, lpMagic->m_Skill, 1);

	lpTargetObj->m_PlayerData->m_MPSkillOpt.iMpsMasManaRate_Wizard = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MELEE_DEFENSE_INC_STR, EFFECTTYPE_IMPROVE_MELEE_DEFENSE, fDefenseValue, EFFECTTYPE_MELEE_DEFENSE_DOWN_MANA, g_SkillAdditionInfo.GetSoulBarrierManaRate_Level(lpMagic->m_Skill), fSkillValidTime);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
}

// Flame Strike Strengthener (dump 14051AB80): the frustum 2 / 4 / 5 in the caster direction, the live area targets of the master
// IsAreaSkillTarget (viewport slot) inside it and within the skill distance get 2 hits, the first 8 surely and the rest at 50%
void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenFlameStrike(int aIndex, CMagicInf *lpMagic, BYTE bAngle, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	this->MLS_SkillFrustrum3(aIndex, bAngle, 2.0, 4.0, 5.0, 0.0);

	int HitCount = 0;

	for (int count = 0; count < MAX_VIEWPORT; count++)
	{
		if ( lpObj->VpPlayer2[count].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[count].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( SkillTestFrustrum(gObj[tObjNum].X, gObj[tObjNum].Y, aIndex) == FALSE ||
			gObjCalDistance(lpObj, &gObj[tObjNum]) > MagicDamageC.GetSkillDistance(lpMagic->m_Skill) )
		{
			continue;
		}

		if ( HitCount < 8 || (rand() & 1) != 0 )	// 14051ACA6
		{
			gObjAttack(lpObj, &gObj[tObjNum], lpMagic, 1, 0, 0, 0, 0, 0);
			gObjAttack(lpObj, &gObj[tObjNum], lpMagic, 1, 0, 0, 0, 0, 0);
		}

		HitCount++;
	}
}

// Gigantic Storm Strengthener (dump 14051AD60): with (x, y) within the skill distance of the caster, the live area targets of the
// master IsAreaSkillTarget within that distance of (x, y) count; the first 8 surely, then at 50%, none after 12: 2 delayed hits
// (64, 400 ms, hit 1 / 2)
void CMasterLevelSkillTreeSystem::MLS_SkillGiganticStorm(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iDistance = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);
	int nHitCount = 0;

	if ( this->MLS_CalDistance(lpObj->X, lpObj->Y, x, y) > iDistance )
	{
		return;
	}

	for (int count = 0; count < MAX_VIEWPORT; count++)
	{
		if ( lpObj->VpPlayer2[count].state == 0 )
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[count].number;

		if ( tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false )
		{
			continue;
		}

		if ( gObj[tObjNum].X < x - iDistance || gObj[tObjNum].X > x + iDistance || gObj[tObjNum].Y < y - iDistance || gObj[tObjNum].Y > y + iDistance )
		{
			continue;
		}

		nHitCount++;
		gObj[tObjNum].lpAttackObj = lpObj;

		BOOL bAttack = (nHitCount <= 8) ? TRUE : rand() % 2;	// 14051AEA5

		if ( nHitCount > 12 )
		{
			bAttack = FALSE;
		}

		if ( bAttack != FALSE )
		{
			for (int i = 0; i < 2; i++)
			{
				gObjAddAttackProcMsgSendDelay(lpObj, 64, tObjNum, 400, lpMagic->m_Skill, 0, i, 2);
			}
		}
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillMasteryDefenseDown(int aIndex, int aTargetIndex, CMagicInf *lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpObj->Class != CLASS_MAGUMSA )
	{
		return;
	}

	if ( ObjectMaxRange(aTargetIndex) == false )
	{
		return;
	}

	if ( g_MapAttr.GetPvPState(lpTargetObj->MapNumber) == 1 && lpTargetObj->Type == OBJ_USER )	// dump 14051AFAF
	{
		return;
	}

	if ( gObjUseSkill.IsFriendlyTarget(lpObj, lpTargetObj) == true )	// 14051AFD0
	{
		return;
	}

	float fDownValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpMagic->m_Skill), lpMagic->m_Level);

	if ( retCalcSkillResistance(lpTargetObj, 1) )
	{
		gObjAddBuffEffect(lpTargetObj, BUFFTYPE_DECREASE_DEFENSE_RATE, EFFECTTYPE_DECREASE_DEFENSE, fDownValue, 0, 0, 10);
		GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, TRUE);
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillFrustrum3(int aIndex, BYTE bAngle, float tx1, float ty1, float tx2, float ty2)
{
	LPOBJECTSTRUCT lpObj = (LPOBJECTSTRUCT)&gObj[aIndex];

	vec3_t p[4];
	Vector(-tx1 , ty1, 0.f,p[0]);
	Vector( tx1 , ty1, 0.f,p[1]);
	Vector( tx2, ty2, 0.f,p[2]);
	Vector(-tx2, ty2, 0.f,p[3]);

	vec3_t Angle;
	Vector(0.f,0.f,bAngle*360/(BYTE)255,Angle);

	float Matrix[3][4];
	vec3_t vFrustrum[4];
	
	AngleMatrix(Angle,Matrix);

	for(int i = 0; i < 4; i++)
	{
		VectorRotate(p[i],Matrix,vFrustrum[i]);

		lpObj->fSkillFrustrumX[i] = (int)vFrustrum[i][0] + lpObj->X;
		lpObj->fSkillFrustrumY[i] = (int)vFrustrum[i][1] + lpObj->Y;
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenElectricSpark(int aIndex, CMagicInf* lpMagic, BYTE x, BYTE y, BYTE TargetPos, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	int TargePosx = lpObj->X - (8 - (TargetPos & 15));
	int TargePosy = lpObj->Y - (8 - ((TargetPos & 240) >> 4));

	int tObjNum;
	int count = 0;
	int DuelIndex = lpObj->m_iDuelUser;
	int iangle = this->MLS_GetAngle(lpObj->X,lpObj->Y,TargePosx,TargePosy);
	int delaytime;
	int Hit = 0;
	int EnableAttack;

	while ( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if(tObjNum >= 0)
			{
				EnableAttack = 0;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0)
				{
					EnableAttack = 1;
				}
				else if(tObjNum == aTargetIndex || DuelIndex == tObjNum)
				{
					EnableAttack = 1;
				}

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->VpPlayer2[count].type != OBJ_NPC && gObj[tObjNum].MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
				{
					EnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if(gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0)
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if(gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex])==1)
					{
						EnableAttack = 1;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}
				if(EnableAttack != 0)
				{
					if(SkillElectricSparkHitBox.HitCheck(iangle,gObj[aIndex].X,gObj[aIndex].Y,gObj[tObjNum].X,gObj[tObjNum].Y))
					{
						delaytime = 500;
						Hit = 1;

						gObjAddAttackProcMsgSendDelay(lpObj,50,tObjNum,delaytime,lpMagic->m_Skill,0);
					}
				}
			}
		}

		count++;
		if(count > MAX_VIEWPORT -1)
		{
			break;
		}
	}

	if(Hit != 0)
	{
		DecPartyMemberHPandMP(lpObj);
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillStrengthenchaoticDesair(int aIndex, CMagicInf* lpMagic, BYTE bAngle, int aTargetIndex)
{
	LPOBJECTSTRUCT lpObj = (LPOBJECTSTRUCT)&gObj[aIndex];

	int skillSuccess = 1;
	
	this->MLS_SkillFrustrum3(aIndex, bAngle, 1.5f, 6.0f, 1.5f, 0);

	int tObjNum;
	int count = 0;
	int HitCount = 0;
	BOOL bAttack;
	int DuelIndex = lpObj->m_iDuelUser;
	BOOL EnableAttack;

	while( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;
			if(tObjNum >= 0)
			{
				EnableAttack = FALSE;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0)
				{
					EnableAttack = TRUE;
				}
				else if(tObjNum == aTargetIndex || DuelIndex == tObjNum )
				{
					EnableAttack = TRUE;
				}

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->VpPlayer2[count].type != OBJ_NPC && gObj[tObjNum].MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
				{
					EnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if( gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0 )
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if( gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex]) == TRUE )
					{
						EnableAttack = TRUE;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}

				if( EnableAttack )
				{
					if( SkillTestFrustrum(gObj[tObjNum].X,gObj[tObjNum].Y,aIndex) )
					{
						bAttack = FALSE;

						if(HitCount >= 8)
						{
							if(rand()%2)
							{
								bAttack = TRUE;
							}
						}
						else bAttack = TRUE;

						if( bAttack )
						{
							gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 200, lpMagic->m_Skill, 0);
						}

						if(ObjectMaxRange(aTargetIndex) == true && tObjNum == aTargetIndex)
						{
							gObjAddAttackProcMsgSendDelay(lpObj, 50, tObjNum, 300, lpMagic->m_Skill, 0);
						}

						HitCount++;						
					}					
				}
			}
		}

		count++;
		if(count > MAX_VIEWPORT -1)	break;
	}
}

bool CMasterLevelSkillTreeSystem::MLS_WeaponSkillDel(LPOBJ lpObj, WORD aSkill, BYTE Level)
{
	for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
	{
		if ( lpObj->Magic[iCount].IsMagic() == TRUE )
		{
			if ( this->CheckMasterLevelSkill(lpObj->Magic[iCount].m_Skill) )
			{
				int iBaseMLS = this->GetBaseMasterLevelSkill(lpObj->Magic[iCount].m_Skill);

				if ( iBaseMLS > 0 )
				{
					int BrandSkill = MagicDamageC.GetNormalBrandOfSkill(iBaseMLS);

					if ( aSkill == BrandSkill )
					{
						if ( MagicDamageC.IsItemAttachedSkill(BrandSkill) && this->IsExistMLSBasedSkill(lpObj, iBaseMLS) == false )
						{
							GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, iCount, lpObj->Magic[iCount].m_Skill, lpObj->Magic[iCount].m_Level, 0, 0);
							return true;
						}
					}
				}
			}
		}
	}

	return false;
}

bool CMasterLevelSkillTreeSystem::MLS_WeaponSkillAdd(LPOBJ lpObj, WORD aSkill, BYTE Level)
{
	for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
	{
		if ( lpObj->Magic[iCount].IsMagic() == TRUE )
		{
			if ( this->CheckMasterLevelSkill(lpObj->Magic[iCount].m_Skill) )
			{
				int iBaseMLS = this->GetBaseMasterLevelSkill(lpObj->Magic[iCount].m_Skill);

				if ( iBaseMLS > 0 )
				{
					if ( aSkill == MagicDamageC.GetNormalBrandOfSkill(iBaseMLS) &&
						!this->IsExistMLSBasedSkill(lpObj, iBaseMLS) )
					{
						GSProtocol.GCMagicListOneSend(lpObj->m_Index, iCount, lpObj->Magic[iCount].m_Skill, lpObj->Magic[iCount].m_Level, 0, 0);
						return true;
					}
				}
			}
		}
	}

	return false;
}

BOOL CMasterLevelSkillTreeSystem::CheckUsableWeaponSkill(LPOBJ lpObj, int nCount)
{
	if ( !this->CheckMasterLevelSkill(lpObj->Magic[nCount].m_Skill) )
	{
		return TRUE;
	}

	int iBaseMLS = this->GetBaseMasterLevelSkill(lpObj->Magic[nCount].m_Skill);

	if ( iBaseMLS <= 0 )
	{
		return TRUE;
	}

	if ( MagicDamageC.GetSkillUseType(iBaseMLS) != 4 )
	{
		return TRUE;
	}

	int BrandOfSkill = MagicDamageC.GetNormalBrandOfSkill(iBaseMLS);

	if ( MagicDamageC.IsItemAttachedSkill(lpObj->Magic[nCount].m_Skill) == false )
	{
		return TRUE;
	}

	if ( lpObj->pInventory[1].IsItem() == TRUE && lpObj->pInventory[1].m_Special[0] == BrandOfSkill )
	{
		return TRUE;
	}

	if ( lpObj->pInventory[0].IsItem() == TRUE && lpObj->pInventory[0].m_Special[0] == BrandOfSkill )
	{
		return TRUE;
	}

	return FALSE;

}

void CMasterLevelSkillTreeSystem::MLS_SkillSleep(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];
	int result = 0;
	int tObjNum;
	int count = 0;
	int DuelIndex;
	BOOL bEnableAttack;

	GSProtocol.GCMagicAttackNumberSend(lpObj,lpMagic->m_Skill,aTargetIndex,1);

	DuelIndex = lpObj->m_iDuelUser;

	while( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if(tObjNum >= 0)
			{
				bEnableAttack = FALSE;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0)
				{
					bEnableAttack = TRUE;
				}
				else if(tObjNum == aTargetIndex && DuelIndex == tObjNum)
				{
					bEnableAttack = TRUE;
				}
				else if (CC_MAP_RANGE(lpObj->MapNumber) != FALSE || IT_MAP_RANGE(lpObj->MapNumber) != FALSE || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
				{
					bEnableAttack = TRUE;
				}

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpObj->VpPlayer2[count].type != OBJ_NPC && gObj[tObjNum].MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
				{
					bEnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if(gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0)
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if(gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex])==TRUE)
					{
						bEnableAttack = TRUE;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						bEnableAttack = TRUE;
					}
				}

				if(bEnableAttack != FALSE)
				{
					if(tObjNum == aTargetIndex)
					{
						if(gCheckSkillDistance(aIndex, aTargetIndex, lpMagic->m_Skill) != FALSE)
						{
							gObjAttack(lpObj,&gObj[aTargetIndex],lpMagic,1,0,0,0,0,0);
							break;
						}
					}
				}
			}
		}

		count++;
			
		if(count > MAX_VIEWPORT -1)
		{
			break;
		}
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillChainLightning(int aIndex, int aTargetIndex, CMagicInf *lpMagic)
{
	if( ObjectMaxRange(aIndex) == false )	return;
	if( ObjectMaxRange(aTargetIndex) == false )	return;

	LPOBJECTSTRUCT lpObj = (LPOBJECTSTRUCT)&gObj[aIndex];
	LPOBJECTSTRUCT lpTargetObj = (LPOBJECTSTRUCT)&gObj[aTargetIndex];

	int tObjNum;
	int count = 0;
	int nChainTarget[3] = {-1, -1, -1};
	int DuelIndex;
	BOOL EnableAttack;

	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aTargetIndex, 1);

	DuelIndex = lpObj->m_iDuelUser;

	if(gCheckSkillDistance(aIndex, aTargetIndex, lpMagic->m_Skill) == FALSE)
	{
		return;
	}

	nChainTarget[0] = aTargetIndex;

	while ( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if(tObjNum >= 0)
			{
				EnableAttack = FALSE;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0	&& ((gObj[tObjNum].Class < 100 || gObj[tObjNum].Class > 110) || gObj[tObjNum].Class != 689) )
				{
					EnableAttack = TRUE;
				}

				else if(tObjNum == aTargetIndex || DuelIndex == tObjNum)
				{
					EnableAttack = TRUE;
				}

				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if(gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0)
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if(gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex]) == TRUE)
					{
						EnableAttack = TRUE;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}

				if( EnableAttack )
				{
					if( gObj[tObjNum].X >= lpTargetObj->X-1 && gObj[tObjNum].X <= lpTargetObj->X+1 && 
						gObj[tObjNum].Y >= lpTargetObj->Y-1 && gObj[tObjNum].Y <= lpTargetObj->Y+1 && 
						gObj[tObjNum].Type == OBJ_MONSTER)
                    {
                        nChainTarget[1] = tObjNum;
                        if(nChainTarget[2] != -1)	break;
                    }
					else if( gObj[tObjNum].X >= lpTargetObj->X-2 && gObj[tObjNum].X <= lpTargetObj->X+2 && 
							 gObj[tObjNum].Y >= lpTargetObj->Y-2 && gObj[tObjNum].Y <= lpTargetObj->Y+2 && 
							 gObj[tObjNum].Type == OBJ_MONSTER)
                    {
                        nChainTarget[2] = tObjNum;
                        if(nChainTarget[1] != -1)	break;
                    }
				}
			}
		}
		count++;
		if(count > MAX_VIEWPORT-1)	break;
	}

	if(nChainTarget[2] == -1)
	{
		nChainTarget[2] = nChainTarget[1];
	}

	if(nChainTarget[1] == -1)
	{
		nChainTarget[1] = nChainTarget[0];
		nChainTarget[2] = nChainTarget[1];
	}

	int nOffSet = 0;

	PMSG_CHAIN_MAGIC pMsg;
	pMsg.MagicNumberH = HIBYTE(lpMagic->m_Skill);
	pMsg.MagicNumberL = LOBYTE(lpMagic->m_Skill);
	pMsg.wUserIndex = aIndex;
	pMsg.nCount = 3;
	nOffSet += sizeof(pMsg);

	BYTE SendByte[256];

	PMSG_CHAIN_MAGIC_OBJECT	pMagicObj;

	for(int n = 0; n<3; n++)
	{
		pMagicObj.nTargetIndex = nChainTarget[n];
		memcpy(&SendByte[nOffSet], &pMagicObj, sizeof(PMSG_CHAIN_MAGIC_OBJECT));
		nOffSet += sizeof(PMSG_CHAIN_MAGIC_OBJECT);
	}

	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x0A, nOffSet);

	memcpy(SendByte, &pMsg, sizeof(pMsg));

    if(lpObj->Type == OBJ_USER)
        IOCP.DataSend(lpObj->m_Index, SendByte, pMsg.h.size);

    GSProtocol.MsgSendV2(lpObj, SendByte, pMsg.h.size);

    for(int n = 0; n<3; n++)
    {
        gObjAddAttackProcMsgSendDelay(lpObj, 50, nChainTarget[n], (n*200)+200, lpMagic->m_Skill, n+1);
    }
}

void CMasterLevelSkillTreeSystem::MLS_SkillLightningShock(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	LPOBJ lpObj = &gObj[aIndex];

	BOOL EnableAttack;

	for (int n = 0; n < MAX_VIEWPORT; n++)
	{
		EnableAttack = FALSE;

		if (lpObj->VpPlayer2[n].state <= 0)
		{
			continue;
		}

		int index = lpObj->VpPlayer2[n].number;

		if (gObj[index].Type == OBJ_MONSTER && gObj[index].m_RecallMon < 0)
		{
			EnableAttack = TRUE;
		}

		if (gObj[aIndex].Type == OBJ_MONSTER && gObj[index].Type == OBJ_USER) // DoppelGanger Fix
		{
			EnableAttack = TRUE;
		}

		if (aTargetIndex == index || index == lpObj->m_iDuelUser)
		{
			EnableAttack = TRUE;
		}

		if (CC_MAP_RANGE(lpObj->MapNumber) || IT_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
		{
			EnableAttack = TRUE;
		}

		else if (g_ArcaBattle.IsArcaBattleServer() == TRUE)
		{
			EnableAttack = TRUE;
		}

		else if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
		{
			if (gObj[index].Type != OBJ_NPC &&
				gObj[index].MapNumber == MAP_INDEX_CASTLESIEGE &&
				g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
			{
				EnableAttack = TRUE;
			}
		}

		int summon = aIndex;

		if (gObj[aIndex].Type == OBJ_MONSTER && gObj[aIndex].m_RecallMon >= 0)
		{
			summon = gObj[aIndex].m_RecallMon;
		}

		if (gObjTargetGuildWarCheck(&gObj[summon], lpObj) != 0)
		{
			EnableAttack = TRUE;
		}

		if ( gObj[index].Class >= 678 && gObj[index].Class <= 680 )
		{
			EnableAttack = TRUE;
		}

		if (gObjCalDistance(lpObj, &gObj[index]) <= 6 && EnableAttack == TRUE)
		{
			gObjAddAttackProcMsgSendDelay(lpObj, 50, index, 300, lpMagic->m_Skill, 0);
		}
	}
}

void CMasterLevelSkillTreeSystem::MLS_SkillDrainLife(int aIndex, int aTargetIndex, CMagicInf* lpMagic)
{
	if(ObjectMaxRange(aTargetIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	int tObjNum;
	int count = 0;

	GSProtocol.GCMagicAttackNumberSend(lpObj,lpMagic->m_Skill,aTargetIndex,1);

	int DuelIndex = lpObj->m_iDuelUser;
	BOOL EnableAttack;

	while ( true )
	{
		if(lpObj->VpPlayer2[count].state != 0)
		{
			tObjNum = lpObj->VpPlayer2[count].number;

			if(tObjNum >= 0)
			{
				EnableAttack = 0;

				if(lpObj->VpPlayer2[count].type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon < 0)
				{
					EnableAttack = 1;
				}
				else if(tObjNum == aTargetIndex || DuelIndex == tObjNum)
				{
					EnableAttack = 1;
				}
				else
				{
					int CallMonIndex = gObj[tObjNum].m_Index;

					if(gObj[tObjNum].Type == OBJ_MONSTER && gObj[tObjNum].m_RecallMon >= 0)
					{
						CallMonIndex = gObj[gObj[tObjNum].m_RecallMon].m_Index;
					}

					if(gObjTargetGuildWarCheck(lpObj,&gObj[CallMonIndex])==1)
					{
						EnableAttack = 1;
					}

					if ( gObj[tObjNum].Class >= 678 && gObj[tObjNum].Class <= 680 )
					{
						EnableAttack = TRUE;
					}
				}

				if(EnableAttack != 0)
				{
					if(tObjNum == aTargetIndex)
					{
						if(gCheckSkillDistance(aIndex, aTargetIndex, lpMagic->m_Skill) != FALSE)
						{
							gObjAddAttackProcMsgSendDelay(lpObj,50,tObjNum,700,lpMagic->m_Skill,0);
							break;
						}
					}
				}
			}
		}

		count++;
		if(count > MAX_VIEWPORT -1)
		{
			break;
		}
	}
}

// End of MLS functions ( Skills )

int CMasterLevelSkillTreeSystem::GetRequireMLPoint(int iClass, int iSkill)
{
	if ( iClass < 0 || iClass >= MAX_TYPE_PLAYER )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetRequireMLPoint - Invalid Class Code  : %d", iClass);
		return -1;
	}

	if ( iSkill < 0 || iSkill > MAX_SKILL - 1 )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetRequireMLPoint - Invalid Skill Code  : %d", iSkill);
		return -1;
	}
	
	for ( int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++ )
	{
		for ( int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++ )
		{
			for ( int iPos = 0; iPos < MAX_SKILL_POS; iPos++ )
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_byConsumePoint;
				}
			}
		}
	}

	return -1;
}

// dump 14051CA30: the SkillTreeData ValueType of the skill in the class tree, 0 when it is not there
BYTE CMasterLevelSkillTreeSystem::GetSkillValueType(int iClass, int iSkill)
{
	if ( iClass < 0 || iClass >= MAX_TYPE_PLAYER )	// the dump indexes the table without a check
	{
		return 0;
	}

	for ( int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++ )
	{
		for ( int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++ )
		{
			for ( int iPos = 0; iPos < MAX_SKILL_POS; iPos++ )
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_btValueType;
				}
			}
		}
	}

	return 0;
}

int CMasterLevelSkillTreeSystem::GetMaxPointOfMasterSkill(int iClass, int iSkill)
{
	if ( iClass < 0 || iClass >= MAX_TYPE_PLAYER )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMaxPointOfMasterSkill - Invalid Class Code  : %d", iClass);
		return -1;
	}

	if ( iSkill < 0 || iSkill > MAX_SKILL - 1 )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMaxPointOfMasterSkill - Invalid Skill Code  : %d", iSkill);
		return -1;
	}
	
	for (int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++)
	{
		for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
		{
			for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_byMaxPoint;
				}
			}
		}
	}

	return -1;
}

float CMasterLevelSkillTreeSystem::GetMasterSkillValue(int iType, int iPoint)
{
	// dump 14051C2E0: a point over the max skill level logs, point 0 and type 0 give 0. Original defect guarded: the dump accepts
	// type 450 (> 0x1C2) on its 450 entry table, a read past the end
	if ( iPoint < 0 || iPoint > this->GetMaxMasterSkillLevel() )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMasterSkillValue - Invalid Point : %d", iPoint);
		return 0.0;
	}

	if ( iPoint == 0 )
	{
		return 0.0;
	}

	if ( iType < 0 || iType >= MAX_MASTER_SKILL_TYPE )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMasterSkillValue - Invalid Type : %d", iType);
		return 0.0;
	}

	if ( iType == 0 )
	{
		return 0.0;
	}

	return this->m_MLSValueTable[iType].fValueTable[iPoint];
}

// dump 14051FAE0: S22 multiplier of the mana / AG cost of a master skill, 1 + 0.5 % per skill level (no value table, no range check)
double CMasterLevelSkillTreeSystem::GetMasterSkillManaIncRate(int iPoint)
{
	return iPoint * 0.005 + 1.0;
}

float CMasterLevelSkillTreeSystem::GetBrandOfMasterSkillValue(LPOBJ lpObj, int iSkill, int iStep)
{
	int nStep = iStep;
	int nPrevSkill = iSkill;
	int nSkill = iSkill;

	while ( nStep && nPrevSkill )
	{
		WORD nBrandOfSkill = MagicDamageC.GetBrandOfSkill(nSkill);
		nPrevSkill = nBrandOfSkill;
		nSkill = nBrandOfSkill;
		nStep--;
	}

	if ( this->CheckMasterLevelSkill(nSkill) )
	{
		for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
		{
			if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == nSkill )
			{
				return this->GetMasterSkillValue(MagicDamageC.SkillGet(nSkill), lpObj->Magic[iCount].m_Level);
			}
		}
	}

	return 0.0;
}

int CMasterLevelSkillTreeSystem::CheckPreviousRankSkill(LPOBJ lpObj, int iSkill, int iLevel)
{
	if ( iSkill < 0 || iSkill > MAX_SKILL - 1 )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] CheckPreviousRankSkill - Invalid Skill Code  : %d", iSkill);
		return -1;
	}

	int nTreeKind = -1;
	int nRank = MagicDamageC.GetSkillRank(iSkill) -1;

	if ( nRank < 1 )
	{
		return 1;
	}
	
	int iClass = lpObj->Class;

	for (int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++)
	{
		for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
		{
			for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					nTreeKind = iTreeKind;
					break;
				}
			}
		}
	}

	int nPoint = 0;
	nRank--;
	
	for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
	{
		for ( int i=0; i<lpObj->m_iMagicSize; i++ )
		{
			if ( lpObj->Magic[i].IsMagic() == TRUE &&
				this->CheckMasterLevelSkill(lpObj->Magic[i].m_Skill) == true )
			{
				if ( lpObj->Magic[i].m_Skill == this->m_MLSTable[iClass].iAbility[nTreeKind].iElement[nRank][iPos].m_dwSkillID )
				{
					nPoint |= lpObj->Magic[i].m_Level;
				}
			}
		}
	}

	return nPoint >= 10;
}

int CMasterLevelSkillTreeSystem::CheckSkillLevel(LPOBJ lpObj, int iSkill)
{
	for ( int i=0; i<lpObj->m_iMagicSize; i++ )
	{
		if ( lpObj->Magic[i].IsMagic() == TRUE && lpObj->Magic[i].m_Skill == iSkill )
		{
			return lpObj->Magic[i].m_Level;
		}
	}

	return 0;
}

int CMasterLevelSkillTreeSystem::GetMasterSkillUIIndex(int iClass, int iSkill)
{
	if ( iClass < 0 || iClass >= MAX_TYPE_PLAYER )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMasterSkillUIIndex - Invalid Class Code  : %d", iClass);
		return -1;
	}

	if ( iSkill < 0 || iSkill > MAX_SKILL - 1 )
	{
		g_Log.Add("[MasterLevelSkillTreeSystem] GetMasterSkillUIIndex - Invalid Skill Code  : %d", iSkill);
		return -1;
	}
	
	for (int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++)
	{
		for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
		{
			for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwIndex;
				}
			}
		}
	}

	return -1;
}

int CMasterLevelSkillTreeSystem::GetParentSkill1(int iClass, int iSkill)
{
	for (int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++)
	{
		for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
		{
			for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwParentSkill1;
				}
			}
		}
	}

	return 0;
}

int CMasterLevelSkillTreeSystem::GetParentSkill2(int iClass, int iSkill)
{
	for (int iTreeKind = 0; iTreeKind < MAX_TREE_TYPE; iTreeKind++)
	{
		for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
		{
			for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
			{
				if ( this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill )
				{
					return this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwParentSkill2;
				}
			}
		}
	}

	return 0;
}

// S22 - dump 14051CB00: the weapon passives of the equipped kind take the value of the learned master skill (the short
// sword ones (783 / 784) are set by CalcPassiveSkillData only). Like the dump, a found two-handed sword (352), one-handed
// sword (353) or two-handed staff (401) mastery ends the search of that kind
bool CMasterLevelSkillTreeSystem::SetPassiveFromSkill(LPOBJ lpObj, int iSkill, float & fValue)
{
	for ( int iCount = 0; iCount < lpObj->m_iMagicSize; iCount++ )
	{
		if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == iSkill )
		{
			fValue = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
			return true;
		}
	}

	return false;
}

void CMasterLevelSkillTreeSystem::SetItemMLPassiveSkill(LPOBJ lpObj, int iType)
{
	switch ( iType )
	{
		case ITEM_TWOHAND_SWORD:
			this->SetPassiveFromSkill(lpObj, 348, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandSwordAddDamage);
			if ( this->SetPassiveFromSkill(lpObj, 352, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsPvPAttack) == true )
			{
				return;
			}
			this->SetPassiveFromSkill(lpObj, 871, lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandSword2AddDamage);
			this->SetPassiveFromSkill(lpObj, 873, lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandSword2Mastery);
			break;
		case ITEM_ONEHAND_SWORD:
			this->SetPassiveFromSkill(lpObj, 349, lpObj->m_PlayerData->m_MPSkillOpt.iMpsSwordAddDamage);
			if ( this->SetPassiveFromSkill(lpObj, 353, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddAttackSpeed) == true )
			{
				return;
			}
			this->SetPassiveFromSkill(lpObj, 892, lpObj->m_PlayerData->m_MPSkillOpt.fMpsBladeAddDamage);
			this->SetPassiveFromSkill(lpObj, 893, lpObj->m_PlayerData->m_MPSkillOpt.fMpsBladeMastery);
			break;
		case ITEM_MACE:
			this->SetPassiveFromSkill(lpObj, 350, lpObj->m_PlayerData->m_MPSkillOpt.iMpsScultAddDamage);
			this->SetPassiveFromSkill(lpObj, 354, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddSturn);
			break;
		case ITEM_SPEAR:
			this->SetPassiveFromSkill(lpObj, 351, lpObj->m_PlayerData->m_MPSkillOpt.iMpsSpearAddDamage);
			this->SetPassiveFromSkill(lpObj, 355, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddDoubleDamage);
			break;
		case ITEM_ONEHAND_STAFF:
			this->SetPassiveFromSkill(lpObj, 397, lpObj->m_PlayerData->m_MPSkillOpt.iMpsStaffMagicPower);
			this->SetPassiveFromSkill(lpObj, 400, lpObj->m_PlayerData->m_MPSkillOpt.iMpsStaffAttackSpeed);
			break;
		case ITEM_TWOHAND_STAFF:
			this->SetPassiveFromSkill(lpObj, 398, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsMagicPower);
			if ( this->SetPassiveFromSkill(lpObj, 401, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsStaffManAttack) == true )
			{
				return;
			}
			this->SetPassiveFromSkill(lpObj, 872, lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandStaff2MagicPower);
			this->SetPassiveFromSkill(lpObj, 874, lpObj->m_PlayerData->m_MPSkillOpt.fMpsTwoHandStaff2Mastery);
			break;
		case ITEM_SHIELD:
			// the first strengthener the character has, then the first mastery
			if ( this->SetPassiveFromSkill(lpObj, 399, lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncShield) == false &&
				 this->SetPassiveFromSkill(lpObj, 437, lpObj->m_PlayerData->m_MPSkillOpt.iMpsElfAddShield) == false &&
				 this->SetPassiveFromSkill(lpObj, 528, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddShieldDefense) == false )
			{
				this->SetPassiveFromSkill(lpObj, 704, lpObj->m_PlayerData->m_MPSkillOpt.fMpsShieldPowUp_GL);
			}

			if ( this->SetPassiveFromSkill(lpObj, 402, lpObj->m_PlayerData->m_MPSkillOpt.iMpsShieldBlockRate) == false &&
				 this->SetPassiveFromSkill(lpObj, 440, lpObj->m_PlayerData->m_MPSkillOpt.iMpsElfShieldBlockRate) == false &&
				 this->SetPassiveFromSkill(lpObj, 532, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddShieldBlockingRage) == false )
			{
				this->SetPassiveFromSkill(lpObj, 707, lpObj->m_PlayerData->m_MPSkillOpt.fMpsShieldMastery_GL);
			}
			break;
		case ITEM_BOW:
			this->SetPassiveFromSkill(lpObj, 435, lpObj->m_PlayerData->m_MPSkillOpt.iMpsBowAddDamage);
			this->SetPassiveFromSkill(lpObj, 438, lpObj->m_PlayerData->m_MPSkillOpt.iMpsBowAddAttackSpeed);
			break;
		case ITEM_CROSSBOW:
			this->SetPassiveFromSkill(lpObj, 436, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsBowAddDamage);
			this->SetPassiveFromSkill(lpObj, 439, lpObj->m_PlayerData->m_MPSkillOpt.iMpsTwoHandsBowManAttack);
			break;
		case ITEM_SUMMONER_STAFF:
			this->SetPassiveFromSkill(lpObj, 465, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddMagicPowerStick);
			this->SetPassiveFromSkill(lpObj, 467, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddManAttackStick);
			break;
		case ITEM_SUMMONER_BOOK:
			this->SetPassiveFromSkill(lpObj, 466, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddCurseMagicBook);
			this->SetPassiveFromSkill(lpObj, 468, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddAttackSpeedMagicBook);
			break;
		case ITEM_DARKLORD_SCEPTER:
			this->SetPassiveFromSkill(lpObj, 527, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddCeptorDamage);
			this->SetPassiveFromSkill(lpObj, 529, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddPetAttack);
			this->SetPassiveFromSkill(lpObj, 531, lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncCeptorManAttack);
			this->SetPassiveFromSkill(lpObj, 533, lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddControlAttack);
			break;
		case ITEM_RAGEFIGHTER_WEAPON:
			this->SetPassiveFromSkill(lpObj, 568, lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonkWeaponDamage);
			this->SetPassiveFromSkill(lpObj, 571, lpObj->m_PlayerData->m_MPSkillOpt.iMpsMonkDoubleDamage);
			break;
		case ITEM_RUNE_MACE:
			this->SetPassiveFromSkill(lpObj, 752, lpObj->m_PlayerData->m_MPSkillOpt.fMpsRuneMaceMagicPower);
			this->SetPassiveFromSkill(lpObj, 753, lpObj->m_PlayerData->m_MPSkillOpt.fMpsRuneMaceMastery);
			break;
		case ITEM_MAGIC_GUN:
			this->SetPassiveFromSkill(lpObj, 831, lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicGunAddDamage);
			this->SetPassiveFromSkill(lpObj, 832, lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicGunMastery);
			break;
		case ITEM_MAGIC_BOOK:
			this->SetPassiveFromSkill(lpObj, 859, lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicBookAttackSpeed);
			this->SetPassiveFromSkill(lpObj, 860, lpObj->m_PlayerData->m_MPSkillOpt.fMpsMagicBookMastery);
			break;
		case ITEM_ORB:
			this->SetPassiveFromSkill(lpObj, 864, lpObj->m_PlayerData->m_MPSkillOpt.fMpsOrbMagicPower);
			this->SetPassiveFromSkill(lpObj, 875, lpObj->m_PlayerData->m_MPSkillOpt.fMpsOrbMastery);
			break;
		case ITEM_ELIXIR:
			this->SetPassiveFromSkill(lpObj, 909, lpObj->m_PlayerData->m_MPSkillOpt.fMpsElixirAttackSpeed);
			this->SetPassiveFromSkill(lpObj, 910, lpObj->m_PlayerData->m_MPSkillOpt.fMpsElixirMastery);
			break;
		case ITEM_WAND:
			this->SetPassiveFromSkill(lpObj, 907, lpObj->m_PlayerData->m_MPSkillOpt.fMpsWandMagicPower);
			break;
		case ITEM_HAMMER:
			this->SetPassiveFromSkill(lpObj, 926, lpObj->m_PlayerData->m_MPSkillOpt.fMpsHammerAddDamage);
			this->SetPassiveFromSkill(lpObj, 927, lpObj->m_PlayerData->m_MPSkillOpt.fMpsHammerMastery);
			break;
	}
}

void CMasterLevelSkillTreeSystem::SetPetItemMLPassiveSkill(LPOBJ lpObj, int iType)
{
	if ( iType == ITEMGET(13,4) )
	{
		for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
		{
			if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 510 )
			{
				lpObj->m_PlayerData->m_MPSkillOpt.iMpsIncDarkHorseDefense = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
				return;
			}
		}
	}
}

void CMasterLevelSkillTreeSystem::SetWingMLPassiveSkill(LPOBJ lpObj, int iType)
{
	switch ( iType )
	{
		case ITEMGET(12,36):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 324 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,37):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 377 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,38):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 412 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,39):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 478 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,40):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 507 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,43):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 447 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		case ITEMGET(12,50):
			{
				for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
				{
					if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == 550 )
					{
						lpObj->m_PlayerData->m_MPSkillOpt.iMpsAddWingDamage = this->GetMasterSkillValue(MagicDamageC.SkillGet(lpObj->Magic[iCount].m_Skill), lpObj->Magic[iCount].m_Level);
						return;
					}
				}
			}
			break;
		default:
			return;
	}
}

int CMasterLevelSkillTreeSystem::GetCurSkillLevel(LPOBJ lpObj, int iSkill)
{
	for ( int iCount=0; iCount<lpObj->m_iMagicSize; iCount++ )
	{
		if ( lpObj->Magic[iCount].IsMagic() == TRUE && lpObj->Magic[iCount].m_Skill == iSkill )
		{
			return lpObj->Magic[iCount].m_Level;
		}
	}

	return -1;
}

// dump 14051EA70 (level of the skill in the magic list) + GetMasterSkillValue, 0 without the skill
float CMasterLevelSkillTreeSystem::GetLearnedSkillValue(LPOBJ lpObj, int iSkill)
{
	int iLevel = this->GetCurSkillLevel(lpObj, iSkill);

	if (iLevel <= 0)
	{
		return 0.0f;
	}

	return this->GetMasterSkillValue(MagicDamageC.SkillGet(iSkill), iLevel);
}

float CMasterLevelSkillTreeSystem::RoundValue(long double dbValue, int iPos)
{
	char szPos[16];
	char szTemp[256];

	sprintf(szPos, "%%.%d", iPos);
	strcat(szPos, "f");
	sprintf(szTemp, szPos, dbValue);

	return atof(szTemp);
}

// dump CMasterLevelSkillTreeSystem::ResetMasterSkill (the reset system uses 14051EE60: no self defense check)
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14066E5C0: self-defense consumers use the producer's QWORD monotonic clock.
BYTE CMasterLevelSkillTreeSystem::ResetMasterSkill(int aIndex, int nTreeType, bool bCheckSelfDefense)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return -1;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (!lpObj)
	{
		return -1;
	}

	if (nTreeType < 0 || nTreeType > 3)
	{
		return -1;
	}

	if (bCheckSelfDefense == true && GetTickCount64() - lpObj->MySelfDefenseTime < 60000)
	{
		return -1;
	}

	// the 4th tree (skills and side options) and the 5th tree skills have to be reset first
	for (int iCount = 0; iCount < lpObj->m_iMagicSize; iCount++)
	{
		if (lpObj->Magic[iCount].IsMagic() == TRUE && (g_SkillTree4th.IsTreeSkill(lpObj->Magic[iCount].m_Skill) == true ||
													   g_SkillTree4th.IsSideSkill(lpObj->Magic[iCount].m_Skill) == true || g_AbilityCard.IsTreeSkill(lpObj->Magic[iCount].m_Skill) == true))
		{
			MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID, 730));
			return -1;
		}
	}

	int iClass = lpObj->Class;

	for (int iCount = 0; iCount < lpObj->m_iMagicSize; iCount++)
	{
		if (lpObj->Magic[iCount].IsMagic() == TRUE && this->CheckMasterLevelSkill(lpObj->Magic[iCount].m_Skill) &&
			(nTreeType == 0 || this->CheckSkillInTree(iClass, lpObj->Magic[iCount].m_Skill, nTreeType - 1)))
		{
			if (MagicDamageC.GetSkillUseType(lpObj->Magic[iCount].m_Skill) == 3)
			{
				lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
				lpObj->Magic[iCount].Clear();
			}

			else
			{
				int iBrandOfSkill = MagicDamageC.GetBrandOfSkill(lpObj->Magic[iCount].m_Skill);

				if (iBrandOfSkill > 0)
				{
					if (this->CheckMasterLevelSkill(iBrandOfSkill))
					{
						lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
						lpObj->Magic[iCount].Clear();
					}

					else
					{
						CItem* lpLeftItem = &lpObj->pInventory[1];
						CItem* lpRightItem = &lpObj->pInventory[0];

						if (lpLeftItem->m_Special[0] == iBrandOfSkill)
						{
							lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
							lpObj->Magic[iCount].UpdateMasterSkill(iBrandOfSkill, lpLeftItem->m_Level);
						}

						else if (lpRightItem->m_Special[0] == iBrandOfSkill)
						{
							lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
							lpObj->Magic[iCount].UpdateMasterSkill(iBrandOfSkill, lpRightItem->m_Level);
						}

						else
						{
							lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
							lpObj->Magic[iCount].UpdateMasterSkill(iBrandOfSkill, 0);
						}
					}
				}

				else
				{
					lpObj->m_PlayerData->MasterPoint += lpObj->Magic[iCount].m_Level;
					lpObj->Magic[iCount].Clear();
				}
			}
		}
	}

	g_Log.Add("[%s][%s] Master Skill Reset (TreeType: %d)", lpObj->AccountID, lpObj->Name, nTreeType);
	gObjCloseSet(lpObj->m_Index, 1);

	return 0;
}

BYTE CMasterLevelSkillTreeSystem::CheckMasterSkillPoint(int aIndex, int nTreeType)
{
	LPOBJ lpObj = &gObj[aIndex];
	int nSkillCnt = 0;

	if ( !lpObj )
	{
		return -1;
	}

	if ( nTreeType < 0 || nTreeType > MAX_TREE_TYPE )
	{
		return -1;
	}

	int iClass = lpObj->Class;

	if ( nTreeType == 0 )
	{
		return 1;
	}

	for ( int n=0; n<lpObj->m_iMagicSize; n++ )
	{
		if ( lpObj->Magic[n].IsMagic() == TRUE &&
			this->CheckMasterLevelSkill(lpObj->Magic[n].m_Skill) == true && 
			nTreeType > 0 )
		{
			if ( this->CheckSkillInTree(iClass, lpObj->Magic[n].m_Skill, nTreeType - 1) ) 
			{
				nSkillCnt++;
			}
		}
	}

	return nSkillCnt > 0;
}

BYTE CMasterLevelSkillTreeSystem::CheckSkillInTree(int iClass, int iSkill, int iTreeKind)
{
	for (int iRank = 0; iRank < MAX_MASTER_SKILL_RANK; iRank++)
	{
		for (int iPos = 0; iPos < MAX_SKILL_POS; iPos++)
		{
			if (this->m_MLSTable[iClass].iAbility[iTreeKind].iElement[iRank][iPos].m_dwSkillID == iSkill)
			{
				return true;
			}
		}
	}

	return false;
}

float CMasterLevelSkillTreeSystem::GetSkillAttackDamage(LPOBJ lpObj, int iSkill)
{
	if ( !lpObj )
	{
		return 0.0;
	}

	if ( !this->CheckMasterLevelSkill(iSkill) )
	{
		return 0.0;
	}

	int nGroup = MagicDamageC.GetSkillGroup(iSkill);
	WORD nBrandOfSkill = iSkill;
	WORD iBrandOfSkill = 0;
	int nCnt = 0;
	BOOL bReturnAddDamage = FALSE;
	int iValueType;

	while ( this->CheckMasterLevelSkill(nBrandOfSkill) )
	{
		iBrandOfSkill = nBrandOfSkill;

		if ( MagicDamageC.GetSkillGroup(nBrandOfSkill) != nGroup )
		{
			iBrandOfSkill = 0;
			break;
		}

		iValueType = MagicDamageC.SkillGet(nBrandOfSkill);

		// dump CMasterLevelSkillTreeSystem::GetSkillAttackDamage: any SkillTreeData ValueType of the class (14051CA30) but
		// 520 / 339 / 564 / 690
		if ( this->GetSkillValueType(lpObj->Class, nBrandOfSkill) > 0 && nBrandOfSkill != 520 && nBrandOfSkill != 339 &&
			nBrandOfSkill != 564 && nBrandOfSkill != 690 )
		{
			bReturnAddDamage = TRUE;
			break;
		}

		nBrandOfSkill = MagicDamageC.GetBrandOfSkill(nBrandOfSkill);
		nCnt++;

		if ( nCnt > 2 )
		{
			g_Log.Add("[GetSkillAttackDamage] fail!!! - %d", iSkill);
			iBrandOfSkill = 0;
			break;
		}
	}

	if ( iBrandOfSkill > 0 )
	{
		if ( bReturnAddDamage == TRUE )
		{
			for ( int n=0; n<lpObj->m_iMagicSize; n++)
			{
				if ( lpObj->Magic[n].IsMagic() == TRUE && lpObj->Magic[n].m_Skill == iBrandOfSkill )
				{
					return this->GetMasterSkillValue(iValueType, lpObj->Magic[n].m_Level);
				}
			}
		}
	}

	return 0.0;
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

// 642 Illusion (dump14051F7A0), outside18..23/53/97: cancel a live summon; replace a dead one, or create clone707 at(x,y).
// Native51F93F..51F960 divides the total level by20 as an integer before multiplying MaxLife; wizardry factors stay1.5/2.
// The QWORD duration is seconds; the separate QWORD disappearance clock is monotonic milliseconds.
// S22 IGC.GameServer_R_dump.exe sub_14051F7A0,14051F9A9..14051F9BB: QWORD clone-disappearance start time from GetTickCount64.
// S22 IGC.GameServer_R_dump.exe sub_14051F7A0: clone707 creation clock at14051F9A9..14051F9BB, duration seconds at14051F9CF..14051F9ED.
// Preserve signed32 GetSkillKeepTime extension into the QWORD duration consumed by140687D92; local actor-data validation does not change valid creation.
void CMasterLevelSkillTreeSystem::MLS_SkillIllusion(int aIndex, BYTE x, BYTE y)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL || (lpObj->MapNumber >= 18 && lpObj->MapNumber <= 23) || lpObj->MapNumber == 53 || lpObj->MapNumber == 97)
	{
		return;
	}

	if (lpObj->m_RecallMon >= 0)
	{
		if (ObjectMaxRange(lpObj->m_RecallMon) == FALSE)
		{
			return;
		}

		LPOBJ lpSummon = &gObj[lpObj->m_RecallMon];
		bool bCancelSummon = lpSummon->Life > 0.0;

		GSProtocol.GCRecallMonLife(aIndex, 60, 0);
		gObjMonsterCallKill(aIndex);

		// Native51F81F..51F850: a live summon is cancelled; only a dead one continues to replacement.
		if (bCancelSummon == true)
		{
			return;
		}
	}

	int result = gObjAddCallMon();

	if (ObjectMaxRange(result) == FALSE)
	{
		return;
	}

	LPOBJ lpClone = &gObj[result];

	lpClone->X = x;
	lpClone->Y = y;
	lpClone->TX = x;
	lpClone->TY = y;
	lpClone->MTX = x;
	lpClone->MTY = y;
	lpClone->Dir = 2;
	lpClone->MapNumber = lpObj->MapNumber;

	gObjSetMonster(result, 707);

	lpClone->m_ActState.Emotion = 0;
	lpClone->m_ActState.Attack = 0;
	lpClone->m_ActState.EmotionCount = 0;
	lpClone->m_RecallMon = aIndex;
	lpClone->m_Attribute = 100;
	lpClone->TargetNumber = -1;
	lpClone->PathCount = 0;
	lpObj->m_RecallMon = result;
	lpClone->m_MoveRange = 15;
	lpClone->MaxLife = lpObj->MaxLife * ((lpObj->m_PlayerData->MasterLevel + lpObj->Level) / 20);
	lpClone->Life = lpClone->MaxLife;
	lpClone->m_AttackDamageMax = lpObj->m_MagicDamageMax * 2;
	lpClone->m_AttackDamageMin = (int)(lpObj->m_MagicDamageMin * 1.5);
	lpClone->m_Disappear_Monster = GetTickCount64();
	lpClone->MaxRegenTime = 1500;
	lpClone->m_SkillTime = (INT64)MagicDamageC.GetSkillKeepTime(642); // seconds, native sign-extension into QWORD
	memcpy(lpClone->CharSet, lpObj->CharSet, sizeof(lpClone->CharSet));

	GSProtocol.GCRecallMonLife(aIndex, (int)lpClone->MaxLife, (int)lpClone->Life);
}

// 651 Shadow Step (dump 14051FA60), Elf: only the effect
void CMasterLevelSkillTreeSystem::MLS_SkillShadowStep(int aIndex, CMagicInf *lpMagic)
{
	if (ObjectMaxRange(aIndex) == false || lpMagic == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Class != CLASS_ELF || lpObj->Type != OBJ_USER)
	{
		return;
	}

	GSProtocol.GCMagicAttackNumberSend(lpObj, 651, aIndex, TRUE);
	g_Log.Add("[%s][%s] Use ShadowStep Skill", lpObj->AccountID, lpObj->Name);
}

// 652 Evasion (dump 14051F6B0), Elf: Evasion lua (value, time), buff 214 (effect 122)
void CMasterLevelSkillTreeSystem::MLS_SkillEvasion(int aIndex, CMagicInf *lpMagic)
{
	if (ObjectMaxRange(aIndex) == false || lpMagic == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Class != CLASS_ELF || lpObj->Type != OBJ_USER)
	{
		return;
	}

	int iValue = 0;
	int iTime = 0;

	g_LuaSkill.Call(lpObj->Class, "Evasion", "u>ii", lpObj, &iValue, &iTime);
	gObjAddBuffEffect(lpObj, BUFFTYPE_EVASION, EFFECTTYPE_EVASION, iValue, 0, 0, iTime);	// read by CObjBaseAttack::MissCheck / MissCheckPvP
	GSProtocol.GCMagicAttackNumberSend(lpObj, 652, aIndex, TRUE);
}

// 688 / 691 Harsh Strike, 692 / 695 Magic Pin Strengthener / Mastery and the delayed hit of 894 Oversting Mastery (message 61 of
// gObjStateAttackProc 140667D00) (dump 14051FB60): the target within 3 (695: 4, 894: 6), 2 hits for 688, 3 for the others
void CMasterLevelSkillTreeSystem::MLS_SkillLancerBarrage(int aIndex, CMagicInf *lpMagic, int aTargetIndex, BOOL bCombo)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (ObjectMaxRange(aTargetIndex) == false)
	{
		g_Log.Add("[InvalidTargetIndex][MLS_SkillBarrageJustOneTarget] Index :%d , AccountID : %s", aIndex, lpObj->AccountID);
		return;
	}

	LPOBJ lpTargetObj = &gObj[aTargetIndex];

	if (gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, aTargetIndex, true) == false)
	{
		return;
	}

	int iDistance = 0;

	switch (lpMagic->m_Skill)
	{
		case 688:
		case 691:
		case 692:
			iDistance = 3;
			break;
		case 695:
			iDistance = 4;
			break;
		case 894:
			iDistance = 6;
			break;
		default:
			return;
	}

	if (gObjCalDistance(lpObj, lpTargetObj) > iDistance)
	{
		return;
	}

	int iHitCount = (lpMagic->m_Skill == 688) ? 2 : 3;

	for (int i = 0; i < iHitCount; i++)
	{
		gObjAttack(lpObj, lpTargetObj, lpMagic, i != 0, 1, 0, bCombo, i, 0, TRUE, iHitCount);
	}
}

// 700 Burst / 701 Burst PowUp (dump 14051FCF0, "ArmorBreaker"), Grow Lancer: buff 219 / 226 (effect 95) of LancerBurstValue for
// LancerBurstTime, 1/100 % more ignore defense (CObjBaseAttack::GetTargetDefense)
void CMasterLevelSkillTreeSystem::MLS_SkillArmorBreaker(int aIndex, CMagicInf *lpMagic)
{
	if (ObjectMaxRange(aIndex) == false || lpMagic == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Class != CLASS_GROWLANCER)
	{
		return;
	}

	gObjAddBuffEffect(lpObj, (lpMagic->m_Skill == 700) ? BUFFTYPE_BURST : BUFFTYPE_BURST_STR, EFFECTTYPE_ARMOR_BREAKER, gObjUseSkill.m_SkillData.LancerBurstValue, 0, 0,
		gObjUseSkill.m_SkillData.LancerBurstTime);
	GSProtocol.GCMagicAttackNumberSend(lpObj, lpMagic->m_Skill, aIndex, TRUE);

	if (lpObj->Type == OBJ_USER)
	{
		g_Log.Add("[%s][%s] Use ArmorBreaker Skill (Character Level : %d)(ChangeUp: %d)", lpObj->AccountID, lpObj->Name, lpObj->Level,
			lpObj->m_PlayerData->ChangeUP);
	}
}

// 744 Enhance Phoenix Shot / 745 Mastery (around the target), 776..778 Pollution (around x, y) (dump 1405148E0): (x, y) within the
// skill distance of the caster; the targets in the square of the skill distance around it, the first 4 (778: 5) always and then
// half of them up to 8 (778: 9), 4 hits; Phoenix Shot out of the safe zone 10% of debuff 132 (defense rate -50 on monsters, -10
// on players, 745 + its master value) for 10 s
void CMasterLevelSkillTreeSystem::MLS_SkillAreaBoxAttack(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iDistance = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);
	int iSure = (lpMagic->m_Skill == 778) ? 5 : 4;
	int iMax = (lpMagic->m_Skill == 778) ? 9 : 8;
	int iCount = 0;

	if (this->MLS_CalDistance(x, y, lpObj->X, lpObj->Y) > iDistance)
	{
		return;
	}

	for (int n = 0; n < MaxViewportMonster; n++)
	{
		if (lpObj->VpPlayer2[n].state == 0)
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if (tObjNum < 0 || gObj[tObjNum].Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false)
		{
			continue;
		}

		LPOBJ lpTargetObj = &gObj[tObjNum];

		if (lpTargetObj->X < x - iDistance || lpTargetObj->X > x + iDistance || lpTargetObj->Y < y - iDistance || lpTargetObj->Y > y + iDistance)
		{
			continue;
		}

		iCount++;
		lpTargetObj->lpAttackObj = lpObj;

		if (iCount > iMax || (iCount > iSure && rand() % 2 == 0))
		{
			continue;
		}

		if ((MapC[lpTargetObj->MapNumber].GetAttr(lpTargetObj->X, lpTargetObj->Y) & 1) == 0 && (lpMagic->m_Skill == 744 || lpMagic->m_Skill == 745) &&
			rand() % 100 < 10)
		{
			int iValue = 0;

			if (lpTargetObj->Type == OBJ_MONSTER)
			{
				iValue = 50;
			}
			else if (lpTargetObj->Type == OBJ_USER)
			{
				iValue = 10;
			}

			if (lpMagic->m_Skill == 745 && iValue != 0)
			{
				iValue = (int)(this->GetMasterSkillValue(MagicDamageC.SkillGet(745), lpMagic->m_Level) + (float)iValue);
			}

			gObjAddBuffEffect(lpTargetObj, BUFFTYPE_MONK_DECREASE_DEFENSE_RATE, EFFECTTYPE_DECREASE_DEFENSE_RATE, iValue, 0, 0, 10);
		}

		for (int i = 0; i < 4; i++)
		{
			gObjAttack(lpObj, lpTargetObj, lpMagic, i == 0, 1, 0, FALSE, i, 0, TRUE, 4);
		}
	}
}

// 921 Holly Sweep Strengthener (dump 140526B30): crusader weapon and (x, y) in reach; targets within 3 of (x, y), 2 hits, 6 targets,
// 41:35
// S22 IGC.GameServer_R_dump.exe sub_140526B30; local correction bounds viewport indices before access.
void CMasterLevelSkillTreeSystem::MLS_SkillHollySweep(int aIndex, CMagicInf *lpMagic, BYTE x, BYTE y, int aTargetIndex)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || gObjUseSkill.IsCrusaderWeapon(lpObj) == false || gObjUseSkill.CheckSkillTargetPosition(lpObj, lpMagic->m_Skill, x, y, 0) == false)
	{
		return;
	}

	WORD wTargets[75];
	int iCount = 0;

	for (int n = 0; n < MaxViewportMonster; n++)
	{
		if (lpObj->VpPlayer2[n].state == 0)
		{
			continue;
		}

		int tObjNum = lpObj->VpPlayer2[n].number;

		if (ObjectMaxRange(tObjNum) == false)
		{
			continue;
		}

		LPOBJ lpTarget = &gObj[tObjNum];

		if (lpTarget->Live == FALSE || gObjUseSkill.IsAreaSkillTarget(lpObj, lpMagic->m_Skill, aTargetIndex, tObjNum, true) == false ||
			this->MLS_CalDistance(x, y, lpTarget->X, lpTarget->Y) > 3)
		{
			continue;
		}

		wTargets[iCount++] = tObjNum;
		gObjUseSkill.SkillMultiHit(lpObj, lpTarget, lpMagic, 2, 0);

		if (iCount >= 6)
		{
			break;
		}
	}

	gObjUseSkill.GCSkillTargetListSend(lpObj, lpMagic->m_Skill, wTargets, iCount);
}
