//////////////////////////////////////////////////////////////////////
// configread.cpp
#include "StdAfx.h"
#include "configread.h"
#include "protocol.h"
#include "GameMain.h"
#include "PathSystem.h"
#include "TLog.h"
#include "MuRummyMng.h"
#include "ChangeCmd.h"
#include "ResetCommand.h"
#include "UpgradeCmd.h"

CConfigread g_ConfigRead;

// dump 1402DB0F0 (CSimpleIni GetBoolValue): the first letter of the value, 0 / f / n false, 1 / t / y true, "on" true and "off"
// false (case insensitive); an empty or missing value and any other text give the default
bool IniReadBool(CIniReader & Ini, LPSTR szSection, LPSTR szKey, bool bDefault)
{
	std::string szValue = Ini.ReadString(szSection, szKey, "");

	if (szValue.empty() == true)
	{
		return bDefault;
	}

	switch (szValue[0])
	{
		case '0': case 'F': case 'N': case 'f': case 'n':
			return false;
		case '1': case 'T': case 'Y': case 't': case 'y':
			return true;
		case 'O': case 'o':
			if (szValue.size() > 1 && (szValue[1] == 'N' || szValue[1] == 'n'))
			{
				return true;
			}

			if (szValue.size() > 1 && (szValue[1] == 'F' || szValue[1] == 'f'))
			{
				return false;
			}

			return bDefault;
	}

	return bDefault;
}

// S22 IGC.GameServer_R_dump.exe sub_140374160 constructs the PlayGuide vector.
// Local integration initializes the counter to the original global zero state;
// other constructor members retain their existing SDK initialization.
CConfigread::CConfigread() : m_ItemCalcLua(true), m_MiscCalcLua(true)
{
	#if(GAMESERVER_UPDATE>=2201)
	this->m_dwPlayGuideReadCount = 0;
	#endif
}

CConfigread::~CConfigread()
{

}

void SERVER_CONFIG::SetEventTable()
{
	memset(this->bEventTable, 0, sizeof(this->bEventTable));	// SERVER_INSTANCE runs its own systems only

	this->bEventTable[SERVER_NORMAL][EV_TABLE_BC] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_DS] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_CC] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_IT] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_CS] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_DEEP] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_CW] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_KANTURU] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_RAKLION] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_DG] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_IF] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_RING] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_XMAS] = true;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_ARCA] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_ACHERON] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_CCF] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_DSF] = false;
	this->bEventTable[SERVER_NORMAL][EV_TABLE_LMS] = true;

	this->bEventTable[SERVER_CASTLE][EV_TABLE_BC] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_DS] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_CC] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_IT] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_CS] = true;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_DEEP] = true;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_CW] = true;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_KANTURU] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_RAKLION] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_DG] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_IF] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_RING] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_XMAS] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_ARCA] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_ACHERON] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_CCF] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_DSF] = false;
	this->bEventTable[SERVER_CASTLE][EV_TABLE_LMS] = false;

	this->bEventTable[SERVER_MARKET][EV_TABLE_BC] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_DS] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_CC] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_IT] = true;
	this->bEventTable[SERVER_MARKET][EV_TABLE_CS] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_DEEP] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_CW] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_KANTURU] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_RAKLION] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_DG] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_IF] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_RING] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_XMAS] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_ARCA] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_ACHERON] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_CCF] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_DSF] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_LMS] = false;
	this->bEventTable[SERVER_MARKET][EV_TABLE_ITL] = true;	// Illusion Temple League (dump table +4)

	this->bEventTable[SERVER_ARCA][EV_TABLE_BC] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_DS] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_CC] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_IT] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_CS] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_DEEP] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_CW] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_KANTURU] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_RAKLION] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_DG] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_IF] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_RING] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_XMAS] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_ARCA] = true;
	this->bEventTable[SERVER_ARCA][EV_TABLE_ACHERON] = true;
	this->bEventTable[SERVER_ARCA][EV_TABLE_CCF] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_DSF] = false;
	this->bEventTable[SERVER_ARCA][EV_TABLE_LMS] = false;

	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_BC] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_DS] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_CC] = true;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_IT] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_CS] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_DEEP] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_CW] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_KANTURU] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_RAKLION] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_DG] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_IF] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_RING] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_XMAS] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_ARCA] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_CCF] = true;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_DSF] = true;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_LMS] = false;
	this->bEventTable[SERVER_BATTLECORE][EV_TABLE_DSN] = true;	// Tormented Square Battle runs only here (Proc_DSN)
}

void SERVER_CONFIG::ReadServerInfo(bool bObjInit)
{
	

	CIniReader ReadServerInfo(".\\GameServer.ini");

	strncpy(this->szServerName, ReadServerInfo.ReadString("GameServerInfo", "ServerName", "").c_str(), sizeof(this->szServerName));

	this->bIsTestServer			= ReadServerInfo.ReadInt("GameServerInfo", "IsTestServer", 0);
	this->iMinQueueTime			= ReadServerInfo.ReadInt("LoginQueue", "MinQueueTime", -1);
	this->iMaxQueueTime			= ReadServerInfo.ReadInt("LoginQueue", "MaxQueueTime", -1);
	this->bQueueDebugLog		= ReadServerInfo.ReadInt("LoginQueue", "QueueDebugLog", 0) != 0;
	this->iGameServerCode		= ReadServerInfo.ReadInt("GameServerInfo", "ServerCode", 0);
	this->bIsConnectMemberUse	= ReadServerInfo.ReadInt("GameServerInfo", "ConnectMemberLoad", 0);
	this->bIsNonPvP				= ReadServerInfo.ReadInt("GameServerInfo", "NonPK", 0);

	if (bObjInit == true)
	{
		this->iObjectMaxMonster = ReadServerInfo.ReadInt("GameServerInfo", "MonsterCount", 11500);
		// S22: keys OnlinePlayerCount / QueuePlayerCount (dump 140A0A160 / 140A0A130, reader 140374700 virtualized);
		// defaults and user slots = online + queue taken from the dump image (server+0x4C/+0x50/+0x54 = 800/200/1000)
		this->iObjectMaxOnlineUser = ReadServerInfo.ReadInt("GameServerInfo", "OnlinePlayerCount", 800);
		this->iObjectMaxQueueUser = ReadServerInfo.ReadInt("GameServerInfo", "QueuePlayerCount", 200);
		this->iObjectMaxUser = this->iObjectMaxOnlineUser + this->iObjectMaxQueueUser;
		this->iObjectMaxItem = ReadServerInfo.ReadInt("GameServerInfo", "MapItemCount", 300);
		this->iObjectMaxCallMonster = ReadServerInfo.ReadInt("GameServerInfo", "SummonMonsterCount", 500);

		this->iObjectMax = this->iObjectMaxMonster + this->iObjectMaxUser + this->iObjectMaxCallMonster;
		this->iObjectStartUserIndex = this->iObjectMax - this->iObjectMaxUser;

		this->iServerType = ReadServerInfo.ReadInt("GameServerInfo", "ServerType", SERVER_NORMAL);

		if (this->iServerType < SERVER_NORMAL || this->iServerType > SERVER_INSTANCE)
		{
			g_Log.MsgBox("Error - wrong ServerType. Please set correct value and run GameServer again.");
			ExitProcess(0);
		}

		// emulated ReadServerInfo (1403746D0, virtualized middle): ServerEventType right after ServerType, default 0
		this->iServerEventType = ReadServerInfo.ReadInt("GameServerInfo", "ServerEventType", SERVER_EVENT_NORMAL);

		if (this->iServerEventType < SERVER_EVENT_NORMAL || this->iServerEventType > SERVER_EVENT_SPEEDSERVER)
		{
			g_Log.MsgBox("Error - wrong ServerEventType. Please set correct value and run GameServer again.");
			ExitProcess(0);
		}
	}

	strncpy(this->szJoinServerIP, ReadServerInfo.ReadString("GameServerInfo", "JoinServerIP", "127.0.0.1").c_str(), sizeof(this->szJoinServerIP));
	strncpy(this->szDataServerIP, ReadServerInfo.ReadString("GameServerInfo", "DataServerIP", "127.0.0.1").c_str(), sizeof(this->szDataServerIP));
	strncpy(this->szExDBIP, ReadServerInfo.ReadString("GameServerInfo", "ExDBIP", "127.0.0.1").c_str(), sizeof(this->szExDBIP));
	strncpy(this->szConnectServerIP, ReadServerInfo.ReadString("GameServerInfo", "ConnectServerIP", "").c_str(), sizeof(this->szConnectServerIP));

	this->iJoinServerPort = ReadServerInfo.ReadInt("GameServerInfo", "JoinServerPort", 55970);
	this->iDataServerPort = ReadServerInfo.ReadInt("GameServerInfo", "DataServerPort", 55960);
	this->iExDBPort = ReadServerInfo.ReadInt("GameServerInfo", "ExDBPort", 55906);
	this->iGameServerPort = ReadServerInfo.ReadInt("GameServerInfo", "GameServerPort", 55901);
	this->iConnectServerPort = ReadServerInfo.ReadInt("GameServerInfo", "ConnectServerPort", 55557);

	// S22 [Logs] (dump 1402A4ED0): LogFileMaxSizeInMB and <Name>Create / <Name>Path of every channel
	static const char * s_szLogChannelName[MAX_LOG_CHANNEL] =
	{
		"Log", "CashShop", "CharSave", "Command", "ServerState", "Message", "Trade", "GM", "AntiHack", "BotShop", "SerialCheck",
		"PersonalStore", "TradePacketTrace", "UserWatchTrace", "AntiFlood", "ItemBank"
	};

	this->iLogFileMaxSizeMB = ReadServerInfo.ReadInt("Logs", "LogFileMaxSizeInMB", 256);

	for (int i = 0; i < MAX_LOG_CHANNEL; i++)
	{
		char szKey[64];

		sprintf(szKey, "%sCreate", s_szLogChannelName[i]);
		this->bLogChannelCreate[i] = ReadServerInfo.ReadInt("Logs", szKey, 1) != 0;

		sprintf(szKey, "%sPath", s_szLogChannelName[i]);
		strncpy(this->szLogChannelPath[i], ReadServerInfo.ReadString("Logs", szKey, ".\\Log").c_str(), sizeof(this->szLogChannelPath[i]) - 1);
		this->szLogChannelPath[i][sizeof(this->szLogChannelPath[i]) - 1] = 0;
	}

	this->bLogCreate = this->bLogChannelCreate[LOG_CHANNEL_MAIN];

	this->iHWIDUseLimit = ReadServerInfo.ReadInt("GameServerInfo", "MachineIDConnectionLimitCount", 3);
	// S22 per server limits sent to the JoinServer (GameServer.ini)
	this->wIPLimitGeneral = ReadServerInfo.ReadInt("GameServerInfo", "IPConnectionLimit_General_Local", 3);	// dump 140374E14: 3 / 2 / 3 / 2
	this->wHWIDLimitGeneral = ReadServerInfo.ReadInt("GameServerInfo", "HWIDConnectionLimit_General_Local", 3);
	this->wIPLimitOffPlayer = ReadServerInfo.ReadInt("GameServerInfo", "IPConnectionLimit_OffPlayer_Local", 2);
	this->wHWIDLimitOffPlayer = ReadServerInfo.ReadInt("GameServerInfo", "HWIDConnectionLimit_OffPlayer_Local", 2);

	// dump 140374EDF: the data files / folders of [GameServerInfo]
	strncpy(this->szMapServerInfoPath, ReadServerInfo.ReadString("GameServerInfo", "MapServerInfoFilePath", g_ConfigRead.GetPath("MapServerInfo.xml")).c_str(), sizeof(this->szMapServerInfoPath) - 1);
	this->szMapServerInfoPath[sizeof(this->szMapServerInfoPath) - 1] = 0;
	strncpy(this->szVipSystemPath, ReadServerInfo.ReadString("GameServerInfo", "VIPSystemFilePath", g_ConfigRead.GetPath("VIPSystem.xml")).c_str(), sizeof(this->szVipSystemPath) - 1);
	this->szVipSystemPath[sizeof(this->szVipSystemPath) - 1] = 0;
	strncpy(this->szManualPlayFolder, ReadServerInfo.ReadString("GameServerInfo", "ManualPlayServerFolderPath", "ManualPlay").c_str(), sizeof(this->szManualPlayFolder) - 1);
	this->szManualPlayFolder[sizeof(this->szManualPlayFolder) - 1] = 0;
	strncpy(this->szSpeedServerFolder, ReadServerInfo.ReadString("GameServerInfo", "SpeedServerFolderPath", "SpeedServer").c_str(), sizeof(this->szSpeedServerFolder) - 1);
	this->szSpeedServerFolder[sizeof(this->szSpeedServerFolder) - 1] = 0;


	
}

// the data folder of a ManualPlay / SpeedServer server (dump 140310090 / 14063A9CC: "\\%s\\CashShop.ini", "\\%s\\Shops\\%s")
const char * SERVER_CONFIG::GetPlayModeFolder()
{
	if (this->iServerEventType == SERVER_EVENT_MANUALPLAY)
	{
		return this->szManualPlayFolder;
	}

	if (this->iServerEventType == SERVER_EVENT_SPEEDSERVER)
	{
		return this->szSpeedServerFolder;
	}

	return NULL;
}

