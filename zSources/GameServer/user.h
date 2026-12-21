//////////////////////////////////////////////////////////////////////
// user.h
// ------------------------------
// Decompiled by Deathway
// Date : 2007-05-09
// ------------------------------
#ifndef USER_H__
#define USER_H__

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "MuQuest.h"
#include "GuideQuest.h"
#include "DeathExpPotionMng.h"
#include "HuntingRecord.h"
#include "EvoMon.h"
#include "Labyrinth.h"
#include "ComboAttack.h"
#include "MagicInf.h"
#include "AttackSpeedData.h"
#include "ItemBankMng.h"
#include "DailyRewards.h"
#include "HuntPointSystem.h"
#include "StatsSystem.h"
#include "giocp.h"
#include "zzzitem.h"
#include "classdef.h"
#include "GuildClass.h"
#include "TDurMagicKeyChecker.h"
#include "TMonsterAIAgro.h"
#include "TMonsterSkillElementInfo.h"
#include "JewelOfHarmonySystem.h"
#include "ItemSystemFor380.h"
#include "itemsocketoptiondefine.h"
#include "MuLua.h"
#include "MuunInfo.h"
#include "MuRummyInfo.h"
#include "SkillDelay.h"
#include "Shop.h"
#include "GremoryCase.h"
#include "PersonalStore.h"
#include "WingCoreSystem.h"
#include "ArtifactSystem.h"
#include "BombGameMng.h"
#include "JewelBingoMng.h"
#include "BaseBallMng.h"
#include "UnityBattleField.h"
#include "SeasonPass.h"
#include "SessionCryptor.h"

#define CRYWOLF_MAP_RANGE(map) ( ( ((map)) == MAP_INDEX_CRYWOLF_FIRSTZONE  )?TRUE:FALSE  )
BOOL IsImperialGuardianMap(int iMapNumber);	// ImperialGuardian.cpp, dump 1404DB140: maps 69..72 and their instances
#define IMPERIAL_MAP_RANGE(mapnumber) IsImperialGuardianMap(mapnumber)
#define DG_MAP_RANGE(mapnumber) ( ((mapnumber) >= 82 && (mapnumber) <= 90) ? TRUE : FALSE )	// S22 DoppelGanger Renewal maps (dump 0x52..0x5A)
#define IT_MAP_RANGE(value) ( (( (value)   )<MAP_INDEX_ILLUSIONTEMPLE1)?FALSE:(( (value)  )>MAP_INDEX_ILLUSIONTEMPLE6)?FALSE:TRUE  )
#define ITL_MAP_RANGE(mapnumber) ( ((mapnumber) < MAP_INDEX_ILLUSIONTEMPLE7)?FALSE:((mapnumber) > MAP_INDEX_ILLUSIONTEMPLE8 )?FALSE:TRUE )

extern int MaxViewportMonster;

inline bool ObjectMaxRange(int Index);
bool gObjIsCallMonIndex(int aIndex);	// dump 140430CC0

#define MAX_MONSTER_SEND_MSG	20
#define MAX_MONSTER_SEND_ATTACK_MSG 100
#define MAX_MONSTER_TYPE 1024
#define MAX_GUILD_LEN 8
#define MAX_DARKSIDE_TARGET 10
#define MAX_ACCOUNT_LEN 10
#define MAX_CHARNAME_LEN 10
#define TRADE_BOX_SIZE 32
#define MAGIC_SIZE 450 // S22: gObjMagicTextSave loop
#define INVETORY_WEAR_SIZE	12
#define INVENTORY_BAG_START INVETORY_WEAR_SIZE
#define TRADE_BOX_MAP_SIZE 32
#define PSHOP_SIZE 32
#define PSHOP_MAP_SIZE 32
#define PSHOP_START_RANGE 204
#define PSHOP_END_RANGE 236
#define MAX_SELF_DEFENSE 7 // S22 sub_14066E570/66E5C0/66E810: forward defense slots.
#define MAX_ST_HIT_DAMAGE 40
#define MAX_ZEN 2000000000
#define MAX_WAREHOUSE_ZEN	1000000000
#define ACTIVE_ITEM_SEARCH 0
#define CHAOS_BOX_SIZE 32
#define CHAOS_BOX_MAP_SIZE 32
#define MAX_BUFFEFFECT	48	// S22: obj+672, 48 x EFFECTLIST (dump gObjMakeViewportState 140309B80)
#define MAX_BUFFEFFECT_PARTY	40	// S22: party buff list (2E) sends at most 40 entries (dump 14060E360)
#define MAX_MUUN_EFFECT_LIST 3	// S22: Muun inventory 0..2 equipped (dump effect list x3, 104 bytes each)

#define INVENTORY_SIZE				239	// S22: 0-11 wear, 12-235 bags/ext, 236 pentagram, 237/238 earrings (loops in dump use < 239)
#define INVENTORY_PENTAGRAM			236
#define INVENTORY_EARRING_L			237	// S22 (dump: earring set check on +163056 / +163744)
#define INVENTORY_EARRING_R			238
#define DB_INVENTORY_SIZE			239	// S22 DataServer: dbInventory[7648], 32 bytes per item
#define DB_MAGIC_SIZE				450	// S22 DataServer: dbMagicList[2250], 5 bytes per skill
#define WAREHOUSE_SIZE				240	//-> 240
#define WAREHOUSE_BUFF				4096
#define MAIN_INVENTORY_SIZE			204	//-> 204
#define INVENTORY_MAP_SIZE			225	//-> 224
#define MAX_INVENTORY_H				24
#define MAX_INVENTORY_H2			28
#define MAX_INVENTORY_LEN			192
#define MAX_WAREHOUSE_H				30
#define MUUN_INVENTORY_SIZE			103	// S22: IGC_Muun_Inventory.Items 3296 bytes (DataServer dump 1400203A0)
#define EVENT_INVENTORY_SIZE		32
#define MUBOT_DATA_SIZE			512	// S22 Character.MuHelperData
#define EVENT_INVENTORY_MAP_SIZE	32

enum MAP_INDEX
{
	MAP_INDEX_EMPTY = -1,
	MAP_INDEX_RORENCIA = 0x0,
	MAP_INDEX_DUNGEON = 0x1,
	MAP_INDEX_DEVIAS = 0x2,
	MAP_INDEX_NORIA = 0x3,
	MAP_INDEX_LOSTTOWER = 0x4,
	MAP_INDEX_RESERVED = 0x5,
	MAP_INDEX_BATTLESOCCER = 0x6,
	MAP_INDEX_ATHLANSE = 0x7,
	MAP_INDEX_TARKAN = 0x8,
	MAP_INDEX_DEVILSQUARE = 0x9,
	MAP_INDEX_ICARUS = 0xa,
	MAP_INDEX_BLOODCASTLE1 = 0xb,
	MAP_INDEX_BLOODCASTLE2 = 0xc,
	MAP_INDEX_BLOODCASTLE3 = 0xd,
	MAP_INDEX_BLOODCASTLE4 = 0xe,
	MAP_INDEX_BLOODCASTLE5 = 0xf,
	MAP_INDEX_BLOODCASTLE6 = 0x10,
	MAP_INDEX_BLOODCASTLE7 = 0x11,
	MAP_INDEX_CHAOSCASTLE1 = 0x12,
	MAP_INDEX_CHAOSCASTLE2 = 0x13,
	MAP_INDEX_CHAOSCASTLE3 = 0x14,
	MAP_INDEX_CHAOSCASTLE4 = 0x15,
	MAP_INDEX_CHAOSCASTLE5 = 0x16,
	MAP_INDEX_CHAOSCASTLE6 = 0x17,
	MAP_INDEX_KALIMA1 = 0x18,
	MAP_INDEX_KALIMA2 = 0x19,
	MAP_INDEX_KALIMA3 = 0x1a,
	MAP_INDEX_KALIMA4 = 0x1b,
	MAP_INDEX_KALIMA5 = 0x1c,
	MAP_INDEX_KALIMA6 = 0x1d,
	MAP_INDEX_CASTLESIEGE = 0x1e,
	MAP_INDEX_CASTLEHUNTZONE = 0x1f,
	MAP_INDEX_DEVILSQUARE2 = 0x20,
	MAP_INDEX_AIDA = 0x21,
	MAP_INDEX_CRYWOLF_FIRSTZONE = 0x22,
	MAP_INDEX_CRYWOLF_SECONDZONE = 0x23,
	MAP_INDEX_KALIMA7 = 0x24,
	MAP_INDEX_KANTURU1 = 0x25,
	MAP_INDEX_KANTURU2 = 0x26,
	MAP_INDEX_KANTURU_BOSS = 0x27,
	MAP_INDEX_GAMEMASTER_MAP = 0x28, //0x28 OK
	MAP_INDEX_BARRACKS = 0x29, //0x29 OK
	MAP_INDEX_REFUGEE = 0x2a, //0x2a OK
	MAP_INDEX_ILLUSIONTEMPLE1 = 0x2d, //0x2d OK
	MAP_INDEX_ILLUSIONTEMPLE2 = 0x2e, //0x2e OK
	MAP_INDEX_ILLUSIONTEMPLE3 = 0x2f, //0x32 OK
	MAP_INDEX_ILLUSIONTEMPLE4 = 0x30, //0x30 OK
	MAP_INDEX_ILLUSIONTEMPLE5 = 0x31, //0x31 OK
	MAP_INDEX_ILLUSIONTEMPLE6 = 0x32, //0x32 OK
	MAP_INDEX_ELBELAND = 0x33, // 0x33 OK
	MAP_INDEX_BLOODCASTLE8 = 0x34,
	MAP_INDEX_CHAOSCASTLE7 = 0x35,
	MAP_INDEX_CALMNESS = 0x38,
	MAP_INDEX_RAKLION = 0x39,
	MAP_INDEX_HATCHERY = 0x3A,
	MAP_INDEX_SANTAVILLAGE = 0x3E,
	MAP_INDEX_VULCAN = 0x3F,
	MAP_INDEX_VULCANROOM = 0x40,
	MAP_INDEX_DOUBLE_GOER1 = 0x41,
	MAP_INDEX_DOUBLE_GOER2 = 0x42,
	MAP_INDEX_DOUBLE_GOER3 = 0x43,
	MAP_INDEX_DOUBLE_GOER4 = 0x44,
	MAP_INDEX_IMPERIAL1	= 0x45,
	MAP_INDEX_IMPERIAL2 = 0x46,
	MAP_INDEX_IMPERIAL3 = 0x47,
	MAP_INDEX_IMPERIAL4 = 0x48,
	MAP_INDEX_LORENMARKET = 0x4f,
	MAP_INDEX_KALRUTAN1 = 0x50,
	MAP_INDEX_KALRUTAN2 = 0x51,
	MAP_INDEX_ACHERON = 0x5b,
	MAP_INDEX_ARCA_WAR = 0x5c,
	MAP_INDEX_DEBENTER = 0x5F,
	MAP_INDEX_DEBENTER_ARCA_WAR = 0x60,
	MAP_INDEX_CHAOSCASTLE_SURVIVAL = 0x61,
	MAP_INDEX_ILLUSIONTEMPLE7 = 0x62,
	MAP_INDEX_ILLUSIONTEMPLE8 = 0x63,
	MAP_INDEX_URUK_MOUNTAIN = 0x64,
	MAP_INDEX_URUK_MOUNTAIN_ARCA_WAR = 0x65,
	MAP_INDEX_DEVILSQUARE_FINAL = 0x66,
	// S22 (Data\Map\MapList.xml)
	MAP_INDEX_TORMENTED_SQUARE_BATTLE1 = 0x67,
	MAP_INDEX_TORMENTED_SQUARE_BATTLE2 = 0x68,
	MAP_INDEX_TORMENTED_SQUARE_BATTLE3 = 0x69,
	MAP_INDEX_TORMENTED_SQUARE_BATTLE4 = 0x6A,
	MAP_INDEX_NARS = 0x6E,
	MAP_INDEX_FEREA = 0x70,
	MAP_INDEX_NIXIES_LAKE = 0x71,
	MAP_INDEX_QUEST_ZONE_ENTRANCE = 0x72,
	MAP_INDEX_LABYRINTH_OF_DIMENSIONS = 0x73,
	MAP_INDEX_DEEP_DUNGEON1 = 0x74,
	MAP_INDEX_DEEP_DUNGEON2 = 0x75,
	MAP_INDEX_DEEP_DUNGEON3 = 0x76,
	MAP_INDEX_DEEP_DUNGEON4 = 0x77,
	MAP_INDEX_DEEP_DUNGEON5 = 0x78,
	MAP_INDEX_4TH_QUEST = 0x79,
	MAP_INDEX_SWAMP_OF_DARKNESS = 0x7A,
	MAP_INDEX_KUBERA_MINE1 = 0x7B,
	MAP_INDEX_KUBERA_MINE2 = 0x7C,
	MAP_INDEX_KUBERA_MINE3 = 0x7D,
	MAP_INDEX_KUBERA_MINE4 = 0x7E,
	MAP_INDEX_KUBERA_MINE5 = 0x7F,
	MAP_INDEX_ABYSS_OF_ATLANS1 = 0x80,
	MAP_INDEX_ABYSS_OF_ATLANS2 = 0x81,
	MAP_INDEX_ABYSS_OF_ATLANS3 = 0x82,
	MAP_INDEX_SCORCHED_CANYON = 0x83,
	MAP_INDEX_RED_SMOKE_ICARUS = 0x84,
	MAP_INDEX_ARENIL_TEMPLE = 0x85,
	MAP_INDEX_ASHY_AIDA = 0x86,
	MAP_INDEX_OLD_KETHOTUM = 0x87,
	MAP_INDEX_BLAZE_KETHOTUM = 0x88,
	MAP_INDEX_KANTURU_UNDERGROUNDS = 0x89,
	MAP_INDEX_VOLCANO_IGNIS = 0x8A,
	MAP_INDEX_BOSS_BATTLE = 0x8B,
	MAP_INDEX_BLOODY_TARKAN = 0x8C,
	MAP_INDEX_TORMENTA_ISLAND = 0x8D,
	MAP_INDEX_TWISTED_KARUTAN = 0x8E,
	MAP_INDEX_KARDAMAHAL_UNDERGROUND_TEMPLE = 0x8F,
	MAP_INDEX_SWAMP_OF_DESTRUCTION = 0x90,
	MAP_INDEX_AQUILAS_TEMPLE = 0x91,
	MAP_INDEX_RAKLION_OF_OBLIVION = 0x92,
	MAP_INDEX_TARKAN_COPY = 0xA0,
	MAP_INDEX_LOST_LAND_OF_TARKAN = 0xC7,
};

enum EXP_GETTING_EVENT_TYPE {
	EVENT_TYPE_NONE = 0x0,
	EVENT_TYPE_PARTY = 0x1,
	EVENT_TYPE_DEVILSQUARE = 0x2,
	EVENT_TYPE_CHAOSCASTLE = 0x3,
	EVENT_TYPE_BLOODCASTLE = 0x4,
	EVENT_TYPE_CRYWOLF = 0x5,
	EVENT_TYPE_ILLUSIONTEMPLE = 0x6,
};

enum WING_CHECK_FLAG
{
	WCF_ITEMNUMBER = 100,
	WCF_ITEMTYPE = 101,
};

enum WING_TYPE
{
	NONE_WING = 10,
	FIRST_WING = 11,
	SECOND_WING = 12,
	THIRD_WING = 13,
	LITTLE_WING = 14,
	MONSTER_WRING = 15,
	CHAOSCASTLE_WING = 16,
	GOODANDDEVIL_WING = 17,
};

#define MAX_RESISTENCE_TYPE 7

#define R_ICE			0
#define R_POISON		1
#define R_LIGHTNING		2
#define R_FIRE			3
#define R_EARTH			4
#define R_WIND			5
#define R_WATER			6

#define OBJ_EMPTY -1
#define OBJ_MONSTER 2
#define OBJ_USER 1
#define OBJ_NPC	3
#define MAX_PARTY_LEVEL_DIFFERENCE	130
#define MAX_MAGIC 450 // S22: gObjMagicTextSave loop (Magic stride 40)
#define MAX_MONSTER_MAGIC 20	// S22 gObjGetMagicSearch (dump 14068EACC): 20 skills for the objects that are not players
#define MAX_GRANDRESET_REWARD 6	// IGC_GrandResetReward: allstats, strength, dexterity, vitality, energy, bonuscoin
#define MAX_VIEWPORT 75
#define MAX_ROAD_PATH_TABLE 16
#define MAX_ARRAY_FRUSTRUM 4
#define PLAYER_EMPTY  0
#define PLAYER_CONNECTED 1
#define PLAYER_LOGGED 2
#define PLAYER_PLAYING 3
#define MAX_CHECKSUM_KEY 1024
#define FRIEND_SERVER_STATE_LOGIN_FAIL	0
#define FRIEND_SERVER_STATE_OFFLINE		1
#define FRIEND_SERVER_STATE_ONLINE		2

#define MAIN_INVENTORY_RANGE(x) (((x)<0)?FALSE:((x)>MAIN_INVENTORY_SIZE-1)?FALSE:TRUE )
#define INVENTORY_RANGE(x) (((x)<0)?FALSE:((x)>INVENTORY_SIZE-1)?FALSE:TRUE )
#define WAREHOUSE_RANGE(x) (((x)<0)?FALSE:((x)>WAREHOUSE_SIZE-1)?FALSE:TRUE )
#define TRADE_BOX_RANGE(x) (((x)<0)?FALSE:((x)>TRADE_BOX_SIZE-1)?FALSE:TRUE )
#define OBJMON_RANGE(x) ( ((x)<0)?FALSE:((x)>g_ConfigRead.server.GetObjectMaxMonster()-1)?FALSE:TRUE)
#define PSHOP_RANGE(x) ( (((x)-MAIN_INVENTORY_SIZE)<0)?FALSE:(((x)-MAIN_INVENTORY_SIZE)>(INVENTORY_SIZE-MAIN_INVENTORY_SIZE-1))?FALSE:TRUE )
#define ATTRIBUTE_RANGE(x) (((x)<51)?FALSE:((x)>58)?FALSE:TRUE )

#define CURRENT_DB_VERSION	3
/*
 *	CHAR SET
 *	
 *	It Contains the Character Settings
 *	CS_CLASS(0)	Contains the Class and the ChangeUP
 *				You can use CS_GET_CLASS and CS_GET_CHANGEUP
 *	MAP of CHAR SET
 *
 *	    0         1			2		  3			4		  5			6		  7
 *	0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000
 *	AAAB   CC EEEE EEEE GGGG GGGG JJJJ MMMM PPPP SSSS VVVV WWWW XXXX XXXX YYYY YYYY
 *
 *	    8         9			10		  11		12		  13		14		  15
 *	0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000 0000
 *	ZZZZ ZZZZ ILOR U    aaaa aaad bbbb bbbc DDDD    e FFFF HHHH KKKK NNNN QQQQ TTTT
 *
 *		16		  17
 *	0000 0000 0000 0000
 *	       gf         
 *
 *	AAA Contain Class Character Definition (DK:1 DW:0 ELF:2 MG:3 DL:4)
 *	B Contains the Change UP (0:Normal 1:Evolved)
 *	CC Contains a value Acording m_ActionNumber fron gObj
 *
 *	DDDD Contains the 8..11 bits of Rigth Hand Item Index
 *	EEEE EEEE Contains the 0..7 bits Rigth Hand Item Index
 *
 *	FFFF Contains the 8..11 bits of Left Hand Item Index
 *	GGGG GGGG Contains the 0..7 bits of Left Hand Item Index
 *
 *	HHHH Contains the 5..8 Bits from Helmet Item Index
 *	I Contains the 4 bit from Helmet Item Index
 *	JJJJ Contains the 0..3 bits from Helmet Item Index
 *
 *	KKKK Contains the 5..8 Bits from Armor Item Index
 *	L Contains the 4 bit from Armor Item Index
 *	MMMM Contains the 0..3 bits from Armor Item Index
 *
 *	NNNN Contains the 5..8 Bits from Pants Item Index
 *	O Contains the 4 bit from Pants Item Index
 *	PPPP Contains the 0..3 bits from Pants Item Index
 *
 *	QQQQ Contains the 5..8 Bits from Gloves Item Index
 *	R Contains the 4 bit from Gloves Item Index
 *	SSSS Contains the 0..3 bits from Gloves Item Index
 *
 *	TTTT Contains the 5..8 Bits from Boots Item Index
 *	U Contains the 4 bit from Boots Item Index
 *	VVVV Contains the 0..3 bits from Boots Item Index
 *
 *	WWWW Contains Wings and Helper
 *
 *	XXXX XXXX Contains Levels (Shine Levels) from Wings and Boots
 *	YYYY YYYY Contains Levels (Shine Levels) from Gloves and Pants and Armor
 *	ZZZZ ZZZZ Contains Levels (Shine Levels) from Helmet , Right and Left HAnd
 *
 *	aaaa aaa Contains the If the item is Excellent
 *
 *	bbbb bbb Contains the If the item is SetItem
 *	c	1 if the Char have the Full Set Item
 *
 *	d Unkown
 *
 *	e Have Dark Horse?
 *
 *	f	Fenrir Inc Attack Damage
 *	g	Fenrir Dec Attack Damage
 */
#define CHAR_SET_SIZE		23	// S22 (see MAX_CHARSET_SIZE)

	#define CS_CLASS		0

	#define CS_WEAPON1_TYPE	1
	#define CS_WEAPON2_TYPE	2

	#define CS_WEAPON1_DATA	12
	#define CS_WEAPON2_DATA	13

	#define CS_HELMET1		13
	#define CS_HELMET2		9
	#define CS_HELMET3		3

	#define CS_ARMOR1		14
	#define CS_ARMOR2		9
	#define CS_ARMOR3		3

	#define CS_PANTS1		14
	#define CS_PANTS2		9
	#define CS_PANTS3		4

	#define CS_GLOVES1		15
	#define CS_GLOVES2		9
	#define CS_GLOVES3		4

	#define CS_BOOTS1		15
	#define CS_BOOTS2		9
	#define CS_BOOTS3		5


#define CHECK_LIMIT(value, limit) ( ((value)<0)?FALSE:((value)>((limit)-1))?FALSE:TRUE  )
#define CHECK_LIMIT2(value, base, limit) ( ((value)<base)?FALSE:((value)>((limit)-1))?FALSE:TRUE  )
#define CHECK_CLASS(value, type) ( ((value)!=(type))?FALSE:TRUE )

// Old CS defines
#define CS_SET_CLASS(x)			( ((x)<<5)& 0xE0 )		 //
#define CS_GET_CLASS(x)			( (((x)>>4)<<5)&(0xE0) ) //

#define CS_SET_CHANGEUP			0x10
#define CS_SET_CHANGEUP2		0x08

#define CS_GET_CHANGEUP(x)		( ((x)&0x07) )		 //

