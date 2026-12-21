//////////////////////////////////////////////////////////////////////
// PentagramSystem.cpp
#include "StdAfx.h"
#include "PentagramSystem.h"
#include "ItemRestriction.h"
#include "PentagramMixSystem.h"
#include "user.h"
#include "protocol.h"
#include "TLog.h"
#include "gObjMonster.h"
#include "winutil.h"
#include "GameMain.h"
#include "DSProtocol.h"
#include "configread.h"
#include "FormulaData.h"
#include "LargeRand.h"
#include "TRandomPoolMgr.h"
#include "ObjCalCharacter.h"

CPentagramSystem g_PentagramSystem;

CPentagramSystem::CPentagramSystem(void)
{

}

CPentagramSystem::~CPentagramSystem(void)
{

}

void CPentagramSystem::Initialize_Drop()
{
	for (int iClearIndex = 0; iClearIndex < MAX_PENTAGRAM_SERVER_ATTRIBUTE; iClearIndex++)
	{
		this->m_ServerAttributeDefine[iClearIndex].Clear();
	}

	for (int iClearIndex = 0; iClearIndex < MAX_PENTAGRAM_SOCKET_RATE; iClearIndex++)
	{
		this->m_PentagramItemOpenSocketRate[iClearIndex].Clear();
	}

	for (int iClearIndex = 0; iClearIndex < MAX_PENTAGRAM_MONSTER_DROP; iClearIndex++)
	{
		this->m_MonsterDropItemRate[iClearIndex].Clear();
	}
}

bool CPentagramSystem::LoadDropScript(char *pchFileName)
{
	this->Initialize_Drop();

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(pchFileName);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("[PentagramSystem] PentagramSystem Drop Script file Load failed. (%s) (%s)", pchFileName, res.description());
		return false;
	}

	pugi::xml_node pentagramitemdrop = file.child("PentagramItemDrop");
	pugi::xml_node serverelement = pentagramitemdrop.child("ServerElementRate");
	pugi::xml_node socketrate = pentagramitemdrop.child("SocketRate");
	pugi::xml_node itemdroprate = pentagramitemdrop.child("ItemDropRate");

	int count = 0;

	for (pugi::xml_node server = serverelement.child("Server"); server && count < MAX_PENTAGRAM_SERVER_ATTRIBUTE; server = server.next_sibling())
	{
		this->m_ServerAttributeDefine[count].ListIndex = server.attribute("Index").as_int();
		this->m_ServerAttributeDefine[count].ServerIndex = server.attribute("Code").as_int();
		this->m_ServerAttributeDefine[count].FireRate = server.attribute("FireDrop").as_int();
		this->m_ServerAttributeDefine[count].WaterRate = server.attribute("WaterDrop").as_int();
		this->m_ServerAttributeDefine[count].WindRate = server.attribute("WindDrop").as_int();
		this->m_ServerAttributeDefine[count].EarthRate = server.attribute("EarthDrop").as_int();
		this->m_ServerAttributeDefine[count].DarkRate = server.attribute("DarknessDrop").as_int();

		count++;
	}

	count = 0;

	for (pugi::xml_node socket = socketrate.child("Socket"); socket && count < MAX_PENTAGRAM_SOCKET_RATE; socket = socket.next_sibling())
	{
		this->m_PentagramItemOpenSocketRate[count].SocketCount = socket.attribute("Count").as_int();
		this->m_PentagramItemOpenSocketRate[count].SocketOpenRate = socket.attribute("OpenRate").as_int();
		this->m_PentagramItemOpenSocketRate[count].SocketOpenSet = socket.attribute("OpenSet").as_int();
		this->m_PentagramItemOpenSocketRate[count].Slot_1 = socket.attribute("SlotRate1").as_int();
		this->m_PentagramItemOpenSocketRate[count].Slot_2 = socket.attribute("SlotRate2").as_int();
		this->m_PentagramItemOpenSocketRate[count].Slot_3 = socket.attribute("SlotRate3").as_int();
		this->m_PentagramItemOpenSocketRate[count].Slot_4 = socket.attribute("SlotRate4").as_int();
		this->m_PentagramItemOpenSocketRate[count].Slot_5 = socket.attribute("SlotRate5").as_int();

		count++;
	}

	count = 0;

	for (pugi::xml_node monster = itemdroprate.child("Monster"); monster && count < MAX_PENTAGRAM_MONSTER_DROP; monster = monster.next_sibling())
	{
		this->m_MonsterDropItemRate[count].MonsterClass = monster.attribute("Index").as_int();

		char szTemp[256];

		for (int i = 0; i < 6; i++)
		{
			sprintf(szTemp, "ItemCat%d", i + 1);
			this->m_MonsterDropItemRate[count].DropItemType[i] = monster.attribute(szTemp).as_int();

			sprintf(szTemp, "ItemIndex%d", i + 1);
			this->m_MonsterDropItemRate[count].DropItemIndex[i] = monster.attribute(szTemp).as_int();

			sprintf(szTemp, "DropRate%d", i + 1);
			this->m_MonsterDropItemRate[count].DropItemRate[i] = monster.attribute(szTemp).as_int();
		}

		count++;
	}

	return true;
}

void CPentagramSystem::Initialize_JewelOutRate()
{
	for (int i = 0; i<55; i++)
	{
		this->m_JewelOutRate[i].Clear();
	}
}

bool CPentagramSystem::LoadJewelOutRate(char *pchFileName)
{
	this->Initialize_JewelOutRate();

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(pchFileName);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("[PentagramSystem] PentagramSystem JewelOutRate Script file Load failed. (%s) (%s)", pchFileName, res.description());
		return false;
	}

	pugi::xml_node pentagramsys = file.child("PentagramSystem");
	int count = 0;

	for (pugi::xml_node errtel = pentagramsys.child("Errtel"); errtel; errtel = errtel.next_sibling())
	{
		this->m_JewelOutRate[count].JewelOutIndex = errtel.attribute("ID").as_int();
		this->m_JewelOutRate[count].JewelRank = errtel.attribute("Rank").as_int();
		this->m_JewelOutRate[count].JewelLevel = errtel.attribute("Level").as_int();
		this->m_JewelOutRate[count].OutRate = errtel.attribute("Rate").as_int();

		count++;
	}

	return true;
}

void CPentagramSystem::Initialize_PentagramItemOption()
{
	for (int iClearIndex = 0; iClearIndex < MAX_PENTAGRAM_ITEM_OPTION; iClearIndex++)
	{
		this->m_PentagramItemOption[iClearIndex].Clear();
	}

	for (int iClearIndex = 0; iClearIndex < MAX_PENTAGRAM_OPTION_ENABLE_NEED; iClearIndex++)
	{
		this->m_PentagramItemOptionEnableNeed[iClearIndex].Clear();
	}

	for (int iClearIndex = 0; iClearIndex < 3; iClearIndex++)
	{
		this->m_PentagramSocketRateByGrade[iClearIndex].Clear();
	}
}

bool CPentagramSystem::LoadPentagramOptionScript(char *pchFileName)
{
	this->Initialize_PentagramItemOption();

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(pchFileName);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("[PentagramSystem] PentagramSystem PentagramOption Script file Load failed. (%s) (%s)", pchFileName, res.description());
		return false;
	}

	int iValueCount = 0;

	PENTAGRAM_ITEM_OPTION PentagramItemOption;
	PENTAGRAM_ITEM_OPTION_ENABLE_NEED PentagramItemOptionEnableNeed;
	PENTAGRAM_SOCKET_RATE_BY_GRADE PentagramSocketRateByGrade;

	pugi::xml_node pentagramsystem = file.child("PentagramSystem");
	pugi::xml_node optionlist = pentagramsystem.child("OptionList");
	pugi::xml_node optionsetting = pentagramsystem.child("OptionSetting");
	pugi::xml_node socketprobabilityrate = pentagramsystem.child("SocketProbabilityRate");

	for (pugi::xml_node pentagram = optionlist.child("Pentagram"); pentagram; pentagram = pentagram.next_sibling())
	{
		memset(&PentagramItemOption, 0x00, sizeof(PENTAGRAM_ITEM_OPTION));

		PentagramItemOption.ItemType = pentagram.attribute("ItemCat").as_int();
		PentagramItemOption.ItemIndex = pentagram.attribute("ItemIndex").as_int();
		strcpy(PentagramItemOption.ItemName, pentagram.attribute("Name").as_string());
		PentagramItemOption.Grade = pentagram.attribute("Grade").as_int();

		for (int i = 0; i < 7; i++)
		{
			char szTemp[256];
			sprintf(szTemp, "OptionNum%d", i + 1);

			PentagramItemOption.OptionNum[i] = pentagram.attribute(szTemp).as_int();
		}

		if (iValueCount >= MAX_PENTAGRAM_ITEM_OPTION)
		{
			g_Log.MsgBox("[PentagramSystem] too many pentagrams in %s (max %d)", pchFileName, MAX_PENTAGRAM_ITEM_OPTION);
			break;
		}

		memcpy(&this->m_PentagramItemOption[iValueCount], &PentagramItemOption, sizeof(PentagramItemOption));
		iValueCount++;
	}

	iValueCount = 0;

	for (pugi::xml_node errtel = optionsetting.child("Errtel"); errtel; errtel = errtel.next_sibling())
	{
		memset(&PentagramItemOptionEnableNeed, 0x00, sizeof(PENTAGRAM_ITEM_OPTION_ENABLE_NEED));

		PentagramItemOptionEnableNeed.OptionNum = errtel.attribute("OptionNum").as_int();
		strcpy(PentagramItemOptionEnableNeed.OptionName, errtel.attribute("Name").as_string());

		for (int i = 0; i < MAX_PENTAGRAM_OPTION_NEED; i++)
		{
			char szTemp[256];

			sprintf(szTemp, "Type%d", i + 1);
			PentagramItemOptionEnableNeed.Need_ErrtelKind[i] = errtel.attribute(szTemp).as_int();

			sprintf(szTemp, "Rank%d", i + 1);
			PentagramItemOptionEnableNeed.Need_ErrtelRank[i] = errtel.attribute(szTemp).as_int();

			sprintf(szTemp, "Level%d", i + 1);
			PentagramItemOptionEnableNeed.Need_ErrtelLevel[i] = errtel.attribute(szTemp).as_int();
		}

		if (iValueCount >= MAX_PENTAGRAM_OPTION_ENABLE_NEED)
		{
			g_Log.MsgBox("[PentagramSystem] too many errtel options in %s (max %d)", pchFileName, MAX_PENTAGRAM_OPTION_ENABLE_NEED);
			break;
		}

		memcpy(&this->m_PentagramItemOptionEnableNeed[iValueCount], &PentagramItemOptionEnableNeed, sizeof(PentagramItemOptionEnableNeed));
		iValueCount++;
	}

	iValueCount = 0;

	for (pugi::xml_node socket = socketprobabilityrate.child("Socket"); socket; socket = socket.next_sibling())
	{
		memset(&PentagramSocketRateByGrade, 0x00, sizeof(PENTAGRAM_SOCKET_RATE_BY_GRADE));

		PentagramSocketRateByGrade.Grade = socket.attribute("Grade").as_int();

		for (int i = 0; i < 5; i++)
		{
			char szTemp[256];

			sprintf(szTemp, "Rate%d", i + 1);
			PentagramSocketRateByGrade.SocketRate[i] = socket.attribute(szTemp).as_int();
		}

		memcpy(&this->m_PentagramSocketRateByGrade[iValueCount], &PentagramSocketRateByGrade, sizeof(PentagramSocketRateByGrade));
		iValueCount++;
	}

	return true;
}

// S22 IGC.GameServer_R_dump.exe sub_1405BC4E0: an item that is not an expired period item (1406BA8B0) and of the pentagram kind
// (IsKindPentagram 1405BC520, the mastery pentagrams too). The 9.5 item code test (12,200..220) is not in the dump: the item
// code callers use IsKindPentagram
bool CPentagramSystem::IsPentagramItem(CItem *lpItemData)
{
	if (lpItemData == NULL || lpItemData->IsItem() == FALSE || lpItemData->IsPeriodItemExpire() == TRUE)
	{
		return false;
	}

	return this->IsKindPentagram(lpItemData->m_Type);
}

bool CPentagramSystem::IsPentagramJewel(CItem *lpItemData)
{
	if (!lpItemData)
	{
		return false;
	}

	if (lpItemData->IsItem() == FALSE)
	{
		return false;
	}

	return this->IsPentagramJewel(lpItemData->m_Type);
}