// S22 Data\AntiHack.ini (dump 140380D80, the 9.5 Common.ini [AntiHack] / commonserver.cfg keys)
void CConfigread::ReadAntiHack()
{
	CIniReader ReadAntiHack(this->GetPath("AntiHack.ini"));

	this->antihack.AntiFloodEnable = IniReadBool(ReadAntiHack, "AntiFlood", "Enable", true);	// dump 1403809D0: the bool keys with GetBoolValue 1402DB0F0
	this->antihack.AntiFloodConnectionLimit = ReadAntiHack.ReadInt("AntiFlood", "ConnectionLimit", 50);

	this->antihack.EnabledAgiCheck = ReadAntiHack.ReadInt("AntiHack", "EnableAgilityCheck", 0) != 0;
	this->antihack.MainCRC = ReadAntiHack.ReadDword("AntiHack", "MainExeCRC", 0);
	this->antihack.DLLCRC = ReadAntiHack.ReadDword("AntiHack", "DLLCRC", 0);
	this->antihack.PlayerCRC = ReadAntiHack.ReadDword("AntiHack", "PlayerBmdCRC", 0);
	this->antihack.SkillCRC = ReadAntiHack.ReadDword("AntiHack", "SkillCRC", 0);
	this->antihack.isInvalidDLLVersionDC = ReadAntiHack.ReadInt("AntiHack", "DisconnectOnInvalidDLLVersion", 0) != 0;
	this->antihack.EnablePacketTimeCheck = ReadAntiHack.ReadInt("AntiHack", "EnablePacketTimeCheck", 1);
	this->antihack.PacketTimeMinTime = ReadAntiHack.ReadInt("AntiHack", "PacketTimeMinTimeMsec", 19000);
	this->antihack.EnableHackDetectMessage = ReadAntiHack.ReadInt("AntiHack", "EnableHackDetectMessage", 1);
	this->antihack.EnableAttackBlockInSafeZone = ReadAntiHack.ReadInt("AntiHack", "EnableAttackBlockInSafeZone", 0);
	this->antihack.HackDetectMessage = ReadAntiHack.ReadString("AntiHack", "HackDetectMessage", "WYPIERDALAJ");
	this->antihack.EnableAutoBanUserAccount = ReadAntiHack.ReadInt("AntiHack", "EnableAutoBanAccountForHackUser", 0);
	this->antihack.EnabledAntiRefTimeCheck = ReadAntiHack.ReadInt("AntiHack", "EnableAntiRefCheckTime", 0) != 0;
	this->antihack.AntiRefCheckTime = ReadAntiHack.ReadInt("AntiHack", "AntiRefCheckTimeMSEC", 500);
	this->antihack.AgilityDelayCheckTime = ReadAntiHack.ReadInt("AntiHack", "AgilityDelayCheckTime", 5000);
	this->antihack.AntiHackBreachDisconnectUser = ReadAntiHack.ReadInt("AntiHack", "AntiHackBreachDisconnectUser", 1) != 0;
	this->antihack.AntiHackRecvHookProtect = ReadAntiHack.ReadInt("AntiHack", "RecvHookProtection", 1) != 0;
	this->antihack.EnabledSkillCheckTime = ReadAntiHack.ReadInt("SkillTimeCheck", "IsEnabled", 0) != 0;
	this->antihack.EnabledSkillCheckDC = ReadAntiHack.ReadInt("SkillTimeCheck", "IsDisconnectUser", 0) != 0;
	this->antihack.SkillCheckWrongCastsToDC = ReadAntiHack.ReadInt("SkillTimeCheck", "NumberOfCastsToDisconnect", 10);
	this->antihack.EnabledSkillCheckDebugMode = ReadAntiHack.ReadInt("SkillTimeCheck", "DebugMode", 0) != 0;
	this->antihack.EnableAttackSerialization = ReadAntiHack.ReadInt("AntiHack", "EnableAttackSerialization", 1) != 0;
	this->data.common.bHitHackDetection = ReadAntiHack.ReadInt("AntiHack", "EnableHitHackDetection", 0) != 0;
	this->data.common.iHitHackMaxAgility = ReadAntiHack.ReadInt("AntiHack", "HitHackMaxAgility", 23000);
	this->antihack.EnableFPSHackDetection = ReadAntiHack.ReadInt("AntiHack", "EnableFPSHackDetection", 0) != 0;	// dump 140380D80
	this->antihack.DisconnectFPSHack = ReadAntiHack.ReadInt("AntiHack", "DisconnectFPSHack", 0) != 0;

	this->antihack.PotionDelayTime[POTION_DELAY_HEALING] = ReadAntiHack.ReadInt("AntiHack", "HealingPotionDelayTime", 100);
	this->antihack.PotionDelayTime[POTION_DELAY_MANA] = ReadAntiHack.ReadInt("AntiHack", "ManaPotionDelayTime", 100);
	this->antihack.PotionDelayTime[POTION_DELAY_COMPLEX] = ReadAntiHack.ReadInt("AntiHack", "ComplexPotionDelayTime", 100);
	this->antihack.PotionDelayTime[POTION_DELAY_SD] = ReadAntiHack.ReadInt("AntiHack", "SDPotionDelayTime", 100);
	this->antihack.PotionDelayTime[POTION_DELAY_CASHSHOP] = ReadAntiHack.ReadInt("AntiHack", "CashShopPotionDelayTime", 100);
	this->data.common.PacketLimit = ReadAntiHack.ReadInt("AntiHack", "PacketLimit", 50);

	this->antihack.EnablePositionCheck = ReadAntiHack.ReadInt("AntiHack", "EnablePositionCheck", 1) != 0;
	this->antihack.EnableMoveTileCheck = ReadAntiHack.ReadInt("AntiHack", "EnableMoveTileCheck", 1) != 0;
	this->antihack.EnableCheckComboDelay = ReadAntiHack.ReadInt("AntiHack", "EnableCheckComboDelay", 0) != 0;
	this->antihack.CheckComboDelayTime = ReadAntiHack.ReadInt("AntiHack", "CheckComboDelayTime", 0);
	this->antihack.EnableSpeedHackTable = ReadAntiHack.ReadInt("AntiHack", "EnableSpeedHackTable", 1) != 0;
	this->antihack.SpeedHackTableDebugLog = ReadAntiHack.ReadInt("AntiHack", "SpeedHackTableDebugLog", 0) != 0;
	this->antihack.DisableTableonHighAttackSpeed = ReadAntiHack.ReadInt("AntiHack", "DisableTableonHighAttackSpeed", 0) != 0;
	this->antihack.SpeedHackTableMode = ReadAntiHack.ReadInt("AntiHack", "SpeedHackTableMode", 1);
	this->antihack.SpeedHackDataTolerance = ReadAntiHack.ReadInt("AntiHack", "SpeedHackDataTolerance", 90);
	this->antihack.SpeedHackDataSpeedMargin = ReadAntiHack.ReadInt("AntiHack", "SpeedHackDataSpeedMargin", 20);
	this->antihack.SpeedHackDataBurstCredit = ReadAntiHack.ReadInt("AntiHack", "SpeedHackDataBurstCredit", 200);
	this->antihack.SpeedHackDataTrace = ReadAntiHack.ReadInt("AntiHack", "SpeedHackDataTrace", 0) == 1;	// emulated ReadConfig
	this->antihack.SpeedHackDataTraceCharacter = ReadAntiHack.ReadString("AntiHack", "SpeedHackDataTraceCharacter", "");

	this->antihack.WalkSpeedCheck = IniReadBool(ReadAntiHack, "AntiHack", "WalkSpeedCheck", true);
	this->antihack.WalkSpeedErrorDistance = ReadAntiHack.ReadInt("AntiHack", "WalkSpeedErrorDistance", 1);
	this->antihack.WalkSpeedCheckKick = IniReadBool(ReadAntiHack, "AntiHack", "WalkSpeedCheckKick", true);
	this->antihack.WalkSpeedAutoBan = IniReadBool(ReadAntiHack, "AntiHack", "WalkSpeedAutoBan", false);

	this->antihack.BeAttackSkillCheck = IniReadBool(ReadAntiHack, "AntiHack", "BeAttackSkillCheck", true);
	this->antihack.BeAttackMagicCountExcessLimit = ReadAntiHack.ReadInt("AntiHack", "BeAttackMagicCountExcessLimit", 5);
	this->antihack.BeAttackDurationKeyExcessLimit = ReadAntiHack.ReadInt("AntiHack", "BeAttackDurationKeyExcessLimit", 5);
	this->antihack.BeAttackSkillTimerReset = ReadAntiHack.ReadInt("AntiHack", "BeAttackSkillTimerReset", 10);
	this->antihack.BeAttackSkillCheckKick = IniReadBool(ReadAntiHack, "AntiHack", "BeAttackSkillCheckKick", true);
	this->antihack.BeAttackSkillCheckBan = IniReadBool(ReadAntiHack, "AntiHack", "BeAttackSkillCheckBan", false);
	this->antihack.BeAttackEffectPositionCheckMaxCount = ReadAntiHack.ReadInt("AntiHack", "BeAttackEffectPositionCheckMaxCount", 20);

	// dump ReadConfig_2 1403809D0: only sent to the client (FA:A1)
	this->antihack.EnableClientScan = IniReadBool(ReadAntiHack, "AntiHack", "EnableClientScan", false);
	this->antihack.BlockVirtualMachine = IniReadBool(ReadAntiHack, "AntiHack", "BlockVirtualMachine", false);
}

// hidden chat commands (dump g_ConfigRead +0x42C..+0x49C, CConfigread::ReadConfig is virtualized): Common.ini [Custom] has
// Class2..5QuestChangeMinLevel and ClassQuest5thQuestRequireCreationCnt; the other keys of the block are kept with them
void CConfigread::ReadCustomCommandConfig(CIniReader & ReadCommon)
{
	CUSTOM_COMMAND_CONFIG & Cmd = this->data.cmd;

	// keys, defaults and offsets of the emulated CConfigread::ReadConfig_5 (140375070), section [Custom] of Common.ini
	Cmd.iClassQuestMinLevel[0] = ReadCommon.ReadInt("Custom", "Class2QuestChangeMinLevel", 220);
	Cmd.iClassQuestMinLevel[1] = ReadCommon.ReadInt("Custom", "Class3QuestChangeMinLevel", 400);
	Cmd.iClassQuestMinLevel[2] = ReadCommon.ReadInt("Custom", "Class4QuestChangeMinLevel", 800);
	// /pkclear delays (virtualized data loader, emulated: Common.ini read after Plugins\ItemOptionSystem_Exc.xml), the DataServer keeps
	// the time with [DataServer] PKClearCooldown = 1
	Cmd.iPKClearCoolDownSec = ReadCommon.ReadInt("Custom", "PKClearCoolDownSec", 0);
	Cmd.iPKDelayPKClearAfterPKSec = ReadCommon.ReadInt("Custom", "PKDelayPKClearAfterPKSec", 0);
	Cmd.iClassQuestMinLevel[3] = ReadCommon.ReadInt("Custom", "Class5QuestChangeMinLevel", 1200);
	Cmd.iClass5thQuestCreationCount = ReadCommon.ReadInt("Custom", "ClassQuest5thQuestRequireCreationCnt", 300);
	Cmd.iChangeClassCoinType = ReadCommon.ReadInt("Custom", "ChangeClassCoinType", 0);
	Cmd.iChangeClassCost = ReadCommon.ReadInt("Custom", "ChangeClassCost", 0);
	Cmd.iOptionRemoveCoinType = ReadCommon.ReadInt("Custom", "OptionRemoveCoinType", 0);
	Cmd.iOptionRemoveCost = ReadCommon.ReadInt("Custom", "OptionRemoveCost", 0);
	Cmd.iTraceGPCoinType = ReadCommon.ReadInt("Custom", "TraceGPCoinType", 0);
	Cmd.iTraceGPCost = ReadCommon.ReadInt("Custom", "TraceGPCost", 0);
	Cmd.iTraceGPComission = ReadCommon.ReadInt("Custom", "TraceGPComission", 0);
	Cmd.iClearInventoryCoinType = ReadCommon.ReadInt("Custom", "ClearInventoryCoinType", 0);
	Cmd.iClearInventoryCoinValue = ReadCommon.ReadInt("Custom", "ClearInventoryCoinValue", 0);
	Cmd.iShopOpenCoinType = ReadCommon.ReadInt("Custom", "ShopOpenCoinType", 0);
	Cmd.iShopOpenCoinValue = ReadCommon.ReadInt("Custom", "ShopOpenCoinValue", 0);
	Cmd.iWarehouseOpenCoinType = ReadCommon.ReadInt("Custom", "WarehouseOpenCoinType", 0);
	Cmd.iWarehouseOpenCoinValue = ReadCommon.ReadInt("Custom", "WarehouseOpenCoinValue", 0);
	Cmd.iDecStatCoinType = ReadCommon.ReadInt("Custom", "DecStatCoinType", 0);
	Cmd.iDecStatCoinValue = ReadCommon.ReadInt("Custom", "DecStatCoinValue", 0);
	// [Custom] HuntZoneCoinType (+0x480) / HuntZoneCoinValue (+0x484) / CashShopGPTax (+0x47C), default 0: keys of the virtualized
	// ReadConfig 140375070, taken by emulating it (CSimpleIni calls and the g_ConfigRead writes that follow)
	Cmd.iCashShopGPTax = ReadCommon.ReadInt("Custom", "CashShopGPTax", 0);
	Cmd.iHuntZoneCoinType = ReadCommon.ReadInt("Custom", "HuntZoneCoinType", 0);
	Cmd.iHuntZoneCoinValue = ReadCommon.ReadInt("Custom", "HuntZoneCoinValue", 0);
	Cmd.iChangeZenValue = ReadCommon.ReadInt("Custom", "ChangeGPValue", 10000);
	Cmd.iChangeGPValue = ReadCommon.ReadInt("Custom", "ChangeZenValue", 10000);
	Cmd.iBuyStatCoinMaxPoint = ReadCommon.ReadInt("Custom", "BuyStatCoinMaxPoint", 10000);
	Cmd.iBuyStatCoinCoinPerPoint = ReadCommon.ReadInt("Custom", "BuyStatCoinCoinPerPoint", 1);
	Cmd.iBuyStatGPMaxPoint = ReadCommon.ReadInt("Custom", "BuyStatGPMaxPoint", 3000);
	Cmd.iBuyStatGPCoinPerPoint = ReadCommon.ReadInt("Custom", "BuyStatGPCoinPerPoint", 5);
	Cmd.bItemLockSystem = ReadCommon.ReadInt("Custom", "ItemLockSystem", 0) != 0;	// g_ConfigRead+0x501, [Custom] default 0 (emulated ReadConfig 140375070)

	Cmd.bAutoStatEnable = ReadCommon.ReadInt("AutoStatDistributionCMD", "Enable", 0) != 0;
	Cmd.iAutoStatMinVipType = ReadCommon.ReadInt("AutoStatDistributionCMD", "MinVipType", -1);
	Cmd.iAutoStatCoinType = ReadCommon.ReadInt("AutoStatDistributionCMD", "CoinType", 0);
	Cmd.iAutoStatCost = ReadCommon.ReadInt("AutoStatDistributionCMD", "Cost", 1000);
}