// Season X CS defines
#define CS_SET_CLASS_SX(x)		( ((x)<<4))		 //
#define CS_GET_CLASS_SX(x)		( (((x)>>4)<<4)) //

#define CS_SET_CHANGEUP_SX		0x08
#define CS_SET_CHANGEUP2_SX		0x04

#define CS_GET_CHANGEUP_SX(x)	( ((x)&0x07) )		 //

#define CS_SET_HELMET1(x) ( ((x) & 0x1E0) >> 5 )
#define CS_SET_HELMET2(x) ( ((x) & 0x10 ) << 3 )
#define CS_SET_HELMET3(x) ( ((x) & 0x0F ) << 4 )

#define CS_SET_ARMOR1(x) ( ((x) & 0x1E0) >> 1 )
#define CS_SET_ARMOR2(x) ( ((x) & 0x10 ) << 2 )
#define CS_SET_ARMOR3(x) ( ((x) & 0x0F )      )

#define CS_SET_PANTS1(x) ( ((x) & 0x1E0) >> 5 )
#define CS_SET_PANTS2(x) ( ((x) & 0x10 ) << 1 )
#define CS_SET_PANTS3(x) ( ((x) & 0x0F ) << 4 )

#define CS_SET_GLOVES1(x) ( ((x) & 0x1E0) >> 1 )
#define CS_SET_GLOVES2(x) ( ((x) & 0x10 )      )
#define CS_SET_GLOVES3(x) ( ((x) & 0x0F )      )

#define CS_SET_BOOTS1(x) ( ((x) & 0x1E0) >> 5 )
#define CS_SET_BOOTS2(x) ( ((x) & 0x10 ) >> 1 )
#define CS_SET_BOOTS3(x) ( ((x) & 0x0F ) << 4 )

#define CS_SET_WING1(x)  ( ((x) & 0x03 ) << 2 )
#define CS_SET_HELPER(x) ( ((x) & 0x03 )      )

#define CS_SET_SMALLLEVEL_RH(x)		( (x)       )
#define CS_SET_SMALLLEVEL_LH(x)		( (x) << 3  ) 
#define CS_SET_SMALLLEVEL_HELMET(x)	( (x) << 6  )
#define CS_SET_SMALLLEVEL_ARMOR(x)	( (x) << 9  )
#define CS_SET_SMALLLEVEL_PANTS(x)	( (x) << 12 )
#define CS_SET_SMALLLEVEL_GLOVES(x)	( (x) << 15 )
#define CS_SET_SMALLLEVEL_BOOTS(x)	( (x) << 18 )

#define CS_SET_SMALLLEVEL1(x)		( ((x) >> 16) & 0xFF )
#define CS_SET_SMALLLEVEL2(x)		( ((x) >> 8 ) & 0xFF )
#define CS_SET_SMALLLEVEL3(x)		((x) & 0xFF )

/*
 *	S22 CHAR SET (23 bytes, dump gObjMakePreviewCharSet 1406815C0, obj+2744)
 *
 *	[0]		Class (ClassNumber, not shifted)
 *	[1]		unused (always 0, skipped by the 0x45 viewport entry)
 *	[2..3]	WORD flags: bit0..3 ChangeUp 1..4, ActionNumber 0x80 -> bit3, 0x81 -> bit2
 *	[4..20]	old 9.5 CharSet[1..17] (same bit layout, index + 3)
 *			[20] high 3 bits hold m_ViewState (set on viewport creation)
 *	[21]	low nibble: wing level
 *	[22]	equipped flag item index (ItemKindA 22) or 0xFF
 */
#define MAX_CHARSET_SIZE		23
#define MAX_CHARSET_SIZE_OLD	18
#define CHARSET_CLASS			0
#define CHARSET_FLAGS			2
#define CS_INDEX(x)				( (x) + 3 )	// 9.5 CharSet index (x = 1..17) -> index in the 23 byte CharSet
#define CHARSET_VIEWSTATE		CS_INDEX(17)
#define CHARSET_WING_LEVEL		21
#define CHARSET_FLAG_ITEM		22

#define CHARSET_FLAG_CHANGEUP1	0x01
#define CHARSET_FLAG_CHANGEUP2	0x02
#define CHARSET_FLAG_CHANGEUP3	0x04
#define CHARSET_FLAG_CHANGEUP4	0x08
#define CHARSET_FLAG_ACTION_80	0x08
#define CHARSET_FLAG_ACTION_81	0x04

#include "ViewPortGuild.h"

typedef union tagPATHTABLE
{
	short sPathTable[16];
	char cPathTable[32];
} PATHTABLE, * LPPATHTABLE;

typedef struct tagActionState
{
	unsigned long Rest:1;	// 0
	unsigned long Attack:1;	// 1
	unsigned long Move:1;	// 2
	unsigned long Escape:1;	// 3
	unsigned long Emotion:4;	// 4
	unsigned long EmotionCount:8;	// 8

} ACTION_STATE, * LPACTION_STATE;

typedef struct tagInterfaceState
{
	DWORD use	: 2;
	DWORD state : 4;
	DWORD type	: 10;

} INTERFACE_STATE, * LPINTERFACE_STATE;

extern short RoadPathTable[MAX_ROAD_PATH_TABLE];
extern BOOL g_EnergyCheckOff;

struct HITDAMAGE_STRUCT	// S22 24 bytes (dump 140426A50)
{
	int number;	// 0
	INT64 HitDamage;	// 8
	ULONGLONG LastHitTime;	// 10 (GetTickCount64)
};

struct VIEWPORT_STRUCT
{
	char state;	// 0
	short number;	// 2
	unsigned char type;	// 4
	short index;	// 6
	int dis;	// 8
};

struct VIEWPORT_PLAYER_STRUCT
{
	char state;	// 0
	short number;	// 2
	unsigned char type;	// 4
	short index;	// 6
	int dis;	// 8

};

// Internal ordinary queue:20rows,24bytes each inT4. MsgTime is an absolute64-bit tick in ms.
// SubCode is signed64 for user state/heal/damage; monster dispatch intentionally consumes its low32bits.
struct MessageStateMachine
{
	int MsgCode;	// 0
	int SendUser;	// 4
	ULONGLONG MsgTime;	// 8
	INT64 SubCode;	// 10

	MessageStateMachine()
	{
		this->MsgCode = -1;
	}

};

// Internal multi-hit queue:100rows,32bytes each; subcodes remain32-bit, hit bytes at18h/19h.
struct ExMessageStateMachine
{
	int MsgCode;	// 0
	int SendUser;	// 4
	ULONGLONG MsgTime;	// 8
	int SubCode;	// 10
	int SubCode2;	// 14
	BYTE HitIndex;	// 18 - hit index of a multi-hit skill
	BYTE HitCount;	// 19 - number of hits

	ExMessageStateMachine()
	{
		this->MsgCode = -1;
	}
};

// S22 IGC.GameServer_R_dump.exe sub_1405945E0 writes the destination WORD; sub_140653EA0 reads and clears it.
// Transient summon state: LordSummonTime counts seconds; X/Y are tile bytes. No wire or database payload uses this struct.
struct SKILL_INFO
{
	void Clear()
	{
		this->GhostPhantomX = 0;
		this->GhostPhantomY = 0;
		this->RemedyOfLoveEffect = 0;
		this->RemedyOfLoveTime = 0;
		this->LordSummonTime = 0;
		this->LordSummonMapNumber = 0;
		this->LordSummonX = 0;
		this->LordSummonY = 0;
		this->SoulBarrierDefence = 0;
		this->SoulBarrierManaRate = 0;
		this->PoisonType = 0;
		this->IceType = 0;
		this->fInfinityArrowIncRate = 0.0;
	}

	BYTE	GhostPhantomX;
	BYTE	GhostPhantomY;
	short	RemedyOfLoveEffect;
	short	RemedyOfLoveTime;
	WORD	LordSummonTime;
	WORD	LordSummonMapNumber;	// Process-local destination map; zero when the summon state is cleared.
	BYTE	LordSummonX;
	BYTE	LordSummonY;
	int		SoulBarrierDefence;
	int		SoulBarrierManaRate;
	BYTE	PoisonType;
	BYTE	IceType;
	float	fInfinityArrowIncRate;
};

struct _MASTERLEVEL_PASSIVE_SKILL_OPTION
{
	_MASTERLEVEL_PASSIVE_SKILL_OPTION()
	{
		this->Clear();
	}

	void Clear()
	{
		iMpsAttackSuccessRate = 0.0;
		iMpsBlockingSuccessRate = 0.0;
		iMpsPVPAttackDmgRate = 0.0;
		iMpsPVPBlockingRate = 0.0;
		iMpsDownDur1 = 0.0;
		btMpsDownDur1Level = 0.0;
		iMpsDownDur2 = 0.0;
		iMpsDownDur3 = 0.0;
		iMpsResistancePoison = 0.0;
		iMpsResistanceThunder = 0.0;
		iMpsResistanceIce = 0.0;
		iMpsAutoRecoverLife = 0.0;
		iMpsAutoRecoverMana = 0.0;
		iMpsAutoRecoverAG = 0.0;
		iMpsAddPhysicDamage = 0.0;
		iMpsAddDamage = 0.0;
		iMpsTwoHandSwordAddDamage = 0.0;
		iMpsSwordAddDamage = 0.0;
		iMpsScultAddDamage = 0.0;
		iMpsSpearAddDamage = 0.0;
		iMpsTwoHandsPvPAttack = 0.0;
		iMpsAddAttackSpeed = 0.0;
		iMpsIgnoreEnemyDefence = 0.0;
		iMpsAddDoubleDamage = 0.0;
		iMpsAddSturn = 0.0;
		iMpsMaxManaRate = 0.0;
		iMpsAddMagicDamage = 0.0;
		iMpsTwoHandsMagicPower = 0.0;
		iMpsStaffMagicPower = 0.0;
		iMpsIncShield = 0.0;
		iMpsStaffAttackSpeed = 0.0;
		iMpsTwoHandsStaffManAttack = 0.0;
		iMpsShieldBlockRate = 0.0;
		iMpsBowAddDamage = 0.0;
		iMpsBowAddAttackSpeed = 0.0;
		iMpsTwoHandsBowAddDamage = 0.0;
		iMpsTwoHandsBowManAttack = 0.0;
		iMpsElfAddShield = 0.0;
		iMpsElfShieldBlockRate = 0.0;
		iMpsElfAddPhysicDamage = 0.0;
		iMpsCallMonHp = 0.0;
		iMpsCallMonDefense = 0.0;
		iMpsCallMonAttack = 0.0;
		iMpsIncMagicPower = 0.0;
		iMpsIncDamageFireProper = 0.0;
		iMpsIncDamageWindProper = 0.0;
		iMpsIncDamageThunderProper = 0.0;
		iMpsIncDotDamage = 0.0;
		iMpsAddSturn2 = 0.0;
		iMpsAddSpring = 0.0;
		iMpsAddMagicPowerStick = 0.0;
		iMpsAddCurseMagicBook = 0.0;
		iMpsAddManAttackStick = 0.0;
		iMpsAddAttackSpeedMagicBook = 0.0;
		iMpsIncPercentBerserker1 = 0.0;
		iMpsIncPercentBerserker2 = 0.0;
		iMpsIncValueBerserker3 = 0.0;
		iMpsIncMinMagicDamage = 0.0;
		iMpsIncDarkHorseDefense = 0.0;
		iMpsAddForceWaveDamage = 0.0;
		iMpsAddDarkSpiritDamage = 0.0;
		iMpsAddCriticalDamageRate = 0.0;
		iMpsAddExcellentDamageRate = 0.0;
		iMpsAddCeptorDamage = 0.0;
		iMpsIncCeptorManAttack = 0.0;
		iMpsAddShieldDefense = 0.0;
		iMpsAddShieldBlockingRage = 0.0;
		iMpsAddPetAttack = 0.0;
		iMpsAddControlAttack = 0.0;
		iMpsAddMinAttack = 0.0;
		iMpsAddMaxAttack = 0.0;
		iMpsCriticalRateInc = 0.0;
		iMpsAddBlockingRate_Monk = 0.0;
		iMpsMonkWeaponDamage = 0.0;
		iMpsMonkDoubleDamage = 0.0;
		iMpsMonkAddVitalToDefense = 0.0;
		iMpsPlusZen = 0.0;
		iMpsDefence = 0.0;
		iMpsMaxHP = 0.0;
		iMpsMaxBP = 0.0;
		iMpsMaxMana = 0.0;
		iMpsMonsterDieGetMana = 0.0;
		iMpsMonsterDieGetLife = 0.0;
		iMpsMonsterDieGetSD = 0.0;
		iMpsPlusExp = 0.0;
		iMpsMaxSD = 0.0;
		iMpsSDSpeed = 0.0;
		iMpsMaxAttackDamage = 0.0;
		iMpsMinAttackDamage = 0.0;
		iMpsDecreaseMana = 0.0;
		iMpsMaxMagicDamage = 0.0;
		iMpsMinMagicDamage = 0.0;
		iMpsPetDurDownSpeed = 0.0;
		iMpsMaxAttackMagicDamage = 0.0;
		iMpsMinAttackMagicDamage = 0.0;
		iMpsImmuneRate = 0.0;
		iMpsIncSetItemDefense = 0.0;
		iMpsReturnEnemyAttack = 0.0;
		iMpsIncEnergyStat = 0.0;
		iMpsIncVitalStat = 0.0;
		iMpsIncDexStat = 0.0;
		iMpsIncPowerStat = 0.0;
		iMpsAddWingDamageBlock = 0.0;
		iMpsAddWingDefense = 0.0;
		iMpsAddWingDamage = 0.0;
		iMpsIncLeadershipStat = 0.0;
		iMpsIncCriticalDamageRate = 0.0;
		iMpsRecoverManaRate = 0.0;
		iMpsRecoverHPRate = 0.0;
		iMpsIncExcellentDamageRate = 0.0;
		iMpsIncDoubleDamageRate = 0.0;
		iMpsIncIgnoreEnemyBlock = 0.0;
		iMpsRecoverSDRate = 0.0;
		iMpsIncTripleDamageRate = 0.0;
		iMpsComboDamage = 0.0;
		iMpsIncMaxBP = 0.0;
		iMpsMasManaRate_Wizard = 0.0;
		iMpsIncMaxMagicDamage = 0.0;
		iMpsIncExcellentDamageRate_Darklord = 0.0;
		iMpsIncDamageBloodHowling = 0.0;
		iMpsIncDarkSpiritAttackSpeed = 0.0;
		iMpsIncDarkSpiritDoubleDamageRate = 0.0;
		iMpsDarkSpiritIgnoreEnemyDefense = 0.0;
		iMpsDownDur1_Monk = 0.0;
		btMpsDownDur1Level_Monk = 0.0;
		iMpsPVPBlockingRate_Monk = 0.0;
		iMpsMaxSD_Monk = 0.0;
		iMpsAutoRecoverMana_Monk = 0.0;
		iMpsResistancePoison_Monk = 0.0;
		iMpsDownDur2_Monk = 0.0;
		iMpsSDSpeed_Monk = 0.0;
		iMpsAutoRecoverLife_Monk = 0.0;
		iMpsResistanceThunder_Monk = 0.0;
		iMpsDefence_Monk = 0.0;
		iMpsAutoRecoverAG_Monk = 0.0;
		iMpsResistanceIce_Monk = 0.0;
		iMpsDownDur3_Monk = 0.0;
		iMpsBlockingSuccessRate_Monk = 0.0;
		iMpsImmuneRate_Monk = 0.0;
		iMpsIncSetItemDefense_Monk = 0.0;
		iMpsReturnEnemyAttack_Monk = 0.0;
		iMpsIncEnergyStat_Monk = 0.0;
		iMpsIncVitalStat_Monk = 0.0;
		iMpsIncDexStat_Monk = 0.0;
		iMpsIncPowerStat_Monk = 0.0;
		iMpsAttackSuccessRate_Monk = 0.0;
		iMpsMaxHP_Monk = 0.0;
		iMpsMaxMana_Monk = 0.0;
		iMpsMaxBP_Monk = 0.0;
		iMpsPVPAttackDmgRate_Monk = 0.0;
		iMpsDecreaseMana_Monk = 0.0;
		iMpsMonsterDieGetSD_Monk = 0.0;
		iMpsMonsterDieGetLife_Monk = 0.0;
		iMpsAddMinAttack_Monk = 0.0;
		iMpsMonsterDieGetMana_Monk = 0.0;
		iMpsAddMaxAttack_Monk = 0.0;
		iMpsIncCriticalDamageRate_Monk = 0.0;
		iMpsRecoverManaRate_Monk = 0.0;
		iMpsRecoverHPRate_Monk = 0.0;
		iMpsIncExcellentDamageRate_Monk = 0.0;
		iMpsIncDoubleDamageRate_Monk = 0.0;
		iMpsIncIgnoreEnemyBlock_Monk = 0.0;
		iMpsRecoverSDRate_Monk = 0.0;
		iMpsIncTripleDamageRate_Monk = 0.0;
		fMpsBattleMind = 0.0;
		fMpsGrandMagicPowUp = 0.0;
		fMpsMarksman = 0.0;
		fMpsPainOfCurse = 0.0;
		fMpsLanceAddDamage = 0.0;
		fMpsShieldPowUp_GL = 0.0;
		fMpsLanceMastery = 0.0;
		fMpsShieldMastery_GL = 0.0;
		fMpsRetaliationDamage = 0.0;
		fMpsRageDamage = 0.0;
		fMpsMaxHPBoost = 0.0;
		fMpsElementalDefense = 0.0;
		fMpsRuneMaceMagicPower = 0.0;
		fMpsRuneMaceMastery = 0.0;
		fMpsShortSwordAddDamage = 0.0;
		fMpsShortSwordMastery = 0.0;
		fMpsMagicGunAddDamage = 0.0;
		fMpsMagicGunMastery = 0.0;
		fMpsTwoHandSword2AddDamage = 0.0;
		fMpsTwoHandSword2Mastery = 0.0;
		fMpsTwoHandStaff2MagicPower = 0.0;
		fMpsTwoHandStaff2Mastery = 0.0;
		fMpsMagicBookAttackSpeed = 0.0;
		fMpsMagicBookMastery = 0.0;
		fMpsOrbMagicPower = 0.0;
		fMpsOrbMastery = 0.0;
		fMpsBladeAddDamage = 0.0;
		fMpsBladeMastery = 0.0;
		fMpsWrathCombatPower = 0.0;
		fMpsBattleGloryCombatPower = 0.0;
		fMpsWandMagicPower = 0.0;
		fMpsElixirAttackSpeed = 0.0;
		fMpsElixirMastery = 0.0;
		fMpsHammerAddDamage = 0.0;
		fMpsHammerMastery = 0.0;
		fMpsReflectionBarrierMastery = 0.0;
		fMpsChargeValue = 0.0;
		fMpsProtectionShield = 0.0;
		fMpsWeaponBlock = 0.0;
		fMpsShieldBlock = 0.0;
		fMpsSteelArmor = 0.0;
		fMpsAbsorbLife = 0.0;
		fMpsAbsorbShield = 0.0;
		fMpsAdd4thWingDamage = 0.0;
		fMpsAdd4thWingDefense = 0.0;
	}