bool CPentagramSystem::IsPentagramJewel(int ItemCode)
{
	int ItemType = ITEM_GET_TYPE(ItemCode);
	int ItemIndex = ITEM_GET_INDEX(ItemCode);

	if (ItemType == 12 && ((ItemIndex >= 144 && ItemIndex <= 145) || ItemIndex == 148))
	{
		return true;
	}

	for (int i = 0; i < 250; i++)
	{
		if (g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Type && g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Index)
		{
			if (ItemCode == ITEMGET(g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Type, g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Index))
			{
				return true;
			}
		}
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_1405BC780: no pentagram equipped: the main attribute (OBJECTSTRUCT+0xEFC) and the pentagram options of
// PlayerData+0xACD8..0xAE07 go to 0, except the Radiance cooldown ticks (+0xAD90, +0xADA0..0xADC7, written by RadianceAttack 1405716E0),
// which are our m_dw*Time members outside PENTAGRAM_OPTION and stay as in the dump. The dump removes the Radiance skills when the
// pentagram leaves the inventory (gObjInventoryDeleteItem 140675AC0); ours removes them here, before the options are cleared
void CPentagramSystem::ClearPentagramItem(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	this->DelRadianceSkills(lpObj);

	lpObj->m_iPentagramMainAttribute = 0;
	memset(&lpObj->m_PlayerData->m_PentagramOptions, 0x00, sizeof(PENTAGRAM_OPTION));
	memset(lpObj->m_PlayerData->m_wErrtelSetOption, 0, sizeof(lpObj->m_PlayerData->m_wErrtelSetOption));
}

// S22 - dump 1405BC890: what the errtels of the pentagram give. Each rank of the errtel in slot N (N = errtel kind) takes the
// PentagramJewelOptionValue.xml row of its JewelIndex range (kind * 50 + (rank - 1) * 10, ten indexes), errtel item and option
// number, and keeps that option number with the value of the rank level; the Radiance rank 4 / 5 options give the skills
// 720 / 721 / 722. Then the PentagramOption.xml options of the pentagram whose errtel needs are met become active, and the
// errtel sets (ErrtelSetOption.xml) are added
void CPentagramSystem::CalcPentagramItem(int aIndex, CItem* lpItemData)
{
	if (!lpItemData)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PENTAGRAM_OPTION * lpOption = &lpObj->m_PlayerData->m_PentagramOptions;

	lpObj->m_iPentagramMainAttribute = lpItemData->m_BonusSocketOption & 0x0F;
	memset(lpOption, 0x00, sizeof(PENTAGRAM_OPTION));

	for (int iKind = 0; iKind < MAX_ERRTEL_KIND; iKind++)
	{
		if (lpItemData->m_SocketOption[iKind] > 0xFD)
		{
			continue;
		}

		for (int j = 0; j < 250; j++)
		{
			PENTAGRAMJEWEL_INFO * lpJewel = &lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j];

			if (lpJewel->btJewelIndex != lpItemData->m_SocketOption[iKind])
			{
				continue;
			}

			BYTE btOptionNum[MAX_ERRTEL_RANK] = { lpJewel->btRank1OptionNum, lpJewel->btRank2OptionNum, lpJewel->btRank3OptionNum, lpJewel->btRank4OptionNum, lpJewel->btRank5OptionNum };
			BYTE btLevel[MAX_ERRTEL_RANK] = { lpJewel->btRank1Level, lpJewel->btRank2Level, lpJewel->btRank3Level, lpJewel->btRank4Level, lpJewel->btRank5Level };

			for (int iRank = 0; iRank < MAX_ERRTEL_RANK; iRank++)
			{
				if (btOptionNum[iRank] == 0x0F)
				{
					continue;
				}

				int iFirstIndex = iKind * 50 + iRank * 10;

				for (int k = 0; k < 250; k++)
				{
					PENTAGRAM_JEWEL_ITEM_OPTION * lpData = &g_PentagramMixSystem.m_JewelItemOptionData[k];

					if (lpData->JewelIndex < iFirstIndex || lpData->JewelIndex >= iFirstIndex + 10 ||
						lpData->PentagramJewel_Type != lpJewel->btItemType || lpData->PentagramJewel_Index != lpJewel->wItemIndex ||
						lpData->RankOptionNum != btOptionNum[iRank])
					{
						continue;
					}

					lpOption->m_Errtel[iKind][iRank].iOptionNum = btOptionNum[iRank];
					lpOption->m_Errtel[iKind][iRank].iValue = lpData->LevelValue[btLevel[iRank] < 11 ? btLevel[iRank] : 10];
					lpOption->m_iRankCount[iKind]++;

					if (iKind == ERRTEL_RADIANCE && iRank == 3 && (btOptionNum[iRank] == 1 || btOptionNum[iRank] == 2))
					{
						this->AddRadianceSkill(lpObj, btOptionNum[iRank] == 1 ? 720 : 721);
					}

					if (iKind == ERRTEL_RADIANCE && iRank == 4 && btOptionNum[iRank] == 1)
					{
						this->AddRadianceSkill(lpObj, 722);
					}
					break;
				}
			}
		}
	}

	// options of the pentagram (PentagramOption.xml OptionList / OptionSetting)
	for (int iPentaItem = 0; iPentaItem < MAX_PENTAGRAM_ITEM_OPTION; iPentaItem++)
	{
		if (this->m_PentagramItemOption[iPentaItem].ItemType != ITEM_GET_TYPE(lpItemData->m_Type) ||
			this->m_PentagramItemOption[iPentaItem].ItemIndex != ITEM_GET_INDEX(lpItemData->m_Type))
		{
			continue;
		}

		for (int iOption = 0; iOption < 7; iOption++)
		{
			int iOptionNum = this->m_PentagramItemOption[iPentaItem].OptionNum[iOption];

			if (iOptionNum == 0)
			{
				break;
			}

			PENTAGRAM_ITEM_OPTION_ENABLE_NEED * lpNeed = NULL;

			for (int n = 0; n < MAX_PENTAGRAM_OPTION_ENABLE_NEED; n++)
			{
				if (this->m_PentagramItemOptionEnableNeed[n].OptionNum == iOptionNum)
				{
					lpNeed = &this->m_PentagramItemOptionEnableNeed[n];
					break;
				}
			}

			if (lpNeed == NULL)
			{
				continue;
			}

			bool bMet = false;
			bool bFail = false;

			for (int iNeed = 0; iNeed < MAX_PENTAGRAM_OPTION_NEED && bFail == false; iNeed++)
			{
				int iKind = lpNeed->Need_ErrtelKind[iNeed];

				if (iKind < 0 || iKind >= MAX_ERRTEL_KIND)
				{
					break;
				}

				if (lpItemData->m_SocketOption[iKind] >= 0xFE)
				{
					bFail = true;
					break;
				}

				for (int j = 0; j < 250; j++)
				{
					PENTAGRAMJEWEL_INFO * lpJewel = &lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j];

					if (lpJewel->btJewelIndex != lpItemData->m_SocketOption[iKind])
					{
						continue;
					}

					BYTE btLevel;

					switch (lpNeed->Need_ErrtelRank[iNeed])
					{
						case 1: btLevel = lpJewel->btRank1Level; break;
						case 2: btLevel = lpJewel->btRank2Level; break;
						case 3: btLevel = lpJewel->btRank3Level; break;
						case 4: btLevel = lpJewel->btRank4Level; break;
						case 5: btLevel = lpJewel->btRank5Level; break;
						default: continue;
					}

					if (btLevel >= 15 || btLevel < lpNeed->Need_ErrtelLevel[iNeed])
					{
						bMet = false;
						bFail = true;
					}
					else
					{
						bMet = true;
					}
					break;
				}
			}

			if (bMet == true && bFail == false)
			{
				for (int iSlot = 0; iSlot < MAX_PENTAGRAM_ACTIVE_OPTION; iSlot++)
				{
					if (lpOption->m_iActiveOption[iSlot] == 0)
					{
						lpOption->m_iActiveOption[iSlot] = iOptionNum;
						break;
					}
				}
			}
		}
		break;
	}

	this->CalcErrtelSetOption(lpObj, lpItemData);
}

// dump 1405C3260: one of the active PentagramOption.xml options of the equipped pentagram, which must be there and valid for the
// character (1405C32AD, CObjCalCharacter::ValidItem)
bool CPentagramSystem::IsOptionActive(LPOBJ lpObj, int iOptionNum)
{
	if (lpObj->Type != OBJ_USER || iOptionNum <= 0)
	{
		return false;
	}

	if (lpObj->pInventory[236].IsItem() == FALSE || gObjCalCharacter.ValidItem(lpObj, &lpObj->pInventory[236], 236) == FALSE)
	{
		return false;
	}

	for (int i = 0; i < MAX_PENTAGRAM_ACTIVE_OPTION; i++)
	{
		if (lpObj->m_PlayerData->m_PentagramOptions.m_iActiveOption[i] == iOptionNum)
		{
			return true;
		}
	}

	return false;
}

// dump CItem::Convert 1406B3270 (CItem+306): ItemList ElementalDefense plus 3 per item level (1 per level on a shield)
int CPentagramSystem::GetItemElementalDefense(CItem *lpItem)
{
	if (lpItem == NULL || lpItem->m_Type < 0 || lpItem->m_Type >= MAX_ITEMS)
	{
		return 0;
	}

	int iDefense = ItemAttribute[lpItem->m_Type].ElementalDefense;

	if (iDefense > 0)
	{
		iDefense += (lpItem->m_Type >= ITEMGET(6,0) && lpItem->m_Type < ITEMGET(7,0)) ? lpItem->m_Level : 3 * lpItem->m_Level;
	}

	return iDefense;
}

// dump 1405C2F00: Radiance rank 4 option 1 / 2 (Immune I 720 / Immune II 721) and rank 5 option 1 (Berserker I 722) skills
void CPentagramSystem::AddRadianceSkill(LPOBJ lpObj, int iSkill)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	for (int i = 0; i < lpObj->m_iMagicSize; i++)
	{
		if (lpObj->Magic[i].IsMagic() == TRUE && lpObj->Magic[i].m_Skill == iSkill)
		{
			return;
		}
	}

	int iPos = gObjMagicAdd(lpObj, iSkill, 1);

	if (iPos >= 0)
	{
		g_Log.Add("[gObjPentagramSkillAdd] (%s) Skill:%d, Level:%d", lpObj->Name, iSkill, 1);
		GSProtocol.GCMagicListOneSend(lpObj->m_Index, iPos, iSkill, 1, 0, 0);
	}
}

// dump 140675AC0: the pentagram leaves its slot, the Radiance skills it gave are removed
void CPentagramSystem::DelRadianceSkills(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	PENTAGRAM_OPTION * lpOption = &lpObj->m_PlayerData->m_PentagramOptions;
	int iSkill[3] = { lpOption->m_Errtel[ERRTEL_RADIANCE][3].iOptionNum == 1 ? 720 : 0, lpOption->m_Errtel[ERRTEL_RADIANCE][3].iOptionNum == 2 ? 721 : 0,
		lpOption->m_Errtel[ERRTEL_RADIANCE][4].iOptionNum == 1 ? 722 : 0 };

	for (int n = 0; n < 3; n++)
	{
		if (iSkill[n] == 0)
		{
			continue;
		}

		for (int i = 0; i < lpObj->m_iMagicSize; i++)
		{
			if (lpObj->Magic[i].IsMagic() == TRUE && lpObj->Magic[i].m_Skill == iSkill[n])
			{
				BYTE btLevel = lpObj->Magic[i].m_Level;

				if (gObjMagicDel(lpObj, iSkill[n], btLevel) >= 0)
				{
					GSProtocol.GCMagicListOneDelSend(lpObj->m_Index, i, iSkill[n], btLevel, 0, 0);
				}
				break;
			}
		}
	}
}

int CPentagramSystem::AttributeMonsterItemDrop(LPOBJ lpObj)
{
	int MaxHitUser = gObjMonsterTopHitDamageUser(lpObj);

	if (MaxHitUser == -1)
	{
		return false;
	}

	LPOBJ lpUser = &gObj[MaxHitUser];

	bool bFindServer = false;
	int iMainAttribute = -1;
	bool bMakeItem = false;
	int DropItemType = 0;
	int DropItemIndex = 0;

	for (int i = 0; i < MAX_PENTAGRAM_SERVER_ATTRIBUTE; i++)
	{
		if (this->m_ServerAttributeDefine[i].ServerIndex == g_ConfigRead.server.GetGameServerCode())
		{
			bFindServer = true;
			int iFireRate = this->m_ServerAttributeDefine[i].FireRate;
			int iWaterRate = this->m_ServerAttributeDefine[i].WaterRate;
			int iEarthRate = this->m_ServerAttributeDefine[i].EarthRate;
			int iWindRate = this->m_ServerAttributeDefine[i].WindRate;
			int iDarkRate = this->m_ServerAttributeDefine[i].DarkRate;
			int iRandNum = rand() % 10000;

			if (iRandNum >= this->m_ServerAttributeDefine[i].FireRate)
			{
				if (iRandNum < iFireRate || iRandNum >= iWaterRate + iFireRate)
				{
					if (iRandNum < iWaterRate + iFireRate || iRandNum >= iEarthRate + iWaterRate + iFireRate)
					{
						if (iRandNum < iEarthRate + iWaterRate + iFireRate || iRandNum >= iWindRate + iEarthRate + iWaterRate + iFireRate)
						{
							if (iRandNum >= iWindRate + iEarthRate + iWaterRate + iFireRate && iRandNum < iDarkRate + iWindRate + iEarthRate + iWaterRate + iFireRate)
							{
								iMainAttribute = 5;
							}
						}
						else
						{
							iMainAttribute = 4;
						}
					}
					else
					{
						iMainAttribute = 3;
					}
				}
				else
				{
					iMainAttribute = 2;
				}
			}
			else
			{
				iMainAttribute = 1;
			}
			break;
		}
	}

	if (!bFindServer)
	{
		int iRandNum = rand() % 5;

		if (!iRandNum)
			iMainAttribute = 1;
		if (iRandNum == 1)
			iMainAttribute = 2;
		if (iRandNum == 2)
			iMainAttribute = 3;
		if (iRandNum == 3)
			iMainAttribute = 4;
		if (iRandNum == 4)
			iMainAttribute = 5;
	}

	for (int j = 0; j < MAX_PENTAGRAM_MONSTER_DROP; ++j)
	{
		if (lpObj->Class == this->m_MonsterDropItemRate[j].MonsterClass)
		{
			int iItem1Rate = this->m_MonsterDropItemRate[j].DropItemRate[0];
			int iItem2Rate = this->m_MonsterDropItemRate[j].DropItemRate[1];
			int iItem3Rate = this->m_MonsterDropItemRate[j].DropItemRate[2];
			int iItem4Rate = this->m_MonsterDropItemRate[j].DropItemRate[3];
			int iItem5Rate = this->m_MonsterDropItemRate[j].DropItemRate[4];
			int iItem6Rate = this->m_MonsterDropItemRate[j].DropItemRate[5];
			int iRandNum = rand() % 10000;

			if (iRandNum >= iItem1Rate)
			{
				if (iRandNum < iItem1Rate || iRandNum >= iItem2Rate + iItem1Rate)
				{
					if (iRandNum < iItem2Rate + iItem1Rate || iRandNum >= iItem3Rate + iItem2Rate + iItem1Rate)
					{
						if (iRandNum < iItem3Rate + iItem2Rate + iItem1Rate || iRandNum >= iItem4Rate + iItem3Rate + iItem2Rate + iItem1Rate)
						{
							if (iRandNum < iItem4Rate + iItem3Rate + iItem2Rate + iItem1Rate || iRandNum >= iItem5Rate + iItem4Rate + iItem3Rate + iItem2Rate + iItem1Rate)
							{
								if (iRandNum >= iItem5Rate + iItem4Rate + iItem3Rate + iItem2Rate + iItem1Rate && iRandNum < iItem6Rate + iItem5Rate + iItem4Rate + iItem3Rate + iItem2Rate + iItem1Rate)
								{
									bMakeItem = true;
									DropItemType = this->m_MonsterDropItemRate[j].DropItemType[5];
									DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[5];
								}
							}

							else
							{
								bMakeItem = true;
								DropItemType = this->m_MonsterDropItemRate[j].DropItemType[4];
								DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[4];
							}
						}

						else
						{
							bMakeItem = true;
							DropItemType = this->m_MonsterDropItemRate[j].DropItemType[3];
							DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[3];
						}
					}

					else
					{
						bMakeItem = true;
						DropItemType = this->m_MonsterDropItemRate[j].DropItemType[2];
						DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[2];
					}
				}
				else
				{
					bMakeItem = true;
					DropItemType = this->m_MonsterDropItemRate[j].DropItemType[1];
					DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[1];
				}
			}
			else
			{
				bMakeItem = true;
				DropItemType = this->m_MonsterDropItemRate[j].DropItemType[0];
				DropItemIndex = this->m_MonsterDropItemRate[j].DropItemIndex[0];
			}
			break;
		}
	}

	if (bMakeItem == true)
	{
		int ItemNumber = ItemGetNumberMake(DropItemType, DropItemIndex);
		ItemSerialCreateSend(lpObj->m_Index, GetItemCreateMapNumber(lpObj->MapNumber), lpObj->X, lpObj->Y, ItemNumber, 0, ItemGetDurability(ItemNumber, 0, 0, 0), 0, 0, 0, MaxHitUser, 0, 0, 0, 0, iMainAttribute | 0x10);
		g_Log.Add("[PentagramSystem] Pentagram Item Drop [%s]: [%s][%s] (type:%d)", lpObj->Name, lpUser->AccountID, lpUser->Name, ItemNumber);

		return true;
	}

	return false;
}

