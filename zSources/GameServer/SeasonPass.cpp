//////////////////////////////////////////////////////////////////////
// SeasonPass.cpp
#include "StdAfx.h"
#include "MuunSystem.h"
#include "SeasonPass.h"
#include "VipSys.h"
#include "user.h"
#include "TLog.h"
#include "protocol.h"
#include "DSProtocol.h"
#include "GameMain.h"
#include "LargeRand.h"
#include "BuffEffectSlot.h"
#include "BuffEffect.h"
#include "GremoryCase.h"
#include "ObjCalCharacter.h"
#include "configread.h"
#include "winutil.h"
#include "gObjMonster.h"
#include "TRandomPoolMgr.h"

CSeasonPassMng g_SeasonPassMng;

#pragma pack (1)
struct SDHP_REQ_SEASONPASS_LOAD	// C1 78:00 / 78:03, 12 bytes
{
	PBMSG_HEAD2 h;
	int iCharacterNumber;	// 4
	int iIndex;	// 8
};

struct SDHP_ANS_SEASONPASS_LOAD	// C1 78:00, 56 bytes (DataServer dump 14002BD00)
{
	PBMSG_HEAD2 h;
	int iIndex;	// 4
	BYTE btResult;	// 8 - 0 none, 1 loaded, 2 DB error
	BYTE unk9[3];
	int iPassID;	// C
	BYTE btPassType;	// 10
	BYTE btPassLevel;	// 11
	BYTE unk12[2];
	int iPassExp;	// 14
	int iTicketCount;	// 18
	int iSpecialPoint;	// 1C
	int iCompleteMission;	// 20
	int iTodayExp;	// 24
	BYTE btRewardLevel[3];	// 28 - mu / gold / premium
	BYTE unk2B[5];
	INT64 i64LastLogin;	// 30
};

struct SDHP_REQ_SEASONPASS_SAVE	// C1 78:01, 48 bytes (DataServer dump 14002BF70)
{
	PBMSG_HEAD2 h;
	int iCharacterNumber;	// 4
	int iPassID;	// 8
	BYTE btPassType;	// C
	BYTE btPassLevel;	// D
	BYTE unkE[2];
	int iPassExp;	// 10
	int iTicketCount;	// 14
	int iSpecialPoint;	// 18
	int iCompleteMission;	// 1C
	int iTodayExp;	// 20
	BYTE btRewardLevel[3];	// 24
	BYTE unk27;
	INT64 i64LastLogin;	// 28
};

struct SDHP_REQ_SEASONPASS_CHARACTER	// C1 78:02 / 78:05, 8 bytes
{
	PBMSG_HEAD2 h;
	int iCharacterNumber;	// 4
};

struct SEASONPASS_MISSION_ROW	// 8 bytes, IGC_SeasonPassMission
{
	BYTE btIndex;
	BYTE btType;
	BYTE btStep;
	BYTE unk3;
	int iAmount;
};

struct SDHP_SEASONPASS_MISSION_LIST	// C2 78:03 answer, 16 + count * 8
{
	PWMSG_HEAD2 h;
	BYTE unk5[3];
	int iValue;	// 8 - user index
	BYTE btResult;	// C
	BYTE btCount;	// D
	BYTE unkE[2];
};

struct SDHP_REQ_SEASONPASS_MISSION_SAVE	// C2 78:04, 16 + count * 8: DataServer 14002C370 reads btCount at +0x0C
{
	PWMSG_HEAD2 h;
	BYTE unk5[3];
	int iCharacterNumber;	// 8
	BYTE btCount;	// C
	BYTE unkD[3];
};

// client 0x34

struct PMSG_SEASONPASS_TICKET_ADDED	// C1 34:01, 12 bytes
{
	PBMSG_HEAD2 h;
	int iReserved;	// 4
	int iTicketCount;	// 8
};

struct PMSG_SEASONPASS_MISSION_LIST	// C2 34:06, 7 + count * 8
{
	PWMSG_HEAD2 h;
	BYTE btReserved;	// 5
	BYTE btCount;	// 6
};

struct PMSG_SEASONPASS_DAILY_RESET	// C1 34:09, 4 bytes
{
	PBMSG_HEAD2 h;
};

struct PMSG_SEASONPASS_SHOP_PRICE_HEAD	// C1 34:0C, 5 + count * 6
{
	PBMSG_HEAD2 h;
	BYTE btCount;	// 4
};

struct PMSG_SEASONPASS_SHOP_PRICE	// 6 bytes
{
	WORD wItemCode;	// 0
	WORD wID;	// 2
	WORD wPrice;	// 4
};

struct PMSG_SEASONPASS_SHOP_ITEM	// 1 + MAX_ITEM_INFO, after PMSG_SHOPITEMCOUNT (C2 31, type 28)
{
	BYTE btPos;	// 0
	BYTE btItemInfo[MAX_ITEM_INFO];	// 1
};

struct PMSG_SEASONPASS_REWARD_INFO	// C1 34:0D, 8 bytes
{
	PBMSG_HEAD2 h;
	BYTE btFail;	// 4
	BYTE btRewardLevel[3];	// 5: MU / Gold / Premium
};

struct PMSG_SEASONPASS_PASS_TYPE	// C1 34:0E, 6 bytes
{
	PBMSG_HEAD2 h;
	BYTE btFlag;	// 4: 1 = Gold / Premium pass
	BYTE btReserved;
};

struct PMSG_SEASONPASS_SPECIAL_POINT_INFO	// C1 34:0F, 28 bytes
{
	PBMSG_HEAD2 h;
	int iLevelExp;	// 4: EXP in the level
	int iSpecialPoint;	// 8
	int iTicketsToNextLevel;	// 12
	int iTicketsToMaxLevel;	// 16
	BYTE btMissionDone;	// 20: missions done today
	BYTE btMissionInProgress;	// 21
	BYTE btReserved[2];
	int iTodayExp;	// 24
};

struct PMSG_SEASONPASS_SPECIAL_POINT	// C1 34:10, 12 bytes
{
	PBMSG_HEAD2 h;
	int iSpecialPoint;	// 4
	int iSpecialPointPerTicket;	// 8
};

struct PMSG_SEASONPASS_REWARD_LEVEL	// C1 34:11, 9 bytes
{
	PBMSG_HEAD2 h;
	BYTE btReserved[2];
	BYTE btRewardLevel[3];	// 6
};

struct PMSG_SEASONPASS_MISSION_PROGRESS	// C1 34:12, 12 bytes
{
	PBMSG_HEAD2 h;
	BYTE btIndex;	// 4
	BYTE btType;	// 5
	BYTE btStep;	// 6
	BYTE btReserved;
	int iAmount;	// 8
};

struct PMSG_SEASONPASS_INFO	// C1 34:13, 28 bytes
{
	PBMSG_HEAD2 h;
	WORD wLevel;	// 4
	WORD wReserved;
	int iLevelExp;	// 8: EXP in the level
	int iLevelMaxExp;	// 12: EXP of the level
	BYTE btRewardLevel[3];	// 16: claimed rewards
	BYTE btGold;	// 19
	BYTE btPremium;	// 20
	BYTE btMissionDone;	// 21
	BYTE btMissionInProgress;	// 22
	BYTE btReserved;
	int iTodayExp;	// 24
};

struct PMSG_SEASONPASS_LEVEL_INFO	// C1 34:30, 24 bytes
{
	PBMSG_HEAD2 h;
	WORD wLevel;	// 4
	WORD wReserved;
	int iLevelExp;	// 8
	int iLevelMaxExp;	// 12
	int iTicketsToNextLevel;	// 16
	int iTicketsToMaxLevel;	// 20
};

struct PMSG_SEASONPASS_TICKET_INFO	// C1 34:33, 16 bytes
{
	PBMSG_HEAD2 h;
	int iTicketCount;	// 4
	int iTicketsToNextLevel;	// 8
	int iTicketsToMaxLevel;	// 12
};

struct PMSG_SEASONPASS_STATE	// C1 34:3B, 16 bytes
{
	PBMSG_HEAD2 h;
	int iActive;	// 4
	WORD wEndYear;	// 8
	WORD wEndMonth;	// 10
	WORD wEndDay;	// 12
	WORD wReserved;
};

struct PMSG_REQ_SEASONPASS_REWARD	// C1 34:05
{
	PBMSG_HEAD2 h;
	BYTE btType;	// 4: pass type
	BYTE btLevel;	// 5
};

struct PMSG_REQ_SEASONPASS_USE_TICKET	// C1 34:31
{
	PBMSG_HEAD2 h;
	int iUse;	// 4
	int iCount;	// 8
};

struct PMSG_REQ_SEASONPASS_SHOP_BUY	// C1 34:3A
{
	PBMSG_HEAD2 h;
	BYTE btItemID;	// 4
};
#pragma pack ()