// S22 Common.ini keys read by CConfigread::ReadConfig (dump 140375070): the key, its default from the shipped Common.ini
// and the g_ConfigRead offset (base 14135CF80) used by the ported consumers
void CConfigread::ReadCommonS22Keys(CIniReader & ReadCommon)
{
	COMMON_CONFIG & Common = this->data.common;

	// [General] ClientSerial / ClientVersion (dump 1403752A9 / 140375353 -> +0x220 / +0x231): "1.05.25" -> '1','0','5','2','5'.
	// Checked by CSPJoinIdPassRequest (packet +0x4E / +0x53) and CGReqMapSvrAuth (+0x34 / +0x39); also shown in the title.
	char szTemp[128];
	char * cvstr;

	memset(szGameServerExeSerial, 0, sizeof(szGameServerExeSerial));
	strncpy(szGameServerExeSerial, ReadCommon.ReadString("General", "ClientSerial", "PoweredByIGCN800").c_str(), sizeof(szGameServerExeSerial) - 1);

	strncpy(szTemp, ReadCommon.ReadString("General", "ClientVersion", "1.05.25").c_str(), sizeof(szTemp) - 1);
	szTemp[sizeof(szTemp) - 1] = 0;
	g_bClientVersionCheck = false;

	if ((cvstr = strtok(szTemp, ".")) != NULL)
	{
		szClientVersion[0] = cvstr[0];

		if ((cvstr = strtok(NULL, ".")) != NULL && strlen(cvstr) >= 2)
		{
			szClientVersion[1] = cvstr[0];
			szClientVersion[2] = cvstr[1];

			if ((cvstr = strtok(NULL, ".")) != NULL && strlen(cvstr) >= 2)
			{
				szClientVersion[3] = cvstr[0];
				szClientVersion[4] = cvstr[1];
				g_bClientVersionCheck = true;
			}
		}
	}

	Common.GMEntryNotification = ReadCommon.ReadInt("General", "GMEntryNotification", 0) != 0;
	Common.GMTypeEntryNotification = ReadCommon.ReadInt("General", "GMTypeEntryNotification", 32);
	Common.GMTypeEntryNotificationMinVipLevel = ReadCommon.ReadInt("General", "GMTypeEntryNotificationMinVipLevel", -1);	// the dump converts it here (1404B6630), the port when used (VipSystem.xml may load later)
	Common.GMTypeEntryNotificationMsgType = ReadCommon.ReadInt("General", "GMTypeEntryNotificationMsgType", 0);
	Common.MaxLevelReachedText = ReadCommon.ReadInt("General", "MaxLevelReachedText", 1) != 0;
	g_iLoginHwidSignatureCheck = ReadCommon.ReadInt("General", "LoginHwidSignatureCheck", 0);	// F3:03 +0x6B HWID signature check (integration of the client 10D357C0): 0 off, 1 log, 2 refuse
	Common.MultiWarehouseSwitchDelay = ReadCommon.ReadInt("General", "MultiWarehouseSwitchDelay", 15);
	Common.SocketOptionLimit[0] = ReadCommon.ReadInt("General", "SocketOptionLimitShop", 0);
	Common.SocketOptionLimit[1] = ReadCommon.ReadInt("General", "SocketOptionLimitTrade", 0);
	Common.SocketOptionLimit[2] = ReadCommon.ReadInt("General", "SocketOptionLimitStore", 0);
	Common.SelfItemRepairMinLevel = ReadCommon.ReadInt("General", "SelfItemRepairMinLevel", 50);
	Common.AllowGetBoundItemGround = ReadCommon.ReadInt("General", "AllowToGetBoundItemFromGround", 0) != 0;
	Common.ServerGroupWhisper = ReadCommon.ReadInt("General", "ServerGroupWhisper", 1) != 0;	// 140377DFB -> +0x555, replaces the 9.5 [joinmu] IsMultiChannelWhisper

	// AgilityBugFix%s with the short class name of 1406A2E50 (140378D1E)
	static const char * s_szAgilityClass[MAX_TYPE_PLAYER] = { "DW", "DK", "Elf", "MG", "DL", "SU", "RF", "GL", "RW", "SLA", "GC", "LW", "LM", "IK", "AC", "CR" };

	for (int i = 0; i < MAX_TYPE_PLAYER; i++)
	{
		char szKey[32];
		sprintf(szKey, "AgilityBugFix%s", s_szAgilityClass[i]);
		Common.AgilityBugFix[i] = ReadCommon.ReadInt("General", szKey, 0);
	}

	Common.PartyMaxLevelGap = ReadCommon.ReadInt("General", "PartyMaxLevelGap", 0);
	Common.DisableDurDownTransfRing = ReadCommon.ReadInt("General", "DisableDurDownTransfRing", 0) != 0;
	Common.DisableDurDownWizardRing = ReadCommon.ReadInt("General", "DisableDurDownWizardRing", 0) != 0;
	Common.OverrideDefense = ReadCommon.ReadInt("General", "OverrideDefense", 1) != 0;
	Common.ExpToolTipMod = ReadCommon.ReadInt("General", "ExpToolTipMod", 1) != 0;
	Common.AllowExcellentOnSocket = ReadCommon.ReadInt("General", "AllowExcellentOnSocket", 1) != 0;	// dump default
	Common.BlessOfLightBuffMode = ReadCommon.ReadInt("General", "BlessOfLightBuffMode", 0);
	Common.CanAttackGM = ReadCommon.ReadInt("General", "CanAttackGM", 0) != 0;
	Common.CanAttackAdmin = ReadCommon.ReadInt("General", "CanAttackAdmin", 0) != 0;
	Common.IsGlory = ReadCommon.ReadInt("Custom", "IsGlory", 0) != 0;	// emulated ReadConfig 140375070, +0x556
	Common.CustomLockCaoz = ReadCommon.ReadInt("Custom", "CustomLockCaoz", 0) != 0;	// emulated ReadConfig 140375070, +0x503

	// [HPRecovery] OptionLevel1..7, default = the level (virtualized ReadConfig block, emulated): only sent to the client in FA:A1
	for (int i = 0; i < 7; i++)
	{
		char szKey[32];
		sprintf(szKey, "OptionLevel%d", i + 1);
		Common.HPRecoveryOptionLevel[i] = ReadCommon.ReadInt("HPRecovery", szKey, i + 1);
	}
	Common.ShadowPhantomIgnoreChangeUp = ReadCommon.ReadInt("QuestNPC", "ShadowPhantomIgnoreChangeUp", 0) != 0;
	Common.BlockAlliedAttack = ReadCommon.ReadInt("Guilds", "BlockAlliedAttack", 0) != 0;
	Common.KalimaGateAppearanceTime = ReadCommon.ReadInt("Kalima", "GateAppearanceTime", 60);
	Common.KalimaLeaveMode = ReadCommon.ReadInt("Kalima", "KalimaLeaveMode", 1) != 0;
	Common.EventBanner[0] = ReadCommon.ReadInt("EventBanner", "LunarRabbitEventBanner", 1) != 0;
	Common.EventBanner[1] = ReadCommon.ReadInt("EventBanner", "MerryChristmasEventBanner", 1) != 0;
	Common.EventBanner[2] = ReadCommon.ReadInt("EventBanner", "NewYearEventBanner", 1) != 0;
	Common.EventBanner[3] = ReadCommon.ReadInt("EventBanner", "EggEventBanner", 1) != 0;
	Common.EventBanner[4] = ReadCommon.ReadInt("EventBanner", "ChickenEventBanner", 1) != 0;
	Common.SwitchUIEnable = ReadCommon.ReadInt("SwitchUI", "Enable", 1) != 0;
	Common.SwitchUIIsFree = ReadCommon.ReadInt("SwitchUI", "IsFree", 1) != 0;
	Common.MinCharLevelToAttackPowerChicken = ReadCommon.ReadInt("MiscEvents", "MinCharLevelToAttackPowerChicken", 48);

	static const char * s_szSantaBuff[6] = { "Life", "Mana", "Damage", "Defense", "AttackSpeed", "AGRecovery" };
	static const int s_iSantaBuffValue[6] = { 500, 500, 30, 100, 15, 10 };

	for (int i = 0; i < 6; i++)
	{
		char szKey[64];
		sprintf(szKey, "SantaBuff%sValue", s_szSantaBuff[i]);
		Common.SantaBuffValue[i] = ReadCommon.ReadInt("SantaVillage", szKey, s_iSantaBuffValue[i]);
		sprintf(szKey, "SantaBuff%sTime", s_szSantaBuff[i]);
		Common.SantaBuffTime[i] = ReadCommon.ReadInt("SantaVillage", szKey, 1800);
	}

	// [MonsterMove] (dump 1403796EB..1403797F8 -> +0x54A..+0x554); PathDebug is read by the log setup (14037F770 from 1402A4FA4)
	Common.PathSystem = ReadCommon.ReadInt("MonsterMove", "PathSystem", 0) != 0;
	Common.ClientPathRange = ReadCommon.ReadInt("MonsterMove", "ClientPathRange", 10);
	Common.StepDelay = ReadCommon.ReadInt("MonsterMove", "StepDelay", 40);
	Common.ChaseAroundWalls = ReadCommon.ReadInt("MonsterMove", "ChaseAroundWalls", 1) != 0;
	Common.PathPerfLog = ReadCommon.ReadInt("MonsterMove", "PerfLog", 0) != 0;
	Common.PathDebug = ReadCommon.ReadInt("MonsterMove", "PathDebug", 0) != 0;

	if (Common.StepDelay < 0)	// 1403797E7
	{
		Common.StepDelay = 0;
	}

	g_PathTrace.SetTraceLog(Common.PathDebug);
}

// dump 14037F640: Common.ini of the data folder, or "\\%s\\Common.ini" in the folder of a ManualPlay / SpeedServer server (used by
// CConfigread::ReadConfig 140375070 and the PathTrace setup 14037F770)
LPSTR CConfigread::GetCommonPath()
{
	const char * szFolder = this->server.GetPlayModeFolder();

	if (szFolder == NULL)
	{
		return this->GetPath("Common.ini");
	}

	char szTemp[256];

	sprintf(szTemp, "\\%s\\Common.ini", szFolder);
	return this->GetPath(szTemp);
}