// S22 random roll of the pentagram slot code (dump 1405BE340): rand scaled to 0..9999
static int PentagramRandScaled()
{
	return (int)((double)rand() / 32767.0 * 9999.0);
}

// S22 (dump 1405BE340): open errtel slots of a new pentagram, btEnableSlot[0..4] = 1 open, 0 closed. The socket count is rolled
// with the SocketProbabilityRate of its grade (4 rates, 12,218 always 3).
// - Grade > 1: the slots are those the options of the item need (OptionSetting errtel kinds 1..3 -> slots 1..3, slot 0 when an
//   option is listed); the missing ones open at random in the dump order (slot 4 included). Returns 0.
// - Grade <= 1: SocketRate Count by OpenRate (cumulative), the row by OpenSet (cumulative over all rows) and one extra slot by
//   SlotRate2..5 (10000 = always). Slot 0 always opens. Returns the count.
// 12,215 always comes with the slots 0..3 and returns 4
BYTE CPentagramSystem::GetMakePentagramSlotCountNKind(BYTE *btEnableSlot, int iType)
{
	int iItemType = ITEM_GET_TYPE(iType);
	int iItemIndex = ITEM_GET_INDEX(iType);
	int iGrade = 0;
	int iSocketCount = 0;
	int iSlotCount = 0;
	PENTAGRAM_ITEM_OPTION * lpOption = NULL;

	for (int i = 0; i < MAX_PENTAGRAM_ITEM_OPTION; i++)
	{
		if (this->m_PentagramItemOption[i].ItemType == iItemType && this->m_PentagramItemOption[i].ItemIndex == iItemIndex)
		{
			lpOption = &this->m_PentagramItemOption[i];
			iGrade = lpOption->Grade;
			break;
		}
	}

	for (int i = 0; i < 3; i++)	// 1405BE3F5
	{
		if (this->m_PentagramSocketRateByGrade[i].Grade != iGrade)
		{
			continue;
		}

		int iRoll = PentagramRandScaled() % 10000;
		int iRate = 0;

		for (int n = 0; n < 4; n++)
		{
			iRate += this->m_PentagramSocketRateByGrade[i].SocketRate[n];

			if (iRoll < iRate + 1)
			{
				iSocketCount = n + 1;
				break;
			}
		}

		break;
	}

	if (iType == ITEMGET(12,218))
	{
		iSocketCount = 3;
	}

	memset(btEnableSlot, 0, 5);

	BOOL bSlot0 = FALSE;
	BOOL bSlot1 = FALSE;
	BOOL bSlot2 = FALSE;
	BOOL bSlot3 = FALSE;
	BOOL bSlot4 = FALSE;

	if (iGrade > 1)
	{
		for (int n = 0; lpOption != NULL && n < 7 && lpOption->OptionNum[n] != 0; n++)	// 1405BE510
		{
			for (int k = 0; k < MAX_PENTAGRAM_OPTION_ENABLE_NEED; k++)
			{
				PENTAGRAM_ITEM_OPTION_ENABLE_NEED * lpNeed = &this->m_PentagramItemOptionEnableNeed[k];

				if (lpNeed->OptionNum != lpOption->OptionNum[n])
				{
					continue;
				}

				bSlot0 = TRUE;

				for (int e = 0; e < MAX_PENTAGRAM_OPTION_NEED && lpNeed->Need_ErrtelKind[e] != -1; e++)
				{
					switch (lpNeed->Need_ErrtelKind[e])
					{
						case 1:	bSlot1 = TRUE;	break;
						case 2:	bSlot2 = TRUE;	break;
						case 3:	bSlot3 = TRUE;	break;
					}
				}

				break;
			}
		}

		int iClosed = (bSlot0 == FALSE) + (bSlot1 == FALSE) + (bSlot2 == FALSE) + (bSlot3 == FALSE);
		int iOpen = (bSlot0 == TRUE) + (bSlot1 == TRUE) + (bSlot2 == TRUE) + (bSlot3 == TRUE);

		for (int n = iSocketCount - iOpen; iOpen < iSocketCount && n > 0 && iClosed > 0; n--)	// 1405BE5F0: the slots 1..4 still closed, by their order
		{
			int iPick = PentagramRandScaled() % iClosed;
			BOOL * lpOpen = NULL;

			if (iPick == 0)
			{
				lpOpen = (bSlot1 == FALSE) ? &bSlot1 : ((bSlot2 == FALSE) ? &bSlot2 : ((bSlot3 == FALSE) ? &bSlot3 : ((bSlot4 == FALSE) ? &bSlot4 : NULL)));
			}
			else if (iPick == 1)
			{
				if (bSlot1 == TRUE)
				{
					lpOpen = (bSlot2 == TRUE) ? ((bSlot3 == FALSE && bSlot4 == FALSE) ? &bSlot4 : NULL) : ((bSlot3 == TRUE) ? ((bSlot4 == FALSE) ? &bSlot4 : NULL) : &bSlot3);
				}
				else
				{
					lpOpen = (bSlot2 == FALSE) ? &bSlot2 : ((bSlot3 == TRUE) ? ((bSlot4 == FALSE) ? &bSlot4 : NULL) : &bSlot3);
				}
			}
			else if (iPick == 2)
			{
				if (bSlot1 == TRUE)
				{
					lpOpen = (bSlot2 == FALSE && bSlot3 == FALSE && bSlot4 == FALSE) ? &bSlot4 : NULL;
				}
				else if (bSlot2 == FALSE)	// the dump does nothing with slot 1 closed and slot 2 open
				{
					lpOpen = (bSlot3 == TRUE) ? ((bSlot4 == FALSE) ? &bSlot4 : NULL) : &bSlot3;
				}
			}
			else if (iPick == 3)
			{
				lpOpen = (bSlot1 == FALSE && bSlot2 == FALSE && bSlot3 == FALSE && bSlot4 == FALSE) ? &bSlot4 : NULL;
			}

			if (lpOpen != NULL)
			{
				*lpOpen = TRUE;
				iClosed--;
			}
		}
	}
	else
	{
		int iRoll = PentagramRandScaled() % 10000;	// 1405BE6E8
		int iPrevCount = iSocketCount;
		int iRate = 0;
		PENTAGRAM_ITEM_OPEN_SOCKET_RATE * lpRow = NULL;

		for (int i = 0; i < MAX_PENTAGRAM_SOCKET_RATE && this->m_PentagramItemOpenSocketRate[i].SocketCount != 0; i++)
		{
			if (this->m_PentagramItemOpenSocketRate[i].SocketCount == iPrevCount)
			{
				continue;
			}

			iPrevCount = this->m_PentagramItemOpenSocketRate[i].SocketCount;
			iRate += this->m_PentagramItemOpenSocketRate[i].SocketOpenRate;

			if (iRoll < iRate)
			{
				iSlotCount = iPrevCount;
				break;
			}
		}

		if (iSlotCount != 0)
		{
			iRoll = PentagramRandScaled() % 10000;	// 1405BE793
			iRate = 0;

			for (int i = 0; i < MAX_PENTAGRAM_SOCKET_RATE && this->m_PentagramItemOpenSocketRate[i].SocketCount != 0; i++)
			{
				if (this->m_PentagramItemOpenSocketRate[i].SocketCount == iSlotCount && iRoll < this->m_PentagramItemOpenSocketRate[i].SocketOpenSet + iRate)
				{
					lpRow = &this->m_PentagramItemOpenSocketRate[i];
					break;
				}

				iRate += this->m_PentagramItemOpenSocketRate[i].SocketOpenSet;
			}
		}

		if (lpRow != NULL)
		{
			int iSlotRoll = PentagramRandScaled() % 10000;	// 1405BE7F6
			int iSum = 0;
			bool bOpened = false;
			const int * lpSlotRate[4] = { &lpRow->Slot_2, &lpRow->Slot_3, &lpRow->Slot_4, &lpRow->Slot_5 };
			BOOL * lpSlot[4] = { &bSlot1, &bSlot2, &bSlot3, &bSlot4 };

			for (int n = 0; n < 4; n++)
			{
				if (*lpSlotRate[n] == 10000)
				{
					*lpSlot[n] = TRUE;
				}
				else if (iSlotRoll < *lpSlotRate[n] + iSum && bOpened == false)
				{
					*lpSlot[n] = TRUE;
					bOpened = true;
				}
				else
				{
					iSum += *lpSlotRate[n];
				}
			}

			bSlot0 = TRUE;
		}
	}

	btEnableSlot[0] = (bSlot0 == TRUE);
	btEnableSlot[1] = (bSlot1 == TRUE);
	btEnableSlot[2] = (bSlot2 == TRUE);
	btEnableSlot[3] = (bSlot3 == TRUE);
	btEnableSlot[4] = (bSlot4 == TRUE);

	if (iType == ITEMGET(12,215))	// 1405BE763
	{
		btEnableSlot[0] = 1;
		btEnableSlot[1] = 1;
		btEnableSlot[2] = 1;
		btEnableSlot[3] = 1;
		btEnableSlot[4] = 0;
		return 4;
	}

	return iSlotCount;
}

bool CPentagramSystem::MakePentagramSocketSlot(CItem *lpItemData, BYTE btSocketSlot1, BYTE btSocketSlot2, BYTE btSocketSlot3, BYTE btSocketSlot4, BYTE btSocketSlot5)
{
	if (!lpItemData)
	{
		return false;
	}

	if (this->IsPentagramItem(lpItemData) == false)
	{
		return false;
	}

	if (btSocketSlot1 == TRUE)
		lpItemData->m_SocketOption[0] = 0xFE;
	else
		lpItemData->m_SocketOption[0] = 0xFF;

	if (btSocketSlot2 == TRUE)
		lpItemData->m_SocketOption[1] = 0xFE;
	else
		lpItemData->m_SocketOption[1] = 0xFF;

	if (btSocketSlot3 == TRUE)
		lpItemData->m_SocketOption[2] = 0xFE;
	else
		lpItemData->m_SocketOption[2] = 0xFF;

	if (btSocketSlot4 == TRUE)
		lpItemData->m_SocketOption[3] = 0xFE;
	else
		lpItemData->m_SocketOption[3] = 0xFF;

	if (btSocketSlot5 == TRUE)
		lpItemData->m_SocketOption[4] = 0xFE;
	else
		lpItemData->m_SocketOption[4] = 0xFF;

	return true;

}