static_assert(sizeof(PMSG_SEASONPASS_TICKET_ADDED) == 12, "PMSG_SEASONPASS_TICKET_ADDED size");
static_assert(sizeof(PMSG_SEASONPASS_MISSION_LIST) == 7, "PMSG_SEASONPASS_MISSION_LIST size");
static_assert(sizeof(PMSG_SEASONPASS_DAILY_RESET) == 4, "PMSG_SEASONPASS_DAILY_RESET size");
static_assert(sizeof(PMSG_SEASONPASS_SHOP_PRICE_HEAD) == 5, "PMSG_SEASONPASS_SHOP_PRICE_HEAD size");
static_assert(sizeof(PMSG_SEASONPASS_SHOP_PRICE) == 6, "PMSG_SEASONPASS_SHOP_PRICE size");
static_assert(sizeof(PMSG_SEASONPASS_REWARD_INFO) == 8, "PMSG_SEASONPASS_REWARD_INFO size");
static_assert(sizeof(PMSG_SEASONPASS_PASS_TYPE) == 6, "PMSG_SEASONPASS_PASS_TYPE size");
static_assert(sizeof(PMSG_SEASONPASS_SPECIAL_POINT_INFO) == 28, "PMSG_SEASONPASS_SPECIAL_POINT_INFO size");
static_assert(sizeof(PMSG_SEASONPASS_SPECIAL_POINT) == 12, "PMSG_SEASONPASS_SPECIAL_POINT size");
static_assert(sizeof(PMSG_SEASONPASS_REWARD_LEVEL) == 9, "PMSG_SEASONPASS_REWARD_LEVEL size");
static_assert(sizeof(PMSG_SEASONPASS_MISSION_PROGRESS) == 12, "PMSG_SEASONPASS_MISSION_PROGRESS size");
static_assert(sizeof(PMSG_SEASONPASS_INFO) == 28, "PMSG_SEASONPASS_INFO size");
static_assert(sizeof(PMSG_SEASONPASS_LEVEL_INFO) == 24, "PMSG_SEASONPASS_LEVEL_INFO size");
static_assert(sizeof(PMSG_SEASONPASS_TICKET_INFO) == 16, "PMSG_SEASONPASS_TICKET_INFO size");
static_assert(sizeof(SDHP_REQ_SEASONPASS_MISSION_SAVE) == 16, "SDHP_REQ_SEASONPASS_MISSION_SAVE size");
static_assert(sizeof(PMSG_SEASONPASS_STATE) == 16, "PMSG_SEASONPASS_STATE size");

// dump 140483530 (g_SeasonPassMng): disabled, no current pass, the 10 Mastery Horn Crystals of the drop table (140A75380 /
// 140A748B0: 20,126..133, 20,232 and 20,298), no drops today, the horn map table free (-1), the special shop disabled
CSeasonPassMng::CSeasonPassMng()
{
	static const int s_iHornItemCode[SEASONPASS_HORN_ITEMS] =
	{
		ITEMGET(20,126), ITEMGET(20,127), ITEMGET(20,128), ITEMGET(20,129), ITEMGET(20,130),
		ITEMGET(20,131), ITEMGET(20,132), ITEMGET(20,133), ITEMGET(20,232), ITEMGET(20,298)
	};

	this->m_bEnable = false;
	this->m_iCurrentPassID = -1;
	this->m_iMasteryHornMaxDropPerDay = 0;
	this->m_iHornDenominator = 0;
	this->m_btFreeUserPass = SEASONPASS_TYPE_MU;
	this->m_btVipUserPass = SEASONPASS_TYPE_MU;
	memcpy(this->m_iHornItemCode, s_iHornItemCode, sizeof(this->m_iHornItemCode));
	memset(this->m_iHornDropCount, 0, sizeof(this->m_iHornDropCount));
	memset(this->m_iHornMapItem, -1, sizeof(this->m_iHornMapItem));
	this->m_bSpecialShopEnable = false;
	this->m_iSpecialPointPerTicket = 0;
}

CSeasonPassMng::~CSeasonPassMng()
{

}

// dump 1402C17A0: the date "%d-%d-%d %d:%d" (sscanf_s) into a CTime (1402C1990: seconds 0, nDST -1). CTime throws (AtlThrow, an
// unhandled exception that ends the server) for a year before 1970, a month out of 1..12, a day out of 1..31, an hour out of
// 0..23, a minute out of 0..59 or a time mktime cannot make, and the fields missing from the text are left uninitialized.
// Guard: the missing fields are 0 and a date CTime refuses returns false
static bool ParseSeasonPassDate(const char * szDate, time_t & tTime)
{
	int iYear = 0;
	int iMonth = 0;
	int iDay = 0;
	int iHour = 0;
	int iMinute = 0;

	sscanf(szDate, "%d-%d-%d %d:%d", &iYear, &iMonth, &iDay, &iHour, &iMinute);

	if (iYear < 1970 || (unsigned int)(iMonth - 1) > 11 || (unsigned int)(iDay - 1) > 30 || (unsigned int)iHour > 23 || (unsigned int)iMinute > 59)
	{
		return false;
	}

	struct tm Time;
	memset(&Time, 0, sizeof(Time));
	Time.tm_year = iYear - 1900;
	Time.tm_mon = iMonth - 1;
	Time.tm_mday = iDay;
	Time.tm_hour = iHour;
	Time.tm_min = iMinute;
	Time.tm_sec = 0;
	Time.tm_isdst = -1;
	tTime = mktime(&Time);

	return tTime != -1;
}

// S22 IGC.GameServer_R_dump.exe sub_140483880: the lists are not cleared (a reload keeps the rows of the earlier load, the first
// row of a key kept, and adds the horn maps to the free slots), only the special shop list is; a file that does not load
// changes nothing
void CSeasonPassMng::Load(char *szFile)
{
	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(szFile);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("Error loading %s file (%s)", szFile, res.description());
		return;
	}

	pugi::xml_node main = file.child("SeasonPass");

	this->m_bEnable = main.attribute("Enable").as_bool(false);	// dump 1406EA4F0: pugi as_bool
	this->m_iMasteryHornMaxDropPerDay = main.attribute("MasteryHornMaxDropPerDay").as_int(100);	// dump 140483880: 100 when missing
	this->m_btFreeUserPass = main.attribute("FreeUserSeasonPass").as_int();
	this->m_btVipUserPass = main.attribute("VipUserSeasonPass").as_int();

	// dump 140483880: the passes are a map by ID (the first row of an ID kept), StartDate and EndDate parsed by 1402C17A0 before
	// the ID is looked up. Guard: a date CTime refuses (the dump ends there) leaves the pass out
	for (pugi::xml_node pass = main.child("PassInfo").child("Pass"); pass; pass = pass.next_sibling("Pass"))
	{
		SEASONPASS_PASS Pass;

		Pass.ID = pass.attribute("ID").as_int(0);

		bool bStart = ParseSeasonPassDate(pass.attribute("StartDate").as_string(""), Pass.tStart);
		bool bEnd = ParseSeasonPassDate(pass.attribute("EndDate").as_string(""), Pass.tEnd);

		if (bStart == false || bEnd == false)
		{
			g_Log.MsgBox("[SeasonPass] PassInfo: wrong StartDate / EndDate of Pass ID=%d (YYYY-MM-DD HH:MM, from 1970), skipped", Pass.ID);
			continue;
		}

		this->m_mapPass.insert(std::make_pair(Pass.ID, Pass));
	}

	// dump 140483880: Level is a BYTE key and the first row of a level is kept (140488670 / 1404886C0 read levels 0..20)
	for (pugi::xml_node exp = main.child("ExpTable").child("Exp"); exp; exp = exp.next_sibling("Exp"))
	{
		int iLevel = (BYTE)exp.attribute("Level").as_int(0);

		this->m_mapLevelExp.insert(std::make_pair(iLevel, exp.attribute("Amount").as_int(0)));
	}

	for (pugi::xml_node mission = main.child("MissionInfo").child("Mission"); mission; mission = mission.next_sibling("Mission"))
	{
		SEASONPASS_MISSION Mission;

		// dump 140483880: Type is a BYTE key (the first row of a type is kept), ReqAmount a WORD and MaxStep a BYTE, as
		// MissionProgress (140489100) compares them
		Mission.Type = (BYTE)mission.attribute("Type").as_int();
		Mission.GainExp = mission.attribute("GainExp").as_int();
		Mission.ReqAmount = (WORD)mission.attribute("ReqAmount").as_int();
		Mission.MaxStep = (BYTE)mission.attribute("MaxStep").as_int();
		this->m_mapMission.insert(std::make_pair(Mission.Type, Mission));
	}

	// dump 140483880: the rewards are a map by ID (the first row of an ID kept); Type, ItemCat, ItemDurability and PassType are
	// BYTEs, BuffNumber and ItemIndex WORDs, every field 0 when missing
	for (pugi::xml_node reward = main.child("RewardInfo").child("Reward"); reward; reward = reward.next_sibling("Reward"))
	{
		SEASONPASS_REWARD Reward;

		Reward.ID = reward.attribute("ID").as_int(0);
		Reward.Type = (BYTE)reward.attribute("Type").as_int(0);
		Reward.BuffNumber = (WORD)reward.attribute("BuffNumber").as_int(0);
		Reward.ItemCat = (BYTE)reward.attribute("ItemCat").as_int(0);
		Reward.ItemIndex = (WORD)reward.attribute("ItemIndex").as_int(0);
		Reward.ItemDurability = (BYTE)reward.attribute("ItemDurability").as_int(0);
		Reward.PassType = (BYTE)reward.attribute("PassType").as_int(0);
		this->m_mapReward.insert(std::make_pair(Reward.ID, Reward));
	}

	// dump 140483880: the reward list of a pass type (Type a BYTE key, the first Pass node of a type is kept) by pass level
	// (PassLevel a BYTE key, the first row of a level is kept) with the six reward IDs ID1..ID6 (0 when missing, -1 no reward)
	for (pugi::xml_node pass = main.child("RewardList").child("Pass"); pass; pass = pass.next_sibling("Pass"))
	{
		std::map<int, std::vector<int> > mapLevel;

		for (pugi::xml_node reward = pass.child("Reward"); reward; reward = reward.next_sibling("Reward"))
		{
			int iLevel = (BYTE)reward.attribute("PassLevel").as_int();

			if (mapLevel.find(iLevel) != mapLevel.end())
			{
				continue;
			}

			std::vector<int> & vtID = mapLevel[iLevel];
			char szTemp[16];

			for (int i = 0; i < SEASONPASS_REWARD_SLOTS; i++)
			{
				sprintf(szTemp, "ID%d", i + 1);
				vtID.push_back(reward.attribute(szTemp).as_int());
			}
		}

		this->m_mapRewardList.insert(std::make_pair((int)(BYTE)pass.attribute("Type").as_int(), mapLevel));
	}

	// dump 140483880: the buffs are a map by Number (a WORD, the first row of a Number kept) with Value1..Value20 (0 when missing)
	for (pugi::xml_node buff = main.child("BuffOption").child("Buff"); buff; buff = buff.next_sibling("Buff"))
	{
		SEASONPASS_BUFF Buff;
		char szTemp[16];

		Buff.Number = (WORD)buff.attribute("Number").as_int(0);

		for (int i = 0; i < SEASONPASS_MAX_LEVEL; i++)
		{
			sprintf(szTemp, "Value%d", i + 1);
			Buff.Value[i] = buff.attribute(szTemp).as_int(0);
		}

		this->m_mapBuff.insert(std::make_pair((int)Buff.Number, Buff));
	}

	// dump 140483880 (140484B32..14048513F): Denominator below 1 is 100000. An Item is one of the 10 horns of the constructor by
	// Cat * 512 + Index (-1 when missing); each of its MapNumber tokens (';', empty ones dropped, std::stoi) in 0..199 puts the
	// horn in the first free slot of that map row (none when the row is full) and counts, up to 10 maps an Item; the virtualized
	// 140508AA0 the dump also asks about the map passes every map (emulated: 147 and up need the IGC license feature 23, on in
	// the port). Guard: a token std::stoi refuses (an
	// exception that ends the server) is skipped
	pugi::xml_node horn = main.child("MasteryHornCrystalDrop");
	this->m_iHornDenominator = horn.attribute("Denominator").as_int(100000);

	if (this->m_iHornDenominator < 1)
	{
		this->m_iHornDenominator = 100000;
	}

	for (pugi::xml_node item = horn.child("Item"); item; item = item.next_sibling("Item"))
	{
		int iItemCode = item.attribute("Cat").as_int(-1) * MAX_SUBTYPE_ITEMS + item.attribute("Index").as_int(-1);
		std::string strMaps = item.attribute("MapNumber").as_string("");

		for (int iHorn = 0; iHorn < SEASONPASS_HORN_ITEMS; iHorn++)
		{
			if (this->m_iHornItemCode[iHorn] != iItemCode)
			{
				continue;
			}

			std::vector<char> vtMaps(strMaps.begin(), strMaps.end());
			int iMapCount = 0;

			vtMaps.push_back(0);

			for (char * lpToken = strtok(&vtMaps[0], ";"); lpToken != NULL; lpToken = strtok(NULL, ";"))
			{
				char * lpEnd = NULL;

				errno = 0;
				long lMap = strtol(lpToken, &lpEnd, 10);

				if (lpEnd == lpToken || errno == ERANGE)
				{
					continue;
				}

				if (lMap < 0 || lMap >= SEASONPASS_HORN_MAX_MAP)
				{
					continue;
				}

				for (int n = 0; n < SEASONPASS_HORN_ITEMS; n++)
				{
					if (this->m_iHornMapItem[lMap][n] == -1)
					{
						this->m_iHornMapItem[lMap][n] = iHorn;
						break;
					}
				}

				if (++iMapCount >= SEASONPASS_HORN_ITEM_MAPS)
				{
					break;
				}
			}
		}
	}

	// dump 140483880 (14048517E..14048557E): the special shop list is cleared; an ID out of 0..255 (-1 when missing), an item not
	// in ItemList.xml (Cat * 512 + Index, -1 when missing), a Durability out of 0..255 or a Price out of 1..65535 is a MsgBox; the
	// 41st good item a MsgBox that ends the list; an ID already in the list or an item code already in it a MsgBox
	pugi::xml_node shop = main.child("SpecialShop");
	this->m_bSpecialShopEnable = shop.attribute("Enable").as_bool(false);
	this->m_iSpecialPointPerTicket = shop.attribute("SpecialPointPerTicket").as_int(0);
	this->m_mapShopItem.clear();

	for (pugi::xml_node item = shop.child("Item"); item; item = item.next_sibling("Item"))
	{
		int iID = item.attribute("ID").as_int(-1);
		int iItemCode = item.attribute("Cat").as_int(-1) * MAX_SUBTYPE_ITEMS + item.attribute("Index").as_int(-1);
		int iDurability = item.attribute("Durability").as_int(0);
		int iPrice = item.attribute("Price").as_int(0);

		if ((unsigned int)iID > 255 || IsItem(iItemCode) == FALSE || (unsigned int)iDurability > 255 || (unsigned int)(iPrice - 1) > 65534)
		{
			g_Log.MsgBox("[SeasonPass] SpecialShop: wrong Item ID=%d (ID 0-255, Cat/Index in ItemList.xml, Durability 0-255, Price 1-65535)", iID);
			continue;
		}

		if (this->m_mapShopItem.size() >= SEASONPASS_SHOP_MAX_ITEMS)
		{
			g_Log.MsgBox("[SeasonPass] SpecialShop: more than %d items, Item ID=%d skipped", SEASONPASS_SHOP_MAX_ITEMS, iID);
			break;
		}

		bool bRepeated = this->m_mapShopItem.find(iID) != this->m_mapShopItem.end();

		for (std::map<int, SEASONPASS_SHOP_ITEM>::iterator it = this->m_mapShopItem.begin(); it != this->m_mapShopItem.end(); it++)
		{
			if (it->second.ItemCode == iItemCode)
			{
				bRepeated = true;
			}
		}

		if (bRepeated == true)
		{
			g_Log.MsgBox("[SeasonPass] SpecialShop: Item ID=%d repeats an ID or an item already in the shop, skipped", iID);
			continue;
		}

		SEASONPASS_SHOP_ITEM Item;

		Item.ID = (BYTE)iID;
		Item.ItemCode = (WORD)iItemCode;
		Item.Durability = (BYTE)iDurability;
		Item.Price = (WORD)iPrice;
		this->m_mapShopItem.insert(std::make_pair(iID, Item));
	}

	g_Log.Add("[SeasonPass] %s file loaded", szFile);
	this->FindCurrentPass();	// dump 1404855A3: after the log
}