// S22 IGC.GameServer_R_dump.exe sub_140375070, call 140379865 to ReadPlayGuide.
// Local SDK integration adds that reader; existing configuration keys and
// unrelated readers keep their current implementation.
void CConfigread::ReadConfig()
{
	CIniReader ReadCommon(this->GetCommonPath());
	CIniReader ReadChaosBox(this->GetPath("ChaosBox.ini"));
	CIniReader ReadItemPrices(this->GetPath("PriceSettings.ini"));

	this->data.common.IsJoinMu = ReadCommon.ReadInt("joinmu", "IsJoinMu", 0);

	this->m_ItemCalcLua.DoFile(this->GetPath("\\Scripts\\Misc\\ItemCalc.lua"));
	this->m_MiscCalcLua.DoFile(this->GetPath("\\Scripts\\Misc\\MiscCalc.lua"));

	this->SeasonX = ReadCommon.ReadInt("General", "SeasonXProtocol", 0);

	this->data.common.GuardTalkChance = ReadCommon.ReadInt("General", "GuardSpeak_Chance", 30);
	this->data.common.NPCSpeakMerryChristmasChance = ReadCommon.ReadInt("General", "NPCSpeakMerryChristmas_Chance", 6);
	this->data.common.NPCSpeakHappyNewYearChance = ReadCommon.ReadInt("General", "NPCSpeakHappyNewYear_Chance", 6);

	this->data.common.WelcomeMessage = ReadCommon.ReadInt("General", "WelcomeMessage", 1) != 0;	// S22: lang 678 (dump +0x26B)
	this->data.common.EnterGameMessage = ReadCommon.ReadInt("General", "EnterGameMessageEnable", 1);

	this->data.common.AddZen = ReadCommon.ReadFloat("General", "ZenDropMultipler", 1.0);
	this->data.common.MLPointPerLevel = ReadCommon.ReadInt("General", "MasterPointPerLevel", 1);
	this->data.common.MLMonsterMinLevel = ReadCommon.ReadInt("General", "MonsterMinLevelFor3rdClassMLExp", 95);	// S22 keys (dump +0x332 / +0x334)
	this->data.common.MLMonsterMinLevel4th = ReadCommon.ReadInt("General", "MonsterMinLevelFor4thClassMLExp", 160);
	// dump 1403758C3: ManualPlay / SpeedServer servers have their own maximum levels
	if (this->server.GetServerEventType() == SERVER_EVENT_MANUALPLAY)
	{
		this->data.common.UserMaxLevel = ReadCommon.ReadInt("General", "ManualPlay_MaxNormalLevel", 400);
		this->data.common.MLUserMaxLevel = ReadCommon.ReadInt("General", "ManualPlay_MaxMasterLevel", 1100);
	}

	else if (this->server.GetServerEventType() == SERVER_EVENT_SPEEDSERVER)
	{
		this->data.common.UserMaxLevel = ReadCommon.ReadInt("General", "SpeedServer_MaxNormalLevel", 400);
		this->data.common.MLUserMaxLevel = ReadCommon.ReadInt("General", "SpeedServer_MaxMasterLevel", 1100);
	}

	else
	{
		this->data.common.UserMaxLevel = ReadCommon.ReadInt("General", "MaxNormalLevel", 400);
		this->data.common.MLUserMaxLevel = ReadCommon.ReadInt("General", "MaxMasterLevel", 1100);
	}

	this->data.common.MLMaxLevelFor3rdClass = ReadCommon.ReadInt("General", "MaxMasterLevelFor3rdClass", 400);
	this->data.common.MLMaxLevelFor4thClassPoint = ReadCommon.ReadInt("General", "MaxMasterLevelFor4thClassPoint", 1600);

	this->data.common.TradeExcItemLimit = ReadCommon.ReadInt("General", "CanTradeFullExcItem", 1);
	this->data.common.StoreExcItemLimit = ReadCommon.ReadInt("General", "CanSellInStoreFullExcItem", 1);
	this->data.common.ShopExcItemLimit = ReadCommon.ReadInt("General", "CanSellToShopFullExcItem", 1);
	this->data.common.TradeHarmonyBlock = ReadCommon.ReadInt("General", "CanTradeHarmonyItem", 1);

	// dump 14135D264..14135D278
	this->data.common.FullOptionItemAllow[0][0] = ReadCommon.ReadInt("General", "CanTradeFullEarrings", 1) == 1;
	this->data.common.FullOptionItemAllow[0][1] = ReadCommon.ReadInt("General", "CanSellInStoreFullEarrings", 1) == 1;
	this->data.common.FullOptionItemAllow[0][2] = ReadCommon.ReadInt("General", "CanSellToShopFullEarrings", 1) == 1;
	this->data.common.FullOptionItemMaxOpt[0] = ReadCommon.ReadInt("General", "CanSellTradeMaxOptEarrings", 4);
	this->data.common.FullOptionItemAllow[1][0] = ReadCommon.ReadInt("General", "CanTradeFull4Wings", 1) == 1;
	this->data.common.FullOptionItemAllow[1][1] = ReadCommon.ReadInt("General", "CanSellInStoreFull4thWings", 1) == 1;
	this->data.common.FullOptionItemAllow[1][2] = ReadCommon.ReadInt("General", "CanSellToShopFull4thWings", 1) == 1;
	this->data.common.FullOptionItemMaxOpt[1] = ReadCommon.ReadInt("General", "CanSellTradeMaxOpt4thWings", 3);
	this->data.common.FullOptionItemAllow[2][0] = ReadCommon.ReadInt("General", "CanTradeFull5Wings", 1) == 1;
	this->data.common.FullOptionItemAllow[2][1] = ReadCommon.ReadInt("General", "CanSellInStoreFull5thWings", 1) == 1;
	this->data.common.FullOptionItemAllow[2][2] = ReadCommon.ReadInt("General", "CanSellToShopFull5thWings", 1) == 1;
	this->data.common.FullOptionItemMaxOpt[2] = ReadCommon.ReadInt("General", "CanSellTradeMaxOpt5thWings", 2);

	this->ReadAntiHack();


	this->data.post.bPostEnable = ReadCommon.ReadInt("PostCMD", "Enable", 1);
	this->data.post.iPostPrice = ReadCommon.ReadInt("PostCMD", "Cost", 100000);
	this->data.post.wPostLevel = ReadCommon.ReadInt("PostCMD", "MinLevel", 50);
	this->data.post.btPostColorRGB[0] = ReadCommon.ReadInt("PostCMD", "ColorRed", 0x8C);
	this->data.post.btPostColorRGB[1] = ReadCommon.ReadInt("PostCMD", "ColorGreen", 0xBE);
	this->data.post.btPostColorRGB[2] = ReadCommon.ReadInt("PostCMD", "ColorBlue", 0xC3);
	this->data.post.dwPostCooldown = ReadCommon.ReadInt("PostCMD", "CoolDown", 5);

	this->data.post.bGPostEnable = ReadCommon.ReadInt("GlobalPostCMD", "Enable", 1);
	this->data.post.iGPostPrice = ReadCommon.ReadInt("GlobalPostCMD", "Cost", 500000);
	this->data.post.wGPostLevel = ReadCommon.ReadInt("GlobalPostCMD", "MinLevel", 200);
	this->data.post.btGPostColorRGB[0] = ReadCommon.ReadInt("GlobalPostCMD", "ColorRed", 0x0D);
	this->data.post.btGPostColorRGB[1] = ReadCommon.ReadInt("GlobalPostCMD", "ColorGreen", 0xD0);
	this->data.post.btGPostColorRGB[2] = ReadCommon.ReadInt("GlobalPostCMD", "ColorBlue", 0xE3);
	this->data.post.dwGPostCooldown = ReadCommon.ReadInt("GlobalPostCMD", "CoolDown", 10);
	this->data.post.wPostMinReset = ReadCommon.ReadInt("PostCMD", "MinReset", 0);
	this->data.post.wGPostMinReset = ReadCommon.ReadInt("GlobalPostCMD", "MinReset", 0);

	this->ReadCustomCommandConfig(ReadCommon);
	g_ResetCommand.LoadConfig(ReadCommon);	// [ResetCMD] / [AutoReset] / [Custom] Isxxcaozxx

	this->ReadMuHelperConfig(this->GetPath("MuHelper.xml"));

	#if(GAMESERVER_UPDATE>=2201)
	// S22 sub_140375070, caller 140379865 -> sub_14037F490.
	this->ReadPlayGuide();
	#endif

	this->ReadGenericItemSettings(this->GetPath("\\Items\\GenericItemSettings.xml"));
	this->ReadCustomItemLevelMod();

	this->data.chatcolor.btInfoMsg[0] = ReadCommon.ReadInt("ChatColors", "InfoMessageRed", 0x64);
	this->data.chatcolor.btInfoMsg[1] = ReadCommon.ReadInt("ChatColors", "InfoMessageGreen", 0x96);
	this->data.chatcolor.btInfoMsg[2] = ReadCommon.ReadInt("ChatColors", "InfoMessageBlue", 0xFF);

	this->data.chatcolor.btErrorMsg[0] = ReadCommon.ReadInt("ChatColors", "ErrorMessageRed", 0xFF);
	this->data.chatcolor.btErrorMsg[1] = ReadCommon.ReadInt("ChatColors", "ErrorMessageGreen", 0x1E);
	this->data.chatcolor.btErrorMsg[2] = ReadCommon.ReadInt("ChatColors", "ErrorMessageBlue", 0x00);

	this->data.chatcolor.btChatMsg[0] = ReadCommon.ReadInt("ChatColors", "ChatMessageRed", 0xCD);
	this->data.chatcolor.btChatMsg[1] = ReadCommon.ReadInt("ChatColors", "ChatMessageGreen", 0xDC);
	this->data.chatcolor.btChatMsg[2] = ReadCommon.ReadInt("ChatColors", "ChatMessageBlue", 0xEF);

	this->data.chatcolor.btWhisperMsg[0] = ReadCommon.ReadInt("ChatColors", "WhisperMessageRed", 0xFF);
	this->data.chatcolor.btWhisperMsg[1] = ReadCommon.ReadInt("ChatColors", "WhisperMessageGreen", 0xB7);
	this->data.chatcolor.btWhisperMsg[2] = ReadCommon.ReadInt("ChatColors", "WhisperMessageBlue", 0xDB);

	this->data.chatcolor.btPartyMsg[0] = ReadCommon.ReadInt("ChatColors", "PartyMessageRed", 0x66);
	this->data.chatcolor.btPartyMsg[1] = ReadCommon.ReadInt("ChatColors", "PartyMessageGreen", 0xCC);
	this->data.chatcolor.btPartyMsg[2] = ReadCommon.ReadInt("ChatColors", "PartyMessageBlue", 0xFF);

	this->data.chatcolor.btGuildMsg[0] = ReadCommon.ReadInt("ChatColors", "GuildMessageRed", 0xFF);
	this->data.chatcolor.btGuildMsg[1] = ReadCommon.ReadInt("ChatColors", "GuildMessageGreen", 0xCC);
	this->data.chatcolor.btGuildMsg[2] = ReadCommon.ReadInt("ChatColors", "GuildMessageBlue", 0x99);

	this->data.chatcolor.btAllianceMsg[0] = ReadCommon.ReadInt("ChatColors", "AllianceMessageRed", 0xC8);
	this->data.chatcolor.btAllianceMsg[1] = ReadCommon.ReadInt("ChatColors", "AllianceMessageGreen", 0xC8);
	this->data.chatcolor.btAllianceMsg[2] = ReadCommon.ReadInt("ChatColors", "AllianceMessageBlue", 0x00);

	this->data.chatcolor.btGensMsg[0] = ReadCommon.ReadInt("ChatColors", "GensMessageRed", 0xAF);
	this->data.chatcolor.btGensMsg[1] = ReadCommon.ReadInt("ChatColors", "GensMessageGreen", 0xF4);
	this->data.chatcolor.btGensMsg[2] = ReadCommon.ReadInt("ChatColors", "GensMessageBlue", 0x7C);

	this->data.chatcolor.btGMChatMsg[0] = ReadCommon.ReadInt("ChatColors", "GMChatMessageRed", 0xFA);
	this->data.chatcolor.btGMChatMsg[1] = ReadCommon.ReadInt("ChatColors", "GMChatMessageGreen", 0xC8);
	this->data.chatcolor.btGMChatMsg[2] = ReadCommon.ReadInt("ChatColors", "GMChatMessageBlue", 0x3A);

	this->data.common.SocketExcLimit = ReadCommon.ReadInt("General", "CanUseSocketExcItem", 1); // 0 - disable, 1 - enabled without drop, 2 - enabled with drop from monsters
	this->data.common.AncHarmonyLimit = ReadCommon.ReadInt("General", "CanUseAncHarmonyItem", 1);

	this->data.common.AutoPartySet = ReadCommon.ReadInt("General", "AutoParty", 0);
	this->data.common.bReconnectSystem = ReadCommon.ReadInt("General","ReconnectSystem", 0);
	this->data.common.BlockTradeFFFFFFFFItems = ReadCommon.ReadInt("General", "CanTradeFFFFFFFFSerialItem", 1);
	this->data.common.PKEnterEventAllow = ReadCommon.ReadInt("General", "CanEnterEventWithPK", 0);
	this->data.common.Item380DropMap = ReadCommon.ReadInt("General", "DropMap380Items", -1);
	this->data.common.SoulLuckRate = ReadCommon.ReadInt("General", "UseSoulWithLuckRate", 75);
	this->data.common.SoulNoLuckRate = ReadCommon.ReadInt("General", "UseSoulRate", 50);
	this->data.common.LifeRate = ReadCommon.ReadInt("General", "UseLifeRate", 50);
	this->data.common.Is28Opt = ReadCommon.ReadInt("General", "Is28Option", 1);

	this->data.common.SavePrivateChat = ReadCommon.ReadInt("General", "SavePrivateChat", 0);

	this->data.common.TradeBlock = ReadCommon.ReadInt("General", "TradeBlock", 0);
	this->data.common.EnableSellAllItems = ReadCommon.ReadInt("General", "EnableSellAllItems", 1);

	this->data.common.potion.AppleRecRate = ReadCommon.ReadInt("Potions", "AppleRecRate", 10);
	this->data.common.potion.SmallHealingPotionRecRate = ReadCommon.ReadInt("Potions", "SmallHealingPotionRecRate", 20);
	this->data.common.potion.HealingPotionRecRate = ReadCommon.ReadInt("Potions", "HealingPotionRecRate", 30);
	this->data.common.potion.LargeHealingPotionRecRate = ReadCommon.ReadInt("Potions", "LargeHealingPotionRecRate", 40);
	this->data.common.potion.EliteHealingPotionRecRate = ReadCommon.ReadInt("Potions", "EliteHealingPotionRecRate", 100);
	this->data.common.potion.SmallManaPotionRecRate = ReadCommon.ReadInt("Potions", "SmallManaPotionRecRate", 20);
	this->data.common.potion.ManaPotionRecRate = ReadCommon.ReadInt("Potions", "ManaPotionRecRate", 30);
	this->data.common.potion.LargeManaPotionRecRate = ReadCommon.ReadInt("Potions", "LargeManaPotionRecRate", 40);
	this->data.common.potion.EliteManaPotionRecRate = ReadCommon.ReadInt("Potions", "EliteManaPotionRecRate", 100);
	this->data.common.potion.HealPotionsRecBonus = ReadCommon.ReadInt("Potions", "HealPotionsRecBonus", 5);
	this->data.common.potion.ManaPotionsRecBonus = ReadCommon.ReadInt("Potions", "ManaPotionsRecBonus", 0);
	this->data.common.potion.SmallComplexPotionShieldRecRate = ReadCommon.ReadInt("Potions", "SmallComplexPotionShieldRecRate", 5);
	this->data.common.potion.SmallComplexPotionHPRecRate = ReadCommon.ReadInt("Potions", "SmallComplexPotionHPRecRate", 10);
	this->data.common.potion.ComplexPotionShieldRecRate = ReadCommon.ReadInt("Potions", "ComplexPotionShieldRecRate", 10);
	this->data.common.potion.ComplexPotionHPRecRate = ReadCommon.ReadInt("Potions", "ComplexPotionHPRecRate", 25);
	this->data.common.potion.LargeComplexPotionShieldRecRate = ReadCommon.ReadInt("Potions", "LargeComplexPotionShieldRecRate", 20);
	this->data.common.potion.LargeComplexPotionHPRecRate = ReadCommon.ReadInt("Potions", "LargeComplexPotionHPRecRate", 45);
	this->data.common.potion.SmallSDPotionRecRate = ReadCommon.ReadInt("Potions", "SmallSDPotionRecRate", 25);
	this->data.common.potion.SDPotionRecRate = ReadCommon.ReadInt("Potions", "SDPotionRecRate", 35);
	this->data.common.potion.LargeSDPotionRecRate = ReadCommon.ReadInt("Potions", "LargeSDPotionRecRate", 45);
	this->data.common.potion.EliteSDPotionRecRate = ReadCommon.ReadInt("Potions", "EliteSDPotionRecRate", 65);

	this->data.common.SpiritMapDropRate = ReadCommon.ReadInt("Acheron", "SpiritMapDropRate", 100);
	this->data.common.SpiritMapDropLevel = ReadCommon.ReadInt("Acheron", "SpiritMapMonsterDropLevel", 32);

	this->data.common.AllowGetLuckyItemGround = ReadCommon.ReadInt("General", "AllowToGetLuckyItemFromGround", 0);
	this->data.common.LuckyItemDurabilityTime = ReadCommon.ReadInt("General", "LuckyItemDurabilityTime", 2400);
	this->data.common.LuckyItemAllowUseJewels = ReadCommon.ReadInt("General", "AllowEnchantLuckyItemByJewels", 0);

	// S22 keys of the client configuration FA:A1 (dump 14061C670; sections and defaults of the emulated ReadConfig 140375070)
	this->data.common.AllowRepairLuckyItemDur0 = ReadCommon.ReadInt("General", "AllowRepairLuckyItemDur0", 0) != 0;
	this->data.common.AllowExcellentOnLucky = ReadCommon.ReadInt("General", "AllowExcellentOnLucky", 1) != 0;
	this->data.common.AllowCustomJewelOnLuckyItem = ReadCommon.ReadInt("General", "AllowCustomJewelOnLuckyItem", 0) != 0;
	this->data.common.Display65kExt = ReadCommon.ReadInt("General", "65kDisplayExt", 0) != 0;
	this->data.common.UseBlessSoulOnItems = ReadCommon.ReadInt("General", "UseBlessSoulOnItems", 1) != 0;
	this->data.common.CustomEventWindowMove = ReadCommon.ReadInt("CustomChaveMestra", "CustomEventWindowMove", 0) != 0;
	this->data.common.CustomEventWindowMoveGateBC = ReadCommon.ReadInt("CustomChaveMestra", "CustomEventWindowMoveGateBC", 504);
	this->data.common.CustomEventWindowMoveGateDS = ReadCommon.ReadInt("CustomChaveMestra", "CustomEventWindowMoveGateDS", 505);
	this->data.common.LuckyCoinExchangeCount = ReadCommon.ReadInt("LuckyCoin", "ExchangeCount", 10);
	this->data.common.ManualPlayMaxTime = ReadCommon.ReadInt("ManualPlayServer", "MaxPlayTime", 180000);	// emulated ReadConfig (14037BEDC)
	this->data.common.ManualPlayResetDayOfWeek = ReadCommon.ReadInt("ManualPlayServer", "ResetDayOfWeek", 2);

	this->mix.IsElementalBoxMix = ReadChaosBox.ReadInt("Lahap", "IsElementalBoxMix", 1) != 0;	// emulated ReadConfig
	this->mix.MasteryUpgradeEvent = ReadChaosBox.ReadInt("Event", "MasteryUpgradeEvent", 0) != 0;
	this->mix.PentagramUpgradeEvent = ReadChaosBox.ReadInt("Event", "PentagramUpgradeEvent", 0) != 0;
	this->mix.AllowTOCAWithTOL = ReadChaosBox.ReadInt("Common", "AllowTOCAWithTOL", 0) != 0;
	this->mix.AllowETOCAWithETOL = ReadChaosBox.ReadInt("Common", "AllowETOCAWithETOL", 0) != 0;
	this->mix.SpellStoneAllowMixAllItem = ReadChaosBox.ReadInt("SpellStone", "AllowMixAllItem", 0) != 0;
	this->mix.SpellStoneCreateCount[0] = ReadChaosBox.ReadInt("SpellStone", "StoneCreateCountNormal", 3);
	this->mix.SpellStoneCreateCount[1] = ReadChaosBox.ReadInt("SpellStone", "StoneCreateCountExc", 3);
	this->mix.SpellStoneCreateCount[2] = ReadChaosBox.ReadInt("SpellStone", "StoneCreateCountAnc", 3);
	this->mix.SpellStoneCreateCount[3] = ReadChaosBox.ReadInt("SpellStone", "StoneCreateCountMastery", 3);
	this->mix.SpellStoneCreateItemMinLevel = ReadChaosBox.ReadInt("SpellStone", "StoneCreateItemMinLevel", 9);
	this->mix.SpellStoneCreateItemMinOption = ReadChaosBox.ReadInt("SpellStone", "StoneCreateItemMinOption", 4);
	this->mix.SpellStoneMixRequireMoney = ReadChaosBox.ReadInt("SpellStone", "MixRequireMoney", 50000);
	// S22 [Artifact] (ArtifactItemMix, the reader is virtualized: suite defaults)
	this->mix.ArtifactFragmentCount = ReadChaosBox.ReadInt("Artifact", "SpiderFragmentCount", 1);
	this->mix.ArtifactJoCCount = ReadChaosBox.ReadInt("Artifact", "SpiderJoCCount", 50);
	this->mix.ArtifactSuccessRate = ReadChaosBox.ReadInt("Artifact", "SpiderSuccessRate", 80);	// emulated ReadConfig default
	this->mix.ArtifactReqMoney = ReadChaosBox.ReadInt("Artifact", "SpiderReqMoney", 10000000);

	// S22 (dump ReadEventInfo 140381700): Items\\Drop\\EventItemDrop.ini [GoldenMonster]
	this->data.common.GoldenDragonBoxCount = GetPrivateProfileInt("GoldenMonster", "GoldenDragonBoxDropCount", 5, this->GetPath("\\Items\\Drop\\EventItemDrop.ini"));
	this->data.common.GreatGoldenDragonBoxCount = GetPrivateProfileInt("GoldenMonster", "GreatGoldenDragonBoxCount", 5, this->GetPath("\\Items\\Drop\\EventItemDrop.ini"));

	for (int i = 0; i < 4; i++)
	{
		char szKey[32];
		sprintf(szKey, "MonsterTypeLevel%d", i + 1);
		this->data.common.NewYearMonsterType[i] = GetPrivateProfileInt("EventItemDrop", szKey, 759 + i, this->GetPath("\\Items\\Drop\\EventItemDrop.ini"));
	}

	this->data.common.CheckValidItem = ReadCommon.ReadInt("General", "CheckValidItem", 1);

	this->data.common.XMasSantaMinReset = ReadCommon.ReadInt("SantaVillage", "SantaClauseMinReset", 0);
	this->data.common.XMasSantaFirstPrizeMaxCount = ReadCommon.ReadInt("SantaVillage", "SantaClause1stPrizeMaxVisit", 1);
	this->data.common.XMasSantaSecondPrizeMaxCount = ReadCommon.ReadInt("SantaVillage", "SantaClause2ndPrizeMaxVisit", 3);

	this->mix.SocketWeaponMaxRate = ReadChaosBox.ReadInt("SocketWeapon", "SocketWeaponMixMaxRate", 40);
	this->mix.SocketWeaponRequireMoney = ReadChaosBox.ReadInt("SocketWeapon", "SocketWeaponMixRequireMoney", 1000000);


	this->data.common.GuildCreate = ReadCommon.ReadInt("Guilds", "GuildCreate", 1);
	this->data.common.GuildDestroy = ReadCommon.ReadInt("Guilds", "GuildDestroy", 1);
	this->data.common.GuildCreateLevel = ReadCommon.ReadInt("Guilds", "GuildCreateLevel", 150);
	this->data.common.CastleGuildDestroyLimit = ReadCommon.ReadInt("Guilds", "CastleOwnerGuildDestroyLimit", 1);
	this->data.common.AllianceMinGuildMember = ReadCommon.ReadInt("Guilds", "AllianceMinGuildMember", 20);
	this->data.common.AllianceMaxGuilds = ReadCommon.ReadInt("Guilds", "AllianceMaxGuilds", 5);
	this->data.common.MaxGuildMember = ReadCommon.ReadInt("Guilds", "MaxGuildMember", 80);

	// guild buff (dump g_ConfigRead 14135D4D9..14135D4F0): [GuildBuff] Enable / AddDefense / AddCriticalDamage / AddExcellentDamage /
	// AddPvPDamage / AddMaxLife / AddExp, every default 0 (emulated ReadConfig 140375070 with the IGC license features on)
	this->data.common.guildbuff.bEnable = ReadCommon.ReadInt("GuildBuff", "Enable", 0) != 0;
	this->data.common.guildbuff.iAddDefense = ReadCommon.ReadInt("GuildBuff", "AddDefense", 0);
	this->data.common.guildbuff.iAddCriticalDamage = ReadCommon.ReadInt("GuildBuff", "AddCriticalDamage", 0);
	this->data.common.guildbuff.iAddExcellentDamage = ReadCommon.ReadInt("GuildBuff", "AddExcellentDamage", 0);
	this->data.common.guildbuff.iAddPvPDamage = ReadCommon.ReadInt("GuildBuff", "AddPvPDamage", 0);
	this->data.common.guildbuff.iAddMaxLife = ReadCommon.ReadInt("GuildBuff", "AddMaxLife", 0);
	this->data.common.guildbuff.iAddExp = ReadCommon.ReadInt("GuildBuff", "AddExp", 0);

	// PRIVATE CONFIG, DO NOT ADD IT IN PUBLIC RELEASE
	this->data.common.FreeWarehouse = ReadCommon.ReadInt("Warehouse", "FreeWarehouse", 0);	// S22 section (dump +0x359)

	this->data.common.EventInventoryOpen = ReadCommon.ReadInt("EventInventory", "IsEventInventoryOpen", 0);
	this->data.common.EventEndDate.wYear = ReadCommon.ReadInt("EventInventory", "EventEndYear", 0);
	this->data.common.EventEndDate.wMonth = ReadCommon.ReadInt("EventInventory", "EventEndMonth", 0);
	this->data.common.EventEndDate.wDay = ReadCommon.ReadInt("EventInventory", "EventEndDay", 0);
	this->data.common.EventEndDate.wHour = ReadCommon.ReadInt("EventInventory", "EventEndHour", 0);
	this->data.common.EventEndDate.wMinute = ReadCommon.ReadInt("EventInventory", "EventEndMinute", 0);

	g_CMuRummyMng.LoadPreFixData(this->GetPath("\\Events\\MiniGames\\MuRummy.ini"));
	
	this->data.common.PetEventBookMoonRabbitSpawnRate = ReadCommon.ReadInt("EggEvent", "MoonRabbitSpawnRateFromBook", 3000);
	this->data.common.PetEventBookLuckyBagSpawnRate = ReadCommon.ReadInt("EggEvent", "PouchBlessingSpawnRateFromBook", 3000);
	this->data.common.PetEventBookFireFlameSpawnRate = ReadCommon.ReadInt("EggEvent", "FireFlameSpawnRateFromBook", 3000);
	this->data.common.PetEventBookGoldGoblinSpawnRate = ReadCommon.ReadInt("EggEvent", "GoldGoblinSpawnRateFromBook", 1000);

	// dump CRestoreSoldItem 1419A4320 (loader 14047B630): the copy the restore code uses, PriceMultipler as an int
	// (strtol, "110.0" = 110) added on top of the price, expiry capped at one year (ReadConfig keeps another unused copy)
	this->data.common.CancelItemSaleEnable = IniReadBool(ReadCommon, "CancelItemSale", "IsCancelItemSale", true);	// GetBoolValue (14047B630)
	this->data.common.CancelItemSaleMultipler = ReadCommon.ReadInt("CancelItemSale", "PriceMultipler", 10);
	this->data.common.CancelItemSaleExpiryTime = ReadCommon.ReadInt("CancelItemSale", "ItemExpiryTime", 86340);

	if (this->data.common.CancelItemSaleExpiryTime > 31556926)
	{
		this->data.common.CancelItemSaleExpiryTime = 31556926;
	}

	this->data.common.BossKillMessage = ReadCommon.ReadInt("General", "BossMonsterKillNotice", 0);
	this->data.common.BossKillRewardUserType = ReadCommon.ReadInt("General", "BossKillRewardUserType", 1);
	this->data.common.PartyExpScrollBaseAddExp = ReadCommon.ReadInt("General", "PartyExpScrollBaseAddExp", 30);
	this->ReadCommonS22Keys(ReadCommon);
	
	
	this->ReadPetSettings();
	this->ReadOffTradeConfig();
	g_PersonalStore.LoadConfig(this->GetCommonPath());
	this->ReadCalcCharacter();
	this->ReadPKSettings();
	this->ReadFlagItemOption();
	this->ReadPluginSettings();

	this->itemPrices.btItemSellPriceDivisor = ReadItemPrices.ReadInt("Value", "ItemSellPriceDivisor", 3);
	this->itemPrices.iJewelOfBlessPrice = ReadItemPrices.ReadInt("Value", "JewelOfBlessPrice", 9000000);
	this->itemPrices.iJewelOfSoulPrice = ReadItemPrices.ReadInt("Value", "JewelOfSoulPrice", 6000000);
	this->itemPrices.iJewelOfChaosPrice = ReadItemPrices.ReadInt("Value", "JewelOfChaosPrice", 810000);
	this->itemPrices.iJewelOfLifePrice = ReadItemPrices.ReadInt("Value", "JewelOfLifePrice", 45000000);
	this->itemPrices.iJewelOfCreationPrice = ReadItemPrices.ReadInt("Value", "JewelOfCreationPrice", 32000000);
	this->itemPrices.iCrestOfMonarchPrice = ReadItemPrices.ReadInt("Value", "CrestOfMonarchPrice", 800000);
	this->itemPrices.iLochFeatherPrice = ReadItemPrices.ReadInt("Value", "LochFeatherPrice", 900000);
	this->itemPrices.iJewelOfGuardianPrice = ReadItemPrices.ReadInt("Value", "JewelOfGuardianPrice", 60000000);
	this->itemPrices.iWereRabbitEggPrice = ReadItemPrices.ReadInt("Value", "WereRabbitEggPrice", 3000000);
	this->itemPrices.iAngelPrice = ReadItemPrices.ReadInt("Value","GuardianAngelPrice", 200000);
	this->itemPrices.iImpPrice = ReadItemPrices.ReadInt("Value","ImpPrice", 200000);
	this->itemPrices.iUniriaPrice = ReadItemPrices.ReadInt("Value","UniriaPrice", 100000);
	this->itemPrices.iDinorantPrice = ReadItemPrices.ReadInt("Value","DinorantPrice", 1000000);
	this->itemPrices.iInvisiblityCloakPrice = ReadItemPrices.ReadInt("Value","InvisibilityCloakPrice", 800000);
	this->itemPrices.iMoonstonePendantPrice = ReadItemPrices.ReadInt("Value","MoonStonePendantPrice", 1000000);
	// keys of the virtualized ReadConfig 140375070 (emulated): g_ConfigRead +0x3000 / +0x3004 and the 8 floats from +0x3008
	this->itemPrices.iElementalRuneBuyPrice = ReadItemPrices.ReadInt("Value", "ElementalRuneBuyPrice", 80000000);
	this->itemPrices.iElementalRuneSellPrice = ReadItemPrices.ReadInt("Value", "ElementalRuneSellPrice", 1000);

	for (int i = 0; i < 8; i++)
	{
		char szKey[32];
		sprintf_s(szKey, sizeof(szKey), "ValueMultiplier_%d", i);	// string 140A0C180
		this->itemPrices.fValueMultiplier[i] = ReadItemPrices.ReadFloat("ItemOption", szKey, 0.0f);
	}

	

	// private config
	this->data.common.joinmuIsDecreaseAllow = ReadCommon.ReadInt("joinmu", "IsDecreaseArrow", 1);
	this->data.common.joinmuFruitRequireUnWearItem = ReadCommon.ReadInt("joinmu", "IsRequireUnWearItemToFruit", 1);
	this->data.common.joinmuDropItemUnderCharacter[0] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterDW", 0);
	this->data.common.joinmuDropItemUnderCharacter[1] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterDK", 0);
	this->data.common.joinmuDropItemUnderCharacter[2] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterElf", 0);
	this->data.common.joinmuDropItemUnderCharacter[3] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterMG", 0);
	this->data.common.joinmuDropItemUnderCharacter[4] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterDL", 0);
	this->data.common.joinmuDropItemUnderCharacter[5] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterSU", 0);
	this->data.common.joinmuDropItemUnderCharacter[6] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterRF", 0);
	this->data.common.joinmuDropItemUnderCharacter[7] = ReadCommon.ReadInt("joinmu", "IsDropItemUnderCharacterGL", 0);
	this->data.common.joinmuDurabilityDownDisable = ReadCommon.ReadInt("General", "IsDisableDurabilityDec", 0);	// S22 section (dump +0x426)
	this->data.common.joinmuSellPriceZero = ReadCommon.ReadInt("Custom", "IsItemPrice0", 0);	// S22 section (dump +0x4B1)
	// g_ConfigRead+0x520 (used by MasterLevelUp 140527EFA): [Custom] MasterLevelUpNormalPoint, default 0 (emulated ReadConfig 140375070)
	this->data.common.MasterLevelUpNormalPoint = ReadCommon.ReadInt("Custom", "MasterLevelUpNormalPoint", 0) != 0;
	// [Custom] CloseGameDelayTime (+0x578) / DropMonsterBagUnderChar (+0x4B2) / PostGPReward (+0x51C) and [EventTimerCMD] colors (+0x504),
	// emulated ReadConfig 140375070
	this->data.common.CloseGameDelayTime = ReadCommon.ReadInt("Custom", "CloseGameDelayTime", 6);
	this->data.common.EnabledMuunTradePStore = ReadCommon.ReadInt("Custom", "EnabledMuunTradePStore", 0);	// +0x524
	this->data.common.CSFakeOnlineMod = ReadCommon.ReadInt("Custom", "CSFakeOnlineMod", 0) != 0;	// +0x4DD / +0x4E0
	this->data.common.CSFakeOnlineDivisor = ReadCommon.ReadInt("Custom", "CSFakeOnlineDivisor", 1);

	if (this->data.common.CSFakeOnlineDivisor < 1)
	{
		this->data.common.CSFakeOnlineDivisor = 1;
	}
	this->data.common.DropMonsterBagUnderChar = ReadCommon.ReadInt("Custom", "DropMonsterBagUnderChar", 0) != 0;
	this->data.common.PostGPReward = ReadCommon.ReadInt("Custom", "PostGPReward", 0);
	this->data.common.btEventTimerMessageRGB[0] = ReadCommon.ReadInt("EventTimerCMD", "EventTimerMessageRed", 140);
	this->data.common.btEventTimerMessageRGB[1] = ReadCommon.ReadInt("EventTimerCMD", "EventTimerMessageGreen", 190);
	this->data.common.btEventTimerMessageRGB[2] = ReadCommon.ReadInt("EventTimerCMD", "EventTimerMessageBlue", 195);
	// [Custom] MaxMonStatGain (+0x530) / MonStatRed / Green / Blue (+0x534..536), emulated ReadConfig 140375070
	this->data.common.MaxMonStatGain = ReadCommon.ReadInt("Custom", "MaxMonStatGain", 2000);
	this->data.common.btMonStatRGB[0] = ReadCommon.ReadInt("Custom", "MonStatRed", 255);
	this->data.common.btMonStatRGB[1] = ReadCommon.ReadInt("Custom", "MonStatGreen", 255);
	this->data.common.btMonStatRGB[2] = ReadCommon.ReadInt("Custom", "MonStatBlue", 255);
	// [Custom] GensKillFirework / GensKillNotice (+0x4A0 / 4A1) and PVPExpSteal (+0x4FC), emulated ReadConfig 140375070
	this->data.common.GensKillFirework = ReadCommon.ReadInt("Custom", "GensKillFirework", 0) != 0;
	this->data.common.GensKillNotice = ReadCommon.ReadInt("Custom", "GensKillNotice", 0) != 0;
	this->data.common.PVPExpSteal = ReadCommon.ReadInt("Custom", "PVPExpSteal", 0);
	this->data.common.IsmrDoc = ReadCommon.ReadInt("Custom", "IsmrDoc", 0) != 0;	// +0x4E4 / 4E8 / 4EC, emulated ReadConfig
	this->data.common.IsKKSA = ReadCommon.ReadInt("Custom", "IsKKSA", 0);
	this->data.common.KKSAComboMod = ReadCommon.ReadInt("Custom", "KKSAComboMod", 0);
	this->data.common.IsKimgyeson = ReadCommon.ReadInt("Custom", "IsKimgyeson", 0);	// +0x4F0 / 4F4 / 4F8, emulated ReadConfig
	this->data.common.PVPMinReward = ReadCommon.ReadInt("Custom", "PVPMinReward", 100);
	this->data.common.PVPMaxReward = ReadCommon.ReadInt("Custom", "PVPMaxReward", 1000);
	// [Custom] gens PvP protection (+0x4A2..+0x4AC, emulated ReadConfig 140375070)
	this->data.common.GensPvPProtection = ReadCommon.ReadInt("Custom", "GensPvPProtection", 0) != 0;
	this->data.common.GensPvPProtectionTime = ReadCommon.ReadInt("Custom", "GensPvPProtectionTime", 60);
	this->data.common.GensPvPProtectionBanTime = ReadCommon.ReadInt("Custom", "GensPvPProtectionBanTime", 3600);
	this->data.common.GensPvPProtectionContributionReduction = ReadCommon.ReadInt("Custom", "GensPvPProtectionContributionReduction", 20);
	// [General] BlockPartySameIP (+0x53C) / AllowSplitCashShopItems (+0x2FC), default 0 (emulated ReadConfig 140375070)
	this->data.common.BlockPartySameIP = ReadCommon.ReadInt("General", "BlockPartySameIP", 0) != 0;
	this->data.common.AllowSplitCashShopItems = ReadCommon.ReadInt("General", "AllowSplitCashShopItems", 0) != 0;
	// g_ConfigRead+0x540: [Custom] Keep4thResetAddStats, default 0 (emulated ReadConfig 140375070)
	this->data.common.Keep4thResetAddStats = ReadCommon.ReadInt("Custom", "Keep4thResetAddStats", 0) != 0;
	// g_ConfigRead+0x502: [Custom] IsMasterExpPotionLevelUp, default 0 (emulated ReadConfig 140375070)
	this->data.common.IsMasterExpPotionLevelUp = ReadCommon.ReadInt("Custom", "IsMasterExpPotionLevelUp", 0) != 0;
	this->data.common.joinmuRemoveItemSellDropRestriction = ReadCommon.ReadInt("joinmu", "RemoveItemSellDropRestriction", 0);

	g_ChangeCmd.LoadFile(this->GetPath("JoinMu_ChangeCommand.xml"));
	g_ChangeCmd.LoadZiZiFile(this->GetPath("ZiZi_ChangeCommand.xml"));	// dump 14032DF60
	g_UpgradeCmd.LoadFile(this->GetPath("JoinMu_UpgradeCommand.xml"));
}