bool CPentagramSystem::SwitchPentagramJewel(int aIndex, CItem *lpSourceItem, int iSwitchType)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return false;
	}

	bool bReturnValue = true;
	BYTE iOriginJewelIndex = 0xFF;
	BYTE iItemType = 0xFF;
	WORD iItemIndex = 0xFFFF;
	BYTE iMainAttribute = -1;
	BYTE iJewelLevel = -1;
	BYTE iRank1OptionNum = -1;
	BYTE iRank1Level = -1;
	BYTE iRank2OptionNum = -1;
	BYTE iRank2Level = -1;
	BYTE iRank3OptionNum = -1;
	BYTE iRank3Level = -1;
	BYTE iRank4OptionNum = -1;
	BYTE iRank4Level = -1;
	BYTE iRank5OptionNum = -1;
	BYTE iRank5Level = -1;
	BYTE btSetOption = 0xFF;

	if (iSwitchType == 1)
	{
		for (int i = 0; i < 5; i++)
		{
			if (lpSourceItem->m_SocketOption[i] < 0xFE)
			{
				bool bFound = false;
				iOriginJewelIndex = 0xFF;
				iItemType = 0xFF;
				iItemIndex = 0xFFFF;
				iMainAttribute = -1;
				iJewelLevel = -1;
				iRank1OptionNum = -1;
				iRank1Level = -1;
				iRank2OptionNum = -1;
				iRank2Level = -1;
				iRank3OptionNum = -1;
				iRank3Level = -1;
				iRank4OptionNum = -1;
				iRank4Level = -1;
				iRank5OptionNum = -1;
				iRank5Level = -1;
				btSetOption = 0xFF;

				for (int j = 0; j < 250; j++)
				{
					if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex == lpSourceItem->m_SocketOption[i])
					{
						iOriginJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex;
						iItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btItemType;
						iItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].wItemIndex;
						iMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btMainAttribute;
						iJewelLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btLevel;
						iRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1OptionNum;
						iRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1Level;
						iRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2OptionNum;
						iRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2Level;
						iRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3OptionNum;
						iRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3Level;
						iRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4OptionNum;
						iRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4Level;
						iRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5OptionNum;
						iRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5Level;
						btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btSetOption;
						bFound = true;
						break;
					}
				}

				if (!bFound)
				{
					continue;
				}

				bool bAllocated = false;

				for (int iJewelIndex = 0; iJewelIndex < 250; iJewelIndex++)
				{
					BOOL bIndexExist = FALSE;

					for (int m = 0; m < 250; m++)
					{
						if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[m].btJewelIndex == iJewelIndex)
						{
							bIndexExist = TRUE;
							break;
						}
					}

					if (!bIndexExist)
					{
						if (lpSourceItem->m_BonusSocketOption == 0 || lpSourceItem->m_BonusSocketOption == 0xFF)
						{
							lpSourceItem->m_BonusSocketOption = iMainAttribute & 0x0F;
						}

						lpSourceItem->m_SocketOption[i] = iJewelIndex;
						this->AddPentagramJewelInfo(aIndex, 1, iJewelIndex, iItemType, iItemIndex, iMainAttribute, iJewelLevel,
							iRank1OptionNum, iRank1Level, iRank2OptionNum, iRank2Level, iRank3OptionNum, iRank3Level,
							iRank4OptionNum, iRank4Level, iRank5OptionNum, iRank5Level, btSetOption);
						this->DelPentagramJewelInfo(aIndex, 0, iOriginJewelIndex);
						bAllocated = true;
						break;
					}
				}

				if (!bAllocated)
				{
					bReturnValue = false;
					break;
				}
			}
		}
	}

	else if (iSwitchType == 0)
	{
		for (int i = 0; i < 5; i++)
		{
			if (lpSourceItem->m_SocketOption[i] < 0xFE)
			{
				bool bFound = false;
				iOriginJewelIndex = 0xFF;
				iItemType = 0xFF;
				iItemIndex = 0xFFFF;
				iMainAttribute = -1;
				iJewelLevel = -1;
				iRank1OptionNum = -1;
				iRank1Level = -1;
				iRank2OptionNum = -1;
				iRank2Level = -1;
				iRank3OptionNum = -1;
				iRank3Level = -1;
				iRank4OptionNum = -1;
				iRank4Level = -1;
				iRank5OptionNum = -1;
				iRank5Level = -1;
				btSetOption = 0xFF;

				for (int j = 0; j < 250; j++)
				{
					if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btJewelIndex == lpSourceItem->m_SocketOption[i])
					{
						iOriginJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btJewelIndex;
						iItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btItemType;
						iItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].wItemIndex;
						iMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btMainAttribute;
						iJewelLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btLevel;
						iRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank1OptionNum;
						iRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank1Level;
						iRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank2OptionNum;
						iRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank2Level;
						iRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank3OptionNum;
						iRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank3Level;
						iRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank4OptionNum;
						iRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank4Level;
						iRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank5OptionNum;
						iRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btRank5Level;
						btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[j].btSetOption;
						bFound = true;
						break;
					}
				}

				if (!bFound)
				{
					continue;
				}

				bool bAllocated = false;

				for (int iJewelIndex = 0; iJewelIndex < 250; iJewelIndex++)
				{
					BOOL bIndexExist = FALSE;

					for (int m = 0; m < 250; m++)
					{
						if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[m].btJewelIndex == iJewelIndex)
						{
							bIndexExist = TRUE;
							break;
						}
					}

					if (!bIndexExist)
					{
						if (lpSourceItem->m_BonusSocketOption == 0 || lpSourceItem->m_BonusSocketOption == 0xFF)
						{
							lpSourceItem->m_BonusSocketOption = iMainAttribute & 0x0F;
						}

						lpSourceItem->m_SocketOption[i] = iJewelIndex;
						this->AddPentagramJewelInfo(aIndex, 0, iJewelIndex, iItemType, iItemIndex, iMainAttribute, iJewelLevel,
							iRank1OptionNum, iRank1Level, iRank2OptionNum, iRank2Level, iRank3OptionNum, iRank3Level,
							iRank4OptionNum, iRank4Level, iRank5OptionNum, iRank5Level, btSetOption);
						this->DelPentagramJewelInfo(aIndex, 1, iOriginJewelIndex);
						bAllocated = true;
						break;
					}
				}

				if (!bAllocated)
				{
					bReturnValue = false;
					break;
				}
			}
		}
	}

	return bReturnValue;
}

bool CPentagramSystem::AddPentagramJewelInfo(int aIndex, int iJewelPos, int iJewelIndex, int iItemType, int iItemIndex, int iMainAttribute, int iJewelLevel, BYTE btRank1OptionNum, BYTE btRank1Level, BYTE btRank2OptionNum, BYTE btRank2Level, BYTE btRank3OptionNum, BYTE btRank3Level, BYTE btRank4OptionNum, BYTE btRank4Level, BYTE btRank5OptionNum, BYTE btRank5Level, BYTE btSetOption)
{
	LPOBJ lpObj = &gObj[aIndex];
	bool iAddSuccess = false;

	if (lpObj->Type != OBJ_USER)
	{
		return false;
	}

	if (iJewelPos == 1)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex == 0xFF)
			{
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos = TRUE;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex = iJewelIndex;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btItemType = iItemType;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].wItemIndex = iItemIndex;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btMainAttribute = iMainAttribute;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btLevel = iJewelLevel;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1OptionNum = btRank1OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1Level = btRank1Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2OptionNum = btRank2OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2Level = btRank2Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3OptionNum = btRank3OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3Level = btRank3Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4OptionNum = btRank4OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4Level = btRank4Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5OptionNum = btRank5OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5Level = btRank5Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btSetOption = btSetOption;
				iAddSuccess = true;
				break;
			}
		}
	}

	else if (iJewelPos == 0)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex == 0xFF)
			{
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos = 0;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex = iJewelIndex;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType = iItemType;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex = iItemIndex;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute = iMainAttribute;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel = iJewelLevel;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum = btRank1OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level = btRank1Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum = btRank2OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level = btRank2Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum = btRank3OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level = btRank3Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum = btRank4OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level = btRank4Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum = btRank5OptionNum;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level = btRank5Level;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btSetOption = btSetOption;
				iAddSuccess = true;
				break;
			}
		}
	}

	if (iAddSuccess == false)
	{
		g_Log.Add("[AddPentagramJewelInfo] - Error - [%s] [%d]", __FILE__, __LINE__);
		return iAddSuccess;
	}

	this->DBREQ_InsertPentagramJewel(aIndex, iJewelPos, iJewelIndex, iItemType, iItemIndex, iMainAttribute,
		iJewelLevel, btRank1OptionNum, btRank1Level, btRank2OptionNum, btRank2Level,
		btRank3OptionNum, btRank3Level, btRank4OptionNum, btRank4Level, btRank5OptionNum, btRank5Level, btSetOption);

	return iAddSuccess;
}

bool CPentagramSystem::DelPentagramJewelInfo(int aIndex, CItem *lpItemData)
{
	if (!lpItemData)
	{
		return false;
	}

	if (lpItemData->IsItem() == FALSE)
	{
		return false;
	}

	for (int i = 0; i < 5; i++)
	{
		if (lpItemData->m_SocketOption[i] < 0xFE)
		{
			this->DelPentagramJewelInfo(aIndex, 0, lpItemData->m_SocketOption[i]);
		}
	}

	return true;
}

bool CPentagramSystem::DelPentagramJewelInfo(int aIndex, int iJewelPos, int iJewelIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	bool iDelSuccess = false;

	if (lpObj->Type != OBJ_USER)
	{
		return false;
	}

	if (iJewelPos == 1)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex == iJewelIndex)
			{
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos = 1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btItemType = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].wItemIndex = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btMainAttribute = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btLevel = 0;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btSetOption = -1;
				iDelSuccess = true;
				break;
			}
		}
	}

	else if (iJewelPos == 0)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex == iJewelIndex)
			{
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos = 0;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel = 0;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level = -1;
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btSetOption = -1;
				iDelSuccess = true;
				break;
			}
		}
	}

	if (iDelSuccess == false)
	{
		g_Log.Add("[DelPentagramJewelInfo] - Error - [%s] [%d]", __FILE__, __LINE__);
		return iDelSuccess;
	}

	this->DBREQ_DelPentagramJewel(aIndex, iJewelPos, iJewelIndex);
	return iDelSuccess;
}

struct PMSG_REQ_PENTAGRAMJEWEL
{
	PBMSG_HEAD h;
	int iUserIndex;
	BYTE btJewelPos;
	int iUserGuid;
	char szAccountID[MAX_ACCOUNT_LEN + 1];
	char szName[MAX_ACCOUNT_LEN + 1];
};

void CPentagramSystem::DBREQ_GetPentagramJewel(OBJECTSTRUCT *lpObj, char *szAccountId, int iJewelPos)
{
	PMSG_REQ_PENTAGRAMJEWEL pMsg;

	pMsg.iUserIndex = lpObj->m_Index;
	pMsg.btJewelPos = iJewelPos;
	pMsg.iUserGuid = lpObj->DBNumber;
	memcpy(&pMsg.szAccountID, szAccountId, MAX_ACCOUNT_LEN);
	pMsg.szAccountID[10] = 0;
	memcpy(&pMsg.szName, lpObj->Name, MAX_ACCOUNT_LEN);
	pMsg.szName[10] = 0;

	PHeadSetB((LPBYTE)&pMsg, 0xE0, sizeof(pMsg));
	wsDataCli.DataSend((char*)&pMsg, pMsg.h.size);
}

void CPentagramSystem::DBANS_GetPentagramJewel(LPBYTE lpRecv)
{
	PMSG_ANS_PENTAGRAMJEWEL * lpMsg = (PMSG_ANS_PENTAGRAMJEWEL*)lpRecv;

	int aIndex = lpMsg->iUserIndex;

	if (!ObjectMaxRange(aIndex))
	{
		return;
	}

	if (lpMsg->btJewelCnt < 0 || lpMsg->btJewelCnt > 249)
	{
		g_Log.Add("[PentagramJewel] - Error - [%s] [%d]", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpMsg->iAnsType == 1)
	{
		for (int i = 0; i < lpMsg->btJewelCnt; i++)
		{
			PENTAGRAMJEWEL_INFO *lpPentagramInfo = (PENTAGRAMJEWEL_INFO *)(lpRecv + sizeof(PMSG_ANS_PENTAGRAMJEWEL) + (i * sizeof(PENTAGRAMJEWEL_INFO)));

			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos = lpPentagramInfo->btJewelPos;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex = lpPentagramInfo->btJewelIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btItemType = lpPentagramInfo->btItemType;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].wItemIndex = lpPentagramInfo->wItemIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btMainAttribute = lpPentagramInfo->btMainAttribute;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btLevel = lpPentagramInfo->btLevel;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1OptionNum = lpPentagramInfo->btRank1OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1Level = lpPentagramInfo->btRank1Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2OptionNum = lpPentagramInfo->btRank2OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2Level = lpPentagramInfo->btRank2Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3OptionNum = lpPentagramInfo->btRank3OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3Level = lpPentagramInfo->btRank3Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4OptionNum = lpPentagramInfo->btRank4OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4Level = lpPentagramInfo->btRank4Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5OptionNum = lpPentagramInfo->btRank5OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5Level = lpPentagramInfo->btRank5Level;
		}

		lpObj->m_PlayerData->m_bPentagramJewelWarehouseLoaded = true;	// dump DBANS_GetPentagramJewel PD+53563
	}

	else if (lpMsg->iAnsType == 0)
	{
		for (int i = 0; i < lpMsg->btJewelCnt; i++)
		{
			PENTAGRAMJEWEL_INFO *lpPentagramInfo = (PENTAGRAMJEWEL_INFO *)(lpRecv + sizeof(PMSG_ANS_PENTAGRAMJEWEL) + (i * sizeof(PENTAGRAMJEWEL_INFO)));

			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos = lpPentagramInfo->btJewelPos;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex = lpPentagramInfo->btJewelIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType = lpPentagramInfo->btItemType;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex = lpPentagramInfo->wItemIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute = lpPentagramInfo->btMainAttribute;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel = lpPentagramInfo->btLevel;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum = lpPentagramInfo->btRank1OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level = lpPentagramInfo->btRank1Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum = lpPentagramInfo->btRank2OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level = lpPentagramInfo->btRank2Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum = lpPentagramInfo->btRank3OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level = lpPentagramInfo->btRank3Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum = lpPentagramInfo->btRank4OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level = lpPentagramInfo->btRank4Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum = lpPentagramInfo->btRank5OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level = lpPentagramInfo->btRank5Level;
		}

		if (lpObj->pInventory[236].IsItem() == TRUE)
		{
			this->CalcPentagramItem(aIndex, &lpObj->pInventory[236]);
			GSProtocol.GCReFillSend(aIndex, lpObj->MaxLife + lpObj->AddLife, 0xFE, 0, lpObj->iAddShield + lpObj->iMaxShield);
			GSProtocol.GCManaSend(aIndex, lpObj->MaxMana + lpObj->AddMana, 0xFE, 0, lpObj->AddBP + lpObj->MaxBP);
		}

		lpObj->m_PlayerData->m_bPentagramJewelInvenLoaded = true;	// dump DBANS_GetPentagramJewel PD+53562
	}

	this->GCPentagramJewelInfo(aIndex, lpMsg->iAnsType);
}