// S22 IGC.GameServer_R_dump.exe sub_140489880: the first pass by ID whose dates contain now, whether the Season Pass is enabled
// or not
void CSeasonPassMng::FindCurrentPass()
{
	time_t tNow = time(NULL);

	this->m_iCurrentPassID = -1;

	for (std::map<int, SEASONPASS_PASS>::iterator it = this->m_mapPass.begin(); it != this->m_mapPass.end(); it++)
	{
		if (tNow >= it->second.tStart && tNow <= it->second.tEnd)
		{
			this->m_iCurrentPassID = it->second.ID;
			return;
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140489930: true when now is before the start or after the end of the current pass,
// false when the current pass ID is not in the pass map
bool CSeasonPassMng::IsCurrentPassOutOfDate()
{
	std::map<int, SEASONPASS_PASS>::iterator it = this->m_mapPass.find(this->m_iCurrentPassID);

	if (it == this->m_mapPass.end())
	{
		return false;
	}

	time_t tNow = time(NULL);

	return (tNow < it->second.tStart || tNow > it->second.tEnd);
}

// the user checks of the dump SeasonPass functions (140485640, 140486690, 140488730 ...): ObjectMaxRange, Type user and the SeasonPass
// info of the PlayerData (PlayerData+84256, not NULL here: a PlayerData), no connection state. bLoaded adds the manager enabled with
// a current pass (+8 / +12) and the info loaded (+8) with the current pass ID (+12)
SEASONPASS_USER * CSeasonPassMng::GetUser(int aIndex, bool bLoaded)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData == NULL)
	{
		return NULL;
	}

	SEASONPASS_USER * lpUser = &gObj[aIndex].m_PlayerData->m_SeasonPass;

	if (bLoaded == true && (lpUser->bLoaded == false || lpUser->iPassID != this->m_iCurrentPassID || this->IsActive() == false))
	{
		return NULL;
	}

	return lpUser;
}

// dump 140488610: -1 for an index out of range or a non user, the VIP pass for a VIP user (1404B65B0)
BYTE CSeasonPassMng::GetStartPassType(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return 0xFF;
	}

	return (g_VipSystem.IsVipUser(&gObj[aIndex]) == true) ? this->m_btVipUserPass : this->m_btFreeUserPass;
}

// dump 140488670 (called with the level - 1, 0..19): the ExpTable row of the level, 0 without one
int CSeasonPassMng::GetLevelExp(int iLevel)
{
	if (iLevel < 1 || iLevel > SEASONPASS_MAX_LEVEL)
	{
		return 0;
	}

	std::map<int, int>::iterator it = this->m_mapLevelExp.find(iLevel);
	return (it != this->m_mapLevelExp.end()) ? it->second : 0;
}

// dump 1404886C0: levels 0..20, 0 without an ExpTable row of the level or with the EXP already there
int CSeasonPassMng::GetTicketsToLevel(int iExp, int iLevel)
{
	if (iExp < 0 || (unsigned int)iLevel > SEASONPASS_MAX_LEVEL)
	{
		return 0;
	}

	std::map<int, int>::iterator it = this->m_mapLevelExp.find(iLevel);

	if (it == this->m_mapLevelExp.end())
	{
		return 0;
	}

	int iNeed = it->second - iExp;
	return (iNeed > 0) ? (iNeed + SEASONPASS_TICKET_EXP - 1) / SEASONPASS_TICKET_EXP : 0;
}

int CSeasonPassMng::GetMissionsInProgress(SEASONPASS_USER *lpUser)
{
	int iCount = 0;

	for (std::map<int, SEASONPASS_USER_MISSION>::iterator it = lpUser->mapMission.begin(); it != lpUser->mapMission.end(); it++)
	{
		std::map<int, SEASONPASS_MISSION>::iterator itMission = this->m_mapMission.find(it->second.btType);

		if (it->second.iAmount > 0 && itMission != this->m_mapMission.end() && it->second.btStep < itMission->second.MaxStep)
		{
			iCount++;
		}
	}

	return iCount;
}