void CConfigread::ReadPetSettings()
{
	CIniReader ReadPet(this->GetPath("PetSettings.ini"));

	pet.GoldFenrirAttackRise = ReadPet.ReadInt("Pet", "GoldFenrirAttackRise", 33);
	pet.GoldFenrirDefenseRise = ReadPet.ReadInt("Pet", "GoldFenrirDefRise", 10);

	pet.RedFenrirAddExp = ReadPet.ReadInt("Pet", "RedFenrirAddExpPercent", 0);
	pet.BlueFenrirAddExp = ReadPet.ReadInt("Pet", "BlueFenrirAddExpPercent", 0);
	pet.BlackFenrirAddExp = ReadPet.ReadInt("Pet", "BlackFenrirAddExpPercent", 0);
	pet.GoldFenrirAddExp = ReadPet.ReadInt("Pet", "GoldFenrirAddExpPercent", 0);
	pet.PetRideDelay = ReadPet.ReadInt("Pet", "PetRideDelay", 0);
	pet.UseMountWithGuardian = ReadPet.ReadInt("Pet", "UseMountWithGuardian", 0) != 0;

	pet.WizardRingAddDamage = ReadPet.ReadInt("Ring", "WizardRingAddDamagePercent", 10);
	pet.WizardRingAddMagicDamage = ReadPet.ReadInt("Ring", "WizardRingAddMagicDamagePercent", 10);
	pet.WizardRingAddAttackSpeed = ReadPet.ReadInt("Ring", "WizardRingAddAttackSpeed", 10);

	pet.LethalRingAddDamage = ReadPet.ReadInt("Ring", "LethalRingAddDamagePercent", 15);
	pet.LethalRingAddMagicDamage = ReadPet.ReadInt("Ring", "LethalRingAddMagicDamagePercent", 15);
	pet.LethalRingAddAttackSpeed = ReadPet.ReadInt("Ring", "LethalRingAddAttackSpeed", 10);

	pet.UnicornAddDefense = ReadPet.ReadInt("Pet", "UnicornAddDefenseValue", 50);

	pet.EliteSkeletonPetAddDamage = ReadPet.ReadInt("Pet", "EliteSkeletonPetAddDamagePercent", 20);
	pet.EliteSkeletonPetAddAttackSpeed = ReadPet.ReadInt("Pet", "EliteSkeletonPetAddAttackSpeed", 10);

	pet.EliteSkeletonRingAddDefense = ReadPet.ReadInt("Ring", "EliteSkeletonRingAddDefensePercent", 10);

	pet.ChristmasRingAddDamage = ReadPet.ReadInt("Ring", "ChristmasRingAddDamageValue", 20);
	pet.ChristmasRingAddMagicDamage = ReadPet.ReadInt("Ring", "ChristmasRingAddMagicDamageValue", 20);

	pet.PandaRingAddDamage = ReadPet.ReadInt("Ring", "PandaRingAddDamageValue", 30);
	pet.BrownPandaRingAddDamage = ReadPet.ReadInt("Ring", "BrownPandaRingAddDamageValue", 30);
	pet.PinkPandaRingAddDamage = ReadPet.ReadInt("Ring", "PinkPandaRingAddDamageValue", 30);

	pet.SkeletonRingAddDamage = ReadPet.ReadInt("Ring", "SkeletonRingAddDamageValue", 40);

	pet.RobotKnightRingAddDefense = ReadPet.ReadInt("Ring", "RobotKnightRingAddDefenseValue", 10);
	pet.RobotKnightRingAddDamage = ReadPet.ReadInt("Ring", "RobotKnightRingAddDamageValue", 30);

	pet.MiniRobotRingAddAttackSpeed = ReadPet.ReadInt("Ring", "MiniRobotRingAddAttackSpeed", 7);
	pet.MiniRobotRingAddDamage = ReadPet.ReadInt("Ring", "MiniRobotRingAddDamageValue", 30);

	pet.MageRingAddDamage = ReadPet.ReadInt("Ring", "MageRingAddDamageValue", 40);

	pet.DecorationRingAddDamage = ReadPet.ReadInt("Ring", "DecorationRingAddDamagePercent", 10);
	pet.DecorationRingAddAttackSpeed = ReadPet.ReadInt("Ring", "DecorationRingAddAttackSpeed", 10);

	pet.BlessedDecorationRingAddDamage = ReadPet.ReadInt("Ring", "BlessedDecorationRingAddDamagePercent", 15);
	pet.BlessedDecorationRingAddAttackSpeed = ReadPet.ReadInt("Ring", "BlessedDecorationRingAddAttackSpeed", 10);

	pet.DSFRingAddDamage = ReadPet.ReadInt("Ring", "DarkTransformRingAddDamageValue", 70);
	pet.DSFRingAddAttackSpeed = ReadPet.ReadInt("Ring", "DarkTransformRingAddAttackSpeed", 10);
	pet.DSFRingAddDefense = ReadPet.ReadInt("Ring", "DarkTransformRingAddDefenseValue", 50);
	pet.DSFRingAddHP = ReadPet.ReadInt("Ring", "DarkTransformRingAddLifeValue", 50);

	pet.AngelAddHP = ReadPet.ReadInt("Pet", "GuardianAngelAddLifeValue", 50);	// S22 PetSettings.ini: Angel (13,0)
	pet.AngelAddDefense = ReadPet.ReadInt("Pet", "GuardianAngelDamageAbsorbPercent", 20);

	pet.SatanAddDamage = ReadPet.ReadInt("Pet", "SatanAddDamagePercent", 30);

	pet.DemonAddDamage = ReadPet.ReadInt("Pet", "DemonAddDamagePercent", 40);
	pet.DemonAddAttackSpeed = ReadPet.ReadInt("Pet", "DemonAddAttackSpeed", 10);

	pet.SafeGuardAddHP = ReadPet.ReadInt("Pet", "GuardianSpiritAddLifeValue", 50);	// S22: Spirit of Guardian (13,65)
	pet.SafeGuardAddDefense = ReadPet.ReadInt("Pet", "GuardianSpiritDamageAbsorbPercent", 30);

	pet.PandaPetAddDefense = ReadPet.ReadInt("Pet", "PandaPetAddDefenseValue", 50);

	// [Pet] DurDownDisable_* (dump 14135EB24..14135EB32, gObjInvenPetDamage 14069ECE0 / CDarkSpirit::Attack / helpers)
	static const char * s_szDurDownPet[MAX_DAMAGE_OFF_PET] = { "Angel", "Satan", "Uniria", "Dinorant", "DarkHorse", "DarkRaven", "Fenrir",
		"Demon", "SpiritAngel", "Rudolf", "Panda", "Unicorn", "Skeleton", "Muun", "Guardian" };

	for (int i = 0; i < MAX_DAMAGE_OFF_PET; i++)
	{
		char szKey[64];
		sprintf(szKey, "DurDownDisable_%s", s_szDurDownPet[i]);
		pet.DamageDisableForPet[i] = ReadPet.ReadInt("Pet", szKey, 0) != 0;
	}

	// fenrir tables by CItem::GetFenrirType (0 no option, 1 NewOption 1, 2 NewOption 2, 3 NewOption 4). Emulated loader: the tables
	// (+0x1B20 durability, +0x1B28 repair, +0x1B30 exp) are read Red, Blue, Black, Gold, so the option 1 (black) fenrir uses the
	// Blue* keys and the option 2 (blue) one the Black* keys (getters 1406BA7C0 / 1406BA840 / 1406BA740), as the dump
	static const char * s_szFenrir[4] = { "Red", "Blue", "Black", "Gold" };
	static const int s_iFenrirDur[4] = { 2000, 3000, 4000, 5000 };
	static const int s_iFenrirRepair[4] = { 6000, 6000, 6000, 6000 };

	for (int i = 0; i < 4; i++)
	{
		char szKey[64];
		sprintf(szKey, "%sFenrirDurabilityRate", s_szFenrir[i]);
		pet.FenrirDurabilityRate[i] = ReadPet.ReadInt("Pet", szKey, s_iFenrirDur[i]);
		sprintf(szKey, "%sFenrirRepairRate", s_szFenrir[i]);
		pet.FenrirRepairRate[i] = ReadPet.ReadInt("Pet", szKey, s_iFenrirRepair[i]);
	}

	pet.GoldFenrirDurabilityRate = pet.FenrirDurabilityRate[3];
	pet.BlackFenrirIncDmg = ReadPet.ReadInt("Pet", "BlackFenrirIncDmg", 10);
	pet.BlueFenrirDecDmg = ReadPet.ReadInt("Pet", "BlueFenrirDecDmg", 10);
	pet.FenrirStaticRepairValue = ReadPet.ReadInt("Pet", "FenrirsStaticRepairValue", 50);
	pet.FenrirRandomRepairValue = ReadPet.ReadInt("Pet", "FenrirsRandomRepairValue", 150);

	if (pet.FenrirRandomRepairValue == 0)	// fix: rand() % 0 in the dump (14069D7C0) when the key is 0
	{
		pet.FenrirRandomRepairValue = 1;
	}

	pet.GuardianDurabilityRate = ReadPet.ReadInt("Pet", "GuardianDurabilityRate", 2500);
	pet.EliteSkeletonPetAddExp = ReadPet.ReadInt("Pet", "EliteSkeletonPetAddExpPercent", 30);
	pet.PandaPetAddExp = ReadPet.ReadInt("Pet", "PandaPetAddExpPercent", 50);
	pet.PetWithTransformRingAddExp = ReadPet.ReadInt("Pet", "PetWithTransformRingAddExpPercent", 50);
	pet.PetWithPinkPandaRingAddExp = ReadPet.ReadInt("Pet", "PetWithPinkPandaRingAddExp", 65);
	pet.DinorantDamageIncrease = ReadPet.ReadInt("Pet", "DinorantDamageIncreasePercent", 15);
	pet.DinorantDamageAbsorb = ReadPet.ReadInt("Pet", "DinorantDamageAbsorbPercent", 10);
	pet.DinorantAdditionalDamageAbsorb = ReadPet.ReadInt("Pet", "DinorantAdditionalDamageAbsorbPercent", 5);
	pet.DinorantAttackSpeedIncrease = ReadPet.ReadInt("Pet", "DinorantAttackSpeedIncreaseValue", 5);
	pet.DinorantMaxAGIncrease = ReadPet.ReadInt("Pet", "DinorantMaxAGIncreaseValue", 50);
	pet.AllowRavenAttackElementalMonsters = ReadPet.ReadInt("Pet", "AllowRavenAttackElementalMonsters", 1) != 0;

	pet.DLPetsExpMultiplier = ReadPet.ReadFloat("DLPets", "PetsExpMultiplier", 1.0f);
	pet.DarkHorseAndDarkRavenExp = ReadPet.ReadFloat("DLPets", "DarkHorseAndDarkRavenExpPercent", 10.0f);
	pet.DarkHorseExp = ReadPet.ReadFloat("DLPets", "DarkHorseExpPercent", 20.0f);
	pet.DarkRavenExp = ReadPet.ReadFloat("DLPets", "DarkRavenExpPercent", 20.0f);
	pet.DivineHorseAndDivineSpiritExp = ReadPet.ReadFloat("DLPets", "DivineHorseAndDivineSpiritExpPercent", 5.0f);
	pet.DivineHorseExp = ReadPet.ReadFloat("DLPets", "DivineHorseExpPercent", 10.0f);
	pet.DivineSpiritExp = ReadPet.ReadFloat("DLPets", "DivineSpiritExpPercent", 10.0f);

	pet.GloryRingAddDamage = ReadPet.ReadInt("Ring", "GloryRingAddDamagePercent", 10);
	pet.GloryRingAddMagicDamage = ReadPet.ReadInt("Ring", "GloryRingAddMagicDamagePercent", 10);
	pet.GloryRingAddAttackSpeed = ReadPet.ReadInt("Ring", "GloryRingAddAttackSpeed", 10);
	pet.BrownPandaRingAddExp = ReadPet.ReadInt("Ring", "BrownPandaRingAddExpPercent", 30);
	pet.PinkPandaRingAddExp = ReadPet.ReadInt("Ring", "PinkPandaRingAddExpPercent", 50);
	pet.DarkTransformRingDurRepairValue = ReadPet.ReadInt("Ring", "DarkTransformRingDurRepairValue", 50);
}