void CPentagramSystem::GCPentagramJewelInfo(int aIndex, int iJewelPos)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	int dwSize = sizeof(PMSG_PENTAGRAMJEWEL_INFO);
	int dwJewelCnt = 0;

	BYTE Buff[sizeof(PMSG_PENTAGRAMJEWEL_INFO) + 250 * sizeof(PENTAGRAMJEWEL_INFO)];	// dump 1405C00C0: 8 + 250 entries of 18 bytes
	memset(&Buff, 0x00, sizeof(Buff));
	PMSG_PENTAGRAMJEWEL_INFO pMsg;
	PENTAGRAMJEWEL_INFO m_PentagramJewelInfo;

	if (iJewelPos == 1)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos == 1 &&
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex < 0xFF)
			{
				m_PentagramJewelInfo.btJewelPos = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos;
				m_PentagramJewelInfo.btJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex;
				m_PentagramJewelInfo.btItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btItemType;
				m_PentagramJewelInfo.wItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].wItemIndex;
				m_PentagramJewelInfo.btMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btMainAttribute;
				m_PentagramJewelInfo.btLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btLevel;
				m_PentagramJewelInfo.btRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1OptionNum;
				m_PentagramJewelInfo.btRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1Level;
				m_PentagramJewelInfo.btRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2OptionNum;
				m_PentagramJewelInfo.btRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2Level;
				m_PentagramJewelInfo.btRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3OptionNum;
				m_PentagramJewelInfo.btRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3Level;
				m_PentagramJewelInfo.btRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4OptionNum;
				m_PentagramJewelInfo.btRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4Level;
				m_PentagramJewelInfo.btRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5OptionNum;
				m_PentagramJewelInfo.btRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5Level;
				m_PentagramJewelInfo.btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btSetOption;

				memcpy(&Buff[dwSize], &m_PentagramJewelInfo, sizeof(PENTAGRAMJEWEL_INFO));
				dwSize += sizeof(PENTAGRAMJEWEL_INFO);
				dwJewelCnt++;
			}
		}
	}

	else if (iJewelPos == 0)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos == 0 &&
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex < 0xFF)
			{
				m_PentagramJewelInfo.btJewelPos = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos;
				m_PentagramJewelInfo.btJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex;
				m_PentagramJewelInfo.btItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType;
				m_PentagramJewelInfo.wItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex;
				m_PentagramJewelInfo.btMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute;
				m_PentagramJewelInfo.btLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel;
				m_PentagramJewelInfo.btRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum;
				m_PentagramJewelInfo.btRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level;
				m_PentagramJewelInfo.btRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum;
				m_PentagramJewelInfo.btRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level;
				m_PentagramJewelInfo.btRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum;
				m_PentagramJewelInfo.btRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level;
				m_PentagramJewelInfo.btRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum;
				m_PentagramJewelInfo.btRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level;
				m_PentagramJewelInfo.btRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum;
				m_PentagramJewelInfo.btRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level;
				m_PentagramJewelInfo.btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btSetOption;

				memcpy(&Buff[dwSize], &m_PentagramJewelInfo, sizeof(PENTAGRAMJEWEL_INFO));
				dwSize += sizeof(PENTAGRAMJEWEL_INFO);
				dwJewelCnt++;
			}
		}
	}

	pMsg.btResult = dwJewelCnt > 0;
	pMsg.btJewelCnt = dwJewelCnt;
	pMsg.btJewelPos = iJewelPos;
	PHeadSubSetW((LPBYTE)&pMsg, 0xEE, 0x01, dwSize);
	memcpy(&Buff, &pMsg, sizeof(pMsg));

	IOCP.DataSend(aIndex, Buff, dwSize);
}

#pragma pack(1)
struct PMSG_REQ_SETPENTAGRAMJEWEL	// C2 E1, 36 bytes + the 18-byte PENTAGRAMJEWEL_INFO entries (dump 1405C0510, DataServer GDReqPentagramJewelSave)
{
	PWMSG_HEAD h;
	BYTE btJewelCnt;	// 4
	BYTE btJewelPos;	// 5
	BYTE btPad6[2];
	int iUserGuid;	// 8
	char szAccountID[MAX_ACCOUNT_LEN + 1];	// C
	char szName[MAX_ACCOUNT_LEN + 1];	// 17
	BYTE btPad22[2];
};
static_assert(sizeof(PMSG_REQ_SETPENTAGRAMJEWEL) == 36, "PMSG_REQ_SETPENTAGRAMJEWEL");
#pragma pack ()

void CPentagramSystem::DBREQ_SetPentagramJewel(int aIndex, int iJewelPos)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	PMSG_REQ_SETPENTAGRAMJEWEL pMsg;
	PENTAGRAMJEWEL_INFO m_PentagramJewelInfo;

	memset(&pMsg, 0, sizeof(pMsg));
	pMsg.iUserGuid = lpObj->DBNumber;

	memcpy(pMsg.szAccountID, lpObj->AccountID, MAX_ACCOUNT_LEN + 1);
	memcpy(pMsg.szName, lpObj->Name, MAX_ACCOUNT_LEN + 1);

	BYTE Buff[4448]; // Fixed size
	memset(&Buff, 0x00, sizeof(Buff));

	int dwSize = sizeof(PMSG_REQ_SETPENTAGRAMJEWEL);
	int JewelCnt = 0;

	if (iJewelPos == 1)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos == 1 &&
				lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex < 0xFF)
			{
				m_PentagramJewelInfo.btJewelPos = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelPos;
				m_PentagramJewelInfo.btJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btJewelIndex;
				m_PentagramJewelInfo.btItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btItemType;
				m_PentagramJewelInfo.wItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].wItemIndex;
				m_PentagramJewelInfo.btMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btMainAttribute;
				m_PentagramJewelInfo.btLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btLevel;
				m_PentagramJewelInfo.btRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1OptionNum;
				m_PentagramJewelInfo.btRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank1Level;
				m_PentagramJewelInfo.btRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2OptionNum;
				m_PentagramJewelInfo.btRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank2Level;
				m_PentagramJewelInfo.btRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3OptionNum;
				m_PentagramJewelInfo.btRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank3Level;
				m_PentagramJewelInfo.btRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4OptionNum;
				m_PentagramJewelInfo.btRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank4Level;
				m_PentagramJewelInfo.btRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5OptionNum;
				m_PentagramJewelInfo.btRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btRank5Level;
				m_PentagramJewelInfo.btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[i].btSetOption;

				memcpy(&Buff[dwSize], &m_PentagramJewelInfo, sizeof(PENTAGRAMJEWEL_INFO));
				dwSize += sizeof(PENTAGRAMJEWEL_INFO);
				JewelCnt++;
			}
		}

		for (int i = 0; i < WAREHOUSE_SIZE; i++)
		{
			if (lpObj->pWarehouse[i].IsItem() == TRUE &&
				this->IsPentagramItem(&lpObj->pWarehouse[i]))
			{
				BYTE ExOption[MAX_EXOPTION_SIZE];
				ItemIsBufExOption(ExOption, &lpObj->pWarehouse[i]);

				g_Log.Add("[PentagramItemWithJewelAllInfo_Warehouse](%s)(%s) WarehouseNo:[%d] Item:[%s,%d,%d,%d,%d]serial:[%I64d] Dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] Socket[%d,%d,%d,%d,%d], MainAttribute[%d]",
					lpObj->AccountID, lpObj->Name, i, lpObj->pWarehouse[i].GetName(),
					lpObj->pWarehouse[i].m_Level, lpObj->pWarehouse[i].m_Option1,
					lpObj->pWarehouse[i].m_Option2, lpObj->pWarehouse[i].m_Option3,
					lpObj->pWarehouse[i].m_Number, (int)lpObj->pWarehouse[i].m_Durability,
					ExOption[0], ExOption[1], ExOption[2], ExOption[3], ExOption[4], ExOption[5], ExOption[6],
					lpObj->pWarehouse[i].m_SetOption, lpObj->pWarehouse[i].m_ItemOptionEx >> 7,
					g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pWarehouse[i]), g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pWarehouse[i]),
					lpObj->pWarehouse[i].m_SocketOption[0], lpObj->pWarehouse[i].m_SocketOption[1],
					lpObj->pWarehouse[i].m_SocketOption[2], lpObj->pWarehouse[i].m_SocketOption[3],
					lpObj->pWarehouse[i].m_SocketOption[4], lpObj->pWarehouse[i].m_BonusSocketOption);

				for (int j = 0; j < 5; j++)
				{
					if (lpObj->pWarehouse[i].m_SocketOption[j] < 0xFE)
					{
						for (int k = 0; k < 250; k++)
						{
							if (lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btJewelIndex == lpObj->pWarehouse[i].m_SocketOption[j])
							{
								g_Log.Add("[PentagramJewelInfo_Warehouse][%s][%s] WarehouseNo = [%d] DBIndex = %d, ItemType = %d, ItemIndex = %d, MainAttribute = %d, CurRank = %d, 1RankN/L = %d/%d, 2RankN/L = %d/%d, 3RankN/L = %d/%d, 4RankN/L = %d/%d, 5RankN/L = %d/%d ",
									lpObj->AccountID, lpObj->Name, i,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btJewelIndex,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btItemType,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].wItemIndex,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btMainAttribute & 0x0F,
									(lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btMainAttribute & 0xF0) >> 4,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank1OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank1Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank2OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank2Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank3OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank3Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank4OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank4Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank5OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Warehouse[k].btRank5Level);
							}
						}
					}
				}
			}
		}
	}

	else if (iJewelPos == 0)
	{
		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos == 0 &&
				lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex < 0xFF)
			{
				m_PentagramJewelInfo.btJewelPos = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos;
				m_PentagramJewelInfo.btJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex;
				m_PentagramJewelInfo.btItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType;
				m_PentagramJewelInfo.wItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex;
				m_PentagramJewelInfo.btMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute;
				m_PentagramJewelInfo.btLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel;
				m_PentagramJewelInfo.btRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum;
				m_PentagramJewelInfo.btRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level;
				m_PentagramJewelInfo.btRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum;
				m_PentagramJewelInfo.btRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level;
				m_PentagramJewelInfo.btRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum;
				m_PentagramJewelInfo.btRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level;
				m_PentagramJewelInfo.btRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum;
				m_PentagramJewelInfo.btRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level;
				m_PentagramJewelInfo.btRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum;
				m_PentagramJewelInfo.btRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level;
				m_PentagramJewelInfo.btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btSetOption;

				memcpy(&Buff[dwSize], &m_PentagramJewelInfo, sizeof(PENTAGRAMJEWEL_INFO));
				dwSize += sizeof(PENTAGRAMJEWEL_INFO);
				JewelCnt++;
			}
		}

		for (int i = 0; i < INVENTORY_SIZE; i++)
		{
			if (lpObj->pInventory[i].IsItem() == TRUE &&
				this->IsPentagramItem(&lpObj->pInventory[i]))
			{
				BYTE ExOption[MAX_EXOPTION_SIZE];
				ItemIsBufExOption(ExOption, &lpObj->pInventory[i]);

				g_Log.Add("[PentagramItemWithJewelAllInfo_Inven](%s)(%s) InvenNo:[%d] Item:[%s,%d,%d,%d,%d]serial:[%I64d] Dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] Socket[%d,%d,%d,%d,%d], MainAttribute[%d]",
					lpObj->AccountID, lpObj->Name, i, lpObj->pInventory[i].GetName(),
					lpObj->pInventory[i].m_Level, lpObj->pInventory[i].m_Option1,
					lpObj->pInventory[i].m_Option2, lpObj->pInventory[i].m_Option3,
					lpObj->pInventory[i].m_Number, (int)lpObj->pInventory[i].m_Durability,
					ExOption[0], ExOption[1], ExOption[2], ExOption[3], ExOption[4], ExOption[5], ExOption[6],
					lpObj->pInventory[i].m_SetOption, lpObj->pInventory[i].m_ItemOptionEx >> 7,
					g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pInventory[i]), g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pInventory[i]),
					lpObj->pInventory[i].m_SocketOption[0], lpObj->pInventory[i].m_SocketOption[1],
					lpObj->pInventory[i].m_SocketOption[2], lpObj->pInventory[i].m_SocketOption[3],
					lpObj->pInventory[i].m_SocketOption[4], lpObj->pInventory[i].m_BonusSocketOption);

				for (int j = 0; j < 5; j++)
				{
					if (lpObj->pInventory[i].m_SocketOption[j] < 0xFE)
					{
						for (int k = 0; k < 250; k++)
						{
							if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btJewelIndex == lpObj->pInventory[i].m_SocketOption[j])
							{
								g_Log.Add("[PentagramJewelInfo_Inven][%s][%s] InvenNo = [%d] DBIndex = %d, ItemType = %d, ItemIndex = %d, MainAttribute = %d, CurRank = %d, 1RankN/L = %d/%d, 2RankN/L = %d/%d, 3RankN/L = %d/%d, 4RankN/L = %d/%d, 5RankN/L = %d/%d ",
									lpObj->AccountID, lpObj->Name, i,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btJewelIndex,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btItemType,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].wItemIndex,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btMainAttribute & 0x0F,
									(lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btMainAttribute & 0xF0) >> 4,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank1OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank1Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank2OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank2Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank3OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank3Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank4OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank4Level,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank5OptionNum,
									lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[k].btRank5Level);
							}
						}
					}
				}
			}
		}
	}

	if (JewelCnt > 0)
	{
		pMsg.btJewelCnt = JewelCnt;
		pMsg.btJewelPos = iJewelPos;
		PHeadSetW((LPBYTE)&pMsg, 0xE1, dwSize);
		memcpy(&Buff, &pMsg, sizeof(pMsg));
		wsDataCli.DataSend((char *)Buff, dwSize);
	}
}

struct PMSG_DEL_PENTAGRAMJEWEL
{
	PBMSG_HEAD h;
	int iUserGuid;
	char szAccountID[MAX_ACCOUNT_LEN + 1];
	char szName[MAX_ACCOUNT_LEN + 1];
	BYTE btJewelPos;
	BYTE btJewelIndex;
};

void CPentagramSystem::DBREQ_DelPentagramJewel(int aIndex, int iJewelPos, int iJewelIndex)
{
	PMSG_DEL_PENTAGRAMJEWEL pMsg;

	pMsg.iUserGuid = gObj[aIndex].DBNumber;
	memcpy(&pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN + 1);
	memcpy(&pMsg.szName, gObj[aIndex].Name, MAX_ACCOUNT_LEN + 1);
	pMsg.btJewelPos = iJewelPos;
	pMsg.btJewelIndex = iJewelIndex;

	PHeadSetB((LPBYTE)&pMsg, 0xE2, sizeof(pMsg));
	wsDataCli.DataSend((char*)&pMsg, pMsg.h.size);
}

struct PMSG_INSERT_PENTAGRAMJEWEL	// E3, S22 DataServer dump 14001FDA0 (EXEC IGC_PentagramInfoUpdate)
{
	PBMSG_HEAD h;	// 0
	int iUserGuid;	// 4
	char szAccountID[MAX_ACCOUNT_LEN + 1];	// 8
	char szName[MAX_ACCOUNT_LEN + 1];	// 13
	BYTE btJewelPos;	// 1E
	BYTE btJewelIndex;	// 1F
	int iItemType;	// 20
	int iItemIndex;	// 24
	BYTE btMainAttribute;	// 28
	BYTE btLevel;	// 29
	BYTE btRankOption[10];	// 2A - rank 1..5 option / level
	BYTE btSetOption;	// 34
};