// S22 IGC.GameServer_R_dump.exe sub_140489520 (TimerProcQueue timer 1004): the pass is searched again on every call while there
// is no current pass or the current one is out of its dates (140489930), not on a one minute timer
void CSeasonPassMng::Run()
{
	if (this->m_iCurrentPassID == -1 || this->IsCurrentPassOutOfDate() == true)
	{
		int iPrevPassID = this->m_iCurrentPassID;
		this->FindCurrentPass();

		if (this->m_iCurrentPassID != iPrevPassID)
		{
			if (this->m_iCurrentPassID == -1)
			{
				g_Log.Add("[SeasonPass] Season Pass not active.");
			}
			else
			{
				g_Log.Add("[SeasonPass] Current Season Pass ID: %d", this->m_iCurrentPassID);
			}

			// dump 140489520: every logged user (Connected >= 2), the pass info is cleared (140483490) before both branches; the
			// ticket count and the special points are kept
			for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
			{
				if (gObj[n].Connected < PLAYER_LOGGED || gObj[n].Type != OBJ_USER)
				{
					continue;
				}

				SEASONPASS_USER * lpUser = &gObj[n].m_PlayerData->m_SeasonPass;

				lpUser->ClearInfo();

				if (this->m_iCurrentPassID == -1)
				{
					lpUser->bLoaded = false;
					this->ApplyBuffs(n);
					this->GCSendPassState(n);
					this->GCSendRewardLevel(n);
					this->GDReqDelete(n);
				}
				else
				{
					// the free pass, or the start pass of 140488610 when it is not 0
					lpUser->iPassID = this->m_iCurrentPassID;
					lpUser->btPassType = SEASONPASS_TYPE_MU;
					lpUser->bLoaded = true;

					BYTE btStartType = this->GetStartPassType(n);

					if (btStartType != SEASONPASS_TYPE_MU)
					{
						lpUser->btPassType = btStartType;
					}

					this->ApplyBuffs(n);
					this->GCSendPassState(n);
					this->GCSendPassInfo(n);
					this->GCSendDailyReset(n);
				}
			}

			this->ResetHornDropCount();	// dump 1404896CD
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1404896F0: the day change of TimerProcQueue timer 1003 (140539569, after the ItemDrop day
// change): the missions of the day of every logged user with the current pass loaded start again, then the Mastery Horn
// Crystal drops of the day
void CSeasonPassMng::DayChange()
{
	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (gObj[n].Connected < PLAYER_LOGGED || gObj[n].Type != OBJ_USER)
		{
			continue;
		}

		SEASONPASS_USER * lpUser = &gObj[n].m_PlayerData->m_SeasonPass;

		if (lpUser->bLoaded == false || lpUser->iPassID != this->m_iCurrentPassID)
		{
			continue;
		}

		lpUser->iCompleteMission = 0;
		lpUser->iTodayExp = 0;
		lpUser->mapMission.clear();
		this->GCSendPassInfo(n);
		this->GCSendDailyReset(n);
	}

	this->ResetHornDropCount();	// dump 140489860 / 140489868
}

// dump 1404896CD / 140489868: the drop counts of the 10 horn items (manager +0x48) are zeroed
void CSeasonPassMng::ResetHornDropCount()
{
	memset(this->m_iHornDropCount, 0, sizeof(this->m_iHornDropCount));
}

void CSeasonPassMng::GDReqLoad(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || this->GetUser(aIndex, false) == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->m_PlayerData->m_SeasonPass.bLoaded == true)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [GDReqLoadUserSeasonPass]", lpObj->AccountID, lpObj->Name);
		return;
	}

	SDHP_REQ_SEASONPASS_LOAD pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0x78, 0x00, sizeof(pMsg));
	pMsg.iCharacterNumber = lpObj->m_PlayerData->m_iCharacterDbNumber;
	pMsg.iIndex = aIndex;

	g_Log.Add("[SeasonPass][%s][%s] Request to Load SeasonPass Info.", lpObj->AccountID, lpObj->Name);
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
}

void CSeasonPassMng::DGAnsLoad(LPBYTE aRecv)
{
	SDHP_ANS_SEASONPASS_LOAD * lpMsg = (SDHP_ANS_SEASONPASS_LOAD *)aRecv;
	int aIndex = lpMsg->iIndex;

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)	// dump 140485790: not on BattleCore
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpUser->bLoaded == true)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [DGAnsLoadUserSeasonPass]", lpObj->AccountID, lpObj->Name);
		return;
	}

	bool bSameDay = false;

	// dump 140485790: result 0 (no info) and 1 (loaded) init / load the info, 2 (DB error) clears it unloaded; any other result
	// leaves it as it is. The clear is 140483490 (the ticket count and the special points are set from the answer below)
	if (lpMsg->btResult == 1 && lpMsg->iPassID == this->m_iCurrentPassID)
	{
		lpUser->ClearInfo();
		lpUser->iPassID = lpMsg->iPassID;
		lpUser->btPassType = lpMsg->btPassType;
		lpUser->btLevel = lpMsg->btPassLevel;
		lpUser->iExp = lpMsg->iPassExp;
		memcpy(lpUser->btRewardLevel, lpMsg->btRewardLevel, sizeof(lpUser->btRewardLevel));

		time_t tLast = (time_t)lpMsg->i64LastLogin;
		time_t tNow = time(NULL);
		struct tm Last = *localtime(&tLast);
		struct tm Now = *localtime(&tNow);

		if (Last.tm_year == Now.tm_year && Last.tm_mon == Now.tm_mon && Last.tm_mday == Now.tm_mday)
		{
			lpUser->iCompleteMission = lpMsg->iCompleteMission;
			lpUser->iTodayExp = lpMsg->iTodayExp;
			bSameDay = true;
		}

		lpUser->bLoaded = true;
		g_Log.Add("[SeasonPass][%s][%s] Season Pass Info Load OK [PassType:%d][PassLevel:%d]", lpObj->AccountID, lpObj->Name, lpUser->btPassType, lpUser->btLevel);
	}
	else if (lpMsg->btResult == 2)
	{
		lpUser->ClearInfo();
		g_Log.Add("[SeasonPass][%s][%s] Season Pass Info Load DB Error.", lpObj->AccountID, lpObj->Name);
	}
	else if (lpMsg->btResult == 0 || lpMsg->btResult == 1)
	{
		lpUser->ClearInfo();
		lpUser->iPassID = this->m_iCurrentPassID;
		lpUser->btPassType = SEASONPASS_TYPE_MU;	// dump 1404858AE / 1404858E5: the clear (140483490) leaves 0xFF, the new pass starts at 0
		lpUser->bLoaded = true;
		g_Log.Add("[SeasonPass][%s][%s] %s", lpObj->AccountID, lpObj->Name, (lpMsg->btResult == 1) ? "Season Pass ID Is Invalid/Outdated -> Reset" : "No Season Pass Info -> Init");
	}

	BYTE btStartType = this->GetStartPassType(aIndex);

	if (lpUser->btPassType < btStartType)
	{
		lpUser->btPassType = btStartType;
		g_Log.Add("[SeasonPass][%s][%s] VIP User Upgrade PassType [%d]", lpObj->AccountID, lpObj->Name, btStartType);
	}

	lpUser->iTicketCount = lpMsg->iTicketCount;
	lpUser->iSpecialPoint = lpMsg->iSpecialPoint;
	g_Log.Add("[SeasonPass][%s][%s] Premium Info Load OK [TicketCount:%d][SpecialPoint:%d]", lpObj->AccountID, lpObj->Name, lpUser->iTicketCount, lpUser->iSpecialPoint);

	this->ApplyBuffs(aIndex);
	this->GCSendPassState(aIndex);
	this->GCSendPassInfo(aIndex);

	if (bSameDay == true)
	{
		this->GDReqMissionLoad(aIndex);
	}
	else
	{
		this->GDReqMissionReset(aIndex);
	}
}

void CSeasonPassMng::GDReqSave(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)	// dump 140485B70
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [GDReqSaveUserSeasonPass]", lpObj->AccountID, lpObj->Name);
		return;
	}

	SDHP_REQ_SEASONPASS_SAVE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x78, 0x01, sizeof(pMsg));
	pMsg.iCharacterNumber = lpObj->m_PlayerData->m_iCharacterDbNumber;
	pMsg.iPassID = lpUser->iPassID;
	pMsg.btPassType = lpUser->btPassType;
	pMsg.btPassLevel = lpUser->btLevel;
	pMsg.iPassExp = lpUser->iExp;
	pMsg.iTicketCount = lpUser->iTicketCount;
	pMsg.iSpecialPoint = lpUser->iSpecialPoint;
	pMsg.iCompleteMission = lpUser->iCompleteMission;
	pMsg.iTodayExp = lpUser->iTodayExp;
	memcpy(pMsg.btRewardLevel, lpUser->btRewardLevel, sizeof(pMsg.btRewardLevel));
	pMsg.i64LastLogin = time(NULL);

	g_Log.Add("[SeasonPass][%s][%s] Request to Save SeasonPass Info.", lpObj->AccountID, lpObj->Name);
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
	this->GDReqMissionSave(aIndex);
}

void CSeasonPassMng::GDReqDelete(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || this->GetUser(aIndex, false) == NULL)	// dump 140485D50
	{
		return;
	}

	SDHP_REQ_SEASONPASS_CHARACTER pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0x78, 0x02, sizeof(pMsg));
	pMsg.iCharacterNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;

	g_Log.Add("[SeasonPass][%s][%s] Request to Delete SeasonPass Info.", gObj[aIndex].AccountID, gObj[aIndex].Name);
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
}

// dump 140485E60: not on BattleCore, the loaded user
void CSeasonPassMng::GDReqMissionLoad(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [GDReqLoadUserSeasonPassMission]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	SDHP_REQ_SEASONPASS_LOAD pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0x78, 0x03, sizeof(pMsg));
	pMsg.iCharacterNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;
	pMsg.iIndex = aIndex;

	g_Log.Add("[SeasonPass][%s][%s] Request to Load SeasonPass Mission Info.", gObj[aIndex].AccountID, gObj[aIndex].Name);
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
}

