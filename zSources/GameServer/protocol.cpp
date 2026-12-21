//////////////////////////////////////////////////////////////////////
// protocol.cpp
// ------------------------------
// Decompiled by Deathway
// Date : 2007-05-09
// ------------------------------
// GS-N 0.99.60T 0x00426C80F
//	GS-N	1.00.18	JPN	0x0042FBF0	-	Completed
// PMoveProc - Weird form of compilation
// void GameProtocol::CGCloseWindow(int aIndex) Weird form of compilation
#include "stdafx.h"
#include "DynamicOptionSystem.h"
#include "LuaBag.h"
#include "IceWindValley.h"
#include "LastManStanding.h"
#include "CharacterItemDrop.h"
#include "JewelUpgradeSystem.h"
#include "ItemRestriction.h"
#include "UseItemSystem.h"
#include "ConsumeItem.h"
#include "LimitedUseCommand.h"
#include "ResetSystem.h"
#include "DailyRewards.h"
#include "ItemBankMng.h"
#include "PlayerTop100.h"
#include "StarterInventory.h"
#include "NoticeSystem.h"
#include "AttackSpeedData.h"
#include "Ferea.h"
#include "NixiesLake.h"
#include "InstanceSystem.h"
#include "HuntPointSystem.h"
#include "Labyrinth.h"
#include "ItemAutoExchange.h"
#include "CustomQuest.h"
#include "ClassQuestZone.h"
#include "HarmonyOptionRenewal.h"
#include "CollectItemCount.h"
#include "ItemDecomposition.h"
#include "OfflineLevelling.h"
#include "MasteryItem.h"
#include "LegendaryItem.h"
#include "AbilityCard.h"
#include "ArtifactSystem.h"
#include "BondSkill.h"
#include "BossBattleEvent.h"
#include "BombGameMng.h"
#include "JewelBingoMng.h"
#include "BaseBallMng.h"
#include "SkillTree4th.h"
#include "SocketItemMix.h"
#include "EnchantItemMix.h"
#include "EventMapPoint.h"
#include "protocol.h"
#include "ProtocolCodes.h"
#include "user.h"
#include "giocp.h"
#include "MobileCryptor.h"
#include "FormulaData.h"
#include "Event.h"
#include "TLog.h"
#include "GameMain.h"
#include "winutil.h"
#include "TNotice.h"
#include "QuestInfo.h"
#include "ConMember.h"
#include "GameServer.h"
#include "GMMng.h"
#include "BattleSoccerManager.h"
#include "BuffEffectSlot.h"
#include "ChaosBox.h"
#include "ArchangelWeapon.h"
#include "CastleSiegeSync.h"
#include "TUnion.h"
#include "Weapon.h"
#include "ImperialGuardian.h"
#include "MasterLevelSkillTreeSystem.h"
#include "KalimaGate.h"
#include "ObjUseSkill.h"
#include "ObjCalCharacter.h"
#include "NpcTalk.h"
#include "Shop.h"
#include "ItemSellPrice.h"
#include "PeriodItemEx.h"
#include "BattleSoccer.h"
#include "BattleSoccerManager.h"
#include "gObjMonster.h"
#include "ComboAttack.h"
#include "Gate.h"
#include "MoveCommand.h"
#include "MultiAttackHackCheck.h"
#include "ItemAddOption.h"
#include "JewelOfHarmonySystem.h"
#include "PacketCheckSum.h"
#include "DarkSpirit.h"
#include "Crywolf.h"
#include "CrywolfAltar.h"
#include "CrywolfSync.h"
#include "DevilSquare.h"
#include "KanturuEntranceNPC.h"
#include "CashShop.h"
#include "PentagramSystem.h"
#include "IllusionTempleEvent_Renewal.h"
#include "IllusionTempleLeagueEvent.h"
#include "Sprotocol.h"
#include "DSProtocol.h"
#include "EDSProtocol.h"
#include "GsPanel.h"
#include "Mercenary.h"
#include "ItemSocketOptionSystem.h"
#include "Guardian.h"
#include "DoppelGanger.h"
#include "AntiSwear.h"
#include "ChaosCastle.h"
#include "ChaosCastleFinal.h"
#include "MiracleBoxShop.h"
#include "RuudStore.h"
#include "PlayTimeEvent.h"
#include "BlessingBoxEvent.h"
#include "AnniversaryEvent.h"
#include "GodOfDarkness.h"
#include "Kanturu.h"
#include "KanturuBattleUserMng.h"
#include "Raklion.h"
#include "MonsterRegenSystem.h"
#include "JewelsManager.h"
#include "MuHelperPlus.h"
#include "MonsterSoul.h"
#include "PetTrainerMix.h"
#include "WingVoucherMng.h"
#include "configread.h"
//#include "bcore.h"
#include "GensSystem.h"
#include "GensSystemProtocol.h"
#include "NewPVP.h"
#include "MapServerManager.h"
#include "MapAttribute.h"
#include "MineSystem.h"
#include "VipSys.h"
#include "LifeStone.h"
#include "LuaPlugin.h"
#include "BagManager.h"
#include "SetItemOption.h"
#include "ItemDropControl.h"
#include "LuckyItemManager.h"
#include "PentagramSystem.h"
#include "PentagramMixSystem.h"
#include "ProhibitedSymbols.h"
#include "PersonalStore.h"
#include "MuunSystem.h"
#include "MuRummyMng.h"
#include "KeyGenerater.h"
#include "AcheronGuardianEvent.h"
#include "GremoryCase.h"
#include "DevilSquareFinal.h"
#include "DevilSquareNormal.h"
#include "BotSystem.h"
#include "ExpManager.h"
#include "StaticOptionSystem.h"
#include "CharacterStatInfo.h"
#include "CustomMapRequirements.h"
#include "PathSystem.h"
#include "WingCoreSystem.h"

GameProtocol GSProtocol;

GameProtocol::GameProtocol()
{
}

GameProtocol::~GameProtocol()
{
}

bool GameProtocol::PacketCheckTime(int aIndex)
{	
	if(!ObjectMaxRange(aIndex))
		return false;

	LPOBJ lpObj = &gObj[aIndex];

	if ( ( GetTickCount() - lpObj->m_PacketCheckTime ) < 300 )
	{
		return false;
	}

	lpObj->m_PacketCheckTime = GetTickCount();
	return true;
}

bool GameProtocol::DataEncryptCheck(int aIndex, BYTE protoNum, BOOL Encrypt)
{
#ifndef EMU_NOCRYPT
	if(!ObjectMaxRange(aIndex))
		return false;

	if ( Encrypt == FALSE )
	{
		g_Log.Add("Error-L1 : Not Encrypt %s %d", gObj[aIndex].AccountID, protoNum);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return false;
	}
#endif
	return true;
}

// S22 C->GS dispatcher - dump GameProtocol::ProtocolCore 1405CA8B0
// Wire headcodes are the S22 ones (C2S_*, ProtocolS22.h). The 9.5 opcode each case replaced is noted as "was".
// dump 140401EC0 / 1404020E0: one received packet in hex, with the trade partner when it is valid (TradePacketTrace)
static void ProtocolTraceDump(CLogToFile * lpLog, int aIndex, int iPartner, unsigned char * aRecv, int aLen)
{
	if (lpLog == NULL || lpLog->IsEnable() == false)
	{
		return;
	}

	std::string strHex;
	char szByte[8];

	for (int i = 0; i < aLen; i++)
	{
		sprintf(szByte, "%02X ", aRecv[i]);
		strHex += szByte;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (ObjectMaxRange(iPartner) == false)
	{
		lpLog->Output("[%d][%s][%s][%s] PROTOCOL DUMP: %s", aIndex, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, strHex.c_str());
		return;
	}

	LPOBJ lpPartner = &gObj[iPartner];

	lpLog->Output("[%d][%s][%s][%s] -> [%d][%s][%s][%s] PROTOCOL DUMP: %s", aIndex, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr,
		iPartner, lpPartner->AccountID, lpPartner->Name, (lpPartner->Type == OBJ_USER) ? lpPartner->m_PlayerData->Ip_addr : "", strHex.c_str());
}

// S22 IGC.GameServer_R_dump.exe sub_1405CA8B0: existing client dispatch.
// Pass classic-entry lengths only; unrelated families retain their source.
void GameProtocol::ProtocolCore(BYTE protoNum, unsigned char * aRecv, int aLen, int aIndex, BOOL Encrypt, BOOL bMobileFrame, int iSerial)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	// dump 1405CA8FC..1405CA95B: the packets of a trading user (TradePacketTrace) and of a user watched by a GM (UserWatchTrace)
	if ( lpObj->Type == OBJ_USER )
	{
		if ( lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 1 )
		{
			ProtocolTraceDump(TradePacketTraceLog, aIndex, lpObj->TargetNumber, aRecv, aLen);
		}

		if ( lpObj->m_PlayerData->m_bUserWatchTrace == true )
		{
			ProtocolTraceDump(UserWatchTraceLog, aIndex, -1, aRecv, aLen);
		}

		// dump 1405CA967: AntiHack.ini IsWatchTraceLogging (g_ConfigRead+0x19DD) traces WatchTraceUserAccountName (+0x19E0) once playing
		if ( gStalkProtocol && lpObj->Connected == PLAYER_PLAYING && strcmp(gStalkProtocolId, lpObj->AccountID) == 0 )
		{
			ProtocolTraceDump(UserWatchTraceLog, aIndex, -1, aRecv, aLen);
		}
	}

	// Check if we wanna log the packets
	if ( gStalkProtocol )
	{
		if ( gStalkProtocolId[0] == lpObj->AccountID[0] )
		{
			if ( gStalkProtocolId[1] == lpObj->AccountID[1] )
			{
				if ( !strcmp(gStalkProtocolId, lpObj->AccountID ) )
				{
					g_Log.AddHeadHex("DATA RECV", aRecv, aLen);
				}
			}
		}
	}

	if ( lpObj->Connected == PLAYER_CONNECTED && lpObj->m_bPlatformVerified == false )
	{
		if ( protoNum == C2S_PLATFORM_HANDSHAKE )
		{
			if ( this->CGPlatformHandshake(aRecv, aLen, aIndex) == true )
			{
				this->GCPlatformHandshakeResult(aIndex);
				this->SCPJoinResultSend(aIndex, 1);	// dump ProtocolCore 1405CAB50: 1405D0210 handshake result (line above), 1405CFFE0 S22 join result 90:02
				return;
			}

			g_Log.AddC(TColor::Red, "[ANTI-HACK] Client %d handshake verification failed (ip: %s)", aIndex, lpObj->m_PlayerData->Ip_addr);
			IOCP.CloseClient(aIndex);
		}
		else
		{
			g_Log.Add("[%d][%s] Platform not verified, headcode 0x%02X (ip: %s)", aIndex, lpObj->AccountID, protoNum, lpObj->m_PlayerData->Ip_addr);
		}

		return;
	}

	// dump 1405CAB5A..1405CABC4: frame type must match the verified platform (C6 mobile frames: CIOCP::RecvMobileDataParse)
	if ( lpObj->Type == OBJ_USER )
	{
		if ( bMobileFrame == TRUE && lpObj->m_iHandshakePlatform != 1 )
		{
			g_Log.AddC(TColor::Red, "[ANTI-HACK] PC client %d sent mobile header 0x%02X (ip: %s)", aIndex, protoNum, lpObj->m_PlayerData->Ip_addr);
			IOCP.CloseClient(aIndex);
			return;
		}

		if ( bMobileFrame == FALSE && lpObj->m_iHandshakePlatform == 1 )
		{
			g_Log.AddC(TColor::Red, "[ANTI-HACK] Mobile client %d sent PC header 0x%02X (ip: %s)", aIndex, protoNum, lpObj->m_PlayerData->Ip_addr);
			IOCP.CloseClient(aIndex);
			return;
		}
	}

	// dump 1405CABC6..1405CAC3B: C3/C4 serial must follow the previous one (NSerialCheck, USER_DATA +0x11D68)
	if ( iSerial >= 0 && lpObj->Type == OBJ_USER )
	{
		if ( lpObj->m_PlayerData->m_SerialCheck.CheckRecvSerial((BYTE)iSerial) == false )
		{
			g_Log.Add("Error-L1 : Socket Serial %d %s %d o_serial:%d serial:%d ", aIndex, lpObj->AccountID, protoNum, lpObj->m_PlayerData->m_SerialCheck.GetRecvSerial(), iSerial);
			IOCP.CloseClient(aIndex);
			return;
		}
	}

	// dump 1405CAC40..1405CAC6C: a packet that reaches an offline character (obj+0xE0D, store / levelling: m_bOff) only
	// closes its socket
	if ( lpObj->Type == OBJ_USER && lpObj->m_bOff == true )
	{
		closesocket(lpObj->m_socket);
		lpObj->m_socket = INVALID_SOCKET;
		return;
	}

	if ( protoNum == C2S_ACCOUNT || protoNum == C2S_CHARACTER )
	{
		if ( protoNum == C2S_CHARACTER ) // was 0xF3
		{
			PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

			switch ( lpDef->subcode )
			{
				case C2S_CHARACTER_SWITCH_SCROLL_STATE: // new, dump 14061EE60
					this->CGReqSwitchScrollState(aIndex);
					break;
				case C2S_CHARACTER_DELETE: // was F3/02
					this->CGPCharDel((PMSG_CHARDELETE *)aRecv, aIndex);
					break;
				case C2S_CHARACTER_SKILL_KEY: // was F3/30
					this->GCSkillKeyRecv((PMSG_SKILLKEY *)aRecv, aIndex);
					break;
				case C2S_CHARACTER_VIEW_OPTION: // new, dump 14060B220
					this->CGReqUseTransformationRing((PMSG_REQ_USETRANSFORMATIONRING *)aRecv, aIndex);	// view option, dump 14060B220
					break;
				case C2S_CHARACTER_MAP_JOIN: // was F3/03
					this->CGPCharacterMapJoinRequest((PMSG_CHARMAPJOIN *)aRecv, aIndex);
					break;
				case C2S_CHARACTER_LIST: // was F3/00
					DataServerGetCharListRequest(aIndex);
					break;
				case C2S_CHARACTER_NAME_CHANGE: // new, dump 140622970
					this->CGReqCharacterNameChange(aRecv, aIndex);
					break;
				case C2S_CHARACTER_NAME_CHECK: // new, dump 140622880
					this->CGReqCharacterNameCheck(aRecv, aIndex);
					break;
				case C2S_CHARACTER_MASTER_SKILL: // was F3/52
					g_MasterLevelSkillTreeSystem.CGReqGetMasterLevelSkill((PMSG_REQ_MASTERLEVEL_SKILL *)aRecv, aIndex);
					break;
				case C2S_CHARACTER_MOVE_DATA_LOADING_OK: // was F3/12
					gObjMoveDataLoadingOK(aIndex);
					break;
				case C2S_CHARACTER_POPUP_TYPE: // was F3/26, dump 140619400
					this->CGReqDoUsePopupType(aIndex);
					break;
				case C2S_CHARACTER_CREATE: // was F3/01
					this->CGPCharacterCreate((PMSG_CHARCREATE *)aRecv, aIndex);
					break;
				case C2S_CHARACTER_LEVELUP_POINT: // was F3/06
					this->CGLevelUpPointAdd((PMSG_LVPOINTADD *)aRecv, aIndex);
					break;
				case 0x00: // dump ProtocolCore 1405CD483: calls 140081830, an empty function (bare ret)
					break;
				default:
					g_Log.AddC(TColor::Blue,  "UNKNOWN B7 PACKET: %x %x %x %x %x %x %x %x %x %x", aRecv[0], aRecv[1], aRecv[2], aRecv[3], aRecv[4], aRecv[5], aRecv[6], aRecv[7], aRecv[8], aRecv[9]);
					break;
			}
		}
		else // was 0xF1
		{
			PMSG_DEFAULT2 * lpMsg2 = (PMSG_DEFAULT2 *)aRecv;

			switch ( lpMsg2->subcode )
			{
				case C2S_ACCOUNT_CLIENT_CLOSE: // was F1/02
					if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
					{
						this->CGClientCloseMsg((PMSG_CLIENTCLOSE *)aRecv, aIndex);
					}
					break;
				case C2S_ACCOUNT_CLIENT_MSG: // was F1/03
					if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
					{
						this->CGClientMsg((PMSG_CLIENTMSG *)aRecv, aIndex);
					}
					break;
				case C2S_ACCOUNT_LOGIN: 
					if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
					{
						this->CSPJoinIdPassRequest((PMSG_IDPASS *)aRecv, aIndex);
					}
					break;
				default:
					g_Log.AddC(TColor::Blue,  "UNKNOWN F3 PACKET: %x %x %x %x %x %x %x %x %x %x", aRecv[0], aRecv[1], aRecv[2], aRecv[3], aRecv[4], aRecv[5], aRecv[6], aRecv[7], aRecv[8], aRecv[9]);
					break;
			}
		}

		return;
	}

	switch ( protoNum )
	{
		case C2S_EVENT_INVENTORY: // was 0x4D (+ new mini games)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case C2S_EVENTINV_MURUMMY_CARD_MOVE: // was 4D/12
						g_CMuRummyMng.CGReqCardMove((_tagPMSG_REQ_CARD_MOVE *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_BASEBALL_CLICK: // new, dump 1402F0710
						this->CGReqBaseBallClick(aRecv, aIndex);
						break;
					case C2S_EVENTINV_JEWELBINGO_REWARD: // new, dump 1404E9CD0
						this->CGReqJewelBingoGetReward(aRecv, aIndex);
						break;
					case C2S_EVENTINV_BOMBGAME_REWARD: // new, dump 1402FDBF0
						this->CGReqBombGameGetReward(aRecv, aIndex);
						break;
					case C2S_EVENTINV_JEWELBINGO_START: // new, dump 1404E9E20
						this->CGReqJewelBingoStart(aRecv, aIndex);
						break;
					case C2S_EVENTINV_JEWELBINGO_INFO: // new, dump 1404E9880
						this->CGReqJewelBingoInfo(aRecv, aIndex);
						break;
					case C2S_EVENTINV_ITEM_DROP: // was 4D/01
						this->CGEventItemDropRequest((PMSG_EVENTITEM_THROW *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_BLESSINGBOX_SKILL: // new, dump 1402C2780
						if (this->DataEncryptCheck(aIndex, protoNum, Encrypt))
						{
							this->CGReqBlessingBoxUseSkill(aRecv, aIndex);
						}
						break;
					case C2S_EVENTINV_MURUMMY_CARD_REVEAL: // was 4D/11
						g_CMuRummyMng.CGReqCardReveal((_tagPMSG_REQ_REVEAL_CARD *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_ITEM_GET: // was 4D/00
						if (this->DataEncryptCheck(aIndex, protoNum, Encrypt))
						{
							this->CGEventItemGetRequest((PMSG_EVENTITEM_GETREQUEST *)aRecv, aIndex);
						}
						break;
					case C2S_EVENTINV_MURUMMY_END: // was 4D/15
						g_CMuRummyMng.CGReqMuRummyEnd((_tagPMSG_REQ_MURUMMY_END *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_BOMBGAME_MARK_CELL: // new, dump 1402FD9C0
						this->CGReqBombGameMarkCell(aRecv, aIndex);
						break;
					case C2S_EVENTINV_OPEN: // was 4D/0F
						this->CGReqEventInvenOpen(aRecv, aIndex);
						break;
					case C2S_EVENTINV_JEWELBINGO_SELECT: // new, dump 1404E96C0
						this->CGReqJewelBingoSelectJewel(aRecv, aIndex);
						break;
					case C2S_EVENTINV_MURUMMY_CARD_REMOVE: // was 4D/13
						g_CMuRummyMng.CGReqCardReMove((_tagPMSG_REQ_CARD_REMOVE *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_MURUMMY_CARD_MATCH_4SLOT: // new, dump 140537740
						g_CMuRummyMng.CGReqCardMatch4Slot(aIndex);
						break;
					case C2S_EVENTINV_BLESSINGBOX_2B: // new, dump 1402C2AC0
						this->CGReqBlessingBoxRanking(aRecv, aIndex);
						break;
					case C2S_EVENTINV_BOMBGAME_OPEN: // new, dump 1402FD060
						this->CGReqBombGameOpen(aRecv, aIndex);
						break;
					case C2S_EVENTINV_BASEBALL_START: // new, dump 1402F04C0
						this->CGReqBaseBallStart(aRecv, aIndex);
						break;
					case C2S_EVENTINV_2E: // new, dump 1402BF400
						this->CGReqAnniversaryRewardList(aRecv, aIndex);
						break;
					case C2S_EVENTINV_MURUMMY_START: // was 4D/10
						g_CMuRummyMng.CGReqMuRummyStart((_tagPMSG_REQ_MURUMMY_INFO *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_BOMBGAME_START: // new, dump 1402FD2E0
						this->CGReqBombGameStart(aRecv, aIndex);
						break;
					case C2S_EVENTINV_BOMBGAME_OPEN_CELL: // new, dump 1402FD670
						this->CGReqBombGameOpenCell(aRecv, aIndex);
						break;
					case C2S_EVENTINV_JEWELBINGO_PLACE: // new, dump 1404E99F0
						this->CGReqJewelBingoPlaceJewel(aRecv, aIndex);
						break;
					case C2S_EVENTINV_3A: // new, dump 1402BF580
						this->CGReqAnniversaryGetReward((PMSG_REQ_ANNIVERSARY_REWARD *)aRecv, aIndex);
						break;
					case C2S_EVENTINV_MURUMMY_CARD_MATCH: // was 4D/14
						g_CMuRummyMng.CGReqCardMatch((_tagPMSG_REQ_CARD_MATCH *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_FRIEND_ADD: // was 0xC1
			FriendAddRequest((PMSG_FRIEND_ADD_REQ *)aRecv, aIndex);
			break;
		case C2S_ATTACK: // was 0x11
			this->CGAttack((PMSG_ATTACK *)aRecv, aIndex);
			break;
		case C2S_USE_ITEM: // was 0x26
			this->CGUseItemRecv((PMSG_USEITEM *)aRecv, aIndex);
			break;
		case C2S_WAREHOUSE_MONEY: // was 0x81
			this->CGWarehouseMoneyInOut(aIndex, (PMSG_WAREHOUSEMONEYINOUT *)aRecv);
			break;
		case C2S_DURATION_MAGIC: // was 0x1E
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGDurationMagicRecv(aRecv, aIndex);
			}
			break;
		case C2S_WAREHOUSE_CLOSE: // was 0x82
			this->CGWarehouseUseEnd(aIndex);
			break;
		case C2S_TELEPORT: // was 0x1C
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTeleportRecv((PMSG_TELEPORT *)aRecv, aIndex);
			}
			break;
		case C2S_FRIEND_ROOM_INVITATION: // was 0xCB
			FriendRoomInvitationReq((PMSG_ROOM_INVITATION *)aRecv, aIndex);
			break;
		case C2S_CHAOSBOX_CLOSE: // was 0x87
			this->CGChaosBoxUseEnd(aIndex);
			break;
		case C2S_CLOSE_WINDOW: // was 0x31
			this->CGCloseWindow(aIndex);
			break;
		case C2S_NPC_DB_LIST: // was 0xB3
			this->CGReqNpcDbList((PMSG_REQ_NPCDBLIST *)aRecv, aIndex);
			break;
		case C2S_IMPERIAL_GUARDIAN: // new group, dump 14060BBF0 / 14060BCD0 / 14060BC60
			if ( aRecv[3] == 0x01 || aRecv[3] == 0x07 )
			{
				this->CGReqImperialGuardianEnter(aRecv, aIndex);
			}
			else if ( aRecv[3] == 0x00 )
			{
				this->CGReqImperialGuardianInfo(aRecv, aIndex);
			}
			else	// dump ProtocolCore: other subs are logged
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_LOTTO_REGISTER: // was 0x9D
			this->CGRequestLottoRegister((PMSG_REQ_2ANV_LOTTO_EVENT *)aRecv, aIndex);
			break;
		case C2S_MAGIC_CANCEL: // was 0x1B
			this->CGMagicCancel((PMSG_MAGICCANCEL *)aRecv, aIndex);
			break;
		case C2S_FRIEND_ADD_WAIT: // was 0xC2
			WaitFriendAddRequest((PMSG_FRIEND_ADD_SIN_RESULT *)aRecv, aIndex);
			break;
		case C2S_TRADE_CANCEL: // was 0x3D
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTradeCancelButtonRecv(aIndex);
			}
			break;
		case C2S_FRIEND_DEL: // was 0xC3
			FriendDelRequest((PMSG_FRIEND_DEL_REQ *)aRecv, aIndex);
			break;
		case C2S_ITEM_REPAIR: // was 0x34 - dump ProtocolCore 1405CB11A -> CGModifyRequestItem 1405E20A0
			this->CGModifyRequestItem((PMSG_ITEMDURREPAIR *)aRecv, aIndex);
			break;
		case C2S_SIEGE_WEAPON: // was 0xB7/01 and B7/04, dump 140604D90 / 140604F50
			if ( aRecv[3] == 1 )
			{
				this->CGReqWeaponUse((PMSG_REQ_USEWEAPON *)aRecv, aIndex);
			}
			else if ( aRecv[3] == 4 )	// dump ProtocolCore: only sub 04, others are logged
			{
				this->CGReqWeaponDamageValue((PMSG_REQ_WEAPON_DAMAGE_VALUE *)aRecv, aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_FRIEND_LIST: // was 0xC0
			FriendListRequest(aIndex);
			break;
		case C2S_ACTION: // was 0x18
			this->CGActionRecv((PMSG_ACTION *)aRecv, aIndex);
			break;
		case C2S_CHAT_WHISPER: // was 0x02
			this->CGChatWhisperRecv((PMSG_CHATDATA_WHISPER *)aRecv, aIndex);
			break;
		case C2S_BEATTACK: // was 0xDF
			this->CGBeattackRecv(aRecv, aIndex, FALSE);
			break;
		case C2S_EVENTCHIP_END: // was 0x97
			this->GCUseEndEventChipRescv(aIndex);
			break;
		case C2S_FRIEND_ROOM_CREATE: // was 0xCA
			FriendChatRoomCreateReq((PMSG_FRIEND_ROOMCREATE_REQ *)aRecv, aIndex);
			break;
		case C2S_CASTLESIEGE: // was 0xB2 (subcodes remapped)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch ( lpDef->subcode )
				{
					case C2S_CS_NPC_BUY: // was B2/05
						this->CGReqNpcBuy((PMSG_REQ_NPCBUY *)aRecv, aIndex);
						break;
					case C2S_CS_GUILD_REG_INFO: // was B2/03
						this->CGReqGuildRegInfo((PMSG_REQ_GUILDREGINFO *)aRecv, aIndex);
						break;
					case C2S_CS_TAX_MONEY_INFO: // was B2/08
						this->CGReqTaxMoneyInfo((PMSG_REQ_TAXMONEYINFO *)aRecv, aIndex);
						break;
					case C2S_CS_STATE: // was B2/00
						this->CGReqCastleSiegeState((PMSG_REQ_CASTLESIEGESTATE *)aRecv, aIndex);
						break;
					case C2S_CS_REG_CASTLESIEGE: // was B2/01
						this->CGReqRegCastleSiege((PMSG_REQ_REGCASTLESIEGE *)aRecv, aIndex);
						break;
					case C2S_CS_REG_GUILD_MARK: // was B2/04
						this->CGReqRegGuildMark((PMSG_REQ_REGGUILDMARK *)aRecv, aIndex);
						break;
					case C2S_CS_TAX_RATE_CHANGE: // was B2/09
						this->CGReqTaxRateChange((PMSG_REQ_TAXRATECHANGE *)aRecv, aIndex);
						break;
					case C2S_CS_GATE_OPERATE: // was B2/12
						this->CGReqCsGateOperate((PMSG_REQ_CSGATEOPERATE *)aRecv, aIndex);
						break;
					case C2S_CS_NPC_REPAIR: // was B2/06
						this->CGReqNpcRepair((PMSG_REQ_NPCREPAIR *)aRecv, aIndex);
						break;
					case C2S_CS_NPC_UPGRADE: // was B2/07
						this->CGReqNpcUpgrade((PMSG_REQ_NPCUPGRADE *)aRecv, aIndex);
						break;
					case C2S_CS_GIVEUP: // was B2/02
						this->CGReqGiveUpCastleSiege((PMSG_REQ_GIVEUPCASTLESIEGE *)aRecv, aIndex);
						break;
					case C2S_CS_MONEY_DRAW_OUT: // was B2/10
						this->CGReqMoneyDrawOut((PMSG_REQ_MONEYDRAWOUT *)aRecv, aIndex);
						break;
					case C2S_CS_HUNTZONE_ENTER_SET: // was B2/1F
						this->CGReqCsSetEnterHuntZone((PMSG_REQ_CSHUNTZONEENTER *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_SELL: // was 0x33
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				CGSellRequestRecv((PMSG_SELLREQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_QUEST_INFO: // was 0xA0
			this->CGRequestQuestInfo(aIndex);
			break;
		case C2S_GUILD_INFO_SAVE: // was 0x55
			this->CGGuildMasterInfoSave(aIndex, (PMSG_GUILDINFOSAVE *)aRecv);
			break;
		case C2S_MUUN: // was 0x4E
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case 0x00:
						if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
						{
							this->CGMuunItemGetRequest((PMSG_MUUNITEM_GETREQUEST *)aRecv, aIndex);
						}
						break;
					case 0x08:
						g_CMuunSystem.CGMuunInventoryUseItemRecv((PMSG_USEITEM_MUUN_INVEN *)aRecv, aIndex);
						break;
					case 0x09:
						if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
						{
							CGMuunItemSellRequestRecv((PMSG_MUUN_ITEM_SELLREQUEST *)aRecv, aIndex);
						}
						break;
					case 0x11:
						g_CMuunSystem.CGReqRideSelect((PMSG_MUUN_RIDE_SELECT*)aRecv,aIndex);
						break;
					case 0x13:
						g_CMuunSystem.CGMuunExchangeItem((PMSG_REQ_MUUN_EXCHANGE *)aRecv, aIndex);
						break;
					case C2S_MUUN_23: // new, dump 140558E80
						this->CGReqMuun23((PMSG_REQ_MUUN_DISPLAY_OPTION *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_GREMORY_CASE: // was 0x4F (subcodes remapped)
			if ( aRecv[3] == C2S_GREMORYCASE_GET_ITEM ) // was 4F/02, dump 140439290
			{
				g_GremoryCase.CGReqGetItemFromGremoryCase((PMSG_ADD_GREMORYCASE_ITEM_TO_INVENTORY_REQ *)aRecv, aIndex);
			}
			else if ( aRecv[3] == 0x05 ) // was 4F/05, dump 1404390E0 (other subs are logged by the dump)
			{
				g_GremoryCase.CGReqOpenGremoryCase(aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_RAGE_ATTACK: // was 0x4A
			this->CGRageAttack(aRecv, aIndex);
			break;
		case C2S_DEVILSQUARE_MOVE: // was 0x90
			this->GCReqmoveDevilSquare((PMSG_REQ_MOVEDEVILSQUARE *)aRecv, aIndex, aLen);
			break;
		case C2S_CRYWOLF: // was 0xBD (subcodes remapped)
			if ( aRecv[3] == C2S_CRYWOLF_INFO ) // was BD/00, dump 140605A50
			{
				this->CGReqCrywolfInfo((PMSG_REQ_CRYWOLF_INFO *)aRecv, aIndex);
			}
			else if ( aRecv[3] == C2S_CRYWOLF_PLUS_CHAOSRATE ) // was BD/09, dump 140605C80
			{
				this->CGReqPlusChaosRate((PMSG_REQ_CRYWOLF_BENEFIT_PLUS_CHAOSRATE *)aRecv, aIndex);
			}
			else if ( aRecv[3] == C2S_CRYWOLF_ALTAR_CONTRACT ) // was BD/03, dump 140605B10 (other subs are logged by the dump)
			{
				this->CGReqAlatrContract((PMSG_REQ_CRYWOLF_ALTAR_CONTRACT *)aRecv, aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_CHAT: // was 0x00
			this->PChatProc((PMSG_CHATDATA *)aRecv, aIndex);
			break;
		case C2S_TRADE_OK: // was 0x3C
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTradeOkButtonRecv((PMSG_TRADE_OKBUTTON *)aRecv, aIndex);
			}
			break;
		case C2S_MOVE: // was 0xD4
			this->PMoveProc((PMSG_MOVE *)aRecv, aIndex);
			break;
		case C2S_QUEST_SET_STATE: // was 0xA2
			this->CGSetQuestState((PMSG_SETQUEST *)aRecv, aIndex);
			break;
		case C2S_MAGIC_ACTION: // new, dump 1405F5170 (sub 01) / 14061EE10
			if ( aRecv[3] == 1 )
			{
				this->CGMagicAttackAction((PMSG_REQ_MAGIC_ATTACK_ACTION *)aRecv, aIndex);
			}
			else if ( aRecv[3] == 4 )	// dump ProtocolCore 1405CB476: only sub 04 (favorite warps), others are logged
			{
				this->CGReq59_Other(aRecv, aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_GUILD_REQUEST: // was 0x50
			this->CGGuildRequestRecv((PMSG_GUILDJOINQ *)aRecv, aIndex);
			break;
		case C2S_PENTAGRAM: // was 0xEC (+ new mastery/wing/earring/channel subcodes)
			this->CGReqPentagram(aRecv, aIndex);
			break;
		case C2S_WAREHOUSE_PASSWORD: // was 0x83
			this->GCWarehouseRecivePassword(aIndex, (PMSG_WAREHOUSEPASSSEND *)aRecv);
			break;
		case C2S_CHAT_BLOCK: // new, dump 140619A00 / 14061A110
			if ( aRecv[3] == 0x01 || aRecv[3] == 0x02 )	// dump ProtocolCore 1405CB4C5: other subs are logged
			{
				this->CGReqChatBlock(aRecv, aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_RESTORE_ITEM: // was 0x6F (Cancel item sale -> Restore item, dump 14047CA30 / 14047D970 / 14061A810)
			if ( aRecv[3] == 0 )
			{
				g_CancelItemSale.CGReqSoldItemList(aIndex);
			}
			else if ( aRecv[3] == 1 )
			{
				g_CancelItemSale.CGReqEndCancelItemSale(aIndex);
			}
			else if ( aRecv[3] == 2 )	// dump: other subs are logged
			{
				// dump 14061A810: user index check and one request at a time
				if ( ObjectMaxRange(aIndex) == false || lpObj->Type != OBJ_USER )
				{
					g_Log.Add("[CGReqRestoreItem] aIndex is invalid. (%d)", aIndex);
				}
				else if ( lpObj->m_PlayerData->m_bRestoreItemRequest == true )
				{
					g_Log.Add("[RestoreItem][CGReqRestoreItem] [%s][%s]- Already this user request restoring item.", lpObj->AccountID, lpObj->Name);
				}
				else
				{
					lpObj->m_PlayerData->m_bRestoreItemRequest = true;
					g_CancelItemSale.CGReqReBuyItem((PMSG_REQ_REBUY_ITEM *)aRecv, aIndex);
					lpObj->m_PlayerData->m_bRestoreItemRequest = false;
				}
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_ITEM_EXCHANGE: // new, dump 14052ED70 (MiracleBoxShop) / 14061BA10 / 14061B8B0
			this->CGReqItemExchange70(aRecv, aIndex);
			break;
		case C2S_CHAOS_MIX: // was 0x86
			this->CGChaosBoxItemMixButtonClick((PMSG_CHAOSMIX *)aRecv, aIndex);
			break;
		case C2S_PET_ITEM_COMMAND: // was 0xA7 - dump ProtocolCore 1405CBE26 -> CGRequestPetItemCommand 1406009E0
			this->CGRequestPetItemCommand((PMSG_REQUEST_PET_ITEM_COMMAND *)aRecv, aIndex);
			break;
		case C2S_FRIEND_MEMO_DEL: // was 0xC8
			FriendMemoDelReq((PMSG_FRIEND_MEMO_DEL_REQ *)aRecv, aIndex);
			break;
		case C2S_BOSS_ZONE: // new (NixiesLake / God of Darkness), dump 140461D30..140431CB0
			this->CGReqBossZone(aRecv, aIndex);
			break;
		case C2S_LABYRINTH: // new, Labyrinth::CGReq* 140445620..140446190
			this->CGReqLabyrinth(aRecv, aIndex);
			break;
		case C2S_SOCKET_ITEM: // new, GameProtocol::CGReq*Seed* 14061BCC0..14061C530
			this->CGReqSocketItem(aRecv, aIndex);
			break;
		case C2S_PLAY_TIME: // new, dump 14046F6A0 / 14046F770
			this->CGReqPlayTime(aRecv, aIndex);
			break;
		case C2S_PERSONAL_STORE: // new PStore (CPersonalStore), was 0x3F, dump 14046C000..14046D5A0
			this->CGReqPersonalStore(aRecv, aIndex);
			break;
		case C2S_SKILLTREE_4TH: // new, dump 1400867C0 / 140086B50 / 140086F10
			this->CGReqSkillTree4th(aRecv, aIndex);
			break;
		case C2S_ITEM_DECOMPOSITION: // new, dump 14061CCC0
			g_ItemDecomposition.CGReqDecomposition(aRecv, aIndex);
			break;
		case C2S_PET_ITEM_INFO: // was 0xA9
			this->CGRequestPetItemInfo((PMSG_REQUEST_PET_ITEMINFO *)aRecv, aIndex);
			break;
		case C2S_ARTIFACT: // new (Artifact / AbilityCard / BossBattle), dump 1402A0DB0..1402A03B0
			if ( aRecv[3] == 0x10 && this->DataEncryptCheck(aIndex, protoNum, Encrypt) == FALSE )	// dump 1405CAE7C: 83:10 only
			{
				break;
			}
			this->CGReqArtifact(aRecv, aIndex);
			break;
		case C2S_GUILD_REQUEST_RESULT: // was 0x51
			this->CGGuildRequestResultRecv((PMSG_GUILDQRESULT *)aRecv, aIndex);
			break;
		case C2S_CHAOS_MULTIMIX_CHECK: // was 0x88
			g_MixSystem.CheckEmptySpace_MultiMix((PMSG_REQ_CHAOS_MULTIMIX_CHECK *)aRecv, aIndex);
			break;
		case C2S_ENCHANT_MIX_89: // new, dump ProtocolCore 1405CBD9D: the same call as E8:01 (CEnchantItemMix 14049FDF0)
			if ( aRecv[3] == 0x01 )
			{
				g_EnchantItemMix.CGReqEnchantItemMixButtonClick((PMSG_REQ_ENCHANT_ITEM_MIX *)aRecv, aIndex);
			}
			else
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_MAP_MOVE: // was 0x8E
			if (aRecv[3] == 0x02)
			{
				this->CGReqMapMove((PMSG_REQ_MAPMOVE *)aRecv, aIndex);
			}
			break;
		case C2S_INVENTORY_ITEM_MOVE: // was 0x24
			this->CGInventoryItemMove((PMSG_INVENTORYITEMMOVE *)aRecv, aIndex);
			break;
		case C2S_TRADE_REQUEST: // was 0x36
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTradeRequestSend((PMSG_TRADE_REQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_PARTY_REQUEST_RESULT: // was 0x41
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGPartyRequestResultRecv((PMSG_PARTYREQUESTRESULT *)aRecv, aIndex);
			}
			break;
		case C2S_MISC_97: // new group (SeasonPass / DeathExpPotion / Mine / WingVoucher / PetTrainer...), was 0x4C for Mine
			this->CGReqMisc97(aRecv, aIndex, aLen);
			break;
		case C2S_RENA_CHANGE_ZEN: // was 0x98
			this->GCUseRenaChangeZenRecv((PMSG_EXCHANGE_EVENTCHIP *)aRecv, aIndex);
			break;
		case C2S_TRADE_MONEY: // was 0x3A
			this->CGTradeMoneyRecv((PMSG_TRADE_GOLD *)aRecv, aIndex);
			break;
		case C2S_PARTY_DEL_USER: // was 0x43
			if ( this->PacketCheckTime(aIndex) == TRUE )
			{
				this->CGPartyDelUser((PMSG_PARTYDELUSER *)aRecv, aIndex, 1);
			}
			break;
		case C2S_RELATIONSHIP_JOIN_BREAKOFF: // was 0xE5
			CGRelationShipReqJoinBreakOff((PMSG_RELATIONSHIP_JOIN_BREAKOFF_REQ *)aRecv, aIndex);
			break;
		case C2S_SHOP_OPEN: // new, dump 140620C40 (sends the shop item list, 9.5 did it from CGTalkRequestRecv)
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )	// dump ProtocolCore: DataEncryptCheck 1405CA850
			{
				this->CGReqShopItemList(aRecv, aIndex);
			}
			break;
		case C2S_ITEM_DROP: // was 0x23
			this->CGItemDropRequest((PMSG_ITEMTHROW *)aRecv, aIndex, 0);
			break;
		case C2S_BLOODCASTLE_ENTER: // was 0x9A
			this->CGRequestEnterBloodCastle((PMSG_REQ_MOVEBLOODCASTLE*)aRecv, aIndex, aLen);
			break;
		case C2S_FRIEND_MEMO_SEND: // was 0xC5
			FriendMemoSend((PMSG_FRIEND_MEMO *)aRecv, aIndex);
			break;
		case C2S_DUEL: // same head (0xAA)
			this->CGDuelProtocol(aRecv, aIndex);
			break;
		case C2S_AUTO_STAT: // new, dump 14009A710
			if ( aRecv[3] == 0 )
			{
				this->CGReqAutoStatSave((PMSG_REQ_AUTOSTAT_SAVE *)aRecv, aIndex);
			}
			break;
		case C2S_MUBOT_SAVE: // same head (0xAE)
			this->CGReqMuBotSaveData(aIndex, reinterpret_cast<PMSG_MUBOT_DATASAVE *>(aRecv));
			break;
		case C2S_CHAOSCASTLE: // same head (0xAF)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch ( lpDef->subcode )
				{
					case 0x01:
						this->CGRequestEnterChaosCastle((PMSG_REQ_MOVECHAOSCASTLE *)aRecv, aIndex, aLen);
						break;
					case 0x02:
						this->CGRequestRepositionUserInChaosCastle((PMSG_REQ_REPOSUSER_IN_CC *)aRecv, aIndex);
						break;
					case 0x03:
						CGReqCCF_DayTime(aIndex);
						break;
					case 0x05:
						CGReqCCF_EnterCheck(aIndex);
						break;
					case 0x06:
						CGRequestRepositionUserInCCF((PMSG_REQ_REPOSUSER_IN_CCF *)aRecv, aIndex);
						break;
					case 0x07:
						CGReq_CCF_Ranking((PMSG_REQ_CCF_RANKING *)aRecv, aIndex);
						break;
					case 0x08:
						CG_CCF_UI_OnOff((PMSG_CCF_UI_ONOFF *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_LIVE_CLIENT: // was 0x0E
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )	// dump ProtocolCore 1405CACB9
			{
				this->CGLiveClient((PMSG_CLIENTTIME *)aRecv, aIndex);
			}
			break;
		case C2S_QUEST_ZONE: // new group (4th/5th class quest, EvoMon, Harmony renewal), dump 140083290..14061FC70
			this->CGReqQuestZoneB1(aRecv, aIndex);
			break;
		case C2S_GUILD_MASTER_ANSWER: // was 0x54
			this->CGGuildMasterAnswerRecv((PMSG_GUILDMASTERANSWER *)aRecv, aIndex);
			break;
		case C2S_CS_REG_GUILD_LIST: // same head (0xB4)
			this->CGReqCsRegGuildList((PMSG_REQ_CSREGGUILDLIST *)aRecv, aIndex);
			break;
		case C2S_CS_ATTK_GUILD_LIST: // same head (0xB5)
			this->CGReqCsAttkGuildList((PMSG_REQ_CSATTKGUILDLIST *)aRecv, aIndex);
			break;
		case C2S_CASTLE_OWNER: // same head (0xB9)
			if ( aRecv[3] == 0x02 )
			{
				this->CGReqGuildMarkOfCastleOwner((PMSG_REQ_GUILDMARK_OF_CASTLEOWNER *)aRecv, aIndex);
			}
			else if ( aRecv[3] == 0x05 )
			{
				CGReqCastleHuntZoneEntrance((PMSG_REQ_MOVE_TO_CASTLE_HUNTZONE *)aRecv, aIndex);
			}
			break;
		case C2S_ELEMENTAL_BOX_MIX: // new, dump 1406053B0 (0xBC was JewelMix in 9.5)
			this->CGReqElementalBoxMix((PMSG_REQ_ELEMENTAL_BOX_MIX *)aRecv, aIndex);
			break;
		case C2S_NPC_TALK: // was 0x30
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTalkRequestRecv((PMSG_TALKREQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_MUHELPER_PLUS: // new, dump 140458D70
			this->CGReqMuHelperPlusSave((PMSG_MUHELPERPLUS_DATA *)aRecv, aIndex);
			break;
		case C2S_EVENT_BF: // same head (0xBF) + new MuHelperPlus / ITL subcodes
			this->CGReqEventBF(aRecv, aIndex, aLen);
			break;
		case C2S_MAGIC_ATTACK: // was 0x19
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGMagicAttack(aRecv, aIndex);
			}
			break;
		case C2S_FRIEND_MEMO_READ: // was 0xC7
			FriendMemoReadReq((PMSG_FRIEND_READ_MEMO_REQ *)aRecv, aIndex);
			break;
		case C2S_POSITION_SET: // was 0x15
			this->RecvPositionSetProc((PMSG_POSISTION_SET *)aRecv, aIndex, true);	// dump 1405CAD23
			break;
		case C2S_TARGET_TELEPORT: // was 0xB0
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGTargetTeleportRecv((PMSG_TARGET_TELEPORT *)aRecv, aIndex);
			}
			break;
		case C2S_BUY: // was 0x32
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGBuyRequestRecv((PMSG_BUYREQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_FRIEND_STATE: // was 0xC4, dump ProtocolCore 1405CC083 -> FriendStateClientRecv 1403D9440 (the port sent the memo list)
			FriendStateClientRecv((PMSG_FRIEND_STATE_C *)aRecv, aIndex);
			break;
		case C2S_GUILD_DEL_USER: // was 0x53
			this->CGGuildDelUser((PMSG_GUILDDELUSER *)aRecv, aIndex);
			break;
		case C2S_ITEM_GET: // was 0x22
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGItemGetRequest((PMSG_ITEMGETREQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_TRADE_RESPONSE: // was 0x37
			this->CGTradeResponseRecv((PMSG_TRADE_RESPONSE *)aRecv, aIndex);
			break;
		case C2S_UBF: // same head (0xCD)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch( lpDef->subcode )
				{
					case 0x01:
						this->CGReqUBFMyCharacterInfo((PMSG_REQ_UBF_INFO *)aRecv, aIndex);
						break;
					case 0x02:
						this->CGReqUBFJoin((PMSG_REQ_UBF_JOIN *)aRecv, aIndex);
						break;
					case 0x06:
						this->CGReqUBFGetReward((PMSG_REQ_GET_REWARD *)aRecv, aIndex);
						break;
					case 0x07:
						this->CGReqUBFCancel((PMSG_REQ_UBF_CANCEL *)aRecv, aIndex);
						break;
					default:
						this->CGReqUBFGetRealName((PMSG_REQ_UBF_REAL_NAME *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_NPC_CHECK: // same head (0xD0) + new subcodes
			this->CGReqNpcCheckD0(aRecv, aIndex);
			break;
		case C2S_KANTURU: // same head (0xD1)
			if ( aRecv[3] == 1 )	// dump 140605D10
			{
				this->GCReqEnterKanturuBossMap((PMSG_REQ_ENTER_KANTURU_BOSS_MAP *)aRecv, aIndex);
			}
			else if ( aRecv[3] == 0 )	// dump 140605CE0
			{
				this->CGReqKanturuStateInfo((PMSG_REQ_KANTURU_STATE_INFO *)aRecv, aIndex);
			}
			else	// dump ProtocolCore: other subs are logged
			{
				this->LogUnknownSubcode(aRecv, aIndex);
			}
			break;
		case C2S_CASHSHOP: // same head (0xD2)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch ( lpDef->subcode )
				{
					case 0x01:
						g_CashShop.CGCashPoint(lpObj);
						break;
					case 0x02:
						g_CashShop.CGCashShopOpen(lpObj, (PMSG_REQ_INGAMESHOPOPEN *)aRecv);
						break;
					case 0x03:
						g_CashShop.CGCashItemBuy(lpObj, (PMSG_REQ_INGAMESHOP_ITEMBUY *)aRecv);
						break;
					case 0x04:
						g_CashShop.CGCashItemGift(lpObj, (PMSG_REQ_CASHITEM_GIFT *)aRecv);
						break;
					case 0x05:
						g_CashShop.CGCashInventoryItemCount(lpObj, (PMSG_REQ_INGAMESHOP_INVENTORY *)aRecv);
						break;
					case 0x0B:
						g_CashShop.CGCashInventoryItemUse(lpObj, (PMSG_REQ_INGAMESHOP_ITEMUSE *)aRecv);
						break;
					case 0x0F: // new, dump 140315710
					case 0x10: // new, dump 140313250
						this->CGReqCashShop(aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_GUILD_LIST_ALL: // was 0x52
			this->CGGuildListAll(aIndex);
			break;
		case C2S_D7: // new, dump 1403E91B0
			this->CGReqD7(aRecv, aIndex);
			break;
		case C2S_DSF: // same head (0xDB)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch ( lpDef->subcode )
				{
					case 0x00:
						this->CGReqDSFSchedule(aIndex);
						break;
					case 0x01:
						GDReqDSFCanPartyEnter(aIndex);
						break;
					case 0x02:
						this->CGReqAcceptEnterDSF((PMSG_REQ_DSF_ACCEPTENTER *)aRecv, aIndex);
						break;
					case 0x03:
						this->CGReqDSFGoFinalParty((PMSG_REQ_DSF_GO_FINAL_PARTY_INFO *)aRecv, aIndex);
						break;
					case 0x09:	// dump ProtocolCore 1405CC494: calls 140081830, an empty function (bare ret); the 9.5 reward request is gone
						break;
				}
			}
			break;
		case C2S_DSN: // new, dump 140617D70 / 140618240
			this->CGReqDSN(aRecv, aIndex);
			break;
		case C2S_PARTY_REQUEST: // was 0x40
			if ( this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )
			{
				this->CGPartyRequestRecv((PMSG_PARTYREQUEST *)aRecv, aIndex);
			}
			break;
		case C2S_GUILD_ASSIGN_STATUS: // same head (0xE1)
			this->CGGuildAssignStatus((PMSG_GUILD_ASSIGN_STATUS_REQ *)aRecv, aIndex);
			break;
		case C2S_GUILD_WAR_RESULT: // was 0x61
			this->GCGuildWarRequestSendRecv((PMSG_GUILDWARSEND_RESULT *)aRecv, aIndex);
			break;
		case C2S_GUILD_VIEWPORT: // was 0x66
			this->GCGuildViewportInfo((PMSG_REQ_GUILDVIEWPORT *)aRecv, aIndex);
			break;
		case C2S_RELATIONSHIP_ANS: // same head (0xE6)
			this->CGRelationShipAnsJoinBreakOff((PMSG_RELATIONSHIP_JOIN_BREAKOFF_ANS *)aRecv, aIndex);
			break;
		case C2S_MEMBER_POS: // same head (0xE7)
			if ( aRecv[3] == 0x01 )
			{
				this->CGReqSendMemberPosInfoStart(aIndex);
			}
			else if ( aRecv[3] == 0x03 )
			{
				this->GCReqSendNpcPosInfo((PMSG_REQ_NPC_POSITION *)aRecv, aIndex);
			}
			break;
		case C2S_ITEM_MIX_E8: // new (EnchantItemMix / bundle / overlap split), dump 14049FDF0..14061CEE0
			this->CGReqItemMixE8(aRecv, aIndex);
			break;
		case C2S_UNION_LIST: // same head (0xE9)
			this->CGUnionList((PMSG_UNIONLIST_REQ *)aRecv, aIndex);
			break;
		case C2S_UNION_KICKOUT: // same head (0xEB)
			this->CGRelationShipReqKickOutUnionMember((PMSG_KICKOUT_UNIONMEMBER_REQ *)aRecv, aIndex);
			break;
		case C2S_GUILD_MATCHING: // same head (0xED)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case 0:
						this->CGReqGuildMatchingList((PMSG_REQ_GUILDMATCHINGLIST *)aRecv, aIndex);
						break;
					case 1:
						this->CGReqGuildMatchingListSearchWord((PMSG_REQ_GUILDMATCHINGLISTSEARCHWORD *)aRecv, aIndex);
						break;
					case 2:
						this->CGReqRegGuildMatchingList((PMSG_REQ_REGGUILDMATCHINGDATA *)aRecv, aIndex);
						break;
					case 3:
						this->CGReqCancelGuildMatchingList((PMSG_REQ_CANCEL_GUILDMATCHINGLIST *)aRecv, aIndex);
						break;
					case 4:
						this->CGReqJoinGuildMatching((PMSG_REQ_JOIN_GUILDMATCHING *)aRecv, aIndex);
						break;
					case 5:
						this->CGReqCancelJoinGuildMatching(aIndex);
						break;
					case 6:
						this->CGReqAllowJoinGuildMatching((PMSG_REQ_ALLOW_JOIN_GUILDMATCHING *)aRecv, aIndex);
						break;
					case 7:
						this->CGReqGetAllowListJoinGuildMatching((PMSG_REQ_ALLOWLIST_GUILDMATCHING *)aRecv, aIndex);
						break;
					case 8:
						this->CGReqGetWaitStateListGuildMatching(aIndex);
						break;
				}
			}
			break;
		case C2S_PARTY_MATCHING: // same head (0xEF) + new subcodes
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case 0:
						this->CGReqRegWantedPartyMember((PMSG_REQ_REG_WANTED_PARTYMEMBER *)aRecv, aIndex);
						break;
					case 1:
						this->CGReqGetPartyMatchingList((PMSG_REQ_GET_PARTYMATCHINGLIST *)aRecv, aIndex);
						break;
					case 2:
						this->CGReqJoinMemberPartyMatching((PMSG_REQ_MEMBERJOIN_PARTYMATCHINGLIST *)aRecv, aIndex);
						break;
					case 3:
						this->CGReqMemberJoinStateList((PMSG_REQ_MEMBERJOIN_STATELIST_PARTYMATCHING *)aRecv, aIndex);
						break;
					case 4:
						this->CGReqMemberJoinStateListLeader((PMSG_REQ_WAITLIST_PARTYMATCHING *)aRecv, aIndex);
						break;
					case 5:
						this->CGReqAcceptJoinMemberPartyMatching((PMSG_REQ_ACCEPTMEMBER_PARTYMATCHING *)aRecv, aIndex);
						break;
					case 6:
						this->CGReqCancelPartyMatching((PMSG_REQ_CANCEL_JOIN_PARTYMATCHING *)aRecv, aIndex);
						break;
					case 0x07: // new, GameProtocol::CGReqPartyLeaderChange 14060DF20
					case 0x25: // new, dump 14060E230
					case 0x26: // new, dump 14060E2D0
						this->CGReqPartyMatching(aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_QUEST_EXP: // same head (0xF6), subcodes reworked (GuideQuest / MuQuest)
			this->CGReqQuestGroup(aRecv, aIndex);
			break;
		case C2S_MAPSERVER_AUTH: // was B1/01
			if ( aRecv[3] == 0x01 && this->DataEncryptCheck(aIndex, protoNum, Encrypt) != FALSE )	// dump ProtocolCore 1405CB57A: sub 01 + DataEncryptCheck
			{
				this->CGReqMapSvrAuth((PMSG_REQ_MAPSERVERAUTH *)aRecv, aIndex);
			}
			break;
		case C2S_GENS_ARCA: // same head (0xF8)
			{
				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case 0x01:
						this->CGReqRegGensMember((_tagPMSG_REQ_REG_GENS_MEMBER *)aRecv, aIndex);
						break;
					case 0x03:
						this->CGReqSecedeGensMember((_tagPMSG_REQ_SEGEDE_GENS_MEMBER *)aRecv, aIndex);
						break;
					case 0x09:
						this->CGReqGensReward((_tagPMSG_GENS_REWARD_CODE *)aRecv, aIndex);
						break;
					case 0x0B:
						this->CGReqGensMemberInfo((_tagPMSG_REQ_GENS_INFO *)aRecv, aIndex);
						break;
					case 0x20:
						this->CGReqAcheronEnter((_tagPMSG_REQ_ACHERON_ENTER *)aRecv, aIndex);
						break;
					case 0x30:
						this->CGReqArcaBattleGuildMasterJoin((_tagPMSG_REQ_ARCA_BATTLE_JOIN *)aRecv, aIndex);
						break;
					case 0x32:
						this->CGReqArcaBattleGuildMemberJoin((_tagPMSG_REQ_ARCA_BATTLE_JOIN *)aRecv, aIndex);
						break;
					case 0x34:
						this->CGReqArcaBattleEnter((_tagPMSG_REQ_ARCA_BATTLE_ENTER *)aRecv, aIndex);
						break;
					case 0x36:
						this->CGReqArcaBattleBootyExchange(aIndex);
						break;
					case 0x41:
						this->CGReqRegisteredMemberCnt(aIndex);
						break;
					case 0x43:
						g_ArcaBattle.CGReqMarkReg(aIndex);
						break;
					case 0x45:
						g_ArcaBattle.CGReqMarkRank(aIndex);
						break;
					case 0x4B:
						g_AcheronGuardianEvent.CGReqAcheronEventEnter((_tagPMSG_REQ_ACHERON_EVENT_ENTER *)aRecv, aIndex);
						break;
				}
			}
			break;
		case C2S_CUSTOM_FA: // same head (0xFA) + new subcodes
			{
				if (aRecv == NULL || aLen < (int)sizeof(PBMSG_HEAD2))
				{
					break;
				}

				if (aRecv[0] != 0xC1)	// dump: C2 FA:31 / FA:32 of the LuaAPI plugin, C3 / C4 ignored
				{
					if (aRecv[0] == 0xC2 && aLen >= (int)sizeof(PWMSG_HEAD2))
					{
						if (aRecv[4] == 0x31)
						{
							g_LuaPlugin.CGWindowUse(aRecv, aIndex);	// dump 140623050
						}
						else if (aRecv[4] == 0x32)
						{
							g_LuaPlugin.CGLuaPacket(aRecv, aIndex);	// dump 140623500
						}
					}
					break;
				}

				PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

				switch (lpDef->subcode)
				{
					case 0x31:	// Lua window open, dump 140622D50
						g_LuaPlugin.CGWindowOpen(aRecv, aIndex);
						break;
					case 0x32:	// Lua packet (C1 form), dump 140623500
						g_LuaPlugin.CGLuaPacket(aRecv, aIndex);
						break;
					case 0x09:
						gObjUseSkill.SkillChangeUse(lpObj->m_Index);
						DGGuildMemberInfoRequest(aIndex);
						break;
					case 0x0A:
						this->CGReqAntihackBreach(aIndex, (PMSG_ANTIHACK_BREACH *)aRecv);
						break;
					case 0x0D:
						this->CGReqFileCrcRecv(aIndex, (PMSG_REQ_CRCDATA *)aRecv);
						break;
					case 0x11:
						this->CGReqAntihackCheck(aIndex, (PMSG_ANTIHACK_CHECK *)aRecv);
						break;
					case 0x15:
						this->CGRecvHitHackValues(aIndex,(PMSG_SEND_HITHACK_INFO*)aRecv);
						break;
					case 0x2B:	// dump 1400AA470
						g_ItemBankMng.CGReqBuy((PMSG_REQ_ITEMBANK*)aRecv, aIndex, aLen);
						break;
					case 0x2C:	// CGReqItemBankStoreItem 1400AACD0
						g_ItemBankMng.CGReqStoreItem((PMSG_REQ_ITEMBANK*)aRecv, aIndex, aLen);
						break;
					case 0x2D:	// CGReqItemBankWithdrawItem 1400AB5A0
						g_ItemBankMng.CGReqWithdrawItem((PMSG_REQ_ITEMBANK*)aRecv, aIndex, aLen);
						break;
					case 0x2F:	// CGReqDailyRewardGet 1400A11C0
						g_DailyRewards.CGReqGet((PMSG_REQ_DAILYREWARD_GET *)aRecv, aIndex);
						break;
					default: // new: reset, rankings, client pause, mass stats, reconnect, FPS check (dump 1405CA8B0 case 250)
						this->CGReqCustomFA(aRecv, aIndex);
						break;
				}
			}
			break;
		default:
			g_Log.AddC(TColor::Red, "error-L2 : account:%s name:%s HEAD:%x (%s,%d) State:%d",
				lpObj->AccountID, lpObj->Name, protoNum, __FILE__, __LINE__, lpObj->Connected);
			this->GCSendDisableReconnect(aIndex);
			break;
	}
}

void GameProtocol::MsgSendV2(LPOBJ lpObj, unsigned char* Msg, int size)
{
	for ( int n=0;n<MAX_VIEWPORT;n++)
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_USER )
		{
			if ( lpObj->VpPlayer2[n].state != 0 )
			{
				IOCP.DataSend(lpObj->VpPlayer2[n].number, Msg, size);
			}
		}
	}
}

// dump 1405CE430 (S22 layout of the live packet in PMSG_CLIENTTIME)
// dump 140402250: CRC of the 40 bytes of the login HWID (shift left, xor 0x10213465 while bit 15 is set)
static DWORD GetHWIDCrc(BYTE * lpHWID)
{
	DWORD dwCrc = 0;

	for (int i = 0; i < 40; i++)
	{
		dwCrc ^= (DWORD)lpHWID[i] << 8;

		for (int n = 0; n < 8; n++)
		{
			dwCrc = ((dwCrc & 0x8000) != 0) ? ((dwCrc << 1) ^ 0x10213465) : (dwCrc << 1);
		}
	}

	return dwCrc;
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1405CE430/sub_1405CFFE0/sub_1405D02C0/sub_1402E0490: ConnectCheckTime uses their QWORD monotonic store to OBJECT+38.
void GameProtocol::CGLiveClient(PMSG_CLIENTTIME* lpClientTime, short aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected > PLAYER_CONNECTED)
	{
		lpObj->ConnectCheckTime = GetTickCount64();
	}

	// S22: the client DLL sends "<GS version> <build>", the dump builds it with "%s %s" from 1409F32B8 / 1409F32C4
	char szRequired[32];
	char szVersion[sizeof(lpClientTime->Version) + 1];

	sprintf(szRequired, "%s %s", GAMESERVER_VERSION, GAMESERVER_BUILD);
	memcpy(szVersion, lpClientTime->Version, sizeof(lpClientTime->Version));
	szVersion[sizeof(lpClientTime->Version)] = 0;

	if (strcmp(szVersion, szRequired) != 0)
	{
		g_Log.AddC(TColor::Red, "[%s][%s][Error] Invalid Game Client DLL [Required:%s][Current:%s]", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr, szRequired, szVersion);

		if (g_ConfigRead.antihack.isInvalidDLLVersionDC)
		{
			// this->GCSendDisableReconnect(aIndex);
			this->GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(lpObj->m_iLangID, 547));
			gObjCloseSet(aIndex, 0);
			return;
		}
	}

	// S22: the client tick is no longer sent (the 9.5 CheckSpeedHack tick bookkeeping is gone from the dump)

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	if (lpObj->Connected == PLAYER_PLAYING)
	{
		GCSendServerTime(aIndex); // dump 1405CE583: FA:08 with the server time on every live packet

		if (lpObj->m_AttackSpeed < lpClientTime->AttackSpeed || lpObj->m_MagicSpeed < lpClientTime->MagicSpeed)
		{
			g_Log.AddC(TColor::Red, "[%s][%s][%s] ClientHack Detected : Editing AttackSpeed [%d][%d] [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_AttackSpeed, lpClientTime->AttackSpeed, lpObj->m_MagicSpeed, lpClientTime->MagicSpeed);
			AntiHackLog->Output("[%s][%s][%s] ClientHack Detected : Editing AttackSpeed [%d][%d] [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_AttackSpeed, lpClientTime->AttackSpeed, lpObj->m_MagicSpeed, lpClientTime->MagicSpeed);

			lpObj->m_AttackSpeedHackDetectedCount++;

			if (lpObj->m_AttackSpeedHackDetectedCount >= 3)
			{
				this->GCSendDisableReconnect(aIndex);
				// IOCP.CloseClient(aIndex);
				return;
			}
		}

		else
		{
			lpObj->m_AttackSpeedHackDetectedCount = 0;
		}

		// dump 1405CE6AA: a PC client sends the CRC of the HWID it gave at login; a different one is a forged client
		if (lpObj->m_iHandshakePlatform == 0)
		{
			DWORD dwCrc = GetHWIDCrc((BYTE*)lpObj->m_PlayerData->HWID);

			if (dwCrc != lpClientTime->dwHWIDCrc)
			{
				g_Log.AddC(TColor::Red, "[%s][%s] HWID CRC MISMATCH %d : %d", lpObj->AccountID, lpObj->Name, dwCrc, lpClientTime->dwHWIDCrc);
				AntiHackLog->Output("[%s][%s] HWID CRC MISMATCH %d : %d", lpObj->AccountID, lpObj->Name, dwCrc, lpClientTime->dwHWIDCrc);
				this->GCSendDisableReconnect(aIndex);
				return;
			}
		}
	}

	if (g_ConfigRead.antihack.EnabledAgiCheck == false)
	{
		return;
	}

	// dump 1405CE762: the S22 client does not report its agility any more (+0x11 is never read); only the counter is reset
	EnterCriticalSection(&lpObj->m_PlayerData->AgiCheckCriti);

	if (GetTickCount() - lpObj->m_PlayerData->AgilityCheckDelay >= g_ConfigRead.antihack.AgilityDelayCheckTime)
	{
		lpObj->m_PlayerData->AgilityCheckCount = 0;
	}

	LeaveCriticalSection(&lpObj->m_PlayerData->AgiCheckCriti);
}




















void GameProtocol::GCResultSend(int aIndex, BYTE headcode, BYTE result)
{
	PMSG_DEFRESULT pResult;

	PHeadSetB((LPBYTE)&pResult, headcode, sizeof(pResult));
	pResult.result = result;
	
	IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
}



void GameProtocol::ChatSend(LPOBJ lpObj, char* szChat)
{
	int len = strlen(szChat);

	if ( len < 1 )
		return;

	if ( len > MAX_CHAT_LEN-1 )
		return;

	PMSG_CHATDATA_NUMBER pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x01, len+6);
	strcpy(pMsg.chatmsg, szChat);
	pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);

	this->MsgSendV2(lpObj, (UCHAR*)&pMsg, pMsg.h.size);
}







void GameProtocol::AllSendServerMsg( char* chatmsg)
{
	PMSG_NOTICE pNotice;
	
	TNotice::MakeNoticeMsg((TNotice*)&pNotice, 0x00,  chatmsg);

	for ( int n = g_ConfigRead.server.GetObjectStartUserIndex() ; n < g_ConfigRead.server.GetObjectMax() ; n++)
	{
		if ( gObj[n].Connected == PLAYER_PLAYING )
		{
			if ( gObj[n].Type == OBJ_USER )
			{
				IOCP.DataSend(n, (unsigned char*)&pNotice , pNotice.h.size );
			}
		}
	}
}



void GameProtocol::DataSendAll(unsigned char* lpMsg, int iMsgSize)
{			
	for ( int n = g_ConfigRead.server.GetObjectStartUserIndex() ; n < g_ConfigRead.server.GetObjectMax() ; n++)
	{
		if ( gObj[n].Connected == PLAYER_PLAYING )
		{
			if ( gObj[n].Type == OBJ_USER )
			{
				IOCP.DataSend(n, (unsigned char*)lpMsg , iMsgSize );
			}
		}
	}
}




void GameProtocol::ChatTargetSend(LPOBJ lpObj, char * szChat, int senduser)
{
	int len = strlen(szChat);

	if ( len < 1 || len > MAX_CHAT_LEN-1)
		return;

	PMSG_CHATDATA_NUMBER pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x01, len+6);
	strcpy(pMsg.chatmsg, szChat);
	pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);
	pMsg.chatmsg[len+1] = 0;

	IOCP.DataSend(senduser, (UCHAR*)&pMsg, pMsg.h.size);
}



struct CHAT_LOG_DATA
{
	PBMSG_HEAD h;	// C1:02
	WORD wServer;	// 4
	char AccountID[11];	// 6
	char Name[11];	// 11
	BYTE btType;	// 1C
	char szChatMsg[90];	// 1D
	char szTargetName[5][11];	// 5A
};

void GameProtocol::PChatProc(PMSG_CHATDATA * lpChat, short aIndex)
{
	if(!ObjectMaxRange(aIndex))
		return;

	int n;
	LPOBJ lpObj = &gObj[aIndex];
	int number;
	int slen = strlen(lpChat->chatmsg);

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	if ( slen < 1 )
		return;

	if ( slen >= 62 )	// dump PChatProc 1405CEC3F: the S22 client chat packet is 75 bytes (62 characters at +0x0D)
	{
		g_Log.Add("[Anti-HACK][PChatProc][%s][%s] Chat Message Len : %d", lpObj->AccountID, lpObj->Name, slen);
		return;
	}

	if(GetTickCount() -  lpObj->m_ChatFloodTime < 1000)
	{
		lpObj->m_ChatFloodCount++;

		if(lpObj->m_ChatFloodCount > 6)
		{
			g_Log.AddC(TColor::Red, "lpObj->m_ChatFloodCOunt > 6");
			this->GCSendDisableReconnect(aIndex);
			//IOCP.CloseClient(aIndex);
			return;
		}
	}

	else
	{
		lpObj->m_ChatFloodCount = 0;
	}

	lpObj->m_ChatFloodTime = GetTickCount();

	// show what players write in the server window (commands are not shown, except /post)
	if (lpChat->chatmsg[0] != '/' || _strnicmp(lpChat->chatmsg, "/post ", 6) == 0)
	{
		char szLine[160];
		SYSTEMTIME stChat;
		GetLocalTime(&stChat);
		_snprintf_s(szLine, sizeof(szLine), _TRUNCATE, "%02d:%02d %.10s: %.62s", stChat.wHour, stChat.wMinute, lpObj->Name, lpChat->chatmsg);
		GspChatAdd(szLine);
	}

	char szId[MAX_ACCOUNT_LEN+1];
	szId[MAX_ACCOUNT_LEN] = 0;
	CHAT_LOG_DATA pChatMsg;

	if (g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		memcpy(szId, gObj[aIndex].Name, MAX_ACCOUNT_LEN);
	}

	else
	{
		memcpy(szId, gObj[aIndex].m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		char szBuff[100];
		memset(szBuff, 0x00, sizeof(szBuff));

		if (lpChat->chatmsg[0] != '!' &&
			lpChat->chatmsg[0] != '`' &&
			lpChat->chatmsg[0] != '@' &&
			lpChat->chatmsg[0] != '$' &&
			lpChat->chatmsg[0] != '~')
		{
			if (lpChat->chatmsg[0] == '/')
			{
				sprintf(szBuff, "%s", lpChat->chatmsg);
			}

			else
			{
				sprintf(szBuff, "[#%d]%s", gObj[aIndex].m_PlayerData->m_nServerCodeOfHomeWorld, lpChat->chatmsg);
			}
		}

		else
		{
			sprintf(szBuff, "%c[#%d]%s", lpChat->chatmsg[0], gObj[aIndex].m_PlayerData->m_nServerCodeOfHomeWorld, lpChat->chatmsg);
		}

		int nSize = strlen(szBuff) - slen;
		lpChat->h.size += nSize;
		memcpy(lpChat->chatmsg, szBuff, lpChat->h.size);
	}

	memcpy(lpChat->chatid, szId, MAX_ACCOUNT_LEN);
	// S22 chat fix: incoming C2S_CHAT has headcode 0x53, while main.exe 1.21.28.0 ReceiveChat (0x00FECFCF) expects S2C 0x00
	lpChat->h.headcode = 0x00;
	int szTargetNameCount = 0;

	if ( gWriteChatLog )
	{
		pChatMsg.h.c = 0xC1;
		pChatMsg.h.headcode = 0x02;
		memcpy(pChatMsg.AccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
		memcpy(pChatMsg.Name, gObj[aIndex].Name, MAX_ACCOUNT_LEN);
		pChatMsg.AccountID[MAX_ACCOUNT_LEN] = 0;
		pChatMsg.Name[MAX_ACCOUNT_LEN] = 0;
		pChatMsg.wServer = g_ConfigRead.server.GetGameServerCode();
		pChatMsg.btType = 0xFF;
	}

	MsgLog->Output("[%s][%s]: %s",gObj[aIndex].AccountID,gObj[aIndex].Name,lpChat->chatmsg);

	if ( (lpObj->Penalty&2)==2)
		return;

	if ( lpObj->m_PlayerData->m_bSecurityCheck == false )
	{
		char seps[2] = " ";
		char string[256];
		char * szCmdToken;
		strcpy(string, lpChat->chatmsg);
		szCmdToken = strtok(string, seps);

		if (g_ConfigRead.data.common.CustomLockCaoz == true)	// dump 1405CEBB0 -> 140424D00: chat goes on, only some commands
		{
			if (lpChat->chatmsg[0] == '/' && cManager.IsCmdAllowedLocked(cManager.GetCmd(szCmdToken)) == false)
			{
				return;
			}
		}
		else if (lpChat->chatmsg[0] != '/' || cManager.GetCmd(szCmdToken) != 431)
		{
			return;
		}
	}
	
	switch ( lpChat->chatmsg[0] )
	{
		case '!':	// Global Announcement
			if ( slen > 2 )
			{
				if ( (lpObj->AuthorityCode&1)==1)
				{
					if(lpChat->chatmsg[1] == '!')
					{
						char Msg[128];
						sprintf(Msg, "[%s][%s]: %s", g_ConfigRead.server.GetServerName(), lpObj->Name, &lpChat->chatmsg[2]);
						GS_GDReqMapSvrMsgMultiCast(g_MapServerManager.GetMapSvrGroup(), Msg);

						g_Log.Add("Announcement: %s %s %s", gObj[aIndex].AccountID, gObj[aIndex].Name, &lpChat->chatmsg[2]);

						if ( gWriteChatLog )
						{
							memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[2], MAX_CHAT_LEN-1);
							pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
							pChatMsg.btType = 0x03;
						}
						return;
					}
					else
					{

						PMSG_NOTICE pNotice;
						TNotice::MakeNoticeMsgEx(&pNotice, 0, "%s : %s", lpObj->Name, &lpChat->chatmsg[1]);
						TNotice::SendNoticeToAllUser(&pNotice);

						g_Log.Add("Announcement: %s %s %s", gObj[aIndex].AccountID, gObj[aIndex].Name, &lpChat->chatmsg[1]);

						if ( gWriteChatLog )
						{
							memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[1], MAX_CHAT_LEN-1);
							pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
							pChatMsg.btType = 0x03;
						}
						return;
					}
				}
			}
			break;
		case '/':	// Command
			if ( slen > 2 )
			{
				if ( g_LimitedUseCommand.CheckCommand(aIndex, lpChat->chatmsg) == false &&	// dump PChatProc 14034A910
					g_StatsSystem.ChatCommand(aIndex, lpChat->chatmsg) == false )	// Plugins\StatsSystem.xml <Command Tag> (dump PChatProc 1405CEF97)
				{
					cManager.ManagementProc(lpObj, lpChat->chatmsg, aIndex);
				}

				return;
			}
			break;
	}

	// Other Commands
	if ( lpObj->ChatLimitTime > 0 )
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,139), lpObj->ChatLimitTime);
		return;
	}
	
	// Party Message
	if ( lpChat->chatmsg[0] == '~' || lpChat->chatmsg[0] == ']' )
	{
		if (lpObj->m_PlayerData->m_bUsePartyMatching == false || lpObj->m_PlayerData->m_nPartyMatchingIndex < 0)
		{
			if (lpObj->PartyNumber >= 0)
			{
				int partycount = gParty.GetPartyCount(lpObj->PartyNumber);

				if (partycount >= 0)
				{
					if (gWriteChatLog)
					{
						memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[1], MAX_CHAT_LEN - 1);
						pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
						pChatMsg.btType = 0x01;
					}

					for (n = 0; n < MAX_USER_IN_PARTY; n++)
					{
						number = gParty.m_PartyS[lpObj->PartyNumber].Number[n];

						if (number >= 0)
						{
							IOCP.DataSend(number, (LPBYTE)lpChat, lpChat->h.size);

							if (gWriteChatLog)
							{
								strcpy(pChatMsg.szTargetName[szTargetNameCount], gObj[number].Name);
								szTargetNameCount++;
							}
						}
					}
				}
			}
		}

		else
		{
			if (gWriteChatLog)
			{
				memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[1], MAX_CHAT_LEN - 1);
				pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
				pChatMsg.btType = 0x01;
			}

			GDSendChatMsgPartyMatching(lpChat->chatmsg, lpObj->Name, lpObj->m_PlayerData->m_nPartyMatchingIndex);
		}
	}
	
	else if ( lpChat->chatmsg[0] == '$' )
	{
		if ( lpObj->m_PlayerData->m_GensInfluence == DUPRIAN_INFLUENCE || lpObj->m_PlayerData->m_GensInfluence == VANERT_INFLUENCE )
		{
			for (n= g_ConfigRead.server.GetObjectStartUserIndex();n<g_ConfigRead.server.GetObjectMax();n++ )
			{
				if ( gObjIsConnected(n) && gObj[n].m_PlayerData->m_GensInfluence == lpObj->m_PlayerData->m_GensInfluence )
				{
					IOCP.DataSend(n, (LPBYTE)lpChat, lpChat->h.size);
				}
			}

			GDGensServerGroupChattingSend(lpObj->m_PlayerData->m_GensInfluence, lpChat);
		}
	}
	
	// Guild
	else if ( lpChat->chatmsg[0] == '@' )
	{
		if ( lpObj->m_PlayerData->GuildNumber > 0 )
		{
			// Notice
			if ( lpChat->chatmsg[1] == '>' )
			{
				if ( lpObj->Name[0] == lpObj->m_PlayerData->lpGuild->Names[0][0] )
				{
					if ( !strcmp(lpObj->Name, lpObj->m_PlayerData->lpGuild->Names[0] ) )
					{
						for(int i=0;i<strlen(lpChat->chatmsg);i++)
						{
							if(lpChat->chatmsg[i] == '%')
							{
								MsgOutput(aIndex,Lang.GetText(gObj[aIndex].m_iLangID,514));
								return;
							}
						}
						GDGuildNoticeSave(lpObj->m_PlayerData->lpGuild->Name, &lpChat->chatmsg[2]);
						g_Log.Add("Guild announcement %s %s", lpObj->m_PlayerData->lpGuild->Name, lpChat->chatmsg);

						if ( gWriteChatLog )
						{
							memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[2], MAX_CHAT_LEN-2);
							pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
							pChatMsg.btType = 0x04;
						}
					}
				}
			}
			// Aliances
			else if ( lpChat->chatmsg[1] == '@' && lpObj->m_PlayerData->lpGuild->iGuildUnion )
			{
				int iGuildCount = 0;
				int iGuildList[MAX_UNION_GUILD] ={0};

				if ( UnionManager.GetGuildUnionMemberList(lpObj->m_PlayerData->lpGuild->iGuildUnion, iGuildCount, iGuildList) == TRUE )
				{
					for ( int i=0;i<iGuildCount;i++)
					{
						_GUILD_INFO_STRUCT *lpGuildInfo = Guild.SearchGuild_Number(iGuildList[i]);

						if ( !lpGuildInfo )
							continue;

						for (n=0;n<MAX_USER_GUILD;n++)
						{
							if ( lpGuildInfo->Use[n] )
							{
								number = lpGuildInfo->Index[n];

								if ( number >= 0 )
								{
									if ( lpGuildInfo->Names[n][0] == gObj[number].Name[0] )
									{
										if ( !strcmp(lpGuildInfo->Names[n], gObj[number].Name ))
										{
											IOCP.DataSend(number, (LPBYTE)lpChat, lpChat->h.size);
										}
									}
								}
							}
						}
					}
				}

				if ( g_iServerGroupUnionChatting == TRUE )
					GDUnionServerGroupChattingSend(lpObj->m_PlayerData->lpGuild->iGuildUnion, lpChat);
			}
			// Just Guild
			else
			{
				int count = lpObj->m_PlayerData->lpGuild->Count;

				if ( count >= 0 )
				{
					for ( n=0;n<MAX_USER_GUILD;n++)
					{
						if ( lpObj->m_PlayerData->lpGuild->Use[n] )
							{
								number = lpObj->m_PlayerData->lpGuild->Index[n];

								if ( number >= 0 )
								{
									if ( lpObj->m_PlayerData->lpGuild->Names[n][0] == gObj[number].Name[0] )
									{
										if ( !strcmp(lpObj->m_PlayerData->lpGuild->Names[n], gObj[number].Name ) )
										{
											IOCP.DataSend(number, (LPBYTE)lpChat, lpChat->h.size);
										}
									}
								}
							}
						}
				}

				if ( g_iServerGroupGuildChatting == TRUE )
				{
					if ( lpObj->m_PlayerData->lpGuild->Count > 1 )
					{
						GDGuildServerGroupChattingSend(lpObj->m_PlayerData->lpGuild->Number, lpChat);
					}
				}

				if ( gWriteChatLog )
				{
					memcpy(pChatMsg.szChatMsg, &lpChat->chatmsg[1], MAX_CHAT_LEN-1);
					pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
					pChatMsg.btType = 0x02;
				}
			}

			if ( gWriteChatLog )
			{
				strcpy(pChatMsg.szTargetName[szTargetNameCount], lpObj->m_PlayerData->GuildName);
				szTargetNameCount++;
			}
		}
	}
	else
	{	
		if ( ( gObj[aIndex].Authority & 0x20 ) == 0x20 && gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_INVISABLE) == TRUE )
		{
			return;
		}

		if(!g_prohibitedSymbols.Validate(lpChat->chatmsg,strlen(lpChat->chatmsg),TYPE_CHAT,Lang.GetCodePage(gObj[aIndex].m_iLangID)))	// dump 1405CF81F
		{
			MsgOutput(aIndex,Lang.GetText(gObj[aIndex].m_iLangID,545));
			return;
		}

		if(SwearFilter.CompareText(lpChat->chatmsg) == true && lpChat->chatmsg[0] != '@' && lpChat->chatmsg[0] != '~')
		{
			++lpObj->m_PlayerData->SwearWarning;

			if(lpObj->m_PlayerData->SwearWarning >= 3)
			{
				MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,515));
				this->GCSendDisableReconnect(aIndex);
				//IOCP.CloseClient(aIndex);
			}
			else
			{
				MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,516), lpObj->m_PlayerData->SwearWarning);
			}
			return;
		}

		

		if ( g_NewPVP.IsDuel(*lpObj) || g_NewPVP.IsObserver(*lpObj) )
		{
			g_NewPVP.ChatMsgSend(*lpObj, (LPBYTE)lpChat, lpChat->h.size);
		}
		
		else
		{
			IOCP.DataSend(aIndex, (LPBYTE)lpChat, lpChat->h.size);

			if ( g_GensSystem.IsMapBattleZone(lpObj->MapNumber) )
			{
				g_GensSystem.BattleZoneChatMsgSend(lpObj, (LPBYTE)lpChat, lpChat->h.size);
			}

			else
			{
				this->MsgSendV2(lpObj, (LPBYTE)lpChat, lpChat->h.size);
			}
		}

		if ( gWriteChatLog )
		{
			memcpy(pChatMsg.szChatMsg, lpChat->chatmsg, MAX_CHAT_LEN);
			pChatMsg.szChatMsg[MAX_CHAT_LEN] = 0;
			pChatMsg.btType = 0x00;

		}
	}

	if ( gWriteChatLog )
	{
		if ( pChatMsg.btType != 0xFF )
		{
			pChatMsg.btType |= szTargetNameCount<<4;
			pChatMsg.h.size = sizeof(pChatMsg) - (5 - szTargetNameCount) - 1;
		}
	}
}							
			



struct PMSG_SERVERMSG
{
	PBMSG_HEAD h;	// C1:0C
	BYTE MsgNumber;	// 3
};

void GameProtocol::GCServerMsgSend(BYTE msg, int aIndex)
{
	PMSG_SERVERMSG pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x0C, sizeof(pMsg));
	pMsg.MsgNumber = msg;
	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}




void GameProtocol::GCServerMsgStringSend(LPSTR  szMsg, int aIndex, BYTE type) 
{
	PMSG_NOTICE pNotice;
	
	TNotice::MakeNoticeMsg((TNotice*)&pNotice, type, szMsg);
	IOCP.DataSend(aIndex, (UCHAR*)&pNotice, pNotice.h.size);
}

void GameProtocol::GCServerMsgStringSendAll(LPSTR  szMsg, BYTE type) 
{
	PMSG_NOTICE pNotice;
	
	TNotice::MakeNoticeMsg((TNotice*)&pNotice, type, szMsg);
	this->DataSendAll((UCHAR*)&pNotice, pNotice.h.size);
}

void GameProtocol::GCServerMsgStringSendEx(int aIndex, BYTE type, LPSTR szMsg, ...)
{
	va_list pArguments;
	char szBuffer[512];

	va_start(pArguments, szMsg);
	vsprintf(szBuffer, szMsg, pArguments);

	this->GCServerMsgStringSend(szBuffer, aIndex, type);
}


void GameProtocol::GCServerMsgStringSendGuildLang(_GUILD_INFO_STRUCT* lpNode, BYTE type, int iTextID, ...)
{
	if ( lpNode == NULL )
	{
		return;
	}

	NOTICE_LANG Notice;

	va_list pArguments;
	va_start(pArguments, iTextID);
	TNotice::MakeNoticeLangV(&Notice, type, iTextID, pArguments);
	va_end(pArguments);

	for ( int n = 0; n<MAX_USER_GUILD ; n++)
	{
		if (lpNode->Use[n] > 0 && lpNode->Index[n] >= 0 )
		{
			GCServerMsgStringSend((char *)TNotice::GetNoticeLangText(&Notice, lpNode->Index[n]), lpNode->Index[n], type);
		}
	}
}

void GameProtocol::GCServerMsgStringSendAllLang(BYTE type, int iTextID, ...)
{
	NOTICE_LANG Notice;

	va_list pArguments;
	va_start(pArguments, iTextID);
	TNotice::MakeNoticeLangV(&Notice, type, iTextID, pArguments);
	va_end(pArguments);

	TNotice::SendNoticeLangToAllUser(&Notice);
}

void GameProtocol::GCServerMsgStringSendGuild(_GUILD_INFO_STRUCT* lpNode, LPSTR szMsg, BYTE type)
{
	if ( lpNode == NULL )
	{
		return;
	}

	for ( int n = 0; n<MAX_USER_GUILD ; n++)
	{
		if (lpNode->Use[n] > 0 && lpNode->Index[n] >= 0 )
		{
			GCServerMsgStringSend((char*)szMsg, lpNode->Index[n], type);
		}
	}
}



struct PMSG_EVENT
{
	PBMSG_HEAD h;	// C1:0B
	BYTE State;	// 3
	BYTE Event;	// 4
};



void GameProtocol::GCMapEventStateSend(int map, BYTE state, BYTE event)
{
	PMSG_EVENT pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x0B, sizeof(pMsg));
	pMsg.Event = event;
	pMsg.State = state;

	for ( int n=0; n<g_ConfigRead.server.GetObjectMax() ; n++ )
	{
		if ( gObj[n].Connected == PLAYER_PLAYING && gObj[n].Type == OBJ_USER && map == gObj[n].MapNumber )
		{
			IOCP.DataSend(n, (UCHAR*)&pMsg, pMsg.h.size);
		}
	}
}



// 1405CFD30 (client head 0x02)
void GameProtocol::CGChatWhisperRecv(PMSG_CHATDATA_WHISPER* lpMsg, int aIndex)
{
	char tid[11];
	PMSG_CHATDATA_WHISPER pWhisper;
	int len;
	LPOBJ lpObj = &gObj[aIndex];
	int index;

	memset(&pWhisper, 0, sizeof(pWhisper));

	if ( PacketCheckTime(aIndex) == FALSE )
	{
		return;
	}

	if ( lpObj->ChatLimitTime > 0 )	// 1405CFDA0
	{
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID,139), lpObj->ChatLimitTime);
		return;
	}

	if ( (lpObj->Penalty & 2) == 2 )	// 1405CFDD6
	{
		return;
	}

	tid[10]=0;
	memcpy(tid, lpMsg->id, sizeof(lpMsg->id));

	if(g_ConfigRead.data.common.SavePrivateChat == true)	// 1405CFDE3: chat log (dump g_Log type 5) with account, target and text
	{
		char szMsg[sizeof(lpMsg->chatmsg) + 1];

		memcpy(szMsg, lpMsg->chatmsg, sizeof(lpMsg->chatmsg));
		szMsg[sizeof(lpMsg->chatmsg)] = 0;
		MsgLog->Output("[WHISPER][%s]:[%s] Msg: %s", lpObj->AccountID, tid, szMsg);
	}

	index = WhisperCash.AddCash(tid);	// 1405CFE7D

	if ( index < 0 )
	{
		if ( g_ConfigRead.data.common.ServerGroupWhisper == true )	// 1405CFE89: Common.ini ServerGroupWhisper, the ExDataServer looks for the target in the server group
		{
			GDServerGroupWhisperSend(lpObj->Name, lpMsg);	// 1403D7730
		}
		else
		{
			GCServerMsgSend(0, aIndex);	// 1405CFAE0: the character is not connected
		}

		return;
	}

	// 1405CFEBA: no whisper block list, filter or auto party password check in the S22 handler
	PHeadSetB((LPBYTE)&pWhisper, 0x02, sizeof(pWhisper));
	memcpy(pWhisper.id, lpObj->Name, sizeof(pWhisper.id));
	memcpy(pWhisper.chatmsg, lpMsg->chatmsg, sizeof(pWhisper.chatmsg));
	pWhisper.chatmsg[sizeof(pWhisper.chatmsg) - 1] = 0;	// dump bug: strlen over the 62 bytes of the client without a terminator
	len = strlen(pWhisper.chatmsg);

	if ( len <= 0 )	// 1405CFF2F
	{
		return;
	}

	pWhisper.h.size = sizeof(pWhisper) - sizeof(pWhisper.chatmsg) + len + 1;

	if ( g_GensSystem.IsMapBattleZone(lpObj->MapNumber) )	// 1405CFF55: other gens only from / to a GM in a battle zone
	{
		int OwnInfluence = g_GensSystem.GetGensInfluence(lpObj);
		int TarInfluence = g_GensSystem.GetGensInfluence(&gObj[index]);

		if ( OwnInfluence != TarInfluence && !CheckAuthorityCondition(98, lpObj) && !CheckAuthorityCondition(98, &gObj[index]) )
		{
			return;
		}
	}

	IOCP.DataSend(index, (UCHAR*)&pWhisper, pWhisper.h.size);	// 1405CFFB2
}



// S22 IGC.GameServer_R_dump.exe sub_1405CFFE0: sent after the FA:01 handshake result (ProtocolCore sub_1405CAB50).
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1405CE430/sub_1405CFFE0/sub_1405D02C0/sub_1402E0490: ConnectCheckTime uses their QWORD monotonic store to OBJECT+38.
void GameProtocol::SCPJoinResultSend(int aIndex, BYTE result)
{
	if (aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_JOINRESULT pMsg{};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_ACCOUNT, 0x02, sizeof(pMsg));
	pMsg.result = result;
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.dwJoinKey = lpObj->m_dwJoinKey;
	pMsg.NumberL = SET_NUMBERL(aIndex);
	memcpy(pMsg.CliVersion, szClientVersion, sizeof(pMsg.CliVersion));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	lpObj->ConnectCheckTime = GetTickCount64();
	LuaPlugin_OnPlayerConnect(aIndex);
}




// S22 IGC.GameServer_R_dump.exe sub_1405D02C0: login validation and GJ01 dispatch; protected validation fragment remains identified in the audit.
// Local corrections: exclusive object bound and agreement with the already verified platform.
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1405CE430/sub_1405CFFE0/sub_1405D02C0/sub_1402E0490: ConnectCheckTime uses their QWORD monotonic store to OBJECT+38.
void GameProtocol::CSPJoinIdPassRequest(PMSG_IDPASS* lpMsg, int aIndex)
{
	if (aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || aIndex >= g_ConfigRead.server.GetObjectMax())
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	char serial[17];
	char id[11];
	char hwid[41]; // dump: 40 bytes stored in PlayerData+0x18 and sent in SDHP_IDPASS::HWID

	if (g_bClientVersionCheck == true && (lpMsg->CliVersion[0] != szClientVersion[0] ||
										  lpMsg->CliVersion[1] != szClientVersion[1] ||
										  lpMsg->CliVersion[2] != szClientVersion[2] ||
										  lpMsg->CliVersion[3] != szClientVersion[3] ||
										  lpMsg->CliVersion[4] != szClientVersion[4]))
	{
		GCJoinResult(JS_BAD_CLIENT_VERSION, aIndex);
		IOCP.CloseClient(aIndex);
		return;
	}

	id[10] = 0;
	memcpy(id, lpMsg->Id, sizeof(lpMsg->Id));
	BuxConvert(id, MAX_ACCOUNT_LEN);
	memcpy(hwid, lpMsg->HWID, sizeof(lpMsg->HWID));
	BuxConvert(hwid, sizeof(lpMsg->HWID)); // the client sends it BuxConvert-ed (IGC.dll); the live packet CRC (CGLiveClient) is over the plain HWID
	hwid[sizeof(lpMsg->HWID)] = 0;

	if (SQLSyntexCheck(id) == FALSE) // dump 1405D03C8 (sub_1406AF2F0): . ; ~ % ' in the account
	{
		g_Log.AddC(TColor::Red, "[%d] BadSyntax check Fail [IP]: %s", aIndex, lpObj->m_PlayerData->Ip_addr);
		this->GCJoinResult(JS_BAD_CLIENT_VERSION, aIndex);
		IOCP.CloseClient(aIndex);
		return;
	}

	serial[16] = 0;
	memcpy(serial, lpMsg->CliSerial, sizeof(lpMsg->CliSerial));

	if (szGameServerExeSerial[0] != 0 && strcmp(serial, szGameServerExeSerial) != 0)
	{
		g_Log.AddC(TColor::Red, "error-L1: Serial error [%s] [%s]", id, serial);
		this->GCJoinResult(JS_BAD_CLIENT_VERSION, aIndex);
		IOCP.CloseClient(aIndex);
		return;
	}

	// Local correction: sub_1405D076F overwrites the HMAC-verified platform with this request.
	// Both values describe the same connection; accepting another value breaks its PC/mobile frame contract.
	if (lpMsg->iPlatform != lpObj->m_iHandshakePlatform)
	{
		g_Log.AddC(TColor::Red, "[LOGIN ERROR] Platform differs from verified handshake, [Index]: %d [IP]: %s", aIndex, lpObj->m_PlayerData->Ip_addr);
		this->GCJoinResult(JS_BAD_CLIENT_VERSION, aIndex);
		IOCP.CloseClient(aIndex);
		return;
	}

	// local integration: optional F3:03 +0x6B HWID signature (off by default, see CheckLoginHwidSignature)
	if (this->CheckLoginHwidSignature(lpMsg, hwid, aIndex) == false)
	{
		this->GCJoinResult(JS_BAD_CLIENT_VERSION, aIndex);
		IOCP.CloseClient(aIndex);
		return;
	}

	if (g_ConfigRead.server.IsConnectMemberUse() == TRUE)
	{
		if (ConMember.IsMember(id) == FALSE)
		{
			this->GCJoinResult(JS_ONLY_VIP_MEMBERS, aIndex);
			return;
		}
	}

	if (g_ConfigRead.server.IsTestServer() == TRUE)
	{
		if (ConMember.IsMember(id) == FALSE)
		{
			this->GCJoinResult(2, aIndex);
			this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 518), aIndex, 0);
			return;
		}
	}

	if (PacketCheckTime(aIndex) == FALSE)
	{
		g_Log.Add("error-L2 : Login time is over [%d][%s]", aIndex, id);
		IOCP.CloseClient(aIndex);
		return;
	}

	if (lpObj->Connected != PLAYER_CONNECTED)
	{
		g_Log.Add("error-L2: Authentication is allowed after connected [%d][%s]", aIndex, id);
		IOCP.CloseClient(aIndex);
		return;
	}

	if (lpObj->LoginMsgSnd != FALSE)
	{
		if (lpObj->LoginMsgSnd == TRUE)
		{
			g_Log.Add("error: It is after authentication information is sended [%d][%s][%s]", aIndex, id, lpObj->m_PlayerData->Ip_addr);
		}
		else
		{
			g_Log.Add("error: %d %s %d", lpObj->LoginMsgSnd, __FILE__, __LINE__);
		}

		return;
	}

	SDHP_IDPASS pMsg{};

	PHeadSetB((LPBYTE)&pMsg, 0x01, sizeof(pMsg));
	pMsg.Number = aIndex;
	memcpy(pMsg.Id, lpMsg->Id, sizeof(pMsg.Id));
	memcpy(pMsg.Pass, lpMsg->Pass, sizeof(pMsg.Pass));
	memcpy(pMsg.HWID, hwid, sizeof(pMsg.HWID));
	strncpy(pMsg.IpAddress, lpObj->m_PlayerData->Ip_addr, sizeof(pMsg.IpAddress) - 1);
	pMsg.btConnectMemberCheck = 0; // dump 1405D06D1
	lpObj->CheckTick = lpMsg->TickCount;
	lpObj->CheckTick2 = GetTickCount();
	lpObj->ConnectCheckTime = GetTickCount64();
	lpObj->CheckSpeedHack = true;
	lpObj->AgiCheckTime = GetTickCount();
	lpObj->LoginMsgSnd = 1;
	lpObj->LoginMsgCount++;
	lpObj->AccountID[MAX_ACCOUNT_LEN] = 0;
	memcpy(lpObj->AccountID, id, MAX_ACCOUNT_LEN);
	memcpy(lpObj->m_PlayerData->HWID, hwid, sizeof(hwid));
	lpObj->m_cAccountItemBlock = 0;
	lpObj->m_PlayerData->VipType = 0;
	lpObj->m_PlayerData->VipEffect = VIP_EFFECT_NONE;
	lpObj->m_PlayerData->AntiHackCheckTime = 0; // login virtualized in the dump; its native writers only zero it (14065331E, 14060229D) or arm it on FA:11 (14060BFE4)
	lpObj->m_PlayerData->dwLastHitHackTick = GetTickCount64();

	// dump 1405D0743..1405D076F: client language (only an enabled LangBase.xml entry) and platform
	lpObj->m_iLangID = (Lang.IsLangEnabled(lpMsg->iLanguage) == true) ? lpMsg->iLanguage : Lang.GetDefaultLangID();
	lpObj->m_iHandshakePlatform = lpMsg->iPlatform;

	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
	g_Log.Add("Attempt to Login : (%d)%s (MachineID:%s)", aIndex, lpObj->AccountID, hwid);
	lpObj->m_bMapSvrMoveReq = false;
	lpObj->m_bMapSvrMoveReq_2 = false;
	lpObj->m_sPrevMapSvrCode = -1;
	lpObj->m_sDestMapNumber = -1;
	lpObj->m_btDestX = 0;
	lpObj->m_btDestY = 0;
}

// S22 IGC.GameServer_R_dump.exe sub_1405D0920: account-service billing lookup.
void GameProtocol::GCJoinBillCheckSend(LPSTR AccountId, int aIndex)
{
	SDHP_BILLSEARCH pMsg{};

	PHeadSetB((LPBYTE)&pMsg, 0x06, sizeof(pMsg));
	memcpy(pMsg.Id, AccountId, sizeof(pMsg.Id));
	pMsg.Number = aIndex;

	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
}




// dump 140623B70: the seconds left of the week on a ManualPlay server (the dump counts them from 180000, not MaxPlayTime)
void GameProtocol::GCManualPlayTimeSend(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	PMSG_MANUAL_PLAY_TIME pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x53, sizeof(pMsg));
	pMsg.dwRemainTime = (gObj[aIndex].m_i64ManualPlayTime <= 180000) ? (DWORD)(180000 - gObj[aIndex].m_i64ManualPlayTime) : 0;
	pMsg.dwReserved = 0;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::GCJoinResult(BYTE result, int aIndex)
{
	PMSG_RESULT  pResult;

	PHeadSubSetB((LPBYTE)&pResult, S2C_ACCOUNT, S2C_ACCOUNT_LOGIN_RESULT, sizeof(pResult));
	pResult.result = result;
	IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
	LuaPlugin_OnPlayerLogin(aIndex);	// dump 1405D0990: queued after every login answer, whatever the result
}



void GameProtocol::GCJoinSocketResult(BYTE result, SOCKET Socket)
{
	PMSG_RESULT pResult;

	PHeadSubSetB((LPBYTE)&pResult , S2C_ACCOUNT, S2C_ACCOUNT_LOGIN_RESULT, sizeof(pResult) );
	pResult.result= result;

	wsGServer.DataSocketSend(Socket, (char*)&pResult, pResult.h.size);
}




// S22 IGC.GameServer_R_dump.exe sub_1405D0B20: nothing while the close is already counting (obj+0xB); during a map server
// move (m_bMapSvrMoveQuit, obj+0xCC0) every flag is an abnormal step that disables the reconnection and drops the client.
// Flag 0xFF (client force exit) also drops it, 0 exits (with the reconnect disable), 1 / 2 go to the character list / server list
void GameProtocol::CGClientCloseMsg(PMSG_CLIENTCLOSE * lpMsg, int aIndex)
{
	if ( aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->CloseCount > 0 )
	{
		return;
	}

	switch ( lpMsg->Flag )
	{
		case 0xFF:	// Client Force Exit
			if ( lpObj->m_bMapSvrMoveQuit == true )
			{
				g_Log.Add("#### ABNORMAL STEP #### [UserSelClose] Client Force Exit [%s][%s] Map:[%d][%d/%d]",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				break;
			}

			lpObj->m_bOff = 0;
			this->GCSendDisableReconnectSystem(aIndex);
			IOCP.CloseClient(aIndex);

			g_Log.Add("[UserSelClose] Client Force Exit [%s][%s] Map:[%d][%d/%d]",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			return;

		case 0:	// Close Game
			if ( lpObj->m_bMapSvrMoveQuit == true )
			{
				g_Log.Add("#### ABNORMAL STEP #### [UserSelClose] Go Exit [%s][%s] Map:[%d][%d/%d]",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				break;
			}

			lpObj->m_bOff = 0;
			gObjCloseSet(aIndex, 0);
			this->GCSendDisableReconnectSystem(aIndex);

			g_Log.Add("[UserSelClose] Go Exit [%s][%s] Map:[%d][%d/%d]",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			return;

		case 1: // Select Character
			if ( lpObj->m_bMapSvrMoveQuit == true )
			{
				g_Log.Add("#### ABNORMAL STEP #### [UserSelClose] Go CharSelect [%s][%s] Map:[%d][%d/%d]",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				break;
			}

			lpObj->m_bOff = 0;
			gObjCloseSet(aIndex, 1);

			g_Log.Add("[UserSelClose] Go CharSelect [%s][%s] Map:[%d][%d/%d]",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			return;

		case 2:	// ServerList
			if ( lpObj->m_bMapSvrMoveQuit == true )
			{
				g_Log.Add("#### ABNORMAL STEP #### [UserSelClose] Go ServerList [%s][%s] Map:[%d][%d/%d]",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
				break;
			}

			lpObj->m_bOff = 0;
			gObjCloseSet(aIndex, 2);

			g_Log.Add("[UserSelClose] Go ServerList [%s][%s] Map:[%d][%d/%d]",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			return;

		default:
			g_Log.Add("#### ABNORMAL STEP #### [UserSelClose] Unknown Close Flag [%s][%s] Map:[%d][%d/%d] Flag:%d",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, lpMsg->Flag);
			break;
	}

	// dump 1405D0EFA: the abnormal steps
	this->GCSendDisableReconnectSystem(aIndex);
	IOCP.CloseClient(aIndex);
}




void GameProtocol::GCCloseMsgSend(int aIndex, BYTE result)
{
	PMSG_RESULT pMsg;

	PHeadSubSetBE((LPBYTE)&pMsg, S2C_ACCOUNT, S2C_ACCOUNT_CLOSE_MSG, sizeof(pMsg));
	pMsg.result = result;
	
	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



void GameProtocol::CGClientMsg(PMSG_CLIENTMSG* lpMsg, int aIndex)
{
	if ( lpMsg->Flag )
	{
		g_Log.AddC(TColor::Red, "error-L1 : HackCheck [%s][%s] 0x%x 0x%x",
			gObj[aIndex].AccountID, gObj[aIndex].Name,
			lpMsg->Flag, lpMsg->subFlag);
	}
	else 
	{
		if ( gObj[aIndex].m_ClientHackLogCount < 100 )
		{
			g_Log.AddC(TColor::Red,  "error-L1 : HackCheck [%s][%s] 0x%x 0x%x",
				gObj[aIndex].AccountID, gObj[aIndex].Name,
				lpMsg->Flag, lpMsg->subFlag);
		}

		gObj[aIndex].m_ClientHackLogCount++;

		if ( gObj[aIndex].m_ClientHackLogCount >= 100 )
			gObj[aIndex].m_ClientHackLogCount = 100;
	}

	char msg[255];

	wsprintf(msg, "Client HackCheck %d", lpMsg->Flag);
}

struct SDHP_CREATECHAR
{
	PBMSG_HEAD h;	// C1:04
	int UserNumber;	// 4
	int DBNumber;	// 8
	short Number;	// C
	char AccountId[11];	// E
	char Name[11];	// 19
	BYTE ClassSkin;	// 24 - class << 4 | evolution bits
	WORD Level;	// 26 - start level, 0 = default
	BYTE StarterInventory;	// 28 - DataServer sets Character.SIC and the class when not 0
};

static_assert(sizeof(SDHP_CREATECHAR) == 44, "SDHP_CREATECHAR must be 44 bytes");

void GameProtocol::CGPCharacterCreate( PMSG_CHARCREATE * lpMsg, int aIndex)
{
	if ( !PacketCheckTime(aIndex) )
	{
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if ( aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || aIndex > g_ConfigRead.server.GetObjectMax() )
	{
		return;
	}

	if ( gObj[aIndex].Connected < PLAYER_LOGGED )
	{
		g_Log.Add("Requested to create character before authentication [%d][%s]", aIndex, gObj[aIndex].m_PlayerData->Ip_addr);
		IOCP.CloseClient(aIndex);

		return;
	}

	if ( gObj[aIndex].Connected == PLAYER_PLAYING )
	{
		g_Log.Add("[Anti-HACK][CGPCharacterCreate] Attempted Character Create during GamePlay [%s][%s]",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);

		return;
	}

	if ( g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,620), aIndex, 1);
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if(gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,512), aIndex, 1);
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if ( !gCreateCharacter )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,513), aIndex, 1);
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}
	// S22 (dump 1405D1090): the client sends the class index, classes from Magic Gladiator on need their bit in
	// the enabled classes mask of the character list (bit 0 = Magic Gladiator ... bit 12 = Crusader)
	static const char* szClassName[MAX_TYPE_PLAYER] = { "DarkWizard", "DarkKnight", "Elf", "Magumsa", "Darklord", "Summoner",
		"RageFighter", "GrowLancer", "RuneWizard", "Slayer", "GunCrusher", "LightWizard", "LemuriaMage", "IllusionKnight",
		"Alchemist", "Crusader" };

	if ( lpMsg->ClassSkin >= MAX_TYPE_PLAYER )
	{
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	int iClass = lpMsg->ClassSkin;
	lpMsg->ClassSkin = iClass << 4;

	if ( iClass >= CLASS_MAGUMSA && (gObj[aIndex].EnableCharacterCreate & (1 << (iClass - CLASS_MAGUMSA))) == 0 )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,790), aIndex, 1);
		g_Log.AddC(TColor::Red, "error-L1: %s Character create error [%s]", szClassName[iClass], gObj[aIndex].AccountID);
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if(!g_prohibitedSymbols.Validate(lpMsg->Name,strlen(lpMsg->Name),TYPE_NAME,Lang.GetCodePage(gObj[aIndex].m_iLangID)))	// dump 1405D1781
	{
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if ( SwearFilter.CompareText(lpMsg->Name) )
	{
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	if ( strstr(lpMsg->Name, "[A]") != 0 )
	{
		JGCharacterCreateFailSend(aIndex, lpMsg->Name);
		return;
	}

	SDHP_CREATECHAR sCreate;

	memset(&sCreate, 0, sizeof(sCreate));
	PHeadSetB((LPBYTE)&sCreate, 0x04, sizeof(sCreate));
	sCreate.ClassSkin = lpMsg->ClassSkin;
	sCreate.Number = aIndex;
	// Plugins\StarterInventory.xml (dump 140498BC0 / 140498B20 / 140498880): start evolution, level and Character.SIC
	sCreate.ClassSkin = g_StarterInventory.GetClassSkin(sCreate.ClassSkin);
	sCreate.Level = g_StarterInventory.GetLevel(sCreate.ClassSkin);
	sCreate.StarterInventory = g_StarterInventory.IsStarterInventory(sCreate.ClassSkin >> 4) == true;
	memcpy(sCreate.AccountId, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
	memcpy(sCreate.Name, lpMsg->Name, MAX_ACCOUNT_LEN);
	char szTemp[11];
	char szTemp2[11];
	szTemp[10]=0;
	szTemp2[10]=0;
	memcpy(szTemp, sCreate.Name, MAX_ACCOUNT_LEN);
	memcpy(szTemp2, sCreate.AccountId, MAX_ACCOUNT_LEN);

	g_Log.Add("Character Created : %s,%s", szTemp2, szTemp);

	wsDataCli.DataSend((char*)&sCreate, sCreate.h.size);
}




struct SDHP_CHARDELETE
{
	PBMSG_HEAD h;	// C1:05
	short Number;	// 4
	char AccountID[11];	// 6
	char Name[11];	// 10
	BYTE Guild;	// [0:NoGuild] [1:Master] [2:Member] 1A
	char GuildName[8];	// 1B
};



void GameProtocol::CGPCharDel(PMSG_CHARDELETE * lpMsg,int aIndex)
{
	if ( !PacketCheckTime(aIndex) )
		return;

	if ( gObj[aIndex].Connected < PLAYER_LOGGED )
	{
		g_Log.AddC(TColor::Red, "[ERROR] Trying to delete character being not logged");
		IOCP.CloseClient(aIndex);
		return;
	}

	if ( gObj[aIndex].Connected == PLAYER_PLAYING )
	{
		g_Log.Add("[Anti-HACK][CGPCharDel] Attempted Character Delete during GamePlay. [%s][%s]",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if ( gObj[aIndex].bEnableDelCharacter == FALSE )
	{
		g_Log.Add("[Anti-HACK][CGPCharDel] Attempted Character Delete during Prevented Time. [%s][%s]",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCSendDisableReconnect(aIndex);
	//	IOCP.CloseClient(aIndex);
		return;
	}

	if (gObj[aIndex].m_PlayerData->GuildNumber > 0 && gObj[aIndex].m_PlayerData->lpGuild != NULL)
	{
		g_Log.Add("[Anti-HACK][CGPCharDel] Attempted Character Delete which belongs to guild. [%s][%s] [%s]", gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_PlayerData->lpGuild->Name);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	SDHP_CHARDELETE pCDel;
	PMSG_RESULT pResult;

	PHeadSubSetB((LPBYTE)&pResult, S2C_CHARACTER, S2C_CHARACTER_DELETE_RESULT, sizeof(pResult));
	pResult.result = 0;

	if ( gObj[aIndex].m_cAccountItemBlock )
	{
		pResult.result = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE )
	{
		pResult.result = 0;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(gObj[aIndex].m_PlayerData->m_bSecurityCheck == false || gObj[aIndex].m_PlayerData->m_bItemLockCheck == false)	// dump CGPCharDel: PD+248 / +256
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,513), aIndex, 1);
		pResult.result = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	char szJoomin[21];
	char szTemp[20];
	char szTemp2[20];

	memset(szJoomin, 0, sizeof(szJoomin));
	memcpy(szJoomin, lpMsg->LastJoominNumber, sizeof(lpMsg->LastJoominNumber));

	if ( gObjPasswordCheck(aIndex, szJoomin) == FALSE )
	{
		pResult.result = 2;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	PHeadSetB((LPBYTE)&pCDel, 0x05, sizeof(pCDel));
	pCDel.Number = aIndex;
	memcpy(pCDel.AccountID, gObj[aIndex].AccountID, sizeof(pCDel.AccountID));
	memcpy(pCDel.Name, lpMsg->Name, sizeof( lpMsg->Name));
	pCDel.Guild = 0;

	g_UnityBattleField.GDReqCancelUnityBattleField(aIndex, 2, lpMsg->Name);
	g_PersonalStore.GDReqDeleteStore(lpMsg->Name);

	szTemp[10]=0;
	szTemp2[10]=0;
	memcpy(szTemp, pCDel.Name, MAX_ACCOUNT_LEN);
	memcpy(szTemp2, pCDel.AccountID, MAX_ACCOUNT_LEN);

	g_Log.Add("Character Deleted : %s,%s", szTemp2, szTemp);

	wsDataCli.DataSend((PCHAR)&pCDel, pCDel.h.size);
	gObj[aIndex].Level = 0;
}



// S22 IGC.GameServer_R_dump.exe sub_1405D1B50: selected name -> C1:06 (28 bytes).
// Local correction: zero both string terminators/padding; obsolete states cannot request a second load.
void GameProtocol::CGPCharacterMapJoinRequest(PMSG_CHARMAPJOIN* lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_LOGGED || lpObj->AccountID[0] == 0)
	{
		return;
	}

	if (this->PacketCheckTime(aIndex) == false || gObjIsAccontConnect(aIndex, lpObj->AccountID) == FALSE)
	{
		return;
	}

	char szName[MAX_ACCOUNT_LEN + 1]{};
	SDHP_DBCHARINFOREQUEST pMsg{};

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		CNameConvert* lpNames = &lpObj->m_PlayerData->m_NameConvertOfUBF;
		std::string strName(lpMsg->Name, MAX_ACCOUNT_LEN);
		const char* lpName = lpNames->IsDuplicationOfName() == TRUE ? lpNames->ConvertSlotIndexToName(lpMsg->btSlotIndex) : lpNames->ConvertRealNameToName(strName.c_str());

		if (lpName == NULL || lpName[0] == 0)
		{
			return;
		}

		memcpy(szName, lpName, MAX_ACCOUNT_LEN);
	}
	else
	{
		memcpy(szName, lpMsg->Name, MAX_ACCOUNT_LEN);
	}

	if (szName[0] == 0)
	{
		return;
	}

	lpObj->bEnableDelCharacter = FALSE;
	PHeadSetB((LPBYTE)&pMsg, 0x06, sizeof(pMsg));
	memcpy(pMsg.AccountID, lpObj->AccountID, MAX_ACCOUNT_LEN);
	memcpy(pMsg.Name, szName, MAX_ACCOUNT_LEN);
	pMsg.Number = aIndex;

	// Keep the requested character identity while the session is logged, before its load arrives.
	memcpy(lpObj->Name, pMsg.Name, MAX_ACCOUNT_LEN);
	lpObj->Name[MAX_ACCOUNT_LEN] = 0;

	wsDataCli.DataSend((char*)&pMsg, pMsg.h.size);
}


#pragma pack (1)
// S22 layout - dump GCLevelUpMsgSend 1405D1D70 (C1 41:20, 64 bytes)
struct PMSG_LEVELUP
{
	PBMSG_HEAD2 h;	// C1:41:20
	WORD Level;	// 4
	WORD LevelUpPoint;	// 6
	WORD MaxLife;	// 8
	WORD MaxMana;	// A
	WORD wMaxShield;	// C
	WORD MaxBP;	// E
	short AddPoint;	// 10
	short MaxAddPoint;	// 12
	short MinusPoint;	// 14
	short MaxMinusPoint;	// 16
	int IGCMaxLife;	// 18
	int IGCMaxMana;	// 1C
	int IGCMaxShield;	// 20
	int IGCMaxBP;	// 24
	UINT64 Experience;	// 28
	UINT64 NextExp;	// 30
	int IGCLevelUpPoint;	// 38
	BYTE Pad3C[4];	// 3C
};
static_assert(sizeof(PMSG_LEVELUP) == 64, "PMSG_LEVELUP must be 64 bytes");
#pragma pack ()


void GameProtocol::GCLevelUpMsgSend(int aIndex, int iSendEffect)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	short AddPoint=0;
	short MaxAddPoint=0;
	short MinusPoint=0;
	short MaxMinusPoint=0;

	gObjGetStatPointState(gObj[aIndex].m_Index, AddPoint, MaxAddPoint, MinusPoint, MaxMinusPoint);
	
	PMSG_LEVELUP pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_LEVEL_UP, sizeof(pMsg));
	pMsg.Level = gObj[aIndex].Level;
	pMsg.LevelUpPoint = gObj[aIndex].m_PlayerData->LevelUpPoint;
	pMsg.MaxLife = gObj[aIndex].MaxLife+gObj[aIndex].AddLife;
	pMsg.MaxMana = gObj[aIndex].MaxMana+gObj[aIndex].AddMana;
	pMsg.MaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
	pMsg.wMaxShield = gObj[aIndex].iMaxShield+gObj[aIndex].iAddShield;
	pMsg.AddPoint = AddPoint;
	pMsg.MaxAddPoint = MaxAddPoint;
	pMsg.MinusPoint = MinusPoint;
	pMsg.MaxMinusPoint = MaxMinusPoint;
	pMsg.IGCMaxLife = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
	pMsg.IGCMaxMana = gObj[aIndex].MaxMana + gObj[aIndex].AddMana;
	pMsg.IGCMaxShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;	// dump 1405D1EE5
	pMsg.IGCMaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
	pMsg.Experience = gObj[aIndex].m_PlayerData->Experience;
	pMsg.NextExp = gObj[aIndex].m_PlayerData->NextExp;
	pMsg.IGCLevelUpPoint = gObj[aIndex].m_PlayerData->LevelUpPoint;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

	if ( iSendEffect == 1 )
		GCSendEffectInfo(aIndex, 0x10);
}

void GameProtocol::CGLevelUpPointAdd(PMSG_LVPOINTADD * lpMsg, int aIndex)
{
	if ( !gObjIsConnected(aIndex))
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGLevelUpPointAdd) gObjIsConnected(aIndex)  == FALSE");
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if (gObj[aIndex].Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGLevelUpPointAdd) (%d) Index is not USER", aIndex);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	EnterCriticalSection(&gObj[aIndex].m_PlayerData->AgiCheckCriti);

	gObj[aIndex].m_PlayerData->AgilityCheckDelay = GetTickCount();

	PMSG_LVPOINTADDRESULT pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_LEVELUP_POINT, sizeof(pMsg));
	pMsg.ResultType = 0;
	
	if (::gObjLevelUpPointAdd(lpMsg->Type, &gObj[aIndex]) == TRUE )
	{
		pMsg.ResultType = 0x10;
		pMsg.ResultType += lpMsg->Type;

		switch ( lpMsg->Type )
		{
			case 2:	// Vit
				pMsg.MaxLifeAndMana = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
				pMsg.IGCMaxLifeAndMana = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
				break;

			case 3:	// Energy
				pMsg.MaxLifeAndMana = gObj[aIndex].MaxMana + gObj[aIndex].AddMana;
				pMsg.IGCMaxLifeAndMana = gObj[aIndex].MaxMana + gObj[aIndex].AddMana;
				break;
		}

		pMsg.wMaxShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
		pMsg.IGCMaxShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;	// dump 1405D2133
		gObjSetBP(aIndex);
		pMsg.MaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
		pMsg.IGCMaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
	}

	g_CharacterStatInfo.GCStatPointInfoSend(aIndex);	// dump 1405D2191: C5:57 before the result
	IOCP.DataSend(aIndex, (UCHAR *)&pMsg, pMsg.h.size);
	LeaveCriticalSection(&gObj[aIndex].m_PlayerData->AgiCheckCriti);
}


#pragma pack (1)
// S22 layout - dump GCInventoryItemOneSend 1405D21E0 (C1 41:00, 26 bytes)
struct PMSG_INVENTORYITEMMODIFY
{
	PBMSG_HEAD2 h;	// C1:41:00
	BYTE Pad4;	// 4
	BYTE Pos;	// 5
	BYTE Pad6;	// 6
	BYTE ItemInfo[MAX_ITEM_INFO];	// 7
	BYTE Pad22[4];	// 16
};
static_assert(sizeof(PMSG_INVENTORYITEMMODIFY) == 26, "PMSG_INVENTORYITEMMODIFY must be 26 bytes");
#pragma pack ()

void GameProtocol::GCInventoryItemOneSend(int aIndex, int pos)
{
	if ( !gObj[aIndex].pInventory[pos].IsItem())
		return;

	PMSG_INVENTORYITEMMODIFY pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_INVENTORY_ITEM_ONE, sizeof(pMsg));
	pMsg.Pos = pos;
	ItemByteConvert(pMsg.ItemInfo, gObj[aIndex].pInventory[pos]);

	IOCP.DataSend(aIndex, (UCHAR *)&pMsg, pMsg.h.size);
	g_ExtendedOptionSystem.GCSendExtendedOption(aIndex, 0, pos, &gObj[aIndex].pInventory[pos]);	// dump 1405D21D0
}


struct PMSG_PKLEVEL
{
	PBMSG_HEAD h;	// C1:F3:08
	BYTE subcode;	// 3
	BYTE NumberH;	// 4
	BYTE NumberL;	// 5
	BYTE PkLevel;	// 6
};

void GameProtocol::GCPkLevelSend(int aIndex, BYTE pklevel)
{
	PMSG_PKLEVEL pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_PK_LEVEL, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);
	pMsg.PkLevel = pklevel;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
	MsgSendV2(&gObj[aIndex], (UCHAR*)&pMsg, pMsg.h.size);
}



// S22 IGC.GameServer_R_dump.exe sub_1405D23A0; main_dump.exe sub_101519E always reads a seven-byte C2 header.
void GameProtocol::GCMagicListOneSend(int aIndex, char Pos, WORD type, BYTE level, WORD skill, BYTE btListType)
{
	BYTE sendbuf[sizeof(PMSG_MAGICLISTCOUNT) + sizeof(PMSG_MAGICLIST)]{};
	PMSG_MAGICLISTCOUNT pMsg{};
	PMSG_MAGICLIST pList{};

	PHeadSubSetW((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_MAGIC_LIST, sizeof(sendbuf));
	pMsg.Count = 0xFE;
	pMsg.btListType = 0;
	pList.Pos = (BYTE)Pos;
	pList.wSkillNum = type;
	pList.btSkillLevel = level << 3;

	memcpy(sendbuf, &pMsg, sizeof(pMsg));
	memcpy(&sendbuf[sizeof(pMsg)], &pList, sizeof(pList));
	IOCP.DataSend(aIndex, sendbuf, sizeof(sendbuf));
}


// S22 IGC.GameServer_R_dump.exe sub_1405D2450; retain the original FF deletion marker and C2 framing.
void GameProtocol::GCMagicListOneDelSend(int aIndex, char Pos, WORD type, BYTE level, WORD skill, BYTE btListType)
{
	BYTE sendbuf[sizeof(PMSG_MAGICLISTCOUNT) + sizeof(PMSG_MAGICLIST)]{};
	PMSG_MAGICLISTCOUNT pMsg{};
	PMSG_MAGICLIST pList{};

	PHeadSubSetW((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_MAGIC_LIST, sizeof(sendbuf));
	pMsg.Count = 0xFF;
	pMsg.btListType = 0;
	pList.Pos = (BYTE)Pos;
	pList.wSkillNum = type;
	pList.btSkillLevel = level << 3;

	memcpy(sendbuf, &pMsg, sizeof(pMsg));
	memcpy(&sendbuf[sizeof(pMsg)], &pList, sizeof(pList));
	IOCP.DataSend(aIndex, sendbuf, sizeof(sendbuf));
}


// S22 IGC.GameServer_R_dump.exe sub_1405D2500: original C2 framing, use-type filters and attached-weapon copies.
// Local correction: bound the output to its BYTE count and the original client's 150 active slots (sub_101519E).
// A replacement packet cannot be split into replacement packets: each one clears the client's previous skill list.
void GameProtocol::GCMagicListMultiSend(LPOBJ lpObj, BYTE btListType)
{
	BYTE sendbuf[sizeof(PMSG_MAGICLISTCOUNT) + MAGIC_LIST_MAX_COUNT * sizeof(PMSG_MAGICLIST)]{};
	PMSG_MAGICLISTCOUNT pMsg{};
	int iSize = sizeof(pMsg);
	int iActiveCount = 0;
	bool bLimited = false;

	PHeadSubSetW((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_MAGIC_LIST, 0);
	pMsg.btListType = btListType;

	for (int n = 0; n < lpObj->m_iMagicSize; n++)
	{
		CMagicInf *lpMagic = &lpObj->Magic[n];

		if (lpMagic->IsMagic() == FALSE)
		{
			continue;
		}

		int iUseType = MagicDamageC.GetSkillUseType(lpMagic->m_Skill);

		if (((unsigned int)iUseType <= 11 && (0xE88 & (1 << iUseType)) != 0) ||
			g_MasterLevelSkillTreeSystem.CheckUsableWeaponSkill(lpObj, n) == false ||
			g_MasterLevelSkillTreeSystem.IsExistMLSBasedSkill(lpObj, lpMagic->m_Skill) == true || lpMagic->m_Pass == true)
		{
			continue;
		}

		int iCopies = 1;

		if (MagicDamageC.IsItemAttachedSkill(lpMagic->m_Skill))
		{
			WORD wBrandSkill = MagicDamageC.GetNormalBrandOfSkill(lpMagic->m_Skill);
			CItem *lpRight = &lpObj->pInventory[0];
			CItem *lpLeft = &lpObj->pInventory[1];

			if (lpRight->IsItem() && lpLeft->IsItem() && lpRight->m_Special[0] == wBrandSkill && lpLeft->m_Special[0] == wBrandSkill)
			{
				iCopies = 2;
			}
		}

		for (int iCopy = 0; iCopy < iCopies; iCopy++)
		{
			// FE/FF are operations, not full-list counts. Non-master entries occupy the fixed client array.
			if (pMsg.Count >= MAGIC_LIST_MAX_COUNT || (iUseType != 4 && iActiveCount >= MAGIC_LIST_MAX_ACTIVE))
			{
				bLimited = true;
				break;
			}

			PMSG_MAGICLIST pList{};
			pList.Pos = (BYTE)(n + iCopy);
			pList.wSkillNum = (WORD)lpMagic->m_Skill;
			pList.btSkillLevel = (lpMagic->m_Level << 3) | (lpMagic->m_Skill & 0x07);
			memcpy(&sendbuf[iSize], &pList, sizeof(pList));
			iSize += sizeof(pList);
			pMsg.Count++;

			if (iUseType != 4)
			{
				iActiveCount++;
			}
		}
	}

	if (bLimited)
	{
		g_Log.Add("[SkillList] Client list limit reached [%s][%s], entries:%u active:%d", lpObj->AccountID, lpObj->Name, pMsg.Count, iActiveCount);
	}

	pMsg.h.sizeH = SET_NUMBERH(iSize);
	pMsg.h.sizeL = SET_NUMBERL(iSize);
	memcpy(sendbuf, &pMsg, sizeof(pMsg));
	IOCP.DataSend(lpObj->m_Index, sendbuf, iSize);
}



struct PMSG_EQUIPMENTLIST
{
	PBMSG_HEAD h;	// C1:F3:13
	BYTE subcode;	// 3
	BYTE NumberH;	// 4
	BYTE NumberL;	// 5
	BYTE Equipment[CHAR_SET_SIZE];	// 6
};

static_assert(sizeof(PMSG_EQUIPMENTLIST) == 29, "S22 PMSG_EQUIPMENTLIST must be 29 bytes (dump GCEquipmentSend 1405D2720)");

void GameProtocol::GCEquipmentSend(int aIndex)
{
	PMSG_EQUIPMENTLIST pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_EQUIPMENT, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);
	gObjMakePreviewCharSet(aIndex);
	LPOBJ lpObj = &gObj[aIndex];
	memcpy(pMsg.Equipment, lpObj->CharSet, sizeof(lpObj->CharSet));

	MsgSendV2(lpObj, (LPBYTE)&pMsg, pMsg.h.size);
}


struct PMSG_RECALLMONLIFE
{
	PBMSG_HEAD h;	// C1:F3:20
	BYTE subcode;	// 3
	BYTE Life;	// 4
};

void GameProtocol::GCRecallMonLife(int aIndex, int maxlife, int life)
{
	if ( maxlife <= 0 )
		return;
	
	PMSG_RECALLMONLIFE pMsg;
	BYTE per = life * 100 / maxlife;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_RECALL_MON_LIFE, sizeof(pMsg));
	pMsg.Life = per;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



struct PMSG_TIMEVIEW
{
	PBMSG_HEAD h;	// C1:F3:22
	BYTE subcode;	// 3
	WORD Second;	// 4
};

void GameProtocol::GCTimeViewSend(int aIndex, int second)
{
	PMSG_TIMEVIEW pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_TIME_VIEW, sizeof(pMsg));
	pMsg.Second = second;

	IOCP.DataSend(aIndex, (UCHAR *)&pMsg, pMsg.h.size);
}



struct PMSG_GOALSEND
{
	PBMSG_HEAD h;	// C1:F3:23
	BYTE subcode;	// 3
	char RedTeamName[8];	// 4
	BYTE RedTeamScore;	// C
	char BlueTeamName[8];	// D
	BYTE BlueTeamScore;	// 15
};

void GameProtocol::GCGoalSend(int aIndex, char* Name1, BYTE score1, char* Name2, BYTE score2)
{
	PMSG_GOALSEND pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_GOAL, sizeof(pMsg));
	memcpy(pMsg.RedTeamName, Name1, sizeof(pMsg.RedTeamName));
	pMsg.RedTeamScore = score1;
	memcpy(pMsg.BlueTeamName, Name2, sizeof(pMsg.BlueTeamName));
	pMsg.BlueTeamScore = score2;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



// S22 IGC.GameServer_R_dump.exe sub_1405D28F0: validate the playing user, convert incoming QWER to host order and save existing options.
// Local SDK correction validates the index before binding and rejects missing player data; the paired main41-byte packet is forwarded exactly.
// Local paired-contract correction: main sub_1023D1D/sub_160D2C3 requires41 bytes; persist its seven existing preference bytes through GS/DS56/64.
void GameProtocol::GCSkillKeyRecv(PMSG_SKILLKEY* lpMsg, int aIndex)
{
	if (lpMsg->h.c != 0xC1 || lpMsg->h.size < sizeof(*lpMsg) || lpMsg->h.headcode != C2S_CHARACTER || lpMsg->h.subcode != C2S_CHARACTER_SKILL_KEY)
	{
		return;
	}

	if (ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected != PLAYER_PLAYING || lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	DGOptionDataSend(aIndex, lpObj->Name, lpMsg->SkillKey, lpMsg->GameOption,
					 lpMsg->QkeyDefine, lpMsg->WkeyDefine, lpMsg->EkeyDefine, lpMsg->ChatWindow, lpMsg->RkeyDefine,
					 ntohl(lpMsg->QWERLevel), lpObj->m_PlayerData->m_EnableUseChangeSkin, lpMsg->SwitchModeTime, lpMsg->ScreenRefreshTime, lpMsg->MenuOrder);
}





// S22 IGC.GameServer_R_dump.exe sub_1405D2A00 supplies the legacy skill-key fields; local correction matches original main sub_1023D1D/sub_160D2C3 packed41.
// Original GS40 discarded the seven preference bytes; no PlayGuide fields are inserted into this client packet.
void GameProtocol::GCSkillKeySend(int aIndex, LPBYTE keybuffer, BYTE GO, BYTE Qk, BYTE Wk, BYTE Ek, BYTE ChatWnd, BYTE Rk, int QWER, BYTE SwitchModeTime, BYTE ScreenRefreshTime, const BYTE* MenuOrder)
{
	PMSG_SKILLKEY pMsg{};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_SKILL_KEY, sizeof(pMsg));
	memcpy(pMsg.SkillKey, keybuffer, sizeof(pMsg.SkillKey));
	pMsg.GameOption = GO;
	pMsg.SwitchModeTime = SwitchModeTime;
	pMsg.ScreenRefreshTime = ScreenRefreshTime;
	pMsg.QkeyDefine = Qk;
	pMsg.WkeyDefine = Wk;
	pMsg.EkeyDefine = Ek;
	pMsg.ChatWindow = ChatWnd;
	pMsg.RkeyDefine = Rk;
	pMsg.QWERLevel = QWER;
	memcpy(pMsg.MenuOrder, MenuOrder, sizeof(pMsg.MenuOrder));

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}


// S22 layout - dump CGItemGetRequest 1405D2B30 / GCMoneySend 1405D2AC0 (C3 B7, always 26 bytes)
#pragma pack (1)
struct PMSG_ITEMGETRESULT
{
	PBMSG_HEAD h;	// C3:B7
	BYTE result;	// [0xFE:Money] 3
	BYTE NumberH;	// 4 - echo of the map item number
	BYTE Pad5;
	BYTE NumberL;	// 6
	BYTE Data[MAX_ITEM_INFO];	// 7 (money: big endian in Data[0..3])
	BYTE Extra[4];	// 22
};
#pragma pack ()

static_assert(sizeof(PMSG_ITEMGETRESULT) == 26, "S22 PMSG_ITEMGETRESULT must be 26 bytes");

void GameProtocol::GCMoneySend(int aIndex, DWORD money)
{
	PMSG_ITEMGETRESULT pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	pMsg.h.c = 0xC3;
	pMsg.h.headcode = S2C_ITEM_GET_RESULT;
	pMsg.h.size = sizeof(pMsg);
	pMsg.result = 0xFE;

	WORD hiWord = SET_NUMBERHW(money);
	WORD loWord = SET_NUMBERLW(money);
	pMsg.Data[0] = SET_NUMBERH(hiWord);
	pMsg.Data[1] = SET_NUMBERL(hiWord);
	pMsg.Data[2] = SET_NUMBERH(loWord);
	pMsg.Data[3] = SET_NUMBERL(loWord);

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}




// dump 14009CF60: a failed pick up of a CharacterItemDrop item gives the count back and frees the item
static void CancelDropPickUp(int aIndex, CMapItem * lpItem)
{
	if (lpItem->m_iDropID != -1)
	{
		g_CharacterItemDrop.CancelPickUp(&gObj[aIndex], lpItem->m_iDropID);
		lpItem->m_bDropTaken = false;
	}
}

// local integration of 1404DA1F0 (14,101), 1403ADCE0 (14,110) and 1405C2B80 (13,145): the first stack of the type in the
// inventory, any level, slots 0..203, durability 0..overlap limit
static int gObjFindOverlapStack(int aIndex, int iType)
{
	LPOBJ lpObj = &gObj[aIndex];

	for ( int n = 0; n < MAIN_INVENTORY_SIZE; n++ )
	{
		CItem * lpStack = &lpObj->pInventory[n];

		if ( lpStack->IsItem() == TRUE && lpStack->m_Type == iType )
		{
			int iDur = (int)lpStack->m_Durability;

			if ( iDur >= 0 && iDur <= IsOverlapItem(iType) )
			{
				return n;
			}
		}
	}

	return -1;
}

// local integration of the CGItemGetRequest blocks 1405D395E..1405D3B2E, 1405D3B39..1405D3D0E and 1405D3D32..1405D3F02: the
// picked item joins a stack (0xFD); a full stack is replaced by iMakeType (map 235, level of the item) and the rest stays on
// the ground for the next stack. true = handled (CGItemGetRequest returns); false = no stack, normal pick up (1405D3661)
static bool ItemGetCombineStack(int aIndex, int map_num, int item_num, CMapItem * lpItem, PMSG_ITEMGETRESULT & pResult, int iMakeType, const char * szLog)
{
	LPOBJ lpObj = &gObj[aIndex];
	int iMaxDur = IsOverlapItem(lpItem->m_Type);

	for ( int iLoop = 0; iLoop < MAIN_INVENTORY_SIZE; iLoop++ )
	{
		int pos = gObjFindOverlapStack(aIndex, lpItem->m_Type);

		if ( MAIN_INVENTORY_RANGE(pos) == FALSE )
		{
			return false;
		}

		if ( MapC[map_num].ItemGive(aIndex, item_num, true) != TRUE )
		{
			continue;
		}

		pResult.result = -3;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		CItem * lpStack = &lpObj->pInventory[pos];
		lpStack->m_Durability += lpItem->m_Durability;

		if ( lpStack->m_Durability < (float)iMaxDur )
		{
			GSProtocol.GCItemDurSend(aIndex, pos, (int)lpStack->m_Durability, 0);
			return true;
		}

		int NewDur = (int)(lpStack->m_Durability - (float)iMaxDur);

		gObjInventoryItemSet(aIndex, pos, -1);
		lpStack->Clear();
		GSProtocol.GCInventoryItemDeleteSend(aIndex, pos, 1);
		ItemSerialCreateSend(aIndex, 235, lpObj->X, lpObj->Y, iMakeType, lpItem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);

		g_Log.Add((char *)szLog, lpObj->AccountID, lpObj->Name, NewDur);

		if ( NewDur <= 0 )
		{
			return true;
		}

		lpItem->m_Durability = (float)NewDur;
		lpItem->m_State = 2;
		lpItem->Give = false;
		lpItem->live = true;
	}

	return false;
}

void GameProtocol::CGItemGetRequest(PMSG_ITEMGETREQUEST * lpMsg, int aIndex)
{
	int item_num, map_num;
	PMSG_ITEMGETRESULT pResult;
	int type;
	int level;
	int special;
	int NOption;
	char szItemName[50];
	CMapItem * lpItem;

	memset(&pResult, 0, sizeof(pResult));
	pResult.h.c = 0xC3;
	pResult.h.headcode = S2C_ITEM_GET_RESULT;
	pResult.h.size = sizeof(pResult);
	pResult.result = -1;
	pResult.NumberH = lpMsg->NumberH;
	pResult.NumberL = lpMsg->NumberL;

	if ( !gObjIsConnected(aIndex))
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGItemGetRequest) gObjIsConnected(aIndex)  == FALSE");
		IOCP.CloseClient(aIndex);
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
		return;

	if ( gObj[aIndex].m_PlayerData->m_bSecurityCheck == false )
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if ( gObj[aIndex].DieRegen != 0 )
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if ( g_NewPVP.IsObserver(gObj[aIndex]) == TRUE )
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if ( gObj[aIndex].m_IfState.use != 0 )
	{
		if ( gObj[aIndex].m_IfState.type != 3 )
		{
			this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,31), aIndex, 1);
			pResult.result = -1;
			IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

			return;
		}
	}

	if ( !::gObjFixInventoryPointer(aIndex))
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);

	if ( gObj[aIndex].pTransaction == TRUE )
	{
		g_Log.Add("[%s][%s] CGItemGetRequest() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);
		return;

	}

	CMuRummyInfo * pMuRummyInfo = gObj[aIndex].m_PlayerData->m_pCMuRummyInfo;

	if (!pMuRummyInfo)
	{
		g_Log.Add("[MuRummy][Error] pCMuRummyInfo is NULL [%s][%s] [%s, %d]",
			gObj[aIndex].AccountID, gObj[aIndex].Name, __FILE__, __LINE__);
		return;
	}

	if (pMuRummyInfo->IsWaitReward() == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		g_Log.Add("[MuRummy][DebugLog][%s][%s] Waiting Item Reward(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	item_num = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( MaxItemTypeRange(item_num) == FALSE )
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	map_num = gObj[aIndex].MapNumber;

	if ( MAX_MAP_RANGE(map_num) == FALSE )
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	lpItem = &MapC[map_num].m_cItem[item_num];

	if ( lpItem->IsItem() == TRUE && lpItem->Give == false && lpItem->live == true)
	{
		if (ITL_MAP_RANGE(map_num) == TRUE)
		{
			if (lpItem->m_Type == ITEMGET(14, 223))
			{
				if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
				{
					if (g_IllusionTempleLeagueEvent.CheckRelics(aIndex) == TRUE)
					{
						pResult.result = -1;
						IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

						return;
					}
				}
			}
		}

		if (IT_MAP_RANGE(map_num) == TRUE)
		{
			if (lpItem->m_Type == ITEMGET(14, 223))
			{
				if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
				{
					if (g_IT_Event.CheckRelics(aIndex) == TRUE)
					{
						pResult.result = -1;
						IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

						return;
					}
				}
			}
		}

		if ( lpItem->m_QuestItem != false )
		{
			bool bIsGetItem = g_QuestInfo.GetQuestItem(aIndex, lpItem->m_Type, lpItem->m_Level) || g_MuQuest.CanPickUpQuestItem(aIndex, lpItem->m_Type);
			if (bIsGetItem == false)
			{
				pResult.result = -1;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}
		}

		// dump 1405D2FBD: the bound items (event items and some angel items, 1406BE0A0 / 1406BE0C0) are picked up only with
		// Common.ini AllowToGetBoundItemFromGround
		if (IsSetDropExcluded(lpItem->m_Type) == true && g_ConfigRead.data.common.AllowGetBoundItemGround == false)
		{
			pResult.result = -1;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(lpItem->m_Type);

		if (!pItemAttribute)
		{
			pResult.result = -1;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if (pItemAttribute->ItemKindA == 12)
		{
			pResult.result = -1;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( lpItem->m_Type == ITEMGET(13,20) )	// Wizard Ring
		{
			switch ( lpItem->m_Level )
			{
				case 0:
				{
					int iWRCount = gObjGetItemCountInIventory(aIndex, lpItem->m_Type/MAX_SUBTYPE_ITEMS, lpItem->m_Type%MAX_SUBTYPE_ITEMS, lpItem->m_Level);

					if ( iWRCount > 0 )
					{
						g_Log.Add("[Ring Event] Too many have Magician's Ring [%s][%s] (Name:%s, Count:%d)",
							gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->GetName(), iWRCount);

						pResult.result = -1;

						IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
						this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,105), aIndex, 1);

						return;
					}
					break;
				}
				case 1:

					pResult.result = -1;

					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
					return;
					break;
				
			}
		}

		if ( lpItem->m_Type == ITEMGET(13,20) && lpItem->m_Level == 2 )	// Wizard Ring
		{
			pResult.result = -1;

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			

			return;
		}

		if ( lpItem->m_Type == ITEMGET(13,38) )	// MoonStonePendant
		{
			int count = gObjGetItemCountInIventory(aIndex, lpItem->m_Type/MAX_SUBTYPE_ITEMS,
				lpItem->m_Type % MAX_SUBTYPE_ITEMS, lpItem->m_Level);

			if ( count > 0 )
			{
				g_Log.Add("[MoonStonePendant] Too many have MoonStonePendant [%s][%s] ( Name:%s, Count:%d )",
					gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->GetName(), count);

				pResult.result = -1;

				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);	
				GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,285), aIndex, 1);

				return;
			}
		}

		if ( lpItem->m_Type == ITEMGET(13,39) )	// ChangeRing
		{
			int count = gObjGetItemCountInIventory(aIndex, lpItem->m_Type/MAX_SUBTYPE_ITEMS,
				lpItem->m_Type % MAX_SUBTYPE_ITEMS, lpItem->m_Level);

			if ( count > 0 )
			{
				g_Log.Add("[ChangeRing] Too many have ChangeRing [%s][%s] ( Name:%s, Count:%d )",
					gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->GetName(), count);

				pResult.result = -1;

				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);	
				GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,287), aIndex, 1);

				return;
			}
		}

		// dump CGItemGetRequest: an item dropped with CItem+314 (restricted or PK drop) can't be picked up
		if (lpItem->m_btDropFlag != 0)
		{
			g_Log.Add("[%s][%s] [ItemGet] Can't obtain item for recycling %s", gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->GetName());
			pResult.result = -1;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		// dump CGItemGetRequest: items of the CharacterItemDrop (CheckType 1/3 count here, back on a failed pick up)
		if (lpItem->m_iDropID != -1)
		{
			if (lpItem->m_bDropTaken == true || g_CharacterItemDrop.CanLoot(&gObj[aIndex], lpItem->m_iDropID) == false)
			{
				pResult.result = -1;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}

			lpItem->m_bDropTaken = true;
			g_CharacterItemDrop.PickUp(&gObj[aIndex], lpItem->m_iDropID);
		}

		type = lpItem->m_Type;
		level = lpItem->m_Level;
		special = lpItem->m_Special[0];
		NOption = lpItem->m_NewOption;
		strcpy(szItemName, lpItem->GetName());

		if ( lpItem->m_Type == ITEMGET(14,15) ) // Zen
		{
			if ( MapC[map_num].ItemGive(aIndex, item_num, false) == TRUE )
			{
				if ( !gObjCheckMaxZen(aIndex, lpItem->m_BuyMoney))
				{
					if ( gObj[aIndex].m_PlayerData->Money < MAX_ZEN )
					{
						gObj[aIndex].m_PlayerData->Money = MAX_ZEN;
						pResult.result = -2;
						WORD hiWord = SET_NUMBERHW(gObj[aIndex].m_PlayerData->Money);
						WORD loWord = SET_NUMBERLW(gObj[aIndex].m_PlayerData->Money);
						pResult.Data[0] = SET_NUMBERH(hiWord);
						pResult.Data[1] = SET_NUMBERL(hiWord);
						pResult.Data[2] = SET_NUMBERH(loWord);
						pResult.Data[3] = SET_NUMBERL(loWord);

						IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

						return;
					}

					pResult.result = -1;

					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			

					return;
				}

				gObj[aIndex].m_PlayerData->Money += lpItem->m_BuyMoney;
				pResult.result = -2;

				WORD hiWord = SET_NUMBERHW(gObj[aIndex].m_PlayerData->Money);
				WORD loWord = SET_NUMBERLW(gObj[aIndex].m_PlayerData->Money);
				pResult.Data[0] = SET_NUMBERH(hiWord);
				pResult.Data[1] = SET_NUMBERL(hiWord);
				pResult.Data[2] = SET_NUMBERH(loWord);
				pResult.Data[3] = SET_NUMBERL(loWord);
			}

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		}
		else
		{
			if ( lpItem->m_Type == ITEMGET(13,32) )
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(13,32), 0);

				if ( MAIN_INVENTORY_RANGE(pos) != FALSE )
				{
					pResult.result = -3;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(13,33) )
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(13,33), 0);

				if ( MAIN_INVENTORY_RANGE(pos) != FALSE )
				{
					pResult.result = -3;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(13,34) )
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(13,34), 0);

				if ( MAIN_INVENTORY_RANGE(pos) != FALSE )
				{
					pResult.result = -3;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(13,147) ) // Trophy of Battle
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(13,147), 0);

				if ( MAIN_INVENTORY_RANGE(pos) != FALSE )
				{
					pResult.result = -3;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

					return;
				}
			}
			
			if ( lpItem->m_Type == ITEMGET(14,29) ) // Symbol of Kundun
			{
				for ( int n=0;n<MAIN_INVENTORY_SIZE;n++)
				{ 
					int pos = ::g_KalimaGate.CheckOverlapKundunMark(aIndex, lpItem->m_Level);

					if ( MAIN_INVENTORY_RANGE(pos) )
					{
						if ( MapC[map_num].ItemGive(aIndex, item_num, true) == TRUE )
						{
							BYTE NewOption[MAX_EXOPTION_SIZE];

							::ItemIsBufExOption(NewOption, (lpItem != NULL)?(CItem*)&lpItem->m_Number:NULL);

							g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
								gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
								level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (int)lpItem->m_Durability,
								NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
								NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx>>7,
								g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem)?((CItem *)&lpItem->m_Number):NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem)?((CItem *)&lpItem->m_Number):NULL),
								lpItem->m_BonusSocketOption);
							if (lpItem->m_Type == ITEMGET(14,13))
							{
								g_SeasonPassMng.MissionProgress(aIndex, SEASONPASS_MISSION_JEWEL_OF_BLESS, 1);
							}

							if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)	// Plugins\\NoticeSystem.xml (dump 140464D80)
							{
								g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
							}

							pResult.result = -3;

							IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			

							gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;

							if ( gObj[aIndex].pInventory[pos].m_Durability >= IsOverlapItem(lpItem->m_Type) )
							{
								int NewDur = gObj[aIndex].pInventory[pos].m_Durability - IsOverlapItem(lpItem->m_Type);
								::gObjInventoryItemSet(aIndex, pos, -1);
								gObj[aIndex].pInventory[pos].Clear();
								this->GCInventoryItemDeleteSend(aIndex, pos, 1);
								::ItemSerialCreateSend(aIndex, 235, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(14, 28),
									lpItem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);

								g_Log.Add("[Kalima] [%s][%s] Make Lost Kalima Map (Left Kundun Mark:%d)",
									gObj[aIndex].AccountID, gObj[aIndex].Name, NewDur);

								if ( NewDur > 0 )
								{
									lpItem->m_State = 2;
									lpItem->Give = false;
									lpItem->live = true;
									lpItem->m_Durability = NewDur;

									continue;

								}
							}
							else
							{
								GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
								
							}
							return;
						}
					}
					else
					{
						break;
					}
				}
			}
			if ( lpItem->m_Type == ITEMGET(14,110) ) // Double Goer (dump 1405D3B39..1405D3D0E)
			{
				if ( ItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ItemGetNumberMake(14, 111), "[DoppelGanger] [%s][%s] Make Mirror of Dimension (Left Marker %d)") == true )
				{
					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(12,144) || lpItem->m_Type == ITEMGET(12,146) ) // Mithril & Elixir
			{
				for (int j = 0; j < MAIN_INVENTORY_SIZE; j++)
				{
					BYTE btMainAtribute = lpItem->m_BonusSocketOption & 0x0F;
					int iInventoryPos = g_PentagramSystem.CheckOverlapMythrilPiece(aIndex, lpItem->m_Type, btMainAtribute);

					if (!MAIN_INVENTORY_RANGE(iInventoryPos))
					{
						break;
					}

					int Dur = gObj[aIndex].pInventory[iInventoryPos].m_Durability + lpItem->m_Durability;

					if (Dur <= IsOverlapItem(lpItem->m_Type) && MapC[map_num].ItemGive(aIndex, item_num, 1) == TRUE)
					{
						BYTE NewOption[MAX_EXOPTION_SIZE];

						::ItemIsBufExOption(NewOption, (lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL);

						g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
							gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
							level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (int)lpItem->m_Durability,
							NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
							NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
							g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL),
							lpItem->m_BonusSocketOption);
						if (lpItem->m_Type == ITEMGET(14,13))
						{
							g_SeasonPassMng.MissionProgress(aIndex, SEASONPASS_MISSION_JEWEL_OF_BLESS, 1);
						}

						if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)	// Plugins\\NoticeSystem.xml (dump 140464D80)
						{
							g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
						}

						pResult.result = -3;
						IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

						gObj[aIndex].pInventory[iInventoryPos].m_Durability += lpItem->m_Durability;

						if (gObj[aIndex].pInventory[iInventoryPos].m_Durability < IsOverlapItem(lpItem->m_Type))
						{
							this->GCItemDurSend(aIndex, iInventoryPos, gObj[aIndex].pInventory[iInventoryPos].m_Durability, 0);
							return;
						}

						int NewDur = gObj[aIndex].pInventory[iInventoryPos].m_Durability - IsOverlapItem(lpItem->m_Type);
						::gObjInventoryItemSet(aIndex, iInventoryPos, -1);
						gObj[aIndex].pInventory[iInventoryPos].Clear();
						this->GCInventoryItemDeleteSend(aIndex, iInventoryPos, 1);

						if (lpItem->m_Type == ITEMGET(12, 144))
						{
							ItemSerialCreateSend(aIndex, 233, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(12, 148), 0, 0, 0, 0, 0,
								aIndex, 0, 0, 0, 0, lpItem->m_BonusSocketOption);

							g_Log.Add("[Pentagram] [%s][%s] Make Mythril (Left:%d)", gObj[aIndex].AccountID, gObj[aIndex].Name, NewDur);
						}

						else if (lpItem->m_Type == ITEMGET(12, 146))
						{
							ItemSerialCreateSend(aIndex, 233, gObj[aIndex].X, gObj[aIndex].Y, ItemGetNumberMake(12, 149), 0, 0, 0, 0, 0,
								aIndex, 0, 0, 0, 0, 0);

							g_Log.Add("[Pentagram] [%s][%s] Make elixir (Left:%d)", gObj[aIndex].AccountID, gObj[aIndex].Name, NewDur);
						}

						if (NewDur <= 0)
							return;

						lpItem->m_State = 2;
						lpItem->Give = 0;
						lpItem->live = 1;
						lpItem->m_Durability = NewDur;
					}
				}
			}

			if ( lpItem->m_Type == ITEMGET(13,145) ) // Spirit Map (dump 1405D3D32..1405D3F02)
			{
				if ( ItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ItemGetNumberMake(13, 146), "[Pentagram System] [%s][%s] Make Spirit Map (Left Fragments %d)") == true )
				{
					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,101) ) // Imperial Fort scrap (dump 1405D395E..1405D3B2E)
			{
				if ( ItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ItemGetNumberMake(14, 102), "[IMPERIALGUARDIAN] [%s][%s] Make Gaion's order letter (Left Scraps %d)") == true )
				{
					return;
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,100) ) // Lucky Coin
			{
					int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,100), 0);
					if ( MAIN_INVENTORY_RANGE(pos) )
					{
						pResult.result = -3;

						IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
						if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
						{
							gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
							GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
						}

						g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
						return;
					}
					else
					{
						
					}
			}

			if ( lpItem->m_Type == ITEMGET(14,21) && lpItem->m_Level == 3) // Sign of Lord
			{
				for ( int n=0;n<MAIN_INVENTORY_SIZE;n++)
				{
					int pos = ::g_CastleSiegeSync.CheckOverlapCsMarks(aIndex);

					if ( MAIN_INVENTORY_RANGE(pos) )
					{
						int Dur = gObj[aIndex].pInventory[pos].m_Durability + lpItem->m_Durability;

						if ( Dur <= IsOverlapItem(lpItem->m_Type))
						{
							if ( MapC[map_num].ItemGive(aIndex, item_num, true) == TRUE )
							{
								pResult.result = -3;
								IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
								if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
								{
									gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
									GCItemDurSend( aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability,0);
								}

								g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								return;
							}
						}
						else
						{
							lpItem->m_Durability = Dur - IsOverlapItem(lpItem->m_Type);
							gObj[aIndex].pInventory[pos].m_Durability = IsOverlapItem(lpItem->m_Type);
							GCItemDurSend(aIndex, pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
						}

					}
					else
					{
						break;
					}
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,90)) // Golden cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,90), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,89)) // Red cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,89), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,88)) // White cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,88), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,153)) // White cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,153), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,154)) // White cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,154), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,155)) // White cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,155), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if ( lpItem->m_Type == ITEMGET(14,156)) // White cherry blossom
			{
				int pos = gObjOverlapItemUsingDur((lpItem)?((CItem *)&lpItem->m_Number):NULL, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), ITEMGET(14,156), 0);
				if ( MAIN_INVENTORY_RANGE(pos) )
				{
					pResult.result = -3;
				
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);			
					if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == false)	// dump CGItemGetRequest: stack merge (1402EA260)
					{
						gObj[aIndex].pInventory[pos].m_Durability += lpItem->m_Durability;
						GCItemDurSend(aIndex,pos, gObj[aIndex].pInventory[pos].m_Durability, 0);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
								
					return;
				}

				else
				{
						
				}
			}

			if (g_LuckyItemManager.IsLuckyItemEquipment(lpItem->m_Type) && g_ConfigRead.data.common.AllowGetLuckyItemGround == false)
			{
				char szSetItemName[48] = { 0 };
				int tmpSetOption = 0;
				BYTE NewOption[MAX_EXOPTION_SIZE] = { 0 };

				ItemIsBufExOption(NewOption, (lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL);

				if (gSetItemOption.IsSetItem(lpItem->m_Type))
				{
					if (lpItem->m_SetOption & 1)
					{
						tmpSetOption = 1;
					}
				
					else
					{
						if (lpItem->m_SetOption & 2)
						{
							tmpSetOption = 2;
						}
					}

					strcpy(szSetItemName, gSetItemOption.GetSetOptionName(type, tmpSetOption));
				}

				g_Log.Add("[%s][%s][%d]%d/%d Try Get LuckyItem serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d]",
					gObj[aIndex].AccountID, gObj[aIndex].Name, map_num, gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szSetItemName,
					type, level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (INT)lpItem->m_Durability,
					NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6],
					lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
					g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL),
					g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL));

				pResult.result = -1;
				CancelDropPickUp(aIndex, lpItem);

				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,519), aIndex, 1);
				return;
			}

			if (CCollectItemCount::IsCollectItem(lpItem->m_Type) == true &&	// dump CGItemGetRequest: the Horn Crystals join a stack first
				g_CollectItemCount.JoinStack(aIndex, map_num, item_num, lpItem) != -1)
			{
				pResult.result = -3;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}

			pResult.result = ::gObjInventoryInsertItemTemp(&gObj[aIndex], lpItem);
			
			if ( pResult.result != 0xFF )
			{
				ItemByteConvert((LPBYTE)&pResult.Data[0], lpItem->m_Type, lpItem->m_Option1, lpItem->m_Option2,
					lpItem->m_Option3, lpItem->m_Level, lpItem->m_Durability, lpItem->m_NewOption,
					lpItem->m_SetOption, lpItem->m_JewelOfHarmonyOption, lpItem->m_ItemOptionEx, lpItem->m_SocketOption, lpItem->m_BonusSocketOption, 0);

				if ( MapC[map_num].ItemGive(aIndex, item_num, false) == TRUE )
				{
					BYTE pos = ::gObjInventoryInsertItem(aIndex, lpItem);

					if ( pos == 0xFF )
					{
						pResult.result = -1;
						CancelDropPickUp(aIndex, lpItem);
					}

					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					if ( pos == 0xFF )
					{
						::GCItemListSend(aIndex);
						g_PeriodItemEx.OnRequestPeriodItemList(&gObj[aIndex]);
						g_MonsterSoul.GCSendInventoryList(&gObj[aIndex]);	// dump 1405D4DB1
					}
					else
					{
						BYTE NewOption[MAX_EXOPTION_SIZE];

						::ItemIsBufExOption(NewOption, (lpItem != NULL)?(CItem*)&lpItem->m_Number:NULL);

						g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
							gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
							level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (INT)lpItem->m_Durability,
							NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
							NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx>>7,
							g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem)?((CItem *)&lpItem->m_Number):NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem)?((CItem *)&lpItem->m_Number):NULL),
							lpItem->m_BonusSocketOption);
						this->GCSendGetItemInfoForParty(aIndex, lpItem);

						// dump 1405D5084..1405D52C5: party info, Blood Castle quest item, relics, Arca Battle booty and period item
						// come before the quest / season pass / notice / auto exchange / custom quest / Lua steps
						if ( BC_MAP_RANGE(map_num) )
						{
							int iBridgeIndex = g_BloodCastle.GetBridgeIndex(map_num);

							if ( g_BloodCastle.CheckQuestItemSerial(iBridgeIndex, lpItem) )
							{
								g_BloodCastle.CatchQuestItemByUser(iBridgeIndex, aIndex, lpItem->m_Level);
							}
						}

						if (ITL_MAP_RANGE(map_num) && lpItem->m_Type == ITEMGET(14, 223))
						{
							if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
							{
								g_IllusionTempleLeagueEvent.SetRelicsInventoryPos(gObj[aIndex].MapNumber, aIndex, pos);
								g_IllusionTempleLeagueEvent.SendRelicsUserInfo(&gObj[aIndex]);

								g_Log.Add("[ ITL ] (%d) (Account:%s, Name:%s) picked up Relics Item(serial:%I64d)",
									map_num - MAP_INDEX_ILLUSIONTEMPLE7 + 1, gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->m_Number);
							}
						}

						if (IT_MAP_RANGE(map_num) && lpItem->m_Type == ITEMGET(14, 223))
						{
							if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
							{
								g_IT_Event.SetRelicsInventoryPos(gObj[aIndex].MapNumber, aIndex, pos);
								g_IT_Event.SendRelicsUserInfo(&gObj[aIndex]);

								g_Log.Add("[ ITR ] (%d) (Account:%s, Name:%s) picked up Relics Item(serial:%I64d)",
									map_num - 44, gObj[aIndex].AccountID, gObj[aIndex].Name, lpItem->m_Number);
							}
						}

						// dump 1405D5230..1405D5235: no BattleCore step between the relics and ArcaBattle. The 9.5 SetUBFGetReward
						// (delete the picked UBF reward and send F9:02 / F9:B0 / FC:08, none handled by the IGC.DataServer) is removed;
						// in S22 the reward items stay in the inventory and GD_Req_Save*_RewardInfomation_UBF moves them at the close

						if ( g_ArcaBattle.IsArcaBattleServer() == TRUE && lpItem->m_Type == ITEMGET(13,147) )
						{
							g_ArcaBattle.BootyItemGetCnt(&gObj[aIndex]);
						}

						if ( GetItemKindA(lpItem->m_Type) != ITEM_KIND_A_MUUN_INVENTORY_ITEM && lpItem->m_PeriodItemDuration > 0 )	// dump 14050B190: not the Muun inventory items
						{
							g_PeriodItemEx.SetPeriodItemInfo(&gObj[aIndex], lpItem->m_Type, lpItem->m_Number, lpItem->m_PeriodItemDuration);	// dump 1405D528A

							// dump 1405D5291 / 1405D52AB / 1405D52C5: the whole inventory, the period list and the monster soul list
							// are sent again; the map item goes to state 4 (destroyed one StateSetDestroy cycle later)
							::GCItemListSend(aIndex);
							g_PeriodItemEx.OnRequestPeriodItemList(&gObj[aIndex]);
							g_MonsterSoul.GCSendInventoryList(&gObj[aIndex]);
							lpItem->m_State = 4;
						}

						g_MuQuest.InventoryItemChange(aIndex, lpItem->m_Type);	// dump 1405D52E2: item objectives recounted

						if (lpItem->m_Type == ITEMGET(14,13))	// dump 1405D52E7: Season Pass mission of the Jewel of Bless
						{
							g_SeasonPassMng.MissionProgress(aIndex, SEASONPASS_MISSION_JEWEL_OF_BLESS, 1);
						}

						if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)	// Plugins\\NoticeSystem.xml (dump 140464D80)
						{
							g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
						}

						if (g_ItemAutoExchange.DoExchange(aIndex, lpItem->m_Type, lpItem->m_Level) == true)	// dump CGItemGetRequest 1402EA260
						{
							gObjInventoryDeleteItem(aIndex, pos);
							this->GCInventoryItemDeleteSend(aIndex, pos, 1);
						}

						g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

						LuaPlugin_OnItemGet(aIndex, pos, lpItem->m_Type, lpItem->m_Level, (int)lpItem->m_Durability, lpItem->m_BonusSocketOption);	// dump 1406278F0
					}
				}
				else
				{
					pResult.result = -1;
					CancelDropPickUp(aIndex, lpItem);

					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				}
			}
			else
			{
				pResult.result = -1;
				CancelDropPickUp(aIndex, lpItem);

				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			}
		}
	}
	else
	{
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
	}
}

// Local integration of the consume step repeated in S22 IGC.GameServer_R_dump.exe sub_1405D5600 (CGItemDropRequest 1405D60B6,
// 1405D61B2, 1405D6289, 1405D6373): a stack (IsOverlapItem > 0) over 1 is deleted (gObjInventoryDeleteItem 140675AC0) and
// created again in the inventory (ItemCreateInit 14009AB90 + item create 1403B7980: map 235, same type and level, durability - 1,
// owner the player), any other item is deleted
static void ItemDropConsumeOne(int aIndex, int iPos, int iType, int iLevel, float fDur)
{
	if (IsOverlapItem(iType) > 0 && fDur > 1.0f)
	{
		BYTE btDur = (BYTE)(int)(fDur - 1.0f);

		gObjInventoryDeleteItem(aIndex, iPos);
		ItemSerialCreateSend(aIndex, 235, 0, 0, iType, iLevel, btDur, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
	}

	else
	{
		gObjInventoryDeleteItem(aIndex, iPos);
	}
}

bool GameProtocol::CGItemDropRequest(PMSG_ITEMTHROW * lpMsg, int aIndex, BOOL drop_type)
{
	BOOL CopyItem = FALSE;
	BYTE NewOption[MAX_EXOPTION_SIZE];

	if ( !PacketCheckTime(aIndex) )
		return FALSE;

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return FALSE;
	}

	PMSG_ITEMTHROW_RESULT pResult;

	PHeadSetB((LPBYTE)&pResult, S2C_ITEM_DROP_RESULT, sizeof(pResult));
	pResult.Result = true;
	pResult.Ipos = lpMsg->Ipos;

	if ( gObj[aIndex].m_IfState.use != 0 )
	{
		if ( gObj[aIndex].m_IfState.type != 3 )
		{
			pResult.Result = false;
			return FALSE;
		}
	}

	if ( gObj[aIndex].m_PlayerData->m_bSecurityCheck == false )
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,822));
		pResult.Result = false;
	}

	if ( gObj[aIndex].CloseType != -1 )
		pResult.Result = false;

	if ( gObj[aIndex].m_bMapSvrMoveQuit == true )
	{
		g_Log.Add("[ANTI-HACK][Item Duplication] - Item Drop during MapServer Move [%s][%s]",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		pResult.Result = false;
	}

	if ( !::gObjFixInventoryPointer(aIndex))
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);

	if ( gObj[aIndex].pTransaction == 1 )
	{
		g_Log.Add("[%s][%s] CGItemDropRequest() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);
		pResult.Result = false;
		
		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpMsg->Ipos == 0xFF )	// Null Position
	{
		g_Log.Add("error:%s %d", __FILE__, __LINE__);
		pResult.Result = false;
	}

	// dump 1405D57FF: the main inventory (0..203) and the earrings (237 / 238)
	if ( lpMsg->Ipos < 0 || (lpMsg->Ipos > MAIN_INVENTORY_SIZE-1 && lpMsg->Ipos != INVENTORY_EARRING_L && lpMsg->Ipos != INVENTORY_EARRING_R))	// Out of Bounds
		pResult.Result = false;

	if (!gObjCanItemTouch(lpObj, 0))
		pResult.Result = false;

	// dump 1405D5600: on a MapAttribute.xml PKCustomItemDropEnable map with PlayerKillSystem.xml <PKCustomItemDrop Enabled> every item
	// can be dropped (the item checks below are overridden)
	bool bPKCustomDropMap = pResult.Result == true && g_ConfigRead.pk.bPKCustomItemDrop == true && g_MapAttr.IsPKCustomItemDrop(lpObj->MapNumber) == true &&
		lpObj->pInventory[lpMsg->Ipos].IsItem() == TRUE;

	if (!IsDumpItem(lpObj->pInventory[lpMsg->Ipos].m_Type) && (lpObj->pInventory[lpMsg->Ipos].m_Type != ITEMGET(13, 20) || !lpObj->pInventory[lpMsg->Ipos].m_Level))
		pResult.Result = false;

	if (g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[lpMsg->Ipos].m_Type) || g_LuckyItemManager.IsLuckyItemTicket(lpObj->pInventory[lpMsg->Ipos].m_Type))
	{
		pResult.Result = false;
	}

	// Icarus Preventions about Dinorant
	if ( gObj[aIndex].MapNumber == MAP_INDEX_ICARUS)
	{
		if ( lpMsg->Ipos == lpObj->m_btInvenPetPos )
		{
			if ( lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(13,3) ) // Dinorant
			{
				if( lpObj->pInventory[7].IsItem() == FALSE )
				{
					pResult.Result = false;
				}
			}
		}
		else if ( lpMsg->Ipos == 7 )
		{
			if ( lpObj->pInventory[lpObj->m_btInvenPetPos].m_Type != ITEMGET(13,3) ) // Dinorant 
			{
				pResult.Result = false;
			}
		}
	}

	if ( lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(12,30) ||
		 lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(12,31) ||
		 lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(13,36) ||
		 lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(13,37) )
	{
		pResult.Result = false;
	}

	if (GetWingType(lpObj->pInventory[lpMsg->Ipos].m_Type, WCF_ITEMNUMBER) != NONE_WING && g_ConfigRead.pk.bPkPenaltyDisable== FALSE)
	{
		pResult.Result = false;
	}
	if( g_ConfigRead.data.common.joinmuRemoveItemSellDropRestriction == false)
	{
		if ( (lpObj->pInventory[lpMsg->Ipos].m_Type >= ITEMGET(13,0) && lpObj->pInventory[lpMsg->Ipos].m_Type <= ITEMGET(13,3))
			||  lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(14,13) ||
			lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(14,14) ||
			lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(14,16) ||
			(lpObj->pInventory[lpMsg->Ipos].m_Type >= ITEMGET(12,0)
			&& lpObj->pInventory[lpMsg->Ipos].m_Type <= ITEMGET(12,6)) 	||
			(lpObj->pInventory[lpMsg->Ipos].m_Type >= ITEMGET(12,36)
			&& lpObj->pInventory[lpMsg->Ipos].m_Type <= ITEMGET(12,40)) 
			|| lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(12,15) 
			|| (lpObj->pInventory[lpMsg->Ipos].m_Level > g_ConfigRead.pk.iPkMaxLevelItemDrop 
			&& lpObj->pInventory[lpMsg->Ipos].m_Type < ITEMGET(12,0)) 
			||  (lpObj->pInventory[lpMsg->Ipos].IsSetItem() != FALSE && !g_ConfigRead.pk.bPkDropExpensiveItems)
			||  (lpObj->pInventory[lpMsg->Ipos].IsExtItem() != FALSE && !g_ConfigRead.pk.bPkDropExpensiveItems))
		{
			if ( g_ConfigRead.pk.bPkPenaltyDisable == FALSE )
			{
				pResult.Result = false;
			}
		}
	}
	if ( g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(&lpObj->pInventory[lpMsg->Ipos]) == TRUE )
	{
		pResult.Result = false;
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,272), lpObj->m_Index, 1);
	}

	if ( g_kJewelOfHarmonySystem.IsJewelOfHarmonyOriginal(lpObj->pInventory[lpMsg->Ipos].m_Type) ||
		 g_kJewelOfHarmonySystem.IsJewelOfHarmonyPurity(lpObj->pInventory[lpMsg->Ipos].m_Type)   ||
		 g_kJewelOfHarmonySystem.IsJewelOfHarmonySmeltingItems(lpObj->pInventory[lpMsg->Ipos].m_Type) )
	{
		pResult.Result = false;
	}

	if ( lpObj->pInventory[lpMsg->Ipos].m_Type == ITEMGET(13,39) )
	{
		pResult.Result = false;
	}

	// dump 1405D592E: a period item can not be dropped, but a lucky box (ItemKindB 71) still in time is (it opens its bag), its
	// period entry is removed (1405C40C0 type 2) once the drop goes through below. The dump removes it here, before the remaining
	// checks, so a refused drop would expire the item: ours removes it only for an accepted drop
	bool bPeriodLuckyBox = false;

	if ( lpObj->pInventory[lpMsg->Ipos].IsPeriodItem() == TRUE )
	{
		if ( GetItemKindB(lpObj->pInventory[lpMsg->Ipos].m_Type) == ITEM_KIND_B_LUCKY_BOX && lpObj->pInventory[lpMsg->Ipos].IsPeriodItemExpire() != TRUE )
		{
			bPeriodLuckyBox = true;
		}

		else
		{
			pResult.Result = false;
		}
	}

	if ( g_NewPVP.IsDuel(*lpObj) )
	{
		pResult.Result = false;
	}

	if ( IsJumpingEventItem(lpObj->pInventory[lpMsg->Ipos].m_Type) == TRUE)
	{
		pResult.Result = false;
	}

	// dump 1405D5C3E: the bound items (event items, ItemList Type 5, and the angel items of 1406BE0C0) are never dropped
	if ( IsSetDropExcluded(lpObj->pInventory[lpMsg->Ipos].m_Type) == true )
	{
		pResult.Result = false;
	}

	if (bPKCustomDropMap == true)
	{
		pResult.Result = true;
	}

	if ( pResult.Result == 1 )
	{
		::ItemIsBufExOption(NewOption, &lpObj->pInventory[lpMsg->Ipos]);

		int map = lpObj->MapNumber;
		int type = lpObj->pInventory[lpMsg->Ipos].m_Type;
		int level = lpObj->pInventory[lpMsg->Ipos].m_Level;
		float dur = lpObj->pInventory[lpMsg->Ipos].m_Durability;
		BOOL bIsItem = lpObj->pInventory[lpMsg->Ipos].IsItem();
		BYTE Option1 = lpObj->pInventory[lpMsg->Ipos].m_Option1;
		BYTE Option2 = lpObj->pInventory[lpMsg->Ipos].m_Option2;
		BYTE Option3 = lpObj->pInventory[lpMsg->Ipos].m_Option3;
		BYTE NOption = lpObj->pInventory[lpMsg->Ipos].m_NewOption;
		UINT64 serial = lpObj->pInventory[lpMsg->Ipos].m_Number;
		int PetLevel = lpObj->pInventory[lpMsg->Ipos].m_PetItem_Level;
		UINT64 PetExp = lpObj->pInventory[lpMsg->Ipos].m_PetItem_Exp;
		BYTE SOption = lpObj->pInventory[lpMsg->Ipos].m_SetOption;
		BYTE btItemEffectEx = lpObj->pInventory[lpMsg->Ipos].m_ItemOptionEx;
		UINT64 serial2 = lpObj->pInventory[lpMsg->Ipos].m_Number;
		char szItemName[50] = "Item";
		BYTE JOHOption = g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pInventory[lpMsg->Ipos]);
		BYTE JOHOptionLevel = g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pInventory[lpMsg->Ipos]);

		//Season 4 add-on
		BYTE SocketOption[5];
		BYTE SocketIndex;
		g_SocketOptionSystem.GetSocketOption(&lpObj->pInventory[lpMsg->Ipos], SocketOption, SocketIndex);
		memcpy(SocketOption, lpObj->pInventory[lpMsg->Ipos].m_SocketOption, sizeof(SocketOption));	// dump 1405D5D9E..1405D5DDC: the 5 bytes of the item, any item

		// dump 1405D5E03: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
		if ( !::gObjInventorySearchSerialNumber(lpObj, serial2))	// ANTI DUPE SYSTEM
		{
			CopyItem = TRUE;
			pResult.Result = false;
			bIsItem = FALSE;
		}

		if ( bIsItem == TRUE )
		{
			strcpy(szItemName, lpObj->pInventory[lpMsg->Ipos].GetName());

			if (bPeriodLuckyBox == true)	// dump 1405D596E
			{
				g_PeriodItemEx.RemovePeriodItemData(lpObj, PERIODITEM_NORMAL, type, serial);
			}

			// dump 1405D6092: EventItemDrop.ini FireCrackerUseEffectOnly, a dropped Firecracker (14,11 +2) is used up for the fireworks
			if ( type == ITEMGET(14,11) && level == 2 && g_ItemDropControl.IsFireCrackerUseEffectOnly() == true )
			{
				ItemDropConsumeOne(aIndex, lpMsg->Ipos, type, level, dur);
				FireworksOpenEven(lpObj);
			}

			// dump 1405D6186: only the lucky boxes (ItemKindB 71) open their bag when dropped
			else if (GetItemKindB(type) == ITEM_KIND_B_LUCKY_BOX && g_BagManager.SearchAndUseBag(lpObj->m_Index, BAG_COMMON, type, level) == true)
			{
				ItemDropConsumeOne(aIndex, lpMsg->Ipos, type, level, dur);
				g_Log.Add("[%s][%s][Used Item Bag] : (%d)(X:%d/Y:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			}

			else if ( type == ITEMGET(14,51) )
			{
				ItemDropConsumeOne(aIndex, lpMsg->Ipos, type, level, dur);	// dump 1405D6289
				FireworksOpenEven(&gObj[aIndex]);

				g_Log.Add("[%s][%s][Used Star Fireworks Effect] : (%d)(X:%d/Y:%d)",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);

			}

			else if ( type == ITEMGET(14,63) )
			{
				ItemDropConsumeOne(aIndex, lpMsg->Ipos, type, level, dur);	// dump 1405D6373
				FireworksOpenEven(&gObj[aIndex]);

				g_Log.Add("[%s][%s][Used Pounch Fireworks Effect] : (%d)(X:%d/Y:%d)",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);

			}

			else if (type == ITEMGET(14, 210))
			{
				if (NewYearSummonMonster(lpObj, g_ConfigRead.data.common.NewYearMonsterType[0]) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 211))
			{
				if (NewYearSummonMonster(lpObj, g_ConfigRead.data.common.NewYearMonsterType[1]) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 212))
			{
				if (NewYearSummonMonster(lpObj, g_ConfigRead.data.common.NewYearMonsterType[2]) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 213))
			{
				if (NewYearSummonMonster(lpObj, g_ConfigRead.data.common.NewYearMonsterType[3]) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 217))
			{
				if (SummonGoldColossusMonster(lpObj, 653, 1, 0) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 218))
			{
				if (SummonGoldColossusMonster(lpObj, 654, 1, 0) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 219))
			{
				if (SummonGoldColossusMonster(lpObj, 655, 1, 0) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 220))
			{
				if (SummonGoldColossusMonster(lpObj, 656, 1, 0) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 221))
			{
				if (SummonGoldColossusMonster(lpObj, 657, 1, 0) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
				
				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if (type == ITEMGET(14, 234))
			{
				if (SummonPetEventMonster(lpObj) == FALSE)
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}

				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}

			else if ( type == ITEMGET(12,26) )
			{
				switch ( level )
				{
					case 0:
						{
							gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
							pResult.Result = true;
							int ltype = ITEMGET(12,26);
							int randor = rand()%100;
							int Level;

							if ( randor < 10 )
							{
								Level = 3;
							}
							else if ( randor < 45 )
							{
								Level = 1;
							}
							else
							{
								Level = 2;
							}

							ItemSerialCreateSend(aIndex, GetItemCreateMapNumber(lpObj->MapNumber), lpObj->X, lpObj->Y,	// a ground drop: S22 number of an instance map
								ltype, Level, 1, 0, 0, 0, lpObj->m_Index, 0, 0, 0, 0, 0);
							
							g_Log.Add("[Hidden TreasureBox Event] [%s][%s] Throw Mysterious Bead : Drop (%d) - serial:%I64d",
								lpObj->AccountID, lpObj->Name, Level, serial);
						}
						break;
					case 1: case 2: case 3:
						{
							gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
							pResult.Result = true;

							PMSG_SERVERCMD ServerCmd;

							PHeadSubSetB((LPBYTE)&ServerCmd, S2C_CHARACTER, S2C_CHARACTER_SERVER_CMD, sizeof(ServerCmd));
							ServerCmd.CmdType = 0;
							ServerCmd.X = lpObj->X;
							ServerCmd.Y = lpObj->Y;

							MsgSendV2(lpObj, (LPBYTE)&ServerCmd, sizeof(ServerCmd));
							IOCP.DataSend(lpObj->m_Index, (LPBYTE)&ServerCmd, sizeof(ServerCmd));
													
							g_Log.Add("[Hidden TreasureBox Event] [%s][%s] Throw Crystal (%d) - serial:%I64d",
								lpObj->AccountID, lpObj->Name, level, serial);
						}
						break;
					case 4:

						break;
					case 5:
						g_Log.Add("[Hidden TreasureBox Event] [%s][%s] Throw Surprise Treasure Box - serial:%I64d",
							lpObj->AccountID, lpObj->Name,  serial);
						gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
						pResult.Result = true;

						if ( (rand()%10000) < g_iHiddenTreasureBoxOfflineRate )
						{
							EGReqRegHTOfflineGift(lpObj->m_Index);
						}
						else
						{
							int money = 1000000;
							MapC[lpObj->MapNumber].MoneyItemDrop(money, lpObj->X, lpObj->Y);
							
							g_Log.Add("[Hidden TreasureBox Event] [%s][%s] Event ZenDrop : %d : (%d)(%d/%d)",
								lpObj->AccountID, lpObj->Name, money, lpObj->MapNumber, lpObj->X, lpObj->Y);
						}
						break;
				}
			}
			else if ( type == ITEMGET(13,20) && level == 1 ) // Wizard Ring A
			{
				if ( gObj[aIndex].Level >= 40 )
				{
					if (g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_WARRIORRING_1, aIndex) == true)	// dump 1405D6896: the ring goes only with the bag
					{
						::gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
					}
				}
				else
				{
					PMSG_NOTICE pNotice;

					TNotice::MakeNoticeMsg((TNotice *)&pNotice, 10, Lang.GetText(gObj[aIndex].m_iLangID, 106));
					TNotice::SetNoticeProperty((TNotice *)&pNotice, 10, _ARGB(255, 128, 149, 196), 1, 0, 20);
					TNotice::SendNoticeToUser(aIndex, (TNotice *)&pNotice);
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
			}
			else if ( type == ITEMGET(13,20) && level == 2 ) // Wizard Ring B
			{
				if ( gObj[aIndex].Level >= 80 )
				{
					if (g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_WARRIORRING_2, aIndex) == true)	// dump 1405D6896
					{
						::gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
					}
				}
				else
				{
					PMSG_NOTICE pNotice;

					TNotice::MakeNoticeMsg((TNotice *)&pNotice, 10, Lang.GetText(gObj[aIndex].m_iLangID, 109));
					TNotice::SetNoticeProperty((TNotice *)&pNotice, 10, _ARGB(255, 128, 149, 196), 1, 0, 20);
					TNotice::SendNoticeToUser(aIndex, (TNotice *)&pNotice);
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
			}
			else if ( type == ITEMGET(14,28) ) // Lost Map
			{
				if ( g_KalimaGate.CreateKalimaGate(aIndex, level, lpMsg->px, lpMsg->py))
				{
					g_Log.Add("[Kalima] [%s][%s] Success to Make Kalima Gate (Lost Kalima Map Serial:%I64d)",
						gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].pInventory[lpMsg->Ipos].m_Number);

					gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
				}
				else
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
			}
			else if(type == ITEMGET(14,64) && drop_type != 1)
			{
				pResult.Result = false;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return FALSE;
			}
			else if ( type == ITEMGET(14,20) && ( ((level-1<0)?FALSE:(level-1>4)?FALSE:TRUE) != FALSE ) ) // Remedy Of Love
			{
				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
			}
			else if ( type == ITEMGET(13,7) ) // Contract (Summon)
			{
				int iMonsterID = 0;

				if ( level == 0 )
					iMonsterID = 286;
				else if ( level == 1 )
					iMonsterID = 287;

				if ( g_CsNPC_Mercenary.CreateMercenary(aIndex, iMonsterID, lpMsg->px, lpMsg->py) )
				{
					::gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
				}
				else
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
			}
			else if ( type == ITEMGET(13,11) ) // Guardian / LifeStone
			{
				BOOL bResult = FALSE;

				if (level == 0)
					bResult = g_CsNPC_Guardian.CreateGuardian(aIndex);

				else if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && level == 1 )
					bResult = g_CsNPC_LifeStone.CreateLifeStone(aIndex);

				if ( bResult == TRUE )
					::gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
				else
				{
					pResult.Result = false;
					IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

					return FALSE;
				}
			}

			else if ((type >= ITEMGET(14, 236) && type <= ITEMGET(14, 241)) && level == 0)
			{
				gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);

				switch (type)
				{
				case ITEMGET(14, 236):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_1, aIndex);
					break;
				case ITEMGET(14, 237):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_2, aIndex);
					break;
				case ITEMGET(14, 238):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_3, aIndex);
					break;
				case ITEMGET(14, 239):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_4, aIndex);
					break;
				case ITEMGET(14, 240):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_5, aIndex);
					break;
				case ITEMGET(14, 241):
					g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_ITR_6, aIndex);
					break;
				}

				g_Log.Add("[%s][%s][%d]%d/%d Illusion Pot Item Serial:%I64d (%s:%d/level:%d/skill:%d/op2:%d/op3:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2, Option3);
			}

			else
			{

				int OwnerIndex = aIndex;

				if ( (type >= ITEMGET(14,0) && type <= ITEMGET(14,10)) || (type == ITEMGET(4,7) ) || type ==ITEMGET(4,15) || type == ITEMGET(14,64) )
					OwnerIndex = -1;

				if ( MapC[map].ItemDrop( type, level, dur, lpMsg->px, lpMsg->py, Option1, Option2, Option3,
					NOption, SOption, serial2, OwnerIndex, PetLevel, PetExp, btItemEffectEx, SocketOption, SocketIndex, 0,
					lpObj->pInventory[lpMsg->Ipos].m_btDropFlag) == TRUE )	// dump CGItemDropRequest: CItem+314
				{
					gObjInventoryDeleteItem(aIndex, lpMsg->Ipos);
					pResult.Result = true;

					if ( drop_type == FALSE )
					{
						g_Log.Add("[%s][%s][%d]%d/%d Throw away Serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name, lpObj->MapNumber,
							lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2,
							Option3, (int)dur, NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4],
							NewOption[5], NewOption[6], SOption, btItemEffectEx>>7, JOHOption, JOHOptionLevel,
							gObj[aIndex].pInventory[lpMsg->Ipos].m_BonusSocketOption);
					}
					else
					{
						g_Log.Add("[%s][%s][%d]%d/%d Throw away (Drop) Serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name, lpObj->MapNumber,
							lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2,
							Option3, (int)dur, NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4],
							NewOption[5], NewOption[6], SOption, btItemEffectEx, JOHOption, JOHOptionLevel,
							gObj[aIndex].pInventory[lpMsg->Ipos].m_BonusSocketOption);
					}

					g_MuQuest.InventoryItemChange(aIndex, type);	// dump 1405D6E7F
				}
				else
				{
					pResult.Result = false;
				}
			}
		}
		else	// bIsItem
		{
			g_Log.Add("Does not have item to throw away");
			pResult.Result = false;
		}

		if (pResult.Result == 1)
		{
			g_AnniversaryEvent.AddProgress(aIndex, -1, ANNIVERSARY_OBJ_DROP_ITEM, type);	// dump 1405D6EAB
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	// dump 1405D5E46: an earring dropped on a PKCustomItemDrop map refreshes the inventory like a copied item (1405D5E7B)
	if ( g_ConfigRead.pk.bPKCustomItemDrop == true && g_MapAttr.IsPKCustomItemDrop(lpObj->MapNumber) == true &&
		(lpMsg->Ipos == INVENTORY_EARRING_L || lpMsg->Ipos == INVENTORY_EARRING_R) )
	{
		::GCItemListSend(aIndex);
		g_PeriodItemEx.OnRequestPeriodItemList(lpObj);
		g_MonsterSoul.GCSendInventoryList(lpObj);
	}

	if ( CopyItem != FALSE )
	{
		::GCItemListSend(aIndex);
		g_PeriodItemEx.OnRequestPeriodItemList(lpObj);
		g_MonsterSoul.GCSendInventoryList(lpObj);	// dump 1405D5EC4
	}

	if ( pResult.Result == 1 )
	{
		if ( lpMsg->Ipos < 12 || lpMsg->Ipos == INVENTORY_EARRING_L || lpMsg->Ipos == INVENTORY_EARRING_R )	// dump 1405D5ED6
		{
			if ( lpMsg->Ipos == 10 || lpMsg->Ipos == 11 )
			{
				gObjUseSkill.SkillChangeUse(aIndex);
			}

			::gObjMakePreviewCharSet(aIndex);

			PMSG_USEREQUIPMENTCHANGED pChange;

			PHeadSetB((LPBYTE)&pChange, 0x25, sizeof(pChange));
			pChange.NumberH = SET_NUMBERH(aIndex);
			pChange.NumberL = SET_NUMBERL(aIndex);
			ItemByteConvert(pChange.ItemInfo, lpObj->pInventory[lpMsg->Ipos]);
			pChange.ItemInfo[I_OPTION] = lpMsg->Ipos <<  4;
			pChange.ItemInfo[I_OPTION] |= LevelSmallConvert(aIndex, lpMsg->Ipos) & 0x0F;
			pChange.Element = lpObj->m_iPentagramMainAttribute;
			pChange.Pad21 = 0;
			GCFillEquipmentWingCore(aIndex, pChange.WingCoreType, pChange.WingCoreLevel);	// dump 1405D5F14

			IOCP.DataSend(aIndex, (LPBYTE)&pChange, pChange.h.size);
			MsgSendV2(lpObj, (LPBYTE)&pChange, pChange.h.size);
		}
	}

	return pResult.Result;
}






// S22 layout - dump GCItemMoveResultSend 1405D6EE0 (C3 D3, 28 bytes)
#pragma pack (1)
struct PMSG_INVENTORYITEMMOVE_RESULT
{
	PBMSG_HEAD h;	// C3:D3
	BYTE Pad3;
	BYTE result;	// 4
	BYTE Pad5;
	WORD Pos;	// 6
	BYTE ItemInfo[MAX_ITEM_INFO];	// 8
	BYTE Pad23[5];
};
#pragma pack ()

static_assert(sizeof(PMSG_INVENTORYITEMMOVE_RESULT) == 28, "S22 PMSG_INVENTORYITEMMOVE_RESULT must be 28 bytes");

static_assert(sizeof(PMSG_INVENTORYITEMMOVE) == 24, "S22 PMSG_INVENTORYITEMMOVE must be 24 bytes");

void GameProtocol::GCItemMoveResultSend(int aIndex, BYTE result, WORD pos, LPBYTE const ItemInfo)
{
	PMSG_INVENTORYITEMMOVE_RESULT pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	pMsg.h.c = 0xC3;
	pMsg.h.headcode = S2C_ITEM_MOVE_RESULT;
	pMsg.h.size = sizeof(pMsg);
	pMsg.result = result;
	pMsg.Pos = pos;
	memcpy(pMsg.ItemInfo, ItemInfo, MAX_ITEM_INFO);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	g_HarmonyOptionRenewal.GCSendItemOption(aIndex, result, (BYTE)pos);	// dump 1405D6FB8: C2 55:37 of the moved item (storage = result)
	g_ExtendedOptionSystem.GCSendItemMoveOptions(aIndex, result, pos);	// dump 1405D6EE0
}




// S22 IGC.GameServer_R_dump.exe sub_1405D7090; dynamic move notification at 1405D9161.
void GameProtocol::CGInventoryItemMove(PMSG_INVENTORYITEMMOVE * lpMsg, int aIndex)
{
	BYTE result;
	BYTE ItemInfo[MAX_ITEM_INFO];

	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	if ( !PacketCheckTime(aIndex) )
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
		return;
	}

	if ( !::gObjIsConnectedGP(aIndex))
	{
		g_Log.AddC(TColor::Red, "[%s][%d] error-L3", __FILE__, __LINE__);
		this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
		return;
	}

	
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->m_PlayerData->m_bSecurityCheck == false)
	{
		MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID,822));
		this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
		return;
	}

	LPOBJ lpTradePartner = NULL;

	if (lpMsg->sFlag == 1 || lpMsg->tFlag == 1)
	{
		if (ObjectMaxRange(lpObj->TargetNumber) == false)
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
			return;
		}

		lpTradePartner = &gObj[lpObj->TargetNumber];
	}

	int it_type = 0;

	if ( lpObj->m_PlayerData->m_ReqWarehouseOpen != false )	// dump PD+0xA7B8 (set by OpenWarehouse / CGTalkRequestRecv, cleared by the DS answers)
	{
		g_Log.AddC(TColor::Red, "[%s][%d] error-L3", __FILE__, __LINE__);
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);

		return;
	}

	if ( lpObj->m_PlayerData->m_PentagramMixLock == TRUE )	// dump 1405D72C3, PD+0xAE10
	{
		g_Log.AddC(TColor::Red, "[%s][%d] error-L3", __FILE__, __LINE__);
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		return;
	}

	if ( lpObj->m_bMapSvrMoveReq == true )	// dump 1405D7348: no answer to the client
	{
		lpObj->m_PlayerData->m_ReqWarehouseOpen = false;
		g_Log.Add("[CGInventoryItemMove] MapServerMove User. return!! [%s], IP [%s] ", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if ( lpObj->m_State == 32 )	// dump 1405D73A5
	{
		lpObj->m_PlayerData->m_ReqWarehouseOpen = false;
		g_Log.Add("[CGInventoryItemMove] MapServerMove User.return!! [%s], IP [%s] ", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (g_PersonalStore.IsTransaction(lpObj) == true)
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGInventoryItemMove)", lpObj->AccountID, lpObj->Name);
		return;
	}

	int source = lpMsg->source_item_num;
	int target = lpMsg->target_item_num;

	if ( lpMsg->tFlag == 2 || lpMsg->sFlag == 2 )
	{
			it_type = 6;
	}

	if ( lpMsg->tFlag == 0 && lpMsg->sFlag == 0 )
	{
			it_type = 8;
	}

	if ( (lpMsg->tFlag == 0 && lpMsg->sFlag == 4) ||
		(lpMsg->tFlag == 4 && lpMsg->sFlag == 0) ||
		(lpMsg->tFlag == 4 && lpMsg->sFlag == 4) )
		it_type = 8;

	if (gObjCanItemTouch(lpObj, it_type) == FALSE)
	{
		if ( lpMsg->sItemInfo[I_TYPE] == ITEMGET(4,7) || lpMsg->sItemInfo[I_TYPE] == ITEMGET(4,15) )
		{
			if ( target >= 12 || source < 12 )
			{
				this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
				return;
			}
		}
		else
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			return;
		}
	}

	if ( lpObj->DieRegen != FALSE )
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		return;
	}

	if ( lpObj->Teleport != FALSE )
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		return;
	}

	if ( lpMsg->sFlag == 29 && lpMsg->tFlag == 29 )	// ability card inventory (dump 1406A68E0)
	{
		memset(ItemInfo, 0, sizeof(ItemInfo));
		result = g_AbilityCard.MoveItem(lpObj, source, target, ItemInfo);
		this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);
		return;
	}

	if ( source > 0xFF || target > 0xFF )
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		return;
	}

	ItemInfo[I_TYPE] = lpMsg->sItemInfo[I_TYPE];
	ItemInfo[I_OPTION] = lpMsg->sItemInfo[I_OPTION];
	ItemInfo[I_DUR] = lpMsg->sItemInfo[I_DUR];
	ItemInfo[I_NOPTION] = lpMsg->sItemInfo[I_NOPTION];
	ItemInfo[I_SOPTION] = lpMsg->sItemInfo[I_SOPTION];
	ItemInfo[I_380OPTION] = lpMsg->sItemInfo[I_380OPTION];
	ItemInfo[I_JOHOPTION] = lpMsg->sItemInfo[I_JOHOPTION];
	ItemInfo[I_SOCKET1] = lpMsg->sItemInfo[I_SOCKET1];
	ItemInfo[I_SOCKET2] = lpMsg->sItemInfo[I_SOCKET2];
	ItemInfo[I_SOCKET3] = lpMsg->sItemInfo[I_SOCKET3];
	ItemInfo[I_SOCKET4] = lpMsg->sItemInfo[I_SOCKET4];
	ItemInfo[I_SOCKET5] = lpMsg->sItemInfo[I_SOCKET5];

	if ( lpMsg->sFlag == 3 || lpMsg->tFlag == 3 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 7 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not Chaosbox", lpObj->AccountID, lpObj->Name);

			return;
		}

		if ( lpObj->ChaosLock == TRUE )
		{
			g_Log.Add("[%s][%s] error-L3 : CBMixing", lpObj->AccountID, lpObj->Name);
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		
			return;
		}
	}

	if ( lpMsg->sFlag == 5 || lpMsg->tFlag == 5 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 13 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not DarkTrainerBox", lpObj->AccountID, lpObj->Name);

			return;
		}

		if ( lpObj->ChaosLock == TRUE )
		{
			g_Log.Add("[%s][%s] error-L3 : DarkTrainerBoxMixing", lpObj->AccountID, lpObj->Name);
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
		
			return;
		}
	}

	if ( lpMsg->sFlag == 6 || lpMsg->sFlag == 7 || lpMsg->sFlag == 8 ||
		 lpMsg->tFlag == 6 || lpMsg->tFlag == 7 || lpMsg->tFlag == 8 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type !=7 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not ChaosBox",
				lpObj->AccountID, lpObj->Name);

			return;
		}

		if ( lpObj->ChaosLock == TRUE )
		{
			g_Log.Add("[%s][%s] error-L3 : JewelOfHarmony Mixing",
				lpObj->AccountID, lpObj->Name);
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);

			return;
		}
	}

	if ( lpMsg->sFlag == 9 || lpMsg->tFlag == 9 )
	{
		if ( lpObj->m_IfState.use	 < 1 || lpObj->m_IfState.type !=7 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not ChaosBox",
				lpObj->AccountID, lpObj->Name);

			return;
		}

		if ( lpObj->ChaosLock == TRUE )
		{
			g_Log.Add("[%s][%s] error-L3 : JewelOfHarmony Mixing",
				lpObj->AccountID, lpObj->Name);
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);

			return;
		}
	}

	if ( lpMsg->sFlag == 11 || lpMsg->sFlag == 12 || lpMsg->sFlag == 13 || lpMsg->sFlag == 14 || lpMsg->sFlag == 15 || lpMsg->sFlag == 16 || lpMsg->sFlag == 17 ||
		lpMsg->tFlag == 11 || lpMsg->tFlag == 12 || lpMsg->tFlag == 13 || lpMsg->tFlag == 14 || lpMsg->tFlag == 15 || lpMsg->tFlag == 16 || lpMsg->tFlag == 17 || lpMsg->tFlag == 19 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type !=7 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not ChaosBox",
				lpObj->AccountID, lpObj->Name);

			return;
		}

		if ( lpObj->ChaosLock == TRUE )
		{
			g_Log.Add("[%s][%s] error-L3 : SocketItem Mixing",
				lpObj->AccountID, lpObj->Name);
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);

			return;
		}
	}


	if ( lpMsg->sFlag == 2 || lpMsg->tFlag == 2 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 6 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not Warehouse", lpObj->AccountID, lpObj->Name);

			return;
		}
	}

	if ( lpMsg->sFlag == 1 && lpMsg->tFlag == 0 )
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 1 )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			g_Log.Add("[%s][%s] error-L1 : used not Trade", lpObj->AccountID, lpObj->Name);

			return;
		}
	}

	if ( lpMsg->sFlag == 2 && lpMsg->tFlag == 0 )
	{
		int money = ::GetWarehouseUsedHowMuch(lpObj->Level, lpObj->WarehousePW);

		if ( (lpObj->m_PlayerData->Money - money ) < 1 && (lpObj->WarehouseMoney - money) < 1)
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			char szTemp[256];
			wsprintf(szTemp, Lang.GetText(lpObj->m_iLangID,154), money);
			this->GCServerMsgStringSend(szTemp, lpObj->m_Index, 1);

			return;
		}

		if ( ::bCanWarehouseLock == TRUE )
		{
			if ( lpObj->WarehouseLock == 1 )
			{
				this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
				this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,155), lpObj->m_Index, 1);

				return;
			}
		}
	}
	int type = (ItemInfo[I_TYPE] + ((ItemInfo[I_NOPTION] & 0x80 )*2)) + ((ItemInfo[I_380OPTION] & 0xF0)<<5);

	if( it_type != 8 )
	{
		LPITEM_ATTRIBUTE lpItemAttr = GetItemAttr(type);

		if ( lpItemAttr == NULL )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			return;
		}

		if ( lpItemAttr->QuestItem != false )
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			return;
		}

		if ( type == ITEMGET(14,64) ) // cursed castle water
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, (LPBYTE)&ItemInfo);
			return;
		}
	}

	// the event inventory also goes to the chaos box windows 3 / 10 / 27 (dump 1405D99E5)
	if (lpMsg->sFlag == 21 && lpMsg->tFlag != 21 && lpMsg->tFlag != 1 && lpMsg->tFlag != 3 && lpMsg->tFlag != 10 && lpMsg->tFlag != 27)
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
		return;
	}

	if (lpMsg->sFlag == 1)
	{
		if (lpMsg->tFlag != 21)
		{
			if (lpMsg->tFlag != 1)
			{
				if (IsEventItem(lpObj->Trade[source]) == TRUE)
				{
					GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
					return;
				}
			}
		}
	}

	if (lpMsg->tFlag == 21)
	{
		int type = (ItemInfo[I_TYPE] + ((ItemInfo[I_NOPTION] & 0x80) * 2)) + ((ItemInfo[I_380OPTION] & 0xF0) << 5);

		// dump 1405D87CD: only event items (KindA 11) go to the event inventory (the test was inverted here)
		if (IsEventItem(type) == FALSE)
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
			return;
		}
	}

	// dump 1405D9913 / 1405D99E5: chaos box windows 3 / 10 / 27 <-> event inventory (14069D410 / 14069D110). Own check: a window open
	// and no mix running (the flag 3 checks above cover the chaos box only)
	if (((lpMsg->sFlag == 3 || lpMsg->sFlag == 10 || lpMsg->sFlag == 27) && lpMsg->tFlag == 21) ||
		(lpMsg->sFlag == 21 && (lpMsg->tFlag == 3 || lpMsg->tFlag == 10 || lpMsg->tFlag == 27)))
	{
		if (lpObj->m_IfState.use < 1 || lpObj->ChaosLock == TRUE)
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
			return;
		}

		if (lpMsg->tFlag == 21)
		{
			result = gObjChaosBoxEventInventoryMove(lpObj, source, target);
		}
		else
		{
			result = gObjEventInventoryChaosBoxMove(lpObj, source, target, ItemInfo);
		}

		// the dump also sends the period info of the inventory slot with the target number and the exp breakdown (1405D9AC8 /
		// 1405D9ADB), neither related to these windows: not sent
		this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);
		return;
	}

	// dump 1405D9058: with Common.ini [Custom] EnabledMuunTradePStore 22 -> 0 / 4 go to gObjInventoryMoveItem (flag 4 is refused there)
	if (lpMsg->sFlag == 22 && lpMsg->tFlag != 22 &&
		((lpMsg->tFlag != 0 && lpMsg->tFlag != 4) || g_ConfigRead.data.common.EnabledMuunTradePStore == 0))
	{
		this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
		return;
	}

	if ( (lpMsg->sFlag == 0 && lpMsg->tFlag == 0) ||
 		 (lpMsg->sFlag == 2 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 2) ||
 		 (lpMsg->sFlag == 2 && lpMsg->tFlag == 2) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 3) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 5) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 6) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 7) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 8) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 9) ||
		 (lpMsg->sFlag == 9 && lpMsg->tFlag == 9) ||
		 (lpMsg->sFlag == 9 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 4) ||
		 (lpMsg->sFlag == 4 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 4 && lpMsg->tFlag == 4) ||
		 (lpMsg->sFlag == 5 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 5 && lpMsg->tFlag == 5) ||
		 (lpMsg->sFlag == 6 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 6 && lpMsg->tFlag == 6) ||
		 (lpMsg->sFlag == 7 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 7 && lpMsg->tFlag == 7) ||
		 (lpMsg->sFlag == 8 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 8 && lpMsg->tFlag == 8) ||
		 (lpMsg->sFlag == 3 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 3 && lpMsg->tFlag == 3) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 10) ||
		 (lpMsg->sFlag == 10 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 11) ||
		 (lpMsg->sFlag == 11 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 12) ||
		 (lpMsg->sFlag == 12 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 13) ||
		 (lpMsg->sFlag == 13 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 14) ||
		 (lpMsg->sFlag == 14 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 15) ||
		 (lpMsg->sFlag == 15 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 16) ||
		 (lpMsg->sFlag == 16 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 17) ||
		 (lpMsg->sFlag == 17 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 11 && lpMsg->tFlag == 11) ||
		 (lpMsg->sFlag == 12 && lpMsg->tFlag == 12) ||
		 (lpMsg->sFlag == 13 && lpMsg->tFlag == 13) ||
		 (lpMsg->sFlag == 14 && lpMsg->tFlag == 14) ||
		 (lpMsg->sFlag == 15 && lpMsg->tFlag == 15) ||
		 (lpMsg->sFlag == 16 && lpMsg->tFlag == 16) ||
		 (lpMsg->sFlag == 17 && lpMsg->tFlag == 17) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 19) ||
		 (lpMsg->sFlag == 19 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 19 && lpMsg->tFlag == 19) ||
		 (lpMsg->sFlag == 0 && lpMsg->tFlag == 20) ||
		 (lpMsg->sFlag == 20 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 20 && lpMsg->tFlag == 20) ||
		 (lpMsg->sFlag == 22 && lpMsg->tFlag == 4) ||
		 (lpMsg->sFlag == 22 && lpMsg->tFlag == 0) ||
		 (lpMsg->sFlag == 27 && lpMsg->tFlag == 0))	// dump 1405D9097: the S22 mix item list (27) only goes back to the inventory here
	{
		BOOL DurSSend;
		BOOL DurTSend;

		result = gObjInventoryMoveItem(aIndex, source, target, DurSSend, DurTSend, lpMsg->sFlag, lpMsg->tFlag, (LPBYTE)&ItemInfo);

		if (result == 0 && g_DynamicOptionSystem.IsEnabled())
		{
			g_DynamicOptionSystem.GCSendItemMove(aIndex, (BYTE)source, (BYTE)target, lpMsg->sFlag, lpMsg->tFlag);
		}

		if (lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 3) // Shop
		{
			this->GCPriceSend(lpObj->m_Index, 1, 0);
		}

		if ( result != 0xFF && lpMsg->sFlag == 0 && lpMsg->tFlag == 0 )
		{
			g_MonsterSoul.ItemMove(lpObj, source, target);	// dump CGInventoryItemMove -> 1404541B0
		}

		this->GCItemMoveResultSend(aIndex, result, target, (LPBYTE)&ItemInfo);

		if ( DurSSend != FALSE )
		{
			this->GCItemDurSend(aIndex, source, lpObj->pInventory[source].m_Durability, FALSE);
		}

		if ( DurTSend != FALSE )
		{
			this->GCItemDurSend(aIndex, target, lpObj->pInventory[target].m_Durability, FALSE);
		}

		if ( result != 0xFF && lpMsg->sFlag == 2 && lpMsg->tFlag == 0)
		{
			int money = ::GetWarehouseUsedHowMuch(lpObj->Level, lpObj->WarehousePW);

			if ( (lpObj->m_PlayerData->Money - money) > 0 )
			{
				int iZen = lpObj->m_PlayerData->Money;
				lpObj->m_PlayerData->Money -= money;
				this->GCMoneySend(lpObj->m_Index, lpObj->m_PlayerData->Money);

				g_Log.Add("Pay WareHouse Money(In Inventory) : %d - %d = %d",
					iZen, money, lpObj->m_PlayerData->Money);
			}
			else if ( (lpObj->WarehouseMoney - money) > 0 )
			{
				int iZen = lpObj->WarehouseMoney;
				lpObj->WarehouseMoney -= money;
	
				g_Log.Add("Pay WareHouse Money(In WareHouse) : %d - %d = %d",
					iZen, money, lpObj->WarehouseMoney);

				this->GCWarehouseInventoryMoneySend(aIndex, 1, lpObj->m_PlayerData->Money, lpObj->WarehouseMoney);
			}
		}

		g_MuQuest.InventoryItemChange(aIndex, type);	// dump 1405D9577: item objectives of the moved item recounted
		g_PeriodItemEx.SendPeriodItemInfoOnce(lpObj, &lpObj->pInventory[target]);

		// Plugins\LuaAPI (dump CGInventoryItemMove: 140627C70 / 140627DD0 / 140627E80)
		if ( target < INVETORY_WEAR_SIZE )
		{
			LuaPlugin_OnItemEquip(aIndex, source, target, result);
		}

		if ( source < INVETORY_WEAR_SIZE )
		{
			LuaPlugin_OnItemUnEquip(aIndex, source, target, result);
		}

		if ( source >= INVETORY_WEAR_SIZE && target >= INVETORY_WEAR_SIZE )
		{
			LuaPlugin_OnInventoryMoveItem(aIndex, source, target, result);
		}

		GCSendExpBonusInfo(aIndex);	// dump 1405D95B6..1405DA812: C2 FA:1A exp breakdown after the moves (pet / ring / flag / fenrir bonuses)

		return;
	}

	// dump 1405D981F / 14069D5A0: a muun or a Stone of Evolution of the chaos box windows 10 / 27 back to the muun inventory. Own
	// check as for the event inventory: a window open and no mix running
	if ((lpMsg->sFlag == 10 || lpMsg->sFlag == 27) && lpMsg->tFlag == 22)
	{
		if (lpObj->m_IfState.use < 1 || lpObj->ChaosLock == TRUE)
		{
			this->GCItemMoveResultSend(aIndex, -1, 0, ItemInfo);
			return;
		}

		result = gObjChaosBoxMuunInventoryMove(lpObj, source, target);
		this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);
		g_PeriodItemEx.SendPeriodItemInfoOnce(lpObj, &lpObj->pInventory[target]);	// dump 1405D98D8 (inventory pointer as the dump)
		GCSendExpBonusInfo(aIndex);
		return;
	}

	// dump 1405D9AE1 / 14069AC60: with Common.ini [Custom] EnabledMuunTradePStore a muun of the personal store back to the muun inventory
	if (lpMsg->sFlag == 4 && lpMsg->tFlag == 22 && g_ConfigRead.data.common.EnabledMuunTradePStore != 0)
	{
		result = gObjPShopMuunInventoryMove(lpObj, source, target, ItemInfo);
		this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);

		if (result != 0xFF && result != 0xFD)
		{
			g_CMuunSystem.GCSendMuunPeriodSetItemOnce(lpObj, lpObj->pMuunInventory[target].m_Type, lpObj->pMuunInventory[target].m_Number);	// dump 1405D9C07
			g_PeriodItemEx.SendPeriodItemInfoOnce(lpObj, &lpObj->pInventory[target]);	// dump 1405D9C33 (inventory pointer as the dump)
			GCSendExpBonusInfo(aIndex);
		}

		return;
	}

	if (lpMsg->sFlag == 22 && lpMsg->tFlag == 22)
	{
		result = gObjMuunInvenMove(lpObj, 0, 0, source, target, (LPBYTE)ItemInfo);
		GCItemMoveResultSend(aIndex, result, target, (LPBYTE)ItemInfo);

		if (result != 0xFF && result != 0xFD)	// dump CGInventoryItemMove
		{
			if (source < 3 || target < 3)	// dump 1405D7090: an equipped muun changed (ItemOptionSystem_Exc <Muun> options)
			{
				gObjCalCharacter.CalcCharacter(aIndex);
				g_StaticOptionSystem.ApplyItemBuffs(lpObj);	// dump 140340450
				g_ExtendedOptionSystem.ApplyItemBuffs(lpObj);	// dump 1400A7380
			}

			g_CMuunSystem.GCSendMuunPeriodSetItemOnce(lpObj, lpObj->pMuunInventory[target].m_Type, lpObj->pMuunInventory[target].m_Number);
		}

		LuaPlugin_OnMuunInventoryMoveItem(aIndex, source, target, result);	// dump 140627F30
	}

	if (lpMsg->sFlag == 1 && lpMsg->tFlag == 21)
	{
		result = gObjTradeEventInventoryMove(lpObj, source, target);

		if (result == 255)
		{
			this->GCItemMoveResultSend(aIndex, -1, target, ItemInfo);
			this->CGTradeCancelButtonRecv(aIndex);
		}

		else
		{
			this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);
		}

		if (result == 255)
		{
			lpObj->m_IfState.state = 0;
			this->GCEventInventoryItemListSend(aIndex);
		}

		else
		{
			lpObj->TradeOk = 0;
			lpTradePartner->TradeOk = 0;
			GCTradeOkButtonSend(lpObj->TargetNumber, 2);
			GCTradeOkButtonSend(aIndex, 0);
		}

		return;
	}

	if (lpMsg->sFlag == 21 && lpMsg->tFlag == 1)
	{
		result = gObjEventInventoryTradeMove(lpObj, source, target);
		GCItemMoveResultSend(aIndex, result, target, ItemInfo);

		return;
	}

	if (lpMsg->sFlag == 21 && lpMsg->tFlag == 21)
	{
		BOOL DurSSend = FALSE;
		BOOL DurTSend = FALSE;

		result = gObjEventInvenMove(lpObj, &DurSSend, &DurTSend, source, target);
		this->GCItemMoveResultSend(aIndex, result, target, ItemInfo);

		// port fix: a stack merge that leaves part of the source answers 0xFF (dump 1405DA1C7 stops here) but changed both
		// durabilities, so they are still sent (gObjEventInvenItemOverlap, dump 14069BFEC)
		if (result == 255 && DurSSend == FALSE && DurTSend == FALSE)
		{
			g_Log.Add("Move Event Inventory error s: %d, t: %d", source, target);
			return;
		}

		if (DurSSend)
		{
			this->GCEventItemDurSend(aIndex, source, lpObj->pEventInventory[source].m_Durability);
		}

		if (DurTSend)
		{
			this->GCEventItemDurSend(aIndex, target, lpObj->pEventInventory[target].m_Durability);	// dump 1405DA247: the target item
		}

		if (lpObj->pEventInventory[target].m_Durability == 0.0)
		{
			GCEventInventoryItemDeleteSend(aIndex, target, TRUE);
		}

		LuaPlugin_OnEventInventoryMoveItem(aIndex, source, target, result);	// dump 140627FE0
		return;
	}

	if ( lpMsg->sFlag == 1 && lpMsg->tFlag == 1 )
	{
		result = gObjTradeTradeMove(lpObj, source, target);
		this->GCItemMoveResultSend(aIndex, result, target, (LPBYTE)&ItemInfo);

		return;
	}

	if ( lpMsg->sFlag == 1 && lpMsg->tFlag == 0 )
	{
		result = gObjTradeInventoryMove(lpObj, source, target);

		if ( result == 0xFF )
		{
			this->GCItemMoveResultSend(aIndex, 0xFF, target, (LPBYTE)&ItemInfo);
			this->CGTradeCancelButtonRecv(aIndex);
		}
		else
		{
			this->GCItemMoveResultSend(aIndex, result, target, (LPBYTE)&ItemInfo);
		}

		if ( result == 0xFF )
		{
			lpObj->m_IfState.state = 0;
			GCItemListSend(aIndex);
			g_PeriodItemEx.OnRequestPeriodItemList(lpObj);
			g_MonsterSoul.GCSendInventoryList(lpObj);	// dump 1405DA697: the list is sent again with the inventory
		}
		
		if ( lpObj->TargetNumber >= 0 )
		{
			lpObj->TradeOk = false;
			lpTradePartner->TradeOk = false;
			this->GCTradeOkButtonSend(lpObj->TargetNumber, 2);
			this->GCTradeOkButtonSend(aIndex, 0);
		}

		return;
	}

	if ( lpMsg->sFlag == 0 && lpMsg->tFlag == 1 )
	{
		result = gObjInventoryTradeMove(lpObj, source, target);
		this->GCItemMoveResultSend(aIndex, result, target, (LPBYTE)&ItemInfo);
	}
}



void GameProtocol::GCEquipmentChange(int aIndex, int pos)
{
	PMSG_USEREQUIPMENTCHANGED pChange;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSetB((LPBYTE)&pChange, 0x25, sizeof(PMSG_USEREQUIPMENTCHANGED));
	pChange.NumberH = SET_NUMBERH(aIndex);
	pChange.NumberL = SET_NUMBERL(aIndex);
	ItemByteConvert(pChange.ItemInfo, lpObj->pInventory[pos]);
	pChange.ItemInfo[I_OPTION] = pos << 4;
	pChange.ItemInfo[I_OPTION] |= LevelSmallConvert(aIndex, pos) & MAX_ITEM_LEVEL;
	pChange.Element = lpObj->m_iPentagramMainAttribute;
	pChange.Pad21 = 0;
	GCFillEquipmentWingCore(aIndex, pChange.WingCoreType, pChange.WingCoreLevel);	// dump 1405DAE01

	MsgSendV2(lpObj, (LPBYTE)&pChange, pChange.h.size);
}

// dump 1404BBE80: core type / level of the worn 4th wing for C1:25 (0xFF when the wing holds no core;
// the dump leaves the bytes unset in that case). The dump reads them from the wing core list of the inventory on each call
// (5th class only, PlayerData+152 = ChangeUP 4), not from the values cached by the character calc
void GCFillEquipmentWingCore(int aIndex, BYTE & btType, BYTE & btLevel)
{
	btType = 0xFF;
	btLevel = 0xFF;

	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData == NULL )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->m_PlayerData->ChangeUP < 4 )	// dump 1404BBEC8
	{
		return;
	}

	CItem * lpWing = &lpObj->pInventory[7];

	if ( g_WingCoreSystem.IsCoreWing(lpWing) == false || lpWing->m_SocketOption[0] >= 0xFE )	// dump 1404BBEE4 / 1404BBEF4 / 1404BBF09
	{
		return;
	}

	WINGCORE_INFO * lpInfo = g_WingCoreSystem.GetWingCoreInfo(aIndex, WINGCORE_POS_INVENTORY, lpWing->m_SocketOption[0]);

	if ( lpInfo == NULL )
	{
		return;
	}

	WINGCORE_LIST_DATA * lpCore = g_WingCoreSystem.GetCoreData(lpInfo->wItemCode);	// dump 1404BBF63

	if ( lpCore == NULL )
	{
		return;
	}

	btType = lpCore->iIndex;
	btLevel = lpInfo->btLevel;
}

void GameProtocol::CGTalkRequestRecv(PMSG_TALKREQUEST * lpMsg, int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	int DealerNumber ;
	PMSG_TALKRESULT pResult;
	PMSG_SHOPITEMCOUNT pShopItemCount;

	if ( !PacketCheckTime(aIndex))
		return;

	if ( !gObjIsConnectedGP(aIndex) )
	{
		g_Log.Add("[ANTI-HACK][NPC Talk] Couldn't talk.. (%s)(%s)",
			gObj[aIndex].AccountID, gObj[aIndex].Name);

		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
		return;

	BYTE SendByte[4096];
	int lOfs = 0;

	if ( lpObj->m_IfState.use > 0 )
		return;

	DealerNumber = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( DealerNumber < 0 || DealerNumber > g_ConfigRead.server.GetObjectMax()-1)
		return;

	if ( gObj[DealerNumber].Class == 369 )	// dump 1405DB0F7
		return;

	if ( lpObj->MapNumber != gObj[DealerNumber].MapNumber )
		return;

	// dump 1405DB133..1405DB21D: with the security lock on only these NPCs answer, and only with [Custom] CustomLockCaoz
	// (140424D70: 215..220, 223, 224, 479, 584); otherwise lang 521
	if ( lpObj->m_PlayerData->m_bSecurityCheck == false )
	{
		int iDealerClass = gObj[DealerNumber].Class;
		bool bAllowed = (iDealerClass >= 215 && iDealerClass <= 220) || iDealerClass == 223 || iDealerClass == 224 || iDealerClass == 479 || iDealerClass == 584;

		if ( g_ConfigRead.data.common.CustomLockCaoz == false || bAllowed == false )
		{
			MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID, 521));
			return;
		}
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		if (gObj[DealerNumber].Class == 367)
		{
			if ((lpObj->X < (gObj[DealerNumber].X - 5)) || (lpObj->X>(gObj[DealerNumber].X + 5)) || (lpObj->Y < (gObj[DealerNumber].Y - 10)) || (lpObj->Y >(gObj[DealerNumber].Y + 5)))
			{
				return;
			}
		}
		else if ((lpObj->X < (gObj[DealerNumber].X - 5)) || (lpObj->X>(gObj[DealerNumber].X + 5)) || (lpObj->Y < (gObj[DealerNumber].Y - 5)) || (lpObj->Y >(gObj[DealerNumber].Y + 5)))
		{
			return;
		}

	}
	else
	{
		if ((lpObj->X < (gObj[DealerNumber].X - 5)) || (lpObj->X>(gObj[DealerNumber].X + 5)) || (lpObj->Y < (gObj[DealerNumber].Y - 5)) || (lpObj->Y >(gObj[DealerNumber].Y + 5)))
		{
			return;
		}
	}

	if ( gObj[DealerNumber].Type == OBJ_NPC )
	{
		// the MuQuest talk event is sent by NpcTalk (dump 14055DCE3), not here
		if (NpcTalk(&gObj[DealerNumber], lpObj) == TRUE)
		{
			this->GCAnsCsMapSvrTaxInfo(lpObj->m_Index, 1, g_CastleSiegeSync.GetTaxRateChaos(lpObj->m_Index));
			return;
		}
	}

	if ( ::gObjFixInventoryPointer(aIndex) == false )
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if (gObj[aIndex].pTransaction == 1)
	{
		g_Log.Add("[%s][%s] CGTalkRequestRecv() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);

		return;
	}

	if ( gObj[DealerNumber].Class == 234 )	// Npc Server Division
	{
		pResult.h.c = 0xC3;
		pResult.h.headcode = S2C_NPC_TALK;
		pResult.h.size = sizeof(pResult);
		pResult.result = 5;

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( gObj[DealerNumber].Type == OBJ_NPC && gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_NONE)
		return;

	if ( gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_SHOP )
	{
		SHOP_DATA * lpShopData = g_ShopMng.GetShop(lpObj, &gObj[DealerNumber]);

		if (!lpShopData)
		{
			return;
		}
	}

	if ( g_ConfigRead.data.common.NPCSpeakMerryChristmasChance > 0 )	// Common.ini NPCSpeakMerryChristmas_Chance
	{
		if ( (rand()%g_ConfigRead.data.common.NPCSpeakMerryChristmasChance) == 0 )
		{
			ChatTargetSend(&gObj[DealerNumber], Lang.GetText(gObj[aIndex].m_iLangID,55), aIndex);
		}
	}

	if ( g_ConfigRead.data.common.NPCSpeakHappyNewYearChance > 0 )	// Common.ini NPCSpeakHappyNewYear_Chance
	{
		if ( (rand()%g_ConfigRead.data.common.NPCSpeakHappyNewYearChance) == 0 )
		{
			ChatTargetSend(&gObj[DealerNumber], Lang.GetText(gObj[aIndex].m_iLangID,56), aIndex);
		}
	}

	SHOP_DATA * lpShopData = g_ShopMng.GetShop(lpObj, &gObj[DealerNumber]);

	lpObj->TargetNpcNumber = DealerNumber;
	lpObj->m_IfState.use = 1;
	lpObj->m_IfState.type = 3;
	lpObj->m_ShopTime = 0;
	lpObj->m_btShopTab = 0;
	pResult.h.c = 0xC3;
	pResult.h.headcode = S2C_NPC_TALK;
	pResult.h.size = sizeof(pResult);

	pResult.result = 0x00;

	if (gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_WAREHOUSE)
	{		
		if (gObj[aIndex].m_PlayerData->m_JoinUnityBattle == true || g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
		{
			this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,619), aIndex, 1);
			return;
		}

		// Warehouse Market Fix V5: allow warehouse on Market Server in Loren Market
		const bool bIsMarketEventSquare =
			g_ConfigRead.server.GetServerType() == SERVER_MARKET &&
			gObj[aIndex].MapNumber == MAP_INDEX_LORENMARKET;

		if (!bIsMarketEventSquare &&
			(g_ConfigRead.server.GetServerType() == SERVER_MARKET ||
			 gObj[aIndex].MapNumber == MAP_INDEX_LORENMARKET))
		{
			g_Log.Add("[Error][%s][%s] Try open Warehouse in Market Server or lorenmarket map.",
				lpObj->AccountID, lpObj->Name);
			return;
		}

		if (gObj[aIndex].m_PlayerData->m_ReqWarehouseOpen != false)
		{
			g_Log.Add("[%s][%s] is Already Opening Warehouse (ReqWarehouseOpen), open warehouse failed",
				lpObj->AccountID, lpObj->Name);
			return;
		}

		if (gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
		{
			return;
		}

		if (gObj[aIndex].m_btOpenWarehouse == TRUE)
		{
			g_Log.Add("[%s][%s] is Already Opening Warehouse, open warehouse failed",
				lpObj->AccountID, lpObj->Name);
			return;
		}

		lpObj->m_PlayerData->m_ReqWarehouseOpen = true;
		lpObj->m_IfState.type = 6;
		lpObj->m_IfState.state = 0;
	}

	else if (gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_CHAOSMIX)
	{
		if (bCanChaosBox == TRUE)
		{
			if (lpObj->m_PlayerData->m_bPStoreOpen == true)
			{
				g_Log.Add("[%s][%s] is Already Opening PShop, ChaosBox Failed",
					lpObj->AccountID, lpObj->Name);
				GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,112), lpObj->m_Index, 1);

				return;
			}

			lpObj->m_IfState.type = 7;
			lpObj->m_IfState.state = 0;
			pResult.result = 3;
			if (gObj[DealerNumber].Class == 450)
				pResult.result = 22;
			else if (gObj[DealerNumber].Class == 478)
				pResult.result = 32;
			lpObj->bIsChaosMixCompleted = false;
			pResult.level1 = gDQChaosSuccessRateLevel1;
			pResult.level2 = gDQChaosSuccessRateLevel2;
			pResult.level3 = gDQChaosSuccessRateLevel3;
			pResult.level4 = gDQChaosSuccessRateLevel4;
			pResult.level5 = gDQChaosSuccessRateLevel5;
			pResult.level6 = gDQChaosSuccessRateLevel6;
			pResult.level7 = gDQChaosSuccessRateLevel7;

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			gObjInventoryTrans(lpObj->m_Index);

			g_Log.Add("[%s][%s] Open Chaos Box", lpObj->AccountID, lpObj->Name);
			gObjItemTextSave(lpObj);
			gObjWarehouseTextSave(lpObj);
			GCAnsCsMapSvrTaxInfo(lpObj->m_Index, 1, ::g_CastleSiegeSync.GetTaxRateChaos(lpObj->m_Index));
		}
	}

	else if (gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_SHOP && lpShopData != NULL)
	{
		// S22 dump 1405DAE50 (emulated): A7 with the tab count at +11 (the client opens CGFxNpcShop with them), the items of the tab 1
		// and the store tax
		g_ShopMng.GCShopOpenSend(lpObj, lpShopData);
		this->GCAnsCsMapSvrTaxInfo(aIndex, 2, g_CastleSiegeSync.GetTaxRateStore(aIndex));
	}
	else
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
	}

	if (gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_WAREHOUSE)
	{
		if (gObj[aIndex].m_bMapSvrMoveReq == true)
		{
			gObj[aIndex].m_PlayerData->m_ReqWarehouseOpen = false;
			g_Log.Add("[CGTalkRequestRecv] MapServerMove User. Can't Open WhareHouse. return!! [%s], IP [%s] ",
				gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr);
			return;
		}

		if (gObj[aIndex].m_State == 32)
		{
			gObj[aIndex].m_PlayerData->m_ReqWarehouseOpen = false;
			g_Log.Add("[CGTalkRequestRecv] MapServerMove User. Can't Open WhareHouse. return!! [%s], IP [%s] ",
				gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr);
			return;
		}

		if (gObj[aIndex].m_bMapSvrMoveQuit == true)
		{
			gObj[aIndex].m_PlayerData->m_ReqWarehouseOpen = false;
			g_Log.Add("[CGTalkRequestRecv] MapServerMove User. Can't Open WhareHouse. return!! [%s], IP [%s] ",
				gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr);
			return;
		}

		if (gObj[aIndex].m_IfState.use && gObj[aIndex].m_IfState.type == 19)
		{
			g_Log.Add("[CGTalkRequestRecv][SHOPITEMCOPY][InGameShop Interface Using].[Can't Open WhareHouse] return!! AccID:[%s], IP:[%s], Name :[%s]",
				gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr, gObj[aIndex].Name);
			return;
		}

		if (gObj[aIndex].WarehouseSaveLock == TRUE)
		{
			gObj[aIndex].m_PlayerData->m_ReqWarehouseOpen = false;
			return;
		}

		gObj[aIndex].WarehouseCount = 0;
		GDGetWarehouseList(aIndex, gObj[aIndex].AccountID);
		return;
	}

	if (gObj[DealerNumber].m_btNpcType == NPC_TYPES::NPC_CHAOSMIX)
		return;

	// S22: the items of the tab 1 go with the talk answer; the client asks the other tabs with C1:A0 (CShopMng::CGReqShopItemList)
}




void GameProtocol::GCUserWarehouseSend(LPOBJ lpObj)
{
	if ( lpObj->m_IfState.type != 6 )
		return;

	if ( lpObj->m_IfState.type == 6 && lpObj->m_IfState.state == 1 )
		return;

	if ( lpObj->m_btOpenWarehouse == TRUE )
	{
		g_Log.Add("[%s][%s] is Already Opening Warehouse, open warehouse failed",
			lpObj->AccountID, lpObj->Name);
		return;
	}

	// S22 C2:31 uses a 7-byte header (PMSG_SHOP_ITEM_LIST), confirmed in main.exe 1.21.28.0 VA 0x0104ED8D (Offset = 7)
	PMSG_SHOP_ITEM_LIST pMsg = {};
	static_assert(sizeof(PMSG_SHOP_ITEM_LIST) == 7, "Warehouse list header size");
	BYTE SendByte[sizeof(PMSG_SHOP_ITEM_LIST) + WAREHOUSE_SIZE * (1 + MAX_ITEM_INFO)] = {};
	int lOfs = sizeof(pMsg);

	PHeadSetW((LPBYTE)&pMsg, 0x31, 0);
	pMsg.btCount = 0;
	pMsg.btType = 0;
	pMsg.btTab = 0;

	for ( int n=0;n<WAREHOUSE_SIZE;n++)
	{
		if ( lpObj->pWarehouse[n].IsItem() == TRUE )
		{
			SendByte[lOfs] = n;
			lOfs++;
			ItemByteConvert(&SendByte[lOfs], lpObj->pWarehouse[n] );
			lOfs += MAX_ITEM_INFO;
			pMsg.btCount++;
		}
	}

	pMsg.h.sizeH = SET_NUMBERH(lOfs);
	pMsg.h.sizeL = SET_NUMBERL(lOfs);
	memcpy(SendByte, &pMsg, sizeof(pMsg));

	IOCP.DataSend(lpObj->m_Index, SendByte, lOfs);
	this->GCWarehouseInventoryMoneySend(lpObj->m_Index, 1, lpObj->m_PlayerData->Money, lpObj->WarehouseMoney);

	if ( lpObj->m_IfState.type == 6 )
	{
		lpObj->m_IfState.state = 1;
	}

	lpObj->m_btOpenWarehouse = TRUE;
	LuaPlugin_OnOpenWarehouse(lpObj->m_Index);	// dump 140628090
}

// S22 IGC.GameServer_R_dump.exe sub_1405DCA90: C1:C5 buy from the open tab (client main CGFxNpcShop 0x94F4D1: position, tab, count),
// answered with C1:CA (result, count, position + 15 item bytes per unit); the restore item window does not block it
void GameProtocol::CGBuyRequestRecv(PMSG_BUYREQUEST * lpMsg, int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	PMSG_BUYRESULT pResult;

	PHeadSetB((LPBYTE)&pResult, S2C_BUY_RESULT, 5);
	pResult.Result = 0xFF;
	pResult.Count = 0;

	if ( !PacketCheckTime(aIndex))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bItemLockCheck == false )	// dump CGBuyRequestRecv: item lock, PD+256
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,521));
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (gObj[aIndex].TargetNpcNumber == -1 && gObj[aIndex].m_PlayerData->m_bShopCommand == false)	// dump: or the HuntShopCMD shop (PD+72384)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	LPOBJ lpShopObj = (gObj[aIndex].TargetNpcNumber != -1) ? &gObj[gObj[aIndex].TargetNpcNumber] : NULL;

	SHOP_DATA * lpShopData = g_ShopMng.GetShop(lpObj, lpShopObj, gObj[aIndex].m_PlayerData->m_bShopCommand, lpObj->m_btShopTab);	// dump 1405DCD92: the open tab

	if (!lpShopData)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !::gObjFixInventoryPointer(aIndex))
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( gObj[aIndex].m_ShopTime == 0 )
		gObj[aIndex].m_ShopTime = 1;

	if ( gObj[aIndex].m_ShopTime > 	60 )
	{
		if ( lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 3 )	// dump 1405DCEA3: gObjSetIfState(0) and the HuntShopCMD shop closed
		{
			lpObj->TargetNpcNumber = -1;
			lpObj->m_IfState.use = 0;
			lpObj->m_IfState.type = 0;
			lpObj->m_PlayerData->m_bShopCommand = false;
		}

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->m_IfState.use > 0 )
	{
		if ( lpObj->m_IfState.type != 3 )
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if ( lpMsg->Pos > MAX_ITEM_IN_SHOP-1 || lpMsg->Tab - 1 != lpObj->m_btShopTab || lpObj->m_btShopTab >= MAX_SHOP_TAB )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	CItem * lpShopItem = &lpShopData->m_ShopData.m_item[lpObj->m_btShopTab][lpMsg->Pos];

	if ( lpShopItem->IsItem() == FALSE )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump 1405DD0EF..1405DD25A: 64-bit price with the store tax on top, x3 on the Arca Battle server
	int iTaxRate = g_CastleSiegeSync.GetTaxRateStore(lpObj->m_Index);
	INT64 i64TaxMoney = (INT64)(lpShopItem->m_BuyMoney * (UINT64)iTaxRate / 100);
	INT64 i64StoreTaxMoney = (INT64)lpShopItem->m_BuyMoney + i64TaxMoney;

	if ( g_ArcaBattle.IsArcaBattleServer() == 1 && i64StoreTaxMoney > 0 )
	{
		i64StoreTaxMoney *= 3;
	}

	// dump 1405DD25A..1405DD2E1: a count over 1 is limited to 8 and kept only for the items of KindB 51 (a count of 0 buys nothing,
	// except a serial item)
	int iBuyCount = lpMsg->Count;

	if ( iBuyCount > 1 )
	{
		if ( iBuyCount > MAX_SHOP_BUY_COUNT )
		{
			iBuyCount = MAX_SHOP_BUY_COUNT;
		}

		if ( GetItemKindB(lpShopItem->m_Type) != 51 )
		{
			iBuyCount = 1;
		}
	}

	if ( (INT64)lpObj->m_PlayerData->Money < iBuyCount * i64StoreTaxMoney && g_ItemSellPrice.IsBuyItem(lpShopItem->m_Type) == false )	// dump 140342120
	{
		GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,865), aIndex, 1);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iBuyType = lpShopItem->m_Type;

	if ( iBuyCount == 1 )
	{
		// dump 1405DD3FA..1405DD7BE: one item of 14,0..8, 14,35..40 or 12,288 joins a stack in the inventory (1406764E0); the amount is
		// the durability of the shop item (0 = 1)
		if ( (iBuyType >= ITEMGET(14,0) && iBuyType <= ITEMGET(14,8)) || (iBuyType >= ITEMGET(14,35) && iBuyType <= ITEMGET(14,40)) || iBuyType == ITEMGET(12,288) )
		{
			int iDur = (int)lpShopItem->m_Durability;

			if ( iDur == 0 )
			{
				iDur = 1;
			}

			iDur *= iBuyCount;

			if ( ::gObjSearchItem(lpObj, iBuyType, iDur, lpShopItem->m_Level) == TRUE )
			{
				lpObj->m_PlayerData->Money = (int)(lpObj->m_PlayerData->Money - i64StoreTaxMoney);
				g_CastleSiegeSync.AddTributeMoney((int)i64TaxMoney);

				if ( lpObj->m_PlayerData->Money < 0 )
				{
					lpObj->m_PlayerData->Money = 0;
				}

				this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);

				pResult.Result = 0xFF;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				LuaPlugin_OnShopBuyItem(aIndex, lpShopItem);	// Plugins\LuaAPI (dump CGBuyRequestRecv -> 1406242E0)
				return;
			}
		}

		// dump 1405DD7C3..1405DDD2A: the Muun Energy Converter 16,239 goes to the muun inventory
		if ( iBuyType == ITEMGET(16,239) )
		{
			BYTE btRet = gObjMuunInventoryInsertItem(aIndex, *lpShopItem);

			if ( btRet == 0xFF )
			{
				pResult.Result = 0xFF;
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}

			INT64 i64BuyMoney = (INT64)lpShopItem->m_BuyMoney;

			lpObj->m_PlayerData->Money = (int)(lpObj->m_PlayerData->Money - i64StoreTaxMoney);
			g_CastleSiegeSync.AddTributeMoney((int)i64TaxMoney);

			if ( lpObj->m_PlayerData->Money < 0 )
			{
				lpObj->m_PlayerData->Money = 0;
			}

			this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);

			g_Log.Add("[%s][%s] Shop buy [MAP:%d][X:%d][Y:%d] [%I64d][%I64d][%I64d] [%s] LEV:%d, DUR:%d, OP:[%d][%d][%d]", lpObj->AccountID, lpObj->Name,
				lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY, i64BuyMoney, (INT64)iTaxRate, i64BuyMoney + i64TaxMoney, lpShopItem->GetName(),
				lpShopItem->m_Level, (int)lpShopItem->m_Durability, lpShopItem->m_Option1, lpShopItem->m_Option2, lpShopItem->m_Option3);

			this->GCMuunInventoryItemOneSend(aIndex, btRet);

			pResult.Result = 0xFF;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			LuaPlugin_OnShopBuyItem(aIndex, lpShopItem);	// Plugins\LuaAPI (dump CGBuyRequestRecv -> 1406242E0)
			return;
		}
	}

	if ( g_ItemSellPrice.IsBuyEnable() == true )	// Plugins\ItemPriceSystem.xml ItemBuy (dump CItemSellPrice::BuyItem 140341AC0)
	{
		int iBuyResult = g_ItemSellPrice.BuyItem(aIndex, lpShopItem->m_Type, lpShopItem);

		if ( iBuyResult == 1 || iBuyResult == 2 )	// the DataServer answer (ItemSerialCreateRecv 222) sends the item
		{
			pResult.Result = 0xFF;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if ( lpShopItem->m_serial == 0 )
	{
		if ( GetItemAttr(lpShopItem->m_Type) == NULL )
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		// dump 1405DE015..1405DE662: one inventory insert per unit, the answer lists each position; only the units that fit are paid
		for ( int i = 0; i < iBuyCount; i++ )
		{
			BYTE btPos = gObjShopBuyInventoryInsertItem(aIndex, *lpShopItem);

			if ( btPos != 0xFF )
			{
				pResult.Item[pResult.Count].Pos = btPos;
				ItemByteConvert(pResult.Item[pResult.Count].ItemInfo, *lpShopItem);
				pResult.Count++;
			}
		}

		if ( pResult.Count > 0 )
		{
			INT64 i64BuyMoney = (INT64)lpShopItem->m_BuyMoney * pResult.Count;

			pResult.Result = 0;
			lpObj->m_PlayerData->Money = (int)(lpObj->m_PlayerData->Money - pResult.Count * i64StoreTaxMoney);
			g_CastleSiegeSync.AddTributeMoney((int)(pResult.Count * i64TaxMoney));

			if ( lpObj->m_PlayerData->Money < 0 )
			{
				lpObj->m_PlayerData->Money = 0;
			}

			this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);

			g_Log.Add("[%s][%s] Shop buy [MAP:%d][X:%d][Y:%d] [COUNT:%d] [%I64d][%I64d][%I64d] [%s] LEV:%d, DUR:%d, OP:[%d][%d][%d]", lpObj->AccountID, lpObj->Name,
				lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY, pResult.Count, i64BuyMoney, (INT64)iTaxRate, i64BuyMoney + i64TaxMoney,
				lpShopItem->GetName(), lpShopItem->m_Level, (int)lpShopItem->m_Durability, lpShopItem->m_Option1, lpShopItem->m_Option2, lpShopItem->m_Option3);
		}

		PHeadSetB((LPBYTE)&pResult, S2C_BUY_RESULT, 5 + pResult.Count * sizeof(PMSG_BUYRESULT_ITEM));
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		LuaPlugin_OnShopBuyItem(aIndex, lpShopItem);	// Plugins\LuaAPI (dump CGBuyRequestRecv -> 1406242E0)
		return;
	}

	LPITEM_ATTRIBUTE lpAttr = GetItemAttr(lpShopItem->m_Type);

	if ( lpAttr == NULL || CheckInventoryEmptySpace(lpObj, lpAttr->Height, lpAttr->Width) == FALSE )
	{
		pResult.Result = 0xFF;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	INT64 i64BuyMoney = (INT64)lpShopItem->m_BuyMoney;

	lpObj->m_PlayerData->Money = (int)(lpObj->m_PlayerData->Money - i64StoreTaxMoney);
	g_CastleSiegeSync.AddTributeMoney((int)i64TaxMoney);

	if ( lpObj->m_PlayerData->Money < 0 )
	{
		lpObj->m_PlayerData->Money = 0;
	}

	this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);

	// dump 1405DE86F..1405DEBCD: the serial item is created by the DataServer (destination 222) with its options, sockets and the 3
	// option slots (CItem::m_ExtOption); the DataServer answer (ItemSerialCreateRecv 222) sends the result
	ItemCreateEx(aIndex, 222, 0, 0, lpShopItem->m_Type, lpShopItem->m_Level, (BYTE)lpShopItem->m_Durability, lpShopItem->m_Option1, lpShopItem->m_Option2,
		lpShopItem->m_Option3, aIndex, lpShopItem->m_NewOption, lpShopItem->m_SetOption, 0, lpShopItem->m_SocketOption, lpShopItem->m_BonusSocketOption,
		lpShopItem->m_ExtOption);

	g_Log.Add("[%s][%s] Request to Shop buy (Serial Item) [MAP:%d][X:%d][Y:%d] [%I64d][%I64d][%I64d] [%s] LEV:%d, DUR:%d, OP:[%d][%d][%d]", lpObj->AccountID, lpObj->Name,
		lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY, i64BuyMoney, (INT64)iTaxRate, i64BuyMoney + i64TaxMoney, lpShopItem->GetName(),
		lpShopItem->m_Level, (int)lpShopItem->m_Durability, lpShopItem->m_Option1, lpShopItem->m_Option2, lpShopItem->m_Option3);

	LuaPlugin_OnShopBuyItem(aIndex, lpShopItem);	// Plugins\LuaAPI (dump CGBuyRequestRecv -> 1406242E0)
}



struct PMSG_SELLRESULT
{
	PBMSG_HEAD h;	// C1:33
	BYTE Result;	// 3
	DWORD Money;	// 4
};



// S22 IGC.GameServer_R_dump.exe sub_1405DF070: C1:4A sale to the open shop (position, inventory type), answered with C1:A0 (result,
// zen); the event inventory goes to CGSellEventItem
void GameProtocol::CGSellRequestRecv(PMSG_SELLREQUEST * lpMsg, int aIndex)
{
	PMSG_SELLRESULT pResult;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSetB((LPBYTE)&pResult, S2C_SELL_RESULT, sizeof(pResult));
	pResult.Result = false;
	pResult.Money = 0;

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bItemLockCheck == false )	// dump CGSellRequestRecv: item lock, PD+256
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,521));
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->m_IfState.use > 0 && lpObj->m_IfState.type != 3 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !PacketCheckTime(aIndex))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !::gObjFixInventoryPointer(aIndex))
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( !::gObjFixEventInventoryPointer(aIndex))	// dump 1405DF2BC
	{
		g_Log.Add("[Fix EventInv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( gObj[aIndex].pTransaction == 1 )
	{
		g_Log.Add("[%s][%s] CGSellRequestRecv() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);

		return;
	}

	if (gObj[aIndex].TargetNpcNumber == -1 && gObj[aIndex].m_PlayerData->m_bShopCommand == false)	// dump: or the HuntShopCMD shop (PD+72384)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	LPOBJ lpShopObj = (gObj[aIndex].TargetNpcNumber != -1) ? &gObj[gObj[aIndex].TargetNpcNumber] : NULL;

	SHOP_DATA * lpShopData = g_ShopMng.GetShop(lpObj, lpShopObj, gObj[aIndex].m_PlayerData->m_bShopCommand, lpObj->m_btShopTab);	// dump 1405DF4C0: the open tab

	if (!lpShopData)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !gObjCanItemTouch(lpObj, 3))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpMsg->btInventoryType != 0 )	// S22: sale from the event inventory (dump 1405DF538 -> 1405E115F)
	{
		this->CGSellEventItem(lpMsg, aIndex, lpShopData);
		return;
	}

	// dump 1405DF54C..1405DF5E0: the bags, the pentagram and the two earrings
	if ( lpMsg->Pos > MAIN_INVENTORY_SIZE-1 && lpMsg->Pos != INVENTORY_PENTAGRAM && lpMsg->Pos != INVENTORY_EARRING_L && lpMsg->Pos != INVENTORY_EARRING_R )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("Item location value exceeds: %d", lpMsg->Pos);
		return;
	}

	// dump 1405DF070: the option limits follow the position check, S22 has no serial-0 item check (9.5 AntiHack.ini SerialZeroCheck)
	int iLimitText = gObjItemOptionLimitCheck(&lpObj->pInventory[lpMsg->Pos], 2);	// earrings / 4th / 5th wings over CanSellTradeMaxOpt*

	if (iLimitText != 0)
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, iLimitText), g_ConfigRead.data.common.FullOptionItemMaxOpt[iLimitText - 868]);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump 1405DF9AB: Common.ini CanSellToShopFullExcItem 0, an item with all the excellent options of its kind is not sold (lang 871).
	// The old test m_NewOption == 63 missed the S22 options kept in the socket bytes
	if (g_ConfigRead.data.common.ShopExcItemLimit == FALSE && gObjItemFullExcOptionCheck(&lpObj->pInventory[lpMsg->Pos]) == true)
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, 871));
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump 1405DFB60: Common.ini SocketOptionLimitShop, a socket item with at least that many sockets is not sold (lang 872)
	if (g_ConfigRead.data.common.SocketOptionLimit[0] > 0 && g_SocketOptionSystem.IsSocketItem(&lpObj->pInventory[lpMsg->Pos]) == true &&
		GetItemSocketSlotCount(&lpObj->pInventory[lpMsg->Pos]) >= g_ConfigRead.data.common.SocketOptionLimit[0])
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, 872), g_ConfigRead.data.common.SocketOptionLimit[0]);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(g_ConfigRead.data.common.EnableSellAllItems == false)
	{
		if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(14,11) ) // Box of Luck
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( lpObj->pInventory[lpMsg->Pos].m_QuestItem != false ) 
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	
		if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(13,20) && lpObj->pInventory[lpMsg->Pos].m_Level == 1) // Wizards Ring +1
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(13,20) && lpObj->pInventory[lpMsg->Pos].m_Level == 2) // Wizards Ring +2
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(12,26) &&
			(lpObj->pInventory[lpMsg->Pos].m_Level == 1 ||
			lpObj->pInventory[lpMsg->Pos].m_Level == 2 || 
			lpObj->pInventory[lpMsg->Pos].m_Level == 3 || 
			lpObj->pInventory[lpMsg->Pos].m_Level == 4 || 
			lpObj->pInventory[lpMsg->Pos].m_Level == 5 ))
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( g_kJewelOfHarmonySystem.IsStrengthenByJewelOfHarmony(&lpObj->pInventory[lpMsg->Pos]) == TRUE && g_ConfigRead.data.common.joinmuRemoveItemSellDropRestriction == false)
		{
			GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,267), lpObj->m_Index, 1);
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if (lpObj->pInventory[lpMsg->Pos].IsPeriodItem() == TRUE && lpObj->pInventory[lpMsg->Pos].IsPeriodItemExpire() == FALSE)
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( lpObj->pInventory[lpMsg->Pos].IsPeriodItem() == TRUE )
		{
			if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(12,266) ||
				lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(12,267) )
			{
				lpObj->pInventory[lpMsg->Pos].SetPeriodItemExpire();
				g_PeriodItemEx.RemovePeriodItemDataByForce(lpObj, lpObj->pInventory[lpMsg->Pos].m_Type, lpObj->pInventory[lpMsg->Pos].m_Number);
			}

			else if ( lpObj->pInventory[lpMsg->Pos].IsPeriodItemExpire() == FALSE )
			{
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}
		}
	}

	if ( lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(14,12) && lpObj->pInventory[lpMsg->Pos].m_Level == 1) // Heart+1
	{
		pResult.Result = true;
		pResult.Money = lpObj->m_PlayerData->Money;
		gObjInventoryItemSet(aIndex, lpMsg->Pos, -1);
		lpObj->pInventory[lpMsg->Pos].Clear();
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		return;
	}

	if (!IsSellToNPCItem(lpObj->pInventory[lpMsg->Pos].m_Type))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (g_ItemRestriction.IsBlocked(lpObj, &lpObj->pInventory[lpMsg->Pos], g_ItemRestriction.m_bAllowSellToNPC) == true)	// dump 1405E0305
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->m_PlayerData->m_bRestoreItemOpen == true )	// dump 1405E0396: no sale while the restore item window is open (obj+0x1041)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->pInventory[lpMsg->Pos].IsItem() == FALSE )
	{
		pResult.Result = false;
		pResult.Money = lpObj->m_PlayerData->Money;
		g_Log.Add("Invalid item index %s %d (%s) Pos: %d", __FILE__, __LINE__, lpObj->Name, lpMsg->Pos);
		g_Log.Add("ID: %s CharID: %s ", lpObj->AccountID, lpObj->Name);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	}
	else
	{
		BYTE NewOption[MAX_EXOPTION_SIZE];
		int iAddZen = 0;
		int type = lpObj->pInventory[lpMsg->Pos].m_Type;

		if ( ChaosMixGetPetItemType(type) != -1 )	// dump 1405E057E: every pet kind (1406BE960) takes the pet price
		{
			lpObj->pInventory[lpMsg->Pos].PetValue();
		}
		else
		{
			lpObj->pInventory[lpMsg->Pos].Value();
		}

		iAddZen = lpObj->pInventory[lpMsg->Pos].m_SellMoney;

		if ( g_ConfigRead.data.common.joinmuSellPriceZero == true )	// dump 1405E0610: [Custom] IsItemPrice0 (g_ConfigRead+0x4B1)
		{
			iAddZen = 0;
		}

		/*if (lpObj->m_PlayerData->VipType != 0) // not used for now
		{
			iAddZen *= g_VipSystem.GetShopSellPriceMultipler(lpObj);
		}*/

		if ( gObjCheckMaxZen(aIndex, iAddZen) == FALSE )
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		bool bRestoreItem = false;

		// Plugins\ItemPriceSystem.xml ItemSell (dump CItemSellPrice::SellItem 1403417D0) unless CustomSellCMD is on; only a sale for zen
		// goes to the restore list (dump 1405E0662..1405E0832, CCancelItemSale::RegisterSoldItem 14047B980)
		if (g_ItemSellPrice.IsSellCommand() == true || g_ItemSellPrice.SellItem(aIndex, lpObj->pInventory[lpMsg->Pos].m_Type,
			lpObj->pInventory[lpMsg->Pos].m_Level, (int)lpObj->pInventory[lpMsg->Pos].m_Durability, &lpObj->pInventory[lpMsg->Pos]) == false)
		{
			lpObj->m_PlayerData->Money += iAddZen;
			bRestoreItem = g_CancelItemSale.RegisterSoldItem(aIndex, lpMsg->Pos, iAddZen);
		}

		pResult.Result = true;
		pResult.Money = lpObj->m_PlayerData->Money;

		

		ItemIsBufExOption(NewOption, &lpObj->pInventory[lpMsg->Pos]);

		g_Log.Add("[%s][%s] Shop [MAP:%d][X:%d][Y:%d] Item Sell Money:%d %s:%d/%d/%d/%d/%I64d Dur:%d Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", 
			lpObj->AccountID, lpObj->Name,
			lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY,
			iAddZen, lpObj->pInventory[lpMsg->Pos].GetName(), 
			lpObj->pInventory[lpMsg->Pos].m_Level, lpObj->pInventory[lpMsg->Pos].m_Option1,
			lpObj->pInventory[lpMsg->Pos].m_Option2, lpObj->pInventory[lpMsg->Pos].m_Option3,
			lpObj->pInventory[lpMsg->Pos].m_Number, (int)lpObj->pInventory[lpMsg->Pos].m_Durability,
			NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6], 
			lpObj->pInventory[lpMsg->Pos].m_SetOption, lpObj->pInventory[lpMsg->Pos].m_ItemOptionEx >> 7,
			g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pInventory[lpMsg->Pos]),
			g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pInventory[lpMsg->Pos]),
			lpObj->pInventory[lpMsg->Pos].m_BonusSocketOption);

		// S22: an item kept in the restore list keeps its pentagram jewels (they are deleted when it leaves the list)
		if (bRestoreItem == false && g_PentagramSystem.IsPentagramItem(&lpObj->pInventory[lpMsg->Pos]))
		{
			g_PentagramSystem.DelPentagramJewelInfo(aIndex, &lpObj->pInventory[lpMsg->Pos]);
		}

		bool bSendEquip = false;

		if ((lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(13,169) || lpObj->pInventory[lpMsg->Pos].m_Type == ITEMGET(13,170)) && (lpMsg->Pos == 10 || lpMsg->Pos == 11))
		{
			bSendEquip = true;
		}

		g_MonsterSoul.DelConverter(lpObj, lpObj->pInventory[lpMsg->Pos].m_Type, lpObj->pInventory[lpMsg->Pos].m_Number);	// dump 1404552E0

		CItem SoldItem = lpObj->pInventory[lpMsg->Pos];	// dump 1405E1060: copy for the Lua event after the deletion

		::gObjInventoryDeleteItem(aIndex, lpMsg->Pos);

		if (bSendEquip == true)
		{
			this->GCEquipmentSend(aIndex);
		}

		if ( lpMsg->Pos == 10 || lpMsg->Pos == 11 )
		{
			::gObjUseSkill.SkillChangeUse(aIndex);
		}

		::gObjMakePreviewCharSet(aIndex);

		LuaPlugin_OnShopSellItem(aIndex, &SoldItem);	// Plugins\LuaAPI onShopSellItem (dump 1405E1154 -> 140624610): after the sale, cannot cancel it

		//GCItemListSend(lpObj->m_Index); // with this, user CAN NOT bug uniria and dinorant
		//g_PeriodItemEx.OnRequestPeriodItemList(lpObj); // cause visual bug while selling items to shop using rmb
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
}


// dump CGSellRequestRecv 1405E115F..1405E1AF2: S22 sale of an event inventory item (PMSG_SELLREQUEST btInventoryType != 0),
// after the common checks of CGSellRequestRecv
void GameProtocol::CGSellEventItem(PMSG_SELLREQUEST * lpMsg, int aIndex, SHOP_DATA * lpShopData)
{
	PMSG_SELLRESULT pResult;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSetB((LPBYTE)&pResult, S2C_SELL_RESULT, sizeof(pResult));
	pResult.Result = false;
	pResult.Money = 0;

	if ( lpMsg->Pos >= EVENT_INVENTORY_SIZE || lpObj->pEventInventory == NULL )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("Event Item location value exceeds: %d", lpMsg->Pos);
		return;
	}

	CItem * lpItem = &lpObj->pEventInventory[lpMsg->Pos];

	if ( !IsSellToNPCItem(lpItem->m_Type) )	// 1406BD430
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->m_PlayerData->m_bRestoreItemOpen == true )	// obj+0x1041
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpItem->IsItem() == FALSE )
	{
		pResult.Money = lpObj->m_PlayerData->Money;
		g_Log.Add("Invalid Event item index %s %d (%s) Pos: %d", __FILE__, __LINE__, lpObj->Name, lpMsg->Pos);
		g_Log.Add("ID: %s CharID: %s ", lpObj->AccountID, lpObj->Name);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	lpItem->Value();

	int iAddZen = lpItem->m_SellMoney;

	if ( g_ConfigRead.data.common.joinmuSellPriceZero == true )	// g_ConfigRead+0x4B1
	{
		iAddZen = 0;
	}

	if ( gObjCheckMaxZen(aIndex, iAddZen) == FALSE )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	g_CancelItemSale.RegisterSoldItem(aIndex, lpMsg->Pos, iAddZen, true);	// dump 14047B980 with the event inventory flag r9b = 1
	lpObj->m_PlayerData->Money += iAddZen;

	pResult.Result = true;
	pResult.Money = lpObj->m_PlayerData->Money;

	BYTE NewOption[MAX_EXOPTION_SIZE];
	ItemIsBufExOption(NewOption, lpItem);

	g_Log.Add("[%s][%s] Shop [MAP:%d][X:%d][Y:%d] EventItem Sell Money:%d %s:%d/%d/%d/%d/%I64d Dur:%d Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]",
		lpObj->AccountID, lpObj->Name,
		lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY,
		iAddZen, lpItem->GetName(), lpItem->m_Level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, lpItem->m_Number,
		(int)lpItem->m_Durability, NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6],
		lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
		g_kJewelOfHarmonySystem.GetItemStrengthenOption(lpItem), g_kJewelOfHarmonySystem.GetItemOptionLevel(lpItem),
		lpItem->m_BonusSocketOption);

	CItem SoldItem = *lpItem;

	gObjEventInventoryDeleteItem(aIndex, lpMsg->Pos);	// 14069B420
	LuaPlugin_OnShopSellEventItem(aIndex, &SoldItem);	// Plugins\LuaAPI onShopSellEventItem (1406248E0)

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
}

// dump 1406BA2E0: repair price of the spirit pets (Dark Raven / Horse, Divine Horse and Spirits): buy money for the Dark Raven /
// Horse, FormulaData PetItem 4 (Divine Horse) / 11 (Divine Spirits) of the pet level times 255 for the others, then the
// missing durability part, doubled at zero durability
static int GetNeedMoneyPetItemDurRepaire(CItem * DurItem, BOOL RequestPos)
{
	float ItemDurability = DurItem->m_Durability;

	if ( ::HasItemDurability(DurItem->m_Type) == FALSE )
	{
		return -1;
	}

	float BaseDurability = DurItem->m_BaseDurability;

	if ( ItemDurability == BaseDurability )
	{
		return 0;
	}

	int iPrice = 0;	// local: the dump reads an unset stack slot for a type out of 0..6 (never reached, ChaosMixGetPetItemType first)
	int iPetType = gObjGetSpiritPetType(DurItem->m_Type);

	if ( iPetType == SPIRIT_PET_DARK_RAVEN || iPetType == SPIRIT_PET_DARK_HORSE )
	{
		iPrice = (int)DurItem->m_BuyMoney;
	}
	else if ( iPetType == SPIRIT_PET_DIVINE_HORSE || (iPetType >= SPIRIT_PET_FIRE_DIVINE_SPIRIT && iPetType <= SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT) )
	{
		double dArgs[2] = { (double)DurItem->m_PetItem_Level, (double)DurItem->m_PetItem_Level };
		double dValue = 0.0;

		g_FormulaData.GetValue(FORMULA_TYPE_PET_ITEM, (iPetType == SPIRIT_PET_DIVINE_HORSE) ? 4 : 11, dArgs, 2, dValue);
		iPrice = (int)(dValue * 255.0);	// 140A74740
	}

	float fMissing = (float)(1.0 - ItemDurability / BaseDurability);

	if ( iPrice > 400000000 )
	{
		iPrice = 400000000;
	}

	float fMoney = fMissing * (float)iPrice;

	if ( ItemDurability <= 0.0f )
	{
		fMoney += fMoney;
	}

	if ( RequestPos == TRUE )
	{
		fMoney = (float)(fMoney * 1.1 + fMoney);	// 140A74640
	}

	int iMoney = (int)fMoney;

	if ( iMoney >= 1000 )
	{
		iMoney = iMoney / 100 * 100;
	}
	else if ( iMoney > 100 )
	{
		iMoney = iMoney / 10 * 10;
	}

	return iMoney;
}

// dump 1406B9540: the price is the buy money divided by the item sell price divisor of the rare item price info
// (g_ConfigRead+0x2FB4); the spirit pets go to 1406BA2E0; a request from the NPC (RequestPos) costs 2.1 times
int GameProtocol::GetNeedMoneyItemDurRepaire(/*int aIndex, */CItem *  DurItem, BOOL RequestPos)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		return 1;
	}

	int type = DurItem->m_Type;

	if ( ChaosMixGetPetItemType(type) != -1 )
	{
		return GetNeedMoneyPetItemDurRepaire(DurItem, RequestPos);
	}

	float ItemDurability = DurItem->m_Durability;

	if ( type == ITEMGET(13,10) ) // Transformation Ring
	{
		return 0;
	}

	if ( ::HasItemDurability(type) == FALSE )
	{
		return -1;
	}

	float lc4 = DurItem->m_BaseDurability;

	if ( ItemDurability == lc4 )
	{
		return 0;
	}

	int lc7 = (int)(DurItem->m_BuyMoney / g_ConfigRead.itemPrices.btItemSellPriceDivisor);

	if ( lc7 > 400000000 )
	{
		lc7 = 400000000 / 100 * 100;
	}
	else if ( lc7 >= 1000 )
	{
		lc7 = lc7 / 100 * 100;
	}
	else if ( lc7 >= 100 )
	{
		lc7 = lc7 / 10 * 10;
	}

	float lc8 = (float)sqrt((double)lc7);	// 1403EFBB0
	float lc6 = (float)(1.0 - (double)(ItemDurability / lc4));
	float lc5 = (float)((double)sqrtf(lc8) * ((double)lc8 * 3.0) * (double)lc6 + 1.0);	// 140A74680 / 140A74638

	if ( ItemDurability <= 0.0f )
	{
		lc5 *= ::GetAllRepairItemRate(type);	// 1406BBE90
	}

	if ( RequestPos == TRUE )
	{
		lc5 = (float)(lc5 * 1.1 + lc5);	// 140A74640
	}

	int iMoney = (int)lc5;

	if ( iMoney >= 1000 )
	{
		iMoney = iMoney / 100 * 100;
	}
	else if ( iMoney > 100 )
	{
		iMoney = iMoney / 10 * 10;
	}

	return iMoney;
}



struct PMSG_ITEMDURREPAIR_RESULT
{
	PBMSG_HEAD h;	// C1:34
	int Money;	// 4
};



// dump 1405E1D20: the S22 checks are the period flag and the ItemList repair flag (the 9.5 lists of item types are gone); the Muun
// option 15 lowers the price; the item keeps its socket / bonus / period bytes in the conversion; the pets of kind 0 of 1406BE960
// send the new durability with the flag 0x7F
void GameProtocol::ItemDurRepaire(LPOBJ lpObj, /*int aIndex, */CItem * DurItem, int pos, int RequestPos)
{
	PMSG_ITEMDURREPAIR_RESULT pResult;

	PHeadSetB((LPBYTE)&pResult, 0x4B, sizeof(pResult));	// S22 - dump 1405E1D50: C1 4B (was the 9.5 head 0x34)
	int itemtype = DurItem->m_Type;

	if ( DurItem->IsPeriodItem() == TRUE || IsRepairItem(itemtype) == FALSE )	// dump 1405E1D6D / 1405E1DB3
	{
		pResult.Money = 0;
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pResult, pResult.h.size);

		return;
	}

	pResult.Money = GetNeedMoneyItemDurRepaire(/*aIndex, */DurItem, RequestPos);

	if ( pResult.Money <= 0 )
	{
		pResult.Money = 0;
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pResult, pResult.h.size);

		return;
	}

	int iMuunDiscount = 0;

	if ( g_CMuunSystem.GetMuunItemValueOfOptType(lpObj, MUUN_DEC_ITEM_REPAIR_FEE, &iMuunDiscount, NULL) == true )	// dump 1405E1E63
	{
		pResult.Money -= iMuunDiscount * pResult.Money / 100;
	}

	if ( (lpObj->m_PlayerData->Money - pResult.Money) < 1 )
		pResult.Money = 0;
	else
	{
		BYTE btFlag = ( ChaosMixGetPetItemType(itemtype) == 0 ) ? 0x7F : 0;	// dump 1405E1ECA

		lpObj->m_PlayerData->Money -= pResult.Money;
		pResult.Money = lpObj->m_PlayerData->Money;
		DurItem->m_Durability = (float)((int)DurItem->m_BaseDurability);
		DurItem->Convert(DurItem->m_Type, DurItem->m_Option1, DurItem->m_Option2, DurItem->m_Option3,
			DurItem->m_NewOption, DurItem->m_SetOption, DurItem->m_ItemOptionEx, DurItem->m_SocketOption, DurItem->m_BonusSocketOption,
			DurItem->m_PeriodItemOption, CURRENT_DB_VERSION);	// dump 1405E2008
		GCItemDurSend(lpObj->m_Index, pos, DurItem->m_Durability, btFlag);	// dump 1405E2049
		g_SeasonPassMng.MissionProgress(lpObj->m_Index, SEASONPASS_MISSION_REPAIR_ITEM, 1);	// dump 1405E2068
	}

	IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pResult, pResult.h.size);
}




void GameProtocol::CGModifyRequestItem(PMSG_ITEMDURREPAIR * lpMsg, int aIndex)
{
	if(!ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_ITEMDURREPAIR_RESULT pResult;

	PHeadSetB((LPBYTE)&pResult, 0x4B, sizeof(pResult));	// S22 - dump 1405E20FC: C1 4B (was the 9.5 head 0x34)
	pResult.Money = 0;

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !PacketCheckTime(aIndex))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump CGModifyRequestItem 1405E21D7: Common.ini SelfItemRepairMinLevel for the repair from the inventory (lang 787)
	if (lpMsg->Requestpos == 1 && gObj[aIndex].Level < g_ConfigRead.data.common.SelfItemRepairMinLevel )
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, 787), g_ConfigRead.data.common.SelfItemRepairMinLevel);
		pResult.Money = 0;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpMsg->Position == 0xFF )
	{
		// dump 1405E2266 / 1405E2285: the inventory slots 0..203; Lua onItemRepair after each item sent to ItemDurRepaire (1405E2909)
		for ( int n=0;n<MAIN_INVENTORY_SIZE;n++)
		{
			if ( lpObj->pInventory[n].IsItem())
			{
				if ( IsCashItem(lpObj->pInventory[n].m_Type) == TRUE )
					continue;

				if (IsPremiumItem(lpObj->pInventory[n].m_Type) == TRUE)
					continue;

				if ( lpObj->pInventory[n].IsPeriodItem() == TRUE )
					continue;

				if ( lpObj->pInventory[n].IsPeriodItemExpire() == TRUE )
					continue;

				if (g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[n].m_Type))	//season 6.1 add-on
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,20) && (lpObj->pInventory[n].m_Level == 0 ||lpObj->pInventory[n].m_Level == 1 ))
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,20) && lpObj->pInventory[n].m_Level == 2 )
					continue;

				if ( ChaosMixGetPetItemType(lpObj->pInventory[n].m_Type) != -1 )	// dump 1406BE960: every pet kind (1405E2479)
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,37) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,38) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,40) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,41) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,42) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,51) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,64) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,65) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,67) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,70) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,76) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,77) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,166) )	// dump 6822
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,78) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,80) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,106) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,123) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(13,39) )
					continue;

				if ( lpObj->pInventory[n].m_Type == ITEMGET(12,26) &&
					(lpObj->pInventory[n].m_Level == 1 ||
					 lpObj->pInventory[n].m_Level == 2 || 
					 lpObj->pInventory[n].m_Level == 3 || 
					 lpObj->pInventory[n].m_Level == 4 || 
					 lpObj->pInventory[n].m_Level == 5 ))
					 continue;

				if (!IsRepairItem(lpObj->pInventory[n].m_Type))
					continue;

				ItemDurRepaire(lpObj,/*aIndex,*/ &lpObj->pInventory[n], n, lpMsg->Requestpos);
				LuaPlugin_OnItemRepair(aIndex, &lpObj->pInventory[n]);
			}
		}

		gObjCalCharacter.CalcCharacter(lpObj->m_Index);
		return;
	}

	// dump 1405E296F / 1405E2979 / 1405E2983: the inventory slots 0..203 and the earrings 237 / 238
	if ( lpMsg->Position > MAIN_INVENTORY_SIZE-1 && lpMsg->Position != INVENTORY_EARRING_L && lpMsg->Position != INVENTORY_EARRING_R )
	{
		pResult.Money = 0;
		return;
	}

	if ( lpObj->pInventory[lpMsg->Position].IsPeriodItem() == TRUE )
		return;

	if ( IsCashItem(lpObj->pInventory[lpMsg->Position].m_Type) == TRUE )
		return;

	if (IsPremiumItem(lpObj->pInventory[lpMsg->Position].m_Type) == TRUE)
		return;

	if ( lpObj->pInventory[lpMsg->Position].IsPeriodItemExpire() == TRUE )
		return;

	if (g_LuckyItemManager.IsLuckyItemEquipment(lpObj->pInventory[lpMsg->Position].m_Type))	//season 6.1 add-on
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,20) && (lpObj->pInventory[lpMsg->Position].m_Level == 0 ||lpObj->pInventory[lpMsg->Position].m_Level == 1 ))
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,20) && lpObj->pInventory[lpMsg->Position].m_Level == 2 )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,37) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,38) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,40) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,41) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,42) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,51) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,70) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,66) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,76) )
		return;
	
	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,77) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,166) )	// dump 6822
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,78) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,80) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,106) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,123) )
		return;

	if ( lpObj->pInventory[lpMsg->Position].m_Type == ITEMGET(13,39) )
		return;

	if (!IsRepairItem(lpObj->pInventory[lpMsg->Position].m_Type))
		return;

	ItemDurRepaire(lpObj,/*aIndex,*/ &lpObj->pInventory[lpMsg->Position], lpMsg->Position, lpMsg->Requestpos);
	gObjCalCharacter.CalcCharacter(lpObj->m_Index);
	LuaPlugin_OnItemRepair(aIndex, &lpObj->pInventory[lpMsg->Position]);	// Plugins\LuaAPI (dump 1405E20A0 -> 140628290)
}



struct PMSG_TRADE_REQUESTSEND
{
	PBMSG_HEAD h;	// C3:36
	char szId[10];	// 3
};


void GameProtocol::CGTradeRequestSend(PMSG_TRADE_REQUEST * lpMsg, int aIndex)
{
	if(!ObjectMaxRange(aIndex))
		return;

	int number;

	if (bCanTrade == FALSE )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,57), aIndex, 1);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,58), aIndex, 1);
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if ( !PacketCheckTime(aIndex))
		return;

	number = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( ObjectMaxRange(number) == FALSE )
	{
		g_Log.Add("error : %s %d (%d)", __FILE__, __LINE__, number);
		return;
	}

	if ( number == aIndex )
		return;

	if ( !gObjIsConnected(number))
		return;

	if ( gObj[number].Type != OBJ_USER || gObj[aIndex].Type != OBJ_USER ) // ANTI_CRASH
	{
		g_Log.Add("[ANTI-HACK][Trade] (%s)(%s): Attempting to trade with NON Player object: (%d)", gObj[aIndex].AccountID, gObj[aIndex].Name, number);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bSecurityCheck == false )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,521), aIndex, 1);
		return;
	}

	if ( gObj[number].m_PlayerData->m_bSecurityCheck == false )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,606), aIndex, 1);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bItemLockCheck == false )	// item lock, PD+256
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,521), aIndex, 1);
		return;
	}

	if ( gObj[number].m_PlayerData->m_bItemLockCheck == false )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,606), aIndex, 1);
		return;
	}

	if ( gObj[number].m_bMapSvrMoveReq == true || gObj[aIndex].m_bMapSvrMoveReq == true )
	{
		g_Log.Add("[CGTradeRequestSend] MapServerMove User. Can't Trade. return!! [%s], IP [%s] -> [%s], IP [%s]",
			gObj[number].AccountID, gObj[number].m_PlayerData->Ip_addr, gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr);

		return;
	}

	if ( gObj[number].m_bMapSvrMoveQuit == true || gObj[aIndex].m_bMapSvrMoveQuit == true )
	{
		g_Log.Add("[CGTradeRequestSend] m_bMapSvrMoveQuit is true . Can't Trade. return!! [%s], IP [%s] -> [%s], IP [%s]",
			gObj[number].AccountID, gObj[number].m_PlayerData->Ip_addr, gObj[aIndex].AccountID, gObj[aIndex].m_PlayerData->Ip_addr);

		return;
	}

	if ( gObj[number].CloseCount >= 0 )
		return;

	if ( DS_MAP_RANGE(gObj[number].MapNumber) != FALSE )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,12), aIndex, 1);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bPStoreOpen == true )
		return;

	if ( gObj[number].m_PlayerData->m_bPStoreOpen == true )
		return;

	// dump 1405E38BD..1405E3C59: the Gremory Case item or a store transaction of either side refuses the trade
	if (g_GremoryCase.IsWaitingItemReward(&gObj[aIndex]) == true)
	{
		this->GCTradeResponseSend(2, aIndex, gObj[number].Name, 0, 0);
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGTradeRequestSend)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(&gObj[number]) == true)
	{
		this->GCTradeResponseSend(2, aIndex, gObj[number].Name, 0, 0);
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGTradeRequestSend)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(&gObj[aIndex]) == true)
	{
		this->GCTradeResponseSend(2, aIndex, gObj[number].Name, 0, 0);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGTradeRequestSend)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,864), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(&gObj[number]) == true)
	{
		this->GCTradeResponseSend(2, aIndex, gObj[number].Name, 0, 0);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGTradeRequestSend)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,864), aIndex, 1);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bClientPause == true || gObj[number].m_PlayerData->m_bClientPause == true )	// dump 1405E3010
		return;

	if ( CC_MAP_RANGE(gObj[number].MapNumber) != FALSE )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,114), aIndex, 1);
		return;
	}

	if (gObj[number].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,572), aIndex, 1);
		return;
	}

	if (gObj[aIndex].m_PlayerData->m_JoinUnityBattle == true ||
		gObj[number].m_PlayerData->m_JoinUnityBattle == true ||
		g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,618), aIndex, 1);
		return;
	}

	if ( (IT_MAP_RANGE(gObj[number].MapNumber) || ITL_MAP_RANGE(gObj[number].MapNumber)) != FALSE )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,290), aIndex, 1);
		return;
	}

	if ( DG_MAP_RANGE(gObj[number].MapNumber) != FALSE )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,303), aIndex, 1);
		return;
	}

	if ( IMPERIAL_MAP_RANGE(gObj[number].MapNumber) != FALSE )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,304), aIndex, 1);
		return;
	}

	if ( BC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE )
	{
		int iBridgeIndex = g_BloodCastle.GetBridgeIndex(gObj[aIndex].MapNumber);

		if ( g_BloodCastle.GetCurrentState(iBridgeIndex) != 1 || g_BloodCastle.CheckCanEnter(iBridgeIndex) == false )
		{
			this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,107), aIndex, 1);
			return;
		}	
	}
	if (gObj[number].m_PlayerData->ISBOT == true && g_BotSystem.GetBotType(number) == BOT_TRADE)
	{
		g_BotSystem.AlchemistTradeOpen(aIndex,number);
		return;
	}
	if (gObj[number].m_PlayerData->ISBOT == true && g_BotSystem.GetBotType(number) == BOT_BUFFER)
	{
		gObj[number].BuffPlayerIndex = aIndex;
		g_BotSystem.BuffPlayer(gObj[number].BufferIndex,aIndex);
		g_Log.Add("[%s][%s] Use buff bot",gObj[aIndex].AccountID,gObj[aIndex].Name);
		return;
	}

	if ( (gObj[number].m_Option &1) != 1 )
	{
		this->GCTradeResponseSend(0, aIndex, gObj[number].Name, 0, 0);
		return;
	}

	if ( lpObj->m_IfState.use > 0 )
	{
		this->GCTradeResponseSend(3, aIndex, gObj[number].Name, 0, 0);
		return;
	}

	if (gObj[number].m_IfState.use > 0 )
	{
		this->GCTradeResponseSend(2, aIndex, gObj[number].Name, 0, 0);
		return;
	}

	if (gObj[aIndex].m_PlayerData->m_bIsMining == true || gObj[number].m_PlayerData->m_bIsMining == true)	// dump 1405E3010: result 4
	{
		this->GCTradeResponseSend(4, aIndex, gObj[number].Name, 0, 0);
		return;
	}

	// dump CGTradeRequestSend -> 14009FC80 / 14009FC60: also a reserved or requested duel of either player (text 311)
	if (g_NewPVP.IsDuel(gObj[aIndex]) || g_NewPVP.IsDuel(gObj[number]) ||
		g_NewPVP.IsDuelReserved(gObj[aIndex]) || g_NewPVP.IsDuelReserved(gObj[number]) ||
		g_NewPVP.IsDuelRequested(gObj[aIndex]) || g_NewPVP.IsDuelRequested(gObj[number]))
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,311), aIndex, 1);
		return;
	}

	if (g_NewPVP.IsObserver(gObj[aIndex]) || g_NewPVP.IsObserver(gObj[number]))
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,312), aIndex, 1);
		return;
	}

	if ( ::gObjFixInventoryPointer(aIndex) == false )
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( gObj[aIndex].pTransaction == 1 )
	{
		g_Log.Add("[%s][%s] CGTradeRequestSend() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);

		return;
	}

	if ( LuaPlugin_OnTradeRequestSend(aIndex, number) != 0 )	// dump 1405E5060: non-zero blocks the request
	{
		return;
	}

	lpObj->m_IfState.use = 1;
	lpObj->m_IfState.state = 0;
	lpObj->m_IfState.type = 1;
	lpObj->TargetNumber = number;
	gObj[number].m_IfState.use = 1;
	gObj[number].m_IfState.state = 0;
	gObj[number].m_IfState.type = 1;
	gObj[number].TargetNumber = aIndex;
	lpObj->m_InterfaceTime = GetTickCount();
	gObj[number].m_InterfaceTime = GetTickCount();
/*	if (gObj[number].m_PlayerData->ISBOT == true && g_BotSystem.GetBotType(number) == BOT_TRADE)
	{
		
		g_Log.Add("[%s][%s] Use Trade bot",gObj[aIndex].AccountID,gObj[aIndex].Name);
		PMSG_TRADE_RESPONSE tr;
		tr.Response = true;
		CGTradeResponseRecv(&tr,number);
	//	gObj[
		for(int i=11;i<INVENTORY_SIZE;i++)
		{
			if(gObj[number].pInventory[i].IsItem())
			{

				PMSG_INVENTORYITEMMOVE trM;
				trM.sItemInfo[I_TYPE] = gObj[number].pInventory[i].m_Type;
				trM.sItemInfo[I_OPTION] = gObj[number].pInventory[i].m_Option1;
				trM.sItemInfo[I_DUR] = gObj[number].pInventory[i].m_Durability;
				trM.sItemInfo[I_NOPTION] = gObj[number].pInventory[i].m_NewOption;
				trM.sItemInfo[I_SOPTION] = gObj[number].pInventory[i].m_SetOption;
				trM.sItemInfo[I_380OPTION] = gObj[number].pInventory[i].m_ItemOptionEx;
				trM.sItemInfo[I_JOHOPTION] = gObj[number].pInventory[i].m_JewelOfHarmonyOption;
				trM.sItemInfo[I_SOCKET1] = gObj[number].pInventory[i].m_SocketOption[0];
				trM.sItemInfo[I_SOCKET2] = gObj[number].pInventory[i].m_SocketOption[1];
				trM.sItemInfo[I_SOCKET3] = gObj[number].pInventory[i].m_SocketOption[2];
				trM.sItemInfo[I_SOCKET4] = gObj[number].pInventory[i].m_SocketOption[3];
				trM.sItemInfo[I_SOCKET5] = gObj[number].pInventory[i].m_SocketOption[4];
				trM.sFlag = 0;
				trM.tFlag = 1;
				trM.source_item_num =i;
				trM.target_item_num =1;
				CGInventoryItemMove(&trM,number);
				GCTradeOkButtonSend(aIndex, 1);
			}
		}
	}*/

	PMSG_TRADE_REQUESTSEND pMsg;

	pMsg.h.c = 0xC3;
	pMsg.h.headcode = S2C_TRADE_REQUEST;
	pMsg.h.size = sizeof(pMsg);
	memcpy(pMsg.szId, gObj[aIndex].Name, sizeof(pMsg.szId));

	IOCP.DataSend(number, (LPBYTE)&pMsg, pMsg.h.size);

	g_Log.Add("Request to trade [%s][%s][%s] to [%s][%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_PlayerData->Ip_addr,
		gObj[number].AccountID, gObj[number].Name, gObj[number].m_PlayerData->Ip_addr);

	TradeLog->Output("Request to trade [%s][%s][%s] to [%s][%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_PlayerData->Ip_addr,
		gObj[number].AccountID, gObj[number].Name, gObj[number].m_PlayerData->Ip_addr);
}



void GameProtocol::CGTradeResponseRecv(PMSG_TRADE_RESPONSE * lpMsg, int aIndex)
{	
	if ( ObjectMaxRange(aIndex) == FALSE )
	{
		g_Log.Add("error-L1 : %d %s %d", aIndex, __FILE__, __LINE__);
		return;
	}

	BOOL Result = TRUE;
	int number = gObj[aIndex].TargetNumber;

	if ( ObjectMaxRange(number) == FALSE )
	{
		if ( gObj[aIndex].m_IfState.use != FALSE )
		{
			if ( gObj[aIndex].m_IfState.type == 1 )
			{
				gObj[aIndex].m_IfState.use = FALSE;
				gObj[aIndex].TargetNumber = -1;
			}
		}

		g_Log.Add("error-L1 : target:%d (A_ID:%s) %s %d", number, gObj[aIndex].AccountID, __FILE__, __LINE__);
		lpMsg->Response = false;
		GCTradeResponseSend(lpMsg->Response, aIndex, gObj[aIndex].Name, 0, 0);
		return;
	}

	if ( gObjIsConnectedGP(aIndex) == FALSE )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}

	if ( gObjIsConnectedGP(number) == FALSE )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}
	
	if ( gObj[aIndex].CloseType != -1 )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}

	if ( gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_PlayerData->m_bPStoreOpen == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}

	if ( gObj[number].Type == OBJ_USER && gObj[number].m_PlayerData->m_bPStoreOpen == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}

	// dump 1405E5517..1405E56BF
	if ( g_GremoryCase.IsWaitingItemReward(&gObj[aIndex]) == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGTradeResponseRecv)", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	if ( g_GremoryCase.IsWaitingItemReward(&gObj[number]) == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGTradeResponseRecv)", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	if ( g_PersonalStore.IsTransaction(&gObj[aIndex]) == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGTradeResponseRecv)", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	if ( g_PersonalStore.IsTransaction(&gObj[number]) == true )
	{
		Result = FALSE;
		lpMsg->Response = false;
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGTradeResponseRecv)", gObj[aIndex].AccountID, gObj[aIndex].Name);
	}

	if ( gObj[aIndex].X < (gObj[number].X -2 ) || gObj[aIndex].X > (gObj[number].X +2 ) || gObj[aIndex].Y < (gObj[number].Y -2 ) || gObj[aIndex].Y > (gObj[number].Y +2 ) )
	{
		Result = FALSE;
		lpMsg->Response = false;
	}

	// dump CGTradeResponseRecv: no trade while either player mines or has a duel running, reserved or requested
	for ( int n = 0; n < 2; n++ )
	{
		OBJECTSTRUCT & Obj = gObj[(n == 0) ? aIndex : number];

		if ( Obj.m_PlayerData->m_bIsMining == true || g_NewPVP.IsDuel(Obj) || g_NewPVP.IsDuelReserved(Obj) || g_NewPVP.IsDuelRequested(Obj) )
		{
			Result = FALSE;
			lpMsg->Response = false;
		}
	}

	if ( gObj[aIndex].m_PlayerData->ISBOT == FALSE)
	{
		if(gObj[aIndex].m_IfState.use == FALSE || gObj[aIndex].m_IfState.type != 1 || gObj[aIndex].m_IfState.state != 0  )
		{
			g_Log.Add("(%s)(%s) Trade Interface State Error : use:%d type:%d", gObj[aIndex].AccountID, gObj[aIndex].Name, 
				gObj[aIndex].m_IfState.use, gObj[aIndex].m_IfState.type);

			return;
		}
	}

	if ( gObj[number].m_IfState.use == FALSE || gObj[number].m_IfState.type != 1 || gObj[number].m_IfState.state != 0 )
	{
		g_Log.Add("(%s)(%s) Trade Interface State Error : use:%d type:%d", gObj[number].AccountID, gObj[number].Name, 
			gObj[number].m_IfState.use, gObj[number].m_IfState.type);

		return;
	}

	if ( gObjFixInventoryPointer(aIndex) == false )
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( gObj[aIndex].pTransaction == 1 && gObj[aIndex].m_PlayerData->ISBOT == FALSE )
	{
		g_Log.Add("[%s][%s] CGTradeResponseRecv() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);

		return;
	}

	if ( LuaPlugin_OnTradeResponseReceive(aIndex, number, lpMsg->Response != false) != 0 )	// dump 1405E67E0: non-zero skips the answer
	{
		return;
	}

	if ( lpMsg->Response == false )
	{
		GCTradeResponseSend(lpMsg->Response, number, gObj[aIndex].Name, 0, 0);
		Result = FALSE;
	}
	else
	{
		Result = TRUE;

		for ( int i=0;i<TRADE_BOX_SIZE;i++)
		{
			gObj[aIndex].Trade[i].Clear();
			gObj[number].Trade[i].Clear();
		}

		memset(gObj[aIndex].TradeMap, (BYTE)-1, TRADE_BOX_MAP_SIZE );
		memset(gObj[number].TradeMap, (BYTE)-1, TRADE_BOX_MAP_SIZE );
		gObj[aIndex].m_IfState.state = 1;
		gObj[number].m_IfState.state = 1;
		gObj[aIndex].TradeMoney = 0;
		gObj[number].TradeMoney = 0;

		if (::gObjInventoryTrans(aIndex) == FALSE )
			Result = 2;

		if (::gObjInventoryTrans(number) == FALSE )
			Result = 3;

		if ( Result != TRUE )
		{
			lpMsg->Response = false;
			GCTradeResponseSend(lpMsg->Response, number, gObj[aIndex].Name, 0, 0);
			GCTradeResponseSend(lpMsg->Response, aIndex, gObj[number].Name, 0, 0);

			if ( Result == 2 )
			{
				g_Log.Add("[%s][%s] Made Trade Error (in Transaction) [%s][%s]",
					gObj[aIndex].AccountID, gObj[aIndex].Name,
					gObj[number].AccountID, gObj[number].Name);
			}
			else if ( Result == 3 )
			{
				g_Log.Add("[%s][%s] Made Trade Error (in Transaction) [%s][%s]",
					gObj[number].AccountID, gObj[number].Name,
					gObj[aIndex].AccountID, gObj[aIndex].Name);
			}

			Result = FALSE;
		}
		else
		{
			lpMsg->Response = true;
			GCTradeResponseSend(lpMsg->Response, number, gObj[aIndex].Name, gObj[aIndex].Level, gObj[aIndex].m_PlayerData->GuildNumber);
			GCTradeResponseSend(lpMsg->Response, aIndex, gObj[number].Name, gObj[number].Level, gObj[number].m_PlayerData->GuildNumber);

			g_Log.Add("[%s][%s] Trade Ready [%s][%s]", 
				gObj[number].AccountID, gObj[number].Name,
				gObj[aIndex].AccountID, gObj[aIndex].Name);
		}
	}

	if ( Result == FALSE )
	{
		if ( gObj[aIndex].m_IfState.use != FALSE && gObj[aIndex].m_IfState.type == 1 )
		{
			gObj[aIndex].m_IfState.use = FALSE;
			gObj[aIndex].TargetNumber = -1;
			g_Log.Add("Interface State : %d", gObj[aIndex].m_IfState.use);
		}

		if ( gObj[number].TargetNumber == aIndex )
		{
			if ( gObj[number].m_IfState.use != FALSE && gObj[number].m_IfState.type == 1 )
			{
				gObj[number].m_IfState.use = FALSE;
				gObj[number].TargetNumber = -1;
				g_Log.Add("Interface State : %d", gObj[number].m_IfState.use);
			}
		}
	}
}




bool GameProtocol::GCTradeResponseSend(BYTE response, int aIndex, LPSTR id, WORD level, int GuildNumber)
{
	PMSG_TRADE_RESPONSE pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_TRADE_RESPONSE, sizeof(pMsg));
	pMsg.Response = response;
	pMsg.Level = level;
	pMsg.GuildNumber = GuildNumber;
	memcpy(pMsg.Id, id, sizeof(pMsg.Id));

	return IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

struct PMSG_TRADE_OTHER_DEL
{
	PBMSG_HEAD h;	// C1:38
	BYTE TradeItemIndex;	// 3
};

int GameProtocol::GCTradeOtherDel(int aIndex, BYTE tradeindex)
{
	PMSG_TRADE_OTHER_DEL pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x38, sizeof(pMsg ));
	pMsg.TradeItemIndex = tradeindex;

	return IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

struct PMSG_TRADE_OTHER_MOVE
{
	PBMSG_HEAD h;	// C1:39
	BYTE TradeItemIndex;	// 3
	BYTE ItemInfo[MAX_ITEM_INFO];	// 4
};


int GameProtocol::GCTradeOtherAdd(int aIndex, BYTE tradeindex, LPBYTE iteminfo)
{
	PMSG_TRADE_OTHER_MOVE pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x39, sizeof(pMsg));
	pMsg.TradeItemIndex = tradeindex;
	pMsg.ItemInfo[I_TYPE] = iteminfo[I_TYPE];
	pMsg.ItemInfo[I_OPTION] = iteminfo[I_OPTION];
	pMsg.ItemInfo[I_DUR] = iteminfo[I_DUR];
	pMsg.ItemInfo[I_NOPTION] = iteminfo[I_NOPTION];
	pMsg.ItemInfo[I_SOPTION] = iteminfo[I_SOPTION];
	pMsg.ItemInfo[5] = iteminfo[5];
	pMsg.ItemInfo[6] = iteminfo[6];
	pMsg.ItemInfo[7] = iteminfo[7];
	pMsg.ItemInfo[8] = iteminfo[8];
	pMsg.ItemInfo[9] = iteminfo[9];
	pMsg.ItemInfo[10] = iteminfo[10];
	pMsg.ItemInfo[11] = iteminfo[11];
	

	return IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::CGTradeMoneyRecv(PMSG_TRADE_GOLD * lpMsg, int aIndex)
{
	PMSG_DEFRESULT pMsg;
	int money = 0;
	int number;

	if ( !PacketCheckTime(aIndex) )
		return;

	if ( !ObjectMaxRange(aIndex) )
	{
		g_Log.Add("error: %s %d (%d)", __FILE__, __LINE__, aIndex);
		return;
	}

	if ( gObj[aIndex].CloseType != -1 )
	{
		g_Log.Add("error: [%s][%s] Trade broken by disconect", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	number = gObj[aIndex].TargetNumber;

	if ( !ObjectMaxRange(number) )
	{
		g_Log.Add("error: Trade failed because the opposite does not exist [%s][%s][%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, number);
		return;
	}

	if ( gObj[number].CloseType != -1 )
	{
		g_Log.Add("error: Trade failed because the opposite is disconnecting [%s][%s][%s][%s]", gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[number].AccountID, gObj[number].Name);
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[number].Type != OBJ_USER )
	{
		return;
	}

	if ( gObjIsConnectedGP(number) == FALSE )
	{
		return;
	}

	if ( gObj[aIndex].m_IfState.use == FALSE && gObj[aIndex].m_IfState.type != 1 )
		return;

	if ( gObjCanItemTouch(&gObj[aIndex], 1) == FALSE )
		return;

	if ( lpMsg->Money > 1000000000 )
		return;

	money = lpMsg->Money;

	if ( (gObj[aIndex].m_PlayerData->Money - money) < 0 )
		return;

	GCMoneySend(aIndex, gObj[aIndex].m_PlayerData->Money - money);

	PHeadSetB((LPBYTE)&pMsg, S2C_TRADE_MONEY, sizeof(pMsg));
	pMsg.result = 1;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

	if ( number >= 0)
	{
		gObj[aIndex].TradeMoney = money;
		gObj[aIndex].TradeOk  = false;
		gObj[number].TradeOk  = false;

		GCTradeOkButtonSend(number, 2);
		GCTradeOkButtonSend(aIndex, 0);
		GCTradeMoneyOther(number, gObj[aIndex].TradeMoney);
	}

	g_Log.Add("[%s][%s][%s] -> [%s][%s][%s]: Trade Money %d",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,money);
	TradeLog->Output("[%s][%s][%s] -> [%s][%s][%s]: Trade Money %d",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr,money);
}

struct PMSG_TRADE_OTHER_GOLD
{
	PBMSG_HEAD h;	// C1:3B
	DWORD Money;	// 4
};


bool GameProtocol::GCTradeMoneyOther(int aIndex, DWORD money)
{
	PMSG_TRADE_OTHER_GOLD pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x3B, sizeof(pMsg));
	pMsg.Money = money;

	return IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);	
}



bool GameProtocol::GCTradeOkButtonSend(int aIndex, BYTE flag)
{
	PMSG_TRADE_OKBUTTON pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_TRADE_OK_BUTTON, sizeof(pMsg));
	pMsg.Flag = flag;
	/*if(gObj[gObj[aIndex].TargetNumber].m_PlayerData->ISBOT == TRUE && g_BotSystem.GetBotType(gObj[aIndex].TargetNumber) == BOT_TRADE)
	{
		g_BotSystem.AlchemistTradeOk(aIndex,gObj[aIndex].TargetNumber);
		return true;
	}*/
	return IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}


void GameProtocol::CGTradeOkButtonRecv(PMSG_TRADE_OKBUTTON * lpMsg, int aIndex)
{
	int number = gObj[aIndex].TargetNumber;

	if ( number < 0 || number > g_ConfigRead.server.GetObjectMax()-1 )
		return;

	if(gObj[number].Type == OBJ_USER && gObj[number].m_PlayerData->ISBOT == 1)
	{
		if(lpMsg->Flag == 1)
		{
			g_BotSystem.AlchemistTradeOk(aIndex,number);
			return;
		}
	}

	if ( !gObjIsConnected(&gObj[number]))
		return;

	if ( gObj[aIndex].Type != OBJ_USER )
		return;

	if ( gObj[number].Type != OBJ_USER )
		return;

	if ( gObj[aIndex].m_IfState.use < 1 || gObj[aIndex].m_IfState.state != 1 )
		return;

	if(!gObj[number].m_PlayerData->ISBOT)
	{
		if ( gObj[number].m_IfState.use < 1 || gObj[number].m_IfState.state != 1 )
			return;
	}
	if ( gObj[aIndex].CloseType != -1 )
		return;

	if ( gObj[number].CloseType != -1 )
		return;
	
	if ( lpMsg->Flag == 1 )
	{
		if ( gObj[aIndex].TradeOk == false )
		{
			gObj[aIndex].TradeOk = true;
			g_Log.Add("[%s][%s] Trade Accept", gObj[aIndex].AccountID, gObj[aIndex].Name);
			GCTradeOkButtonSend(number, 1);
		}
	}
	else if ( lpMsg->Flag == 0 )
	{
		if ( gObj[aIndex].TradeOk  == true )
		{
			GCTradeOkButtonSend(number, 0);
			gObj[aIndex].TradeOk = false;
		}
	}

	if ( LuaPlugin_OnTradeAccept(aIndex, number) != 0 )	// dump 1405E7A10: non-zero stops the trade completion
	{
		return;
	}

	gObjTradeOkButton(aIndex);
	g_Log.Add("[%s][%s][%s] -> [%s][%s][%s]: Trade Accept!",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr);
	TradeLog->Output("[%s][%s][%s] -> [%s][%s][%s]: Trade Accept!",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr,gObj[number].AccountID,gObj[number].Name,gObj[number].m_PlayerData->Ip_addr);
}


void GameProtocol::CGTradeCancelButtonRecv(int aIndex)
{
	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	int number = gObj[aIndex].TargetNumber;

	if ( LuaPlugin_OnTradeCancel(aIndex, number) != 0 )	// dump 1405E7D30: non-zero keeps the trade open
	{
		return;
	}

	gObjTradeCancel(aIndex);
	CGTradeResult(aIndex, 0);

	if ( number >= 0 )
	{
		gObjTradeCancel(number);
		CGTradeResult(number, 0);
	}

	g_Log.Add("[%s][%s][%s]: Trade Cancel Button Press",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr);
	TradeLog->Output("[%s][%s][%s]: Trade Cancel Button Press",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_PlayerData->Ip_addr);
}


struct PMSG_TRADE_RESULT
{
	PBMSG_HEAD h;	// C1:3D
	BYTE Result;	// 3
};


void GameProtocol::CGTradeResult(int aIndex , BYTE result )
{
	PMSG_TRADE_RESULT pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_TRADE_RESULT, sizeof(pMsg));
	pMsg.Result = result;

	IOCP.DataSend(aIndex, (unsigned char*)&pMsg, pMsg.h.size);
}

struct PMSG_PARTYREQUESTSEND
{
	PBMSG_HEAD h;	// C1:40
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
};

// S22 IGC.GameServer_R_dump.exe sub_1405E7F20: C1:40 party request. Refusals in the dump order: target offline 3, closing or
// paused 0, BlockPartySameIP (red notice), party matching target without party 9, full party of the requester 2, NPC target
// (hack log), duel / observer, the requester itself 0, Chaos Castle / Survival / Illusion Temple maps, interface 0, party
// option off 1, not the leader 0, pending request, target in a party 4, target with a pending request 0, opposite gens 6,
// gens battle zone 7, Arca Battle guild, Last Man Standing; then both get the party interface and the target gets C1:40
void GameProtocol::CGPartyRequestRecv(PMSG_PARTYREQUEST * lpMsg, int aIndex)
{
	int number =  MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);
	PMSG_PARTYREQUESTSEND pMsg;

	if ( number < 0 || number > g_ConfigRead.server.GetObjectMax()-1)
	{
		return;
	}

	if (!PacketCheckTime(aIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTarget = &gObj[number];

	if ( !gObjIsConnected(lpTarget))
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x03);
		return;
	}

	if ( lpObj->CloseCount >= 0 || lpTarget->CloseCount >= 0 )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	if ( gObjIsClientPaused(aIndex) == true || gObjIsClientPaused(number) == true )	// dump 1405E806B
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	// dump 1405E80FC: Common.ini [General] BlockPartySameIP, red colour notice of a space and text 827 (14040A010)
	if (g_ConfigRead.data.common.BlockPartySameIP == true && strcmp(lpTarget->m_PlayerData->Ip_addr, lpObj->m_PlayerData->Ip_addr) == 0)
	{
		char szMsg[100] = { 0 };
		BYTE btRGB[3] = { 0xFF, 0x00, 0x00 };

		szMsg[0] = ' ';
		strncpy(&szMsg[1], Lang.GetText(lpObj->m_iLangID,827), sizeof(szMsg) - 2);
		g_NoticeSystem.SendColorNotice(aIndex, szMsg, btRGB);
		return;
	}

	// dump 1405E8200: a party matching target is refused only while it has no party
	if (lpTarget->m_PlayerData->m_bUsePartyMatching && lpTarget->PartyNumber < 0)
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x09);
		return;
	}

	// dump 1405E8263: the party of the requester is full (members or waiting places of the party matching)
	if (lpObj->PartyNumber >= 0 && gParty.IsParty(lpObj->PartyNumber) == TRUE &&
		(gParty.GetCount(lpObj->PartyNumber) >= MAX_USER_IN_PARTY || gParty.m_PartyS[lpObj->PartyNumber].nWaitCount >= MAX_USER_IN_PARTY))
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x02);
		return;
	}

	if ( lpTarget->Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red, "[HACKTOOL] : NPC-PartyRequest npc:%d ip:%s account:%s name:%s State:%d",
			lpTarget->Class, lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name, lpObj->Connected);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if ( g_NewPVP.IsDuel(*lpObj) || g_NewPVP.IsDuel(*lpTarget) )
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,315), aIndex, 1);
		return;
	}

	if ( g_NewPVP.IsObserver(*lpObj) )
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,316), aIndex, 1);
		return;
	}

	if ( number == aIndex )	// dump 1405E854C
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	if (CC_MAP_RANGE(lpObj->MapNumber))
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,116), aIndex, 1);
		return;
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,573), aIndex, 1);
		return;
	}

	if ( (IT_MAP_RANGE(lpObj->MapNumber) || ITL_MAP_RANGE(lpObj->MapNumber)) )
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,291), aIndex, 1);
		return;
	}

	g_Log.Add("Party result : %d %d %d %d", lpObj->CloseCount, lpTarget->CloseCount, lpObj->Connected, lpTarget->Connected);
	g_Log.Add("%s %s", lpObj->Name, lpTarget->Name);

	if ( lpObj->m_IfState.use > 0 )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	if ( lpTarget->m_IfState.use > 0 )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	if ( (lpTarget->m_Option &1) != TRUE )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x01);
		return;
	}

	if ( lpObj->PartyNumber >= 0 )
	{
		int iUserIndex;
		int iDbNumber;
		gParty.GetIndexUser(lpObj->PartyNumber, 0, iUserIndex, iDbNumber);

		if ( iUserIndex < 0 || ( iUserIndex != aIndex && lpObj->DBNumber != iDbNumber )  )
		{
			this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
			return;
		}
	}

	if ( lpObj->PartyTargetUser >= 0 )
	{
		return;
	}

	if ( lpTarget->PartyNumber >= 0 )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x04);
		return;
	}

	if ( lpTarget->PartyTargetUser >= 0 )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	if ( g_GensSystem.GetGensInfluence(lpObj) != g_GensSystem.GetGensInfluence(lpTarget) && g_GensSystem.CanGensJoinPartyWhileOppositeGens() == FALSE )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x06);
		return;
	}

	if ( g_GensSystem.IsMapBattleZone(lpObj->MapNumber) == TRUE && g_GensSystem.CanGensCreatePartyOnBattleZone() == FALSE )
	{
		this->GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x07);
		return;
	}

	if ( g_ArcaBattle.IsArcaBattleServer() && lpObj->m_PlayerData->GuildNumber != lpTarget->m_PlayerData->GuildNumber )
	{
		if (g_AcheronGuardianEvent.IsPlayStart() == false)
		{
			GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,522), aIndex, 1);
			return;
		}
	}

	if(lpObj->m_PlayerData->RegisterdLMS == 1)
	{
		MsgOutput(aIndex,Lang.GetText(lpObj->m_iLangID,523));
		return;
	}

	if(lpTarget->m_PlayerData->RegisterdLMS == 1)
	{
		MsgOutput(aIndex,Lang.GetText(lpObj->m_iLangID,524));
		return;
	}

	// the S22 dump has no party level difference check

	gObjSetIfState(aIndex, TRUE, 0, 2, "GameProtocol::CGPartyRequestRecv");	// dump 1405E8D6C / 1405E8DB5
	gObjSetIfState(number, TRUE, 0, 2, "GameProtocol::CGPartyRequestRecv");

	lpObj->TargetNumber = number;
	lpTarget->TargetNumber = aIndex;
	lpObj->m_InterfaceTime = GetTickCount();
	lpTarget->m_InterfaceTime = GetTickCount();
	lpObj->PartyTargetUser = number;

	PHeadSetB((LPBYTE)&pMsg, 0x40, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);

	IOCP.DataSend(number, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::CGPartyRequestResultRecv(PMSG_PARTYREQUESTRESULT * lpMsg, int aIndex)
{
	int number;
	BYTE result = false;
	char szTemp[256];
	int pnumber = -1;

	if ( !PacketCheckTime(aIndex))
		return;

	number = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( number < 0 || number > g_ConfigRead.server.GetObjectMax()-1)
		return;

	// dump 1405E8FBB / 1405E8FE5: users playing and not leaving (140665CD0); a target gone answers 4 and stops here
	if ( !gObjIsConnectedEx(aIndex))
		return;

	if ( !gObjIsConnectedEx(number))
	{
		GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x04);
		return;
	}

	if ( gObjIsClientPaused(aIndex) == true || gObjIsClientPaused(number) == true )	// dump 1405E902C / 1405E9073
	{
		GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x00);
		return;
	}

	result = true;

	if (gObj[aIndex].m_PlayerData->m_bUsePartyMatching)	// dump 1405E90C2
	{
		GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 0x09);
		return;
	}

	if ( gObj[number].MapNumber != gObj[aIndex].MapNumber )
	{
		result = false;
		GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	if (gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,573), aIndex, 1);
		result = false;
		GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	if ( CC_MAP_RANGE(gObj[aIndex].MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,116), aIndex, 1);
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	// dump 1405E92FC..1405E93F4: no party in the Illusion Temple maps 45..49 nor in the league maps 98..99
	if ( gObj[aIndex].MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && gObj[aIndex].MapNumber <= MAP_INDEX_ILLUSIONTEMPLE5 )
	{
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	if ( ITL_MAP_RANGE(gObj[aIndex].MapNumber) )
	{
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	if ( lpMsg->Result == 0 )
	{
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x01);
	}

	if ( gObj[number].m_IfState.use == 0 || gObj[number].m_IfState.type != 2)
	{
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}	
	
	if ( gObj[aIndex].m_IfState.use == 0 || gObj[aIndex].m_IfState.type != 2)
	{
		result = false;
		this->GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 0x00);
	}

	// dump 1405E9505: Common.ini [General] BlockPartySameIP, text 827 to the user who asked
	if ( result == 1 && g_ConfigRead.data.common.BlockPartySameIP == true &&
		strcmp(gObj[number].m_PlayerData->Ip_addr, gObj[aIndex].m_PlayerData->Ip_addr) == 0 )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[number].m_iLangID,827), number, 1);
		result = false;
	}

	if ( result == 1 )
	{
		if ( gObj[number].PartyNumber < 0 )
		{
			gObj[number].PartyNumber = gParty.Create(number, gObj[number].DBNumber, gObj[number].Level);
		}

		if ( gObj[number].PartyNumber >= 0  )
		{
			pnumber = gObj[number].PartyNumber;
			int iPartyPos = gParty.Add(gObj[number].PartyNumber, aIndex, gObj[aIndex].DBNumber, gObj[aIndex].Level);

			if ( iPartyPos >= 0 )
			{
				gObj[aIndex].PartyNumber = gObj[number].PartyNumber;
				result = true;

				if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
				{
					wsprintf(szTemp, Lang.GetText(gObj[number].m_iLangID,20), gObj[aIndex].m_PlayerData->m_RealNameOfUBF);
					this->GCServerMsgStringSend(szTemp, number, 1);
					wsprintf(szTemp, Lang.GetText(gObj[aIndex].m_iLangID,20), gObj[number].m_PlayerData->m_RealNameOfUBF);
					this->GCServerMsgStringSend(szTemp, aIndex, 1);
				}

				else
				{
					wsprintf(szTemp, Lang.GetText(gObj[number].m_iLangID,20), gObj[aIndex].Name);
					this->GCServerMsgStringSend(szTemp, number, 1);
					wsprintf(szTemp, Lang.GetText(gObj[aIndex].m_iLangID,20), gObj[number].Name);
					this->GCServerMsgStringSend(szTemp, aIndex, 1);
				}

				gParty.Paint(pnumber);

				if (gObj[number].m_PlayerData->m_bUsePartyMatching == false)
				{
					gObj[number].m_PlayerData->m_bPartyMatchingLeader = true;
					gObj[number].m_PlayerData->m_bUsePartyMatching = true;
				}

				gObj[aIndex].m_PlayerData->m_bUsePartyMatching = true;

				char szLeaderName[MAX_ACCOUNT_LEN + 1];
				memcpy(szLeaderName, gObj[number].Name, MAX_ACCOUNT_LEN + 1);
				GDReqAcceptMemberJoin(number, 1, szLeaderName, gObj[aIndex].Name, 1, aIndex);
			}
			else if ( iPartyPos == -1 )
			{
				GCResultSend(number, S2C_PARTY_REQUEST_RESULT, 2);
				GCResultSend(aIndex, S2C_PARTY_REQUEST_RESULT, 2);
			}
			else if ( iPartyPos == -2 )
			{
				result = 2;
				wsprintf(szTemp, Lang.GetText(gObj[aIndex].m_iLangID,21), gObj[aIndex].Name);
				GCServerMsgStringSend(szTemp, aIndex, 1);
			}
		}
	}

	if ( gObj[aIndex].m_IfState.use !=  0 && gObj[aIndex].m_IfState.type == 2)
	{
		gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGPartyRequestResultRecv");	// dump CGPartyRequestResultRecv: use, state and type to 0
		gObj[aIndex].PartyTargetUser = -1;
	}

	if ( gObj[number].m_IfState.use !=  0 && gObj[number].m_IfState.type == 2)
	{
		gObjSetIfState(number, 0, 0, 0, "GameProtocol::CGPartyRequestResultRecv");
		gObj[number].PartyTargetUser = -1;
	}

	if ( pnumber >= 0 )
	{
		CGPartyListAll(pnumber);
	}
}

void GameProtocol::CGPartyList(int aIndex)
{
	PMSG_PARTYLISTCOUNT pCount;
	PMSG_PARTYLIST pList;
	BYTE sendbuf[512];
	int lOfs = 0;

	if ( !this->PacketCheckTime(aIndex))
		return;

	PHeadSetB((LPBYTE)&pCount, 0x42, sizeof(pCount));
	pCount.Count = 0;
	pCount.Result = false;

	int number;
	int pnumber = gObj[aIndex].PartyNumber ;

	if ( pnumber >= 0 )
		pCount.Count = gParty.GetCount(pnumber);

	lOfs += sizeof(pCount);

	if ( pCount.Count != 0 )
	{
		for ( int n=0;n<MAX_USER_IN_PARTY;n++)
		{
			number = gParty.m_PartyS[pnumber].Number[n];

			if ( number >= 0 )
			{
				if (gObjIsConnected(&gObj[number], gParty.m_PartyS[pnumber].DbNumber[n]) == TRUE)
				{
					memset(&pList, 0, sizeof(pList));
					memcpy(pList.szId, gObj[number].Name, MAX_ACCOUNT_LEN);
					pList.Number = n;
					pList.wMasterLevel = gObj[number].m_PlayerData->MasterLevel;
					pList.MapNumber = gObj[number].MapNumber;
					pList.X = gObj[number].X;
					pList.Y = gObj[number].Y;
					pList.Life = gObj[number].Life;
					pList.MaxLife = gObj[number].MaxLife + gObj[number].AddLife;
					pList.nServerChannel = gObj[number].m_PlayerData->m_nServerChannel + 1;
					pList.nMana = gObj[number].Mana;
					pList.nMaxMana = gObj[number].MaxMana;
					pList.btMemberFlag = gParty.m_PartyS[pnumber].btMuHelperAssist[n];

					memcpy(&sendbuf[lOfs], &pList, sizeof(pList));
					lOfs += sizeof(pList);
				}
			}
		}

		pCount.Result = true;
	}

	pCount.h.size = lOfs;
	memcpy(sendbuf, &pCount, sizeof(pCount));
	
	IOCP.DataSend(aIndex, (LPBYTE)&sendbuf, lOfs);
}



void GameProtocol::CGPartyListAll(int pnumber)
{
	PMSG_PARTYLISTCOUNT pCount;
	PMSG_PARTYLIST pList;
	BYTE sendbuf[512];
	int lOfs = 0;
	int number;

	if ( pnumber < 0 )
		return;

	if ( gParty.IsParty(pnumber) == FALSE )
		return;

	if (gParty.m_PartyS[pnumber].bUsePartyMatching == TRUE)	// a matching party: the ExDataServer sends the list (A4:11, dump 1405EA160)
	{
		number = gParty.m_PartyS[pnumber].Number[0];

		if (ObjectMaxRange(number) == true)
		{
			GDReqSendPartyMemberList(gObj[number].Name);
		}

		return;
	}

	PHeadSetB((LPBYTE)&pCount, 0x42, sizeof(pCount));
	pCount.Result = false;
	pCount.Count = gParty.GetCount(pnumber);

	if ( pCount.Count == 0 )
		return;

	pCount.Result = true;
	lOfs += sizeof(pCount);

	for ( int n=0;n<MAX_USER_IN_PARTY;n++)
	{
		number = gParty.m_PartyS[pnumber].Number[n];

		if ( number >= 0 )
		{
			if (gObjIsConnected(&gObj[number], gParty.m_PartyS[pnumber].DbNumber[n]) == TRUE)
			{
				memset(&pList, 0, sizeof(pList));

				if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
				{
					memcpy(pList.szId, gObj[number].m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN);
				}

				else
				{
					memcpy(pList.szId, gObj[number].Name, MAX_ACCOUNT_LEN);
				}

				pList.Number = n;
				pList.wMasterLevel = gObj[number].m_PlayerData->MasterLevel;
				pList.MapNumber = gObj[number].MapNumber;
				pList.X = gObj[number].X;
				pList.Y = gObj[number].Y;
				pList.Life = gObj[number].Life;
				pList.MaxLife =  gObj[number].MaxLife + gObj[number].AddLife;
				pList.nServerChannel = gObj[number].m_PlayerData->m_nServerChannel + 1;
				pList.nMana = gObj[number].Mana;
				pList.nMaxMana = gObj[number].MaxMana;
				pList.btMemberFlag = gParty.m_PartyS[pnumber].btMuHelperAssist[n];

				memcpy(&sendbuf[lOfs], &pList, sizeof(pList));
				lOfs += sizeof(pList);
			}
		}
	}

	pCount.h.size = lOfs;
	memcpy(sendbuf, &pCount, sizeof(pCount));

	for (int n=0;n<MAX_USER_IN_PARTY;n++)
	{
		number = gParty.m_PartyS[pnumber].Number[n];

		if ( number >= 0 )
		{
			IOCP.DataSend(number, sendbuf, lOfs);
		}
	}

	for (int n = 0; n < MAX_USER_IN_PARTY; n++)
	{
		number = gParty.m_PartyS[pnumber].Number[n];

		if (number >= 0)
		{
			this->GCDisplayBuffeffectPartyMember(number);
		}
	}
}


// dump 1405EA660. btDelType goes in the A4:07 (2 from the events for a matching user; for a matching leader 1 when he
// leaves himself). Inside the DoppelGanger nobody is removed; inside the Illusion Temple with AlternativeMode the party
// is updated here; the rest only changes the party data (the A4:07 to the ExDataServer is sent for the client and the
// BattleCore requests)
void GameProtocol::CGPartyDelUser(PMSG_PARTYDELUSER * lpMsg, int aIndex, int nType, BYTE btDelType)
{
	int usernumber = -1;
	int dbnumber = -1;

	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	if (gObj[aIndex].m_PlayerData->m_bUsePartyMatching == true)
	{
		char szTargetName[MAX_ACCOUNT_LEN + 1];
		memcpy(szTargetName, lpMsg->szTargetName, MAX_ACCOUNT_LEN + 1);

		if (nType == 0)
		{
			memcpy(szTargetName, gObj[aIndex].Name, MAX_ACCOUNT_LEN + 1);
		}

		if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)	// the client sends the real name of the member
		{
			if (nType != 0)
			{
				char szServerName[MAX_ACCOUNT_LEN + 1] = { 0 };

				if (gParty.GetBattleCoreMemberName(gObj[aIndex].PartyNumber, szTargetName, szServerName) == true)
				{
					memcpy(szTargetName, szServerName, MAX_ACCOUNT_LEN + 1);
					memcpy(lpMsg->szTargetName, szServerName, MAX_ACCOUNT_LEN + 1);
				}
			}

			else
			{
				memcpy(lpMsg->szTargetName, gObj[aIndex].Name, MAX_ACCOUNT_LEN + 1);
			}
		}

		if (gObj[aIndex].m_PlayerData->m_bPartyMatchingLeader == true)
		{
			btDelType = (strcmp(gObj[aIndex].Name, szTargetName) == 0) ? 1 : 0;
		}

		if (gObj[aIndex].PartyNumber < 0)
		{
			if (nType == 1)
			{
				GDReqDeletePartyUser(aIndex, szTargetName, btDelType);
			}

			return;
		}

		if (gParty.RevisionIndexUser(gObj[aIndex].PartyNumber, &lpMsg->Number, szTargetName) == FALSE)
		{
			if (nType == 1)	// member of another channel: only his waiting place is here (dump 1405AAC90)
			{
				gParty.DelWaitMember(gObj[aIndex].PartyNumber, szTargetName);
				GDReqDeletePartyUser(aIndex, szTargetName, btDelType);
			}

			return;
		}
	}

	if ( gObj[aIndex].PartyNumber < 0 )
	{
		g_Log.Add("No Party %s %s", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	if ( !gParty.GetIndexUser(gObj[aIndex].PartyNumber, lpMsg->Number, usernumber, dbnumber) || usernumber < 0 )
	{
		g_Log.Add("User Not found");
		return;
	}

	int pnumber = gObj[aIndex].PartyNumber;
	int count = gParty.GetCount(pnumber);

	if ( count < 1 )
	{
		g_Log.Add("%s %d", __FILE__, __LINE__);
		return;
	}

	if (DG_MAP_RANGE(gObj[usernumber].MapNumber))
	{
		return;
	}

	LPOBJ lpTarget = &gObj[usernumber];

	if (lpTarget->MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && lpTarget->MapNumber <= MAP_INDEX_ILLUSIONTEMPLE5 && g_IT_Event.m_bITR_AlternativeMode == true)
	{
		// the parties of the temple were formed when the game started: kick, or the leader leaves and the next member leads
		gParty.Delete(pnumber, usernumber, lpTarget->DBNumber, nType != 0);
		lpTarget->PartyNumber = -1;
		lpTarget->PartyTargetUser = -1;
		gParty.UpdatePKPartyPanalty(pnumber);

		if (lpMsg->Number == 0)
		{
			gParty.ChangeLeader(pnumber);
		}

		this->GCPartyDelUserSend(usernumber);
		this->CGPartyListAll(pnumber);
		return;
	}

	char szNewLeader[MAX_ACCOUNT_LEN + 1] = { 0 };

	if (count >= 2)
	{
		if (lpMsg->Number != 0)
		{
			gParty.Delete(pnumber, usernumber, lpTarget->DBNumber, nType != 0);
			lpTarget->PartyNumber = -1;
			lpTarget->PartyTargetUser = -1;
			lpTarget->m_PlayerData->m_bUsePartyMatching = false;
			gParty.UpdatePKPartyPanalty(pnumber);
		}

		else if (nType == 1)	// the leader leaves: the next member leads
		{
			gParty.Delete(pnumber, usernumber, lpTarget->DBNumber, true);
			lpTarget->PartyNumber = -1;
			lpTarget->PartyTargetUser = -1;
			lpTarget->m_PlayerData->m_bUsePartyMatching = false;
			gParty.UpdatePKPartyPanalty(pnumber);
			gParty.ChangeLeaderMatching(pnumber, szNewLeader);
		}

		else
		{
			bool bEventMapUser = false;

			for (int n = 1; n < MAX_USER_IN_PARTY; n++)
			{
				int iIndex = gParty.m_PartyS[pnumber].Number[n];

				if (iIndex != -1 && (DG_MAP_RANGE(gObj[iIndex].MapNumber) || ITL_MAP_RANGE(gObj[iIndex].MapNumber) ||
					(gObj[iIndex].MapNumber >= MAP_INDEX_ILLUSIONTEMPLE1 && gObj[iIndex].MapNumber <= MAP_INDEX_ILLUSIONTEMPLE5)))
				{
					gParty.ChangeLeaderMatching(pnumber, szNewLeader);
					nType = 1;
					bEventMapUser = true;
					break;
				}
			}

			if (bEventMapUser == false)
			{
				for (int n = 1; n < MAX_USER_IN_PARTY; n++)
				{
					int number = gParty.m_PartyS[pnumber].Number[n];

					if (number >= 0)
					{
						gParty.Delete(pnumber, number, gObj[number].DBNumber, true);
						gObj[number].PartyNumber = -1;
						gObj[number].PartyTargetUser = -1;

						if (gObj[number].m_PlayerData->m_bUsePartyMatching == true)
							this->GCPartyDelUserSendNoMessage(number);
						else
							this->GCPartyDelUserSend(number);
					}
				}

				// the dump leaves the leader in the destroyed party; he leaves it too, as in 9.5
				lpTarget->PartyNumber = -1;
				lpTarget->PartyTargetUser = -1;
				this->GCPartyDelUserSend(usernumber);
				gParty.Destroy(pnumber);
			}
		}
	}

	else if (lpMsg->Number != 0)
	{
		gParty.Delete(pnumber, usernumber, lpTarget->DBNumber, nType != 0);
		lpTarget->PartyNumber = -1;
		lpTarget->PartyTargetUser = -1;
		lpTarget->m_PlayerData->m_bUsePartyMatching = false;
		gParty.UpdatePKPartyPanalty(pnumber);
		g_Log.Add("[PMATCHING_R] Last Member Party Out. (%d) [%s][%s]", pnumber, lpTarget->AccountID, lpTarget->Name);
	}

	else
	{
		lpTarget->PartyNumber = -1;
		lpTarget->PartyTargetUser = -1;
		lpTarget->m_PlayerData->m_bUsePartyMatching = false;
		gParty.Destroy(pnumber);
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		nType = 1;
	}

	if (nType == 1)
	{
		GDReqDeletePartyUser(aIndex, lpMsg->szTargetName, btDelType);
	}
}

struct PMSG_PARTYDELUSERSEND
{
	PBMSG_HEAD h;	// C1:43
	BYTE btSendMessage;
};


void GameProtocol::GCPartyDelUserSend(int aIndex)
{
	PMSG_PARTYDELUSERSEND pMsg;

	pMsg.btSendMessage = FALSE;
	PHeadSetB((LPBYTE)&pMsg, 0x43, sizeof(pMsg));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::GCPartyDelUserSendNoMessage(int aIndex)
{
	PMSG_PARTYDELUSERSEND pMsg;

	pMsg.btSendMessage = TRUE;
	PHeadSetB((LPBYTE)&pMsg, 0x43, sizeof(pMsg));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

struct PMSG_GUILDQUESTSEND
{
	PBMSG_HEAD h;	// C1:50
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
};

void GameProtocol::CGGuildRequestRecv(PMSG_GUILDJOINQ * lpMsg, int aIndex)
{
	PMSG_GUILDQUESTSEND pMsg;
	int number = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( number < g_ConfigRead.server.GetObjectStartUserIndex() || number > g_ConfigRead.server.GetObjectMax()-1 )
		return;

	if ( !PacketCheckTime(aIndex))
		return;

	if ( !gObjIsConnected(&gObj[number]))
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x03);
		return;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (g_CastleSiegeSync.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
		{
			this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,195), aIndex, 1);
			return;
		}
	}

	if ( gObj[number].Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red, "[HACKTOOL] : NPC-GuildRequest npc:%d ip:%s account:%s name:%s State:%d", gObj[number].Class, gObj[aIndex].m_PlayerData->Ip_addr, gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].Connected);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if ( gObjIsClientPaused(aIndex) == true || gObjIsClientPaused(number) == true )	// dump 1405EB7F0 (S22 head 0x81, result 6)
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x06);
		return;
	}

	if(gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x06);
		return;
	}

	if ( gObj[aIndex].m_IfState.use > 0 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x06);
		return;
	}
	
	if ( gObj[number].m_IfState.use > 0 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x06);
		return;
	}

	if ( (IT_MAP_RANGE(gObj[aIndex].MapNumber) || ITL_MAP_RANGE(gObj[aIndex].MapNumber)) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,292), aIndex, 1);
		return;
	}

	if ( g_NewPVP.IsDuel(gObj[aIndex]) || g_NewPVP.IsDuel(gObj[number]) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,317), aIndex, 1);
		return;
	}

	if ( g_NewPVP.IsObserver(gObj[aIndex]) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,318), aIndex, 1);
		return;
	}

	if ( gObj[aIndex].Level < 6 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x07);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->GuildNumber > 0 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x05);
		return;
	}

	if ( (gObj[number].m_Option&1 ) != 1 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x00);
		return;
	}

	if ( gObj[number].m_PlayerData->GuildNumber > 0 )
	{
		if ( strcmp(gObj[number].m_PlayerData->lpGuild->Names[0], gObj[number].Name))
		{
			if ( gObj[number].m_PlayerData->GuildStatus != 64 )
			{
				GCResultSend(aIndex, S2C_GUILD_RESULT, 0x04);
				return;
			}
		}

		if ( gObj[number].m_PlayerData->lpGuild->WarState )
		{
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0x06);
			return;
		}

		int MaxGuildMember;

		if ( gObj[number].Class == CLASS_DARKLORD )
			MaxGuildMember = (gObj[number].Level+gObj[number].m_PlayerData->MasterLevel) / 10 + gObj[number].Leadership / 10;
		else
			MaxGuildMember = (gObj[number].Level+gObj[number].m_PlayerData->MasterLevel) / 10;

		if (MaxGuildMember > g_ConfigRead.data.common.MaxGuildMember)
			MaxGuildMember = g_ConfigRead.data.common.MaxGuildMember;

		if ( gObj[number].m_PlayerData->lpGuild->TotalCount >= MaxGuildMember )
		{
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0x02);
			return;
		}

		int OwnInfluence = g_GensSystem.GetGensInfluence(&gObj[aIndex]);
		int TarInfluence = g_GensSystem.GetGensInfluence(&gObj[number]);

		int iArcaBattleState = g_ArcaBattle.GetState();

		if (iArcaBattleState > 2 && iArcaBattleState < 9)
		{
			this->GCResultSend(aIndex, S2C_GUILD_RESULT, 0xA4);
			return;
		}

		if(OwnInfluence <= NONE_INFLUENCE)
		{
			g_Log.Add("[GensSystem] [%s][%s] Guild Joining Failed to Not Join Gens", gObj[aIndex].AccountID, gObj[aIndex].Name);
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0xA3);
			return;
		}

		if(TarInfluence <= NONE_INFLUENCE)
		{
			g_Log.Add("[GensSystem] [%s][%s] Guild Joining Failed to Not Join Gens GuildMaster", gObj[aIndex].AccountID, gObj[aIndex].Name);
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0xA1);
			return;
		}

		if(OwnInfluence != TarInfluence && g_GensSystem.CanGensJoinGuildWhileOppositeGens() == FALSE)
		{
			g_Log.Add("[GensSystem] [%s][%s] [%s] Guild Joining Failed to Gens be Different : [%s][%s] [%s]", gObj[aIndex].AccountID, gObj[aIndex].Name,
				g_GensSystem.GetGensInfluenceName(&gObj[aIndex]), gObj[number].AccountID, gObj[number].Name, g_GensSystem.GetGensInfluenceName(&gObj[number]));
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0xA2);
			return;
		}
	}
	else
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x04);
		return;
	}

	// S22 IGC.GameServer_R_dump.exe sub_1405EB7F0: both sides through gObjSetIfState (1406A2DA0), use 1, state 0, type 4
	gObjSetIfState(aIndex, 1, 0, 4, "GameProtocol::CGGuildRequestRecv");
	gObjSetIfState(number, 1, 0, 4, "GameProtocol::CGGuildRequestRecv");

	gObj[aIndex].TargetNumber = number;
	gObj[number].TargetNumber = aIndex;
	gObj[aIndex].m_InterfaceTime = GetTickCount();
	gObj[number].m_InterfaceTime = GetTickCount();

	PHeadSetB((LPBYTE)&pMsg, S2C_GUILD_REQUEST, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);

	IOCP.DataSend(number, (LPBYTE)&pMsg, pMsg.h.size);

	g_Log.Add("[%s][%s] Guild Request - Join : %s",
		gObj[aIndex].AccountID, gObj[aIndex].Name,
		gObj[number].m_PlayerData->lpGuild->Name);
}



void GameProtocol::CGGuildRequestResultRecv(PMSG_GUILDQRESULT * lpMsg, int aIndex) //GS-CS Decompiled 100%
{
	int number;
	BYTE result=0;
	int pnumber=-1;

	if ( !PacketCheckTime(aIndex))
		return;

	if(g_CastleSiegeSync.GetCastleState() == 7) //Good
	{
		MsgOutput(aIndex,(Lang.GetText(gObj[aIndex].m_iLangID,195)));
		return;
	}

	number = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( number < 0 || number > g_ConfigRead.server.GetObjectMax()-1)
		return;

	if ( !gObjIsConnected(&gObj[number]))
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0x02);
	}
	else
	{
		result = 1;
	}

	if ( lpMsg->Result == 0 )
	{
		result = 0;
		GCResultSend(number, S2C_GUILD_RESULT, 0x00);
	}

	if ( result == 1 )
	{
		if ( gObj[aIndex].m_PlayerData->GuildNumber > 0 )
		{
			GDGuildMemberAdd(number, gObj[aIndex].m_PlayerData->lpGuild->Name, gObj[number].Name);
			GDReqCancelJoinGuildMatching(number, gObj[aIndex].Name, 1);
		}
	}

	// S22 IGC.GameServer_R_dump.exe sub_1405EC6D0: use == 1 and type == 4 -> gObjSetIfState(0, 0, 0) (1406A2DA0), clears use, state and type
	if (gObj[aIndex].m_IfState.use == 1 && gObj[aIndex].m_IfState.type == 4)
	{
		gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGGuildRequestResultRecv");
	}

	if (gObj[number].m_IfState.use == 1 && gObj[number].m_IfState.type == 4)
	{
		gObjSetIfState(number, 0, 0, 0, "GameProtocol::CGGuildRequestResultRecv");
	}
}

struct PMSG_GUILDLIST
{
	char Name[10];	// 0
	BYTE Number;	// A
	BYTE ConnectAServer;	// B
	BYTE btGuildStatus;	// C
};

struct PMSG_GUILDLISTCOUNT_EX700
{
	PWMSG_HEAD h;	// C2:52
	BYTE Result;	// 4
	BYTE Count;	// 5
	int TotalScore;	// 8
	BYTE Score;	// C
	char szRivalGuild[5][8];	// D
};

void GameProtocol::CGGuildListAll(int pnumber)
{
	if ( gObj[pnumber].Type != OBJ_USER )
	{
		return;
	}

	if ( gObj[pnumber].m_PlayerData->lpGuild == NULL )
		return;

	PMSG_GUILDLISTCOUNT_EX700 pCount;
	PMSG_GUILDLIST pList;
	char sendbuf[1500];
	int lOfs = 0;
	int number;
	int n;
	int guildmaster = 0;
	
	PHeadSetW((LPBYTE)&pCount, S2C_GUILD_LIST_ALL, 0);
	pCount.Result = 0;
	pCount.Count = 0;
	lOfs += sizeof(pCount);
	pCount.h.sizeH = SET_NUMBERH(lOfs);
	pCount.h.sizeL = SET_NUMBERL(lOfs);

	if ( gObj[pnumber].m_PlayerData->GuildNumber < 1 )
	{
		IOCP.DataSend(pnumber, (LPBYTE)&pCount, lOfs);
		return;
	}

	pCount.Count = gObj[pnumber].m_PlayerData->lpGuild->Count;
	pCount.TotalScore = gObj[pnumber].m_PlayerData->lpGuild->TotalScore;
	pCount.Score = gObj[pnumber].m_PlayerData->lpGuild->PlayScore;
	memset(pCount.szRivalGuild, 0, sizeof(pCount.szRivalGuild));

	if ( gObj[pnumber].m_PlayerData->lpGuild->iGuildRival )
	{
		int iGuildCount = 0;
		int iGuildList[MAX_UNION_GUILD] ={0};

		if ( UnionManager.GetGuildUnionMemberList(gObj[pnumber].m_PlayerData->lpGuild->iGuildRival, iGuildCount, iGuildList) == TRUE )
		{
			for ( int i=0;i<iGuildCount;i++)
			{
				_GUILD_INFO_STRUCT *lpGuildInfo = Guild.SearchGuild_Number(iGuildList[i]);
			
				if ( !lpGuildInfo )
					continue;

				memcpy(pCount.szRivalGuild[i], lpGuildInfo->Name, MAX_GUILD_LEN);
			}
		}

		else
		{
			memcpy(pCount.szRivalGuild[0], gObj[pnumber].m_PlayerData->lpGuild->szGuildRivalName, MAX_GUILD_LEN);
		}
	}

	pCount.Result = 1;
	guildmaster = 1;

	if ( pCount.Count == 0 )
		return;

	pCount.Count = 0;
	
	for ( n=0;n<MAX_USER_GUILD;n++)
	{
		number = gObj[pnumber].m_PlayerData->lpGuild->Use[n];

		if ( number > 0 )
		{
			memset(&pList, 0, sizeof(pList));
			memcpy(pList.Name, gObj[pnumber].m_PlayerData->lpGuild->Names[n], sizeof(pList.Name));
			pList.Number = gObj[pnumber].m_PlayerData->lpGuild->pServer[n];
			pList.ConnectAServer = (short)gObj[pnumber].m_PlayerData->lpGuild->pServer[n] & 0x7F;

			if ( gObj[pnumber].m_PlayerData->lpGuild->pServer[n] >= 0 )
				pList.ConnectAServer |= 0x80;

			pList.btGuildStatus = gObj[pnumber].m_PlayerData->lpGuild->GuildStatus[n];
			memcpy(&sendbuf[lOfs], &pList, sizeof(pList));
			lOfs+= sizeof(pList);
			pCount.Count++;
		}
	}
	
	pCount.h.sizeH = SET_NUMBERH(lOfs);
	pCount.h.sizeL = SET_NUMBERL(lOfs);
	memcpy(sendbuf, (LPBYTE)&pCount, sizeof(pCount));
	
	IOCP.DataSend(pnumber, (LPBYTE)sendbuf, lOfs);
}

struct PMSG_GUILDDELUSER_RESULT
{
	PBMSG_HEAD h;	// C1:53
	BYTE Result;	// 3
};

void GameProtocol::CGGuildDelUser(PMSG_GUILDDELUSER * lpMsg, int aIndex)
{
	if ( !PacketCheckTime(aIndex))
		return;

	if ( aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || aIndex > g_ConfigRead.server.GetObjectMax()-1 )
		return;

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (g_CastleSiegeSync.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE) //Good
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,196));
			return;
		}
	}

	if ( gObj[aIndex].m_PlayerData->GuildNumber < 1 )
		return;

	// dump 1405ECFDD: a participant cannot leave or kick while the Ice Wind Valley battle is playing (text 196)
	if ( g_IceWindValley.IsEnabled() == true && g_IceWindValley.GetState() == ICEWIND_STATE_PLAYING && g_IceWindValley.IsParticipant(&gObj[aIndex]) == true )
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,196));
		return;
	}

	char memberid[11];
	char guildname[11];
	char joomin[21];
	memset(joomin, 0, sizeof(joomin));
	PMSG_GUILDDELUSER_RESULT pMsg;
	
	PHeadSetB((LPBYTE)&pMsg, S2C_GUILD_DEL_USER, sizeof(pMsg));
	pMsg.Result = 3;

	if (!g_ConfigRead.data.common.GuildDestroy)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	int iArcaBattleState = g_ArcaBattle.GetState();

	if ( iArcaBattleState > 2 && iArcaBattleState < 9 )
	{
		pMsg.Result = 6;

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if(gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	memset(memberid, 0, sizeof(memberid));
	memset(guildname, 0, sizeof(guildname));
	memcpy(memberid, lpMsg->Name, MAX_ACCOUNT_LEN);
	strcpy(guildname, gObj[aIndex].m_PlayerData->lpGuild->Name);

	if ( !strcmp(gObj[aIndex].m_PlayerData->lpGuild->Names[0], gObj[aIndex].Name ))
	{
		memset(joomin, 0, sizeof(joomin));
		memcpy(joomin, lpMsg->Password, sizeof(lpMsg->Password));

		if ( gObjPasswordCheck(aIndex, joomin) == FALSE )
		{
			pMsg.Result = 0;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			return;
		}

		if ( !strcmp(memberid, gObj[aIndex].Name ))
		{
			if ( g_ConfigRead.server.GetServerType() == SERVER_CASTLE && g_ConfigRead.data.common.CastleGuildDestroyLimit == TRUE )
			{
				if ( strcmp(gObj[aIndex].m_PlayerData->lpGuild->Name, g_CastleSiegeSync.GetCastleOwnerGuild()) == 0 )
				{
					MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,194));
					return;
				}
			}

			gObjGuildWarMasterClose(&gObj[aIndex]);
			GDGuildDestroySend(aIndex, gObj[aIndex].m_PlayerData->lpGuild->Name, gObj[aIndex].Name);
			g_ArcaBattle.ReqRemoveRewardGuildBuff(gObj[aIndex].m_PlayerData->lpGuild->Name);
			g_ArcaBattle.GDReqMarkRegDel(aIndex, gObj[aIndex].m_PlayerData->GuildNumber);
		}
		else
		{
			if ( Guild.GetGuildMemberStatus(gObj[aIndex].m_PlayerData->lpGuild->Name, memberid) == -1 )
			{
				pMsg.Result = 0;
				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			g_ArcaBattle.ReqGuildMemberDelBuffDel(memberid, guildname);
			GDGuildMemberDel(aIndex, guildname, memberid);
		}

		g_Log.Add("[%s][%s] Guild Request - Dismiss All : %s",
				gObj[aIndex].AccountID,gObj[aIndex].Name, guildname);
	}
	else
	{
		if ( strcmp(memberid, gObj[aIndex].Name) )
		{
			pMsg.Result = 0;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			return;
		}

		memset(joomin, 0, sizeof(joomin));
		memcpy(joomin, lpMsg->Password, sizeof(lpMsg->Password));

		if ( gObjPasswordCheck(aIndex, joomin) == FALSE )
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,525));
		}

		else
		{
			g_ArcaBattle.ReqGuildMemberDelBuffDel( &gObj[aIndex], guildname);
			GDGuildMemberDel(aIndex, guildname, memberid);
		}

		g_Log.Add("[%s][%s] Guild Request - Leave : %s",
			gObj[aIndex].AccountID, gObj[aIndex].Name, guildname);
	}
}





struct PMSG_GUILDMASTERQUESTION
{
	PBMSG_HEAD h;	// C1:54
};

// S22 IGC.GameServer_R_dump.exe sub_1405ED770: only sends C1 03 32. The interface state (use 1, type 5) is set by the caller
// NpcGuildMasterTalk (dump 14055EFEF gObjSetIfState) before the call; the old "m_IfState.use > 0 -> return" here made the
// question never reach the client after that gObjSetIfState
void GameProtocol::GCGuildMasterQuestionSend(int aIndex)
{
	PMSG_GUILDMASTERQUESTION pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_GUILD_MASTER_QUESTION, sizeof(pMsg));

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



// S22 IGC.GameServer_R_dump.exe sub_1405ED7B0: index, packet time, connected user not closing; nothing is sent on accept
// (the client opens the creation window itself, 9.5 sent 0x55), the guild window state is cleared otherwise
void GameProtocol::CGGuildMasterAnswerRecv(PMSG_GUILDMASTERANSWER * lpMsg, int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false )
	{
		return;
	}

	if ( this->PacketCheckTime(aIndex) == false )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER || lpObj->CloseCount != -1 || lpObj->Connected != PLAYER_PLAYING )
	{
		return;
	}

	if ( lpMsg->Result == 1 && gObjGuildMasterCapacityTest(lpObj) == TRUE )
	{
		return;
	}

	if ( lpObj->m_IfState.use && lpObj->m_IfState.type == 5 )
	{
		gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGGuildMasterAnswerRecv");
	}
}




// S22 IGC.GameServer_R_dump.exe sub_1405ED920: a connected user that is not closing (CloseCount -1), with the guild window open
// (IfState type 5) and able to be a guild master; the port created the guild for any index without these checks
void GameProtocol::CGGuildMasterInfoSave(int aIndex, PMSG_GUILDINFOSAVE * lpMsg)
{
	if ( ObjectMaxRange(aIndex) == false )
	{
		return;
	}

	if ( this->PacketCheckTime(aIndex) == false )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER || lpObj->CloseCount != -1 || lpObj->Connected != PLAYER_PLAYING )
	{
		return;
	}

	if ( lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 5 )
	{
		return;
	}

	if ( gObjGuildMasterCapacityTest(lpObj) == FALSE )
	{
		return;
	}

	char GuildName[MAX_GUILD_LEN+1];
	GuildName[MAX_GUILD_LEN] ='\0';
	memcpy(GuildName, lpMsg->GuildName, MAX_GUILD_LEN);
	int len = strlen(GuildName);

	if ( len <= 2 || len > MAX_GUILD_LEN)
	{
		PMSG_GUILDCREATED_RESULT pMsg;

		PHeadSetB((LPBYTE)&pMsg, 0x56, sizeof(pMsg));
		pMsg.Result = 2;

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		if ( lpObj->m_IfState.use && lpObj->m_IfState.type == 5 )
		{
			gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGGuildMasterInfoSave");	// dump 1405EDB1D
		}

		return;
	}

	// dump 1405EDB54 / 1405EDB65: prohibited symbols, then sub_1406AF160 (no ' nor space), both with the text 546
	if(!g_prohibitedSymbols.Validate(GuildName,len,TYPE_GUILDNAME,Lang.GetCodePage(gObj[aIndex].m_iLangID)) || QuoteSpaceSyntexCheck(GuildName) == FALSE)
	{
		MsgOutput(aIndex,Lang.GetText(gObj[aIndex].m_iLangID,546));
		return;
	}

	GDReqCancelJoinGuildMatching(aIndex, gObj[aIndex].Name, 1);
	GDGuildCreateSend(aIndex, GuildName, gObj[aIndex].Name, lpMsg->Mark, lpMsg->btGuildType);

	if ( lpObj->m_IfState.use && lpObj->m_IfState.type == 5 )
	{
		gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGGuildMasterInfoSave");	// dump 1405EDC5D
	}
}




void GameProtocol::GCGuildViewportNowPaint(int aIndex, char* guildname, BYTE* mark, BOOL isGuildMaster)
{
	_GUILD_INFO_STRUCT * lpGuild = Guild.SearchGuild(guildname);

	if ( lpGuild == NULL )
		return;

	LPOBJ lpObj = &gObj[aIndex];
	BYTE _GuildInfoBuf[256] = {0};
	int _GuildInfoOfs = 5;

	if ( lpObj->m_PlayerData->lpGuild == NULL )
		return;

	PMSG_SIMPLE_GUILDVIEWPORT pMsg;
	pMsg.GuildNumber = lpObj->m_PlayerData->lpGuild->Number;
	pMsg.NumberH = SET_NUMBERH(aIndex)&0x7F;
	pMsg.NumberL = SET_NUMBERL(aIndex);

	if ( isGuildMaster != FALSE )
		pMsg.NumberH |= 0x80;

	if ( isGuildMaster != FALSE )
		pMsg.btGuildStatus = 0x80;
	else
		pMsg.btGuildStatus = lpObj->m_PlayerData->GuildStatus;

	pMsg.btGuildType = lpObj->m_PlayerData->lpGuild->btGuildType;
	pMsg.btGuildRelationShip = 0;
	lpObj->m_PlayerData->iGuildUnionTimeStamp = 0;
	memcpy(&_GuildInfoBuf[_GuildInfoOfs], &pMsg, sizeof(pMsg));
	_GuildInfoOfs += sizeof(pMsg);

	PMSG_SIMPLE_GUILDVIEWPORT_COUNT pGVCount;

	pGVCount.h.c = 0xC2;
	pGVCount.h.headcode = 0x65;
	pGVCount.h.sizeH = SET_NUMBERH(_GuildInfoOfs);
	pGVCount.h.sizeL = SET_NUMBERL(_GuildInfoOfs);
	pGVCount.Count = 1;
	memcpy(_GuildInfoBuf, &pGVCount, sizeof(pGVCount));

	if ( !CC_MAP_RANGE(gObj[aIndex].MapNumber) && gObj[aIndex].MapNumber != MAP_INDEX_CHAOSCASTLE_SURVIVAL )
		IOCP.DataSend(aIndex, _GuildInfoBuf, _GuildInfoOfs);

	MsgSendV2(lpObj, _GuildInfoBuf, _GuildInfoOfs);
}



struct PMSG_GUILDDEL_VIEWPORT_NOW
{
	PBMSG_HEAD h;	// C1:5D
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
};



void GameProtocol::GCGuildViewportDelNow(int aIndex, BOOL isGuildMaster)
{
	PMSG_GUILDDEL_VIEWPORT_NOW pMsg;

	LPOBJ lpObj = &gObj[aIndex];

	PHeadSetB((LPBYTE)&pMsg, 0x5D, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex) & 0x7F;
	pMsg.NumberL = SET_NUMBERL(aIndex);

	if ( isGuildMaster != FALSE )
	{
		pMsg.NumberH |= 0x80;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	MsgSendV2(lpObj, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::GCManagerGuildWarEnd(char * GuildName)
{
	_GUILD_INFO_STRUCT * lpNode = Guild.SearchGuild(GuildName);

	if ( lpNode == NULL )
	{
		return;
	}

	int n=0;
	int warmaster = -1;

	while ( true )
	{
		if ( gObj[n].Type == OBJ_USER )
		{
			if ( gObj[n].Connected > PLAYER_LOGGED )
			{
				if ( gObj[n].Name[0] == lpNode->Names[0][0] )
				{
					if ( strcmp(gObj[n].Name, lpNode->Names[0]) == 0 )
					{
						warmaster = n;
						break;
					}
				}
			}
		}

		if ( n < g_ConfigRead.server.GetObjectMax()-1 )
		{
			n++;
		}
		else
		{
			break;
		}
	}

	if ( warmaster >= 1 )
	{
		BYTE Result1 = 0;
		BYTE Result2 = 0;

		if ( lpNode != NULL )
		{
			if ( lpNode->lpTargetGuildNode != NULL )
			{
				if ( lpNode->PlayScore == 0 && lpNode->lpTargetGuildNode->PlayScore == 0 )
				{
					Result1 = 6;
					Result2 = 6;
				}
				else
				{
					Result1 = 0;
					Result2 = 1;
				}
			}
		}

		if ( lpNode->WarType == 1 )
		{
			gBattleGroundEnable(lpNode->BattleGroundIndex, FALSE );
			gObjGuildWarEndSend(lpNode, lpNode->lpTargetGuildNode, Result1, Result2);
			gObjGuildWarEnd(lpNode, lpNode->lpTargetGuildNode);

			cManager.BattleInfoSend(::GetBattleTeamName(0, 0), -1, ::GetBattleTeamName(0, 1), -1);
		}
		else
		{
			gObjGuildWarEndSend(lpNode, lpNode->lpTargetGuildNode, Result1, Result2);
			gObjGuildWarEnd(lpNode, lpNode->lpTargetGuildNode);
		}
	}
}



void GameProtocol::GCManagerGuildWarSet(LPSTR GuildName1, LPSTR GuildName2, int type)
{
	_GUILD_INFO_STRUCT * lpNode = Guild.SearchGuild(GuildName1);

	if ( lpNode == NULL )
	{
		return;
	}

	int n=0;
	int warmaster = -1;

	while ( true )
	{
		if ( gObj[n].Type == OBJ_USER )
		{
			if ( gObj[n].Connected > PLAYER_LOGGED )
			{
				if ( gObj[n].Name[0] == lpNode->Names[0][0] )
				{
					if ( strcmp(gObj[n].Name, lpNode->Names[0]) == 0 )
					{
						warmaster = n;
						break;
					}
				}
			}
		}

		if ( n < g_ConfigRead.server.GetObjectMax()-1 )
		{
			n++;
		}
		else
		{
			break;
		}
	}

	if ( warmaster >= 1 )
	{
		this->GCGuildWarRequestResult(GuildName2, warmaster, type);
	}
}


struct PMSG_GUILDWARREQUEST_RESULT
{
	PBMSG_HEAD h;	// C1:60
	BYTE Result;	// 3
};

void GameProtocol::GCGuildWarRequestResult(LPSTR GuildName, int aIndex, int type)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		return;
	}

	if ( gObj[aIndex].m_IfState.use > 0 && gObj[aIndex].m_IfState.type != 12)
	{
		g_Log.AddC(TColor::Red, "[ANTI-HACK][Trade & War] (%s)(%s)",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	PMSG_GUILDWARREQUEST_RESULT pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x60, sizeof(pMsg));
	pMsg.Result = 3;

	if ( gObj[aIndex].m_PlayerData->GuildNumber < 1)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	_GUILD_INFO_STRUCT * lpMyGuild = gObj[aIndex].m_PlayerData->lpGuild;

	if ( !lpMyGuild )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if ( lpMyGuild->WarState == 1 || lpMyGuild->WarDeclareState == 1 )
	{
		pMsg.Result = 4;

		//Error on declaring war : %d %d %s
		g_Log.Add("Error on declaring war : %d %d %s", lpMyGuild->WarState,
			lpMyGuild->WarDeclareState, lpMyGuild->Name);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		return;
	}

	if ( g_ConfigRead.pk.bPkPenaltyDisable == FALSE && gObj[aIndex].m_PK_Level >= 6)
	{
		pMsg.Result = 4;

		g_Log.Add("Error on declaring war: GuildMaster Is Murderer 0x04 %s %s",
			lpMyGuild->Names[0], gObj[aIndex].Name);

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		return;
	}

	if ( strcmp(lpMyGuild->Names[0], gObj[aIndex].Name ) )
	{
		pMsg.Result = 5;

		// Error on declaring war : 0x05 %s %s
		g_Log.Add("Error on declaring war: 0x05 %s %s",
			lpMyGuild->Names[0], gObj[aIndex].Name);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		return;
	}

	char _guildname[MAX_GUILD_LEN+1];
	memset(_guildname, 0, sizeof(_guildname));
	memcpy(_guildname, GuildName, MAX_GUILD_LEN);

	if ( !strncmp(lpMyGuild->Name, GuildName, MAX_GUILD_LEN))
		return;

	_GUILD_INFO_STRUCT * lpNode = Guild.SearchGuild(_guildname);

	if ( lpNode )
	{
		if ( lpNode->WarState == 1 || lpNode->WarDeclareState == 1 )
		{
			pMsg.Result = 4;

			//Error on declaring war : %d %d %s
			g_Log.Add("Error on declaring war : %d %d %s", lpNode->WarState,
				lpNode->WarDeclareState, lpNode->Name);
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		if ( lpMyGuild->iGuildUnion != 0 && lpMyGuild->iGuildUnion == lpNode->iGuildUnion )
		{
			g_Log.Add("[U.System][Guildwar] Cannot declare guildwar between Same Union (%s / %d) <-> (%s / %d)",
				lpMyGuild->Name, lpMyGuild->iGuildUnion, lpNode->Name, lpMyGuild->iGuildUnion);

			return;
		}

		int n= g_ConfigRead.server.GetObjectStartUserIndex();	// #warning Change this 0 to ObjectStartUserIndex
		int warmaster=-1;

		while ( true )
		{
			if ( gObj[n].Type == OBJ_USER )
			{
				if ( gObj[n].Connected > PLAYER_LOGGED )
				{
					if ( gObj[n].Name[0] == lpNode->Names[0][0] )
					{
						if ( !strcmp(gObj[n].Name, lpNode->Names[0]))
						{
							if ( g_ConfigRead.pk.bPkPenaltyDisable == FALSE && gObj[n].m_PK_Level >= 6)
							{
								pMsg.Result = 4;

								g_Log.Add("Error on declaring war : Target GuildMaster Is Murderer 0x04 %s %s",
									lpMyGuild->Names[0], gObj[aIndex].Name);

								IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

								return;
							}

							warmaster = n;
							break;
						}
					}
				}
			}

			if ( n < g_ConfigRead.server.GetObjectMax()-1 )
				n++;
			else
				break;
		}
		
		if ( warmaster >= 1 )
		{
			if ( CC_MAP_RANGE(gObj[aIndex].MapNumber) || CC_MAP_RANGE(gObj[warmaster].MapNumber) )
			{
				GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,117), aIndex, 1);
				return;
			}

			if (gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL || gObj[warmaster].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
			{
				GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,575), aIndex, 1);
				return;
			}

			if ( (gObj[warmaster].m_Option&1) != 1 )
			{
				pMsg.Result = 4;
				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

				return;
			}

			pMsg.Result = 1;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			GCGuildWarRequestSend(lpMyGuild->Name, warmaster, type);
			lpMyGuild->WarDeclareState = 1;
			lpNode->WarDeclareState = 1;
			lpMyGuild->WarType = type;
			lpNode->WarType = type;

			// Declared guild war [%s][%s] sGuild:(%s) TargetGuild:(%s)
			g_Log.Add("Declared guild war [%s][%s] sGuild:[%s] TargetGuild:[%s]", gObj[aIndex].AccountID, gObj[aIndex].Name,
				lpMyGuild->Name, lpNode->Name);

			strcpy(lpMyGuild->TargetGuildName, lpNode->Name);
			strcpy(lpNode->TargetGuildName, lpMyGuild->Name);
			lpMyGuild->lpTargetGuildNode = lpNode;
			lpNode->lpTargetGuildNode = lpMyGuild;
		}
		else
		{
			pMsg.Result = 2;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

			//return;
		}
	}
	else
	{
		pMsg.Result = 0;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		return;
	}
}


struct PMSG_GUILDWARSEND
{
	PBMSG_HEAD h;	// C1:61
	char GuildName[8];	// 3
	BYTE Type;	// B
};

void GameProtocol::GCGuildWarRequestSend(LPSTR GuildName, int aIndex, int type) //GS-CS OK
{
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		PMSG_GUILDWARSEND pMsg;

		PHeadSetB((LPBYTE)&pMsg, 0x61, sizeof(pMsg));
		pMsg.Type = type;
		memcpy(pMsg.GuildName, GuildName, MAX_GUILD_LEN);

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		// (%s) guild declared guild war
		g_Log.Add("%s guild declared guild war", GuildName);
	}
}


struct PMSG_GUILDWAR_DECLARE
{
	PBMSG_HEAD h;	// C1:62
	char GuildName[8];	// 3
	BYTE Type;	// B
	BYTE TeamCode;	// C
};


void GameProtocol::GCGuildWarRequestSendRecv(PMSG_GUILDWARSEND_RESULT * lpMsg, int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		return;
	}

	if (gObj[aIndex].Connected != 3)
		return;

	PMSG_GUILDWAR_DECLARE pMsg;
	int count=0;
	int g_call=0;
	
	PHeadSetB((LPBYTE)&pMsg, 0x62, sizeof(pMsg));
	pMsg.Type = 0;
	
	_GUILD_INFO_STRUCT * lpMyNode = gObj[aIndex].m_PlayerData->lpGuild;

	if ( !lpMyNode )
	{
		PMSG_GUILDWARREQUEST_RESULT pResult;

		pResult.h.c = 0xC1;
		pResult.h.headcode = 0x60;
		pResult.h.size = sizeof(pResult);	// #error Change fro pResult
		pResult.Result = 0;

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpMyNode->lpTargetGuildNode && lpMsg->Result )
	{
		int iTarGetIndex = lpMyNode->lpTargetGuildNode->Index[0];

		if(!ObjectMaxRange(iTarGetIndex))
		{
			g_Log.Add("Object index out of range");
			return;
		}

		if ( BC_MAP_RANGE(gObj[iTarGetIndex].MapNumber) ||
			 CC_MAP_RANGE(gObj[iTarGetIndex].MapNumber) ||
			 DS_MAP_RANGE(gObj[iTarGetIndex].MapNumber) ||
			 DG_MAP_RANGE(gObj[iTarGetIndex].MapNumber) ||
			 (IT_MAP_RANGE(gObj[iTarGetIndex].MapNumber) || ITL_MAP_RANGE(gObj[iTarGetIndex].MapNumber)) ||
			 IMPERIAL_MAP_RANGE(gObj[iTarGetIndex].MapNumber) )
		{
			PMSG_NOTICE pNotice;

			TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[aIndex].m_iLangID, 117));

			IOCP.DataSend(aIndex, (LPBYTE)&pNotice, pNotice.h.size);

			lpMsg->Result = 0;
		}

		if (gObj[iTarGetIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
		{
			PMSG_NOTICE pNotice;

			TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[aIndex].m_iLangID, 575));

			IOCP.DataSend(aIndex, (LPBYTE)&pNotice, pNotice.h.size);

			lpMsg->Result = 0;
		}
	}

	pMsg.Type = lpMyNode->WarType;

	if ( lpMsg->Result == 0 )
	{
		if ( lpMyNode->lpTargetGuildNode )
		{
			if ( lpMyNode->lpTargetGuildNode->WarDeclareState == 1 )
			{
				lpMyNode->lpTargetGuildNode->WarDeclareState = 0;
				lpMyNode->WarDeclareState = 0;

				PMSG_GUILDWARREQUEST_RESULT pResult;

				PHeadSetB((LPBYTE)&pResult, 0x60, sizeof(pResult));
				pResult.Result = 6;

				if ( lpMyNode->lpTargetGuildNode->Index[0] >= 0 )
				{
					IOCP.DataSend(lpMyNode->lpTargetGuildNode->Index[0], (LPBYTE)&pResult, pResult.h.size);
				}
			}
		}
	}
	else //if ( lpMsg->Result == 1 )
	{
		if ( lpMyNode->WarDeclareState == 1 )
		{
			if ( lpMyNode->lpTargetGuildNode )
			{
				if (lpMyNode->lpTargetGuildNode->WarDeclareState == 1 )
				{
					PMSG_TELEPORT pTeleportMsg;

					if ( lpMyNode->WarType == 1 )
					{
						lpMyNode->BattleGroundIndex = gCheckBlankBattleGround();

						switch ( lpMyNode->BattleGroundIndex )
						{
							case 0xFF:
								lpMyNode->WarDeclareState = 0;
								lpMyNode->WarState = 0;
								lpMyNode->lpTargetGuildNode->WarDeclareState = 0;
								lpMyNode->lpTargetGuildNode->WarState = 0;

								PMSG_GUILDWARREQUEST_RESULT pResult;

								PHeadSetB((LPBYTE)&pResult, 0x60, sizeof(pResult));
								pResult.Result = 4;

								IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
								return;
						}
	
						pTeleportMsg.MoveNumber = 51;
						lpMyNode->lpTargetGuildNode->BattleGroundIndex = lpMyNode->BattleGroundIndex;

						if ( gBSGround[0]->m_BallIndex >= 0 )
							gObjMonsterRegen(&gObj[gBSGround[0]->m_BallIndex]);

						BattleSoccerGoalEnd(0);
						lpMyNode->PlayScore = 0;
						lpMyNode->lpTargetGuildNode->PlayScore = 0;
						gBattleGroundEnable(lpMyNode->BattleGroundIndex, TRUE);
						gSetBattleTeamMaster(lpMyNode->BattleGroundIndex, 0, lpMyNode->Name, lpMyNode);
						gSetBattleTeamMaster(lpMyNode->BattleGroundIndex, 1, lpMyNode->lpTargetGuildNode->Name, lpMyNode->lpTargetGuildNode);
					}
					
					lpMyNode->WarDeclareState = 2;
					lpMyNode->WarState = 1;
					lpMyNode->lpTargetGuildNode->WarDeclareState = 2;
					lpMyNode->lpTargetGuildNode->WarState = 1;
					lpMyNode->PlayScore = 0;
					lpMyNode->lpTargetGuildNode->PlayScore = 0;
					lpMyNode->BattleTeamCode = 0;
					lpMyNode->lpTargetGuildNode->BattleTeamCode = 1;
					memset(pMsg.GuildName, 0, sizeof(pMsg.GuildName));
					memcpy(pMsg.GuildName, lpMyNode->lpTargetGuildNode->Name, sizeof(pMsg.GuildName));
					pMsg.TeamCode = lpMyNode->BattleTeamCode;
					count = 0;

					for ( int n=0;n<MAX_USER_GUILD;n++)
					{
						if ( lpMyNode->Use[n] )
						{
							if ( lpMyNode->Index[n] >= 0 )
							{
								g_call = 0;

								if ( n > 0 )
								{
									if ( lpMyNode->WarType == 1 )
									{
										if ( gObj[lpMyNode->Index[0]].PartyNumber  >= 0 )
										{
											if ( gObj[lpMyNode->Index[0]].PartyNumber == gObj[lpMyNode->Index[n]].PartyNumber )
											{
												g_call = 1;
											}
										}
									}
									else 
									{
										g_call = 1;
									}
								}
								else if ( n== 0 )
								{
									g_call = 1;
								}

								if ( g_call )
								{
									IOCP.DataSend(lpMyNode->Index[n], (LPBYTE)&pMsg, pMsg.h.size);

									// Declared guild war against (%s)
									g_Log.Add("Declared guild war against %s", lpMyNode->Name);
									GCGuildWarScore(lpMyNode->Index[n]);
									int x = 60;

									if ( lpMyNode->WarType == 1 )
									{
										gObj[lpMyNode->Index[n]].IsInBattleGround = true;
										pTeleportMsg.MoveNumber = 51;

										if ( g_ConfigRead.pk.bPkPenaltyDisable || gObj[lpMyNode->Index[n]].m_PK_Level < 6 )
										{
											gObjTeleport(lpMyNode->Index[n], 6, x++, 153);
											count++;
										}
									}
								}
							}
						}
					}

					memset(pMsg.GuildName, 0, sizeof(pMsg.GuildName));
					memcpy(pMsg.GuildName, lpMyNode->Name, sizeof(pMsg.GuildName));

					pMsg.TeamCode = lpMyNode->lpTargetGuildNode->BattleTeamCode;
					count = 0;

					for (int n=0;n<MAX_USER_GUILD;n++)
					{
						if ( lpMyNode->lpTargetGuildNode->Use[n] )
						{
							if ( lpMyNode->lpTargetGuildNode->Index[n] >= 0 )
							{
								g_call = 0;

								if ( n > 0 )
								{
									if ( lpMyNode->WarType == 1 )
									{
										if ( gObj[lpMyNode->lpTargetGuildNode->Index[0]].PartyNumber  >= 0 )
										{
											if ( gObj[lpMyNode->lpTargetGuildNode->Index[0]].PartyNumber == gObj[lpMyNode->lpTargetGuildNode->Index[n]].PartyNumber )
											{
												g_call = 1;
											}
										}
									}
									else 
									{
										g_call = 1;
									}
								}
								else if ( n== 0 )
								{
									g_call = 1;
								}

								if ( g_call )
								{
									IOCP.DataSend(lpMyNode->lpTargetGuildNode->Index[n], (LPBYTE)&pMsg, pMsg.h.size);

									// Declared guild war against (%s)
									g_Log.Add("Declared guild war against %s", lpMyNode->lpTargetGuildNode->Name);
									GCGuildWarScore(lpMyNode->lpTargetGuildNode->Index[n]);
									int x = 59;

									if ( lpMyNode->lpTargetGuildNode->WarType == 1 )
									{

										if ( g_ConfigRead.pk.bPkPenaltyDisable != 0 || gObj[lpMyNode->lpTargetGuildNode->Index[n]].m_PK_Level < 6 )
										{
											gObj[lpMyNode->lpTargetGuildNode->Index[n]].IsInBattleGround = true;
											gObjTeleport(lpMyNode->lpTargetGuildNode->Index[n], 6, x++, 164);
											count++;
										}
									}
								}
							}
						}
					}

					cManager.BattleInfoSend(GetBattleTeamName(0,0),
											GetBattleTeamScore(0,0),
											GetBattleTeamName(0, 1),
											GetBattleTeamScore(0,1));

					if ( lpMyNode->WarType == 1 )
					{
						gObjAddMsgSendDelay(&gObj[aIndex], 5, aIndex, 10000, 0);
						GCServerMsgStringSendGuildLang(lpMyNode->lpTargetGuildNode, 1, 62);
						GCServerMsgStringSendGuildLang(lpMyNode, 1, 62);
					}
				}
			}
		}
	}
}



void GameProtocol::GCGuildWarDeclare(int aIndex, LPSTR _guildname)
{
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		PMSG_GUILDWAR_DECLARE pMsg;

		PHeadSetB((LPBYTE)&pMsg, 0x62, sizeof(pMsg));
		memcpy(pMsg.GuildName, _guildname, sizeof(pMsg.GuildName));

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}
}


struct PMSG_GUILDWAR_END
{
	PBMSG_HEAD h;	// C1:63
	BYTE Result;	// 3
	char GuildName[8];	// 4
};

void GameProtocol::GCGuildWarEnd(int aIndex, BYTE result, char* _guildname)
{
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		PMSG_GUILDWAR_END pMsg;

		PHeadSetB((LPBYTE)&pMsg, 0x63, sizeof(pMsg));
		pMsg.Result = result;
		memcpy(pMsg.GuildName, _guildname, sizeof(pMsg.GuildName));

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}
}


struct PMSG_GUILDSCORE
{
	PBMSG_HEAD h;	// C1:64
	BYTE Score1;	// 3
	BYTE Score2;	// 4
	BYTE Type;	// 5
};


void GameProtocol::GCGuildWarScore(int aIndex)
{
	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		if (gObj[aIndex].Type != OBJ_USER)
			return;

		if (gObj[aIndex].m_PlayerData->GuildNumber < 1)
			return;

		PMSG_GUILDSCORE pMsg;

		PHeadSetB((LPBYTE)&pMsg, 0x64, sizeof(pMsg));
		pMsg.Score1 = 0;
		pMsg.Score2 = 0;
		pMsg.Type = 0;

		if (gObj[aIndex].m_PlayerData->lpGuild != NULL)
		{
			pMsg.Score1 = gObj[aIndex].m_PlayerData->lpGuild->PlayScore;
			g_Log.Add("Score %s %d", gObj[aIndex].Name, gObj[aIndex].m_PlayerData->lpGuild->PlayScore);
		}

		if (gObj[aIndex].m_PlayerData->lpGuild->lpTargetGuildNode != NULL)
		{
			pMsg.Score2 = gObj[aIndex].m_PlayerData->lpGuild->lpTargetGuildNode->PlayScore;
			g_Log.Add("Target Score %s %d", gObj[aIndex].Name, gObj[aIndex].m_PlayerData->lpGuild->lpTargetGuildNode->PlayScore);
		}

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}
}	



void GameProtocol::CGWarehouseMoneyInOut(int aIndex, PMSG_WAREHOUSEMONEYINOUT* lpMsg)
{
	int money = 0;

	if ( !gObjIsConnected(aIndex))
	{
		g_Log.AddC(TColor::Red,  "error-L3 [%s][%d]", __FILE__, __LINE__);
		GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	money = lpMsg->Money;
	
	if ( lpObj->m_IfState.state == 0 )
	{
		GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
		return;
	}

	if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 6 )
	{
		GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
		g_Log.Add("[%s][%s] error-L1 : used not Warehouse",
			gObj[aIndex].AccountID, gObj[aIndex].Name);

		return;
	}

	switch ( lpMsg->Type )
	{
		case 0x00:
			if ( money <= 0 || money > MAX_WAREHOUSE_ZEN )
			{
				GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
				return;
			}

			if ( (lpObj->WarehouseMoney+money) > MAX_WAREHOUSE_ZEN )
			{
				GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
				return;
			}

			if ( money > lpObj->m_PlayerData->Money )
			{
				GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
				return;
			}

			lpObj->m_PlayerData->Money-=money;
			lpObj->WarehouseMoney+=money;
			break;
		case 0x01:
			{
				if ( bCanWarehouseLock == TRUE)
				{
					if ( lpObj->WarehouseLock == 1)
					{
						GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
						GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,155), lpObj->m_Index,1);
						return;
					}
				}

				if ( money <= 0 || money > MAX_WAREHOUSE_ZEN )
				{
					GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
					return;
				}
				
				if ( money > lpObj->WarehouseMoney )
				{
					GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
					return;
				}

				lpObj->WarehouseMoney -= money;
				lpObj->m_PlayerData->Money += money;
				int rZen = GetWarehouseUsedHowMuch(lpObj->Level, lpObj->WarehousePW);

				if ( (lpObj->m_PlayerData->Money-rZen) > 0 )
				{
					int oldmoney = lpObj->m_PlayerData->Money;
					lpObj->m_PlayerData->Money -= rZen;
					GCMoneySend(lpObj->m_Index, lpObj->m_PlayerData->Money);
					
					g_Log.Add("Get WareHouse Money(In Inventory) : %d - %d = %d",
						oldmoney, rZen, lpObj->m_PlayerData->Money);
				}
				else if ( (lpObj->WarehouseMoney-rZen) > 0 )
				{
					int oldmoney = lpObj->WarehouseMoney;
					lpObj->WarehouseMoney -= rZen;

					g_Log.Add("Get WareHouse Money(In WareHouse) : %d - %d = %d",
						oldmoney, rZen, lpObj->WarehouseMoney);

					GCWarehouseInventoryMoneySend(aIndex, 1, lpObj->m_PlayerData->Money, lpObj->WarehouseMoney);
				}
				else
				{
					lpObj->WarehouseMoney +=money;
					lpObj->m_PlayerData->Money -= money;
					GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
					char msg[255];

					wsprintf(msg, Lang.GetText(lpObj->m_iLangID,154), rZen);
					GCServerMsgStringSend(msg, lpObj->m_Index, 1);
					return;
				}
			}
			break;

		default:
			GCWarehouseInventoryMoneySend(aIndex, 0, 0, 0);
			return;
	}

	lpObj->WarehouseCount++;
	GCWarehouseInventoryMoneySend(aIndex, 1, lpObj->m_PlayerData->Money, lpObj->WarehouseMoney);
}

void GameProtocol::GCWarehouseInventoryMoneySend(int aIndex, BYTE result, int money, int wmoney)
{
	PMSG_MONEY pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_WAREHOUSE_MONEY, sizeof(pMsg));
	pMsg.Result = result;
	pMsg.iMoney = money;
	pMsg.wMoney = wmoney;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::CGWarehouseUseEnd(int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.AddC(TColor::Red,  "error-L3 [%s][%d]", __FILE__, __LINE__);
		return;
	}

	
	LPOBJ lpObj = &gObj[aIndex];

	// S22 - dump CGWarehouseUseEnd 1405F0D60: the 9.5 C1 82 close notice is gone (Check_SameSerialItem comes first)
	bool bCheck = false;
	Check_SameSerialItem(aIndex, 2, bCheck);

	if( lpObj->m_btOpenWarehouse == FALSE )
	{
		AntiHackLog->Output("[%s][%s] Attempt Multi-Ware dupe", lpObj->AccountID,lpObj->Name);
		return;
	}

	gObjItemTextSave(lpObj);
	GDSetWarehouseList(aIndex, TRUE);
	GDUserItemSave(lpObj);
	g_WingCoreSystem.GDReqSaveWingCoreInfo(aIndex);
	g_PentagramSystem.DBREQ_SetPentagramJewel(aIndex, 0);
	g_PentagramSystem.DBREQ_SetPentagramJewel(aIndex, 1);
}



struct PMSG_WAREHOUSESTATE
{
	PBMSG_HEAD h;	// C1:83
	BYTE State;	// 3
};


void GameProtocol::GCWarehouseStateSend(int aIndex, BYTE state)
{
	PMSG_WAREHOUSESTATE pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_WAREHOUSE_STATE, sizeof(pMsg));
	pMsg.State = state;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::GCWarehouseRecivePassword(int aIndex, PMSG_WAREHOUSEPASSSEND* lpMsg)
{
	if ( bCanWarehouseLock == FALSE )
		return;

	int pw = lpMsg->Pass;

	switch ( lpMsg->Type )
	{
		case 0x00:
			if ( gObj[aIndex].WarehouseLock )
			{
				if ( gObj[aIndex].WarehousePW == pw )
				{
					gObj[aIndex].WarehouseLock = FALSE;
					GCWarehouseStateSend(aIndex, 0x0C);
				}
				else
				{
					GCWarehouseStateSend(aIndex, 0x0A);
				}
			}
			break;
		case 0x01:
			if ( !gObj[aIndex].WarehouseLock || gObj[aIndex].WarehouseLock == 0xFF )
			{
				char szJoomin[21];

				memset(szJoomin, 0, sizeof(szJoomin));
				memcpy(szJoomin, lpMsg->LastJoominNumber, sizeof(lpMsg->LastJoominNumber));

				if ( gObjPasswordCheck(aIndex, szJoomin) == FALSE )
				{
					GCWarehouseStateSend(aIndex, 0x0D);
					return;
				}

				gObj[aIndex].WarehousePW = pw;
				gObj[aIndex].WarehouseLock = FALSE;
				GCWarehouseStateSend(aIndex, 0x0C);
			}
			else
			{
				GCWarehouseStateSend(aIndex, 0x0B);
			}
			break;
		case 0x02:
			{
				char szJoomin[21];

				memset(szJoomin, 0, sizeof(szJoomin));
				memcpy(szJoomin, lpMsg->LastJoominNumber, sizeof(lpMsg->LastJoominNumber));

				pw = atoi(szJoomin);

				if ( gObjPasswordCheck(aIndex, szJoomin) == FALSE )
				{
					GCWarehouseStateSend(aIndex, 0x0D);
					return;
				}

				gObj[aIndex].WarehouseLock = FALSE;
				gObj[aIndex].WarehousePW = 0;
				GCWarehouseStateSend(aIndex, gObj[aIndex].WarehouseLock);
			}
			break;
	}
}	



void GameProtocol::GCUserChaosBoxSend(LPOBJ lpObj, int iChaosBoxType)
{
	if ( iChaosBoxType == 1  )
	{
		if ( lpObj->m_IfState.type != 13 )
		{
			return;
		}

		if ( lpObj->m_IfState.type == 13 && lpObj->m_IfState.state == 1 )
		{
			return;
		}
	}
	else 
	{
		if ( lpObj->m_IfState.type != 7 )
		{
			return;
		}

		if ( lpObj->m_IfState.type == 7 && lpObj->m_IfState.state == 1 )
		{
			return;
		}
	}

	// S22 C2:31 uses a 7-byte header (PMSG_SHOP_ITEM_LIST), confirmed in main.exe 1.21.28.0 VA 0x0104ED8D (Offset = 7)
	PMSG_SHOP_ITEM_LIST pMsg = {};
	static_assert(sizeof(PMSG_SHOP_ITEM_LIST) == 7, "ChaosBox list header size");
	BYTE SendByte[sizeof(PMSG_SHOP_ITEM_LIST) + CHAOS_BOX_SIZE * (1 + MAX_ITEM_INFO)] = {};
	int lOfs = sizeof(pMsg);
	PHeadSetW((LPBYTE)&pMsg, 0x31, 0);
	pMsg.btCount = 0;
	pMsg.btTab = 0;

	if ( iChaosBoxType == 1 )
	{
		pMsg.btType = 5;
	}
	else
	{
		pMsg.btType = 3;
	}

	for ( int n=0;n<CHAOS_BOX_SIZE;n++)
	{
		if ( lpObj->pChaosBox[n].IsItem() == TRUE )
		{
			SendByte[lOfs] = n;
			lOfs++;
			ItemByteConvert(&SendByte[lOfs], lpObj->pChaosBox[n] );
			lOfs += MAX_ITEM_INFO;
			pMsg.btCount++;
		}
	}

	pMsg.h.sizeH = SET_NUMBERH(lOfs);
	pMsg.h.sizeL = SET_NUMBERL(lOfs);
	memcpy(SendByte, &pMsg, sizeof(pMsg));

	IOCP.DataSend(lpObj->m_Index, SendByte, lOfs);
}



// dump 1405F1460: the checks run in virtualized code, the dispatch is native (1405F1987). A mix ID of MasteryItemMix.xml (g_MixSystem
// +0x1B5E0) becomes 78 (Mix_MasteryItem with the ID); every mix advances the anniversary objective 4 with the mix ID, then the switch
// on the ID: MixCount != 1 runs the mass mix of the mixes that have one
void GameProtocol::CGChaosBoxItemMixButtonClick(PMSG_CHAOSMIX* aRecv, int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false )
	{
		return;
	}

	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.AddC(TColor::Red,  "error-L3 [%s][%d]", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	PMSG_CHAOSMIXRESULT pMsg;
	PHeadSetB((LPBYTE)&pMsg.h, S2C_CHAOS_MIX_RESULT, sizeof(PMSG_CHAOSMIXRESULT));
	pMsg.Result = CB_ERROR;

	if ( lpObj->ChaosLock == TRUE )
	{
		g_Log.Add("[%s][%s] Already Used Chaos",
			lpObj->AccountID, lpObj->Name);

		GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,11), lpObj->m_Index, 1);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if ( lpObj->m_PlayerData->m_bSecurityCheck == false )
	{
		g_Log.AddC(TColor::Red,  "[SECURITY LOCK] WARNING: (%s)(%s) ILLEGAL USE CHAOSBOX WITH SECURITY LOCK ON", lpObj->AccountID, lpObj->Name);
		return;
	}

	if ( lpObj->m_PlayerData->m_bPStoreOpen == true )
	{
		g_Log.Add("[%s][%s] is Already Opening PShop, ChaosBox Failed",
			lpObj->AccountID, lpObj->Name);

		GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,112), lpObj->m_Index, 1);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if ( lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveReq_2 == true || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_State == 32 )
	{
		g_Log.Add("[CGChaosBoxItemMixButtonClick] MapServerMove User. Can't ChaosMix. return!! [%s], IP [%s] ",
			lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if ( lpObj->m_IfState.use == 0 || lpObj->m_IfState.type != 7 )	// virtualized check (emulated: use 1, type 7)
	{
		g_Log.Add("[CGChaosBoxItemMixButtonClick] Not in ChaosBox IfState. Can't ChaosMix. return!! [%s], IP [%s] ",
			lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	int iMixType = aRecv->MixID;
	int iMasteryMixID = 0;

	if ( g_MixSystem.FindMasteryItemMix(iMixType) != NULL )
	{
		iMasteryMixID = iMixType;
		iMixType = CHAOS_TYPE_MASTERY_ITEM;
	}

	g_AnniversaryEvent.AddProgress(aIndex, -1, ANNIVERSARY_OBJ_CHAOS_MIX, iMixType);	// dump 1405F19B4

	lpObj->bIsChaosMixCompleted = true;

	bool bMulti = aRecv->MixCount != 1;

	switch ( iMixType )
	{
		case CHAOS_TYPE_DEVILSQUARE:
			if (bMulti == false)
				g_MixSystem.DevilSquareItemChaosMix(lpObj);
			else
				g_MixSystem.DevilSquareItemChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_DINORANT:
			if (bMulti == false)
				g_MixSystem.PegasiaChaosMix(lpObj);
			else
				g_MixSystem.PegasiaChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_FRUIT:
			if (bMulti == false)
				g_MixSystem.CircleChaosMix(lpObj);
			else
				g_MixSystem.CircleChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_BLOODCASTLE:
			if (bMulti == false)
				g_MixSystem.BloodCastleItemChaosMix(lpObj);
			else
				g_MixSystem.BloodCastleItemChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_SETITEM:
			g_MixSystem.SetItemChaosMix(lpObj);
			break;
		case CHAOS_TYPE_DARKHORSE:
			g_MixSystem.DarkHorseChaosMix(lpObj);
			break;
		case CHAOS_TYPE_DARKSPIRIT:
			g_MixSystem.DarkSpiritChaosMix(lpObj);
			break;
		case CHAOS_TYPE_BLESS_POTION:
			if (bMulti == false)
				g_MixSystem.BlessPotionChaosMix(lpObj);
			else
				g_MixSystem.BlessPotionChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_SOUL_POTION:
			if (bMulti == false)
				g_MixSystem.SoulPotionChaosMix(lpObj);
			else
				g_MixSystem.SoulPotionChaosMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_LIFE_STONE:
			g_MixSystem.LifeStoneChaosMix(lpObj);
			break;
		case CHAOS_TYPE_CASTLE_SPECIAL_ITEM_MIX:
			g_MixSystem.CastleSpecialItemMix(lpObj);
			break;
		case CHAOS_TYPE_HT_BOX:
			g_MixSystem.HiddenTreasureBoxItemMix(lpObj);
			break;
		case CHAOS_TYPE_FENRIR_01:
			g_MixSystem.Fenrir_01Level_Mix(lpObj);
			break;
		case CHAOS_TYPE_FENRIR_02:
			g_MixSystem.Fenrir_02Level_Mix(lpObj);
			break;
		case CHAOS_TYPE_FENRIR_03:
			g_MixSystem.Fenrir_03Level_Mix(lpObj);
			break;
		case CHAOS_TYPE_FENRIR_04:
			g_MixSystem.Fenrir_04Upgrade_Mix(lpObj);
			break;
		case CHAOS_TYPE_SHIELD_POTION_LV1:
			if (bMulti == false)
				g_MixSystem.ShieldPotionLv1_Mix(lpObj);
			else
				g_MixSystem.ShieldPotion_Mix_Multi(lpObj, aRecv->MixCount, iMixType);
			break;
		case CHAOS_TYPE_SHIELD_POTION_LV2:
			if (bMulti == false)
				g_MixSystem.ShieldPotionLv2_Mix(lpObj);
			else
				g_MixSystem.ShieldPotion_Mix_Multi(lpObj, aRecv->MixCount, iMixType);
			break;
		case CHAOS_TYPE_SHIELD_POTION_LV3:
			if (bMulti == false)
				g_MixSystem.ShieldPotionLv3_Mix(lpObj);
			else
				g_MixSystem.ShieldPotion_Mix_Multi(lpObj, aRecv->MixCount, iMixType);
			break;
		case CHAOS_TYPE_JEWELOFHARMONY_PURITY:
			if (bMulti == false)
				g_kJewelOfHarmonySystem.PurityJewelOfHarmony(lpObj);
			else
				g_kJewelOfHarmonySystem.PurityJewelOfHarmony_MultiMix(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_JEWELOFHARMONY_MIX_SMELTINGITEM:
			if (bMulti == false)
				g_kJewelOfHarmonySystem.MakeSmeltingStoneItem(lpObj);
			else
				g_kJewelOfHarmonySystem.MakeSmeltingStoneItem_MultiMix(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_JEWELOFHARMONY_RESTORE_ITEM:
			if (bMulti == false)
				g_kJewelOfHarmonySystem.RestoreStrengthenItem(lpObj);
			else
				g_kJewelOfHarmonySystem.RestoreStrengthenItem_MultiMix(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_380_OPTIONITEM:
			g_kItemSystemFor380.ChaosMix380ItemOption(lpObj);
			break;
		case CHAOS_TYPE_SCROLL_OF_BLOOD:
			g_MixSystem.IllusionTempleItemChaosMix(lpObj);
			break;
		case CHAOS_TYPE_LOTTERY_MIX:
			g_MixSystem.LotteryItemMix(lpObj);
			break;
		case CHAOS_TYPE_BLOSSOM_MIX:
			g_MixSystem.CherryBlossomMix(lpObj);
			break;
		case CHAOS_TYPE_SECROMICON:
			g_MixSystem.SecromiconMix(lpObj);
			break;
		case CHAOS_TYPE_PREMIUM_BOX:
			if (bMulti == false)
				g_MixSystem.PremiumBoxMix(lpObj);
			else
				g_MixSystem.PremiumBoxMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_SUMMONS_MIX:
			g_MixSystem.SummonsMix(lpObj);
			break;
		case CHAOS_TYPE_LUCKY_ITEM_EXCHANGE:
			g_LuckyItemManager.LuckyItemTicketExchange(lpObj);
			break;
		case CHAOS_TYPE_LUCKY_ITEM_SMELTING:
			g_LuckyItemManager.LuckyItemSmelting(lpObj);
			break;
		case CHAOS_TYPE_SOCKETWEAPON:
			g_MixSystem.ItemRefineMix(lpObj);
			break;
		case CHAOS_TYPE_ARCABATTLE_BOOTYMIX:
			g_ArcaBattle.BootyExchange(lpObj);
			break;
		case CHAOS_TYPE_ARCABATTLE_SIGNOFLORD:
			g_ArcaBattle.CGReqMarkRegButtonClick(lpObj);
			break;
		case CHAOS_TYPE_MAPLE_LEAF:
			g_MixSystem.MapleLeafMix(lpObj);
			break;
		case CHAOS_TYPE_DSF_REWARD:
			g_MixSystem.DSFRewardMix(lpObj);
			break;
		case CHAOS_TYPE_MASTERY_SET_INGREDIENT:
			g_MixSystem.MasterySetIngredientMix(lpObj);
			break;
		case CHAOS_TYPE_MASTERY_ITEM:
			g_MixSystem.MasteryItemMix(lpObj, iMasteryMixID);
			break;
		case CHAOS_TYPE_ARCHANGEL_HAMMER:
			g_ArchangelWeapon.HammerMix(lpObj);
			break;
		case CHAOS_TYPE_ARCHANGEL_WEAPON:
			g_ArchangelWeapon.WeaponMix(lpObj);
			break;
		case CHAOS_TYPE_SPELL_STONE:
			if (bMulti == false)
				g_MixSystem.SpellStoneMix(lpObj);
			else
				g_MixSystem.SpellStoneMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_EARRING:
			if (bMulti == false)
				g_MixSystem.EarringItemMix(lpObj);
			else
				g_MixSystem.EarringItemMix_Multi(lpObj, aRecv->MixCount);
			break;
		case CHAOS_TYPE_ARTIFACT:
			g_MixSystem.ArtifactItemMix(lpObj, (bMulti == false) ? 1 : aRecv->MixCount);
			break;
		case CHAOS_TYPE_GOLD_GLORY_BOX:
			g_MixSystem.GloryBoxMix(lpObj, (bMulti == false) ? 1 : aRecv->MixCount, true);
			break;
		case CHAOS_TYPE_SILVER_GLORY_BOX:
			g_MixSystem.GloryBoxMix(lpObj, (bMulti == false) ? 1 : aRecv->MixCount, false);
			break;
		default:
			g_Log.Add("[%s][%s] Undefined chaosmix type detect %d",
				lpObj->AccountID, lpObj->Name, iMixType);
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			break;
	}
}



void GameProtocol::CGChaosBoxUseEnd(int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.AddC(TColor::Red,  "error-L3 [%s][%d]", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	// dump 1405F23C0: no answer (C1 87 is the decomposition answer in S22); the chaos box (7), the interface 21 and 22 are closed
	if ( lpObj->m_IfState.use == 0 )
	{
		return;
	}

	if ( lpObj->m_IfState.type == 7 || lpObj->m_IfState.type == 21 )
	{
		g_MixSystem.ChaosBoxInit(lpObj);
		gObjInventoryCommit(lpObj->m_Index);
		lpObj->bIsChaosMixCompleted = false;
		lpObj->m_bIsCastleNPCUpgradeCompleted = false;
	}
	else if ( lpObj->m_IfState.type != 22 )
	{
		return;
	}

	gObjSetIfState(lpObj->m_Index, 0, 0, 0, "GameProtocol::CGChaosBoxUseEnd");
	g_Log.Add("[%s][%s] Close Chaos Box", lpObj->AccountID, lpObj->Name);
}





// S22 IGC.GameServer_R_dump.exe sub_1405F29B0: LastMove gate1405F2AEB..1405F2AFC and store1405F2C33 use QWORD milliseconds.
// Local integration retains the remaining SDK packet/security flow; this clock update does not certify the whole receiver.
void GameProtocol::PMoveProc(PMSG_MOVE* lpMove, int aIndex)
{
	if (!ObjectMaxRange(aIndex))
	{
		g_Log.Add("error-L3 : move protocol index error %s %d", __FILE__, __LINE__);
		return;
	}

	PMSG_RECVMOVE pMove;
	short n;
	short pathtable;
	short ax;
	short ay;
	int sx;
	int sy;
	int tick = GetTickCount();
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Connected != PLAYER_PLAYING)
	{
		return; // for reconnect incase player is using MuBot
	}
	if (MAX_MAP_RANGE(lpObj->MapNumber) == FALSE)
	{
		return;
	}

	if (lpObj->Type == OBJ_USER && lpObj->m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false)
	{
		gObjSetPosition(aIndex, lpObj->X, lpObj->Y);
		return;
	}

	if (lpObj->RegenOk > 0)
	{
		return;
	}

	if (lpObj->m_bMapSvrMoveReq == true)
	{
		return;
	}

	if (lpObj->m_bMapSvrMoveReq_2 == true)
	{
		return;
	}

	if (lpObj->m_SkillInfo.LordSummonTime)
	{
		lpObj->m_SkillInfo.LordSummonTime = 0;
		char msg[255];
		wsprintf(msg, Lang.GetText(lpObj->m_iLangID, 146));
		GCServerMsgStringSend(msg, lpObj->m_Index, 1);
	}

	if ((GetTickCount64() - lpObj->m_LastMoveTime) < 100)
	{
		return;
	}

	if (lpObj->Teleport)
	{
		return;
	}

	if (gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_STONE) || gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_STUN) || gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_SLEEP) || gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_FREEZE_2) || gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_EARTH_BINDS))
	{
		gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
		return;
	}

	if (g_ConfigRead.antihack.EnableMoveTileCheck == true && lpObj->Type == OBJ_USER && gObjCheckMoveArea(aIndex, lpMove->X, lpMove->Y, 15) == false)
	{
		gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
		g_Log.Add("[ANTI-HACK] (%s)(%s) Distance is over 15 tiles.", lpObj->AccountID, lpObj->Name);
		return;
	}

	lpObj->m_LastMoveTime = GetTickCount64();
	lpObj->m_Rest = 0;
	lpObj->PathCur = 0;
	lpObj->Dir = lpMove->Path[0] >> 4;
	lpObj->PathCount = lpMove->Path[0] & 0x0F;

	if (lpObj->PathCount > 15)
	{
		g_Log.Add("error-L3 : Path Count error %d id:%s %s %d",
				  lpObj->PathCount, lpObj->AccountID, __FILE__, __LINE__);
		return;
	}

	for (n = 0; n < 15; n++)
	{
		lpObj->PathX[n] = 0;
		lpObj->PathY[n] = 0;
		lpObj->PathOri[n] = 0;
	}

	sx = lpMove->X;
	sy = lpMove->Y;

	/*
	if ( gObjCheckXYMapTile(lpObj, 1) == TRUE )
	{
		lpObj->PathCount = 0;
		lpObj->PathCur = 0;
		lpObj->PathStartEnd = 0;
		gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
		return;
	}*/

	lpObj->PathX[0] = lpMove->X;
	ax = lpObj->PathX[0];
	lpObj->PathY[0] = lpMove->Y;
	ay = lpObj->PathY[0];
	lpObj->PathDir[0] = lpObj->Dir;
	lpObj->PathStartEnd = 1;

	if (lpObj->PathCount > 0)
	{
		lpObj->PathCur = 1;
		lpObj->PathCount++;
	}

	for (n = 1; n < lpObj->PathCount; n++)
	{
		if ((n % 2) == 1)
		{
			pathtable = lpMove->Path[(n + 1) / 2] >> 4;
		}
		else
		{
			pathtable = lpMove->Path[(n + 1) / 2] & 0x0F;
		}

		ax += RoadPathTable[pathtable * 2];
		ay += RoadPathTable[pathtable * 2 + 1];

		lpObj->PathOri[n - 1] = pathtable;
		lpObj->PathDir[n] = pathtable;
		lpObj->PathX[n] = ax;
		lpObj->PathY[n] = ay;
	}

	if (lpObj->PathCount > 0)
	{
		int nextX;
		int nextY;
		BYTE mapnumber;
		BYTE attr;
		nextX = lpObj->PathX[1];
		nextY = lpObj->PathY[1];
		mapnumber = lpObj->MapNumber;
		attr = MapC[mapnumber].GetAttr(nextX, nextY);

		if ((((BYTE)attr & (BYTE)4) == (BYTE)4) || (((BYTE)attr & (BYTE)8) == (BYTE)8))
		{
			for (n = 0; n < 15; n++)
			{
				lpObj->PathX[n] = 0;
				lpObj->PathY[n] = 0;
				lpObj->PathOri[n] = 0;
			}

			lpObj->PathCount = 0;
			lpObj->PathCur = 0;
			lpObj->PathStartEnd = 0;
			gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
			return;
		}
	}

	lpObj->TX = (BYTE)ax;
	lpObj->TY = (BYTE)ay;

	if (lpObj->Type == OBJ_USER && IMPERIAL_MAP_RANGE(lpObj->MapNumber))
	{
		int iCX = lpObj->X;
		int iCY = lpObj->Y;
		BOOL bSetStand = FALSE;
		WORD wMapAttr = 0;

		for (int iCOUNT = 0; iCOUNT < 256; iCOUNT++)
		{
			if (iCX > lpObj->TX)
			{
				iCX--;
			}
			if (iCX < lpObj->TX)
			{
				iCX++;
			}
			if (iCY > lpObj->TY)
			{
				iCY--;
			}
			if (iCY < lpObj->TY)
			{
				iCY++;
			}

			wMapAttr = MapC[lpObj->MapNumber].GetAttr(iCX, iCY);

			if (wMapAttr & 0x10)
			{
				bSetStand = TRUE;
				break;
			}

			if (iCX == lpObj->TX && iCY == lpObj->TY)
			{
				break;
			}
		}

		// original defect (dump 1405F2E4E..1405F2ED5): the stand check was inside the loop after the break, so the dump compiled
		// it away and a wall (attribute 0x10) on the way never stopped the walk in Imperial Guardian; checked after the loop as in
		// the castle siege block below
		if (bSetStand == TRUE)
		{
			lpObj->m_Rest = 1;
			lpObj->PathCur = 0;
			lpObj->PathCount = 0;
			lpObj->PathStartEnd = 0;
			gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);

			PMSG_ACTIONRESULT pActionResult;

			PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
			pActionResult.NumberH = SET_NUMBERH(aIndex);
			pActionResult.NumberL = SET_NUMBERL(aIndex);
			pActionResult.ActionNumber = 0x7A;
			pActionResult.Dir = lpObj->Dir;
			pActionResult.TargetNumberH = 0;
			pActionResult.TargetNumberL = 0;

			IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pActionResult, sizeof(pActionResult));
			return;
		}
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (lpObj->Type == OBJ_USER)
		{
			int nextX = lpObj->X;
			int nextY = lpObj->Y;
			int iResult = 0; // should be BOOL
			WORD attr = 0;

			for (int i = 0; i < 256; i++)
			{
				if (nextX > lpObj->TX)
				{
					nextX -= 1;
				}

				if (nextX < lpObj->TX)
				{
					nextX += 1;
				}

				if (nextY > lpObj->TY)
				{
					nextY -= 1;
				}

				if (nextY < lpObj->TY)
				{
					nextY += 1;
				}

				attr = MapC[lpObj->MapNumber].GetAttr(nextX, nextY);

				if ((attr & 16) == 16)
				{
					iResult = 1;
					break;
				}

				if (nextX == lpObj->TX)
				{
					if (nextY == lpObj->TY)
					{
						break;
					}
				}
			}

			if (iResult == 1)
			{
				lpObj->m_Rest = 1;
				lpObj->PathCur = 0;
				lpObj->PathCount = 0;
				lpObj->PathStartEnd = 0;

				gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);

				PMSG_ACTIONRESULT pActionResult;

				PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
				pActionResult.NumberH = SET_NUMBERH(aIndex);
				pActionResult.NumberL = SET_NUMBERL(aIndex);
				pActionResult.ActionNumber = 0x7A;
				pActionResult.Dir = lpObj->Dir;
				pActionResult.TargetNumberH = 0;
				pActionResult.TargetNumberL = 0;

				IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pActionResult, sizeof(pActionResult));
				return;
			}
		}
	}

	if (BC_MAP_RANGE(lpObj->MapNumber) && lpObj->Type == OBJ_USER)
	{
		int iBridgeIndex = g_BloodCastle.GetBridgeIndex(lpObj->MapNumber);
		switch (g_BloodCastle.GetCurrentState(iBridgeIndex))
		{
			case 0x01:
				if (lpObj->TY > 15)
				{
					lpObj->m_Rest = 1;
					lpObj->PathCur = 0;
					lpObj->PathCount = 0;
					lpObj->PathStartEnd = 0;
					gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);

					PMSG_ACTIONRESULT pActionResult;

					PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
					pActionResult.NumberH = SET_NUMBERH(aIndex);
					pActionResult.NumberL = SET_NUMBERL(aIndex);
					pActionResult.ActionNumber = 0x7A;
					pActionResult.Dir = lpObj->Dir;
					pActionResult.TargetNumberH = 0;
					pActionResult.TargetNumberL = 0;

					IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pActionResult, sizeof(pActionResult));
					return;
				}
				break;
			case 0x02:
				if (lpObj->Y > 17 && g_BloodCastle.CheckPlayStart(iBridgeIndex) == false)
				{
					gObjMoveGate(lpObj->m_Index, iBridgeIndex + 66);
					return;
				}

				if (lpObj->TY > 15 && g_BloodCastle.CheckPlayStart(iBridgeIndex) == false)
				{
					lpObj->m_Rest = 1;
					lpObj->PathCur = 0;
					lpObj->PathCount = 0;
					lpObj->PathStartEnd = 0;
					gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);

					PMSG_ACTIONRESULT pActionResult;

					PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
					pActionResult.NumberH = SET_NUMBERH(aIndex);
					pActionResult.NumberL = SET_NUMBERL(aIndex);
					pActionResult.ActionNumber = 0x7A;
					pActionResult.Dir = lpObj->Dir;
					pActionResult.TargetNumberH = 0;
					pActionResult.TargetNumberL = 0;

					IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pActionResult, sizeof(pActionResult));
					return;
				}

				if (lpObj->TY > 76 && g_BloodCastle.CheckCastleDoorLive(iBridgeIndex) == true)
				{
					lpObj->m_Rest = 1;
					lpObj->PathCur = 0;
					lpObj->PathCount = 0;
					lpObj->PathStartEnd = 0;
					gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);

					PMSG_ACTIONRESULT pActionResult;

					PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
					pActionResult.NumberH = SET_NUMBERH(aIndex);
					pActionResult.NumberL = SET_NUMBERL(aIndex);
					pActionResult.ActionNumber = 0x7A;
					pActionResult.Dir = lpObj->Dir;
					pActionResult.TargetNumberH = 0;
					pActionResult.TargetNumberL = 0;

					IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pActionResult, sizeof(pActionResult));
					return;
				}
				break;
		}
	}

	PHeadSetB((LPBYTE)&pMove, S2C_MOVE, sizeof(pMove));
	pMove.NumberH = SET_NUMBERH(aIndex);
	pMove.NumberL = SET_NUMBERL(aIndex);
	pMove.X = ax;
	pMove.Y = ay;
	pMove.Path = lpObj->Dir << 4;

	if (lpObj->Type == OBJ_USER)
	{
		if (lpObj->m_byCCF_CanEnter == 0xFF)
		{
			lpObj->m_byCCF_CanEnter = 0;

			if (lpObj->m_bCCF_UI_Using == TRUE)
			{
				lpObj->m_bCCF_UI_Using = FALSE;
			}
		}

		if (g_ConfigRead.server.GetServerType() == SERVER_MARKET)
		{
			if (ITL_MAP_RANGE(lpObj->MapNumber))
			{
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
		}

		if (lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 3) // dump 1405F3271
		{
			lpObj->TargetNpcNumber = -1;
			gObjSetIfState(lpObj->m_Index, 0, 0, 0, "GameProtocol::PMoveProc");
		}

		if (!gObjPositionCheck(lpObj))
		{
			lpObj->PathCur = 0;
			lpObj->PathCount = 0;
			ax = lpObj->X;
			ay = lpObj->Y;
			lpObj->TX = (BYTE)ax;
			lpObj->TY = (BYTE)ay;
			pMove.X = ax;
			pMove.Y = ay;
		}

		IOCP.DataSend(aIndex, (LPBYTE)&pMove, pMove.h.size);
	}

	if (g_ConfigRead.data.common.PathSystem == true) // dump 1405F3301: the whole path (FA:5A) to the viewport
	{
		gObjPathSendFrom(lpObj, 0, -1);
	}

	int MVL = MAX_VIEWPORT;

	if (lpObj->Type == OBJ_MONSTER)
	{
		MVL = MaxViewportMonster;
	}

	for (n = 0; n < MVL; n++)
	{
		if (lpObj->VpPlayer2[n].state == TRUE)
		{
			int number = lpObj->VpPlayer2[n].number;

			// Local boundary validation: native1405F3364 rejects negatives but omits the upper bound.
			if (ObjectMaxRange(number) == TRUE)
			{
				LPOBJ lpTarget = &gObj[number];

				if (lpTarget->Connected > PLAYER_CONNECTED)
				{
					if (lpTarget->Live)
					{
						if (lpTarget->Type == OBJ_USER)
						{
							IOCP.DataSend(number, (LPBYTE)&pMove, pMove.h.size);
						}
					}
				}
				else
				{
					lpObj->VpPlayer2[n].number = -1;
					lpObj->VpPlayer2[n].state = 0;
					lpObj->VPCount2--;
				}
			}
		}
	}

	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(lpObj->TX, lpObj->TY);
	lpObj->m_OldX = lpObj->TX;
	lpObj->m_OldY = lpObj->TY;
	lpObj->X = sx;
	lpObj->Y = sy;
	lpObj->m_ViewState = 0;

	if (lpObj->Type == OBJ_USER)
	{
		g_MuHelperPlus.UserPositionSet(lpObj->m_Index, lpObj->MapNumber, lpObj->X, lpObj->Y);
		g_IceWindValley.UserMove(lpObj);
	}

	if (lpObj->Type == OBJ_USER) // Recv Check
	{
		if (rand() % 5 == 0)
		{
			this->GCSendRecvCheck(lpObj->m_Index);
		}
	}
}



// S22 (dump 1405F3680): bFromClient only for the client C1:D4 (ProtocolCore 1405CAD23), the internal moves (gObjSetPosition, back
// springs, jumps) skip that part: PacketCheckTime, AntiHack.ini EnablePositionCheck and for a player the target tile (a safe zone or
// the attributes 0x1C, 0x1E with SkillSettings.ini RushSkillsCheckTargetPosition, put him back where he was); out of a rush skill
// (CheckRushPosition 1406A2D10) the position waits for the attack of one (CGMagicAttack 1405F48AF / CGDurationMagicRecv 1405F852E).
// Then the Ferea boss zone border and the walk check position
void GameProtocol::RecvPositionSetProc(PMSG_POSISTION_SET * lpMove, int aIndex, bool bFromClient)
{
	short n;

	if (  ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("error : move protocol index error %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Teleport != 0 )	// dump 1405F36DA: before anything
	{
		return;
	}

	if ( MAX_MAP_RANGE(lpObj->MapNumber) == FALSE )	// not in the dump, MapC below
	{
		return;
	}

	if ( bFromClient == true )
	{
		if ( this->PacketCheckTime(aIndex) == FALSE )
		{
			return;
		}

		if ( g_ConfigRead.antihack.EnablePositionCheck == true && gObjCheckMoveArea(aIndex, lpMove->X, lpMove->Y, 7) == false )
		{
			gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
			g_Log.AddC(TColor::Red, "[ANTI-HACK] (%s)(%s) Distance is over 7 tiles.", lpObj->AccountID, lpObj->Name);
			return;
		}

		if ( lpObj->Type == OBJ_USER )
		{
			BYTE btAttr = MapC[lpObj->MapNumber].GetAttr(lpMove->X, lpMove->Y);
			BYTE btBlock = (gObjUseSkill.m_SkillData.RushSkillsCheckTargetPosition == true) ? 0x1E : 0x1C;	// 1405F37A6

			if ( (btAttr & 1) != 0 || (btAttr & btBlock) != 0 )
			{
				gObjSetPosition(lpObj->m_Index, lpObj->X, lpObj->Y);
				return;
			}

			if ( gObjUseSkill.CheckRushPosition(aIndex) == false )
			{
				lpObj->m_PlayerData->m_bRushPositionPending = true;
				lpObj->m_PlayerData->m_btRushPositionX = lpMove->X;
				lpObj->m_PlayerData->m_btRushPositionY = lpMove->Y;
				return;
			}
		}
	}

	if ( lpObj->MapNumber == MAP_INDEX_FEREA && g_FereaBossZone.ChkTeleportSkillToUse(lpObj, lpMove->X, lpMove->Y) == false )	// 1405F3851
	{
		return;
	}

	gObjSetWalkCheckPosition(lpObj, lpMove->X, lpMove->Y, lpObj->MapNumber);	// 1405F3870

	lpObj->X = lpMove->X;
	lpObj->Y = lpMove->Y;

	if ( CC_MAP_RANGE(lpObj->MapNumber) != FALSE )
	{
		if ( (GetTickCount() - lpObj->m_iChaosCastleBlowTime ) < 1000 )
		{
			return;
		}
	}

	if (lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		if ((GetTickCount() - lpObj->m_nCCF_BlowTime) < 1000)
		{
			return;
		}
	}

	if ( gObjCheckXYMapTile(lpObj, 2) == TRUE)
	{
		return;
	}

	PMSG_RECV_POSISTION_SET pMove;

	PHeadSetB((LPBYTE)&pMove, S2C_POSITION_SET, sizeof(pMove));
	pMove.NumberH = SET_NUMBERH(aIndex);
	pMove.NumberL = SET_NUMBERL(aIndex);
	pMove.X = lpMove->X;
	pMove.Y = lpMove->Y;
	lpObj->TX = lpMove->X;
	lpObj->TY = lpMove->Y;

	if ( ::gObjPositionCheck(lpObj) == FALSE )
	{
		return;
	}

	CreateFrustrum(lpObj->X, lpObj->Y, aIndex);

	if ( lpObj->Type == OBJ_USER )
	{
		IOCP.DataSend(aIndex, (UCHAR *)&pMove, pMove.h.size);
	}

	int MVL = MAX_VIEWPORT;

	if ( lpObj->Type == OBJ_MONSTER )
	{
		MVL = MaxViewportMonster;
	}

	for ( n=0;n<MVL;n++)
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_USER )
		{
			if ( lpObj->VpPlayer2[n].state == 1 )
			{
				int Index = lpObj->VpPlayer2[n].number;

				if (ObjectMaxRange(Index) == false)
				{
					continue;
				}

				if ( gObj[Index].Connected > PLAYER_CONNECTED && gObj[Index].Live != FALSE)
				{
					IOCP.DataSend(lpObj->VpPlayer2[n].number, (UCHAR *)&pMove, pMove.h.size);
				}
				else
				{
					lpObj->VpPlayer2[n].number = -1;
					lpObj->VpPlayer2[n].state = FALSE;
					lpObj->VPCount2--;
				}
			}
		}
	}

	MapC[lpObj->MapNumber].ClearStandAttr(lpObj->m_OldX, lpObj->m_OldY);
	MapC[lpObj->MapNumber].SetStandAttr(lpObj->TX, lpObj->TY);

	lpObj->m_OldX = lpObj->TX;
	lpObj->m_OldY = lpObj->TY;

	if (lpObj->Type == OBJ_USER)
	{
		g_MuHelperPlus.UserPositionSet(lpObj->m_Index, lpObj->MapNumber, lpObj->X, lpObj->Y);
	}
}



void GameProtocol::CGAttack(PMSG_ATTACK* lpMsg, int aIndex)
{
	if(aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return;
	}

	if ( gObj[aIndex].CloseCount >= 0 )	// dump 1405F3B33: no attack while the character is closing
	{
		return;
	}

	LPOBJ lpObj;
	LPOBJ lpTargetObj;
	int usernumber = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	// S22 (dump 1405F3AF0): the key of the client changes with every attack, AntiHack.ini EnableAttackSerialization
	if ( g_ConfigRead.antihack.EnableAttackSerialization == true && gObj[aIndex].Type == OBJ_USER &&
		gObjCheckAttackKey(&gObj[aIndex], lpMsg->dwAttackKey) == false )
	{
		g_Log.AddC(TColor::Red, "[%s][%s][CGAttack] dwAttackKey does not match server key. [%d/%d]",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_dwAttackKey, lpMsg->dwAttackKey);
		return;
	}

	if ( usernumber < 0 || usernumber > g_ConfigRead.server.GetObjectMax()-1)
	{
		g_Log.Add("[CGAttack] [UserIndex Error] :%s %d %d", __FILE__, __LINE__, usernumber);
		return;
	}

	if ( !gObj[usernumber].Live )
		return;

	if ( gObj[aIndex].Type == OBJ_USER  && gObj[aIndex].m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false)
		return;

	// S22 (dump 1405F3AF0): attack speed table / model, AntiHack.ini EnableSpeedHackTable
	if ( gObj[aIndex].Type == OBJ_USER && g_AttackSpeedData.CheckAttack(aIndex, 0, false) == false )
	{
		g_Log.Add("[CGAttack][%s][%s] AttackSpeedValid FALSE", gObj[aIndex].AccountID, gObj[aIndex].Name);
		return;
	}

	lpObj = &gObj[aIndex];

	int iTimeCalc = GetTickCount() - lpObj->m_LastAttackTime;

	if (iTimeCalc < lpObj->m_DetectSpeedHackTime) //season4 changed (fix)
	{
		lpObj->m_DetectCount++;
		lpObj->m_SumLastAttackTime += iTimeCalc;

		if (lpObj->m_DetectCount > gHackCheckCount)
		{
			lpObj->m_DetectedHackKickCount++;
			lpObj->m_SpeedHackPenalty = gSpeedHackPenalty;

			if (gIsKickDetecHackCountLimit)
			{
				if (lpObj->m_DetectedHackKickCount > gDetectedHackKickCount)
				{
					g_Log.Add("[%s][%s] Kick DetecHackCountLimit Over User (%d)", lpObj->AccountID, lpObj->Name, lpObj->m_DetectedHackKickCount);
					this->GCSendDisableReconnect(aIndex);
					//IOCP.CloseClient(aIndex);
					return;
				}

				g_Log.Add("[%s][%s] Attack Speed Is Wrong Normal (%d)(%d) Penalty %d", lpObj->AccountID, lpObj->Name, lpObj->m_DetectSpeedHackTime, lpObj->m_SumLastAttackTime / lpObj->m_DetectCount, lpObj->m_SpeedHackPenalty);
			}

		}

		lpObj->m_LastAttackTime = GetTickCount();
	}
	else
	{
		lpObj->m_SumLastAttackTime = 0;
		lpObj->m_DetectCount = 0;
	}

	lpObj->m_LastAttackTime = GetTickCount();

	if ( bIsIgnorePacketSpeedHackDetect )
	{
		if ( lpObj->m_SpeedHackPenalty > 0 )
		{
			lpObj->m_SpeedHackPenalty--;
			
			g_Log.Add("[%s][%s] %s Apply Attack Speed Penalty (%d left)",
				lpObj->AccountID, lpObj->Name, Lang.GetText(0,202+lpObj->Class),
				lpObj->m_SpeedHackPenalty);

			return;
		}
	}
	
	lpTargetObj = &gObj[usernumber];

	// dump 1405F3DF6..1405F3F0B: a user attacks up to distance 6 with a magic gun / bow / crossbow in a hand
	// (1406BD740 KindB 84, 1406BD760 KindB 8 / 9), up to 4 otherwise
	if ( lpObj->Type == OBJ_USER )
	{
		int iMaxDistance = 4;

		for ( int i = 0; i < 2; i++ )
		{
			int iKindB = GetItemKindB(lpObj->pInventory[i].m_Type);

			if ( iKindB == ITEM_KIND_B_MAGIC_GUN || iKindB == ITEM_KIND_B_BOW || iKindB == ITEM_KIND_B_CROSSBOW )
			{
				iMaxDistance = 6;
			}
		}

		if ( gObjCalDistance(lpObj, lpTargetObj) > iMaxDistance )
		{
			g_Log.Add("[CGAttack][%s][%s] gObjCalDistance INVALID [%d/%d/%d][%d/%d/%d]", lpObj->AccountID, lpObj->Name,
				lpObj->MapNumber, lpObj->X, lpObj->Y, lpTargetObj->MapNumber, lpTargetObj->X, lpTargetObj->Y);
			return;
		}
	}

	lpObj->Dir = lpMsg->DirDis;
	GCActionSend(lpObj, lpMsg->AttackAction, aIndex, usernumber);
	gComboAttack.CheckCombo(aIndex, 0);
	gObjAttack(lpObj, lpTargetObj, NULL, FALSE, FALSE, 0, FALSE, 0, 0);
	
	lpObj->UseMagicNumber = 0;
}

// C1 75:01 {object, source, effect} to the object and its viewport
void GameProtocol::GCDebuffEffectSend(LPOBJ lpObj, int aSourceIndex, WORD wEffect)
{
	if (ObjectMaxRange(lpObj->m_Index) == false)
	{
		g_Log.Add("GCDebuffEffectSend() return %s %d", __FILE__, __LINE__);
		return;
	}

	PMSG_DEBUFF_EFFECT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0x75, 0x01, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);
	pMsg.SourceH = SET_NUMBERH(aSourceIndex);
	pMsg.SourceL = SET_NUMBERL(aSourceIndex);
	pMsg.EffectH = SET_NUMBERH(wEffect);
	pMsg.EffectL = SET_NUMBERL(wEffect);

	if (lpObj->Type == OBJ_USER)
	{
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pMsg, sizeof(pMsg));
	}

	this->MsgSendV2(lpObj, (LPBYTE)&pMsg, sizeof(pMsg));
}

// S22 - dump 1405F3FB0: C1 A2 of 28 bytes (int damage / shield, attacker index for a mobile target)
void GameProtocol::GCDamageSend(int aIndex, int TargetIndex, int AttackDamage, int MSBFlag, int MSBDamage, int iShieldDamage, BYTE btFlag)
{
	PMSG_ATTACKRESULT pResult;
	memset(&pResult, 0, sizeof(pResult));

	PHeadSetB((LPBYTE)&pResult, S2C_DAMAGE, sizeof(pResult));
	pResult.NumberH = SET_NUMBERH(TargetIndex);
	pResult.NumberL = SET_NUMBERL(TargetIndex);
	pResult.Damage = AttackDamage;
	pResult.btShieldDamageH = SET_NUMBERH(iShieldDamage);
	pResult.btShieldDamageL = SET_NUMBERL(iShieldDamage);
	pResult.ShieldDamage = iShieldDamage;
	pResult.btFlag = btFlag;
	pResult.DamageTypeH = HIBYTE(MSBDamage);
	pResult.DamageTypeL = LOBYTE(MSBDamage);

	if ( gObj[TargetIndex].m_iHandshakePlatform == 1 )	// dump 1405F4024: mobile client
	{
		pResult.wAttackerIndex = aIndex;
	}

	if ( MSBFlag != FALSE )
	{
		pResult.NumberH |= 0x80;

		// dump 1405F4046: a moving player hit with the MSB flag is stopped where it stands
		if ( gObj[TargetIndex].Type == OBJ_USER && gObj[TargetIndex].PathCur > 0 && AttackDamage > 0 )
		{
			PMSG_MOVE pMove;
			memset(&pMove, 0, sizeof(pMove));
			pMove.h.c = 0xC1;
			pMove.h.size = sizeof(pMove);
			pMove.h.headcode = C2S_MOVE;
			pMove.X = gObj[TargetIndex].X;
			pMove.Y = gObj[TargetIndex].Y;
			pMove.Path[0] = gObj[TargetIndex].Dir << 4;	// the dump leaves the path bytes unset
			this->PMoveProc(&pMove, TargetIndex);
		}
	}

	// audit: dump 1405F40D3..1405F4114 - a summoned monster target (Type 2, summoner obj+0xA08) sends the packet to its owner
	int iTargetReceiver = TargetIndex;

	if ( gObj[TargetIndex].Type == OBJ_MONSTER && ObjectMaxRange(gObj[TargetIndex].m_RecallMon) == true )
	{
		iTargetReceiver = gObj[TargetIndex].m_RecallMon;
	}

	if ( gObj[iTargetReceiver].Type == OBJ_USER )
	{
		IOCP.DataSend(iTargetReceiver, (LPBYTE)&pResult, pResult.h.size);
	}

	if ( cManager.WatchTargetIndex == TargetIndex || cManager.WatchTargetIndex == aIndex )
	{
		cManager.DataSend((LPBYTE)&pResult, pResult.h.size);
	}

	if ( gObj[aIndex].Type == OBJ_USER )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
	}

	g_HuntingRecord.DamageSend(aIndex, TargetIndex, AttackDamage);	// dump 1405F3FB0 -> 14043B9B0 / 14043B2D0

	// dump 1405F4175: with the hunting record, the labyrinth damage mission of a player (or of the owner of his summon)
	// that hits a monster
	int iAttacker = aIndex;

	if ( gObj[aIndex].Type == OBJ_MONSTER && ObjectMaxRange(gObj[aIndex].m_RecallMon) == true )
	{
		iAttacker = gObj[aIndex].m_RecallMon;
	}

	if ( AttackDamage > 0 && gObj[iAttacker].Type == OBJ_USER && gObj[iTargetReceiver].Type == OBJ_MONSTER &&
		IsInstanceSystemServer() == TRUE && IsLabyrinthInstanceMap(gObj[iAttacker].MapNumber) == true )
	{
		g_Labyrinth.CheckPlayMission(iAttacker, AttackDamage, LAB_MISSION_DAMAGE);
	}
}


#pragma pack (1)
// S22 layout - dump 1405F41F0 (C1 41:34, 16 bytes): replaces the 9.5 C1:F3:07 (gObjLifeCheck damage type 1)
struct PMSG_DAMAGE_S22
{
	PBMSG_HEAD2 h;	// C1:41:34
	int Damage;	// 4
	BYTE btShieldDamageH;	// 8
	BYTE btShieldDamageL;	// 9
	BYTE Pad10[2];	// A
	int ShieldDamage;	// C
};
static_assert(sizeof(PMSG_DAMAGE_S22) == 16, "PMSG_DAMAGE_S22 must be 16 bytes");
#pragma pack ()

void GameProtocol::GCDamageSendPoison(int aIndex, int damage, int iShieldDamage)
{
	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	PMSG_DAMAGE_S22 pDamage;
	memset(&pDamage, 0, sizeof(pDamage));

	PHeadSubSetB((LPBYTE)&pDamage, S2C_CHARACTER, 0x34, sizeof(pDamage));	// dump 1405F4234
	pDamage.Damage = damage;
	pDamage.btShieldDamageH = SET_NUMBERH(iShieldDamage);
	pDamage.btShieldDamageL = SET_NUMBERL(iShieldDamage);
	pDamage.ShieldDamage = iShieldDamage;

	IOCP.DataSend(aIndex, (LPBYTE)&pDamage, pDamage.h.size);
}



void GameProtocol::GCKillPlayerExpSend(int aIndex, int TargetIndex, UINT64 exp, int AttackDamage, BOOL MSBFlag, INT64 i64BonusExp, INT64 i64BaseExp, int iMonsterClass)
{
	PMSG_KILLPLAYER_EXT pkillMsg;

	PHeadSetBE((LPBYTE)&pkillMsg, 0x9c, sizeof(pkillMsg));
	pkillMsg.NumberH = SET_NUMBERH(TargetIndex);
	pkillMsg.NumberL = SET_NUMBERL(TargetIndex);
	KillExpSet(pkillMsg, exp);
	pkillMsg.DamageH = SET_NUMBERH(AttackDamage);
	pkillMsg.DamageL = SET_NUMBERL(AttackDamage);

	if ( MSBFlag != FALSE )
	{
		pkillMsg.NumberH &= 0x7F;
		pkillMsg.NumberH |= 0x80;
	}

	if (  BC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE )
	{
		g_BloodCastle.AddExperience(aIndex, exp);
	}

	g_HuntingRecord.ExpSend(aIndex, TargetIndex, exp, i64BonusExp, i64BaseExp, iMonsterClass);	// dump 1405F4280 -> 14043C530
	g_Labyrinth.AddExp(aIndex, exp);	// dump 1405F43B3
	IOCP.DataSend(aIndex, (UCHAR*)&pkillMsg, pkillMsg.h.size);
}

void GameProtocol::GCKillPlayerMasterExpSend(int aIndex, int TargetIndex, UINT64 exp, int AttackDamage, BOOL MSBFlag, INT64 i64BonusExp, INT64 i64BaseExp, int iMonsterClass)
{
	PMSG_KILLPLAYER_EXT pkillMsg;

	PHeadSetBE((LPBYTE)&pkillMsg, 0x9C, sizeof(pkillMsg));
	pkillMsg.NumberH = SET_NUMBERH(TargetIndex);
	pkillMsg.NumberL = SET_NUMBERL(TargetIndex);
	KillExpSet(pkillMsg, exp);
	pkillMsg.DamageH = SET_NUMBERH(AttackDamage);
	pkillMsg.DamageL = SET_NUMBERL(AttackDamage);

	if ( MSBFlag != FALSE )
	{
		pkillMsg.NumberH &= 0x7F;
		pkillMsg.NumberH |= 0x80;
	}

	if (  BC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE )
	{
		g_BloodCastle.AddExperience(aIndex, exp);
	}

	g_HuntingRecord.ExpSend(aIndex, TargetIndex, exp, i64BonusExp, i64BaseExp, iMonsterClass);	// dump 1405F4280 -> 14043C530
	g_Labyrinth.AddExp(aIndex, exp);	// dump 1405F43B3
	IOCP.DataSend(aIndex, (UCHAR*)&pkillMsg, pkillMsg.h.size);
}



#pragma pack (1)
// S22 layout - dump GCDiePlayerSend 1405F4450 (C1 17, 9 bytes): the skill is a WORD (big endian)
struct PMSG_DIEPLAYER
{
	PBMSG_HEAD h;	// C1:17
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
	BYTE SkillH;	// 5
	BYTE SkillL;	// 6
	BYTE KillerNumberH;	// 7
	BYTE KillerNumberL;	// 8
};
static_assert(sizeof(PMSG_DIEPLAYER) == 9, "PMSG_DIEPLAYER must be 9 bytes");
#pragma pack ()


void GameProtocol::GCDiePlayerSend(LPOBJ lpObj, int TargetIndex, WORD skill, int KillerIndex)
{
	PMSG_DIEPLAYER pDieMsg;

	PHeadSetB((LPBYTE)&pDieMsg, 0x17, sizeof(pDieMsg));
	pDieMsg.NumberH = SET_NUMBERH(TargetIndex);
	pDieMsg.NumberL = SET_NUMBERL(TargetIndex);
	pDieMsg.SkillH = SET_NUMBERH(skill);
	pDieMsg.SkillL = SET_NUMBERL(skill);
	pDieMsg.KillerNumberH = SET_NUMBERH(KillerIndex);
	pDieMsg.KillerNumberL = SET_NUMBERL(KillerIndex);
	int iSize = pDieMsg.h.size;

	MsgSendV2(lpObj, (LPBYTE)&pDieMsg, iSize);

	if ( lpObj->Type == OBJ_USER )
	{
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pDieMsg, iSize);
	}
}



void GameProtocol::GCActionSend(LPOBJ lpObj, BYTE ActionNumber, int aIndex, int aTargetIndex)
{
	PMSG_ACTIONRESULT pActionResult;

	PHeadSetB((LPBYTE)&pActionResult, S2C_ACTION, sizeof(pActionResult));
	pActionResult.NumberH = SET_NUMBERH(aIndex);
	pActionResult.NumberL = SET_NUMBERL(aIndex);
	pActionResult.ActionNumber = ActionNumber;
	pActionResult.Dir = lpObj->Dir;
	pActionResult.TargetNumberH = SET_NUMBERH(aTargetIndex);
	pActionResult.TargetNumberL = SET_NUMBERL(aTargetIndex);

	MsgSendV2(lpObj, (LPBYTE)&pActionResult, pActionResult.h.size);
}



void GameProtocol::CGActionRecv(PMSG_ACTION * lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
	{
		g_Log.Add("error : action protocol index error %s %d", __FILE__, __LINE__);
		return;
	}

	if(lpMsg->Dir > 7 || lpMsg->h.size > 5)
	{
		g_Log.AddC(TColor::Red,"[%s][%s]DC Hack detected user",gObj[aIndex].AccountID,gObj[aIndex].Name);
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
	}
	

	PMSG_ACTIONRESULT pResult;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSetB((LPBYTE)&pResult, S2C_ACTION, sizeof(pResult));
	pResult.ActionNumber = lpMsg->ActionNumber;
	pResult.NumberH = SET_NUMBERH(aIndex);
	pResult.NumberL = SET_NUMBERL(aIndex);
	lpObj->m_ActionNumber = lpMsg->ActionNumber;
	lpObj->Dir = lpMsg->Dir;
	pResult.Dir = lpObj->Dir;
	pResult.TargetNumberH = lpMsg->iTargetIndexH;
	pResult.TargetNumberL = lpMsg->iTargetIndexL;

	if (g_ConfigRead.SeasonX == true)
	{
		if ( lpObj->m_ActionNumber == 0x80)
		{
			lpObj->m_ViewState = 1;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
		else if ( lpObj->m_ActionNumber == 0x81 )
		{
			lpObj->m_ViewState = 2;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
		else if ( lpObj->m_ActionNumber == 0x82 )
		{
			lpObj->m_ViewState = 3;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
	}

	else
	{
		if ( lpObj->m_ActionNumber == 0x80)
		{
			lpObj->m_ViewState = 2;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
		else if ( lpObj->m_ActionNumber == 0x81 )
		{
			lpObj->m_ViewState = 3;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
		else if ( lpObj->m_ActionNumber == 0x82 )
		{
			lpObj->m_ViewState = 4;
			lpObj->m_Rest = lpObj->m_ActionNumber;
		}
	}

	if(GetTickCount() -  lpObj->m_ActionTime < 500)
	{
		lpObj->m_ActionCount++;

		if(lpObj->m_ActionCount > 9)
		{
			g_Log.AddC(TColor::Red, "[ERROR] lpObj->m_ActionCount > 9");
			this->GCSendDisableReconnect(aIndex);
			//IOCP.CloseClient(aIndex);
			return;
		}
	}

	else
	{
		lpObj->m_ActionCount = 0;
	}

	lpObj->m_ActionTime = GetTickCount();

	
	int MVL = MAX_VIEWPORT;

	if ( lpObj->Type == OBJ_MONSTER )
		MVL = MaxViewportMonster;

	for (int n=0;n<MVL;n++)
	{
		if ( lpObj->VpPlayer2[n].type == OBJ_USER )
		{
			if ( lpObj->VpPlayer2[n].state != 0 && lpObj->VpPlayer2[n].state != 0x10 && lpObj->VpPlayer2[n].state != 0x08)
			{
				IOCP.DataSend(lpObj->VpPlayer2[n].number, (LPBYTE)&pResult, pResult.h.size);
			}
		}
	}
}



void GameProtocol::CGMagicAttack(LPBYTE lpRecv, int aIndex)
{
	if(aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return;
	}

	PMSG_MAGICATTACK * lpMsg = (PMSG_MAGICATTACK *)(lpRecv);

	LPOBJ lpObj;
	LPOBJ lpTargetObj;
	WORD MagicNumber = MAKE_NUMBERW(lpMsg->MagicNumberH, lpMsg->MagicNumberL);
	int usernumber = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if ( usernumber < 0 || usernumber > g_ConfigRead.server.GetObjectMax()-1 )
	{
		g_Log.Add("error :%s %d %d", __FILE__, __LINE__, usernumber);
		return;
	}

	if ( gObj[usernumber].Live == 0 || gObj[usernumber].Connected  < PLAYER_LOGGED )
		return;

	if ( gObj[aIndex].CloseCount >= 0 )
		return;

	if ( gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false )
		return;

	// S22 (dump GameProtocol::CGMagicAttack): attack speed table / model; the magic attacks of a rage attack (0x4A)
	// chain belong to its skill
	if ( gObj[aIndex].Type == OBJ_USER )
	{
		int iPendingSkill = g_AttackSpeedData.GetPendingSkill(aIndex);

		if ( g_AttackSpeedData.CheckAttack(aIndex, MagicNumber, true) == false )
		{
			return;
		}

		if ( iPendingSkill != -1 )
		{
			MagicNumber = iPendingSkill;
		}

		// dump 1405F48AF: the C1:D4 position that waited for a rush skill; another skill leaves it waiting
		if ( gObj[aIndex].m_PlayerData->m_bRushPositionPending == true && gObjUseSkill.IsRushSkill(MagicNumber) == true )
		{
			PMSG_POSISTION_SET pMove;

			pMove.X = gObj[aIndex].m_PlayerData->m_btRushPositionX;
			pMove.Y = gObj[aIndex].m_PlayerData->m_btRushPositionY;

			this->RecvPositionSetProc(&pMove, aIndex);
			gObj[aIndex].m_PlayerData->m_bRushPositionPending = false;
		}
	}

	lpObj = &gObj[aIndex];
	lpTargetObj = &gObj[usernumber];
	
	CMagicInf * lpMagic;
	int attackret = gObjCheckAttackArea(aIndex, usernumber);

	if ( attackret )
	{
		g_Log.Add("[%s][%s] Try Attack In Not Attack Area [Protocol] (%s:%d,%d) errortype = %d",
			lpObj->AccountID, lpObj->Name, Lang.GetMap(0,0+lpObj->MapNumber), lpObj->X, lpObj->Y,
			attackret);

		if ( lpObj->Class == 275 )	// Kundun
			lpObj->TargetNumber = -1;

		if ( bIsIgnorePacketSpeedHackDetect )
			return;
	}

	if ( lpObj->Type == OBJ_USER )
	{

		if(MagicNumber == 58) // Nova cast
			usernumber = 58;

		if(MagicNumber == 395)
			usernumber = 395;

		lpMagic = gObjGetMagicSearch(lpObj, MagicNumber);

		if ( !lpMagic )
			return;

		if ( lpMagic->m_Skill == AT_SKILL_RECALL_PARTY )
		{
			if ( g_NewPVP.IsDuel(*lpObj) || g_NewPVP.IsDuel(*lpTargetObj) )
			{
				return;
			}
		}

		if ( MagicDamageC.SkillGetRequireClass(lpObj->Class, lpObj->m_PlayerData->ChangeUP, lpMagic->m_Skill) < 1 )
			return;

		if ( MagicDamageC.CheckStatus(lpMagic->m_Skill, lpObj->m_PlayerData->GuildStatus) == 0 )
		{
			g_Log.AddC(TColor::Red,  "[0x19] CGMagicAttack() - Invalid Status");
			return;
		}

		if ( MagicDamageC.CheckKillCount(lpMagic->m_Skill, lpObj->m_btKillCount) < 0 )
		{
			g_Log.AddC(TColor::Red,  "[0x19] CGMagicAttack() - Invalid KillCount");
			return;
		}

		if (lpObj->Teleport && gObjUseSkill.IsSkillUseTeleport(lpMagic->m_Skill) == false)
		{
			return;
		}
	}
	else
	{
		lpMagic = gObjGetMagic(lpObj, MagicNumber);

		if ( !lpMagic )
			return;
	}

	if ( lpMagic->m_Skill != 24 && gObjUseSkill.SpeedHackCheck(aIndex, lpMagic->m_Skill) == FALSE )	// dump 1405F4B7C passes the skill
		return;

	if ( !gCheckSkillDistance(aIndex, usernumber, lpMagic->m_Skill))
	{
		DWORD dwTick = GetTickCount() - lpObj->m_dwSkillDistanceErrorTick;
		
		if ( dwTick > (g_iSkillDiatanceKickCheckTime*1000) )
		{
			lpObj->m_iSkillDistanceErrorCount = 0;
			lpObj->m_dwSkillDistanceErrorTick = GetTickCount();
		}

		lpObj->m_iSkillDistanceErrorCount++;

		if ( lpObj->m_iSkillDistanceErrorCount > g_iSkillDistanceKickCount )
		{
			if ( g_iSkillDistanceKick )
			{
				g_Log.Add("[SKILL DISTANCE CHECK] [%s][%s] Kick Invalid Skill Area User. count(%d)",
					lpObj->AccountID, lpObj->Name, lpObj->m_iSkillDistanceErrorCount);

				this->GCSendDisableReconnect(lpObj->m_Index);
				//IOCP.CloseClient(lpObj->m_Index);
				return;
			}

			lpObj->m_iSkillDistanceErrorCount=0;
		}

		return;
	}
	
	gObjUseSkill.UseSkill(aIndex, usernumber, lpMagic);
}

// C1:50 (dump 1405F4D30, logs "CGMonkMagicAttack"): the Rage Fighter / Dark Side / Oversting hit request, answered with C1 24
// (GCMonkMagicAttack 1405F5AA0, always with the success bit)
void GameProtocol::CGRageAttack(LPBYTE lpRecv, int aIndex)
{
	LPOBJ lpObj;
	LPOBJ lpTargetObj;

	PMSG_RAGEATTACK_REQ * lpMsg = (PMSG_RAGEATTACK_REQ *)(lpRecv);

	WORD MagicNumber = MAKE_NUMBERW(lpMsg->MagicNumberH, lpMsg->MagicNumberL);
	int usernumber = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);
	CMagicInf * lpMagic;

	lpObj = &gObj[aIndex];
	lpTargetObj = &gObj[usernumber];

	if ( lpObj->Type != OBJ_USER )
	{
		return;
	}

	if (lpObj->Teleport && gObjUseSkill.IsSkillUseTeleport(MagicNumber) == false)
	{
		return;
	}

	if ( gObj[aIndex].CloseCount >= 0 )
	{
		return;
	}

	// dump 1405F4D30: the Dark Side / Oversting skills answer with the stored target list (DarkSideTarget[0], written by
	// SkillDarkSide / SkillOversting)
	switch ( MagicNumber )
	{
		case 263:
		case 559:
		case 563:
		case 1113:
		case 2061:
		case 2036:
		case 894:
		case 1235:
		case 2065:
			this->GCMonkMagicAttack(&gObj[aIndex], MagicNumber, gObj[aIndex].m_PlayerData->DarkSideTarget[0], TRUE);
			return;
	}

	if ( usernumber < 0 || usernumber > g_ConfigRead.server.GetObjectMax()-1 )
	{
		g_Log.Add("error :%s %d %d", __FILE__, __LINE__, usernumber);
		return;
	}

	if ( gObj[usernumber].Live == 0 || gObj[usernumber].Connected  < PLAYER_LOGGED )
	{
		// dump 1405F5072: a target that is not playing is removed from the caster viewport (C1 14) and logged
		if ( gObj[usernumber].Connected < PLAYER_LOGGED )
		{
			BYTE sendBuf[sizeof(PBMSG_COUNT) + sizeof(PMSG_VIEWPORTDESTROY)];
			PBMSG_COUNT pCount;
			PMSG_VIEWPORTDESTROY pViewportDestroy;

			PHeadSetB((LPBYTE)&pCount, 0x14, sizeof(sendBuf));	// C1 06 14 01 {NumberH, NumberL}
			pCount.count = 1;
			pViewportDestroy.NumberH = SET_NUMBERH(usernumber);
			pViewportDestroy.NumberL = SET_NUMBERL(usernumber);

			memcpy(sendBuf, &pCount, sizeof(pCount));
			memcpy(&sendBuf[sizeof(pCount)], &pViewportDestroy, sizeof(pViewportDestroy));
			IOCP.DataSend(aIndex, sendBuf, sizeof(sendBuf));
			g_Log.Add("Invalid User CGMonkMagicAttack (%s),(%s), userNumber:%d, Live:%d, Connected:%d", lpObj->AccountID, lpObj->Name,
				usernumber, gObj[usernumber].Live, gObj[usernumber].Connected);
		}

		return;
	}

	if ( lpObj->Type == OBJ_USER )
	{
		lpMagic = gObjGetMagicSearch(lpObj, MagicNumber);

		if ( !lpMagic )
			return;

		if ( lpMagic->m_Skill == AT_SKILL_RECALL_PARTY )
		{
			if ( g_NewPVP.IsDuel(*lpObj) || g_NewPVP.IsDuel(*lpTargetObj) )
			{
				return;
			}
		}

		if ( MagicDamageC.SkillGetRequireClass(lpObj->Class, lpObj->m_PlayerData->ChangeUP, lpMagic->m_Skill) < 1 )
			return;

		if ( MagicDamageC.CheckStatus(lpMagic->m_Skill, lpObj->m_PlayerData->GuildStatus) == 0 )
		{
			g_Log.AddC(TColor::Red,  "[0x4A] CGMonkMagicttack() - Invalid Status");	// dump text 140A61E40
			return;
		}

		if ( MagicDamageC.CheckKillCount(lpMagic->m_Skill, lpObj->m_btKillCount) < 0 )
		{
			g_Log.AddC(TColor::Red,  "[0x4A] CGMonkMagicAttack() - Invalid KillCount");	// 140A61E10
			return;
		}

		if ( lpObj->m_PlayerData->m_bSecurityCheck == false )
		{
			return;
		}

		g_AttackSpeedData.StartSkillChain(aIndex, lpMagic->m_Skill);	// dump 1402ACCD0
	}

	if ( !gCheckSkillDistance(aIndex, usernumber, lpMagic->m_Skill))
	{
		DWORD dwTick = GetTickCount() - lpObj->m_dwSkillDistanceErrorTick;
		
		if ( dwTick > (g_iSkillDiatanceKickCheckTime*1000) )
		{
			lpObj->m_iSkillDistanceErrorCount = 0;
			lpObj->m_dwSkillDistanceErrorTick = GetTickCount();
		}

		lpObj->m_iSkillDistanceErrorCount++;

		if ( lpObj->m_iSkillDistanceErrorCount > g_iSkillDistanceKickCount )
		{
			if ( g_iSkillDistanceKick )
			{
				g_Log.Add("[SKILL DISTANCE CHECK] [%s][%s] Kick Invalid Skill Area User. count(%d)",
					lpObj->AccountID, lpObj->Name, lpObj->m_iSkillDistanceErrorCount);

				this->GCSendDisableReconnect(lpObj->m_Index);
				//IOCP.CloseClient(lpObj->m_Index);
				return;
			}

			lpObj->m_iSkillDistanceErrorCount=0;
		}

		return;
	}

	this->GCMonkMagicAttack(lpObj, MagicNumber, usernumber, TRUE);
}

void GameProtocol::GCMagicAttackNumberSend(LPOBJ lpObj, WORD MagicNumber, int usernumber,  unsigned char skillsuccess)
{
	PMSG_MAGICATTACK_RESULT pAttack;

	PHeadSetBE((LPBYTE)&pAttack, S2C_MAGIC_ATTACK, sizeof(pAttack));
	pAttack.MagicNumberH = SET_NUMBERH(MagicNumber);
	pAttack.MagicNumberL = SET_NUMBERL(MagicNumber);
	pAttack.SourceNumberH = SET_NUMBERH(lpObj->m_Index);
	pAttack.SourceNumberL = SET_NUMBERL(lpObj->m_Index);
	pAttack.TargetNumberH = SET_NUMBERH(usernumber);
	pAttack.TargetNumberL = SET_NUMBERL(usernumber);
	pAttack.TargetNumberH &= 0x7F;
	
	if ( skillsuccess == 1 )
		pAttack.TargetNumberH |= 0x80;
		
	if ( lpObj->Type == OBJ_USER )
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pAttack, pAttack.h.size);

	if ( CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL )
	{
		if (g_MasterLevelSkillTreeSystem.CheckMasterLevelSkill(MagicNumber) == true)
		{
			switch (MagicNumber)
			{
				case 356:
				case 403:
				case 413:
				case 417:
				case 420:
					return;
				default:
					break;
			}
		}

		else
		{
			switch (MagicNumber)
			{
				case 16:
				case 26:
				case 27:
				case 28:
				case 48:
					return;
				default:
					break;
			}
		}
	}
	
	MsgSendV2(lpObj, (LPBYTE)&pAttack, pAttack.h.size);
}

void GameProtocol::GCMonkMagicAttack(LPOBJ lpObj, WORD MagicNumber, int usernumber,  unsigned char skillsuccess)
{
	PMSG_RAGEATTACK pAttack;

	PHeadSetBE((LPBYTE)&pAttack, S2C_RAGE_ATTACK, sizeof(pAttack));
	pAttack.MagicNumberH = SET_NUMBERH(MagicNumber);
	pAttack.MagicNumberL = SET_NUMBERL(MagicNumber);
	pAttack.SourceNumberH = SET_NUMBERH(lpObj->m_Index);
	pAttack.SourceNumberL = SET_NUMBERL(lpObj->m_Index);
	pAttack.TargetNumberH = SET_NUMBERH(usernumber);
	pAttack.TargetNumberL = SET_NUMBERL(usernumber);
	pAttack.TargetNumberH &= 0x7F;

	if ( skillsuccess == 1 )
		pAttack.TargetNumberH |= 0x80;		

	if ( lpObj->Type == OBJ_USER )
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pAttack, pAttack.h.size);

	MsgSendV2(lpObj, (LPBYTE)&pAttack, pAttack.h.size);
}

void GameProtocol::GCMagicCancelSend(LPOBJ lpObj, WORD MagicNumber)
{
	PMSG_MAGICCANCEL pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_MAGIC_CANCEL, sizeof(pMsg));
	pMsg.MagicNumberL = SET_NUMBERL(MagicNumber);
	pMsg.MagicNumberH = SET_NUMBERH(MagicNumber);
	pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);

	if ( lpObj->Type == OBJ_USER )
		IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pMsg, pMsg.h.size);
	
	MsgSendV2(lpObj, (UCHAR*)&pMsg, pMsg.h.size);
}

void GameProtocol::CGMagicCancel(PMSG_MAGICCANCEL * lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];

	WORD MagicNumber = MAKE_NUMBERW(lpMsg->MagicNumberL, lpMsg->MagicNumberH);

	// S22 (dump CGMagicCancel 1405F5C70): the buff comes from SkillList.xml BuffIndex instead of a fixed switch
	int iBuffIndex = MagicDamageC.GetSkillBuffIndex(MagicNumber);

	if ( iBuffIndex <= 0 )
	{
		return;
	}

	gObjRemoveBuffEffect(lpObj, iBuffIndex);

	// Strong Belief / its strengtheners also drop the Solid Protection family
	if ( iBuffIndex == BUFFTYPE_STRONG_BELIEF || iBuffIndex == BUFFTYPE_STRONG_BELIEF_STRENGTHENER_334 || iBuffIndex == BUFFTYPE_STRONG_BELIEF_STRENGTHENER_336 )
	{
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION);
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION_STRENGTHENER);
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION_PROFICIENCY);
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION_MASTERY_331);
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION_MASTERY_332);
		gObjRemoveBuffEffect(lpObj, BUFFTYPE_SOLID_PROTECTION_ENHANCEMENT);
	}

	if ( gObjIsCalcCharacterBuff(iBuffIndex) == true )	// dump 14030BA00: CalcCharacter only for the stat buffs
	{
		gObjCalCharacter.CalcCharacter(aIndex);
	}

	g_Log.Add("[CGMagicCancel][%s][%s] skill [%d] buff effect cleared", lpObj->AccountID, lpObj->Name, MagicNumber);
}

struct PMSG_USE_MONSTERSKILL
{
	PBMSG_HEAD2 h;	// C1:69
	WORD btMonsterSkillNumber;	// 3
	WORD wObjIndex;	// 4
	WORD wTargetObjIndex;	// 6
};

void GameProtocol::GCUseMonsterSkillSend(LPOBJ lpObj, LPOBJ lpTargetObj, int iSkillNumber)
{	
	PMSG_USE_MONSTERSKILL pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0x69, 0x00, sizeof(pMsg));
	pMsg.btMonsterSkillNumber = iSkillNumber;
	pMsg.wObjIndex = lpObj->m_Index;
	pMsg.wTargetObjIndex = lpTargetObj->m_Index;

	if ( lpObj->Type == OBJ_USER )
		IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pMsg, pMsg.h.size);

	MsgSendV2(lpObj, (UCHAR*)&pMsg, pMsg.h.size);
}
	

// S22 layout - dump GCStateInfoSend 1405F5E30 (C1 07, 8 bytes)
#pragma pack (1)
struct PMSG_VIEWSKILLSTATE
{
	PBMSG_HEAD h;	// C1:07
	BYTE State;	// 3
	BYTE NumberH;	// 4
	BYTE NumberL;	// 5
	WORD BuffEffect; // 6
};
#pragma pack ()

static_assert(sizeof(PMSG_VIEWSKILLSTATE) == 8, "S22 PMSG_VIEWSKILLSTATE must be 8 bytes");

void GameProtocol::GCStateInfoSend(LPOBJ lpObj, BYTE state, int BuffViewport)
{
	PMSG_VIEWSKILLSTATE pMsg;

	BYTE BuffCount = 0;

	PHeadSetB((LPBYTE)&pMsg, 0x07, sizeof(pMsg));

	pMsg.State = state;
	
	pMsg.NumberH = HIBYTE(lpObj->m_Index);
	pMsg.NumberL = LOBYTE(lpObj->m_Index);

	pMsg.BuffEffect = BuffViewport;
	
	if( lpObj->Type == OBJ_USER )
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pMsg, pMsg.h.size);

	if( CC_MAP_RANGE(lpObj->MapNumber) || lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL )	return;

	MsgSendV2(lpObj, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGTeleportRecv(PMSG_TELEPORT* lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	// S22 IGC.GameServer_R_dump.exe sub_1405F5EC0: buffs 0x39, 0x3D, 0x48, 0x92, 0x93, 0xF1 and 0x118 refuse the teleport
	if ( gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_STONE) == TRUE || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_STUN) == TRUE || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_SLEEP) == TRUE
		|| gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_FREEZE_2) || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_EARTH_BINDS)
		|| gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_BONDAGE) || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_STUN_280) )
	{
		PMSG_TELEPORT_RESULT pTeleportResult;

		pTeleportResult.h.c = 0xC3;
		pTeleportResult.h.size = sizeof(pTeleportResult);
		pTeleportResult.h.headcode = S2C_TELEPORT;
		pTeleportResult.Type = 0;
		pTeleportResult.Unk = 0;
		pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
		pTeleportResult.MapX = gObj[aIndex].X;
		pTeleportResult.MapY = gObj[aIndex].Y;
		pTeleportResult.Dir = gObj[aIndex].Dir;

		IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveReq_2 == true || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_State == 32)
	{
		g_Log.Add("[CGTeleportRecv] MapServerMove User. Can't Move. return!! [%s], IP [%s] ",
			lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->MapNumber == MAP_INDEX_FEREA && g_FereaBossZone.ChkTeleportSkillToUse(lpObj, lpMsg->MapX, lpMsg->MapY) == false)
	{
		PMSG_TELEPORT_RESULT pTeleportResult;

		pTeleportResult.h.c = 0xC3;
		pTeleportResult.h.size = sizeof(pTeleportResult);
		pTeleportResult.h.headcode = S2C_TELEPORT;
		pTeleportResult.Type = 0;
		pTeleportResult.Unk = 0;
		pTeleportResult.MapNumber = GetClientMapNumber(lpObj->MapNumber);
		pTeleportResult.MapX = lpObj->X;
		pTeleportResult.MapY = lpObj->Y;
		pTeleportResult.Dir = lpObj->Dir;

		IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
		return;
	}

	if (ITL_MAP_RANGE(gObj[aIndex].MapNumber))
	{
		if (g_IllusionTempleLeagueEvent.GetIllusionTempleLeagueState(gObj[aIndex].MapNumber) == 2)
		{
			if (g_IllusionTempleLeagueEvent.CheckRelics(aIndex) != FALSE)
			{
				PMSG_TELEPORT_RESULT pTeleportResult;

				pTeleportResult.h.c = 0xC3;
				pTeleportResult.h.size = sizeof(pTeleportResult);
				pTeleportResult.h.headcode = S2C_TELEPORT;
				pTeleportResult.Type = 0;
				pTeleportResult.Unk = 0;
				pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
				pTeleportResult.MapX = gObj[aIndex].X;
				pTeleportResult.MapY = gObj[aIndex].Y;
				pTeleportResult.Dir = gObj[aIndex].Dir;

				IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
				return;
			}
		
			if (g_IllusionTempleLeagueEvent.CheckSkillRestraint(gObj[aIndex].m_nITLIndex, gObj[aIndex].MapNumber) != FALSE)
			{
				PMSG_TELEPORT_RESULT pTeleportResult;

				pTeleportResult.h.c = 0xC3;
				pTeleportResult.h.size = sizeof(pTeleportResult);
				pTeleportResult.h.headcode = S2C_TELEPORT;
				pTeleportResult.Type = 0;
				pTeleportResult.Unk = 0;
				pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
				pTeleportResult.MapX = gObj[aIndex].X;
				pTeleportResult.MapY = gObj[aIndex].Y;
				pTeleportResult.Dir = gObj[aIndex].Dir;
						
				IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
				return;
			}
		}
	}

	if (IT_MAP_RANGE(gObj[aIndex].MapNumber))
	{
		if (g_IT_Event.GetIllusionTempleState(gObj[aIndex].MapNumber) == 2)
		{
			if (g_IT_Event.CheckRelics(aIndex) != FALSE)
			{
				PMSG_TELEPORT_RESULT pTeleportResult;

				pTeleportResult.h.c = 0xC3;
				pTeleportResult.h.size = sizeof(pTeleportResult);
				pTeleportResult.h.headcode = S2C_TELEPORT;
				pTeleportResult.Type = 0;
				pTeleportResult.Unk = 0;
				pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
				pTeleportResult.MapX = gObj[aIndex].X;
				pTeleportResult.MapY = gObj[aIndex].Y;
				pTeleportResult.Dir = gObj[aIndex].Dir;

				IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
				return;
			}
		
			if (g_IT_Event.CheckSkillRestraint(gObj[aIndex].m_nITR_Index, gObj[aIndex].MapNumber) != FALSE)
			{
				PMSG_TELEPORT_RESULT pTeleportResult;

				pTeleportResult.h.c = 0xC3;
				pTeleportResult.h.size = sizeof(pTeleportResult);
				pTeleportResult.h.headcode = S2C_TELEPORT;
				pTeleportResult.Type = 0;
				pTeleportResult.Unk = 0;
				pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
				pTeleportResult.MapX = gObj[aIndex].X;
				pTeleportResult.MapY = gObj[aIndex].Y;
				pTeleportResult.Dir = gObj[aIndex].Dir;
						
				IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
				return;
			}
		}
	}

	if (ITL_MAP_RANGE(gObj[aIndex].MapNumber))
	{
		if (g_IllusionTempleLeagueEvent.GetIllusionTempleLeagueState(gObj[aIndex].MapNumber) == 1)
		{
			PMSG_TELEPORT_RESULT pTeleportResult;
			
			pTeleportResult.h.c = 0xC3;
			pTeleportResult.h.size = sizeof(pTeleportResult);
			pTeleportResult.h.headcode = S2C_TELEPORT;
			pTeleportResult.Type = 0;
			pTeleportResult.Unk = 0;
			pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
			pTeleportResult.MapX = gObj[aIndex].X;
			pTeleportResult.MapY = gObj[aIndex].Y;
			pTeleportResult.Dir = gObj[aIndex].Dir;

			IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
			return;
		}
	}

	if (IT_MAP_RANGE(gObj[aIndex].MapNumber))
	{
		if (g_IT_Event.GetIllusionTempleState(gObj[aIndex].MapNumber) == 1)
		{
			PMSG_TELEPORT_RESULT pTeleportResult;
			
			pTeleportResult.h.c = 0xC3;
			pTeleportResult.h.size = sizeof(pTeleportResult);
			pTeleportResult.h.headcode = S2C_TELEPORT;
			pTeleportResult.Type = 0;
			pTeleportResult.Unk = 0;
			pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
			pTeleportResult.MapX = gObj[aIndex].X;
			pTeleportResult.MapY = gObj[aIndex].Y;
			pTeleportResult.Dir = gObj[aIndex].Dir;

			IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
			return;
		}
	}

	if(CC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE) //season 4.0 add-on (fix)
	{
		if(g_ChaosCastle.GetCurrentState(gObj[aIndex].m_cChaosCastleIndex) == 3)
		{
			PMSG_TELEPORT_RESULT pTeleportResult;

			pTeleportResult.h.c = 0xC3;
			pTeleportResult.h.size = sizeof(pTeleportResult);
			pTeleportResult.h.headcode = S2C_TELEPORT;
			pTeleportResult.Type = 0;
			pTeleportResult.Unk = 0;
			pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
			pTeleportResult.MapX = gObj[aIndex].X;
			pTeleportResult.MapY = gObj[aIndex].Y;
			pTeleportResult.Dir = gObj[aIndex].Dir;
			IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
			return;
		}
	}

	if (gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL && g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		if (g_ChaosCastleFinal.GetCurrentState() == 3)
		{
			PMSG_TELEPORT_RESULT pTeleportResult;

			pTeleportResult.h.c = 0xC3;
			pTeleportResult.h.size = sizeof(pTeleportResult);
			pTeleportResult.h.headcode = S2C_TELEPORT;
			pTeleportResult.Type = 0;
			pTeleportResult.Unk = 0;
			pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
			pTeleportResult.MapX = gObj[aIndex].X;
			pTeleportResult.MapY = gObj[aIndex].Y;
			pTeleportResult.Dir = gObj[aIndex].Dir;
			IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
			return;
		}
	}

	// S22 IGC.GameServer_R_dump.exe sub_1405F5EC0 (1405F60CB): the Doppelganger renewal maps 0x52..0x5A always refuse the teleport,
	// whatever the room state (the old CDoppelGanger::CanTeleport play state test is not in S22)
	if(DG_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
	{
		PMSG_TELEPORT_RESULT pTeleportResult;

		pTeleportResult.h.c = 0xC3;
		pTeleportResult.h.size = sizeof(pTeleportResult);
		pTeleportResult.h.headcode = S2C_TELEPORT;
		pTeleportResult.Type = 0;
		pTeleportResult.Unk = 0;
		pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
		pTeleportResult.MapX = gObj[aIndex].X;
		pTeleportResult.MapY = gObj[aIndex].Y;
		pTeleportResult.Dir = gObj[aIndex].Dir;
		IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
		return;
	}

	if ( lpMsg->MoveNumber == 0 )
	{
		BYTE x = lpMsg->MapX;
		BYTE y = lpMsg->MapY;

		if ( gObjCheckTeleportArea(aIndex, x, y) == FALSE )
		{
			// S22 IGC.GameServer_R_dump.exe sub_1405F5EC0 (1405F61D7): the log also carries the map number
			g_Log.AddC(TColor::Red,  "[%s][%s] Try Teleport Not Move Area [%d][%d,%d]",
				gObj[aIndex].AccountID, gObj[aIndex].Name,
				gObj[aIndex].MapNumber, x, y);

			PMSG_TELEPORT_RESULT pTeleportResult;

			pTeleportResult.h.c = 0xC3;
			pTeleportResult.h.size = sizeof(pTeleportResult);
			pTeleportResult.h.headcode = S2C_TELEPORT;
			pTeleportResult.Type = 0;
			pTeleportResult.Unk = 0;
			pTeleportResult.MapNumber = GetClientMapNumber(gObj[aIndex].MapNumber);
			pTeleportResult.MapX = gObj[aIndex].X;
			pTeleportResult.MapY = gObj[aIndex].Y;
			pTeleportResult.Dir = gObj[aIndex].Dir;

			IOCP.DataSend(aIndex, (LPBYTE)&pTeleportResult, pTeleportResult.h.size);
			return;
		}

		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
		{
			if (gObj[aIndex].MapNumber == MAP_INDEX_CASTLESIEGE)
			{
				if (g_CastleSiege.CheckTeleportMagicAxisY(gObj[aIndex].Y, x, y) == FALSE)
				{
					y = gObj[aIndex].Y;
				}
			}
		}

		CMagicInf * lpMagic;
		PMSG_MAGICATTACK_RESULT pAttack;
		WORD MagicNumber = 6;
		PHeadSetBE((LPBYTE)&pAttack, S2C_MAGIC_ATTACK, sizeof(pAttack));
		pAttack.MagicNumberH = SET_NUMBERH(MagicNumber);
		pAttack.MagicNumberL = SET_NUMBERL(MagicNumber);
		pAttack.SourceNumberH = SET_NUMBERH(aIndex);
		pAttack.SourceNumberL = SET_NUMBERL(aIndex);
		pAttack.TargetNumberH = SET_NUMBERH(aIndex);
		pAttack.TargetNumberL = SET_NUMBERL(aIndex);

		lpMagic = gObjGetMagicSearch(&gObj[aIndex], 6);

		if ( lpMagic )
		{
			// S22 IGC.GameServer_R_dump.exe sub_1405F5EC0 (1405F6325): the skill delay of the teleport is checked, a failure ends the request
			if (lpObj->m_PlayerData->SkillDelay.Check(aIndex, lpMagic->m_Skill, lpMagic->m_Level) == FALSE)
			{
				return;
			}

			int usemana = gObjMagicManaUse(&gObj[aIndex], lpMagic);
			
			if ( usemana >= 0 )
			{
				int usebp = gObjMagicBPUse(&gObj[aIndex], lpMagic);
			
				if ( usebp >= 0 )
				{
					if ( gObj[aIndex].Type == OBJ_USER )
						IOCP.DataSend(aIndex, (LPBYTE)&pAttack, pAttack.h.size);

					MsgSendV2(&gObj[aIndex], (LPBYTE)&pAttack, pAttack.h.size);
					gObjTeleportMagicUse(aIndex, x, y);
					gObj[aIndex].Mana = usemana;
					gObj[aIndex].BP = usebp;
					GCManaSend(gObj[aIndex].m_Index, gObj[aIndex].Mana, -1, 0, gObj[aIndex].BP);
				}
			}
		}
	}

	// S22 IGC.GameServer_R_dump.exe sub_1405F5EC0 (1405F63FD): only on the instance server; the quest zone entrance (0x72) moves
	// straight through the requested gate, the Imperial Guardian maps go to the next zone portal
	if (g_ConfigRead.server.GetServerType() == SERVER_INSTANCE)
	{
		if (lpObj->MapNumber == MAP_INDEX_QUEST_ZONE_ENTRANCE)
		{
			gObjMoveGate(aIndex, lpMsg->MoveNumber);
			return;
		}

		if ( IMPERIAL_MAP_RANGE(gObj[aIndex].MapNumber) == TRUE )
		{
			int nCurrentZoneIndex = g_ImperialGuardian.GetCurrentZoneIndex(aIndex);

			if ( nCurrentZoneIndex >= 0 )
			{
				g_ImperialGuardian.CGEnterPortal(aIndex, nCurrentZoneIndex+1);
			}
		}
	}

	if (lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 6)
	{
		return;
	}

	if ( gGateC.IsInGate(aIndex, lpMsg->MoveNumber) )
	{
		gObjMoveGate(aIndex, lpMsg->MoveNumber);
		return;
	}

	gObjClearViewport(&gObj[aIndex]);

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		if (gObj[aIndex].MapNumber == MAP_INDEX_CASTLESIEGE)
		{
			if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
			{
				g_CastleSiege.NotifySelfCsJoinSide(aIndex);
				g_CastleSiege.NotifyCsSelfLeftTime(aIndex);
			}
		}
	}
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14066E5C0: self-defense consumers use the producer's QWORD monotonic clock.
void GameProtocol::CGReqMapMove(PMSG_REQ_MAPMOVE* lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	PMSG_ANS_MAPMOVE pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0x8E, 0x03, sizeof(pMsg));

	pMsg.btResult = 0;

	// dump 1405F65BC / 1405F65C9 / 1405F65D0: packet time, users only, not closing
	if (this->PacketCheckTime(iIndex) == FALSE || lpObj->Type != OBJ_USER || lpObj->CloseType != -1)
	{
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (g_KeyGenerater.CheckKeyValue(lpObj->m_PlayerData->m_dwMapMoveKeyValue, lpMsg->dwBlockKey) == FALSE)
	{
		pMsg.btResult = 12;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->Connected < PLAYER_PLAYING)
	{
		pMsg.btResult = 11;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->Teleport != 0)
	{
		pMsg.btResult = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	// dump 1405F6643: a dead character cannot warp either
	if (lpObj->Live == FALSE || (lpObj->m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false))
	{
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	// dump 1405F666A: PlayerKillSystem.xml PKCanUseMapMovefor the outlaws (697), SelfDefenseActive CanWarp for a minute after
	// a self defense on a map with it (42)
	if (lpObj->m_PK_Level >= 5 && g_ConfigRead.pk.bPkCanUseMapMove == false)
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 697), iIndex, 1);
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (GetTickCount64() - lpObj->MySelfDefenseTime < 60000 && g_MapAttr.IsSelfDefenseActive(lpObj->MapNumber) == true &&
		g_ConfigRead.pk.bSelfDefenseCanWarp == false)
	{
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 42), iIndex, 1);
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveReq_2 == true || lpObj->m_bMapSvrMoveQuit == true || lpObj->m_State == 32)
	{
		g_Log.Add("[CGReqMapMove] MapServerMove User. Can't Move. return!! [%s], IP [%s] ",
				  lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	// dump 1405F6753: Plugins\CustomMapRequirements.xml of the destination map of the warp, charged when there
	if (g_CustomMapRequirements.IsEnabled() == true)
	{
		LPMOVE_COMMAND_DATA lpMoveData = gMoveCommand.GetMoveCommandData(lpMsg->wMapIndex);

		if (lpMoveData != NULL)
		{
			short sX = 0;
			short sY = 0;
			short sLevel = 0;
			BYTE btMap = 0;
			BYTE btDir = 0;

			gGateC.GetGate(lpMoveData->GateNumber, sX, sY, btMap, btDir, sLevel);

			if (g_CustomMapRequirements.IsRequirementMap(btMap) == true)
			{
				if (g_CustomMapRequirements.CheckRequirement(iIndex, btMap) == false)
				{
					pMsg.btResult = 2;
					IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
					return;
				}

				g_CustomMapRequirements.ChargeRequirement(iIndex, btMap);
			}
		}
	}

	if (lpObj->m_PlayerData->m_bPStoreOpen == true) // dump 1405F67F5: S22 closes the store
	{
		g_PersonalStore.CloseStore(iIndex);
	}

	if (lpObj->m_IfState.use == 1 && lpObj->m_IfState.type == 6)
	{
		pMsg.btResult = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->DieRegen == TRUE)
	{
		pMsg.btResult = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->RegenOk != FALSE)
	{
		pMsg.btResult = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (pMsg.btResult)
	{
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (LuaPlugin_OnMapMoveRequest(iIndex, lpMsg->wMapIndex) != 0) // Plugins\LuaAPI (dump 1405F6900): blocking sends nothing back
	{
		return;
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

	if (lpMsg->btEventType != 0xFF) // dump 1405F6895: S22 warp to an event square
	{
		gMoveCommand.MoveEventSquare(lpObj, lpMsg->btEventType);
		return;
	}

	gMoveCommand.Move(lpObj, lpMsg->wMapIndex);
}

void GameProtocol::GCSendMapMoveCheckSum(LPOBJ lpObj)
{
	PMSG_MAPMOVE_CHECKSUM pMsg;

	pMsg.dwKeyValue = lpObj->m_PlayerData->m_dwMapMoveKeyValue;
	PHeadSubSetB((LPBYTE)&pMsg, 0x8E, 0x01, sizeof(pMsg));

	IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGTargetTeleportRecv(PMSG_TARGET_TELEPORT * lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	if ( gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_STONE) || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_STUN) || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_SLEEP) ||
		gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_FREEZE_2) || gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_EARTH_BINDS))
		return;

	CMagicInf * lpMagic;
	BYTE x;
	BYTE y;
	x = lpMsg->MapX;
	y = lpMsg->MapY;
	int iTargetIndex = MAKE_NUMBERW(lpMsg->NumberL, lpMsg->NumberH);	// #error? parameters inverse?

	if ( !gObjIsConnectedGP(iTargetIndex) )
	{
		g_Log.AddC(TColor::Red,  "[%s][%s] Try Target Teleport Not Move Area [%d,%d]",
			gObj[aIndex].AccountID, gObj[aIndex].Name, x, y);

		return;
	}

	if ( ITL_MAP_RANGE(gObj[iTargetIndex].MapNumber))
	{
		if (g_IllusionTempleLeagueEvent.CheckRelics(iTargetIndex))
		{
			return;
		}
	}

	if ( IT_MAP_RANGE(gObj[iTargetIndex].MapNumber))
	{
		if (g_IT_Event.CheckRelics(iTargetIndex))
		{
			return;
		}
	}

	if ( gObj[aIndex].PartyNumber != gObj[iTargetIndex].PartyNumber ||
		 gObj[aIndex].PartyNumber == -1 ||
		 gObj[iTargetIndex].PartyNumber == -1)
	{
		return;
	}

	if ( !gObjCheckTeleportArea(iTargetIndex, x, y))
	{
		g_Log.AddC(TColor::Red,  "[%s][%s] Try Target Teleport Not Move Area [%d,%d]",
			gObj[aIndex].AccountID, gObj[aIndex].Name, x, y);

		return;
	}

	PMSG_MAGICATTACK_RESULT pAttack;

	PHeadSetBE((LPBYTE)&pAttack, S2C_MAGIC_ATTACK, sizeof(pAttack));
	WORD MagicNumber = AT_SKILL_TARGET_TELEPORT;
	pAttack.MagicNumberH = SET_NUMBERH(MagicNumber);
	pAttack.MagicNumberL = SET_NUMBERL(MagicNumber);
	pAttack.SourceNumberH = SET_NUMBERH(aIndex);
	pAttack.SourceNumberL = SET_NUMBERL(aIndex);
	pAttack.TargetNumberH = SET_NUMBERH(iTargetIndex);	// #error? parameters inverse?
	pAttack.TargetNumberL = SET_NUMBERL(iTargetIndex);	// #error? parameters inverse?
	lpMagic = gObjGetMagicSearch(&gObj[aIndex], AT_SKILL_TARGET_TELEPORT);

	if ( lpMagic )
	{
		int usemana = gObjMagicManaUse(&gObj[aIndex], lpMagic);

		if ( usemana >= 0 )
		{
			int usebp = gObjMagicBPUse(&gObj[aIndex], lpMagic);
			
			if ( usebp >= 0 )
			{
				if ( gObj[aIndex].Type == OBJ_USER )
					IOCP.DataSend(aIndex, (LPBYTE)&pAttack, pAttack.h.size);

				MsgSendV2(&gObj[aIndex], (LPBYTE)&pAttack, pAttack.h.size);
				gObjTeleportMagicUse(iTargetIndex, x, y);
				gObj[aIndex].Mana = usemana;
				gObj[aIndex].BP = usebp;
				GCManaSend(gObj[aIndex].m_Index, gObj[aIndex].Mana, -1, 0, gObj[aIndex].BP);
				
				return;
			}
		}
	}
}




// S22 IGC.GameServer_R_dump.exe sub_1405F6EB0: C3:4C teleport result (our instance maps 200..255 fit the BYTE map number)
void GameProtocol::GCTeleportSend(LPOBJ lpObj, WORD MoveNumber, BYTE MapNumber, BYTE MapX, BYTE MapY, BYTE Dir)
{
	PMSG_TELEPORT_RESULT pMsg;

	if ( lpObj->Type != OBJ_USER )
		return;

	pMsg.h.c = 0xC3;
	pMsg.h.size = sizeof(pMsg);
	pMsg.h.headcode = S2C_TELEPORT;
	if(MoveNumber > 0)
	{
		pMsg.Type = 1; // Warp (S22: a3 != 0)
	}
	else
	{
		pMsg.Type = 0; // Teleportacja
	}
	pMsg.MapNumber = GetClientMapNumber(MapNumber);
	pMsg.Unk = 0;
	pMsg.MapX = MapX;
	pMsg.MapY = MapY;
	pMsg.Dir = Dir;
	// mapserver

	// dump 1405F6EFA: a map of 200 and up is only sent as the base map of an instance of the instance server
	if ( MapNumber >= MAX_NUMBER_MAP && (g_ConfigRead.server.GetServerType() != SERVER_INSTANCE || IS_INSTANCE_MAP(MapNumber) == FALSE) )
	{
		g_Log.Add("[INSTANCE][ERROR] GCTeleportSend, send map number is invalid. [%s][%s](cur map:%d)(%d)", lpObj->AccountID, lpObj->Name, lpObj->MapNumber, MapNumber);
		return;
	}

	IOCP.DataSend(lpObj->m_Index, (UCHAR*)&pMsg, pMsg.h.size);

	gObjViewportClose(lpObj);	// dump 1405F6F53 (the callers create it again too)
	gObjViewportListProtocolCreate(lpObj);

	gObjSetWalkCheckPosition(lpObj, MapX, MapY, MapNumber);	// dump 1405F6F60

	if (lpObj->m_iHandshakePlatform == 1)	// dump 1405F6F8B: a mobile client also gets the monster list of the map
	{
		gMSetBase.SendMapMonsterList(lpObj->m_Index);	// 14054A600
	}

	if ( g_HuntPointSystem.IsEnable() == true )	// 1405F6FA2
	{
		g_HuntPointSystem.GCSendInfo(lpObj->m_Index);
	}
}

// dump 1405F7040: skills that never come by the multi-target attack
static bool IsBeattackIgnoredSkill(int iSkill)
{
	static const int s_Skill[] = { 41, 42, 43, 293, 294, 330, 332, 333, 339, 342, 781, 782, 811, 1159, 1160, 2071 };

	for (int i = 0; i < sizeof(s_Skill) / sizeof(int); i++)
	{
		if (s_Skill[i] == iSkill)
		{
			return true;
		}
	}

	int iBase = g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(iSkill);

	return iBase == 331 || iBase == 336 || iBase == 812;
}

// dump 1405F7040: skills of the multi-target attack (5th tree 2068 / 2109, 4th tree, master level by base skill, the rest)
static bool IsBeattackSkill(int iSkill)
{
	int iUseType = MagicDamageC.GetSkillUseType(iSkill);

	if (iUseType == 13 || iUseType == 14)
	{
		return iSkill == 2068 || iSkill == 2109;
	}

	if (iUseType >= 7 && iUseType <= 9)
	{
		return iSkill == 1078 || iSkill == 1081 || iSkill == 1088 || iSkill == 1092 || iSkill == 1148 || iSkill == 1149 || iSkill == 1150 ||
			iSkill == 1158 || iSkill == 1211 || iSkill == 1508;
	}

	if (g_MasterLevelSkillTreeSystem.CheckMasterLevelSkill(iSkill))
	{
		static const int s_Base[] = {
			326, 327, 328, 329, 330, 331, 332, 333, 336, 337, 339, 340, 342, 343, 344, 346, 356, 360, 363,
			378, 379, 380, 381, 382, 383, 384, 385, 386, 387, 388, 389, 391, 392, 393, 403, 404, 406, 411, 413, 414, 415, 416, 417,
			418, 419, 420, 424, 425, 426, 427, 428, 429, 430, 431, 432, 433, 441,
			459, 460, 461, 462, 463, 466, 468, 469, 470, 472, 479, 480, 481, 482, 483, 484, 486, 487, 488, 489, 490, 491, 492, 493,
			494, 495, 496, 497, 508, 509, 510, 512,
			514, 516, 518, 519, 520, 521, 523, 524, 539, 551, 552, 554, 555, 556, 558, 559, 560, 561, 562, 563, 564, 565, 566, 567,
			575, 577, 687, 688, 690, 691, 692, 693, 695, 696, 697, 698, 699, 700, 701, 703, 706, 748, 749, 750, 751,
			779, 780, 807, 809, 811, 812, 820, 821, 822, 923 };
		int iBase = g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(iSkill);

		for (int i = 0; i < sizeof(s_Base) / sizeof(int); i++)
		{
			if (s_Base[i] == iBase)
			{
				return true;
			}
		}

		return false;
	}

	static const int s_Skill[] = { 5, 8, 9, 10, 12, 13, 14, 24, 41, 42, 43, 47, 50, 52, 55, 78, 271, 272, 273, 274, 275, 276, 277, 279,
		283, 284, 285, 292, 723, 724, 725, 726, 727, 728, 729, 730, 731, 732, 733, 734, 735, 736, 737, 738, 739, 1501, 2001, 2107 };

	for (int i = 0; i < sizeof(s_Skill) / sizeof(int); i++)
	{
		if (s_Skill[i] == iSkill)
		{
			return true;
		}
	}

	return false;
}

void GameProtocol::CGBeattackRecv(unsigned char* lpRecv, int aIndex, int magic_send)
{
	if (aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax() - 1)
	{
		return;
	}

	// Set the lpRecv to a Predeterminated Packet (dump 1405F7040: the head code is not checked, the client sends C1 40 and the
	// monsters C1 DF)
	PMSG_BEATTACK_COUNT * lpCount = (PMSG_BEATTACK_COUNT *)lpRecv;

	// Check if the count is leess than 1
	if (lpCount->Count < 1)
	{
		g_Log.Add("error-L3 %s %d", __FILE__, __LINE__);
		return;
	}

	// Set the Max limitation to 5
	if (lpCount->Count > 5)
	{
		lpCount->Count = 5;
	}

	// Set the Start of the Offset
	int lOfs = sizeof(PMSG_BEATTACK_COUNT);
	CMagicInf * lpMagic;
	int tNumber;
	PMSG_BEATTACK * lpMsg;

	// Set lpMagic according
	// if aIndex is OBJ_USER
	// or if it is OBJ_MONSTER
	if (gObj[aIndex].Type == OBJ_USER)
	{
		BYTE attr = MapC[gObj[aIndex].MapNumber].GetAttr(gObj[aIndex].X, gObj[aIndex].Y);

		if ((attr & 1) == 1) //safezone
		{
			gObjSetPosition(aIndex, gObj[aIndex].X, gObj[aIndex].Y);
			return;
		}
		//season 4.5 add-on end

		WORD MagicNumber = MAKE_NUMBERW(lpCount->MagicNumberH, lpCount->MagicNumberL);

		lpMagic = gObjGetMagicSearch(&gObj[aIndex], MagicNumber);

		if (lpMagic == NULL)
		{
			return;
		}

		// S22 IGC.GameServer_R_dump.exe sub_1405F7040 (1405F716A..1405F7252): out of the projectile skills (284, 750 / 751, 820..822,
		// 1149, 1211, 2001) a skill still in cooldown (CSkillDelay::Check 14063C4E0) only goes on with its ability card / 4th tree
		// enhancement 1019 above 0, as in CObjUseSkill::CheckSkillUse
		int iSkill = lpMagic->m_Skill;

		if (iSkill != 2001 && (iSkill < 820 || iSkill > 822) && iSkill != 1211 && iSkill != 284 && iSkill != 750 && iSkill != 751 && iSkill != 1149 &&
			gObj[aIndex].m_PlayerData->SkillDelay.Check(aIndex, lpMagic->m_Skill, lpMagic->m_Level) == FALSE)
		{
			float fNoCooldown = 0.0f;

			if (g_AbilityCard.IsTreeSkill(lpMagic->m_Skill) == true)
			{
				fNoCooldown = g_AbilityCard.GetSkillEnhanceValue(&gObj[aIndex], lpMagic->m_Skill, 1019);
			}
			else if (g_SkillTree4th.IsTreeSkill(lpMagic->m_Skill) == true)
			{
				fNoCooldown = g_SkillTree4th.GetSkillEnhanceValue(&gObj[aIndex], lpMagic->m_Skill, 1019);
			}

			if (fNoCooldown <= 0.0f)
			{
				return;
			}
		}
	}
	else
	{
		WORD MagicNumber = MAKE_NUMBERW(lpCount->MagicNumberH, lpCount->MagicNumberL);

		lpMagic = gObjGetMagic(&gObj[aIndex], MagicNumber);
	}

	if (gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false)
		return;

	// Check if there is Magic
	if (lpMagic == NULL)
	{
		return;
	}

	if (gObj[aIndex].Teleport && gObjUseSkill.IsSkillUseTeleport(lpMagic->m_Skill) == false)	// SkillUseTeleport.xml
		return;

	// dump 1405F7040: skills that never come by the multi-target attack
	if (IsBeattackIgnoredSkill(lpMagic->m_Skill) == true)
	{
		return;
	}

	if (gObj[aIndex].Type == OBJ_USER)
	{
		// Check if Player can use Magic
		// Acording to its Class
		if (MagicDamageC.SkillGetRequireClass(gObj[aIndex].Class,
			gObj[aIndex].m_PlayerData->ChangeUP,
			lpMagic->m_Skill) < 1)
		{
			// It's not his magic [%s][%s] .
			g_Log.AddC(TColor::Red, "It is not his magic [%s][%s][%d]",
				gObj[aIndex].AccountID,
				gObj[aIndex].Name,
				lpMagic->m_Skill);

			gObjUserKill(aIndex);
			return;
		}

		// Check the time cast Spell
		// No longer that 8 seconds
		if ((GetTickCount() - gObj[aIndex].UseMagicTime) > 8000 && lpMagic->m_Skill != 284 && (lpMagic->m_Skill < 750 || lpMagic->m_Skill > 751) &&
			(lpMagic->m_Skill < 820 || lpMagic->m_Skill > 822))
		{
			g_Log.AddC(TColor::Red, "Too long time passed after casting magic [%s][%s] (%d)(%d)",
				gObj[aIndex].AccountID,
				gObj[aIndex].Name,
				lpMagic->m_Skill,
				GetTickCount() - gObj[aIndex].UseMagicTime);

			return;
		}

		// S22 (dump CGBeattackRecv_2): BeAttack packets of one cast, AntiHack.ini BeAttackEffectPositionCheckMaxCount
		if (lpMagic->m_Skill != 24 && lpMagic->m_Skill != 414 && lpMagic->m_Skill != 418 && lpMagic->m_Skill != 1081 &&
			gObj[aIndex].UseMagicCount >= g_ConfigRead.antihack.BeAttackEffectPositionCheckMaxCount)
		{
			if (gObj[aIndex].Type == OBJ_USER)
			{
				gObjBeAttackSkillCheck(aIndex, lpMagic->m_Skill);
			}

			g_Log.Add("[Effect Position Check] Too many magic attack count [%s][%s](%d) cnt: %d",
				gObj[aIndex].AccountID, gObj[aIndex].Name, lpMagic->m_Skill, gObj[aIndex].UseMagicCount);
			return;
		}

		gObj[aIndex].UseMagicCount++;
	}

	// Avoid Attack out of the predeterminated
	// Magic need to be one of the followingla
	//	
	//	8	"Twister"
	//	9	"Evil Spirit"
	//	10	"Hellfire"
	//	13	"Blast"
	//	14	"Inferno"
	//	5	"Flame"
	//	24	"Triple Shot"
	//	50	"Flame of Evil(Monster)"
	//	12	"Aquaflash"
	//	41	"Twisting Slash"
	//	47	"Impale"
	//	43	"Death Stab"
	//	42	"Rageful Blow"
	//	52	"Penetration"
	//	55	"Fire Slash"
	//	78	"#Unknown"
	//  Master Triple Shot
	//  Master CometFall
	//  Master FireSlash
	//  235 "Five Shot"

	if (IsBeattackSkill(lpMagic->m_Skill) == false)
	{
		g_Log.Add("Magic Attack Error: Invalid Skill: %d (%s)(%d)", lpMagic->m_Skill, __FILE__, __LINE__);
		return;
	}

	if (lpMagic->m_Skill == 24 || lpMagic->m_Skill == 78 || g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 414 || g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 518
		|| lpMagic->m_Skill == 418 || lpMagic->m_Skill == 520 || lpMagic->m_Skill == 1081)
	{
		int NSAttackSerial = lpCount->Serial;

		if (gObj[aIndex].OSAttackSerial >= 255 && (gObj[aIndex].OSAttackSerial - lpCount->Serial) > 50)
		{
			gObj[aIndex].OSAttackSerial = -1;
		}

		if (NSAttackSerial > gObj[aIndex].OSAttackSerial)
		{
			gObj[aIndex].OSAttackSerial = NSAttackSerial;
			LPOBJ lpObj = &gObj[aIndex];
		}
	}

	if (lpMagic->m_Skill == 9 ||
		g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 385 ||
		g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 487 || lpMagic->m_Skill == 1078 || lpMagic->m_Skill == 1088)
	{
		if (gObj[aIndex].Class != CLASS_WIZARD && gObj[aIndex].Class != CLASS_MAGUMSA && gObj[aIndex].Class != CLASS_RUNEWIZARD)
		{
			return;
		}
	}

	if (bIsIgnorePacketSpeedHackDetect)
	{
		LPOBJ lpObj = &gObj[aIndex];

		if (lpObj->m_SpeedHackPenalty > 0)
		{
			lpObj->m_SpeedHackPenalty--;
			return;
		}
	}

	LPOBJ lpObj = &gObj[aIndex];

	int lOfs2 = lOfs;
	int pTargetNumber[128];

	// S22 IGC.GameServer_R_dump.exe sub_1405F7040 (1405F79B0..1405F7A78): the targets of the packet; from the second one on, a
	// monster farther from the first target (14069FED0, TX / TY) than the skill distance (CMagicDamage::GetSkillDistance
	// 140506410) is logged and dropped (-1)
	for (int i = 0; i < lpCount->Count; i++)
	{
		lpMsg = (PMSG_BEATTACK *)&lpRecv[lOfs2];
		pTargetNumber[i] = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);
		lOfs2 += sizeof(PMSG_BEATTACK);

		if (ObjectMaxRange(pTargetNumber[i]) == false || i < 1)
		{
			continue;
		}

		int iTargetDistance = (ObjectMaxRange(pTargetNumber[0]) == true) ? gObjCalDistanceTX(&gObj[pTargetNumber[0]], &gObj[pTargetNumber[i]]) : 0;
		int iSkillDistance = MagicDamageC.GetSkillDistance(lpMagic->m_Skill);

		if (gObj[pTargetNumber[i]].Type == OBJ_MONSTER && iTargetDistance > iSkillDistance)
		{
			g_Log.AddC(TColor::Red, "Possible BEATTACK distance hack detected [%s][%s] Skill: %d, Distance: %d/%d, Cnt:%d",
				lpObj->AccountID, lpObj->Name, lpMagic->m_Skill, iTargetDistance, iSkillDistance, lpCount->Count);

			pTargetNumber[i] = -1;
		}
	}

	// dump 1405F7A8A: the "[BEATTACK] %d \"%s\"" trace with the skill name (CMagicDamage 140505E20) goes to a log category of
	// TLog that our TLog has not, it is left out

	// dump 1405F7AE0: one pass per target of the list. The dump does not move its packet offset (r12) on to the next entry when
	// the target is out of range (1405F7AF1) or is skipped by the Castle Siege / Arca Battle side checks (1405F82B0), so the
	// magic key of the next targets is read from the wrong entry; the port reads each entry at its own offset
	for (int n = 0; n < lpCount->Count; n++)
	{
		lpMsg = (PMSG_BEATTACK *)&lpRecv[lOfs + (n * sizeof(PMSG_BEATTACK))];
		tNumber = pTargetNumber[n];

		if (ObjectMaxRange(tNumber) == false)
		{
			continue;
		}

		// dump 1405F7B09: Lightning Storm (1405A0490), its 4th tree enhancement (140091600) and Lightning Storm of Gale
		// (14028D900) hit around the packet position once, with the first target in range
		if (lpMagic->m_Skill == 285)
		{
			gObjUseSkill.SkillLightningStorm(aIndex, lpMagic, tNumber, lpCount->X, lpCount->Y);
			return;
		}

		if (lpMagic->m_Skill == 1150)
		{
			g_SkillTree4th.BeattackLightningStorm(aIndex, lpMagic, tNumber, lpCount->X, lpCount->Y);
			return;
		}

		if (lpMagic->m_Skill == 2068)
		{
			g_AbilityCard.BeattackLightningStorm(aIndex, lpMagic, tNumber, lpCount->X, lpCount->Y);
			return;
		}

		// dump 1405F7B2D: Evil Spirit (9, base 385 / 487, 1078, 1088) needs the key of its duration magic (obj+0xCB0
		// TDurMagicKeyChecker): without key the attack ends, with a key out of 1..59, older than 15 s or without hits left the
		// target is skipped. The dump only reads keys 1..59 (60 entries); the key range is checked here because our
		// TDurMagicKeyChecker accepts 60, one past its arrays
		if (lpMagic->m_Skill == 9 || g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 385 || g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 487 ||
			lpMagic->m_Skill == 1078 || lpMagic->m_Skill == 1088)
		{
			if (lpMsg->MagicKey == 0)
			{
				return;
			}

			if (lpMsg->MagicKey >= MAX_DUR_MAGIC_KEY || lpObj->DurMagicKeyChecker->IsValidDurationTime(lpMsg->MagicKey) == FALSE ||
				lpObj->DurMagicKeyChecker->IsValidCount(lpMsg->MagicKey) == FALSE)
			{
				continue;
			}
		}

		if (gWriteSkillLog)
		{
			g_Log.Add("Magic Attack3 : %d, serial = %d, Tgt =  %d, cnt = %d",
				lpMagic->m_Skill, lpCount->Serial, tNumber, lpCount->Count);
		}

		LPOBJ lpTarget = &gObj[tNumber];
		int iDistance = gObjCalDistance(lpObj, lpTarget);

		// dump 1405F7C2F: Triple Shot (24, base 414, 418, 1081) and Penetration (52, 416) are held to their skill distance
		if ((lpMagic->m_Skill == 24 || g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 414 || lpMagic->m_Skill == 418 || lpMagic->m_Skill == 1081 ||
			lpMagic->m_Skill == 52 || lpMagic->m_Skill == 416) && iDistance > MagicDamageC.GetSkillDistance(lpMagic->m_Skill))
		{
			continue;
		}

		if (iDistance > 13)
		{
			continue;
		}

		// dump 1405F7C94: a target repeated in the packet ends the attack (no log and no disconnection in the dump)
		for (int i = 0; i < lpCount->Count; i++)
		{
			if (i != n && pTargetNumber[i] == tNumber)
			{
				return;
			}
		}

		// dump 1405F7CAF: during the siege the same side is not hit on the Castle Siege map, unless CastleSiege.xml FriendlyFire
		if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && lpTarget->MapNumber == MAP_INDEX_CASTLESIEGE && g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE &&
			g_CastleSiege.m_bCastleSiegeFriendlyFire == FALSE && lpTarget->m_btCsJoinSide == lpObj->m_btCsJoinSide)
		{
			continue;
		}

		// dump 1405F7CFB: while the Arca Battle is played (state 7) the members of the same guild are not hit, unless
		// ArcaBattle.xml FriendlyFire
		if (g_ArcaBattle.IsArcaBattleServer() == TRUE && g_ArcaBattle.GetState() == ARCA_STATE_PLAYING && lpObj->Type == OBJ_USER && lpTarget->Type == OBJ_USER &&
			lpObj->m_PlayerData->lpGuild != NULL && lpTarget->m_PlayerData->lpGuild != NULL && lpObj->m_PlayerData->lpGuild->Number == lpTarget->m_PlayerData->lpGuild->Number &&
			g_ArcaBattle.IsFriendlyFire() == false)
		{
			continue;
		}

		if (tNumber >= 0 && tNumber < g_ConfigRead.server.GetObjectMax() - 1)
		{
			if (lpMagic->m_Skill == 55)	// dump: 4 hits, combo
			{
				gObjUseSkill.MaGumSkillDefenseDown(aIndex, tNumber, lpMagic->m_Level);
				BOOL bCombo = gComboAttack.CheckCombo(aIndex, lpMagic->m_Skill);

				for (int i = 0; i < 4; i++)
				{
					gObjAttack(lpObj, lpTarget, lpMagic, TRUE, 1, 0, bCombo, i, 0, TRUE, 4);
				}
			}

			else if (lpMagic->m_Skill == 283 || lpMagic->m_Skill == 748 || lpMagic->m_Skill == 749)	// Magic Arrow (dump 14059FBC0 / 140520C80)
			{
				gObjUseSkill.SkillMagicArrow(aIndex, lpMagic, tNumber);
			}

			// Plasma Ball / Sword Inertia / Dark Plasma and their master skills: the dump has one handler per skill family (14059FE50,
			// 1405A1590, 14059FF70, 140520F70, 1405227B0, 1405233E0) that only differ in the name of the invalid target log; ours
			// keeps them in one handler
			else if (lpMagic->m_Skill == 284 || lpMagic->m_Skill == 292 || lpMagic->m_Skill == 2001 ||
				lpMagic->m_Skill == 750 || lpMagic->m_Skill == 751 || lpMagic->m_Skill == 779 || lpMagic->m_Skill == 780 ||
				(lpMagic->m_Skill >= 820 && lpMagic->m_Skill <= 822))
			{
				gObjUseSkill.SkillProjectileHit(aIndex, lpMagic, tNumber);
			}

			else if (lpMagic->m_Skill == 78)	// dump 1405F7E59: Fire Scream (140596860), then a combo hit (1403732A0)
			{
				gObjUseSkill.SkillFireScream(aIndex, tNumber, lpMagic);

				if (gComboAttack.CheckCombo(aIndex, lpMagic->m_Skill) != FALSE)
				{
					gObjAttack(lpObj, lpTarget, lpMagic, TRUE, 1, 0, TRUE, 0, 0);
				}
			}

			else if (g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 490)	// dump 1405F7EC4: 4 hits as skill 55
			{
				g_MasterLevelSkillTreeSystem.MLS_MaGumSkillDefenseDown(aIndex, tNumber);

				for (int i = 0; i < 4; i++)
				{
					gObjAttack(lpObj, lpTarget, lpMagic, TRUE, 1, 0, FALSE, i, 0, TRUE, 4);
				}
			}

			else if (g_MasterLevelSkillTreeSystem.GetBaseMasterLevelSkill(lpMagic->m_Skill) == 493)	// dump 1405F7F29: 4 hits as skill 55
			{
				g_MasterLevelSkillTreeSystem.MLS_SkillMasteryDefenseDown(aIndex, tNumber, lpMagic);

				for (int i = 0; i < 4; i++)
				{
					gObjAttack(lpObj, lpTarget, lpMagic, TRUE, 1, 0, FALSE, i, 0, TRUE, 4);
				}
			}

			else if (lpMagic->m_Skill == 518 || lpMagic->m_Skill == 520)
			{
				g_MasterLevelSkillTreeSystem.MLS_FireScream(aIndex, tNumber, lpMagic);
			}

			else if (g_SkillTree4th.BeattackSkill(aIndex, lpMagic, tNumber) == true)
			{
			}

			else if (magic_send)	// dump 1405F8163: the combo of the skill (1403732A0)
			{
				BOOL bCombo = gComboAttack.CheckCombo(aIndex, lpMagic->m_Skill);

				gObjAttack(lpObj, lpTarget, lpMagic, TRUE, 1, 0, (bCombo != FALSE) ? TRUE : FALSE, 0, 0);
			}
			else if (lpMagic->m_Skill == 14 || lpMagic->m_Skill == 52)	// dump 1405F81AB: Inferno / Penetration keep their combo
			{
				BOOL bCombo = gComboAttack.CheckCombo(aIndex, lpMagic->m_Skill);

				gObjAttack(lpObj, lpTarget, lpMagic, FALSE, 1, 0, (bCombo != FALSE) ? TRUE : FALSE, 0, 0);
			}
			else
			{
				gObjAttack(lpObj, lpTarget, lpMagic, FALSE, 1, 0, FALSE, 0, 0);
			}
		}
	}
}

void GameProtocol::CGDurationMagicRecv(LPBYTE lpRecv, int aIndex)
{
	if(aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax()-1)
	{
		return;
	}

	PMSG_DURATION_MAGIC_RECV * lpMsg = (PMSG_DURATION_MAGIC_RECV *)(lpRecv);

	CMagicInf * lpMagic;
	LPOBJ lpObj = &gObj[aIndex];

	WORD MagicNumber = MAKE_NUMBERW(lpMsg->MagicNumberH, lpMsg->MagicNumberL);

	if ( lpObj->Teleport && gObjUseSkill.IsSkillUseTeleport(MagicNumber) == false )
	{
		return;
	}

	// dump 1405F8401: S22 coordinates are int, values over 255 are sent multiplied by 100
	int iX = lpMsg->X;
	int iY = lpMsg->Y;

	if ( iX > 255 )
	{
		iX /= 100;
	}

	if ( iY > 255 )
	{
		iY /= 100;
	}

	if ( gObj[aIndex].Type == OBJ_USER )
	{
		lpMagic = gObjGetMagicSearch(lpObj, MagicNumber);
	}
	else
	{
		lpMagic = gObjGetMagic( lpObj, MagicNumber);
	}

	if ( lpMagic == NULL )
	{
		return;
	}
	
	if ( lpObj->Type == OBJ_USER )
	{
		if ( MagicDamageC.CheckStatus(lpMagic->m_Skill, lpObj->m_PlayerData->GuildStatus) == FALSE )
		{
			g_Log.AddC(TColor::Red,  "[0x1E] CGDurationMagicRecv() - Invalid Status");	// #warning maybe protocol here change
			return;
		}

		if ( MagicDamageC.CheckKillCount(lpMagic->m_Skill, lpObj->m_btKillCount) < 0 )
		{
			g_Log.AddC(TColor::Red,  "[0x1E] CGDurationMagicRecv() - Invalid KillCount");
			return;
		}

		if (lpObj->m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false)
		{
			return;
		}

		// S22 (dump CGDurationMagicRecv): attack speed table / model
		if (g_AttackSpeedData.CheckAttack(aIndex, lpMagic->m_Skill, false) == false)
		{
			return;
		}

		// dump 1405F852E: the C1:D4 position that waited for a rush skill
		if (lpObj->m_PlayerData->m_bRushPositionPending == true && gObjUseSkill.IsRushSkill(lpMagic->m_Skill) == true)
		{
			PMSG_POSISTION_SET pMove;

			pMove.X = lpObj->m_PlayerData->m_btRushPositionX;
			pMove.Y = lpObj->m_PlayerData->m_btRushPositionY;

			this->RecvPositionSetProc(&pMove, aIndex);
			lpObj->m_PlayerData->m_bRushPositionPending = false;
		}
	}

	lpObj->UseMagicNumber = 0;

	// dump 1405F8585: no speed hack check for Triple Shot (24) and the skills 414 / 418 / 1081
	if ( lpMagic->m_Skill != 24 && lpMagic->m_Skill != 414 && lpMagic->m_Skill != 418 && lpMagic->m_Skill != 1081 )
	{
		if ( !gObjUseSkill.SpeedHackCheck(aIndex, lpMagic->m_Skill))	// dump 1405F85A9 passes the skill
		{
			return;
		}
	}

	if ( !gObjUseSkill.EnableSkill(lpMagic->m_Skill) )	// dump 1405F85C1 (14058DCA0)
	{
		return;
	}

	int aTargetIndex = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	// dump 1405F85DD: a valid target must be a playing user or a monster; any other index but 0xFFFF must be within the objects
	if ( ObjectMaxRange(aTargetIndex) == true )
	{
		if ( gObj[aTargetIndex].Connected != PLAYER_PLAYING || (gObj[aTargetIndex].Type != OBJ_USER && gObj[aTargetIndex].Type != OBJ_MONSTER) )
		{
			return;
		}
	}

	if ( aTargetIndex != 0xFFFF && aTargetIndex > g_ConfigRead.server.GetObjectMax() )
	{
		return;
	}

	gObjUseSkill.UseSkill(aIndex, lpMagic, (BYTE)iX, (BYTE)iY, lpMsg->Dir, lpMsg->TargetPos, aTargetIndex);

	if ( lpMsg->MagicKey )
		lpObj->DurMagicKeyChecker->SetDurationTime(lpMsg->MagicKey, GetTickCount());
}

// dump 140698660: maps where the Charm of Move can be used (none in a gens battle zone or on the instance server)
static bool IsCharmOfMoveMap(int iMapNumber)
{
	if (g_GensSystem.IsMapBattleZone(iMapNumber) == TRUE || g_ConfigRead.server.GetServerType() == SERVER_INSTANCE)
	{
		return false;
	}

	switch (iMapNumber)
	{
		case 0: case 1: case 2: case 3: case 4: case 6: case 7: case 8: case 10: case 33: case 37: case 38:
		case 51: case 56: case 57: case 112: case 113: case 122:
			return true;
	}

	return false;
}

// dump 1405F86E0 case 0x1A45: event maps where the Charm of Raise cannot be used, and die maps it cannot go back to
static bool IsCharmOfRaiseMap(int iMapNumber, int iDieMapNumber)
{
	// current map: Devil Square, Blood Castle, Chaos Castle, Kalima, Castle Siege / Land of Trials, Crywolf, Kanturu boss, Barracks
	if (iMapNumber == 9 || (iMapNumber >= 11 && iMapNumber <= 29) || iMapNumber == 30 || iMapNumber == 31 || iMapNumber == 32 ||
		iMapNumber == 36 || iMapNumber == 53)
	{
		return false;
	}

	if (iDieMapNumber == 9 || (iDieMapNumber >= 11 && iDieMapNumber <= 32) || iDieMapNumber == 36 || (iDieMapNumber >= 45 && iDieMapNumber <= 49) ||
		iDieMapNumber == 53 || (iDieMapNumber >= 82 && iDieMapNumber <= 90) || iDieMapNumber == 98 || iDieMapNumber == 99)
	{
		return false;
	}

	// current map, checked after the die map: Arca / Acheron, Debenter, Illusion Temple / Imperial Guardian
	if (iMapNumber == 91 || iMapNumber == 92 || (iMapNumber >= 95 && iMapNumber <= 97) || iMapNumber == 98 || iMapNumber == 99 ||
		(iMapNumber >= 45 && iMapNumber <= 49))
	{
		return false;
	}

	return true;
}

void GameProtocol::CGUseItemRecv(PMSG_USEITEM* lpMsg, int aIndex)
{
	int pos;
	CItem * citem;
	int iItemUseType = lpMsg->btItemUseType;

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	// Check User States
	if ( gObj[aIndex].m_IfState.use && gObj[aIndex].m_IfState.type != 3 )
	{
		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);

		g_Log.Add("[%s][%s] CGUseItemRecv()_If return %s %d",
			gObj[aIndex].AccountID,
			gObj[aIndex].Name,
			__FILE__, __LINE__);

		return;
	}

	if ( gObj[aIndex].m_PlayerData->m_bSecurityCheck == false && g_ConfigRead.data.common.CustomLockCaoz == false )	// dump 1405F86E0
	{
		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,521));
		return;
	}

	// Check if User is exiting
	if ( gObj[aIndex].CloseType != -1 )
	{
		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);

		g_Log.Add("[%s][%s] CGUseItemRecv()_CloseType return %s %d",
			gObj[aIndex].AccountID, 
			gObj[aIndex].Name,
			__FILE__, __LINE__);

		return;
	}

	// Fix Inventory Pointer
	if ( gObjFixInventoryPointer(aIndex) == false )
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d",
			__FILE__, __LINE__);
		//return;
	}

	// Check if there is a Transaction
	// Dupe
	if ( gObj[aIndex].pTransaction == 1 )
	{
		g_Log.Add("[%s][%s] CGUseItemRecv() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID,
			gObj[aIndex].Name,
			gObj[aIndex].m_IfState.type);

		return;
	}

	if ( g_NewPVP.IsObserver(gObj[aIndex]) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,319), aIndex, 1);
		return;
	}

	// Set Var Pos
	pos = lpMsg->inventoryPos;

	// Check if the pos is in bounds
	if ( pos > MAIN_INVENTORY_SIZE-1 )
	{
		// error : Location is over the range. %s/%d
		g_Log.Add("error: Location is over the range %s/%d", __FILE__, __LINE__);

		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);

		g_Log.Add("[%s][%s] CGUseItemRecv()_Inventory return %s %d",
			gObj[aIndex].AccountID,
			gObj[aIndex].Name,
			__FILE__, __LINE__);

		return;
	}

	// check if the item
	// have the same position
	// as the new position
	if ( lpMsg->inventoryPos == lpMsg->invenrotyTarget )
	{
		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);

		g_Log.Add("error-L1 : [%s][%s] CGUseItemRecv()_Pos return %s %d",
			gObj[aIndex].AccountID,
			gObj[aIndex].Name,
			__FILE__, __LINE__);

		return;
	}

	// S22 (dump 140694A30): a period item used on another of the same type joins both periods
	if ( lpMsg->invenrotyTarget < MAIN_INVENTORY_SIZE && gObj[aIndex].pInventory[pos].IsItem() == TRUE &&
		gObj[aIndex].pInventory[lpMsg->invenrotyTarget].m_Type == gObj[aIndex].pInventory[pos].m_Type &&
		g_PeriodItemEx.IsExtendableItem(gObj[aIndex].pInventory[pos].m_Type) == true )
	{
		g_PeriodItemEx.ExtendPeriodItem(&gObj[aIndex], pos, lpMsg->invenrotyTarget);
		return;
	}

	// S22 (dump CGUseItemRecv): a complete Monster Soul converter gives its reward of the category in btItemUseType
	if ( gObj[aIndex].pInventory[pos].IsItem() == TRUE && g_MonsterSoul.IsConverter(gObj[aIndex].pInventory[pos].m_Type) == true )
	{
		g_MonsterSoul.UseConverter(&gObj[aIndex], pos, lpMsg->btItemUseType);
		return;
	}

	// S22 (dump CGUseItemRecv): a wing voucher opens its exchange window
	if ( gObj[aIndex].pInventory[pos].IsItem() == TRUE && g_WingVoucherMng.IsVoucherItem(gObj[aIndex].pInventory[pos].m_Type) == true )
	{
		g_WingVoucherMng.GCSendWindowOpen(aIndex, pos);
		return;
	}

	// Set Pointer
	citem = &gObj[aIndex].pInventory[pos];

	// The item is ITEM
	if (citem->IsItem())
	{
		// Check the item Serial (dump 1405F8B79; S22 has no serial-0 item check, the 9.5 AntiHack.ini SerialZeroCheck)
		if (gObjInventorySearchSerialNumber(&gObj[aIndex],
			citem->GetNumber()) == FALSE)
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			g_Log.Add("error-L2 : CopyItem [%s][%s] return %s %d",
				gObj[aIndex].AccountID,
				gObj[aIndex].Name,
				__FILE__, __LINE__);

			return;
		}

		if (citem->m_serial && !gObjCanItemTouch(&gObj[aIndex], 1))
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			return;
		}

		// Plugins\LuaAPI onItemUse (dump 1405FDAF0): -1 fails the use, 1 = handled by the script, else the normal use
		int iLuaResult = LuaPlugin_OnItemUse(aIndex, citem, lpMsg->inventoryPos, lpMsg->invenrotyTarget);

		if (iLuaResult == -1)
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			return;
		}

		if (iLuaResult == 1)
		{
			return;
		}

		// S22 (dump CGUseItemRecv): delay between two potions of the same group, AntiHack.ini *PotionDelayTime
		if (gObjCheckPotionDelay(&gObj[aIndex], citem->m_Type) == false)
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			return;
		}

		if (g_JewelUpgradeSystem.UseJewel(&gObj[aIndex], pos, lpMsg->invenrotyTarget) == true)	// dump 140346CE0, Plugins\JewelUpgradeSystem.xml
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			return;
		}

		if (g_ExtendedOptionSystem.ApplyJewel(&gObj[aIndex], pos, lpMsg->invenrotyTarget) == true)	// dump 1400A65B0, Plugins\ExtendedOptionSystem.xml
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			GCInventoryItemOneSend(aIndex, pos);
			return;
		}

		if (g_ConsumeItem.UseItem(&gObj[aIndex], pos) == true)	// dump 14032F850, Plugins\ConsumeItem.xml
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			return;
		}

		if ((citem->m_Type >= ITEMGET(14, 0) && citem->m_Type <= ITEMGET(14, 6)) || (citem->m_Type >= ITEMGET(14, 35) && citem->m_Type <= ITEMGET(14, 40)))
		{
			g_SeasonPassMng.MissionProgress(aIndex, SEASONPASS_MISSION_USE_POTION, 1);	// dump CGUseItemRecv
		}

		if ((citem->m_Type >= ITEMGET(14, 0) && citem->m_Type <= ITEMGET(14, 3)) || citem->m_Type == ITEMGET(14, 70) || citem->m_Type == ITEMGET(14, 94))	// 14,94: dump 140694864
		{
			g_Labyrinth.CheckPlayMission(aIndex, 0, LAB_MISSION_NOT_USE_HEALTH_POTION);
		}
		else if ((citem->m_Type >= ITEMGET(14, 4) && citem->m_Type <= ITEMGET(14, 6)) || citem->m_Type == ITEMGET(14, 71))
		{
			g_Labyrinth.CheckPlayMission(aIndex, 0, LAB_MISSION_NOT_USE_MANA_POTION);
		}

		if (citem->m_Type == ITEMGET(14, 0) || // Apple
			citem->m_Type == ITEMGET(14, 1) ||
			citem->m_Type == ITEMGET(14, 2) ||
			citem->m_Type == ITEMGET(14, 3))
		{
			int tLife = (citem->m_Value * 10) - (gObj[aIndex].Level * 2);	// #formula

			if (tLife < 0)
			{
				tLife = 0;
			}

			int nAddRate = 0;

			switch (citem->m_Type)	// Common.ini [Potions]
			{
			case ITEMGET(14, 0):	// Apple
				nAddRate = g_ConfigRead.data.common.potion.AppleRecRate;
				break;
			case ITEMGET(14, 1):
				nAddRate = g_ConfigRead.data.common.potion.SmallHealingPotionRecRate;
				break;
			case ITEMGET(14, 2):
				nAddRate = g_ConfigRead.data.common.potion.HealingPotionRecRate;
				break;
			case ITEMGET(14, 3):
				nAddRate = g_ConfigRead.data.common.potion.LargeHealingPotionRecRate;
				break;
			}

			if (citem->m_Level >= 1)
			{
				nAddRate += g_ConfigRead.data.common.potion.HealPotionsRecBonus;
			}

			if (nAddRate > 100)
			{
				nAddRate = 100;
			}

			tLife += (int)(gObj[aIndex].MaxLife + gObj[aIndex].AddLife) * nAddRate / 100;

			if (gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_PARALYSIS) == TRUE)	// reduced effectiveness of potions
			{
				tLife = (int)(tLife / 10.0);
			}

			if (citem->m_Type == ITEMGET(14, 0))
			{
				if (citem->m_Level < 2)
				{
					gObj[aIndex].FillLife += tLife;
					tLife = 0;
				}
			}

			if (gObj[aIndex].FillLife > 0.0f)
			{
				gObj[aIndex].Life += gObj[aIndex].FillLife;

				if (gObj[aIndex].Life > (gObj[aIndex].MaxLife + gObj[aIndex].AddLife))
				{
					gObj[aIndex].Life = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
					gObj[aIndex].FillLife = 0;
				}

				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFF, 0, gObj[aIndex].iShield);
			}

			gObj[aIndex].FillLifeMax = tLife;
			gObj[aIndex].FillLife = tLife;

			if (citem->m_Type == ITEMGET(14, 0) && citem->m_Level < 2)
			{
				gObj[aIndex].FillLifeCount = 0;
			}
			else if (citem->m_Level == 1)
			{
				gObj[aIndex].FillLifeCount = 2;
			}
			else
			{
				gObj[aIndex].FillLifeCount = 3;
			}

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 4) ||	// Small Mana Potion
			citem->m_Type == ITEMGET(14, 5) ||
			citem->m_Type == ITEMGET(14, 6))
		{
			int tMana = (citem->m_Value * 10) - (gObj[aIndex].Level);	// #formula

			if (tMana < 0)
			{
				tMana = 0;
			}

			int nAddRate = 0;

			switch (citem->m_Type)	// Common.ini [Potions]
			{
			case ITEMGET(14, 4):	// Small Mana Potion
				nAddRate = g_ConfigRead.data.common.potion.SmallManaPotionRecRate;
				break;
			case ITEMGET(14, 5):	// Mana Potion
				nAddRate = g_ConfigRead.data.common.potion.ManaPotionRecRate;
				break;
			case ITEMGET(14, 6):	// Large Mana Potion
				nAddRate = g_ConfigRead.data.common.potion.LargeManaPotionRecRate;
				break;
			}

			if (citem->m_Level >= 1)
			{
				nAddRate += g_ConfigRead.data.common.potion.ManaPotionsRecBonus;
			}

			if (nAddRate > 100)
			{
				nAddRate = 100;
			}

			tMana += ((int)(gObj[aIndex].MaxMana + gObj[aIndex].AddMana)) * nAddRate / 100;

			if (gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_PARALYSIS) == TRUE)
			{
				tMana = (int)(tMana / 10.0);
			}

			gObj[aIndex].Mana += tMana;

			if (gObj[aIndex].Mana > (gObj[aIndex].MaxMana + gObj[aIndex].AddMana - 1.0f))
				gObj[aIndex].Mana = gObj[aIndex].MaxMana + gObj[aIndex].AddMana;

			GCManaSend(aIndex, gObj[aIndex].Mana, 0xFF, 0, gObj[aIndex].BP);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 38))	// Small Compound Potion 
		{
			int iShieldRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.SmallComplexPotionShieldRecRate);	// Common.ini [Potions]
			int iHPRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.SmallComplexPotionHPRecRate);
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * iShieldRate / 100;
			int iHPGage = (int)((gObj[aIndex].MaxLife + gObj[aIndex].AddLife) * iHPRate / 100.0);

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].FillLife > 0.0f)
			{
				gObj[aIndex].Life += gObj[aIndex].FillLife;

				if (gObj[aIndex].Life > (gObj[aIndex].MaxLife + gObj[aIndex].AddLife))
					gObj[aIndex].Life = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
			}

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].FillLife = iHPGage;
			gObj[aIndex].FillLifeMax = iHPGage;
			gObj[aIndex].FillLifeCount = 4;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;
			gObj[aIndex].iFillShieldCount = 4;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			g_Log.Add("[%s][%s]Use Compound Potion Lv1 - SD[%d] HP[%f] -> SD[%d] HP[%f]",
				gObj[aIndex].AccountID, gObj[aIndex].Name,
				gObj[aIndex].iShield, gObj[aIndex].Life,
				gObj[aIndex].iShield + iShieldGage, (double)(gObj[aIndex].Life + (float)iHPGage));
		}
		else if (citem->m_Type == ITEMGET(14, 39))	// Compound Potion 
		{
			int iShieldRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.ComplexPotionShieldRecRate);	// Common.ini [Potions]
			int iHPRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.ComplexPotionHPRecRate);
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * iShieldRate / 100;
			int iHPGage = (int)((gObj[aIndex].MaxLife + gObj[aIndex].AddLife) * iHPRate / 100.0);

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].FillLife > 0.0f)
			{
				gObj[aIndex].Life += gObj[aIndex].FillLife;

				if (gObj[aIndex].Life > (gObj[aIndex].MaxLife + gObj[aIndex].AddLife))
					gObj[aIndex].Life = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
			}

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].FillLife = iHPGage;
			gObj[aIndex].FillLifeMax = iHPGage;
			gObj[aIndex].FillLifeCount = 4;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;
			gObj[aIndex].iFillShieldCount = 4;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			g_Log.Add("[%s][%s]Use Compound Potion Lv2 - SD[%d] HP[%f] -> SD[%d] HP[%f]",
				gObj[aIndex].AccountID, gObj[aIndex].Name,
				gObj[aIndex].iShield, gObj[aIndex].Life,
				gObj[aIndex].iShield + iShieldGage, (double)(gObj[aIndex].Life + (float)iHPGage));
		}
		else if (citem->m_Type == ITEMGET(14, 40))	// Large Compound Potion 
		{
			int iShieldRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.LargeComplexPotionShieldRecRate);	// Common.ini [Potions]
			int iHPRate = gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.LargeComplexPotionHPRecRate);
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * iShieldRate / 100;
			int iHPGage = (int)((gObj[aIndex].MaxLife + gObj[aIndex].AddLife) * iHPRate / 100.0);

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].FillLife > 0.0f)
			{
				gObj[aIndex].Life += gObj[aIndex].FillLife;

				if (gObj[aIndex].Life > (gObj[aIndex].MaxLife + gObj[aIndex].AddLife))
					gObj[aIndex].Life = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
			}

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].FillLife = iHPGage;
			gObj[aIndex].FillLifeMax = iHPGage;
			gObj[aIndex].FillLifeCount = 4;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;
			gObj[aIndex].iFillShieldCount = 4;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			g_Log.Add("[%s][%s]Use Compound Potion Lv3 - SD[%d] HP[%f] -> SD[%d] HP[%f]",
				gObj[aIndex].AccountID, gObj[aIndex].Name,
				gObj[aIndex].iShield, gObj[aIndex].Life,
				gObj[aIndex].iShield + iShieldGage, (double)(gObj[aIndex].Life + (float)iHPGage));
		}
		else if (citem->m_Type == ITEMGET(14, 35))
		{
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.SmallSDPotionRecRate) / 100;	// Common.ini [Potions]

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].iFillShieldCount = 2;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 36))
		{
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.SDPotionRecRate) / 100;	// Common.ini [Potions]

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].iFillShieldCount = 2;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 37))
		{
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.LargeSDPotionRecRate) / 100;	// Common.ini [Potions]

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].iFillShieldCount = 2;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;

			GCSendEffectInfo(aIndex, 3);

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 8)) // Antidote
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			if (gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_POISON) == TRUE)
			{
				gObjRemoveBuffEffect(&gObj[aIndex], BUFFTYPE_POISON);
				gObj[aIndex].lpAttackObj = 0;
				GCMagicCancelSend(&gObj[aIndex], 1);
			}

			if (gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_FREEZE) == TRUE)
			{
				gObjRemoveBuffEffect(&gObj[aIndex], BUFFTYPE_FREEZE);
				gObj[aIndex].DelayActionTime = 0;
				gObj[aIndex].DelayLevel = 0;
				gObj[aIndex].lpAttackObj = 0;
				GCMagicCancelSend(&gObj[aIndex], 7);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 46))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_HALLOWEEN_BLESS);
		}
		else if (citem->m_Type == ITEMGET(14, 47))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_HALLOWEEN_ANGER);
		}
		else if (citem->m_Type == ITEMGET(14, 48))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_HALLOWEEN_CRY);
		}
		else if (citem->m_Type == ITEMGET(14, 49))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_HALLOWEEN_FOOD);
		}
		else if (citem->m_Type == ITEMGET(14, 50))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_HALLOWEEN_DRINK);
		}
		else if (citem->m_Type == ITEMGET(14, 85))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_CHERRYBLOSSOM_DRINK);
		}
		else if (citem->m_Type == ITEMGET(14, 86))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_CHERRYBLOSSOM_DUMPLING);
		}
		else if (citem->m_Type == ITEMGET(14, 87))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_CHERRYBLOSSOM_PETAL);
		}
		else if (citem->m_Type == ITEMGET(13, 81) || citem->m_Type == ITEMGET(13, 82))	// charms, period buffs (dump 1405FA100 / 1405FA1D6)
		{
			LPITEMEFFECT lpEffect = g_ItemAddOption.GetItemEffectData(citem->m_Type);

			if (lpEffect == NULL)
			{
				return;
			}

			int iDuration = lpEffect->iEffectValidTime;
			int iRemainTime = gObjGetItemBuffRemainTime(&gObj[aIndex], citem->m_Type);	// 14030B910: the time left is added, 50 days at most

			if (iRemainTime > 0)
			{
				iDuration += iRemainTime;

				if (iDuration > 4320000)
				{
					this->GCItemUseSpecialTimeSend(aIndex, 3, 0);
					return;
				}
			}

			if (gObjSearchItemMinus(&gObj[aIndex], pos, 1) != FALSE)	// as the dump: a stacked charm gives no buff (the charms do not stack)
			{
				return;
			}

			g_PeriodItemEx.SetPeriodItemInfo(&gObj[aIndex], citem->m_Type, 0, iDuration);
			gObjInventoryItemSet(aIndex, pos, -1);
			gObj[aIndex].pInventory[pos].Clear();
			GCInventoryItemDeleteSend(aIndex, pos, 1);
		}

		else if (citem->m_Type == ITEMGET(13, 43))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_PCS_MARK1);
		}

		else if (citem->m_Type == ITEMGET(13, 44))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_PCS_MARK2);
		}

		else if (citem->m_Type == ITEMGET(13, 45))
		{
			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			gObjAddBuffEffect(&gObj[aIndex], BUFFTYPE_PCS_MARK3);
		}

		else if (g_kJewelOfHarmonySystem.IsJewelOfHarmonyPurity(citem->m_Type) == TRUE && g_SocketOptionSystem.IsSocketItem(&gObj[aIndex].pInventory[lpMsg->invenrotyTarget]) == FALSE) //season4 add-on)
		{
			if (g_kJewelOfHarmonySystem.StrengthenItemByJewelOfHarmony(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}
		else if (citem->m_Type == ITEMGET(14,43) || citem->m_Type == ITEMGET(14,44))	// Refining Stones: bonus level of the harmony options (dump 140343B30)
		{
			if (g_HarmonyOptionRenewal.UseRefiningStone(aIndex, lpMsg->inventoryPos, lpMsg->invenrotyTarget) == true)
			{
				if (gObjSearchItemMinus(&gObj[aIndex], pos, 1) == FALSE)
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}

				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			}
			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}
		else if (citem->m_Type == LEGENDARY_MYSTERIOUS_STONE || citem->m_Type == LEGENDARY_MYSTERIOUS_STONE_2)	// Mysterious Stone (dump 0x1D59 / 0x1DA4)
		{
			LPOBJ lpObj = &gObj[aIndex];
			char szItemName[64];

			strcpy(szItemName, ItemAttribute[citem->m_Type].Name);

			if (g_LegendaryItem.UseMysteriousStone(lpObj, pos, lpMsg->invenrotyTarget) == false &&
				g_MasteryItem.UseMysteriousStone(lpObj, pos, lpMsg->invenrotyTarget) == false)	// dump 140450860
			{
				GCReFillSend(aIndex, lpObj->Life, 0xFD, 1, lpObj->iShield);
				return;
			}

			if (ItemAttribute[citem->m_Type].ItemOverlap > 0 && gObjSearchItemMinus(lpObj, pos, 1) != 0)
			{
				GCInventoryItemOneSend(aIndex, pos);
			}
			else
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				lpObj->pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			gObjCalCharacter.CalcCharacter(aIndex);

			char szMsg[256];
			sprintf(szMsg, Lang.GetText(gObj[aIndex].m_iLangID, 695), szItemName);
			GCServerMsgStringSend(szMsg, aIndex, 1);
		}
		else if (citem->m_Type >= ITEMGET(12,446) && citem->m_Type <= ITEMGET(12,448))	// magic bells (dump 1405F86E0 -> 1406906D0)
		{
			if (gObjUseMagicSolution(&gObj[aIndex], lpMsg->invenrotyTarget, pos) == FALSE)
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
			else
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (g_JewelsManager.IsCustomJewel(citem->m_Type) == true)	// Jewel of Dark Bless .. Jewel of Wisdom (JewelsManager.ini)
		{
			int iResult = g_JewelsManager.UseJewel(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget);

			if (iResult == JEWEL_USE_INVALID)
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
			else
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if ((citem->m_Type >= ITEMGET(14,269) && citem->m_Type <= ITEMGET(14,276)) || citem->m_Type == ITEMGET(14,279) || citem->m_Type == ITEMGET(14,280))	// EXP potions (GenericItemSettings.xml)
		{
			LPOBJ lpObj = &gObj[aIndex];
			bool bMaster = citem->m_Type >= ITEMGET(14,273);
			INT64 iExp = -1;

			if (bMaster == false)
			{
				iExp = g_ConfigRead.data.item.NormalExpPotionExp[citem->m_Type - ITEMGET(14,269)];
			}
			else if (citem->m_Type <= ITEMGET(14,276))
			{
				iExp = g_ConfigRead.data.item.MasterExpPotionExp[citem->m_Type - ITEMGET(14,273)];
			}
			else
			{
				iExp = g_ConfigRead.data.item.MasterExpPotionExp[citem->m_Type - ITEMGET(14,279) + 4];
			}

			// dump 1406A125B / 1406A3DC9: Common.ini [Custom] IsMasterExpPotionLevelUp makes 14,280 a full master level
			bool bFullMasterLevel = bMaster == true && citem->m_Type == ITEMGET(14,280) && g_ConfigRead.data.common.IsMasterExpPotionLevelUp == true;

			if ((iExp < 0 && bFullMasterLevel == false) || g_MasterLevelSkillTreeSystem.IsMasterLevelUser(lpObj) != bMaster)	// dump: -1 disabled
			{
				GCReFillSend(aIndex, lpObj->Life, 0xFD, 1, lpObj->iShield);
				return;
			}

			gObjExpPotionUse(lpObj, (iExp > 0) ? iExp : 0, bMaster, bFullMasterLevel);	// the experience is added by gObjLevelUp / MasterLevelUp

			gObjInventoryItemSet(aIndex, pos, -1);
			gObj[aIndex].pInventory[pos].Clear();
			GCInventoryItemDeleteSend(aIndex, pos, 1);
		}
		else if (citem->m_Type == ITEMGET(14, 13) && g_ConfigRead.data.common.UseBlessSoulOnItems == false)	// dump 1405FA59C: not on items
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
		}
		else if (citem->m_Type == ITEMGET(14, 13)) // Jewel Of Bless
		{
			if (gObjItemLevelUp(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				if (gObj[aIndex].pInventory[pos].m_Durability > 1.0f)
				{
					gObj[aIndex].pInventory[pos].m_Durability -= 1.0f;
					GCInventoryItemOneSend(aIndex, pos);
				}
				else
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			}
		}
		else if (citem->m_Type == ITEMGET(12, 30))
		{
			if (UseBundleOfBlessJewel(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 14) && g_ConfigRead.data.common.UseBlessSoulOnItems == false)	// dump 1405FA5E7: not on items
		{
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
		}
		else if (citem->m_Type == ITEMGET(14, 14)) // Jewel Of Soul
		{
			if (gObjItemRandomLevelUp(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				if (gObj[aIndex].pInventory[pos].m_Durability > 1.0f)
				{
					gObj[aIndex].pInventory[pos].m_Durability -= 1.0f;
					GCInventoryItemOneSend(aIndex, pos);
				}
				else
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 160))	//1.01.00 update
		{
			if (g_LuckyItemManager.LuckyItemRepaire(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget))
			{
				if (gObj[aIndex].pInventory[pos].m_Durability > 1.0f)
				{
					gObj[aIndex].pInventory[pos].m_Durability -= 1.0f;
					GCInventoryItemOneSend(aIndex, pos);
				}
				else
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			}
			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}

		else if (citem->m_Type == ITEMGET(14, 161))	//1.01.00 update
		{
			if (g_kJewelOfHarmonySystem.StrengthenItemByJewelOfRise(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}
		else if (citem->m_Type == ITEMGET(14, 209)) // Tradeable Seal Season 8
		{
			if (g_PentagramSystem.AddTradeCount(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}

		// dump CGUseItemRecv 1405FA6CA..1405FAE97: Bless of Light scrolls (14,224) 195, (14,263) 212, (14,264) 213, (14,371..373)
		// 253..255, (14,69) 426; with Common.ini BlessOfLightBuffMode 1 the buff is a period item (saved, kept after the death)
		else if (citem->m_Type == ITEMGET(14, 224) || citem->m_Type == ITEMGET(14, 263) || citem->m_Type == ITEMGET(14, 264) ||
			citem->m_Type == ITEMGET(14, 371) || citem->m_Type == ITEMGET(14, 372) || citem->m_Type == ITEMGET(14, 373) || citem->m_Type == ITEMGET(14, 69))
		{
			int iItemType = citem->m_Type;
			int iBuffIndex = BUFFTYPE_PC_ROOM_BLESSING_OF_LIGHT_ADVANCED;

			switch (iItemType)
			{
				case ITEMGET(14, 224):	iBuffIndex = BUFFTYPE_LIGHT_BLESSING;	break;
				case ITEMGET(14, 263):	iBuffIndex = BUFFTYPE_LIGHT_BLESSING_LOW;	break;
				case ITEMGET(14, 264):	iBuffIndex = BUFFTYPE_LIGHT_BLESSING_MIDDLE;	break;
				case ITEMGET(14, 371):	iBuffIndex = BUFFTYPE_BLESS_OF_LIGHT_GREATER;	break;
				case ITEMGET(14, 372):	iBuffIndex = BUFFTYPE_BLESS_OF_LIGHT_MIDDLE_GRADE;	break;
				case ITEMGET(14, 373):	iBuffIndex = BUFFTYPE_BLESS_OF_LIGHT_LOW_GRADE;	break;
			}

			if (!gObjSearchItemMinus(&gObj[aIndex], pos, 1))
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			if (g_ConfigRead.data.common.BlessOfLightBuffMode == 1)
			{
				LPITEMEFFECT lpItemEffect = g_ItemAddOption.GetItemEffectData(iItemType);	// 1404DC590

				if (lpItemEffect != NULL)
				{
					g_PeriodItemEx.SetPeriodItemInfo(&gObj[aIndex], iItemType, 0, lpItemEffect->iEffectValidTime);	// 1405C4680
				}
			}
			else
			{
				gObjAddBuffEffect(&gObj[aIndex], iBuffIndex);
			}
		}

		else if (citem->m_Type == ITEMGET(14, 16)) // Jewel Of Life
		{
			if (gObjItemRandomOption3Up(&gObj[aIndex], lpMsg->inventoryPos, lpMsg->invenrotyTarget) == TRUE)
			{
				if (gObj[aIndex].pInventory[pos].m_Durability > 1.0f)
				{
					gObj[aIndex].pInventory[pos].m_Durability -= 1.0f;
					GCInventoryItemOneSend(aIndex, pos);
				}
				else
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}
				GCInventoryItemOneSend(aIndex, lpMsg->invenrotyTarget);
			}
			else
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
			}
		}
		else if (citem->m_Type >= ITEMGET(15, 0) ||	// Group 15 - Scrolls
			citem->m_Type == ITEMGET(12, 7) || // Orb of Twisting Slash
			(citem->m_Type >= ITEMGET(12, 8) && citem->m_Type <= ITEMGET(12, 24)) ||	// Orbs
			citem->m_Type == ITEMGET(12, 35) ||
			(citem->m_Type >= ITEMGET(12, 44) && citem->m_Type <= ITEMGET(12, 48)) ||	// Scroll of Fire Scream
			(citem->m_Type >= ITEMGET(12,271) && citem->m_Type <= ITEMGET(12, 277))) // Grow Lancer Skills
		{
			// dump 1405FB605: strength and dexterity with their passive bonus (GetAddStat type 1)
			if (g_CharacterStatInfo.GetAddStat(&gObj[aIndex], 0, 1) < citem->m_RequireStrength)
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
				return;
			}

			if (g_CharacterStatInfo.GetAddStat(&gObj[aIndex], 1, 1) < citem->m_RequireDexterity)
			{
				GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
				return;
			}

			if (citem->m_Type == ITEMGET(15, 18))	// Scroll of HellBurst
			{
				if (g_QuestInfo.GetQuestState(&gObj[aIndex], 2) != 2)
				{
					GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
					return;
				}
			}

			if (citem->m_Type >= ITEMGET(12, 8) && citem->m_Type <= ITEMGET(12, 24))
			{
				// dump 1405FB6CD: Level plus the master level unless CalcCharacter.ini NotAddMasterLevelToLevel
				if (gObj[aIndex].Level + (g_ConfigRead.calc.NotAddMasterLevelToLevel == true ? 0 : gObj[aIndex].m_PlayerData->MasterLevel) < citem->m_RequireLevel)	// Orbs
				{
					GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
					return;
				}
			}

			unsigned short skillnumber;

			if (citem->IsClass(gObj[aIndex].Class, gObj[aIndex].m_PlayerData->DbClass) == FALSE)
			{
				GCInventoryItemDeleteSend(aIndex, -1, 1);
			}
			else
			{
				int addskill = gObjMagicAdd(&gObj[aIndex], (WORD)ITEM_GET_TYPE(citem->m_Type), (WORD)ITEM_GET_INDEX(citem->m_Type), (BYTE)citem->m_Level, skillnumber);

				if (addskill >= 0)
				{
					gObjInventoryItemSet(aIndex, pos, -1);
					GCMagicListOneSend(aIndex, addskill, skillnumber, citem->m_Level, 0, 0);
					gObj[aIndex].pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
				}
				else
				{
					GCInventoryItemDeleteSend(aIndex, -1, 1);
				}
			}
		}
		else if (citem->m_Type == ITEMGET(14, 10)) // Town Portal Scroll
		{
			if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
			{
				g_Log.Add("[UBF][Return Scroll] [%s][%s][%s] - No Available",
					gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_PlayerData->m_RealNameOfUBF);

				return;
			}

			g_Log.Add("[Using Item] [Return Scroll] [%s][%s] - Current Map:[%d]",
				gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].MapNumber);

			if (BC_MAP_RANGE(gObj[aIndex].MapNumber))
			{
				int iBridgeIndex = g_BloodCastle.GetBridgeIndex(gObj[aIndex].MapNumber);

				if (g_BloodCastle.GetCurrentState(iBridgeIndex) == 2)
				{
					g_BloodCastle.SearchUserDropQuestItem(aIndex);
				}
				else
				{
					g_BloodCastle.SearchUserDeleteQuestItem(aIndex);
				}
			}

			if (ITL_MAP_RANGE(gObj[aIndex].MapNumber))
			{
				g_IllusionTempleLeagueEvent.DropRelicsItem(gObj[aIndex].MapNumber, aIndex);
			}

			if (IT_MAP_RANGE(gObj[aIndex].MapNumber))
			{
				g_IT_Event.DropRelicsItem(gObj[aIndex].MapNumber, aIndex);
			}

			if (gObj[aIndex].m_IfState.use && gObj[aIndex].m_IfState.type == 3)
			{
				gObj[aIndex].TargetNpcNumber = -1;
				gObjSetIfState(aIndex, 0, 0, 0, "GameProtocol::CGUseItemRecv");	// dump 1405FBA2A
			}

			gObjInventoryItemSet(aIndex, pos, -1);
			gObj[aIndex].pInventory[pos].Clear();
			GCInventoryItemDeleteSend(aIndex, pos, 1);

			g_CastleSiege.ResetAccumulatedCrownTimeOnMove(aIndex);	// S22 ResetAccumulatedTimeAfterMove (dump 1405FBA7B)

			if (gObj[aIndex].MapNumber == MAP_INDEX_DEVIAS)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_NORIA)
			{
				gObjMoveGate(aIndex, 27);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_ELBELAND)
			{
				gObjMoveGate(aIndex, 267);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_LOSTTOWER)
			{
				gObjMoveGate(aIndex, 42);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_ATHLANSE)
			{
				gObjMoveGate(aIndex, 49);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_TARKAN)
			{
				gObjMoveGate(aIndex, 57);
			}
			else if (BC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (CC_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
			{
				gObjMoveGate(aIndex, 333);
			}
			else if (KALIMA_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (IT_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, 267);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_AIDA)
			{
				gObjMoveGate(aIndex, 27);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_CRYWOLF_FIRSTZONE)
			{
				gObjMoveGate(aIndex, 27);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_BARRACKS)
			{
				gObjMoveGate(aIndex, 114);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_REFUGEE)
			{
				gObjMoveGate(aIndex, 114);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_CALMNESS)
			{
				gObjMoveGate(aIndex, 273);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_RAKLION || gObj[aIndex].MapNumber == MAP_INDEX_HATCHERY)
			{
				gObjMoveGate(aIndex, 287);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_SANTAVILLAGE)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (DG_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, DOPPELGANGER_GATE_EXIT);
			}
			else if (IMPERIAL_MAP_RANGE(gObj[aIndex].MapNumber) != FALSE)
			{
				gObjMoveGate(aIndex, 22);
			}
			else if (gObj[aIndex].MapNumber == MAP_INDEX_LORENMARKET)
			{
				gObjMoveGate(aIndex, 333);
			}

			else if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE && gObj[aIndex].MapNumber == MAP_INDEX_CASTLESIEGE)
			{
				if (g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE)
				{
					if (gObj[aIndex].m_btCsJoinSide == 1)
					{
						gObjMoveGate(aIndex, 101);
					}
					else
					{
						gObjMoveGate(aIndex, 100);
					}
				}
				else
				{
					if (g_CastleSiege.CheckCastleOwnerMember(aIndex) == TRUE || g_CastleSiege.CheckCastleOwnerUnionMember(aIndex) == TRUE)
					{
						gObjMoveGate(aIndex, 101);
					}
					else
					{
						gObjMoveGate(aIndex, 100);
					}
				}
			}

			else if ( g_NewPVP.IsVulcanusMap(gObj[aIndex].MapNumber) )
			{
				gObjMoveGate(aIndex, 294);
			}

			else if ( g_NewPVP.IsPKFieldMap(gObj[aIndex].MapNumber) )
			{
				g_NewPVP.Reset(gObj[aIndex]);
				gObjMoveGate(aIndex, 17);
			}

			else if ( gObj[aIndex].MapNumber == MAP_INDEX_BATTLESOCCER )
			{
			}

			else
			{
				gObjMoveGate(aIndex, 17);
			}

		}
		else if ( citem->m_Type == ITEMGET(13,66) )
		{
			if ( DG_MAP_RANGE(gObj[aIndex].MapNumber) == TRUE )
			{
				g_DoppelGanger.UserLeave(&gObj[aIndex], true);
			}

			gObjTeleport(aIndex, MAP_INDEX_SANTAVILLAGE, 220, 20);

			if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}

		else if ( citem->m_Type == ITEMGET(14,162) )
		{
			if(gObj[aIndex].m_PlayerData->m_InventoryExpansion < 2)
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
				gObj[aIndex].m_PlayerData->m_InventoryExpansion++;
				GDSetExpWare(aIndex, 1, gObj[aIndex].m_PlayerData->m_InventoryExpansion);

				PMSG_USEEXPANSIONITEM pMsg;
				PHeadSetB((LPBYTE)&pMsg, 0x2B, sizeof(pMsg));
				pMsg.Result = 1;
				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			}
		}

		else if ( citem->m_Type == ITEMGET(14,163) )
		{
			if(gObj[aIndex].m_PlayerData->m_WarehouseExpansion < 1)
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
				GDSetExpWare(aIndex, 2, 1);
				gObj[aIndex].m_PlayerData->m_WarehouseExpansion = 1;

				PMSG_USEEXPANSIONITEM pMsg;
				PHeadSetB((LPBYTE)&pMsg, 0x2B, sizeof(pMsg));
				pMsg.Result = 1;
				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
			}
		}

		else if ( citem->m_Type == ITEMGET(13,152) || citem->m_Type == ITEMGET(13,156) )
		{
			if (g_MasterLevelSkillTreeSystem.CheckMasterSkillPoint(aIndex, 1) == TRUE)
			{
				if (g_MasterLevelSkillTreeSystem.ResetMasterSkill(aIndex, 1) != 0)	// dump 1405F86E0: refused, the scroll is kept
				{
					return;
				}

				g_Log.Add("[MasterLevelSkill Reset] - Passive (%d)", aIndex);
				gObjCloseSet(aIndex, 1);
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			else
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,526), aIndex, 1);
			}
		}

		else if (citem->m_Type == ITEMGET(13, 153) || citem->m_Type == ITEMGET(13,157))
		{
			if (g_MasterLevelSkillTreeSystem.CheckMasterSkillPoint(aIndex, 2) == TRUE)
			{
				if (g_MasterLevelSkillTreeSystem.ResetMasterSkill(aIndex, 2) != 0)	// dump 1405F86E0: refused, the scroll is kept
				{
					return;
				}

				g_Log.Add("[MasterLevelSkill Reset] - Strengthen Skill (%d)", aIndex);
				gObjCloseSet(aIndex, 1);
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			else
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,526), aIndex, 1);
			}
		}

		else if (citem->m_Type == ITEMGET(13, 154) || citem->m_Type == ITEMGET(13,158))
		{
			if (g_MasterLevelSkillTreeSystem.CheckMasterSkillPoint(aIndex, 3) == TRUE)
			{
				if (g_MasterLevelSkillTreeSystem.ResetMasterSkill(aIndex, 3) != 0)	// dump 1405F86E0: refused, the scroll is kept
				{
					return;
				}

				g_Log.Add("[MasterLevelSkill Reset] - Enhance Attack/Defense (%d)", aIndex);
				gObjCloseSet(aIndex, 1);
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			else
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,526), aIndex, 1);
			}
		}

		else if (citem->m_Type == ITEMGET(13, 155) || citem->m_Type == ITEMGET(13,159))
		{
			if (g_MasterLevelSkillTreeSystem.CheckMasterSkillPoint(aIndex, 0) == TRUE)
			{
				if (g_MasterLevelSkillTreeSystem.ResetMasterSkill(aIndex, 0) != 0)	// dump 1405F86E0: refused, the scroll is kept
				{
					return;
				}

				g_Log.Add("[MasterLevelSkill Reset] - All (%d)", aIndex);
				gObjCloseSet(aIndex, 1);
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}

			else
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,526), aIndex, 1);
			}
		}

		else if ( citem->m_Type == ITEMGET(13,509) ) // Scroll of Black Oblivion: 4th skill tree reset
		{
			if ( g_SkillTree4th.ResetTree(aIndex) == true )
			{
				g_Log.Add("[4thSkillTree Reset] - All (%d)", aIndex);
				gObjCloseSet(aIndex, 1);
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}

		else if ( citem->m_Type == ITEMGET(14,9) ) // Ale
		{
			int level = citem->m_Level;

			gObjInventoryItemSet(aIndex, pos, -1);
			gObj[aIndex].pInventory[pos].Clear();
			GCInventoryItemDeleteSend(aIndex, pos, 1);
			gObjUseDrink(&gObj[aIndex], level);
		}
		else if ( citem->m_Type == ITEMGET(14,20) ) // Remedy of Love
		{
			if ( citem->m_Level == 0 )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
				gObjUseDrink(&gObj[aIndex], 2);
			}
		}
		else if ( citem->m_Type == ITEMGET(13,15) ) // Fruits
		{
			if ( iItemUseType == 0 )
			{
				gObjUsePlusStatFruit(aIndex, pos);
			}
			else if ( iItemUseType == 1 )
			{
				gObjUseMinusStatFruit(aIndex, pos);
			}
		}
		else if ( citem->m_Type == ITEMGET(13,70) )	// Charm of Move (dump 1405F86E0 case 0x1A46)
		{
			LPOBJ lpObj = &gObj[aIndex];
			bool bMove = gMoveCommand.CheckEquipmentToMove(lpObj, lpObj->SaveMapNumber);	// first, as the dump (it can send its own text)

			if (IsCharmOfMoveMap(lpObj->MapNumber) == true && bMove == true &&
				g_FereaBossZone.ChkTalismanofMobilityUse(lpObj) == true && g_NixiesLakeBossZone.ChkTalismanofMobilityUse(lpObj) == true)
			{
				if (gObjSearchItemMinus(lpObj, pos, 1))	// a use left: the position is saved
				{
					lpObj->SaveX = lpObj->X;
					lpObj->SaveY = lpObj->Y;
					lpObj->SaveMapNumber = lpObj->MapNumber;
					g_Log.Add("[Using Item] [Charm of Move - SavePosition] [%s][%s] Map:[%d] X:[%d] Y:[%d]", lpObj->AccountID, lpObj->Name, lpObj->SaveMapNumber, lpObj->SaveX, lpObj->SaveY);
				}
				else	// last use: back to the saved position
				{
					if (lpObj->SaveMapNumber != -1)	// the port keeps -1 for no position (the dump clears it to 0)
					{
						gObjTeleport(aIndex, lpObj->SaveMapNumber, lpObj->SaveX, lpObj->SaveY);
					}

					gObjInventoryItemSet(aIndex, pos, -1);
					lpObj->pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
					lpObj->SaveX = 0;
					lpObj->SaveY = 0;
					lpObj->SaveMapNumber = -1;
					GCServerCmd(aIndex, 61, 0, 0);
					g_Log.Add("[Using Item] [Charm of Move] [%s][%s]", lpObj->AccountID, lpObj->Name);
				}
			}
			else
			{
				this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 676), aIndex, 1);
			}
		}
		else if ( citem->m_Type == ITEMGET(13,69) )	// Charm of Raise (dump 1405F86E0 case 0x1A45)
		{
			LPOBJ lpObj = &gObj[aIndex];

			if (lpObj->DieMapNumber != -1)	// the port keeps -1 for no position (the dump clears it to 0)
			{
				bool bMove = gMoveCommand.CheckEquipmentToMove(lpObj, lpObj->DieMapNumber);	// first, as the dump (it can send its own text)

				if (IsCharmOfRaiseMap(lpObj->MapNumber, lpObj->DieMapNumber) == true && bMove == true &&
					g_GensSystem.IsMapBattleZone(lpObj->DieMapNumber) == FALSE && g_FereaBossZone.ChkTalismanofResurrectionUse(lpObj) == true &&
					g_ConfigRead.server.GetServerType() != SERVER_INSTANCE && g_NixiesLakeBossZone.ChkTalismanofResurrectionUse(lpObj) == true &&
					lpObj->MapNumber != 139)	// Boss Battle entrance
				{
					gObjTeleport(aIndex, lpObj->DieMapNumber, lpObj->DieX, lpObj->DieY);
					gObjInventoryItemSet(aIndex, pos, -1);
					lpObj->pInventory[pos].Clear();
					GCInventoryItemDeleteSend(aIndex, pos, 1);
					g_Log.Add("[Using Item] [Charm of Raise] [%s][%s] Die Position Map:[%d] X:[%d] Y:[%d]", lpObj->AccountID, lpObj->Name, lpObj->DieMapNumber, lpObj->DieX, lpObj->DieY);
					lpObj->DieX = 0;
					lpObj->DieY = 0;
					lpObj->DieMapNumber = -1;
					GCServerCmd(aIndex, 60, 0, 0);
				}
				else
				{
					this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 676), aIndex, 1);
				}
			}
		}
		else if ( citem->m_Type >= ITEMGET(13,54) && citem->m_Type <= ITEMGET(13,58) )
		{
			CashShopExMinusStatFruit(aIndex, pos);
		}
		else if ( citem->m_Type == ITEMGET(14,70) ) // CSHOP HP Potions (dump 1406943A0, Common.ini [Potions] EliteHealingPotionRecRate)
		{
			gObjUseElitePotion(&gObj[aIndex], g_ConfigRead.data.common.potion.EliteHealingPotionRecRate, gObj[aIndex].Life, gObj[aIndex].MaxLife + gObj[aIndex].AddLife);
			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFF, 0, gObj[aIndex].iShield);

			if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if ( citem->m_Type == ITEMGET(14,71) ) // CSHOP MP Potions (dump 1406943A0, Common.ini [Potions] EliteManaPotionRecRate)
		{
			gObjUseElitePotion(&gObj[aIndex], g_ConfigRead.data.common.potion.EliteManaPotionRecRate, gObj[aIndex].Mana, gObj[aIndex].MaxMana + gObj[aIndex].AddMana);
			GCManaSend(aIndex, gObj[aIndex].Mana, 0xFF, 0, gObj[aIndex].BP);

			if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if ( citem->m_Type == ITEMGET(14,94) )	// Medium Elite Healing Potion (dump 1405FC76D -> 140694720, rate 0.65 at 140A74620)
		{
			// the delay of 140694720 (PlayerData+0xA848 against AntiHack.ini CashShopPotionDelayTime, 0xFD when too soon) is the
			// POTION_DELAY_CASHSHOP group of gObjCheckPotionDelay above; Labyrinth mission 5 is in the potion block above
			LPOBJ lpObj = &gObj[aIndex];
			double dRate = 0.65;

			if ( gObjCheckUsedBuffEffect(lpObj, BUFFTYPE_PARALYSIS) == TRUE )
			{
				dRate /= 10.0;	// 140A746B0
			}

			double dMaxLife = (float)(lpObj->MaxLife + lpObj->AddLife);

			lpObj->Life += dMaxLife * dRate;

			if ( lpObj->Life > dMaxLife )
			{
				lpObj->Life = dMaxLife;
			}

			GCReFillSend(aIndex, lpObj->Life, 0xFF, 0, lpObj->iShield);

			lpObj->pInventory[pos].m_Durability -= 1.0f;

			if ( lpObj->pInventory[pos].m_Durability <= 0.0f )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				lpObj->pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
			else
			{
				GCItemDurSend(aIndex, pos, (int)lpObj->pInventory[pos].m_Durability, 1);
			}
		}
		else if ( citem->m_Type == ITEMGET(14,133) )	// Elite SD potion, filled like the SD potions (Common.ini [Potions] EliteSDPotionRecRate)
		{
			int iShieldGage = (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield) * gObjGetPotionRecRate(&gObj[aIndex], g_ConfigRead.data.common.potion.EliteSDPotionRecRate) / 100;

			if (gObj[aIndex].iShield < 0)
				gObj[aIndex].iShield = 0;

			if (gObj[aIndex].iFillShield > 0)
			{
				gObj[aIndex].iShield += gObj[aIndex].iFillShield;

				if (gObj[aIndex].iShield > (gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield))
					gObj[aIndex].iShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
			}

			gObj[aIndex].iFillShieldCount = 2;
			gObj[aIndex].iFillShield = iShieldGage;
			gObj[aIndex].iFillShieldMax = iShieldGage;

			GCSendEffectInfo(aIndex, 3);

			if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}

		else if ( citem->m_Type >= ITEMGET(14,78) && citem->m_Type <= ITEMGET(14,82) )	// CSHOP stat potions (dump 1405FC79E -> 1406941A0)
		{
			gObjUseStatBuffPotion(&gObj[aIndex], pos);
		}
		else if ( citem->m_Type == ITEMGET(13,60) ) // CSHOP PK Free Ticket
		{
			// dump 1406949A0: only above PK level 3, one level less and the whole item is deleted (no log); otherwise unused
			LPOBJ lpObj = &gObj[aIndex];

			if ( lpObj->m_PK_Level > 3 )
			{
				lpObj->m_PK_Level--;
				GCPkLevelSend(aIndex, lpObj->m_PK_Level);

				gObjInventoryItemSet(aIndex, pos, -1);
				lpObj->pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
		}
		else if ( citem->m_Type == ITEMGET(14,7) )	// Siege Potion
		{
			if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
			{
				gObjInventoryItemSet(aIndex, pos, -1);
				gObj[aIndex].pInventory[pos].Clear();
				GCInventoryItemDeleteSend(aIndex, pos, 1);
			}
			
			int iLevel = citem->m_Level;
			int iSerial = citem->GetNumber();
			int iDur = citem->m_Durability;

			if ( gObj[aIndex].m_PlayerData->lpGuild )
			{
				g_Log.Add("[CastleSiege] Using CastleSiege Potion Lv[%d]/Si[%d]/Dur[%d] - [%s][%s] - (Guild : %s)",
					iLevel, iSerial, iDur, gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_PlayerData->lpGuild->Name);
			}
			else
			{
				g_Log.Add("[CastleSiege] Using CastleSiege Potion Lv[%d]/Si[%d]/Dur[%d] - [%s][%s]",
					iLevel, iSerial, iDur, gObj[aIndex].AccountID, gObj[aIndex].Name);
			}

			if ( iLevel == 0 )
			{
				gObjUseBlessAndSoulPotion(aIndex, iLevel);
			}
			else if ( iLevel == 1 )
			{
				gObjUseBlessAndSoulPotion(aIndex, iLevel);
			}
		}
		else if ( citem->m_Type == ITEMGET(13,48) )
		{
			if ( (gObj[aIndex].MapNumber < MAP_INDEX_KALIMA1 || gObj[aIndex].MapNumber > MAP_INDEX_KALIMA6 ) && gObj[aIndex].MapNumber != MAP_INDEX_KALIMA7 )
			{
				int iLevel = g_KalimaGate.GetKalimaGateLevel2(aIndex);
				int iSerial = citem->GetNumber();
				int iDuration = citem->m_Durability;
				BOOL bKalimaGateCreateResult = FALSE;
				int iKalimaGateX = 0;
				int iKalimaGateY = 0;

				iLevel++;
				iKalimaGateX = gObj[aIndex].X + rand()%6 - 2;
				iKalimaGateY = gObj[aIndex].Y + rand()%6 - 2;

				bKalimaGateCreateResult = g_KalimaGate.CreateKalimaGate(aIndex, iLevel, iKalimaGateX, iKalimaGateY);

				if ( bKalimaGateCreateResult == TRUE )
				{
					if ( !gObjSearchItemMinus(&gObj[aIndex], pos, 1) )
					{
						gObjInventoryItemSet(aIndex, pos, -1);
						gObj[aIndex].pInventory[pos].Clear();
						GCInventoryItemDeleteSend(aIndex, pos, 1);
					}

					g_Log.Add("[PCS] Use Free Kalima Ticket Success");
				}
				else
				{
					g_Log.Add("[PCS] Use Free Kalima Ticket Failed");
				}
			}
		}

		
		else
		{
			g_Log.Add("error-L3 : %s return %s %d %d %s",
				gObj[aIndex].Name, __FILE__,__LINE__, pos, gObj[aIndex].pInventory[pos].GetName() );

			GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
		}
	}
	else
	{
		GCReFillSend(aIndex, gObj[aIndex].Life, 0xFD, 1, gObj[aIndex].iShield);
		g_Log.Add("error-L3 : %s return %s %d %d",
			gObj[aIndex].Name, __FILE__,__LINE__, pos);
	}
}





// S22 IGC.GameServer_R_dump.exe sub_1405FDC80; C1:DF/24, complete 32-bit current or maximum HP/SD.
// Existing local zero-initialization also clears the four reserved bytes the original left unwritten.
void GameProtocol::GCReFillSend(int aIndex, int Life, BYTE Ipos, unsigned char flag, int wShield)
{
	PMSG_REFILL pMsg{};

	PHeadSetB((LPBYTE)&pMsg, S2C_REFILL, sizeof(pMsg));
	pMsg.IPos = Ipos;
	pMsg.Life = Life;
	pMsg.Shield = wShield;
	pMsg.Life2 = Life;
	pMsg.Shield2 = wShield;
	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}




// S22 IGC.GameServer_R_dump.exe sub_1405FDCF0; C1:27/16, legacy byte pairs followed by full 32-bit mana/AG.
// Local index/object ownership adaptation preserves the original user-only condition.
void GameProtocol::GCManaSend(int aIndex, int Mana, BYTE Ipos, unsigned char flag, int BP)
{
	if (ObjectMaxRange(aIndex) == FALSE)
	{
		g_Log.Add("GCManaSend() return %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	PMSG_MANASEND pMsg{};

	PHeadSetB((LPBYTE)&pMsg, 0x27, sizeof(pMsg));
	pMsg.IPos = Ipos;
	pMsg.ManaH = SET_NUMBERH(Mana);
	pMsg.ManaL = SET_NUMBERL(Mana);
	pMsg.BPH = SET_NUMBERH(BP);
	pMsg.BPL = SET_NUMBERL(BP);
	pMsg.IGCMana = Mana;
	pMsg.IGCBP = BP;
	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}


struct PMSG_INVENTORYDELETE
{
	PBMSG_HEAD h;	// C1:28
	BYTE IPos;	// 3
	BYTE Flag;	// 4
};

void GameProtocol::GCInventoryItemDeleteSend(int aIndex, BYTE pos, unsigned char flag)
{
	PMSG_INVENTORYDELETE pMsg;
	
	PHeadSetB((LPBYTE)&pMsg, 0x28, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Flag = flag;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}

struct PMSG_ITEMUSESPECIALTIME
{
	PBMSG_HEAD h;	// C1:29
	BYTE Number;	// 3
	WORD Time;	// 4
};

void GameProtocol::GCItemUseSpecialTimeSend(int aIndex, unsigned char number, int time)
{
	if ( time > 65535 )
	{
		time = 65535;
	}

	PMSG_ITEMUSESPECIALTIME pMsg;

	PHeadSetBE((LPBYTE)&pMsg, 0x29, sizeof(pMsg));
	pMsg.Number = number;
	pMsg.Time = time;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}

#pragma pack (push, 1)
struct PMSG_ITEMDUR	// C1 2A, 8 bytes (dump 1405FDE80)
{
	PBMSG_HEAD h;
	BYTE IPos;	// 3
	BYTE Dur;	// 4
	BYTE Flag;	// 5
	WORD wCount;	// 6 - Horn Crystal count (CollectItemCount.h)
};
#pragma pack (pop)

static_assert(sizeof(PMSG_ITEMDUR) == 8, "PMSG_ITEMDUR");


void GameProtocol::GCItemDurSend(int aIndex, BYTE pos, BYTE dur, unsigned char flag, WORD wCount)
{
	PMSG_ITEMDUR pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x2A, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Dur = dur;
	pMsg.Flag = flag;
	pMsg.wCount = wCount;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



void GameProtocol::GCItemDurSend2(int aIndex, unsigned char pos, unsigned char dur, unsigned char flag)
{
	PMSG_ITEMDUR pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x2A, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Dur = dur;
	pMsg.Flag = flag;
	pMsg.wCount = 0;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}


struct PMSG_WEATHER
{
	PBMSG_HEAD h;	// C1:0F
	BYTE Weather;	// 3
};

void GameProtocol::CGWeatherSend(int aIndex, BYTE weather)
{
	PMSG_WEATHER pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x0F, sizeof(pMsg));
	pMsg.Weather = weather;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}



// stat of FA:90 / FA:91 (PlayerData +116..+124)
static WORD * GetLevelUpStat(LPOBJ lpObj, BYTE btStatType)
{
	switch ( btStatType )
	{
		case LEVELUP_STAT_STRENGTH:		return &lpObj->m_PlayerData->Strength;
		case LEVELUP_STAT_DEXTERITY:	return &lpObj->m_PlayerData->Dexterity;
		case LEVELUP_STAT_VITALITY:		return &lpObj->m_PlayerData->Vitality;
		case LEVELUP_STAT_ENERGY:		return &lpObj->m_PlayerData->Energy;
		case LEVELUP_STAT_LEADERSHIP:	return &lpObj->Leadership;
	}

	return NULL;
}

void GameProtocol::GCLevelUpPointSend(int aIndex, BYTE btStatType)
{
	PMSG_LEVELUP_POINT pMsg;
	WORD * lpStat = GetLevelUpStat(&gObj[aIndex], btStatType);

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x90, sizeof(pMsg));
	pMsg.btStatType = btStatType;
	pMsg.wStatValue = (lpStat != NULL) ? *lpStat : 0;
	pMsg.iLevelUpPoint = gObj[aIndex].m_PlayerData->LevelUpPoint;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::GCServerCmd(int aIndex, BYTE type, BYTE Cmd1, BYTE Cmd2)
{
	PMSG_SERVERCMD ServerCmd;

	PHeadSubSetB((LPBYTE)&ServerCmd, S2C_CHARACTER, S2C_CHARACTER_SERVER_CMD, sizeof(ServerCmd));
	ServerCmd.CmdType = type;
	ServerCmd.X = Cmd1;
	ServerCmd.Y = Cmd2;

	IOCP.DataSend(aIndex, (UCHAR*)&ServerCmd, ServerCmd.h.size);
}




// S22 IGC.GameServer_R_dump.exe sub_1405FDFC0: existing complete entry.
// Preserve physical client frame size and bind the validated actor once;
// original checks/reservations/consumption are retained, CC shares preparation.
void GameProtocol::GCReqmoveDevilSquare(PMSG_REQ_MOVEDEVILSQUARE* lpMsg, int aIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(*lpMsg) || lpMsg->h.c != 0xC1 || lpMsg->h.size != iSize || lpMsg->h.headcode != C2S_DEVILSQUARE_MOVE)
	{
		return;
	}

	if(aIndex < 0 || aIndex > g_ConfigRead.server.GetObjectMax() - 1)
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	if(lpObj->Type != OBJ_USER || lpObj->Connected <= PLAYER_LOGGED || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	BYTE cSquareNumber = lpMsg->SquareNumber;
	int iTicketPos = lpMsg->InvitationItemPos - INVENTORY_BAG_START;
	int iPassPos = -1;
	bool bEventServer = g_ConfigRead.server.GetServerType() == SERVER_MARKET;

	PMSG_RESULT_MOVEDEVILSQUARE pResult{};
	PHeadSetB((LPBYTE)&pResult, S2C_DEVILSQUARE_MOVE, sizeof(pResult));
	pResult.Result = 0;

	g_EventMapPoint.ResetPoint(lpObj); // dump 1405FE022

	// dump 1405FE037: Common.ini CustomEventWindowMove, out of the market server the event window only moves to a gate
	if(g_ConfigRead.data.common.CustomEventWindowMove == true && bEventServer == false)
	{
		gObjMoveGate(aIndex, g_ConfigRead.data.common.CustomEventWindowMoveGateDS);
		return;
	}

	g_Log.Add("[DevilSquare] [%s][%s] Request Move DevilSquare [%d][%d][%d]",
			  lpObj->AccountID, lpObj->Name, lpObj->Class, lpObj->Level, cSquareNumber + 1);

	if(g_ConfigRead.data.common.PKEnterEventAllow == false)
	{
		if((lpObj->PartyNumber >= 0 && gParty.GetPKPartyPenalty(lpObj->PartyNumber) > 4) || (lpObj->PartyNumber < 0 && lpObj->m_PK_Level > 4))
		{
			pResult.Result = 6;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if(MAIN_INVENTORY_RANGE(iTicketPos) == FALSE || DS_LEVEL_RANGE(cSquareNumber) == FALSE)
	{
		pResult.Result = 1;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("[DevilSquare] [%s][%s] Move DevilSquare Fail [%d][%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Class, lpObj->Level, cSquareNumber + 1);
		return;
	}

	if(bEventServer == true)
	{
		if(g_DevilSquare.GetState() != DevilSquare_OPEN)
		{
			pResult.Result = 2;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		// dump 1405FE180: full square. The dump counts before freeing the left users and the expired reservations (that is done
		// at the entry, 1405FE485), so they still fill the square; the port frees them first
		g_DevilSquare.CheckUsersOnConnect(cSquareNumber);

		if(g_DevilSquare.GetObjCount(cSquareNumber) >= g_DevilSquare.GetMaxUserInSquare())
		{
			pResult.Result = 5;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	int iEnterCheck = g_EventMapPoint.CheckEnterLimit(lpObj, EVENTMAP_DEVILSQUARE, &iPassPos);

	if(iEnterCheck != EVENTMAP_ENTER_OK)
	{
		pResult.Result = (iEnterCheck == EVENTMAP_ENTER_NOT_LOADED) ? 7 : 8;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		// dump 1405FE211 / 1405FE2F7: the logs of both answers
		if(iEnterCheck == EVENTMAP_ENTER_NOT_LOADED)
		{
			g_Log.Add("[DevilSquare] [%s][%s] EnterLimit Info Not recieved [%d][%d][%d]",
					  lpObj->AccountID, lpObj->Name, lpObj->Class, lpObj->Level, cSquareNumber + 1);
		}
		else
		{
			g_Log.Add("[DevilSquare] [%s][%s] EnterLimit Over [%d][%d][%d], Count:[%d]",
					  lpObj->AccountID, lpObj->Name, lpObj->Class, lpObj->Level, cSquareNumber + 1, lpObj->m_PlayerData->m_btEventMapEnterCount[EVENTMAP_DEVILSQUARE]);
		}

		return;
	}

	CItem* lpTicket = &lpObj->pInventory[iTicketPos];

	if(lpTicket->IsItem() == FALSE || ((lpTicket->m_Type != ITEMGET(14, 19) || lpTicket->m_Level != 0) && (lpTicket->m_Type != ITEMGET(13, 46) || lpTicket->m_Durability <= 0.0f))) // Devil's Invitation
	{
		pResult.Result = 1;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("[DevilSquare][%s][%s] Move DevilSquare Fail, Invalid ticket item [%d][%d]", lpObj->AccountID, lpObj->Name, lpObj->Level, cSquareNumber + 1);
		return;
	}

	int iLevelCheck = g_DevilSquare.CheckEnterLevel(aIndex, cSquareNumber);

	if(iLevelCheck != 0)
	{
		if(iLevelCheck == -1 || iLevelCheck == 1)
		{
			pResult.Result = (iLevelCheck == -1) ? 4 : 3;
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		}

		return;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	if(bEventServer == false)
	{
		g_EventMapPoint.GDReqEventMapEnter(lpObj, EVENTMAP_ENTER_DEVILSQUARE, cSquareNumber, iTicketPos, iPassPos);
		return;
	}

	// dump 1405FE47C: the user list of the square is cleaned, then the user is reserved and takes the reservation at once
	// (CDevilSquare::ReserveEnter / EnterReservedUser), as a user of another server; without place the 0 already sent is
	// followed by a 5
	g_DevilSquare.CheckUsersOnConnect(cSquareNumber);

	if(g_DevilSquare.ReserveEnter(cSquareNumber, lpObj->AccountID, lpObj->Name) == FALSE || g_DevilSquare.EnterReservedUser(cSquareNumber, aIndex) == FALSE)
	{
		pResult.Result = 5;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iMoveGate = CDevilSquare::GetMoveGate(cSquareNumber);

	if(iMoveGate == -1) // dump 1405FE4E0: nothing is used
	{
		g_Log.Add("[DevilSquare][%s][%s] GetDevilSquareMoveGate() failed", lpObj->AccountID, lpObj->Name);
		return;
	}

	// dump 1405FE508..1405FE554: square number + 1 and the ticket serial
	g_Log.Add("[DevilSquare][%s][%s] Move DevilSquare success [%d][%d] RemoveItem:[%s][%I64d]",
			  lpObj->AccountID, lpObj->Name, lpObj->Level, cSquareNumber + 1, lpTicket->GetName(), lpTicket->m_Number);

	g_EventMapPoint.UseEventItem(lpObj, iTicketPos);

	// dump 1405FE5D3..1405FE5FA: a deleted ticket ((14,19) or the last (13,46)) is followed by the result 0 again
	if(lpObj->pInventory[iTicketPos].IsItem() == FALSE)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
	}

	g_EventMapPoint.UseEventItem(lpObj, iPassPos);

	lpObj->m_nEventExp = 0;
	lpObj->m_nEventScore = 0;
	lpObj->m_nEventMoney = 0;
	lpObj->m_bDevilSquareIndex = cSquareNumber;
	lpObj->m_bDevilSquareAuth = true;
	lpObj->m_IfState.state = 0;
	lpObj->m_IfState.type = 0;
	lpObj->m_IfState.use = 0;

	gObjMoveGate(lpObj->m_Index, iMoveGate);
	LuaPlugin_OnDevilSquareEnter(lpObj->m_Index, cSquareNumber); // Plugins\LuaAPI (dump GCReqmoveDevilSquare -> 140628BE0)
}






// S22 IGC.GameServer_R_dump.exe sub_1405FE850: the playing users of the map (CDevilSquare::ProcPlaying 92 for the maps 9 / 32)
void GameProtocol::AllSendSameMapMsg(UCHAR * Msg, int size, BYTE mapnumber)
{
	for ( int n=0;n<g_ConfigRead.server.GetObjectMax();n++)
	{
		if ( gObj[n].Connected == PLAYER_PLAYING )
		{
			if ( gObj[n].Type == OBJ_USER )
			{
				if ( gObj[n].MapNumber == mapnumber )
				{
					IOCP.DataSend(n, Msg, size);
				}
			}
		}
	}
}







void GameProtocol::GCUseEndEventChipRescv(int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.AddC(TColor::Red,  "error-L3 [%s][%d]", __FILE__, __LINE__);
		return;
	}

	if ( gObj[aIndex].m_IfState.use && gObj[aIndex].m_IfState.type == 9 )
	{
		gObj[aIndex].m_IfState.state = 0;
		gObj[aIndex].m_IfState.type = 0;
		gObj[aIndex].m_IfState.use = 0;
	}
}

struct PMSG_REQ_RESET_EVENTCHIP
{
	PBMSG_HEAD2 h;	// C1:[04:Rena] [09:Stone]
	int iINDEX;	// 4
	char szUID[11];	// 8
};

void GameProtocol::GCUseRenaChangeZenRecv(PMSG_EXCHANGE_EVENTCHIP* lpMsg, int aIndex)
{
	if ( gObj[aIndex].UseEventServer )
		return;

	gObj[aIndex].UseEventServer = TRUE;

	PMSG_REQ_RESET_EVENTCHIP pMsg;

	if ( lpMsg->btType == 1 )	// Stone?
		PHeadSubSetB((LPBYTE)&pMsg, 0xCE, 0x09, sizeof(pMsg));
	else
		PHeadSubSetB((LPBYTE)&pMsg, 0xCE, 0x04, sizeof(pMsg));

	pMsg.iINDEX = aIndex;
	strcpy(pMsg.szUID, gObj[aIndex].AccountID);

	wsDataCli.DataSend((PCHAR)&pMsg, sizeof(pMsg));

	if ( lpMsg->btType == 0x01 )
		g_Log.Add("[EventChip] [%s][%s] Request Change Stones", gObj[aIndex].AccountID, gObj[aIndex].Name);
	else
		g_Log.Add("[EventChip] [%s][%s] Request Change Rena", gObj[aIndex].AccountID, gObj[aIndex].Name);
}

struct PMSG_SEND_QEUSTINFO
{
	PBMSG_HEAD h;	// C1:A0
	BYTE Count;	// 3
	BYTE State[50];	// 4
};

void GameProtocol::CGRequestQuestInfo(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->Type != OBJ_USER)
	{
		return;
	}

	if ( lpObj->m_PlayerData->m_SendQuestInfo != 0 )
		return;

	int questcount = g_QuestInfo.GetQeustCount();
	int foundquest = 0;

	PMSG_SEND_QEUSTINFO pMsg;
	LPQUEST_INFO lpQuestInfo;

	memcpy(pMsg.State, lpObj->m_PlayerData->m_Quest, sizeof(pMsg.State));
	int i;
	for (i=0;i<MAX_QUEST_INFO;i++)
	{
		lpQuestInfo = g_QuestInfo.GetQuestInfo(i);

		if ( lpQuestInfo )
		{
			foundquest++;

			if ( foundquest == questcount )
			{
				break;
			}
		}
	}

	int iSize = i/4+5;

	PHeadSetB((LPBYTE)&pMsg, S2C_QUEST_INFO, iSize);
	pMsg.Count = i;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, iSize);
	lpObj->m_PlayerData->m_SendQuestInfo = true;
}

void GameProtocol::GCSendQuestInfo(int aIndex, int QuestIndex) // Third Quest
{
	if(gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	CGRequestQuestInfo(aIndex);
	LPOBJ lpObj = &gObj[aIndex];
	PMSG_SETQUEST pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0xA1, sizeof(pMsg));
	pMsg.QuestIndex = QuestIndex;
	pMsg.State = g_QuestInfo.GetQuestStateBYTE(lpObj, QuestIndex);

	if ( pMsg.State != 0 )
		IOCP.DataSend(aIndex, (UCHAR*)&pMsg, sizeof(pMsg));
}


struct PMSG_SETQUEST_RESULT
{
	PBMSG_HEAD h;	// C1:F1 (9.5 A2)
	BYTE QuestIndex;	// 3
	BYTE Result;	// 4
	BYTE State;	// 5
};


// dump 1405FECA0: in a 4th / 5th class quest area the members change the state together
void GameProtocol::CGSetQuestState(PMSG_SETQUEST* lpMsg, int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == FALSE )
	{
		return;
	}

	// dump 1405FECD5: on the instance server the quest maps of the 4th (6000..6999, sub_140085260) and 5th class
	// (11000..11999, sub_14009A260) answer by their own quest
	if ( IsInstanceSystemServer() == TRUE )
	{
		if ( Is4thQuestInstanceMap(gObj[aIndex].MapNumber) == true )
		{
			g_4thClassQuest.CGSetQuestState(aIndex, lpMsg->QuestIndex);
			return;
		}

		if ( Is5thQuestInstanceMap(gObj[aIndex].MapNumber) == true )
		{
			g_5thClassQuest.CGSetQuestState(aIndex, lpMsg->QuestIndex);
			return;
		}
	}

	this->GCSetQuestStateResult(aIndex, lpMsg->QuestIndex);
}

void GameProtocol::GCSetQuestStateResult(int aIndex, BYTE btQuestIndex)
{
	LPOBJ lpObj = &gObj[aIndex];
	PMSG_SETQUEST_RESULT pMsg;

	PHeadSetB((LPBYTE)&pMsg, S2C_QUEST_SET_STATE, sizeof(pMsg));
	pMsg.QuestIndex = btQuestIndex;
	pMsg.Result = g_QuestInfo.SetQuestState(lpObj, btQuestIndex, 0);
	pMsg.State = g_QuestInfo.GetQuestStateBYTE(lpObj, btQuestIndex);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::GCEventTimerSend(int aIndex, int iTime, BYTE btSubType, BYTE btType, BYTE btStop)	// A5:01 (dump 14061CC40)
{
	PMSG_EVENT_TIMER pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xA5, 0x01, sizeof(pMsg));
	pMsg.btType = btType;
	pMsg.btSubType = btSubType;
	pMsg.iTime = iTime;
	pMsg.btStop = btStop;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}


struct PMSG_SETQUEST_PRIZE	// C1 A3, 10 bytes (dump 1405FEDA0)
{
	PBMSG_HEAD h;
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
	BYTE Type;	// 5
	BYTE Count;	// 6: the class (DbClass >> 4) for 201 / 204 / 206 / 207
	BYTE btPad7;	// 7
	WORD wChangeUp;	// 8..9: the change-up bitmask (DbClass & 0x0F) for 201 / 204 / 206 / 207, read as WORD [pkt+8] by main.exe
};

static_assert(sizeof(PMSG_SETQUEST_PRIZE) == 10 && offsetof(PMSG_SETQUEST_PRIZE, wChangeUp) == 8, "S22 PMSG_SETQUEST_PRIZE must be 10 bytes with wChangeUp at +8");


void GameProtocol::GCSendQuestPrize(int aIndex, BYTE Type, BYTE Count)
{
	CGRequestQuestInfo(aIndex);
	LPOBJ lpObj = &gObj[aIndex];

	PMSG_SETQUEST_PRIZE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0xA3, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(lpObj->m_Index);
	pMsg.NumberL = SET_NUMBERL(lpObj->m_Index);
	pMsg.Type = Type;
	pMsg.Count = Count;

	if ( Type == 201 || Type == 204 || Type == 206 || Type == 207 )	// class changes
	{
		pMsg.Count = lpObj->m_PlayerData->DbClass >> 4;
		pMsg.wChangeUp = lpObj->m_PlayerData->DbClass & 0x0F;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	MsgSendV2(lpObj, (LPBYTE)&pMsg, sizeof(pMsg));
}



void GameProtocol::CGCloseWindow(int aIndex)
{
	if ( LuaPlugin_OnCloseWindow(aIndex) != 0 )	// Plugins\LuaAPI (dump 1405FF1A0): non-zero keeps the window
	{
		return;
	}

	if ( gObj[aIndex].m_IfState.use && gObj[aIndex].m_IfState.type )
	{
		if ( gObj[aIndex].m_IfState.type == 7 )
			return;

		if ( gObj[aIndex].m_IfState.type == 10)	// Marlon
		{
			if (gObj[aIndex].TargetNpcNumber != -1 && gObj[gObj[aIndex].TargetNpcNumber].Class == 229)
			{
				gQeustNpcTeleport.TalkRefDel();
				gObj[aIndex].TargetNpcNumber = -1;
			}
		}

		if (gObj[aIndex].TargetNpcNumber != -1 && gObj[gObj[aIndex].TargetNpcNumber].Class == 568)
		{
			gQuestExpNpcTeleport.TalkRefDel();
			gObj[aIndex].TargetNpcNumber = -1;
		}

		if (gObj[aIndex].TargetNpcNumber != -1 && gObj[gObj[aIndex].TargetNpcNumber].Class == 766)	// Sent of a 4th class quest area
		{
			g_4thClassQuest.NpcTalkEnd(gObj[aIndex].TargetNpcNumber);
			gObj[aIndex].TargetNpcNumber = -1;
		}

		if (gObj[aIndex].TargetNpcNumber != -1 && gObj[gObj[aIndex].TargetNpcNumber].Class == 941)	// Eunice of a 5th class quest area
		{
			g_5thClassQuest.NpcTalkEnd(gObj[aIndex].TargetNpcNumber);
			gObj[aIndex].TargetNpcNumber = -1;
		}

		if ( gObj[aIndex].m_IfState.type == 3 )
		{
			gObj[aIndex].TargetNpcNumber = -1;
			gObj[aIndex].m_PlayerData->m_bShopCommand = false;	// dump CGCloseWindow: the HuntShopCMD shop
		}

		if ( gObj[aIndex].m_IfState.type == 1 )
		{
			CGTradeCancelButtonRecv(aIndex);
		}

		if ( gObj[aIndex].m_IfState.type == 6 )
		{
			CGWarehouseUseEnd(aIndex);
		}

		if ( gObj[aIndex].m_IfState.type == 13 )
		{
			g_MixSystem.ChaosBoxInit(&gObj[aIndex]);
			gObjInventoryCommit(aIndex);
		}

		gObj[aIndex].m_IfState.state = 0;
		gObj[aIndex].m_IfState.type = 0;
		gObj[aIndex].m_IfState.use = 0;
	}
}



// S22 IGC.GameServer_R_dump.exe sub_1405FF2E0: existing complete entry.
// Preserve physical client frame size and bind the validated actor once;
// original checks/reservations/consumption are retained, CC shares preparation.
void GameProtocol::CGRequestEnterBloodCastle(PMSG_REQ_MOVEBLOODCASTLE* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(*lpMsg) || lpMsg->h.c != 0xC1 || lpMsg->h.size != iSize || lpMsg->h.headcode != C2S_BLOODCASTLE_ENTER)
	{
		return;
	}

	if(!ObjectMaxRange(iIndex))
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	if(lpObj->Type != OBJ_USER || lpObj->Connected <= PLAYER_LOGGED || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	BYTE btBridgeNumber = lpMsg->iBridgeNumber;
	BYTE btInvisibleCourtItemPos = lpMsg->iItemPos;
	int iPassPos = -1;
	bool bEventServer = g_ConfigRead.server.GetServerType() == SERVER_MARKET;
	PMSG_RESULT_MOVEBLOODCASTLE pResult{};

	PHeadSetB((LPBYTE)&pResult, S2C_BLOODCASTLE_ENTER_RESULT, sizeof(pResult));
	pResult.Result = 0;

	if(lpObj->Type != OBJ_USER || lpObj->Connected <= PLAYER_LOGGED)
	{
		return;
	}

	if(lpObj->m_IfState.use && lpObj->m_IfState.type != 12)
	{
		return;
	}
	g_EventMapPoint.ResetPoint(lpObj); // dump 1405FF2E0

	// dump 1405FF39D: Common.ini CustomEventWindowMove, out of the market server the event window only moves to a gate
	if(g_ConfigRead.data.common.CustomEventWindowMove == true && bEventServer == false)
	{
		gObjMoveGate(iIndex, g_ConfigRead.data.common.CustomEventWindowMoveGateBC);
		return;
	}

	if(g_ConfigRead.data.common.PKEnterEventAllow == false)
	{
		if((lpObj->PartyNumber >= 0 && gParty.GetPKPartyPenalty(lpObj->PartyNumber) >= 5) || (lpObj->PartyNumber < 0 && lpObj->m_PK_Level >= 4))
		{
			pResult.Result = 7;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if(btBridgeNumber >= 7 || MAIN_INVENTORY_RANGE(btInvisibleCourtItemPos) == FALSE)
	{
		pResult.Result = 1;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(bEventServer == true && g_BloodCastle.CheckCanEnter(btBridgeNumber) == false)
	{
		pResult.Result = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	CItem* lpTicket = &lpObj->pInventory[btInvisibleCourtItemPos];

	if(lpTicket->IsItem() == FALSE || ((lpTicket->m_Type != ITEMGET(13, 18) || lpTicket->m_Level != 0) && (lpTicket->m_Type != ITEMGET(13, 47) || lpTicket->m_Durability <= 0.0f)))
	{
		pResult.Result = 1;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	UINT64 dwITEM_SERIAL = lpTicket->m_Number;
	int iEnterCheck = g_EventMapPoint.CheckEnterLimit(lpObj, EVENTMAP_BLOODCASTLE, &iPassPos);

	if(iEnterCheck != EVENTMAP_ENTER_OK)
	{
		pResult.Result = (iEnterCheck == EVENTMAP_ENTER_NOT_LOADED) ? 10 : 11;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iRESULT = g_BloodCastle.CheckEnterLevel(iIndex, btBridgeNumber + 1);

	if(iRESULT != 0)
	{
		if(iRESULT == -1 || iRESULT == 1)
		{
			pResult.Result = (iRESULT == -1) ? 4 : 3;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		}

		return;
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);

	if(bEventServer == false)
	{
		g_EventMapPoint.GDReqEventMapEnter(lpObj, EVENTMAP_ENTER_BLOODCASTLE, btBridgeNumber, btInvisibleCourtItemPos, iPassPos);
		return;
	}

	// dump 1405FF636: the places of the users that left the castle and the expired reservations are freed, then the place is
	// reserved for the user (1402F5880) and taken at once (1402F5710), as for a user of another server
	g_BloodCastle.CheckUsersOnConnect(btBridgeNumber);
	int iBC_INDEX = -1;

	if(g_BloodCastle.ReserveEnter(btBridgeNumber, lpObj->AccountID, lpObj->Name) == true)
	{
		iBC_INDEX = g_BloodCastle.EnterUserBridge(btBridgeNumber, iIndex);
	}

	if(iBC_INDEX == -1)
	{
		pResult.Result = 5;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	g_EventMapPoint.UseEventItem(lpObj, btInvisibleCourtItemPos);
	g_EventMapPoint.UseEventItem(lpObj, iPassPos);

	lpObj->m_cBloodCastleIndex = btBridgeNumber;
	lpObj->m_cBloodCastleSubIndex = iBC_INDEX;
	lpObj->m_iBloodCastleEXP = 0;
	lpObj->m_IfState.state = 0;
	lpObj->m_IfState.type = 0;
	lpObj->m_IfState.use = 0;

	g_BloodCastle.SearchUserDeleteQuestItem(iIndex);
	char szTemp[256];
	wsprintf(szTemp, Lang.GetText(lpObj->m_iLangID, 74), btBridgeNumber + 1);
	GCServerMsgStringSend(szTemp, iIndex, 1);
	IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);

	static const int s_BloodCastleGate[7] = {66, 67, 68, 69, 70, 71, 80};
	gObjMoveGate(iIndex, s_BloodCastleGate[btBridgeNumber]);

	g_Log.Add("[Blood Castle][%d][%s][%s] Entered Blood Castle, Ticket Item Serial:[%I64d]",
			  btBridgeNumber + 1, lpObj->AccountID, lpObj->Name, dwITEM_SERIAL);
	LuaPlugin_OnBloodCastleEnter(iIndex, btBridgeNumber + 1); // Plugins\LuaAPI (dump 1405FF2E0 -> 1406291F0)
}





// S22 IGC.GameServer_R_dump.exe sub_1405FFA60: existing complete entry.
// Preserve physical client frame size and bind the validated actor once;
// original checks/reservations/consumption are retained, CC shares preparation.
void GameProtocol::CGRequestEnterChaosCastle(PMSG_REQ_MOVECHAOSCASTLE* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(*lpMsg) || lpMsg->h.c != 0xC1 || lpMsg->h.size != iSize || lpMsg->h.headcode != C2S_CHAOSCASTLE)
	{
		return;
	}

	if(!ObjectMaxRange(iIndex))
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	if(lpObj->Type != OBJ_USER || lpObj->Connected <= PLAYER_LOGGED || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	BYTE btChaosCastleNumber = lpMsg->iChaosCastleNumber - 1;
	BYTE btGuardMailSetItemPos = lpMsg->iItemPos;
	int iITEM_LEVEL = 0;
	UINT64 dwITEM_SERIAL = 0;
	int iPassPos = -1;
	bool bEventServer = g_ConfigRead.server.GetServerType() == SERVER_MARKET; // S22: the event runs in the market server
	PMSG_RESULT_MOVECHAOSCASTLE pResult{};

	PHeadSubSetB((LPBYTE)&pResult, 0xAF, 0x01, sizeof(pResult));
	pResult.Result = 0;

	if(lpObj->Type != OBJ_USER || lpObj->Connected <= PLAYER_LOGGED)
	{
		return;
	}

	g_EventMapPoint.ResetPoint(lpObj); // dump CGRequestEnterChaosCastle

	if(BC_MAP_RANGE(lpObj->MapNumber) ||
	   CC_MAP_RANGE(lpObj->MapNumber) ||
	   DS_MAP_RANGE(lpObj->MapNumber) ||
	   (IT_MAP_RANGE(lpObj->MapNumber) || ITL_MAP_RANGE(lpObj->MapNumber)) ||
	   DG_MAP_RANGE(lpObj->MapNumber) ||
	   IMPERIAL_MAP_RANGE(lpObj->MapNumber) ||
	   lpObj->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL ||
	   g_ConfigRead.server.GetServerType() == SERVER_ARCA)
	{
		PMSG_NOTICE pNotice{};
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(lpObj->m_iLangID, 118));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);
		return;
	}

	if(lpObj->m_IfState.use && lpObj->m_IfState.type != 12)
	{
		return;
	}

	// dump 1405FFBF2: no EF:09 party matching answer here; the party matching member leaves through CGPartyDelUser (1406000FD)

	if(g_ConfigRead.pk.bPkPenaltyDisable == FALSE)
	{
		BOOL bPlayerKiller = FALSE; // Season 2.5 add-on

		if(lpObj->PartyNumber >= 0) // Season 2.5 add-on
		{
			if(gParty.GetPKPartyPenalty(lpObj->PartyNumber) >= 6)
			{
				bPlayerKiller = TRUE;
			}
		}
		else if(lpObj->m_PK_Level >= 6)
		{
			bPlayerKiller = TRUE;
		}

		if(bPlayerKiller == TRUE)
		{
			PMSG_NOTICE pNotice{};
			TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(lpObj->m_iLangID, 119));
			IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);
			return;
		}
	}

	if(gObjDuelCheck(lpObj) == TRUE)
	{
		PMSG_NOTICE pNotice{};
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(lpObj->m_iLangID, 120));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);
		return;
	}

	if(lpObj->m_PlayerData->lpGuild)
	{
		if(lpObj->m_PlayerData->lpGuild->WarState == 1)
		{
			PMSG_NOTICE pNotice{};
			TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(lpObj->m_iLangID, 121));
			IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);
			return;
		}
	}

	// dump 1405FFC43..1405FFCA1: no riding pet check (Lang 122 is not used by the S22 dump); the Dark Raven check comes after the
	// Armor of Guardman (1405FFD63)

	BOOL bPlayerKiller = FALSE; // Season 2.5 add-on

	if(lpObj->PartyNumber >= 0) // Season 2.5 add-on
	{
		if(gParty.GetPKPartyPenalty(lpObj->PartyNumber) >= 5)
		{
			bPlayerKiller = TRUE;
		}
	}
	else if(lpObj->m_PK_Level >= 4)
	{
		bPlayerKiller = TRUE;
	}

	if(bPlayerKiller == TRUE)
	{
		pResult.Result = 8;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iENTER_LEVEL = g_ChaosCastle.GetUserLevelToEnter(iIndex);

	if(iENTER_LEVEL == -1)
	{
		pResult.Result = 1;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// the dump checks the castle state on the market server only after paying the fee and using the items (1406001E4, result 2
	// with the zen and the Armor of Guardman gone); we keep the check before anything is taken
	if(bEventServer == true && g_ChaosCastle.CheckCanEnter(iENTER_LEVEL) == false)
	{
		pResult.Result = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(lpObj->pInventory[btGuardMailSetItemPos].IsItem() == TRUE)
	{
		if(lpObj->pInventory[btGuardMailSetItemPos].m_Type == ITEMGET(13, 29) || // Armor of Guardman
		   (lpObj->pInventory[btGuardMailSetItemPos].m_Type == ITEMGET(13, 121) && lpObj->pInventory[btGuardMailSetItemPos].m_Durability > 0.0f))
		{
			iITEM_LEVEL = lpObj->pInventory[btGuardMailSetItemPos].m_Level;
			dwITEM_SERIAL = lpObj->pInventory[btGuardMailSetItemPos].m_Number;
		}
		else
		{
			pResult.Result = 1;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}
	else
	{
		pResult.Result = 1;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump 1405FFD63: a Dark Raven (ChaosMixGetPetItemType 0) at the raven position without ChaosCastle.xml AllowDarkLordSpirit;
	// no transformation ring check (Lang 123 is not used by the S22 dump)
	if(ChaosMixGetPetItemType(lpObj->pInventory[lpObj->m_btDarkSpiritPos].m_Type) == 0 && g_ChaosCastle.IsAllowDarkLordSpirit() == false)
	{
		GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 675), iIndex, 1);
		return;
	}

	// dump 1405FFD91: an equipped flag (PlayerData+85272)
	short sFlagPos = lpObj->m_PlayerData->m_sEquipFlagPos;

	if(sFlagPos >= INVETORY_WEAR_SIZE && sFlagPos < MAIN_INVENTORY_SIZE && lpObj->pInventory[sFlagPos].IsItem() == TRUE)
	{
		GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 851), iIndex, 1);
		return;
	}

	// dump 1405FFDE5: only from a safe zone, without an answer
	if((MapC[lpObj->MapNumber].GetAttr(lpObj->X, lpObj->Y) & 1) == 0)
	{
		return;
	}

	// dump 1405FFE1F: the Chaos Castle notice of the server group opened the entry (CEventMapPoint::DGAnsEventMapNotice)
	if(g_EventMapPoint.IsChaosCastleOpen() == false)
	{
		pResult.Result = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iEnterCheck = g_EventMapPoint.CheckEnterLimit(lpObj, EVENTMAP_CHAOSCASTLE, &iPassPos); // dump 1405FFE32

	if(iEnterCheck != EVENTMAP_ENTER_OK)
	{
		pResult.Result = (iEnterCheck == EVENTMAP_ENTER_NOT_LOADED) ? 10 : 11;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int iBC_INDEX = -1;

	if(bEventServer == false)
	{
		if(g_ChaosCastle.CheckUserEnterMoney(iIndex, iENTER_LEVEL) == FALSE)
		{
			pResult.Result = 7;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		g_EventMapPoint.GDReqEventMapEnter(lpObj, EVENTMAP_ENTER_CHAOSCASTLE, iENTER_LEVEL, btGuardMailSetItemPos, iPassPos);
		return;
	}

	if(g_ChaosCastle.CheckUserEnterMoney(iIndex, iENTER_LEVEL))
	{
		// dump 1406001F4: the places of the left users and the expired reservations are freed, then the place is reserved for
		// the user and taken at once (CChaosCastle::ReserveEnter / EnterUserChaosCastle), as for a user of another server
		g_ChaosCastle.CheckUsersOnConnect(iENTER_LEVEL);

		if(g_ChaosCastle.ReserveEnter(iENTER_LEVEL, lpObj->AccountID, lpObj->Name) == false)
		{
			pResult.Result = 5;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		iBC_INDEX = g_ChaosCastle.EnterUserChaosCastle(iENTER_LEVEL, iIndex);

		if(iBC_INDEX == -1)
		{
			pResult.Result = 5;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}
	else
	{
		pResult.Result = 7;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	BOOL bRES = g_ChaosCastle.PayUserEnterMoney(iIndex, iENTER_LEVEL);

	if(bRES == FALSE)
	{
		g_ChaosCastle.LeaveUserChaosCastle(iENTER_LEVEL, iIndex);
		pResult.Result = 5;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	g_EventMapPoint.UseEventItem(lpObj, btGuardMailSetItemPos);
	g_EventMapPoint.UseEventItem(lpObj, iPassPos);

	IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);

	lpObj->m_cChaosCastleIndex = iENTER_LEVEL;
	lpObj->m_cChaosCastleSubIndex = iBC_INDEX;
	lpObj->m_IfState.state = 0;
	lpObj->m_IfState.type = 0;
	lpObj->m_IfState.use = 0;

	g_PersonalStore.CloseStore(iIndex);

	if(lpObj->PartyNumber >= 0)
	{
		PMSG_PARTYDELUSER pMsg{};
		int pindex = gParty.GetIndex(lpObj->PartyNumber, iIndex, lpObj->DBNumber);

		if(pindex >= 0)
		{
			pMsg.Number = pindex;
			memcpy(pMsg.szTargetName, lpObj->Name, MAX_ACCOUNT_LEN + 1);

			if(lpObj->m_PlayerData->m_bUsePartyMatching == true) // dump CGRequestEnterChaosCastle
			{
				CGPartyDelUser(&pMsg, iIndex, 1, 2);
			}
			else
			{
				CGPartyDelUser(&pMsg, iIndex, 0, 0);
			}
		}
	}

	// dump 140600120..1406001AB: the summon of a Wizard, an Elf or an Illusion Knight is killed
	if((lpObj->Class == CLASS_WIZARD || lpObj->Class == CLASS_ELF || lpObj->Class == CLASS_ILLUSIONKNIGHT) && lpObj->m_RecallMon >= 0)
	{
		GCRecallMonLife(iIndex, 60, 0);
		gObjMonsterCallKill(iIndex);
	}

	char szTemp[256];
	wsprintf(szTemp, Lang.GetText(lpObj->m_iLangID, 124), iENTER_LEVEL + 1);
	GCServerMsgStringSend(szTemp, iIndex, 1);

	switch(iENTER_LEVEL + 1)
	{
	case 1:
		gObjMoveGate(iIndex, 82);
		break;
	case 2:
		gObjMoveGate(iIndex, 83);
		break;
	case 3:
		gObjMoveGate(iIndex, 84);
		break;
	case 4:
		gObjMoveGate(iIndex, 85);
		break;
	case 5:
		gObjMoveGate(iIndex, 86);
		break;
	case 6:
		gObjMoveGate(iIndex, 87);
		break;
	case 7:
		gObjMoveGate(iIndex, 272);
		break;
	}

	g_Log.Add("[Chaos Castle] (%d) (Account:%s, Name:%s) Entered Chaos Castle (Guard Mail Set Serial:%I64d)",
			  iENTER_LEVEL + 1, lpObj->AccountID, lpObj->Name, dwITEM_SERIAL);
	LuaPlugin_OnChaosCastleEnter(iIndex, iENTER_LEVEL); // Plugins\LuaAPI (dump CGRequestEnterChaosCastle -> 1406292A0)
}



void GameProtocol::CGRequestRepositionUserInChaosCastle(PMSG_REQ_REPOSUSER_IN_CC * lpMsg, int aIndex)
{
	if ( !gObjIsConnected(aIndex) )
		return;

	if ( !CC_MAP_RANGE(gObj[aIndex].MapNumber) )
		return;

	if ( g_ChaosCastle.ObjSetPosition(aIndex, gObj[aIndex].X, gObj[aIndex].Y) == TRUE )
		gObj[aIndex].m_iChaosCastleBlowTime = GetTickCount();
}



struct PMSG_REQ_2ANIV_SERIAL
{
	PBMSG_HEAD2 h;	// C1:08
	int iINDEX;	// 8
	char szUID[MAX_ACCOUNT_LEN+1];	// 8
	char SERIAL1[5];	// 13
	char SERIAL2[5];	// 18
	char SERIAL3[5];	// 1D
	int iMEMB_GUID;	// 24
};

void GameProtocol::CGRequestLottoRegister(PMSG_REQ_2ANV_LOTTO_EVENT* lpMsg, int aIndex)
{
	PMSG_REQ_2ANIV_SERIAL pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xCE, 0x08, sizeof(pMsg));

	if ( gObj[aIndex].UseEventServer )
		return;

	gObj[aIndex].UseEventServer = TRUE;
	pMsg.iINDEX = aIndex;
	pMsg.iMEMB_GUID = gObj[aIndex].DBNumber;
	memcpy(pMsg.szUID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
	pMsg.szUID[MAX_ACCOUNT_LEN] = 0;
	memcpy(pMsg.SERIAL1, lpMsg->SERIAL1, 4);
	pMsg.SERIAL1[4] = 0;
	memcpy(pMsg.SERIAL2, lpMsg->SERIAL2, 4);
	pMsg.SERIAL2[4] = 0;
	memcpy(pMsg.SERIAL3, lpMsg->SERIAL3, 4);
	pMsg.SERIAL3[4] = 0;

	wsDataCli.DataSend((PCHAR)&pMsg, sizeof(pMsg));

	g_Log.Add("[Mu_2Anv_Event] [%s][%s] Register Lotto Number (Serial: %s-%s-%s)",
		gObj[aIndex].AccountID, gObj[aIndex].Name, pMsg.SERIAL1, pMsg.SERIAL2, pMsg.SERIAL3);
}




struct PMSG_GETITEMINFO_FOR_PARTY
{
	PBMSG_HEAD h;	// C1:47
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
	UINT ItemInfo;	// 8
	BYTE Level;	// C
};

void GameProtocol::GCSendGetItemInfoForParty(int aIndex, CMapItem * lpItem)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(!lpItem)
		return;

	if ( lpObj->PartyNumber >= 0)
	{
		PMSG_GETITEMINFO_FOR_PARTY pMsg;

		pMsg.h.c = 0xC1;
		pMsg.h.headcode = 0x47;
		pMsg.h.size = sizeof(pMsg);
		pMsg.NumberH = SET_NUMBERH(aIndex);
		pMsg.NumberL = SET_NUMBERL(aIndex);
		// S22 bit layout (dump 140600730): 14-bit item number, flags from bit 17
		pMsg.ItemInfo = lpItem->m_Type & 0x3FFF;

		if ( lpItem->m_Option1 )
			pMsg.ItemInfo |= 0x20000;

		if ( lpItem->m_Option2 )
			pMsg.ItemInfo |= 0x40000;

		if ( lpItem->m_Option3 )
			pMsg.ItemInfo |= 0x80000;

		// dump 140600730: no excellent / set flag for a socket item type (IsEnableSocketItem 1404E4C30)
		if ( lpItem->m_NewOption && g_SocketOptionSystem.IsEnableSocketItem(lpItem) == false )
			pMsg.ItemInfo |= 0x100000;

		if ( lpItem->m_SetOption && g_SocketOptionSystem.IsEnableSocketItem(lpItem) == false )
			pMsg.ItemInfo |= 0x200000;

		if (g_kItemSystemFor380.Is380OptionItem((lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL))
			pMsg.ItemInfo |= 0x400000;

		pMsg.Level = lpItem->m_Level;
		
		int partycount = gParty.GetPartyCount(lpObj->PartyNumber);

		if ( partycount >= 0 )
		{
			for ( int n=0;n<MAX_USER_IN_PARTY;n++)
			{
				int number = gParty.m_PartyS[lpObj->PartyNumber].Number[n];

				if ( number >= 0 )
				{
					IOCP.DataSend(number, (LPBYTE)&pMsg, pMsg.h.size);
				}
			}
		}
	}
}


struct PMSG_EFFECTINFO
{
	PBMSG_HEAD h;	// C1:48
	BYTE NumberH;	// 3
	BYTE NumberL;	// 4
	BYTE btType;	// 5
};

void GameProtocol::GCSendEffectInfo(int aIndex, BYTE btType)
{
	if ( ObjectMaxRange(aIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_EFFECTINFO pMsg;

	pMsg.h.c = 0xC1;
	pMsg.h.headcode = 0x48;
	pMsg.h.size = sizeof(pMsg);
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);
	pMsg.btType = btType;

	if ( btType == 17 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}

	MsgSendV2(lpObj, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::CGRequestPetItemCommand(PMSG_REQUEST_PET_ITEM_COMMAND * lpMsg, int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.Add("error-L2 : Index %s %d", __FILE__, __LINE__);
		return;
	}

	if ( !ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpMsg->PetType )
		return;

	int iTargetIndex = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);
	gDarkSpirit[aIndex- g_ConfigRead.server.GetObjectStartUserIndex()].ChangeCommand(lpMsg->Command, iTargetIndex);
}



void GameProtocol::CGRequestPetItemInfo(PMSG_REQUEST_PET_ITEMINFO * lpMsg, int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.Add("error-L2 : Index %s %d", __FILE__, __LINE__);
		return;
	}

	if ( !ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpMsg->PetType != 0 && lpMsg->PetType != 1 )
		return;
	
	PMSG_SEND_PET_ITEMINFO pMsg;

	pMsg.h.set((LPBYTE)&pMsg, S2C_PET_ITEM_INFO, sizeof(pMsg));
	pMsg.PetType = lpMsg->PetType;
	pMsg.InvenType = lpMsg->InvenType;
	pMsg.nPos = lpMsg->nPos;

	if ( lpMsg->InvenType == 0 )	// Inventory
	{
		if ( !INVENTORY_RANGE(lpMsg->nPos))
		{
			g_Log.Add("[PetItem] [%s][%s] RequestPetItem Invalid Iventory nPos %d",
				lpObj->AccountID, lpObj->Name, lpMsg->nPos);

			return;
		}

		if ( lpObj->pInventory[lpMsg->nPos].IsItem() )
		{
			pMsg.Level = lpObj->pInventory[lpMsg->nPos].m_PetItem_Level;
			pMsg.Exp = lpObj->pInventory[lpMsg->nPos].m_PetItem_Exp - gPetItemExp.m_DarkSpiritExpTable[pMsg.Level];
			pMsg.Dur = (BYTE)lpObj->pInventory[lpMsg->nPos].m_Durability;

			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		}
	}
	else if ( lpMsg->InvenType == 1 )	// Warehouse
	{
		if ( lpObj->LoadWareHouseInfo != false )
		{
			if ( !WAREHOUSE_RANGE(lpMsg->nPos))
			{
				g_Log.Add("[PetItem] [%s][%s] RequestPetItem Invalid WareHouse nPos %d",
					lpObj->AccountID, lpObj->Name, lpMsg->nPos);

				return;
			}

			if ( lpObj->pWarehouse[lpMsg->nPos].IsItem() )
			{
				pMsg.Level = lpObj->pWarehouse[lpMsg->nPos].m_PetItem_Level;
				pMsg.Exp = lpObj->pWarehouse[lpMsg->nPos].m_PetItem_Exp - gPetItemExp.m_DarkSpiritExpTable[pMsg.Level];		
				pMsg.Dur = (BYTE)lpObj->pInventory[lpMsg->nPos].m_Durability;

				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			}
		}
	}
	else if ( lpMsg->InvenType == 2 )	// Trade
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 1 )
			return;

		if ( !TRADE_BOX_RANGE(lpMsg->nPos))
		{
			g_Log.Add("[PetItem] [%s][%s] RequestPetItem Invalid Trade nPos %d",
				lpObj->AccountID, lpObj->Name, lpMsg->nPos);

			return;
		}

		if ( lpObj->Trade[lpMsg->nPos].IsItem() )
		{
			pMsg.Level = lpObj->Trade[lpMsg->nPos].m_PetItem_Level;
			pMsg.Exp = lpObj->Trade[lpMsg->nPos].m_PetItem_Exp - gPetItemExp.m_DarkSpiritExpTable[pMsg.Level];		
			pMsg.Dur = (BYTE)lpObj->pInventory[lpMsg->nPos].m_Durability;

			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		}
	}
	else if ( lpMsg->InvenType == 3 )	// Target Trade
	{
		if ( lpObj->m_IfState.use < 1 || lpObj->m_IfState.type != 1 )
			return;

		int iTargetIndex = gObj[aIndex].TargetNumber;

		if ( iTargetIndex < 0 )
			return;

		if ( !ObjectMaxRange(iTargetIndex) )
			return;

		if ( gObj[iTargetIndex].m_IfState.use < 1 || gObj[iTargetIndex].m_IfState.type != 1 )
			return;

		if ( !TRADE_BOX_RANGE(lpMsg->nPos))
		{
			g_Log.Add("[PetItem] [%s][%s] RequestPetItem Invalid TargetTrade nPos %d",
				lpObj->AccountID, lpObj->Name, lpMsg->nPos);

			return;
		}

		if ( gObj[iTargetIndex].Trade[lpMsg->nPos].IsItem() )
		{
			pMsg.Level = gObj[iTargetIndex].Trade[lpMsg->nPos].m_PetItem_Level;
			pMsg.Exp = gObj[iTargetIndex].Trade[lpMsg->nPos].m_PetItem_Exp - gPetItemExp.m_DarkSpiritExpTable[pMsg.Level];
			pMsg.Dur = (BYTE)lpObj->pInventory[lpMsg->nPos].m_Durability;

			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		}
	}
	else if ( lpMsg->InvenType == 4 )	// Chaos
	{
		if ( !CHAOS_BOX_RANGE(lpMsg->nPos) )
		{
			g_Log.Add("[PetItem] [%s][%s] RequestPetItem Invalid Chaos nPos %d",
				lpObj->AccountID, lpObj->Name, lpMsg->nPos);

			return;
		}

		if ( lpObj->pChaosBox[lpMsg->nPos].IsItem() )
		{
			pMsg.Level = lpObj->pChaosBox[lpMsg->nPos].m_PetItem_Level;
			pMsg.Exp = lpObj->pChaosBox[lpMsg->nPos].m_PetItem_Exp - gPetItemExp.m_DarkSpiritExpTable[pMsg.Level];
			pMsg.Dur = (BYTE)lpObj->pInventory[lpMsg->nPos].m_Durability;

			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		}
	}

}





struct PMSG_ANS_GUILDVIEWPORT
{
	PBMSG_HEAD h;	// C1:66
	int GuildNumber;	// 4
	BYTE btGuildType;	// 8
	BYTE UnionName[8];	// 9
	char GuildName[8];	// 11
	BYTE Mark[32];	// 19
};

void GameProtocol::GCGuildViewportInfo(PMSG_REQ_GUILDVIEWPORT * aRecv, int aIndex)
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.Add("error-L2 : Index %s %d", __FILE__, __LINE__);
		return;
	}

	if ( !ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];
	DWORD dwGuildNumber = aRecv->GuildNumber;
	_GUILD_INFO_STRUCT * lpGuildInfo = Guild.SearchGuild_Number(dwGuildNumber);

	if ( lpGuildInfo )
	{
		PMSG_ANS_GUILDVIEWPORT pMsg;

		pMsg.h.c = 0xC1;
		pMsg.h.headcode = 0x66;
		pMsg.h.size = sizeof(pMsg);
		pMsg.GuildNumber = lpGuildInfo->Number;
		pMsg.btGuildType = lpGuildInfo->btGuildType;

		TUnionInfo * pUnionInfo = UnionManager.SearchUnion(lpGuildInfo->iGuildUnion);

		if ( pUnionInfo )
			memcpy(pMsg.UnionName, pUnionInfo->m_szMasterGuild, MAX_GUILD_LEN);
		else
			pMsg.UnionName[0] = '\0';

		memcpy(pMsg.GuildName, lpGuildInfo->Name, MAX_GUILD_LEN);
		memcpy(pMsg.Mark, lpGuildInfo->Mark, sizeof(pMsg.Mark));

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	}
	else
	{
		g_Log.Add("GuildViewportInfo Fail : [%s] GuildNumber : %d",
			lpObj->Name, dwGuildNumber);
	}
}





void GameProtocol::CGGuildAssignStatus(PMSG_GUILD_ASSIGN_STATUS_REQ * aRecv, int aIndex)	// dump 140600FC0
{
	if ( !gObjIsConnectedGP(aIndex))
	{
		g_Log.Add("error-L2 : Index %s %d", __FILE__, __LINE__);
		return;
	}

	if ( !ObjectMaxRange(aIndex))
		return;

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_GUILD_ASSIGN_STATUS_RESULT pMsg={0};
	
	pMsg.h.set((LPBYTE)&pMsg, 0xE1, sizeof(pMsg));
	pMsg.btType = aRecv->btType;
	memcpy(pMsg.szTagetName, aRecv->szTagetName, sizeof(pMsg.szTagetName));

	if ( lpObj->m_PlayerData->GuildNumber <= 0 || lpObj->m_PlayerData->lpGuild == NULL )
	{
		pMsg.btResult = GUILD_ANS_NOTEXIST_GUILD;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if ( gObj[aIndex].m_PlayerData->GuildStatus != G_MASTER )
	{
		pMsg.btResult = GUILD_ANS_NOTEXIST_PERMISSION;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	char szTargetName[MAX_ACCOUNT_LEN+1]={0};
	memcpy(szTargetName, aRecv->szTagetName, MAX_ACCOUNT_LEN);

	int iArcaBattleState = g_ArcaBattle.GetState();

	if(iArcaBattleState > 2 && iArcaBattleState < 9)
	{
		pMsg.btResult = GUILD_ANS_ARCA_BATTLE_ONGOING;
        IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if ( !strcmp(gObj[aIndex].Name, szTargetName))
	{
		pMsg.btResult = GUILD_ANS_NOTEXIST_PERMISSION;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild == NULL )
		return;

	if ( aRecv->btType == 1 || aRecv->btType == 2 )
	{
		int iSubMasterCount = 0;
		int iBattleMasterCount = 0;

		for ( int n=0;n<MAX_USER_GUILD;n++)
		{
			if ( lpObj->m_PlayerData->lpGuild->Use[n] > 0 )
			{
				if ( lpObj->m_PlayerData->lpGuild->GuildStatus[n] == G_SUB_MASTER )
				{
					iSubMasterCount++;
				}
				else if ( lpObj->m_PlayerData->lpGuild->GuildStatus[n] == G_BATTLE_MASTER )
				{
					iBattleMasterCount++;
				}
			}
		}

		if ( aRecv->btGuildStatus == G_SUB_MASTER )
		{
			if ( iSubMasterCount == 0 )
			{
				GDGuildReqAssignStatus(aIndex, aRecv->btType, aRecv->szTagetName, aRecv->btGuildStatus);
				return;
			}

			pMsg.btResult = GUILD_ANS_NOTEXIST_EXTRA_STATUS;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}
		else if ( aRecv->btGuildStatus == G_BATTLE_MASTER )
		{
			if ( iBattleMasterCount < (((lpObj->Level+lpObj->m_PlayerData->MasterLevel) / 200 ) +1) )
			{
				GDGuildReqAssignStatus(aIndex, aRecv->btType, aRecv->szTagetName, aRecv->btGuildStatus);
				return;
			}

			pMsg.btResult = GUILD_ANS_NOTEXIST_EXTRA_STATUS;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}
		else if ( aRecv->btGuildStatus == G_PERSON )
		{
			GDGuildReqAssignStatus(aIndex, aRecv->btType, aRecv->szTagetName, aRecv->btGuildStatus);
			return;
		}
		else
		{
			return;
		}
	}
	
	if ( aRecv->btType == 3 )
	{
		GDGuildReqAssignStatus(aIndex, aRecv->btType, aRecv->szTagetName, aRecv->btGuildStatus);
	}
}





void GameProtocol::CGRelationShipReqJoinBreakOff(PMSG_RELATIONSHIP_JOIN_BREAKOFF_REQ * aRecv, int aIndex)
{
	if ( g_CastleSiegeSync.GetCastleState() >= 5 && g_CastleSiegeSync.GetCastleState() <= 7 )
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,197));
		return;
	}

	// dump 140601479: Lang 698 for 45..49 / 98..99. The dump compares the user index itself (not a map number), so it is never
	// true for a user; kept as the dump
	if ( aIndex >= 45 && (aIndex <= 49 || (aIndex >= 98 && aIndex <= 99)) )
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,698));
		return;
	}

	// dump 1406014A7: the Arca Battle check comes before the target lookup
	int iArcaBattleState = g_ArcaBattle.GetState();

	if ( iArcaBattleState > 2 && iArcaBattleState < 9 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 0xA4);
		return;
	}

	// S22 (dump 1406014CD / 1404BF310): a hostility request may name the target guild; the target is its connected master
	if ( aRecv->btByGuildName == 1 && aRecv->btRelationShipType == 2 )
	{
		char szGuildName[MAX_GUILD_LEN + 1];
		memcpy(szGuildName, aRecv->szGuildName, MAX_GUILD_LEN);
		szGuildName[MAX_GUILD_LEN] = 0;

		_GUILD_INFO_STRUCT * lpTargetGuild = Guild.SearchGuild(szGuildName);

		if ( lpTargetGuild == NULL )
		{
			GCResultSend(aIndex, S2C_GUILD_RESULT, 0xEF);	// dump 14060150E
			return;
		}

		int iMasterIndex = -1;
		int iMasterSlot = -1;

		for ( int i = 0; i < MAX_USER_GUILD; i++ )
		{
			if ( lpTargetGuild->Use[i] == TRUE && lpTargetGuild->GuildStatus[i] == G_MASTER )
			{
				iMasterSlot = i;	// the dump keeps the last match
			}
		}

		if ( iMasterSlot != -1 )
		{
			iMasterIndex = lpTargetGuild->Index[iMasterSlot];
		}

		if ( iMasterIndex < 0 )
		{
			GCResultSend(aIndex, S2C_GUILD_RESULT, 3);	// master not connected
			return;
		}

		aRecv->btTargetUserIndexH = SET_NUMBERH(iMasterIndex);
		aRecv->btTargetUserIndexL = SET_NUMBERL(iMasterIndex);
	}

	int iTargetUserIndex = MAKE_NUMBERW(aRecv->btTargetUserIndexH, aRecv->btTargetUserIndexL);

	if ( !ObjectMaxRange(aIndex) || !ObjectMaxRange(iTargetUserIndex))
		return;

	if ( !PacketCheckTime(aIndex))
		return;

	if ( gObjIsConnectedGP(iTargetUserIndex) == FALSE )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		return;
	}

	if ( g_NewPVP.IsDuel(gObj[aIndex]) || g_NewPVP.IsDuel(gObj[iTargetUserIndex]) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,320), aIndex, 1);
		return;
	}

	if ( g_NewPVP.IsObserver(gObj[aIndex]) || g_NewPVP.IsObserver(gObj[iTargetUserIndex]) )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,321), aIndex, 1);
		return;
	}

	if ( !gObj[aIndex].m_PlayerData->lpGuild || !gObj[iTargetUserIndex].m_PlayerData->lpGuild )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 5);
		return;
	}

	if ( gObj[aIndex].m_PlayerData->GuildStatus != G_MASTER && gObj[iTargetUserIndex].m_PlayerData->GuildStatus != G_MASTER)
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 4);
		return;
	}

	// dump 14060166F / 14060167D: only an interface in use 1 refuses the request
	if ( gObj[aIndex].m_IfState.use == 1 || gObj[iTargetUserIndex].m_IfState.use == 1 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 6);
		return;
	}

	PMSG_RELATIONSHIP_JOIN_BREAKOFF_ANS ErrMsg={0};

	PHeadSetB((LPBYTE)&ErrMsg, 0xE6, sizeof(ErrMsg));
	ErrMsg.btResult = 0;
	ErrMsg.btRequestType = aRecv->btRequestType;
	ErrMsg.btRelationShipType = aRecv->btRelationShipType;
	ErrMsg.btTargetUserIndexH = aRecv->btTargetUserIndexH;
	ErrMsg.btTargetUserIndexL = aRecv->btTargetUserIndexL;

	LPOBJ lpObj = &gObj[aIndex];
	LPOBJ lpTargetObj = &gObj[iTargetUserIndex];

	if ( lpObj->m_PlayerData->GuildStatus != G_MASTER || lpTargetObj->m_PlayerData->GuildStatus != G_MASTER)
	{
		ErrMsg.btResult = GUILD_ANS_NOTEXIST_PERMISSION;
		IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
		return;
	}

	_GUILD_INFO_STRUCT * lpGuildInfo = gObj[aIndex].m_PlayerData->lpGuild;
	_GUILD_INFO_STRUCT * lpTargetGuildInfo = gObj[iTargetUserIndex].m_PlayerData->lpGuild;
	BYTE btRelationShip = gObjGetRelationShip(lpObj, lpTargetObj);

	if ( aRecv->btRequestType == 1 )
	{
		if ( aRecv->btRelationShipType == 1 )
		{
			if ( lpTargetGuildInfo->Count < g_ConfigRead.data.common.AllianceMinGuildMember )
			{
				ErrMsg.btResult = GUILD_ANS_CANNOT_BE_UNION_MASTER;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if ( lpTargetGuildInfo->iGuildUnion != 0 && lpTargetGuildInfo->iGuildUnion == lpTargetGuildInfo->Number )	// #error
			{
				if ( UnionManager.GetGuildRelationShipCount(lpTargetGuildInfo->iGuildUnion, 1) >= g_ConfigRead.data.common.AllianceMaxGuilds )
				{
					ErrMsg.btResult = GUILD_ANS_EXCEED_MAX_UNION_MEMBER;
					IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
					return;
				}
			}

			char szCastleOwnerGuildName[MAX_GUILD_LEN+1]={0};
			memcpy(szCastleOwnerGuildName, g_CastleSiegeSync.GetCastleOwnerGuild(), MAX_GUILD_LEN);

			if ( !strcmp(lpGuildInfo->Name, szCastleOwnerGuildName))
			{
				ErrMsg.btResult = GUILD_ANS_EXIST_UNION;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if ( lpGuildInfo->iGuildUnion )
			{
				ErrMsg.btResult = GUILD_ANS_EXIST_UNION;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if ( btRelationShip == 2 )
			{
				ErrMsg.btResult = GUILD_ANS_EXIST_RELATIONSHIP_RIVAL;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if ( lpTargetGuildInfo->iGuildUnion && lpTargetGuildInfo->Number != lpTargetGuildInfo->iGuildUnion )	// #error???
			{
				ErrMsg.btResult = GUIDL_ANS_NOT_UNION_MASTER;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			int UnionMasterInfluence = g_GensSystem.GetGensInfluence(lpTargetObj);
			int GuildMasterInfluence = g_GensSystem.GetGensInfluence(lpObj);

			if(UnionMasterInfluence == NONE_INFLUENCE)
			{
				g_Log.Add("[GensSystem] [%s][%s] Union Joining Failed to Not Join Gens GuildMaster : UnionMaster [%s][%s]", 
					lpObj->AccountID, lpObj->Name, lpTargetObj->AccountID, lpTargetObj->Name);

				ErrMsg.btResult = GUILD_ANS_NOT_UNION_MASTER_GENS;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if(GuildMasterInfluence == NONE_INFLUENCE)
			{
				g_Log.Add("[GensSystem] [%s][%s] Union Joining Failed to Not Join Gens GuildMaster", 
					lpObj->AccountID, lpObj->Name);

				ErrMsg.btResult = GUILD_ANS_NOT_GENS;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if(UnionMasterInfluence != GuildMasterInfluence && g_GensSystem.CanGensJoinUnionWhileOppositeGens() == FALSE)
			{
				g_Log.Add("[GensSystem] [%s][%s] Union Joining Failed to Gens be Different : UnionMaster [%s][%s] [%s]",
					lpObj->AccountID, lpObj->Name, g_GensSystem.GetGensInfluenceName(lpObj), lpTargetObj->AccountID, lpTargetObj->Name, g_GensSystem.GetGensInfluenceName(lpTargetObj));

				ErrMsg.btResult = GUILD_ANS_WRONG_GENS;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

		}
		else if ( aRecv->btRelationShipType == 2 )
		{
			/*
			if ( lpGuildInfo->iGuildRival || lpTargetGuildInfo->iGuildRival )
			{
				ErrMsg.btResult = GUILD_ANS_EXIST_RIVAL;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}*/

			if ( btRelationShip == 1 )
			{
				ErrMsg.btResult = GUILD_ANS_EXIST_RELATIONSHIP_UNION;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}
		}
	}
	else if ( aRecv->btRequestType == 2 )
	{
		if ( aRecv->btRelationShipType == 1 )
		{
			if ( lpGuildInfo->iGuildUnion == 0 )
			{
				ErrMsg.btResult = GUILD_ANS_NOTEXIST_UNION;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}
		}
		else if ( aRecv->btRelationShipType == 2 )
		{
			if ( !lpGuildInfo->iGuildRival || !lpTargetGuildInfo->iGuildRival )
			{
				ErrMsg.btResult = GUILD_ANS_NOTEXIST_UNION;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}

			if ( lpGuildInfo->iGuildRival != lpTargetGuildInfo->Number || lpGuildInfo->Number != lpTargetGuildInfo->iGuildRival )
			{
				ErrMsg.btResult = GUILD_ANS_NOT_GUILD_RIVAL;
				IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
				return;
			}
		}
	}		
	
	if ( aRecv->btRequestType == 2 )
	{
		if ( aRecv->btRelationShipType == 1 )
		{
			GDUnionBreakOff(aIndex, lpGuildInfo->iGuildUnion);
			return;
		}
	}

	gObjSetIfState(aIndex, 1, 0, 14, "GameProtocol::CGRelationShipReqJoinBreakOff");	// dump 140601A0D
	lpObj->m_InterfaceTime = GetTickCount();

	gObjSetIfState(iTargetUserIndex, 1, 0, 14, "GameProtocol::CGRelationShipReqJoinBreakOff");	// dump 140601A33
	lpTargetObj->m_InterfaceTime = GetTickCount();

	PMSG_RELATIONSHIP_JOIN_BREAKOFF_SEND pMsg={0};

	PHeadSetB((LPBYTE)&pMsg, S2C_RELATIONSHIP_JOIN_BREAKOFF, sizeof(pMsg));
	pMsg.btTargetUserIndexL = SET_NUMBERL(aIndex);
	pMsg.btTargetUserIndexH = SET_NUMBERH(aIndex);
	pMsg.btRequestType = aRecv->btRequestType;
	pMsg.btRelationShipType = aRecv->btRelationShipType;
	
	IOCP.DataSend(iTargetUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
}



void GameProtocol::CGRelationShipAnsJoinBreakOff(PMSG_RELATIONSHIP_JOIN_BREAKOFF_ANS * aRecv, int aIndex)
{
	int iTargetUserIndex = MAKE_NUMBERW(aRecv->btTargetUserIndexH, aRecv->btTargetUserIndexL);

	if ( !ObjectMaxRange(aIndex) || !ObjectMaxRange(iTargetUserIndex))
		return;

	if ( !PacketCheckTime(aIndex) )
		return;

	if ( gObjIsConnected(&gObj[iTargetUserIndex]) == FALSE )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		return;
	}

	if ( aRecv->btResult == 1 )
	{
		if ( aRecv->btRequestType == 1 )
		{
			GDRelationShipReqJoin(iTargetUserIndex, aIndex, aRecv->btRelationShipType);
		}
		else if ( aRecv->btRequestType == 2 )
		{
			GDRelationShipReqBreakOff(aIndex, iTargetUserIndex, aRecv->btRelationShipType);
		}
	}
	else
	{
		PMSG_RELATIONSHIP_JOIN_BREAKOFF_ANS ErrMsg ={0};

		PHeadSetB((LPBYTE)&ErrMsg, 0xE6, sizeof(ErrMsg));
		ErrMsg.btResult = 0;
		ErrMsg.btRequestType = aRecv->btRequestType;
		ErrMsg.btRelationShipType = aRecv->btRelationShipType;
		ErrMsg.btTargetUserIndexH = aRecv->btTargetUserIndexH;
		ErrMsg.btTargetUserIndexL = aRecv->btTargetUserIndexL;
		ErrMsg.btResult = GUILD_ANS_CANCLE_REQUEST;

		IOCP.DataSend(iTargetUserIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);
	}

	if ( gObj[aIndex].m_IfState.use )
	{
		if ( gObj[aIndex].m_IfState.type == 14 )
		{
			gObj[aIndex].m_IfState.use = 0;
		}
	}

	if ( gObj[iTargetUserIndex].m_IfState.use )
	{
		if ( gObj[iTargetUserIndex].m_IfState.type == 14 )
		{
			gObj[iTargetUserIndex].m_IfState.use = 0;
		}
	}
}



void GameProtocol::CGUnionList(PMSG_UNIONLIST_REQ * aRecv, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	if ( !PacketCheckTime(aIndex) )
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj == NULL )
	{
		return;
	}

	if ( gObjIsConnected(&gObj[aIndex]) == FALSE )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild == NULL )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild->iGuildUnion == 0 )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		return;
	}

	GDUnionListSend(aIndex, lpObj->m_PlayerData->lpGuild->iGuildUnion);

}


void GameProtocol::CGRelationShipReqKickOutUnionMember(PMSG_KICKOUT_UNIONMEMBER_REQ* aRecv, int aIndex)
{
	if ( !ObjectMaxRange(aIndex))
		return;

	if ( this->PacketCheckTime(aIndex) == FALSE )
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj == NULL )
		return;

	if ( gObjIsConnected(&gObj[aIndex]) == FALSE )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,529));
		return;
	}

	if ( lpObj->m_PlayerData->lpGuild == NULL )
	{
		GCResultSend(aIndex, S2C_GUILD_RESULT, 3);
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,530));
		return;
	}

	PMSG_RELATIONSHIP_JOIN_BREAKOFF_ANS ErrMsg = {0};

	PHeadSetB((LPBYTE)&ErrMsg, 0xE6, sizeof(ErrMsg));
	ErrMsg.btResult = 0;
	ErrMsg.btRequestType = 2;
	ErrMsg.btRelationShipType = 1;
	ErrMsg.btTargetUserIndexH = 0;
	ErrMsg.btTargetUserIndexL = 0;

	if ( lpObj->m_PlayerData->lpGuild->iGuildUnion == 0 )
	{
		ErrMsg.btResult = GUILD_ANS_NOTEXIST_UNION;
		IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);

		return;
	}

	int iArcaBattleState = g_ArcaBattle.GetState();

	if( iArcaBattleState > 2 && iArcaBattleState < 9)
	{
		ErrMsg.btResult = GUILD_ANS_ARCA_BATTLE_ONGOING;
		IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, sizeof(ErrMsg));
		return;
	}

	if ( lpObj->m_PlayerData->GuildStatus != GUILD_MASTER || lpObj->m_PlayerData->lpGuild->Number != lpObj->m_PlayerData->lpGuild->iGuildUnion)
	{
		ErrMsg.btResult = GUILD_ANS_NOTEXIST_PERMISSION;
		IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);

		return;
	}

	char szUnionMemberGuildName[MAX_GUILD_LEN+1] = {0};
	memcpy(szUnionMemberGuildName, aRecv->szTargetGuildName, MAX_GUILD_LEN);

	if ( !strcmp(lpObj->m_PlayerData->lpGuild->Name, szUnionMemberGuildName))
	{
		ErrMsg.btResult = GUILD_ANS_NOTEXIST_PERMISSION;
		IOCP.DataSend(aIndex, (LPBYTE)&ErrMsg, ErrMsg.h.size);

		return;
	}

	GDRelationShipReqKickOutUnionMember(aIndex, szUnionMemberGuildName);
}



// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1405CE430/sub_1405CFFE0/sub_1405D02C0/sub_1402E0490: ConnectCheckTime uses their QWORD monotonic store to OBJECT+38.
void GameProtocol::CGReqMapSvrAuth(PMSG_REQ_MAPSERVERAUTH* lpMsg, int iIndex)
{
	if (ObjectMaxRange(iIndex) == FALSE)
	{
		return;
	}

	if ((DWORD)lpMsg->iPlatform > 1) // dump 140601F16: unknown platform -> join result 7 and close
	{
		this->GCJoinResult(7, iIndex);
		IOCP.CloseClient(iIndex);
		return;
	}

	// dump 140601F26: client version (+0x34) against the configured one -> result 6 and close. The port only checks when
	// a version is configured (g_bClientVersionCheck, as the login; Common.ini [General] ClientVersion, CConfigread::ReadConfig)
	if (g_bClientVersionCheck == true && (lpMsg->btCliVersion[0] != szClientVersion[0] ||
										  lpMsg->btCliVersion[1] != szClientVersion[1] ||
										  lpMsg->btCliVersion[2] != szClientVersion[2] ||
										  lpMsg->btCliVersion[3] != szClientVersion[3] ||
										  lpMsg->btCliVersion[4] != szClientVersion[4]))
	{
		GCAnsMapSvrAuth(iIndex, 6);
		IOCP.CloseClient(iIndex);
		return;
	}

	char id[MAX_ACCOUNT_LEN + 1];
	id[MAX_ACCOUNT_LEN] = 0;
	memcpy(id, lpMsg->szAccountID, MAX_ACCOUNT_LEN);
	BuxConvert(id, MAX_ACCOUNT_LEN);

	// dump 140601FD8: client serial (+0x39, 16 bytes) against the configured one (only when one is configured)
	char szSerial[sizeof(lpMsg->btCliSerial) + 1];
	memcpy(szSerial, lpMsg->btCliSerial, sizeof(lpMsg->btCliSerial));
	szSerial[sizeof(lpMsg->btCliSerial)] = 0;

	if (szGameServerExeSerial[0] != 0 && strcmp(szSerial, szGameServerExeSerial) != 0)
	{
		g_Log.AddC(TColor::Red, "[MAPSERVER ERROR] Client <=> Server Serial MISMATCH [ID]: %s [Serial]: %s", id, szSerial);
		GCAnsMapSvrAuth(iIndex, 6);
		IOCP.CloseClient(iIndex);
		return;
	}

	if (g_ConfigRead.server.IsConnectMemberUse() == TRUE)
	{
		if (ConMember.IsMember(id) == FALSE)
		{
			GCAnsMapSvrAuth(iIndex, 2);

			return;
		}
	}

	LPOBJ lpObj = &gObj[iIndex];

	if (PacketCheckTime(iIndex) == FALSE)
	{
		g_Log.Add("error-L2: Login time is over [%d][%s]", iIndex, id);
		IOCP.CloseClient(iIndex);

		return;
	}

	if (lpObj->Connected != PLAYER_CONNECTED)
	{
		g_Log.Add("error-L2: Authentication is allowed after connected [%d][%s]", iIndex, id);
		IOCP.CloseClient(iIndex);

		return;
	}

	if (lpObj->LoginMsgSnd != 0)
	{
		if (lpObj->LoginMsgSnd == 1)
		{
			g_Log.Add("error: It is after authentication information is sended [%d][%s][%s]", iIndex, id, lpObj->m_PlayerData->Ip_addr);
		}
		else
		{
			g_Log.Add("error: %d %s %d", lpObj->LoginMsgSnd, __FILE__, __LINE__);
		}

		return;
	}

	lpObj->CheckTick = lpMsg->iTickCount;
	lpObj->CheckTick2 = GetTickCount();
	lpObj->ConnectCheckTime = GetTickCount64();
	lpObj->CheckSpeedHack = true;
	lpObj->ConnectCheckTime = GetTickCount64();
	lpObj->LoginMsgSnd = 1;
	lpObj->LoginMsgCount++;
	lpObj->AccountID[MAX_ACCOUNT_LEN] = 0;
	memcpy(lpObj->AccountID, id, MAX_ACCOUNT_LEN);
	memset(lpObj->Name, 0, MAX_ACCOUNT_LEN);
	memcpy(lpObj->m_MapServerAuthInfo.szCharName, lpMsg->szCharName, sizeof(lpMsg->szCharName));
	lpObj->m_MapServerAuthInfo.iJA1 = lpMsg->iJoinAuthCode1;
	lpObj->m_MapServerAuthInfo.iJA2 = lpMsg->iJoinAuthCode2;
	lpObj->m_MapServerAuthInfo.iJA3 = lpMsg->iJoinAuthCode3;
	lpObj->m_MapServerAuthInfo.iJA4 = lpMsg->iJoinAuthCode4;
	lpObj->m_cAccountItemBlock = 0;
	lpObj->m_PlayerData->VipType = 0;
	lpObj->m_PlayerData->VipEffect = VIP_EFFECT_NONE;
	lpObj->m_PlayerData->AntiHackCheckTime = 0; // dump 14060229D: armed by the first FA:11 (CGReqAntihackCheck)
	lpObj->m_PlayerData->dwLastHitHackTick = GetTickCount64();
	lpObj->m_iHandshakePlatform = lpMsg->iPlatform;																	// dump 1406022F2: obj+0x1428
	lpObj->m_iLangID = (Lang.IsLangEnabled(lpMsg->iLanguage) == true) ? lpMsg->iLanguage : Lang.GetDefaultLangID(); // dump 1406021DB: obj+0x28 (1404F9190)
	gObjAddMsgSendDelay(lpObj, 1001, iIndex, 5000, 0);
}

struct PMSG_ANS_MAPSERVERAUTH
{
	PBMSG_HEAD2 h;	// C1:B1:01
	BYTE iResult;	// 4
};

void GameProtocol::GCAnsMapSvrAuth(int iIndex, int iResult)
{
	if ( !ObjectMaxRange(iIndex) )
	{
		g_Log.AddC(TColor::Red, "[MapServerMng] Packet Error JG [0x7B] - Index out of bound : %d",iIndex);
		return;
	}

	PMSG_ANS_MAPSERVERAUTH pMsgResult;

	PHeadSubSetB((LPBYTE)&pMsgResult, S2C_MAPSERVER, S2C_MAPSERVER_AUTH, sizeof(pMsgResult));
	pMsgResult.iResult = iResult;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqCastleSiegeState(PMSG_REQ_CASTLESIEGESTATE * lpMsg, int iIndex) 
{
	GS_GDReqOwnerGuildMaster(g_MapServerManager.GetMapSvrGroup(), iIndex);
}

void GameProtocol::GCAnsCastleSiegeState(int iIndex, int iResult, LPSTR lpszGuildName, LPSTR lpszGuildMaster)
{
	if( (lpszGuildName == NULL) || (lpszGuildMaster == NULL) )
	{
		return;
	}

	PMSG_ANS_CASTLESIEGESTATE pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult.h, S2C_CASTLESIEGE, S2C_CS_STATE, sizeof(pMsgResult));

	pMsgResult.btResult = iResult;

	memcpy(pMsgResult.cOwnerGuild, lpszGuildName, sizeof(pMsgResult.cOwnerGuild));
	memcpy(pMsgResult.cOwnerGuildMaster, lpszGuildMaster, sizeof(pMsgResult.cOwnerGuildMaster));

	SYSTEMTIME tmStateStartDate = {0};
	SYSTEMTIME tmStateEndDate = {0};
	SYSTEMTIME tmSiegeStartDate = {0};

	int iCastleState = g_CastleSiege.GetCastleState();
	int bRETVAL = g_CastleSiege.GetCastleStateTerm(&tmStateStartDate, &tmStateEndDate);
	tmSiegeStartDate = g_CastleSiege.GetCastleLeftSiegeDate();

	if( bRETVAL == FALSE )
	{
		iCastleState = -1;
	}

	int iStateLeftSec = g_CastleSiege.GetCurRemainSec();

	// Create Packet
	pMsgResult.cCastleSiegeState = iCastleState;
	// Start Date
	pMsgResult.btStartYearH = SET_NUMBERH(tmStateStartDate.wYear);
	pMsgResult.btStartYearL = SET_NUMBERL(tmStateStartDate.wYear);
	pMsgResult.btStartMonth = tmStateStartDate.wMonth;
	pMsgResult.btStartDay   = tmStateStartDate.wDay;
	pMsgResult.btStartHour  = tmStateStartDate.wHour;
	pMsgResult.btStartMinute= tmStateStartDate.wMinute;
	// End Date
	pMsgResult.btEndYearH = SET_NUMBERH(tmStateEndDate.wYear);
	pMsgResult.btEndYearL = SET_NUMBERL(tmStateEndDate.wYear);
	pMsgResult.btEndMonth = tmStateEndDate.wMonth;
	pMsgResult.btEndDay   = tmStateEndDate.wDay;
	pMsgResult.btEndHour  = tmStateEndDate.wHour;
	pMsgResult.btEndMinute= tmStateEndDate.wMinute;
	// Siege Start Date
	pMsgResult.btSiegeStartYearH = SET_NUMBERH(tmSiegeStartDate.wYear);
	pMsgResult.btSiegeStartYearL = SET_NUMBERL(tmSiegeStartDate.wYear);
	pMsgResult.btSiegeStartMonth = tmSiegeStartDate.wMonth;
	pMsgResult.btSiegeStartDay   = tmSiegeStartDate.wDay;
	pMsgResult.btSiegeStartHour  = tmSiegeStartDate.wHour;
	pMsgResult.btSiegeStartMinute= tmSiegeStartDate.wMinute;
	// Time Left
	pMsgResult.btStateLeftSec1 = SET_NUMBERH(SET_NUMBERHW(iStateLeftSec));
	pMsgResult.btStateLeftSec2 = SET_NUMBERL(SET_NUMBERHW(iStateLeftSec));
	pMsgResult.btStateLeftSec3 = SET_NUMBERH(SET_NUMBERLW(iStateLeftSec));
	pMsgResult.btStateLeftSec4 = SET_NUMBERL(SET_NUMBERLW(iStateLeftSec));

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqRegCastleSiege(PMSG_REQ_REGCASTLESIEGE * lpMsg, int iIndex) 
{
	if( g_CastleSiege.GetCastleState() != CASTLESIEGE_STATE_REGSIEGE )
	{
		GCAnsRegCastleSiege(iIndex, 7, "");
		return;
	}
	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		GCAnsRegCastleSiege(iIndex, 6, "");
		return;
	}
	if( g_CastleSiege.CheckUnionGuildMaster(iIndex) == FALSE )
	{
		GCAnsRegCastleSiege(iIndex, 0, "");
	}
	else if( (g_CastleSiege.CheckCastleOwnerMember(iIndex) != FALSE) || 
		(g_CastleSiege.CheckCastleOwnerUnionMember(iIndex) != FALSE) )
	{
		GCAnsRegCastleSiege(iIndex, 3, "");
	}
	else
	{
		GS_GDReqRegAttackGuild(g_MapServerManager.GetMapSvrGroup(), iIndex);
	}
}

void GameProtocol::GCAnsRegCastleSiege(int iIndex, int iResult, LPSTR lpszGuildName) 
{
	PMSG_ANS_REGCASTLESIEGE pMsgResult;

	if( lpszGuildName == NULL )
	{
		return;
	}

	if( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_CASTLESIEGE, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	memcpy(&pMsgResult.szGuildName, lpszGuildName, sizeof(pMsgResult.szGuildName));

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);

	if( ::gObjIsConnected(iIndex) )
	{
		g_Log.Add("[CastleSiege] [%s][%s] Registered Castle Siege (GUILD:%s) - Result:%d",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, iResult);
	}
}

void GameProtocol::CGReqGiveUpCastleSiege(PMSG_REQ_GIVEUPCASTLESIEGE * lpMsg, int iIndex) 
{
	if( (g_CastleSiege.GetCastleState() < CASTLESIEGE_STATE_REGSIEGE) || (g_CastleSiege.GetCastleState() > CASTLESIEGE_STATE_REGMARK) ) //Fixed
	{
		GCAnsGiveUpCastleSiege(iIndex, 3, 0, 0, "");
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}
	
	if( g_CastleSiege.CheckUnionGuildMaster(iIndex) == FALSE )
	{
		return;
	}

	GS_GDReqGuildSetGiveUp(g_MapServerManager.GetMapSvrGroup(), iIndex, lpMsg->btGiveUp);
}

void GameProtocol::GCAnsGiveUpCastleSiege(int iIndex, int iResult, int bGiveUp, int iMarkCount, LPSTR lpszGuildName)
{
	PMSG_ANS_GIVEUPCASTLESIEGE pMsgResult;

	if( lpszGuildName == NULL )
	{
		return;
	}

	if( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_GIVEUP, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btIsGiveUp = bGiveUp;

	memcpy(&pMsgResult.szGuildName, lpszGuildName, sizeof(pMsgResult.szGuildName));

	if( (pMsgResult.btResult == 1) && (iMarkCount > 0) )
	{
		gObj[iIndex].m_PlayerData->Money += (iMarkCount*3000);

		if( gObj[iIndex].m_PlayerData->Money > MAX_ZEN ) 
		{
			gObj[iIndex].m_PlayerData->Money = MAX_ZEN;
		}
		GCMoneySend(iIndex, gObj[iIndex].m_PlayerData->Money);
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);

	if( gObjIsConnected(iIndex) )
	{
		g_Log.Add("[CastleSiege] [%s][%s] GiveUp Castle Siege (GUILD:%s) - Result:%d", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, iResult);
	}
}

void GameProtocol::CGReqGuildRegInfo(PMSG_REQ_GUILDREGINFO * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}

	GS_GDReqGuildMarkRegInfo(g_MapServerManager.GetMapSvrGroup(), iIndex);
}

void GameProtocol::GCAnsGuildRegInfo(int iIndex, int iResult, CSP_ANS_GUILDREGINFO* lpMsgResult)
{
	PMSG_ANS_GUILDREGINFO pMsgResult;

	if( lpMsgResult == NULL )
	{
		return;
	}

	if( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_GUILD_REG_INFO, sizeof(pMsgResult));

	pMsgResult.btResult = iResult;
	pMsgResult.btGuildMark1 = SET_NUMBERH(SET_NUMBERHW(lpMsgResult->iRegMarkCount));
	pMsgResult.btGuildMark2 = SET_NUMBERL(SET_NUMBERHW(lpMsgResult->iRegMarkCount));
	pMsgResult.btGuildMark3 = SET_NUMBERH(SET_NUMBERLW(lpMsgResult->iRegMarkCount));
	pMsgResult.btGuildMark4 = SET_NUMBERL(SET_NUMBERLW(lpMsgResult->iRegMarkCount));
	pMsgResult.btRegRank = lpMsgResult->btRegRank;
	pMsgResult.btIsGiveUp = lpMsgResult->bIsGiveUp;
	memcpy(&pMsgResult.szGuildName, lpMsgResult->szGuildName, sizeof(pMsgResult.szGuildName));

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqRegGuildMark(PMSG_REQ_REGGUILDMARK * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}
	
	if( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}
	
	if( gObj[iIndex].UseEventServer == TRUE )
	{
		return;
	}

	gObj[iIndex].UseEventServer = TRUE;

	if( g_CastleSiege.GetCastleState() != CASTLESIEGE_STATE_REGMARK )
	{
		gObj[iIndex].UseEventServer = FALSE;
		return;
	}
	if( strcmp( gObj[iIndex].m_PlayerData->GuildName, "") == 0)
	{
		gObj[iIndex].UseEventServer = FALSE;
		return;
	}
	
	if( CHECK_LIMIT(lpMsg->btItemPos, 64) == FALSE )
	{
		PMSG_ANS_REGGUILDMARK pMsgResult = {0};
		pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
		pMsgResult.btResult = 3;		
		IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
		gObj[iIndex].UseEventServer = FALSE;
	}
	else
	{
		int iItemPos = (lpMsg->btItemPos + 12);

		if( gObj[iIndex].pInventory[iItemPos].IsItem() == FALSE )
		{
			PMSG_ANS_REGGUILDMARK pMsgResult = {0};
			pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
			pMsgResult.btResult = 3;		
			IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
			gObj[iIndex].UseEventServer = FALSE;
		}
		else
		{
			if( gObj[iIndex].pInventory[iItemPos].m_Type != ITEMGET(14,21) || 
				gObj[iIndex].pInventory[iItemPos].m_Level != 3 || 
				gObj[iIndex].pInventory[iItemPos].m_Durability <= 0.0f )
			{
				PMSG_ANS_REGGUILDMARK pMsgResult = {0};
				pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
				pMsgResult.btResult = 3;		
				IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
				gObj[iIndex].UseEventServer = FALSE;
			}
			else
			{
				GS_GDReqRegGuildMark(g_MapServerManager.GetMapSvrGroup(), iIndex, iItemPos);
			}
		}
	}
}

void GameProtocol::GCAnsRegGuildMark(int iIndex, int iResult, CSP_ANS_GUILDREGMARK* lpMsgResult) 
{
	if( lpMsgResult == NULL )
	{
		return;
	}

	if( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}

	if( gObj[iIndex].pInventory[lpMsgResult->iItemPos].IsItem() == FALSE )
	{	
		PMSG_ANS_REGGUILDMARK pMsgResult ={0};
		pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
		pMsgResult.btResult = 3;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
		gObj[iIndex].UseEventServer = 0;
	}
	else
	{
		if( gObj[iIndex].pInventory[lpMsgResult->iItemPos].m_Type != ITEMGET(14,21) && 
			gObj[iIndex].pInventory[lpMsgResult->iItemPos].m_Level == 3 || 
			gObj[iIndex].pInventory[lpMsgResult->iItemPos].m_Durability <= 0.0f ) 
		{
			PMSG_ANS_REGGUILDMARK pMsgResult = {0};
			pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
			pMsgResult.btResult = 3;
			IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
			gObj[iIndex].UseEventServer = FALSE;
		}
		else
		{
			if( (gObj[iIndex].pInventory[lpMsgResult->iItemPos].m_Durability -= 1.0) > 0.0f )
			{
				GCItemDurSend(iIndex, lpMsgResult->iItemPos, gObj[iIndex].pInventory[lpMsgResult->iItemPos].m_Durability, 0);
			}
			else
			{
				gObjInventoryDeleteItem(iIndex, lpMsgResult->iItemPos);
				GCInventoryItemDeleteSend(iIndex,lpMsgResult->iItemPos,1);
			}
			
			PMSG_ANS_REGGUILDMARK pMsgResult;
			pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_REG_GUILD_MARK, sizeof(pMsgResult));
			
			pMsgResult.btResult = iResult;
			pMsgResult.btGuildMark1 = SET_NUMBERH(SET_NUMBERHW(lpMsgResult->iRegMarkCount));
			pMsgResult.btGuildMark2 = SET_NUMBERL(SET_NUMBERHW(lpMsgResult->iRegMarkCount));
			pMsgResult.btGuildMark3 = SET_NUMBERH(SET_NUMBERLW(lpMsgResult->iRegMarkCount));
			pMsgResult.btGuildMark4 = SET_NUMBERL(SET_NUMBERLW(lpMsgResult->iRegMarkCount));
			memcpy(&pMsgResult.szGuildName, lpMsgResult->szGuildName, sizeof(pMsgResult.szGuildName));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
			gObj[iIndex].UseEventServer = 0;
			
		}
	}
}

void GameProtocol::CGReqNpcBuy(PMSG_REQ_NPCBUY * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}

	if( ::gObjIsConnected(iIndex) == FALSE )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}

	if( g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER && gObj[iIndex].m_PlayerData->GuildStatus != G_SUB_MASTER) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcBuy() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus,lpMsg->iNpcNumber,lpMsg->iNpcIndex);
	}
	else
	{
		BYTE btResult = 0;

		BOOL bRETVAL = g_CastleSiege.CheckAddDbNPC(iIndex, lpMsg->iNpcNumber, lpMsg->iNpcIndex, btResult);

		if( bRETVAL == FALSE )
		{
			GCAnsNpcBuy(iIndex, btResult, lpMsg->iNpcNumber, lpMsg->iNpcIndex);
			g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcBuy() ERROR - CCastleSiege::CheckAddDbNPC() [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus,lpMsg->iNpcNumber,lpMsg->iNpcIndex);
		}
		else
		{
			g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcBuy() OK - [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus,lpMsg->iNpcNumber,lpMsg->iNpcIndex);
		}
	}
}

void GameProtocol::GCAnsNpcBuy(int iIndex, int iResult, int iNpcNumber, int iNpcIndex) 
{
	PMSG_ANS_NPCBUY pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_NPC_BUY, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.iNpcNumber = iNpcNumber;
	pMsgResult.iNpcIndex = iNpcIndex;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqNpcRepair(PMSG_REQ_NPCREPAIR * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}

	if( ::gObjIsConnected(iIndex) == FALSE )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}

	if( (g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE) || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER) && (gObj[iIndex].m_PlayerData->GuildStatus != G_SUB_MASTER) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
		return;
	}

	_CS_NPC_DATA pNpcData;
	BOOL bRETVAL;
	int iNpcIndex;
	int iRepairCost;

	bRETVAL = g_CastleSiege.GetNpcData(lpMsg->iNpcNumber, lpMsg->iNpcIndex,pNpcData);

	if( bRETVAL == FALSE )
	{
		GCAnsNpcRepair(iIndex, 0, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() ERROR - CL Request Fail [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, lpMsg->iNpcNumber,lpMsg->iNpcIndex);
		return;
	}
	else
	{
		iNpcIndex = pNpcData.m_iNPC_OBJINDEX;

		if( gObjIsConnected(iNpcIndex) == FALSE )
		{
			GCAnsNpcRepair(iIndex, 0, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
			g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() ERROR - Npc Alive Data Mismatch [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, pNpcData.m_iNPC_NUM, pNpcData.m_iNPC_INDEX);
			return;
		}
		else if( gObj[iNpcIndex].Live == 0 )
		{
			GCAnsNpcRepair(iIndex, 0, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
			g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() ERROR - Npc Alive Data Mismatch [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, pNpcData.m_iNPC_NUM, pNpcData.m_iNPC_INDEX);
			return;
		}
		else
		{
			if( (gObj[iNpcIndex].MaxLife == gObj[iNpcIndex].Life) || (gObj[iNpcIndex].MaxLife < gObj[iNpcIndex].Life) )
			{
				gObj[iNpcIndex].Life = gObj[iNpcIndex].MaxLife;
				GCAnsNpcRepair(iIndex, 0, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
				return;
			}
			else
			{
				iRepairCost = 0;

				switch( lpMsg->iNpcNumber )
				{
					case 277:
							iRepairCost	= float((gObj[iNpcIndex].MaxLife - gObj[iNpcIndex].Life) * 0.5f) + float(gObj[iNpcIndex].m_btCsNpcDfLevel * 1000000);
						break;
					case 283:
							iRepairCost	= (gObj[iNpcIndex].MaxLife - gObj[iNpcIndex].Life)* 0.3f + float((gObj[iNpcIndex].m_btCsNpcDfLevel + gObj[iNpcIndex].m_btCsNpcRgLevel) * 1000000);
						break;
					default:
						GCAnsNpcRepair(iIndex, 0, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
						return;
				}

				if( gObj[iIndex].m_PlayerData->Money < iRepairCost )
				{
					GCAnsNpcRepair(iIndex, 3, lpMsg->iNpcNumber, lpMsg->iNpcIndex, 0, 0);
					g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() ERROR - Money isn't enough [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, pNpcData.m_iNPC_NUM, pNpcData.m_iNPC_INDEX);
					return;
				}
				else
				{
					g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcRepair() OK - [%s][%s], Guild:(%s)(%d), Npc:(CLS:%d, IDX:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, pNpcData.m_iNPC_NUM, pNpcData.m_iNPC_INDEX);	
					GS_GDReqCastleNpcRepair(g_MapServerManager.GetMapSvrGroup(), iIndex, lpMsg->iNpcNumber, lpMsg->iNpcIndex, iRepairCost);
					//return;
				}
			}
		}
	}	
}

void GameProtocol::GCAnsNpcRepair(int iIndex, int iResult, int iNpcNumber, int iNpcIndex, int iNpcHP, int iNpcMaxHP) 
{
	PMSG_ANS_NPCREPAIR pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_NPC_REPAIR, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.iNpcNumber = iNpcNumber;
	pMsgResult.iNpcIndex = iNpcIndex;
	pMsgResult.iNpcHP = iNpcHP;
	pMsgResult.iNpcMaxHP = iNpcMaxHP;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}



void GameProtocol::CGReqNpcUpgrade(PMSG_REQ_NPCUPGRADE * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}

	if( ::gObjIsConnected(iIndex) == FALSE )
	{
		return;
	}

	int iNEED_GEMOFDEFEND = 0; 
	int	iNEED_MONEY = 0;
	int	iCUR_UPLVL = 0;
	int	iNXT_UPLVL = 0; 
	int	iNXT_UPVALUE = 0;
	int	bENABLE_UPGRADE = FALSE;

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
		return;

	if( (g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE) || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER && gObj[iIndex].m_PlayerData->GuildStatus != G_SUB_MASTER) )
	{
		g_Log.Add("[CastleSiege] CGReqNpcUpgrade() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
		return;
	}

	switch( lpMsg->iNpcNumber )
	{
		case 277://Castle Gate
		{
			_CS_NPC_DATA m_NpcData;
			BOOL bResult = g_CastleSiege.GetNpcData(lpMsg->iNpcNumber, lpMsg->iNpcIndex, m_NpcData);

			if( bResult )
			{
				switch( lpMsg->iNpcUpType )
				{
					case 1:
					{
						iCUR_UPLVL = m_NpcData.m_iNPC_DF_LEVEL;
						iNXT_UPLVL = lpMsg->iNpcUpValue;

						if( (iNXT_UPLVL >= 1) && (iNXT_UPLVL <= 3) && (iNXT_UPLVL == (iCUR_UPLVL+1)) )
						{
							bENABLE_UPGRADE = TRUE;
							iNXT_UPVALUE = iNXT_UPLVL;
							iNEED_GEMOFDEFEND =  g_iNpcUpDfLevel_CGATE[(iNXT_UPLVL-1)][1];
							iNEED_MONEY = g_iNpcUpDfLevel_CGATE[(iNXT_UPLVL-1)][2];
						}
					}
					break;

					case 3:
					{
						iCUR_UPLVL = 0;

						for( int i = 0; i < 3; i++ )
						{
							if( m_NpcData.m_iNPC_MAXHP >= *g_iNpcUpMaxHP_CGATE[i] )
							{
								iCUR_UPLVL = (i+1);
							}
						}
						iNXT_UPLVL = 0;

						for( int i = 0; i < 3; i++ )
						{
							if( lpMsg->iNpcUpValue >= *g_iNpcUpMaxHP_CGATE[i] )
							{
								iNXT_UPLVL = (i+1);
							}
						}

						if( (iNXT_UPLVL >= 1) && (iNXT_UPLVL <= 3) && (iNXT_UPLVL == (iCUR_UPLVL+1)) )
						{
							bENABLE_UPGRADE = TRUE;
							iNXT_UPVALUE = g_iNpcUpMaxHP_CGATE[(iNXT_UPLVL-1)][0];
							iNEED_GEMOFDEFEND = g_iNpcUpMaxHP_CGATE[(iNXT_UPLVL-1)][1];
							iNEED_MONEY = g_iNpcUpMaxHP_CGATE[(iNXT_UPLVL-1)][2];
						}
					}
					break;
					default:
						{
							GCAnsNpcUpgrade(iIndex, 5, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);
							return;
						}
						break;
				}
			}
			else
			{
				GCAnsNpcUpgrade(iIndex, 7, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);
				return;	
			}
		}
		break;
		case 283://Statue
		{
			_CS_NPC_DATA m_NpcData;

			BOOL bResult;
			
			bResult	= g_CastleSiege.GetNpcData(lpMsg->iNpcNumber, lpMsg->iNpcIndex, m_NpcData);

			if( bResult )
			{
				switch( lpMsg->iNpcUpType )
				{
					case 1:
						{
							iCUR_UPLVL = m_NpcData.m_iNPC_DF_LEVEL;
							iNXT_UPLVL = lpMsg->iNpcUpValue;

							if( (iNXT_UPLVL >= 1) && (iNXT_UPLVL <= 3) && (iNXT_UPLVL == (iCUR_UPLVL+1)) ) //Fixed
							{
								bENABLE_UPGRADE = TRUE;
								iNXT_UPVALUE = iNXT_UPLVL;
								iNEED_GEMOFDEFEND = g_iNpcUpDfLevel_CSTATUE[(iNXT_UPLVL-1)][1];
								iNEED_MONEY = g_iNpcUpDfLevel_CSTATUE[(iNXT_UPLVL-1)][2];
							}
						}
						break;
					case 2:
						{
							iCUR_UPLVL = m_NpcData.m_iNPC_RG_LEVEL;
							iNXT_UPLVL = lpMsg->iNpcUpValue;
							
							if( (iNXT_UPLVL >= 1) && (iNXT_UPLVL <= 3) && (iNXT_UPLVL == (iCUR_UPLVL+1)) )
							{
								bENABLE_UPGRADE = TRUE;
								iNXT_UPVALUE = iNXT_UPLVL;
								iNEED_GEMOFDEFEND = g_iNpcUpRgLevel_CSTATUE[(iNXT_UPLVL-1)][1];
								iNEED_MONEY = g_iNpcUpRgLevel_CSTATUE[(iNXT_UPLVL-1)][2];
							}
						}
						break;
					case 3:
						{
							iCUR_UPLVL = 0;

							for( int i = 0; i < 3; i++ )
							{
								if( m_NpcData.m_iNPC_MAXHP >= *g_iNpcUpMaxHP_CSTATUE[i] )
								{
									iCUR_UPLVL = (i+1);
								}
							}

							iNXT_UPLVL = 0;

							for( int i = 0; i < 3; i++ )
							{
								if( lpMsg->iNpcUpValue >= *g_iNpcUpMaxHP_CSTATUE[i] )
								{
									iNXT_UPLVL = (i+1);
								}
							}

							if( (iNXT_UPLVL >= 1) && (iNXT_UPLVL <= 3) && (iNXT_UPLVL == (iCUR_UPLVL+1)) )
							{
								bENABLE_UPGRADE = TRUE;
								iNXT_UPVALUE = g_iNpcUpMaxHP_CSTATUE[(iNXT_UPLVL-1)][0];
								iNEED_GEMOFDEFEND = g_iNpcUpMaxHP_CSTATUE[(iNXT_UPLVL-1)][1];
								iNEED_MONEY = g_iNpcUpMaxHP_CSTATUE[(iNXT_UPLVL-1)][2];
							}
						}
						break;
					default:
						{
							GCAnsNpcUpgrade(iIndex, 5, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);
							g_Log.Add("[CastleSiege] CGReqNpcUpgrade() ERROR - UpType doesn't Exist [%s][%s], Guild:(%s)(%d), NPC CLS:%d, IDX:%d, UPTYPE:%d, UPVAL:%d", gObj[iIndex].AccountID,gObj[iIndex].Name,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].m_PlayerData->GuildNumber,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,lpMsg->iNpcUpValue);
							return;
						}
						break;
				}
			}
			else
			{
				GCAnsNpcUpgrade(iIndex, 7, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);		
				return;
			}
		}
		break;
	}

	int iGEMOFDEFEND_COUNT;
	int x;
	int bRETVAL;

	if( bENABLE_UPGRADE == FALSE )
	{
		GCAnsNpcUpgrade(iIndex, 6, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);		
	}
	else 
	{
		if( gObj[iIndex].m_PlayerData->Money < iNEED_MONEY )
		{
			GCAnsNpcUpgrade(iIndex, 3, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);
			g_Log.Add("[CastleSiege] CGReqNpcUpgrade() ERROR - Money is Low [%s][%s], Guild:(%s)(%d), NPC CLS:%d, IDX:%d, UPTYPE:%d, UPVAL:%d, NXTLV:%d, Money:%d, Need Money:%d", gObj[iIndex].AccountID,gObj[iIndex].Name,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].m_PlayerData->GuildNumber,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,lpMsg->iNpcUpValue,iNXT_UPLVL,gObj[iIndex].m_PlayerData->Money,iNEED_MONEY);
		}
		else
		{
			for( iGEMOFDEFEND_COUNT = 0, x = 0; x < INVENTORY_SIZE; x++ )
			{
				if( gObj[iIndex].pInventory[x].IsItem() == TRUE )
				{
					if( gObj[iIndex].pInventory[x].m_Type == ITEMGET(14,31) )
					{
						iGEMOFDEFEND_COUNT += 1;
					}
				}
			}

			if( iGEMOFDEFEND_COUNT < iNEED_GEMOFDEFEND )
			{
				GCAnsNpcUpgrade(iIndex, 4, lpMsg->iNpcNumber, lpMsg->iNpcIndex, lpMsg->iNpcUpType, lpMsg->iNpcUpValue);
				g_Log.Add("[CastleSiege] CGReqNpcUpgrade() ERROR - Gem is Low [%s][%s], Guild:(%s)(%d), NPC CLS:%d, IDX:%d, UPTYPE:%d, UPVAL:%d, NXTLV:%d, Gem:%d, Need Gem:%d",	gObj[iIndex].AccountID,gObj[iIndex].Name,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].m_PlayerData->GuildNumber,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,lpMsg->iNpcUpValue,iNXT_UPLVL,iGEMOFDEFEND_COUNT,iNEED_GEMOFDEFEND);
			}
			else
			{
				bRETVAL = g_CastleSiege.PayForUpgradeDbNpc(iIndex,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,lpMsg->iNpcUpValue,(iNXT_UPLVL-1));
				
				if( bRETVAL == FALSE )
				{
				}
				else
				{
					gObj[iIndex].m_bIsCastleNPCUpgradeCompleted = TRUE;
					g_Log.Add("[CastleSiege] [0xB2][0x07] CGReqNpcUpgrade() - Pay For Npc Upgrade (CLS:%d, IDX:%d, UPTYPE:%d, UPVAL:%d)", lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,iNXT_UPVALUE);
					GS_GDReqCastleNpcUpgrade(g_MapServerManager.GetMapSvrGroup(),iIndex,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,iNXT_UPVALUE,(iNXT_UPLVL-1));
					g_Log.Add("[CastleSiege] CGReqNpcUpgrade() REQ OK - [%s][%s], Guild:(%s)(%d), NPC CLS:%d, IDX:%d, UPTYPE:%d, UPVAL:%d, NXTLV:%d", gObj[iIndex].AccountID,gObj[iIndex].Name,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].m_PlayerData->GuildNumber,lpMsg->iNpcNumber,lpMsg->iNpcIndex,lpMsg->iNpcUpType,lpMsg->iNpcUpValue,iNXT_UPLVL);
				}	
			}
		}

	}
}

void GameProtocol::GCAnsNpcUpgrade(int iIndex, int iResult, int iNpcNumber, int iNpcIndex, int iNpcUpType, int iNpcUpValue) 
{
	PMSG_ANS_NPCUPGRADE pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_NPC_UPGRADE, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.iNpcNumber = iNpcNumber;
	pMsgResult.iNpcIndex = iNpcIndex;
	pMsgResult.iNpcUpType = iNpcUpType;
	pMsgResult.iNpcUpValue = iNpcUpValue;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqTaxMoneyInfo(PMSG_REQ_TAXMONEYINFO * lpMsg, int iIndex) 
{
	if( lpMsg == NULL )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}
	
	if( (g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE) || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqTaxMoneyInfo() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
	}
	else
	{
		GS_GDReqTaxInfo(g_MapServerManager.GetMapSvrGroup(), iIndex);
		g_Log.Add("[CastleSiege] CGReqTaxMoneyInfo() REQ OK - [%s][%s], Guild:(%s)(%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
	}
}

void GameProtocol::GCAnsTaxMoneyInfo(int iIndex, int iResult, BYTE btTaxRateChaos, BYTE btTaxRateStore, __int64 i64Money) 
{
	PMSG_ANS_TAXMONEYINFO pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_TAX_MONEY_INFO, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btTaxRateChaos = btTaxRateChaos;
	pMsgResult.btTaxRateStore = btTaxRateStore;
	pMsgResult.btMoney1 = SET_NUMBERH(SET_NUMBERHW(HIDWORD(i64Money)));
	pMsgResult.btMoney2 = SET_NUMBERL(SET_NUMBERHW(HIDWORD(i64Money)));
	pMsgResult.btMoney3 = SET_NUMBERH(SET_NUMBERLW(HIDWORD(i64Money)));
	pMsgResult.btMoney4 = SET_NUMBERL(SET_NUMBERLW(HIDWORD(i64Money)));
	pMsgResult.btMoney5 = SET_NUMBERH( SET_NUMBERHW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney6 = SET_NUMBERL( SET_NUMBERHW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney7 = SET_NUMBERH( SET_NUMBERLW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney8 = SET_NUMBERL( SET_NUMBERLW( LODWORD( i64Money ) ) ) ;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqTaxRateChange(PMSG_REQ_TAXRATECHANGE * lpMsg, int iIndex) 
{
	int iMaxTaxRate;
	int iTaxRate;

	if( lpMsg == NULL )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}

	if( (g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE) || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqTaxRateChange() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
	}
	else
	{
		iMaxTaxRate = 0;

		switch( lpMsg->btTaxType )
		{
		case 1:
			iMaxTaxRate = 3;
			break;
		case 2:
			iMaxTaxRate = 3;
			break;
		case 3:
			iMaxTaxRate = 300000;
			break;
		}

		iTaxRate = MAKE_NUMBERDW(MAKE_NUMBERW(lpMsg->btTaxRate1, lpMsg->btTaxRate2), MAKE_NUMBERW(lpMsg->btTaxRate3, lpMsg->btTaxRate4)); 

		if( (iTaxRate < 0) || (iTaxRate > iMaxTaxRate) )
		{
			GCAnsTaxRateChange(iIndex,0,0,0);
			g_Log.Add("[CastleSiege] CGReqTaxRateChange() ERROR - Tax Rate Out of Range [%s][%s], Guild:(%s)(%d), TaxType:%d, TaxRate:%d", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, lpMsg->btTaxType, iTaxRate);
		}
		else
		{
			GS_GDReqTaxRateChange(g_MapServerManager.GetMapSvrGroup(), iIndex, lpMsg->btTaxType, iTaxRate);
			g_Log.Add("[CastleSiege] CGReqTaxRateChange() REQ OK - [%s][%s], Guild:(%s)(%d), TaxType:%d, TaxRate:%d", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, lpMsg->btTaxType, iTaxRate);
		}
	}
}

void GameProtocol::GCAnsTaxRateChange(int iIndex, int iResult, BYTE btTaxType, int iTaxRate) 
{
	PMSG_ANS_TAXRATECHANGE pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_TAX_RATE_CHANGE, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btTaxType = btTaxType;
	pMsgResult.btTaxRate1 = SET_NUMBERH(SET_NUMBERHW(iTaxRate));
	pMsgResult.btTaxRate2 = SET_NUMBERL(SET_NUMBERHW(iTaxRate));
	pMsgResult.btTaxRate3 = SET_NUMBERH(SET_NUMBERLW(iTaxRate));
	pMsgResult.btTaxRate4 = SET_NUMBERL(SET_NUMBERLW(iTaxRate));
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}



void GameProtocol::CGReqMoneyDrawOut(PMSG_REQ_MONEYDRAWOUT * lpMsg, int iIndex) 
{
	int iMoneyChange;
	BOOL bRETVAL;

	if( lpMsg == NULL )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}
	
	if( (g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE) || (gObj[iIndex].m_PlayerData->GuildStatus != G_MASTER) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqMoneyDrawOut() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
	}
	else
	{
		iMoneyChange = MAKE_NUMBERDW(MAKE_NUMBERW(lpMsg->btMoney4, lpMsg->btMoney3), MAKE_NUMBERW(lpMsg->btMoney2, lpMsg->btMoney1));

		if( iMoneyChange <= 0 )
		{
			GCAnsMoneyDrawOut(iIndex, 0, 0);
			g_Log.Add("[CastleSiege] CGReqMoneyDrawOut() ERROR - Req Money < 0 [%s][%s], Guild:(%s)(%d), Money:%d, TotMoney:%d",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, iMoneyChange, gObj[iIndex].m_PlayerData->Money);
		}
		else
		{
			bRETVAL = g_CastleSiege.CheckCastleHasMoney(iMoneyChange);

			if( bRETVAL == FALSE )
			{
				GCAnsMoneyDrawOut(iIndex, 0, 0);
				g_Log.Add("[CastleSiege] CGReqMoneyDrawOut() ERROR - Castle Money is Low [%s][%s], Guild:(%s)(%d), Money:%d, TotMoney:%d", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, iMoneyChange, gObj[iIndex].m_PlayerData->Money);
			}
			else
			{
				if( (gObj[iIndex].m_PlayerData->Money + iMoneyChange) > MAX_ZEN )
				{
					GCAnsMoneyDrawOut(iIndex, 0, 0);
				}
				else
				{
					GS_GDReqCastleMoneyChange(g_MapServerManager.GetMapSvrGroup(), iIndex, -iMoneyChange);
					g_Log.Add("[CastleSiege] CGReqMoneyDrawOut() REQ OK - [%s][%s], Guild:(%s)(%d), Money:%d, TotMoney:%d", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus, iMoneyChange, gObj[iIndex].m_PlayerData->Money);
				}
			}
		}
	}
}

void GameProtocol::GCAnsMoneyDrawOut(int iIndex, int iResult, __int64 i64Money) 
{
	PMSG_ANS_MONEYDRAWOUT pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_MONEY_DRAW_OUT, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btMoney1 = SET_NUMBERH(SET_NUMBERHW(HIDWORD(i64Money)));
	pMsgResult.btMoney2 = SET_NUMBERL(SET_NUMBERHW(HIDWORD(i64Money)));
	pMsgResult.btMoney3 = SET_NUMBERH(SET_NUMBERLW(HIDWORD(i64Money)));
	pMsgResult.btMoney4 = SET_NUMBERL(SET_NUMBERLW(HIDWORD(i64Money)));
	pMsgResult.btMoney5 = SET_NUMBERH( SET_NUMBERHW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney6 = SET_NUMBERL( SET_NUMBERHW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney7 = SET_NUMBERH( SET_NUMBERLW( LODWORD( i64Money ) ) ) ;
	pMsgResult.btMoney8 = SET_NUMBERL( SET_NUMBERLW( LODWORD( i64Money ) ) ) ;
	
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::GCAnsCsGateState(int iIndex, int iResult, int iGateIndex) 
{
	PMSG_ANS_CSGATESTATE pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_GATE_STATE, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btIndex1 = SET_NUMBERH( (iGateIndex &0xffff) );
	pMsgResult.btIndex2 = SET_NUMBERL( (iGateIndex &0xffff) );
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqCsGateOperate(PMSG_REQ_CSGATEOPERATE * lpMsg, int iIndex) 
{
	int iGateIndex;

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}
	
	if( g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
	{
		if( gObj[iIndex].m_btCsJoinSide != 1 )
		{
			g_Log.Add("[CastleSiege] CGReqCsGateOperate() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
			return;
		}
	}
	else
	{
		if( (g_CastleSiege.CheckCastleOwnerMember(iIndex) == FALSE) && (g_CastleSiege.CheckCastleOwnerUnionMember(iIndex) == FALSE) )
		{
			g_Log.Add("[CastleSiege] CGReqCsGateOperate() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
			return;
		}
	}
	
	iGateIndex = MAKE_NUMBERW(lpMsg->btIndex1,lpMsg->btIndex2);

	if( g_CastleSiege.CheckCsGateAlive(iGateIndex) == TRUE ) 
	{
		int iOperateGate = g_CastleSiege.OperateGate(iGateIndex, gObj[iGateIndex].m_iCsNpcExistVal, lpMsg->btOperate);

		if( iOperateGate == 0 )
		{
			GCAnsCsGateOperate(iIndex, 0, -1, 0);
			g_Log.Add("[CastleSiege] CGReqCsGateOperate() ERROR - Operate Gate Failed [%s][%s], Guild:(%s)(%d)",	gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);	
		}
		else
		{
			GCAnsCsGateOperate(iIndex, 1, iGateIndex, lpMsg->btOperate);
			g_CastleSiege.SendCsGateStateViewPort(iGateIndex, lpMsg->btOperate);
			g_Log.Add("[CastleSiege] CGReqCsGateOperate() OK - [%s][%s], Guild:(%s)(%d), DOOR:(%d)(X:%d,Y:%d)(STATUE:%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildNumber,iGateIndex, gObj[iGateIndex].X, gObj[iGateIndex].Y, gObj[iGateIndex].m_btCsGateOpen);
		}
	}
	else
	{
		GCAnsCsGateOperate(iIndex, 2, -1, 0);
		g_Log.Add("[CastleSiege] CGReqCsGateOperate() ERROR - Gate Doesn't Exist [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);	
	}
}

void GameProtocol::GCAnsCsGateOperate(int iIndex, int iResult, int iGateIndex, int iGateOperate) 
{
	PMSG_ANS_CSGATEOPERATE pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_GATE_OPERATE, sizeof(pMsgResult));
	pMsgResult.btResult = iResult;
	pMsgResult.btOperate = iGateOperate;
	pMsgResult.btIndex1 = SET_NUMBERH(iGateIndex & 0xffff); //??
	pMsgResult.btIndex2 = SET_NUMBERL(iGateIndex & 0xffff); //??
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::GCAnsCsGateCurState(int iIndex, int iGateIndex, int iGateOperate) 
{
	PMSG_ANS_CSGATECURSTATE pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_GATE_CUR_STATE, sizeof(pMsgResult));
	pMsgResult.btOperate = iGateOperate;
	pMsgResult.btIndex1 = SET_NUMBERH(iGateIndex & 0xffff); //??
	pMsgResult.btIndex2 = SET_NUMBERL(iGateIndex & 0xffff); //??
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::GCAnsCsAccessSwitchState(int iIndex, int iSwitchIndex, int iSwitchUserIndex, BYTE btSwitchState) 
{
	PMSG_ANS_NOTIFYSWITCHPROC pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_ACCESS_SWITCH_STATE, sizeof(pMsgResult));
	pMsgResult.btIndex1 = SET_NUMBERH(iSwitchIndex & 0xffff); //??
	pMsgResult.btIndex2 = SET_NUMBERL(iSwitchIndex & 0xffff); //??
	pMsgResult.btUserIndex1 = SET_NUMBERH(iSwitchUserIndex & 0xffff); //??
	pMsgResult.btUserIndex2 = SET_NUMBERL(iSwitchUserIndex & 0xffff); //??
	pMsgResult.btSwitchState = btSwitchState;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::GCAnsCsAccessCrownState(int iIndex, BYTE btCrownState) 
{
	PMSG_ANS_NOTIFYCROWNPROC pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_ACCESS_CROWN_STATE, sizeof(pMsgResult));
	pMsgResult.btCrownState = btCrownState;

	if( btCrownState == 0 )
	{
		if( gObj[iIndex].m_iAccumulatedCrownAccessTime < 0 || gObj[iIndex].m_iAccumulatedCrownAccessTime > g_CastleSiege.m_iCrownAccumulationReqTime + 1000 ) // S22 CrownAccumulationReqTime + 1000 (dump 1406047DB)
		{
			gObj[iIndex].m_iAccumulatedCrownAccessTime = 0;
		}

		g_Log.Add("[CastleSiege] [Reg. Attempt] Accumulated Crown AccessTime : %d [%s](%s)(%s)",	gObj[iIndex].m_iAccumulatedCrownAccessTime,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].AccountID,gObj[iIndex].Name);
	}

	if( btCrownState == 1 )
	{
		g_Log.Add("[CastleSiege] [Reg. Success] Accumulated Crown AccessTime : %d [%s](%s)(%s)",	gObj[iIndex].m_iAccumulatedCrownAccessTime,gObj[iIndex].m_PlayerData->GuildName,gObj[iIndex].AccountID,gObj[iIndex].Name);
		gObj[iIndex].m_iAccumulatedCrownAccessTime = 0;
	}

	if( btCrownState == 2 )
	{
		gObj[iIndex].m_iAccumulatedCrownAccessTime += GetTickCount() - g_CastleSiege.GetCrownAccessTickCount();
		
		if( gObj[iIndex].m_iAccumulatedCrownAccessTime < 0 || gObj[iIndex].m_iAccumulatedCrownAccessTime > g_CastleSiege.m_iCrownAccumulationReqTime + 1000 ) // S22 (dump 1406048B0)
		{
			gObj[iIndex].m_iAccumulatedCrownAccessTime = 0;
		}

		if (gObj[iIndex].Live == FALSE)
		{
			if (g_CastleSiege.CastleSiegeResetAccumulationAfterKill == TRUE)
			{
				gObj[iIndex].m_iAccumulatedCrownAccessTime = 0;
			}
		}

		g_Log.Add("[CastleSiege] [Reg. Fail] Accumulated Crown AccessTime : %d [%s](%s)(%s)", gObj[iIndex].m_iAccumulatedCrownAccessTime, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].AccountID, gObj[iIndex].Name);
	}

	pMsgResult.dwAccumulatedCrownAccessTime = gObj[iIndex].m_iAccumulatedCrownAccessTime; //??

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}
void GameProtocol::GCAnsCsNotifyStart(int iIndex, BYTE btStartState) 
{
	PMSG_ANS_NOTIFYCSSTART pMsgResult;
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_NOTIFY_START, sizeof(pMsgResult));
	pMsgResult.btStartState = btStartState;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::GCAnsCsMapSvrTaxInfo(int iIndex, BYTE btTaxType, BYTE btTaxRate) 
{
	PMSG_ANS_MAPSVRTAXINFO pMsgResult;
	
	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_MAPSVR_TAX_INFO, sizeof(pMsgResult));
	pMsgResult.btTaxType = btTaxType;
	pMsgResult.btTaxRate = btTaxRate;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);

}



void GameProtocol::GCAnsCsLeftTimeAlarm(BYTE btHour, BYTE btMinute) 
{
	PMSG_ANS_CSLEFTTIMEALARM pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_LEFT_TIME_ALARM, sizeof(pMsgResult));
	pMsgResult.btHour = btHour;
	pMsgResult.btMinute = btMinute;

	for (int iIndex = g_ConfigRead.server.GetObjectStartUserIndex();iIndex < g_ConfigRead.server.GetObjectMax();iIndex++)
	{
		if ( !gObjIsConnected(iIndex) )
		{
			continue;
		}

		IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
	}

}

void GameProtocol::GCAnsSelfCsLeftTimeAlarm(int iIndex, BYTE btHour, BYTE btMinute) 
{
	PMSG_ANS_CSLEFTTIMEALARM pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_LEFT_TIME_ALARM, sizeof(pMsgResult));
	pMsgResult.btHour = btHour;
	pMsgResult.btMinute = btMinute;

	if ( !gObjIsConnected(iIndex))
	{
		return;
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqCsSetEnterHuntZone(PMSG_REQ_CSHUNTZONEENTER * lpMsg, int iIndex) 
{
	if( gObjIsConnected(iIndex) == FALSE )
	{
		return;
	}
	
	if( g_CastleSiege.CheckCastleOwnerMember(iIndex) == FALSE )
	{
		GCAnsCsSetEnterHuntZone(iIndex, 2, lpMsg->btHuntZoneEnter);
	}
	else if( g_CastleSiege.GetCastleState() == CASTLESIEGE_STATE_STARTSIEGE )
	{
		GCAnsCsSetEnterHuntZone(iIndex, 0, lpMsg->btHuntZoneEnter);
	}
	else
	{
		g_CastleSiege.SetHuntZoneEnter(lpMsg->btHuntZoneEnter);
		GCAnsCsSetEnterHuntZone(iIndex, 1, lpMsg->btHuntZoneEnter);
	}
}

void GameProtocol::GCAnsCsSetEnterHuntZone(int iIndex, BYTE btResult, BYTE btEnterHuntZone) 
{
	PMSG_ANS_CSHUNTZONEENTER pMsgResult;

	pMsgResult.h.set((LPBYTE)&pMsgResult, S2C_CASTLESIEGE, S2C_CS_HUNTZONE_ENTER_SET, sizeof(pMsgResult));
	pMsgResult.btResult = btResult;
	pMsgResult.btHuntZoneEnter = btEnterHuntZone;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsgResult, pMsgResult.h.size);
}

void GameProtocol::CGReqNpcDbList(PMSG_REQ_NPCDBLIST * lpMsg, int iIndex) 
{
	PMSG_ANS_NPCDBLIST pResult;

	if( lpMsg == NULL )
	{
		return;
	}

	if( strcmp(gObj[iIndex].m_PlayerData->GuildName, "") == 0 )
	{
		return;
	}
	
	if( g_CastleSiege.CheckGuildOwnCastle(gObj[iIndex].m_PlayerData->GuildName) == FALSE || ( (gObj[iIndex].m_PlayerData->GuildStatus != 128) && (gObj[iIndex].m_PlayerData->GuildStatus != 64) ) )
	{
		g_Log.AddC(TColor::Red, "[CastleSiege] CGReqNpcDbList() ERROR - Authority Fail [%s][%s], Guild:(%s)(%d)", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->GuildName, gObj[iIndex].m_PlayerData->GuildStatus);
		pResult.h.set((LPBYTE)&pResult, S2C_CS_NPC_DB_LIST, sizeof(pResult));	// dump 140604C55 (was 0xB3)
		pResult.iCount = 0;
		pResult.btResult = 2;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, sizeof(pResult));
	}
	else
	{
		switch( lpMsg->btMonsterCode )
		{
		case 1:
			g_CastleSiege.SendNpcStateList(iIndex, 277);
			break;
		case 2:
			g_CastleSiege.SendNpcStateList(iIndex, 283);
			break;
		}
	}
}

void GameProtocol::CGReqCsRegGuildList(PMSG_REQ_CSREGGUILDLIST * lpMsg, int iIndex) 
{
	if( lpMsg == NULL ) return;

	GS_GDReqAllGuildMarkRegInfo(g_MapServerManager.GetMapSvrGroup(), iIndex);
}

void GameProtocol::CGReqCsAttkGuildList(PMSG_REQ_CSATTKGUILDLIST * lpMsg, int iIndex) 
{
	char cBUFFER[1625]; //season 2.5 changed old -> 1022
	PMSG_ANS_CSATTKGUILDLIST* lpMsgSend;
	PMSG_CSATTKGUILDLIST* lpMsgSendBody;
	int iCount;

	if( lpMsg == NULL )	return;
	
	lpMsgSend = (PMSG_ANS_CSATTKGUILDLIST*)(cBUFFER);
	lpMsgSendBody = (PMSG_CSATTKGUILDLIST*)(cBUFFER+sizeof(PMSG_ANS_CSATTKGUILDLIST));

	iCount = 0;

	lpMsgSend->btResult = g_CastleSiege.GetCsAttkGuildList(lpMsgSendBody, iCount);
	lpMsgSend->iCount = iCount;

	if( lpMsgSend->iCount < 0 )	 lpMsgSend->iCount = 0;
	if( lpMsgSend->iCount > 100 )lpMsgSend->iCount = 100;

	lpMsgSend->h.set((LPBYTE)lpMsgSend, 0xB5, ((lpMsgSend->iCount*sizeof(PMSG_CSATTKGUILDLIST))+sizeof(PMSG_ANS_CSATTKGUILDLIST)));
	IOCP.DataSend(iIndex, (LPBYTE)cBUFFER, ((lpMsgSend->iCount*sizeof(PMSG_CSATTKGUILDLIST))+sizeof(PMSG_ANS_CSATTKGUILDLIST)));
}

void GameProtocol::CGReqWeaponUse(PMSG_REQ_USEWEAPON * aRecv, int iIndex) 
{
	WORD wObjIndex = MAKE_NUMBERW(aRecv->btObjIndexH, aRecv->btObjIndexL);

	if ( !ObjectMaxRange(wObjIndex))
	{
		return;
	}

	if ( !ObjectMaxRange(iIndex))
	{
		return;
	}

	LPOBJ lpOwnerObj = &gObj[iIndex];
	LPOBJ lpWeaponObj = &gObj[wObjIndex];

	if ( lpOwnerObj->Type != OBJ_USER )
	{
		return;
	}

	if ( lpWeaponObj->Type != OBJ_NPC )
	{
		return;
	}

	PMSG_ANS_USEWEAPON pMsg = {0};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_SIEGE_WEAPON, S2C_SIEGE_WEAPON_USE, sizeof(pMsg));
	pMsg.btResult = 1;

	if ( lpWeaponObj->Class == 221 )	// Slingshot attack
	{
		pMsg.btWeaponType = 1;
		pMsg.btObjIndexH = SET_NUMBERH(wObjIndex);
		pMsg.btObjIndexL = SET_NUMBERL(wObjIndex);
		g_CsNPC_Weapon.GetTargetPointXY(lpWeaponObj->Class, aRecv->btTargetIndex-1, pMsg.btPointX, pMsg.btPointY, TRUE);
	}
	else if( lpWeaponObj->Class == 222 )	// Slingshot defense
	{
		pMsg.btWeaponType = 2;
		pMsg.btObjIndexH = SET_NUMBERH(wObjIndex);
		pMsg.btObjIndexL = SET_NUMBERL(wObjIndex);
		g_CsNPC_Weapon.GetTargetPointXY(lpWeaponObj->Class, aRecv->btTargetIndex-1, pMsg.btPointX, pMsg.btPointY, TRUE);
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));

	pMsg.btResult = 2;

	for ( int n=0;n<MAX_VIEWPORT;n++)
	{
		if ( lpWeaponObj->VpPlayer2[n].type == OBJ_USER )
		{
			if ( lpWeaponObj->VpPlayer2[n].state )
			{
				if ( iIndex != lpWeaponObj->VpPlayer2[n].number )
				{
					IOCP.DataSend(lpWeaponObj->VpPlayer2[n].number, (LPBYTE)&pMsg, sizeof(pMsg));
				}
			}
		}
	}

	gObjNotifyUseWeaponV1(lpOwnerObj, lpWeaponObj, pMsg.btPointX, pMsg.btPointY);
	g_CsNPC_Weapon.SetWeaponCalDamageInfo(wObjIndex, pMsg.btPointX, pMsg.btPointY, 10000);
}

void GameProtocol::CGReqWeaponDamageValue(PMSG_REQ_WEAPON_DAMAGE_VALUE * aRecv, int iIndex) 
{
	if ( !ObjectMaxRange(iIndex) )
	{
		return;
	}

	BYTE btTargetX = 0;
	BYTE btTargetY = 0;
	WORD wObjIndex = MAKE_NUMBERW(aRecv->btObjIndexH, aRecv->btObjIndexL);

	if ( g_CsNPC_Weapon.GetWeaponCalDamageInfo(wObjIndex, btTargetX, btTargetY) == TRUE )
	{
		gObjNotifyUseWeaponDamage(&gObj[wObjIndex], btTargetX, btTargetY);
	}
	else
	{
		MsgOutput(iIndex, Lang.GetText(gObj[iIndex].m_iLangID,181));
	}
}

void GameProtocol::GCSendObjectCreationState(int iObjectIndex) 
{
	if ( !ObjectMaxRange(iObjectIndex) )
	{
		return;
	}

	LPOBJ lpObj = &gObj[iObjectIndex];
	PMSG_NOTIFY_OBJECT_CREATION_STATE	pMsg = {0};

	if(lpObj->Class == 278)
	{
		PHeadSubSetB((LPBYTE)&pMsg, 0xB9, 0x01, sizeof(pMsg));
		pMsg.btObjIndexH = SET_NUMBERH(iObjectIndex);
		pMsg.btObjIndexL = SET_NUMBERL(iObjectIndex);
		pMsg.btCreationState = lpObj->m_btCreationState;
		MsgSendV2(lpObj, (LPBYTE)&pMsg, sizeof(pMsg)); 
	}
}

void GameProtocol::CGReqGuildMarkOfCastleOwner(PMSG_REQ_GUILDMARK_OF_CASTLEOWNER * aRecv, int iIndex) 
{
	if ( !ObjectMaxRange(iIndex) )
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	char szGuildName[MAX_GUILD_LEN+1] = {0};

	memcpy(szGuildName, g_CastleSiegeSync.GetCastleOwnerGuild(), MAX_GUILD_LEN);

	if ( szGuildName )
	{
		_GUILD_INFO_STRUCT * lpGuild = Guild.SearchGuild(szGuildName);

		if ( lpGuild != NULL )
		{
			PMSG_ANS_GUILDMARK_OF_CASTLEOWNER pMsg = {0};

			PHeadSubSetB((LPBYTE)&pMsg, 0xB9, 0x02, sizeof(pMsg));
			memcpy(pMsg.GuildMarkOfCastleOwner, lpGuild->Mark, sizeof(pMsg.GuildMarkOfCastleOwner));

			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		}
	}
}

void GameProtocol::CGReqCastleHuntZoneEntrance(PMSG_REQ_MOVE_TO_CASTLE_HUNTZONE * aRecv, int iIndex) 
{
	if( !ObjectMaxRange(iIndex) )
	{
		return;
	}
	
	LPOBJ lpObj = &gObj[iIndex];

	PMSG_ANS_MOVE_TO_CASTLE_HUNTZONE pMsg = {0};

	PHeadSubSetB((LPBYTE)&pMsg, 0xB9, 0x05, sizeof(pMsg));

	pMsg.btResult = 0;

	int iEnterTaxMoney = 0;

	iEnterTaxMoney = g_CastleSiegeSync.GetTaxHuntZone(lpObj->m_Index, TRUE);

	if( iEnterTaxMoney < 0)
	{
		iEnterTaxMoney = 0;
	}

	BOOL bPermission = FALSE;

	if( g_CastleSiege.GetHuntZoneEnter() )
	{
		bPermission = TRUE;
	}

	if( lpObj->m_PlayerData->lpGuild )
	{
		if( g_CastleSiege.CheckCastleOwnerMember(lpObj->m_Index) )
		{
			bPermission = TRUE;
		}

		if( g_CastleSiege.CheckCastleOwnerUnionMember(lpObj->m_Index) )
		{
			bPermission = TRUE;
		}
	}
	else
	{
		if( g_CastleSiege.GetHuntZoneEnter() )
		{
			bPermission = TRUE;
		}
	}

	// dump 14060521E: with Common.ini [Custom] HuntZoneCoinValue the coins replace the permission (they are charged before
	// the zen and map checks, as in the dump), and the CashShopGPTax share goes to the master of the castle owner guild
	CUSTOM_COMMAND_CONFIG & Cmd = g_ConfigRead.data.cmd;

	if (Cmd.iHuntZoneCoinValue > 0)
	{
		if (cManager.CoinCheck(lpObj->m_Index, Cmd.iHuntZoneCoinType - 1, Cmd.iHuntZoneCoinValue, false) == false ||
			cManager.CoinCharge(lpObj->m_Index, Cmd.iHuntZoneCoinType - 1, Cmd.iHuntZoneCoinValue, "GameProtocol::CGReqCastleHuntZoneEntrance", 0) == false)
		{
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}

		if (Cmd.iCashShopGPTax > 0 && g_CastleSiegeSync.GetCastleOwnerMasterAccount()[0] != 0)
		{
			cManager.CoinAddByName(g_CastleSiegeSync.GetCastleOwnerMasterAccount(), 1, (Cmd.iHuntZoneCoinValue / 100) * Cmd.iCashShopGPTax, "GameProtocol::CGReqCastleHuntZoneEntrance");
		}

		bPermission = TRUE;
	}

	if( bPermission == TRUE )
	{
		if( lpObj->m_PlayerData->Money >= iEnterTaxMoney )
		{
			if( lpObj->MapNumber == MAP_INDEX_CASTLESIEGE )
			{
				if( gObjMoveGate(lpObj->m_Index, 95) == TRUE )
				{
					pMsg.btResult = 1;
					int iOldMoney = lpObj->m_PlayerData->Money;

					lpObj->m_PlayerData->Money -= iEnterTaxMoney;

					g_CastleSiegeSync.AddTributeMoney(iEnterTaxMoney);
					
					if( lpObj->m_PlayerData->Money < 0)
					{
						lpObj->m_PlayerData->Money = 0;
					}
					
					GCMoneySend(lpObj->m_Index, lpObj->m_PlayerData->Money);

					g_Log.Add("[Castle HuntZone] [%s][%s] - Entrance TAX : %d - %d = %d", lpObj->AccountID, lpObj->Name, iOldMoney, iEnterTaxMoney, lpObj->m_PlayerData->Money);
				}
			}
		}
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}


void GameProtocol::CGReqCrywolfInfo(PMSG_REQ_CRYWOLF_INFO* lpMsg, int iIndex)
{
	if ( !ObjectMaxRange(iIndex))
		return;

	LPOBJ lpObj = &gObj[iIndex];

	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		GCAnsCrywolfInfo(iIndex, g_Crywolf.GetOccupationState(), g_Crywolf.GetCrywolfState());
	}

	else
	{
		GCAnsCrywolfInfo(iIndex, g_CrywolfSync.GetOccupationState(), g_CrywolfSync.GetCrywolfState());
	}
}

void GameProtocol::GCAnsCrywolfInfo(int iIndex, BYTE btOccupationState, BYTE btCrywolfState)
{
	PMSG_ANS_CRYWOLF_INFO pMsg={0};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CRYWOLF, S2C_CRYWOLF_CURRENT_STATE, sizeof(pMsg));
	pMsg.btOccupationState = btOccupationState;
	pMsg.btCrywolfState = btCrywolfState;
	
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}


struct PMSG_ANS_CRYWOLF_ALTAR_CONTRACT
{
	PBMSG_HEAD2 h;	// C1:BD:03
	BYTE btResult;	// 4
	BYTE btAltarState;	// 5
	BYTE btObjIndexH;	// 6
	BYTE btObjIndexL;	// 7
};

void GameProtocol::CGReqAlatrContract(PMSG_REQ_CRYWOLF_ALTAR_CONTRACT* lpMsg, int iIndex)
{
	int iAltarIndex = MAKE_NUMBERW(lpMsg->btObjIndexH, lpMsg->btObjIndexL);

	if ( !ObjectMaxRange(iIndex))
		return;

	if ( !ObjectMaxRange(iAltarIndex))
		return;

	LPOBJ lpObj = &gObj[iIndex];
	LPOBJ lpAltarObj = &gObj[iAltarIndex];

	if ( !CRYWOLF_ALTAR_CLASS_RANGE(lpAltarObj->Class))
		return;

	if ( !gObjIsConnectedEx(iIndex))	// dump 140605B10: 140665CD0, a user playing and not leaving the game
		return;

	PMSG_ANS_CRYWOLF_ALTAR_CONTRACT pMsg={0};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CRYWOLF, S2C_CRYWOLF_ALTAR_CONTRACT, sizeof(pMsg));	// dump 140605BD0
	pMsg.btResult = 0;
	pMsg.btAltarState = g_CrywolfNPC_Altar.GetAltarState(lpAltarObj->Class);
	pMsg.btObjIndexH = lpMsg->btObjIndexH;
	pMsg.btObjIndexL = lpMsg->btObjIndexL;

	if ( pMsg.btAltarState == 0 && 
		 lpObj->Type == OBJ_USER &&
		 lpObj->Class == CLASS_ELF &&
		 lpObj->Level >= MIN_ELF_LEVEL_ALTAR )
	{
		if ( g_CrywolfNPC_Altar.SetAltarUserIndex(iAltarIndex, lpAltarObj->Class, iIndex) != FALSE )
		{
			pMsg.btResult = 1;
		}
	}
	else
	{
		MsgOutput(iIndex, Lang.GetText(gObj[iIndex].m_iLangID,256), (int)MIN_ELF_LEVEL_ALTAR);	
	}

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

struct PMSG_ANS_CRYWOLF_BENEFIT_PLUS_CHAOSRATE
{
	PBMSG_HEAD2 h;	// C1:BD:09
	BYTE btPlusChaosRate;	// 4
};


void GameProtocol::CGReqPlusChaosRate(PMSG_REQ_CRYWOLF_BENEFIT_PLUS_CHAOSRATE* lpMsg, int iIndex)
{
	if ( ObjectMaxRange(iIndex) == FALSE )
		return;

	PMSG_ANS_CRYWOLF_BENEFIT_PLUS_CHAOSRATE pMsg={0};

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CRYWOLF, S2C_CRYWOLF_PLUS_CHAOS_RATE, sizeof(pMsg));	// dump 140605CB3
	pMsg.btPlusChaosRate = g_CrywolfSync.GetPlusChaosRate();

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqKanturuStateInfo(PMSG_REQ_KANTURU_STATE_INFO* lpMsg, int iIndex)
{
	if ( ObjectMaxRange(iIndex) == FALSE )
		return;

	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		g_KanturuEntranceNPC.NotifyEntranceInfo(iIndex);
	}
}


void GameProtocol::GCReqEnterKanturuBossMap(PMSG_REQ_ENTER_KANTURU_BOSS_MAP* lpMsg, int iIndex)
{
	if ( ObjectMaxRange(iIndex) == FALSE )
		return;

	if (g_ConfigRead.server.GetServerType() != SERVER_CASTLE)
	{
		g_KanturuEntranceNPC.NotifyResultEnterKanturuBossMap(iIndex);
	}
}

void GameProtocol::WereWolfQuarrelCheck(int aIndex)
{
	if ( ObjectMaxRange(aIndex) == FALSE )
	{
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected <= PLAYER_LOGGED )
	{
		return;
	}

	g_QuestInfo.CheckQuestMapEnterOnWerwolf(aIndex);
}

void GameProtocol::GateKeeperCheck(int aIndex)
{
	if ( ObjectMaxRange(aIndex) == FALSE )
	{
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected <= PLAYER_LOGGED )
	{
		return;
	}

	g_QuestInfo.CheckQuestMapEnterOnGateKeeper(aIndex);
}

// Local SDK physical BF:02 boundary for S22 IGC.GameServer_R_dump.exe
// sub_1404D3A40: the nine-byte input must be complete before reading skill,
// target and distance; preserve the existing Renewal owner dispatch.
void GameProtocol::CGReqIllusionTempleUseSkill(PMSG_REQ_USEILLUSIONTEMPLESKILL* aRecv, int aIndex, int iSize)
{
	if(aRecv == NULL || iSize < sizeof(PMSG_REQ_USEILLUSIONTEMPLESKILL) || aRecv->h.size < sizeof(PMSG_REQ_USEILLUSIONTEMPLESKILL) || aRecv->h.size > iSize || aRecv->h.c != 0xC1 || aRecv->h.headcode != 0xBF || aRecv->h.subcode != 0x02)
	{
		return;
	}
	if(ObjectMaxRange(aIndex) == false)
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	g_IT_Event.ITR_USeSkill(aIndex, MAKE_NUMBERW(aRecv->MagicNumberH, aRecv->MagicNumberL), MAKE_NUMBERW(aRecv->btTargetObjIndexH, aRecv->btTargetObjIndexL), aRecv->btDis);
}

void GameProtocol::GCIllusionTempleSendReward(int aIndex)
{
	if(ObjectMaxRange(aIndex) == false)
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	g_IT_Event.ReqEventReward(aIndex);
}

void GameProtocol::GCMasterLevelUpMsgSend(int aIndex)
{
	if ( !ObjectMaxRange(aIndex) )
		return;

	PMSG_MASTER_LEVEL_UP_SEND pMsg;
	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_MASTER_LEVEL_UP, sizeof(pMsg));

	pMsg.MasterLevel = gObj[aIndex].m_PlayerData->MasterLevel;
	pMsg.MLPoint = gObj[aIndex].m_PlayerData->MasterPoint;
	pMsg.GainPoint = g_ConfigRead.data.common.MLPointPerLevel;
	pMsg.MaxPoint = g_ConfigRead.data.common.MLUserMaxLevel;
	pMsg.MaxLife = gObj[aIndex].MaxLife+gObj[aIndex].AddLife;
	pMsg.MaxMana = gObj[aIndex].MaxMana+gObj[aIndex].AddMana;
	pMsg.MaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
	pMsg.MaxShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;
	pMsg.IGCMaxLife = gObj[aIndex].MaxLife + gObj[aIndex].AddLife;
	pMsg.IGCMaxMana = gObj[aIndex].MaxMana + gObj[aIndex].AddMana;
	pMsg.IGCMaxShield = gObj[aIndex].iMaxShield + gObj[aIndex].iAddShield;	// dump 140605FD6
	pMsg.IGCMaxBP = gObj[aIndex].MaxBP + gObj[aIndex].AddBP;
	pMsg.MasterExp = _byteswap_uint64(gObj[aIndex].m_PlayerData->MasterExperience);	// dump 14060600A: bswap
	pMsg.MasterNextExp = _byteswap_uint64(gObj[aIndex].m_PlayerData->MasterNextExp);
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

	GCSendEffectInfo(aIndex, 16);
}

struct PMSG_REQ_REGISTER_LUCKYCOIN
{
	PBMSG_HEAD2 h;
	int iIndex;
	char szAccountID[11];
	BYTE btPos;
};

void GameProtocol::CGReqLuckyCoinInfo(int aIndex)
{
	if(gObj[aIndex].UseEventServer == FALSE)
	{
		PMSG_REQ_LUCKYCOIN pMsg = {0};
		PHeadSubSetB((LPBYTE)&pMsg, 0xCE, 0x19, sizeof(pMsg));
	
		memcpy(pMsg.szUID, gObj[aIndex].AccountID, 10);
		pMsg.szUID[10] = 0;
		pMsg.iIndex = aIndex;

		wsDataCli.DataSend((PCHAR)&pMsg, pMsg.h.size);

		gObj[aIndex].UseEventServer = TRUE;
	}
}

void GameProtocol::CGReqLuckyCoinRegister(PMSG_REQ_LUCKYCOIN_REGISTER *aRecv, int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	if(gObjIsConnectedGP(aIndex) == false)
	{
		return;
	}

	if ( lpObj->m_IfState.type == 1 )
	{
		g_Log.Add("[Lucky Coin] [%s][%s] Attempted ItemCopy using Trade Window",
			lpObj->AccountID, lpObj->Name);

		return;
	}

	if ( lpObj->m_IfState.type != 7 )
	{
		g_Log.Add("[Lucky Coin] [%s][%s] User is NOT in Lucky Coin Window",
			lpObj->AccountID, lpObj->Name);

		return;
	}

	if(lpObj->UseEventServer == FALSE)
	{
		BYTE btPos = 0xFF;

		for(int i=INVENTORY_BAG_START;i<MAIN_INVENTORY_SIZE;i++)
		{
			if(lpObj->pInventory[i].IsItem() == TRUE)
			{
				if(lpObj->pInventory[i].m_Type == ITEMGET(14,100))
				{
					btPos = i;
					break;
				}
			}
		}
	
		if(btPos == 0xFF)
		{
			PMSG_ANS_LUCKYCOIN_REGISTER pMsg;
			PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x0C, sizeof(pMsg));

			pMsg.btResult = 0;
			pMsg.iLuckyCoin = 0;

			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

			g_Log.Add("[Lucky Coin] [%s][%s] User doesn't have Lucky Coin in inventory",
				lpObj->AccountID, lpObj->Name);

			return;
		}

		lpObj->UseEventServer = TRUE;

		PMSG_REQ_REGISTER_LUCKYCOIN pMsg = {0};
		PHeadSubSetB((LPBYTE)&pMsg, 0xCE, 0x18, sizeof(pMsg));

		pMsg.btPos = btPos;
		pMsg.iIndex = aIndex;
		memcpy(pMsg.szAccountID, lpObj->AccountID, 10);

		wsDataCli.DataSend((char *)&pMsg, pMsg.h.size);

		g_Log.Add("[Lucky Coin] [%s][%s] Request to Register Lucky Coin",
			lpObj->AccountID, lpObj->Name);
	}
	return;
}

void GameProtocol::CGReqLuckyCoinTrade(PMSG_REQ_LUCKYCOIN_TRADE * aRecv, int aIndex)
{
	//CItemBagEx * Bag = NULL;
	LPOBJ lpObj = &gObj[aIndex];

	if(gObjIsConnectedGP(aIndex) == false)
	{
		return;
	}

	if ( lpObj->m_IfState.type == 1 )
	{
		g_Log.Add("[Lucky Coin] [%s][%s] Attempted ItemCopy using Trade Window",
			lpObj->AccountID, lpObj->Name);

		return;
	}

	if ( lpObj->m_IfState.type != 7 )
	{
		g_Log.Add("[Lucky Coin] [%s][%s] User is NOT in Lucky Coin Window",
			lpObj->AccountID, lpObj->Name);

		return;
	}

	int Count = 0;
	CItem Item;
	time_t Duration;

	switch ( aRecv->iLuckyCoinTradeCount )
	{
		case 10:
			g_BagManager.GetItemFromBag(aIndex, BAG_EVENT, EVENTBAG_LUCKYCOIN10, aIndex, false, Item, Duration);
			break;
		case 20:
			g_BagManager.GetItemFromBag(aIndex, BAG_EVENT, EVENTBAG_LUCKYCOIN20, aIndex, false, Item, Duration);
			break;
		case 30:
			g_BagManager.GetItemFromBag(aIndex, BAG_EVENT, EVENTBAG_LUCKYCOIN30, aIndex, false, Item, Duration);
			break;
		default:
			GCAnsLuckyCoinTrade(aIndex, 4);
			return;
	}

	for (int i=INVENTORY_BAG_START;i<MAIN_INVENTORY_SIZE;++i)
	{
		if(lpObj->pInventory[i].IsItem() == TRUE && lpObj->pInventory[i].m_Type == ITEMGET(14,100))
			Count += lpObj->pInventory[i].m_Durability;
	}

	if(Count < aRecv->iLuckyCoinTradeCount)
	{
		GCAnsLuckyCoinTrade(aIndex, 0);
		return;
	}

	if(!CheckInventoryEmptySpace(lpObj, 4, 2))
	{
		GCAnsLuckyCoinTrade(aIndex, 2);
		return;
	}

	Count = aRecv->iLuckyCoinTradeCount;

	for (int i=INVENTORY_BAG_START;i<MAIN_INVENTORY_SIZE;++i)
	{
		if(lpObj->pInventory[i].IsItem() == TRUE && lpObj->pInventory[i].m_Type == ITEMGET(14,100))
		{
			if(lpObj->pInventory[i].m_Durability > Count)
			{
				lpObj->pInventory[i].m_Durability -= Count;
				GCItemDurSend2(aIndex, i, lpObj->pInventory[i].m_Durability, 0);
				Count = 0;
			}
			else
			{
				Count -= lpObj->pInventory[i].m_Durability;
				gObjInventoryDeleteItem(aIndex, i);
				GCInventoryItemDeleteSend(aIndex, i, 1);
			}
			if(Count == 0)
				break;
		}
	}

	GJSetCharacterInfo(lpObj, aIndex, FALSE);
	ItemSerialCreateSend(aIndex, 235, 0, 0, Item.m_Type, Item.m_Level, Item.m_Durability, Item.m_Option1, Item.m_Option2, Item.m_Option3, aIndex, Item.m_NewOption, Item.m_SetOption, Duration, 0, 0);
	g_AnniversaryEvent.AddProgress(aIndex, -1, ANNIVERSARY_OBJ_LUCKY_COIN, -1);

	g_Log.Add("[Lucky Coin] [%s][%s] Trade Lucky Coin [%d]",
		lpObj->AccountID, lpObj->Name, aRecv->iLuckyCoinTradeCount);
}

void GameProtocol::GCAnsLuckyCoinTrade(int aIndex, BYTE Result)
{
	PMSG_ANS_LUCKYCOIN_TRADE pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x0D, sizeof(pMsg));

	pMsg.btResult = Result;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGReqMuBotUse(int aIndex, PMSG_MUBOT_SWITCH *aRecv)
{
	if(!ObjectMaxRange(aIndex))
		return;

	if(!gObjIsConnectedGP(aIndex))
		return;

	if(g_ConfigRead.data.mubot.enable == false)
		return;

	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->Type != OBJ_USER)
		return;

	if(aRecv->Status == 0)
	{
		if(lpObj->Level + lpObj->m_PlayerData->MasterLevel < g_ConfigRead.data.mubot.minlevel)
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,419), g_ConfigRead.data.mubot.minlevel);
			this->GCAnsMuBotUse(aIndex, 1, lpObj->m_PlayerData->m_MuBotTotalTime, 0);	// dump 140530E6A: the failures carry the current use time
			return;
		}

		// dump 140530D1A: the loader keeps the VIP level of the MinVipLevel type (140530654 -> 1404B6630, -1 = unknown type / anyone);
		// >= 0 requires a VIP user (1404B65B0) whose VIP level (1404B65F0) reaches it. Converted here (VipSystem.xml may load later)
		int iMinVipLevel = (g_ConfigRead.data.mubot.viplevel < 0) ? -1 : g_VipSystem.GetVipLevel(g_ConfigRead.data.mubot.viplevel);

		if(iMinVipLevel >= 0 && g_VipSystem.IsVipUser(lpObj) == false)
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,422));
			this->GCAnsMuBotUse(aIndex, 1, lpObj->m_PlayerData->m_MuBotTotalTime, 0);
			return;
		}

		if(iMinVipLevel >= 0 && g_VipSystem.GetVipLevel(lpObj->m_PlayerData->VipType) < iMinVipLevel)
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,421));
			this->GCAnsMuBotUse(aIndex, 1, lpObj->m_PlayerData->m_MuBotTotalTime, 0);
			return;
		}

		if (g_NewPVP.IsDuel(*lpObj) == true || g_NewPVP.IsObserver(*lpObj) == true || g_MapAttr.IsMuHelperEnabled(lpObj->MapNumber) == false)
		{
			this->GCAnsMuBotUse(aIndex, 1, lpObj->m_PlayerData->m_MuBotTotalTime, 0);
			return;
		}

		lpObj->m_PlayerData->m_MuBotTotalTime = 0;
		lpObj->m_PlayerData->m_MuBotTick = GetTickCount();
		lpObj->m_PlayerData->m_MuBotEnable = true;
		g_HuntingRecord.MacroStart(aIndex);	// dump 14043AB80

		this->GCAnsMuBotUse(aIndex, 0, 0, 0);
	}
	else
	{
		lpObj->m_PlayerData->m_MuBotTotalTime = 0;
		lpObj->m_PlayerData->m_MuBotTick = 0;
		lpObj->m_PlayerData->m_MuBotEnable = false;
		g_Log.Add("[BUG-TRACKER] (2) MuHelper stopped, Gage: %d, MaxTime %d", lpObj->m_PlayerData->m_MuBotTotalTime, g_ConfigRead.data.mubot.maxusetime);	// dump 140530DCC
		g_HuntingRecord.MacroEnd(aIndex);	// dump 1403CC780 + 14043ADC0

		this->GCAnsMuBotUse(aIndex, 1, 0, 0);
	}

}

void GameProtocol::GCAnsMuBotUse(int aIndex, BYTE Status, DWORD Time, DWORD Money)
{
	PMSG_MUBOT_USE pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x51, sizeof(pMsg));

	pMsg.Status = Status;
	pMsg.Money = Money;
	pMsg.Time = Time;
	
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGReqMuBotSaveData(int aIndex, PMSG_MUBOT_DATASAVE *aRecv)	// dump 140530F20
{
	if(!ObjectMaxRange(aIndex))
		return;

	if(!gObjIsConnected(aIndex))
		return;

	if(gObj[aIndex].Type != OBJ_USER)
		return;

	if (g_OffLevel.b_Enabled == true)	// dump GDReqMuBotSave 140531140: only with the off level system enabled
	{
		g_OffLevel.SetHelperSettings(aIndex, aRecv->MuBotData);
	}
	GDReqMuBotSave(aIndex, aRecv->MuBotData);
}

void GameProtocol::GCAnsMuBotData(int aIndex, BYTE btUnk, BYTE * MuBotData)
{
	PMSG_MUBOT_DATASAVE pMsg;
	PHeadSetW((LPBYTE)&pMsg, 0xAE, sizeof(pMsg));

	pMsg.btUnk = btUnk;
	memcpy(pMsg.MuBotData, MuBotData, MUBOT_DATA_SIZE);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqFileCrcRecv(int aIndex, PMSG_REQ_CRCDATA *aRecv)
{
	if(!ObjectMaxRange(aIndex))
	{
		return;
	}

	if(!gObjIsConnectedGP(aIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if(g_ConfigRead.antihack.MainCRC == 0)
	{
		lpObj->CrcCheckTime = 0;
		return;
	}

	if(aRecv->MainExe == g_ConfigRead.antihack.MainCRC &&
		aRecv->IGCDLL == g_ConfigRead.antihack.DLLCRC &&
		aRecv->PlayerBMD == g_ConfigRead.antihack.PlayerCRC &&
		aRecv->SkillCRC == g_ConfigRead.antihack.SkillCRC
		)
	{
		lpObj->CrcCheckTime = 0;
	}

	else
	{
		g_Log.Add("[ANTI-HACK] (%s)(%s)(%s) Invalid Game-Client files (Recv/Valid) (Main:%X/%X) (IGC:%X/%X) (Player:%X/%X) (SkillCRC: %X/%X)", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, aRecv->MainExe, g_ConfigRead.antihack.MainCRC,
		aRecv->IGCDLL, g_ConfigRead.antihack.DLLCRC, aRecv->PlayerBMD, g_ConfigRead.antihack.PlayerCRC, aRecv->SkillCRC, g_ConfigRead.antihack.SkillCRC);

		AntiHackLog->Output("[ANTI-HACK] (%s)(%s)(%s) Invalid Game-Client files (Recv/Valid) (Main:%X/%X) (IGC:%X/%X) (Player:%X/%X) (SkillCRC: %X/%X)", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, aRecv->MainExe, g_ConfigRead.antihack.MainCRC,
			aRecv->IGCDLL, g_ConfigRead.antihack.DLLCRC, aRecv->PlayerBMD, g_ConfigRead.antihack.PlayerCRC,  aRecv->SkillCRC, g_ConfigRead.antihack.SkillCRC);

		if(g_ConfigRead.antihack.EnableHackDetectMessage == TRUE)
		{
			MsgOutput(aIndex, (char *)g_ConfigRead.antihack.HackDetectMessage.c_str());
		}

		if(g_ConfigRead.antihack.EnableAutoBanUserAccount == TRUE)
		{
			GDReqBanUser(aIndex, 1, 1);
		}

		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		
	}
}

void GameProtocol::GCElementalDamageSend(int aIndex, int TargetIndex, int Damage, int Elemental, BYTE btDamageType)
{
	PMSG_ELEMENTALDAMAGE pResult;
	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0xD8, sizeof(pResult));

	pResult.NumberH = SET_NUMBERH(TargetIndex);
	pResult.NumberL = SET_NUMBERL(TargetIndex);
	pResult.Damage = Damage;
	pResult.btElement = Elemental;
	pResult.btDamageType = btDamageType; // dump 140606AE0 6th argument: 1 only for gObjLifeCheck DamageSendType 4 (1406726E5)
	pResult.iTargetLife = (int)gObj[TargetIndex].Life;
	pResult.iTargetShield = gObj[TargetIndex].iShield;

	if ( gObj[TargetIndex].Type == OBJ_USER )
	{
		IOCP.DataSend(TargetIndex, (LPBYTE)&pResult, pResult.h.size);
	}

	// dump 140606B7A: then to the receiver, the owner of a summoned target (a player target gets it a second time)
	int iTargetReceiver = TargetIndex;

	if ( gObj[TargetIndex].Type == OBJ_MONSTER && gObj[TargetIndex].m_RecallMon >= 0 )
	{
		iTargetReceiver = gObj[TargetIndex].m_RecallMon;
	}

	if ( gObj[iTargetReceiver].Type == OBJ_USER )
	{
		IOCP.DataSend(iTargetReceiver, (LPBYTE)&pResult, pResult.h.size);
	}

	g_HuntingRecord.ElementalDamageSend(aIndex, TargetIndex, Damage);	// dump 140606AE0 -> 14043BCA0 / 14043B640

	if ( cManager.WatchTargetIndex == TargetIndex || cManager.WatchTargetIndex == aIndex )
	{
		cManager.DataSend((LPBYTE)&pResult, pResult.h.size);
	}

	if ( gObj[aIndex].Type == OBJ_USER )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
	}
}

void GameProtocol::GCObjectLifeInfo(int iIndex, short sObjNum, int iMaxLife, int iCurLife)
{
	PMSG_OBJECT_LIFE_INFO pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, S2C_PENTAGRAM_OBJECT_LIFE, sizeof(pMsg));

	pMsg.ObjNumberH = HIBYTE(sObjNum);
	pMsg.ObjNumberL = LOBYTE(sObjNum);

	pMsg.MaxLifeHH = iMaxLife >> 24;
	pMsg.MaxLifeHL = iMaxLife >> 8;
	pMsg.MaxLifeLH = iMaxLife >> 16;
	pMsg.MaxLifeLL = iMaxLife;

	pMsg.CurLifeHH = iCurLife >> 24;
	pMsg.CurLifeHL = iCurLife >> 8;
	pMsg.CurLifeLH = iCurLife >> 16;
	pMsg.CurLifeLL = iCurLife;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::GCChaosMachinePriceSend(int aIndex)
{
	if(gObj[aIndex].Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red,"[ERROR] Index %d not USER", aIndex);
		return;
	}

	BYTE SendData[65535];
	PMSG_PRICE_INFO pMsg;
	PMSG_PRICE_ITEM_LIST pList;
	pMsg.h.c = 0xC2;
	pMsg.h.headcode = 0xFA;
	pMsg.subc = 0x96;
	int lOfs = 0;
	lOfs += sizeof(pMsg );

		pMsg.count = 0;
		pMsg.Type = 1;
		for(short i = 0 ; i < CHAOS_BOX_SIZE; ++i)
		{
			if(gObj[aIndex].pChaosBox[i].IsItem())
			{
				gObj[aIndex].pChaosBox[i].Value();
				pList.BuyPrice = gObj[aIndex].pChaosBox[i].m_BuyMoney;
				pList.SellPrice = gObj[aIndex].pChaosBox[i].m_SellMoney;
				pList.Pos = i;
				memcpy(&SendData[lOfs],&pList,sizeof(pList));
				lOfs += sizeof(pList);
				pMsg.count++;
			}
		}
		int size = lOfs + pMsg.count*sizeof(PMSG_PRICE_ITEM_LIST);
		pMsg.h.sizeL = SET_NUMBERL(size);
		pMsg.h.sizeH = SET_NUMBERH(size);
		memcpy(&SendData[0], &pMsg, sizeof(pMsg));
		IOCP.DataSend(aIndex,SendData,size);
	
}
void GameProtocol::GCPriceSend(int aIndex, BYTE type, SHOP_DATA *lpShopData)
{
	if(gObj[aIndex].Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red,"[ERROR] Index %d not USER", aIndex);
		return;
	}

	BYTE SendData[65535];
	PMSG_PRICE_INFO pMsg;
	PMSG_PRICE_ITEM_LIST pList;
	pMsg.h.c = 0xC2;
	pMsg.h.headcode = 0xFA;
	pMsg.subc = 0x95;
	int lOfs = 0;
	lOfs += sizeof(pMsg );

	if(type == 0) // shop
	{
		if (!lpShopData)
		{
			return;
		}

		pMsg.count = lpShopData->m_ShopData.ItemCount[gObj[aIndex].m_btShopTab];
		int size = lOfs + pMsg.count*sizeof(PMSG_PRICE_ITEM_LIST);
		pMsg.h.sizeL = SET_NUMBERL(size);
		pMsg.h.sizeH = SET_NUMBERH(size);
		pMsg.Type = 0;
		memcpy(SendData, &pMsg, sizeof(pMsg));

		for (int i = 0; i < 120; i++)
		{
			if (lpShopData->m_ShopData.m_item[gObj[aIndex].m_btShopTab][i].IsItem())
			{
				lpShopData->m_ShopData.m_item[gObj[aIndex].m_btShopTab][i].Value();
				pList.BuyPrice = lpShopData->m_ShopData.m_item[gObj[aIndex].m_btShopTab][i].m_BuyMoney;
				pList.SellPrice = lpShopData->m_ShopData.m_item[gObj[aIndex].m_btShopTab][i].m_SellMoney;
				pList.Pos = i;
				memcpy(&SendData[lOfs], &pList, sizeof(pList));
				lOfs += sizeof(pList);
			}
		}

		IOCP.DataSend(aIndex,SendData,size);
	}

	if (type == 1) // inventory
	{
		pMsg.count = 0;
		pMsg.Type = 1;

		for (int i = 0; i < INVENTORY_SIZE; ++i)
		{
			if (gObj[aIndex].pInventory[i].IsItem())
			{
				gObj[aIndex].pInventory[i].Value();
				pList.BuyPrice = gObj[aIndex].pInventory[i].m_BuyMoney;
				pList.SellPrice = gObj[aIndex].pInventory[i].m_SellMoney;
				pList.Pos = i;
				memcpy(&SendData[lOfs], &pList, sizeof(pList));
				lOfs += sizeof(pList);
				pMsg.count++;
			}
		}

		int size = lOfs + pMsg.count*sizeof(PMSG_PRICE_ITEM_LIST);
		pMsg.h.sizeL = SET_NUMBERL(size);
		pMsg.h.sizeH = SET_NUMBERH(size);
		memcpy(&SendData[0], &pMsg, sizeof(pMsg));
		IOCP.DataSend(aIndex, SendData, size);
	}
}

int GameProtocol::OnCGInviteDuel(LPPMSG_REQ_DUEL_INVITE lpMsg, int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		return ENEWPVP::E_NOT_DUEL_CSSERVER;
	}

	int nResponsor = MAKEWORD(lpMsg->NumberL, lpMsg->NumberH);
	
	LPOBJECTSTRUCT lpRequester = (LPOBJECTSTRUCT)&gObj[aIndex];

	if( !PacketCheckTime(aIndex) ) return ENEWPVP::E_LIMIT_PACKETTIME;
	if( nResponsor == aIndex )			return ENEWPVP::E_INVITE_MYSELF;
	if( g_ConfigRead.server.IsNonPvP() )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,97), aIndex, 1);
		return ENEWPVP::E_NON_PKSERVER;
	}
	if( gObj[aIndex].CloseType != -1 )	return ENEWPVP::E_CONNECTION_CLOSING;
	if( g_NewPVP.CheckPKPenalty(lpRequester) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,98), aIndex, 1);
		return ENEWPVP::E_NOT_DUEL_MURDERER;
	}
	if( !gObjIsConnectedEx(nResponsor) )
	{
		g_Log.Add("error: %s %d (%d)", __FILE__, __LINE__, nResponsor);
		return ENEWPVP::E_DISCONNECT;
	}
	LPOBJECTSTRUCT lpResponsor = (LPOBJECTSTRUCT)&gObj[nResponsor];
	if( g_NewPVP.CheckPKPenalty(lpResponsor) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,99), aIndex, 1);
		return ENEWPVP::E_NOT_DUEL_MURDERER;
	}

	char szDuelName[MAX_ACCOUNT_LEN+1] = {0};
	char szDuelName2[MAX_ACCOUNT_LEN+1] = {0};

	memcpy(szDuelName, lpResponsor->Name, MAX_ACCOUNT_LEN);
	szDuelName[MAX_ACCOUNT_LEN] = '\0';

	memcpy(szDuelName2, lpMsg->szName, MAX_ACCOUNT_LEN);
	szDuelName2[MAX_ACCOUNT_LEN] = '\0';

	if( strcmp(szDuelName, szDuelName2) != 0 )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,85), aIndex, 1);
		return ENEWPVP::E_FAILED_RESULT;
	}
	if( !IsDuelEnable(lpResponsor->m_Index) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,86), aIndex, 1);
		return ENEWPVP::E_FAILED_RESULT;
	}
	if( g_NewPVP.IsGuildWar(lpRequester) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,87), aIndex, 1);
		return ENEWPVP::E_GUILDWAR;
	}
	if( g_NewPVP.IsGuildWar(lpResponsor) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,88), aIndex, 1);
		return ENEWPVP::E_GUILDWAR;
	}
	if( g_NewPVP.IsSelfDefense(lpRequester) || g_NewPVP.IsSelfDefense(lpResponsor) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,108), aIndex, 1);
		return ENEWPVP::E_SELFDEFENSE;
	}
	if( CC_MAP_RANGE(lpRequester->MapNumber) || CC_MAP_RANGE(lpResponsor->MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,125), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( DS_MAP_RANGE(lpRequester->MapNumber) || DS_MAP_RANGE(lpResponsor->MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,100), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( BC_MAP_RANGE(lpRequester->MapNumber) || BC_MAP_RANGE(lpResponsor->MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,89), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( (IT_MAP_RANGE(lpRequester->MapNumber) || ITL_MAP_RANGE(lpRequester->MapNumber)) || (IT_MAP_RANGE(lpResponsor->MapNumber) || ITL_MAP_RANGE(lpResponsor->MapNumber)) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,300), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( DG_MAP_RANGE(lpRequester->MapNumber) || DG_MAP_RANGE(lpResponsor->MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,301), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( IMPERIAL_MAP_RANGE(lpRequester->MapNumber) || IMPERIAL_MAP_RANGE(lpResponsor->MapNumber) )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,302), aIndex, 1);
		return ENEWPVP::E_INVALID_MAP;
	}
	if( lpRequester->m_IfState.use > 0 )
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,90), aIndex, 1);
		return ENEWPVP::E_FAILED_RESULT;
	}
	if( lpResponsor->m_IfState.use > 0 )
	{
		GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,91), lpResponsor->Name);
		return ENEWPVP::E_FAILED_RESULT;
	}
	int nRet = g_NewPVP.Reserve(*lpRequester, *lpResponsor);
	if( nRet != ENEWPVP::E_NO_ERROR )
	{
		switch( nRet )
		{
		case ENEWPVP::E_ALREADY_DUELRESERVED:
			GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,93), lpResponsor->Name);
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,84), aIndex, 1);
			break;
		case ENEWPVP::E_ALREADY_DUELLING:
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,83), aIndex, 1);
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,84), aIndex, 1);
			break;
		case ENEWPVP::E_ALREADY_DUELREQUESTED_1:
			GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,92), lpResponsor->Name);
			break;
		case ENEWPVP::E_ALREADY_DUELRESERVED_1:			
			GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,93), lpResponsor->Name);
			break;
		case ENEWPVP::E_ALREADY_DUELLING_1:
			GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,94), lpResponsor->Name);
			break;
		}
		return nRet;
	}
	
	GCServerMsgStringSendEx(aIndex, 1, Lang.GetText(gObj[aIndex].m_iLangID,95), lpResponsor->Name);
	g_Log.Add("[NewPVP] [%s][%s] Requested to Start Duel to [%s][%s]", lpRequester->AccountID, lpRequester->Name, lpResponsor->AccountID, lpResponsor->Name);
	return ENEWPVP::E_NO_ERROR;
}

int GameProtocol::OnCGAnswerDuel(LPPMSG_ANS_DUEL_ANSWER lpMsg, int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		return ENEWPVP::E_NOT_DUEL_CSSERVER;
	}

	LPOBJECTSTRUCT lpRequester = NULL;
	LPOBJECTSTRUCT lpResponsor = (LPOBJECTSTRUCT)&gObj[aIndex];
	int nRequester = MAKEWORD(lpMsg->NumberL, lpMsg->NumberH);

	if( !gObjIsConnectedEx(nRequester) )	return ENEWPVP::E_DISCONNECT;
	lpRequester = (LPOBJECTSTRUCT)&gObj[nRequester];

	PMSG_ANS_DUEL_INVITE res = {0};
	res.h.c = 0xC1;
	res.h.size = sizeof(PMSG_ANS_DUEL_INVITE);
	res.h.headcode = 0xAA;
	res.h.subcode = 0x01;	
	memcpy(res.szName, lpResponsor->Name, MAX_ACCOUNT_LEN);
	if( lpResponsor->CloseType != -1 )
	{
		g_NewPVP.Cancel(*lpRequester, *lpResponsor, FALSE);
		res.nResult = ENEWPVP::E_CONNECTION_CLOSING;
		IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
		return ENEWPVP::E_CONNECTION_CLOSING;
	}
	if( !lpMsg->bDuelOK )
	{
		g_NewPVP.Cancel(*lpRequester, *lpResponsor, FALSE);
		res.nResult = ENEWPVP::E_REFUSE_INVATE;
		IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
		return ENEWPVP::E_REFUSE_INVATE;
	}
	if( BC_MAP_RANGE(lpRequester->MapNumber) ||
		CC_MAP_RANGE(lpRequester->MapNumber) ||
		DS_MAP_RANGE(lpRequester->MapNumber) ||
		(IT_MAP_RANGE(lpRequester->MapNumber) || ITL_MAP_RANGE(lpRequester->MapNumber)) ||
		DG_MAP_RANGE(lpRequester->MapNumber) ||
		IMPERIAL_MAP_RANGE(lpRequester->MapNumber) ||
		lpRequester->MapNumber == MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		g_NewPVP.Cancel(*lpRequester, *lpResponsor, FALSE);
		GCServerMsgStringSend(Lang.GetText(lpResponsor->m_iLangID,125), lpResponsor->m_Index, 1);
		GCServerMsgStringSend(Lang.GetText(lpRequester->m_iLangID,125), lpRequester->m_Index, 1);
		res.nResult = ENEWPVP::E_INVALID_MAP;
		IOCP.DataSend(lpResponsor->m_Index, (LPBYTE)&res, res.h.size);
		IOCP.DataSend(lpRequester->m_Index, (LPBYTE)&res, res.h.size);
		return ENEWPVP::E_INVALID_MAP;
	}
	int nRet = g_NewPVP.Join(*lpRequester, *lpResponsor);
	if( nRet != ENEWPVP::E_NO_ERROR )
	{
		switch( nRet )
		{
		case ENEWPVP::E_ALREADY_DUELRESERVED_1:
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,96), aIndex, 1);
			break;
		case ENEWPVP::E_ALREADY_DUELLING_1:
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,83), aIndex, 1);
			GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,84), aIndex, 1);
			break;
		}
		res.nResult = nRet;
		IOCP.DataSend(lpRequester->m_Index, (LPBYTE)&res, res.h.size);
		IOCP.DataSend(lpResponsor->m_Index, (LPBYTE)&res, res.h.size);
		g_NewPVP.Cancel(*lpRequester, *lpResponsor, FALSE);
		return nRet;
	}
	return ENEWPVP::E_NO_ERROR;
}

int GameProtocol::OnCGLeaveDuel(LPPMSG_REQ_DUEL_EXIT lpMsg, int aIndex)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_CASTLE)
	{
		return ENEWPVP::E_NOT_DUEL_CSSERVER;
	}

	if( gObj[aIndex].CloseType != -1 )	return ENEWPVP::E_DISCONNECT;
	int nRet = g_NewPVP.Leave(gObj[aIndex]);
	if( nRet != ENEWPVP::E_NO_ERROR )	return nRet;
	return ENEWPVP::E_NO_ERROR;
}

int GameProtocol::OnDuelChannelJoin(LPPMSG_REQ_DUEL_JOINCNANNEL lpMsg, int aIndex)
{
	if( gObj[aIndex].CloseType != -1 )	return ENEWPVP::E_DISCONNECT;
	int nRet = g_NewPVP.JoinChannel(lpMsg->nChannelId, gObj[aIndex]);
	if( nRet != ENEWPVP::E_NO_ERROR )	return nRet;
	return ENEWPVP::E_NO_ERROR;
}

int GameProtocol::OnDuelChannelLeave(LPPMSG_REQ_DUEL_LEAVECNANNEL lpMsg, int aIndex)
{
	if( gObj[aIndex].CloseType != -1 )	return ENEWPVP::E_DISCONNECT;
	int nRet = g_NewPVP.LeaveChannel(lpMsg->nChannelId, gObj[aIndex]);
	if( nRet != ENEWPVP::E_NO_ERROR )	return nRet;
	return ENEWPVP::E_NO_ERROR;
}

void GameProtocol::CGReqRegGensMember(_tagPMSG_REQ_REG_GENS_MEMBER *lpMsg, int iIndex)
{
	unsigned char bRet;

	LPOBJ lpObj = &gObj[iIndex];

	_GUILD_INFO_STRUCT *lpGuildInfo = gObj[iIndex].m_PlayerData->lpGuild;

	if (!ObjectMaxRange(iIndex)) return;

	if (gObjIsConnectedGP(iIndex))
	{
		_tagPMSG_ANS_REG_GENS_MEMBER_EXDB pMsg;	

		pMsg.bInfluence = lpMsg->bResult;

		//[GensSystem] [%s][%s] Gens Request - Join [%s]
		if (!g_GensSystem.GetGensInfluence(lpObj))
		{
			pMsg.bResult = 0; bRet = 1; 
		}
		
		//GensSystem] [%s][%s] Gens Joining Failed to Gens be Same : [%s]
		if (g_GensSystem.GetGensInfluence(lpObj) > 0)
		{
			pMsg.bResult = 1; bRet = 0;
		}

		//[GensSystem] [%s][%s] Gens Joining Failed to Below Gens leaving Time
		//if (g_GensAbusingResetTime < 60)
		//{
		//	pMsg.bResult = 2; bRet = 1;
		//}

		//[GensSystem] [%s][%s] Gens Joining Failed to Below 50Lv
		if (lpObj->Level < 50)
		{
			pMsg.bResult = 3; bRet = 0;
		}

		//[GensSystem] [%s][%s] Gens Joining Failed to Gens be Different Guild Leader [%s]
		if (lpObj->m_PlayerData->GuildStatus >= 0)
		{
			pMsg.bResult = 4; bRet = 0;
		}

		//[GensSystem] [%s][%s] Gens Joining Failed to Not Register Guild Leader GuildName [%s]
		if (lpObj->m_PlayerData->GuildStatus == GUILD_MASTER)
		{
			pMsg.bResult = 5; bRet = 0;
		}

		//[GensSystem] [%s][%s] Gens Joining Failed to Already Partymember
		if (lpObj->PartyNumber >= 0)
		{
			pMsg.bResult = 6; bRet = 0; 
		}

		//[GensSystem] [%s][%s] Gens Joining Failed to Union GuildMaster
		if (lpGuildInfo != NULL && lpGuildInfo->iGuildUnion)
		{
			pMsg.bResult = 7; bRet = 0;
		}

		if (lpObj->m_PlayerData->m_bUsePartyMatching)
		{
			pMsg.bResult = 8; bRet = 0;
		}

		if (bRet)
		{
			g_GensSystem.ReqRegGensMember(lpObj, lpMsg->bResult);
		}
		else
		{
			pMsg.bIndexH = SET_NUMBERH(iIndex);
			pMsg.bIndexL = SET_NUMBERL(iIndex);
			DGAnsRegGensMember((_tagPMSG_ANS_REG_GENS_MEMBER_EXDB*)&pMsg);
		}
	}
}

//-> Completed
void GameProtocol::CGReqSecedeGensMember(_tagPMSG_REQ_SEGEDE_GENS_MEMBER *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
		return;

	LPOBJ lpObj = &gObj[iIndex];

	unsigned char bRet = 1;

	if (gObjIsConnectedGP(iIndex))
	{
		_tagPMSG_ANS_SECEDE_GENS_MEMBER_EXDB pMsg;	

		if (!g_GensSystem.IsInfluenceNPC(lpObj))
		{
			pMsg.bResult = 3; bRet = 0;
		}

		else if (lpObj->m_PlayerData->GuildStatus == GUILD_MASTER)
		{
			pMsg.bResult = 2; bRet = 0;
		}

		//[GensSystem] [%s][%s] Gens Leaving Failed to Not Register Gens
		else if (!g_GensSystem.GetGensInfluence(lpObj))
		{
			pMsg.bResult = 1; bRet = 0;
		}

		else if (lpObj->m_PlayerData->m_bUsePartyMatching)
		{
			pMsg.bResult = 4; bRet = 0;
		}

		else
		{
			pMsg.bResult = 0; bRet = 1;
		}

		if (bRet)
		{
			g_GensSystem.ReqSecedeGensMember(lpObj);
		}

		else
		{
			pMsg.bIndexH = SET_NUMBERH(iIndex); 
			pMsg.bIndexL = SET_NUMBERL(iIndex);
			DGAnsSecedeGensMember((_tagPMSG_ANS_SECEDE_GENS_MEMBER_EXDB*)&pMsg);
		}
	}
}

//-> Completed
void GameProtocol::CGReqGensReward(_tagPMSG_GENS_REWARD_CODE *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
		return;

	unsigned char bRet = 0; //Not Used

	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnectedGP(iIndex))
	{
		g_GensSystem.ReqExDBGensRewardCheck(lpObj, lpMsg->bReward);
	}
}

//-> Completed
void GameProtocol::CGReqGensMemberInfo(_tagPMSG_REQ_GENS_INFO *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex)) return;

	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnectedGP(iIndex))
	{
		if (g_GensSystem.IsRegGensInfluence(lpObj))
		{
			g_GensSystem.ReqExDBGensInfo(lpObj);
		}
	}
}
void GameProtocol::CGInventoryEquipment(_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM *lpMsg, int iIndex)
{
	if ( ObjectMaxRange(iIndex) == FALSE )
	{
		return;
	}

	if ( gObj[iIndex].Type != OBJ_USER )
	{
		return;
	}

	if (!gObjIsConnected(iIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	_tagPMSG_ANS_INVENTORY_EQUIPMENT_ITEM pMsg = {0};

	pMsg.btResult = 0;
	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x20, sizeof(pMsg));

	pMsg.btItemPos = lpMsg->btItemPos;

	if ( lpMsg->btItemPos >= INVENTORY_SIZE )
	{
		return;
	}

	CItem * lpItem = &lpObj->pInventory[lpMsg->btItemPos];

	// dump 140607FF0: a broken or expired guardian mount is taken off
	if ( GetItemKindB(lpItem->m_Type) == ITEM_KIND_B_RIDE_PET &&
		(lpItem->m_Durability == 0.0f || (lpItem->IsPeriodItem() == TRUE && lpItem->IsPeriodItemExpire() == TRUE)) )
	{
		lpItem->m_JewelOfHarmonyOption = 0;
		lpObj->m_wInvenPet = -1;
		lpObj->m_btGuardianPetPos = 0;
		pMsg.btResult = -1;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (!IsInvenPet(lpItem->m_Type) && GetItemKindB(lpItem->m_Type) != ITEM_KIND_B_RIDE_PET &&
		lpItem->m_Durability == 0.0)
	{
		pMsg.btResult = -1;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if ( GetItemKindB(lpItem->m_Type) == ITEM_KIND_B_RIDE_PET )
	{
		this->CGInventoryEquipmentGuardian(lpMsg, pMsg, lpObj);
		return;
	}

	switch ( gObjGetSpiritPetType(lpItem->m_Type) )
	{
		case SPIRIT_PET_DARK_RAVEN:
		case SPIRIT_PET_FIRE_DIVINE_SPIRIT:
		case SPIRIT_PET_ICE_DIVINE_SPIRIT:
		case SPIRIT_PET_HOLY_DIVINE_SPIRIT:
		case SPIRIT_PET_BOUND_FIRE_DIVINE_SPIRIT:
			this->CGInventoryEquipmentDarkSpirit(lpMsg, pMsg, lpObj);
			return;
	}

	if ( GetItemKindA(lpItem->m_Type) == ITEM_KIND_A_FLAG )
	{
		this->CGInventoryEquipmentFlag(lpMsg, pMsg, lpObj);
		return;
	}

	switch ( lpObj->pInventory[lpMsg->btItemPos].m_Type )
	{
		case ITEMGET(13,100):	// dump 1406082FF..1406083E2: (13,100), (13,128), (13,129), (20,200..202)
		case ITEMGET(13,128):
		case ITEMGET(13,129):
		case ITEMGET(20,200):
		case ITEMGET(20,201):
		case ITEMGET(20,202):
			if (lpObj->m_PlayerData->m_btSculptPos == 0)
			{
				if (lpMsg->btValue == (BYTE)-2 && lpObj->pInventory[lpMsg->btItemPos].m_Durability == 255.0)
				{
					lpObj->m_PlayerData->m_btSculptPos = lpMsg->btItemPos;
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 254.0;
					pMsg.btResult = -2;
				}

				goto DEF_SWITCH;
			}

			if (lpObj->m_PlayerData->m_btSculptPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btSculptPos >= MAIN_INVENTORY_SIZE)
			{
				goto DEF_SWITCH;
			}

			if (lpMsg->btValue == (BYTE)-1 && lpObj->m_PlayerData->m_btSculptPos == lpMsg->btItemPos)
			{
				if (lpObj->pInventory[lpMsg->btItemPos].m_Durability == 254.0)
				{
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 255.0;
					pMsg.btResult = -1;
				}

				goto DEF_SWITCH;
			}

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,548), iIndex, 1);	// dump 140607FF0: no answer packet after it
			break;
		case ITEMGET(13,101):	// dump 1406085FA..14060873B: (13,101), (13,130..133), (20,203..205)
		case ITEMGET(13,130):
		case ITEMGET(13,131):
		case ITEMGET(13,132):
		case ITEMGET(13,133):
		case ITEMGET(20,203):
		case ITEMGET(20,204):
		case ITEMGET(20,205):
			if (lpObj->m_PlayerData->m_btCharmPos == 0)
			{
				if (lpMsg->btValue == (BYTE)-2 && lpObj->pInventory[lpMsg->btItemPos].m_Durability == 255.0)
				{
					lpObj->m_PlayerData->m_btCharmPos = lpMsg->btItemPos;
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 254.0;
					pMsg.btResult = -2;
				}

				goto DEF_SWITCH;
			}

			if (lpObj->m_PlayerData->m_btCharmPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btCharmPos >= MAIN_INVENTORY_SIZE)
			{
				goto DEF_SWITCH;
			}

			if (lpMsg->btValue == (BYTE)-1 && lpObj->m_PlayerData->m_btCharmPos == lpMsg->btItemPos)
			{
				if (lpObj->pInventory[lpMsg->btItemPos].m_Durability == 254.0)
				{
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 255.0;
					pMsg.btResult = -1;
				}

				goto DEF_SWITCH;
			}

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,548), iIndex, 1);	// dump 140607FF0: no answer packet after it
			break;
		case ITEMGET(13,102):	// dump 14060894D..1406089D2: (13,102), (13,134), (20,206), (20,207)
		case ITEMGET(13,134):
		case ITEMGET(20,206):
		case ITEMGET(20,207):
			if (lpObj->m_PlayerData->m_btArtifactPos == 0)
			{
				if (lpMsg->btValue == (BYTE)-2 && lpObj->pInventory[lpMsg->btItemPos].m_Durability == 255.0)
				{
					lpObj->m_PlayerData->m_btArtifactPos = lpMsg->btItemPos;
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 254.0;
					pMsg.btResult = -2;
				}

				goto DEF_SWITCH;
			}

			if (lpObj->m_PlayerData->m_btArtifactPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btArtifactPos >= MAIN_INVENTORY_SIZE)
			{
				goto DEF_SWITCH;
			}

			if (lpMsg->btValue == (BYTE)-1 && lpObj->m_PlayerData->m_btArtifactPos == lpMsg->btItemPos)
			{
				if (lpObj->pInventory[lpMsg->btItemPos].m_Durability == 254.0)
				{
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 255.0;
					pMsg.btResult = -1;
				}

				goto DEF_SWITCH;
			}

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,548), iIndex, 1);	// dump 140607FF0: no answer packet after it
			break;
		case ITEMGET(13,177):	// dump 140608BE4..140608CC7: (13,177..179), (20,208..210)
		case ITEMGET(13,178):
		case ITEMGET(13,179):
		case ITEMGET(20,208):
		case ITEMGET(20,209):
		case ITEMGET(20,210):
			if (lpObj->m_PlayerData->m_btExpUpCharmPos == 0)
			{
				if (lpMsg->btValue == (BYTE)-2 && lpObj->pInventory[lpMsg->btItemPos].m_Durability == 255.0)
				{
					lpObj->m_PlayerData->m_btExpUpCharmPos = lpMsg->btItemPos;
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 254.0;
					pMsg.btResult = -2;
				}

				goto DEF_SWITCH;
			}

			if (lpObj->m_PlayerData->m_btExpUpCharmPos < INVETORY_WEAR_SIZE || lpObj->m_PlayerData->m_btExpUpCharmPos >= MAIN_INVENTORY_SIZE)
			{
				goto DEF_SWITCH;
			}

			if (lpMsg->btValue == (BYTE)-1 && lpObj->m_PlayerData->m_btExpUpCharmPos == lpMsg->btItemPos)
			{
				if (lpObj->pInventory[lpMsg->btItemPos].m_Durability == 254.0)
				{
					lpObj->pInventory[lpMsg->btItemPos].m_Durability = 255.0;
					pMsg.btResult = -1;
				}

				goto DEF_SWITCH;
			}

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,548), iIndex, 1);	// dump 140607FF0: no answer packet after it
			break;
		case ITEMGET(13,2):
		case ITEMGET(13,3):
		case ITEMGET(13,4):
		case ITEMGET(20,247):	// Divine Horse (dump 140607FF0: with the Dark Horse)
		case ITEMGET(13,37):
		{
			// dump 140607FF0: the Dark Horse (13,4) / Divine Horse (20,247) have their own branch ([DarkHorse] logs, obj+4069,
			// 140609B48..140609E25) and the other ride pets theirs ([CRenewal], obj+4065); here both share m_btInvenPetPos and
			// gObjSetDarkHorsePos mirrors a ridden horse into m_btDarkHorsePos
			bool bDarkHorse = lpObj->pInventory[lpMsg->btItemPos].m_Type == ITEMGET(13,4) || lpObj->pInventory[lpMsg->btItemPos].m_Type == ITEMGET(20,247);
			const char * szPetLog = bDarkHorse ? "DarkHorse" : "CRenewal";

			if (lpObj->m_btInvenPetPos != 0)
			{
				if (lpObj->m_btInvenPetPos >= INVETORY_WEAR_SIZE && lpObj->m_btInvenPetPos < MAIN_INVENTORY_SIZE)
				{
					if (lpMsg->btValue != (BYTE)-1 || lpObj->m_btInvenPetPos != lpMsg->btItemPos)
					{
						// dump 140609974: 0xFD on the ridden pet takes it off to ride another one
						if (lpMsg->btValue != (BYTE)-3 || lpObj->m_btInvenPetPos != lpMsg->btItemPos)
						{
							this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
							return;
						}

						if (lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption == 1)
						{
							g_Log.Add("[%s][InvenPet][ReqChangePet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Success] Take Off InvenPet to Change Other InvenPet.",
								szPetLog, lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpMsg->btItemPos].m_Type, lpMsg->btItemPos, lpObj->MapNumber);

							lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption = 0;
							lpObj->m_wInvenPet = -1;
							pMsg.btResult = -1;
							lpObj->pInventory[lpMsg->btItemPos].m_IsValidItem = false;	// dump 140609AED: CItem+220
						}

						goto INVENPET_END;
					}

					g_Log.Add("[%s][InvenPet][ReqTakeOffPet][%s][%s]", szPetLog, lpObj->AccountID, lpObj->Name);

					if (gObjUseInvenPetCheck(lpObj, &lpObj->pInventory[lpMsg->btItemPos], 0) == FALSE)
					{
						g_Log.Add("[%s][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Fail] Cannot Take Off InvenPet.",
							szPetLog, lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpMsg->btItemPos].m_Type, lpMsg->btItemPos, lpObj->MapNumber);

						this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,616), iIndex, 1);
						return;
					}

					if (lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption == 1)
					{
						g_Log.Add("[%s][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Success] Take Off InvenPet.",
							szPetLog, lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpMsg->btItemPos].m_Type, lpMsg->btItemPos, lpObj->MapNumber);

						lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption = 0;
						lpObj->m_wInvenPet = -1;
						pMsg.btResult = -1;
						lpObj->pInventory[lpMsg->btItemPos].m_IsValidItem = false;	// dump 14060995B ([CRenewal]) / [DarkHorse] take off: CItem+220
					}
				}
			}

			else if (lpMsg->btValue == (BYTE)-2)
			{
				g_Log.Add("[%s][InvenPet][ReqRidePet][%s][%s]", szPetLog, lpObj->AccountID, lpObj->Name);

				if ((lpObj->m_wInvenPet != (WORD)-1 && GetItemKindB(lpObj->m_wInvenPet) != ITEM_KIND_B_RIDE_PET) || lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption == 1)
				{
					g_Log.Add("[%s][InvenPet][ReqRidePet][%s][%s] [Fail] Already Ride InvenPet",
						szPetLog, lpObj->AccountID, lpObj->Name);

					this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
					return;
				}

				// dump 14060946C..140609489: no ride pet together with a guardian (obj+4070) unless PetSettings.ini
				// UseMountWithGuardian; the [DarkHorse] branch (140609B48..140609DD4) has no such check
				if (bDarkHorse == false && g_ConfigRead.pet.UseMountWithGuardian == false && lpObj->m_btGuardianPetPos != 0)
				{
					g_Log.Add("[%s][InvenPet][ReqRidePet][%s][%s] [Fail] Already Ride InvenPet",
						szPetLog, lpObj->AccountID, lpObj->Name);

					this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
					return;
				}

				if (gObjUseInvenPetCheck(lpObj, &lpObj->pInventory[lpMsg->btItemPos], 1) == FALSE)
				{
					g_Log.Add("[%s][InvenPet][ReqRidePet][%s][%s] Map:[%d] [Fail] Cannot Ride InvenPet",
						szPetLog, lpObj->AccountID, lpObj->Name, lpObj->MapNumber);

					this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,617), iIndex, 1);
					return;
				}

				lpObj->m_btInvenPetPos = lpMsg->btItemPos;
				lpObj->pInventory[lpMsg->btItemPos].m_JewelOfHarmonyOption = 1;
				pMsg.btResult = (BYTE)-2;
				lpObj->pInventory[lpMsg->btItemPos].m_IsValidItem = true;	// dump 14060963F: CItem+220

				g_Log.Add("[%s][InvenPet][ReqRidePet][%s][%s] PetIndex:[%d], Pos:[%d], Map:[%d]  [Success] Ride InvenPet",
					szPetLog, lpObj->AccountID, lpObj->Name, lpObj->pInventory[lpMsg->btItemPos].m_Type, lpMsg->btItemPos, lpObj->MapNumber);
			}

INVENPET_END:
			gObjSetDarkHorsePos(lpObj);
			gObjMakePreviewCharSet(iIndex);
			this->GCEquipmentChange(iIndex, lpMsg->btItemPos);
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
			break;
		}
		default:
			if (g_UseItemSystem.IsUseItem(lpObj->pInventory[lpMsg->btItemPos].m_Type) == true)	// Plugins\UseInventoryItem.xml (dump 1402E97C0)
			{
				pMsg.btResult = g_UseItemSystem.Toggle(lpObj, lpMsg->btItemPos, lpMsg->btValue);
			}
DEF_SWITCH:
			gObjCalCharacter.CalcCharacter(iIndex);
			g_ExtendedOptionSystem.ApplyItemBuffs(lpObj);	// dump 1400A7380
			g_StaticOptionSystem.ApplyItemBuffs(lpObj);	// dump 140340450
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
			break;
	}
}

// dump 140607FF0 (CGInventoryEquipment): guardian mounts (ItemList KindB 79) in obj+4070
void GameProtocol::CGInventoryEquipmentGuardian(_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM * lpMsg, _tagPMSG_ANS_INVENTORY_EQUIPMENT_ITEM & pMsg, LPOBJ lpObj)
{
	int iIndex = lpObj->m_Index;
	CItem * lpItem = &lpObj->pInventory[lpMsg->btItemPos];

	if ( lpObj->m_btGuardianPetPos != 0 )
	{
		if ( lpObj->m_btGuardianPetPos >= INVETORY_WEAR_SIZE && lpObj->m_btGuardianPetPos < MAIN_INVENTORY_SIZE )
		{
			// 0xFF take off, 0xFD take off to change to another pet
			if ( (lpMsg->btValue != (BYTE)-1 && lpMsg->btValue != (BYTE)-3) || lpObj->m_btGuardianPetPos != lpMsg->btItemPos )
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
				return;
			}

			if ( lpMsg->btValue == (BYTE)-1 )
			{
				g_Log.Add("[GuardianPet][InvenPet][ReqTakeOffPet][%s][%s]", lpObj->AccountID, lpObj->Name);

				if ( gObjUseInvenPetCheck(lpObj, lpItem, 0) == FALSE )
				{
					g_Log.Add("[GuardianPet][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Fail] Cannot Take Off InvenPet.",
						lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);

					this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,616), iIndex, 1);
					return;
				}

				if ( lpItem->m_JewelOfHarmonyOption == 1 )
				{
					g_Log.Add("[GuardianPet][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Success] Take Off InvenPet.",
						lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);

					lpItem->m_JewelOfHarmonyOption = 0;
					lpObj->m_wInvenPet = -1;
					pMsg.btResult = -1;
					lpItem->m_IsValidItem = false;	// dump 14060AF33: CItem+220
				}
			}
			else if ( lpItem->m_JewelOfHarmonyOption == 1 )	// dump 14060AF4C: 0xFD, no take off check
			{
				g_Log.Add("[GuardianPet][InvenPet][ReqChangePet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Success] Take Off InvenPet to Change Other InvenPet.",
					lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);

				lpItem->m_JewelOfHarmonyOption = 0;
				lpObj->m_wInvenPet = -1;
				pMsg.btResult = -1;
				lpItem->m_IsValidItem = false;	// dump 14060B0CB: CItem+220
			}
		}
	}
	else if ( lpMsg->btValue == (BYTE)-2 )
	{
		g_Log.Add("[GuardianPet][InvenPet][ReqRidePet][%s][%s]", lpObj->AccountID, lpObj->Name);

		// dump 14060A97B..14060A996: refused while a ride pet rides (obj+4065) unless PetSettings.ini UseMountWithGuardian; a
		// ridden Dark Horse / Divine Horse is in obj+4069 there and does not count (m_btDarkHorsePos mirrors it here)
		bool bRidePet = lpObj->m_btInvenPetPos != 0 && lpObj->m_btDarkHorsePos != lpObj->m_btInvenPetPos;

		if ( (g_ConfigRead.pet.UseMountWithGuardian == false && bRidePet == true) || lpItem->m_JewelOfHarmonyOption != 0 )
		{
			g_Log.Add("[GuardianPet][InvenPet][ReqRidePet][%s][%s] [Fail] Already Ride InvenPet", lpObj->AccountID, lpObj->Name);
			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
			return;
		}

		if ( gObjUseInvenPetCheck(lpObj, lpItem, 1) == FALSE )
		{
			g_Log.Add("[GuardianPet][InvenPet][ReqRidePet][%s][%s] Map:[%d] [Fail] Cannot Ride InvenPet",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber);

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,617), iIndex, 1);
			return;
		}

		lpObj->m_btGuardianPetPos = lpMsg->btItemPos;
		lpItem->m_JewelOfHarmonyOption = 1;
		pMsg.btResult = (BYTE)-2;
		lpItem->m_IsValidItem = true;	// dump 14060AC11: CItem+220

		g_Log.Add("[GuardianPet][InvenPet][ReqRidePet][%s][%s] PetIndex:[%d], Pos:[%d], Map:[%d]  [Success] Ride InvenPet",
			lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);
	}

	gObjMakePreviewCharSet(iIndex);
	this->GCEquipmentChange(iIndex, lpMsg->btItemPos);
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// Equipped flag (ItemKindA 22) in PlayerData+85272, drawn through CharSet[22].
// S22: the dump (CGInventoryEquipment 140607FF0) jumps into virtualized code (1447C87D3) for ItemKindA 22;
// the flag is toggled like the sculpts / charms (254 = equipped, 255 = off), which is what gObjInventoryEquipment 14066C340 checks
void GameProtocol::CGInventoryEquipmentFlag(_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM * lpMsg, _tagPMSG_ANS_INVENTORY_EQUIPMENT_ITEM & pMsg, LPOBJ lpObj)
{
	int iIndex = lpObj->m_Index;
	CItem * lpItem = &lpObj->pInventory[lpMsg->btItemPos];
	short sFlagPos = lpObj->m_PlayerData->m_sEquipFlagPos;

	if ( sFlagPos >= INVETORY_WEAR_SIZE && sFlagPos < MAIN_INVENTORY_SIZE && lpObj->pInventory[sFlagPos].IsItem() == TRUE &&
		lpObj->pInventory[sFlagPos].m_Durability == 254.0f )
	{
		if ( lpMsg->btValue != (BYTE)-1 || sFlagPos != lpMsg->btItemPos )
		{
			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,548), iIndex, 1);
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
			return;
		}

		lpItem->m_Durability = 255.0f;	// the position is cleared by gObjInventoryEquipment
		pMsg.btResult = -1;
	}
	else if ( lpMsg->btValue == (BYTE)-2 && lpItem->m_Durability == 255.0f )
	{
		lpObj->m_PlayerData->m_sEquipFlagPos = lpMsg->btItemPos;
		lpItem->m_Durability = 254.0f;
		pMsg.btResult = -2;
	}

	gObjCalCharacter.CalcCharacter(iIndex);
	g_ExtendedOptionSystem.ApplyItemBuffs(lpObj);	// dump 1400A7380
	gObjMakePreviewCharSet(iIndex);
	this->GCEquipmentChange(iIndex, lpMsg->btItemPos);
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 140607FF0 (CGInventoryEquipment): Dark Raven / divine spirits in obj+4068
void GameProtocol::CGInventoryEquipmentDarkSpirit(_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM * lpMsg, _tagPMSG_ANS_INVENTORY_EQUIPMENT_ITEM & pMsg, LPOBJ lpObj)
{
	int iIndex = lpObj->m_Index;
	CItem * lpItem = &lpObj->pInventory[lpMsg->btItemPos];

	if ( lpObj->m_btDarkSpiritPos != 0 )
	{
		if ( lpObj->m_btDarkSpiritPos >= INVETORY_WEAR_SIZE && lpObj->m_btDarkSpiritPos < MAIN_INVENTORY_SIZE )
		{
			if ( lpObj->m_btDarkSpiritPos != lpMsg->btItemPos )
			{
				this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
				return;
			}

			g_Log.Add("[DarkSpirit][InvenPet][ReqTakeOffPet][%s][%s]", lpObj->AccountID, lpObj->Name);

			if ( gObjUseInvenPetCheck(lpObj, lpItem, 0) == FALSE )
			{
				g_Log.Add("[DarkSpirit][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Fail] Cannot Take Off InvenPet.",
					lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);

				this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,616), iIndex, 1);
				return;
			}

			if ( lpItem->m_JewelOfHarmonyOption == 1 )
			{
				g_Log.Add("[DarkSpirit][InvenPet][ReqTakeOffPet][%s][%s] PetIndex:[%d],Pos:[%d], Map:[%d] [Success] Take Off InvenPet.",
					lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);

				lpItem->m_JewelOfHarmonyOption = 0;
				pMsg.btResult = -1;
				lpItem->m_IsValidItem = false;	// dump 14060A8CA: CItem+220
			}
		}
	}
	else if ( lpMsg->btValue == (BYTE)-2 )
	{
		g_Log.Add("[DarkSpirit][InvenPet][%s][%s]", lpObj->AccountID, lpObj->Name);

		if ( lpItem->m_JewelOfHarmonyOption != 0 )
		{
			g_Log.Add("[DarkSpirit][InvenPet][ReqDarkSpirit][%s][%s] [Fail] Already Ride InvenPet", lpObj->AccountID, lpObj->Name);
			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,615), iIndex, 1);
			return;
		}

		if ( gObjUseInvenPetCheck(lpObj, lpItem, 1) == FALSE )
		{
			g_Log.Add("[DarkSpirit][InvenPet][ReqDarkSpirit][%s][%s] Map:[%d] [Fail] Cannot Ride InvenPet",
				lpObj->AccountID, lpObj->Name, lpObj->MapNumber);

			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,617), iIndex, 1);
			return;
		}

		lpObj->m_btDarkSpiritPos = lpMsg->btItemPos;
		lpItem->m_JewelOfHarmonyOption = 1;
		pMsg.btResult = (BYTE)-2;
		lpItem->m_IsValidItem = true;	// dump 14060A57B: CItem+220

		g_Log.Add("[DarkSpirit][InvenPet][ReqDarkSpirit][%s][%s] PetIndex:[%d], Pos:[%d], Map:[%d]  [Success] Ride InvenPet",
			lpObj->AccountID, lpObj->Name, lpItem->m_Type, lpMsg->btItemPos, lpObj->MapNumber);
	}

	gObjMakePreviewCharSet(iIndex);
	this->GCEquipmentChange(iIndex, lpMsg->btItemPos);
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGReqUseTransformationRing(PMSG_REQ_USETRANSFORMATIONRING * lpMsg, int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false )
	{
		return;
	}

	if ( gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	// S22: not in Chaos Castle (18..23, 53)
	if ( (gObj[aIndex].MapNumber >= MAP_INDEX_CHAOSCASTLE1 && gObj[aIndex].MapNumber <= MAP_INDEX_CHAOSCASTLE6) || gObj[aIndex].MapNumber == MAP_INDEX_CHAOSCASTLE7 )
	{
		return;
	}

	if (lpMsg->btState == 1)
	{
		if (IsTransformCharacterSkin(gObj[aIndex].m_Change) == TRUE)
		{
			gObj[aIndex].m_PlayerData->m_EnableUseChangeSkin = 0;
		}
	}

	else
	{
		gObj[aIndex].m_PlayerData->m_EnableUseChangeSkin = 1;
	}

	PMSG_MOVE pMove;	// dump 14060B2BB: C1 0D 55, the current position

	pMove.h.c = 0xC1;
	pMove.h.headcode = C2S_MOVE;
	pMove.h.size = sizeof(pMove);
	pMove.X = gObj[aIndex].X;
	pMove.Y = gObj[aIndex].Y;

	PMoveProc(&pMove, aIndex);
	gObjViewportListProtocolCreate(&gObj[aIndex]);
}

void GameProtocol::GCSendAttackSpeed(int aIndex)
{
	PMSG_ATTACKSPEEDSEND pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, S2C_PENTAGRAM_ATTACK_SPEED, sizeof(pMsg));

	pMsg.AttackSpeed = gObj[aIndex].m_AttackSpeed;
	pMsg.MagicSpeed = gObj[aIndex].m_MagicSpeed;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

	if ( gObj[aIndex].Type == OBJ_USER )	// dump 14060B320: row of the attack speed table
	{
		g_AttackSpeedData.SetAttackSpeed(aIndex, min(g_ConfigRead.calc.MaxAttackSpeed[gObj[aIndex].Class], gObj[aIndex].m_AttackSpeed));
	}
}

void GameProtocol::CGReqArcaBattleGuildMasterJoin(_tagPMSG_REQ_ARCA_BATTLE_JOIN *lpMsg, int iIndex)
{
	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnected(iIndex) == false)
	{
		return;
	}

	_GUILD_INFO_STRUCT * lpGuildInfo = lpObj->m_PlayerData->lpGuild;
	_tagPMSG_ANS_ARCA_BATTLE_GUILD_JOIN_DS pMsg;

	pMsg.wNumber = iIndex;

	if (!lpGuildInfo)
	{
		pMsg.btResult = 1;
		DGAnsArcaBattleGuildJoinSelect((_tagPMSG_ANS_ARCA_BATTLE_GUILD_JOIN_DS *)&pMsg);
		return;
	}

	int iArcaBattleState = g_ArcaBattle.GetState();

	if (iArcaBattleState != 3)
	{
		pMsg.btResult = 5;
		DGAnsArcaBattleGuildJoinSelect((_tagPMSG_ANS_ARCA_BATTLE_GUILD_JOIN_DS *)&pMsg);
		return;
	}

	if (lpObj->m_PlayerData->GuildStatus != GUILD_MASTER)
	{
		pMsg.btResult = 1;
		DGAnsArcaBattleGuildJoinSelect((_tagPMSG_ANS_ARCA_BATTLE_GUILD_JOIN_DS *)&pMsg);
		return;
	}

	if (lpGuildInfo->Count < g_ArcaBattle.GetJoinMemberCnt())
	{
		pMsg.btResult = 2;
		DGAnsArcaBattleGuildJoinSelect((_tagPMSG_ANS_ARCA_BATTLE_GUILD_JOIN_DS *)&pMsg);
		return;
	}

	g_ArcaBattle.GDReqArcaBattleIsTopRank(lpObj->m_Index, lpObj->m_PlayerData->GuildNumber);
}

void GameProtocol::CGReqArcaBattleGuildMemberJoin(_tagPMSG_REQ_ARCA_BATTLE_JOIN *lpMsg, int iIndex)
{
	_tagPMSG_ANS_ARCA_BATTLE_GUILD_MEMBER_JOIN_DS pMsg;

	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnected(iIndex) == false)
	{
		return;
	}

	pMsg.wNumber = iIndex;

	if (lpObj->m_PlayerData->lpGuild == NULL)
	{
		pMsg.btResult = 7;
		DGAnsArcaBattleGuildMemberJoin((_tagPMSG_ANS_ARCA_BATTLE_GUILD_MEMBER_JOIN_DS *)&pMsg);
		return;
	}

	if (lpObj->m_PlayerData->GuildStatus == GUILD_MASTER)
	{
		pMsg.btResult = 13;
		DGAnsArcaBattleGuildMemberJoin((_tagPMSG_ANS_ARCA_BATTLE_GUILD_MEMBER_JOIN_DS *)&pMsg);
		return;
	}

	int iArcaBattleState = g_ArcaBattle.GetState();

	if (iArcaBattleState < 4)
	{
		pMsg.btResult = 14;
		DGAnsArcaBattleGuildMemberJoin((_tagPMSG_ANS_ARCA_BATTLE_GUILD_MEMBER_JOIN_DS *)&pMsg);
		return;
	}

	if (iArcaBattleState >= 7)
	{
		pMsg.btResult = 10;
		DGAnsArcaBattleGuildMemberJoin((_tagPMSG_ANS_ARCA_BATTLE_GUILD_MEMBER_JOIN_DS *)&pMsg);
		return;
	}

	GDReqArcaBattleGuildMemberJoin(lpObj);
}

void GameProtocol::CGReqArcaBattleEnter(_tagPMSG_REQ_ARCA_BATTLE_ENTER *lpMsg, int iIndex)
{
	_tagPMSG_ANS_ARCA_BATTLE_ENTER_DS pMsg; 

	if ( ObjectMaxRange(iIndex) == false )
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	if ( gObjIsConnected(iIndex) )
	{
		int iArcaBattleState = g_ArcaBattle.GetState();

		if ( iArcaBattleState == 6 || iArcaBattleState == 7 )
		{
			if (lpObj->m_PlayerData->m_bUsePartyMatching)
			{
				PMSG_ANS_PARTYMATCHING_ERROR pMsg;
				PHeadSubSetB((LPBYTE)&pMsg, 0xEF, 0x09, sizeof(pMsg));
				pMsg.iResult = -1;

				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if ( lpObj->Teleport || lpObj->m_ActState.Move )	// dump 14060B7F7
			{
				return;
			}

			BYTE btAttr = MapC[lpObj->MapNumber].GetAttr(lpObj->X,lpObj->Y);

			if ( btAttr & 1 )
				GDReqArcaBattleEnter(lpObj, lpMsg->btEnterSeq);
		}

		else
		{
			pMsg.wNumber = iIndex;
			pMsg.btResult = 12;
			DGAnsArcaBattleEnter((_tagPMSG_ANS_ARCA_BATTLE_ENTER_DS *)&pMsg);
		}
	}
}

void GameProtocol::CGReqAcheronEnter(_tagPMSG_REQ_ACHERON_ENTER *lpMsg, int iIndex)
{
	_tagPMSG_ANS_ACHERON_ENTER pMsg;

	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnected(iIndex) == false)
	{
		return;
	}

	for (int pos = INVETORY_WEAR_SIZE; pos < MAIN_INVENTORY_SIZE; pos++)
	{
		if (lpObj->pInventory[pos].IsItem() && lpObj->pInventory[pos].m_Type == ITEMGET(13, 146))
		{
			gObjInventoryDeleteItem(iIndex, pos);
			this->GCInventoryItemDeleteSend(iIndex, pos, 1);
			gObjMoveGate(iIndex, 417);
			return;
		}
	}

	pMsg.h.c = 0xC1;
	pMsg.h.size = sizeof(pMsg);
	pMsg.h.headcode = 0xF8;
	pMsg.h.subcode = 0x21;
	pMsg.btResult = 1;
	IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqArcaBattleBootyExchange(int iIndex)
{
	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}
	LPOBJ lpObj = &gObj[iIndex];

	if (gObjIsConnected(iIndex) == false)
	{
		return;
	}

	if (bCanChaosBox == TRUE && !lpObj->m_IfState.use)
	{
		if (lpObj->m_PlayerData->m_bPStoreOpen == TRUE)
		{
			g_Log.Add("[%s][%s] is Already Opening PShop, ChaosBox Failed", lpObj->AccountID, lpObj->Name);
			this->GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,531), iIndex, 1);
			return;
		}

		lpObj->m_IfState.use = 1;
		lpObj->m_IfState.type = 7;
		gObjInventoryTrans(lpObj->m_Index);
		g_Log.Add("[ArcaBattle][BootyItemMix] [%s][%s]  Booty Item Mix Start", lpObj->AccountID, lpObj->Name);
		gObjItemTextSave(lpObj);
		gObjWarehouseTextSave(lpObj);
	}
}

void GameProtocol::CGReqRegisteredMemberCnt(int aIndex)
{
	_tagPMSG_REQ_AB_REG_MEMBER_CNT_DS pMsg; 
	_tagPMSG_ANS_AB_REG_MEMBER_CNT pAnsMsg; 

	if ( ObjectMaxRange(aIndex) )
	{
		LPOBJ lpObj = &gObj[aIndex];

		if ( gObjIsConnected(aIndex) )
		{
			pAnsMsg.h.c = 0xC1;
			pAnsMsg.h.size = sizeof(pAnsMsg);	// dump 14060B89F: C1 06 F8 42 (was the 12 of the DS request)
			pAnsMsg.h.headcode = 0xF8;
			pAnsMsg.h.subcode = 0x42;
			pAnsMsg.btRegMemCnt = 0;

			if ( lpObj->m_PlayerData->lpGuild )
			{
				pMsg.h.c = 0xC1;
				pMsg.h.size = sizeof(pMsg);
				pMsg.h.headcode = 0xF8;
				pMsg.h.subcode = 0x45;
				pMsg.iIndex = aIndex;
				pMsg.iGuildNumber = lpObj->m_PlayerData->GuildNumber;
				wsDataCli.DataSend((char*)&pMsg, sizeof(pMsg));
			}

			else
			{
				pAnsMsg.btResult = 1;
				IOCP.DataSend(aIndex, (LPBYTE)&pAnsMsg, sizeof(pAnsMsg));
			}
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14060BB20: platform rectangle,
// market gate697 or registration. Validate physical C1:BF:0E before slot access.
void GameProtocol::CGReqEnterDoppelGanger(PMSG_REQ_ENTER_DOPPELGANGER* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(PMSG_REQ_ENTER_DOPPELGANGER) || lpMsg->h.size < sizeof(PMSG_REQ_ENTER_DOPPELGANGER) || lpMsg->h.size > iSize || lpMsg->h.c != 0xC1 || lpMsg->h.headcode != 0xBF || lpMsg->h.subcode != 0x0E)
	{
		return;
	}

	if(ObjectMaxRange(iIndex) == false)
	{
		g_Log.Add("return %s %d", __FILE__, __LINE__);
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	if(lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_PLAYING || lpObj->m_PlayerData == NULL)
	{
		return;
	}

	g_EventMapPoint.ResetPoint(lpObj);

	// dump 14060BB20: only on the market server, at the Lugard platform of Loren Market (map 79, 52..75 / 228..250)
	if(g_ConfigRead.server.GetServerType() == SERVER_MARKET && lpObj->MapNumber == MAP_INDEX_LORENMARKET &&
	   lpObj->X >= 52 && lpObj->X <= 75 && lpObj->Y >= 228 && lpObj->Y <= 250)
	{
		g_DoppelGanger.EnterDoppelgangerEvent(iIndex, lpMsg->btPos);
	}
	else
	{
		gObjMoveGate(iIndex, 697);
	}
}

void GameProtocol::GCSendRecvCheck(int aIndex)
{
	PMSG_RECV_TRAP pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x9F, sizeof(pMsg));

	pMsg.wUserIndex = aIndex;
	pMsg.CurrTime = time(NULL);

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGReqAntihackBreach(int aIndex, PMSG_ANTIHACK_BREACH *lpMsg)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	g_Log.AddC(TColor::Red, "[%s][%s][%s][%s] AntiHack breach -> Code:%d",
		lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID, lpMsg->dwErrorCode);

	AntiHackLog->Output("[%s][%s][%s][%s] AntiHack breach -> Code: %d",
		lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID, lpMsg->dwErrorCode);

	if (g_ConfigRead.antihack.AntiHackBreachDisconnectUser == true)
	{
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
	}
}

void GameProtocol::CGReqAntihackCheck(int aIndex, PMSG_ANTIHACK_CHECK *lpMsg)
{
	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER)
	{
		return;
	}

	BYTE MainRecvHeader[] = { 0x8B, 0xFF, 0x55, 0x8B, 0xEC };

	if (memcmp(lpMsg->checkdata, MainRecvHeader, 5) != 0 && g_ConfigRead.antihack.AntiHackRecvHookProtect == true) // data is wrong, recv is probably hooked
	{
		g_Log.AddC(TColor::Red, "[%s][%s][%s][%s] AntiHack breach -> Recv header data is wrong",
			lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);

		AntiHackLog->Output("[%s][%s][%s][%s] AntiHack breach -> Recv header data is wrong",
			lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr, lpObj->m_PlayerData->HWID);
	}

	else
	{
		lpObj->m_PlayerData->AntiHackCheckTime = GetTickCount();
	}
}

void GameProtocol::CGReqInJewelPentagramItem(PMSG_REQ_IN_PENTAGRAM_JEWEL *lpMsg, int aIndex)
{
	if (!lpMsg)
	{
		return;
	}

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C000
	{
		return;
	}

	if (!g_PentagramSystem.PentagramJewel_IN(aIndex, lpMsg->iPentagramPos, lpMsg->iJewelPos))
		this->GCAnsInJewelPentagramItem(aIndex, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
}

void GameProtocol::GCAnsInJewelPentagramItem(int aIndex, int iResult, BYTE btJewelPos, BYTE btJewelIndex, BYTE btItemType, WORD wItemIndex, BYTE btMainAttribute, BYTE btLevel, BYTE btRank1OptionNum, BYTE btRank1Level, BYTE btRank2OptionNum, BYTE btRank2Level, BYTE btRank3OptionNum, BYTE btRank3Level, BYTE btRank4OptionNum, BYTE btRank4Level, BYTE btRank5OptionNum, BYTE btRank5Level, BYTE btSetOption)
{
	PMSG_ANS_IN_PENTAGRAM_JEWEL pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, S2C_PENTAGRAM_JEWEL_IN, sizeof(pMsg));	// dump 14060C0D0

	pMsg.btResult = iResult;
	pMsg.btJewelPos = 0;	// dump 14060C1C8: the position argument is not sent
	pMsg.btJewelIndex = btJewelIndex;
	pMsg.btItemType = btItemType;
	pMsg.wItemIndex = wItemIndex;
	pMsg.btMainAttribute = btMainAttribute;
	pMsg.btLevel = btLevel;
	pMsg.btRank1OptionNum = btRank1OptionNum;
	pMsg.btRank1Level = btRank1Level;
	pMsg.btRank2OptionNum = btRank2OptionNum;
	pMsg.btRank2Level = btRank2Level;
	pMsg.btRank3OptionNum = btRank3OptionNum;
	pMsg.btRank3Level = btRank3Level;
	pMsg.btRank4OptionNum = btRank4OptionNum;
	pMsg.btRank4Level = btRank4Level;
	pMsg.btRank5OptionNum = btRank5OptionNum;
	pMsg.btRank5Level = btRank5Level;
	pMsg.btSetOption = btSetOption;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqOutJewelPentagramItem(PMSG_REQ_OUT_PENTAGRAM_JEWEL *lpMsg, int aIndex)
{
	if (!lpMsg)
	{
		return;
	}

	BYTE btJewelPos;
	BYTE btJewelDBIndex;

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C208
	{
		return;
	}

	int iResult = g_PentagramSystem.PentagramJewel_OUT(aIndex, lpMsg->iPentagramPos, lpMsg->btSocketIndex, &btJewelPos, &btJewelDBIndex, lpMsg->iBlessItemPos);
	this->GCAnsOutJewelPentagramItem(aIndex, iResult, btJewelPos, btJewelDBIndex);

	if (iResult != 1)
	{
		this->GCAnsPentagramJewelInOut(aIndex, iResult);
	}
}

void GameProtocol::GCAnsOutJewelPentagramItem(int iIndex, int iResult, BYTE btJewelPos, BYTE btJewelDBIndex)
{
	PMSG_ANS_OUT_PENTAGRAM_JEWEL pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, S2C_PENTAGRAM_JEWEL_OUT, sizeof(pMsg));

	pMsg.Result = iResult;
	pMsg.btJewelPos = btJewelPos;
	pMsg.btJewelDBIndex = btJewelDBIndex;

	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// 61:31 (dump 14060C310)
void GameProtocol::CGReqRefinePentagramJewel(PMSG_REQ_REFINE_PENTAGRAM_JEWEL *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C310
	{
		return;
	}

	gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;

	BYTE btResult = g_PentagramMixSystem.PentagramRefineInventory(aIndex, lpMsg->btRefineType, lpMsg->btSourcePos, lpMsg->btMaterialPos[0],
		lpMsg->btMaterialPos[1], lpMsg->btMaterialPos[2], lpMsg->btElement);

	// the created items answer from the DataServer (C5:56), the element change and the errors answer here
	if (btResult != PENTAGRAM_MIX_SUCCESS || lpMsg->btRefineType == 3)
	{
		this->GCAnsRefinePentagramJewel(aIndex, btResult);
	}
}

void GameProtocol::GCAnsRefinePentagramJewel(int iIndex, BYTE btResult) // C5:71, dump 14060C3D0
{
	PMSG_ANS_REFINE_PENTAGRAM_JEWEL pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x71, sizeof(pMsg));
	pMsg.btResult = btResult;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// 61:61 (dump 14060C420)
void GameProtocol::CGReqUpgradePentagramJewel(PMSG_REQ_UPGRADE_PENTAGRAM_JEWEL *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C420
	{
		return;
	}

	gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;

	BYTE btResult = g_PentagramMixSystem.PentagramJewel_UpgradeInInventory(aIndex, lpMsg->btUpgradeType, lpMsg->btTargetLevel, lpMsg->btRankSlot,
		lpMsg->btSpecialMode, lpMsg->btLuckyCharmPos, lpMsg->btChaosCharmPos, lpMsg->btJewelPos, lpMsg->btMaterialPos[0], lpMsg->btMaterialPos[1],
		lpMsg->btMaterialPos[2], lpMsg->btMaterialPos[3]);

	this->GCAnsUpgradePentagramJewel(aIndex, btResult, lpMsg->btJewelPos);
}

void GameProtocol::GCAnsUpgradePentagramJewel(int iIndex, BYTE btResult, BYTE btJewelPos) // C5:92, dump 14060C4F0
{
	PMSG_ANS_UPGRADE_PENTAGRAM_JEWEL pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x92, sizeof(pMsg));
	pMsg.btResult = btResult;
	pMsg.btType = 1;
	pMsg.btJewelPos = btJewelPos;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// 61:73 (dump 14060CDE0) -> C5:54
void GameProtocol::CGReqEarringUpgrade(PMSG_REQ_EARRING_UPGRADE *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060CDE0
	{
		return;
	}

	gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;

	PMSG_ANS_EARRING_UPGRADE pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x54, sizeof(pMsg));
	pMsg.btResult = g_PentagramMixSystem.EarringItem_UpgradeInInventory(aIndex, lpMsg->btEarringPos, lpMsg->btMaterialPos);
	pMsg.btEarringPos = lpMsg->btEarringPos;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// 61:00 (dump 14060C680) -> C5:93
void GameProtocol::CGReqPentagramWingAddOption(PMSG_REQ_PENTAGRAM_WING_ADD_OPTION *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C680
	{
		return;
	}

	gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;

	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x93, sizeof(pMsg));
	pMsg.result = g_PentagramMixSystem.PentagramWingAddOption(aIndex, lpMsg);
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	gObj[aIndex].bIsChaosMixCompleted = true;	// dump 14060C6E7: no CalcCharacter after the mix
}

// 61:50 (dump 14060C750) -> C5:90
void GameProtocol::CGReqPentagramWingOptionLevelUp(PMSG_REQ_PENTAGRAM_WING_OPTION_LEVELUP *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)	// dump 14060C750
	{
		return;
	}

	gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;

	PMSG_ANS_PENTAGRAM_WING_OPTION_LEVELUP pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x90, sizeof(pMsg));
	pMsg.btReserved = 0;
	pMsg.btResult = g_PentagramMixSystem.PentagramWingOptionLevelUp(aIndex, lpMsg);
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	gObj[aIndex].bIsChaosMixCompleted = true;	// dump 14060C7BB: no CalcCharacter after the mix
}

// mastery pentagram / errtel mixes of the Adniel window (dump 14060C820..14060CD10), answers C5:32 / 31 / 02 / 72 / 74 / 75
// dump 14060C820 / 14060C910 / 14060CA00 / 14060CB10 / 14060CC10 / 14060CD10: unlocked account, the Adniel window marked as
// mixed before and the chaos mix flag after; no CalcCharacter (none of the six nor their mixes, e.g. 14060CA83 -> 1405B53F0)
void GameProtocol::CGReqMasteryPentagramMix(PMSG_REQ_PENTAGRAM_MASTERY_MIX *lpMsg, int aIndex)	// dump 14060C820 / 14060C910 / 14060CA00 / 14060CB10 / 14060CC10 / 14060CD10
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		return;
	}

	switch (lpMsg->h.subcode)
	{
		case 0x08: case 0x57: case 0x54: case 0x02: case 0x01: case 0x27:
			gObj[aIndex].m_PlayerData->m_bPentagramMixCompleted = true;
			break;
		default:
			return;
	}

	PMSG_RESULT pResult;	// C5:32 / 31 / 72 / 75
	PMSG_ANS_PENTAGRAM_MASTERY_LEVEL pLevel;	// C5:02 / 74
	LPBYTE lpSend = (LPBYTE)&pResult;
	BYTE btSize = sizeof(pResult);
	BYTE btResult;

	switch (lpMsg->h.subcode)
	{
		case 0x08:
			btResult = g_PentagramMixSystem.MasteryPentagramRefine(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pResult, S2C_PENTAGRAM, 0x32, sizeof(pResult));
			pResult.result = btResult;
			break;
		case 0x57:
			btResult = g_PentagramMixSystem.MasteryErrtelRefine(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pResult, S2C_PENTAGRAM, 0x31, sizeof(pResult));
			pResult.result = btResult;
			break;
		case 0x54:
			btResult = g_PentagramMixSystem.MasteryErrtelLevelUpgrade(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pLevel, S2C_PENTAGRAM, 0x02, sizeof(pLevel));
			pLevel.btItemPos = lpMsg->btItemPos;
			pLevel.btResult = btResult;
			lpSend = (LPBYTE)&pLevel;
			btSize = sizeof(pLevel);
			break;
		case 0x02:
			btResult = g_PentagramMixSystem.MasteryPentagramOptionAdd(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pResult, S2C_PENTAGRAM, 0x72, sizeof(pResult));
			pResult.result = btResult;
			break;
		case 0x01:
			btResult = g_PentagramMixSystem.MasteryPentagramOptionLevelUpgrade(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pLevel, S2C_PENTAGRAM, 0x74, sizeof(pLevel));
			pLevel.btItemPos = lpMsg->btItemPos;
			pLevel.btResult = btResult;
			lpSend = (LPBYTE)&pLevel;
			btSize = sizeof(pLevel);
			break;
		case 0x27:
			btResult = g_PentagramMixSystem.MasteryPentagramOptionRemove(aIndex, lpMsg);
			PHeadSubSetB((LPBYTE)&pResult, S2C_PENTAGRAM, 0x75, sizeof(pResult));
			pResult.result = btResult;
			break;
		default:
			return;
	}

	gObj[aIndex].bIsChaosMixCompleted = true;

	// the refines that reach the DataServer answer when the item is inserted
	if ((lpMsg->h.subcode == 0x08 || lpMsg->h.subcode == 0x57) && btResult == PENTAGRAM_MIX_SUCCESS)
	{
		return;
	}

	IOCP.DataSend(aIndex, lpSend, btSize);
}

// 61:71 (dump 14060C590) -> C5:53
void GameProtocol::CGReqPentagramSlotOpen(PMSG_REQ_PENTAGRAM_SLOT_OPEN *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected != PLAYER_PLAYING)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x53, sizeof(pMsg));
	pMsg.result = 0;

	if (lpObj->m_PlayerData->m_bSecurityCheck == true && lpObj->m_IfState.use == 0 && lpObj->m_PlayerData->m_ReqWarehouseOpen == false &&
		lpObj->m_btOpenWarehouse != TRUE && lpObj->ChaosLock == FALSE)	// dump 14060C590: PD+248, obj+0xB24, PD+0xA7B8, obj+0xEC8, obj+0xBE0
	{
		pMsg.result = g_PentagramSystem.OpenPentagramSlot(aIndex, lpMsg->iPentagramPos, lpMsg->iSlotItemPos);
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

static_assert(sizeof(PMSG_DEBUFF_EFFECT) == 10, "PMSG_DEBUFF_EFFECT");
static_assert(sizeof(PMSG_REQ_REFINE_PENTAGRAM_JEWEL) == 34, "PMSG_REQ_REFINE_PENTAGRAM_JEWEL");
static_assert(sizeof(PMSG_ANS_REFINE_PENTAGRAM_JEWEL) == 7, "PMSG_ANS_REFINE_PENTAGRAM_JEWEL");
static_assert(sizeof(PMSG_REQ_UPGRADE_PENTAGRAM_JEWEL) == 47, "PMSG_REQ_UPGRADE_PENTAGRAM_JEWEL");
static_assert(sizeof(PMSG_ANS_UPGRADE_PENTAGRAM_JEWEL) == 7, "PMSG_ANS_UPGRADE_PENTAGRAM_JEWEL");
static_assert(sizeof(PMSG_REQ_EARRING_UPGRADE) == 33, "PMSG_REQ_EARRING_UPGRADE");
static_assert(sizeof(PMSG_ANS_EARRING_UPGRADE) == 6, "PMSG_ANS_EARRING_UPGRADE");
static_assert(sizeof(PMSG_REQ_PENTAGRAM_WING_ADD_OPTION) == 19, "PMSG_REQ_PENTAGRAM_WING_ADD_OPTION");
static_assert(sizeof(PMSG_REQ_PENTAGRAM_WING_OPTION_LEVELUP) == 15, "PMSG_REQ_PENTAGRAM_WING_OPTION_LEVELUP");
static_assert(sizeof(PMSG_ANS_PENTAGRAM_WING_OPTION_LEVELUP) == 6, "PMSG_ANS_PENTAGRAM_WING_OPTION_LEVELUP");
static_assert(sizeof(PMSG_REQ_PENTAGRAM_MASTERY_MIX) == 42, "PMSG_REQ_PENTAGRAM_MASTERY_MIX");
static_assert(sizeof(PMSG_ANS_PENTAGRAM_MASTERY_LEVEL) == 6, "PMSG_ANS_PENTAGRAM_MASTERY_LEVEL");
static_assert(sizeof(PMSG_REQ_PENTAGRAM_SLOT_OPEN) == 12, "PMSG_REQ_PENTAGRAM_SLOT_OPEN");
static_assert(sizeof(PMSG_ANS_EVENT_PANEL_INFO) == 28, "PMSG_ANS_EVENT_PANEL_INFO");
static_assert(sizeof(PMSG_ANS_EVENT_PANEL_MOVE) == 6, "PMSG_ANS_EVENT_PANEL_MOVE");
static_assert(sizeof(PMSG_MUUN_DISPLAY_OPTION) == 7, "PMSG_MUUN_DISPLAY_OPTION");
static_assert(sizeof(PMSG_REQ_MAGIC_ATTACK_ACTION) == 10, "PMSG_REQ_MAGIC_ATTACK_ACTION");
static_assert(sizeof(PMSG_MAGIC_ATTACK_ACTION) == 12, "PMSG_MAGIC_ATTACK_ACTION");
static_assert(sizeof(PMSG_CHAT_BLOCK_LIST) == 268, "PMSG_CHAT_BLOCK_LIST");
static_assert(sizeof(PMSG_ANS_CASHSHOP_ITEM_KIND) == 7, "PMSG_ANS_CASHSHOP_ITEM_KIND");
static_assert(sizeof(PMSG_REQ_OVERLAP_ITEM_SPLIT) == 7, "PMSG_REQ_OVERLAP_ITEM_SPLIT");
static_assert(sizeof(PMSG_RESULT) == 5, "PMSG_RESULT");
static_assert(sizeof(PMSG_EVENT_TIMER) == 16, "PMSG_EVENT_TIMER");
static_assert(sizeof(PMSG_ACCOUNT_UNLOCKED) == 9, "PMSG_ACCOUNT_UNLOCKED");
static_assert(sizeof(PMSG_SKILL_PROJECTILE) == 32, "PMSG_SKILL_PROJECTILE");
static_assert(sizeof(PMSG_SKILL_TARGET_LIST) == 10, "PMSG_SKILL_TARGET_LIST");
static_assert(sizeof(PMSG_SKILL_TARGET_HIT_LIST) == 50, "PMSG_SKILL_TARGET_HIT_LIST");
static_assert(sizeof(PMSG_SKILL_DARKSIDE_TARGET) == 26, "PMSG_SKILL_DARKSIDE_TARGET");

// boss / event panel (dump 1406A7110): place of each entry and the monster whose respawn it shows
static const struct
{
	int iMap;
	int iX;
	int iY;
	int iMonster;	// boss of the entries 0 / 4 / 5 (the others use the state of their event, CGReqEventPanelInfo)
} s_EventPanel[9] =
{
	{ 36, 50, 78, 275 },	// Kalima 7, Illusion of Kundun
	{ 56, 139, 108, 561 },	// Swamp of Peace, Medusa
	{ 38, 141, 186, -1 },	// Kanturu Remain
	{ 57, 175, 24, -1 },	// Raklion
	{ 100, 130, 118, 673 },	// Uruk Mountain, Lord Silvester
	{ 110, 183, 148, 716 },	// Nars, Core Magriffy
	{ 112, 26, 123, -1 },	// Ferea
	{ 113, 115, 103, -1 },	// Nixies Lake
	{ 122, 242, 87, -1 },
};

// dump 1406A7050: 0 = the first monster of the class is alive, else the seconds to its respawn, -1 = none / no respawn
// S22 IGC.GameServer_R_dump.exe sub_1406A7050: first matching monster, QWORD remaining time and DWORD seconds output.
// Retain the SDK correction at expired deadlines: return zero instead of the original unsigned subtraction wrapping to a huge countdown.
static int GetEventPanelBossRemain(int iClass)
{
	for (int n = 0; n < g_ConfigRead.server.GetObjectMaxMonster(); n++)
	{
		LPOBJ lpMonster = &gObj[n];

		if (lpMonster->Class != iClass)
		{
			continue;
		}

		if (lpMonster->Live == TRUE && lpMonster->m_State == 2)
		{
			return 0;
		}

		if (lpMonster->DieRegen == 0)
		{
			return -1;
		}

		ULONGLONG ui64Regen = lpMonster->RegenTime + lpMonster->MaxRegenTime;
		ULONGLONG ui64NowTick = GetTickCount64();

		return (ui64Regen > ui64NowTick) ? (int)((ui64Regen - ui64NowTick) / 1000) : 0;
	}

	return -1;
}

// 61:06 (dump 1406221E0) -> C5:94: btOpen = open now, iRegenSeconds = time left, btBattle = fight in progress
void GameProtocol::CGReqEventPanelInfo(PMSG_REQ_EVENT_PANEL *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	PMSG_ANS_EVENT_PANEL_INFO pMsg;
	BYTE btEntry = lpMsg->btEntry;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x94, sizeof(pMsg));
	pMsg.btEntry = btEntry;

	if (btEntry < 9)	// dump 1406A7110
	{
		pMsg.wX = s_EventPanel[btEntry].iX;
		pMsg.wY = s_EventPanel[btEntry].iY;
	}

	if (btEntry == 1)	// dump 1406A713D: Medusa (MonsterSpawn_Group 0, sub_140548EA0) shows where the living boss stands
	{
		int iBossIndex = g_MonsterRegenSystem.GetLiveBossIndex(0);

		if (iBossIndex != -1)
		{
			LPOBJ lpBoss = &gObj[iBossIndex];

			pMsg.wX = lpBoss->X;
			pMsg.wY = lpBoss->Y;
		}
	}

	int iRemain = -1;

	switch (btEntry)
	{
		case 0:	// Illusion of Kundun (1406A7050 275)
		case 5:	// Core Magriffy (716)
			iRemain = GetEventPanelBossRemain(s_EventPanel[btEntry].iMonster);
			break;

		case 1:	// Medusa (CMonsterRegenSystem 140549710, minutes)
			iRemain = g_MonsterRegenSystem.GetRegenRemainMinutes(561);
			iRemain = (iRemain > 0) ? iRemain * 60 : iRemain;
			break;

		case 2:	// Kanturu: open in the Maya battle (detail 0 / 1 / 7 / 12) and the Tower of Refinement
			{
				pMsg.iState = g_Kanturu.GetKanturuState();
				pMsg.iDetailState = g_Kanturu.GetKanturuDetailState();
				pMsg.btUserCount = g_KanturuBattleUserMng.GetUserCount();
				pMsg.iRegenSeconds = g_Kanturu.GetRemainTime();

				int iDetail = pMsg.iDetailState;

				if ((pMsg.iState == KANTURU_STATE_BATTLE_OF_MAYA && iDetail >= 0 && iDetail <= 12 && ((0x1083 >> iDetail) & 1) != 0) ||
					pMsg.iState == KANTURU_STATE_TOWER_OF_REFINEMENT)
				{
					pMsg.btOpen = 1;
				}
			}
			break;

		case 3:	// Raklion: battle with the door closed, the time to the boss zone at the end, open otherwise
			{
				int iState = g_Raklion.GetRaklionState();

				if (iState == RAKLION_STATE_CLOSE_DOOR || iState == RAKLION_STATE_ALL_USER_DIE)
				{
					pMsg.btBattle = 1;
				}
				else if (iState == RAKLION_STATE_NOTIFY_4 || iState == RAKLION_STATE_END)
				{
					pMsg.iRegenSeconds = g_Raklion.GetBosszoneOpenRemainTime();
				}
				else
				{
					pMsg.btOpen = 1;
				}
			}
			break;

		case 4:	// Lord Silvester (673): with the boss room blocked only the battle state
			iRemain = GetEventPanelBossRemain(s_EventPanel[btEntry].iMonster);

			if (g_bUrukBossRoomBlocked == true)
			{
				pMsg.btBattle = 1;
				iRemain = -1;
			}
			break;

		case 6:	// Ferea: open zone with the crystal ball regenerating -> its time, open zone -> open, closed zone -> battle when fought
			if (g_FereaBossZone.GetZoneStatus() == BOSS_ZONE_STATUS_OPEN)
			{
				if (g_FereaBossZone.IsCrystalBallRegen() == true)
				{
					pMsg.iRegenSeconds = g_FereaBossZone.GetCrystalBallRegenRemainSeconds();
				}
				else
				{
					pMsg.btOpen = 1;
				}
			}
			else if (g_FereaBossZone.ChkBossZonePlayer() == true)
			{
				pMsg.btBattle = 1;
			}
			break;

		case 7:	// Nixies Lake (140460AA0 state, 140463F00 boss regen seconds)
			{
				BYTE btState = g_NixiesLakeBossZone.GetBossZoneState();

				if (btState == NIX_BOSS_ZONE_STATUS_OPEN)
				{
					pMsg.btOpen = 1;
				}
				else if (btState == NIX_BOSS_ZONE_STATUS_PREOCCUPY)
				{
					pMsg.btBattle = 1;
				}
				else
				{
					pMsg.iRegenSeconds = g_NixiesLakeBossZone.GetBossRegenRemainTime();
				}
			}
			break;

		case 8:	// God of Darkness: enterable -> open, end -> time to the next standby, else battle
			if (g_GodOfDarkness.IsEnterable() == true)
			{
				pMsg.btOpen = 1;
			}
			else if (g_GodOfDarkness.GetState() == GOD_OF_DARKNESS_END)
			{
				pMsg.iRegenSeconds = g_GodOfDarkness.GetRegenRemainTime() / 1000;
			}
			else
			{
				pMsg.btBattle = 1;
			}
			break;
	}

	// dump 14062226D..1406223FF: 0 = open, more = seconds to the respawn, less = nothing
	if (iRemain == 0)
	{
		pMsg.btOpen = 1;
	}
	else if (iRemain > 0)
	{
		pMsg.iRegenSeconds = iRemain;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// 61:52 (dump 140622440) -> C5:55. 50.000 zen; Kalima 7 takes a Lost Map +7 (gate 116), Kanturu Remain needs the Moonstone Pendant
void GameProtocol::CGReqEventPanelMove(PMSG_REQ_EVENT_PANEL *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected != PLAYER_PLAYING)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	BYTE btEntry = lpMsg->btEntry;
	PMSG_ANS_EVENT_PANEL_MOVE pMsg;

	if (btEntry >= 9)
	{
		return;
	}

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x55, sizeof(pMsg));
	pMsg.btEntry = btEntry;
	pMsg.btResult = 0;

	if (lpObj->m_PlayerData->Money < 50000)
	{
		pMsg.btResult = 1;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	// dump 140622506: the gate that reaches the place of the entry (1406A1630), Kalima 7 uses gate 116
	int iMap = s_EventPanel[btEntry].iMap;
	int iGate = CMuHelperPlus::GetPartyMoveGate(iMap, s_EventPanel[btEntry].iX, s_EventPanel[btEntry].iY);

	// dump 14062250B: a party member that is not the leader can't move (result 5)
	if (lpObj->PartyNumber >= 0 && gParty.Isleader(lpObj->PartyNumber, aIndex, lpObj->DBNumber) == FALSE)
	{
		pMsg.btResult = 5;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (btEntry == 0)
	{
		if (gObjGetItemCountInIventory(aIndex, 14, 28, 7) <= 0)	// Lost Map +7
		{
			pMsg.btResult = 3;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}

		iGate = 116;
	}
	else if (btEntry == 2 && gObjGetItemCountInIventory(aIndex, 13, 38, 0) <= 0)	// Moonstone Pendant
	{
		pMsg.btResult = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	// dump 140622579: minimum level of the gate (level + master level)
	if (lpObj->Level + lpObj->m_PlayerData->MasterLevel < gGateC.GetLevel(iGate))
	{
		pMsg.btResult = 2;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (gGateC.IsGate(iGate) == FALSE && lpObj->MapNumber != iMap)
	{
		pMsg.btResult = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (gMoveCommand.CheckEquipmentToMove(lpObj, iMap, false) == FALSE || gMoveCommand.CheckInterfaceToMove(lpObj) == FALSE)	// own check, text 741
	{
		pMsg.btResult = 4;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,741), aIndex, 1);
		return;
	}

	if (lpObj->MapNumber == iMap)
	{
		// dump 1406225F2: already on the map, moves (and pays) only when the gate of its area is another one; Kalima 7 nothing
		if (btEntry != 0)
		{
			int iMyGate = CMuHelperPlus::GetPartyMoveGate(lpObj->MapNumber, lpObj->X, lpObj->Y);

			if (iMyGate >= 0 && iMyGate != iGate && gObjMoveGate(aIndex, iGate) == TRUE)
			{
				lpObj->m_PlayerData->Money -= 50000;
				this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);
			}
		}
	}
	else
	{
		// dump 140622658: MapAttribute.xml PartyUserMove (140508280) and VipLevel (140508170) of the map
		if (g_MapAttr.IsPartyUserMove(iMap) == false)
		{
			pMsg.btResult = 4;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID,741));
			return;
		}

		int iReqVip = g_MapAttr.CheckVIP(iMap);

		if (iReqVip > g_VipSystem.GetVipLevel(lpObj->m_PlayerData->VipType))
		{
			pMsg.btResult = 4;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			MsgOutput(aIndex, Lang.GetText(lpObj->m_iLangID,875), g_VipSystem.GetVipName(lpObj->m_iLangID, iReqVip));
			return;
		}

		if (gObjMoveGate(aIndex, iGate) == FALSE)
		{
			pMsg.btResult = 4;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}

		lpObj->m_PlayerData->Money -= 50000;
		this->GCMoneySend(aIndex, lpObj->m_PlayerData->Money);

		if (btEntry == 0)
		{
			gObjDeleteItemCountLevelRange(aIndex, ITEMGET(14,28), 7, 7, 1);	// dump 140622786
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));

	// dump 1406227D0: the party is summoned to the leader. The dump sends the place x as both coordinates (1406227A0,
	// x / y of the table overwritten with x); the real position of the leader after the move is sent here
	if (lpObj->PartyNumber >= 0)
	{
		GDReqPartySummon(aIndex, lpObj->MapNumber, (BYTE)lpObj->X, (BYTE)lpObj->Y);
	}
}

void GameProtocol::GCAnsPentagramJewelInOut(int iIndex, BYTE btResult)
{
	PMSG_PENTAGRAM_JEWEL_INOUT pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, S2C_PENTAGRAM_JEWEL_INOUT, sizeof(pMsg));

	pMsg.btResult = btResult;
	IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGReqGuildMatchingList(PMSG_REQ_GUILDMATCHINGLIST *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	GDReqGuildMatchingList(nUserIndex, lpMsg->nPage);
}

void GameProtocol::CGReqGuildMatchingListSearchWord(PMSG_REQ_GUILDMATCHINGLISTSEARCHWORD *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	int nPage = lpMsg->nPage;
	char szSearchWord[11];

	memcpy(szSearchWord, lpMsg->szSearchWord, 11);
	GDReqGuildMatchingListSearchWord(nUserIndex, nPage, szSearchWord);
}

// dump 14060CF50 (ED:02): only the guild master (-4) without PK level over 3 (-2); the answer comes from the ExDB (A3:02)
void GameProtocol::CGReqRegGuildMatchingList(PMSG_REQ_REGGUILDMATCHINGDATA *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (lpObj->Type != OBJ_USER) 
	{
		return;
	}

	int nGuildNumber = lpObj->m_PlayerData->GuildNumber;
	_GUILD_INFO_STRUCT * lpstGuildInfo = Guild.SearchGuild_Number(nGuildNumber);
	_stGuildMatchingList stGuildMatchingList;

	PMSG_ANS_REGGUILDMATCHINGDATA pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xED, 0x02, sizeof(pMsg));

	if (!lpstGuildInfo || Guild.GetGuildMemberStatus(lpstGuildInfo->Name, lpObj->Name) != GUILD_MASTER)
	{
		pMsg.nResult = -4;
		g_Log.Add("[GMATCHING][GC][0xED][0x02] - %s ResultCode:%d ", lpObj->Name, -4);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (lpObj->m_PK_Level > 3)
	{
		pMsg.nResult = -2;
		g_Log.Add("[GMATCHING][GC][0xED][0x02] - %s ResultCode:%d ", lpObj->Name, -2);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	// dump 14060D02F: S22 request of 150 bytes (memo, description, required level range); the 9.5 interest / level range /
	// class type and the master class are no longer sent (the dump leaves those bytes of its stack struct uninitialized)
	memset(&stGuildMatchingList, 0, sizeof(stGuildMatchingList));
	memcpy(stGuildMatchingList.szMemo, lpMsg->szMemo, sizeof(stGuildMatchingList.szMemo));
	memcpy(stGuildMatchingList.szRegistrant, lpObj->Name, MAX_ACCOUNT_LEN + 1);
	memcpy(stGuildMatchingList.szGuildName, lpObj->m_PlayerData->GuildName, MAX_GUILD_LEN + 1);
	stGuildMatchingList.btGuildMemberCnt = lpstGuildInfo->Count;
	stGuildMatchingList.nGuildMasterLevel = lpObj->Level + lpObj->m_PlayerData->MasterLevel;
	stGuildMatchingList.nGuildNumber = lpstGuildInfo->Number;
	stGuildMatchingList.btGensType = g_GensSystem.GetGensInfluence(lpObj);
	memcpy(stGuildMatchingList.szDescription, lpMsg->szDescription, sizeof(stGuildMatchingList.szDescription));
	stGuildMatchingList.wReqMinLevel = lpMsg->wReqMinLevel;
	stGuildMatchingList.wReqMaxLevel = lpMsg->wReqMaxLevel;

	GDReqRegGuildMatchingList(nUserIndex, stGuildMatchingList);	// dump 1403DC030
}

void GameProtocol::CGReqCancelGuildMatchingList(PMSG_REQ_CANCEL_GUILDMATCHINGLIST * lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	int nGuildNumber = lpObj->m_PlayerData->GuildNumber;
	_GUILD_INFO_STRUCT * lpstGuildInfo = Guild.SearchGuild_Number(nGuildNumber);

	PMSG_ANS_CANCEL_GUILDMATCHINGLIST pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xED, 0x03, sizeof(pMsg));

	if (!lpstGuildInfo || Guild.GetGuildMemberStatus(lpstGuildInfo->Name, lpObj->Name) != GUILD_MASTER)
	{
		pMsg.nResult = -2;
		g_Log.Add("[GMATCHING][GC][0xED][0x03] - %s ResultCode:%d ", lpObj->Name, -2);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	GDReqDelMatchingList(nUserIndex, nGuildNumber);
}

void GameProtocol::CGReqJoinGuildMatching(PMSG_REQ_JOIN_GUILDMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	int nGuildNumber = lpObj->m_PlayerData->GuildNumber;
	int nTargetGuildNumber = lpMsg->nGuildNumber;

	PMSG_ANS_JOIN_GUILDMATCHING pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xED, 0x04, sizeof(pMsg));

	if (nGuildNumber > 0)
	{
		pMsg.nResult = -3;
		g_Log.Add("[GMATCHING][GC][0xED][0x04] - %s ResultCode:%d ", lpObj->Name, -3);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (gObj[nUserIndex].m_PK_Level > 3)
	{
		pMsg.nResult = -2;
		g_Log.Add("[GMATCHING][GC][0xED][0x04] - %s ResultCode:%d ", lpObj->Name, -2);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	_stGuildMatchingAllowListDB stAllowList;

	stAllowList.nGuildNumber = nTargetGuildNumber;
	memcpy(stAllowList.szApplicantName, lpObj->Name, MAX_ACCOUNT_LEN + 1);
	stAllowList.btApplicantClass = lpObj->Class;
	stAllowList.btState = 0;
	stAllowList.nApplicantLevel = lpObj->Level + lpObj->m_PlayerData->MasterLevel;

	if (lpObj->m_PlayerData->ChangeUP == 1)
	{
		stAllowList.btApplicantClass |= 0x08;
	}

	else if (lpObj->m_PlayerData->ChangeUP >= 2)
	{
		stAllowList.btApplicantClass |= 0x08;
		stAllowList.btApplicantClass |= 0x10;
	}
	
	GDReqJoinGuildMatchingList(nUserIndex, stAllowList);
}

void GameProtocol::CGReqCancelJoinGuildMatching(int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	GDReqCancelJoinGuildMatching(nUserIndex, lpObj->Name, 0);
}

void GameProtocol::CGReqAllowJoinGuildMatching(PMSG_REQ_ALLOW_JOIN_GUILDMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	char szMemberName[MAX_ACCOUNT_LEN + 1];
	memcpy(szMemberName, lpMsg->szName, MAX_ACCOUNT_LEN + 1);

	if (gObjIsConnected(lpObj))
	{
		GDReqAllowJoinGuildMatching(nUserIndex, lpMsg->nAllowType, szMemberName, lpObj->m_PlayerData->GuildName);
	}
}

void GameProtocol::CGReqGetAllowListJoinGuildMatching(PMSG_REQ_ALLOWLIST_GUILDMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	int nGuildNumber = lpObj->m_PlayerData->GuildNumber;
	_GUILD_INFO_STRUCT * lpstGuildInfo = Guild.SearchGuild_Number(nGuildNumber);

	PMSG_ANS_WAIT_GUILDMATCHING pMsg;
	PHeadSubSetW((LPBYTE)&pMsg, 0xED, 0x07, sizeof(pMsg));

	if (!lpstGuildInfo || Guild.GetGuildMemberStatus(lpstGuildInfo->Name, lpObj->Name) != GUILD_MASTER)
	{
		pMsg.nResult = -2;
		g_Log.Add("[GMATCHING][GC][0xED][0x07] - %s ResultCode:%d ", lpObj->Name, -2);
		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	GDReqWaitGuildMatchingList(nGuildNumber, nUserIndex);
}

void GameProtocol::CGReqGetWaitStateListGuildMatching(int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	char szName[MAX_ACCOUNT_LEN + 1];
	memcpy(szName, lpObj->Name, MAX_ACCOUNT_LEN + 1);

	GDReqGetWaitStateListGuildMatching(nUserIndex, szName);
}

// dump 14060D6C0 / 14060DAB0: places where party matching can't be used
static bool IsPartyMatchingBlockedMap(LPOBJ lpObj)
{
	int iMap = lpObj->MapNumber;

	if (IsInstanceSystemServer() == TRUE &&
		(IsLabyrinthInstanceMap(iMap) == true || Is4thQuestInstanceMap(iMap) == true || IsGaionInstanceMap(iMap) == true))
	{
		return true;
	}

	if ((iMap >= MAP_INDEX_CHAOSCASTLE1 && iMap <= MAP_INDEX_CHAOSCASTLE6) || iMap == MAP_INDEX_CHAOSCASTLE7 ||
		iMap == MAP_INDEX_LABYRINTH_OF_DIMENSIONS || iMap == MAP_INDEX_4TH_QUEST)
	{
		return true;
	}

	if (g_GensSystem.IsMapBattleZone(iMap) == TRUE && g_GensSystem.CanGensCreatePartyOnBattleZone() == false)
	{
		return true;
	}

	return false;
}

void GameProtocol::CGReqRegWantedPartyMember(PMSG_REQ_REG_WANTED_PARTYMEMBER *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	_PARTY_INFO_LISTDB stList;
	memset(&stList, 0x00, sizeof(stList));

	if (lpObj->PartyNumber != -1)
	{
		stList.btCurPartyMemberCnt = gParty.GetCount(lpObj->PartyNumber);
	}

	else
	{
		stList.btCurPartyMemberCnt = 1;
	}

	int iMaxLevel = g_ConfigRead.data.common.UserMaxLevel + g_ConfigRead.data.common.MLUserMaxLevel;

	if (lpMsg->nMinLevel < 1 || lpMsg->nMinLevel > iMaxLevel)
	{
		lpMsg->nMinLevel = 1;
	}

	if (lpMsg->nMaxLevel < 1 || lpMsg->nMaxLevel > iMaxLevel)
	{
		lpMsg->nMaxLevel = iMaxLevel;
	}

	memcpy(stList.szLeaderName, lpObj->Name, MAX_ACCOUNT_LEN + 1);
	memcpy(stList.szTitle, lpMsg->szTitle, sizeof(stList.szTitle));
	memcpy(stList.szPassword, lpMsg->szPassword, sizeof(stList.szPassword));
	stList.btUsePassword = lpMsg->szPassword[0] != 0;
	stList.nMinLevel = lpMsg->nMinLevel;
	stList.nMaxLevel = lpMsg->nMaxLevel;
	stList.nLeaderLevel = lpObj->Level + lpObj->m_PlayerData->MasterLevel;
	stList.btGensType = g_GensSystem.GetGensInfluence(lpObj);
	stList.btAcceptType = lpMsg->btAcceptType;
	stList.btEnergyElfRequire = lpMsg->btEnergyElfRequire;
	stList.btLeaderClass = GetPartyMatchingClass(lpObj);
	stList.btIsEnergyElfInParty = IsPartyMatchingEnergyElf(lpObj);

	if ((lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 2) || IsPartyMatchingBlockedMap(lpObj) == true || lpObj->m_PlayerData->RegisterdLMS == 1)
	{
		PMSG_ANS_REG_WANTED_PARTYMEMBER pMsg;
		PHeadSubSetB((LPBYTE)&pMsg, 0xEF, 0x00, sizeof(pMsg));
		pMsg.nResult = -2;

		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	GDReqRegWantedPartyMember(&stList, nUserIndex);
	GDSaveMuHelperPartySettings(nUserIndex, stList.szTitle, stList.szPassword, stList.nMinLevel, stList.nMaxLevel, stList.btUsePassword,
		stList.btAcceptType, stList.btEnergyElfRequire);
}

void GameProtocol::CGReqGetPartyMatchingList(PMSG_REQ_GET_PARTYMATCHINGLIST * lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	char szSearchWord[11];
	memset(szSearchWord, 0x00, sizeof(szSearchWord));

	if (lpMsg->btUseSearchWord == 0)
	{
		GDReqGetPartyMatchingList(lpMsg->nPage, szSearchWord, 0, nUserIndex);
	}

	else if (lpMsg->btUseSearchWord == 1)
	{
		memcpy(szSearchWord, lpMsg->szSearchWord, 10);
		GDReqGetPartyMatchingList(lpMsg->nPage, szSearchWord, 1, nUserIndex);
	}

	else if (lpMsg->btUseSearchWord == 2)
	{
		GDReqGetPartyMatchingList(lpMsg->nPage, szSearchWord, 2, nUserIndex);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14060DAB0: CGReqJoinMemberPartyMatching (EF:02)
// The dump returns without an answer on the Chaos Castle / Labyrinth / 4th quest maps (14060DB84) and answers -4 only on the
// instance and Gens battle zone maps; ours answers -4 on every blocked map so the client leaves its waiting state.
void GameProtocol::CGReqJoinMemberPartyMatching(PMSG_REQ_MEMBERJOIN_PARTYMATCHINGLIST *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObjIsConnectedGP(nUserIndex) == FALSE)	// 14060DAD7
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (lpObj->m_PlayerData->RegisterdLMS == 1)
	{
		MsgOutput(nUserIndex, Lang.GetText(gObj[nUserIndex].m_iLangID,524));
		return;
	}

	if ((lpObj->m_IfState.use != 0 && lpObj->m_IfState.type == 2) || IsPartyMatchingBlockedMap(lpObj) == true)
	{
		PMSG_ANS_MEMBERJOIN_PARTYMATCHINGLIST pMsg;
		memset(&pMsg, 0x00, sizeof(pMsg));
		PHeadSubSetB((LPBYTE)&pMsg, 0xEF, 0x02, sizeof(pMsg));
		pMsg.nResult = -4;

		IOCP.DataSend(nUserIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	char szLeaderName[MAX_ACCOUNT_LEN + 1];
	char szPassword[5];

	memset(szLeaderName, 0x00, sizeof(szLeaderName));
	memset(szPassword, 0x00, sizeof(szPassword));

	memcpy(szLeaderName, lpMsg->szLeaderName, MAX_ACCOUNT_LEN);
	memcpy(szPassword, lpMsg->szPassword, 4);

	GDReqJoinMemberPartyMatching(lpObj->Name, szLeaderName, szPassword, nUserIndex, lpObj->DBNumber,
		lpObj->Level + lpObj->m_PlayerData->MasterLevel, lpMsg->btUseRandomParty, g_GensSystem.GetGensInfluence(lpObj),
		GetPartyMatchingClass(lpObj), IsPartyMatchingEnergyElf(lpObj), lpMsg->btMuHelperAssist, 0);
}

void GameProtocol::CGReqMemberJoinStateList(PMSG_REQ_MEMBERJOIN_STATELIST_PARTYMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	GDReqMemberJoinStateList(lpObj->Name, nUserIndex);
}

void GameProtocol::CGReqMemberJoinStateListLeader(PMSG_REQ_WAITLIST_PARTYMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	GDReqMemberJoinStateListLeader(lpObj->Name, nUserIndex);
}

void GameProtocol::CGReqAcceptJoinMemberPartyMatching(PMSG_REQ_ACCEPTMEMBER_PARTYMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	char szMemberName[MAX_ACCOUNT_LEN + 1];
	char szLeaderName[MAX_ACCOUNT_LEN + 1];

	memset(szMemberName, 0x00, MAX_ACCOUNT_LEN + 1);
	memset(szLeaderName, 0x00, MAX_ACCOUNT_LEN + 1);

	memcpy(szMemberName, lpMsg->szMemberName, MAX_ACCOUNT_LEN);
	memcpy(szLeaderName, lpObj->Name, MAX_ACCOUNT_LEN);

	GDReqAcceptMemberJoin(nUserIndex, lpMsg->btType, szLeaderName, szMemberName, 0, 0);
}

void GameProtocol::CGReqCancelPartyMatching(PMSG_REQ_CANCEL_JOIN_PARTYMATCHING *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[nUserIndex];

	if (gObjIsConnected(nUserIndex) == false)
	{
		return;
	}

	GDReqCancelPartyMatching(nUserIndex, lpMsg->btType);
}

// S22 layout - dump GCDisplayBuffeffectPartyMember 14060E360 (C1 2E, 15 + 6 * count)
#pragma pack (1)
struct stBuffList
{
	stBuffList()
	{
		this->wBuffIndex = 0;
		this->nBuffDuration = 0;
	}

	WORD wBuffIndex;
	int nBuffDuration;
};

struct PMSG_BUFFLIST_SEND_PARTY
{
	PBMSG_HEAD h;
	char Name[MAX_ACCOUNT_LEN + 1];
	BYTE btBuffCount;
	stBuffList stBuffList[MAX_BUFFEFFECT_PARTY];
};
#pragma pack ()

static_assert(sizeof(stBuffList) == 6, "S22 party buff entry must be 6 bytes");
static_assert(offsetof(PMSG_BUFFLIST_SEND_PARTY, stBuffList) == 15, "S22 party buff list starts at 15");

void GameProtocol::GCDisplayBuffeffectPartyMember(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (gObjIsConnected(aIndex) == false)
	{
		return;
	}

	if (lpObj->PartyNumber < 0)
	{
		return;
	}

	PMSG_BUFFLIST_SEND_PARTY pMsg;
	PHeadSetB((LPBYTE)&pMsg, 0x2E, sizeof(pMsg));

	pMsg.btBuffCount = 0;

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		memcpy(pMsg.Name, lpObj->m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN+1);
	}

	else
	{
		memcpy(pMsg.Name, lpObj->Name, MAX_ACCOUNT_LEN+1);
	}

	int nPartyIndex = lpObj->PartyNumber;

	// S22: only used slots, at most MAX_BUFFEFFECT_PARTY entries, variable size
	for (int i = 0; i < MAX_BUFFEFFECT; i++)
	{
		if (pMsg.btBuffCount >= MAX_BUFFEFFECT_PARTY || pMsg.btBuffCount >= lpObj->m_BuffEffectCount)
		{
			break;
		}

		if (lpObj->m_BuffEffectList[i].BuffIndex == BUFFTYPE_NONE)
		{
			continue;
		}

		pMsg.stBuffList[pMsg.btBuffCount].wBuffIndex = lpObj->m_BuffEffectList[i].BuffIndex;
		pMsg.stBuffList[pMsg.btBuffCount].nBuffDuration = lpObj->m_BuffEffectList[i].EffectDuration;
		pMsg.btBuffCount++;
	}

	pMsg.h.size = offsetof(PMSG_BUFFLIST_SEND_PARTY, stBuffList) + pMsg.btBuffCount * sizeof(stBuffList);

	for (int i = 0; i < MAX_USER_IN_PARTY; i++)
	{
		if (gObjIsConnected(gParty.m_PartyS[nPartyIndex].Number[i]))
		{
			IOCP.DataSend(gParty.m_PartyS[nPartyIndex].Number[i], (LPBYTE)&pMsg, pMsg.h.size);
		}
	}
}

void GameProtocol::GCPartyMemberPosition(int nIndex)
{
	if (ObjectMaxRange(nIndex) == false)
	{
		return;
	}

	if (!gObjIsConnected(nIndex))
	{
		return;
	}

	if (gObj[nIndex].m_PlayerData->m_bSendMemberPos == FALSE)
	{
		return;
	}

	if (gObj[nIndex].PartyNumber < 0)
	{
		return;
	}

	PMSG_MEMBER_POS_INFO_SEND pMsg;
	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xE7, 0x01, sizeof(pMsg));

	int nPartyNumber = gObj[nIndex].PartyNumber;

	if (ObjectMaxRange(nPartyNumber))
	{
		pMsg.btCount = 0;

		for (int i = 0; i < 5; i++)
		{
			int nTargetIndex = gParty.m_PartyS[nPartyNumber].Number[i];

			if (ObjectMaxRange(nTargetIndex) == false)
			{
				continue;
			}

			if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
			{
				memcpy(pMsg.stPosInfo[pMsg.btCount].szName, gObj[nTargetIndex].m_PlayerData->m_RealNameOfUBF, MAX_ACCOUNT_LEN + 1);
			}

			else
			{
				memcpy(pMsg.stPosInfo[pMsg.btCount].szName, gObj[nTargetIndex].Name, MAX_ACCOUNT_LEN + 1);
			}

			pMsg.stPosInfo[pMsg.btCount].wMapNumber = gObj[nTargetIndex].MapNumber;	// dump 14060E6C7: WORD
			pMsg.stPosInfo[pMsg.btCount].btPosX = gObj[nTargetIndex].X;
			pMsg.stPosInfo[pMsg.btCount].btPosY = gObj[nTargetIndex].Y;

			pMsg.btCount++;
		}

		IOCP.DataSend(nIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}
}

void GameProtocol::CGReqSendMemberPosInfoStart(int nIndex)	// dump 14060EA30
{
	if (ObjectMaxRange(nIndex) == false)
	{
		return;
	}

	if (!gObjIsConnected(nIndex))
	{
		return;
	}

	if (gObj[nIndex].Type != OBJ_USER)
	{
		return;
	}

	if (gObj[nIndex].PartyNumber < 0)
	{
		return;
	}

	gObj[nIndex].m_PlayerData->m_bSendMemberPos = TRUE;
}

void GameProtocol::GCReqSendNpcPosInfo(PMSG_REQ_NPC_POSITION *lpMsg, int nIndex)	// dump 14060EA80
{
	if (ObjectMaxRange(nIndex) == false)
	{
		return;
	}

	if (!gObjIsConnected(nIndex))
	{
		return;
	}

	if (gObj[nIndex].Type != OBJ_USER)
	{
		return;
	}

	if (gObj[nIndex].PartyNumber < 0)
	{
		return;
	}

	if (lpMsg->btType)
	{
		gObj[nIndex].m_PlayerData->m_bSendNpcPos = FALSE;
	}

	else
	{
		gObj[nIndex].m_PlayerData->m_bSendNpcPos = TRUE;
	}
}

void GameProtocol::CGReqCCF_DayTime(int iIndex)
{
	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}

	if (gObjIsConnected(iIndex) == false)
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		return;
	}

	gObj[iIndex].m_bCCF_UI_Using = true;
	g_ChaosCastleFinal.Send_CCF_Schedule(iIndex);
}

// local integration of 140577700 (Uniria 13,2), 140577760 (Dinorant 13,3), 140577820 (Fenrir 13,37) at the pet slot, 1405777C0
// (Dark Horse 13,4 at the dark horse slot) and 140577880 (guardian mount, KindB 79): a user with a pet (m_wInvenPet != 0xFFFF)
// whose mount at that slot has durability
static bool gObjIsRidingCCFMount(LPOBJ lpObj)
{
	if (lpObj->Type != OBJ_USER || lpObj->m_wInvenPet == 0xFFFF)
	{
		return false;
	}

	if (lpObj->m_btInvenPetPos != 0)
	{
		CItem * lpPet = &lpObj->pInventory[lpObj->m_btInvenPetPos];

		if ((lpPet->m_Type == ITEMGET(13, 2) || lpPet->m_Type == ITEMGET(13, 3) || lpPet->m_Type == ITEMGET(13, 37)) && lpPet->m_Durability > 0.0f)
		{
			return true;
		}
	}

	if (lpObj->m_btDarkHorsePos != 0)
	{
		CItem * lpHorse = &lpObj->pInventory[lpObj->m_btDarkHorsePos];

		if (lpHorse->m_Type == ITEMGET(13, 4) && lpHorse->m_Durability > 0.0f)
		{
			return true;
		}
	}

	if (lpObj->m_btGuardianPetPos != 0)
	{
		CItem * lpGuardian = &lpObj->pInventory[lpObj->m_btGuardianPetPos];

		if (GetItemKindB(lpGuardian->m_Type) == ITEM_KIND_B_RIDE_PET && lpGuardian->m_Durability > 0.0f)
		{
			return true;
		}
	}

	return false;
}

void GameProtocol::CGReqCCF_EnterCheck(int iIndex)
{
	if (ObjectMaxRange(iIndex) == false)
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER || gObj[iIndex].Connected <= PLAYER_LOGGED || g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		return;
	}

	PMSG_RESULT_CCF_ENTERCHECK pResult;
	PHeadSubSetB((LPBYTE)&pResult, 0xAF, 0x05, sizeof(pResult));

	if (gObj[iIndex].MapNumber != MAP_INDEX_LORENMARKET)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 593));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

		pResult.byResult = 11;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (!gObj[iIndex].m_bCCF_UI_Using)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 593));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

		pResult.byResult = 6;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (gObj[iIndex].m_IfState.use && gObj[iIndex].m_IfState.type != 12)
	{
		pResult.byResult = 12;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (gObj[iIndex].m_byCCF_CanEnter)
	{
		g_Log.Add("[Chaos Castle Survival] [ CGReqCCF_EnterCheck ] ACC:%s, NAME:%s m_byCCF_CanEnter :%d ", gObj[iIndex].AccountID, gObj[iIndex].Name, gObj[iIndex].m_byCCF_CanEnter);
		gObj[iIndex].m_byCCF_CanEnter = 0;

		pResult.byResult = 13;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (!g_ConfigRead.pk.bPkPenaltyDisable)
	{
		BOOL bPlayerKiller = FALSE; //Season 2.5 add-on

		if (gObj[iIndex].PartyNumber >= 0) //Season 2.5 add-on
		{
			if (gParty.GetPKPartyPenalty(gObj[iIndex].PartyNumber) >= 6)
			{
				bPlayerKiller = TRUE;
			}
		}
		else if (gObj[iIndex].m_PK_Level >= 6)
		{
			bPlayerKiller = TRUE;
		}

		if (bPlayerKiller == TRUE)
		{
			PMSG_NOTICE pNotice;
			TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 593));
			IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

			pResult.byResult = 14;
			pResult.byRemainTime = 0;
			pResult.byRemainTime_LOW = 0;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if (gObjDuelCheck(&gObj[iIndex]) == TRUE)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 594));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

		pResult.byResult = 15;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if (gObj[iIndex].m_PlayerData->lpGuild && gObj[iIndex].m_PlayerData->lpGuild->WarState == 1)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 595));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

		pResult.byResult = 16;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	// dump 14060EE09..14060EE58: riding Uniria, Dinorant, Fenrir, a Dark Horse or a guardian mount (alive)
	if (gObjIsRidingCCFMount(&gObj[iIndex]) == true)
	{
		PMSG_NOTICE pNotice;
		TNotice::MakeNoticeMsgEx(&pNotice, 1, Lang.GetText(gObj[iIndex].m_iLangID, 596));
		IOCP.DataSend(iIndex, (LPBYTE)&pNotice, pNotice.h.size);

		pResult.byResult = 17;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	BOOL bPlayerKiller = FALSE; //Season 2.5 add-on

	if (gObj[iIndex].PartyNumber >= 0) //Season 2.5 add-on
	{
		if (gParty.GetPKPartyPenalty(gObj[iIndex].PartyNumber) >= 6)
		{
			bPlayerKiller = TRUE;
		}
	}
	else if (gObj[iIndex].m_PK_Level >= 6)
	{
		bPlayerKiller = TRUE;
	}

	if (bPlayerKiller == TRUE)
	{
		pResult.byResult = 8;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (g_ChaosCastleFinal.m_nCCF_Level > gObj[iIndex].Level)
	{
		pResult.byResult = 1;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (g_ChaosCastleFinal.CheckWearingMOPH(iIndex) == TRUE)
	{
		GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,576), iIndex, 1);

		pResult.byResult = 18;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}
	if ((MapC[gObj[iIndex].MapNumber].GetAttr(gObj[iIndex].X, gObj[iIndex].Y) & 1) != 1)
	{
		pResult.byResult = 19;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	int nBattleType = g_ChaosCastleFinal.Check_CCF_DayType();

	if (!nBattleType)
	{
		g_Log.Add("[Chaos Castle Survival][CGReqCCF_EnterCheck] No OpenDay , Index:%d,Name:%s", iIndex, gObj[iIndex].Name);

		pResult.byResult = 10;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}
	if (nBattleType == 3 && g_ChaosCastleFinal.CheckOpenOrNotOpenCCF_Final(3) == TRUE)
	{
		g_Log.Add("[Chaos Castle Survival][CGReqCCF_EnterCheck] Not Final Time, Index:%d,Name:%s", iIndex, gObj[iIndex].Name);

		pResult.byResult = 2;
		int nRemainTime = g_ChaosCastleFinal.GetFinalRemainTime(iIndex);
		pResult.byRemainTime = HIBYTE(nRemainTime);
		pResult.byRemainTime_LOW = LOBYTE(nRemainTime);
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}
	if (g_ChaosCastleFinal.CheckCanEnter() == FALSE)
	{
		pResult.byResult = 2;
		int nRemainTime = g_ChaosCastleFinal.GetRemainTime(iIndex);
		pResult.byRemainTime = HIBYTE(nRemainTime);
		pResult.byRemainTime_LOW = LOBYTE(nRemainTime);
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	int nCheckIndex = g_ChaosCastleFinal.EnterCheck_CCF_User(iIndex);

	if (nCheckIndex == -1)
	{
		pResult.byResult = 5;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (nCheckIndex == -2)
	{
		pResult.byResult = 9;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (!nBattleType)
	{
		pResult.byResult = 10;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		return;
	}

	if (nBattleType == 1)
	{
		if (!g_ChaosCastleFinal.CheckUserEnterMoney(iIndex, 1))
		{
			pResult.byResult = 7;
			pResult.byRemainTime = 0;
			pResult.byRemainTime_LOW = 0;
			IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
			return;
		}

		gObj[iIndex].m_byCCF_CanEnter = 1;

		int nReturn = this->CGReqEnterChaosCastleFinal(iIndex);

		if (nReturn)
		{
			g_Log.Add("[Chaos Castle Survival][gObj_EnterChaosCastleFinal] ACC :%s , NAME :%s return :%d ", gObj[iIndex].AccountID, gObj[iIndex].Name, nReturn);
		}

		return;
	}

	if (nBattleType == 2)
	{
		if (g_ChaosCastleFinal.CheckUserEnterMoney(iIndex, 2))
		{
			gObj[iIndex].m_byCCF_CanEnter = -1;
			g_ChaosCastleFinal.GD_Req_Get_Permission(&gObj[iIndex]);
			gObj[iIndex].m_nCCF_CertiTick = GetTickCount();
		}
		else
		{
			pResult.byResult = 7;
			pResult.byRemainTime = 0;
			pResult.byRemainTime_LOW = 0;
			IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		}
	}
	else
	{
		if (g_ChaosCastleFinal.CheckUserEnterMoney(iIndex, 3))
		{
			gObj[iIndex].m_byCCF_CanEnter = -1;
			g_ChaosCastleFinal.GD_Req_Get_Permission(&gObj[iIndex]);
			gObj[iIndex].m_nCCF_CertiTick = GetTickCount();
		}
		else
		{
			pResult.byResult = 7;
			pResult.byRemainTime = 0;
			pResult.byRemainTime_LOW = 0;
			IOCP.DataSend(iIndex, &pResult.h.c, pResult.h.size);
		}
	}
}

int GameProtocol::CGReqEnterChaosCastleFinal(int iIndex)
{
	if (ObjectMaxRange(iIndex) == false)
	{
		return -4;
	}

	if (gObj[iIndex].Type == OBJ_USER && gObj[iIndex].Connected <= PLAYER_LOGGED)
	{
		return -5;
	}

	PMSG_RESULT_CCF_ENTERCHECK pResult;
	PHeadSubSetB((LPBYTE)&pResult, 0xAF, 0x05, sizeof(pResult));

	if (g_ChaosCastleFinal.PayUserEnterMoney(iIndex, gObj[iIndex].m_byCCF_CanEnter) == FALSE)
	{
		pResult.byResult = 7;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return -3;
	}

	int nCCFUserIndex = 0;
	int nEnterCheck = g_ChaosCastleFinal.EnterCCF(iIndex, nCCFUserIndex);

	if (nEnterCheck)
	{
		g_Log.Add("[Chaos Castle Survival] (ACC:%s,NAME:%s) EnterCCF return ERROR :%d ", gObj[iIndex].AccountID, gObj[iIndex].Name, nEnterCheck);

		pResult.byResult = 20;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return nEnterCheck;
	}

	else
	{
		pResult.byResult = 0;
		pResult.byRemainTime = 0;
		pResult.byRemainTime_LOW = 0;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);

		gObj[iIndex].m_nCCF_UserIndex = nCCFUserIndex;
		gObj[iIndex].m_byCCF_CanEnter = 0;
		gObj[iIndex].m_IfState.state = 0;
		gObj[iIndex].m_IfState.type = 0;
		gObj[iIndex].m_IfState.use = 0;
		gObj[iIndex].m_byKillMobCount = 0;
		gObj[iIndex].m_byKillUserCount = 0;
		gObj[iIndex].m_bCCF_Quit_Msg = 0;

		g_PersonalStore.CloseStore(iIndex);

		if (gObj[iIndex].PartyNumber >= 0)
		{
			PMSG_PARTYDELUSER pMsg;

			int pindex = gParty.GetIndex(gObj[iIndex].PartyNumber, iIndex, gObj[iIndex].DBNumber);

			if (pindex >= 0)
			{
				pMsg.Number = pindex;
				memcpy(pMsg.szTargetName, gObj[iIndex].Name, MAX_ACCOUNT_LEN + 1);
				CGPartyDelUser(&pMsg, iIndex, 0);
			}
		}

		if (gObj[iIndex].Class == CLASS_ELF)
		{
			if (gObj[iIndex].m_RecallMon >= 0)
			{
				GCRecallMonLife(iIndex, 60, 0);
				gObjMonsterCallKill(iIndex);
			}
		}

		GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,577), iIndex, 1);
		gObj[iIndex].MapNumber = MAP_INDEX_CHAOSCASTLE_SURVIVAL;
		gObjMoveGate(iIndex, 443);

		g_Log.Add("[Chaos Castle Survival] (ACC:%s,NAME:%s) Enter CCF_Tryout", gObj[iIndex].AccountID, gObj[iIndex].Name);
		return 0;
	}
}

void GameProtocol::CGRequestRepositionUserInCCF(PMSG_REQ_REPOSUSER_IN_CCF *lpMsg, int aIndex)
{
	if (gObj[aIndex].MapNumber != MAP_INDEX_CHAOSCASTLE_SURVIVAL)
	{
		return;
	}

	if (!gObjIsConnected(aIndex))
	{
		return;
	}

	if (g_ChaosCastleFinal.ObjSetPosition(aIndex, gObj[aIndex].X, gObj[aIndex].Y) == TRUE)
	{
		gObj[aIndex].m_nCCF_BlowTime = GetTickCount();
	}
}

void GameProtocol::CG_CCF_UI_OnOff(PMSG_CCF_UI_ONOFF *lpMsg, int nUserIndex)
{
	if (ObjectMaxRange(nUserIndex) == false)
	{
		return;
	}

	if (gObj[nUserIndex].Type != OBJ_USER || gObj[nUserIndex].Connected <= PLAYER_LOGGED)
	{
		return;
	}

	if (gObj[nUserIndex].m_byCCF_CanEnter == 0xFF)
		gObj[nUserIndex].m_byCCF_CanEnter = 0;

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
		gObj[nUserIndex].m_bCCF_UI_Using = 0;
}

void GameProtocol::CGReq_CCF_Ranking(PMSG_REQ_CCF_RANKING *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->m_bCCF_UI_Using == false)
	{
		return;
	}

	if (lpObj->MapNumber != MAP_INDEX_LORENMARKET)
	{
		return;
	}

	if (g_ChaosCastleFinal.Check_CCF_DayType() == FALSE)
	{
		_stPMSG_CCF_RANK_INFO pMsg;

		PHeadSubSetW((LPBYTE)&pMsg, 0xAF, 0x07, sizeof(pMsg));
		pMsg.btResult = 2;
		pMsg.btCnt = 0;
		pMsg.h.sizeH = HIBYTE(sizeof(pMsg));
		pMsg.h.sizeL = LOBYTE(sizeof(pMsg));
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	}

	if (g_ChaosCastleFinal.m_FirstRankingInfoLoad)
	{
		g_ChaosCastleFinal.Send_RankingInfo(lpMsg->byRankingType, aIndex);
	}

	else
	{
		g_ChaosCastleFinal.GD_Load_CCF_RankingList(g_ChaosCastleFinal.Check_CCF_DayType());

		_stPMSG_CCF_RANK_INFO pMsg;

		PHeadSubSetW((LPBYTE)&pMsg, 0xAF, 0x07, sizeof(pMsg));
		pMsg.btResult = 3;
		pMsg.btCnt = 0;
		pMsg.h.sizeH = HIBYTE(sizeof(pMsg));
		pMsg.h.sizeL = LOBYTE(sizeof(pMsg));
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));

		g_Log.Add("[Chaos Castle Survival][CGReq_CCF_Ranking] GD_Load_CCF_RankingList Send ");
	}
}
void GameProtocol::GCMuunItemDurSend(int aIndex, BYTE pos, BYTE dur)
{
	PMSG_MUUNITEM_DUR pMsg; 

	PHeadSubSetB(&pMsg.h.c, 0x4E, 0x03, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Dur = dur;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::GCMuunEquipmentChange(int aIndex, int pos)
{
	OBJECTSTRUCT *lpObj;
	PMSG_USER_MUUN_EQUIPMENT_CHANGED pChange; 

	lpObj = &gObj[aIndex];
	PHeadSubSetB((LPBYTE)&pChange, 0x4E, 0x06, sizeof(pChange));

	pChange.NumberH = SET_NUMBERH(aIndex);
	pChange.NumberL = SET_NUMBERL(aIndex);
	ItemByteConvert(pChange.ItemInfo, lpObj->pMuunInventory[pos]);
	pChange.ItemInfo[1] = 16 * pos;
	pChange.ItemInfo[1] = lpObj->pMuunInventory[pos].m_Level & 0xF | 16 * pos;
	this->MsgSendV2(lpObj, (LPBYTE)&pChange, (unsigned __int8)pChange.h.size);
}

void GameProtocol::GCMuunInventoryItemDeleteSend(int aIndex, BYTE pos, BYTE flag)
{
	PMSG_PETINVENTORY_DELETE pMsg; 

	PHeadSubSetB((LPBYTE)&pMsg, 0x4E, 0x04, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Flag = flag;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::GCMuunInventoryItemOneSend(int aIndex, int pos)
{
	PMSG_MUUN_INVEN_ITEM_MOD pMsg; 
	memset(&pMsg, 0, sizeof(pMsg));

	if (gObj[aIndex].pMuunInventory[pos].IsItem())
	{
		PHeadSubSetB((LPBYTE)&pMsg, 0x4E,0x05, sizeof(pMsg));
		pMsg.Pos = pos;
		ItemByteConvert(pMsg.ItemInfo, gObj[aIndex].pMuunInventory[pos]);
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);

		if (g_CMuunSystem.IsSetPeriodMuun(gObj[aIndex].pMuunInventory[pos].m_Type) == true)	// dump 14060F8B0
		{
			g_CMuunSystem.GCSendMuunPeriodSetItemOnce(&gObj[aIndex], gObj[aIndex].pMuunInventory[pos].m_Type, gObj[aIndex].pMuunInventory[pos].m_Number);
		}
	}
}

void GameProtocol::CGMuunItemGetRequest(PMSG_MUUNITEM_GETREQUEST *lpMsg, int aIndex)
{
	int item_num, map_num;
	PMSG_MUUNITEM_GETRESULT pResult; 
	int type;
	int level;
	int special;
	int NOption;
	char szItemName[50];
	CMapItem * lpItem;

	pResult.h.c = 0xC3;
	pResult.h.headcode = 0x4E;
	pResult.h.subcode = 0x00;
	pResult.h.size = sizeof(pResult);
	memset(&pResult.Pad4, 0, sizeof(pResult) - sizeof(pResult.h));
	pResult.result = -1;

	if (!gObjIsConnected(aIndex))
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGMuunItemGetRequest) gObjIsConnected(aIndex)  == FALSE");
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	if (gObj[aIndex].CloseType != -1)
		return;

	if (gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if (gObj[aIndex].DieRegen != 0)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, &pResult.h.c, (unsigned __int8)pResult.h.size);

		return;
	}

	if (g_NewPVP.IsObserver(gObj[aIndex]))
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		return;
	}

	if (gObj[aIndex].m_IfState.use == 1)
	{
		GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,597), aIndex, 1);

		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			
		return;
	}

	if (!::gObjFixMuunInventoryPointer(aIndex))
		g_Log.Add("[Fix PetInv.Ptr] False Location -  %d",__LINE__);

	if (gObj[aIndex].pTransaction == TRUE)
	{
		g_Log.Add("[%s][%s] CGMuunItemGetRequest() Failed : Transaction == 1, IF_TYPE : %d",gObj[aIndex].AccountID,gObj[aIndex].Name,gObj[aIndex].m_IfState.type);
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting MuunInven Item Reward(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	item_num = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if (MaxItemTypeRange(item_num) == FALSE)
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	map_num = gObj[aIndex].MapNumber;

	if (MAX_MAP_RANGE(map_num) == FALSE)
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	lpItem = &MapC[map_num].m_cItem[item_num];

	if (lpItem->IsItem() == TRUE && lpItem->Give == false && lpItem->live == true)
	{
		type = lpItem->m_Type;
		level = lpItem->m_Level;
		special = lpItem->m_Special[0];
		NOption = lpItem->m_NewOption;
		strcpy(szItemName, lpItem->GetName());	// dump 14060FE1F: the name of the get log (was uninitialized)
		LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(type);

		if (!pItemAttribute)
		{
			return;
		}

		if (pItemAttribute->ItemKindA != 12)
		{
			pResult.result = -1;
			// S22: the answer keeps its full size (dump)
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

			return;
		}

		// dump CGMuunItemGetRequest: items of the CharacterItemDrop (CheckType 1/3 count here, back on a failed pick up)
		if (lpItem->m_iDropID != -1)
		{
			if (lpItem->m_bDropTaken == true || g_CharacterItemDrop.CanLoot(&gObj[aIndex], lpItem->m_iDropID) == false)
			{
				pResult.result = -1;
				// S22: the answer keeps its full size (dump)
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}

			lpItem->m_bDropTaken = true;
			g_CharacterItemDrop.PickUp(&gObj[aIndex], lpItem->m_iDropID);
		}

		pResult.result = gObjChkMuunInventoryEmpty(&gObj[aIndex]);

		if (pResult.result == 255)
		{
			pResult.result = -1;
			CancelDropPickUp(aIndex, lpItem);
			// S22: the answer keeps its full size (dump)
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

			return;
		}

		if (g_CMuunSystem.IsSetPeriodMuun(lpItem->m_Type) == false && g_CMuunSystem.IsMuunExpireDate(lpItem->m_Type) == TRUE)
		{
			lpItem->SetMuunItemPeriodExpire();
		}

		ItemByteConvert((LPBYTE)&pResult.Data[0], lpItem->m_Type, lpItem->m_Option1, lpItem->m_Option2,
			lpItem->m_Option3, lpItem->m_Level, lpItem->m_Durability, lpItem->m_NewOption,
			lpItem->m_SetOption, lpItem->m_JewelOfHarmonyOption, lpItem->m_ItemOptionEx, lpItem->m_SocketOption, lpItem->m_BonusSocketOption, 0);

		if (MapC[map_num].ItemGive(aIndex, item_num, 0) == 1)
		{
			BYTE Ret = ::gObjMuunInventoryInsertItem(aIndex, lpItem);

			if (Ret == 0xFF)
			{
				pResult.result = -1;
				CancelDropPickUp(aIndex, lpItem);
			}

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

			if (Ret != 0xFF && g_CMuunSystem.IsSetPeriodMuun(lpItem->m_Type) == true)	// dump CGMuunItemGetRequest
			{
				g_CMuunSystem.GCSendMuunPeriodSetItemOnce(&gObj[aIndex], lpItem->m_Type, lpItem->m_Number);
			}

			if (Ret == 0xFF)
			{
				GCMuunInventoryItemListSend(aIndex);
			}

			else
			{
				BYTE NewOption[MAX_EXOPTION_SIZE];

				::ItemIsBufExOption(NewOption, (lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL);

				if (g_CMuunSystem.IsStoneofEvolution(lpItem))
				{
					WORD wPetItemNumber = (lpItem->m_SocketOption[0] << 8) | lpItem->m_SocketOption[1];
					LPITEM_ATTRIBUTE PetItemAttr = GetItemAttr(wPetItemNumber);

					if (!PetItemAttr)
					{
						g_Log.Add("[MuunSystem][Error] pItemAttribute is NULL : %s %d", __FILE__, __LINE__);
						this->GCSendGetItemInfoForParty(aIndex, lpItem);

						return;
					}

					// dump 140610199..140610553: the stone of evolution notifies and counts before its log
					if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)	// Plugins\\NoticeSystem.xml (dump 140464D80)
					{
						g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

					g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
						gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
						level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (INT)lpItem->m_Durability,
						NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
						NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
						g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL),
						lpItem->m_BonusSocketOption);
				}

				else
				{
					g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
						gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
						level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (INT)lpItem->m_Durability,
						NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
						NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
						g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL),
						lpItem->m_BonusSocketOption);

					if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)	// Plugins\\NoticeSystem.xml (dump 140464D80)
					{
						g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
					}

					g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50
				}

				this->GCSendGetItemInfoForParty(aIndex, lpItem);

				// dump 140610558..14061058A: the Lua callback runs after the party send
				LuaPlugin_OnMuunItemGet(aIndex, Ret, lpItem->m_Type, lpItem->m_Level, (int)lpItem->m_Durability, lpItem->m_BonusSocketOption);	// dump 140629350
			}
		}

		else
		{
			pResult.result = -1;
			CancelDropPickUp(aIndex, lpItem);
			// S22: the answer keeps its full size (dump)

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	else
	{

		pResult.result = -1;
		// S22: the answer keeps its full size (dump)

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}
}

void GameProtocol::CGMuunItemSellRequestRecv(PMSG_MUUN_ITEM_SELLREQUEST *lpMsg, int aIndex)
{
	PMSG_MUUN_ITEM_SELLRESULT pResult;
	LPOBJ lpObj = &gObj[aIndex];

	PHeadSubSetB((LPBYTE)&pResult, 0x4E, 0x09, sizeof(pResult));

	pResult.Result = 0;
	pResult.Money = 0;

	if ( gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bItemLockCheck == false )	// dump: item lock, PD+256
	{
		return;
	}

	if ( gObj[aIndex].CloseType != -1 || g_PersonalStore.IsTransaction(lpObj) == true )	// dump 140610794
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->m_IfState.use > 0 && lpObj->m_IfState.type != 3 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !PacketCheckTime(aIndex))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !::gObjFixMuunInventoryPointer(aIndex))
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if ( gObj[aIndex].pTransaction == 1 )
	{
		g_Log.Add("[%s][%s] CGMuunSellRequestRecv() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);

		return;
	}

	if (gObj[aIndex].TargetNpcNumber == -1 && gObj[aIndex].m_PlayerData->m_bShopCommand == false)	// dump: or the HuntShopCMD shop (PD+72384)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	LPOBJ lpShopObj = (gObj[aIndex].TargetNpcNumber != -1) ? &gObj[gObj[aIndex].TargetNpcNumber] : NULL;

	SHOP_DATA * lpShopData = g_ShopMng.GetShop(lpObj, lpShopObj, gObj[aIndex].m_PlayerData->m_bShopCommand, lpObj->m_btShopTab);	// dump 1406108D9: the open tab

	if (!lpShopData)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( !gObjCanItemTouch(lpObj, 3))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpMsg->Pos > MUUN_INVENTORY_SIZE-1 )
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("Item location value exceeds: %d", lpMsg->Pos);
		return;
	}

	// dump 140610950: the sell flag follows the position check, S22 has no serial-0 item check (9.5 AntiHack.ini SerialZeroCheck)
	if (!IsSellToNPCItem(lpObj->pMuunInventory[lpMsg->Pos].m_Type))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if ( lpObj->pMuunInventory[lpMsg->Pos].IsItem() == FALSE )
	{
		pResult.Result = false;
		pResult.Money = lpObj->m_PlayerData->Money;
		g_Log.Add("Invalid item index %s %d (%s) Pos: %d", __FILE__, __LINE__, lpObj->Name, lpMsg->Pos);
		g_Log.Add("ID: %s CharID: %s ", lpObj->AccountID, lpObj->Name);
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	}
	else
	{
		int sellmoney = 0;

		if (g_CMuunSystem.IsMuunItem(lpObj->pMuunInventory[lpMsg->Pos].m_Type) == TRUE)
		{
			sellmoney = 500000;
		}

		else if (g_CMuunSystem.IsStoneofEvolution(lpObj->pMuunInventory[lpMsg->Pos].m_Type) == TRUE)
		{
			sellmoney = 200000;
		}

		else if (lpObj->pMuunInventory[lpMsg->Pos].m_Type == ITEMGET(13,239))
		{
			sellmoney = 300000;
		}

		else if (lpObj->pMuunInventory[lpMsg->Pos].m_Type == ITEMGET(13,240))
		{
			sellmoney = 1000000;
		}

		else
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if ( gObjCheckMaxZen(aIndex, sellmoney) == FALSE )
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		lpObj->m_PlayerData->Money += sellmoney;
		pResult.Result = 1;
		pResult.Money = lpObj->m_PlayerData->Money;

		BYTE NewOption[MAX_EXOPTION_SIZE];
		ItemIsBufExOption(NewOption, &lpObj->pMuunInventory[lpMsg->Pos]);

		g_Log.Add("[%s][%s] Shop [MAP:%d][X:%d][Y:%d] Item Sell Money:%d %s:%d/%d/%d/%d/%I64d Dur:%d Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name,
			lpShopData->btMapNumber, lpShopData->btPosX, lpShopData->btPosY,
			sellmoney, lpObj->pMuunInventory[lpMsg->Pos].GetName(), 
			lpObj->pMuunInventory[lpMsg->Pos].m_Level, lpObj->pMuunInventory[lpMsg->Pos].m_Option1,
			lpObj->pMuunInventory[lpMsg->Pos].m_Option2, lpObj->pMuunInventory[lpMsg->Pos].m_Option3,
			lpObj->pMuunInventory[lpMsg->Pos].m_Number, (int)lpObj->pMuunInventory[lpMsg->Pos].m_Durability,
			NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5], NewOption[6], 
			lpObj->pMuunInventory[lpMsg->Pos].m_SetOption, lpObj->pMuunInventory[lpMsg->Pos].m_ItemOptionEx >> 7,
			g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pMuunInventory[lpMsg->Pos]),
			g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pMuunInventory[lpMsg->Pos]),
			lpObj->pMuunInventory[lpMsg->Pos].m_BonusSocketOption);

		if (lpMsg->Pos < MAX_MUUN_EFFECT_LIST)
		{
			WORD nItemCode = lpObj->pMuunInventory[lpMsg->Pos].m_Type;
			UINT64 nSerial = lpObj->pMuunInventory[lpMsg->Pos].m_Number;

			if (lpMsg->Pos == 0)
			{
				lpObj->m_wMuunItem = -1;
			}

			else if (lpMsg->Pos == 1)
			{
				lpObj->m_wMuunSubItem = -1;
			}

			g_CMuunSystem.RemoveUserMuunEffect(lpObj, lpMsg->Pos);
			this->GCMuunEquipmentChange(aIndex, lpMsg->Pos);
		}

		gObjMuunInventoryDeleteItem(aIndex, lpMsg->Pos);
		gObjMakePreviewCharSet(aIndex);

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
	}
}

void GameProtocol::CGReqEventInvenOpen(LPBYTE lpRecv, int aIndex)
{
	if (lpRecv[4] == 9)
	{
		g_JewelBingoMng.GCSendState(aIndex);
	}
	else if (lpRecv[4] == 11)
	{
		g_BaseBallMng.GCSendInfo(aIndex);
	}

	if (lpRecv[4] == MURUMMY_EVENT_TYPE)	// dump 140610CA0
	{
		g_CMuRummyMng.CGReqMuRummyEventOpen((_tagPMSG_REQ_MURUMMY_EVENT_OPEN *)lpRecv, aIndex);
		return;
	}

	if (g_ConfigRead.data.common.EventInventoryOpen)
	{
		_tagPMSG_ANS_MURUMMY_EVENT_OPEN pMsg;
		PHeadSubSetB((LPBYTE)&pMsg, S2C_EVENT_INVENTORY, S2C_EVENTINV_OPEN, sizeof(pMsg));

		pMsg.btResult = 3;
		pMsg.btEventType = lpRecv[4];

		time_t tmEndTime;
		DWORD dw32EndTime;
		SystemTimeToUnixTime(&g_ConfigRead.data.common.EventEndDate, &tmEndTime);
		dw32EndTime = (DWORD)g_PeriodItemEx.GetLeftDate(tmEndTime);	// dump 140610D48: the seconds left, not the end date

		pMsg.btEventTime1 = SET_NUMBERH(SET_NUMBERHW(dw32EndTime));
		pMsg.btEventTime2 = SET_NUMBERL(SET_NUMBERHW(dw32EndTime));
		pMsg.btEventTime3 = SET_NUMBERH(SET_NUMBERLW(dw32EndTime));
		pMsg.btEventTime4 = SET_NUMBERL(SET_NUMBERLW(dw32EndTime));

		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	}
}

// local integration of the simple stacks of CGEventItemGetRequest (dump 1406114F7..1406116F2, 1406118D0, 140611B04 ->
// 140611B41): the picked item joins an event inventory stack (140697F20), 0xFD and the new durability
static bool EventItemGetOverlapStack(int aIndex, int map_num, int item_num, CMapItem * lpItem, PMSG_EVENTITEM_GETRESULT & pResult)
{
	LPOBJ lpObj = &gObj[aIndex];

	int pos = gObjEventOverlapItemUsingDur((CItem *)&lpItem->m_Number, map_num, item_num, aIndex, IsOverlapItem(lpItem->m_Type), lpItem->m_Type);

	if (pos < 0 || pos >= EVENT_INVENTORY_SIZE)
	{
		return false;
	}

	pResult.result = -3;
	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	lpObj->pEventInventory[pos].m_Durability += lpItem->m_Durability;
	GSProtocol.GCEventItemDurSend(aIndex, pos, (int)lpObj->pEventInventory[pos].m_Durability);
	return true;
}

// local integration of the combining stacks of CGEventItemGetRequest (dump 14061118C..140611338 14,215, 14061133E..1406114F1
// 14,278, 1406116F8..1406118CA 14,444, 140611909..140611AFE 14,365): up to 32 times, the picked item joins a stack (140697E90,
// level 0) with 0xFD; a full stack is replaced by iMakeType (map 226, level of the item; -1 = a 14,366 to the Gremory Case)
// and the rest stays on the ground for the next stack. true = handled (CGEventItemGetRequest returns)
static bool EventItemGetCombineStack(int aIndex, int map_num, int item_num, CMapItem * lpItem, PMSG_EVENTITEM_GETRESULT & pResult, int iType, int iMakeType)
{
	if (lpItem->m_Type != iType)
	{
		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];

	for (int iLoop = 0; iLoop < EVENT_INVENTORY_SIZE; iLoop++)
	{
		int iMaxDur = IsOverlapItem(lpItem->m_Type);
		int pos = gObjEventCheckOverlapItemUsingDur(aIndex, iMaxDur, lpItem->m_Type);

		if (pos < 0 || pos >= EVENT_INVENTORY_SIZE)
		{
			return false;
		}

		if (MapC[map_num].ItemGive(aIndex, item_num, true) != TRUE)
		{
			continue;
		}

		pResult.result = -3;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

		CItem * lpStack = &lpObj->pEventInventory[pos];
		lpStack->m_Durability += lpItem->m_Durability;

		if (lpStack->m_Durability < (float)iMaxDur)
		{
			GSProtocol.GCEventItemDurSend(aIndex, pos, (int)lpStack->m_Durability);
			return true;
		}

		int NewDur = (int)(lpStack->m_Durability - (float)iMaxDur);

		gObjEventInventoryItemSet(aIndex, pos, -1);
		lpStack->Clear();
		GSProtocol.GCEventInventoryItemDeleteSend(aIndex, pos, 1);

		if (iMakeType == -1)
		{
			_stGremoryCaseItem stItem;	// dump 140611A43..140611AC6

			stItem.btStorageType = GC_STORAGE_CHARACTER;
			stItem.btRewardSource = GC_REWARD_EVENT_ITEMS;
			stItem.wItemID = ITEMGET(14, 366);
			stItem.btItemDurability = 1;
			g_GremoryCase.GDReqAddItemToGremoryCase(aIndex, stItem, g_GremoryCase.GetRewardExpiryTime(GC_REWARD_EVENT_ITEMS));
		}
		else
		{
			ItemSerialCreateSend(aIndex, 226, lpObj->X, lpObj->Y, iMakeType, lpItem->m_Level, 0, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
		}

		if (NewDur <= 0)
		{
			return true;
		}

		lpItem->m_Durability = (float)NewDur;
		lpItem->m_State = 2;
		lpItem->Give = false;
		lpItem->live = true;
	}

	return false;
}

void GameProtocol::CGEventItemGetRequest(PMSG_EVENTITEM_GETREQUEST *lpMsg, int aIndex)
{
	int item_num, map_num;
	PMSG_EVENTITEM_GETRESULT pResult;
	int type;
	int level;
	int special;
	int NOption;
	char szItemName[50];
	CMapItem * lpItem;

	pResult.h.c = 0xC3;
	pResult.h.headcode = S2C_EVENT_INVENTORY;
	pResult.h.subcode = S2C_EVENTINV_ITEM_GET; // dump 140610DB0
	pResult.h.size = sizeof(pResult);
	memset(&pResult.Pad4, 0, sizeof(pResult) - sizeof(pResult.h));
	pResult.NumberH = lpMsg->NumberH;	// dump 140611013
	pResult.NumberL = lpMsg->NumberL;
	pResult.result = -1;

	if (!gObjIsConnected(aIndex))
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGEventItemGetRequest) gObjIsConnected(aIndex)  == FALSE");
		this->GCSendDisableReconnect(aIndex);
		//IOCP.CloseClient(aIndex);
		return;
	}

	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	if (gObj[aIndex].CloseType != -1)
		return;

	if (g_CMuRummyMng.IsMuRummyEventOn() == false && g_ConfigRead.data.common.EventInventoryOpen == false)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if (gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if (gObj[aIndex].DieRegen != 0)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if (g_NewPVP.IsObserver(gObj[aIndex]) == TRUE)
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	if (!::gObjFixEventInventoryPointer(aIndex))
		g_Log.Add("[Fix EventInv.Ptr] False Location - %s, %d", __FILE__, __LINE__);

	if (gObj[aIndex].pTransaction == TRUE)
	{
		g_Log.Add("[%s][%s] CGEventItemGetRequest() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);
		return;

	}

	if (g_GremoryCase.IsWaitingItemReward(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting EventItem Reward(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(&gObj[aIndex]) == true)
	{
		pResult.result = -1;
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGItemGetReq)", gObj[aIndex].AccountID, gObj[aIndex].Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	item_num = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if (MaxItemTypeRange(item_num) == FALSE)
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	map_num = gObj[aIndex].MapNumber;

	if (MAX_MAP_RANGE(map_num) == FALSE)
	{
		g_Log.Add("error-L3 : %s %d", __FILE__, __LINE__);
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)
		IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

		return;
	}

	lpItem = &MapC[map_num].m_cItem[item_num];

	if (lpItem->IsItem() == TRUE && lpItem->Give == false && lpItem->live == true)
	{
		type = lpItem->m_Type;
		level = lpItem->m_Level;
		special = lpItem->m_Special[0];
		NOption = lpItem->m_NewOption;
		strcpy(szItemName, lpItem->GetName());	// dump 1406110E8: the name of the get log
		LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(type);

		if (!pItemAttribute)
		{
			return;
		}

		if (pItemAttribute->ItemKindA != 11)
		{
			pResult.result = -1;
			// S22: the answer keeps its full size (dump)
			IOCP.DataSend(aIndex, (UCHAR*)&pResult, pResult.h.size);

			return;
		}

		// dump CGEventItemGetRequest: items of the CharacterItemDrop (CheckType 1/3 count here, back on a failed pick up)
		if (lpItem->m_iDropID != -1)
		{
			if (lpItem->m_bDropTaken == true || g_CharacterItemDrop.CanLoot(&gObj[aIndex], lpItem->m_iDropID) == false)
			{
				pResult.result = -1;
				// S22: the answer keeps its full size (dump)
				IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
				return;
			}

			lpItem->m_bDropTaken = true;
			g_CharacterItemDrop.PickUp(&gObj[aIndex], lpItem->m_iDropID);
		}

		// dump 14061118C..140611B98: the stacks of the event inventory, in the order of the dump. A full stack of 14,215 / 14,278 /
		// 14,444 becomes 14,216 / 14,244 / 14,445 (map 226) and 14,365 a 14,366 of the Gremory Case; the others only stack
		if (EventItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ITEMGET(14, 215), ITEMGET(14, 216)) == true ||
			EventItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ITEMGET(14, 278), ITEMGET(14, 244)) == true)
		{
			return;
		}

		if (lpItem->m_Type == ITEMGET(14, 277) || (lpItem->m_Type >= ITEMGET(14, 346) && lpItem->m_Type <= ITEMGET(14, 350)) ||
			(lpItem->m_Type >= ITEMGET(14, 88) && lpItem->m_Type <= ITEMGET(14, 90)))
		{
			if (EventItemGetOverlapStack(aIndex, map_num, item_num, lpItem, pResult) == true)
			{
				return;
			}
		}

		if (EventItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ITEMGET(14, 444), ITEMGET(14, 445)) == true)
		{
			return;
		}

		if (lpItem->m_Type == ITEMGET(14, 504) && EventItemGetOverlapStack(aIndex, map_num, item_num, lpItem, pResult) == true)
		{
			return;
		}

		if (EventItemGetCombineStack(aIndex, map_num, item_num, lpItem, pResult, ITEMGET(14, 365), -1) == true)
		{
			return;
		}

		if (lpItem->m_Type == ITEMGET(14, 100) && EventItemGetOverlapStack(aIndex, map_num, item_num, lpItem, pResult) == true)
		{
			return;
		}

		pResult.result = gObjEventInventoryInsertItemTemp(&gObj[aIndex], lpItem);

		if (pResult.result == 255)
		{
			pResult.result = -1;
			CancelDropPickUp(aIndex, lpItem);
			// S22: the answer keeps its full size (dump)

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		ItemByteConvert((LPBYTE)&pResult.Data[0], lpItem->m_Type, lpItem->m_Option1, lpItem->m_Option2,
			lpItem->m_Option3, lpItem->m_Level, lpItem->m_Durability, lpItem->m_NewOption,
			lpItem->m_SetOption, lpItem->m_JewelOfHarmonyOption, lpItem->m_ItemOptionEx, lpItem->m_SocketOption, lpItem->m_BonusSocketOption, 0);

		if (MapC[map_num].ItemGive(aIndex, item_num, false) == TRUE)
		{
			BYTE Ret = ::gObjEventInventoryInsertItem(aIndex, lpItem);

			if (Ret == 0xFF)
			{
				pResult.result = -1;
				CancelDropPickUp(aIndex, lpItem);
			}

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

			if (Ret == 0xFF)
			{
				this->GCEventInventoryItemListSend(aIndex);
			}
			else
			{
				BYTE NewOption[MAX_EXOPTION_SIZE];

				::ItemIsBufExOption(NewOption, (lpItem != NULL) ? (CItem*)&lpItem->m_Number : NULL);

				g_Log.Add("[%s][%s][%d]%d/%d Get serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d]Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", gObj[aIndex].AccountID, gObj[aIndex].Name, map_num,
					gObj[aIndex].X, gObj[aIndex].Y, lpItem->m_Number, szItemName, type,
					level, lpItem->m_Option1, lpItem->m_Option2, lpItem->m_Option3, (INT)lpItem->m_Durability,
					NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4], NewOption[5],
					NewOption[6], lpItem->m_SetOption, lpItem->m_ItemOptionEx >> 7,
					g_kJewelOfHarmonySystem.GetItemStrengthenOption((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL), g_kJewelOfHarmonySystem.GetItemOptionLevel((lpItem) ? ((CItem *)&lpItem->m_Number) : NULL),
					lpItem->m_BonusSocketOption);

				this->GCSendGetItemInfoForParty(aIndex, lpItem);

				// dump 140611F8B..140611FF1: Plugins\NoticeSystem.xml, the custom quest, then the Lua onEventItemGet
				if (g_NoticeSystem.IsItemNotice((CItem *)&lpItem->m_Number) == true)
				{
					g_NoticeSystem.SendItemNotice(&gObj[aIndex], (CItem *)&lpItem->m_Number);
				}

				g_CustomQuest.ItemGet(&gObj[aIndex], lpItem->m_Type, lpItem->m_Level);	// dump 1402D6F50

				LuaPlugin_OnEventItemGet(aIndex, Ret, lpItem->m_Type, lpItem->m_Level, (int)lpItem->m_Durability, lpItem->m_BonusSocketOption);	// dump 140629400
			}
		}

		else
		{
			pResult.result = -1;
			CancelDropPickUp(aIndex, lpItem);
			// S22: the answer keeps its full size (dump)

			IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	else
	{
		pResult.result = -1;
		// S22: the answer keeps its full size (dump)

		IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}
}

bool GameProtocol::CGEventItemDropRequest(PMSG_EVENTITEM_THROW *lpMsg, int aIndex)
{
	BOOL CopyItem = FALSE;
	BYTE NewOption[MAX_EXOPTION_SIZE];

	if (!PacketCheckTime(aIndex))
		return FALSE;

	if (gObj[aIndex].Type != OBJ_USER)
	{
		return FALSE;
	}

	PMSG_EVENTITEM_THROW_RESULT pResult;

	PHeadSubSetB((LPBYTE)&pResult, S2C_EVENT_INVENTORY, S2C_EVENTINV_ITEM_DROP, sizeof(pResult));
	pResult.Result = true;
	pResult.Ipos = lpMsg->Ipos;

	if (gObj[aIndex].m_IfState.use != 0)
	{
		if (gObj[aIndex].m_IfState.type != 3)
		{
			pResult.Result = false;
			return FALSE;
		}
	}

	if (gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,394));
		pResult.Result = false;
	}

	if (gObj[aIndex].CloseType != -1)
		pResult.Result = false;

	if (gObj[aIndex].m_bMapSvrMoveQuit == true)
	{
		g_Log.Add("[ANTI-HACK][Item Duplication] - Item Drop during MapServer Move [%s][%s]",
			gObj[aIndex].AccountID, gObj[aIndex].Name);
		pResult.Result = false;
	}

	if (!::gObjFixEventInventoryPointer(aIndex))
		g_Log.Add("[Fix EventInv.Ptr] False Location - %s, %d", __FILE__, __LINE__);

	if (gObj[aIndex].pTransaction == 1)
	{
		g_Log.Add("[%s][%s] CGEventItemDropRequest() Failed : Transaction == 1, IF_TYPE : %d",
			gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].m_IfState.type);
		pResult.Result = false;

		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpMsg->Ipos == 0xFF)
	{
		g_Log.Add("error:%s %d", __FILE__, __LINE__);
		pResult.Result = false;
	}

	if (lpMsg->Ipos < 0 || lpMsg->Ipos > MAIN_INVENTORY_SIZE - 1)
		pResult.Result = false;

	if (!gObjCanItemTouch(lpObj, 0))
		pResult.Result = false;

	if (!IsDumpItem(lpObj->pEventInventory[lpMsg->Ipos].m_Type))
		pResult.Result = false;

	LPITEM_ATTRIBUTE pItemAttribute = GetItemAttr(lpObj->pEventInventory[lpMsg->Ipos].m_Type);

	if (!pItemAttribute)
	{
		return false;
	}

	if (pItemAttribute->ItemKindA != 11)
		pResult.Result = false;

	if (pResult.Result == 1)
	{
		::ItemIsBufExOption(NewOption, &lpObj->pEventInventory[lpMsg->Ipos]);

		int map = lpObj->MapNumber;
		int type = lpObj->pEventInventory[lpMsg->Ipos].m_Type;
		int level = lpObj->pEventInventory[lpMsg->Ipos].m_Level;
		float dur = lpObj->pEventInventory[lpMsg->Ipos].m_Durability;
		BOOL bIsItem = lpObj->pEventInventory[lpMsg->Ipos].IsItem();
		BYTE Option1 = lpObj->pEventInventory[lpMsg->Ipos].m_Option1;
		BYTE Option2 = lpObj->pEventInventory[lpMsg->Ipos].m_Option2;
		BYTE Option3 = lpObj->pEventInventory[lpMsg->Ipos].m_Option3;
		BYTE NOption = lpObj->pEventInventory[lpMsg->Ipos].m_NewOption;
		UINT64 serial = lpObj->pEventInventory[lpMsg->Ipos].m_Number;
		int PetLevel = lpObj->pEventInventory[lpMsg->Ipos].m_PetItem_Level;
		UINT64 PetExp = lpObj->pEventInventory[lpMsg->Ipos].m_PetItem_Exp;
		BYTE SOption = lpObj->pEventInventory[lpMsg->Ipos].m_SetOption;
		BYTE btItemEffectEx = lpObj->pEventInventory[lpMsg->Ipos].m_ItemOptionEx;
		UINT64 serial2 = lpObj->pEventInventory[lpMsg->Ipos].m_Number;
		char szItemName[50] = "Item";
		BYTE JOHOption = g_kJewelOfHarmonySystem.GetItemStrengthenOption(&lpObj->pEventInventory[lpMsg->Ipos]);
		BYTE JOHOptionLevel = g_kJewelOfHarmonySystem.GetItemOptionLevel(&lpObj->pEventInventory[lpMsg->Ipos]);

		//Season 4 add-on
		BYTE SocketOption[5];
		BYTE SocketIndex;
		g_SocketOptionSystem.GetSocketOption(&lpObj->pEventInventory[lpMsg->Ipos], SocketOption, SocketIndex);
		memcpy(SocketOption, lpObj->pEventInventory[lpMsg->Ipos].m_SocketOption, sizeof(SocketOption));	// dump 140612540..14061257C: the 5 bytes of the item, any item

		// dump 1406125AD: only the serial search, S22 has no serial-0 item check (the 9.5 AntiHack.ini SerialZeroCheck)
		if (!::gObjEventInventorySearchSerialNum(lpObj, serial2))
		{
			CopyItem = TRUE;
			pResult.Result = false;
			bIsItem = FALSE;
		}

		if (bIsItem == TRUE)
		{
			strcpy(szItemName, lpObj->pEventInventory[lpMsg->Ipos].GetName());

			if (g_BagManager.SearchAndUseBag(lpObj->m_Index, BAG_COMMON, type, level) == true)
			{
				gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				g_Log.Add("[%s][%s][Used Item Bag (Event Inventory)] : (%d)(X:%d/Y:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y);
			}
	
			else if (type >= ITEMGET(14, 210) && type <= ITEMGET(14, 213))	// New Year monster summons (dump CGEventItemDropRequest)
			{
				if (NewYearSummonMonster(lpObj, g_ConfigRead.data.common.NewYearMonsterType[type - ITEMGET(14, 210)]) == TRUE)
				{
					gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				}
				else
				{
					pResult.Result = false;
				}
			}

			else if (type == ITEMGET(14, 244) && level == 0)	// EvoMon summoning book (dump 1403F4FB0)
			{
				if (g_EvoMonRenewal.UseEvoMonSummonBook(lpObj, 681) == true)
				{
					gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
					g_Log.Add("[%s][%s][%d]%d/%d EvoMon summoning book Item Serial:%I64d", lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial);
				}
				else
				{
					pResult.Result = false;
				}
			}

			else if (type == ITEMGET(13, 210) && level == 0)
			{
				gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_EGG_PETITEM, aIndex);

				g_Log.Add("[%s][%s][%d]%d/%d Egg of PetItem Item Serial:%I64d (%s:%d/level:%d/skill:%d/op2:%d/op3:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2, Option3);
			}

			else if (type == ITEMGET(13, 220) && level == 0)
			{
				gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_EGG_LUCKYBAG, aIndex);

				g_Log.Add("[%s][%s][%d]%d/%d Egg of LuckyBag Item Serial:%I64d (%s:%d/level:%d/skill:%d/op2:%d/op3:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2, Option3);
			}

			else if (type == ITEMGET(13, 221) && level == 0)
			{
				gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_EGG_FIREGHOST, aIndex);

				g_Log.Add("[%s][%s][%d]%d/%d Egg of FireGhost Item Serial:%I64d (%s:%d/level:%d/skill:%d/op2:%d/op3:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2, Option3);
			}

			else if (type == ITEMGET(13, 222) && level == 0)
			{
				gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
				g_BagManager.SearchAndUseBag(aIndex, BAG_EVENT, EVENTBAG_EGG_GOLDGOBLIN, aIndex);

				g_Log.Add("[%s][%s][%d]%d/%d Egg of GoldGoblin Item Serial:%I64d (%s:%d/level:%d/skill:%d/op2:%d/op3:%d)",
					lpObj->AccountID, lpObj->Name, lpObj->MapNumber, lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2, Option3);
			}

			else
			{
				if (MapC[map].ItemDrop(type, level, dur, lpMsg->px, lpMsg->py, Option1, Option2, Option3,
					NOption, SOption, serial2, aIndex, PetLevel, PetExp, btItemEffectEx, SocketOption, SocketIndex, 0,
					lpObj->pEventInventory[lpMsg->Ipos].m_btDropFlag) == TRUE)
				{
					gObjEventInventoryDeleteItem(aIndex, lpMsg->Ipos);
					pResult.Result = true;

					g_Log.Add("[%s][%s][%d]%d/%d Throw away Serial:%I64d [%s][%d][%d][%d][%d][%d] dur:[%d] Ex:[%d,%d,%d,%d,%d,%d,%d] Set:[%d] 380:[%d] HO:[%d,%d] E:[%d]", lpObj->AccountID, lpObj->Name, lpObj->MapNumber,
						lpObj->X, lpObj->Y, serial, szItemName, type, level, Option1, Option2,
						Option3, (int)dur, NewOption[0], NewOption[1], NewOption[2], NewOption[3], NewOption[4],
						NewOption[5], NewOption[6], SOption, btItemEffectEx >> 7, JOHOption, JOHOptionLevel,
						gObj[aIndex].pEventInventory[lpMsg->Ipos].m_BonusSocketOption);
				}

				else
				{
					pResult.Result = false;
				}
			}
		}

		else
		{
			pResult.Result = false;
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pResult, pResult.h.size);

	if (CopyItem != FALSE)
	{
		this->GCEventInventoryItemListSend(aIndex);
	}
}

void GameProtocol::GCEventInventoryItemListSend(int aIndex)
{
	PMSG_INVENTORYLISTCOUNT pMsgILC;
	PMSG_INVENTORYLIST pMsgIL;
	int sOfs = sizeof(PMSG_INVENTORYLISTCOUNT);
	int pMsgILSize = sizeof(PMSG_INVENTORYLIST);
	BYTE sendBuf[4096];
	LPOBJ lpObj = &gObj[aIndex];
	int itemcount = 0;

	for (int n = 0; n<EVENT_INVENTORY_SIZE; n++)
	{
		if (lpObj->pEventInventory[n].IsItem() == TRUE)
		{
			if (lpObj->pEventInventory[n].m_bItemExist == false)
			{
				continue;
			}

			pMsgIL.Pos = n;
			ItemByteConvert(pMsgIL.ItemInfo, lpObj->pEventInventory[n]);
			memcpy(&sendBuf[sOfs], &pMsgIL, pMsgILSize);
			itemcount++;
			sOfs += pMsgILSize;
		}
	}

	pMsgILC.h.c = 0xC4;
	pMsgILC.h.headcode = S2C_EVENT_INVENTORY;
	pMsgILC.subcode = S2C_EVENTINV_ITEM_LIST; // dump 1406129C0
	pMsgILC.h.sizeH = SET_NUMBERH(sOfs);
	pMsgILC.h.sizeL = SET_NUMBERL(sOfs);
	pMsgILC.Count = itemcount;
	memcpy(sendBuf, &pMsgILC, sizeof(PMSG_INVENTORYLISTCOUNT));

	IOCP.DataSend(aIndex, sendBuf, sOfs);
}

void GameProtocol::GCEventItemDurSend(int aIndex, BYTE pos, BYTE dur)
{
	PMSG_EVENTITEM_DUR pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_EVENT_INVENTORY, S2C_EVENTINV_ITEM_DUR, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Dur = dur;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}

void GameProtocol::GCEventInvenItemOneSend(int aIndex, int pos, BYTE btSubCode)
{
	if (!gObj[aIndex].pEventInventory[pos].IsItem())
		return;

	PMSG_EVENT_INVEN_ITEM_MOD pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	PHeadSubSetB((LPBYTE)&pMsg, S2C_EVENT_INVENTORY, btSubCode, sizeof(pMsg));	// was 4D:05
	pMsg.Pos = pos;
	ItemByteConvert(pMsg.ItemInfo, gObj[aIndex].pEventInventory[pos]);

	IOCP.DataSend(aIndex, (UCHAR *)&pMsg, pMsg.h.size);
}

void GameProtocol::GCEventInventoryItemDeleteSend(int aIndex, BYTE pos, unsigned char flag)
{
	PMSG_EVENTINVENTORY_DELETE pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_EVENT_INVENTORY, S2C_EVENTINV_ITEM_DELETE, sizeof(pMsg));
	pMsg.IPos = pos;
	pMsg.Flag = flag;

	IOCP.DataSend(aIndex, (UCHAR*)&pMsg, pMsg.h.size);
}

void GameProtocol::GCResSendExpEventInfo(int aIndex)
{
	PMSG_RES_EXPEVENTINFO pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xBF, 0x52, sizeof(pMsg));

	pMsg.wPCBangRate = 0;
	pMsg.wExpRate = g_ExpManager.GetEventExp() / g_ExpManager.GetStaticExp() * 100.0;

	if ( pMsg.wExpRate >= 100 )	// dump 140612E99
	{
		pMsg.wExpRate -= 100;
	}

	// dump 140612EA8: VIP experience bonus of the character category as a rate over the static experience
	short sVipRate = (short)(((double)g_VipSystem.GetExpBonus(&gObj[aIndex]) + g_ExpManager.GetStaticExp()) / g_ExpManager.GetStaticExp() * 100.0 - 100.0);
	pMsg.wVipExpRate = (sVipRate < 0) ? 0 : sVipRate;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 14061F390: C1 79:00 with 0, sent to the character entering the game (JGGetCharacterInfo 1403B5699)
#pragma pack (1)
struct PMSG_PLAYTIME_INIT
{
	PBMSG_HEAD2 h;	// C1:79:00
	BYTE btValue;	// 4 (always 0)
};
static_assert(sizeof(PMSG_PLAYTIME_INIT) == 5, "PMSG_PLAYTIME_INIT must be 5 bytes");
#pragma pack ()

#pragma pack (1)
struct PMSG_SERVER_TIME
{
	PBMSG_HEAD2 h;	// C1:FA:08
	BYTE btHour;	// 4
	BYTE btMinute;	// 5
	BYTE btSecond;	// 6
};
static_assert(sizeof(PMSG_SERVER_TIME) == 7, "PMSG_SERVER_TIME must be 7 bytes");
#pragma pack ()

// dump 14061F4E0: C1 FA:08 (7 bytes) with the local time of the server, answer to the live packet
void GCSendServerTime(int aIndex)
{
	PMSG_SERVER_TIME pMsg;
	SYSTEMTIME st;

	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x08, sizeof(pMsg));
	GetLocalTime(&st);
	pMsg.btHour = (BYTE)st.wHour;
	pMsg.btMinute = (BYTE)st.wMinute;
	pMsg.btSecond = (BYTE)st.wSecond;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

#pragma pack (1)
struct PMSG_PERSONAL_STORE_STATE
{
	PBMSG_HEAD2 h;	// C1:FA:A8
	BYTE btEnable;	// 4
};
static_assert(sizeof(PMSG_PERSONAL_STORE_STATE) == 5, "PMSG_PERSONAL_STORE_STATE must be 5 bytes");
#pragma pack ()

// dump 1406194D0: C1 FA:A8 (5 bytes) at the game entry; the dump sends byte +8 of the personal store manager
// (0x141994C98, the CPersonalStore EDS answers are dispatched on it), taken here as its enable flag
void GCSendPersonalStoreState(int aIndex, BYTE btEnable)
{
	PMSG_PERSONAL_STORE_STATE pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0xA8, sizeof(pMsg));
	pMsg.btEnable = btEnable;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// dump 1402E3E90: C1 F6:56 (4 bytes) when the character arrives after a MuQuest / GuideQuest move
void GCQuestMoveArrived(int aIndex)
{
	PBMSG_HEAD2 pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xF6, 0x56, sizeof(pMsg));
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GCSendPlayTimeInit(int aIndex)
{
	PMSG_PLAYTIME_INIT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0x79, 0x00, sizeof(pMsg));
	pMsg.btValue = 0;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// Local SDK BF:6A boundary around S22 IGC.GameServer_R_dump.exe
// sub_1404C1B30/sub_1404C3790: validate physical length and bind the actual
// same-map NPC once. Preserve the Renewal/League dispatch split.
void GameProtocol::CGReq_ITL_Relics(PMSG_REQ_ITL_RELATE_RELICS* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(PMSG_REQ_ITL_RELATE_RELICS) || lpMsg->h.size < sizeof(PMSG_REQ_ITL_RELATE_RELICS) || lpMsg->h.size > iSize || lpMsg->h.c != 0xC1 || lpMsg->h.headcode != 0xBF || lpMsg->h.subcode != 0x6A)
	{
		return;
	}
	if(!ObjectMaxRange(iIndex))
	{
		return;
	}

	if(!gObjIsConnected(iIndex))
	{
		return;
	}

	if(!lpMsg)
	{
		return;
	}

	WORD NpcNumber = MAKE_NUMBERW(lpMsg->NumberH, lpMsg->NumberL);

	if(NpcNumber >= g_ConfigRead.server.GetObjectMax())
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	LPOBJ lpNpc = &gObj[NpcNumber];

	if(lpObj->Type != OBJ_USER || lpObj->m_PlayerData == NULL || lpNpc->Class != lpMsg->wNpcType)
	{
		return;
	}

	if(lpObj->MapNumber != lpNpc->MapNumber)
	{
		return;
	}

	g_Log.Add("[ ITL ][ ITR ][ActRelicsGetOrRegister] NpcIndex:%d,byPrePacket:%d,byAct:%d,wNpcType:%d",
			  NpcNumber, lpMsg->byPrePacket, lpMsg->byAct, lpMsg->wNpcType);

	if(IT_MAP_RANGE(lpObj->MapNumber))
	{
		g_IT_Event.ActRelicsGetOrRegister(lpNpc, lpObj, lpObj->MapNumber, lpMsg->byPrePacket, lpMsg->byAct, lpMsg->wNpcType);
	}

	else if(ITL_MAP_RANGE(lpObj->MapNumber)) // dump CGReq_ITL_Relics -> 1404C3790
	{
		g_IllusionTempleLeagueEvent.ActRelicsGetOrRegister(lpNpc, lpObj, lpObj->MapNumber, lpMsg->byPrePacket, lpMsg->byAct, lpMsg->wNpcType);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140614810: original platform and mode route, with current member storage and one validated role for the reported trouble user.
void GameProtocol::CG_Req_Enter_ITR(PMSG_REQ_ENTER_ITR* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(PMSG_REQ_ENTER_ITR) || lpMsg->h.size < sizeof(PMSG_REQ_ENTER_ITR) || lpMsg->h.size > iSize || lpMsg->h.c != 0xC1 || lpMsg->h.headcode != 0xBF || lpMsg->h.subcode != 0x70)
	{
		return;
	}
	if(!ObjectMaxRange(iIndex))
	{
		return;
	}

	LPOBJ lpUser = &gObj[iIndex];
	if(lpUser->Type != OBJ_USER || lpUser->Connected != PLAYER_PLAYING || lpUser->m_PlayerData == NULL || lpUser->pInventory == NULL)
	{
		return;
	}

	g_EventMapPoint.ResetPoint(lpUser); // dump 140614810

	// dump 140614810: only next to the ITR NPC of the Loren Market (market server, 16..36 / 226..246, 1404C2550), from anywhere
	// else the user goes to the gate 698
	if(g_ConfigRead.server.GetServerType() != SERVER_MARKET || lpUser->MapNumber != MAP_INDEX_LORENMARKET ||
	   lpUser->X < 16 || lpUser->X > 36 || lpUser->Y < 226 || lpUser->Y > 246)
	{
		gObjMoveGate(iIndex, 698);
		return;
	}

	_ITL_AnswerEnter pResult{};
	PHeadSubSetB((LPBYTE)&pResult, 0xBF, 0x70, sizeof(pResult));
	memset(pResult.Name, 0x00, sizeof(pResult.Name));

	// the entry limit of the requester before the party / alone checks: 23 not loaded yet (asked again), 24 limit reached
	int iEnterCheck = g_EventMapPoint.CheckEnterLimit(lpUser, EVENTMAP_ILLUSIONTEMPLE);

	if(iEnterCheck != EVENTMAP_ENTER_OK)
	{
		pResult.bReason = (iEnterCheck == EVENTMAP_ENTER_NOT_LOADED) ? 23 : 24;
		memcpy(pResult.Name, lpUser->Name, MAX_ACCOUNT_LEN);
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("[ ITR ] Req Enter Fail NAME:%s,reason:%d", lpUser->Name, pResult.bReason);
		return;
	}

	if(g_IT_Event.IsCanEnterTiming() == false)
	{
		pResult.bReason = 8;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(g_IT_Event.m_bITR_AlternativeMode == true)
	{
		this->CG_Req_Enter_ITR_Alone(iIndex);
		return;
	}

	if(lpUser->PartyNumber < 0)
	{
		pResult.bReason = 1;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(gParty.Isleader(lpUser->PartyNumber, iIndex, lpUser->DBNumber) == false)
	{
		pResult.bReason = 3;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(gParty.GetCount(lpUser->PartyNumber) < g_IT_Event.m_iITR_MinUserInParty)
	{
		pResult.bReason = 4;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	if(gParty.GetPKPartyPenalty(lpUser->PartyNumber) >= 5)
	{
		pResult.bReason = 12;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int PartyUsersIndex = 0;
	BOOL bResult = this->EnterITRCheckUser(iIndex, PartyUsersIndex);

	if(bResult != 0)
	{
		pResult.bReason = bResult;
		if(ObjectMaxRange(PartyUsersIndex) != FALSE)
		{
			LPOBJ lpTrouble = &gObj[PartyUsersIndex];
			memcpy(pResult.Name, lpTrouble->Name, MAX_ACCOUNT_LEN + 1);
		}
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);

		if(iIndex != PartyUsersIndex)
		{
			IOCP.DataSend(PartyUsersIndex, (LPBYTE)&pResult, pResult.h.size);
		}

		return;
	}

	BYTE bySlotNum = -1;
	int nEnterIllusionIndex = g_IT_Event.CheckEnterLevel(iIndex);
	BYTE byMapNumber = g_IT_Event.Find_EmptySlot(lpUser->PartyNumber, bySlotNum, nEnterIllusionIndex);

	if(byMapNumber >= 5)
	{
		pResult.bReason = 14;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	BOOL bUpdateOk = g_IT_Event.Update_PartyInfo(byMapNumber, bySlotNum, lpUser->PartyNumber, iIndex);

	if(bUpdateOk != 0)
	{
		g_Log.Add("[ITR][Update_PartyInfo] ERRORcode:%d,NAME:%s,partyindex:%d",
				  bUpdateOk, lpUser->Name, lpUser->PartyNumber);

		pResult.bReason = -1;
		memcpy(pResult.Name, lpUser->Name, MAX_ACCOUNT_LEN + 1);
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}

	int dbnumber = 0;
	int useridx;

	for(int i = 0; i < MAX_USER_IN_PARTY; i++)
	{
		if(gParty.GetIndexUser(lpUser->PartyNumber, i, useridx, dbnumber) == FALSE)
		{
			pResult.bReason = 13;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}

		if(ObjectMaxRange(useridx) != FALSE)
		{
			LPOBJ lpMember = &gObj[useridx];
			if(lpMember->Connected != PLAYER_PLAYING || lpMember->Type != OBJ_USER || lpMember->PartyNumber != lpUser->PartyNumber || lpMember->DBNumber != dbnumber)
			{
				continue;
			}
			pResult.bReason = 0;
			memcpy(pResult.Name, lpUser->Name, MAX_ACCOUNT_LEN + 1);
			IOCP.DataSend(useridx, (LPBYTE)&pResult, pResult.h.size);
		}
	}
}

// S22 IGC.GameServer_R_dump.exe sub_140615230: original consent/admission, with current roster/DB identity and repeated-entry protection. Gate owns map mutation; failed local move cancels its new entry.
void GameProtocol::CG_ReqAcceptEnterITR(PMSG_REQ_ACCEPTENTER_ITR* lpMsg, int iIndex, int iSize)
{
	if(lpMsg == NULL || iSize < sizeof(PMSG_REQ_ACCEPTENTER_ITR) || lpMsg->h.size < sizeof(PMSG_REQ_ACCEPTENTER_ITR) || lpMsg->h.size > iSize || lpMsg->h.c != 0xC1 || lpMsg->h.headcode != 0xBF || lpMsg->h.subcode != 0x71 || ObjectMaxRange(iIndex) == FALSE)
	{
		return;
	}
	LPOBJ lpUser = &gObj[iIndex];
	if(lpUser->Type != OBJ_USER || lpUser->Connected != PLAYER_PLAYING || lpUser->m_PlayerData == NULL || lpUser->pInventory == NULL || g_IT_Event.m_bITR_AlternativeMode)
	{
		return;
	}
	int iParty = lpUser->PartyNumber;
	if(gParty.IsParty(iParty) == FALSE)
	{
		return;
	}
	BYTE btTemple = 0xFF;
	BYTE btSlot = 0xFF;
	if(g_IT_Event.Find_ExistingPartyInfo(iParty, btTemple, btSlot) != 0 || btTemple >= 5 || btSlot >= 2)
	{
		return;
	}
	_ITR_AcceptEnter pResult{};
	PHeadSubSetB((LPBYTE)&pResult, 0xBF, 0x71, sizeof(pResult));
	memcpy(pResult.Name, lpUser->Name, MAX_ACCOUNT_LEN);
	if(lpMsg->byEnterOK != 0)
	{
		g_IT_Event.Delete_PartyInfo(iParty);
		gParty.ClearPartyAuthITR(iParty);
		pResult.byError = 0xFF;
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		return;
	}
	if(gParty.EnterITR_PartyAuth(iParty, iIndex) == FALSE)
	{
		return;
	}
	if(gParty.AllAgreeEnterITR(iParty) == FALSE)
	{
		return;
	}
	int iTrouble = iIndex;
	BYTE btError = this->EnterITRCheckUser(iIndex, iTrouble);
	if(btError != 0)
	{
		pResult.byError = btError;
		if(ObjectMaxRange(iTrouble) != FALSE)
		{
			LPOBJ lpTrouble = &gObj[iTrouble];
			memcpy(pResult.Name, lpTrouble->Name, MAX_ACCOUNT_LEN);
		}
	}
	for(int i = 0; i < MAX_USER_IN_PARTY; i++)
	{
		int iMember = -1;
		int iDBNumber = -1;
		if(gParty.GetIndexUser(iParty, i, iMember, iDBNumber) == FALSE || ObjectMaxRange(iMember) == FALSE)
		{
			continue;
		}
		LPOBJ lpMember = &gObj[iMember];
		if(lpMember->Type != OBJ_USER || lpMember->Connected != PLAYER_PLAYING || lpMember->m_PlayerData == NULL || lpMember->PartyNumber != iParty || lpMember->DBNumber != iDBNumber)
		{
			continue;
		}
		if(btError != 0)
		{
			IOCP.DataSend(iMember, (LPBYTE)&pResult, pResult.h.size);
			continue;
		}
		if(gParty.m_PartyS[iParty].bITRWithYouOk[i] == FALSE || lpMember->m_nITR_Index >= 0)
		{
			continue;
		}
		if(g_IT_Event.Enter_ITR(iMember, btTemple, btSlot) == FALSE)
		{
			continue;
		}
		BOOL bMoved = gObjMoveGate(iMember, btTemple + 142);
		pResult.byError = bMoved ? 0 : 0xFF;
		memcpy(pResult.Name, lpMember->Name, MAX_ACCOUNT_LEN);
		IOCP.DataSend(iMember, (LPBYTE)&pResult, pResult.h.size);
		if(bMoved == FALSE)
		{
			g_IT_Event.Leave_ITR(iMember, btTemple + 45);
		}
	}
	if(btError != 0)
	{
		g_IT_Event.Delete_PartyInfo(iParty);
		gParty.ClearPartyAuthITR(iParty);
	}
}

// Local split of S22 IGC.GameServer_R_dump.exe sub_140614810 alternative
// branch: original invitation/errors. SDK gate failure replies FF and
// cancels the reserved roster before any invitation is consumed.
void GameProtocol::CG_Req_Enter_ITR_Alone(int iIndex)
{
	if(ObjectMaxRange(iIndex) == FALSE)
	{
		return;
	}
	LPOBJ lpObj = &gObj[iIndex];
	if(lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_PLAYING || lpObj->m_PlayerData == NULL || lpObj->pInventory == NULL || g_IT_Event.IsCanEnterTiming() == false)
	{
		return;
	}

	_ITL_AnswerEnter pResult{};
	PHeadSubSetB((LPBYTE)&pResult, 0xBF, 0x70, sizeof(pResult));
	memset(pResult.Name, 0x00, sizeof(pResult.Name));
	memcpy(pResult.Name, lpObj->Name, MAX_ACCOUNT_LEN);
	pResult.bReason = 0;

	int iTempleIndex = g_IT_Event.CheckEnterLevel(iIndex);
	int iEnterCheck = g_EventMapPoint.CheckEnterLimit(lpObj, EVENTMAP_ILLUSIONTEMPLE);

	if(iTempleIndex == -1)
	{
		pResult.bReason = 5;
	}
	else if(lpObj->MapNumber != MAP_INDEX_LORENMARKET && IT_MAP_RANGE(lpObj->MapNumber) == FALSE)
	{
		pResult.bReason = 10;
	}
	else if(iEnterCheck == EVENTMAP_ENTER_NOT_LOADED)
	{
		pResult.bReason = 23;
	}
	else if(iEnterCheck != EVENTMAP_ENTER_OK)
	{
		pResult.bReason = 24;
	}
	else if(g_IT_Event.CheckWearingMOPH(iIndex) == TRUE)
	{
		pResult.bReason = 7;
	}
	else if(lpObj->m_IfState.use && lpObj->m_IfState.type != 12)
	{
		pResult.bReason = 11;
	}
	else if(lpObj->m_PK_Level >= 4)
	{
		pResult.bReason = 12;
	}
	else if(gObjDuelCheck(lpObj) == TRUE)
	{
		pResult.bReason = 15;
	}
	else if(lpObj->m_PlayerData->lpGuild != NULL && lpObj->m_PlayerData->lpGuild->WarState == TRUE)
	{
		pResult.bReason = 16;
	}

	if(pResult.bReason != 0)
	{
		IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
		g_Log.Add("[ ITR ] Req Enter Fail NAME:%s,reason:%d", lpObj->Name, pResult.bReason);
		return;
	}

	int iInvitationPos = -1;

	if(g_IT_Event.m_bITR_RequireInvitation == true)
	{
		for(int i = INVENTORY_BAG_START; i < MAIN_INVENTORY_SIZE; i++)
		{
			if(lpObj->pInventory[i].IsItem() == TRUE && lpObj->pInventory[i].m_Type == ITEMGET(13, 51) && lpObj->pInventory[i].m_Level == 0 && lpObj->pInventory[i].m_Durability > 0.0f)
			{
				iInvitationPos = i;
				break;
			}
		}

		if(iInvitationPos == -1)
		{
			this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID, 817), iIndex, 1);
			pResult.bReason = -1;
			IOCP.DataSend(iIndex, (LPBYTE)&pResult, pResult.h.size);
			return;
		}
	}

	if(g_IT_Event.Enter_ITR(iIndex, iTempleIndex, 0) == FALSE)
	{
		return;
	}

	_ITR_AcceptEnter pEnter{};
	PHeadSubSetB((LPBYTE)&pEnter, 0xBF, 0x71, sizeof(pEnter));
	pEnter.byError = 0;
	memset(pEnter.Name, 0x00, sizeof(pEnter.Name));
	memcpy(pEnter.Name, lpObj->Name, MAX_ACCOUNT_LEN);
	BOOL bMoved = gObjMoveGate(iIndex, iTempleIndex + 142);
	pEnter.byError = bMoved ? 0 : 0xFF;
	IOCP.DataSend(iIndex, (LPBYTE)&pEnter, pEnter.h.size);

	if(bMoved == FALSE)
	{
		g_IT_Event.Leave_ITR(iIndex, iTempleIndex + 45);
		return;
	}
	if(iInvitationPos != -1)
	{
		g_EventMapPoint.UseEventItem(lpObj, iInvitationPos);
	}
}

// S22 IGC.GameServer_R_dump.exe sub_1406156E0: preserve original party error codes; bind every current member once after index/DB validation, including pet sentinel bounds.
BYTE GameProtocol::EnterITRCheckUser(int iIndex, int& TroubleUserIndex)
{
	TroubleUserIndex = iIndex;
	if(ObjectMaxRange(iIndex) == FALSE)
	{
		return 13;
	}
	LPOBJ lpLeader = &gObj[iIndex];
	if(lpLeader->Type != OBJ_USER || lpLeader->Connected != PLAYER_PLAYING || lpLeader->m_PlayerData == NULL || gParty.IsParty(lpLeader->PartyNumber) == FALSE)
	{
		return 13;
	}
	int iTemple = g_IT_Event.CheckEnterLevel(iIndex);
	if(iTemple < 0 || iTemple >= 5)
	{
		return 5;
	}
	for(int i = 0; i < MAX_USER_IN_PARTY; i++)
	{
		int iMember = -1;
		int iDBNumber = -1;
		if(gParty.GetIndexUser(lpLeader->PartyNumber, i, iMember, iDBNumber) == FALSE)
		{
			return 13;
		}
		if(ObjectMaxRange(iMember) == FALSE)
		{
			continue;
		}
		TroubleUserIndex = iMember;
		LPOBJ lpMember = &gObj[iMember];
		if(lpMember->Type != OBJ_USER || lpMember->Connected != PLAYER_PLAYING || lpMember->m_PlayerData == NULL || lpMember->pInventory == NULL || lpMember->DBNumber != iDBNumber || lpMember->PartyNumber != lpLeader->PartyNumber)
		{
			return 13;
		}
		if(lpMember->MapNumber != MAP_INDEX_LORENMARKET && IT_MAP_RANGE(lpMember->MapNumber) == FALSE)
		{
			return 10;
		}
		if(g_EventMapPoint.CheckEnterLimit(lpMember, EVENTMAP_ILLUSIONTEMPLE) != EVENTMAP_ENTER_OK)
		{
			return 13;
		}
		if(g_IT_Event.CheckEnterLevel(iMember) != iTemple)
		{
			return 5;
		}
		if(g_IT_Event.CheckWearingMOPH(iMember) == TRUE)
		{
			return 7;
		}
		if(lpMember->m_IfState.use && lpMember->m_IfState.type != 12)
		{
			return 11;
		}
		if(lpMember->m_PK_Level >= 4)
		{
			return 12;
		}
		if(gObjDuelCheck(lpMember) == TRUE)
		{
			return 15;
		}
		if(lpMember->m_PlayerData->lpGuild != NULL && lpMember->m_PlayerData->lpGuild->WarState == TRUE)
		{
			return 16;
		}
		if(lpMember->m_btInvenPetPos < INVENTORY_SIZE)
		{
			CItem* lpPet = &lpMember->pInventory[lpMember->m_btInvenPetPos];
			if(lpPet->m_Type == ITEMGET(13, 3) || lpPet->m_Type == ITEMGET(13, 2) || lpPet->m_Type == ITEMGET(13, 37))
			{
				return 17;
			}
		}
	}
	return 0;
}

void GameProtocol::GCSendRareItemPriceInfo(int aIndex)
{
	PMSG_RAREITEMPIRCESEND pMsg;
	memset(&pMsg, 0, sizeof(pMsg));
	pMsg.h.set((LPBYTE)&pMsg, 0xFA, 0xA4, sizeof(pMsg));	// dump 140615B3B: 84 bytes

	pMsg.btItemSellPriceDivisor = g_ConfigRead.itemPrices.btItemSellPriceDivisor;
	pMsg.iJewelOfBlessPrice = g_ConfigRead.itemPrices.iJewelOfBlessPrice;
	pMsg.iJewelOfSoulPrice = g_ConfigRead.itemPrices.iJewelOfSoulPrice;;
	pMsg.iJewelOfChaosPrice = g_ConfigRead.itemPrices.iJewelOfChaosPrice;
	pMsg.iCrestOfMonarchPrice = g_ConfigRead.itemPrices.iCrestOfMonarchPrice;
	pMsg.iJewelOfCreationPrice = g_ConfigRead.itemPrices.iJewelOfCreationPrice;
	pMsg.iLochFeatherPrice = g_ConfigRead.itemPrices.iLochFeatherPrice;
	pMsg.iWereRabbitEggPrice = g_ConfigRead.itemPrices.iWereRabbitEggPrice;
	pMsg.iJewelOfGuardianPrice = g_ConfigRead.itemPrices.iJewelOfGuardianPrice;
	pMsg.iJewelOfLifePrice = g_ConfigRead.itemPrices.iJewelOfLifePrice;
	pMsg.iElementalRuneBuyPrice = g_ConfigRead.itemPrices.iElementalRuneBuyPrice;
	pMsg.iElementalRuneSellPrice = g_ConfigRead.itemPrices.iElementalRuneSellPrice;
	memcpy(pMsg.fValueMultiplier, g_ConfigRead.itemPrices.fValueMultiplier, sizeof(pMsg.fValueMultiplier));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::GCSendDisableReconnect(int aIndex)
{
	PMSG_DISABLE_RECONNECT pMsg;

	pMsg.h.set((LPBYTE)&pMsg,0xFA,sizeof(pMsg));
	pMsg.subcode = 0xA5;

	for(int i=0;i<100;i++)
	{
		pMsg.Trash[i] = rand()%0xFF;
	}

	// dump 140615C09..140615C21: the disconnect timer starts only once; more FA:A5 do not push the disconnect back
	if ( gObj[aIndex].m_dwDCTimer == 0 )
	{
		gObj[aIndex].m_dwDCTimer = GetTickCount64();
	}

	IOCP.DataSend(aIndex,(LPBYTE)&pMsg,sizeof(pMsg));

}
void GameProtocol::GCSendDisableReconnectSystem(int aIndex)
{
	PMSG_DISABLE_RECONNECT pMsg;

	pMsg.h.set((LPBYTE)&pMsg,0xFA,sizeof(pMsg));
	pMsg.subcode = 0xA7;

	for(int i=0;i<100;i++)
	{
		pMsg.Trash[i] = rand()%0xFF;
	}

	//gObj[aIndex].m_dwDCTimer = GetTickCount64();

	IOCP.DataSend(aIndex,(LPBYTE)&pMsg,sizeof(pMsg));

}
void GameProtocol::CGReqUBFMyCharacterInfo(PMSG_REQ_UBF_INFO *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (lpMsg->btUBFKind == 0)
	{
		g_UnityBattleField.GDReqCheckJoinedUnityBattleField(iIndex, g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE, 0);
	}
}

void GameProtocol::CGReqUBFJoin(PMSG_REQ_UBF_JOIN *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (lpMsg->btUBFKind == 0)
	{
		g_UnityBattleField.GDReqJoinUnityBattleField(iIndex);
	}
}

void GameProtocol::CGReqUBFCancel(PMSG_REQ_UBF_CANCEL *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (lpMsg->btCanceled == 1)
	{
		g_UnityBattleField.GDReqCancelUnityBattleField(iIndex, 1);
	}
}

void GameProtocol::CGReqUBFGetRealName(PMSG_REQ_UBF_REAL_NAME *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (lpMsg->btRequest == 1)
	{
		g_UnityBattleField.GDReqGetRealNameAndServerCode(iIndex);
	}
}

void GameProtocol::CGReqUBFGetReward(PMSG_REQ_GET_REWARD *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	g_UnityBattleField.GDReqUBFGetReward(iIndex, lpMsg->btBattleKind);
}

void GameProtocol::CGReqDSFSchedule(int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (!gObjIsConnected(iIndex))
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		return;
	}

	if (gObj[iIndex].MapNumber != MAP_INDEX_LORENMARKET)
	{
		return;
	}

	g_DevilSquareFinal.ReqDSFSchedule(iIndex);
}

void GameProtocol::CGReqDSFEnter(int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	PMSG_ANS_DSF_ENTER pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xDB, 0x01, sizeof(pMsg));

	memset(pMsg.Name, 0x00, sizeof(pMsg.Name));
	pMsg.btDSFType = g_DevilSquareFinal.m_nDSF_TYPE;

	if (g_DevilSquareFinal.m_btDSFCurState != 0)
	{
		pMsg.btResult = 8;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (g_DevilSquareFinal.m_bEntrance == false)
	{
		pMsg.btResult = 8;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (gParty.GetLorenMarketUserCount(gObj[iIndex].PartyNumber) != 2)
	{
		g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] EnterError : Party User is not in RorenMarket",
			gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld);

		pMsg.btResult = 10;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (gParty.GetPKPartyPenalty(gObj[iIndex].PartyNumber) >= 5)
	{
		pMsg.btResult = 12;
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	int PartyUsersIndex = 0;
	BOOL bResult = this->EnterDSFCheckUser(iIndex, PartyUsersIndex);

	if (bResult != 0)
	{
		pMsg.btResult = bResult;
		memcpy(pMsg.Name, gObj[PartyUsersIndex].Name, MAX_ACCOUNT_LEN+1);
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

		if (PartyUsersIndex != iIndex)
		{
			IOCP.DataSend(PartyUsersIndex, (LPBYTE)&pMsg, pMsg.h.size);
		}

		return;
	}

	BOOL bExistAlready = g_DevilSquareFinal.IsAlreadyExistUserInDSF(iIndex);

	if (bExistAlready != FALSE)
	{
		g_DevilSquareFinal.DeletePartyByIndex(iIndex);
	}

	if (g_DevilSquareFinal.m_nDSF_TYPE == 1)
	{
		BYTE btSlotNum = -1;
		BYTE btRet = g_DevilSquareFinal.Find_EmptyPartySlot(gObj[iIndex].PartyNumber, btSlotNum);

		if (btRet >= 0xFE)
		{
			pMsg.btResult = 14;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		BOOL bUpdateOk = g_DevilSquareFinal.SetParty(btSlotNum, 1, gObj[iIndex].PartyNumber, iIndex);

		if (bUpdateOk != FALSE)
		{
			g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] ERROR code:%d",
				gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld, bUpdateOk);

			pMsg.btResult = -1;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		int dbnumber = 0, useridx = -1;

		for (int i = 0; i < 2; i++)
		{
			BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);

			if (bError == FALSE)
			{
				pMsg.btResult = 13;
				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if (useridx > 0)
			{
				pMsg.btResult = 0;
				memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
				IOCP.DataSend(useridx, (LPBYTE)&pMsg, pMsg.h.size);

				g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] Request DSF Enter Success And Ask To Party Member, DSFType : %d",
					gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, 
					gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld,
					g_DevilSquareFinal.m_nDSF_TYPE);
			}
		}
	}

	else if (g_DevilSquareFinal.m_nDSF_TYPE == 2)
	{
		int dbnumber = 0;
		int useridx = -1;
		WORD wServerCode1 = -1;
		WORD wServerCode2 = -1;
		char szUserName1[MAX_ACCOUNT_LEN+1];
		char szUserName2[MAX_ACCOUNT_LEN+1];

		for (int i = 0; i < 2; i++)
		{
			BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);

			if (bError == FALSE)
			{
				pMsg.btResult = 13;
				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if (useridx > 0)
			{
				if (i == 0)
				{
					memcpy(szUserName1, gObj[useridx].m_PlayerData->m_NameConvertOfUBF.ConvertNameToRealName(gObj[useridx].Name), MAX_ACCOUNT_LEN+1);
					wServerCode1 = gObj[useridx].m_PlayerData->m_NameConvertOfUBF.FindServerCodeAtCharacterName(gObj[useridx].Name);
				}

				else if (i == 1)
				{
					memcpy(szUserName2, gObj[useridx].m_PlayerData->m_NameConvertOfUBF.ConvertNameToRealName(gObj[useridx].Name), MAX_ACCOUNT_LEN+1);
					wServerCode2 = gObj[useridx].m_PlayerData->m_NameConvertOfUBF.FindServerCodeAtCharacterName(gObj[useridx].Name);
				}
			}
		}

		BOOL bGoFinal = g_DevilSquareFinal.IsGoSemiFinalParty(szUserName1, szUserName2, wServerCode1, wServerCode2);

		if (bGoFinal == FALSE)
		{
			pMsg.btResult = 18;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}
					
		BYTE btSlotNum = -1;
		BYTE btRet = g_DevilSquareFinal.Find_EmptyPartySlot(gObj[iIndex].PartyNumber, btSlotNum);

		if (btRet >= 0xFE)
		{
			pMsg.btResult = 14;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		BOOL bUpdateOk = g_DevilSquareFinal.SetParty(btSlotNum, 2, gObj[iIndex].PartyNumber, iIndex);

		if (bUpdateOk != FALSE)
		{
			g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] ERROR code:%d",
				gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld, bUpdateOk);

			pMsg.btResult = -1;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		for (int i = 0; i < 2; i++)
		{
			BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);

			if (bError == FALSE)
			{
				pMsg.btResult = 13;
				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if (useridx > 0)
			{
				pMsg.btResult = 0;
				memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
				IOCP.DataSend(useridx, (LPBYTE)&pMsg, pMsg.h.size);

				g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] Request DSF Enter Success And Ask To Party Member, DSFType : %d",
					gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, 
					gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld,
					g_DevilSquareFinal.m_nDSF_TYPE);
			}
		}
	}

	else if (g_DevilSquareFinal.m_nDSF_TYPE == 3)
	{
		int dbnumber = 0;
		int useridx = -1;
		WORD wServerCode1 = -1;
		WORD wServerCode2 = -1;
		char szUserName1[MAX_ACCOUNT_LEN+1];
		char szUserName2[MAX_ACCOUNT_LEN+1];

		for (int i = 0; i < 2; i++)
		{
			BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);

			if (bError == FALSE)
			{
				pMsg.btResult = 13;
				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if (useridx > 0)
			{
				if (i == 0)
				{
					memcpy(szUserName1, gObj[useridx].m_PlayerData->m_NameConvertOfUBF.ConvertNameToRealName(gObj[useridx].Name), MAX_ACCOUNT_LEN+1);
					wServerCode1 = gObj[useridx].m_PlayerData->m_NameConvertOfUBF.FindServerCodeAtCharacterName(gObj[useridx].Name);
				}

				else if (i == 1)
				{
					memcpy(szUserName2, gObj[useridx].m_PlayerData->m_NameConvertOfUBF.ConvertNameToRealName(gObj[useridx].Name), MAX_ACCOUNT_LEN+1);
					wServerCode2 = gObj[useridx].m_PlayerData->m_NameConvertOfUBF.FindServerCodeAtCharacterName(gObj[useridx].Name);
				}
			}
		}

		BOOL bGoFinal = g_DevilSquareFinal.IsGoFinalParty(szUserName1, szUserName2, wServerCode1, wServerCode2);

		if (bGoFinal == FALSE)
		{
			pMsg.btResult = 18;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}
					
		BYTE btSlotNum = -1;
		BYTE btRet = g_DevilSquareFinal.Find_EmptyPartySlot(gObj[iIndex].PartyNumber, btSlotNum);

		if (btRet >= 0xFE)
		{
			pMsg.btResult = 14;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		BOOL bUpdateOk = g_DevilSquareFinal.SetParty(btSlotNum, 3, gObj[iIndex].PartyNumber, iIndex);

		if (bUpdateOk != FALSE)
		{
			g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] ERROR code:%d",
				gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld, bUpdateOk);

			pMsg.btResult = -1;
			memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
			IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);

			return;
		}

		for (int i = 0; i < 2; i++)
		{
			BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);

			if (bError == FALSE)
			{
				pMsg.btResult = 13;
				IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
				return;
			}

			if (useridx > 0)
			{
				pMsg.btResult = 0;
				memcpy(pMsg.Name, gObj[iIndex].Name, sizeof(pMsg.Name));
				IOCP.DataSend(useridx, (LPBYTE)&pMsg, pMsg.h.size);

				g_Log.Add("[DSF][CGReqDSFEnter][%s][%s][%s][%d] Request DSF Enter Success And Ask To Party Member, DSFType : %d",
					gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF, 
					gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld,
					g_DevilSquareFinal.m_nDSF_TYPE);
			}
		}
	}
}

int GameProtocol::EnterDSFCheckUser(int iIndex, int & TroubleUserIndex)
{
	int useridx = -1;
	int dbnumber = 0;
	int nLorenMarketUserCount = 0;

	for (int i = 0; i < 2; i++)
	{
		BOOL bError = gParty.GetIndexUser(gObj[iIndex].PartyNumber, i, useridx, dbnumber);
		TroubleUserIndex = useridx;

		if (bError == FALSE)
		{
			return 13;
		}

		if (useridx > 0)
		{
			if (gObj[useridx].MapNumber == MAP_INDEX_LORENMARKET || gObj[useridx].MapNumber == MAP_INDEX_DEVILSQUARE_FINAL)
			{
				nLorenMarketUserCount++;
			}

			if (gObj[useridx].PartyNumber != gObj[iIndex].PartyNumber)
			{
				return 13;
			}

			if (gObj[useridx].Level < g_DevilSquareFinal.m_DSFUnitInfo.DSFMinLevel)
			{
				return 5;
			}

			if (g_DevilSquareFinal.CheckWearingMOPH(useridx) == TRUE)
			{
				return 7;
			}

			if (gObj[useridx].m_IfState.use && gObj[useridx].m_IfState.type != 12)
			{
				return 11;
			}

			if (gObj[useridx].m_PK_Level >= 4)
			{
				return 12;
			}

			if (gObjDuelCheck(&gObj[useridx]) == TRUE)
			{
				return 15;
			}

			if (gObj[useridx].m_PlayerData->lpGuild != NULL &&
				gObj[useridx].m_PlayerData->lpGuild->WarState == TRUE)
			{
				return 16;
			}
		}
	}

	return 0;
}

void GameProtocol::CGReqAcceptEnterDSF(PMSG_REQ_DSF_ACCEPTENTER *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (!gObjIsConnected(&gObj[iIndex]))
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];

	PMSG_ANS_DSF_ACCEPTENTER pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xDB, 0x02, sizeof(pMsg));
	memset(pMsg.Name, 0x00, sizeof(pMsg.Name));

	int useridx = -1, dbnumber = 0;

	if (gParty.IsParty(lpObj->PartyNumber) == FALSE)
	{
		g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] reqman is not party Error",
			lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
			lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld);

		g_DevilSquareFinal.DeleteParty(lpObj->PartyNumber);
		gParty.ClearPartyAuthDSF(lpObj->PartyNumber);
		return;
	}

	if (lpMsg->btEnterOK == TRUE)
	{
		g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] Enter Cancel...",
			lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
			lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld);

		g_DevilSquareFinal.DeleteParty(lpObj->PartyNumber);
		gParty.ClearPartyAuthDSF(lpObj->PartyNumber);

		pMsg.btError = 24;
		memcpy(pMsg.Name, lpObj->Name, MAX_ACCOUNT_LEN+1);

		for (int i = 0; i < 2; i++)
		{
			gParty.GetIndexUser(lpObj->PartyNumber, i, useridx, dbnumber);

			if (useridx > 0)
			{
				IOCP.DataSend(useridx, (LPBYTE)&pMsg, pMsg.h.size);
			}
		}

		return;
	}

	g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] Enter OK...",
		lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
		lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld);

	if (gParty.EnterDSF_PartyAuth(lpObj->PartyNumber, iIndex) == FALSE)
	{
		g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] Internal Error!!!",
			lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
			lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld);

		pMsg.btError = -1;
		memcpy(pMsg.Name, lpObj->Name, sizeof(pMsg.Name));
		IOCP.DataSend(iIndex, (LPBYTE)&pMsg, pMsg.h.size);
		return;
	}

	if (gParty.AllAgreeEnterDSF(lpObj->PartyNumber) == FALSE)
	{
		int AgreeCnt = gParty.DSFReturnOKCount(lpObj->PartyNumber);

		g_Log.Add("[DSF[CGReqAcceptEnterDSF][%s][%s][%s][%d] Party Enter Agree AgreeCnt:%d",
			lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF,
			lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld, AgreeCnt);

		return;
	}

	int TroubleUserIndex = -1;
	BOOL bResult = this->EnterDSFCheckUser(iIndex, TroubleUserIndex);

	if (bResult != FALSE)
	{
		pMsg.btError = bResult;
		memcpy(pMsg.Name, gObj[TroubleUserIndex].Name, sizeof(pMsg.Name));

		int nAllPartyUserIndex;

		for (int i = 0; i < 2; i++)
		{
			gParty.GetIndexUser(lpObj->PartyNumber, i, nAllPartyUserIndex, dbnumber);
			IOCP.DataSend(nAllPartyUserIndex, (LPBYTE)&pMsg, pMsg.h.size);
		}

		g_DevilSquareFinal.DeleteParty(lpObj->PartyNumber);
		gParty.ClearPartyAuthDSF(lpObj->PartyNumber);
		return;
	}

	for (int i = 0; i < 2; i++)
	{
		gParty.GetIndexUser(lpObj->PartyNumber, i, useridx, dbnumber);

		if (useridx != -1)
		{
			BYTE btSlotNum = -1;
			BOOL bReturn = g_DevilSquareFinal.Find_PartySlot(lpObj->PartyNumber, btSlotNum);

			if (bReturn != FALSE)
			{
				g_Log.Add("[DSF][Find_ExistingPartyInfo][%s][%s][%s][%d] ERROR bReturn:%d, mapnumber:%d, btSlotNum:%d ",
					lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF, lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld,
					bReturn, lpObj->MapNumber, btSlotNum);

				return;
			}

			BOOL bEnterOK = g_DevilSquareFinal.Enter_DSF(useridx, btSlotNum);

			if (bEnterOK == FALSE)
			{
				g_DevilSquareFinal.DeleteParty(lpObj->PartyNumber);
				
				g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] Enter Error bReturn:%d, mapnumber:%d, btSlotNum:%d ",
					lpObj->AccountID, lpObj->m_PlayerData->m_RealNameOfUBF, lpObj->Name, lpObj->m_PlayerData->m_nServerCodeOfHomeWorld,
					bReturn, lpObj->MapNumber, btSlotNum);
			}

			else
			{
				pMsg.btError = 0;
				memcpy(pMsg.Name, gObj[useridx].Name, sizeof(pMsg.Name));
				IOCP.DataSend(useridx, (LPBYTE)&pMsg, pMsg.h.size);

				gObj[useridx].MapNumber = MAP_INDEX_DEVILSQUARE_FINAL;
				gObjMoveGate(useridx, 474);

				g_Log.Add("[DSF][CGReqAcceptEnterDSF][%s][%s][%s][%d] Enter DSF - PartyNo:%d, btSlotNum:%d ",
						gObj[useridx].AccountID, gObj[useridx].m_PlayerData->m_RealNameOfUBF,
					gObj[useridx].Name, gObj[useridx].m_PlayerData->m_nServerCodeOfHomeWorld,
					gObj[useridx].PartyNumber, btSlotNum);
			}
		}
	}
}

void GameProtocol::CGReqDSFGoFinalParty(PMSG_REQ_DSF_GO_FINAL_PARTY_INFO *lpMsg, int iIndex)
{
	if (!ObjectMaxRange(iIndex))
	{
		return;
	}

	if (gObj[iIndex].Type != OBJ_USER)
	{
		return;
	}

	if (!gObjIsConnected(&gObj[iIndex]))
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() != SERVER_BATTLECORE)
	{
		return;
	}

	BYTE sendBuf[4096];
	memset(sendBuf, 0x00, sizeof(sendBuf));

	PMSG_ANS_DSF_GO_FINAL_PARTY_INFO pMsg;
	DSF_GO_FINAL_PARTY pParty;

	int iSize = sizeof(PMSG_ANS_DSF_GO_FINAL_PARTY_INFO);
	int iCount = 0;

	if (lpMsg->btDSFType == 2)
	{
		for (int i = 0; i < 40; i++)
		{
			if (g_DevilSquareFinal.m_GoSemiFinalParty[i].btRank > 0)
			{
				memcpy(pParty.szUserName1, g_DevilSquareFinal.m_GoSemiFinalParty[i].szUserName1, MAX_ACCOUNT_LEN+1);
				memcpy(pParty.szUserName2, g_DevilSquareFinal.m_GoSemiFinalParty[i].szUserName2, MAX_ACCOUNT_LEN+1);
				pParty.btRank = g_DevilSquareFinal.m_GoSemiFinalParty[i].btRank;
				pParty.btDSFType = g_DevilSquareFinal.m_GoSemiFinalParty[i].btDSFType;
				pParty.iPoint = g_DevilSquareFinal.m_GoSemiFinalParty[i].iPoint;

				memcpy(&sendBuf[iSize], &pParty, sizeof(pParty));
				iSize += sizeof(pParty);
				iCount++;
			}
		}
	}

	if (lpMsg->btDSFType == 3)
	{
		for (int i = 0; i < 10; i++)
		{
			if (g_DevilSquareFinal.m_GoFinalParty[i].btRank > 0)
			{
				memcpy(pParty.szUserName1, g_DevilSquareFinal.m_GoFinalParty[i].szUserName1, MAX_ACCOUNT_LEN+1);
				memcpy(pParty.szUserName2, g_DevilSquareFinal.m_GoFinalParty[i].szUserName2, MAX_ACCOUNT_LEN+1);
				pParty.btRank = g_DevilSquareFinal.m_GoFinalParty[i].btRank;
				pParty.btDSFType = g_DevilSquareFinal.m_GoFinalParty[i].btDSFType;
				pParty.iPoint = g_DevilSquareFinal.m_GoFinalParty[i].iPoint;

				memcpy(&sendBuf[iSize], &pParty, sizeof(pParty));
				iSize += sizeof(pParty);
				iCount++;
			}
		}
	}

	if (lpMsg->btDSFType == 4)
	{
		if (g_DevilSquareFinal.m_WinnerParty.btRank > 0)
		{
			memcpy(pParty.szUserName1, g_DevilSquareFinal.m_WinnerParty.szUserName1, MAX_ACCOUNT_LEN+1);
			memcpy(pParty.szUserName2, g_DevilSquareFinal.m_WinnerParty.szUserName2, MAX_ACCOUNT_LEN+1);
			pParty.btRank = g_DevilSquareFinal.m_WinnerParty.btRank;
			pParty.btDSFType = g_DevilSquareFinal.m_WinnerParty.btDSFType;
			pParty.iPoint = g_DevilSquareFinal.m_WinnerParty.iPoint;

			memcpy(&sendBuf[iSize], &pParty, sizeof(pParty));
			iSize += sizeof(pParty);
			iCount++;
		}
	}

	PHeadSubSetW((LPBYTE)&pMsg, 0xDB, 0x03, iSize);
	pMsg.btCnt = iCount;
	pMsg.btDSFType = lpMsg->btDSFType;

	if (iCount == 0)
	{
		pMsg.btResult = 100;
	}

	else
	{
		pMsg.btResult = 0;
	}

	memcpy(&sendBuf, &pMsg, sizeof(pMsg));
	IOCP.DataSend(iIndex, sendBuf, iSize);

	g_Log.Add("[DSF][CGReqDSFGoFinalParty][%s][%s][%s][%d] ReqType:%d, ResultCount:%d",
		gObj[iIndex].AccountID, gObj[iIndex].m_PlayerData->m_RealNameOfUBF,
        gObj[iIndex].Name, gObj[iIndex].m_PlayerData->m_nServerCodeOfHomeWorld,
		lpMsg->btDSFType, iCount);
}

// B7:32 -> 41:01 (dump 140619400): popup type of BattleCore.xml, not on the BattleCore server
void GameProtocol::CGReqDoUsePopupType(int aIndex)
{
	if (!ObjectMaxRange(aIndex))
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		return;
	}

	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	if (!gObjIsConnectedEx(aIndex))	// dump 140619400: 140665CD0, a user playing and not leaving the game
	{
		return;
	}

	PMSG_ANS_USE_POPUP pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_POPUP_TYPE, sizeof(pMsg));

	pMsg.nPopupType = g_UnityBattleField.GetUBFPopupType();
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 140619480: C1 C3:02 (8 bytes), no BattleCore banner (3) on the BattleCore server
void GameProtocol::GCSendEventBanner(int aIndex, int iBannerType)
{
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE && iBannerType == 3)
	{
		return;
	}

	PMSG_SEND_EVENT_BANNER pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xC3, 0x02, sizeof(pMsg));

	pMsg.iBannerType = iBannerType;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::GCSetCharColors(int aIndex)
{
	PMSG_SET_CHAT_COLOR pMsg;
	PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0x12, sizeof(pMsg));

	memcpy(pMsg.btInfoMsg, g_ConfigRead.data.chatcolor.btInfoMsg, sizeof(pMsg.btInfoMsg));
	memcpy(pMsg.btErrorMsg, g_ConfigRead.data.chatcolor.btErrorMsg, sizeof(pMsg.btErrorMsg));
	memcpy(pMsg.btChatMsg, g_ConfigRead.data.chatcolor.btChatMsg, sizeof(pMsg.btChatMsg));
	memcpy(pMsg.btWhisperMsg, g_ConfigRead.data.chatcolor.btWhisperMsg, sizeof(pMsg.btWhisperMsg));
	memcpy(pMsg.btPartyMsg, g_ConfigRead.data.chatcolor.btPartyMsg, sizeof(pMsg.btPartyMsg));
	memcpy(pMsg.btGuildMsg, g_ConfigRead.data.chatcolor.btGuildMsg, sizeof(pMsg.btGuildMsg));
	memcpy(pMsg.btAllianceMsg, g_ConfigRead.data.chatcolor.btAllianceMsg, sizeof(pMsg.btAllianceMsg));
	memcpy(pMsg.btGensMsg, g_ConfigRead.data.chatcolor.btGensMsg, sizeof(pMsg.btGensMsg));
	memcpy(pMsg.btGMChatMsg, g_ConfigRead.data.chatcolor.btGMChatMsg, sizeof(pMsg.btGMChatMsg));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

void GameProtocol::CGRecvHitHackValues(int aIndex, PMSG_SEND_HITHACK_INFO * lpMsg)
{
	if(!g_ConfigRead.data.common.bHitHackDetection)
	{
		return;
	}

	if(!ObjectMaxRange(aIndex))
	{
		return;
	}
	
	if(!gObjIsConnectedGP(aIndex))
	{
		return;
	}

	bool bMismatchFound = false;
	bool bIsAllValues1Equal = false;;
	bool bIsAllValues2Equal = false;;
	LPOBJ lpObj = &gObj[aIndex];

	if(lpObj->m_PlayerData->Dexterity > g_ConfigRead.data.common.iHitHackMaxAgility)
	{
		lpObj->m_PlayerData->dwLastHitHackTick = GetTickCount64();
		return;
	}

	DWORD dwCount = lpObj->m_PlayerData->dwHitHackCounter1;

	if((dwCount+1) % 7 != 0)
	{
		lpObj->m_PlayerData->dwLastHitHackValue1[dwCount] = lpMsg->dwHitHackVal1;
		lpObj->m_PlayerData->dwLastHitHackValue2[dwCount] = lpMsg->dwHitHackVal2;
		lpObj->m_PlayerData->dwHitHackCounter1++;
	}
	else
	{
		lpObj->m_PlayerData->dwHitHackCounter1 = 0;
		dwCount = 0;

		lpObj->m_PlayerData->dwLastHitHackValue1[6] = lpMsg->dwHitHackVal1;
		lpObj->m_PlayerData->dwLastHitHackValue2[6] = lpMsg->dwHitHackVal2;	

	}
  
	for (int i = 0; i < 7-1; i++)      
    {         
        if (lpObj->m_PlayerData->dwLastHitHackValue1[i] != lpObj->m_PlayerData->dwLastHitHackValue1[i + 1])
		{
			bMismatchFound = true;
		}
    }
    
	if(!bMismatchFound)
	{
		if (lpObj->m_PlayerData->dwLastHitHackValue1[0] != 0)
		{
			bIsAllValues1Equal = true;
		}
	}

	bMismatchFound = false;
   
	for (int i = 0; i < 7-1; i++)      
    {         
        if (lpObj->m_PlayerData->dwLastHitHackValue2[i] != lpObj->m_PlayerData->dwLastHitHackValue2[i + 1])
		{
			bMismatchFound = true;
		}
    }

	if(!bMismatchFound)
	{
		if (lpObj->m_PlayerData->dwLastHitHackValue2[0] =! 0)
		{
			bIsAllValues2Equal = true;
		}
	}

	if(bIsAllValues1Equal || bIsAllValues2Equal)
	{
		g_Log.AddC(TColor::Red,"[AntiHack][%s][%s][%s] Hit Hack detected", lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name);
		AntiHackLog->Output("[AntiHack][%s][%s][%s] Hit Hack detected", lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name);
		GSProtocol.GCSendDisableReconnect(aIndex);
	}

	lpObj->m_PlayerData->dwLastHitHackTick = GetTickCount64();

}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

//////////////////////////////////////////////////////////////////////
// S22 request groups dispatched from GameProtocol::ProtocolCore (dump 1405CA8B0)
//////////////////////////////////////////////////////////////////////

#define PROTOCOL_PENDING(dumpVA) this->CGPendingRequest(__FUNCTION__, dumpVA, aRecv, aIndex)

void GameProtocol::CGPendingRequest(const char* szHandler, DWORD64 dwDumpVA, BYTE* aRecv, int aIndex)
{
	if ( !ObjectMaxRange(aIndex) )
	{
		return;
	}

	g_Log.AddC(TColor::Orange, "[S22][Pending] %s (dump %I64X) head:0x%02X sub:0x%02X [%s][%s]",
		szHandler, dwDumpVA, aRecv[2], aRecv[3], gObj[aIndex].AccountID, gObj[aIndex].Name);
}

// ---------------------------------------------------------------
// C2S_CHARACTER (0xB7) - new subcodes
// ---------------------------------------------------------------
// Characters whose name has '_' (renamed by a server merge) must choose a new name in the character list
#pragma pack (1)
struct PMSG_REQ_CHARACTER_NAME_CHECK	// C1 B7:26
{
	PBMSG_HEAD2 h;
	char szName[MAX_ACCOUNT_LEN];	// 4
};

struct PMSG_ANS_CHARACTER_NAME_CHECK	// C1 41:10, 15 bytes
{
	PBMSG_HEAD2 h;
	char szName[MAX_ACCOUNT_LEN];	// 4
	BYTE btChange;	// 14 - 1 = the name has '_'
};

struct PMSG_REQ_CHARACTER_NAME_CHANGE	// C1 B7:21
{
	PBMSG_HEAD2 h;
	char szOldName[MAX_ACCOUNT_LEN];	// 4
	char szNewName[MAX_ACCOUNT_LEN];	// 14
};
#pragma pack ()

void GameProtocol::CGReqCharacterNameChange(BYTE* aRecv, int aIndex) // dump 140622970
{
	PMSG_REQ_CHARACTER_NAME_CHANGE * lpMsg = (PMSG_REQ_CHARACTER_NAME_CHANGE *)aRecv;
	char szOldName[MAX_ACCOUNT_LEN + 1] = { 0 };
	char szNewName[MAX_ACCOUNT_LEN + 1] = { 0 };

	if (gObj[aIndex].Connected < PLAYER_LOGGED)
	{
		g_Log.Add("Requested to create character before authentication [%d][%s]", aIndex, gObj[aIndex].m_PlayerData->Ip_addr);
		IOCP.CloseClient(aIndex);
		return;
	}

	memcpy(szOldName, lpMsg->szOldName, MAX_ACCOUNT_LEN);
	memcpy(szNewName, lpMsg->szNewName, MAX_ACCOUNT_LEN);

	if (strchr(szOldName, '_') == NULL)
	{
		g_Log.Add("[ANTI-HACK] Can not change Character Name [%s], [%s]", szNewName, szOldName);
		IOCP.CloseClient(aIndex);
		return;
	}

	if (strchr(szNewName, '_') != NULL)
	{
		g_Log.Add("[ANTI-HACK] Can not include '_' syntax in Character Name [%s] : [%s] -> [%s] ", gObj[aIndex].AccountID, szOldName, szNewName);
		IOCP.CloseClient(aIndex);
		return;
	}

	if (strlen(szNewName) < 4 || g_prohibitedSymbols.Validate(szNewName, strlen(szNewName), TYPE_NAME, Lang.GetCodePage(gObj[aIndex].m_iLangID)) == false ||	// dump 140622970
		SwearFilter.CompareText(szNewName) != 0)
	{
		PMSG_ANS_CHARACTER_NAME_CHANGE pResult;

		memset(&pResult, 0, sizeof(pResult));
		PHeadSubSetB((LPBYTE)&pResult, S2C_CHARACTER, 0x14, sizeof(pResult));
		memcpy(pResult.szOldName, szOldName, MAX_ACCOUNT_LEN);
		memcpy(pResult.szNewName, szNewName, MAX_ACCOUNT_LEN);
		pResult.btResult = 1;
		IOCP.DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
		return;
	}

	SDHP_REQ_CHARACTER_NAME_CHANGE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0x16, sizeof(pMsg));
	pMsg.iIndex = aIndex;
	memcpy(pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
	memcpy(pMsg.szOldName, szOldName, MAX_ACCOUNT_LEN);
	memcpy(pMsg.szNewName, szNewName, MAX_ACCOUNT_LEN);

	wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqCharacterNameCheck(BYTE* aRecv, int aIndex) // dump 140622880
{
	PMSG_REQ_CHARACTER_NAME_CHECK * lpMsg = (PMSG_REQ_CHARACTER_NAME_CHECK *)aRecv;

	if (gObj[aIndex].Connected < PLAYER_LOGGED)
	{
		g_Log.Add("Requested to create character before authentication [%d][%s]", aIndex, gObj[aIndex].m_PlayerData->Ip_addr);
		IOCP.CloseClient(aIndex);
		return;
	}

	PMSG_ANS_CHARACTER_NAME_CHECK pMsg;
	char szName[MAX_ACCOUNT_LEN + 1] = { 0 };

	memcpy(szName, lpMsg->szName, MAX_ACCOUNT_LEN);
	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, 0x10, sizeof(pMsg));
	memcpy(pMsg.szName, szName, MAX_ACCOUNT_LEN);
	pMsg.btChange = (strchr(szName, '_') != NULL) ? 1 : 0;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// B7:01 -> 41:26 (dump 14061EE60 / 14061EEC0)
void GameProtocol::CGReqSwitchScrollState(int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == FALSE || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	PMSG_ANS_SWITCH_SCROLL_STATE pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_CHARACTER, S2C_CHARACTER_SWITCH_SCROLL_STATE, sizeof(pMsg));
	pMsg.btState = (gObjCheckUsedBuffEffect(&gObj[aIndex], BUFFTYPE_SWITCH_SCROLL) == true) ? 0 : 1;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// ---------------------------------------------------------------
// C2S_EVENT_INVENTORY (0x02) - new mini games
// ---------------------------------------------------------------
void GameProtocol::CGReqBaseBallClick(BYTE* aRecv, int aIndex) // dump 1402F0710
{
	g_BaseBallMng.CGReqClick((PMSG_REQ_BASEBALL_CLICK *)aRecv, aIndex);
}

void GameProtocol::CGReqBaseBallStart(BYTE* aRecv, int aIndex) // dump 1402F04C0
{
	g_BaseBallMng.CGReqStart(aIndex);
}

void GameProtocol::CGReqJewelBingoGetReward(BYTE* aRecv, int aIndex) // dump 1404E9CD0
{
	g_JewelBingoMng.CGReqGetReward(aIndex);
}

void GameProtocol::CGReqJewelBingoStart(BYTE* aRecv, int aIndex) // dump 1404E9E20
{
	g_JewelBingoMng.CGReqStart(aIndex);
}

void GameProtocol::CGReqJewelBingoInfo(BYTE* aRecv, int aIndex) // dump 1404E9880
{
	g_JewelBingoMng.CGReqJewelSet((PMSG_REQ_JEWELBINGO_SET *)aRecv, aIndex);
}

void GameProtocol::CGReqJewelBingoSelectJewel(BYTE* aRecv, int aIndex) // dump 1404E96C0
{
	g_JewelBingoMng.CGReqSelectJewel((PMSG_REQ_JEWELBINGO_SELECT *)aRecv, aIndex);
}

void GameProtocol::CGReqJewelBingoPlaceJewel(BYTE* aRecv, int aIndex) // dump 1404E99F0
{
	g_JewelBingoMng.CGReqPlaceJewel((PMSG_REQ_JEWELBINGO_PLACE *)aRecv, aIndex);
}

void GameProtocol::CGReqBombGameGetReward(BYTE* aRecv, int aIndex) // dump 1402FDBF0
{
	g_BombGameMng.CGReqGetReward(aIndex);
}

void GameProtocol::CGReqBombGameMarkCell(BYTE* aRecv, int aIndex) // dump 1402FD9C0
{
	g_BombGameMng.CGReqMarkCell((PMSG_BOMBGAME_CELL_REQ *)aRecv, aIndex);
}

void GameProtocol::CGReqBombGameOpen(BYTE* aRecv, int aIndex) // dump 1402FD060
{
	g_BombGameMng.CGReqOpen(aIndex);
}

void GameProtocol::CGReqBombGameStart(BYTE* aRecv, int aIndex) // dump 1402FD2E0
{
	g_BombGameMng.CGReqStart(aIndex);
}

void GameProtocol::CGReqBombGameOpenCell(BYTE* aRecv, int aIndex) // dump 1402FD670
{
	g_BombGameMng.CGReqOpenCell((PMSG_BOMBGAME_CELL_REQ *)aRecv, aIndex);
}

void GameProtocol::CGReqBlessingBoxUseSkill(BYTE* aRecv, int aIndex) // dump 1402C2780
{
	g_BlessingBoxEvent.CGReqUseSkill(aRecv, aIndex);
}

void GameProtocol::CGReqBlessingBoxRanking(BYTE* aRecv, int aIndex) // dump 1402C2AC0
{
	g_BlessingBoxEvent.CGReqRanking(aIndex);
}

void GameProtocol::CGReqAnniversaryRewardList(BYTE* aRecv, int aIndex) // dump 1402BF400
{
	g_AnniversaryEvent.CGReqRewardList(aIndex);
}

void GameProtocol::CGReqAnniversaryGetReward(PMSG_REQ_ANNIVERSARY_REWARD *lpMsg, int aIndex) // dump 1402BF580
{
	g_AnniversaryEvent.CGReqGetReward(aIndex, lpMsg->btLevel);
}

// ---------------------------------------------------------------
// Single-handler headcodes
// ---------------------------------------------------------------
void GameProtocol::CGReqImperialGuardianEnter(BYTE* aRecv, int aIndex) // dump 14060BBF0 (sub 07) / 14060BCD0 (sub 01)
{
	if ( !ObjectMaxRange(aIndex) || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	if ( aRecv[3] == 0x07 )
	{
		g_ImperialGuardian.CGReqNpcTalk(aIndex);
	}
	else if ( aRecv[3] == 0x01 && ((PMSG_REQ_IMPERIAL_GUARDIAN_ENTER *)aRecv)->btEventLevel != 0 )
	{
		g_ImperialGuardian.CGReqEnterEvent(aIndex, ((PMSG_REQ_IMPERIAL_GUARDIAN_ENTER *)aRecv)->btEventLevel);
	}
}

void GameProtocol::CGReqImperialGuardianInfo(BYTE* aRecv, int aIndex) // dump 14060BC60
{
	if ( !ObjectMaxRange(aIndex) || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	g_ImperialGuardian.CGReqEventInfo(aIndex);
}

void GameProtocol::CGReqMuun23(PMSG_REQ_MUUN_DISPLAY_OPTION *lpMsg, int aIndex) // dump 140558E80
{
	// muun display option (0..2): kept in the character viewport and sent to the viewport
	if (ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == FALSE || lpMsg->btOption >= 3)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_MUUN_DISPLAY_OPTION pMsg;

	lpObj->m_btMuunDisplayOption = lpMsg->btOption;
	PHeadSubSetB((LPBYTE)&pMsg, 0x4E, 0x23, sizeof(pMsg));
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);
	pMsg.btOption = lpObj->m_btMuunDisplayOption;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	this->MsgSendV2(lpObj, (LPBYTE)&pMsg, sizeof(pMsg));
}

// skill animation without damage; answer 59:01 to the user and the viewport (dump 1405F5B40)
void GameProtocol::CGMagicAttackAction(PMSG_REQ_MAGIC_ATTACK_ACTION *lpMsg, int aIndex) // dump 1405F5170
{
	if ( ObjectMaxRange(aIndex) == false )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	WORD wSkill = MAKE_NUMBERW(lpMsg->SkillH, lpMsg->SkillL);
	int iTarget = MAKE_NUMBERW(lpMsg->TargetH, lpMsg->TargetL);
	BYTE btX = lpMsg->X;
	BYTE btY = lpMsg->Y;

	if ( lpObj->Type != OBJ_USER || lpObj->CloseType != -1 )
	{
		return;
	}

	if ( iTarget > g_ConfigRead.server.GetObjectMax() - 1 )
	{
		g_Log.Add("error :%s %d %d", __FILE__, __LINE__, iTarget);
		return;
	}

	if ( lpObj->Teleport && gObjUseSkill.IsSkillUseTeleport(wSkill) == false )
	{
		return;
	}

	CMagicInf * lpMagic = gObjGetMagicSearch(lpObj, wSkill);

	if ( lpMagic == NULL )
	{
		return;
	}

	if ( MagicDamageC.SkillGetRequireClass(lpObj->Class, lpObj->m_PlayerData->ChangeUP, lpMagic->m_Skill) < 1 )
	{
		return;
	}

	if ( MagicDamageC.CheckStatus(lpMagic->m_Skill, lpObj->m_PlayerData->GuildStatus) == 0 )	// 1405F5279
	{
		g_Log.AddC(TColor::Red, "[0x59][0x01] CGMagicAttackAction() - Invalid Status");
		return;
	}

	if ( MagicDamageC.CheckKillCount(lpMagic->m_Skill, lpObj->m_btKillCount) < 0 )	// 1405F5296
	{
		g_Log.AddC(TColor::Red, "[0x59][0x01] CGMagicAttackAction() - Invalid KillCount");
		return;
	}

	if ( lpObj->m_PlayerData->m_bSecurityCheck == false )	// dump 1405F5170: unlocked account
	{
		return;
	}

	if ( wSkill != 651 )
	{
		LPOBJ lpTargetObj = &gObj[iTarget];

		if ( lpTargetObj->Live == FALSE || lpTargetObj->Connected < PLAYER_LOGGED )
		{
			// 1405F5525: a target that is not playing is removed from the caster viewport (C1 14) and logged
			if ( lpTargetObj->Connected < PLAYER_LOGGED )
			{
				BYTE sendBuf[sizeof(PBMSG_COUNT) + sizeof(PMSG_VIEWPORTDESTROY)];
				PBMSG_COUNT pCount;
				PMSG_VIEWPORTDESTROY pViewportDestroy;

				PHeadSetB((LPBYTE)&pCount, 0x14, sizeof(sendBuf));	// C1 06 14 01 {NumberH, NumberL}
				pCount.count = 1;
				pViewportDestroy.NumberH = SET_NUMBERH(iTarget);
				pViewportDestroy.NumberL = SET_NUMBERL(iTarget);

				memcpy(sendBuf, &pCount, sizeof(pCount));
				memcpy(&sendBuf[sizeof(pCount)], &pViewportDestroy, sizeof(pViewportDestroy));
				IOCP.DataSend(aIndex, sendBuf, sizeof(sendBuf));
				g_Log.Add("Invalid User GCMagicActionAttack (%s),(%s), userNumber:%d, Live:%d, Connected:%d", lpObj->AccountID, lpObj->Name,
					iTarget, lpTargetObj->Live, lpTargetObj->Connected);
			}

			return;
		}

		if ( gCheckSkillDistance(aIndex, iTarget, lpMagic->m_Skill) == FALSE )
		{
			// 1405F5471: same skill distance kick counter as CGMagicAttack
			DWORD dwTick = GetTickCount() - lpObj->m_dwSkillDistanceErrorTick;

			if ( dwTick > (g_iSkillDiatanceKickCheckTime*1000) )
			{
				lpObj->m_iSkillDistanceErrorCount = 0;
				lpObj->m_dwSkillDistanceErrorTick = GetTickCount();
			}

			lpObj->m_iSkillDistanceErrorCount++;

			if ( lpObj->m_iSkillDistanceErrorCount > g_iSkillDistanceKickCount )
			{
				if ( g_iSkillDistanceKick )
				{
					g_Log.Add("[SKILL DISTANCE CHECK] [%s][%s] Kick Invalid Skill Area User. count(%d)",
						lpObj->AccountID, lpObj->Name, lpObj->m_iSkillDistanceErrorCount);

					this->GCSendDisableReconnect(lpObj->m_Index);
				}
				else
				{
					lpObj->m_iSkillDistanceErrorCount = 0;
				}
			}

			return;
		}
	}
	else
	{
		// 1405F52FD: a map from 200 up only on the instance server when it is an instance map (14043D390)
		int iMapNumber = lpObj->MapNumber;

		if ( iMapNumber >= MAX_NUMBER_MAP && ( g_ConfigRead.server.GetServerType() != SERVER_INSTANCE || IS_INSTANCE_MAP(iMapNumber) == false ) )
		{
			return;
		}

		if ( IsGaionInstanceMap(iMapNumber) == true )	// 1405F532E
		{
			return;
		}

		if ( lpObj->m_PlayerData->SkillDelay.Check(lpObj->m_Index, lpMagic->m_Skill, lpMagic->m_Level) == FALSE )	// 1405F535C
		{
			return;
		}

		// 1405F5381: the target cell must have no attribute, the caster must not stand in a safe zone
		if ( MapC[iMapNumber].GetAttr(btX, btY) != 0 || ( MapC[iMapNumber].GetAttr(lpObj->X, lpObj->Y) & 1 ) != 0 )
		{
			return;
		}

		lpObj->m_OldX = lpObj->X;	// 1405F53D2: +0x11E / +0x120 (StartX +0x11C, StartY +0x11D before them)
		lpObj->m_OldY = lpObj->Y;
	}

	PMSG_MAGIC_ATTACK_ACTION pMsg;

	PHeadSubSetBE((LPBYTE)&pMsg, 0x59, 0x01, sizeof(pMsg));	// dump 1405F5B6F: C3
	pMsg.NumberH = SET_NUMBERH(aIndex);
	pMsg.NumberL = SET_NUMBERL(aIndex);
	pMsg.SkillH = SET_NUMBERH(wSkill);
	pMsg.SkillL = SET_NUMBERL(wSkill);
	pMsg.TargetH = SET_NUMBERH(iTarget) | 0x80;
	pMsg.TargetL = SET_NUMBERL(iTarget);
	pMsg.X = btX;
	pMsg.Y = btY;

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
	this->MsgSendV2(lpObj, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReq59_Other(BYTE* aRecv, int aIndex) // dump 14061EE10: favorite warps
{
	gMoveCommand.CGReqFavoriteWarpSave((PMSG_REQ_FAVORITE_WARP_SAVE *)aRecv, aIndex);
}
// chat block list: 6E:01 add (dump 140619A00), 6E:02 remove (dump 14061A110), answer 6E:00 with the whole list
void GameProtocol::CGReqChatBlock(BYTE* aRecv, int aIndex)
{
	// dump 140619A00 / 14061A110: 140665CD0, a user playing and not leaving the game
	if ( !ObjectMaxRange(aIndex) || gObj[aIndex].Type != OBJ_USER || gObjIsConnectedEx(aIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	char szName[MAX_ACCOUNT_LEN + 1];

	if ( ((PBMSG_HEAD2 *)aRecv)->subcode == 0x01 )
	{
		PMSG_REQ_CHAT_BLOCK_ADD * lpMsg = (PMSG_REQ_CHAT_BLOCK_ADD *)aRecv;

		memcpy(szName, lpMsg->szName, MAX_ACCOUNT_LEN);
		szName[MAX_ACCOUNT_LEN] = 0;

		if ( gObjIsChatBlocked(lpObj, szName) == true )
		{
			this->GCChatBlockList(aIndex, 2, 3);
			return;
		}

		int iSlot = -1;

		for ( int i = 0; i < MAX_CHAT_BLOCK; i++ )
		{
			if ( lpObj->m_PlayerData->m_ChatBlock[i].btUsed == 0 )
			{
				iSlot = i;
				break;
			}
		}

		if ( iSlot == -1 )
		{
			this->GCChatBlockList(aIndex, 2, 2);
			return;
		}

		lpObj->m_PlayerData->m_ChatBlock[iSlot].btUsed = 1;
		lpObj->m_PlayerData->m_ChatBlock[iSlot].btIndex = iSlot;
		memcpy(lpObj->m_PlayerData->m_ChatBlock[iSlot].szName, szName, sizeof(szName));

		this->GCChatBlockList(aIndex, 2, 1);
	}
	else
	{
		PMSG_REQ_CHAT_BLOCK_DEL * lpMsg = (PMSG_REQ_CHAT_BLOCK_DEL *)aRecv;
		BYTE btIndex = lpMsg->btIndex;

		memcpy(szName, lpMsg->szName, MAX_ACCOUNT_LEN);
		szName[MAX_ACCOUNT_LEN] = 0;

		bool bFound = false;

		for ( int i = 0; i < MAX_CHAT_BLOCK; i++ )
		{
			CHAT_BLOCK_ENTRY & Entry = lpObj->m_PlayerData->m_ChatBlock[i];

			if ( Entry.btUsed == 1 && Entry.btIndex == btIndex && strncmp(Entry.szName, szName, MAX_ACCOUNT_LEN) == 0 )
			{
				Entry.btUsed = 0;
				Entry.btIndex = 0xFF;
				memset(Entry.szName, 0, sizeof(Entry.szName));
				bFound = true;
				break;
			}
		}

		if ( bFound == false )
		{
			return;
		}

		this->GCChatBlockList(aIndex, 3, 1);
	}

	GDReqChatBlockSave(aIndex);
}

// C2 6E:00: the whole list, the free entries with index 0xFF
void GameProtocol::GCChatBlockList(int aIndex, BYTE btType, BYTE btResult)
{
	PMSG_CHAT_BLOCK_LIST pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetW((LPBYTE)&pMsg, 0x6E, 0x00, sizeof(pMsg));
	pMsg.btType = btType;
	pMsg.btResult = btResult;

	for ( int i = 0; i < MAX_CHAT_BLOCK; i++ )
	{
		pMsg.Entry[i].btIndex = 0xFF;
	}

	for ( int i = 0; i < MAX_CHAT_BLOCK; i++ )
	{
		if ( gObj[aIndex].m_PlayerData->m_ChatBlock[i].btUsed == 1 )
		{
			pMsg.Entry[pMsg.btCount++] = gObj[aIndex].m_PlayerData->m_ChatBlock[i];
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqItemExchange70(BYTE* aRecv, int aIndex) // dump 14052ED70 / 14061BA10 / 14061B8B0
{
	switch (aRecv[3])
	{
		case 0x10:
			g_MiracleBoxShop.CGReqGetItem((PMSG_REQ_MIRACLEBOX_GET *)aRecv, aIndex);
			break;
		case 0x00:
		case 0x01:
			this->CGReqLuckyItemUse((PMSG_REQ_LUCKY_ITEM_USE *)aRecv, aIndex);
			break;
	}
}

// 70:00 lucky ticket exchange (dump 14061B8B0), 70:01 lucky item smelting (dump 14061BA10), answer C1 70:xx [4] result
void GameProtocol::CGReqLuckyItemUse(PMSG_REQ_LUCKY_ITEM_USE *lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex) || gObjIsConnected(aIndex) == FALSE || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	int iPos = lpMsg->btPos;

	if ( iPos > INVENTORY_SIZE - 1 )
	{
		g_Log.Add("[%s][%s] [CGReqLuckyItemUse] Used item is not in rage of Inventory Pos: [%d]", lpObj->AccountID, lpObj->Name, iPos);
		return;
	}

	if ( lpObj->m_IfState.use != 0 || lpObj->CloseType != -1 )
	{
		return;
	}

	if ( lpObj->m_bMapSvrMoveQuit == true )
	{
		g_Log.Add("[ANTI-HACK][Item Duplication] - Use Item Ticket during MapServer Move [%s][%s]", lpObj->AccountID, lpObj->Name);
		return;
	}

	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0x70, lpMsg->h.subcode, sizeof(pMsg));

	if ( lpMsg->h.subcode == 0x00 )
	{
		pMsg.result = g_LuckyItemManager.LuckyItemTicketExchange(lpObj, iPos);
	}
	else
	{
		pMsg.result = g_LuckyItemManager.LuckyItemSmelting(lpObj, iPos);
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqPlayTime(BYTE* aRecv, int aIndex) // dump 14046F6A0 (sub 04) / 14046F770 (sub 06)
{
	if ( aRecv[3] == 0x04 )
	{
		g_PlayTimeEvent.CGReqInfo(aIndex);
	}
	else if ( aRecv[3] == 0x06 )
	{
		g_PlayTimeEvent.CGReqReward(aIndex);
	}
}

void GameProtocol::CGReqShopItemList(BYTE* aRecv, int aIndex) // dump 140620C40
{
	g_ShopMng.CGReqShopItemList((PMSG_REQ_SHOP_ITEM_LIST *)aRecv, aIndex);
}

// ---------------------------------------------------------------
// AB: auto stat distribution of the mobile client (PlayerData +53656, gObjAutoStatDistribute)
// ---------------------------------------------------------------
// AB:00 -> AB:01 (dump 14009A710): the settings are kept and saved
void GameProtocol::CGReqAutoStatSave(PMSG_REQ_AUTOSTAT_SAVE *lpMsg, int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER )	// the dump does not check
	{
		return;
	}

	AUTOSTAT_DATA & AutoStat = gObj[aIndex].m_PlayerData->m_AutoStat;

	AutoStat.bLoaded = true;
	AutoStat.btEnable = lpMsg->btEnable;
	AutoStat.btPercent = lpMsg->btPercent;
	AutoStat.btStopAtTarget = lpMsg->btStopAtTarget;
	AutoStat.wFreePointsMin = lpMsg->wFreePointsMin;
	memcpy(AutoStat.iValue, lpMsg->iValue, sizeof(AutoStat.iValue));
	memcpy(AutoStat.iTarget, lpMsg->iTarget, sizeof(AutoStat.iTarget));

	this->GDReqAutoStatSave(aIndex);

	PMSG_ANS_AUTOSTAT_SAVE pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xAB, 0x01, sizeof(pMsg));
	pMsg.iResult = 0;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// C3:B0 on the character join (dump 14009A490, JGGetCharacterInfo)
void GameProtocol::GDReqAutoStatLoad(int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_iHandshakePlatform != 1 ||
		gObj[aIndex].m_PlayerData->m_AutoStat.bLoaded == true )
	{
		return;
	}

	SDHP_REQ_AUTOSTAT_LOAD pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xC3, 0xB0, sizeof(pMsg));
	pMsg.aIndex = aIndex;
	pMsg.iCharacterDbNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;

	wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

// DataServer C3:B0 -> AB:02 (dump 14009A540)
void GameProtocol::DGAnsAutoStatLoad(SDHP_ANS_AUTOSTAT_LOAD *lpMsg)
{
	int aIndex = lpMsg->aIndex;

	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_iHandshakePlatform != 1 ||
		gObj[aIndex].m_PlayerData->m_AutoStat.bLoaded == true )
	{
		return;
	}

	AUTOSTAT_DATA & AutoStat = gObj[aIndex].m_PlayerData->m_AutoStat;

	if ( lpMsg->iResult == 1 )
	{
		AutoStat.btEnable = lpMsg->btEnable;
		AutoStat.btPercent = lpMsg->btPercent;
		AutoStat.btStopAtTarget = lpMsg->btStopAtTarget;
		AutoStat.wFreePointsMin = lpMsg->wFreePointsMin;
		memcpy(AutoStat.iValue, lpMsg->iValue, sizeof(AutoStat.iValue));
		memcpy(AutoStat.iTarget, lpMsg->iTarget, sizeof(AutoStat.iTarget));
		AutoStat.bLoaded = true;
	}

	this->GCAutoStatInfoSend(aIndex);
}

// C3:B1 (dump 14009A5F0)
void GameProtocol::GDReqAutoStatSave(int aIndex)
{
	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_iHandshakePlatform != 1 ||
		gObj[aIndex].m_PlayerData->m_AutoStat.bLoaded == false )
	{
		return;
	}

	AUTOSTAT_DATA & AutoStat = gObj[aIndex].m_PlayerData->m_AutoStat;
	SDHP_REQ_AUTOSTAT_SAVE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xC3, 0xB1, sizeof(pMsg));
	pMsg.iCharacterDbNumber = gObj[aIndex].m_PlayerData->m_iCharacterDbNumber;
	pMsg.btEnable = AutoStat.btEnable;
	pMsg.btPercent = AutoStat.btPercent;
	pMsg.btStopAtTarget = AutoStat.btStopAtTarget;
	pMsg.wFreePointsMin = AutoStat.wFreePointsMin;
	memcpy(pMsg.iValue, AutoStat.iValue, sizeof(pMsg.iValue));
	memcpy(pMsg.iTarget, AutoStat.iTarget, sizeof(pMsg.iTarget));

	wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

// AB:02 (dump 14009A7D0)
void GameProtocol::GCAutoStatInfoSend(int aIndex)
{
	AUTOSTAT_DATA & AutoStat = gObj[aIndex].m_PlayerData->m_AutoStat;
	PMSG_AUTOSTAT_INFO pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xAB, 0x02, sizeof(pMsg));
	pMsg.bLoaded = AutoStat.bLoaded == true;

	if ( AutoStat.bLoaded == true )
	{
		pMsg.btEnable = AutoStat.btEnable;
		pMsg.btPercent = AutoStat.btPercent;
		pMsg.btStopAtTarget = AutoStat.btStopAtTarget;
		pMsg.wFreePointsMin = AutoStat.wFreePointsMin;
		memcpy(pMsg.iValue, AutoStat.iValue, sizeof(pMsg.iValue));
		memcpy(pMsg.iTarget, AutoStat.iTarget, sizeof(pMsg.iTarget));
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// BC:00 [4] = 11: one Fire / Water / Earth / Wind / Darkness Symbol (14,346..350) of the event inventory per Element Box (14,351),
// as many boxes as the symbols and the free event inventory slots allow. Answer BC:00 [4] 9 ok, 10 missing symbols, 11 no space
void GameProtocol::CGReqElementalBoxMix(PMSG_REQ_ELEMENTAL_BOX_MIX *lpMsg, int aIndex) // dump 1406053B0
{
	// S22 IGC.GameServer_R_dump.exe sub_1406053B0 (1406053EC): the serial check case 3 (JewelMixSystem) runs first, a duplicate ends the request
	bool bCheckFail = false;

	Check_SameSerialItem(aIndex, 3, bCheckFail);

	if (bCheckFail == true)
	{
		return;
	}

	if ( lpMsg->btMixType != 11 || gObjIsConnected(aIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (g_ConfigRead.mix.IsElementalBoxMix == false)	// dump 14060541C
	{
		g_Log.Add("[ANTI-HACK][ElementalBoxMix] Not Available (%s)(%s)", lpObj->AccountID, lpObj->Name);
		return;
	}

	if ( lpObj->m_IfState.use != 1 || lpObj->m_IfState.type != 12 )
	{
		g_Log.Add("[ANTI-HACK][protocol] [ElementalBoxMix] (%s)(%s)", lpObj->AccountID, lpObj->Name);
		return;
	}

	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xBC, 0x00, sizeof(pMsg));

	if ( lpObj->ChaosLock == TRUE )
	{
		g_Log.Add("[ElementalBoxMix] [%s][%s] Chaos Mix is already working", lpObj->AccountID, lpObj->Name);
		pMsg.result = 0;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	int iFreeSlots = 0;

	for ( int i = 0; i < EVENT_INVENTORY_SIZE; i++ )
	{
		if ( lpObj->pEventInventory[i].IsItem() == FALSE )
		{
			iFreeSlots++;
		}
	}

	if ( iFreeSlots <= 0 )
	{
		pMsg.result = 11;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	int iPos[5] = { -1, -1, -1, -1, -1 };
	int iCount[5] = { 0, 0, 0, 0, 0 };

	for ( int i = 0; i < EVENT_INVENTORY_SIZE; i++ )
	{
		CItem * lpItem = &lpObj->pEventInventory[i];

		if ( lpItem->IsItem() == TRUE && lpItem->m_Type >= ITEMGET(14,346) && lpItem->m_Type <= ITEMGET(14,350) && iPos[lpItem->m_Type - ITEMGET(14,346)] == -1 )
		{
			iPos[lpItem->m_Type - ITEMGET(14,346)] = i;
			iCount[lpItem->m_Type - ITEMGET(14,346)] = (int)lpItem->m_Durability;
		}
	}

	int iBoxCount = iFreeSlots;

	for ( int n = 0; n < 5; n++ )
	{
		if ( iCount[n] < iBoxCount )
		{
			iBoxCount = iCount[n];
		}
	}

	if ( iBoxCount < 1 )
	{
		pMsg.result = 10;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	lpObj->ChaosLock = TRUE;

	for ( int n = 0; n < 5; n++ )
	{
		CItem * lpItem = &lpObj->pEventInventory[iPos[n]];
		lpItem->m_Durability -= iBoxCount;

		if ( lpItem->m_Durability >= 1.0f )
		{
			this->GCEventItemDurSend(aIndex, iPos[n], lpItem->m_Durability);
		}
		else
		{
			gObjEventInventoryDeleteItem(aIndex, iPos[n]);
			this->GCEventInventoryItemDeleteSend(aIndex, iPos[n], 1);
		}
	}

	for ( int i = 0; i < iBoxCount; i++ )
	{
		ItemSerialCreateSend(aIndex, 226, 0, 0, ITEMGET(14,351), 0, 1, 0, 0, 0, aIndex, 0, 0, 0, 0, 0);
	}

	g_Log.Add("[ElementalBoxMix] [%s][%s] mix succeed : iElementalBoxCount:%d", lpObj->AccountID, lpObj->Name, iBoxCount);

	lpObj->ChaosLock = FALSE;
	pMsg.result = 9;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// MuHelperPlus settings: kept by the DataServer (dump 140458D70 -> DS BF)
static_assert(sizeof(((PMSG_MUHELPERPLUS_DATA *)0)->btData) == MUHELPERPLUS_DATA_SIZE, "PMSG_MUHELPERPLUS_DATA");

void GameProtocol::CGReqMuHelperPlusSave(PMSG_MUHELPERPLUS_DATA *lpMsg, int aIndex)
{
	if ( !ObjectMaxRange(aIndex) || gObj[aIndex].Type != OBJ_USER || lpMsg->h.c != 0xC2 || MAKE_NUMBERW(lpMsg->h.sizeH, lpMsg->h.sizeL) < sizeof(PMSG_MUHELPERPLUS_DATA) )
	{
		return;
	}

	GDReqMuHelperPlusSave(aIndex, lpMsg->btData);
}

// D7 (dump 1403E91B0): remaining time of an event of the event window, asked to the server that runs it
void GameProtocol::CGReqD7(BYTE* aRecv, int aIndex)	// dump 1403E91B0
{
	if (gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	BYTE btEventType = 0xFF;

	switch (aRecv[3])
	{
		case 0x01: btEventType = EVENT_REMAIN_DEVILSQUARE; break;
		case 0x02: btEventType = EVENT_REMAIN_BLOODCASTLE; break;
		case 0x04: btEventType = EVENT_REMAIN_CHAOSCASTLE; break;
		case 0x05: btEventType = EVENT_REMAIN_ILLUSIONTEMPLE; break;
		case 0x08:
			btEventType = EVENT_REMAIN_BOSSBATTLE;

			if (g_ConfigRead.server.GetServerType() == SERVER_NORMAL)	// the Boss Battle runs here
			{
				GCSendEventRemainTime(aIndex, 8, g_BossBattleEvent.GetRemainMinutes(), 0);
				return;
			}
			break;
		case 0x09: btEventType = EVENT_REMAIN_DOPPELGANGER; break;
		case 0x0A: btEventType = EVENT_REMAIN_IMPERIALGUARDIAN; break;
		case 0x0B: btEventType = EVENT_REMAIN_CRYWOLF; break;
	}

	GDReqEventRemainTime(aIndex, btEventType, aRecv[4]);
}
void GameProtocol::CGReqDSN(BYTE* aRecv, int aIndex) // Tormented Square Battle: dump 140617D70 (sub 01) / 140618240 (sub 02)
{
	switch ( aRecv[3] )
	{
		case 0x01:
			g_DevilSquareNormal.CGReqDSNEnter((PMSG_REQ_DSN_ENTER *)aRecv, aIndex);
			break;
		case 0x02:
			g_DevilSquareNormal.CGReqAcceptEnterDSN((PMSG_REQ_DSN_ACCEPTENTER *)aRecv, aIndex);
			break;
	}
}

// D2:0F kind of a cash shop item (dump 140317F90). D2:10 search of the storage / gift list (DataServer DD:00, CItemShop)
void GameProtocol::CGReqCashShop(BYTE* aRecv, int aIndex) // dump 140315710 (sub 0F) / 140313250 (sub 10)
{
	if ( aRecv[3] == 0x10 )
	{
		g_CashShop.CGReqInventorySearch(&gObj[aIndex], (PMSG_REQ_CASHSHOP_INVENTORY_SEARCH *)aRecv);
		return;
	}

	if ( aRecv[3] != 0x0F )
	{
		return;
	}

	PMSG_REQ_CASHSHOP_ITEM_KIND * lpMsg = (PMSG_REQ_CASHSHOP_ITEM_KIND *)aRecv;
	int iItemNum = lpMsg->wItemNum;
	BYTE btKind = 0;
	LPITEM_ATTRIBUTE lpAttr = GetItemAttr(iItemNum);

	if ( lpAttr != NULL )
	{
		if ( lpAttr->ItemKindA == 7 )
		{
			btKind = 2;
		}
		else if ( iItemNum == 7330 || iItemNum == 7331 || (iItemNum >= 6753 && iItemNum <= 6757) || iItemNum == 6780 ||
			(iItemNum >= 6812 && iItemNum <= 6815) || iItemNum == 7259 || iItemNum == 7337 || iItemNum == 7449 ||
			iItemNum == 10297 || iItemNum == 10306 || iItemNum == 10307 || iItemNum == 10333 || iItemNum == 10484 )
		{
			btKind = 3;
		}
		else
		{
			btKind = 4;
		}
	}

	PMSG_ANS_CASHSHOP_ITEM_KIND pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xD2, 0x0F, sizeof(pMsg));
	pMsg.wItemNum = iItemNum;
	pMsg.btKind = btKind;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// maps of the events that keep the party (dump CGReqPartyLeaderChange: 45..49, 82..90, 98..99)
static bool IsEventMapForPartyLeaderChange(int iMapNumber)
{
	return (iMapNumber >= 45 && iMapNumber <= 49) || (iMapNumber >= 82 && iMapNumber <= 90) || ITL_MAP_RANGE(iMapNumber) || (iMapNumber >= 103 && iMapNumber <= 106);
}

// EF:07 leader change of a matching party (dump CGReqPartyLeaderChange 14060DF20); 25 / 26 MuHelper party (dump 14060E230 / 14060E2D0)
void GameProtocol::CGReqPartyMatching(BYTE* aRecv, int aIndex)
{
	if (aRecv[3] == 0x25)	// MuHelper party leader invites a user of any channel (dump 14060E230)
	{
		if (gObjIsConnected(aIndex) == FALSE)
		{
			return;
		}

		LPOBJ lpObj = &gObj[aIndex];
		PMSG_REQ_MUHELPER_PARTY_INVITE * lpMsg = (PMSG_REQ_MUHELPER_PARTY_INVITE *)aRecv;

		if (lpObj->PartyNumber >= 0 && gParty.Isleader(lpObj->PartyNumber, aIndex, lpObj->DBNumber) != FALSE &&
			lpObj->m_PlayerData->m_bPartyMatchingLeader == true && g_ConfigRead.server.GetServerType() == SERVER_NORMAL)
		{
			char szName[MAX_ACCOUNT_LEN + 1];
			memset(szName, 0x00, sizeof(szName));
			memcpy(szName, lpMsg->szName, MAX_ACCOUNT_LEN);

			GDReqMuHelperPartyInvite(aIndex, szName);
		}

		return;
	}

	if (aRecv[3] == 0x26)	// answer to the invitation (dump 14060E2D0)
	{
		if (gObjIsConnected(aIndex) == FALSE)
		{
			return;
		}

		PMSG_REQ_MUHELPER_PARTY_INVITE_ANSWER * lpMsg = (PMSG_REQ_MUHELPER_PARTY_INVITE_ANSWER *)aRecv;

		char szLeaderName[MAX_ACCOUNT_LEN + 1];
		char szName[MAX_ACCOUNT_LEN + 1];
		memset(szLeaderName, 0x00, sizeof(szLeaderName));
		memset(szName, 0x00, sizeof(szName));
		memcpy(szLeaderName, lpMsg->szLeaderName, MAX_ACCOUNT_LEN);
		memcpy(szName, gObj[aIndex].Name, MAX_ACCOUNT_LEN);

		GDReqAcceptMemberJoin(aIndex, lpMsg->iAccept == 1 ? 3 : 2, szLeaderName, szName, 0, 0);
		return;
	}

	if (aRecv[3] != 0x07)
	{
		return;
	}

	// dump 14060DF6B: a user playing and not leaving the game (140665CD0)
	if (ObjectMaxRange(aIndex) == false || gObjIsConnectedEx(aIndex) == FALSE || gObj[aIndex].Type != OBJ_USER ||
		gObj[aIndex].m_PlayerData->m_bUsePartyMatching == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	int iPartyNumber = lpObj->PartyNumber;

	if (gParty.Isleader(iPartyNumber, aIndex, lpObj->DBNumber) == FALSE)
	{
		GCPartyLeaderChangeResult(aIndex, 0, 0);
		return;
	}

	for (int i = 0; i < MAX_USER_IN_PARTY; i++)	// no change while a member plays an event
	{
		int iUser = gParty.m_PartyS[iPartyNumber].Number[i];

		if (ObjectMaxRange(iUser) == true && IsEventMapForPartyLeaderChange(gObj[iUser].MapNumber) == true)
		{
			GCPartyLeaderChangeResult(aIndex, 0, 0);
			return;
		}
	}

	char szNewLeader[MAX_ACCOUNT_LEN+1];

	memcpy(szNewLeader, &aRecv[4], MAX_ACCOUNT_LEN);
	szNewLeader[MAX_ACCOUNT_LEN] = 0;

	// dump 14060E068..14060E0DF: on the BattleCore server the client names the member by its real name of the home server
	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		char szName[MAX_ACCOUNT_LEN+1];

		memset(szName, 0, sizeof(szName));

		if (gParty.GetBattleCoreMemberName(iPartyNumber, szNewLeader, szName) == true)
		{
			strcpy(szNewLeader, szName);
		}
	}

	int iSlot = -1;

	if (gParty.GetSlotByName(iPartyNumber, szNewLeader, iSlot) == true)
	{
		int iUser = -1;
		int iDbNumber = 0;

		if (gParty.GetIndexUser(iPartyNumber, iSlot, iUser, iDbNumber) == FALSE)
		{
			GCPartyLeaderChangeResult(aIndex, 0, 0);
			g_Log.Add("User Not found %s", "GameProtocol::CGReqPartyLeaderChange");
			return;
		}

		// dump 14060E156..14060E190: the new leader must be playing and out of the maps 82..90, 45..49 and 98..99 (the maps
		// 103..106 of the member loop are not checked here)
		int iMap = gObj[iUser].MapNumber;

		if (gObjIsConnectedGP(iUser) == FALSE || (iMap >= 82 && iMap <= 90) || (iMap >= 45 && iMap <= 49) || ITL_MAP_RANGE(iMap))
		{
			GCPartyLeaderChangeResult(aIndex, 0, 0);
			return;
		}
	}

	GDReqPartyLeaderChange(aIndex, szNewLeader);	// dump 14060DF20 (EF:07)
}
// ---------------------------------------------------------------
// Grouped headcodes (new systems)
// ---------------------------------------------------------------
void GameProtocol::CGReqBossZone(BYTE* aRecv, int aIndex) // 0x76
{
	switch ( aRecv[3] )
	{
		case 0x01:	// dump 140461D30
			g_NixiesLakeBossZone.RecvReqChkEnterBossZone((LPPMSG_REQ_CHK_ENTER_ON_NIXIES_NIX_BOSS_ZONE)aRecv, aIndex);
			break;
		case 0x02:	// dump 140461E20
			g_NixiesLakeBossZone.RecvReqEnterBossZone((LPPMSG_REQ_ENTER_ON_NIXIES_NIX_BOSS_ZONE)aRecv, aIndex);
			break;
		case 0x03:	// dump 140461F50
			g_NixiesLakeBossZone.RecvReqEnterBossZoneByInvite((LPPMSG_ANS_INVITE_ON_NIXIES_NIX_BOSS_ZONE_WITH_PARTYMEMBER)aRecv, aIndex);
			break;
		case 0x10:	// dump 140463C80
			g_NixiesLakeBoss.RecvSendIceBreathAttack((LPPMSG_ICE_BREATH_ATTACK)aRecv, aIndex);
			break;
		default:   g_GodOfDarkness.CGReqEnter(aRecv, aIndex); break;	// God of Darkness enter boss zone (dump 140431CB0)
	}
}

void GameProtocol::CGReqLabyrinth(BYTE* aRecv, int aIndex) // 0x77
{
	// dump: Labyrinth::CGReqCheckLabyrinthEntering 140445620 (sub 00), CGReqEnterLabyrinth 140445840 (01),
	// CGReqMoveLabyrinthZone 140445DC0 (05), CGReqGetLabyrinthLeagueInfo 1404454D0 (18), CGReqLeaveLabyrinth 140446190 (20)
	g_Labyrinth.CGReqLabyrinth(aRecv, aIndex);
}

void GameProtocol::CGReqSocketItem(BYTE* aRecv, int aIndex) // 0x78
{
	// dump: CGReqUpgradeSocketItem 14061BCC0 (01), CGReqExtractSeedInven 14061BE60 (02), CGReqSetSeedSphereInven 14061BFC0 (03),
	// CGReqRemoveSeedSphereInven 14061C120 (04), CGReqCompositeSeedSphereInven 14061C290 (05),
	// CGReqUpgradeSeedSphereInven 14061C3E0 (06), CGReqDeleteSocket 14061C530 (07)
	g_SocketItemMix.CGReqSocketItemMix(aRecv, aIndex);
}

void GameProtocol::CGReqPersonalStore(BYTE* aRecv, int aIndex) // 0x7C
{
	g_PersonalStore.CGReqPersonalStore(aRecv, aIndex);
}

void GameProtocol::CGReqSkillTree4th(BYTE* aRecv, int aIndex) // 0x7E (C3/C4)
{
	// dump: 01 1400867C0 (add magic), 05 140086B50 (add side option), 07 140086F10 (stat distribution)
	switch ( aRecv[3] )
	{
		case 0x01:
			g_SkillTree4th.CGReqAddSkill((PMSG_REQ_SKILLTREE4TH_ADD *)aRecv, aIndex);
			break;
		case 0x05:
			g_SkillTree4th.CGReqAddSideOption((PMSG_REQ_SKILLTREE4TH_SIDE_ADD *)aRecv, aIndex);
			break;
		case 0x07:
			g_SkillTree4th.CGReqStatDistribution((PMSG_REQ_SKILLTREE4TH_STAT *)aRecv, aIndex);
			break;
	}
}

void GameProtocol::CGReqArtifact(BYTE* aRecv, int aIndex) // 0x83
{
	// dump: 00 CGReqMoveArtifactToInventory 1402A0DB0, 01 CGReqAbilityCardConversion 140286BE0, 02 1402A1530,
	// 03 CGReqAbilityCardLevelUp 1402861E0, 07 CGAbilityCardItemGetRequest 1406217F0, 10 CGBeattackRecv 140620850,
	// 11 1402A1460, 13 CGReqAbilityCardReduction 140286710, 15 Boss Battle enter 1402C4A50, 18 UpgradeArtifactItemLevel 1402A14D0,
	// A0 CGReqMoveArtifact 1402A08F0, FA CGReqPlaceArtifact 1402A03B0
	switch ( aRecv[3] )
	{
		case 0x00:
			g_ArtifactSystem.CGReqMoveToInventory((PMSG_REQ_ARTIFACT_MOVE_TO_INVENTORY *)aRecv, aIndex);
			break;
		case 0x01:
			g_AbilityCard.CGReqConversion((PMSG_REQ_ABILITY_CARD_CONVERSION *)aRecv, aIndex);
			break;
		case 0x02:
			g_ArtifactSystem.CGReqUpgradeGrade((PMSG_REQ_ARTIFACT_GRADE *)aRecv, aIndex);
			break;
		case 0x11:
			g_ArtifactSystem.CGReqFullSetOption((PMSG_REQ_ARTIFACT_FULL_SET *)aRecv, aIndex);
			break;
		case 0x15:
			g_BossBattleEvent.CGReqEnter(aIndex);
			break;
		case 0x18:
			g_ArtifactSystem.CGReqUpgradeLevel((PMSG_REQ_ARTIFACT_LEVEL *)aRecv, aIndex);
			break;
		case 0xA0:
			g_ArtifactSystem.CGReqMove((PMSG_REQ_ARTIFACT_MOVE *)aRecv, aIndex);
			break;
		case 0xFA:
			g_ArtifactSystem.CGReqPlace((PMSG_REQ_ARTIFACT_PLACE *)aRecv, aIndex);
			break;
		case 0x03:
			g_AbilityCard.CGReqLevelUp((PMSG_REQ_ABILITY_CARD_LEVELUP *)aRecv, aIndex);
			break;
		case 0x07:
			g_AbilityCard.CGItemGetRequest((PMSG_REQ_ABILITY_CARD_GET *)aRecv, aIndex);
			break;
		case 0x13:
			g_AbilityCard.CGReqReduction((PMSG_REQ_ABILITY_CARD_REDUCTION *)aRecv, aIndex);
			break;
		case 0x05:	// ignored by the dump
			break;
		case 0x10:	// 140620850: monsters touching the cord of the Bond skill (2022) -> buff 342 + Lua Bond_Dot (BondSkill.cpp)
			g_BondSkill.CGReqBondAttack(aRecv, aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// Local SDK dispatch integration of S22 GameServer sub_1405CA8B0 and
// recovery consumer sub_1400A2E50: preserve the physical client97 frame size.
void GameProtocol::CGReqMisc97(BYTE* aRecv, int aIndex, int iSize) // 0x97
{
	if (aRecv == NULL || iSize < sizeof(PBMSG_HEAD2))
	{
		return;
	}

	switch ( aRecv[3] )
	{
		case 0x34: // was 4C/00
			g_MineSystem.MineTwinkle((PMSG_REQ_MINETWINKLE *)aRecv, aIndex);
			break;
		case 0x06: // was 4C/01
			g_MineSystem.RewardMineTwinkle((PMSG_REQ_MINETWINKLE_REWARD *)aRecv, aIndex);
			break;
		case 0x21: // was 4C/03, dump 14052B860
			g_MineSystem.FailMineTwinkle((PMSG_ANS_MINETWINKLE_END_ANIMATION *)aRecv, aIndex, false);
			break;
		case 0x11: // CGReqGuardianRepair 14061F080
			g_PetTrainerMix.CGReqGuardianRepair((PMSG_REQ_GUARDIAN_REPAIR *)aRecv, aIndex);
			break;
		case 0x3B: // CPetTrainerMix::PetTrainerMixInventory 14061EF00
			g_PetTrainerMix.CGReqMix((PMSG_REQ_PETTRAINER_MIX *)aRecv, aIndex);
			break;
		case 0x01: // DeathExpPotion use 1400A2E50
			g_DeathExpPotionMng.CGReqUse(aRecv, aIndex, iSize);
			break;
		case 0x03: // DeathExpPotion inventory 1400A31A0
			g_DeathExpPotionMng.CGReqOpen(aIndex);
			break;
		case 0x04: // CWingVoucherMng shuffle options 1406AE220
			g_WingVoucherMng.CGReqShuffleOptions(aIndex);
			break;
		case 0x09: // CWingVoucherMng::CGReqWingVoucherWindowClose 1406ADFF0
			g_WingVoucherMng.CGReqWindowClose(aIndex);
			break;
		case 0x20: // CWingVoucherMng::CGReqWingVoucherExchange 1406AE620
			g_WingVoucherMng.CGReqExchange(aIndex);
			break;
		case 0x33: // CWingVoucherMng select reward 1406AE0A0
			g_WingVoucherMng.CGReqSelectReward((PMSG_REQ_WINGVOUCHER_SELECT *)aRecv, aIndex);
			break;
		case 0x05: // SeasonPass reward 140486B10
			g_SeasonPassMng.CGReqReward(aRecv, aIndex);
			break;
		case 0x07: // SeasonPass reward info 140486690
			g_SeasonPassMng.CGReqRewardInfo(aIndex);
			break;
		case 0x08: // SeasonPass special shop 1404873C0
			g_SeasonPassMng.CGReqSpecialShop(aIndex);
			break;
		case 0x10: // SeasonPass mission info 140486830
			g_SeasonPassMng.CGReqMissionInfo(aIndex);
			break;
		case 0x31: // SeasonPass ticket 140487070
			g_SeasonPassMng.CGReqUseTicket(aRecv, aIndex);
			break;
		case 0x3A: // SeasonPass special shop buy 1404874B0
			g_SeasonPassMng.CGReqSpecialShopBuy(aRecv, aIndex);
			break;
		case 0x32: // character list order 140620E70
			this->CGReqCharacterListOrder((PMSG_REQ_CHARACTER_LIST_ORDER *)aRecv, aIndex);
			break;
		case 0x35: // guardian option change 14061EFF0
			g_PetTrainerMix.CGReqGuardianOptChange((PMSG_REQ_GUARDIAN_OPT_CHANGE *)aRecv, aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// B1:35 (dump 14061F650)
void GameProtocol::CGReqAccountUnlocked(int aIndex)
{
	if (gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bSecurityCheck == false)
	{
		return;
	}

	PMSG_ACCOUNT_UNLOCKED pMsg;

	PHeadSubSetW((LPBYTE)&pMsg, 0x55, 0x21, sizeof(pMsg));
	memset(pMsg.btState, 1, sizeof(pMsg.btState));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGReqQuestZoneB1(BYTE* aRecv, int aIndex) // 0xB1
{
	switch ( aRecv[3] )
	{
		case 0x21:	// EvoMon reward card selected, dump 1403F4E30
			g_EvoMonRenewal.CGReqSelectRewardBox(aRecv, aIndex);
			break;
		case 0x30:	// EvoMon reward UI closed, dump 1403F4E90
			g_EvoMonRenewal.CGReqCloseRewardBox(aIndex);
			break;
		case 0x08:	// 4th class quest, to the lobby (dump 140083290)
			g_4thClassQuest.CGReqMoveZone(aIndex);
			break;
		case 0x22:	// 5th class quest, to the lobby (dump 1400982D0)
			g_5thClassQuest.CGReqMoveZone(aIndex);
			break;
		case 0x33:	// 4th class quest start (dump 140083B40)
			g_4thClassQuest.CGReqStartQuest(aIndex);
			break;
		case 0x34:	// 4th class quest area (dump 140083360)
			g_4thClassQuest.CGReqEnterArea(aIndex);
			break;
		case 0x36:	// 5th class quest area (dump 1400983A0)
			g_5thClassQuest.CGReqEnterArea(aIndex);
			break;
		case 0x3A:	// 5th class quest start (dump 140098BA0)
			g_5thClassQuest.CGReqStartQuest(aIndex);
			break;
		case 0x09:	// HarmonyOptionRenewal mix (dump 14061F8D0)
			g_HarmonyOptionRenewal.CGReqMix((PMSG_REQ_HARMONY_RENEWAL_MIX *)aRecv, aIndex);
			break;
		case 0x32:	// purity mix of the harmony window (dump 14061F850)
			if (ObjectMaxRange(aIndex) == true && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_IfState.use == 1)
			{
				gObj[aIndex].bIsChaosMixCompleted = true;
				g_HarmonyOptionRenewal.CGReqPurityMix((PMSG_REQ_HARMONY_INVENTORY_MIX *)aRecv, aIndex);
			}
			break;
		case 0x3B:	// harmony options of an item (dump 14061F5F0)
			g_HarmonyOptionRenewal.CGReqItemOption((PMSG_REQ_HARMONY_RENEWAL_ITEM *)aRecv, aIndex);
			break;
		case 0x3C:	// HarmonyOptionRenewal remove (dump 1406204E0)
			g_HarmonyOptionRenewal.CGReqRemove((PMSG_REQ_HARMONY_RENEWAL_REMOVE *)aRecv, aIndex);
			break;
		case 0x3D:	// smelt mix of the harmony window (dump 14061F890)
			if (ObjectMaxRange(aIndex) == true && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].m_IfState.use == 1)
			{
				gObj[aIndex].bIsChaosMixCompleted = true;
				g_HarmonyOptionRenewal.CGReqSmeltMix((PMSG_REQ_HARMONY_INVENTORY_MIX *)aRecv, aIndex);
			}
			break;
		case 0x3E:	// harmony options of a storage (dump 14061F620)
			g_HarmonyOptionRenewal.CGReqOptionList((PMSG_REQ_HARMONY_RENEWAL_LIST *)aRecv, aIndex);
			break;
		case 0x3F:	// HarmonyOptionRenewal confirm / cancel (dump 14061FC70)
			g_HarmonyOptionRenewal.CGReqConfirm((PMSG_REQ_HARMONY_RENEWAL_CONFIRM *)aRecv, aIndex);
			break;
		case 0x20:	// harmony options of every offer of a personal store (dump 14061F6D0)
			g_PersonalStore.CGReqHarmonyInfo((PMSG_REQ_PSTORE_HARMONY_INFO *)aRecv, aIndex, PSTORE_HARMONY_ALL_OFFERS);
			break;
		case 0x31:	// harmony options of the items of a personal store offer (dump 14061F7D0)
			g_PersonalStore.CGReqHarmonyInfo((PMSG_REQ_PSTORE_HARMONY_INFO *)aRecv, aIndex, PSTORE_HARMONY_OFFER_ITEMS);
			break;
		case 0x39:	// harmony options of a personal store offer (dump 14061F750)
			g_PersonalStore.CGReqHarmonyInfo((PMSG_REQ_PSTORE_HARMONY_INFO *)aRecv, aIndex, PSTORE_HARMONY_OFFER);
			break;
		case 0x35:	// dump 14061F650
			this->CGReqAccountUnlocked(aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// S22 IGC.GameServer_R_dump.exe sub_14061CEE0: E8:00 -> E8:00 [4] result only on a refusal (0 busy, 2 not splittable, 3 bad position /
// no room, 4 count); the position check is virtualized, the rest of the inventory / event inventory split is plain code
// the split and the bundle hold the per-user lock of the overlap items (USER_DATA +0x11DE8) from the state checks to every exit
struct OVERLAP_ITEM_LOCK
{
	CRITICAL_SECTION * m_lpCriti;

	OVERLAP_ITEM_LOCK(CRITICAL_SECTION * lpCriti) : m_lpCriti(lpCriti)
	{
		EnterCriticalSection(this->m_lpCriti);
	}

	~OVERLAP_ITEM_LOCK()
	{
		LeaveCriticalSection(this->m_lpCriti);
	}
};

void GameProtocol::CGOverlapItemSplitRequest(PMSG_REQ_OVERLAP_ITEM_SPLIT *lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	BYTE btSource = lpMsg->btSourcePos;
	BYTE btCount = lpMsg->btCount;
	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xE8, 0x00, sizeof(pMsg));
	pMsg.result = 0;

	if (this->PacketCheckTime(aIndex) == false)
	{
		return;
	}

	if (btCount == 0)	// dump 14061CF63: anti-hack file and log, with the IP
	{
		AntiHackLog->Output("(%d)[%s][%s][%s] Attempt to split-item hack", aIndex, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
		g_Log.AddC(TColor::Red, "(%d)[%s][%s][%s] Attempt to split-item hack", aIndex, lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->m_PlayerData->m_bSecurityCheck == false)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,521), aIndex, 1);
		return;
	}

	if (lpObj->m_bMapSvrMoveReq == true)	// dump 14061D0C3
	{
		g_Log.Add("[CGOverlapItemSplitRequest] MapServerMove User. Can't Split. return!! [%s], IP [%s]", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->m_bMapSvrMoveQuit == true)	// dump 14061D146
	{
		g_Log.Add("[CGOverlapItemSplitRequest] m_bMapSvrMoveQuit is true . Can't Split. return!! [%s], IP [%s]", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->CloseType != -1)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(lpObj) == true)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGOverlapItemSplitRequest)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(lpObj) == true)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGOverlapItemSpitRequest)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	// dump 14061D3C3..14061D53E: an open interface, mining, a duel (current, reserved or requested) answer 0
	if (lpObj->m_IfState.use != 0 || lpObj->ChaosLock == TRUE || lpObj->m_PlayerData->m_bIsMining == true || g_NewPVP.IsDuel(*lpObj) ||
		g_NewPVP.IsDuelReserved(*lpObj) || g_NewPVP.IsDuelRequested(*lpObj))
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (!::gObjFixInventoryPointer(aIndex))	// dump 14061D53E
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if (lpObj->pTransaction == 1)	// dump 14061D576
	{
		g_Log.Add("[%s][%s] CGOverlapItemSplitRequest() Failed : Transaction == 1, IF_TYPE : %d", lpObj->AccountID, lpObj->Name, lpObj->m_IfState.type);
		return;
	}

	// dump: taken in the VM part after 14061D645, released on every exit (14061D680 .. 14061E4A1)
	OVERLAP_ITEM_LOCK Lock(&lpObj->m_PlayerData->m_OverlapItemCriti);

	// dump 14061D6E0..14061DE6A (inventory) / 14061DE74..14061E48C (event inventory): the cash / premium items without Common.ini
	// [General] AllowSplitCashShopItems, period items and lucky items (140502BD0) answer 0
	bool bEventInventory = (lpMsg->btInventoryType == 1);

	if (lpMsg->btInventoryType > 1)
	{
		return;
	}

	if ((bEventInventory == false && (btSource < INVETORY_WEAR_SIZE || btSource >= MAIN_INVENTORY_SIZE || lpObj->pInventory[btSource].IsItem() == FALSE)) ||
		(bEventInventory == true && (btSource >= EVENT_INVENTORY_SIZE || lpObj->pEventInventory[btSource].IsItem() == FALSE)))
	{
		pMsg.result = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	CItem * lpItem = (bEventInventory == true) ? &lpObj->pEventInventory[btSource] : &lpObj->pInventory[btSource];

	if (((IsCashItem(lpItem->m_Type) == TRUE || IsPremiumItem(lpItem->m_Type) == TRUE) && g_ConfigRead.data.common.AllowSplitCashShopItems == false) ||
		lpItem->IsPeriodItem() == TRUE || g_LuckyItemManager.IsLuckyItemEquipment(lpItem->m_Type) == TRUE)
	{
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	ITEM_ATTRIBUTE * lpAttr = GetItemAttr(lpItem->m_Type);

	if (lpAttr == NULL)
	{
		return;
	}

	if (bEventInventory == true)
	{
		if (lpAttr->Durability == 0)
		{
			pMsg.result = 2;
		}

		if (lpItem->m_Durability - btCount <= 0.0f)
		{
			pMsg.result = 4;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}

		CMapItem TempItem;
		TempItem.Convert(lpItem->m_Type, 0, 0, 0, 0, 0, 0, NULL, 0xFF, 0, CURRENT_DB_VERSION);

		BYTE btFreePos = gObjEventInventoryInsertItemTemp(lpObj, &TempItem);	// dump 14061E1B7 (14069B470)

		if (btFreePos == 0xFF)
		{
			pMsg.result = 3;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			return;
		}

		int iOldDur = (int)lpItem->m_Durability;

		lpItem->m_Durability -= btCount;
		this->GCEventItemDurSend(aIndex, btSource, (BYTE)lpItem->m_Durability);

		// dump 14061E2A1..14061E3BC: ItemCreateEx with destination 210 (ITEMCREATE_INVENTORY_POS), type, level, count as
		// durability, the user as loot owner and the free event inventory position found above
		ItemCreateInventoryPos(aIndex, lpItem->m_Type, (BYTE)lpItem->m_Level, btCount, btFreePos);

		g_Log.Add("[%s][%s] Item Split [%s] Dur [%d] -> [%d]", lpObj->AccountID, lpObj->Name, lpAttr->Name, iOldDur, (int)lpItem->m_Durability);
		return;
	}

	if (lpAttr->Durability == 0)
	{
		pMsg.result = 2;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (lpAttr->ItemOverlap == 0)	// dump 14061D98E: no answer
	{
		g_Log.AddC(TColor::Red, "[ANTI-HACK][%s][%s] Try split Non-splittable item [%s]", lpObj->AccountID, lpObj->Name, lpAttr->Name);
		return;
	}

	BYTE btOldDur = (BYTE)(int)lpItem->m_Durability;

	if (btOldDur <= btCount)
	{
		g_Log.Add("[%s][%s] Item Split [%s] FAIL [%d/%d]", lpObj->AccountID, lpObj->Name, lpAttr->Name, btOldDur, btCount);
		pMsg.result = 4;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	if (CheckInventoryEmptySpace(lpObj, lpAttr->Height, lpAttr->Width) == FALSE)
	{
		g_Log.Add("[%s][%s] Item Split [%s] FAIL No Empty Space", lpObj->AccountID, lpObj->Name, lpAttr->Name);
		pMsg.result = 3;
		IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
		return;
	}

	// dump 14061DB6D: no E8:00 answer on success, the new stack arrives with the item create; a stack left empty is deleted (14061DC0F)
	lpItem->m_Durability -= btCount;

	if (lpItem->m_Durability <= 0.0f)
	{
		gObjInventoryDeleteItem(aIndex, btSource);
		this->GCInventoryItemDeleteSend(aIndex, btSource, 1);
	}
	else
	{
		this->GCItemDurSend(aIndex, btSource, (BYTE)lpItem->m_Durability, 0);
	}

	// dump 14061DC9F: ItemCreateEx (14061DDE1) with destination 235 (inventory insert), the count as durability, the user as loot
	// owner and the element of the stack (+0x25)
	ItemSerialCreateSend(aIndex, ITEMCREATE_INVENTORY_INSERT, lpObj->X, lpObj->Y, lpItem->m_Type, (BYTE)lpItem->m_Level, btCount, 0, 0, 0, aIndex, 0, 0, 0, NULL,
		lpItem->m_BonusSocketOption);

	g_Log.Add("[%s][%s] Item Split OK [%s] Dur [%d] -> [%d]", lpObj->AccountID, lpObj->Name, lpAttr->Name, btOldDur, (int)lpItem->m_Durability);
}

// dump 1406A4C00: a full stack of these becomes one item of the bundle (level kept, 0 for 12,144 / 12,146); only 12,144 keeps the
// element (1406A4C9C), any other bundle has none (the caller's 0xFF). A KindA 24 item outside the list returns 1 with no type (-1,
// 1406A4E1A), whose ItemCreateEx (1403B7980) is refused and the joined stack lost: original defect (item loss) guarded, such a stack
// is created as it is
static bool GetBundleItem(int iType, int iLevel, BYTE btElement, int & iBundleType, int & iBundleLevel, BYTE & btBundleElement)
{
	static const int s_Bundles[][2] = {
		{ ITEMGET(14,29), ITEMGET(14,28) }, { ITEMGET(14,110), ITEMGET(14,111) }, { ITEMGET(12,144), ITEMGET(12,145) },
		{ ITEMGET(12,146), ITEMGET(12,149) }, { ITEMGET(13,145), ITEMGET(13,146) }, { ITEMGET(14,101), ITEMGET(14,102) },
		{ ITEMGET(14,290), ITEMGET(14,293) }, { ITEMGET(14,469), ITEMGET(14,470) },
		{ ITEMGET(20,43), ITEMGET(20,50) }, { ITEMGET(20,44), ITEMGET(20,51) }, { ITEMGET(20,45), ITEMGET(20,52) },
		{ ITEMGET(20,46), ITEMGET(20,53) }, { ITEMGET(20,47), ITEMGET(20,54) }, { ITEMGET(20,48), ITEMGET(20,55) },
		{ ITEMGET(20,49), ITEMGET(20,56) }, { ITEMGET(20,81), ITEMGET(20,82) }, { ITEMGET(20,87), ITEMGET(20,88) },
		{ ITEMGET(20,162), ITEMGET(20,163) },
	};

	for (int i = 0; i < sizeof(s_Bundles) / sizeof(s_Bundles[0]); i++)
	{
		if (s_Bundles[i][0] == iType)
		{
			iBundleType = s_Bundles[i][1];
			iBundleLevel = (iType == ITEMGET(12,144) || iType == ITEMGET(12,146)) ? 0 : iLevel;
			btBundleElement = (iType == ITEMGET(12,144)) ? btElement : 0xFF;
			return true;
		}
	}

	return false;
}

// E8:02 (dump 14061E4C0): joins every stack of the inventory with the other stacks of the same item, level and element; the
// full stacks of the bundled items become bundles
void GameProtocol::CGBundleItemInventory(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_ANS_BUNDLE_ITEM_INVENTORY pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, 0xE8, 0x02, sizeof(pMsg));
	pMsg.btPos = 0xFF;

	if (this->PacketCheckTime(aIndex) == false)
	{
		return;
	}

	if (lpObj->m_PlayerData->m_bSecurityCheck == false)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,521), aIndex, 1);
		return;
	}

	if (lpObj->m_bMapSvrMoveReq == true)	// dump 14061E4C0
	{
		g_Log.Add("[CGBundleItemInventory] MapServerMove User. Can't Split. return!! [%s], IP [%s]", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.Add("[CGBundleItemInventory] m_bMapSvrMoveQuit is true . Can't Split. return!! [%s], IP [%s]", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (lpObj->CloseType != -1 || lpObj->ChaosLock == TRUE)
	{
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(lpObj) == true)
	{
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGBundleItemInventory)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(lpObj) == true)
	{
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGBundleItemInventory)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	// no window, not mining, not in a duel (dump: obj+0xC38 / +0xC3C / +0xC40)
	if (lpObj->m_IfState.use != 0 || lpObj->m_PlayerData->m_bIsMining == true || ObjectMaxRange(lpObj->m_iDuelUser) == true ||
		ObjectMaxRange(lpObj->m_iDuelUserReserved) == true || ObjectMaxRange(lpObj->m_iDuelUserRequested) == true)
	{
		return;
	}

	if (gObjFixInventoryPointer(aIndex) == false)
	{
		g_Log.Add("[Fix Inv.Ptr] False Location - %s, %d", __FILE__, __LINE__);
	}

	if (lpObj->pTransaction == 1)
	{
		g_Log.Add("[%s][%s] CGBundleItemInventory() Failed : Transaction == 1, IF_TYPE : %d", lpObj->AccountID, lpObj->Name, lpObj->m_IfState.type);
		return;
	}

	OVERLAP_ITEM_LOCK Lock(&lpObj->m_PlayerData->m_OverlapItemCriti);	// dump 14061E768, released at the end (14061EBBC)

	for (int i = INVETORY_WEAR_SIZE; i < MAIN_INVENTORY_SIZE; i++)
	{
		CItem * lpItem = &lpObj->pInventory[i];

		if (lpItem->IsItem() == FALSE || ((IsCashItem(lpItem->m_Type) == TRUE || IsPremiumItem(lpItem->m_Type) == TRUE) &&
			g_ConfigRead.data.common.AllowSplitCashShopItems == false) || lpItem->IsPeriodItem() == TRUE)	// dump 14061E7DE
		{
			continue;
		}

		// S22 IGC.GameServer_R_dump.exe sub_14061E4C0 (14061E80F): the lucky equipment is never joined
		if (g_LuckyItemManager.IsLuckyItemEquipment(lpItem->m_Type) != FALSE)
		{
			continue;
		}

		int iType = lpItem->m_Type;
		bool bCollect = CCollectItemCount::IsCollectItem(iType);	// horn crystals count in m_ExtOption (dump KindA 29)
		int iMax = bCollect == true ? g_CollectItemCount.GetMaxCount(iType) : ItemAttribute[iType].ItemOverlap;
		int iCount = bCollect == true ? CCollectItemCount::GetCount(lpItem) : (int)lpItem->m_Durability;

		if (iMax <= 0)
		{
			continue;
		}

		// S22 IGC.GameServer_R_dump.exe sub_14061E4C0 (14061E84C / 14061E881): a stack already full answers E8:02 with its position
		if (iCount >= iMax)
		{
			pMsg.btPos = i;
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			continue;
		}

		int iLevel = lpItem->m_Level;
		BYTE btElement = lpItem->m_BonusSocketOption;
		int iTotal = iCount;
		bool bJoined = false;

		pMsg.btPos = i;

		for (int n = INVETORY_WEAR_SIZE; n < MAIN_INVENTORY_SIZE; n++)
		{
			CItem * lpOther = &lpObj->pInventory[n];

			if (n == i || lpOther->IsItem() == FALSE || lpOther->IsPeriodItem() == TRUE || lpOther->m_Type != iType ||
				lpOther->m_Level != iLevel || lpOther->m_BonusSocketOption != btElement)
			{
				continue;
			}

			int iOtherCount = bCollect == true ? CCollectItemCount::GetCount(lpOther) : (int)lpOther->m_Durability;

			if (iOtherCount >= iMax)
			{
				continue;
			}

			iTotal += iOtherCount;
			bJoined = true;
			gObjInventoryDeleteItem(aIndex, n);
			this->GCInventoryItemDeleteSend(aIndex, n, 1);
		}

		if (bJoined == false)
		{
			IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			continue;
		}

		gObjInventoryDeleteItem(aIndex, i);
		this->GCInventoryItemDeleteSend(aIndex, i, 1);

		while (iTotal > 0)
		{
			int iBundleType = iType;
			int iBundleLevel = iLevel;
			BYTE btBundleElement = 0xFF;
			iCount = min(iTotal, iMax);

			// dump 14061EA21 (destination 0xCC): every stack goes with ItemCreateEx (14061EB15 / 14061EB52) to the bundle / ItemBank
			// answer 204, which inserts it and answers E8:02 with its position
			if (iTotal > iMax && GetBundleItem(iType, iLevel, btElement, iBundleType, iBundleLevel, btBundleElement) == true)
			{
				ItemSerialCreateSend(aIndex, ITEMCREATE_ITEM_BANK, lpObj->X, lpObj->Y, iBundleType, iBundleLevel, 1, 0, 0, 0, aIndex, 0, 0, 0, NULL, btBundleElement);
			}
			else
			{
				ItemSerialCreateSend(aIndex, ITEMCREATE_ITEM_BANK, lpObj->X, lpObj->Y, iType, iLevel, iCount, 0, 0, 0, aIndex, 0, 0, 0, NULL, btElement);
			}

			iTotal -= iMax;
		}
	}
}

void GameProtocol::CGReqItemMixE8(BYTE* aRecv, int aIndex) // 0xE8
{
	switch ( aRecv[3] )
	{
		case 0x01: // CGReqEnchantItemMixButtonClick 14049FDF0
			g_EnchantItemMix.CGReqEnchantItemMixButtonClick((PMSG_REQ_ENCHANT_ITEM_MIX *)aRecv, aIndex);
			break;
		case 0x03: // CEnchantItemMix::CGReqEnchantItemMixOpen 1404A0890
			g_EnchantItemMix.CGReqEnchantItemMixOpen(aIndex);
			break;
		case 0x04: // CEnchantItemMix::CGReqEnchantItemMixClose 1404A0990
			g_EnchantItemMix.CGReqEnchantItemMixClose(aIndex);
			break;
		case 0x00: // CGOverlapItemSplitRequest 14061CEE0
			this->CGOverlapItemSplitRequest((PMSG_REQ_OVERLAP_ITEM_SPLIT *)aRecv, aIndex);
			break;
		case 0x02: // CGBundleItemInventory 14061E4C0
			this->CGBundleItemInventory(aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// dump 14032F5F0: event, boss and siege maps keep the character
// dump 14032F5F0: no channel change on the event / instance maps, the Ferea and Nixies boss zones, the Boss Battle map
// (139) out of the end state and the Labyrinth / 4th quest / Gaion instances (the 5th quest instance is allowed)
static bool IsChannelChangeMap(LPOBJ lpObj)
{
	int iMap = lpObj->MapNumber;

	switch (iMap)
	{
		case 39: case 41: case 42: case 58: case 92: case 96: case 97: case 121:
			return false;

		case 112:	// 1403F7D90
			if (g_FereaBossZone.IsFereaBossZone(lpObj->X, lpObj->Y) == true)
			{
				return false;
			}
			break;

		case 113:	// 140460CD0
			if (g_NixiesLakeBossZone.IsBossZone(lpObj->X, lpObj->Y) == true)
			{
				return false;
			}
			break;

		case 139:
			if (g_BossBattleEvent.GetState() != BOSSBATTLE_STATE_END)
			{
				return false;
			}
			break;
	}

	if (g_LastManStanding.IsOnEventMap(lpObj->m_Index) == true && g_LastManStanding.GetUserState(lpObj->m_Index) >= LMS_STATE_START_NOTICE)
	{
		return false;
	}

	if (IsLabyrinthInstanceMap(iMap) == true || Is4thQuestInstanceMap(iMap) == true || IsGaionInstanceMap(iMap) == true)
	{
		return false;
	}

	if (iMap == 9 || (iMap >= 11 && iMap <= 23) || iMap == 32 || iMap == 53 || (iMap >= 45 && iMap <= 49) || (iMap >= 82 && iMap <= 90) ||
		(iMap >= 98 && iMap <= 99))
	{
		return false;
	}

	if (lpObj->m_PlayerData->m_bIsMining == true)	// 14032F731: the mining state is closed, the result is not used
	{
		g_MineSystem.CheckMoveMapWhileMining(lpObj->m_Index);
	}

	return true;
}

// 61:75 -> JoinServer EC:00 (dump 14032E8E0)
void GameProtocol::CGReqChannelList(int aIndex)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Connected < PLAYER_LOGGED)
	{
		return;
	}

	if (g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,736), aIndex, 1);
		return;
	}

	GJReqChannelList(aIndex);
	g_Log.Add("[ChannelChange] Request Channel List [Acc:%s]", gObj[aIndex].AccountID);
}

// 61:72 -> JoinServer EC:01 (dump 14032E980)
void GameProtocol::CGReqChannelChange(PMSG_REQ_CHANNEL_CHANGE_CG *lpMsg, int aIndex)
{
	this->ReqChannelChange(aIndex, lpMsg->sServerCode, 0xFFFF, 0xFF, 0xFF);
}

// dump 14032EC80: channel change, optionally to a map / position of the new channel (party move)
void GameProtocol::ReqChannelChange(int aIndex, short sServerCode, WORD wMapNumber, BYTE btX, BYTE btY)
{
	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected != PLAYER_PLAYING || gObj[aIndex].Live == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->CloseType != -1)
	{
		g_Log.Add("[ChannelChange][%s] Error: Already Closing", lpObj->AccountID);
		return;
	}

	if (lpObj->m_bMapSvrMoveQuit == true || lpObj->m_bMapSvrMoveReq == true || lpObj->m_bMapSvrMoveReq_2 == true)
	{
		g_Log.Add("[ChannelChange] MapServerMove User. Can't do Channel Change. return!! [%s], IP [%s] ", lpObj->AccountID, lpObj->m_PlayerData->Ip_addr);
		return;
	}

	if (g_GremoryCase.IsWaitingItemReward(lpObj) == true)
	{
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(CGReqChannelChange)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend(Lang.GetText(lpObj->m_iLangID,561), aIndex, 1);
		return;
	}

	if (g_PersonalStore.IsTransaction(lpObj) == true)
	{
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(CGReqChannelChange)", lpObj->AccountID, lpObj->Name);
		this->GCServerMsgStringSend("Private Store transaction processing, please wait", aIndex, 1);
		return;
	}

	if (lpObj->m_IfState.use != 0)
	{
		g_Log.Add("[ChannelChange][%s] Error: Invalid Interface State", lpObj->AccountID);
		return;
	}

	if (IsChannelChangeMap(lpObj) == false)
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,737), aIndex, 1);
		g_Log.AddC(TColor::Red, "[ChannelChange] Error: Wrong MapNumber (%s)", lpObj->AccountID);
		return;
	}

	if (sServerCode < 0)
	{
		g_Log.Add("[ChannelChange][%s] Error: Invalid ChannelIndex [%d]", lpObj->AccountID, sServerCode);
		return;
	}

	if (sServerCode == g_ConfigRead.server.GetGameServerCode())
	{
		g_Log.Add("[ChannelChange][%s] Error: Trying to Channel Change to same channel [%d]", lpObj->AccountID, sServerCode);
		return;
	}

	if (gObjGensCombatPenalty(lpObj) == true)	// dump 14032EEFC: no channel change in a gens fight, penalty and ban
	{
		GJReqAccountBanUpdate(lpObj->AccountID, 1, 0, g_ConfigRead.data.common.GensPvPProtectionBanTime);
		return;
	}

	g_Log.Add("[ChannelChange][%s] Requested to Channel Change [%d -> %d]", lpObj->AccountID, g_ConfigRead.server.GetGameServerCode(), sServerCode);
	GJReqChannelChange(aIndex, sServerCode, wMapNumber, btX, btY);
}

void GameProtocol::CGReqPentagram(BYTE* aRecv, int aIndex) // 0x61 (was 0xEC)
{
	switch ( aRecv[3] )
	{
		case 0x90: // was EC/00, dump 14060C000
			this->CGReqInJewelPentagramItem((PMSG_REQ_IN_PENTAGRAM_JEWEL *)aRecv, aIndex);
			break;
		case 0x56: // was EC/01, dump 14060C1F0
			this->CGReqOutJewelPentagramItem((PMSG_REQ_OUT_PENTAGRAM_JEWEL *)aRecv, aIndex);
			break;
		case 0x31: // was EC/02, dump 14060C310
			this->CGReqRefinePentagramJewel((PMSG_REQ_REFINE_PENTAGRAM_JEWEL *)aRecv, aIndex);
			break;
		case 0x61: // was EC/03, dump 14060C420
			this->CGReqUpgradePentagramJewel((PMSG_REQ_UPGRADE_PENTAGRAM_JEWEL *)aRecv, aIndex);
			break;
		case 0x05: // dump 1406215F0
			g_WingCoreSystem.CGReqInsertCore((PMSG_REQ_WINGCORE_INSERT *)aRecv, aIndex);
			break;
		case 0x95: // dump 140621700
			g_WingCoreSystem.CGReqCoreOut((PMSG_REQ_WINGCORE_OUT *)aRecv, aIndex);
			break;
		case 0x74: // hunting record window 14061BB70
			g_HuntingRecord.CGReqWndOpen(aRecv, aIndex);
			break;
		case 0x07: // hunting record window close 14061BBB0
			g_HuntingRecord.CGReqWndClose(aIndex);
			break;
		case 0x03: // hunting record public 14061BBE0
			g_HuntingRecord.CGReqUserOpen(aRecv, aIndex);
			break;
		case 0x96: // hunting record public flag of another user 14061BC10
			g_HuntingRecord.CGReqUserOpenGet(aRecv, aIndex);
			break;
		case 0x00: // PentagramWingAddOption 14060C680
			this->CGReqPentagramWingAddOption((PMSG_REQ_PENTAGRAM_WING_ADD_OPTION *)aRecv, aIndex);
			break;
		case 0x50: // PentagramWingOptionLevelUp 14060C750
			this->CGReqPentagramWingOptionLevelUp((PMSG_REQ_PENTAGRAM_WING_OPTION_LEVELUP *)aRecv, aIndex);
			break;
		case 0x08: // MasteryPentagramRefine 14060C820
		case 0x57: // MasteryErrtelRefine 14060C910
		case 0x54: // MasteryErrtelLevelUpgrade 14060CA00
		case 0x02: // MasteryPentagramOptionAdd 14060CB10
		case 0x01: // MasteryPentagramOptionLevelUpgrade 14060CC10
		case 0x27: // MasteryPentagramOptionRemove 14060CD10
			this->CGReqMasteryPentagramMix((PMSG_REQ_PENTAGRAM_MASTERY_MIX *)aRecv, aIndex);
			break;
		case 0x06: // boss / event panel state 1406221E0
			this->CGReqEventPanelInfo((PMSG_REQ_EVENT_PANEL *)aRecv, aIndex);
			break;
		case 0x52: // boss / event panel move 140622440
			this->CGReqEventPanelMove((PMSG_REQ_EVENT_PANEL *)aRecv, aIndex);
			break;
		case 0x51: // move to gate 727 140622820
			if (ObjectMaxRange(aIndex) == true && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].Connected == PLAYER_PLAYING)
			{
				// dump 140622849..140622867: only while the Crywolf event has a state (the castle server reads its own Crywolf,
				// the others the synchronized state)
				int iCrywolfState = (g_ConfigRead.server.GetServerType() == SERVER_CASTLE) ? g_Crywolf.GetCrywolfState() : g_CrywolfSync.GetCrywolfState();

				if (iCrywolfState != 0)
				{
					gObjMoveGate(aIndex, 727);
				}
			}
			break;
		case 0x58: // AutoMove 14061BC40
			if (ObjectMaxRange(aIndex) == true && gObj[aIndex].Type == OBJ_USER && gObj[aIndex].Connected == PLAYER_PLAYING)
			{
				gObj[aIndex].m_PlayerData->m_bAutoMove = (((PMSG_REQ_AUTO_MOVE *)aRecv)->btState != 0);
				g_Log.Add("[AutoMove] [%s][%s] MapNumber: %d, State: %d", gObj[aIndex].AccountID, gObj[aIndex].Name, gObj[aIndex].MapNumber, gObj[aIndex].m_PlayerData->m_bAutoMove);
			}
			break;
		case 0x71: // Slot of Radiance 14060C590
			this->CGReqPentagramSlotOpen((PMSG_REQ_PENTAGRAM_SLOT_OPEN *)aRecv, aIndex);
			break;
		case 0x72: // CGReqChannelChange 14032E980
			this->CGReqChannelChange((PMSG_REQ_CHANNEL_CHANGE_CG *)aRecv, aIndex);
			break;
		case 0x75: // channel list 14032E8E0
			this->CGReqChannelList(aIndex);
			break;
		case 0x73: // EarringItem_UpgradeInInventory 14060CDE0
			this->CGReqEarringUpgrade((PMSG_REQ_EARRING_UPGRADE *)aRecv, aIndex);
			break;
		case 0x94: // character stat window C5:05 (14061AF80, 247 bytes) + C5:58 (14061B4D0, 140 bytes)
			g_CharacterStatInfo.GCStatInfoSend(aIndex);
			g_CharacterStatInfo.GCElementalStatInfoSend(aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// Local SDK BF dispatcher around S22 sub_1405CA8B0: physical sizes
// reach League5B/67 and existing Renewal/shared receivers. League header-only
// requests are checked before dispatch; other branches keep their contract.
void GameProtocol::CGReqEventBF(BYTE* aRecv, int aIndex, int iSize) // 0xBF
{
	if(aRecv == NULL || iSize < sizeof(PMSG_DEFAULT2))
	{
		return;
	}
	if(ObjectMaxRange(aIndex) == FALSE)
	{
		return;
	}
	LPOBJ lpUser = &gObj[aIndex];

	PMSG_DEFAULT2* lpDef = (PMSG_DEFAULT2*)aRecv;

	if((lpDef->subcode >= 0x5A && lpDef->subcode <= 0x5F) || lpDef->subcode == 0x67 || lpDef->subcode == 0x68 || lpDef->subcode == 0x69 || lpDef->subcode == 0x6B)
	{
		if(aRecv[0] != 0xC1 || aRecv[1] < sizeof(PMSG_DEFAULT2) || aRecv[1] > iSize || aRecv[2] != 0xBF)
		{
			return;
		}
	}

	switch(lpDef->subcode)
	{
	case 0x02:
		this->CGReqIllusionTempleUseSkill((PMSG_REQ_USEILLUSIONTEMPLESKILL*)aRecv, aIndex, iSize);
		break;
	case 0x05:
		this->GCIllusionTempleSendReward(aIndex);
		break;
	case 0x0B:
		this->CGReqLuckyCoinInfo(aIndex);
		break;
	case 0x0C:
		this->CGReqLuckyCoinRegister(reinterpret_cast<PMSG_REQ_LUCKYCOIN_REGISTER*>(aRecv), aIndex);
		break;
	case 0x0D:
		this->CGReqLuckyCoinTrade(reinterpret_cast<PMSG_REQ_LUCKYCOIN_TRADE*>(aRecv), aIndex);
		break;
	case 0x0E:
		this->CGReqEnterDoppelGanger(reinterpret_cast<PMSG_REQ_ENTER_DOPPELGANGER*>(aRecv), aIndex, iSize);
		break;
	case 0x17: // Loren Market warp, dump 140607F00
		// dump 140607F40: not teleporting nor walking (obj+0x26C bit 0x04 = m_ActState.Move, as CGReqArcaBattleEnter)
		if(ObjectMaxRange(aIndex) == true && lpUser->Teleport == 0 && lpUser->m_ActState.Move == 0 &&
		   (MapC[lpUser->MapNumber].GetAttr(lpUser->X, lpUser->Y) & 1) != 0) // only from a safe zone
		{
			int iGate = 333;

			if(lpUser->MapNumber == MAP_INDEX_LORENMARKET)
			{
				// back to Lorencia, below level 10 the elves go to Noria and the summoners to Elveland
				iGate = 17;

				if(lpUser->Level < 10)
				{
					if(lpUser->Class == CLASS_ELF)
					{
						iGate = 27;
					}
					else if(lpUser->Class == CLASS_SUMMONER)
					{
						iGate = 267;
					}
				}
			}

			gObjMoveGate(aIndex, iGate);
		}
		break;
	case 0x20:
		this->CGInventoryEquipment((_tagPMSG_REQ_INVENTORY_EQUIPMENT_ITEM*)aRecv, aIndex);
		break;
	case 0x51:
		this->CGReqMuBotUse(aIndex, reinterpret_cast<PMSG_MUBOT_SWITCH*>(aRecv));
		break;
	case 0x5A: // Illusion Temple League entry (dump 140612F50)
		g_IllusionTempleLeagueEvent.CGReqEnter(aIndex);
		break;
	case 0x5B: // dump 1406136E0
		g_IllusionTempleLeagueEvent.CGReqAcceptEnter((PMSG_REQ_ACCEPTENTER_ITL*)aRecv, aIndex, iSize);
		break;
	case 0x5C: // dump 140613B20
		g_IllusionTempleLeagueEvent.CGReqSchedule(aIndex);
		break;
	case 0x5D: // dump 140613CC0
		g_IllusionTempleLeagueEvent.CGReqGuildLeagueRank(aIndex);
		break;
	case 0x5E: // dump 140613C20
		g_IllusionTempleLeagueEvent.CGReqTournamentRank(aIndex);
		break;
	case 0x5F: // dump 140613F90
		g_IllusionTempleLeagueEvent.CGReqReEnter(aIndex);
		break;
	case 0x67: // dump 1406143C0
		g_IllusionTempleLeagueEvent.CGReqUseSkill((PMSG_REQ_ITL_USE_MAGIC*)aRecv, aIndex, iSize);
		break;
	case 0x68: // dump 140614480
		g_IllusionTempleLeagueEvent.CGReqRewardList(aIndex);
		break;
	case 0x69: // dump 1406146E0
		g_IllusionTempleLeagueEvent.CGReqGetReward(aIndex);
		break;
	case 0x6A:
		this->CGReq_ITL_Relics((PMSG_REQ_ITL_RELATE_RELICS*)aRecv, aIndex, iSize);
		break;
	case 0x6B: // dump 140614690
		g_IllusionTempleLeagueEvent.ReqEventReward(aIndex);
		break;
	case 0x70:
		this->CG_Req_Enter_ITR((PMSG_REQ_ENTER_ITR*)aRecv, aIndex, iSize);
		break;
	case 0x71:
		this->CG_ReqAcceptEnterITR((PMSG_REQ_ACCEPTENTER_ITR*)aRecv, aIndex, iSize);
		break;
	case 0x81:
		g_MuHelperPlus.CGReqMoveHuntingMap(aRecv, aIndex);
		break;
	case 0x82:
	case 0x87:
	case 0x89:
		break;
	case 0x83:
		g_MuHelperPlus.CGReqInviteMember(aRecv, aIndex);
		break;
	case 0x84:
		g_MuHelperPlus.CGReqRecruitParty(aRecv, aIndex);
		break;
	case 0x85:
		g_MuHelperPlus.CGReqRun(aRecv, aIndex);
		break;
	case 0x88:
		g_MuHelperPlus.CGReqMoveArea(aIndex);
		break;
	case 0x52: // MuHelper party assistance (dump 14061EC00)
		if(gObjIsConnected(aIndex) == TRUE && lpUser->Type == OBJ_USER && lpUser->PartyNumber >= 0)
		{
			GDReqMuHelperPartyAssist(aIndex, ((PMSG_REQ_MUHELPER_PARTY_ASSIST*)aRecv)->btAssist);
		}
		break;
	case 0x54: // CGPartyHelperMoveRequest: the leader calls the party (dump 14061EC60)
		if(gObjIsConnected(aIndex) == TRUE)
		{
			LPOBJ lpObj = lpUser;
			PMSG_REQ_PARTY_SUMMON* lpMsg = (PMSG_REQ_PARTY_SUMMON*)aRecv;

			if(lpObj->PartyNumber >= 0 && gParty.Isleader(lpObj->PartyNumber, aIndex, lpObj->DBNumber) != FALSE)
			{
				GDReqPartySummon(aIndex, lpObj->MapNumber, lpMsg->btX, lpMsg->btY);
			}

			else
			{
				g_Log.Add("[CGPartyHelperMoveRequest] [%s][%s] IsLeader == FALSE", lpObj->AccountID, lpObj->Name);
			}
		}
		break;
	case 0x56: // move to a party member (dump 14061ED10)
		if(gObjIsConnected(aIndex) == TRUE && ((PMSG_REQ_PARTY_MEMBER_MOVE*)aRecv)->btSlot < MAX_USER_IN_PARTY)
		{
			if(g_MuHelperPlus.CanPartyMove(lpUser) == true)
			{
				GDReqPartyMemberMove(aIndex, ((PMSG_REQ_PARTY_MEMBER_MOVE*)aRecv)->btSlot, 0xFF, 0xFF);
			}
		}
		break;
	default:
		this->LogUnknownSubcode(aRecv, aIndex);
		break;
	}
}

void GameProtocol::CGReqNpcCheckD0(BYTE* aRecv, int aIndex) // 0xD0
{
	PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

	switch ( lpDef->subcode )
	{
		case 0x07: //WereWolf
			this->WereWolfQuarrelCheck(aIndex);
			break;
		case 0x08: //GateKeeper
			this->GateKeeperCheck(aIndex);
			break;
		case 0x0A: // Exit from Santa Village
			if (gGateC.CheckGateLevel(aIndex, 22) == true)
			{
				gObjMoveGate(aIndex, 22);
			}
			else
			{
				char szTemp[256];
				sprintf(szTemp, Lang.GetText(gObj[aIndex].m_iLangID,211), gGateC.GetLevel(22));
				this->GCServerMsgStringSend(szTemp, aIndex, 1);
			}
			break;
		case 0x10: // Santa Clause
			EGReqSantaGift(aIndex);
			break;
		case 0xF0: // new, CRuudStore::CGReqBuyItem 140540930
			g_RuudStore.CGReqBuyItem((PMSG_REQ_RUUDSTORE_BUY *)aRecv, aIndex);
			break;
		case 0xF2: // new, inventory item bag use 140619590
			this->CGReqUseInventoryItemBag((PMSG_REQ_USE_ITEMBAG *)aRecv, aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

void GameProtocol::CGReqQuestGroup(BYTE* aRecv, int aIndex) // 0xF6
{
	switch ( aRecv[3] )
	{
		case 0x1C:	// kills of the class quest (dump 14062F3C0)
			g_QuestInfo.SendQuestMonsterKillUpdate(aIndex);
			break;
		case 0x31:
			if (ObjectMaxRange(aIndex) && gObjIsConnected(aIndex)) NpcShadowPhantom(aIndex);	// attack/defense power increase (Shadow Phantom)
			break;
		case 0x51: g_GuideQuest.CGReqComplete(aRecv, aIndex); break;
		case 0x52: g_GuideQuest.CGReqGiveUp(aRecv, aIndex); break;
		case 0x53: g_GuideQuest.CGReqGiveUpChapter(aRecv, aIndex); break;
		case 0x54: g_GuideQuest.CGReqMove(aRecv, aIndex); break;
		case 0x55: g_GuideQuest.CGReqReachTarget(aRecv, aIndex); break;
		case 0x71: g_MuQuest.CGReqNpcTalkList(aRecv, aIndex); break;
		case 0x72: g_MuQuest.CGReqAccept(aRecv, aIndex); break;
		case 0x73: g_MuQuest.CGReqGiveUp(aRecv, aIndex); break;
		case 0x74: g_MuQuest.CGReqComplete(aRecv, aIndex); break;
		case 0x76: g_MuQuest.CGReqReachTarget(aRecv, aIndex); break;
		case 0x77: g_MuQuest.CGReqInfo(aRecv, aIndex); break;
		case 0x7A: g_MuQuest.CGReqMove(aRecv, aIndex); break;
		case 0x7D: g_MuQuest.CGReqGoToNpc(aRecv, aIndex); break;
		case 0x80: g_MuQuest.CGReqItemUpdate(aRecv, aIndex); break;
		// MuQuest: 71 NPC talk list 14045B430, 72 accept 14045B7C0,
		// 73 give up 14045BA60, 74 complete 14045BC20, 76 reach target 14045C010, 77 info 14045C230, 7A move 14045C350,
		// 7D go to NPC 14045C550, 80 objective item update 14045C800
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// dump ProtocolCore 1405CA8B0 LABEL_596: unknown subcode of a grouped head
void GameProtocol::LogUnknownSubcode(BYTE* aRecv, int aIndex)
{
	g_Log.AddC(TColor::Red, "%X: %X %X %X %X %X %X %X %X %X %X %X %X", aRecv[0], aRecv[1], aRecv[2], aRecv[3], aRecv[4], aRecv[5],
		aRecv[6], aRecv[7], aRecv[8], aRecv[9], aRecv[10], aRecv[11], aRecv[12]);
}

void GameProtocol::CGReqCustomFA(BYTE* aRecv, int aIndex) // 0xFA, subcodes not handled by 9.5 (dump 1405CA8B0 case 250)
{
	switch ( aRecv[3] )
	{
		case 0x20:
			this->CGReqCustomMenu((PMSG_REQ_CUSTOM_MENU *)aRecv, aIndex);
			break;
		case 0x21:	// CPlayerTop100 (dump 1402809E0)
			g_PlayerTop100.CGReqRanking(aIndex);
			break;
		case 0x22:	// dump 140280AF0
			g_PlayerTop100.CGReqClassRanking(aIndex, (PMSG_REQ_PLAYER_TOP100_CLASS *)aRecv);
			break;
		case 0x23:
			this->CGReqEventRanking((PMSG_REQ_EVENT_RANKING *)aRecv, aIndex);
			break;
		case 0x24: case 0x25: case 0x26: case 0x27: case 0x28: case 0x29: case 0x2E:	// ignored by the dump
			break;
		case 0x40:
			this->CGReqClientPause((PMSG_REQ_CLIENT_PAUSE *)aRecv, aIndex);
			break;
		case 0x90:
			this->CGReqMassAddStats((PMSG_REQ_MASS_STATS *)aRecv, aIndex);
			break;
		case 0x91:
			this->CGReqMassDecStats((PMSG_REQ_MASS_STATS *)aRecv, aIndex);
			break;
		case 0xCC:	// keep alive, the same 4 bytes back
			{
				PMSG_DEFAULT2 pMsg;

				PHeadSubSetB((LPBYTE)&pMsg, 0xFA, 0xCC, sizeof(pMsg));
				IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
			}
			break;
		case 0xE3:
			this->CGReconnectForce((PMSG_REQ_RECONNECT_FORCE *)aRecv, aIndex);
			break;
		case 0xF0:
			this->CGReqFPSCheck((PMSG_REQ_FPS_CHECK *)aRecv, aIndex);
			break;
		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// FA:20 buttons of the client menu (dump 140622BD0)
void GameProtocol::CGReqCustomMenu(PMSG_REQ_CUSTOM_MENU *lpMsg, int aIndex)	// dump 140622BD0
{
	if ( gObjIsConnected(aIndex) == FALSE || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	switch ( lpMsg->btType )
	{
		case 0:	// CResetManager::ProcessReset(aIndex, manual)
			if ( g_ResetSystem.IsEnable() == true )
			{
				g_ResetSystem.Reset(aIndex);
			}
			break;
		case 1:	// ClearBagCMD
		case 2:	// OffLevelCMD
		case 4:	// OffTradeCMD
		case 6:	// AutoStatsCMD
			cManager.ManagementProc(&gObj[aIndex], cManager.GetMenuCommandName(lpMsg->btType), aIndex);
			break;
		case 5:	// event times, LimitedUseCommand SpecialFunction 1 (dump 14034B710)
			g_LimitedUseCommand.CGReqEventInfo(aIndex);
			break;
	}
}

// FA:23 -> ExDataServer BD:10 (dump 1400A39E0), not while mining
void GameProtocol::CGReqEventRanking(PMSG_REQ_EVENT_RANKING *lpMsg, int aIndex)	// dump 1400A39E0
{
	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bIsMining == true )
	{
		return;
	}

	SDHP_REQ_EVENT_RANKING pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xBD, 0x10, sizeof(pMsg));
	pMsg.aIndex = aIndex;
	pMsg.iServerCode = g_ConfigRead.server.GetGameServerCode();
	pMsg.btType = lpMsg->btType;
	pMsg.btLevel = lpMsg->btLevel;

	wsExDbCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

// ExDataServer BD:10 -> C2 FA:23 (dump 1400A3A90..1400A4260): the entries keep the ExDataServer layout of each ranking type
// (the dump copies them field by field and leaves the padding of some types unset)
void GameProtocol::DGAnsEventRanking(SDHP_ANS_EVENT_RANKING *lpMsg)
{
	static const int s_iEntrySize[8] = { 32, 24, 40, 48, 28, 32, 32, 40 };
	static const int s_iMaxData = 4800;	// EDS dump 14003A9B0
	int aIndex = lpMsg->aIndex;

	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].m_PlayerData->m_bIsMining == true ||
		lpMsg->btType >= 8 )
	{
		return;
	}

	int iEntrySize = s_iEntrySize[lpMsg->btType];
	int iCount = lpMsg->iCount;
	int iRecvSize = MAKE_NUMBERW(lpMsg->h.sizeH, lpMsg->h.sizeL) - (int)sizeof(SDHP_ANS_EVENT_RANKING);

	if ( iCount < 0 )
	{
		iCount = 0;
	}

	iCount = min(iCount, s_iMaxData / iEntrySize);
	iCount = min(iCount, max(iRecvSize, 0) / iEntrySize);

	BYTE btBuffer[sizeof(PMSG_ANS_EVENT_RANKING) + 4800];
	PMSG_ANS_EVENT_RANKING * lpAns = (PMSG_ANS_EVENT_RANKING *)btBuffer;
	int iSize = sizeof(PMSG_ANS_EVENT_RANKING) + iCount * iEntrySize;

	memset(btBuffer, 0, sizeof(PMSG_ANS_EVENT_RANKING));
	memcpy(&btBuffer[sizeof(PMSG_ANS_EVENT_RANKING)], (LPBYTE)lpMsg + sizeof(SDHP_ANS_EVENT_RANKING), iCount * iEntrySize);
	PHeadSubSetW((LPBYTE)lpAns, 0xFA, 0x23, iSize);
	lpAns->btType = lpMsg->btType;
	lpAns->btLevel = (lpMsg->btType >= 5) ? 0xFF : lpMsg->btLevel;
	lpAns->iCount = iCount;

	IOCP.DataSend(aIndex, btBuffer, iSize);
}

// FA:40 (dump 1406239D0): while paused only some heads are sent (CIOCP::DataSend) and trade / party / guild requests are refused;
// on resume the character, the viewport and the life / mana are sent again
void GameProtocol::CGReqClientPause(PMSG_REQ_CLIENT_PAUSE *lpMsg, int aIndex)	// dump 1406239D0
{
	if ( ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	lpObj->m_PlayerData->m_bClientPause = (lpMsg->btPause == 1);
	g_Log.Add("[EMU][%s][%s] Client Pause Set: %d", lpObj->AccountID, lpObj->Name, lpMsg->btPause);

	if ( lpMsg->btPause != 0 )
	{
		return;
	}

	gObjCalCharacter.CalcCharacter(aIndex);

	for ( int i = 0; i < MAX_VIEWPORT; i++ )
	{
		if ( lpObj->VpPlayer[i].state == 2 )
		{
			lpObj->VpPlayer[i].state = 1;
		}
	}

	this->GCReFillSend(aIndex, (int)lpObj->Life, 0xFF, 0, lpObj->iShield);
	this->GCManaSend(aIndex, (int)lpObj->Mana, 0xFF, 0, lpObj->BP);
}

// FA:90 -> FA:90 (dump 140621330): free points to one stat up to the max stats of CalcCharacter.ini
void GameProtocol::CGReqMassAddStats(PMSG_REQ_MASS_STATS *lpMsg, int aIndex)	// dump 140621330
{
	if ( gObjIsConnected(aIndex) == FALSE )
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGReqMassAddStats) gObjIsConnected(aIndex)  == FALSE, ignored [%d]", aIndex);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGReqMassAddStats) (%d) Index is not USER", aIndex);
		this->GCSendDisableReconnect(aIndex);
		return;
	}

	int iCount = lpMsg->wCount;
	WORD * lpStat = GetLevelUpStat(lpObj, lpMsg->btStatType);
	int iMaxStat[MAX_LEVELUP_STAT] = { g_MaxStrength, g_MaxAgility, g_MaxVitality, g_MaxEnergy, g_MaxCommand };

	if ( lpObj->m_PlayerData->LevelUpPoint < iCount )
	{
		return;
	}

	if ( lpStat == NULL )	// the dump takes the points for any other type without adding them
	{
		return;
	}

	if ( iCount + *lpStat > iMaxStat[lpMsg->btStatType] )
	{
		return;
	}

	*lpStat += iCount;
	lpObj->m_PlayerData->LevelUpPoint -= iCount;

	this->GCLevelUpPointSend(aIndex, lpMsg->btStatType);
	gObjCalCharacter.CalcCharacter(aIndex);
}

// FA:91 -> FA:90 (dump 140620F40): points of one stat back to the free points, down to the base stat of the class
void GameProtocol::CGReqMassDecStats(PMSG_REQ_MASS_STATS *lpMsg, int aIndex)
{
	if ( gObjIsConnected(aIndex) == FALSE )
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGReqMassDecStats) gObjIsConnected(aIndex)  == FALSE, ignored [%d]", aIndex);
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpObj->Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red, "[ERROR] (CGReqMassAddStats) (%d) Index is not USER", aIndex);
		this->GCSendDisableReconnect(aIndex);
		return;
	}

	int iCount = lpMsg->wCount;

	if ( iCount == 0 )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,434), aIndex, 1);
		return;
	}

	CUSTOM_COMMAND_CONFIG & Cmd = g_ConfigRead.data.cmd;

	if ( Cmd.iDecStatCoinValue > 0 )	// DecStatCoinType (1-based) / DecStatCoinValue (dump 14135D3F4 / 14135D3F8), CoinMng 1402D3610 / 1402D3700
	{
		if ( cManager.CoinCheck(aIndex, Cmd.iDecStatCoinType - 1, Cmd.iDecStatCoinValue, false) == false )
		{
			return;
		}

		cManager.CoinCharge(aIndex, Cmd.iDecStatCoinType - 1, Cmd.iDecStatCoinValue, "GameProtocol::CGReqMassDecStats", 813);
	}

	WORD * lpStat = GetLevelUpStat(lpObj, lpMsg->btStatType);

	if ( lpStat == NULL )	// the dump answers with an unset value for any other type
	{
		return;
	}

	DEFAULTCLASSTYPE & DefClass = DCInfo.DefClass[lpObj->Class];
	WORD wBaseStat[MAX_LEVELUP_STAT] = { DefClass.Strength, DefClass.Dexterity, DefClass.Vitality, DefClass.Energy, DefClass.Leadership };

	if ( *lpStat - wBaseStat[lpMsg->btStatType] < iCount )
	{
		this->GCServerMsgStringSend(Lang.GetText(gObj[aIndex].m_iLangID,714), aIndex, 1);
		return;
	}

	*lpStat -= iCount;
	lpObj->m_PlayerData->LevelUpPoint += iCount;

	this->GCLevelUpPointSend(aIndex, lpMsg->btStatType);
	gObjCalCharacter.CalcCharacter(aIndex);
	MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID,814));
}

// FA:E3 (dump 14061CB60): a client that lost the connection closes its old session of this server, also an offline one
void GameProtocol::CGReconnectForce(PMSG_REQ_RECONNECT_FORCE *lpMsg, int aIndex)
{
	char szAccountID[MAX_ACCOUNT_LEN + 1] = { 0 };
	char szPassword[21] = { 0 };

	memcpy(szAccountID, lpMsg->szAccountID, MAX_ACCOUNT_LEN);
	memcpy(szPassword, lpMsg->szPassword, 20);
	BuxConvert(szAccountID, MAX_ACCOUNT_LEN);
	BuxConvert(szPassword, 20);

	g_Log.Add("[%d][Reconnect] Account %s reconnecting..", aIndex, szAccountID);

	// dump 140692070 (find by account): no user is found while gObjAllLogOut is running (140D878BC = gDisconnect)
	if ( gDisconnect == 1 )
	{
		return;
	}

	for ( int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++ )	// dump 140692070
	{
		if ( gObj[n].Connected <= PLAYER_LOGGED || strcmp(gObj[n].AccountID, szAccountID) != 0 )
		{
			continue;
		}

		if ( gObjPasswordCheck(n, szPassword) == FALSE )	// dump 140665DE0
		{
			return;
		}

		gObj[n].m_bOff = false;	// obj+3597, offline trade / levelling
		gObj[n].m_bOffLevel = false;
		gObjDel(n);
		return;
	}
}

// FA:F0 (dump 14061AE60): FPS of the client, the AntiHack.ini breach #3 when it stops (gObjSecondProc)
void GameProtocol::CGReqFPSCheck(PMSG_REQ_FPS_CHECK *lpMsg, int aIndex)	// dump 14061AE60
{
	if ( g_ConfigRead.antihack.EnableFPSHackDetection == false || ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == FALSE )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	lpObj->m_PlayerData->dwLastFPSCheckTick = GetTickCount64();

	if ( lpMsg->btFPS > 25 )
	{
		g_Log.AddC(TColor::Red, "[AntiHack][%s][%s][%s] FPS Hack detected FPS: [%d]", lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name, lpMsg->btFPS);
		AntiHackLog->Output("[AntiHack][%s][%s][%s] FPS Hack detected FPS: [%d]", lpObj->m_PlayerData->Ip_addr, lpObj->AccountID, lpObj->Name, lpMsg->btFPS);

		if ( g_ConfigRead.antihack.DisconnectFPSHack == true )
		{
			this->GCSendDisableReconnect(aIndex);
		}
	}
}

// 97:32 -> DataServer 10 (dump 140620E70): new order of the character list, AccountCharacter GameID1..10
void GameProtocol::CGReqCharacterListOrder(PMSG_REQ_CHARACTER_LIST_ORDER *lpMsg, int aIndex)
{
	if ( gObj[aIndex].Connected < PLAYER_LOGGED )
	{
		g_Log.AddC(TColor::Red, "[ERROR] Trying to change character list order being not logged");
		IOCP.CloseClient(aIndex);
		return;
	}

	SDHP_REQ_CHARACTER_LIST_ORDER pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0x10, sizeof(pMsg));
	memcpy(pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN + 1);
	memcpy(pMsg.btSlot, lpMsg->btSlot, sizeof(pMsg.btSlot));

	wsDataCli.DataSend((char *)&pMsg, sizeof(pMsg));
}

void GameProtocol::CGDuelProtocol(BYTE* aRecv, int aIndex) // 0xAA (same as 9.5)
{
	PMSG_DEFAULT2 * lpDef = (PMSG_DEFAULT2 *)aRecv;

	WORD wPacketType = MAKEWORD(lpDef->subcode,0xAA);
	switch( wPacketType )
	{
		case MSG_DUEL_INVITE :
			{
				LPPMSG_REQ_DUEL_INVITE lpReq = (LPPMSG_REQ_DUEL_INVITE)aRecv;
				int nRet = OnCGInviteDuel(lpReq, aIndex);
				if( nRet != ENEWPVP::E_NO_ERROR )
				{
					PMSG_ANS_DUEL_INVITE res = {0};
					res.h.c = 0xC1;
					res.h.size = sizeof(PMSG_ANS_DUEL_INVITE);
					res.h.headcode = 0xAA;
					res.h.subcode = 0x01;
					res.nResult = nRet;
					IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
				}
			}
			break;

		case MSG_DUEL_ANSWER :
			{
				LPPMSG_ANS_DUEL_ANSWER lpReq = (LPPMSG_ANS_DUEL_ANSWER)aRecv;
				OnCGAnswerDuel(lpReq, aIndex);
			}
			break;

		case MSG_DUEL_LEAVE :
			{
				LPPMSG_REQ_DUEL_EXIT lpReq = (LPPMSG_REQ_DUEL_EXIT)aRecv;
				int nRet = OnCGLeaveDuel(lpReq, aIndex);
				if( nRet != ENEWPVP::E_NO_ERROR )
				{
					PMSG_ANS_DUEL_EXIT res = {0};
					res.h.c = 0xC1;
					res.h.size = sizeof(PMSG_ANS_DUEL_EXIT);
					res.h.headcode = 0xAA;
					res.h.subcode = 0x03;
					res.nResult = nRet;
					IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
				}
			}
			break;

		case MSG_DUEL_JOINCNANNEL :
			{
				int nRet = OnDuelChannelJoin((LPPMSG_REQ_DUEL_JOINCNANNEL)aRecv, aIndex);
				if( nRet != ENEWPVP::E_NO_ERROR )
				{
					PMSG_ANS_DUEL_JOINCNANNEL res = {0};
					res.h.c = 0xC1;
					res.h.size = sizeof(PMSG_ANS_DUEL_JOINCNANNEL);
					res.h.headcode = 0xAA;
					res.h.subcode = 0x07;
					res.nResult = nRet;
					IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
				}
			}
			break;

		case MSG_DUEL_LEAVECNANNEL: // dump ProtocolCore 1405CBE6B: only AA:09, other subs are logged (9.5 sent them here)
			{
				LPPMSG_REQ_DUEL_LEAVECNANNEL lpReq = (LPPMSG_REQ_DUEL_LEAVECNANNEL)aRecv;
				int nRet = OnDuelChannelLeave(lpReq, aIndex);
				if( nRet != ENEWPVP::E_NO_ERROR )
				{
					PMSG_ANS_DUEL_LEAVECNANNEL res = {0};
					res.h.c = 0xC1;
					res.h.size = sizeof(PMSG_ANS_DUEL_LEAVECNANNEL);
					res.h.headcode = 0xAA;
					res.h.subcode = 0x09;
					res.nResult = nRet;
					IOCP.DataSend(aIndex, (LPBYTE)&res, res.h.size);
				}
			}
			break;

		default:
			this->LogUnknownSubcode(aRecv, aIndex);
			break;
	}
}

// ---------------------------------------------------------------
// S22 platform handshake
// ---------------------------------------------------------------
// HMAC-SHA256 keys, dump .rdata 1409BDA78 (PC) / 1409BDA98 (MOBILE)
static const BYTE g_PlatformHandshakeKey[2][32] =
{
	{ 0x7C, 0x3D, 0xAE, 0x1F, 0x60, 0xB1, 0xE2, 0x53, 0x94, 0xC5, 0x06, 0xD7, 0x48, 0xF9, 0x2A, 0x6B,
	  0xBC, 0x0D, 0x5E, 0x8F, 0xE0, 0x31, 0x72, 0xA3, 0x14, 0xD5, 0x66, 0xF7, 0x28, 0x89, 0x4A, 0xCB },
	{ 0x4A, 0x7B, 0x2C, 0x9D, 0x1E, 0x5F, 0x8A, 0x3B, 0xD6, 0x47, 0xF8, 0x69, 0x0A, 0xCB, 0x5C, 0xED,
	  0x3E, 0x8F, 0x10, 0xA1, 0x72, 0xD3, 0x44, 0xB5, 0xE6, 0x17, 0x98, 0x29, 0x6A, 0xFB, 0x0C, 0xBD },
};

#pragma pack(push, 1)
struct PMSG_PLATFORM_HANDSHAKE // S2C 0xFB, sent on accept
{
	PBMSG_HEAD h;
	BYTE Nonce[32];
};

struct PMSG_REQ_PLATFORM_HANDSHAKE // C2S 0xFB
{
	PBMSG_HEAD h;
	BYTE Platform; // 0 = PC, 1 = MOBILE
	BYTE Hmac[32]; // HMAC-SHA256(platform key, nonce)
	char Version[5]; // +36
};

struct PMSG_ANS_PLATFORM_HANDSHAKE // S2C C3 FA/01
{
	PBMSG_HEAD2 h;
	BYTE SessionData[16]; // +4: 16 random bytes per connection (OBJECTSTRUCT m_HandshakeSessionData). The dump writer 1400A9080 is VM;
						  // the client keeps them (IGC.dll 10D7A480 -> 10F98E64) and appends them to the HWID of the F3:03 +0x6B signature
};

// S2C C1:63:FB to a client verified as MOBILE, sent with a raw send before the handshake result (dump 14027FF10).
// The 96 bytes after the header are XORed with HMAC-SHA256(MOBILE key, MOBILE key + nonce + counter) for the counters
// 0, 1 and 2 (32 bytes each, the counter is a little endian int: 68 bytes of message).
struct PMSG_MOBILE_CRYPTO_KEY
{
	PBMSG_HEAD h;
	BYTE RecvKey[MOBILE_CRYPTOR_KEY_SIZE];	// +0x03 session of the client -> GS packets (dump 1410AE660)
	BYTE RecvIV[MOBILE_CRYPTOR_IV_SIZE];	// +0x23
	BYTE SendKey[MOBILE_CRYPTOR_KEY_SIZE];	// +0x33 session of the GS -> client packets (dump 1410AE670)
	BYTE SendIV[MOBILE_CRYPTOR_IV_SIZE];	// +0x53
};
#pragma pack(pop)

static_assert(sizeof(PMSG_MOBILE_CRYPTO_KEY) == 99, "PMSG_MOBILE_CRYPTO_KEY");

// dump CIOCP::IocpServerWorker 1402E0490 (nonce: 1402E25F0)
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1405CE430/sub_1405CFFE0/sub_1405D02C0/sub_1402E0490: ConnectCheckTime uses their QWORD monotonic store to OBJECT+38.
void GameProtocol::GCSendPlatformHandshake(int aIndex)
{
	if (!ObjectMaxRange(aIndex))
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	lpObj->m_iHandshakePlatform = -1;
	lpObj->m_bPlatformVerified = false;
	memset(lpObj->m_HandshakeSessionData, 0, sizeof(lpObj->m_HandshakeSessionData));

	CryptoPP::AutoSeededRandomPool rng;
	rng.GenerateBlock(lpObj->m_HandshakeNonce, sizeof(lpObj->m_HandshakeNonce));

	PMSG_PLATFORM_HANDSHAKE pMsg;
	PHeadSetB((LPBYTE)&pMsg, S2C_PLATFORM_HANDSHAKE, sizeof(pMsg));
	memcpy(pMsg.Nonce, lpObj->m_HandshakeNonce, sizeof(pMsg.Nonce));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
	lpObj->ConnectCheckTime = GetTickCount64();
}

// dump 14027FCC0
bool GameProtocol::CGPlatformHandshake(BYTE* aRecv, int aLen, int aIndex)
{
	if ( aLen < 0x29 )
	{
		g_Log.AddC(TColor::Red, "[Handshake] Client %d packet too small: %d", aIndex, aLen);
		return false;
	}

	PMSG_REQ_PLATFORM_HANDSHAKE * lpMsg = (PMSG_REQ_PLATFORM_HANDSHAKE *)aRecv;

	if ( lpMsg->Platform > 1 )
	{
		g_Log.AddC(TColor::Red, "[Handshake] Client %d unknown platform: %d", aIndex, lpMsg->Platform);
		return false;
	}

	LPOBJ lpObj = &gObj[aIndex];
	BYTE Digest[CryptoPP::SHA256::DIGESTSIZE];

	CryptoPP::HMAC<CryptoPP::SHA256> hmac(g_PlatformHandshakeKey[lpMsg->Platform], sizeof(g_PlatformHandshakeKey[lpMsg->Platform]));
	hmac.CalculateDigest(Digest, lpObj->m_HandshakeNonce, sizeof(lpObj->m_HandshakeNonce));

	if ( memcmp(Digest, lpMsg->Hmac, sizeof(Digest)) != 0 )
	{
		g_Log.AddC(TColor::Red, "[Handshake] Client %d HMAC verification FAILED (platform: %d, ip: %s)", aIndex, lpMsg->Platform, lpObj->m_PlayerData->Ip_addr);
		return false;
	}

	lpObj->m_iHandshakePlatform = lpMsg->Platform;
	lpObj->m_bPlatformVerified = true;

	if ( lpMsg->Platform == 1 )
	{
		// dump 14027FE0C: a mobile client drops the PC C3/C4 sessions opened at accept
		g_RecvSessionCryptor.Close(aIndex);
		g_SendSessionCryptor.Close(aIndex);

		// dump 14027FE28..14027FE4E / 14027FEB8: one AES session per direction, then the keys go to the client
		if ( g_MobileRecvCryptor.Open(aIndex) == false || g_MobileSendCryptor.Open(aIndex) == false )
		{
			g_Log.AddC(TColor::Red, "[Handshake] Client %d failed to open mobile crypto sessions", aIndex);
			g_MobileRecvCryptor.Close(aIndex);
			g_MobileSendCryptor.Close(aIndex);
			return false;
		}

		this->GCSendMobileCryptoKey(aIndex);
	}

	g_Log.AddC(TColor::Green, "[Handshake] Client %d verified as %s (ip: %s, version: %.5s)", aIndex,
		lpMsg->Platform == 1 ? "MOBILE" : "PC", lpObj->m_PlayerData->Ip_addr, lpMsg->Version);

	return true;
}

// dump 14027FF10: raw send (the packet is not queued nor encrypted by DataSend); the buffers with keys are wiped
void GameProtocol::GCSendMobileCryptoKey(int aIndex)
{
	LPOBJ lpObj = &gObj[aIndex];

	PMSG_MOBILE_CRYPTO_KEY pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	g_MobileRecvCryptor.GetKey(aIndex, pMsg.RecvKey, pMsg.RecvIV);
	g_MobileSendCryptor.GetKey(aIndex, pMsg.SendKey, pMsg.SendIV);

	PHeadSetB((LPBYTE)&pMsg, S2C_PLATFORM_HANDSHAKE, sizeof(pMsg));

	BYTE Message[sizeof(g_PlatformHandshakeKey[1]) + sizeof(lpObj->m_HandshakeNonce) + sizeof(int)];
	BYTE KeyStream[3][CryptoPP::SHA256::DIGESTSIZE];

	memcpy(&Message[0], g_PlatformHandshakeKey[1], sizeof(g_PlatformHandshakeKey[1]));
	memcpy(&Message[sizeof(g_PlatformHandshakeKey[1])], lpObj->m_HandshakeNonce, sizeof(lpObj->m_HandshakeNonce));

	for (int i = 0; i < 3; i++)
	{
		memcpy(&Message[sizeof(g_PlatformHandshakeKey[1]) + sizeof(lpObj->m_HandshakeNonce)], &i, sizeof(int));

		CryptoPP::HMAC<CryptoPP::SHA256> hmac(g_PlatformHandshakeKey[1], sizeof(g_PlatformHandshakeKey[1]));
		hmac.CalculateDigest(KeyStream[i], Message, sizeof(Message));
	}

	BYTE * lpBody = pMsg.RecvKey;

	for (int i = 0; i < (int)sizeof(KeyStream); i++)
	{
		lpBody[i] ^= KeyStream[i / CryptoPP::SHA256::DIGESTSIZE][i % CryptoPP::SHA256::DIGESTSIZE];
	}

	send(lpObj->m_socket, (char *)&pMsg, sizeof(pMsg), 0);

	SecureZeroMemory(KeyStream, sizeof(KeyStream));
}

// S22 IGC.GameServer_R_dump.exe sub_1405D0210: C3 FA:01 after a verified handshake. The 16 SessionData bytes are written by
// 1400A9080 local integration: 16 random bytes per connection, kept in
// OBJECTSTRUCT::m_HandshakeSessionData (dump +5164) so that CheckLoginHwidSignature can verify the F3:03 +0x6B signature
void GameProtocol::GCPlatformHandshakeResult(int aIndex)
{
	if ( !ObjectMaxRange(aIndex) )
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	CryptoPP::AutoSeededRandomPool rng;
	rng.GenerateBlock(lpObj->m_HandshakeSessionData, sizeof(lpObj->m_HandshakeSessionData));

	PMSG_ANS_PLATFORM_HANDSHAKE pMsg;
	memset(&pMsg, 0, sizeof(pMsg));

	PHeadSubSetBE((LPBYTE)&pMsg, S2C_PLATFORM_HANDSHAKE_RESULT, S2C_PLATFORM_HANDSHAKE_RESULT_SUB, sizeof(pMsg));
	memcpy(pMsg.SessionData, lpObj->m_HandshakeSessionData, sizeof(pMsg.SessionData));

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// F3:03 +0x6B check (Common.ini, read into g_iLoginHwidSignatureCheck; 0 = off, 1 = log, 2 = log and refuse)
int g_iLoginHwidSignatureCheck = 0;

// HMAC-SHA256 key of the F3:03 signature, IGC.dll 10D357C0 (recovered by emulation, t_hwid.py sign)
static const BYTE g_LoginHwidSignatureKey[32] =
{
	0xA3, 0x7F, 0x14, 0xC8, 0x56, 0x2B, 0xE9, 0x01, 0xD4, 0x8A, 0x3C, 0x67, 0xF0, 0x19, 0x5E, 0x2D,
	0xB8, 0x4F, 0x93, 0x16, 0x7A, 0xE5, 0x28, 0xC1, 0x60, 0xD3, 0x4B, 0x9E, 0x82, 0xF7, 0x31, 0x6C,
};

// Local integration for the F3:03 login (dump 1405D02C0, VM: whether the original GS checks +0x6B is unknown).
// The client signs HMAC-SHA256(key, HWID[40] + SessionData[16]) and sends the digest bytes 0..3 at +0x6B; HWID is the
// plain 40 byte text of 10D35A60 (the packet carries it BuxConvert-ed at +0x22, lpHWID is already converted back) and
// SessionData the 16 bytes of our FA:01. Returns false only when the check is in mode 2 and the signature does not match.
bool GameProtocol::CheckLoginHwidSignature(PMSG_IDPASS* lpMsg, const char* lpHWID, int aIndex)
{
	if ( g_iLoginHwidSignatureCheck <= 0 )
	{
		return true;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if ( lpMsg->h.size < sizeof(PMSG_IDPASS) )
	{
		g_Log.AddC(TColor::Red, "[LOGIN] HWID signature missing, packet size %d [Index]: %d [IP]: %s", lpMsg->h.size, aIndex, lpObj->m_PlayerData->Ip_addr);
		return ( g_iLoginHwidSignatureCheck >= 2 ) ? false : true;
	}

	BYTE Message[sizeof(lpMsg->HWID) + sizeof(lpObj->m_HandshakeSessionData)];
	BYTE Digest[CryptoPP::SHA256::DIGESTSIZE];

	memcpy(&Message[0], lpHWID, sizeof(lpMsg->HWID));
	memcpy(&Message[sizeof(lpMsg->HWID)], lpObj->m_HandshakeSessionData, sizeof(lpObj->m_HandshakeSessionData));

	CryptoPP::HMAC<CryptoPP::SHA256> hmac(g_LoginHwidSignatureKey, sizeof(g_LoginHwidSignatureKey));
	hmac.CalculateDigest(Digest, Message, sizeof(Message));

	if ( memcmp(Digest, lpMsg->btHwidSignature, sizeof(lpMsg->btHwidSignature)) == 0 )
	{
		return true;
	}

	g_Log.AddC(TColor::Red, "[LOGIN] HWID signature MISMATCH (recv %02X%02X%02X%02X, expected %02X%02X%02X%02X) [Index]: %d [IP]: %s [MachineID]: %s",
		lpMsg->btHwidSignature[0], lpMsg->btHwidSignature[1], lpMsg->btHwidSignature[2], lpMsg->btHwidSignature[3],
		Digest[0], Digest[1], Digest[2], Digest[3], aIndex, lpObj->m_PlayerData->Ip_addr, lpHWID);

	return ( g_iLoginHwidSignatureCheck >= 2 ) ? false : true;
}

// dump 140619520
void GameProtocol::GCSendRuud(int aIndex, int iTotalRuud, int iObtainRuud, bool bNotify)
{
	PMSG_RUUD_UPDATE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xD0, 0xF1, sizeof(pMsg));
	pMsg.iTotalRuud = iTotalRuud;
	pMsg.iObtainRuud = iObtainRuud;
	pMsg.btObtainNotiSend = bNotify;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 140619590: right click on an inventory / event inventory box (BAG_INVENTORY)
void GameProtocol::CGReqUseInventoryItemBag(PMSG_REQ_USE_ITEMBAG * lpMsg, int aIndex)
{
	if (ObjectMaxRange(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	// dump 140619590: 140665CD0, a user playing and not leaving the game
	if (lpObj->Type != OBJ_USER || gObjIsConnectedEx(aIndex) == FALSE || lpObj->m_IfState.use != 0 || lpObj->CloseType != -1)
	{
		return;
	}

	if (lpObj->m_PlayerData->m_bSecurityCheck == false)	// dump: PlayerData+248
	{
		return;
	}

	if (lpObj->m_bMapSvrMoveQuit == true)
	{
		g_Log.Add("[ANTI-HACK][Item Duplication] - Use Inventory ItemBag during MapServer Move [%s][%s]", lpObj->AccountID, lpObj->Name);
		return;
	}

	bool bEvent = (lpMsg->btSource == 21);
	int iPos = lpMsg->wPos;

	if (iPos >= (bEvent ? EVENT_INVENTORY_SIZE : INVENTORY_SIZE))
	{
		return;
	}

	CItem * lpItem = bEvent ? &lpObj->pEventInventory[iPos] : &lpObj->pInventory[iPos];

	if (lpItem->IsItem() == FALSE)
	{
		return;
	}

	if (lpItem->m_Type == ITEMGET(13, 66))	// Invitation to the Santa village
	{
		if (lpObj->Level < 15)
		{
			MsgOutput(aIndex, Lang.GetText(gObj[aIndex].m_iLangID, 144));
		}
		else
		{
			gObjTeleport(aIndex, MAP_INDEX_SANTAVILLAGE, 220, 20);
			this->ConsumeInventoryItemBag(aIndex, iPos, bEvent);
			g_AnniversaryEvent.AddProgress(aIndex, -1, ANNIVERSARY_OBJ_CHRISTMAS, -1);
		}

		this->GCReFillSend(aIndex, (int)lpObj->Life, 0xFD, 0, lpObj->iShield);	// dump 140619802: life / shield again in both cases
		return;
	}

	PMSG_ANS_USE_ITEMBAG pMsg;
	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xD0, 0xF2, sizeof(pMsg));
	pMsg.btResult = 0xFF;
	CLuaBag::m_iInventoryBagCreated = 0;

	if (lpObj->m_PlayerData->Money >= 1900000000)
	{
		pMsg.btResult = 0xFD;
	}
	else if (CheckInventoryEmptySpace(lpObj, 4, 4) == FALSE)
	{
		pMsg.btResult = 0xFE;
	}
	else if (bEvent && (lpObj->EventInventoryLoad == false || this->GetEventInventoryFreeCount(lpObj) <= 0))	// dump 14069CAC0
	{
		pMsg.btResult = 0xFC;
	}
	else if (ItemAttribute[lpItem->m_Type].ItemKindB == ITEM_KIND_B_GIFT_BOX &&	// dump 1406BE170 == 72
		g_BagManager.IsBag(aIndex, BAG_INVENTORY, lpItem->m_Type, lpItem->m_Level) == true &&
		g_BagManager.SearchAndUseBag(aIndex, BAG_INVENTORY, lpItem->m_Type, lpItem->m_Level) == true)
	{
		g_AnniversaryEvent.AddProgress(aIndex, -1, ANNIVERSARY_OBJ_USE_ITEM, lpItem->m_Type);

		if (lpItem->m_Type == ITEMGET(14,441))	// Three Vacancy Box (dump 140619590)
		{
			g_SeasonPassMng.MissionProgress(aIndex, SEASONPASS_MISSION_THREE_VACANCY_BOX, 1);
		}

		this->ConsumeInventoryItemBag(aIndex, iPos, bEvent);
		pMsg.btResult = 0;

		if (CLuaBag::m_iInventoryBagCreated > 0)	// dump 140619590: an item of the DataServer (214) answers D0:F2 when it is created
		{
			return;
		}
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, pMsg.h.size);
}

// dump 14069CAC0: free cells of the event inventory (8 x 4) where a 1 x 1 item fits
int GameProtocol::GetEventInventoryFreeCount(LPOBJ lpObj)
{
	int iCount = 0;

	for (int y = 0; y < 4; y++)
	{
		for (int x = 0; x < 8; x++)
		{
			if (lpObj->pEventInventoryMap[y * 8 + x] == 0xFF)
			{
				iCount++;
			}
		}
	}

	return iCount;
}

// one box of the stack (Durability = overlap count) or the whole item
void GameProtocol::ConsumeInventoryItemBag(int aIndex, int iPos, bool bEvent)
{
	LPOBJ lpObj = &gObj[aIndex];
	CItem * lpItem = bEvent ? &lpObj->pEventInventory[iPos] : &lpObj->pInventory[iPos];

	if (lpItem->m_Durability > 1.0f)
	{
		lpItem->m_Durability -= 1.0f;

		if (bEvent)
		{
			this->GCEventItemDurSend(aIndex, iPos, lpItem->m_Durability);
		}
		else
		{
			this->GCItemDurSend(aIndex, iPos, lpItem->m_Durability, 0);
		}

		return;
	}

	if (bEvent)
	{
		gObjEventInventoryDeleteItem(aIndex, iPos);
		this->GCEventInventoryItemDeleteSend(aIndex, iPos, 1);
	}
	else
	{
		gObjInventoryDeleteItem(aIndex, iPos);
		this->GCInventoryItemDeleteSend(aIndex, iPos, 1);
	}
}