void CPentagramSystem::DBREQ_InsertPentagramJewel(int aIndex, int iJewelPos, int iJewelIndex, int iItemType, int iItemIndex, int iMainAttribute, int iJewelLevel, BYTE btRank1, BYTE btRank1Level, BYTE btRank2, BYTE btRank2Level, BYTE btRank3, BYTE btRank3Level, BYTE btRank4, BYTE btRank4Level, BYTE btRank5, BYTE btRank5Level, BYTE btSetOption)
{
	PMSG_INSERT_PENTAGRAMJEWEL pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	pMsg.iUserGuid = gObj[aIndex].DBNumber;
	memcpy(&pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN + 1);
	memcpy(&pMsg.szName, gObj[aIndex].Name, MAX_ACCOUNT_LEN + 1);

	pMsg.btJewelPos = iJewelPos;
	pMsg.btJewelIndex = iJewelIndex;
	pMsg.iItemType = iItemType;
	pMsg.iItemIndex = iItemIndex;
	pMsg.btMainAttribute = iMainAttribute;
	pMsg.btLevel = iJewelLevel;
	pMsg.btRankOption[0] = btRank1;
	pMsg.btRankOption[1] = btRank1Level;
	pMsg.btRankOption[2] = btRank2;
	pMsg.btRankOption[3] = btRank2Level;
	pMsg.btRankOption[4] = btRank3;
	pMsg.btRankOption[5] = btRank3Level;
	pMsg.btRankOption[6] = btRank4;
	pMsg.btRankOption[7] = btRank4Level;
	pMsg.btRankOption[8] = btRank5;
	pMsg.btRankOption[9] = btRank5Level;
	pMsg.btSetOption = btSetOption;

	PHeadSetB((LPBYTE)&pMsg, 0xE3, sizeof(pMsg));
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
}

// 61:71 (dump 1405C2D60): a Slot of Radiance (14,313..316) opens the closed errtel slot 2..5 of a pentagram; 1 = opened,
// 2 = the slot is not closed, 0 = wrong items
BYTE CPentagramSystem::OpenPentagramSlot(int aIndex, int iPentagramPos, int iSlotItemPos)
{
	if (iPentagramPos < INVETORY_WEAR_SIZE || iPentagramPos >= MAIN_INVENTORY_SIZE || iSlotItemPos < INVETORY_WEAR_SIZE || iSlotItemPos >= MAIN_INVENTORY_SIZE ||
		ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == FALSE)
	{
		return 0;
	}

	LPOBJ lpObj = &gObj[aIndex];
	CItem * lpPentagram = &lpObj->pInventory[iPentagramPos];
	CItem * lpSlotItem = &lpObj->pInventory[iSlotItemPos];

	// dump 1405C2E0C: the item kind only (1405BC520), an expired period pentagram is not refused
	if (lpPentagram->IsItem() == FALSE || lpSlotItem->IsItem() == FALSE || this->IsKindPentagram(lpPentagram->m_Type) == false ||
		lpSlotItem->m_Type < ITEMGET(14,313) || lpSlotItem->m_Type > ITEMGET(14,316))
	{
		return 0;
	}

	int iSlot = lpSlotItem->m_Type - ITEMGET(14,312);

	if (lpPentagram->m_SocketOption[iSlot] != 0xFF)
	{
		return 2;
	}

	lpPentagram->m_SocketOption[iSlot] = 0xFE;
	GSProtocol.GCInventoryItemOneSend(aIndex, iPentagramPos);
	gObjInventoryDeleteItem(aIndex, iSlotItemPos);
	GSProtocol.GCInventoryItemDeleteSend(aIndex, iSlotItemPos, 0);

	g_Log.Add("[PentagramSlotOpen] [%s][%s] Pentagram:%d Slot:%d opened", lpObj->AccountID, lpObj->Name, lpPentagram->m_Type, iSlot + 1);
	return 1;
}

// S22 IGC.GameServer_R_dump.exe sub_1405BC590: by the ItemList attributes (KindA 25, KindB 43, MasteryPentagram), not by
// the 12,500..503 code range of the port
bool CPentagramSystem::IsMasteryPentagram(int ItemCode)
{
	if (ItemCode < 0 || ItemCode >= MAX_ITEMS)
	{
		return false;
	}

	ITEM_ATTRIBUTE * lpAttr = &ItemAttribute[ItemCode];

	return lpAttr->ItemKindA == ITEM_KIND_A_PENTAGRAM_MASTERY && lpAttr->ItemKindB == 43 && lpAttr->MasteryPentagram == true;
}

bool CPentagramSystem::IsMasteryErrtel(int ItemCode)
{
	return ItemCode >= ITEMGET(12,505) && ItemCode <= ITEMGET(12,508);
}

// dump 1405BC520
bool CPentagramSystem::IsKindPentagram(int ItemCode)
{
	return GetItemKindA(ItemCode) == ITEM_KIND_A_PENTAGRAM_MASTERY && GetItemKindB(ItemCode) == ITEM_KIND_B_PENTAGRAM_ITEM;
}

// dump 1405BC610: 12,505..508 or an errtel of PentagramJewelOptionValue (the 250 entries, type and index not 0)
bool CPentagramSystem::IsErrtel(int ItemCode)
{
	if (this->IsMasteryErrtel(ItemCode) == true)
	{
		return true;
	}

	for (int i = 0; i < 250; i++)
	{
		if (g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Type == 0 || g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Index == 0)
		{
			continue;
		}

		if (ItemCode == ITEMGET(g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Type, g_PentagramMixSystem.m_JewelItemOptionData[i].PentagramJewel_Index))
		{
			return true;
		}
	}

	return false;
}

// dump 1405BC740
bool CPentagramSystem::IsMithril(int ItemCode)
{
	return ItemCode == ITEMGET(12,144) || ItemCode == ITEMGET(12,145) || ItemCode == ITEMGET(12,148);
}

bool CPentagramSystem::LoadErrtelSetOptionScript(char *pchFileName)
{
	memset(this->m_ErrtelSetOption, 0, sizeof(this->m_ErrtelSetOption));
	this->m_iErrtelSetOptionCount = 0;
	this->m_vtErrtelSetOptionType.clear();
	this->m_iUpgradeSetOptionRate = 10000;

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(pchFileName);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("[PentagramSystem] PentagramSystem ErrtelSetOption Script file Load failed. (%s) (%s)", pchFileName, res.description());
		return false;
	}

	pugi::xml_node pentagramsystem = file.child("PentagramSystem");
	char szTemp[64];

	for (pugi::xml_node set = pentagramsystem.child("ErrtelSetOption").child("Set"); set && this->m_iErrtelSetOptionCount < MAX_ERRTEL_SET_OPTION; set = set.next_sibling("Set"))
	{
		ERRTEL_SET_OPTION * lpSet = &this->m_ErrtelSetOption[this->m_iErrtelSetOptionCount++];

		lpSet->ID = set.attribute("ID").as_int();

		for (int n = 0; n < 3; n++)
		{
			for (int k = 0; k < 2; k++)
			{
				sprintf(szTemp, "Set%dOptionIndex_%d", n + 2, k + 1);
				lpSet->OptionIndex[n][k] = set.attribute(szTemp).as_int(-1);

				sprintf(szTemp, "Set%dOptionValue_%d", n + 2, k + 1);
				lpSet->OptionValue[n][k] = set.attribute(szTemp).as_int(-1);
			}
		}
	}

	pugi::xml_node settype = pentagramsystem.child("ErrtelSetOptionType");
	this->m_iUpgradeSetOptionRate = settype.attribute("UpgradeSetOptionRate").as_int(10000);

	for (pugi::xml_node errtel = settype.child("Errtel"); errtel; errtel = errtel.next_sibling("Errtel"))
	{
		ERRTEL_SET_OPTION_TYPE Type;
		int iRateSum = 0;

		Type.ItemCode = ITEMGET(errtel.attribute("Cat").as_int(-1), errtel.attribute("Index").as_int(-1));

		for (int n = 0; n < 3; n++)
		{
			sprintf(szTemp, "SetOptionID%d", n + 1);
			Type.SetID[n] = errtel.attribute(szTemp).as_int(-1);

			sprintf(szTemp, "Rate%d", n + 1);
			Type.Rate[n] = errtel.attribute(szTemp).as_int(-1);

			if (Type.Rate[n] > 0)
			{
				iRateSum += Type.Rate[n];
			}
		}

		if (this->IsPentagramJewel(Type.ItemCode) == false)
		{
			continue;
		}

		if (iRateSum != 0 && iRateSum != 1000000)
		{
			g_Log.MsgBox("Sum of RateX for Item: %d,%d, not qual to 1000000, correct the settings in ErrtelSetOption.xml", Type.ItemCode / 512, Type.ItemCode % 512);
		}

		this->m_vtErrtelSetOptionType.push_back(Type);
	}

	return true;
}

// dump 1405BE120: set of a mastery errtel drawn from a weight pool (14064D400 / 14064D500 / 14064D590 by weight) of the SetIDs of its
// ErrtelSetOptionType row with a Rate above 0, so one of them always comes out; -1 (0xFF) when the item has no row, 0 (the empty
// pool) when no Rate is above 0
BYTE CPentagramSystem::GetRandomErrtelSetOption(int iItemCode)
{
	for (std::vector<ERRTEL_SET_OPTION_TYPE>::iterator it = this->m_vtErrtelSetOptionType.begin(); it != this->m_vtErrtelSetOptionType.end(); it++)
	{
		if (it->ItemCode != iItemCode)
		{
			continue;
		}

		TRandomPoolMgr SetPool;	// the dump keeps one pool in the object (141EB7AF8), cleared at each call

		SetPool.InitPool();

		for (int n = 0; n < 3; n++)
		{
			if (it->Rate[n] > 0)
			{
				SetPool.AddValue(it->SetID[n], it->Rate[n]);
			}
		}

		return (BYTE)SetPool.GetRandomValue(eRANDOMPOOL_BY_WEIGHT);
	}

	return 0xFF;
}

// dump 1405BDDC0 / 1405BDF40: 2..4 inserted errtels of the same set give the Set2..Set4 options (ErrtelSetOptionList values in PD)
void CPentagramSystem::CalcErrtelSetOption(LPOBJ lpObj, CItem *lpPentagram)
{
	memset(lpObj->m_PlayerData->m_wErrtelSetOption, 0, sizeof(lpObj->m_PlayerData->m_wErrtelSetOption));

	if (lpPentagram == NULL || lpPentagram->IsItem() == FALSE)
	{
		return;
	}

	int iSetCount[MAX_ERRTEL_SET_OPTION] = { 0 };

	for (int i = 0; i < 5; i++)
	{
		BYTE btJewelIndex = lpPentagram->m_SocketOption[i];

		if (btJewelIndex >= 0xFE)
		{
			continue;
		}

		for (int j = 0; j < 250; j++)
		{
			PENTAGRAMJEWEL_INFO * lpInfo = &lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j];

			if (lpInfo->btJewelIndex != btJewelIndex)
			{
				continue;
			}

			if (lpInfo->btSetOption != 0xFF && this->IsMasteryErrtel(ITEMGET(lpInfo->btItemType, lpInfo->wItemIndex)) == true)
			{
				for (int n = 0; n < this->m_iErrtelSetOptionCount; n++)
				{
					if (this->m_ErrtelSetOption[n].ID == lpInfo->btSetOption)
					{
						iSetCount[n]++;
						break;
					}
				}
			}

			break;
		}
	}

	for (int n = 0; n < this->m_iErrtelSetOptionCount; n++)
	{
		for (int iTier = 0; iTier < 3 && iTier < iSetCount[n] - 1; iTier++)
		{
			for (int k = 0; k < 2; k++)
			{
				int iIndex = this->m_ErrtelSetOption[n].OptionIndex[iTier][k];
				int iValue = this->m_ErrtelSetOption[n].OptionValue[iTier][k];

				if (iIndex >= 0 && iIndex < MAX_ERRTEL_SET_OPTION_INDEX && iValue > 0)
				{
					lpObj->m_PlayerData->m_wErrtelSetOption[iIndex] += iValue;
				}
			}
		}
	}
}

// combat values of the errtel sets (ErrtelSetOptionList 7..9); the elemental ones are added in CObjAttack::GetElementalDamage.
// Dump 140586E00: 8 (Attack/Wizardry) and 7 go to the wizardry only, 9 to the wizardry and the curse. The others are not
// added here: 2 (Max Attack) only goes to the max damage at hit time (CObjAttack::GetAttackDamage 140573DDF), 3 (Defense)
// is added to the defense before its * 10 / 20 (CalcCharacter 140580439) and 6 (Attack Power) is added at hit time next to
// the set skill damage (GetAttackDamage 140573230, summoner 1405757C6, wizard 1405761C7 / 14057645E / 140576A92, socket
// percent base 1404E5D44, stats window 14058AD5F)
void CPentagramSystem::ApplyErrtelSetOption(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	short * lpValue = lpObj->m_PlayerData->m_wErrtelSetOption;
	int iWizardry = lpValue[ERRTEL_SET_WIZARDRY] + lpValue[ERRTEL_SET_ATTACK_WIZARDRY] + lpValue[ERRTEL_SET_WIZARDRY_CURSE];

	lpObj->m_MagicDamageMin += iWizardry;
	lpObj->m_MagicDamageMax += iWizardry;
	lpObj->m_CurseDamageMin += lpValue[ERRTEL_SET_WIZARDRY_CURSE];
	lpObj->m_CurseDamageMax += lpValue[ERRTEL_SET_WIZARDRY_CURSE];
}