// S22 IGC.GameServer_R_dump.exe sub_14037D460, rates 14037D7D5..14037D9B4.
// ReadDouble sub_1402DB010 is converted to float at the native stores; use the existing SDK float INI reader.
void CConfigread::ReadCalcCharacter()
{
	CIniReader ReadCalChar(this->GetPath("CalcCharacter.ini"));

	this->calc.NotAddMasterLevelToLevel = ReadCalChar.ReadInt("General", "NotAddMasterLevelToLevel", 0) != 0;
	this->calc.SteelArmorLimitByDefense = ReadCalChar.ReadInt("General", "SteelArmorLimitByDefense", 1) != 0; // dump 14037D460

	this->calc.DarkHorseDamageMultiplier = ReadCalChar.ReadFloat("DLPets", "DarkHorseDamageMultiplier", 100.0);
	this->calc.DarkRavenDamageMultiplier = ReadCalChar.ReadFloat("DLPets", "DarkRavenDamageMultiplier", 100.0);

	// keys of the emulated ReadConfig 140375070 (g_ConfigRead +0x2DD0..+0x2DDE)
	this->calc.MaxExcellentDamageRate = ReadCalChar.ReadInt("OptionLimit", "MaxExcellentDamageRate", 70);
	this->calc.MaxCriticalDamageRate = ReadCalChar.ReadInt("OptionLimit", "MaxCriticalDamageRate", 80);
	this->calc.MaxDamageDecreaseRate = ReadCalChar.ReadInt("OptionLimit", "MaxDamageDecreaseRate", 60);
	this->calc.ReflectDamage = ReadCalChar.ReadInt("OptionLimit", "MaxDamageReflectRate", 70); // S22 key (dump 14037D460)
	this->calc.MaxShieldProtectionIncreaseRate = ReadCalChar.ReadInt("OptionLimit", "MaxShieldProtectionIncreaseRate", 1800);
	this->calc.ExcDefenseSuccessRateAffectsPvP = ReadCalChar.ReadInt("Options", "ExcDefenseSuccessRateAffectsPvP", 0) != 0;
	// dump 14037D460: the bool keys with GetBoolValue 1402DB0F0; EnableLevelBasedDmg and UseOnPvM / UseOnPvP default to true
	this->calc.DisableKnockBack = IniReadBool(ReadCalChar, "Custom", "DisableKnockBack", false);
	this->calc.DisableKnockBackPVE = IniReadBool(ReadCalChar, "Custom", "DisableKnockBackPVE", false);
	this->calc.EnableLevelBasedDmg = IniReadBool(ReadCalChar, "General", "EnableLevelBasedDmg", true);
	this->calc.ReduceDefenseFromFullDamage = IniReadBool(ReadCalChar, "General", "ReduceDefenseFromFullDamage", false);
	this->calc.ExtraDamageUseOnPvM = IniReadBool(ReadCalChar, "ExtraDamage", "UseOnPvM", true);
	this->calc.ExtraDamageUseOnPvP = IniReadBool(ReadCalChar, "ExtraDamage", "UseOnPvP", true);
	this->calc.MaxDoubleDamageRate = ReadCalChar.ReadInt("OptionLimit", "MaxDoubleDamageRate", 100);
	this->calc.MaxTripleDamageRate = ReadCalChar.ReadInt("OptionLimit", "MaxTripleDamageRate", 100);

	// S22: every per-class key uses the short class name (GetCharacterClassName(i, true)), 16 classes
	char szTemp[128];

	for (int i = 0; i < MAX_TYPE_PLAYER; i++)
	{
		for (int j = 0; j < MAX_TYPE_PLAYER; j++)
		{
			sprintf(szTemp, "%sTo%s_PvPDamageRate", GetCharacterClassName(i, true), GetCharacterClassName(j, true));

			this->calc.PvPDamageRate[i][j] = ReadCalChar.ReadFloat("PvPDamage", szTemp, 100.0f);
			this->calc.ElementalPvPDamageRate[i][j] = ReadCalChar.ReadFloat("Elemental", szTemp, 100.0f);
			this->calc.PvPDamageRate_DarkSpirit[i][j] = ReadCalChar.ReadFloat("DarkSpirit", szTemp, 100.0f);
			this->calc.PvPDamageRate_Combo[i][j] = ReadCalChar.ReadFloat("ComboDamage", szTemp, 100.0f);
		}
	}

	for (int i = 0; i < MAX_TYPE_PLAYER; i++)
	{
		sprintf(szTemp, "%sDamageStuckRate", GetCharacterClassName(i, true));
		this->calc.DamageStuckRate[i] = ReadCalChar.ReadInt("PvPDamage", szTemp, 25); // emulated ReadConfig, default 25
	}

	for (int i = 0; i < MAX_TYPE_PLAYER; i++)
	{
		sprintf(szTemp, "%sPvMDamageRate", GetCharacterClassName(i, true));
		this->calc.PvMDamageRate[i] = ReadCalChar.ReadFloat("PvMDamage", szTemp, 100.0f);
		this->calc.ElementalPvMDamageRate[i] = ReadCalChar.ReadFloat("Elemental", szTemp, 100.0f);

		sprintf(szTemp, "%sDamageDevideToSD", GetCharacterClassName(i, true));
		this->calc.DamageDevideToSD[i] = ReadCalChar.ReadInt("ShieldGage", szTemp, 90);
		sprintf(szTemp, "%sSuccessAttackRateOption", GetCharacterClassName(i, true));
		this->calc.SuccessAttackRateOption[i] = ReadCalChar.ReadFloat("ShieldGage", szTemp, 20000.0); // CalcCharacter.ini default 20000 (MissCheckPvP divides by 10000)
		sprintf(szTemp, "%sLevelUp3rdTreePoint", GetCharacterClassName(i, true));
		this->calc.LevelUp3rdTreePoint[i] = ReadCalChar.ReadInt("General", szTemp, 1);
		sprintf(szTemp, "%sLevelUp4thTreePoint", GetCharacterClassName(i, true));
		this->calc.LevelUp4thTreePoint[i] = ReadCalChar.ReadInt("General", szTemp, 1);
		sprintf(szTemp, "%sLevelUpPoint", GetCharacterClassName(i, true));
		this->calc.LevelUpPoint[i] = ReadCalChar.ReadInt("General", szTemp, 5);
		sprintf(szTemp, "%sMaxAttackSpeed", GetCharacterClassName(i, true));
		this->calc.MaxAttackSpeed[i] = ReadCalChar.ReadInt("General", szTemp, 500); // dump default 0x1F4
		sprintf(szTemp, "%sShieldGageConstA", GetCharacterClassName(i, true));
		this->calc.ShieldGageConstA[i] = ReadCalChar.ReadInt("ShieldGage", szTemp, 12);
		sprintf(szTemp, "%sShieldGageConstB", GetCharacterClassName(i, true));
		this->calc.ShieldGageConstB[i] = ReadCalChar.ReadInt("ShieldGage", szTemp, 30);
	}

	this->calc.PvMDamageRate_DarkSpirit = ReadCalChar.ReadFloat("DarkSpirit", "PvMDamageRate", 100.0f);
	this->calc.PvMDamageRate_Combo = ReadCalChar.ReadFloat("ComboDamage", "PvMDamageRate", 100.0f);

	this->calc.MaximumDamageDec = ReadCalChar.ReadInt("PvPDamage", "MaximumDamageDec", 100);
	this->calc.ElementalDamageAffectSDOnly = ReadCalChar.ReadInt("Elemental", "ElementalDmgAffectSDOnly", 1);
	this->calc.RadianceParalyzeCooldown = ReadCalChar.ReadInt("Elemental", "RadianceParalyzeCooldown", 60); // dump 14037D460
	this->calc.RadianceBastionCooldown = ReadCalChar.ReadInt("Elemental", "RadianceBastionCooldown", 120);
	this->calc.RadianceBleedingCooldown = ReadCalChar.ReadInt("Elemental", "RadianceBleedingCooldown", 60);
	this->calc.RadianceBindingCooldown = ReadCalChar.ReadInt("Elemental", "RadianceBindingCooldown", 60);
	this->calc.RadianceBlindCooldown = ReadCalChar.ReadInt("Elemental", "RadianceBlindCooldown", 60);
	this->calc.RadiancePunishCooldown = ReadCalChar.ReadInt("Elemental", "RadiancePunishCooldown", 0);
	this->calc.PentagramPunishPvP = ReadCalChar.ReadInt("Elemental", "PentagramPunishPvP", 1) != 0;
	this->calc.PentagramPunishPvM = ReadCalChar.ReadInt("Elemental", "PentagramPunishPvM", 1) != 0;
	this->calc.PunishMaxDamagePvP = ReadCalChar.ReadInt("Elemental", "PunishMaxDamagePvP", 200000); // emulated ReadConfig defaults
	this->calc.PunishMaxDamagePvM = ReadCalChar.ReadInt("Elemental", "PunishMaxDamagePvM", 200000);

	this->calc.MaxDamageCap = ReadCalChar.ReadInt("General", "MaxDamageCap", 2000000000); // dump 14037D460

	if (this->calc.MaxDamageCap > 2000000000)
	{
		this->calc.MaxDamageCap = 2000000000;
	}

	this->calc.ErrtelRank45OptionDecimal = IniReadBool(ReadCalChar, "Custom", "ErrtelRank45OptionDecimal", false);
	this->calc.WCoinPerLevel = ReadCalChar.ReadInt("Custom", "WCoinPerLevel", 0); // dump 14037EF18 (CoinMng coin 0 on every level up)
	this->calc.GPPerLevel = ReadCalChar.ReadInt("Custom", "GPPerLevel", 0);		  // coin 1
	this->calc.WCoinPerML = ReadCalChar.ReadInt("Custom", "WCoinPerML", 0);		  // on every master level up
	this->calc.GPPerML = ReadCalChar.ReadInt("Custom", "GPPerML", 0);
	this->calc.RuudPerLevel = ReadCalChar.ReadInt("Custom", "RuudPerLevel", 0);
	this->calc.RuudPerML = ReadCalChar.ReadInt("Custom", "RuudPerML", 0);

	{
		// S22 IGC.GameServer_R_dump.exe sub_14037D460 (14037DBE5..14037EA9D): the damage rates default to 100 (r9d 0x64, the values of
		// the shipped CalcCharacter.ini are not the defaults), the defense rates to the table below
		static const char* s_Element[6] = {"Fire", "Water", "Earth", "Wind", "Darkness", "NoElement"};
		static const WORD s_Def[5][5] = {{100, 95, 95, 105, 110}, {110, 100, 90, 95, 105}, {105, 110, 100, 90, 95}, {95, 105, 110, 100, 90}, {90, 95, 105, 110, 100}};

		for (int a = 0; a < 5; a++)
		{
			for (int b = 0; b < 6; b++)
			{
				sprintf(szTemp, "%sTo%s_PvPDamageRate", s_Element[a], s_Element[b]);
				this->calc.ElementRelationPvP[a][b] = ReadCalChar.ReadInt("Elemental", szTemp, 100);
				sprintf(szTemp, "%sTo%s_PvMDamageRate", s_Element[a], s_Element[b]);
				this->calc.ElementRelationPvM[a][b] = ReadCalChar.ReadInt("Elemental", szTemp, 100);
			}

			sprintf(szTemp, "%sToNoElement_MvPDamageRate", s_Element[a]);
			this->calc.ElementRelationMvP[a] = ReadCalChar.ReadInt("Elemental", szTemp, 100);

			for (int b = 0; b < 5; b++)
			{
				sprintf(szTemp, "%sTo%s_DefenseRate", s_Element[a], s_Element[b]);
				this->calc.ElementDefenseRelation[a][b] = ReadCalChar.ReadInt("Elemental", szTemp, s_Def[a][b]);
			}
		}
	}

	this->calc.NoElementDefenseRatePvP = ReadCalChar.ReadInt("Elemental", "NoElement_PvPDefenseRate", 80);
	this->calc.NoElementDefenseRateMvP = ReadCalChar.ReadInt("Elemental", "NoElement_MvPDefenseRate", 80);
	this->calc.NoElementDefenseRatePvM = ReadCalChar.ReadInt("Elemental", "NoElement_PvMDefenseRate", 100);

	for (int i = 0; i < MAX_TYPE_PLAYER; i++)
	{
		sprintf(szTemp, "%sElementalDamageIncByWings", GetCharacterClassName(i, true));
		this->calc.ElementalDamageIncByWings[i] = IniReadBool(ReadCalChar, "Elemental", szTemp, false);
	}
}