	float	iMpsAttackSuccessRate; // done
	float	iMpsBlockingSuccessRate; // done
	float	iMpsPVPAttackDmgRate; // done
	float	iMpsPVPBlockingRate; // done
	float	iMpsDownDur1; // done
	BYTE	btMpsDownDur1Level; // done
	float	iMpsDownDur2; // done
	float	iMpsDownDur3; // done
	float	iMpsResistancePoison; // done
	float	iMpsResistanceThunder; // done
	float	iMpsResistanceIce; // done
	float	iMpsAutoRecoverLife; // done
	float	iMpsAutoRecoverMana; // done
	float	iMpsAutoRecoverAG; // done
	float	iMpsAddPhysicDamage; // done
	float	iMpsAddDamage; // not used?
	float	iMpsTwoHandSwordAddDamage; // done
	float	iMpsSwordAddDamage; // done
	float	iMpsScultAddDamage; // done
	float	iMpsSpearAddDamage; // done
	float	iMpsTwoHandsPvPAttack; // done
	float	iMpsAddAttackSpeed; // done
	float	iMpsIgnoreEnemyDefence; // done, but no reference in CMasterLevelSkillTreeSystem class
	float	iMpsAddDoubleDamage; // done
	float	iMpsAddSturn; // done
	float	iMpsMaxManaRate; // done
	float	iMpsAddMagicDamage; // done
	float	iMpsTwoHandsMagicPower; // done
	float	iMpsStaffMagicPower; // done
	float	iMpsIncShield; // done
	float	iMpsStaffAttackSpeed; // done
	float	iMpsTwoHandsStaffManAttack;  // done
	float	iMpsShieldBlockRate; // done
	float	iMpsBowAddDamage; // done
	float	iMpsBowAddAttackSpeed; // done
	float	iMpsTwoHandsBowAddDamage; // done
	float	iMpsTwoHandsBowManAttack; // done
	float	iMpsElfAddShield; // done
	float	iMpsElfShieldBlockRate; // done
	float	iMpsElfAddPhysicDamage; // done
	float	iMpsCallMonHp; // done
	float	iMpsCallMonDefense; // done
	float	iMpsCallMonAttack; // done
	float	iMpsIncMagicPower; // done
	float	iMpsIncDamageFireProper; // done
	float	iMpsIncDamageWindProper; // done
	float	iMpsIncDamageThunderProper; // done
	float	iMpsIncDotDamage; // done
	float	iMpsAddSturn2; // done
	float	iMpsAddSpring; // done
	float	iMpsAddMagicPowerStick; // done
	float	iMpsAddCurseMagicBook; // done
	float	iMpsAddManAttackStick; // done
	float	iMpsAddAttackSpeedMagicBook; // done
	float	iMpsIncPercentBerserker1; // done
	float	iMpsIncPercentBerserker2; // done
	float	iMpsIncValueBerserker3; // done
	float	iMpsIncMinMagicDamage; // done
	float	iMpsIncDarkHorseDefense; // done
	float	iMpsAddForceWaveDamage; // not used
	float	iMpsAddDarkSpiritDamage; // done
	float	iMpsAddCriticalDamageRate; // done
	float	iMpsAddExcellentDamageRate; // done
	float	iMpsAddCeptorDamage; // done
	float	iMpsIncCeptorManAttack; // done
	float	iMpsAddShieldDefense; // done
	float	iMpsAddShieldBlockingRage; // done
	float	iMpsAddPetAttack; // done
	float	iMpsAddControlAttack; // done
	float	iMpsAddMinAttack; // done
	float	iMpsAddMaxAttack; // done
	float	iMpsCriticalRateInc; // done
	float	iMpsAddBlockingRate_Monk; // done
	float	iMpsMonkWeaponDamage; // done
	float	iMpsMonkDoubleDamage; // done
	float	iMpsMonkAddVitalToDefense; // done
	float	iMpsPlusZen; // done, but no reference in CMasterLevelSkillTreeSystem class
	float	iMpsDefence; // done
	float	iMpsMaxHP; // done
	float	iMpsMaxBP; // done
	float	iMpsMaxMana; // done
	float	iMpsMonsterDieGetMana; // done
	float	iMpsMonsterDieGetLife; // done
	float	iMpsMonsterDieGetSD; // done
	float	iMpsPlusExp; // not used
	float	iMpsMaxSD; // done
	float	iMpsSDSpeed; // done
	float	iMpsMaxAttackDamage; // done
	float	iMpsMinAttackDamage; // done
	float	iMpsDecreaseMana; // done
	float	iMpsMaxMagicDamage; // done
	float	iMpsMinMagicDamage; // done
	float	iMpsPetDurDownSpeed; // done
	float	iMpsMaxAttackMagicDamage; // done, but no reference in CMasterLevelSkillTreeSystem class
	float	iMpsMinAttackMagicDamage; // done, but no reference in CMasterLevelSkillTreeSystem class
	float	iMpsImmuneRate; // done
	float	iMpsIncSetItemDefense; // done
	float	iMpsReturnEnemyAttack; // done
	float	iMpsIncEnergyStat; // done
	float	iMpsIncVitalStat; // done
	float	iMpsIncDexStat; // done
	float	iMpsIncPowerStat; // done
	float	iMpsAddWingDamageBlock; // done
	float	iMpsAddWingDefense;	// +0xABB8: defense with a 3rd wing, added in CalcCharacter (dump 14057C120)
	float	iMpsAddWingDamage; // done
	float	iMpsIncLeadershipStat; // done
	float	iMpsIncCriticalDamageRate; // done
	float	iMpsRecoverManaRate; // done
	float	iMpsRecoverHPRate; // done
	float	iMpsIncExcellentDamageRate; // done
	float	iMpsIncDoubleDamageRate; // done
	float	iMpsIncIgnoreEnemyBlock; // done
	float	iMpsRecoverSDRate; // done
	float	iMpsIncTripleDamageRate; // done
	float	iMpsComboDamage; // done
	float	iMpsIncMaxBP; // done
	float	iMpsMasManaRate_Wizard; // done
	float	iMpsIncMaxMagicDamage; // done
	float	iMpsIncExcellentDamageRate_Darklord; // done
	float	iMpsIncDamageBloodHowling; // done
	float	iMpsIncDarkSpiritAttackSpeed; // done
	float	iMpsIncDarkSpiritDoubleDamageRate; // done
	float	iMpsDarkSpiritIgnoreEnemyDefense; // done
	// MONK done
	float	iMpsDownDur1_Monk;
	BYTE	btMpsDownDur1Level_Monk;
	float	iMpsPVPBlockingRate_Monk;
	float	iMpsMaxSD_Monk;
	float	iMpsAutoRecoverMana_Monk;
	float	iMpsResistancePoison_Monk;
	float	iMpsDownDur2_Monk;
	float	iMpsSDSpeed_Monk;
	float	iMpsAutoRecoverLife_Monk;
	float	iMpsResistanceThunder_Monk;
	float	iMpsDefence_Monk;
	float	iMpsAutoRecoverAG_Monk;
	float	iMpsResistanceIce_Monk;
	float	iMpsDownDur3_Monk;
	float	iMpsBlockingSuccessRate_Monk;
	float	iMpsImmuneRate_Monk;
	float	iMpsIncSetItemDefense_Monk;
	float	iMpsReturnEnemyAttack_Monk;
	float	iMpsIncEnergyStat_Monk;
	float	iMpsIncVitalStat_Monk;
	float	iMpsIncDexStat_Monk;
	float	iMpsIncPowerStat_Monk;
	float	iMpsAttackSuccessRate_Monk;
	float	iMpsMaxHP_Monk;
	float	iMpsMaxMana_Monk;
	float	iMpsMaxBP_Monk;
	float	iMpsPVPAttackDmgRate_Monk;
	float	iMpsDecreaseMana_Monk;
	float	iMpsMonsterDieGetSD_Monk;
	float	iMpsMonsterDieGetLife_Monk;
	float	iMpsAddMinAttack_Monk;
	float	iMpsMonsterDieGetMana_Monk;
	float	iMpsAddMaxAttack_Monk;
	float	iMpsIncCriticalDamageRate_Monk;
	float	iMpsRecoverManaRate_Monk;
	float	iMpsRecoverHPRate_Monk;
	float	iMpsIncExcellentDamageRate_Monk;
	float	iMpsIncDoubleDamageRate_Monk;
	float	iMpsIncIgnoreEnemyBlock_Monk;
	float	iMpsRecoverSDRate_Monk;
	float	iMpsIncTripleDamageRate_Monk;

	// S22 master passives without a 9.5 field (dump 14050E710, PlayerData offset)
	float	fMpsBattleMind;	// 630, +0xAC28: Battle Mind: melee damage at distance <= 2 (DK / Slayer / Illusion Knight)
	float	fMpsGrandMagicPowUp;	// 641, +0xAC2C: Grand Magic PowUp: wizardry at distance >= 4 (DW / Light Wizard)
	float	fMpsMarksman;	// 650, +0xAC30: Marksman: damage at distance >= 4 (Elf)
	float	fMpsPainOfCurse;	// 660, +0xAC34: Pain of Curse: curse at distance > 4 (Summoner)
	float	fMpsLanceAddDamage;	// 702, +0xAC38: Lance PowUp (spear, right hand)
	float	fMpsShieldPowUp_GL;	// 704, +0xAC3C: Shield PowUp (Grow Lancer), set only
	float	fMpsLanceMastery;	// 705, +0xAC40: Lance Mastery: double damage rate with a spear
	float	fMpsShieldMastery_GL;	// 707, +0xAC44: Shield Mastery (Grow Lancer), set only
	float	fMpsRetaliationDamage;	// 711, +0xAC48: Increases Retaliation DMG: argument of the Grow Lancer skill scripts
	float	fMpsRageDamage;	// 712, +0xAC4C: Increases Rage DMG: argument of the Grow Lancer skill scripts
	float	fMpsMaxHPBoost;	// 743, +0xAC50: Max HP Boost
	float	fMpsElementalDefense;	// 746, +0xAC54: Elemental DEF Increase
	float	fMpsRuneMaceMagicPower;	// 752, +0xAC58: Rune Mace Strengthener: wizardry
	float	fMpsRuneMaceMastery;	// 753, +0xAC5C: Rune Mace Mastery: double damage rate
	float	fMpsShortSwordAddDamage;	// 783, +0xAC68: Short Sword Strengthener
	float	fMpsShortSwordMastery;	// 784, +0xAC6C: Short Sword Mastery: attack speed
	float	fMpsMagicGunAddDamage;	// 831, +0xAC70: Magic Gun Strengthener: wizardry and damage
	float	fMpsMagicGunMastery;	// 832, +0xAC74: Magic Gun Mastery: double damage rate
	float	fMpsTwoHandSword2AddDamage;	// 871, +0xAC7C: Two-handed Sword Strengthener (Illusion Knight)
	float	fMpsTwoHandSword2Mastery;	// 873, +0xAC80: Two-handed Sword Mastery (Illusion Knight): double damage rate
	float	fMpsTwoHandStaff2MagicPower;	// 872, +0xAC84: Two-handed Staff Strengthener (Light Wizard): wizardry
	float	fMpsTwoHandStaff2Mastery;	// 874, +0xAC88: Two-handed Staff Mastery (Light Wizard): double damage rate
	float	fMpsMagicBookAttackSpeed;	// 859, +0xAC8C: Magic Book Strengthener: attack speed
	float	fMpsMagicBookMastery;	// 860, +0xAC90: Magic Book Mastery: double damage rate
	float	fMpsOrbMagicPower;	// 864, +0xAC94: Orb Strengthener: wizardry
	float	fMpsOrbMastery;	// 875, +0xAC98: Orb Mastery: attack speed
	float	fMpsBladeAddDamage;	// 892, +0xACA0: Blade Strengthener
	float	fMpsBladeMastery;	// 893, +0xACA4: Blade Mastery: double damage rate
	float	fMpsWrathCombatPower;	// 895, +0xACA8: Wrath Strengthener master value (dump 140520480), combat power with buff 424 / 425
	float	fMpsBattleGloryCombatPower;	// 915, +0xACAC: Battle Glory Strengthener master value (dump 140523ED0), combat power with buff 436 / 437
	float	fMpsWandMagicPower;	// 907, +0xACB0: Wand Strengthener: wizardry
	float	fMpsElixirAttackSpeed;	// 909, +0xACB4: Elixir Strengthener: attack speed
	float	fMpsElixirMastery;	// 910, +0xACB8: Elixir Mastery: double damage rate
	float	fMpsHammerAddDamage;	// 926, +0xACBC: Hammer Strengthener
	float	fMpsHammerMastery;	// 927, +0xACC0: Hammer Mastery: double damage rate
	float	fMpsReflectionBarrierMastery;	// +0xAC9C: Reflection Barrier Mastery value on the target (863)
	float	fMpsChargeValue;	// +0xAC78: master value of the Magic Gladiator charge in use (865..870, dump 14048AB40)

	// 4th tree common passives (dump 14050E710, read through the accessors 14051FB00..14051FB50 on PlayerData+0xAA34)
	float	fMpsProtectionShield;	// 623.., +0xAC10: rate (1/100 %) of taking 10 x the shield defense off a hit (dump 140561A80)
	float	fMpsWeaponBlock;	// 624.., +0xAC14: rate (1/100 %) of blocking a physical hit with a weapon
	float	fMpsShieldBlock;	// 625.., +0xAC18: rate (1/100 %) of blocking a hit with a shield
	float	fMpsSteelArmor;	// 626.., +0xAC1C: perfect defense (CObjCalCharacter::GetPerfectDefense)
	float	fMpsAbsorbLife;	// 628.., +0xAC20: life taken back on a hit (50 % of the hits)
	float	fMpsAbsorbShield;	// 629.., +0xAC24: SD taken back on a hit (50 % of the hits)

	// 4th tree side options of the ItemKindB 76 wings (dump 1400972A0, C4thSkillTree::Calc4thWingSideOption)
	float	fMpsAdd4thWingDamage;	// +0xABC4: 1145 / 1193..1195 (and 1158..1160 as the dump), damage / wizardry / curse
	float	fMpsAdd4thWingDefense;	// +0xABBC: 1140, defense
};

struct EFFECTLIST
{
	WORD BuffIndex;	// S22: WORD (buffs up to 460)
	BYTE EffectCategory;
	BYTE EffectType1;
	BYTE EffectType2;
	int EffectValue1;
	int EffectValue2;
	ULONGLONG EffectSetTime;
	int EffectDuration;	// +24 (dump)
};

// S22 viewport buff entry - dump gObjMakeViewportState 140309B80 (8 bytes per buff)
#pragma pack (1)
struct PMSG_VIEWPORT_BUFF
{
	WORD wBuffIndex;
	WORD Pad;
	int iDuration;
};
#pragma pack ()

static_assert(sizeof(PMSG_VIEWPORT_BUFF) == 8, "S22 viewport buff entry must be 8 bytes");

// size of a viewport entry (fixed part + iBuffCount buffs)
#define VIEWPORT_ENTRY_SIZE(type, iBuffCount)	( offsetof(type, BuffEffectList) + ((iBuffCount) > 0 ? (iBuffCount) : 0) * sizeof(PMSG_VIEWPORT_BUFF) )

#pragma pack (1)
struct PENTAGRAMJEWEL_INFO
{
	BYTE btJewelPos;
	BYTE btJewelIndex;
	BYTE btMainAttribute;
	BYTE btItemType;
	WORD wItemIndex;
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
	BYTE btSetOption;	// 17 - set of a mastery errtel (ErrtelSetOption.xml), 0xFF = none; the S22 row is 18 bytes

	void Clear()
	{
		this->btJewelPos = -1;
		this->btJewelIndex = -1;
		this->btMainAttribute = -1;
		this->btItemType = -1;
		this->wItemIndex = -1;
		this->btLevel = 0;
		this->btRank1OptionNum = -1;
		this->btRank1Level = -1;
		this->btRank2OptionNum = -1;
		this->btRank2Level = -1;
		this->btRank3OptionNum = -1;
		this->btRank3Level = -1;
		this->btRank4OptionNum = -1;
		this->btRank4Level = -1;
		this->btRank5OptionNum = -1;
		this->btRank5Level = -1;
		this->btSetOption = -1;
	}
};
#pragma pack ()

enum PENTAGRAM_ERRTEL_KIND	// errtel slot of the pentagram (m_SocketOption[0..4])
{
	ERRTEL_ANGER = 0,
	ERRTEL_BLESSING = 1,
	ERRTEL_INTEGRITY = 2,
	ERRTEL_DIVINITY = 3,
	ERRTEL_RADIANCE = 4,
	MAX_ERRTEL_KIND = 5,
};

#define MAX_ERRTEL_RANK	5
#define MAX_PENTAGRAM_ACTIVE_OPTION	7

struct PENTAGRAM_ERRTEL_RANK
{
	int iOptionNum;	// RankOptionNum of PentagramJewelOptionValue.xml
	int iValue;	// value at the rank level
};

// S22 - PlayerData+44248..44531 (dump CalcPentagramItem 1405BC890): what the errtels of the equipped pentagram give, read by
// the elemental calculation of CalcCharacter (1405891D0), GetElementalDamage (140577C30) and the pentagram hit (1405716E0)
struct PENTAGRAM_OPTION
{
	int m_iRankCount[MAX_ERRTEL_KIND];	// +44248: ranks with an option of each errtel
	PENTAGRAM_ERRTEL_RANK m_Errtel[MAX_ERRTEL_KIND][MAX_ERRTEL_RANK];	// [kind][rank - 1]
	int m_iActiveOption[MAX_PENTAGRAM_ACTIVE_OPTION];	// +44504: enabled options of PentagramOption.xml (CPentagramSystem::IsOptionActive)
};

struct _BOT_BUFF_LIST
{
	WORD wBuffId;
	WORD wDuration;
	int iEffect;
	WORD wEffectType;
};

struct EXC_WING_OPTION
{
	EXC_WING_OPTION()
	{
		this->Clear();
	}

	void Clear()
	{
		this->iWingOpIgnoreEnemyDefense = 0;
		this->iWingOpReturnEnemyDamage = 0;
		this->iWingOpRecoveryHP = 0;
		this->iWingOpRecoveryMana = 0;
		this->iWingOpAddDoubleDamage = 0;
	}

	int iWingOpIgnoreEnemyDefense;
	int iWingOpReturnEnemyDamage;
	int iWingOpRecoveryHP;
	int iWingOpRecoveryMana;
	int iWingOpAddDoubleDamage;
};

#define MAX_USER_STAT_OPTIONS 5	// S22 PlayerData+0xD224, 5 entries of 8 bytes (dump 14049BA80)

// S22 StatSpecialize.xml option active on the character (dump PlayerData+0xD224): the option index (STAT_SPECIALIZE_OPTIONS,
// 0 = free slot) and the multiplier of its stat step (StatVal / 100, interpolated by CStatSpecialize::CalcStatOption). The value
// is computed when it is used (CStatSpecialize::GetOptionValue)
struct STAT_USER_OPTION
{
	STAT_USER_OPTION()
	{
		this->Clear();
	}

	void Clear()
	{
		this->StatOptionID = 0;
		this->StatOptionPercent = 0.0f;
	}

	BYTE StatOptionID;
	float StatOptionPercent;
};

class CMuunOpt;
class CMuunAddOpt;

struct _tagMUUN_EFFECT_LIST
{
	_tagMUUN_EFFECT_LIST()
	{
		this->Clear();
	}

	void Clear()
	{
		this->nIndex = 0;
		this->nMuunItemNum = 0;
		this->nCategory = 0;
		this->bOptEnable = 0;
		this->nOptType = 0;
		this->nOptValue = 0;
		this->bAddOptEnable = 0;
		this->nAddOptType = 0;
		this->nAddOptValue = 0;
		this->nSetTime = 0;
		this->nDuration = 0;
		this->pCMuunInfo = NULL;
		this->pCMuunOpt = NULL;
		this->pCMuunAddOpt = NULL;
		this->nTotalVal = 0;
		this->nSkillDelayTime = 0;
		this->bSkillUsed = false;
		this->bTempestCondition = false;
		this->nTargetIndex = -1;
		this->nTickTime = 0;
		this->nConditionType = 0;
		this->nConditionVal1 = 0;
		this->nConditionVal2 = 0;
		this->nConVal = 0;
	}

	int nIndex;
	int nMuunItemNum;
	char nCategory;
	bool bOptEnable;
	char nOptType;
	int nOptValue;
	bool bAddOptEnable;
	char nAddOptType;
	int nAddOptValue;
	DWORD nSetTime;
	int nDuration;
	CMuunInfo *pCMuunInfo;
	CMuunOpt *pCMuunOpt;	// MuunOption.xml row of the player level
	CMuunAddOpt *pCMuunAddOpt;	// MuunAddOption.xml row of the player level
	int nTotalVal;
	int nSkillDelayTime;
	int nTickTime;
	bool bSkillUsed;
	bool bTempestCondition;	// evolved Tempest Muun: TempestCondition* of MuunOption.xml (dump PlayerData+72104)
	int nTargetIndex;
	int nConditionType;	// MUUN_CONDITION_TYPE of the option row (dump effect +56, set by SetUserMuunEffect)
	int nConditionVal1;	// dump effect +60
	int nConditionVal2;	// dump effect +64
	int nConVal;	// kill count / play time seconds of conditions 5..7, IGC_Muun_ConditionInfo.Value (dump effect +96)
};

struct _tagMOVE_MAPSERVER_AUTHINFO
{
	char szCharName[MAX_ACCOUNT_LEN+2];
	int iJA1;
	int iJA2;
	int iJA3;
	int iJA4;
};

struct CharacterNameOfUBF
{
	void Clear()
	{
		memset(this->szCharacterName, 0, MAX_ACCOUNT_LEN+1);
		memset(this->szCharacterNameOfUBF, 0, MAX_ACCOUNT_LEN+1);
		this->nServerCodeOfHomeWorld = 0;
	}

	char szCharacterName[MAX_ACCOUNT_LEN+1];
	char szCharacterNameOfUBF[MAX_ACCOUNT_LEN+1];
	WORD nServerCodeOfHomeWorld;
};

class CNameConvert
{
public:
	void InitData();
	void InputData(int cnt, const char *name, const char *realNameOfUBF, WORD serverCode, int Length);
	char * ConvertNameToRealName(const char *name);
	char * ConvertRealNameToName(const char *realName);
	WORD FindServerCodeAtCharacterName(const char *Name);
	char * ConvertSlotIndexToName(int slotindex);
	int IsDuplicationOfName();

private:
	CharacterNameOfUBF m_perCharacterInfo[5];
};

extern ExMessageStateMachine ** gSMAttackProcMsg;
extern MessageStateMachine ** gSMMsg;


#define MAX_HELPER_EXTRA_ITEM		25
#define MAX_HELPER_BUFF				6

// the helper settings the server keeps (dump 14053D390, USER_DATA +72392..), from the 512 bytes of MuHelperData
#define MAX_HARMONY_RENEWAL_EFFECT	25	// HARMONY_EFFECT_COUNT (HarmonyOptionRenewal.h)

struct HARMONY_RENEWAL_PENDING	// HarmonyOptionRenewal options waiting for the confirmation (dump PlayerData+83632)
{
	bool bActive;
	BYTE btIndex[3];
	WORD wValue[3];
	UINT64 Serial;
	BYTE btItemPos;
	BYTE btJewelPos;

	void Clear()
	{
		this->bActive = false;
		memset(this->btIndex, -1, sizeof(this->btIndex));
		memset(this->wValue, -1, sizeof(this->wValue));
		this->Serial = 0;
		this->btItemPos = 0xFF;
		this->btJewelPos = 0xFF;
	}
};

#define MAX_QUEST_MONSTER_KILL	5

struct QUEST_MONSTER_KILL	// one kill job of the running class quest
{
	short sMonster;	// -1 = free
	short sCount;
};

struct QUEST_MONSTER_KILL_INFO	// ClassQuest kill jobs (Job Type 2), DataServer 14:00 / 14:01 (dump PlayerData+73080)
{
	bool bLoaded;
	short sQuestIndex;	// -1 = none
	QUEST_MONSTER_KILL Kill[MAX_QUEST_MONSTER_KILL];

	void Clear()
	{
		this->sQuestIndex = -1;

		for (int i = 0; i < MAX_QUEST_MONSTER_KILL; i++)
		{
			this->Kill[i].sMonster = -1;
			this->Kill[i].sCount = 0;
		}
	}
};

struct MUHELPER_SETTINGS	// from MUHELPER_DATA (OfflineLevelling.h), dump PlayerData+72392
{
	bool bLoaded;
	BYTE btHuntingRange;	// +1 low nibble, 1..8 (0 with DisableMovement)
	BYTE btObtainRange;	// +1 high nibble, 1..8
	WORD wReturnTime;	// +2, seconds before walking back to the start position
	WORD wBasicSkill;	// +4
	WORD wActivationSkill[2];	// +6, +10: read, but the Off-Level 1.5 of the dump never uses them
	bool bBuff;	// +24 0x400
	WORD wBuffSkill[MAX_HELPER_BUFF];	// +16, +18, +20, +440, +442, +444
	bool bBuffItem;	// +434 0x01
	WORD wBuffItem[3];	// +428, +430, +432: item codes of BuffEffectManager.xml, 0xFFFF none
	bool bParty;	// +24 0x40: party buffs (Wizard, Elf, Light Wizard, Lemuria Mage)
	bool bPartyBuffInterval;	// +24 0x100: party buffs every wPartyBuffInterval even if the member has them
	WORD wPartyBuffInterval;	// +14, seconds (10 when 0), also the party heal interval
	bool bPartyDistance;	// +434 0x200
	BYTE btPartyDistance;	// +434 bits 10..13, 1..8 (else the PartySkillRange of the skills)
	bool bPartyHeal;	// +24 0x80
	BYTE btPartyHealRate;	// +22 bits 12..15 * 10
	WORD wPartyHealSkill[2];	// +450, +452 (Elf: the second one every wPartyBuffInterval with btAlternatePartyHeal)
	bool bAlternatePartyHeal;	// +446
	bool bAutoPotion;	// +24 0x01
	BYTE btPotionRate;	// +22 low nibble * 10
	bool bAutoHeal;	// +24 0x02 (Elf, Lemuria Mage)
	BYTE btHealRate;	// +22 bits 4..7 * 10
	bool bDrainLife;	// +24 0x04 (Summoner)
	BYTE btDrainLifeRate;	// +22 bits 8..11 * 10
	bool bEliteManaPotion;	// +26 0x1000: (14,71) when there are no mana potions
	bool bRepair;	// +26 0x20
	bool bMuunEnergy;	// +434 0x40: Jewel of Life on the muuns without energy
	bool bMountBless;	// +434 0x100: Jewel of Bless on the mount
	bool bPickAllNear;	// +26 0x40
	bool bPickSelected;	// +26 0x80
	bool bPickJewel;	// +0 0x08 (ItemKindA 9)
	bool bPickExcellent;	// +0 0x20
	bool bPickAncient;	// +0 0x10
	bool bPickZen;	// +0 0x40
	bool bPickExtra;	// +0 0x80
	bool bPickMuun;	// +26 0x8000 (ItemKindA 11)
	char szExtraItem[MAX_HELPER_EXTRA_ITEM][16];	// +28
};