// options of a mastery pentagram (m_SetOption and m_ExtOption[0..2], (element << 5) | (defense << 4) | level, 0xFE = empty
// slot): elemental attack against that element (FormulaData ExcellentOption 7) or defense against it (8), dump 140577C30
int CPentagramSystem::GetEnhancedOptionValue(LPOBJ lpObj, int iElement, bool bDefense)
{
	if (lpObj->Type != OBJ_USER || iElement < 1 || iElement > 5)
	{
		return 0;
	}

	CItem * lpPentagram = &lpObj->pInventory[236];

	// dump 1405BC550: also not an expired period item; the m_IsValidItem check is ours (the dump gave the options of a
	// pentagram whose requirements are not met)
	if (lpPentagram->IsItem() == FALSE || lpPentagram->IsPeriodItemExpire() == TRUE || lpPentagram->m_IsValidItem == false || this->IsMasteryPentagram(lpPentagram->m_Type) == false)
	{
		return 0;
	}

	BYTE btOption[4] = { lpPentagram->m_SetOption, lpPentagram->m_ExtOption[0], lpPentagram->m_ExtOption[1], lpPentagram->m_ExtOption[2] };
	int iValue = 0;

	for (int i = 0; i < 4; i++)
	{
		if (btOption[i] >= 0xFE || (btOption[i] >> 5) != iElement || ((btOption[i] & 0x10) != 0) != bDefense)
		{
			continue;
		}

		double dArgs[2] = { (double)ItemAttribute[lpPentagram->m_Type].Level, (double)(btOption[i] & 0x0F) };
		double dValue = 0;

		if (g_FormulaData.GetValue(FORMULA_TYPE_EXCELLENT_OPTION, bDefense ? 8 : 7, dArgs, 2, dValue) == true)
		{
			iValue += (int)dValue;
		}
	}

	return iValue;
}

// the state checks of the dump jewel in / out (1405C11B0 / 1405C1D90): not while changing the map server, closing, in a
// transaction or with the trade / chaos box / dark trainer / Adniel window open (the out logs keep the in name of the dump)
static bool PentagramJewelCheckState(LPOBJ lpObj, const char * szFunc)
{
	if (lpObj->m_bMapSvrMoveReq == true)
	{
		g_Log.Add("[%s][Fail][%s][%s] Can not MapSvrMoveReq", szFunc, lpObj->AccountID, lpObj->Name);
		return false;
	}

	if (lpObj->m_State == 32)
	{
		g_Log.Add("[%s][Fail][%s][%s] State is OBJST_DELCMD", szFunc, lpObj->AccountID, lpObj->Name);
		return false;
	}

	if (lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.Add("[%s][Fail][%s][%s] Can not MapSvrMoveQuit", szFunc, lpObj->AccountID, lpObj->Name);
		return false;
	}

	if (lpObj->pTransaction == 1)
	{
		g_Log.Add("[%s][Fail][%s][%s] Transaction == 1, IF_TYPE : %d", szFunc, lpObj->AccountID, lpObj->Name, lpObj->m_IfState.type);
		return false;
	}

	if (lpObj->m_IfState.use == 1)
	{
		const char * szWindow = NULL;

		switch (lpObj->m_IfState.type)
		{
			case 1: szWindow = "Trade"; break;
			case 7: szWindow = "CHAOSBOX"; break;
			case 13: szWindow = "DARK_TRAINER"; break;
			case 21: szWindow = "PENTAGRAMMIXBOX"; break;
		}

		if (szWindow != NULL)
		{
			g_Log.Add("[%s][Fail][%s][%s] Can not PentagramJewel_IN using %s Window", szFunc, lpObj->AccountID, lpObj->Name, szWindow);
			return false;
		}
	}

	return true;
}

BOOL CPentagramSystem::PentagramJewel_IN(int aIndex, int iPentagramItemPos, int iJewelItemPos)
{
	if (!gObjIsConnected(aIndex))
	{
		return FALSE;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	if (lpObj->CloseType != -1)	// dump 1405C11B0
	{
		g_Log.Add("[PentagramJewel_IN][Fail][%s][%s] Can not CloseType %d", lpObj->AccountID, lpObj->Name, lpObj->CloseType);
		return FALSE;
	}

	if (PentagramJewelCheckState(lpObj, "PentagramJewel_IN") == false)
	{
		return FALSE;
	}

	if (iPentagramItemPos < 0 || iPentagramItemPos >= MAIN_INVENTORY_SIZE)
	{
		g_Log.Add("[PentagramJewel_IN][Fail][%s][%s] Invalid iPentagramItemPos", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	if (iJewelItemPos < 0 || iJewelItemPos >= MAIN_INVENTORY_SIZE)
	{
		g_Log.Add("[PentagramJewel_IN][Fail][%s][%s] Invalid iJewelItemPos", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	BYTE iDbJewelIndex = 0xFF;

	if (lpObj->pInventory[iPentagramItemPos].IsItem() == FALSE || lpObj->pInventory[iJewelItemPos].IsItem() == FALSE)
	{
		g_Log.Add("[PentagramJewel_IN] PentagramItem Is Not Exist [%s][%s]",
			lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	if (this->IsPentagramItem(&lpObj->pInventory[iPentagramItemPos]) == FALSE)
	{
		return FALSE;
	}

	if (this->IsPentagramJewel(&lpObj->pInventory[iJewelItemPos]) == FALSE)
	{
		return FALSE;
	}

	BYTE btItemType = ITEM_GET_TYPE(lpObj->pInventory[iJewelItemPos].m_Type);
	WORD wItemIndex = ITEM_GET_INDEX(lpObj->pInventory[iJewelItemPos].m_Type);
	BYTE btMainAttribute = lpObj->pInventory[iJewelItemPos].m_BonusSocketOption;
	BYTE iJewelKind = 0xFF;

	if (wItemIndex < 231)
	{
		iJewelKind = 0;
	}

	else if (wItemIndex >= 231 && wItemIndex < 240)
	{
		iJewelKind = 1;
	}

	else if (wItemIndex >= 241 && wItemIndex < 250)
	{
		iJewelKind = 2;
	}

	else if (wItemIndex >= 251 && wItemIndex < 260)
	{
		iJewelKind = 3;
	}

	else if (wItemIndex >= 261 && wItemIndex < 270)
	{
		iJewelKind = 4;
	}

	if (iJewelKind == 0xFF)
	{
		return FALSE;
	}

	if (lpObj->pInventory[iPentagramItemPos].m_SocketOption[iJewelKind] != 0xFE)
	{
		g_Log.Add("[PentagramJewel_IN] PentagramItem Socket is Not Empty [%s][%s]",
			lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	for (int index = 0; index < 250; index++)
	{
		bool bIndexExist = false;

		for (int i = 0; i < 250; i++)
		{
			if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex != 0xFF && lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex == index)
			{
				bIndexExist = true;
			}
		}

		if (!bIndexExist)
		{
			iDbJewelIndex = index;
			break;
		}
	}

	if (iDbJewelIndex == 0xFF)
	{
		return FALSE;
	}

	lpObj->pInventory[iPentagramItemPos].m_SocketOption[iJewelKind] = iDbJewelIndex;

	BYTE btJewelPos = 0;
	BYTE btJewelIndex = iDbJewelIndex;
	BYTE btJewelLevel = lpObj->pInventory[iJewelItemPos].m_Level;
	BYTE btRank1OptionNum = lpObj->pInventory[iJewelItemPos].m_SocketOption[0] & 0x0F;
	BYTE btRank1Level = (lpObj->pInventory[iJewelItemPos].m_SocketOption[0] & 0xF0) >> 4;
	BYTE btRank2OptionNum = lpObj->pInventory[iJewelItemPos].m_SocketOption[1] & 0x0F;
	BYTE btRank2Level = (lpObj->pInventory[iJewelItemPos].m_SocketOption[1] & 0xF0) >> 4;
	BYTE btRank3OptionNum = lpObj->pInventory[iJewelItemPos].m_SocketOption[2] & 0x0F;
	BYTE btRank3Level = (lpObj->pInventory[iJewelItemPos].m_SocketOption[2] & 0xF0) >> 4;
	BYTE btRank4OptionNum = lpObj->pInventory[iJewelItemPos].m_SocketOption[3] & 0x0F;
	BYTE btRank4Level = (lpObj->pInventory[iJewelItemPos].m_SocketOption[3] & 0xF0) >> 4;
	BYTE btRank5OptionNum = lpObj->pInventory[iJewelItemPos].m_SocketOption[4] & 0x0F;
	BYTE btRank5Level = (lpObj->pInventory[iJewelItemPos].m_SocketOption[4] & 0xF0) >> 4;
	BYTE btSetOption = this->IsMasteryErrtel(lpObj->pInventory[iJewelItemPos].m_Type) ? lpObj->pInventory[iJewelItemPos].m_SetOption : 0xFF;

	for (int j = 0; j < 250; j++)
	{
		if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex == 0xFF)
		{
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelPos = 0;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex = iDbJewelIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btItemType = btItemType;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].wItemIndex = wItemIndex;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btMainAttribute = btMainAttribute;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btLevel = btJewelLevel;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1OptionNum = btRank1OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1Level = btRank1Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2OptionNum = btRank2OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2Level = btRank2Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3OptionNum = btRank3OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3Level = btRank3Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4OptionNum = btRank4OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4Level = btRank4Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5OptionNum = btRank5OptionNum;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5Level = btRank5Level;
			lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btSetOption = btSetOption;
			break;
		}
	}

	this->DBREQ_InsertPentagramJewel(aIndex, btJewelPos, btJewelIndex, btItemType, wItemIndex, btMainAttribute, btJewelLevel,
		btRank1OptionNum, btRank1Level, btRank2OptionNum, btRank2Level, btRank3OptionNum, btRank3Level, btRank4OptionNum, btRank4Level, btRank5OptionNum, btRank5Level, btSetOption);

	g_ItemRestriction.InheritRestriction(lpObj, &lpObj->pInventory[iJewelItemPos], &lpObj->pInventory[iPentagramItemPos]);	// dump 1405C11B0: restricted errtel -> restricted pentagram
	gObjInventoryDeleteItem(aIndex, iJewelItemPos);
	GSProtocol.GCInventoryItemDeleteSend(aIndex, iJewelItemPos, 0);
	GSProtocol.GCAnsInJewelPentagramItem(aIndex,1,btJewelPos,btJewelIndex,btItemType,wItemIndex,btMainAttribute,btJewelLevel,btRank1OptionNum,btRank1Level,btRank2OptionNum,btRank2Level,btRank3OptionNum,btRank3Level,btRank4OptionNum,btRank4Level,btRank5OptionNum,btRank5Level,btSetOption);	// dump 1405C19CB
	GSProtocol.GCInventoryItemOneSend(aIndex, iPentagramItemPos);
	BYTE btInOutResult = TRUE;
	GSProtocol.GCAnsPentagramJewelInOut(aIndex, 1);

	BYTE ExOption[MAX_EXOPTION_SIZE];
	ItemIsBufExOption(ExOption, &lpObj->pInventory[iPentagramItemPos]);

	g_Log.Add("[PentagramJewel_IN] User:%s(%s) Item:[%s,%d,%d,%d,%d]serial:[%I64d] Dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] Socket[%d,%d,%d,%d,%d], \t\t\t BonusOption[%d] JewelType:%d, JewelIndex:%d, DBIndex:%d, MainAttribute:%d, CurRank:%d, 1RankN/L:%d, 2RankN/L:%d, 3RankN/L:%d, 4RankN/L:%d, 5RankN/L:%d",
		lpObj->AccountID, lpObj->Name, lpObj->pInventory[iPentagramItemPos].GetName(),
		lpObj->pInventory[iPentagramItemPos].m_Level, lpObj->pInventory[iPentagramItemPos].m_Option1,
		lpObj->pInventory[iPentagramItemPos].m_Option2, lpObj->pInventory[iPentagramItemPos].m_Option3,
		lpObj->pInventory[iPentagramItemPos].m_Number, (int)lpObj->pInventory[iPentagramItemPos].m_Durability,
		ExOption[0], ExOption[1], ExOption[2], ExOption[3], ExOption[4], ExOption[5], ExOption[6],
		lpObj->pInventory[iPentagramItemPos].m_SetOption, lpObj->pInventory[iPentagramItemPos].m_ItemOptionEx >> 7,
		g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pInventory[iPentagramItemPos]), g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pInventory[iPentagramItemPos]),
		lpObj->pInventory[iPentagramItemPos].m_SocketOption[0], lpObj->pInventory[iPentagramItemPos].m_SocketOption[1],
		lpObj->pInventory[iPentagramItemPos].m_SocketOption[2], lpObj->pInventory[iPentagramItemPos].m_SocketOption[3],
		lpObj->pInventory[iPentagramItemPos].m_SocketOption[4], lpObj->pInventory[iPentagramItemPos].m_BonusSocketOption,
		btItemType, wItemIndex, btJewelIndex, btMainAttribute & 0x0F, (btMainAttribute & 0xF0) >> 4,
		btRank1OptionNum, btRank1Level, btRank2OptionNum, btRank2Level, btRank3OptionNum, btRank3Level,
		btRank4OptionNum, btRank4Level, btRank5OptionNum, btRank5Level);

	return TRUE;
}

BOOL CPentagramSystem::PentagramJewel_OUT(int aIndex, int iPentagramItemPos, BYTE btSocketIndex, BYTE *btJewelPos, BYTE *btJewelDBIndex, int iBlessItemPos)
{
	if (!gObjIsConnected(aIndex))
	{
		return FALSE;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return FALSE;
	}

	if (PentagramJewelCheckState(lpObj, "PentagramJewel_OUT") == false)	// dump 1405C1D90
	{
		return FALSE;
	}

	if (iPentagramItemPos < 0 || iPentagramItemPos >= MAIN_INVENTORY_SIZE)
	{
		g_Log.Add("[PentagramJewel_OUT][Fail][%s][%s] Invalid iPentagramItemPos ", lpObj->AccountID, lpObj->Name);
		return FALSE;
	}

	if (lpObj->pInventory[iPentagramItemPos].IsItem() == FALSE)
	{
		return FALSE;
	}

	if (this->IsPentagramItem(&lpObj->pInventory[iPentagramItemPos]) == FALSE)
	{
		return FALSE;
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[iPentagramItemPos], g_ItemRestriction.m_bAllowPentagramOut) == true)	// dump 1405C1F96
	{
		return FALSE;
	}

	if (btSocketIndex < 0 || btSocketIndex > 4) // additional check
	{
		return FALSE;
	}

	BYTE iJewelDBIndex = lpObj->pInventory[iPentagramItemPos].m_SocketOption[btSocketIndex];

	if (iJewelDBIndex >= 0xFE)
	{
		return FALSE;
	}

	int iJewelRankCount = 0;
	BYTE iJewelLevel = 0xFF;
	int iOutRate = 0;
	int iReturnValue = 0;
	BYTE iItemType = 0xFF;
	WORD iItemIndex = 0xFFFF;

	for (int i = 0; i < 250; i++)
	{
		if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex == iJewelDBIndex)
		{
			if ((lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum & 0x0F) != 0x0F)
				iJewelRankCount++;
			if ((lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum & 0x0F) != 0x0F)
				iJewelRankCount++;
			if ((lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum & 0x0F) != 0x0F)
				iJewelRankCount++;
			if ((lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum & 0x0F) != 0x0F)
				iJewelRankCount++;
			if ((lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum & 0x0F) != 0x0F)
				iJewelRankCount++;

			iJewelLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btLevel;
			iItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType;
			iItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex;

			for (int j = 0; j < 55; j++)
			{
				if (this->m_JewelOutRate[j].JewelRank == iJewelRankCount &&
					this->m_JewelOutRate[j].JewelLevel == iJewelLevel)
				{
					iOutRate = this->m_JewelOutRate[j].OutRate;
					break;
				}
			}

			if (!iOutRate)
				return FALSE;

			BYTE btJewelPos = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelPos;
			BYTE btJewelDBIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btJewelIndex;

			bool bSureOut = false;

			// S22 (dump 1405C210E): errtels of a pentagram with DropLevel under 300 always come out (PentagramJewelOutRate.xml
			// header; the limit is a member of the dump's CPentagramSystem, 141EB7A78); from 300 the client may send the position
			// of a Blessing of Spirit (14,320) that guarantees the extraction and loses one durability
			if (ItemAttribute[lpObj->pInventory[iPentagramItemPos].m_Type].Level < 300)
			{
				bSureOut = true;
			}
			else if (iBlessItemPos >= 0 && iBlessItemPos <= 0xEE && lpObj->pInventory[iBlessItemPos].IsItem() == TRUE &&
				lpObj->pInventory[iBlessItemPos].m_Type == ITEMGET(14,320) && lpObj->pInventory[iBlessItemPos].m_Durability > 0.0f)
			{
				g_Log.Add("[PentagramJewel_OUT][%s][%s] Using Blessing of Spirit Item - JewelDBIndex = %d, ItemType = %d, ItemIndex = %d",
					lpObj->AccountID, lpObj->Name, btJewelDBIndex, iItemType, iItemIndex);

				bSureOut = true;
				lpObj->pInventory[iBlessItemPos].m_Durability -= 1.0f;
				GSProtocol.GCItemDurSend(aIndex, iBlessItemPos, (BYTE)lpObj->pInventory[iBlessItemPos].m_Durability, 0);

				if (lpObj->pInventory[iBlessItemPos].m_Durability <= 0.0f)
				{
					gObjInventoryDeleteItem(aIndex, iBlessItemPos);	// 140675AC0
					GSProtocol.GCInventoryItemDeleteSend(aIndex, iBlessItemPos, 0);	// 1405FDDE0
				}
			}

			if (bSureOut == false && (rand() % 10000) >= iOutRate)
			{
				g_Log.Add("[PentagramJewel_OUT][%s][%s] PentagramJewel Out Fail - JewelDBIndex = %d, ItemType = %d, ItemIndex = %d",
					lpObj->AccountID, lpObj->Name, btJewelDBIndex, iItemType, iItemIndex);

				iReturnValue = 2;
			}

			else
			{
				int iResultItemCode = ITEMGET(lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btItemType, lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].wItemIndex);
				int iItemDurability = ItemGetDurability(iResultItemCode, iJewelLevel, 0, 0);
				if (!CheckInventoryEmptySpace(lpObj, ItemAttribute[iResultItemCode].Height, ItemAttribute[iResultItemCode].Width))
					return 0x64;

				BYTE btSocketOption[5];
				btSocketOption[0] = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1OptionNum | 0x10 * lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank1Level;
				btSocketOption[1] = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2OptionNum | 0x10 * lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank2Level;
				btSocketOption[2] = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3OptionNum | 0x10 * lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank3Level;
				btSocketOption[3] = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4OptionNum | 0x10 * lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank4Level;
				btSocketOption[4] = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5OptionNum | 0x10 * lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btRank5Level;

				ItemSerialCreateSend(aIndex, 231, 0, 0, iResultItemCode, iJewelLevel, iItemDurability, 0, 0, 0, 0, 0, lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btSetOption, 0, btSocketOption, lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[i].btMainAttribute);
				g_Log.Add("[PentagramJewel_OUT][%s][%s] PentagramJewel Out Success - JewelDBIndex = %d, ItemType = %d, ItemIndex = %d",
					lpObj->AccountID, lpObj->Name, iJewelDBIndex, iItemType, iItemIndex);
			}

			lpObj->pInventory[iPentagramItemPos].m_SocketOption[btSocketIndex] = 0xFE;
			this->DelPentagramJewelInfo(aIndex, 0, iJewelDBIndex);
			GSProtocol.GCInventoryItemOneSend(aIndex, iPentagramItemPos);
			return iReturnValue;
		}
	}

	return iReturnValue;
}

bool CPentagramSystem::GCTransPentagramJewelViewInfo(int aIndex, CItem *lpItemData)
{
	PMSG_PENTAGRAMJEWEL_INFO pMsg;
	PENTAGRAMJEWEL_INFO m_PentagramJewelInfo;
	int dwSize = 8;
	int iJewelCount = 0;

	BYTE Buff[4096];
	memset(&Buff, 0x00, sizeof(Buff));

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return false;
	}

	int TargetIndex = lpObj->TargetNumber;
	LPOBJ lpTargetObj = &gObj[TargetIndex];

	if (lpTargetObj->Type != OBJ_USER)
	{
		return false;
	}

	if (lpItemData->IsItem() == FALSE)
	{
		return false;
	}

	if (this->IsPentagramItem(lpItemData) == false)
	{
		return false;
	}

	for (int i = 0; i < 5; i++)
	{
		if (lpItemData->m_SocketOption[i] < 0xFE)
		{
			for (int j = 0; j < 250; j++)
			{
				if (lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex == lpItemData->m_SocketOption[i])
				{
					m_PentagramJewelInfo.btJewelPos = 2;
					m_PentagramJewelInfo.btJewelIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex;
					m_PentagramJewelInfo.btItemType = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btItemType;
					m_PentagramJewelInfo.wItemIndex = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].wItemIndex;
					m_PentagramJewelInfo.btMainAttribute = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btMainAttribute;
					m_PentagramJewelInfo.btLevel = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btLevel;
					m_PentagramJewelInfo.btRank1OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1OptionNum;
					m_PentagramJewelInfo.btRank1Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank1Level;
					m_PentagramJewelInfo.btRank2OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2OptionNum;
					m_PentagramJewelInfo.btRank2Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank2Level;
					m_PentagramJewelInfo.btRank3OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3OptionNum;
					m_PentagramJewelInfo.btRank3Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank3Level;
					m_PentagramJewelInfo.btRank4OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4OptionNum;
					m_PentagramJewelInfo.btRank4Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank4Level;
					m_PentagramJewelInfo.btRank5OptionNum = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5OptionNum;
					m_PentagramJewelInfo.btRank5Level = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btRank5Level;
					m_PentagramJewelInfo.btSetOption = lpObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btSetOption;
					memcpy(&Buff[dwSize], &m_PentagramJewelInfo, sizeof(m_PentagramJewelInfo));
					dwSize += sizeof(m_PentagramJewelInfo);
					iJewelCount++;
					break;
				}
			}
		}
	}

	if (iJewelCount > 0)
	{
		pMsg.btResult = TRUE;
		pMsg.btJewelCnt = iJewelCount;
		pMsg.btJewelPos = 2;
		PHeadSubSetW((LPBYTE)&pMsg, 0xEE, 0x01, dwSize);
		memcpy(&Buff, &pMsg, sizeof(pMsg));

		IOCP.DataSend(TargetIndex, Buff, dwSize);

		return true;
	}

	return false;
}