// Returns IGCData + path. Fix: the 9.5 code returned one shared buffer, so a loader that received GetPath(A) and called
// GetPath(B) before using its argument (MapPenalty::Load, CExpManager::LoadScript...) opened or logged B instead of A.
// A ring of buffers keeps the last 16 results valid.
LPSTR CConfigread::GetPath(LPSTR path)
{
	static char s_szPath[16][MAX_PATH];
	static volatile LONG s_lIndex = 0;

	char * lpszPath = s_szPath[(InterlockedIncrement(&s_lIndex) & 0x7FFFFFFF) % 16];

	_snprintf(lpszPath, MAX_PATH - 1, "%s%s", this->IGCData, path);
	lpszPath[MAX_PATH - 1] = 0;

	strncpy(this->CurrPath, lpszPath, sizeof(this->CurrPath) - 1);	// kept for code that reads CurrPath directly
	this->CurrPath[sizeof(this->CurrPath) - 1] = 0;

	return lpszPath;
}

// dump COffTrading 140465D30 (map check 140465F20): a map allows the off-trade unless it is listed with Disable="1"
void CConfigread::ReadOffTradeConfig()
{
	memset(this->offtrade.Maps, TRUE, sizeof(this->offtrade.Maps));	// the dump's flags are "disabled" bytes, zero for the unlisted maps

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(this->GetPath("OffTrade.xml"));

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("%s File Load Error (%s)", this->GetPath("OffTrade.xml"), res.description());
		return;
	}

	pugi::xml_node main = file.child("OffTrade");

	this->offtrade.enabled = main.attribute("Enable").as_int();
	this->offtrade.CoinType = main.attribute("CoinType").as_int();
	this->offtrade.MaxTime = main.attribute("MaxTime").as_int(-1);

	for (pugi::xml_node map = main.child("Map"); map; map = map.next_sibling())
	{
		int iMapNumber = map.attribute("Number").as_int();

		if (iMapNumber < 0 || iMapNumber >= MAX_NUMBER_MAP)
		{
			g_Log.MsgBox("[Off-Trade] Invalid MapNumber (%d) configured in %s", iMapNumber, this->GetPath("OffTrade.xml"));
			continue;
		}

		bool bDisable = map.attribute("Disable").as_bool(false);	// dump 140465E95 as_bool

		this->offtrade.Maps[iMapNumber] = bDisable == false ? TRUE : FALSE;
	}
}

// Plugins\FlagItemOption.xml: EXP bonus of the equipped flag (KindA 22, m_sEquipFlagPos). The loader is virtualized in the
// dump (map 14135FFB0, read by CheckItemOptForGetExpExRenewal 14030B6D1)
void CConfigread::ReadFlagItemOption()
{
	this->m_mapFlagItemExpBonus.clear();
	this->bFlagItemOptionEnable = false;

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(this->GetPath("\\Plugins\\FlagItemOption.xml"));

	if (res.status != pugi::status_ok)
	{
		g_Log.Add("%s File Load Error (%s)", this->GetPath("\\Plugins\\FlagItemOption.xml"), res.description());
		return;
	}

	pugi::xml_node main = file.child("FlagItemOption");

	// emulated ReadConfig: as_bool(false); with Enable 0 the dump still loads the flags, Enable only goes to the client (FA:AA byte 4)
	this->bFlagItemOptionEnable = main.attribute("Enable").as_bool(false);

	for (pugi::xml_node flag = main.child("Flag"); flag; flag = flag.next_sibling("Flag"))
	{
		int iItemType = ITEMGET(flag.attribute("Cat").as_int(), flag.attribute("Index").as_int());

		this->m_mapFlagItemExpBonus[iItemType] = flag.attribute("ExpBonus").as_float(0.0f);
	}
}

// Plugins\PluginSettings.ini: bools of the client plugins (command panel, 3D camera, Lua UI / custom maps) and the script keys,
// sections, keys and defaults of the emulated ReadConfig (140375070, everything off without the file)
void CConfigread::ReadPluginSettings()
{
	static const char * s_szPanelKey[MAX_COMMAND_PANEL_BUTTON] =
	{
		"Enable", "ResetButton", "ClearInventoryButton", "ActivateOfflevelButton", "ActivateOfftradeButton",
		"EventTimerButton", "AddStatsButton", "RankingPanelButton", "ItemBankButton", "DailyRewardButton"
	};

	CIniReader ReadPlugin(this->GetPath("\\Plugins\\PluginSettings.ini"));
	PLUGIN_SETTINGS & Plugin = this->plugin;

	for (int i = 0; i < MAX_COMMAND_PANEL_BUTTON; i++)
	{
		Plugin.bCommandPanel[i] = ReadPlugin.ReadInt("CommandPanelUI", (LPSTR)s_szPanelKey[i], 0) != 0;
	}

	Plugin.bCamera3D = ReadPlugin.ReadInt("Camera3D", "Enable", 0) != 0;
	Plugin.bClientDevMode = ReadPlugin.ReadInt("Lua", "ClientDevMode", 0) != 0;
	Plugin.vtDevModeAccounts.clear();

	std::string strAccounts = ReadPlugin.ReadString("Lua", "DevModeAccounts", "");
	size_t iStart = 0;

	while (iStart <= strAccounts.size() && Plugin.vtDevModeAccounts.size() < 10)
	{
		size_t iEnd = strAccounts.find(',', iStart);
		std::string strAccount = strAccounts.substr(iStart, (iEnd == std::string::npos) ? std::string::npos : iEnd - iStart);
		size_t iFirst = strAccount.find_first_not_of(" \t");
		size_t iLast = strAccount.find_last_not_of(" \t");

		if (iFirst != std::string::npos)
		{
			Plugin.vtDevModeAccounts.push_back(strAccount.substr(iFirst, iLast - iFirst + 1));
		}

		if (iEnd == std::string::npos)
		{
			break;
		}

		iStart = iEnd + 1;
	}

	Plugin.bLuaUIEnable = ReadPlugin.ReadInt("Lua", "LuaUIEnable", 0) != 0;
	memset(Plugin.szLuaUIScriptKey, 0, sizeof(Plugin.szLuaUIScriptKey));
	strncpy(Plugin.szLuaUIScriptKey, ReadPlugin.ReadString("Lua", "LuaUIScriptKey", "").c_str(), MAX_LUA_SCRIPT_KEY);
	Plugin.bLuaCustomMapEnable = ReadPlugin.ReadInt("Lua", "LuaCustomMapEnable", 0) != 0;
	memset(Plugin.szLuaGameScriptKey, 0, sizeof(Plugin.szLuaGameScriptKey));
	strncpy(Plugin.szLuaGameScriptKey, ReadPlugin.ReadString("Lua", "LuaGameScriptKey", "").c_str(), MAX_LUA_SCRIPT_KEY);
}