#define MAX_CHAT_BLOCK	20

struct ANNIVERSARY_USER_QUEST	// AnniversaryEvent.xml quest of the account, 0xFF unused
{
	BYTE btQuest;
	int iCount;
	bool bDirty;
};

struct ANNIVERSARY_USER_REWARD	// event level reward: 0 to collect, 1 collected; -1 unused
{
	int iLevel;
	BYTE btState;
	bool bDirty;
};

// S22 auto stat distribution of the mobile client (PlayerData +53656, 48 bytes): AB:00 settings, DataServer C3:B0 / C3:B1
// (IGC_LoadAutoStat / IGC_SaveAutoStat), applied after level up and reset (dump 14009A880)
#define MAX_AUTOSTAT_STAT	5	// strength, dexterity, vitality, energy, command

struct AUTOSTAT_DATA
{
	bool bLoaded;	// +0
	BYTE btEnable;	// +1
	BYTE btPercent;	// +2 - the values are % of the free points
	BYTE btStopAtTarget;	// +3 - each stat stops at its target
	WORD wFreePointsMin;	// +4 - free points kept
	int iValue[MAX_AUTOSTAT_STAT];	// +8
	int iTarget[MAX_AUTOSTAT_STAT];	// +28
};

#pragma pack (1)
struct CHAT_BLOCK_ENTRY	// 13 bytes, same layout in the client list (6E:00)
{
	BYTE btUsed;
	BYTE btIndex;
	char szName[MAX_ACCOUNT_LEN + 1];
};
#pragma pack ()

// S22 Monster Soul converter of a user (MonsterSoul.h, dump CMonsterSoul user slot +48, 80 bytes)
#define MAX_MONSTER_SOUL_GAIN		4
#define MAX_MONSTER_SOUL_CONVERTER	30

enum MONSTER_SOUL_CONVERTER_STATUS
{
	MONSTER_SOUL_STATUS_EXPIRED = -1,
	MONSTER_SOUL_STATUS_COLLECT = 0,
	MONSTER_SOUL_STATUS_COMPLETE = 1,
};

struct MONSTER_SOUL_GAIN
{
	bool bUse;
	int iAreaID;
	int iCount;
};

struct MONSTER_SOUL_CONVERTER
{
	bool bUse;
	WORD wItemCode;
	BYTE btLevel;
	UINT64 i64Serial;
	INT64 i64ExpireTime;
	int iStatus;	// MONSTER_SOUL_CONVERTER_STATUS
	MONSTER_SOUL_GAIN Gain[MAX_MONSTER_SOUL_GAIN];
};

struct CHARACTER_ITEM_DROP_COUNT	// CCharacterItemDrop
{
	CHARACTER_ITEM_DROP_COUNT() { iCount = 0; bChanged = true; }

	int iCount;
	bool bChanged;	// saved with the character
};

class CImperialGuardianInfo;

class USER_DATA
{
public:
	USER_DATA();
	virtual ~USER_DATA();

	void Init(bool VipReset = true);

public:
	char Ip_addr[16];	// 18
	char HWID[100];
	UINT64 Experience;	// AC
	UINT64 NextExp; // B0
	UINT64 MasterExperience;
	UINT64 MasterNextExp;
	short MasterLevel;
	int LevelUpPoint; // A4
	int	MasterPoint;	// dump PlayerData +104
	int	MasterPointUsed;	// dump PlayerData +108: master points spent (learn 1405102FE, DB load 14065FD2B, reset 14047B259 sets 0)
	int   iFruitPoint;	// A8 - Character.FruitDecPoint
	int   m_iFruitAddPoint;	// Character.FruitAddPoint
	// S22 Character columns (DataServer 06/07)
	bool  m_bOpenHuntingLog;
	int   m_iStatGP;
	int   m_iStatCoin;
	int   m_i4thSkillPoint;	// dump PlayerData +73052
	int   m_i4thSkillPointUsed;	// dump PlayerData +73056: 4th tree points spent (7E/01 140086A1E, 7E/05 140086DE7, DB load 14065FCA5, reset 14047B265 sets 0)
	WORD  m_wAddStrength;
	WORD  m_wAddDexterity;
	WORD  m_wAddVitality;
	WORD  m_wAddEnergy;
	WORD  m_wAddLeadership;
	int   m_iGrandResets;
	int   m_iGrandResetReward[MAX_GRANDRESET_REWARD];	// dump PlayerData +73320..+73340: GrandResetCMD Nexus rewards (ResetCommand.h), DataServer C3:12
	bool  m_bShopCommand;	// dump PlayerData +72384: shop opened by HuntShopCMD, the shop requests take the shop without NPC
	int   m_iMonStat;
	int   m_iPCR;
	int   m_iLVLB;
	int   m_iBuffSavedDefense;	// dump PlayerData+0x11ABC: the defense before buff effect 253 (CBuffEffect, 140305D83 / 1403070AA)
	int   m_iEGSetBonusScore;	// EGSetBonus [SetBonus] score of the equipped items (CEGSetBonus::CalcSetBonus), dump PlayerData+0x12634
	int   m_iAge;
	int   m_iCJL;
	BYTE  m_btStarterInventory;
	BYTE  m_btWingCoreType;
	BYTE  m_btWingCoreLevel;
	INT64 m_i64LastFreePotionUseTime;
	int   m_iLastUseSkill;	// S22 USER_DATA +44240, set by CSkillUseTime::CheckSkillTime
	int   m_iBloodSkillCount;	// +82968, uses in a row of Ice / Fire Blood
	int   m_iRunePhraseCount;	// +85340, uses in a row of Rune Phrase
	float m_fAbilityCardOption[87];	// +84928, ABILITY_CARD_OPTION_INDEX (CAbilityCard::CalcOption)
	BYTE  m_btExtraAbilityNuke;	// +85248, material card options 80..82 (5th tree extra ability)
	BYTE  m_btExtraAbilityBolt;	// +85249
	BYTE  m_btExtraAbilityWideArea;	// +85250
	int   m_iLegendaryExtraAttack[3];	// +85312, legendary bonus options 4..6: Nuke / Bolt / Wide Area attack power
	short m_wLegendaryElementalDefense;	// +82972, legendary fairy shield base option: elemental defense %
	short m_wLegendaryObsidian;	// +82974, legendary lancer shield option 4: obsidian effect
	BYTE  m_btGuildBuffStatus;	// +85296 (0x14D30): GuildStatus the guild buff level was taken with (DGAnsGuildBuffInfo 1403E0780)
	short m_sGuildBuffLevel;	// +85298 (0x14D32): Guild.G_Buff of the guild (ExDB FA), 0 = no guild buff
	BYTE  m_btGuildBuffExp;	// +85300 (0x14D34): exp % of the guild buff (CObjCalCharacter::CalcGuildBuff 14058AAC5)
	ULONGLONG m_dwMagicCircleTime;	// +73304, 4th tree magic circle: last summon tick
	int   m_iMagicCircleSkill;	// +73312, skill that summoned it
	int   m_iMagicCircleIndex;	// +73316, circle object, -1 = none
	bool  m_bUserWatchTrace;	// +0x127F0: set by the GM user watch command (14040AA5C), every packet of the user goes to [Logs] UserWatchTrace
	float m_fBerserkerMagicDamage;	// +43768 (0xAAF8): 469 / 470 value added to the Berserker wizardry formula
	float m_fBerserkerAttackSpeed;	// +43772 (0xAAFC): 470 value added to the Berserker attack speed formula
	float m_fDarknessCurseDamage;	// +44128 (0xAC60): 770 / 771 value added to the Darkness curse formula
	float m_fDarknessDefense;	// +44132 (0xAC64): 771 value added to the Darkness defense formula
	BYTE  m_btSetSkillAttackAdd;	// +43001, set option 188: Greater Damage %
	BYTE  m_btSetSkillDefenseAdd;	// +43002, set option 189: Greater Defense %
	BYTE  m_btSetSkillBlessAdd;	// +43003, set option 190: Bless stats
	short m_wSetSolidProtectionAttack;	// +43008, set options 194 / 302: Solid Protection attack
	short m_wSetSolidProtectionLife;	// +43010, set option 195: Solid Protection absorbed life %
	short m_wSetHealAdd;	// +43036, set option 305: Heal
	short m_wSetOpAddDefense2;	// +42962, set options 185 / 282
	short m_wSetOpAddMagic;	// +42966, set options 187 / 281
	short m_wSetOpAddMagicCurse;	// +42970, set options 193 / 291
	BYTE  m_btSetOpTripleDamage;	// +42994, set option 191
	short m_wSetSolidProtectionDefense;	// +43012, set option 196: with a shield and Solid Protection 1204
	short m_wSetExtraCriticalRate;	// +43020, set options 297..300 (/ 100): extra damage rates
	short m_wSetExtraExcellentRate;	// +43022
	short m_wSetExtraDoubleRate;	// +43024
	short m_wSetExtraAdditionalRate;	// +43026
	short m_wSetExtraAttack;	// +43018, set option 307
	short m_wSetExtraDefense;	// +43028, set option 308
	short m_wSet4thSkillDamage;	// +43014, set option 294: minimum damage of the 4th tree skills
	short m_wSet5thSkillDamage;	// +43016, set option 301: minimum damage of the 5th tree skills
	short m_wSetElementalBuffAdd;	// +43032, set option 303: added to the elf elemental attack / defense buff value
	short m_wSetPartyHealAdd;	// +43038, set option 306: Party Healing
	BYTE  m_btWingVoucherPos;	// S22 USER_DATA +84200, inventory position of the open wing voucher, 0xFF = none
	WORD  m_wPlayGuideLv;	// OptionData.PlayGuideLv
	int   m_iCharacterDbNumber;	// Character.id
	CImperialGuardianInfo * m_lpImperialGuardian;	// S22 USER_DATA +84248
	ULONGLONG m_i64ImperialGuardianTalkTick;	// 31:07, 60 s between entries
	bool m_bIceWindHidden;	// S22 USER_DATA +75256: hidden in the Ice Wind castle during the battle
	bool  m_bCharacterItemDropLoaded;	// S22 USER_DATA +85274 (ExDataServer 4E:10)
	std::map<int, CHARACTER_ITEM_DROP_COUNT> m_mapCharacterItemDrop;	// S22 USER_DATA +85280: DropID -> count
	bool  m_bEventMapEnterLoaded;	// EventMapPoint daily entry counts (ExDataServer FD/FB)
	BYTE  m_btEventMapEnterCount[8];
	int   m_iEventMapPoint;	// dump PlayerData+71740: event map integration points (CEventMapPoint)
	std::map<int, int> m_mapMonsterKillCount;	// MonsterKillCount: monster index -> kills
	std::map<WORD, MUQUEST_USER> m_mapMuQuest;	// MuQuest progress by quest index (S22 USER_DATA +73128)
	bool m_bMuQuestLoaded;	// +73124
	ULONGLONG m_i64MuQuestCheckTick;	// PlayerData+0x11DB8: last repeat cycle check of CMuQuest::CheckRepeatCycle (every 60 s)
	WORD m_wMuQuestMove;	// quest of the last quest move, +73152
	std::map<WORD, GUIDEQUEST_USER> m_mapGuideQuest;	// GuideQuest progress by quest index (+73160)
	bool m_bGuideQuestLoaded;	// +73154
	WORD m_wGuideQuestCurrent;	// current guide quest, the highest index reached (+73176)
	bool m_bGuideQuestMove;	// a GuideQuest move is in progress, C1 F6:56 at the arrival (+73178, dump 1402E4E68)
	bool m_bDeathExpLoaded;	// experience recovery potion entries loaded (+85360)
	int m_iDeathExpCount;	// +85364
	DEATHEXP_ENTRY m_DeathExp[MAX_DEATHEXP_ENTRY];	// experience lost on the last deaths, sorted by time (+85368)
	HUNTING_RECORD_DATA m_HuntingRecordData[MAX_HUNTING_RECORD_DATA];	// today's hunting records (+1152)
	HUNTING_RECORD_DATA m_HuntingRecordAccrueData[MAX_HUNTING_RECORD_DATA];	// history loaded from the DataServer (+21952)
	HUNTING_RECORD_DATA m_HuntingRecordCacheData;	// current helper session (+42752)
	BYTE m_btHuntingRecordInfoUserOpen;	// 0 private, 1 public, 0xFF not loaded (+42856)
	bool m_bHuntingRecordWndOpen;	// +42857
	WORD m_wHuntingRecordReqMapIndex;	// +42858
	WORD m_wHuntingRecordWndOpenMapIndex;	// +42860
	bool m_bHuntingRecordMacroStart;	// +42862
	int m_iHuntingRecordSecond;	// seconds of today's record when the session started (+42864)
	ULONGLONG m_ui64HuntingRecordTickStart;	// +42872
	ULONGLONG m_ui64HuntingRecordTickProcess;	// +42880
	bool  m_bMonsterKillCountLoaded;
	bool  m_bMonsterKillCountChanged;
	time_t m_tMonsterKillCountSaveTime;
	bool  m_bPlayGuideCK;	// OptionData.PlayGuideCK
	int   Money; // B4
	WORD Strength; // B8
	WORD Dexterity;	// BA
	WORD Vitality;	// BC
	WORD Energy;	// BE
	BYTE  DbClass;	// 9E
	BYTE  ChangeUP; // 9F
	_GUILD_INFO_STRUCT * lpGuild;	// 2D4
	char GuildName[11]; // 2D8
	int GuildStatus;	// 2E4
	int iGuildUnionTimeStamp;	// 2E8
	int GuildNumber;	// 2D0
	DWORD LastMoveTime;
	int m_iResets;
	int m_iCustomBuffRange;	// Plugins\CustomBuffSystem.xml range of the user, -1 none (dump PlayerData +0x146B8)
	int m_iCustomMapStayTime;	// Plugins\CustomMapRequirements.xml seconds since the last charge (dump PlayerData +0x14E5C)
	int m_iCustomBuffDmgIncPvP;	// +0x146BC: percent of the damage against users
	int m_iCustomBuffDmgIncPvE;	// +0x146C0: percent of the damage against monsters
	int m_iCustomBuffDefInc;	// +0x146C4: percent of the defense
	int m_iCustomBuffHPInc;	// +0x146C8: percent of the maximum life
	int m_iDailyResets;	// ResetSystem.xml MaxDailyResets, resets of today kept by the DataServer (C3:90..92, PlayerData +0xD0)
	__int64 m_i64PkClearEpoch;	// /pkclear allowed from this time (DataServer C3:30, PlayerData +0x11E80)
	BYTE m_btValueLimitKind;	// DataServer C3:42 (PlayerData +0x11E88)
	int m_iValueLimit;	// gens contribution of today, GensSystem.xml ContributionDailyLimit (DataServer C3:42 / C3:43, PlayerData +0x11E8C)
	BYTE VipType;
	char VipEffect;
	BYTE SantaCount;
	DWORD m_GoblinTime;
	bool m_bSecurityCheck;
	int m_iSecurityCode;
	bool m_bItemLockCheck;	// S22 PD+256: item lock open (no AccountCharacter.ILC or /itemunlock done), blocks buy / sell / trade / bag clear
	int m_iItemLockCode;	// S22 PD+260: AccountCharacter.ILC, set with /itemlock (both carried by the server moves)
	WORD m_wChannelMoveArea;	// PD+75288..75292: channel change target (JoinServer EC:01 / 0x7B)
	BYTE m_btChannelMoveX;
	BYTE m_btChannelMoveY;
	int m_iChannelMoveData;
	ULONGLONG m_dwChannelChangeTick;
	BYTE RegisterdLMS;
	BYTE RegisteredLMSRoom;
	JEWELOFHARMONY_ITEM_EFFECT m_JewelOfHarmonyEffect;	// 1914
	ITEMOPTION_FOR380ITEM_EFFECT m_ItemOptionExFor380;	// 193A
	BOOL	m_bKanturuEntranceByNPC;
	bool m_iGensInfoLoad;
	bool m_iQuestInfoLoad;
	int m_WCoinP;
	int m_WCoinC;
	int m_GoblinPoint;
	int m_iPeriodItemEffectIndex;	// 195C
	SOCKET_OPTION_LIST m_SeedOptionList[MAX_SEED_OPTION_LIST]; // Size=210 Offset=9392
	SOCKET_OPTION_LIST m_BonusOptionList[7]; // Size=42 Offset=9602
	SOCKET_OPTION_LIST m_SetOptionList[2]; // Size=12 Offset=9644
	unsigned short m_btRefillHPSocketOption; // Size=2 Offset=9656
	unsigned short m_btRefillMPSocketOption; // Size=2 Offset=9658
	unsigned short m_wSocketOptionMonsterDieGetHp; // Size=2 Offset=9660
	unsigned short m_wSocketOptionMonsterDieGetMana; // Size=2 Offset=9662
	unsigned char m_btAGReduceRate; // Size=1 Offset=9664
	bool m_MuBotEnable;
	MUHELPER_SETTINGS m_MuHelper;	// S22 USER_DATA +72392 (COfflineLevelling::SetHelperSettings)
	DWORD m_MuBotTotalTime;
	DWORD m_MuBotTick;
	int m_iMuHelperPlusState;	// MUHELPERPLUS_STATE, S22 USER_DATA +1080
	int m_iMuHelperPlusArea;	// hunting ground ID, +1084
	BYTE m_btMuHelperPlusDeaths;	// +1148
	BYTE m_btMuHelperPlusMaxDeaths;	// +1149
	bool m_bMuHelperPlusWaitParty;	// +1151
	int m_iMuHelperPlusPartyCount;	// party size wanted by the recruit, +1144
	bool m_bMuHelperPlusRecruit;	// +1150
	// MuHelper party matching settings (S22 USER_DATA +53600..53654, ExDataServer A4:16 / A4:17)
	bool m_bMuHelperPartySaved;
	bool m_bMonsterSoulLoaded;
	int m_iMonsterSoulPurchases;	// converters that can still be bought this week
	MONSTER_SOUL_CONVERTER m_MonsterSoulConverter[MAX_MONSTER_SOUL_CONVERTER];
	char m_szMuHelperPartyTitle[41];
	char m_szMuHelperPartyPassword[5];
	WORD m_wMuHelperPartyMinLevel;
	WORD m_wMuHelperPartyMaxLevel;
	BYTE m_btMuHelperPartyUsePassword;
	BYTE m_btMuHelperPartyAcceptType;
	BYTE m_btMuHelperPartyEnergyElfRequire;
	BYTE m_InventoryExpansion;
	BYTE m_WarehouseExpansion;
	DWORD LastAuthTime;
	BYTE LastXorKey1[4];
	BYTE LastXorKey2[4];
	bool ISBOT;
	WORD wBotIndex;
	BYTE SkillHellFire2State; // Nova charge state: zero inactive, one charging.
	BYTE SkillHellFire2Count; // Low byte of elapsed500ms steps, then clamped to12; not a time value.
	ULONGLONG SkillHellFire2Time; // S22 PlayerData+A7A0: monotonic milliseconds; meaningful while SkillHellFire2State is active.
	BYTE SkillStrengthenHellFire2State; // Strengthened Nova charge state: zero inactive, one charging.
	BYTE SkillStrengthenHellFire2Count; // Same BYTE step/clamp contract; independent of the base charge.
	ULONGLONG SkillStrengthenHellFire2Time; // S22 PlayerData+A7B0: monotonic milliseconds; strengthened charge clock.
	unsigned char m_ReqWarehouseOpen;	// FAC
	short SetOpAddSkillAttack;	// FB4
	short SetOpAddExDamage;	// FB6
	short SetOpAddExDamageSuccessRate;	// FB8
	short SetOpAddCriticalDamage;	// FBA
	short SetOpAddCriticalDamageSuccessRate;	// FBC
	short SetOpIncAGValue;	// FBE
	short SetOpAddDamage;	// FC0
	short SetOpAddMinAttackDamage;	// FC2
	short SetOpAddMaxAttackDamage;	// FC4
	short SetOpAddAttackDamage;	// FC6
	short SetOpAddDefence;	// FC8
	short SetOpAddDefenceRate;	// FCA
	short SetOpAddMagicPower;	// FCC
	BYTE SetOpIgnoreDefense;	// FCE
	BYTE SetOpDoubleDamage;	// FCF
	BYTE SetOpTwoHandSwordImproveDamage;	// FD0
	BYTE SetOpImproveSuccessAttackRate;	// FD1
	BYTE SetOpReflectionDamage;	// FD2
	WORD SetOpImproveSheldDefence;	// S22 PlayerData+42998 (WORD): shield defense percent of set / socket options, capped by MaxShieldProtectionIncreaseRate (1800)
	BYTE SetOpDecreaseAG;	// FD4
	BYTE SetOpImproveItemDropRate;	// FD5
	bool IsFullSetItem;	// FD6
	short m_sEquipFlagPos; // S22 PlayerData+85272: inventory pos of the equipped flag item (CharSet[22]), -1 = none; toggled by BF/20 (GameProtocol::CGInventoryEquipmentFlag)
	ULONGLONG m_i64PotionDelayTick[MAX_POTION_DELAY_TYPE];	// dump PlayerData+43048.. (AntiHack.ini *PotionDelayTime)
	BYTE m_btWalkCheckX;	// dump PlayerData+73232: position of the last walk speed check
	BYTE m_btWalkCheckY;
	WORD m_wWalkCheckMap;
	BYTE m_btWalkCheckCount;	// the check runs every 3rd second
	ULONGLONG m_i64WalkCheckIgnoreTick;	// dump PlayerData+75280: character entered, no check for 60 seconds
	ATTACK_SPEED_STATE m_AttackSpeedState;	// dump PlayerData+72896 (CAttackSpeedData)
	int m_iBeAttackMagicCount;	// dump PlayerData+73240
	int m_iBeAttackDurationKeyCount;	// dump PlayerData+73244, only reset by the dump
	ULONGLONG m_i64BeAttackCheckTick;	// dump PlayerData+73248
	bool m_bGiantMountQuest;	// dump PlayerData+85268, ClassQuest reward 208 (5th Class - Giant Mount) received
	BYTE m_btGiantMountGrade;	// dump PlayerData+85269, giant type 1..3 of the reward 208, DataServer Character GiantMountType
	bool m_bGiantMountRide;	// dump PlayerData+85270, C2S 4E:11 btRide, DataServer Character GiantMountWear
	bool m_bComboSkillHit;	// dump PlayerData+73256, Plugins\ComboSkill.xml combo waiting for its hit
	BYTE m_btRushPositionX;	// dump PlayerData+73260 / +73261 (C1:D4 copy at +73257): position sent out of a rush skill, applied by
	BYTE m_btRushPositionY;	// the attack of a rush skill (RecvPositionSetProc 1405F37EC, CGMagicAttack 1405F48AF)
	bool m_bRushPositionPending;	// dump PlayerData+73262
	EXTENDED_OPTION_EFFECT m_ExtOptionEffect[MAX_EXTENDED_OPTION_EFFECT];	// dump PlayerData+73360, Plugins\ExtendedOptionSystem.xml sums of the equipped items
	int m_iExtOptComboDamageDecrease;	// +73268, option 40
	float m_fExtOptComboDamage;	// +73284, option 24
	int m_iExtOptStunRate;	// +73292, option 3 (OptionProbability, n/100)
	int m_iExtOptSkillDamage;	// +73296, option 35
	int m_iExtOptParalyzeTime;	// +44536, option 36 (paralysis seconds, CObjAttack::PentagramAttack)
	ULONGLONG m_dwParalyzeTime;	// +44456: last paralysis given by this attacker (RadianceParalyzeCooldown)
	ULONGLONG m_dwBastionTime;	// +44432: last Bastion of this target (RadianceBastionCooldown)
	ULONGLONG m_dwHemorrhageTime;	// +44448: RadianceBleedingCooldown
	ULONGLONG m_dwBondageTime;	// +44464: RadianceBindingCooldown
	ULONGLONG m_dwPunishTime;	// +44472: RadiancePunishCooldown
	ULONGLONG m_dwBlindnessTime;	// +44480: RadianceBlindCooldown
	int m_iExtOptElementalDefense;	// +44548, option 43
	ITEM_BANK_INFO m_ItemBankInfo[MAX_ITEM_BANK];	// dump PlayerData+85328, Plugins\ItemBank.xml banks of the character
	bool m_bItemBankLoad;	// dump PlayerData+85336, loaded from the ExDataServer
	DAILY_REWARD_INFO m_DailyReward;	// dump PlayerData+85528, Plugins\DailyReward.xml state of the account
	HUNTPOINT_USER m_HuntPoint;	// dump PlayerData+74976..75255, Plugins\HuntPointSystem.xml
	double m_dAddDamagePercent;	// dump PlayerData+73272: attack damage % (buff effect 51, HuntPoint Damage, extended option 6)
	int m_iElementalDamagePercent;	// dump PlayerData+73264: elemental damage % (extended option 42 14009F54D, buff effect 42, HuntPoint Elemental Damage 1402CE681; reset by CalcCharacter 14057C736, read by GetElementalDamage 140578C79)
	int m_iDecreaseDamagePercent;	// dump PlayerData+73280: received damage decrease % (buff effect 52, HuntPoint Damage Reduction)
	short m_wSetOpAddElementalDefense;	// dump PlayerData+43006: elemental defense (set option 293, HuntPoint Elemental Defense)
	int m_iCustomRank;	// dump obj+4920, Plugins\CustomRank.xml rank index, -1 none
	bool m_bCustomRankHidden;	// dump obj+4924, icon not shown to others
	bool m_bCustomRankOff;	// dump obj+4925, the player sees no icons
	BYTE m_btStarterInventoryPending;	// Plugins\StarterInventory.xml: event / Muun inventory items waiting for their load
	BYTE m_btMapMoveNpcState;	// dump PlayerData+75768, MapMoveNPC talk (1 = waiting for the second talk)
	ULONGLONG m_i64MapMoveNpcTick;	// +75776
	int m_iMapMoveNpcNumber;	// +75784
	int PacketsPerSecond;
	NSerialCheck m_SerialCheck;	// dump PlayerData+0x11D68: C3/C4 serial byte (reset in gObjAdd, checked in ProtocolCore)
	DWORD PacketTime;
	DWORD LivePacketTime;
	BYTE bt_BotType;
	BYTE LiveCheckDetectCount;
	char  Password[20];	// 7E
	bool  PlusStatQuestClear; // 8C
	bool  ComboSkillquestClear;	// 8D
	ComboSkillData comboSkill; // 90
	int m_GensRanking;
	int m_GensClass;
	int m_ContributePoint;
	int m_NextContributePoint;
	int m_GensInfluence;
	int m_UserBattleZoneEnable;
	char KillUserName[11 * MAX_ACCOUNT_LEN];
	int m_KillUserCnt[10];
	int m_KillUserTotCnt;
	ULONGLONG m_GensAbusingTick;
	bool GensReward;
	char SwearWarning;
	BYTE m_Quest[100];	// EE0
	bool m_SendQuestInfo;	// F12
	QUEST_MONSTER_KILL_INFO m_QuestKillInfo;
	HARMONY_RENEWAL_PENDING m_HarmonyRenewalPending;
	WORD m_wHarmonyRenewalEffect[MAX_HARMONY_RENEWAL_EFFECT];	// dump PlayerData+320
	DWORD AgilityCheckDelay;
	BYTE AgilityCheckCount;
	CRITICAL_SECTION AgiCheckCriti;
	BYTE RFSkillCount;
	WORD DarkSideCount;
	WORD DarkSideTarget[MAX_DARKSIDE_TARGET];	// S22: 10 (dump 140599FC0)
	CRITICAL_SECTION m_OverlapItemCriti;	// dump USER_DATA +0x11DE8: the inventory split / bundle of overlap items
	BYTE m_btSculptPos;
	BYTE m_btCharmPos;
	BYTE m_btArtifactPos;
	ARTIFACT_PAGE m_ArtifactPage;	// S22 USER_DATA +83864, board of artifact map 0 (ArtifactSystem.h)
	bool m_bArtifactLoaded;
	bool m_bWingCoreLoaded;		// DGAnsWingCoreInfo received: the wing cores may be saved (port guard, the dump saves without it)
	bool m_bQuestSystemLoaded;	// CQuestSystem::DGAnsLoad received: the quest state may be saved (port guard)
	BOMBGAME_INFO m_BombGameInfo;	// S22 USER_DATA +53712 (BombGameMng.h)
	JEWELBINGO_INFO m_JewelBingoInfo;	// S22 USER_DATA +53720 (JewelBingoMng.h)
	BASEBALL_INFO m_BaseBallInfo;	// S22 USER_DATA +53728 (BaseBallMng.h)
	BYTE m_btExpUpCharmPos;
	WORD MoveGate;
	BOOL PentagramInfoLoad;
	bool BlessSkillCast;
	DWORD m_dwMSBFlagAttackDisable;
	int m_iMiningLevel;
	int m_iMiningObjectId;
	int m_iMiningJewelId;
	_MASTERLEVEL_PASSIVE_SKILL_OPTION m_MPSkillOpt;
	bool m_bUsePolymorphSkin;
	ULONGLONG LastSkillUseTick;
	DWORD LastSkillUseCount;
	PENTAGRAM_OPTION m_PentagramOptions;
	int PentagramMixMoney;
	int PentagramMixSuccessRate;
	int m_PentagramMixLock;
	bool m_bPentagramMixCompleted;	// S22 PD+44561: a mix of the Adniel window (interface 21) was done, commit at game close
	bool m_bAutoMove;	// dump PD+72016, 61:58 client auto move state
	DWORD64 m_dwNixBossZoneEnterTime;	// dump PD+75296, Nix boss zone entry (MaxBossZoneEnterTime)
	LabyrinthInfo m_LabyrinthInfo;	// dump PD+72368
	bool m_bCustomQuestLoaded;	// dump PD+75328: Plugins\CMDQuestSystem.xml progress received from the DataServer (C3:80)
	int m_iCustomQuestIndex;	// dump PD+75332: IGC_CustomQuestData.Questid
	int m_iCustomQuestState;	// dump PD+75336: CUSTOM_QUEST_STATE
	int m_iCustomQuestCount;	// dump PD+75340: monsters killed
	int m_iCustomQuestSavePoints;	// dump PD+75344: level up points given by the quests (SavePoints)
	int m_iAntiAFKState;	// dump PD+75348: AntiAFK.xml ANTIAFK_STATE
	DWORD64 m_dwAntiAFKTime;	// dump PD+75352: password asked at / kick at
	DWORD64 m_dwAntiAFKNoticeTime;	// dump PD+75360: next password notice
	std::string m_strAntiAFKPassword;	// dump PD+75368
	int m_iQuestSystemIndex;	// dump PD+74956: Plugins\CustomQuest.xml quest (EG_QuestSystem.QuestIndex)
	int m_iQuestSystemState;	// dump PD+74960: QUEST_SYSTEM_STATE
	int m_iQuestSystemKills;	// dump PD+74964: QuestVar
	int m_iQuestSystemStats;	// dump PD+74968: QuestStat
	SEASONPASS_USER m_SeasonPass;	// dump PD+84256 / 84264 / 84268
	std::vector<STATS_SYSTEM_USER_DATA> m_vtStatsSystem[MAX_STATS_SYSTEM_SECTION];	// dump PD+83664 (0x146D0): Plugins\StatsSystem.xml counters by section (CStatsSystem)
	BYTE m_btPentagramSpecialMode;	// special mode rolled by the last errtel level upgrade (17..20)
	short m_wErrtelSetOption[10];	// dump PD+42972: ErrtelSetOptionList values of the errtel sets of the equipped pentagram
	PENTAGRAMJEWEL_INFO m_PentagramJewelInfo_Inven[250];
	PENTAGRAMJEWEL_INFO m_PentagramJewelInfo_Warehouse[250];
	bool m_bPentagramJewelInvenLoaded;	// dump PD+53562: the inventory list of the DataServer answer arrived (DBANS_GetPentagramJewel)
	bool m_bPentagramJewelWarehouseLoaded;	// dump PD+53563: the warehouse list arrived; CGMMng::OpenWarehouse needs both
	WINGCORE_INFO m_WingCoreInfo_Inven[MAX_WINGCORE_INFO];	// S22 cores of the 4th wings (CWingCoreSystem)
	WINGCORE_INFO m_WingCoreInfo_Warehouse[MAX_WINGCORE_INFO];
	int m_iWingCoreOption[MAX_WINGCORE_OPTION];	// options of the core of the worn wing (CWingCoreSystem::CalcWingCore)
	DWORD MathAuthenElapsed;
	DWORD AntiHackCheckTime;
	int m_AttackRatePvM;
	double m_AttackRatePvP;
	double m_DefenseRatePvP;
	bool bActiveSetParty;
	char PartyPassword[10];
	bool m_bUseGuildMatching;
	bool m_bUsePartyMatching;
	bool m_bPartyMatchingLeader;
	int m_nServerChannel;
	int m_nPartyMatchingIndex;
	int m_nPartyMatchingMemberCount;
	CMuRummyInfo *m_pCMuRummyInfo;
	bool m_bSendMemberPos;
	bool m_bSendNpcPos;
	int  m_Resistance_Stun;
	int  m_Resistance_Double;
	int  m_Resistance_Perfect;
	int  m_Resistance_SD;
	int  m_Resistance_Excellent;
	int  m_Resistance_Critical;
	bool m_bIsMining;
	bool m_EnableUseChangeSkin;	// PD+53765 (0xD205): show a transformation ring skin (B7/12, option data from the DS)
	int m_iViewSkin;	// PD+53768 (0xD208): skin shown when not transformed (dump 14069DCB0 / 1400C5530), -1 none
	CHAT_BLOCK_ENTRY m_ChatBlock[MAX_CHAT_BLOCK];
	bool m_bPlayTimeLoaded;	// PlayTime.xml event, per account (DataServer 79)
	BYTE m_btPlayTimeComplete;
	BYTE m_btPlayTimeReceived;
	int m_iPlayTime;
	DWORD m_dwPlayTimeTick;
	DWORD m_dwPlayTimeSaveTick;
	bool m_bAnniversaryQuestLoaded;
	bool m_bAnniversaryRewardLoaded;
	ANNIVERSARY_USER_QUEST m_AnniversaryQuest[30];
	ANNIVERSARY_USER_REWARD m_AnniversaryReward[31];	// S22 chat block list (DataServer IGC_BlockChat), [POST] of these names is not shown
	DWORD m_dwMapMoveKeyValue;
	EXC_WING_OPTION m_WingExcOption;
	STAT_USER_OPTION m_StatSpecOption[MAX_USER_STAT_OPTIONS];
	bool m_IsOffLevelling;
	USER_RESTORE_ITEM m_RestoreItem[MAX_RESTORE_ITEM];	// S22 restore of sold items
	bool m_bRestoreItemLoaded;
	bool m_bRestoreItemOpen;
	bool m_bRestoreItemRequest;	// 6F:02 being processed (dump obj+0x1050, 14061A810): a second request is refused
	bool m_bPStoreOpen;	// S22 personal store (CPersonalStore)
	bool m_bPStoreLoaded;
	bool m_bPStoreTransaction;
	char m_szPStoreTitle[MAX_PSTORE_TITLE];
	int m_iPStoreViewport[MAX_PSTORE_VIEWPORT];
	WORD m_wPStoreViewportCount;
	bool m_bPStoreViewportReset;	// PlayerData+0x127E6: set by the warps (dump 14054CE1F / 14054D0AE), the next viewport send starts over
	int m_JoinUnityBattle;
	int m_nServerCodeOfHomeWorld;
	char m_RealNameOfUBF[11];
	CNameConvert m_NameConvertOfUBF;
	bool m_bGremoryCaseDBInfo;
	bool m_bGremoryCaseWaitItem;	// dump PD+0xD2F1: the item asked from the Gremory Case did not come from the DataServer yet
	ULONGLONG m_ui64GremoryCasePeriodTick;	// dump PD+0xD2F8: last CGremoryCase::CheckGCPeriodProc (every 60 s)
	GREMORYCASE_ITEM_DATA m_GremoryCase[MAX_GREMORYCASE_ITEMS];
	int m_iGremoryCaseCount[MAX_GREMORYCASE_STORAGE_TYPES];
	CSkillDelay SkillDelay;
	DWORD m_dwGensHitTeleportDelay; // Private custom for joinmu
	int m_iMonsterStatGain;	// dump PlayerData+75260: stat points got from MonsterGP_Info.xml StatGain (Common.ini MaxMonStatGain)
	ULONGLONG m_ui64GensCombatTime;	// dump obj+5024: start of the gens fight (Common.ini [Custom] GensPvPProtection), 0 = none
	DWORD dwOpenWareCnt;
	DWORD dwCloseWareCnt;
	bool bHasSameSerialItem;
	DWORD dwHitHackCounter1;
	DWORD dwLastHitHackValue1[7];
	DWORD dwHitHackCounter2;
	DWORD dwLastHitHackValue2[7];
	DWORD64 dwLastHitHackTick;
	int Ruud;
	DWORD64 dwLastFPSCheckTick;	// S22 PD+71728: last FA:F0 FPS report (dump 14061AE60), breach #3 after 180 s (dump gObjSecondProc 140687460)
	bool m_bClientPause;	// S22 PD+85337: client minimized (FA:40, dump 1406239D0), only some packets are sent (dump CIOCP::DataSend 1402E1870)
	AUTOSTAT_DATA m_AutoStat;	// S22 PD+53656
	bool m_bAutoReset;	// S22 PD+84201: /reset auto (ResetSystem.xml AutoReset) or /autoreset
	time_t m_tAutoResetStart;	// S22 PD+84208: activation time, MaxTime of the auto reset (dump 14047B290)
	bool m_bBuffOverride;	// S22 PD+72376: a BuffOverride.xml buff was given, damage by resets (dump 14030C1C0, 14056D20A)
	bool m_bAutoStatCmd;	// S22 PD+84216: Commands.ini AutoStatCMD /autostat active (dump ManagementProc 566, 1406A7250)
	int m_iAutoStatCmdPercent[MAX_AUTOSTAT_STAT];	// S22 PD+84220: % of the free points for str / agi / vit / ene / cmd
	int m_iAutoStatCmdMinPoints;	// S22 PD+84240: free points needed to distribute
};