void CSeasonPassMng::DGAnsMissionLoad(LPBYTE aRecv)
{
	SDHP_SEASONPASS_MISSION_LIST * lpMsg = (SDHP_SEASONPASS_MISSION_LIST *)aRecv;
	int aIndex = lpMsg->iValue;

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)	// dump 140485FB0
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [DGAnsLoadUserSeasonPassMission]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	if (lpMsg->btResult != 1)
	{
		g_Log.Add("[SeasonPass][%s][%s] Season Pass Mission Info Load DB Error.", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	SEASONPASS_MISSION_ROW * lpRow = (SEASONPASS_MISSION_ROW *)(aRecv + sizeof(SDHP_SEASONPASS_MISSION_LIST));
	lpUser->mapMission.clear();

	// dump 140485FB0: the rows with an index and a type (not 0xFF) and an amount above 0, keyed by the mission index (the first
	// row of an index is kept)
	for (int i = 0; i < lpMsg->btCount; i++)
	{
		if (lpRow[i].btType == 0xFF || lpRow[i].btIndex == 0xFF || lpRow[i].iAmount <= 0)
		{
			continue;
		}

		SEASONPASS_USER_MISSION Mission;

		Mission.btIndex = lpRow[i].btIndex;
		Mission.btType = lpRow[i].btType;
		Mission.btStep = lpRow[i].btStep;
		Mission.iAmount = lpRow[i].iAmount;
		lpUser->mapMission.insert(std::make_pair((int)lpRow[i].btIndex, Mission));
	}

	g_Log.Add("[SeasonPass][%s][%s] Season Pass Mission Info Load OK. [Count:%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, lpUser->mapMission.size());
}

// S22 IGC.GameServer_R_dump.exe sub_1404862F0 (not on BattleCore)
void CSeasonPassMng::GDReqMissionSave(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	// dump 140486368: the SeasonPass dataof the user (PlayerData+84256), whatever the connection state
	SEASONPASS_USER * lpUser = (gObj[aIndex].m_PlayerData != NULL) ? &gObj[aIndex].m_PlayerData->m_SeasonPass : NULL;

	if (lpUser == NULL)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> pCSeasonPassInfo is NULL[%s %d]", gObj[aIndex].AccountID, gObj[aIndex].Name, __FILE__, __LINE__);
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> DBInfoLoad flag state is invalid [GDReqSaveUserSeasonPassMission]", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	g_Log.Add("[SeasonPass][%s][%s] Request to Save SeasonPass Mission Info. [Count:%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, lpUser->mapMission.size());

	BYTE btBuff[sizeof(SDHP_REQ_SEASONPASS_MISSION_SAVE) + 255 * sizeof(SEASONPASS_MISSION_ROW)];
	SDHP_REQ_SEASONPASS_MISSION_SAVE * lpMsg = (SDHP_REQ_SEASONPASS_MISSION_SAVE *)btBuff;
	SEASONPASS_MISSION_ROW * lpRow = (SEASONPASS_MISSION_ROW *)(btBuff + sizeof(SDHP_REQ_SEASONPASS_MISSION_SAVE));
	int iCount = 0;

	memset(btBuff, 0, sizeof(btBuff));

	// original defect: the dump counts the rows in a byte (an 8 KB buffer, more than 255 rows wrap the count); the port stops at 255
	for (std::map<int, SEASONPASS_USER_MISSION>::iterator it = lpUser->mapMission.begin(); it != lpUser->mapMission.end() && iCount < 255; it++)
	{
		// dump 140486474..14048648D: rows with a valid index and type and an amount above 0
		if (it->second.btIndex == 0xFF || it->second.btType == 0xFF || it->second.iAmount <= 0)
		{
			continue;
		}

		lpRow[iCount].btIndex = it->second.btIndex;
		lpRow[iCount].btType = it->second.btType;
		lpRow[iCount].btStep = it->second.btStep;
		lpRow[iCount].iAmount = it->second.iAmount;
		iCount++;
	}

	int iSize = sizeof(SDHP_REQ_SEASONPASS_MISSION_SAVE) + iCount * sizeof(SEASONPASS_MISSION_ROW);

	PHeadSubSetW((LPBYTE)lpMsg, 0x78, 0x04, iSize);
	lpMsg->iCharacterNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;
	lpMsg->btCount = iCount;

	wsDataCli.DataSend((char *)btBuff, iSize);
}

void CSeasonPassMng::GDReqMissionReset(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || this->GetUser(aIndex, false) == NULL)	// dump 140486580
	{
		return;
	}

	SDHP_REQ_SEASONPASS_CHARACTER pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0x78, 0x05, sizeof(pMsg));
	pMsg.iCharacterNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;

	g_Log.Add("[SeasonPass][%s][%s] Request to Delete SeasonPass Mission Info.", gObj[aIndex].AccountID, gObj[aIndex].Name);
	wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);
}

// 97:05: [4] pass type, [5] reward level. The item rewards of every level up to it go to the Gremory Case
// dump 140486B10: a current pass, the index, the packet time (1405CA7F0 at 140486B57), then the user checks with their logs
void CSeasonPassMng::CGReqReward(BYTE *aRecv, int aIndex)
{
	if (this->IsActive() == false || ObjectMaxRange(aIndex) == false || GSProtocol.PacketCheckTime(aIndex) == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> No DB Load", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Invalid Pass ID", lpObj->AccountID, lpObj->Name);
		return;
	}
	PMSG_REQ_SEASONPASS_REWARD * lpMsg = (PMSG_REQ_SEASONPASS_REWARD *)aRecv;
	BYTE btType = lpMsg->btType;
	BYTE btLevel = lpMsg->btLevel;

	if (btType >= SEASONPASS_PASS_TYPES)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Unknown Pass Type", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (btType == SEASONPASS_TYPE_GOLD && (BYTE)(lpUser->btPassType - 1) > 1)	// dump 140486C6E: Gold or Premium pass
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Not Eligible for Gold Pass Reward", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (btType == SEASONPASS_TYPE_PREMIUM && lpUser->btPassType != SEASONPASS_TYPE_PREMIUM)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Not Eligible for Premium Pass Reward", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (lpUser->btLevel < btLevel)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Pass Level is lower than requested", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (lpUser->btRewardLevel[btType] >= btLevel)
	{
		g_Log.Add("[SeasonPass][%s][%s] Get Reward Fail -> Already taken reward", lpObj->AccountID, lpObj->Name);
		return;
	}

	// dump 140486D2D: the reward list of the pass type, none is logged and nothing is given or saved
	std::map<int, std::map<int, std::vector<int> > >::iterator itPass = this->m_mapRewardList.find(btType);

	if (itPass == this->m_mapRewardList.end())
	{
		g_Log.Add("[SeasonPass][%s][%s] Error -> Reward List not found", lpObj->AccountID, lpObj->Name);
		return;
	}

	for (int iLevel = lpUser->btRewardLevel[btType] + 1; iLevel <= btLevel; iLevel++)
	{
		std::map<int, std::vector<int> >::iterator itList = itPass->second.find(iLevel);

		if (itList == itPass->second.end())
		{
			continue;
		}

		for (std::vector<int>::iterator itID = itList->second.begin(); itID != itList->second.end(); itID++)
		{
			if (*itID == -1)
			{
				continue;
			}

			std::map<int, SEASONPASS_REWARD>::iterator itReward = this->m_mapReward.find(*itID);

			if (itReward == this->m_mapReward.end() || itReward->second.Type != 1)
			{
				continue;
			}

			// dump 140486EAE..140486F2C: the item reward straight to the Gremory Case insert (1404380F0): character storage, Use Type 24
			// and its expiry, the WORD ItemCat * 512 + ItemIndex (140486F05..140486F17), level 0 and the ItemDurability of the reward
			// as it is (no item check, no default durability, no options, no socket slots)
			BYTE SocketOption[5] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
			BYTE OptSlot[3] = { 0xFF, 0xFF, 0xFF };

			g_GremoryCase.GDReqInsertItem(aIndex, GC_STORAGE_CHARACTER, GC_REWARD_SEASON_PASS,
				(WORD)(itReward->second.ItemCat * MAX_SUBTYPE_ITEMS + itReward->second.ItemIndex), 0,
				itReward->second.ItemDurability, 0, 0, 0, 0, 0, 0, 0, 0, SocketOption, OptSlot,
				g_GremoryCase.GetRewardExpiryTime(GC_REWARD_SEASON_PASS), 0, 0);
		}
	}

	lpUser->btRewardLevel[btType] = btLevel;

	// dump 140486F75: the Gold and Premium logs print the MU reward level (+32)
	g_Log.Add("[SeasonPass][%s][%s] Get %s Pass Reward OK [RewardLevel: %d]", lpObj->AccountID, lpObj->Name,
		(btType == SEASONPASS_TYPE_MU) ? "MU" : ((btType == SEASONPASS_TYPE_GOLD) ? "Gold" : "Premium"), lpUser->btRewardLevel[SEASONPASS_TYPE_MU]);

	this->ApplyBuffs(aIndex);
	this->GCSendRewardLevel(aIndex);
	this->GDReqSave(aIndex);
}

// 97:07 -> 34:0D [4] fail, [5..7] claimed reward levels
// dump 140486690: the answer is sent in every case, failed without the info loaded or with another pass ID (both logged)
void CSeasonPassMng::CGReqRewardInfo(int aIndex)
{
	if (this->IsActive() == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_SEASONPASS_REWARD_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x0D, sizeof(pMsg));

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Open Reward Info Fail -> No DB Load", lpObj->AccountID, lpObj->Name);
		pMsg.btFail = 1;
	}

	if (lpUser->iPassID == this->m_iCurrentPassID)
	{
		if (pMsg.btFail == 0)
		{
			memcpy(pMsg.btRewardLevel, lpUser->btRewardLevel, sizeof(pMsg.btRewardLevel));
		}
	}
	else
	{
		g_Log.Add("[SeasonPass][%s][%s] Open Reward Info Fail -> Invalid Pass ID", lpObj->AccountID, lpObj->Name);
		pMsg.btFail = 1;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	g_Log.Add("[SeasonPass][%s][%s] Open Reward Info", lpObj->AccountID, lpObj->Name);
	this->GCSendTicketInfo(aIndex);
	this->GCSendLevelInfo(aIndex);
}