bool CConfigread::IsDevModeAccount(LPSTR szAccountID)
{
	for (std::vector<std::string>::iterator It = this->plugin.vtDevModeAccounts.begin(); It != this->plugin.vtDevModeAccounts.end(); It++)
	{
		if (_stricmp(It->c_str(), szAccountID) == 0)
		{
			return true;
		}
	}

	return false;
}

bool CConfigread::GetFlagItemExpBonus(int iItemType, float & fExpBonus)
{
	std::map<int, float>::iterator It = this->m_mapFlagItemExpBonus.find(iItemType);

	if (It == this->m_mapFlagItemExpBonus.end())
	{
		return false;
	}

	fExpBonus = It->second;
	return true;
}

void CConfigread::ReadPKSettings()
{
	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(this->GetPath("PlayerKillSystem.xml"));

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("PK Config load failed (%s)", res.description());
		return;
	}

	for (int i = 0; i < 7; i++)
	{
		this->pk.m_LevelConfig[i].m_vtExpDec.clear();
	}

	pugi::xml_node main = file.child("PlayerKillSystem");

	this->pk.iPKPointDeductionDivisor = main.attribute("PointDeductionDivisor").as_int();
	this->pk.iPKPointIncForMurderer = main.attribute("MurdererPointIncrease").as_int();
	this->pk.bPkLevelIncreaseOff = main.attribute("DisablePKLevelIncrease").as_bool();
	this->pk.bPkPenaltyDisable = main.attribute("DisablePenalty").as_bool();
	this->pk.bPkCanUseShops = main.attribute("PKCanUseShops").as_bool(main.attribute("PKCanUseshops").as_bool());	// 9.5 typo
	// S22 attributes, offsets and defaults of the emulated reader (ReadConfig 140375070, every default 0)
	this->pk.iMinLevelForPK = main.attribute("MinLevelForPK").as_int(0);	// +0x3064
	this->pk.bPkCanUseMapMove = main.attribute("PKCanUseMapMove").as_bool(false);	// +0x304C
	this->pk.bAllowAllMapPKCtrlMode = main.attribute("AllowAllMapPKCtrlMode").as_bool(false);	// +0x3061
	this->pk.bLiftPKPartyRestriction = main.attribute("LiftPKPartyRestriction").as_int(0) != 0;	// +0x3060, as_int into a byte
	this->pk.iLimitPKCount = main.attribute("LimitPKCount").as_int(0);	// +0x305C
	this->pk.bSelfDefenseCanWarp = main.child("SelfDefenseActive").attribute("CanWarp").as_bool(true);
	this->pk.iSelfDefenseBanMinutes = main.child("SelfDefenseActive").attribute("BanMinutes").as_int(0);	// +0x3220 (emulated reader 14037F8C0)

	// S22 IGC.GameServer_R_dump.exe sub_14037F8C0 (virtualized): strings PKLimit / StartHour / StartMinute / EndHour / EndMinute of the
	// reader, fields +0x3208..+0x3218. The node and the Enable attribute are inferred (the reader could not be emulated here); every
	// default is 0, so the window stays off until the file enables it
	pugi::xml_node pk_limit = main.child("PKLimit");

	this->pk.iPKLimitEnable = pk_limit.attribute("Enable").as_int(0);
	this->pk.iPKLimitStartHour = pk_limit.attribute("StartHour").as_int(0);
	this->pk.iPKLimitStartMinute = pk_limit.attribute("StartMinute").as_int(0);
	this->pk.iPKLimitEndHour = pk_limit.attribute("EndHour").as_int(0);
	this->pk.iPKLimitEndMinute = pk_limit.attribute("EndMinute").as_int(0);
	this->pk.bPKLimitTime = false;

	this->pk.bPkDropExpensiveItems = main.attribute("DropExpensiveItems").as_bool();
	this->pk.iPkMaxLevelItemDrop = main.attribute("MaxItemLevelDrop").as_int();
	pugi::xml_node pk_clear = main.child("PKClearCommand");

	this->pk.bPkClearEnable = pk_clear.attribute("Enable").as_bool();
	this->pk.iPkClearCost = pk_clear.attribute("Cost").as_int();
	this->pk.bIsCostMultiplyByKillCount = pk_clear.attribute("CostMultiplyByKillCount").as_bool();

	pugi::xml_node general = main.child("General");

	for (pugi::xml_node pk = general.child("PK"); pk; pk = pk.next_sibling())
	{
		int iPKLevel = pk.attribute("Level").as_int();

		if (iPKLevel < 0 || iPKLevel >= 7)
		{
			g_Log.MsgBox("PK Config - Wrong PK Level (%d)", iPKLevel);
			return;
		}

		this->pk.m_LevelConfig[iPKLevel].btPKLevel = iPKLevel;
		this->pk.m_LevelConfig[iPKLevel].iPKReqPoint = pk.attribute("ReqPoint").as_int();
		this->pk.m_LevelConfig[iPKLevel].iItemDropRate_Monster = pk.attribute("ItemLoseRateOnMonsterKill").as_int();
		this->pk.m_LevelConfig[iPKLevel].iItemDropRate_Character = pk.attribute("ItemLoseRateOnPlayerKill").as_int();
		this->pk.m_LevelConfig[iPKLevel].iZenLossRate_Monster = pk.attribute("ZenDeductionRateOnMonsterKill").as_int();
		this->pk.m_LevelConfig[iPKLevel].iZenLossRate_Character = pk.attribute("ZenDeductionRateOnPlayerKill").as_int();
		this->pk.m_LevelConfig[iPKLevel].iWarpCostMultiplier = pk.attribute("WarpChargeMultiplier").as_int();
		this->pk.m_LevelConfig[iPKLevel].bCanSummonByDarkLord = pk.attribute("CanSummonByDarkLord").as_bool();
		this->pk.m_LevelConfig[iPKLevel].bCanTeleportByMarry = pk.attribute("CanTeleportByMarry").as_bool(true);
	}

	pugi::xml_node exp_dec = main.child("ExpDeduction");

	for (pugi::xml_node pk = exp_dec.child("PK"); pk; pk = pk.next_sibling())
	{
		int iPKLevel = pk.attribute("Level").as_int();

		if (iPKLevel < 0 || iPKLevel >= 7)
		{
			g_Log.MsgBox("PK Config - Wrong PK Level (%d)", iPKLevel);
			return;
		}	

		for (pugi::xml_node level_range = pk.child("LevelRange"); level_range; level_range = level_range.next_sibling())
		{
			PK_EXP_DECREASE pkExp;

			pkExp.iLevelMin = level_range.attribute("Start").as_int();

			if (strcmp("MAX", level_range.attribute("End").as_string()) == 0)
			{
				pkExp.iLevelMax = this->data.common.UserMaxLevel + this->data.common.MLUserMaxLevel;
			}

			else
			{
				pkExp.iLevelMax = level_range.attribute("End").as_int(730);
			}

			pkExp.iDecRate = level_range.attribute("DeductionRate").as_int();

			this->pk.m_LevelConfig[iPKLevel].m_vtExpDec.push_back(pkExp);
		}
	}

	// S22 <PKCustomItemDrop Enabled RecycleItemRate DropFromSlotsRate><Slot Id Rate/></PKCustomItemDrop> (dump 140380790, as_bool(false) /
	// as_int(0)); the suite PlayerKillSystem.xml does not have the node
	pugi::xml_node custom_drop = main.child("PKCustomItemDrop");

	this->pk.bPKCustomItemDrop = custom_drop.attribute("Enabled").as_bool(false);
	this->pk.sPKCustomRecycleItemRate = custom_drop.attribute("RecycleItemRate").as_int(0);
	this->pk.sPKCustomDropFromSlotsRate = custom_drop.attribute("DropFromSlotsRate").as_int(0);
	this->pk.m_vtPKCustomDropSlot.clear();

	for (pugi::xml_node slot = custom_drop.child("Slot"); slot; slot = slot.next_sibling())
	{
		PK_CUSTOM_DROP_SLOT Slot;

		Slot.sId = slot.attribute("Id").as_int(0);
		Slot.sRate = slot.attribute("Rate").as_int(0);
		this->pk.m_vtPKCustomDropSlot.push_back(Slot);
	}

	// S22 <PKFreeArea><Area MapNumber StartX StartY EndX EndY Enable> (dump 1403805C6, all as_int(0) / as_bool(false))
	this->pk.m_vtFreeArea.clear();

	for (pugi::xml_node area = main.child("PKFreeArea").child("Area"); area; area = area.next_sibling())
	{
		PK_FREE_AREA Area;

		Area.wMapNumber = area.attribute("MapNumber").as_int();
		Area.btStartX = area.attribute("StartX").as_int();
		Area.btStartY = area.attribute("StartY").as_int();
		Area.btEndX = area.attribute("EndX").as_int();
		Area.btEndY = area.attribute("EndY").as_int();
		Area.bEnable = area.attribute("Enable").as_bool();

		this->pk.m_vtFreeArea.push_back(Area);
	}
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////


// S22 IGC.GameServer_R_dump.exe sub_14037F490: reset the levels before loading,
// then append OpenLevel from the first Guide and every following sibling.
// The native cumulative row counter is retained; no notification is inferred.
void CConfigread::ReadPlayGuide()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->m_PlayGuideOpenLevels.clear();

	const char* lpPath = this->GetPath("PlayGuide.xml");
	pugi::xml_document file;
	pugi::xml_parse_result result = file.load_file(lpPath);

	if (result.status != pugi::status_ok)
	{
		g_Log.MsgBox("Error loading %s file (%s)", lpPath, result.description());
		return;
	}

	for (pugi::xml_node guide = file.child("PlayGuide").child("Guide"); guide; guide = guide.next_sibling())
	{
		this->m_PlayGuideOpenLevels.push_back(guide.attribute("OpenLevel").as_int(0));
		this->m_dwPlayGuideReadCount++;
	}
	#endif
}

// dump CMuHelperSystem::Load 140530530
void CConfigread::ReadMuHelperConfig(LPSTR szFile)
{
	MUBOT_CONFIG & mubot = this->data.mubot;

	mubot.enable = false;
	mubot.minlevel = 0;
	mubot.viplevel = -1;
	mubot.chargeinterval = 0;
	mubot.generalmultiplier = 0.0f;
	mubot.discountmultiplier = 0.0f;
	mubot.eventmultiplier = 0.0f;
	mubot.maxusetime = 0;

	for (int i = 0; i < MAX_MUBOT_CHARGE_RANGE; i++)
	{
		mubot.chargerate[i] = 0.0f;
		mubot.rangemin[i] = 0;
		mubot.rangemax[i] = 0;
	}

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(szFile);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("%s file load fail (%s)", szFile, res.description());
		return;
	}

	pugi::xml_node helper = file.child("MuHelper").child("Helper");

	mubot.enable = helper.attribute("Enable").as_int(0) != 0;
	mubot.minlevel = helper.attribute("MinLevel").as_int(0);
	mubot.viplevel = helper.attribute("MinVipLevel").as_int(-1);

	pugi::xml_node cost = helper.child("Cost");

	mubot.generalmultiplier = cost.attribute("GeneralMultiplier").as_float(0.0f);
	mubot.discountmultiplier = cost.attribute("DiscountMultiplier").as_float(0.0f);
	mubot.eventmultiplier = cost.attribute("EventMultiplier").as_float(0.0f);
	mubot.chargeinterval = cost.attribute("ChargeInterval").as_int(0);

	pugi::xml_node timing = helper.child("Timing");

	mubot.maxusetime = timing.attribute("MaxUseTime").as_int(0);

	int iRange = 0;

	for (pugi::xml_node range = timing.child("Range"); range && iRange < MAX_MUBOT_CHARGE_RANGE; range = range.next_sibling(), iRange++)
	{
		mubot.rangemin[iRange] = strcmp(range.attribute("Min").as_string(""), "Max") == 0 ? mubot.maxusetime : range.attribute("Min").as_int(0);
		mubot.rangemax[iRange] = strcmp(range.attribute("Max").as_string(""), "Max") == 0 ? mubot.maxusetime : range.attribute("Max").as_int(0);
		mubot.chargerate[iRange] = range.attribute("ChargeRate").as_float(0.0f);
	}

	g_Log.Add("Official MuHelper: Enabled: %s, Minimum Level: %d, Max Use Time: %d minutes", mubot.enable == true ? "Yes" : "No", mubot.minlevel, mubot.maxusetime);
}

// dump 1403841E0: nothing is reset before the load (a failed load keeps the values)
void CConfigread::ReadGenericItemSettings(LPSTR szFile)
{
	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(szFile);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("GenericItemSettings.xml Config load failed (%s)", res.description());
		return;
	}

	pugi::xml_node potions = file.child("ItemSettings").child("ExpPotions");
	char szAttr[32];

	// dump 1403841E0: a missing potion experience is 0 (as_llong default 0)
	this->data.item.ExpPotionMultipleLevelUp = potions.attribute("ExpPotionMultipleLevelUp").as_bool(false);
	this->data.item.ExpPotionUseAnyChangeUp = potions.attribute("ExpPotionUseAnyChangeUp").as_bool(false);

	for (int i = 0; i < MAX_NORMAL_EXP_POTION; i++)
	{
		sprintf_s(szAttr, sizeof(szAttr), "NormalExpPotion%dExp", i + 1);
		this->data.item.NormalExpPotionExp[i] = potions.attribute(szAttr).as_llong(0);
	}

	for (int i = 0; i < MAX_MASTER_EXP_POTION; i++)
	{
		sprintf_s(szAttr, sizeof(szAttr), "MasterExpPotion%dExp", i + 1);
		this->data.item.MasterExpPotionExp[i] = potions.attribute(szAttr).as_llong(0);
	}

	g_Log.Add("[GenericItemSettings] Exp Potion Data set");
}

// S22 IGC.GameServer_R_dump.exe sub_140383C70 (CConfigread::ReadConfig): Items\CustomItemLevelMod.xml, a missing file
// leaves the system disabled without message, a Lvl out of 0..15 shows "%s Invalid Level %d" and disables it
void CConfigread::ReadCustomItemLevelMod()
{
	this->data.itemlevelmod.Enable = false;
	memset(this->data.itemlevelmod.AttackPowerLevelMod, 0, sizeof(this->data.itemlevelmod.AttackPowerLevelMod));
	memset(this->data.itemlevelmod.DefenseLevelMod, 0, sizeof(this->data.itemlevelmod.DefenseLevelMod));

	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(this->GetPath("\\Items\\CustomItemLevelMod.xml"));

	if (res.status != pugi::status_ok)
	{
		return;
	}

	this->data.itemlevelmod.Enable = true;

	pugi::xml_node main_section = file.child("CustomItemLevelSystem");

	for (pugi::xml_node level = main_section.child("AttackPowerLevelMod").child("Level"); level; level = level.next_sibling())
	{
		int iLevel = level.attribute("Lvl").as_int();

		if (iLevel < 0 || iLevel >= MAX_CUSTOM_ITEM_LEVEL)
		{
			g_Log.MsgBox("%s Invalid Level %d", this->GetPath("\\Items\\CustomItemLevelMod.xml"), iLevel);
			this->data.itemlevelmod.Enable = false;
			return;
		}

		this->data.itemlevelmod.AttackPowerLevelMod[iLevel] = level.attribute("Percentraise").as_int();
	}

	for (pugi::xml_node level = main_section.child("DefenseLevelMod").child("Level"); level; level = level.next_sibling())
	{
		int iLevel = level.attribute("Lvl").as_int();

		if (iLevel < 0 || iLevel >= MAX_CUSTOM_ITEM_LEVEL)
		{
			g_Log.MsgBox("%s Invalid Level %d", this->GetPath("\\Items\\CustomItemLevelMod.xml"), iLevel);
			this->data.itemlevelmod.Enable = false;
			return;
		}

		this->data.itemlevelmod.DefenseLevelMod[iLevel] = level.attribute("Percentraise").as_int();
	}
}