enum NPC_TYPES
{
	NPC_NONE = 0,
	NPC_SHOP = 1,
	NPC_WAREHOUSE = 2,
	NPC_CHAOSMIX = 3,
	NPC_GOLDARCHER = 4,
	NPC_PENTAGRAMMIX = 5,
};

enum GM_SYSTEM_FLAGS
{
	GM_EVENT_MODIFY = 0x01,
	GM_COMMAND_FIRECRACKER = 0x02,
	GM_COMMAND_DC_MOVE = 0x04,
	GM_COMMAND_GUILD = 0x08,
	GM_COMMAND_BATTLESOCCER = 0x10,
	GM_COMMAND_ITEM_CREATE = 0x20,
	GM_COMMAND_PK_MODIFY = 0x40,
	GM_COMMAND_INVISIBLE = 0x80,
	GM_COMMAND_SKIN = 0x100,
	GM_COMMAND_BAN = 0x200,
	GM_USE_GMSHOP = 0x400,
	GM_MONSTERS_INVISIBLE = 0x800
};

// S22 Common.ini [MonsterMove] PathSystem: speed model of the client walk (dump 14042AE30 / 140654C90, 20 bytes)
struct PATH_WALK_SPEED
{
	BYTE btMode;	// +0: 0 = fSpeed, 1 = 12 then 15 after 40 run ticks, 2 = 15 / 16 / fSpeedMax (1406C2550)
	BYTE btRun;	// +1: the run ticks count (players with boots +5, MG / DL / RF / GL or a mount buff)
	float fSpeed;	// +4
	float fSpeedMax;	// +8
	float fAdd;	// +C
	float fMul;	// +10
};

// S22 client walk simulation of an object (dump obj+0x1A8, 0x98 bytes, CPathClientWalk 1406C1F00..1406C27D4):
// the arrival time of every path step as the client draws it, and the state seen by the first viewer (obj+0x230)
struct PATH_CLIENT_WALK
{
	BYTE bValid;	// +0
	BYTE btCount;	// +1
	BYTE btX[15];	// +2
	BYTE btY[15];	// +11
	WORD wStepTick[15];	// +20: 40 ms client tick at which each step starts
	float fPos[4];	// +40: x, y, dir x, dir y at the walk start
	PATH_WALK_SPEED Speed;	// +50
	BYTE btRunTick;	// +64
	ULONGLONG i64BaseTime;	// +68
	WORD wTicks;	// +70
	float fEndPos[4];	// +74
	ULONGLONG i64SightTime;	// +88 (obj+0x230): set when the first real player sees the monster (14042B350)
	BYTE btSightX;	// +90
	BYTE btSightY;	// +91
	BYTE btSightTX;	// +92
	BYTE btSightTY;	// +93
	BYTE btSightDir;	// +94
	BYTE btSightStep;	// +95
};

class OBJECTSTRUCT
{
public:

	int m_Index;	// 0
	int Connected;	// 4
	char LoginMsgSnd;	// 8
	char LoginMsgCount;	// 9
	char CloseCount;	// A
	char CloseType;	// B
	bool bEnableDelCharacter;	// C
	bool m_bInLoginQueue;	// S22 (dump obj+0x0A): waiting in the login queue (LoginQueue.h)
	_PER_SOCKET_CONTEXT* PerSocketContext;	// 10
	unsigned int m_socket;	// 14
	int UserNumber;	// 28
	int DBNumber;	// 2C
	WORD EnableCharacterCreate;
	DWORD AutoSaveTime;	// 34
	ULONGLONG ConnectCheckTime; // S22 OBJECT+38: monotonic milliseconds, read by sub_14042B660.
	// S22 platform handshake (dump CIOCP::IocpServerWorker 1402E0490 / 14027FCC0)
	int m_iHandshakePlatform; // dump +5160 (0 = PC, 1 = MOBILE, -1 = not verified)
	int m_iLangID;	// dump obj+0x28: client language of the login packet (CSPJoinIdPassRequest 1405D0763)
	DWORD m_dwJoinKey;	// dump obj+0x1124: per connection value sent in the 90:02 join result (gObjAdd 140663684)
	BYTE m_HandshakeSessionData[16]; // dump +5164: 16 random bytes per connection generated in GCPlatformHandshakeResult (replaces the VM 1400A9080); key of the F3:03 +0x6B signature
	bool m_bPlatformVerified; // dump +5180
	DWORD m_dwAttackKey; // dump +0x1120: key of CGAttack, first one sent in JGGetCharacterInfo (gObjCheckAttackKey)
	BYTE m_HandshakeNonce[32]; // dump +5181
	DWORD CheckTick;	// 3C
	unsigned char CheckSpeedHack;	// 40
	DWORD CheckTick2;	// 44
	unsigned char CheckTickCount;	// 48
	int iPingTime;	// 50
	unsigned char m_TimeCount;	// 54
	DWORD m_dwPKTimer;	// 58
	short CheckSumTableNum;	// 5C
	DWORD CheckSumTime;	// 60
	WORD Type;	// 64
	unsigned char Live;	// 66
	char  AccountID[11];	// 68
	char  Name[11];	// 73
	WORD  Class; // 9C
	short Level; // A0
	double Life; // C0
	double MaxLife; // C4
	double m_iScriptMaxLife;	// S22 ScriptHP baseline (native OBJECT +0x88); Crywolf scales this double.
	double FillLife;	// CC
	double FillLifeMax;	// D0
	double Mana;	// D4
	double MaxMana;	// D8
	WORD  Leadership;	// DC
	WORD  AddLeadership;	// DE
	WORD  ChatLimitTime;	// E0
	BYTE  ChatLimitTimeSec;	// E2
	BYTE  FillLifeCount;	// E3
	int AddStrength;	// E4
	int AddDexterity;	// E6
	int AddVitality;	// E8
	int AddEnergy;	// EA
	int   BP;	// EC
	int   MaxBP;	// F0
	int	  AddBP;	// F4
	float VitalityToLife;	// F8
	float EnergyToMana;	// FC
	int  m_PK_Count;	// 100
	char  m_PK_Level;	// 101
	int   m_PK_Time;	// 104
	int	  m_PK_TotalCount;
	short X; // 108
	short Y; // 10A
	BYTE  Dir; // 10C
	WORD MapNumber; // S22 OBJECT+DE: current map ID, unsigned16; packet widths are owned separately.
	short SaveX;
	short SaveY;
	char  SaveMapNumber;
	short DieX;
	short DieY;
	char  DieMapNumber;
	int AddLife;	// 110
	int AddMana;	// 114
	int   iShield;	// 118
	int   iMaxShield;	// 11C
	int   iAddShield;	// 120
	int   iFillShieldMax;	// 124
	int   iFillShield;	// 128
	int   iFillShieldCount;	// 12C
	ULONGLONG dwShieldAutoRefillTimer; // S22 OBJECT+100: monotonic milliseconds since the last SD recovery reset.
	BYTE  DamageMinus;	// 134
	int   m_iDamageDecrease;	// S22 obj+268: flat damage decrease after DamageMinus (mastery bonus, legendary shields, set option 292)
	BYTE  DamageReflect;	// 135
	short MonsterDieGetMoney;	// 136
	BYTE  MonsterDieGetLife;	// 138
	BYTE  MonsterDieGetMana;	// 139
	BYTE  AutoHPRecovery;
	BYTE  StartX;	// 13A
	BYTE  StartY;	// 13B
	short m_OldX;	// 13C
	short m_OldY;	// 13E
	short TX;	// 140
	short TY;	// 142
	short MTX;	// 144
	short MTY;	// 146
	int   PathCount;	// 148
	int   PathCur;	// 14C
	char  PathStartEnd;	// 150
	short PathOri[15];	// 152
	short PathX[15];	// 170
	short PathY[15];	// 18E
	char  PathDir[15];	// 1AC
	ULONGLONG PathTime; // S22 OBJECT+1A0: monotonic path-step clock in milliseconds.
	PATH_CLIENT_WALK m_PathWalk;	// S22 obj+0x1A8 (PathSystem.cpp)
	DWORD Authority;	// 1C4
	DWORD AuthorityCode;	// 1C8
	DWORD Penalty;	// 1CC
	DWORD GameMaster;
	DWORD PenaltyMask;
	time_t ChatBlockTime;
	BYTE  m_cAccountItemBlock; // 1D0
	ACTION_STATE m_ActState;	// 1D4
	BYTE  m_ActionNumber;	// 1D8
	DWORD m_ActionTime;
	BYTE  m_ActionCount;
	DWORD m_ChatFloodTime;
	BYTE  m_ChatFloodCount;
	DWORD m_State;	// 1DC
	unsigned char m_Rest;	// 1E1
	BYTE		m_ViewState;
	BYTE		m_BuffEffectCount;
	EFFECTLIST	m_BuffEffectList[MAX_BUFFEFFECT];
	ULONGLONG m_LastMoveTime; // S22 OBJECT+8A0: last movement clock in monotonic milliseconds.
	DWORD m_LastAttackTime;	// 1EC
	BYTE m_FriendServerOnline;	// 1F0
	int m_DetectSpeedHackTime;	// 1F4
	unsigned long m_SumLastAttackTime;	// 1F8
	unsigned long m_DetectCount;	// 1FC
	int m_DetectedHackKickCount;	// 200
	int m_SpeedHackPenalty;	// 204
	unsigned char m_AttackSpeedHackDetectedCount;	// 208
	unsigned long m_PacketCheckTime;	// 20C
	unsigned char m_ShopTime;	// 210
	BYTE m_btShopTab;	// S22 obj +2265: the shop tab the client asked (CShopMng::CGReqShopItemList)
	unsigned long m_TotalAttackTime;	// 214
	int m_TotalAttackCount;	// 218
	ULONGLONG TeleportTime; // S22 OBJECT+8F0: monotonic teleport clock in milliseconds.
	char Teleport;	// 220
	char KillerType;	// 221
	char DieRegen;	// 222
	char RegenOk;	// 223
	WORD RegenMapNumber; // S22 OBJECT+8FC: destination map for regeneration, unsigned16.
	BYTE  RegenMapX;	// 225
	BYTE  RegenMapY;	// 226
	ULONGLONG RegenTime; // S22 OBJECT+900: monotonic regeneration clock; some owners deliberately store their delay here.
	ULONGLONG MaxRegenTime; // S22 OBJECT+908: regeneration duration in milliseconds; preserve native DWORD producer arithmetic.
	short m_PosNum;	// 230
	DWORD LifeRefillTimer;	// 234
	ULONGLONG CurActionTime; // S22 OBJECT+918: monotonic clock of the last monster action.
	ULONGLONG NextActionTime; // S22 OBJECT+920: next-action duration in milliseconds.
	ULONGLONG DelayActionTime; // S22 OBJECT+928: additional action delay in milliseconds.
	char DelayLevel;	// 244
	char m_iMonsterBattleDelay;	// 24B
	char m_cKalimaGateExist; // 24C
	int m_iKalimaGateIndex; // 250
	char m_cKalimaGateEnterCount;	// 254
	OBJECTSTRUCT * lpAttackObj;	// 258
	short m_SkillNumber;	// 25C
	ULONGLONG m_SkillTime; // S22 OBJECT+950: blocking18 absolute milliseconds; Illusion707 duration seconds, selected by owner.
	bool m_bAttackerKilled;	// 264
	char m_ManaFillCount;	// 265
	char m_LifeFillCount;	// 266
	int SelfDefense[MAX_SELF_DEFENSE];	// 268
	ULONGLONG SelfDefenseTime[MAX_SELF_DEFENSE]; // S22 OBJECT+998: seven monotonic expiry clocks, milliseconds.
	ULONGLONG MySelfDefenseTime; // S22 OBJECT+9D0: monotonic start of the last newly allocated defense.
	int PartyNumber; // 2C8
	int PartyTargetUser;	// 2CC
	char Married;
	char MarryName[11];
	char MarryRequested;
	int WinDuels;
	int LoseDuels;
	short MarryRequestIndex;
	DWORD MarryRequestTime;
	int m_RecallMon;	// 2EC
	int m_iSolidProtector;	// obj+3548: the Solid Protection caster protecting this member, -1 = none
	int m_iSolidProtectionLife;	// obj+3552: max life a member lends to its protector
	int m_iSolidProtectionShieldDefense;	// obj+3556: 1204 caster defense with a shield (enhancement 1210)
	int m_iSolidProtectionDefense;	// obj+3560: 1204 caster defense (the skill's value)
	float m_fStrongBeliefDefense;	// obj+3544: 810 Strong Belief Strengthener defense, added while buff 334 / 336 is on
	float m_fFixedFireMagicDamage;	// obj+3564: 828 / 829 Fixed Fire wizardry, added while buff 381 / 382 is on
	int m_iLugardFieldIndex;	// obj+5084: the caster's Lugard's Protection field (monster 982), -1 = none
	int m_iLugardFieldSkill;	// obj+5080: skill that summoned it (2108 / 928)
	ULONGLONG m_dwLugardFieldTime;	// obj+5072: summon tick
	int m_iSkillSummonDuration;	// obj+2384: seconds a skill object (magic circle) lasts
	ULONGLONG m_dwSkillSummonTime;	// obj+3912: creation tick of a skill object
	ULONGLONG m_dwSkillSummonActTime;	// obj+3576: last action tick of a skill object (Unleash Marvel explosion)
	int m_iSkillSummonOwner;	// S22 obj+4360: caster of a skill object (Angel Homunculus 890, Confusion Stone 962), -1 = none
	int m_iDoppelGangerRoom;	// S22 obj+4352: DoppelGanger room of the user / monster, -1 = none
	int m_iDoppelGangerParty;	// obj+4356: party slot in the room
	int m_Change;	// 2F0
	short TargetNumber;	// 2F4
	short TargetNpcNumber;	// 2F6
	short LastAttackerID;	// 2FA
	int m_AttackDamageMin;	// 2FC
	int m_AttackDamageMax;	// 300
	int m_MagicDamageMin;	// 304
	int m_MagicDamageMax;	// 308
	int m_CurseDamageMin;
	int m_CurseDamageMax;
	int m_AttackDamageLeft;	// 30C
	int m_AttackDamageRight;	// 310
	int m_AttackDamageMaxLeft;	// 314
	int m_AttackDamageMinLeft;	// 318
	int m_AttackDamageMaxRight;	// 31C
	int m_AttackDamageMinRight;	// 320
	int m_iCombatPower;	// dump obj+2664 (Lua Object.CombatPower), CObjCalCharacter::CalcCombatPower
	int m_iCombatPowerAttackDamage;	// dump obj+2668 (Lua Object.CombatPowerAttackDamage)
	int m_AttackRating;	// 324
	int m_AttackSpeed;	// 328
	int m_MagicSpeed;	// 32C
	int m_Defense;	// 330
	int m_MagicDefense;	// 334
	int m_SuccessfulBlocking;	// 338
	int m_CurseSpell;
	short m_MoveSpeed;	// 33C
	short m_MoveRange;	// 33E
	short m_AttackRange;	// 340
	short m_AttackType;	// 342
	short m_ViewRange;	// 344
	short m_Attribute;	// 346
	short m_ItemRate;	// 348
	short m_MoneyRate;	// 34A
	int m_CriticalDamage;	// 34C
	int m_ExcelentDamage;	// 350
	CMagicInf * m_lpMagicBack;	// 354
	CMagicInf * Magic;	// 358
	int m_iMagicSize;	// entries of Magic: MAGIC_SIZE for the user slots, MAX_MONSTER_MAGIC for the rest (gObjInit)
	char MagicCount;	// 35C
	unsigned char UseMagicNumber;	// 35D
	unsigned long UseMagicTime;	// 360
	char UseMagicCount;	// 364
	short OSAttackSerial;	// 366
	unsigned char SASCount;	// 368
	DWORD SkillAttackTime;	// 36C
	char CharSet[MAX_CHARSET_SIZE]; 	// S22 obj+2744
	char m_Resistance[MAX_RESISTENCE_TYPE];	// 382
	char m_AddResistance[MAX_RESISTENCE_TYPE];	// 389
	int FrustrumX[MAX_ARRAY_FRUSTRUM];	// 390
	int FrustrumY[MAX_ARRAY_FRUSTRUM]; // 3A4
	VIEWPORT_STRUCT * VpPlayer;	// 3B0
	VIEWPORT_PLAYER_STRUCT * VpPlayer2;	// 734
	int VPCount; // AB8
	int VPCount2;	// ABC
	HITDAMAGE_STRUCT * sHD;	// AC0
	short sHDCount;	// CA0
	tagInterfaceState m_IfState;	// CA4
	DWORD m_InterfaceTime;	// CA8
	CItem * pInventory; // CAC
	LPBYTE  pInventoryMap; // CB0
	char * pInventoryCount;	// CB4
	char pTransaction;	// CB8
	CItem * Inventory1;	//CBC
	LPBYTE  InventoryMap1;	// CC0
	char InventoryCount1;	// CC4
	CItem * Inventory2;	// CC8
	LPBYTE InventoryMap2;	// CCC
	char InventoryCount2;	// CD0
	CItem * Trade; // CD4
	LPBYTE TradeMap;	// unkCD8
	int TradeMoney;	// CDC
	bool TradeOk;	// CE0
	CItem * pWarehouse; // CE4
	char WarehouseID;
	DWORD WarehouseTick;
	LPBYTE pWarehouseMap; // CE8
	char WarehouseCount;	// CEC
	short WarehousePW; // CEE
	BYTE WarehouseLock;	// CF0
	BYTE WarehouseUnfailLock;	// CF1
	int WarehouseMoney;	// CF4
	CItem * pChaosBox;	// CFC
	LPBYTE pChaosBoxMap;	// D00
	int ChaosMoney;	// D04
	int ChaosSuccessRate;	// D08
	BOOL ChaosLock;	// D0C
	DWORD m_Option;	// D10
	int m_nEventScore;	// D14
	int m_nEventExp;	// D18
	int m_nEventMoney;	// D1C
	BYTE m_bDevilSquareIndex;	// D20
	bool m_bDevilSquareAuth;	// D21
	char m_cBloodCastleIndex;	// D22
	char m_cBloodCastleSubIndex;	// D23
	int m_iBloodCastleEXP;	// D24
	bool m_bBloodCastleComplete;	// D28
	char m_cChaosCastleIndex;	// D29
	char m_cChaosCastleSubIndex;	// D2A
	int m_iChaosCastleBlowTime;	// D2C
	bool m_bCCF_UI_Using;
	BYTE m_byCCF_CanEnter;
	int m_nCCF_CertiTick;
	int m_nCCF_UserIndex;
	int m_nCCF_BlowTime;
	BYTE m_byKillUserCount;
	BYTE m_byKillMobCount;
	bool m_bCCF_Quit_Msg;
	char m_cIllusionTempleIndex;
	int m_nZoneIndex;
	int m_nIGOwner;	// S22 obj +3116: player of the Imperial Guardian instance of the monster
	char m_cKillUserCount;	// D30
	char m_cKillMonsterCount;	// D31
	int m_iDuelUserReserved;	// D34
	int m_iDuelUserRequested;	// D38
	int m_iDuelUser;	// D3C
	int m_iDuelRoom;
	BYTE m_btDuelScore;	// D40
	int m_iDuelTickCount;	// D44
	bool IsInBattleGround;	// ECA
	bool HaveWeaponInHand;	// ECB
	short EventChipCount;	// ECC
	int LuckyCoinCount;
	int MutoNumber;	// ED0
	bool UseEventServer;	// ED4
	bool LoadWareHouseInfo;	// ED8
	int iStoneCount;	// EDC
	int m_MaxLifePower;	// F20
	int m_CheckLifeTime;	// F30
	unsigned char m_MoveOtherServer;	// F34
	char BackName[11];	// F35
	char m_BossGoldDerconMapNumber;	// F40
	char m_LastTeleportTime;	// F42
	BYTE m_ClientHackLogCount;	// F43
	bool m_bIsInMonsterHerd;	// F44
	bool m_bIsMonsterAttackFirst;	// F48
	class MonsterHerd * m_lpMonsterHerd;	// F4C
	int fSkillFrustrumX[MAX_ARRAY_FRUSTRUM];	// F84
	int fSkillFrustrumY[MAX_ARRAY_FRUSTRUM];	// F94
	TDurMagicKeyChecker * DurMagicKeyChecker;	// FD8
	bool bIsChaosMixCompleted;	// 110E
	bool SkillLongSpearChange;	// 110F
	int iObjectSecTimer;	// 1514
	bool m_bMapSvrMoveQuit;	// 1518
	bool m_bMapSvrMoveReq;	// 1519
	bool m_bMapSvrMoveReq_2;
	DWORD m_dwMapSvrQuitTick;	// 151C
	short m_sPrevMapSvrCode;	// 1520
	WORD m_wMapSvrMoveData;	// S22 obj+3282, carried by the JoinServer server moves (0x7A / 0x7B)
	short m_sDestMapNumber;	// 1522
	BYTE m_btDestX;	// 1524
	BYTE m_btDestY;	// 1525
	union
	{
		struct
		{
				BYTE	m_btCsNpcExistVal1;
				BYTE	m_btCsNpcExistVal2;
				BYTE	m_btCsNpcExistVal3;
				BYTE	m_btCsNpcExistVal4;
		};
		int		m_iCsNpcExistVal;
	};

	BYTE	m_btCsNpcType;

	BYTE	m_btCsGateOpen;

	int		m_iCsGateLeverLinkIndex;

	BYTE	m_btCsNpcDfLevel;
	BYTE	m_btCsNpcRgLevel;

	BYTE	m_btCsJoinSide;
	bool	m_bCsGuildInvolved;
	bool m_bIsCastleNPCUpgradeCompleted;	// 1526
	BYTE m_btWeaponState;	// 1527
	int m_iWeaponUser;	// 1528
	BYTE m_btKillCount;	// 152C
	int m_iAccumulatedDamage;	// 1544
	BYTE	m_btLifeStoneCount;
	BYTE	m_btCreationState;
	int		m_iCreatedActivationTime;
	int m_iAccumulatedCrownAccessTime;	// 1550
	TMonsterSkillElementInfo m_MonsterSkillElementInfo;	// 1554
	int m_iBasicAI;	// 15A4
	int m_iCurrentAI;	// 15A8
	int m_iCurrentAIState;	// 15AC
	ULONGLONG m_iLastAIRunTime;	// GetTickCount64 milliseconds; internal AI state, not persisted.
	int m_iGroupNumber;	// 15B4
	int m_iSubGroupNumber;	// 15B8
	int m_iGroupMemberGuid;	// 15BC
	int m_iRegenType;	// 15C0
	TMonsterAIAgro * m_Agro;	// 15C4
	ULONGLONG m_iLastAutomataRuntime;	// GetTickCount64 milliseconds; internal AI state, not persisted.
	int m_iLastAutomataDelay;	// 18EC
	int m_iCrywolfMVPScore;	// 18F0
	ULONGLONG m_dwLastCheckTick; // S22 OBJECT+D98: last timeout check, monotonic milliseconds (sub_140697730).
	ULONGLONG m_iAutoRecuperationTime; // S22 OBJECT+DA0: monotonic milliseconds for low-level inactivity recovery.
	int m_iSkillDistanceErrorCount;	// 190C
	DWORD m_dwSkillDistanceErrorTick;	// 1910
	SKILL_INFO	m_SkillInfo;
	int BufferIndex;
	int BuffId;
	int BuffPlayerIndex;
	DWORD AgiCheckTime;
	BYTE WarehouseSaveLock;
	DWORD CrcCheckTime;
	bool m_bOff;
	bool m_bOffLevel;
	DWORD64 m_dwOffTime;	// obj+3600: start of the off-level / off-trade, checked against OffLevelling MaxHours and OffTrade MaxTime
	USER_DATA * m_PlayerData;
	_BOT_BUFF_LIST m_BotBuffs[10];
	UINT64 MonsterMoneyDrop;
	BYTE m_btOpenWarehouse;
	WORD m_wMineCount;
	BYTE m_btMiningLevel;
	WORD m_LastAttackNumber;
	DWORD m_LastAttackTick;
	WORD m_SkillCheckWrongCastCount;
	short m_RegenSysGroupNum;
	_tagMOVE_MAPSERVER_AUTHINFO m_MapServerAuthInfo;
	bool m_bBlind;
	int m_iPentagramMainAttribute;
	int m_iPentagramAttributePattern;
	int m_iPentagramDefense;
	int m_iPentagramAttackMin;
	int m_iPentagramAttackMax;
	int m_iPentagramAttackRating;
	int m_iPentagramDefenseRating;
	int m_iPentagramDamageMax;
	int m_iPentagramDamageMin;
	int m_iPentagramDamageOrigin;
	// S22 (dump obj+3844..3888, CalcCharacter 1405891D0): the m_iPentagram* above are the PvM values (and the monster ones),
	// these the PvP ones of a player
	float m_fReflectionBarrierPercent;	// obj+0xDF0: Reflection Barrier reflected damage percent
	float m_fIllusionBladeValue;	// obj+0xDF4: Illusion Blade master value
	int m_iPentagramDefensePvP;	// obj+3848
	int m_iPentagramAttackMinPvP;	// obj+3860
	int m_iPentagramAttackMaxPvP;	// obj+3864
	int m_iPentagramAttackRatingPvP;	// obj+3872
	int m_iPentagramDefenseRatingPvP;	// obj+3880
	int m_iPentagramCriticalRate;	// obj+3884: n/10000
	int m_iPentagramExcellentRate;	// obj+3888: n/10000
	BYTE m_btNpcType;
	bool m_bGMSummon;
	ULONGLONG m_Disappear_Monster; // S22 OBJECT+F48: monotonic milliseconds, read by sub_14042B660.
	DWORD m_Disappear_NewYearMonster;
	int m_SummonCharDBNum;
	bool m_bIsHelpMon;
	int m_nITR_Index;
	ULONGLONG m_nITR_RelicsTick; // S22 OBJECT+F68: monotonic ms, zero or ten-second relic deadline.
	bool m_bITR_GettingRelics;
	bool m_bITR_RegisteringRelics;
	short m_wITR_NpcType;
	BYTE m_byITR_StoneState;
	int m_nITLIndex;
	bool m_bITL_ScheduleInfoSend;
	bool m_bITL_GuildRankInfoSend;
	bool m_bITL_TournamentInfoSend;
	ULONGLONG m_nITLRelicsTick; // S22 OBJECT+F80: monotonic ms, zero or ten-second relic deadline.
	bool m_bGettingRelics;
	bool m_bRegisteringRelics;
	WORD m_wITLNpcType;
	BYTE m_byStoneState;
	BYTE m_byEnterITLCount;
	bool m_bEnterCountLoad;
	BYTE m_byEnterITLUserCount;
	DWORD m_PostCMDLastUseTick;
	int m_nDSFIndex;
	int m_nDSNIndex;	// Tormented Square Battle user slot (dump obj+3996)
	int m_nDSNRoundForMonster;	// round of a Tormented Square Battle monster (dump obj+4000)
	int m_nDSNRoomIndexForMonster;	// room of a Tormented Square Battle monster (dump obj+4004)
	int m_nChaosGoblinTeleportCnt;	// teleports done by the Chaos Goblin (dump obj+4008)
	int m_nRecallMonIndex[3];
	int m_nBossIndexLordSilvester;
	// EvoMon (dump obj+4220..4327)
	bool m_bEvoMonDataLoad;
	EVOMON_MEMORIZE m_EvoMonMemorize[MAX_EVOMON_MEMORIZE];	// awakening level and kills per EvoMon (user)
	INT64 m_i64EvoMonDmgScore;
	int m_nEvoMonAuthIndex;	// monster: user with the authority / user: his EvoMon
	int m_nEvoMonAuthUserDBNum;
	char m_szEvoMonAuthUserName[MAX_ACCOUNT_LEN + 1];
	int m_nEvoMonSpecialMonsterIndex;	// golden EvoMon: the normal one it came from
	bool m_bIsSpecialEvoMon;
	WORD m_wEvoMonLevel;	// monster: awakening level / user: level of the reward
	BYTE m_btEvoMonAppearMode;
	BYTE m_btMemorizeEvoMonMode;
	BYTE m_btEvoMonState;
	BYTE m_btEvoMonRewardState;
	ULONGLONG m_dwEvoMonDisappearTime; // S22 OBJECT+10E8: monster disappearance duration or user notification clock, milliseconds; sub_1403F1850.
	int m_nEvoMonSkillPercent;
	// Core Magriffy (dump obj+4364..4380)
	int m_nCoreMagriffiRealIllusion;
	int m_nCoreMagriffiFakeIllusion;
	int m_nCoreMagriffiBossMatching;
	int m_enCoreMagriffiStatus;
	bool m_bCoreMagriffiFirstBelowLife20Per;
	BYTE m_btEvoMonStigma;
	BYTE m_btRewardSelectIndex;
	int m_nPhaseLordSilvester;	
	DWORD64 m_dwDCTimer;
	WORD m_wMuunItem;
	WORD m_wMuunSubItem;
	WORD m_wMuunRideItem;
	BYTE m_btInvenPetPos;	// S22 obj+4065
	WORD m_wInvenPet;
	BYTE m_btDarkSpiritPos;	// S22 obj+4068: inventory Dark Raven / divine spirit (CGInventoryEquipment BF/20), 0 = none (gObjGetDarkRavenPos)
	BYTE m_btDarkHorsePos;	// S22 obj+4069: Dark Horse / Divine Horse, mirrors m_btInvenPetPos (gObjSetDarkHorsePos)
	BYTE m_btGuardianPetPos;	// S22 obj+4070: guardian mount (ItemList KindB 79)
	BYTE m_btMuunDisplayOption;	// S22 obj+4064 - set by C2S 4E/23 (dump 140558E80, value < 3)
	WORD m_wDisplayPetItem;	// S22 obj+4050 - pet item shown in viewport, -1 = none (C2S 4E:11, dump 140556EA0)
	ULONGLONG m_i64PetRideTick;	// S22 obj+4056 - PetSettings.ini PetRideDelay
	ULONGLONG m_i64ComboTick;	// S22 obj+4400 - AntiHack.ini CheckComboDelayTime
	CItem *pMuunInventory;
	CItem *pMuunInventory1;
	CItem *pMuunInventory2;
	CItem *pEventInventory;
	CItem *pEventInventory1;
	CItem *pEventInventory2;
	BYTE  *pEventInventoryMap;
	BYTE  *pEventInventoryMap1;
	BYTE  *pEventInventoryMap2;
	_tagMUUN_EFFECT_LIST m_MuunEffectList[MAX_MUUN_EFFECT_LIST];
	char m_btMuunConditionStatus[MAX_MUUN_EFFECT_LIST];	// S22 PlayerData+0x11AA8: last 4E:07 condition status sent per equipped Muun, -1 none (gObjCharZeroSet, equip)
	bool EventInventoryLoad;
	bool bMuunInventoryLoad;
	bool bMuunInfoLoad;	// S22 obj+4146: Muun condition info (DataServer F1/03) loaded
	CItem *pAbilityCardInventory;	// S22 obj+4944, ABILITY_CARD_INVENTORY_SIZE cards (AbilityCard.h)
	bool bAbilityCardInventoryLoad;	// S22 obj+4938
	DWORD dwCheckMuunItemTime;
	BOOL bSubEquip;
	int m_iMuunItmePeriodDataIndex;
	BYTE m_btExpType;
	int m_iExpLevel;	// S22 MonsterList monster fields (dump obj +4204 .. +4215, +4968 .. +4980)
	BYTE m_btCriticalDamageRes;
	BYTE m_btExcellentDamageRes;
	WORD m_wDebuffApplyRes;
	BYTE m_btDamageAbsorption;
	BYTE m_btEliteMonster;
	BYTE m_btPunishImmune;
	BYTE m_btIsTrap;
	int m_nRegenGroupNumber;	// S22 obj+0x1340: MonsterSpawn_Group number of the monster (RegenMonster 14054897D), -1 none (gObjCharZeroSet / gObjDel)
	int m_nRegenGroupSlot;	// S22 obj+0x1344: its slot in m_nMonsterAccountNum of the group (RegenMonster 140548976), -1 none
	BYTE m_btSpawnEliteMark;	// S22 obj+4936: MonsterSpawn_Group EliteMark (dump CMonsterRegenSystem::RegenMonster 140548680), shown in the monster viewport
	bool m_bInvasionEventMonster;	// S22 obj+4937: spawned by the Golden Invasion / Red Dragon / Attack event (set 1403E46FA, 1403B18CE, 1402AB377; cleared by gObjDel 140665AA2), tested with the event class check
	int m_iExtraDefense;
	int m_iExtraDamageMin;
	int m_iExtraDamageMax;
	int m_iDamageCorrection;
	// S22 ManualPlay server weekly play time (GameServer.ini ServerEventType 1, dump obj+5032..5064)
	bool m_bManualPlayTimeLoaded;	// obj+5032: EE:00 answered
	INT64 m_i64ManualPlayTime;	// obj+5040: seconds played this week
	ULONGLONG m_ui64ManualPlayTick;	// obj+5048: last second counted
	bool m_bManualPlayTimeWarned;	// obj+5056: Lang 877 sent (5 minutes left)
	bool m_bManualPlayTimeOut;	// obj+5057: Lang 878 sent, out to the server select
	ULONGLONG m_ui64ManualPlaySaveTick;	// obj+5064: last BF:53 / EE:01
};