// 97:08
void CSeasonPassMng::CGReqSpecialShop(int aIndex)
{
	if (this->m_bSpecialShopEnable == false || this->GetUser(aIndex, true) == NULL)
	{
		return;
	}

	this->GCSendSpecialShop(aIndex);
	this->GCSendSpecialPointInfo(aIndex);
	this->GCSendSpecialPoint(aIndex);
}

// 97:10 -> C2 34:06 [6] count, rows of 8 bytes from [7]
void CSeasonPassMng::CGReqMissionInfo(int aIndex)
{
	if (this->IsActive() == false)	// dump 140486830
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Open Mission Info Fail -> No DB Load", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Open Mission Info Fail -> Invalid Pass ID", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	BYTE btBuff[sizeof(PMSG_SEASONPASS_MISSION_LIST) + 255 * sizeof(SEASONPASS_MISSION_ROW)];
	PMSG_SEASONPASS_MISSION_LIST * lpMsg = (PMSG_SEASONPASS_MISSION_LIST *)btBuff;
	SEASONPASS_MISSION_ROW * lpRow = (SEASONPASS_MISSION_ROW *)&btBuff[sizeof(PMSG_SEASONPASS_MISSION_LIST)];
	int iCount = 0;

	memset(btBuff, 0, sizeof(btBuff));

	for (std::map<int, SEASONPASS_USER_MISSION>::iterator it = lpUser->mapMission.begin(); it != lpUser->mapMission.end() && iCount < 255; it++)
	{
		// dump 140486830: rows with an index and a type (not 0xFF) and an amount above 0
		if (it->second.btIndex == 0xFF || it->second.btType == 0xFF || it->second.iAmount <= 0)
		{
			continue;
		}

		lpRow[iCount].btIndex = it->second.btIndex;
		lpRow[iCount].btType = it->second.btType;
		lpRow[iCount].btStep = it->second.btStep;
		lpRow[iCount].iAmount = it->second.iAmount;
		iCount++;
	}

	int iSize = sizeof(PMSG_SEASONPASS_MISSION_LIST) + iCount * sizeof(SEASONPASS_MISSION_ROW);

	PHeadSubSetW(btBuff, 0x34, 0x06, iSize);
	lpMsg->btCount = iCount;

	IOCP.DataSend(aIndex, btBuff, iSize);
	g_Log.Add("[SeasonPass][%s][%s] Open Mission Info", gObj[aIndex].AccountID, gObj[aIndex].Name);
	this->GCSendTicketInfo(aIndex);
	this->GCSendLevelInfo(aIndex);
}

// 97:31: [4] int use (1 special points, otherwise pass EXP), [8] int ticket count
// dump 140487070: a current pass, the index, the packet time, then the user checks with their logs
void CSeasonPassMng::CGReqUseTicket(BYTE *aRecv, int aIndex)
{
	if (this->IsActive() == false || ObjectMaxRange(aIndex) == false || GSProtocol.PacketCheckTime(aIndex) == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> No DB Load", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Invalid Pass ID", lpObj->AccountID, lpObj->Name);
		return;
	}

	PMSG_REQ_SEASONPASS_USE_TICKET* lpMsg = (PMSG_REQ_SEASONPASS_USE_TICKET *)aRecv;
	int iUse = lpMsg->iUse;
	int iCount = lpMsg->iCount;

	if (lpUser->iTicketCount <= 0)
	{
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> No tickets available", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (iCount <= 0)
	{
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Wrong ticket count (%d)", lpObj->AccountID, lpObj->Name, iCount);
		return;
	}

	if (lpUser->iTicketCount < iCount)
	{
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Not enough tickets to use", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (iUse == 1)
	{
		if (this->m_bSpecialShopEnable == false)
		{
			g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Special Pass shop is disabled (SpecialShop Enable)", lpObj->AccountID, lpObj->Name);
			return;
		}

		if (this->m_iSpecialPointPerTicket <= 0)
		{
			g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Special Pass points are not given for tickets (SpecialPointPerTicket)", lpObj->AccountID, lpObj->Name);
			return;
		}

		INT64 i64Point = (INT64)lpUser->iSpecialPoint + (INT64)iCount * this->m_iSpecialPointPerTicket;

		if (i64Point > 0x7FFFFFFF)
		{
			g_Log.Add("[SeasonPass][%s][%s] Use Ticket Fail -> Special Pass points would exceed the maximum", lpObj->AccountID, lpObj->Name);
			return;
		}

		lpUser->iTicketCount -= iCount;
		lpUser->iSpecialPoint = (int)i64Point;
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket for Special Pass points OK [UseTicket:%d][TicketCount:%d][SpecialPoint:%d]",
			lpObj->AccountID, lpObj->Name, iCount, lpUser->iTicketCount, lpUser->iSpecialPoint);

		this->GCSendTicketInfo(aIndex);
		this->GCSendSpecialPoint(aIndex);
		this->GDReqSave(aIndex);	// dump 140487070: only the special points are saved here
	}
	else
	{
		lpUser->iTicketCount -= iCount;
		this->AddPassExp(aIndex, SEASONPASS_TICKET_EXP * iCount, true);
		g_Log.Add("[SeasonPass][%s][%s] Use Ticket OK [UseTicket:%d][TicketCount:%d][AddExp:%d]",
			lpObj->AccountID, lpObj->Name, iCount, lpUser->iTicketCount, SEASONPASS_TICKET_EXP * iCount);

		this->GCSendTicketInfo(aIndex);
		this->GCSendLevelInfo(aIndex);
	}
}

// 97:3A: [4] special shop item ID, bought with special points into the Gremory Case
// dump 1404874B0: the special shop of a current pass, the index, the packet time, then the user checks with their logs
void CSeasonPassMng::CGReqSpecialShopBuy(BYTE *aRecv, int aIndex)
{
	if (this->IsSpecialShopEnabled() == false || this->m_iCurrentPassID == -1 || ObjectMaxRange(aIndex) == false || GSProtocol.PacketCheckTime(aIndex) == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Special Shop Buy Fail -> No DB Load", lpObj->AccountID, lpObj->Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Special Shop Buy Fail -> Invalid Pass ID", lpObj->AccountID, lpObj->Name);
		return;
	}

	PMSG_REQ_SEASONPASS_SHOP_BUY* lpMsg = (PMSG_REQ_SEASONPASS_SHOP_BUY *)aRecv;
	std::map<int, SEASONPASS_SHOP_ITEM>::iterator it = this->m_mapShopItem.find(lpMsg->btItemID);

	if (it == this->m_mapShopItem.end())
	{
		g_Log.Add("[SeasonPass][%s][%s] Special Shop Buy Fail -> Unknown item (ID:%d)", lpObj->AccountID, lpObj->Name, lpMsg->btItemID);
		return;
	}

	if (lpUser->iSpecialPoint < it->second.Price)
	{
		char szMsg[256];
		sprintf(szMsg, Lang.GetText(gObj[aIndex].m_iLangID,889), it->second.Price);
		GSProtocol.GCServerMsgStringSend(szMsg, aIndex, 1);
		g_Log.Add("[SeasonPass][%s][%s] Special Shop Buy Fail -> Not enough Special Pass points [ID:%d][Price:%d][SpecialPoint:%d]",
			lpObj->AccountID, lpObj->Name, it->first, it->second.Price, lpUser->iSpecialPoint);
		return;
	}

	lpUser->iSpecialPoint -= it->second.Price;

	// dump 14048774E..1404877B8: the item straight to the Gremory Case insert (1404380F0): character storage, Use Type 24 and its
	// expiry, level 0 and the Durability of the shop item as it is (no default durability, no options, no socket slots)
	BYTE SocketOption[5] = { 0xFF, 0xFF, 0xFF, 0xFF, 0xFF };
	BYTE OptSlot[3] = { 0xFF, 0xFF, 0xFF };

	g_GremoryCase.GDReqInsertItem(aIndex, GC_STORAGE_CHARACTER, GC_REWARD_SEASON_PASS, (WORD)it->second.ItemCode, 0, (BYTE)it->second.Durability,
		0, 0, 0, 0, 0, 0, 0, 0, SocketOption, OptSlot, g_GremoryCase.GetRewardExpiryTime(GC_REWARD_SEASON_PASS), 0, 0);

	g_Log.Add("[SeasonPass][%s][%s] Special Shop Buy OK [ID:%d][Item:%d][Dur:%d][Price:%d][SpecialPoint:%d]", lpObj->AccountID, lpObj->Name,
		it->first, it->second.ItemCode, it->second.Durability, it->second.Price, lpUser->iSpecialPoint);

	this->GCSendSpecialPoint(aIndex);
	this->GDReqSave(aIndex);
}

// dump 140489100: daily mission progress; every ReqAmount gives GainExp and a step, up to MaxStep a day
void CSeasonPassMng::MissionProgress(int aIndex, int iType, int iAmount)
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, true);

	if (lpUser == NULL)
	{
		return;
	}

	std::map<int, SEASONPASS_MISSION>::iterator itMission = this->m_mapMission.find(iType);

	if (itMission == this->m_mapMission.end())	// dump 140489100: no amount or ReqAmount check
	{
		return;
	}

	SEASONPASS_MISSION * lpMission = &itMission->second;
	std::map<int, SEASONPASS_USER_MISSION>::iterator it = lpUser->mapMission.find(iType);

	if (it == lpUser->mapMission.end())
	{
		SEASONPASS_USER_MISSION Mission;

		Mission.btIndex = iType;
		Mission.btType = iType;
		Mission.btStep = 0;
		Mission.iAmount = 0;
		it = lpUser->mapMission.insert(std::make_pair(iType, Mission)).first;
	}

	SEASONPASS_USER_MISSION * lpUserMission = &it->second;

	if (lpUserMission->btStep >= lpMission->MaxStep)
	{
		return;
	}

	lpUserMission->iAmount += iAmount;

	if (lpUserMission->iAmount >= lpMission->ReqAmount)
	{
		lpUserMission->btStep++;
		this->AddPassExp(aIndex, lpMission->GainExp, false);

		if (lpUserMission->btStep < lpMission->MaxStep)
		{
			lpUserMission->iAmount = 0;
		}
		else
		{
			lpUser->iCompleteMission++;
		}

		this->GCSendSpecialPointInfo(aIndex);	// dump 140489100: 34:0F only
	}

	this->GCSendMissionProgress(aIndex, lpUserMission);
}