// S22 IGC.GameServer_R_dump.exe sub_1405C2830: FALSE for a pentagram of the trade box with durability below 1.0
BOOL CPentagramSystem::IsEnableToTradePentagramItem(LPOBJ lpObj)
{
	for (int i = 0; i < TRADE_BOX_SIZE; i++)
	{
		if (lpObj->Trade[i].IsItem() == TRUE && this->IsPentagramItem(&lpObj->Trade[i]) == true)
		{
			if (lpObj->Trade[i].m_Durability < 1.0)
			{
				return FALSE;
			}
		}
	}

	return TRUE;
}

BOOL CPentagramSystem::IsEnableTransPentagramJewelInfo(int aIndex, int targetIndex)
{
	BOOL bRet = TRUE;
	BYTE iTargetDBJewelIndex = 0xFF;

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[targetIndex];

	for (int n = 0; n < TRADE_BOX_SIZE; n++)
	{
		if (lpObj->Trade[n].IsItem() == TRUE && this->IsPentagramItem(&lpObj->Trade[n]) == true)
		{
			for (int i = 0; i < 5; i++)
			{
				if (lpObj->Trade[n].m_SocketOption[i] < 0xFE)
				{
					for (int index = 0; index < 250; index++)
					{
						BOOL bIndexExist = FALSE;

						for (int j = 0; j < 250; j++)
						{
							if (lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex != 0xFF)
							{
								if (lpTargetObj->m_PlayerData->m_PentagramJewelInfo_Inven[j].btJewelIndex == index)
								{
									bIndexExist = TRUE;
								}
							}
						}

						if (!bIndexExist)
						{
							iTargetDBJewelIndex = index;
							break;
						}
					}

					if (iTargetDBJewelIndex == 0xFF)
					{
						g_Log.Add("[IsEnableTransPentagramJewelInfo][%s][%s] PentagramJewelIndex Area Not Exist!!",
							lpTargetObj->AccountID, lpTargetObj->Name);

						bRet = FALSE;
					}
				}
			}
		}

		if (lpTargetObj->Trade[n].IsItem() == TRUE && this->IsPentagramItem(&lpTargetObj->Trade[n]) == true)
		{
			for (int i = 0; i < 5; i++)
			{
				if (lpTargetObj->Trade[n].m_SocketOption[i] < 0xFE)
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
							iTargetDBJewelIndex = index;
							break;
						}
					}

					if (iTargetDBJewelIndex == 0xFF)
					{
						g_Log.Add("[IsEnableTransPentagramJewelInfo][%s][%s] PentagramJewelIndex Area Not Exist!!",
							lpObj->AccountID, lpObj->Name);

						bRet = FALSE;
					}
				}
			}
		}
	}

	return bRet;
}

int CPentagramSystem::CheckOverlapMythrilPiece(int iIndex, int iItemType, int iMainAttribute)
{
	LPOBJ lpObj = &gObj[iIndex];

	for (int x = 0; x < MAIN_INVENTORY_SIZE; x++)
	{
		if (lpObj->pInventory[x].IsItem() == TRUE &&
			lpObj->pInventory[x].m_Type == iItemType &&
			(lpObj->pInventory[x].m_BonusSocketOption & 0x0F) == iMainAttribute)
		{
			int iITEM_DUR = lpObj->pInventory[x].m_Durability;

			if (iITEM_DUR >= 0 && iITEM_DUR <= IsOverlapItem(iItemType))
			{
				return x;
			}
		}
	}

	return -1;
}

BOOL CPentagramSystem::AddTradeCount(OBJECTSTRUCT *lpObj, int source, int target)
{
	if (source < 0 || source > MAIN_INVENTORY_SIZE - 1)
	{
		return FALSE;
	}

	if (target < 0 || target > MAIN_INVENTORY_SIZE - 1)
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

	if (this->IsKindPentagram(lpObj->pInventory[target].m_Type) == FALSE)
	{
		return FALSE;
	}

	if (lpObj->pInventory[target].m_Durability >= 255.0)
	{
		return FALSE;
	}

	lpObj->pInventory[target].m_Durability += 1.0;
	g_Log.Add("[%s][%s] After using Add Trade Count Stamp(%I64d) : (%s) serial:(%I64d) TradeCount:%d-->%d",
		lpObj->AccountID, lpObj->Name, lpObj->pInventory[source].m_Number, lpObj->pInventory[target].GetName(), lpObj->pInventory[target].m_Number,
		int(lpObj->pInventory[target].m_Durability - 1.0), int(lpObj->pInventory[target].m_Durability));

	return TRUE;
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

// S22 IGC.GameServer_R_dump.exe sub_1405BE200: element of a drop with Element -1, PentagramItemDropRate.xml ServerElementRate of this
// server code: roll 1..10000 over Fire, Water, Earth, Wind, Dark (cumulative), 0 when no rate hits; random 1..5 when the server is not
// listed. The result is always ORed with 0x10 (rank 1, 1405BE26C); the -2 path of the drops (random 1..5) has no 0x10.
int CPentagramSystem::GetServerDropElement()
{
	int iElement = 0;
	bool bFindServer = false;

	for (int i = 0; i < MAX_PENTAGRAM_SERVER_ATTRIBUTE; i++)
	{
		if (this->m_ServerAttributeDefine[i].ServerIndex != g_ConfigRead.server.GetGameServerCode())
		{
			continue;
		}

		int iRates[5] = { this->m_ServerAttributeDefine[i].FireRate, this->m_ServerAttributeDefine[i].WaterRate,
			this->m_ServerAttributeDefine[i].EarthRate, this->m_ServerAttributeDefine[i].WindRate, this->m_ServerAttributeDefine[i].DarkRate };
		int iRandNum = (int)(GetLargeRand() % 10000) + 1;	// dump LegendaryRand(1, 10000)
		int iSum = 0;

		bFindServer = true;

		for (int n = 0; n < 5; n++)
		{
			iSum += iRates[n];

			if (iRandNum < iSum)
			{
				iElement = n + 1;
				break;
			}
		}

		break;
	}

	if (bFindServer == false)
	{
		iElement = (int)(GetLargeRand() % 5) + 1;	// dump LegendaryRand(1, 5)
	}

	return iElement | 0x10;
}