typedef OBJECTSTRUCT * LPOBJ;

// sizeof ( BILL_CLASS ) == 0x18
class BILL_CLASS
{

private:

	char cCertifyType;	// 0
	BYTE PayCode;	// 1
	int EndTime;	// 4
	char EndsDays[13];	// 8

public:

	BILL_CLASS()	// line : 253
	{
		this->Init();
	}

	void Init()	// line : 219
	{
		this->cCertifyType=-1;
		this->PayCode=0;
		this->EndTime=0;
		this->EndsDays[0]=0;
	}	// line : 224

	BOOL SetBill(BYTE certify_type, BYTE pay, DWORD end_time, char* ends_days)	// line : 228
	{
		this->cCertifyType = certify_type;
		this->PayCode = pay;
		this->EndTime = end_time;
		strcpy(this->EndsDays, ends_days);
		return TRUE;
	}	// line : 237

	//int __thiscall IsEndTime();
	BYTE GetPayCode() {return this->PayCode;}	// line : 252
	char* GetEndsDays() {return &this->EndsDays[0];}	// line : 253
	int GetEndTime() { return this->EndTime;}	// line : 254
	int GetCertify() {return this->cCertifyType;}	// line : 255
};


#include "protocol.h"

//extern CViewportGuild ViewGuildMng;
extern OBJECTSTRUCT * gObj;
extern BILL_CLASS * m_ObjBill;

extern int gItemLoop;
extern int gItemLoop2;
extern int gItemLoopMax;
extern int gObjTotalUser;
extern int gObjTotalMonster;
extern int gDisconnect;
extern int GuildInfoOfs;
extern int GuildInfoCount;
extern int GuilUserOfs;
extern int GuildUserCount;
extern int lOfsChange;
extern int ChangeCount; // 8bf8b44

extern int gObjCallMonCount;
extern int gObjMonCount;
extern int gObjCount;



void gObjSkillUseProcTime500(LPOBJ lpObj);
void MonsterAndMsgProc();
void MoveMonsterProc();
// S22 IGC.GameServer_R_dump.exe sub_1406842B0 at140686CC0..140686E27.
// Main/DLL consume48 bytes: base resourcesWORD plus the existing signedINT32
// resource extension, EXP8 bytes in network order, mapWORD and moneyDWORD.
#pragma pack(push, 1)
struct PMSG_CHARREGEN
{
	PBMSG_HEAD2 h; // C3:41:51; encrypted wire, GS -> main/DLL regen receiver
	BYTE MapX;	// 4
	BYTE MapY;	// 5
	WORD MapNumber;	// 6
	BYTE Dir;	// 8
	BYTE Pad9;
	WORD Life;	// A
	WORD Mana;	// C
	WORD wShield;	// E
	WORD BP;	// 10

	BYTE ExpHHH; //
	BYTE ExpHHL; //
	BYTE ExpHLH; //
	BYTE ExpHLL; //
	BYTE ExpLHH; //
	BYTE ExpLHL; //
	BYTE ExpLLH; //
	BYTE ExpLLL; //

	BYTE Pad26[2]; // +0x1A original zero padding
	DWORD Money;	// 1C
	int IGCLife;	// 20
	int IGCMana;	// 24
	int IGCShield;	// 28
	int IGCBP;	// 2C
};
#pragma pack(pop)

// Local lookup equivalent of the explicit S22 respawn branches in6842B0.
// Map IDs are base maps0..199; gate IDs index the existing gate configuration.
struct USER_REGEN_GATE
{
	BYTE btMapNumber;
	short sGate;
};

bool gObjSetUserRegenPosition(LPOBJ lpObj);
void gObjSetState();
void gObjInit(); // constructor ?
void gObjEnd(); // destructor ?
void gObjClearViewportOfMine(LPOBJ lpObj);
void gObjClearViewport(LPOBJ lpObj);
void gObjCloseSet(int aIndex, int Flag);
void gObjManualPlayTimeNotice(LPOBJ lpObj);	// dump 1406A8080
void gObjCharTradeClear(LPOBJ lpObj);
void gObjCharZeroSet(int aIndex);
void gObjSetTradeOption(int aIndex, int option);
bool IsDuelEnable(int aIndex);
bool IsOnDuel(int aIndex1, int aIndex2);
void gObjSetDuelOption(int aIndex, int option);
int GetMapMoveLevel(LPOBJ lpObj, int mapnumber, int max_over);
void DbItemSetInByte(LPOBJ lpObj, struct SDHP_DBCHAR_INFORESULT* lpMsg, bool* bAllItemExist);
void gObjSetBP(int aIndex);
void gObjExclusiveEquipBuffProc(LPOBJ lpObj);	// S22 dump 1406A3980
bool gObjSetCharacter(unsigned char* lpdata, int aIndex);
int gObjCanItemTouch(LPOBJ lpObj, int type);
void gObjMagicTextSave(LPOBJ lpObj);
void ItemIsBufExOption(unsigned char* buf, class CItem* lpItem);
void gObjStatTextSave(LPOBJ lpObj);
void gObjItemTextSave(LPOBJ lpObj);
void gObjWarehouseTextSave(LPOBJ lpObj);
void gObjAuthorityCodeSet(LPOBJ lpObj);
int gObjSetPosMonster(int aIndex, int PosTableNum);
int gObjSetMonster(int aIndex, int MonsterClass);
int GetMapMoveLevel(LPOBJ lpObj, int mapnumber, int max_over);
void ItemIsBufExOption(unsigned char* buf, class CItem* lpItem);
short gObjAddSearch(SOCKET aSocket, char* ip);
short gObjAdd(SOCKET aSocket, char* ip, int aIndex);
short gObjAddMonster(int iMapNumber);
short gObjAddCallMon();
void gObjUserKill(int aIndex);
void gObjAllLogOut();
void gObjAllDisconnect();
void gObjTradeSave(LPOBJ lpObj, int index);
void gObjBillRequest(LPOBJ lpObj);
short gObjMemFree(int index);
int gObjGameClose(int aIndex);
short gObjDel(int index);
int gObjIsGamePlaing(LPOBJ lpObj);
int gObjIsConnectedGP(int aIndex, char* CharName);
int gObjIsConnectedGP(int aIndex);
UINT64 gObjGetMonsterBaseExp(int iTotalLevel, LPOBJ lpMonObj);
void gObjChatBlockClear(CHAT_BLOCK_ENTRY * lpList);
bool gObjIsChatBlocked(LPOBJ lpObj, const char * szName);
int gObjIsConnected(LPOBJ lpObj, int dbnumber);
int gObjIsConnected(int aIndex);
int gObjIsConnected(LPOBJ lpObj);
int gObjIsConnectedEx(int aIndex);
int gObjIsAccontConnect(int aIndex, char* accountid);
int gObjPasswordCheck(int aIndex, char* szInPassword);
int gObjCheckXYMapTile(LPOBJ lpObj, int iDbgName);
int gObjSetAccountLogin(int aIndex, char* szId, int aUserNumber, int aDBNumber, char* Password);
LPSTR gObjGetAccountId(int aIndex);
int gObjGetIndex(char* szId);
int gObjUserIdConnectCheck(char* szId, int index);
unsigned char GetPathPacketDirPos(int px, int py);
int gObjCalDistance(LPOBJ lpObj1, LPOBJ lpObj2);
int gObjPositionCheck(LPOBJ lpObj);
int gObjCheckTileArea(int aIndex, int x, int y, int dis);
int ExtentCheck(int x, int y, int w, int h);
BOOL CheckOutOfInventory(int aIndex, int sy, int height);	//-> 1.01.00
BOOL InventoryExtentCheck(int x, int y, int w, int h);		//-> 1.01.00
BOOL CheckOutOfWarehouse(int aIndex, int sy, int height);	//-> 1.01.00
BOOL WarehouseExtentCheck(int x, int y, int w, int h);		//-> 1.01.00
void gObjSetInventory1Pointer(LPOBJ lpObj);
void gObjSetInventory2Pointer(LPOBJ lpObj);
void gObjAddMsgSend(LPOBJ lpObj, int aMsgCode, int aIndex, INT64 SubCode);
void gObjAddMsgSendDelay(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, INT64 SubCode);
void gObjAddMsgSendDelayInSpecificQPos(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, INT64 SubCode, int iQPosition);
void gObjAddAttackProcMsgSendDelay(LPOBJ lpObj, int aMsgCode, int aIndex, int delay, int SubCode, int SubCode2, BYTE HitIndex = 0, BYTE HitCount = 0);
void gObjMsgProc(LPOBJ lpObj);
void gObjStateProc(LPOBJ lpObj, int aMsgCode, int aIndex, INT64 SubCode);
void gObjStateAttackProc(LPOBJ lpObj, int aMsgCode, int aIndex, int SubCode, int SubCode2, BYTE HitIndex = 0, BYTE HitCount = 0);
int gObjBackSpring(LPOBJ lpObj, LPOBJ lpTargetObj);
int BackSpringCheck(int& x, int& y, int& dir, unsigned char map);
int gObjBackSpring2(LPOBJ lpObj, LPOBJ lpTargetObj, int count);
bool gObjLevelUp(LPOBJ lpObj, UINT64 addexp, int iMonsterType, const char * szEventType);
void gObjExpPotionUse(LPOBJ lpObj, UINT64 ui64Exp, bool bMaster, bool bFullMasterLevel);	// dump 1406A10D0 / 1406A1200 / 1406A3C00 / 1406A3D80
int gObjLevelUpPointAdd(unsigned char type, LPOBJ lpObj);
void gObjAutoStatDistribute(LPOBJ lpObj, bool bNoCalc);	// dump 14009A880
void gObjAutoStatCommandDistribute(LPOBJ lpObj, bool bNoCalc);	// dump 1406A7250, /autostat
bool gObjIsClientPaused(int aIndex);	// FA:40, PlayerData+85337
void gObjGiveItemSearch(LPOBJ lpObj, int maxlevel);
void gObjGiveItemWarehouseSearch(LPOBJ lpObj, int maxlevel);
int gObjGuildMasterCapacityTest(LPOBJ lpObj);
void gObjNextExpCal(LPOBJ lpObj);
int retResistance(LPOBJ lpObj, int Resistance_Type);
int retCalcSkillResistance(LPOBJ lpTargetObj, int isDouble);
int gObjAttackQ(LPOBJ lpObj);
BOOL gObjIsFieldSkillTarget(LPOBJ lpObj);	// dump 1406692D0, debuff fields (magic circles, Weakness / Enervation)
void gObjPlayerKiller(LPOBJ lpObj, LPOBJ lpTargetObj, int MSBDamage);
void gObjUserDie(LPOBJ lpObj, LPOBJ lpTargetObj);
void gObjInterfaceTimeCheck(LPOBJ lpObj);
void gObjPkDownTimeCheck(LPOBJ lpObj, int TargetLevel);
int gObjAngelSprite(LPOBJ lpObj);
int gObjDemonSprite(LPOBJ lpObj);
int gObjSatanSprite(LPOBJ lpObj);
int gObjSafeGuardSprite(LPOBJ lpObj);
int gObjFindInventoryEquipment(int aIndex);
int gObjSetInventoryEquipment(LPOBJ lpObj, unsigned char btPos);
bool IsActivatableItem(int iItemType);	// dump 14069F930: 254 durability = switched on
bool IsRideablePetItem(int iItemType);	// dump 14069F900: m_JewelOfHarmonyOption 1 = activated
int gObjInventoryEquipment(LPOBJ lpObj);
int gObjWingSprite(LPOBJ lpObj);
int gObjUniriaSprite(LPOBJ lpObj);
bool gObjRidePetAlive(LPOBJ lpObj, int iItemType);
bool gObjDamageStuck(LPOBJ lpTargetObj, bool bDarkSpirit);
void gObjSpriteDamage(LPOBJ lpObj, INT64 damage);
void gObjSecondDurDown(LPOBJ lpObj);
void gObjChangeDurProc(LPOBJ lpObj);
void gObjWeaponDurDown(LPOBJ lpObj, LPOBJ lpTargetObj, int type);
void gObjArmorRandomDurDown(LPOBJ lpObj, LPOBJ lpAttackObj);
bool gObjIsSelfDefense(LPOBJ lpObj, int aTargetIndex);
int gObjGetSelfDefenseTarget(LPOBJ lpObj);	// dump sub_1406A4EE0: first user of the own self-defense list, 0 if none
int gObjGetSelfDefenseAttacker(LPOBJ lpObj);	// dump sub_1406A4F10: a user with self-defense against lpObj, 0 if none
void gObjCheckSelfDefense(LPOBJ lpObj, int aTargetIndex);
void gObjTimeCheckSelfDefense(LPOBJ lpObj);
int gObjAttack(LPOBJ lpObj, LPOBJ lpTargetObj, class CMagicInf* lpMagic, int magicsend, unsigned char MSBFlag, INT64 AttackDamage, BOOL bCombo, BYTE RFAttack, BYTE byReflect, BYTE byPentagramAttack = TRUE,
	BYTE HitCount = 0, int iAttackType = 0);	// dump 14066E9B0
void gObjMonsterExpDivision(LPOBJ lpMonObj, LPOBJ lpObj, int AttackDamage, int MSBFlag);
// Transient experience distribution: up to MAX_ST_HIT_DAMAGE parties; nHitDamage is signed64 recorded hit damage, not a packet.
struct _stHitPartyInfo
{
	_stHitPartyInfo()
	{
		this->nPartyNumber = -1;
		this->nHitDamage = 0;
	}

	int nPartyNumber;
	INT64 nHitDamage;	// dump 14066EE86: the INT64 damage of the hit table
};

void gObjMonsterExpDivisionRenewal(LPOBJ lpMonObj, LPOBJ lpObj, int AttackDamage, int MSBFlag);
UINT64 gObjMonsterExpSingle(LPOBJ lpObj, LPOBJ lpTargetObj, int dmg, int tot_dmg, bool& bSendExp, UINT64& nDropZen);
UINT64 gObjMonsterExpSingleRenewal(LPOBJ lpObj, LPOBJ lpTargetObj, INT64 dmg, INT64 tot_dmg, bool &bSendExp, int iAttackDamage, int iMSBFlag);
void gObjExpParty(LPOBJ lpObj, LPOBJ lpTargetObj, int AttackDamage, int MSBFlag);
UINT64 gObjExpPartyRenewal(int nPartyNumber, int nLastAttackUserIndex, LPOBJ lpTargetObj, INT64 AttackDamage, INT64 nTotalDamage, int MSBFlag, int iLastAttackDamage);
void gObjMonsterDieLifePlus(LPOBJ lpObj, LPOBJ lpTartObj);
// S22 sub_140670B20: AttackDamage signed64; iShieldDamage/MSB values and iElementalDamage (flag) remain32.
void gObjLifeCheck(LPOBJ lpTargetObj, LPOBJ lpObj, INT64 AttackDamage, int DamageSendType, int MSBFlag, int MSBDamage, unsigned short Skill, int iShieldDamage, int iElementalDamage);
int gObjInventoryTrans(int aIndex);
int gObjInventoryCommit(int aIndex);
int gObjInventoryRollback(int aIndex);
void gObjInventoryItemSet(int aIndex, int itempos, unsigned char set_byte);
void gObjInventoryItemBoxSet(int aIndex, int itempos, int xl, int yl, unsigned char set_byte);
bool gObjFixInventoryPointer(int aIndex);
BYTE gObjInventoryDeleteItem(int aIndex, int itempos);
BYTE gObjWarehouseDeleteItem(int aIndex, int itempos);
BYTE gObjChaosBoxDeleteItem(int aIndex, int itempos);
unsigned char gObjInventoryInsertItem(LPOBJ lpObj, int type, int index, int level, int iSerial, int iDur);
unsigned char gObjInventoryInsertItem(LPOBJ lpObj, int type, int index, int level, int iSerial, int iDur);
unsigned char gObjInventoryInsertItem(LPOBJ lpObj, int type, int index, int level);
int gObjSearchItem(LPOBJ lpObj, int item_type, int add_dur, int nLevel);
int gObjSearchItemMinus(LPOBJ lpObj, int pos, int m_dur);
unsigned char gObjShopBuyInventoryInsertItem(int aIndex, class CItem item);
unsigned char gObjInventoryInsertItemTemp(LPOBJ lpObj, class CMapItem* Item);
unsigned char gObjInventoryInsertItem(int aIndex, class CMapItem* item);
unsigned char gObjInventoryInsertItem(int aIndex, class CItem item);
unsigned char gObjMonsterInventoryInsertItem(LPOBJ lpObj, int type, int index, int level, int op1, int op2, int op3);
unsigned char gObjInventoryRectCheck(int aIndex, int sx, int sy, int width, int height);
unsigned char gObjOnlyInventoryRectCheck(int aIndex, int sx, int sy, int width, int height);
int CheckInventoryEmptySpace(LPOBJ lpObj, int iItemHeight, int iItemWidth);
int gObjIsItemPut(LPOBJ lpObj, class CItem* lpItem, int pos);
unsigned char gObjWerehouseRectCheck(int aIndex, int sx, int sy, int width, int height);
unsigned char gObjMapRectCheck(unsigned char* lpMapBuf, int sx, int sy, int ex, int ey, int width, int height);
void gObjWarehouseItemBoxSet(int aIndex, int itempos, int xl, int yl, unsigned char set_byte);
void gObjWarehouseItemSet(int aIndex, int itempos, unsigned char set_byte);
void gObjChaosItemBoxSet(int aIndex, int itempos, int xl, int yl, unsigned char set_byte);
void gObjChaosItemSet(int aIndex, int itempos, unsigned char set_byte);
unsigned char gObjChaosBoxInsertItemPos(int aIndex, class CItem item, int pos, int source);
unsigned char gObjWarehouseInsertItemPos(int aIndex, class CItem item, int pos, int source);
unsigned char gObjInventoryInsertItemPos(int aIndex, class CItem item, int pos, int RequestCheck);
BYTE gObjInventoryInsertItemAtPos(int aIndex, CItem item, BYTE btPos);
int gObjInventorySearchSerialNumber(LPOBJ lpObj, UINT64 serial);
int gObjWarehouseSearchSerialNumber(LPOBJ lpObj, UINT64 sirial);
unsigned char gObjInventoryMoveItem(int aIndex, unsigned char source, unsigned char target, int& durSsend, int& durTsend, unsigned char sFlag, unsigned char tFlag, unsigned char* siteminfo);
unsigned char gObjTradeRectCheck(int aIndex, int sx, int sy, int width, int height);
int gObjTradeItemBoxSet(int aIndex, int itempos, int xl, int yl, unsigned char set_byte);
unsigned char gObjTradeInventoryMove(LPOBJ lpObj, unsigned char source, unsigned char target);
unsigned char gObjInventoryTradeMove(LPOBJ lpObj, unsigned char source, unsigned char target);
unsigned char gObjTradeTradeMove(LPOBJ lpObj, unsigned char source, unsigned char target);
void gObjTradeCancel(int aIndex);
void gObjTempInventoryItemBoxSet(unsigned char* TempMap, int itempos, int xl, int yl, unsigned char set_byte);
unsigned char gObjTempInventoryRectCheck(int aIndex, unsigned char* TempMap, int sx, int sy, int width, int height);
unsigned char gObjTempInventoryInsertItem(LPOBJ lpObj, class CItem item, unsigned char* TempMap);
int TradeItemInventoryPutTest(int aIndex);
int TradeitemInventoryPut(int aIndex);
void gObjTradeOkButton(int aIndex);
int gObjItemOptionLimitCheck(CItem * lpItem, int iMode);
bool gObjItemFullExcOptionCheck(CItem * lpItem);	// the item has as many excellent options as its kind can get (trade / shop sale)
unsigned char LevelSmallConvert(int level);
unsigned char LevelSmallConvert(int aIndex, int inventoryindex);
void gObjMakePreviewCharSet(int aIndex);
void gObjSetCharSetViewState(LPOBJ lpObj);
void gObjConvertCharSet(LPOBJ lpObj, const BYTE* lpOldCharSet);
// S22 - dump 1406BE9A0: inventory Dark Horse / Dark Raven kinds (index of the dump pet tables dword_142A5C118 / off_142A5C110)
enum SPIRIT_PET_TYPE
{
	SPIRIT_PET_DARK_RAVEN = 0,	// (13,5)
	SPIRIT_PET_DARK_HORSE = 1,	// (13,4)
	SPIRIT_PET_DIVINE_HORSE = 2,	// (20,247)
	SPIRIT_PET_FIRE_DIVINE_SPIRIT = 3,	// (20,248)
	SPIRIT_PET_ICE_DIVINE_SPIRIT = 4,	// (20,249)
	SPIRIT_PET_HOLY_DIVINE_SPIRIT = 5,	// (20,250)
	SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT = 6,	// (20,256)
};