// dump 140488FC0: total pass EXP against the ExpTable totals, level 20 at most
// GetLevelExp(level + 1) is the dump 140488670 of the current level (ExpTable Level + 1)
bool CSeasonPassMng::AddPassExp(int aIndex, int iExp, bool bTicket)
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, true);

	if (lpUser == NULL || lpUser->btLevel >= SEASONPASS_MAX_LEVEL || iExp <= 0)
	{
		return false;
	}

	if (bTicket == false)
	{
		lpUser->iTodayExp += iExp;
	}

	// dump 14048908B..1404890DE: the EXP is spent level by level. While the EXP left reaches the total of the next level (a missing
	// ExpTable level is 0 and also passes), the level goes up, the EXP becomes that total and the EXP left drops by what it took; at
	// level 20 the EXP left is lost. Otherwise the EXP left is added. No log
	int iPassExp = lpUser->iExp;
	int iLevel = lpUser->btLevel;
	bool bLevelUp = false;

	while (true)
	{
		int iLevelExp = this->GetLevelExp(iLevel + 1);
		int iNeed = iLevelExp - iPassExp;

		if (iNeed > iExp)
		{
			iPassExp += iExp;
			break;
		}

		iLevel++;
		iExp -= iNeed;
		iPassExp = iLevelExp;
		bLevelUp = true;

		if (iExp <= 0 || iLevel >= SEASONPASS_MAX_LEVEL)
		{
			break;
		}
	}

	if (bLevelUp == true)
	{
		lpUser->btLevel = iLevel;
	}

	lpUser->iExp = iPassExp;
	return bLevelUp;
}

// dump 140488730: Season Pass ticket of the cash shop; the logs of the user checks, then 34:01 (the tickets are not saved here)
void CSeasonPassMng::AddTickets(int aIndex, int iCount)
{
	if (this->IsActive() == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Add Tickets Fail -> No DB Load", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Add Tickets Fail -> Invalid Pass ID", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	g_Log.Add("[SeasonPass][%s][%s] Add Tickets OK [%d -> %d]", gObj[aIndex].AccountID, gObj[aIndex].Name, lpUser->iTicketCount, lpUser->iTicketCount + iCount);
	lpUser->iTicketCount += iCount;
	this->GCSendTicketAdded(aIndex);
}

// dump 140488890: Gold / Premium pass of the cash shop; the logs of the user checks, the type and 34:0E, nothing else (no buffs, 34:13
// or save)
void CSeasonPassMng::SetPassType(int aIndex, BYTE btType)
{
	if (this->IsActive() == false)
	{
		return;
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	if (lpUser->bLoaded == false)
	{
		g_Log.Add("[SeasonPass][%s][%s] Update SeasonPass Type Fail -> No DB Load", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	if (lpUser->iPassID != this->m_iCurrentPassID)
	{
		g_Log.Add("[SeasonPass][%s][%s] Update SeasonPass Type Fail -> Invalid Pass ID", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	lpUser->btPassType = btType;
	g_Log.Add("[SeasonPass][%s][%s] Update SeasonPass Type -> %s Pass", gObj[aIndex].AccountID, gObj[aIndex].Name,
		(btType == SEASONPASS_TYPE_GOLD) ? "Gold" : ((btType == SEASONPASS_TYPE_PREMIUM) ? "Premium" : "MU"));

	this->GCSendPassType(aIndex, (btType == SEASONPASS_TYPE_GOLD || btType == SEASONPASS_TYPE_PREMIUM) ? 1 : 0);
	this->GCSendPassInfo(aIndex);	// client tells Gold from Premium by btGold / btPremium bytes in 34:13
}

// S22 IGC.GameServer_R_dump.exe sub_1404889E0: called by gObjMonsterStateProc (140428B8D) with the dead monster; with the
// buffs 414 / 415 of its top hitter (gObjMonsterTopHitDamageUser 140488A40) the monster can drop a Mastery Horn Crystal of its map
void CSeasonPassMng::MonsterDie(OBJECTSTRUCT *lpMonster)
{
	if (this->IsActive() == false)
	{
		return;
	}

	int iTopHitUser = gObjMonsterTopHitDamageUser(lpMonster);

	if (ObjectMaxRange(iTopHitUser) == false || gObj[iTopHitUser].Type != OBJ_USER)
	{
		return;
	}

	LPOBJ lpKiller = &gObj[iTopHitUser];

	if (this->GetUser(lpKiller->m_Index, true) == NULL)
	{
		return;
	}

	int iChance = 0;

	for (int iBuff = BUFFTYPE_SEASON_PASS_G_MASTERY_LEGENDARY_SOUL_CRYSTAL; iBuff <= BUFFTYPE_SEASON_PASS_P_MASTERY_LEGENDARY_SOUL_CRYSTAL; iBuff++)
	{
		int iValue = 0;

		if (gObjGetValueOfBuffIndex(lpKiller, iBuff, &iValue, NULL) == true)
		{
			iChance += iValue;
		}
	}

	if (iChance <= 0 || (int)(GetLargeRand() % this->m_iHornDenominator + 1) > iChance)	// 1406AFB90(1, Denominator)
	{
		return;
	}

	// dump 140488B50..140488C3B: the horns of the row of the monster map (WORD, 0..199) go to a TRandomPoolMgr (weight 0, a horn
	// once), one of them at random (14064D590 mode 0); below MasteryHornMaxDropPerDay today it drops for the top hitter
	if ((WORD)lpMonster->MapNumber >= SEASONPASS_HORN_MAX_MAP)
	{
		return;
	}

	TRandomPoolMgr HornPool;

	for (int n = 0; n < SEASONPASS_HORN_ITEMS; n++)
	{
		if (this->m_iHornMapItem[lpMonster->MapNumber][n] > -1)
		{
			HornPool.AddValue(this->m_iHornMapItem[lpMonster->MapNumber][n], 0);
		}
	}

	if (HornPool.IsEmpty() == true)
	{
		return;
	}

	int iHorn = HornPool.GetRandomValue(eRANDOMPOOL_BY_RANDOM);

	if (iHorn == -1 || this->m_iHornDropCount[iHorn] >= this->m_iMasteryHornMaxDropPerDay)
	{
		return;
	}

	ItemSerialCreateSend(lpKiller->m_Index, GetItemCreateMapNumber(lpMonster->MapNumber), lpMonster->X, lpMonster->Y, this->m_iHornItemCode[iHorn], 0, 0, 0, 0, 0, lpKiller->m_Index, 0, 0, 0, NULL, 0);
	this->m_iHornDropCount[iHorn]++;
}

// dump 140488C80: the buff rewards of the claimed levels (411..415), value by the claimed level of their pass
void CSeasonPassMng::ApplyBuffs(int aIndex)
{
	if (this->GetUser(aIndex, false) == NULL)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	for (int iBuff = BUFFTYPE_SEASON_PASS_INCREASE_MAX_HP; iBuff <= BUFFTYPE_SEASON_PASS_P_MASTERY_LEGENDARY_SOUL_CRYSTAL; iBuff++)
	{
		gObjRemoveBuffEffect(lpObj, iBuff);
	}

	SEASONPASS_USER * lpUser = this->GetUser(aIndex, true);

	if (lpUser != NULL)
	{
		// dump 140488DA3..140488DBE: the Gold level for a Gold or Premium pass (1 or 2), the Premium level for a Premium pass
		BYTE btLevel[SEASONPASS_PASS_TYPES] = { lpUser->btRewardLevel[0], 0, 0 };

		if (lpUser->btPassType == SEASONPASS_TYPE_GOLD || lpUser->btPassType == SEASONPASS_TYPE_PREMIUM)
		{
			btLevel[1] = lpUser->btRewardLevel[1];
		}

		if (lpUser->btPassType == SEASONPASS_TYPE_PREMIUM)
		{
			btLevel[2] = lpUser->btRewardLevel[2];
		}

		// dump 140488DF3..140488E62: buff rewards (Type 0) by ID whose pass type (0..2) has a claimed level 1..20, with the buff of
		// their BuffNumber
		for (std::map<int, SEASONPASS_REWARD>::iterator it = this->m_mapReward.begin(); it != this->m_mapReward.end(); it++)
		{
			SEASONPASS_REWARD * lpReward = &it->second;

			if (lpReward->Type != 0 || lpReward->PassType >= SEASONPASS_PASS_TYPES || (BYTE)(btLevel[lpReward->PassType] - 1) > SEASONPASS_MAX_LEVEL - 1)
			{
				continue;
			}

			std::map<int, SEASONPASS_BUFF>::iterator itBuff = this->m_mapBuff.find(lpReward->BuffNumber);

			if (itBuff == this->m_mapBuff.end())
			{
				continue;
			}

			int iBuffIndex = itBuff->second.Number;
			int iValue = itBuff->second.Value[btLevel[lpReward->PassType] - 1];

			// dump 140488E68..140488EBB: a buff already on is removed first, then added with no effect type, the value as value 1
			// and as the value shown, no time (-10) and no caster. The users read the value by the buff index: 412..415 their
			// systems, 411 CalcCharacter (AddLife, 140584A52)
			if (gObjCheckUsedBuffEffect(lpObj, iBuffIndex) == true)
			{
				gObjRemoveBuffEffect(lpObj, iBuffIndex);
			}

			gObjAddBuffEffect(lpObj, iBuffIndex, EFFECTTYPE_NONE, iValue, 0, 0, -10, -1, (WORD)iValue);

			// dump 140488EF7 / 140488F02: buff 413 raises the Tempest Muun AddOption, the equipped muuns (slots 0..2) are equipped again
			// (CMuunSystem::MuunItemEquipment) and sent to the viewport (GCMuunEquipmentChange)
			if (iBuffIndex == BUFFTYPE_SEASON_PASS_TEMPEST_MUUN_MULTIPLIER_INCREASE)
			{
				for (int i = 0; i < 3; i++)
				{
					if (lpObj->pMuunInventory[i].IsItem() == TRUE)
					{
						g_CMuunSystem.MuunItemEquipment(aIndex, i, -1);
						GSProtocol.GCMuunEquipmentChange(aIndex, i);
					}
				}
			}
		}

		gObjCalCharacter.CalcCharacter(aIndex);	// dump 140488C80: only with the buffs of a loaded current pass, not after the removal alone
	}
}

void CSeasonPassMng::GCSendPassState(int aIndex)	// 34:3B
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_STATE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x3B, sizeof(pMsg));

	// dump 140487BD6..140487C0E: the enable / current pass value is overwritten, active is the info loaded with the current pass
	pMsg.iActive = (lpUser->bLoaded == true && lpUser->iPassID == this->m_iCurrentPassID) ? 1 : 0;

	// dump 140487C0E..140487D35: the end of the current pass of the pass map (operator[]: a pass not there is added with no dates),
	// each date field 0 when _localtime64_s fails
	time_t tEnd = this->m_mapPass[this->m_iCurrentPassID].tEnd;
	struct tm End;

	if (localtime_s(&End, &tEnd) == 0)
	{
		pMsg.wEndYear = End.tm_year + 1900;
		pMsg.wEndMonth = End.tm_mon + 1;
		pMsg.wEndDay = End.tm_mday;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendPassInfo(int aIndex)	// 34:13
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, true);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x13, sizeof(pMsg));
	pMsg.wLevel = lpUser->btLevel;
	pMsg.iLevelExp = lpUser->iExp - this->GetLevelExp(lpUser->btLevel);
	pMsg.iLevelMaxExp = (lpUser->btLevel < SEASONPASS_MAX_LEVEL) ? this->GetLevelExp(lpUser->btLevel + 1) - this->GetLevelExp(lpUser->btLevel) : 0;
	memcpy(pMsg.btRewardLevel, lpUser->btRewardLevel, sizeof(pMsg.btRewardLevel));
	pMsg.btGold = (lpUser->btPassType == SEASONPASS_TYPE_GOLD || lpUser->btPassType == SEASONPASS_TYPE_PREMIUM) ? 1 : 0;	// dump 140487EC5..140487EE1
	pMsg.btPremium = (lpUser->btPassType == SEASONPASS_TYPE_PREMIUM) ? 1 : 0;
	pMsg.btMissionDone = lpUser->iCompleteMission;
	pMsg.btMissionInProgress = this->GetMissionsInProgress(lpUser);
	pMsg.iTodayExp = lpUser->iTodayExp;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendTicketInfo(int aIndex)	// 34:33
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, true);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_TICKET_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x33, sizeof(pMsg));
	pMsg.iTicketCount = lpUser->iTicketCount;
	pMsg.iTicketsToNextLevel = this->GetTicketsToLevel(lpUser->iExp, lpUser->btLevel + 1);
	pMsg.iTicketsToMaxLevel = this->GetTicketsToLevel(lpUser->iExp, SEASONPASS_MAX_LEVEL);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendRewardLevel(int aIndex)	// 34:11
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_REWARD_LEVEL pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x11, sizeof(pMsg));
	memcpy(pMsg.btRewardLevel, lpUser->btRewardLevel, sizeof(pMsg.btRewardLevel));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendTicketAdded(int aIndex)	// 34:01
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_TICKET_ADDED pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x01, sizeof(pMsg));
	pMsg.iTicketCount = lpUser->iTicketCount;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// dump 140488200: the index, a user and its info (given by the caller), whatever its loaded state