int gObjGetSpiritPetType(int iItemCode);
int gObjGetDarkRavenPos(LPOBJ lpObj);
void gObjSetDarkHorsePos(LPOBJ lpObj);
BYTE gObjGetDarkSpiritViewType(LPOBJ lpObj);
void gObjCountTotals();	// refreshes gObjTotalUser / gObjTotalMonster
void gObjViewportPaint(HWND hWnd, HDC hdc);	// into the double buffer DC of WM_LOG_PAINT
void InitFrustrumEx(); // 1.01.10B GS KOR, changed values
void CreateFrustrum(int x, int y, int aIndex);
int gObjCheckViewport(int aIndex, int x, int y);
void gObjViewportClose(LPOBJ lpObj);
void gObjViewportListCreate(short aIndex);
int ViewportAdd(int aIndex, int aAddIndex, int aType);
int ViewportAdd2(int aIndex, int aAddIndex, int aType);
void gObjViewportListDestroy(short aIndex);;
void gObjStateSetCreate(int aIndex);
void gObjSecondProc();
void gObjManaPotionFill(LPOBJ lpObj);
void gObjRestPotionFill(LPOBJ lpObj);
void gObjUseDrink(LPOBJ lpObj, int level);
void gObjViewportListProtocolDestroy(LPOBJ lpObj);
void gObjViewportListProtocolCreate(LPOBJ lpObj);
void gObjViewportListProtocol(short aIndex);
void gObjTeleportMagicUse(int aIndex, unsigned char x, unsigned char y);
void gObjLeaveInstanceContents(LPOBJ lpObj, int iGMMoveMap = -1);
int gObjMoveGate(int aIndex, int gt);
void gObjGensCombatEnd(LPOBJ lpObj, bool bBattleZone);
bool gObjGensCombatPenalty(LPOBJ lpObj);
void gObjTeleport(int aIndex, int map, int x, int y);
void gObjMoveDataLoadingOK(int aIndex);
class CMagicInf* gObjGetMagic(LPOBJ lpObj, int mIndex);
class CMagicInf* gObjGetMagicSearch(LPOBJ lpObj, unsigned short skillnumber);
int gObjMagicManaUse(LPOBJ lpObj, class CMagicInf* lpMagic);
int gObjMagicBPUse(LPOBJ lpObj, class CMagicInf* lpMagic);
void gObjMagicAddEnergyCheckOnOff(int flag);
int gObjMagicAdd(LPOBJ lpObj, unsigned short aSkill, unsigned char Level, int i4thGroup = -1, int i4thLink = -1);
int gObjMagicDel(LPOBJ lpObj, unsigned short aSkill, unsigned char Level);
int gObjMagicAdd(LPOBJ lpObj, unsigned short Type, unsigned short Index, unsigned char Level, unsigned short& SkillNumber);
int gObjWeaponMagicAdd(LPOBJ lpObj, unsigned short aSkill, BYTE Level);
int gObjMonsterMagicAdd(LPOBJ lpObj, unsigned short aSkill, BYTE Level);
int gObjMagicEnergyCheck(LPOBJ lpObj, unsigned short aSkill);
int gObjItemLevelUp(LPOBJ lpObj, int source, int target);
int gObjItemRandomLevelUp(LPOBJ lpObj, int source, int target);
int gObjItemRandomOption3Up(LPOBJ lpObj, int source, int target);
int gObjTargetGuildWarCheck(LPOBJ lpObj, LPOBJ lpTargetObj);
void gObjGuildWarEndSend(struct _GUILD_INFO_STRUCT* lpGuild1, struct _GUILD_INFO_STRUCT* lpGuild2, unsigned char Result1, unsigned char Result2);
void gObjGuildWarEndSend(LPOBJ lpObj, unsigned char Result1, unsigned char Result2);
void gObjGuildWarEnd(struct _GUILD_INFO_STRUCT* lpGuild, struct _GUILD_INFO_STRUCT* lpTargetGuild);
int gObjGuildWarProc(struct _GUILD_INFO_STRUCT* lpGuild1, struct _GUILD_INFO_STRUCT* lpGuild2, int score);
int gObjGuildWarCheck(LPOBJ lpObj, LPOBJ lpTargetObj);
int gObjGuildWarMasterClose(LPOBJ lpObj);
int gObjGuildWarItemGive(struct _GUILD_INFO_STRUCT* lpWinGuild, struct _GUILD_INFO_STRUCT* lpLoseGuild);
int gObjGetPkTime(LPOBJ lpObj, int& hour, int& min);
void gObjMonsterCallKill(int aIndex);
bool gObjCheckMoveArea(int aIndex, int X, int Y, int iRange);
bool gObjCheckPotionDelay(LPOBJ lpObj, int iItemType);
int gObjGetBossRewardUser(LPOBJ lpMonster, LPOBJ lpKiller);
int gObjGetPotionRecRate(LPOBJ lpObj, int iRate);
void gObjUseElitePotion(LPOBJ lpObj, int iRate, double & fValue, double fMax);
void gObjUseStatBuffPotion(LPOBJ lpObj, int pos);	// dump 1406941A0
void gObjSetIfState(int aIndex, BYTE btUse, BYTE btState, BYTE btType, const char * szFunction);	// dump 1406A2DA0
int gObjGetWalkSpeedBase(int aIndex);
void gObjWalkSpeedCheck(int aIndex);
void gObjSetWalkCheckPosition(LPOBJ lpObj, BYTE x, BYTE y, WORD map);	// S22 PlayerData+0x11E10 writes of every position change
void gObjBeAttackSkillCheck(int aIndex, int iSkill);
bool gObjCheckAttackKey(LPOBJ lpObj, DWORD dwKey);
int gObjCheckTeleportArea(int aIndex, unsigned char x, unsigned char y);
int gObjCheckattackAreaUsedViewPort(int aIndex, int TarObjIndex);
int gObjCheckAttackArea(int aIndex, int TarObjIndex);
int gUserFindDevilSquareInvitation(int aIndex);
int gUserFindDevilSquareKeyEyes(int aIndex);
void gObjSendUserStatistic(int aIndex, int startLevel, int endLevel);
LPOBJ gObjFind(char* targetcharname);
int gObjFind10EventChip(int aIndex);
int gObjDelete10EventChip(int aIndex);
void gObjSetPosition(int aIndex, int x, int y);
int gObjGetItemCountInEquipment(int aIndex, int itemtype, int itemindex, int itemlevel);
int gObjGetItemCountInIventory(int aIndex, int itemnum);
int gObjGetItemCountInIventory(int aIndex, int itemtype, int itemindex, int itemlevel, bool bSkipRestricted = false);	// dump 1406925F0: stacks count their durability; bSkipRestricted = a4 (ItemRestriction.ini)
int gObjGetManaItemPos(int aIndex);
int gObjGetItemOverlapCount(LPOBJ lpObj, int iItemCode);
int gObjGetItemCountLevelRange(int aIndex, int iItemType, int iMinLevel, int iMaxLevel);	// dump 140692540
void gObjDeleteItemCountLevelRange(int aIndex, int iItemType, int iMinLevel, int iMaxLevel, int iCount);	// dump 140692B40
void gObjDeleteItemCount(LPOBJ lpObj, int iItemCode, int iCount, const char * szSystem = "EnchantItemMix", bool bSkipRestricted = false);	// dump 1406927E0
void gObjDeleteItemOverlapCount(LPOBJ lpObj, int iItemCode, int iCount, const char * szSystem = "MuQuest");	// dump 1406929A0
void gObjGetStatPointState(int aIndex, short& AddPoint, short& MaxAddPoint, short& MinusPoint, short& MaxMinusPoint);
void gObjCalcFruitAddPoint(int aIndex);	// dump 140692DB0
int gObjCheckStatPointUp(int aIndex);
void gObjUsePlusStatFruit(int aIndex, int pos);
void gObjUseMinusStatFruit(int aIndex, int pos);
void CashShopExMinusStatFruit(int aIndex, int pos);
void gObjCalcMaxLifePower(int aIndex);
void gObjDelayLifeCheck(int aIndex);
int gObjDuelCheck(LPOBJ lpObj);
int gObjDuelCheck(LPOBJ lpObj, LPOBJ lpTargetObj);
void gObjResetDuel(LPOBJ lpObj);
void SkillFrustrum(unsigned char bangle, int aIndex);
int SkillTestFrustrum(int x, int y, int aIndex);
int gObjCheckMaxZen(int aIndex, int nAddZen);
void MakeRandomSetItem(int aIndex, bool bMasteryInclude = false);
void MakeRandomSetItem(int aIndex, _stGremoryCaseItem & stItem, bool bMasteryInclude = false);
void MakeRandomSetItem(int aIndex, CItem & Item, bool bMasteryInclude = false);	// dump 1406955F0: into a CItem (CBag::GetReadyItemToUse)
void MakeRewardSetItem(int aIndex, BYTE cDropX, BYTE cDropY, int iRewardType, int iMapnumber, bool bMasteryInclude = false);
void MakeRewardSetItem(int aIndex, BYTE cDropX, BYTE cDropY, int iRewardType, int iMapnumber, _stGremoryCaseItem & stItem, bool bMasteryInclude = false);
void gObjRecall(int aIndex, int mapnumber, int x, int y);
void gObjSetExpPetItem(int aIndex, UINT64 exp);
int gObjGetRandomItemDropLocation(int iMapNumber, BYTE& cX, BYTE& cY, int iRangeX, int iRangeY, int iLoopCount);
int gObjGetRandomFreeLocation(int iMapNumber, BYTE& cX, BYTE& cY, int iRangeX, int iRangeY, int iLoopCount);
int gObjCheckAttackTypeMagic(int iClass, int iSkill);
void gObjGetGuildUnionName(LPOBJ lpObj, char* szUnionName, int iUnionNameLen);
int gObjGetRelationShip(LPOBJ lpObj, LPOBJ lpTargetObj);
void gObjNotifyUpdateUnionV1(LPOBJ lpObj);
void gObjNotifyUpdateUnionV2(LPOBJ lpObj);
void gObjUnionUpdateProc(int aIndex);
void gObjSetKillCount(int aIndex, int iOption);
void gObjNotifyUseWeaponV1(LPOBJ lpOwnerObj, LPOBJ lpWeaponObj, int iTargetX, int iTargetY);
void gObjNotifyUseWeaponDamage(LPOBJ lpWeaponObj, int iTargetX, int iTargetY);
void gObjUseBlessAndSoulPotion(int aIndex, int iItemLevel);
void gObjWeaponDurDownInCastle(LPOBJ lpObj, LPOBJ lpTargetObj, int iDecValue);
void gObjReady4Relife(LPOBJ lpObj);
void gObjCheckTimeOutValue(LPOBJ lpObj, ULONGLONG& rNowTick); // S22 sub_140697730: captured monotonic milliseconds.
void MsgOutput(int aIndex, char* msg, ...);
void gProcessAutoRecuperation(LPOBJ lpObj);
void gObjShieldAutoRefill(LPOBJ lpObj);
int gObjCheckOverlapItemUsingDur(int iUserIndex, int iMaxOverlapped, int iItemType, int iItemLevel);
int gObjOverlapItemUsingDur(class CItem* lpItem, int iMapNumber, int iItemNumber, int iUserIndex, int iMaxOverlapped, int iItemType, int iItemLevel);
int gObjEventCheckOverlapItemUsingDur(int iUserIndex, int iMaxOverlapped, int iItemType);	// dump 140697E90
int gObjEventOverlapItemUsingDur(class CItem* lpItem, int iMapNumber, int iItemNumber, int iUserIndex, int iMaxOverlapped, int iItemType);	// dump 140697F20
BOOL gCheckSkillDistance(int aIndex, int aTargetIndex, int iSkillNum);
void gObjSaveChaosBoxItemList(LPOBJ lpObj);
void gObjQuestMonsterManagement(LPOBJ lpObj, LPOBJ lpTargetObj);
void gObjMuBotPayForUse(LPOBJ lpObj);
BYTE gObjOnlyInventory1RectCheck(int aIndex, int sx, int sy, int width, int height);
BYTE gObjOnlyInventory2RectCheck(int aIndex, int sx, int sy, int width, int height);
void gObjReqMapSvrAuth(LPOBJ lpObj);
BOOL gObjGetRandomFreeArea(int iMapNumber, BYTE &cX, BYTE &cY, int iSX, int iSY, int iDX, int iDY, int iLoopCount);
void gObjDeleteBokBlessEtc(LPOBJ lpObj);
BOOL gObjItemLevelDown(LPOBJ lpObj, int source, int target);
BOOL gObjItemExcessAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemDoubleUp(LPOBJ lpObj, int source, int target);
BOOL gObjItemRandomDoubleLevelUp(LPOBJ lpObj, int source, int target);
BOOL gObjItemKondarAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemRandomOptionNew3Up(LPOBJ lpObj, int source, int target);
BOOL gObjItemKundumAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemBalanceAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemScienceAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemLuckAdd(LPOBJ lpObj, int source, int target);
BOOL gObjItemSpeedAdd(LPOBJ lpObj, int source, int target);
bool CheckAuthorityCondition(int AuthorityCode, LPOBJ lpObj);
int gGetLowHPMonster(int nZoneIndex, int nIndex, int nDistance);
int gTransPentagramJewelInfo(int aIndex, BYTE madeItemPos, int targetIndex, CItem sourceItem, int *nJewelCount);
int gTransWingCoreInfo(int aIndex, BYTE madeItemPos, int targetIndex, CItem * lpSourceItem);	// dump 1406995A0
BYTE gObjMuunInventoryInsertItemPos(int aIndex, CItem item, int pos);
bool gObjFixMuunInventoryPointer(int aIndex);
void gObjSetMuunInventory1Pointer(OBJECTSTRUCT *lpObj);
BYTE gObjMuunInvenMove(OBJECTSTRUCT *lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target, BYTE *siteminfo);
BYTE gObjPShopMuunInventoryMove(LPOBJ lpObj, BYTE source, BYTE target, BYTE * siteminfo);	// dump 14069AC60: personal store muun -> muun inventory, answers 22
BYTE gObjChkMuunInventoryEmpty(OBJECTSTRUCT *lpObj);
BYTE gObjMuunInventoryInsertItem(int aIndex, CItem item, time_t lMuunExpireDate = 0);
BYTE gObjMuunInventoryInsertItem(int aIndex, CMapItem *item);
BYTE gObjMuunInventoryDeleteItem(int aIndex, int itempos);
void gObjEventInventoryItemSet(int aIndex, int itempos, BYTE set_byte);
void gObjEventInventoryItemBoxSet(int aIndex, int itempos, int xl, int yl, BYTE set_byte);
bool gObjFixEventInventoryPointer(int aIndex);
bool gObjEventInventoryDeleteItem(int aIndex, int itempos);
BYTE gObjEventInventoryInsertItemTemp(LPOBJ lpObj, CMapItem * Item);
BYTE gObjEventInventoryInsertItem(int aIndex, CMapItem * item);
BYTE gObjEventInventoryInsertItem(int aIndex, CItem item);
BYTE gObjEventInvenItemOverlap(LPOBJ lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target);
BYTE gObjEventInvenMove(LPOBJ lpObj, int *durSsend, int *durTsend, BYTE source, BYTE target);
BYTE gObjEventInventoryTradeMove(LPOBJ lpObj, BYTE source, BYTE target);
BYTE gObjTradeEventInventoryMove(LPOBJ lpObj, BYTE source, BYTE target);
void gObjTempEventInventoryItemBoxSet(BYTE * TempMap, int itempos, int xl, int yl, BYTE set_byte);
BYTE gObjTempEventInventoryRectCheck(int aIndex, BYTE * TempMap, int sx, int sy, int width, int height);
BYTE gObjTempEventInventoryInsertItem(LPOBJ lpObj, CItem item, BYTE * TempMap);
int CheckEventInventoryEmptySpace(LPOBJ lpObj, int iItemHeight, int iItemWidth);
int IsEventItem(CItem item);
int IsEventItem(int iType);
BYTE gObjEventInventoryRectCheck(int aIndex, int sx, int sy, int width, int height);
BYTE gObjEventInventoryInsertItemPos(int aIndex, CItem item, int pos, BOOL RequestCheck);
BYTE gObjEventInventoryChaosBoxMove(LPOBJ lpObj, BYTE source, BYTE target, LPBYTE siteminfo);	// dump 14069D110: event inventory -> chaos box, answers 10
BYTE gObjChaosBoxEventInventoryMove(LPOBJ lpObj, BYTE source, BYTE target);	// dump 14069D410: chaos box -> event inventory, answers 21
BYTE gObjChaosBoxMuunInventoryMove(LPOBJ lpObj, BYTE source, BYTE target);	// dump 14069D5A0: chaos box muun / Stone of Evolution -> muun inventory, answers 22
BYTE gObjEventInventoryInsertItemAtPos(int aIndex, CItem item, BYTE btPos);
int gObjEventInventorySearchSerialNum(LPOBJ lpObj, UINT64 serial);
void gObjSetEventInventory1Pointer(LPOBJ lpObj);
void gObjSetEventInventory2Pointer(LPOBJ lpObj);
WING_TYPE GetWingType(WORD type, WING_CHECK_FLAG eFlag);
int UseBundleOfBlessJewel(LPOBJ lpObj, int source, int target);
int IsExceptionJewelOfBlessInchant(LPOBJ lpObj, int source, int target);
int IsNotApplyJewelToItems(WORD sItemType, BOOL bSetItem, int iJewelType, bool bAllowEventWings);
int IsTransformCharacterSkin(int pChange);
int gObjGetViewSkin(LPOBJ lpObj);
bool gObjIsChangeViewport(LPOBJ lpObj);
int gJewelBuyItemValueTest(int aBuyerIndex, int aSellerIndex, short sBlessJewelPrice, short sSoulJewelPrice, short sChaosJewelPrice, short sBlessJewelCount, short s10BlessJewelCount, short s20BlessJewelCount, short s30BlessJewelCount, short sSoulJewelCount, short s10SoulJewelCount, short s20SoulJewelCount, short s30SoulJewelCount, short sChaosJewelCount, short s10ChaosJewelCount, short s20ChaosJewelCount, short s30ChaosJewelCount, short &sBlessJewelNeedCount, short &s10BlessJewelNeedCount, short &s20BlessJewelNeedCount, short &s30BlessJewelNeedCount, short &sSoulJewelNeedCount, short &s10SoulJewelNeedCount, short &s20SoulJewelNeedCount, short &s30SoulJewelNeedCount, short &sChaosJewelNeedCount, short &s10ChaosJewelNeedCount, short &s20ChaosJewelNeedCount, short &s30ChaosJewelNeedCount);
int CheckInventoryEmptySpaceCount(LPOBJ lpObj, int iItemHeight, int iItemWidth);
BOOL SummonGoldColossusMonster(LPOBJ lpObj, int monsterIndex, int nCount, int bIsHelpMon);
BOOL SummonPetEventMonster(LPOBJ lpObj);
BOOL NewYearSummonMonster(LPOBJ lpObj, int monsterIndex);
bool IsNewYearMonster(int iClass);	// EventItemDrop.ini MonsterTypeLevel1..4
int gObjGetOffTradeUsercount();
void gObjDisconnectOffTraders();
void gObjDisconnectOffLevelers();
void gObjInvenPetDamage(LPOBJ lpObj, INT64 damage);
void gObjGuardianPetDamage(LPOBJ lpObj, INT64 damage);	// dump 14069F3A0
bool gObjCanReplaceWearItem(LPOBJ lpObj, BYTE btSource);	// dump 1406A7A70
bool gObjReplaceWearItem(LPOBJ lpObj, BYTE btSource);	// dump 1406A7B30
extern bool g_bReplaceWearItem;	// dump g_ConfigRead+0x3342 ([Settings] ReplaceWearItem)
BOOL gObjUseInvenPetCheck(LPOBJ lpObj, CItem *lpItem, int flag);
BOOL gObjUseMagicSolution(LPOBJ lpObj, int iTargetPos, int iSourcePos);
int gObjMuunInventorySearchSerialNumber(OBJECTSTRUCT *lpObj, UINT64 serial);
BOOL gObjPKCustomItemDrop(LPOBJ lpObj);
BOOL IsInvenPet(WORD sIndex);
int gObjCalDistanceTX(LPOBJ lpObj1, LPOBJ lpObj2);
void Check_SameSerialItem(int aIndex, BYTE bCase, bool & bCheckFail);
void Check_SameSerialItemTrade(int aIndex, int aTargetIndex);	// dump 14069FFB0
void gObjInventoryDeleteItemBySerial(int aIndex, UINT64 i64Serial);	// dump 140675A30
bool gObjChaosBoxPutItemTest(int aIndex, CItem Item, BYTE btCount);
BYTE gObjChaosBoxInsertItemTemp(LPOBJ lpObj, CItem * Item);
BYTE gObjTradeInsertItemTemp(LPOBJ lpObj, CItem * lpItem);	// dump 1406A0F10
#endif

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