void CSeasonPassMng::GCSendLevelInfo(int aIndex)	// 34:30
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_LEVEL_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x30, sizeof(pMsg));
	pMsg.wLevel = lpUser->btLevel;
	pMsg.iLevelExp = lpUser->iExp - this->GetLevelExp(lpUser->btLevel);
	pMsg.iLevelMaxExp = (lpUser->btLevel < SEASONPASS_MAX_LEVEL) ? this->GetLevelExp(lpUser->btLevel + 1) - this->GetLevelExp(lpUser->btLevel) : 0;
	pMsg.iTicketsToNextLevel = this->GetTicketsToLevel(lpUser->iExp, lpUser->btLevel + 1);
	pMsg.iTicketsToMaxLevel = this->GetTicketsToLevel(lpUser->iExp, SEASONPASS_MAX_LEVEL);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendMissionProgress(int aIndex, SEASONPASS_USER_MISSION *lpMission)	// 34:12
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)	// dump 140488360
	{
		return;
	}

	PMSG_SEASONPASS_MISSION_PROGRESS pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x12, sizeof(pMsg));
	pMsg.btIndex = lpMission->btIndex;
	pMsg.btType = lpMission->btType;
	pMsg.btStep = lpMission->btStep;
	pMsg.iAmount = lpMission->iAmount;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendPassType(int aIndex, BYTE btFlag)	// 34:0E
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)	// dump 140488400
	{
		return;
	}

	PMSG_SEASONPASS_PASS_TYPE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x0E, sizeof(pMsg));
	pMsg.btFlag = btFlag;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// dump 140488470: the index, a user and its info (given by the caller), whatever its loaded state
void CSeasonPassMng::GCSendSpecialPointInfo(int aIndex)	// 34:0F
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_SPECIAL_POINT_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x0F, sizeof(pMsg));
	pMsg.iLevelExp = lpUser->iExp - this->GetLevelExp(lpUser->btLevel);
	pMsg.iSpecialPoint = lpUser->iSpecialPoint;
	pMsg.iTicketsToNextLevel = this->GetTicketsToLevel(lpUser->iExp, lpUser->btLevel + 1);
	pMsg.iTicketsToMaxLevel = this->GetTicketsToLevel(lpUser->iExp, SEASONPASS_MAX_LEVEL);
	pMsg.btMissionDone = lpUser->iCompleteMission;
	pMsg.btMissionInProgress = this->GetMissionsInProgress(lpUser);
	pMsg.iTodayExp = lpUser->iTodayExp;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void CSeasonPassMng::GCSendDailyReset(int aIndex)	// 34:09
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)	// dump 1404885B0
	{
		return;
	}

	PMSG_SEASONPASS_DAILY_RESET pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x09, sizeof(pMsg));
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// dump 140487AA0 reads PlayerData+84268 with no check; the port keeps the user check as a guard (a crash only)
void CSeasonPassMng::GCSendSpecialPoint(int aIndex)	// 34:10
{
	SEASONPASS_USER * lpUser = this->GetUser(aIndex, false);

	if (lpUser == NULL)
	{
		return;
	}

	PMSG_SEASONPASS_SPECIAL_POINT pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0x34, 0x10, sizeof(pMsg));
	pMsg.iSpecialPoint = lpUser->iSpecialPoint;
	pMsg.iSpecialPointPerTicket = this->m_iSpecialPointPerTicket;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// C2 31 shop list (type 28) + 34:0C prices
void CSeasonPassMng::GCSendSpecialShop(int aIndex)
{
	BYTE btList[sizeof(PMSG_SHOPITEMCOUNT) + 1 + SEASONPASS_SHOP_MAX_ITEMS * sizeof(PMSG_SEASONPASS_SHOP_ITEM)];
	BYTE btPrice[sizeof(PMSG_SEASONPASS_SHOP_PRICE_HEAD) + SEASONPASS_SHOP_MAX_ITEMS * sizeof(PMSG_SEASONPASS_SHOP_PRICE)];
	PMSG_SHOPITEMCOUNT * lpList = (PMSG_SHOPITEMCOUNT *)btList;
	PMSG_SEASONPASS_SHOP_PRICE_HEAD * lpPriceHead = (PMSG_SEASONPASS_SHOP_PRICE_HEAD *)btPrice;
	int iListSize = sizeof(PMSG_SHOPITEMCOUNT) + 1;	// + 1: reserved byte after the count
	int iPriceSize = sizeof(PMSG_SEASONPASS_SHOP_PRICE_HEAD);
	int iCount = 0;

	memset(btList, 0, sizeof(btList));
	memset(btPrice, 0, sizeof(btPrice));

	for (std::map<int, SEASONPASS_SHOP_ITEM>::iterator it = this->m_mapShopItem.begin(); it != this->m_mapShopItem.end() && iCount < SEASONPASS_SHOP_MAX_ITEMS; it++)
	{
		CItem Item;

		Item.m_Level = 0;
		Item.m_Durability = (it->second.Durability > 0) ? it->second.Durability : ItemGetDurability(it->second.ItemCode, 0, 0, 0);
		Item.Convert(it->second.ItemCode, 0, 0, 0, 0, 0, 0, NULL, 0xFF, 0, CURRENT_DB_VERSION);

		PMSG_SEASONPASS_SHOP_ITEM * lpItem = (PMSG_SEASONPASS_SHOP_ITEM *)&btList[iListSize];
		lpItem->btPos = iCount;
		ItemByteConvert(lpItem->btItemInfo, Item);
		iListSize += sizeof(PMSG_SEASONPASS_SHOP_ITEM);

		PMSG_SEASONPASS_SHOP_PRICE * lpPrice = (PMSG_SEASONPASS_SHOP_PRICE *)&btPrice[iPriceSize];
		lpPrice->wItemCode = it->second.ItemCode;
		lpPrice->wID = it->first;
		lpPrice->wPrice = it->second.Price;
		iPriceSize += sizeof(PMSG_SEASONPASS_SHOP_PRICE);

		iCount++;
	}

	PHeadSetW(btList, 0x31, iListSize);
	lpList->Type = SEASONPASS_SHOP_TYPE;
	lpList->count = iCount;
	IOCP.DataSend(aIndex, btList, iListSize);

	PHeadSubSetB(btPrice, 0x34, 0x0C, iPriceSize);
	lpPriceHead->btCount = iCount;
	IOCP.DataSend(aIndex, btPrice, iPriceSize);
}

