//////////////////////////////////////////////////////////////////////
// SProtocol.cpp
// ------------------------------
// Decompiled by Deathway
// Date : 2007-03-09
// ------------------------------
// GS-N 0.99.60T 0x00424EB0
//	GS-N	1.00.18	JPN	0x0042DC70	-	Completed

#include "stdafx.h"
#include "LoginQueue.h"
#include "PersonalStore.h"
#include "OfflineLevelling.h"
#include "CustomRankSystem.h"
#include "GremoryCase.h"
#include "IOCPAntiFlood.h"
#include "HuntPointSystem.h"
#include "SProtocol.h"
#include "wsJoinServerCli.h"
#include "GameServer.h"
#include "GameMain.h"
#include "protocol.h"
#include "TLog.h"
#include "TNotice.h"
#include "winutil.h"
#include "Shop.h"
#include "MapServerManager.h"
#include "DSProtocol.h"
#include "EDSProtocol.h"
#include "resource.h"
#include "configread.h"
#include "VipSys.h"
#include "LuaPlugin.h"

void SProtocolCore(BYTE protoNum, LPBYTE aRecv, int aLen)
{

	#if(TRACE_PROTOCOL==1)
		LogAddHeadHex("JOIN_SERVER", aRecv, aLen);
	#endif

	switch ( protoNum )
	{
		case 0x00:
			JGServerLoginResult((SDHP_RESULT *)aRecv);
			break;

		case 0x01:
			JGPAccountRequest((SDHP_IDPASSRESULT *)aRecv);
			break;

		case 0x06:
			GJPBillCeckRecv((SDHP_BILLSEARCH_RESULT *)aRecv);
			break;

		case 0x07:
			GJPUserKillRecv((SDHP_BILLKILLUSER *)aRecv);
			break;

		case 0x08:
			JGOtherJoin((SDHP_OTHERJOINMSG *)aRecv);
			break;

		case 0x09:
			GJPUserDisconnectRecv((SDHP_BILLKILLUSER *)aRecv);
			break;

		case 0x20:
			JGPExitCodeRecv((SDHP_EXITMSG *)aRecv);
			break;

		case 0x60:
			JGPEventStart((SDHP_EVENTSTART *)aRecv);
			break;

		case 0x63:
			JGPSendMail((PMSG_JG_MEMO_SEND *)aRecv);
			break;

		case 0x30:
			LoveHeartEventRecv((SDHP_LOVEHEARTEVENT_RESULT *)aRecv);
			break;

		case 0x40:
			AllNoticeRecv((SDHP_NOTICE *)aRecv);
			break;

		case 0x41:
			UserNoticeRecv((SDHP_USER_NOTICE *)aRecv);
			break;

		case 0x7A:
			JGAnsMapSvrMove((PMSG_ANS_MAPSVRMOVE *)aRecv);
			break;

		case 0x7B:
			JGAnsMapSvrAuth((PMSG_ANS_MAPSVRAUTH *)aRecv);
			break;

		case 0x80:	// off-trade / off-level state (dump 14063DAB9 -> 14063F9C0)
			JGAnsSetOffPlayer((PMSG_ANS_SET_OFFTRADE *)aRecv);
			break;

		case 0x90:	// login queue average wait time (dump 14063DAC1 -> 1400B4530)
			g_LoginQueue.JGAnsQueueInfo((PMSG_ANS_CONN_WAIT_TIME *)aRecv);
			break;

		case 0xFC:	// LuaQuery result of the JoinServer (dump 14063FCF0)
			g_LuaPlugin.DGQueryResult(aRecv, true);
			break;

		case 0xEC:	// channels (dump 14032F0E0 / 14032F430)
			if (aRecv[3] == 0x00)
			{
				JGAnsChannelList((PMSG_ANS_CHANNEL_LIST *)aRecv);
			}
			else if (aRecv[3] == 0x01)
			{
				JGAnsChannelChange((PMSG_ANS_CHANNEL_CHANGE *)aRecv);
			}
			break;
	}
}


void GJServerLogin()
{
	SDHP_JOINSERVER_LOGIN pInfo;

	memset(&pInfo, 0, sizeof(pInfo));

	pInfo.h.c = 0xC1;
	pInfo.h.size = sizeof(SDHP_JOINSERVER_LOGIN);
	pInfo.h.headcode = 0x00;
	pInfo.Port = g_ConfigRead.server.GetGameServerPort();
	pInfo.Type = 1;
	strncpy(pInfo.ServerName, g_ConfigRead.server.GetServerName(), sizeof(pInfo.ServerName) - 1);
	pInfo.ServerCode = g_ConfigRead.server.GetGameServerCode();
	pInfo.ServerVIP = g_VipSystem.IsServerVIP();
	// dump 14063DCD3: +62 IP general, +64 IP off-player, +66 HWID general, +68 HWID off-player
	pInfo.IPLimitGeneral = g_ConfigRead.server.GetIPLimitGeneral();
	pInfo.IPLimitOffPlayer = g_ConfigRead.server.GetIPLimitOffPlayer();
	pInfo.HWIDLimitGeneral = g_ConfigRead.server.GetHWIDLimitGeneral();
	pInfo.HWIDLimitOffPlayer = g_ConfigRead.server.GetHWIDLimitOffPlayer();

	pInfo.ServerType = g_ConfigRead.server.GetServerType();
	pInfo.PlayMode = g_ConfigRead.server.GetServerEventType();	// dump 14063DD13
	wsJServerCli.DataSend((char*)&pInfo, pInfo.h.size);
}



// S22 IGC.GameServer_R_dump.exe sub_14063DD80: existing backend login result.
// Local rejection closes this socket so the existing10-second reconnect timer can perform a fresh login; flags/success bootstrap are unchanged.
void JGServerLoginResult( SDHP_RESULT * lpMsg)
{
	if ( lpMsg->Result == false )
	{
		g_Log.Add("Authentication error from authentication server");
		wsJServerCli.Close();
		return;
	}

	JoinServerConnected = TRUE;
	g_LoginQueue.Init();
}


void GJPUserClose(LPSTR szAccountID)
{
	SDHP_USERCLOSE_ID pClose;

	pClose.h.c =0xC1;
	pClose.h.size= sizeof(SDHP_USERCLOSE_ID);
	pClose.h.headcode = 0x05;
	memcpy(pClose.szId , szAccountID, 10);

	wsJServerCli.DataSend((char*)&pClose, pClose.h.size);
}

void GJPUserClose(LPOBJ lpObj)
{
	SDHP_USERCLOSE_ID pClose;

	pClose.h.c =0xC1;
	pClose.h.size= sizeof(SDHP_USERCLOSE_ID);
	pClose.h.headcode = 0x05;
	memcpy(pClose.szId , lpObj->AccountID, 10);
	memcpy(pClose.szName, lpObj->BackName, 10);
	pClose.Level = lpObj->Level;
	pClose.DbClass = lpObj->m_PlayerData->DbClass;

	wsJServerCli.DataSend((char*)&pClose, pClose.h.size);
}

// S22 IGC.GameServer_R_dump.exe sub_14063DED0: account result, offline recovery, ManualPlay and login queue.
// Local correction: validate the pending account request before changing an object or clearing its HWID.
void JGPAccountRequest(SDHP_IDPASSRESULT * lpMsg)
{
	char szId[11]{};
	char szJN[21]{};
	int aIndex = lpMsg->Number;

	memcpy(szId, lpMsg->Id, sizeof(lpMsg->Id));
	memcpy(szJN, lpMsg->JoominNumber, sizeof(lpMsg->JoominNumber));

	if (aIndex < g_ConfigRead.server.GetObjectStartUserIndex() || ObjectMaxRange(aIndex) == false)
	{
		if (lpMsg->result == 1 || lpMsg->result == 15)
		{
			GJPAccountFail(lpMsg->Number, szId, lpMsg->DBNumber, lpMsg->UserNumber);
		}

		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	// Local correction: sub_14063E0F1..14063E188 modifies the slot even for an obsolete failure answer.
	// A repeated success already owned by this session must not release its account reservation.
	if (lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_CONNECTED || lpObj->LoginMsgSnd != TRUE || strcmp(lpObj->AccountID, szId) != 0)
	{
		bool bOwnsLogin = lpObj->Type == OBJ_USER && (lpObj->Connected >= PLAYER_LOGGED || (lpObj->Connected == -1 && g_ConfigRead.server.GetServerEventType() == SERVER_EVENT_MANUALPLAY)) && strcmp(lpObj->AccountID, szId) == 0 && lpObj->DBNumber == lpMsg->DBNumber && lpObj->UserNumber == lpMsg->UserNumber;

		if ((lpMsg->result == 1 || lpMsg->result == 15) && bOwnsLogin == false)
		{
			GJPAccountFail(lpMsg->Number, szId, lpMsg->DBNumber, lpMsg->UserNumber);
		}

		return;
	}

	if(lpMsg->result == 3) // offtrade allow login-back if user is on offtrade
	{
		for(int i=g_ConfigRead.server.GetObjectStartUserIndex();i<g_ConfigRead.server.GetObjectMax();i++)
		{
			LPOBJ lpOffline = &gObj[i];

			if (!strcmpi(szId, lpOffline->AccountID))
			{
				if(lpOffline->m_bOff)
				{
					// dump 14063DFA3: off before gObjDel (the JoinServer logout is sent), then the JoinServer fail of the new login
					GJSetCharacterInfo(lpOffline, i, FALSE);
					lpOffline->m_bOff = false;
					gObjDel(i);
					

					lpMsg->result = 1;
					GJPAccountFail(aIndex, szId, lpMsg->DBNumber, lpMsg->UserNumber);
					break;
				}
			}
		}
	}
	switch ( lpMsg->result  )
	{
		case 1:
		case 15:
			if (gObjSetAccountLogin(aIndex, szId, lpMsg->UserNumber , lpMsg->DBNumber, szJN ) == 0 )
			{
				GJPAccountFail(aIndex, szId, lpMsg->DBNumber , lpMsg->UserNumber  );
				lpMsg->result  = 4;
			}
			else
			{	
				g_Log.Add("Login [%s] : (%s) Numer: %d / DB: %d", lpObj->m_PlayerData->Ip_addr, szId, lpMsg->UserNumber , lpMsg->DBNumber );
				g_IOCPAntiFlood.RemoveIP(lpObj->m_PlayerData->Ip_addr);	// dump 14033C900
			}

			if ( lpMsg->UserNumber  == 0 && lpMsg->DBNumber  == 0)
			{
				g_Log.Add("Both user and DB number are 0 (%s) %d %d", szId, lpMsg->UserNumber , lpMsg->DBNumber );
			}
	}

	if ( lpMsg->result  == 15 )
	{
		lpMsg->result  = 1;
		lpObj->m_cAccountItemBlock = 1;
	}
	
	lpObj->LoginMsgSnd = 0;

	if (lpObj->LoginMsgCount > 3 )
	{
		lpMsg->result = 8;
	}

	if ( lpMsg->result == 1 )	// dump 14063E12F: through the login queue (0 goes on, 1 waits, -1 / -2 closes)
	{
		// dump 14063E0F9: a ManualPlay server loads the weekly play time first, DGAnsManualPlayTimeLoad goes on with the login
		if (g_ConfigRead.server.GetServerEventType() == SERVER_EVENT_MANUALPLAY)
		{
			lpObj->Connected = -1;
			GDReqManualPlayTimeLoad(lpObj, lpMsg->result);
			return;
		}

		int iQueue= g_LoginQueue.Add(aIndex, LOGIN_QUEUE_ACCOUNT, NULL);

		if ( iQueue == -1 || iQueue == -2 )
		{
			IOCP.CloseClient(aIndex);
		}
		else if ( iQueue == 0 )
		{
			GSProtocol.GCJoinResult(lpMsg->result , aIndex);
		}

		return;
	}

	GSProtocol.GCJoinResult(lpMsg->result , aIndex);

	if ( lpMsg->result  != 1 )
	{
		memset(lpObj->m_PlayerData->HWID, 0, sizeof(lpObj->m_PlayerData->HWID));
		if ( lpObj->LoginMsgCount > 3 )
		{
			IOCP.CloseClient(aIndex);
		}
	}
}



				
// S22 IGC.GameServer_R_dump.exe sub_14063E1C0: release an account reservation after failed GS authentication.
void GJPAccountFail(short number, LPSTR Id, int DBNumber, int UserNumber)
{
	SDHP_JOINFAIL pMsg{};

	PHeadSetB((LPBYTE)&pMsg, 0x02, sizeof(pMsg));
	pMsg.Number = number;
	pMsg.DBNumber = DBNumber;
	pMsg.UserNumber = UserNumber;
	strncpy_s(pMsg.Id, Id, _TRUNCATE);

	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
}



void GJPBillCeckRecv(SDHP_BILLSEARCH_RESULT * lpMsg)
{
	int aIndex = lpMsg->Number ;
	char szId[11];
	char EndsDays[13];

	szId[10] = 0;

	memcpy(szId, lpMsg->Id, sizeof(lpMsg->Id));

	if (gObjIsAccontConnect(aIndex, szId) == 0 )
	{
		return ;
	}

	memset(EndsDays, 0, sizeof(EndsDays));
	memcpy(EndsDays, lpMsg->EndsDays, sizeof(lpMsg->EndsDays));

	if ( m_ObjBill[aIndex- g_ConfigRead.server.GetObjectStartUserIndex()].SetBill( lpMsg->cCertifyType , lpMsg->PayCode, lpMsg->EndTime , EndsDays) == TRUE )
	{
		gObjAddMsgSendDelay(&gObj[aIndex], 1000, aIndex, 100, 0);

		LPOBJ lpObj = &gObj[aIndex];
		g_VipSystem.SetVipForUser(lpObj, lpMsg->cVipType);
		g_CustomRankSystem.SetRank(lpObj);	// dump 14063E250 -> 1402D84D0: the custom rank of the new VIP

		g_Log.Add("[%s] VIP Info Set [Type: %d] [Effect: %d]", lpObj->AccountID, lpObj->m_PlayerData->VipType, lpObj->m_PlayerData->VipEffect);
	}
}


void GJPUserKillRecv(SDHP_BILLKILLUSER * lpMsg)
{
	char szId[11];
	int number;
	szId[10] = 0;

	memcpy(szId, lpMsg->Id , sizeof(lpMsg->Id) );
	number = lpMsg->Number;

	if (gObjIsAccontConnect(number, szId) == 0 )
	{
		return;
	}

	if(gObj[number].m_bOff == true)
	{
		GJSetCharacterInfo(&gObj[number], number, FALSE);
		gObj[number].m_bOff = false;
		gObjDel(number);
		GSProtocol.GCSendDisableReconnect(number);
		//IOCP.CloseClient(number);
		return;
	}

	// dump 14063E45D: 0 disconnect, 1 VIP expired / 2 VIP level too low (the dump shows its texts 5:105 / 5:106,
	// the port its text 151) + disconnect + kill, any other value does nothing
	if (lpMsg->iReason == 0)
	{
		GSProtocol.GCSendDisableReconnect(number);
		//IOCP.CloseClient(number);
	}

	else if (lpMsg->iReason == 1 || lpMsg->iReason == 2)
	{
		GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[number].m_iLangID,151), number, 0);
		GSProtocol.GCSendDisableReconnect(number);
		gObjUserKill(number);
	}
}


void JGOtherJoin(SDHP_OTHERJOINMSG * lpMsg)
{
	char szId[11];
	szId[10]=0;
	int n;

	memcpy(szId, lpMsg->AccountID, sizeof(lpMsg->AccountID));

	for (n= g_ConfigRead.server.GetObjectStartUserIndex(); n<g_ConfigRead.server.GetObjectMax();n++)
	{
		if ( gObj[n].Connected >= PLAYER_LOGGED )
		{
			if ( gObj[n].AccountID[0] == szId[0] )
			{
				if ( gObj[n].AccountID[1] == szId[1] )
				{
					if ( strcmp(gObj[n].AccountID , szId) == 0 )
					{
						GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[n].m_iLangID,41), n, 1 );
						break;
					}
				}
			}
		}
	}
}

void GJPUserDisconnectRecv( SDHP_BILLKILLUSER * lpMsg)
{
	char szId[11];
	szId[10]=0;
	int number;

	memcpy( szId, lpMsg->Id , sizeof( lpMsg->Id ) );
	number = lpMsg->Number;

	if ( gObjIsAccontConnect(number, szId ) == 0 )
	{
		return;
	}

	GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[number].m_iLangID,152), number, 0 );
	GSProtocol.GCSendDisableReconnect(number);
	gObjUserKill(number);
}


void JGPExitCodeRecv( SDHP_EXITMSG * lpMsg )
{
	if ( lpMsg->ExitCode[0] == 70 && lpMsg->ExitCode[1] == 70 && lpMsg->ExitCode[2] == 88 )
	{
		SendMessage( ghWnd, WM_COMMAND, ID_DISCONNECTWITHMESSAGE_3MINUTES, 0 );
	}
}



void JGPEventStart( SDHP_EVENTSTART * lpMsg )
{
	if ( lpMsg->Event == 1 )
	{
		if (DragonEvent->GetState() != 0 )
		{
			DragonEvent->End();
		}
		else
		{
			DragonEvent->Start();
		}
	}
}



void LoveHeartEventRecv( SDHP_LOVEHEARTEVENT_RESULT * lpMsg )
{
	char szName[11];
	int number;
	char Msg[256];

	szName[10]=0;

	memcpy(szName, lpMsg->Name, sizeof(lpMsg->Name));
	number = lpMsg->Number;

	switch ( lpMsg->Result )
	{
		case 0: // Registered Hearts of Love PangPangEvent
			{

				for (int n = g_ConfigRead.server.GetObjectStartUserIndex();n<g_ConfigRead.server.GetObjectMax();n++)
				{
					if ( gObj[n].Connected >= PLAYER_LOGGED )
					{
						if (gObj[n].Name[0] == szName[0] )
						{
							if ( gObj[n].Name[1] == szName[1] )
							{
								if ( strcmp( gObj[n].Name, szName ) == 0 )
								{
									wsprintf(Msg, Lang.GetText(gObj[n].m_iLangID,17), number);
									GSProtocol.GCServerMsgStringSend(Msg, n, 1);
									wsprintf(Msg, Lang.GetText(gObj[n].m_iLangID,18));
									GSProtocol.GCServerMsgStringSend(Msg, n, 1);
									return;
								}
							}
						}
					}
					continue;
				} // For
			}
		break;

		case 1: // Winner of the Love Pang Pang Event
			TNotice::AllSendServerMsgLang(19, szName, number);
			break;
	}
}





void AllNoticeRecv( SDHP_NOTICE * lpMsg)
{
	char szNotice[sizeof(lpMsg->Notice)];

	szNotice[sizeof(szNotice) - 1]=0;

	memcpy(szNotice, lpMsg->Notice , sizeof(lpMsg->Notice)-1);

	g_Log.Add("[Mu Manager][Notice Log][Type:ALL] %s", szNotice);

	if ( strlen(szNotice) > 1 )
	{
		GSProtocol.AllSendServerMsg(szNotice);
	}
}



void UserNoticeRecv( SDHP_USER_NOTICE * lpMsg)
{
	char szNotice[sizeof(lpMsg->Notice)];
	char szId[11];

	szNotice[sizeof(szNotice) - 1]=0;
	szId[10]=0;

	memcpy(szNotice, lpMsg->Notice , sizeof(lpMsg->Notice)-1);
	memcpy(szId, lpMsg->szId , sizeof(lpMsg->szId));

	g_Log.Add("[Mu Manager][Notice Log][Type:USER] (%s) %s", szId, szNotice);

	if ( strlen(szNotice) > 1 )
	{
		if ( strlen(szId) > 1 )
		{
			for ( int n = g_ConfigRead.server.GetObjectStartUserIndex();n<g_ConfigRead.server.GetObjectMax(); n++)
			{
				if ( gObj[n].Connected >= PLAYER_LOGGED )
				{
					if ( gObj[n].AccountID[0] == szId[0] )
					{
						if ( gObj[n].AccountID[1] == szId[1] )
						{
							if ( strcmp( gObj[n].AccountID , szId) == 0 )
							{
								PMSG_NOTICE pNotice;
								TNotice::MakeNoticeMsg(&pNotice, 0, szNotice);
								TNotice::SetNoticeProperty(&pNotice, 10,  _ARGB(255, 254, 81, 81), 1, 0, 20);
								TNotice::SendNoticeToUser(n, &pNotice);
								break;
							}
						}
					}
				}
			} // For
		}
	}
}



void GJReqMapSvrMove(int iIndex, WORD wDesMapSvrCode, WORD wMapNumber, BYTE btX, BYTE btY, BYTE btMoveType, WORD wChannelMoveArea, BYTE btChannelMoveX, BYTE btChannelMoveY, int iChannelMoveData)
{
	PMSG_REQ_MAPSVRMOVE pMsg;

	if ( gObjIsConnected(iIndex) == PLAYER_EMPTY )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error GJ [0x7A] - User not Connected : %d", iIndex);
	}

	else if ( gObj[iIndex].Type != OBJ_USER )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error GJ [0x7A] - User is not character : %d", iIndex);
	}

	else if ( gObj[iIndex].CloseType != -1 )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error GJ [0x7A] - User is closing : %d", iIndex);
	}

	else if ( gObj[iIndex].m_bMapSvrMoveReq_2 == true )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error GJ [0x7A] - Request already sent : %d", iIndex);
	}

	else if ( gObj[iIndex].pTransaction == 1 )	// dump 14063EC8F
	{
		g_Log.Add("[MapServerMng] Packet Error GJ [0x7A] - User is doing transaction : %d", iIndex);
	}

	else if ( g_GremoryCase.IsWaitingItemReward(&gObj[iIndex]) == true )
	{
		g_Log.Add("[GremoryCase][DebugLog][%s][%s] Waiting Item Reward(GJReqMapSvrMove)", gObj[iIndex].AccountID, gObj[iIndex].Name);
		GSProtocol.GCServerMsgStringSend(Lang.GetText(gObj[iIndex].m_iLangID,561), iIndex, 1);
	}

	else if ( g_PersonalStore.IsTransaction(&gObj[iIndex]) == true )
	{
		g_Log.Add("[PersonalStore][DebugLog][%s][%s] Waiting DB Transaction(GJReqMapSvrMove)", gObj[iIndex].AccountID, gObj[iIndex].Name);
		GSProtocol.GCServerMsgStringSend("Private Store transaction processing, please wait", iIndex, 1);
	}

	else
	{
		gObj[iIndex].m_bMapSvrMoveReq_2 = true;

		memset(&pMsg, 0, sizeof(pMsg));
		PHeadSetB((LPBYTE)&pMsg, 0x7A, sizeof(PMSG_REQ_MAPSVRMOVE));
		pMsg.iIndex = iIndex;

		memcpy(pMsg.szAccountID , gObj[iIndex].AccountID, sizeof( pMsg.szAccountID)-1);
		memcpy(pMsg.szCharName, gObj[iIndex].Name, sizeof( pMsg.szCharName)-1);
		memcpy(pMsg.szPassword, gObj[iIndex].m_PlayerData->Password, sizeof(pMsg.szPassword));

		pMsg.btSecurityLock = (BYTE)gObj[iIndex].m_PlayerData->m_bSecurityCheck;
		pMsg.dwSecurityCode = gObj[iIndex].m_PlayerData->m_iSecurityCode;
		pMsg.btItemLockCheck = gObj[iIndex].m_PlayerData->m_bItemLockCheck;
		pMsg.dwItemLockCode = gObj[iIndex].m_PlayerData->m_iItemLockCode;
		pMsg.wMapSvrMoveData = gObj[iIndex].m_wMapSvrMoveData;
		pMsg.wCurMapSvrCode = g_ConfigRead.server.GetGameServerCode();
		pMsg.wDstMapSvrCode = wDesMapSvrCode;
		pMsg.wMapNumber = wMapNumber;
		pMsg.btX = btX;
		pMsg.btY = btY;
		pMsg.btMoveType = btMoveType;
		pMsg.wChannelMoveArea = wChannelMoveArea;
		pMsg.btChannelMoveX = btChannelMoveX;
		pMsg.btChannelMoveY = btChannelMoveY;
		pMsg.iChannelMoveData = iChannelMoveData;
		g_HuntPointSystem.GetSessionData(iIndex, &pMsg.SessionData);	// dump 14063EE5C

		wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
	}
}

#pragma pack (1)
struct PMSG_ANS_MAPSERVERCHANGE	// 26:00, 80 bytes (dump JGAnsMapSvrMove 14063EEA0)
{
	PBMSG_HEAD2 h;	// C1:26:00
	char szMapSvrIpAddress[16];	// 4
	WORD wMapSvrPort;	// 20
	WORD wMapSvrCode;	// 22 - destination server code
	int iJoinAuthCode1;	// 24
	int iJoinAuthCode2;	// 28
	int iJoinAuthCode3;	// 32
	int iJoinAuthCode4;	// 36
	BYTE btMoveType;	// 40
	BYTE btUnk[39];
};
#pragma pack ()

void JGAnsMapSvrMove(PMSG_ANS_MAPSVRMOVE * lpMsg)
{
	if ( gObjIsConnected(lpMsg->iIndex ) == FALSE )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7A] - User not Connected : %d", lpMsg->iIndex);
		return;
	}

	LPOBJ lpObj = &gObj[lpMsg->iIndex];

	if ( strcmp( lpObj->AccountID , lpMsg->szAccountID )  ||  strcmp( lpObj->Name, lpMsg->szCharName) )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7A] - User Info Mismatch [%s][%s]-[%s][%s] (%d)", lpMsg->szAccountID, lpMsg->szCharName, lpObj->AccountID, lpObj->Name, lpObj->m_Index);
		return;
	}

	if ( lpObj->Type != OBJ_USER)
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7A] - User is not character [%s][%s]-[%s][%s] (%d)", lpMsg->szAccountID, lpMsg->szCharName, lpObj->AccountID, lpObj->Name, lpObj->m_Index);		
		return;
	}

	if ( lpObj->m_bMapSvrMoveReq_2 == false )
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7A] - Request was not send by GS [%s][%s]-[%s][%s] (%d)", lpMsg->szAccountID, lpMsg->szCharName, lpObj->AccountID, lpObj->Name, lpObj->m_Index);		
		return;
	}

	if ( lpMsg->iResult == 0	 )
	{
		PMSG_ANS_MAPSERVERCHANGE pMsg;

		PHeadSubSetBE((LPBYTE)&pMsg, S2C_MAPSERVER, S2C_MAPSERVER_MOVE, sizeof(pMsg));
		
		pMsg.wMapSvrCode = g_MapServerManager.GetMapSvrGroup();
		pMsg.iJoinAuthCode1 = lpMsg->iJoinAuthCode1 ;
		pMsg.iJoinAuthCode2 = lpMsg->iJoinAuthCode2 ;
		pMsg.iJoinAuthCode3 = lpMsg->iJoinAuthCode3;
		pMsg.iJoinAuthCode4 = lpMsg->iJoinAuthCode4 ;
	
		BOOL bRESULT = g_MapServerManager.GetSvrCodeData(lpMsg->wDstMapSvrCode, pMsg.szMapSvrIpAddress, &pMsg.wMapSvrPort);

		if ( bRESULT == FALSE )
		{
			g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7A] - Failed to find Map Info [%s]-[%s] (%d)",
				lpObj->AccountID, lpObj->Name, lpMsg->wDstMapSvrCode);
			return;
		}

		GJSetCharacterInfo(lpObj, lpObj->m_Index, TRUE);
		lpObj->m_bMapSvrMoveQuit = TRUE;
		lpObj->m_dwMapSvrQuitTick = GetTickCount();

		IOCP.DataSend(lpMsg->iIndex, (LPBYTE)&pMsg, pMsg.h.size);

		g_Log.Add("[MapServerMng] [%s][%s] JG [0x7A] - Move Map Request OK : MAPSVR_D:%d",
			lpObj->AccountID, lpObj->Name, lpMsg->wDstMapSvrCode);
	}
	else
	{
		PMSG_ANS_MAPSERVERCHANGE pMsg = { 0 };//Season 4.5 addon
		memset(&pMsg, 0x00, sizeof(pMsg));
		PHeadSubSetBE((LPBYTE)&pMsg, S2C_MAPSERVER, S2C_MAPSERVER_MOVE, sizeof(pMsg));//Season 4.5 addon
		IOCP.DataSend(lpMsg->iIndex, (LPBYTE)&pMsg, pMsg.h.size);//Season 4.5 addon
		
		lpObj->m_PlayerData->MoveGate = -1;//Season 4.5 addon
		lpObj->m_State = 2;//Season 4.5 addon
		lpObj->MapNumber = 0;
		lpObj->X = 130;
		lpObj->Y = 130;

		PMSG_NOTICE pNotice;

		TNotice::MakeNoticeMsgEx(&pNotice, 0, Lang.GetText(lpObj->m_iLangID, 560));
		IOCP.DataSend(lpObj->m_Index, (LPBYTE)&pNotice, pNotice.h.size);

		g_Log.AddC(TColor::Red, "[MapServerMng] Packet Error JG [0x7A] - Failed to Authorize User [%s][%s] Result:%d",
			lpObj->AccountID, lpObj->Name, lpMsg->iResult);

		lpObj->m_bMapSvrMoveReq_2 = false;
	}
}
			

/* * * * * * * * * * * * * * * * * * * * * 
 *	Packet Join Fail
 *	Direction : GameServer -> JoinServer
 *  Code : 0xC1
 *	HeadCode : 0x7B 
 */
#pragma pack (1)
struct PMSG_REQ_MAPSVRAUTH	// GJ 0x7B, 84 bytes (dump GJReqMapSvrAuth 14063F200)
{
	PBMSG_HEAD h;
	BYTE btPad3;
	int iIndex;	// 4
	char szAccountID[11];	// 8
	char szCharName[11];	// 19
	WORD wDstMapSvrCode;	// 30 - this server
	int iJoinAuthCode1;	// 32
	int iJoinAuthCode2;	// 36
	int iJoinAuthCode3;	// 40
	int iJoinAuthCode4;	// 44
	MAPSVR_SESSION_DATA SessionData;	// 48
};
#pragma pack ()

static_assert(sizeof(PMSG_REQ_MAPSVRAUTH) == 84, "PMSG_REQ_MAPSVRAUTH must be 84 bytes");

void GJReqMapSvrAuth(int iIndex, LPSTR lpszAccountID, LPSTR lpszCharName, int iJA1, int iJA2, int iJA3, int iJA4)
{
	if ( !ObjectMaxRange(iIndex))
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error GJ [0x7B] - Index out of bound : %d", iIndex);
		return;
	}

	gObj[iIndex].m_bMapSvrMoveReq = true;

	PMSG_REQ_MAPSVRAUTH pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0x7B, sizeof(pMsg));
	pMsg.iIndex = iIndex;
	memcpy(pMsg.szAccountID, lpszAccountID, MAX_ACCOUNT_LEN);
	memcpy(pMsg.szCharName, lpszCharName, MAX_ACCOUNT_LEN);
	pMsg.wDstMapSvrCode = g_ConfigRead.server.GetGameServerCode();
	pMsg.iJoinAuthCode1 = iJA1;
	pMsg.iJoinAuthCode2 = iJA2;
	pMsg.iJoinAuthCode3 = iJA3;
	pMsg.iJoinAuthCode4 = iJA4;
	g_HuntPointSystem.GetSessionData(iIndex, &pMsg.SessionData);	// dump 14063F2FF

	wsJServerCli.DataSend((PCHAR)&pMsg, pMsg.h.size);
}

// S22 IGC.GameServer_R_dump.exe sub_14063F330: map-server authentication answer.
// Correction: validate the outstanding account/character request before changing or deleting the slot.
void JGAnsMapSvrAuth(PMSG_ANS_MAPSVRAUTH * lpMsg)
{
	if ( !ObjectMaxRange(lpMsg->iIndex))
	{
		g_Log.AddC(TColor::Red,  "[MapServerMng] Packet Error JG [0x7B] - Index out of bound : %d",
			lpMsg->iIndex);
		
		return;
	}

	LPOBJ lpObj = &gObj[lpMsg->iIndex];
	char szId[MAX_ACCOUNT_LEN + 1]{};

	memcpy(szId, lpMsg->szAccountID, MAX_ACCOUNT_LEN);

	if (lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_CONNECTED || lpObj->LoginMsgSnd != 1 || lpObj->m_bMapSvrMoveReq == false ||
		strncmp(lpObj->AccountID, szId, MAX_ACCOUNT_LEN) != 0 || strncmp(lpObj->m_MapServerAuthInfo.szCharName, lpMsg->szCharName, MAX_ACCOUNT_LEN) != 0)
	{
		bool bOwnedReservation = lpObj->Type == OBJ_USER && (lpObj->Connected >= PLAYER_LOGGED || (lpObj->Connected == -1 && g_ConfigRead.server.GetServerEventType() == SERVER_EVENT_MANUALPLAY)) && strncmp(lpObj->AccountID, szId, MAX_ACCOUNT_LEN) == 0 && lpObj->UserNumber == lpMsg->iUserNumber && lpObj->DBNumber == lpMsg->iDBNumber;

		if (lpMsg->iResult == 0 && bOwnedReservation == false)
		{
			GJPAccountFail(lpMsg->iIndex, szId, lpMsg->iDBNumber, lpMsg->iUserNumber);
		}

		return;
	}

	// The reply matched the pending request; clear the retained name now.
	memset(lpObj->m_MapServerAuthInfo.szCharName, 0, sizeof(lpObj->m_MapServerAuthInfo.szCharName));
	memcpy(lpObj->Name, lpMsg->szCharName, MAX_ACCOUNT_LEN);
	lpObj->Name[MAX_ACCOUNT_LEN] = 0;

	g_HuntPointSystem.MapServerAuth(lpMsg->iIndex);	// dump 14063F48E, before the result check

	BOOL bAuthOK = FALSE;
	int iSendResult = 0;
	char szPw[21] = "";
	int iIndex = lpMsg->iIndex;

	memcpy(szPw, lpMsg->szPassword, sizeof(lpMsg->szPassword));
	
	switch ( lpMsg->iResult )
	{
		case 0:
			iSendResult = 0;
			bAuthOK = FALSE;

			if ( !gObjSetAccountLogin(iIndex, szId, lpMsg->iUserNumber, lpMsg->iDBNumber, szPw))
			{
				GJPAccountFail(iIndex, szId, lpMsg->iDBNumber, lpMsg->iUserNumber);
				lpMsg->iResult = 4;
			}
			else
			{
				g_Log.Add("Login [%s] : (%s) Numer: %d / DB: %d", lpObj->m_PlayerData->Ip_addr, szId, lpMsg->iUserNumber, lpMsg->iDBNumber);
				g_IOCPAntiFlood.RemoveIP(lpObj->m_PlayerData->Ip_addr);	// dump 14033C900
				iSendResult = 1;
				bAuthOK = TRUE;
			}

			if ( lpMsg->iUserNumber == 0 && lpMsg->iDBNumber == 0 )
			{
				g_Log.Add("Both use and DB number are 0 (%s) %d %d", szId, lpMsg->iUserNumber, lpMsg->iDBNumber);
			}

			switch ( lpMsg->btBlockCode )
			{
				case 70:	// 0x46
					lpObj->m_cAccountItemBlock = 1;
					break;
			}
			break;

		default:
			iSendResult = 0;
			bAuthOK = FALSE;
			break;
	}

	if ( bAuthOK == FALSE )
	{
		GSProtocol.GCAnsMapSvrAuth(iIndex, iSendResult);
		g_Log.AddC(TColor::Red,  "[MapServerMng] [%s][%s] JG [0x7B] - Join Result Failed : RST: [%d], BLK: [%c]",
			szId, lpMsg->szCharName, lpMsg->iResult, lpMsg->btBlockCode);
		gObjDel(lpMsg->iIndex);

		return;
	}

	// dump 14063F592: through the login queue with the answer kept (0 goes on, 1 waits, -1 / -2 closes; the dump goes on
	// with the join after closing)
	int iQueue = g_LoginQueue.Add(iIndex, LOGIN_QUEUE_MAPSVRAUTH, lpMsg);

	if ( iQueue == -1 || iQueue == -2 )
	{
		IOCP.CloseClient(iIndex);
		return;
	}

	if ( iQueue == 1 )
	{
		return;
	}

	JGAnsMapSvrAuthJoin(iIndex, lpMsg, false);
}

// dump 14063F5B8 / 1400B50C0 (from the login queue): the accepted map server move goes on
// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_14063F330 (accepted-transfer branch at 14063F5B8) and sub_1400B50C0.
// The accepted transfer uses the same C1:06 contract as sub_1405D1B50.
void JGAnsMapSvrAuthJoin(int iIndex, PMSG_ANS_MAPSVRAUTH * lpMsg, bool bQueued)
{
	if (ObjectMaxRange(iIndex) == FALSE)
	{
		return;
	}

	LPOBJ lpObj = &gObj[iIndex];
	SDHP_DBCHARINFOREQUEST pMsg{};
	char szName[11]{};
	char szId[11]{};

	memset(szId, 0, sizeof(szId));
	memcpy(szId, lpMsg->szAccountID, MAX_ACCOUNT_LEN);

	if (lpObj->Type != OBJ_USER || lpObj->Connected != PLAYER_LOGGED || gObjIsAccontConnect(iIndex, szId) == FALSE)
	{
		return;
	}

	GSProtocol.GCAnsMapSvrAuth(iIndex, 1);
	
	lpObj->m_sPrevMapSvrCode = lpMsg->wPrevMapSvrCode;
	lpObj->m_sDestMapNumber  = lpMsg->wMapNumber;
	lpObj->m_btDestX = lpMsg->btX;
	lpObj->m_btDestY = lpMsg->btY;
	lpObj->bEnableDelCharacter = FALSE;
	lpObj->m_PlayerData->m_bSecurityCheck = lpMsg->btSecurityLock;
	lpObj->m_PlayerData->m_iSecurityCode = lpMsg->dwSecurityCode;
	lpObj->m_PlayerData->m_bItemLockCheck = lpMsg->btItemLockCheck != 0;
	lpObj->m_PlayerData->m_iItemLockCode = lpMsg->dwItemLockCode;
	lpObj->m_wMapSvrMoveData = lpMsg->wMapSvrMoveData;
	lpObj->m_PlayerData->m_wChannelMoveArea = lpMsg->wChannelMoveArea;
	lpObj->m_PlayerData->m_btChannelMoveX = lpMsg->btChannelMoveX;
	lpObj->m_PlayerData->m_btChannelMoveY = lpMsg->btChannelMoveY;
	lpObj->m_PlayerData->m_iChannelMoveData = lpMsg->iChannelMoveData;
	memcpy(lpObj->m_PlayerData->HWID, lpMsg->szHWID, sizeof(lpMsg->szHWID));
	PHeadSetB((LPBYTE)&pMsg, 0x06, sizeof(pMsg));
	memset(szName, 0, sizeof(szName));
	memcpy(szName, lpMsg->szCharName, MAX_ACCOUNT_LEN);
	//BuxConvert(szName, MAX_ACCOUNT_LEN);
	memcpy(pMsg.Name, szName, MAX_ACCOUNT_LEN);
	memcpy(pMsg.AccountID, szId, MAX_ACCOUNT_LEN);
	pMsg.Number = lpObj->m_Index;

	if ( g_ArcaBattle.IsArcaBattleServer() == TRUE )
	{
		g_ArcaBattle.SendArcaBattlePlayInfo(lpObj, 1);
		g_ArcaBattle.SendArcaBattleCurrentState(lpObj);
	}

	wsDataCli.DataSend((PCHAR)&pMsg, pMsg.h.size);

	g_Log.Add((bQueued == true) ? "[MapServerMng] [%s][%s] JG [0x7B] - Queue Join Result OK : RST:%d, BLK:%d" : "[MapServerMng] [%s][%s] JG [0x7B] - Join Result OK : RST:%d, BLK:%c",
		szId, lpMsg->szCharName, lpMsg->iResult, lpMsg->btBlockCode);

}


// GJ EC:00 (dump 14032F050)
void GJReqChannelList(int aIndex)
{
	PMSG_REQ_CHANNEL_LIST pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xEC, 0x00, sizeof(pMsg));
	memcpy(pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
	pMsg.iIndex = aIndex;

	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
}

#pragma pack (1)
struct PMSG_CHANNEL_INFO	// 8 bytes (dump 14032F2BE: +0/+2/+4/+6 copied from the JG EC:00 entry at the same offsets)
{
	WORD wServerCode;	// 0
	WORD wMaxUserCount;	// 2
	WORD wUserCount;	// 4
	BYTE btType;	// 6
	BYTE btVip;	// 7 - VIP channel
};

struct PMSG_CHANNEL_LIST	// C5:25, 167 bytes (dump 14032F0E0)
{
	PBMSG_HEAD2 h;
	BYTE btPad4;
	BYTE btCount;	// 5
	BYTE btVip;	// 6 - the character has VIP
	PMSG_CHANNEL_INFO Channel[20];	// 7
};
#pragma pack ()

// JG EC:00 -> C5:25: the channels of the group the character can enter (VIP type, MapServerInfo.xml entry limits).
// dump 14032F0E0: btVip = IsVipUser (1404B65B0); a channel is a VIP channel when its VipType is a VIP type of VIPSystem.xml
// (1404B6630: 0..99 with its entry, else -1) and then needs the user VIP type (1404B65F0: the type when it is one of the file,
// else -1) not below it (signed word compare 14032F1EF)
void JGAnsChannelList(PMSG_ANS_CHANNEL_LIST * lpMsg)
{
	int aIndex = lpMsg->iIndex;

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected < PLAYER_LOGGED)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];
	PMSG_CHANNEL_LIST pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x25, sizeof(pMsg));
	pMsg.btVip = g_VipSystem.IsVipUser(lpObj);	// 1404B65B0

	for (int i = 0; i < 20; i++)
	{
		PMSG_CHANNEL_LIST_ENTRY * lpChannel = &lpMsg->Channel[i];

		if (lpChannel->wServerCode == 0xFFFF)
		{
			continue;
		}

		short sChannelVip = g_VipSystem.GetVipLevel(lpChannel->wVipType);	// 1404B6630
		bool bVip = sChannelVip != -1;

		if (bVip == true && g_VipSystem.GetVipLevel(lpObj->m_PlayerData->VipType) < sChannelVip)	// 1404B65F0
		{
			continue;
		}

		if (g_MapServerManager.CheckEntryLimit(lpChannel->wServerCode, lpObj) == false)
		{
			continue;
		}

		PMSG_CHANNEL_INFO * lpInfo = &pMsg.Channel[pMsg.btCount++];

		lpInfo->wServerCode = lpChannel->wServerCode;
		lpInfo->wMaxUserCount = lpChannel->wMaxUserCount;	// +2 -> +2
		lpInfo->wUserCount = lpChannel->wUserCount;	// +4 -> +4
		lpInfo->btType = lpChannel->btType;
		lpInfo->btVip = bVip;
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// GJ EC:01 (dump 14032F380)
void GJReqChannelChange(int aIndex, WORD wServerCode, WORD wChannelMoveArea, BYTE btChannelMoveX, BYTE btChannelMoveY)
{
	PMSG_REQ_CHANNEL_CHANGE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSubSetB((LPBYTE)&pMsg, 0xEC, 0x01, sizeof(pMsg));
	memcpy(pMsg.szAccountID, gObj[aIndex].AccountID, MAX_ACCOUNT_LEN);
	pMsg.iIndex = aIndex;
	pMsg.wServerCode = wServerCode;
	pMsg.wChannelMoveArea = wChannelMoveArea;
	pMsg.btChannelMoveX = btChannelMoveX;
	pMsg.btChannelMoveY = btChannelMoveY;

	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
}

static void GCChannelChangeResult(int aIndex, BYTE btResult)	// C5:04 (dump 14032F010)
{
	PMSG_RESULT pMsg;

	PHeadSubSetB((LPBYTE)&pMsg, S2C_PENTAGRAM, 0x04, sizeof(pMsg));
	pMsg.result = btResult;
	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// JG EC:01 (dump 14032F430): result 1 -> C5:04 1 and the server move (type 1, once a minute), 5 too soon
void JGAnsChannelChange(PMSG_ANS_CHANNEL_CHANGE * lpMsg)
{
	int aIndex = lpMsg->iIndex;

	if (ObjectMaxRange(aIndex) == false || gObj[aIndex].Type != OBJ_USER || gObj[aIndex].Connected != PLAYER_PLAYING || gObj[aIndex].CloseType != -1)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpMsg->btResult != 1)
	{
		g_Log.Add("[ChannelChange] Error: result:%d (Acc:%s) (TargetChannel:%d)", lpMsg->btResult, lpObj->AccountID, lpMsg->wServerCode);
		return;
	}

	if (lpMsg->btServerType != 0 && lpObj->m_PlayerData->VipType < 4)
	{
		return;
	}

	if (GetTickCount64() - lpObj->m_PlayerData->m_dwChannelChangeTick < 60000)
	{
		GCChannelChangeResult(aIndex, 5);
		return;
	}

	if (lpMsg->wServerCode == g_ConfigRead.server.GetGameServerCode())
	{
		g_Log.Add("[ChannelChange] Error: USE CHANNEL CHANGE ON SAME CHANNEL (HACK) (Acc:%s) (TargetChannel:%d)", lpObj->AccountID, lpMsg->wServerCode);
		return;
	}

	g_Log.Add("[ChannelChange] Success: [%s][%s] Server [%d] -> [%d]", lpObj->AccountID, lpObj->Name, g_ConfigRead.server.GetGameServerCode(), lpMsg->wServerCode);
	lpObj->m_PlayerData->m_dwChannelChangeTick = GetTickCount64();
	GCChannelChangeResult(aIndex, 1);
	GJReqMapSvrMove(aIndex, lpMsg->wServerCode, lpObj->MapNumber, lpObj->X, lpObj->Y, 1, lpMsg->wChannelMoveArea, lpMsg->btChannelMoveX, lpMsg->btChannelMoveY, -1);
}

/* * * * * * * * * * * * * * * * * * * * * 
 *	Packet Notify Max User
 *	Direction : GameServer -> JoinServer
 *  Code : 0xC1
 *	HeadCode : 0x7C
 */
struct PMSG_NOTIFY_MAXUSER
{
	PBMSG_HEAD h;
	int iSvrCode;	// 4
	int iMaxUserCount;	// 8
	int iCurUserCount;	//	C
};

// S22 IGC.GameServer_R_dump.exe sub_14063F7F0 (WndProc timer): C1 7C to the JoinServer, server code, online + queue slots, users
void GJNotifyMaxUserCount()
{
	PMSG_NOTIFY_MAXUSER pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x7C, sizeof(PMSG_NOTIFY_MAXUSER));
	pMsg.iSvrCode = g_ConfigRead.server.GetGameServerCode();
	pMsg.iMaxUserCount = g_ConfigRead.server.GetObjectMaxUser();
	pMsg.iCurUserCount = gObjTotalUser;
	
	wsJServerCli.DataSend((char*)&pMsg, pMsg.h.size);
}

void JGPSendMail(PMSG_JG_MEMO_SEND * lpMsg)
{
	MngFriendMemoSend(lpMsg);
}



struct SDHP_REQ_UPDATE_MATCHDB_USERCHARACTERS
{
	PBMSG_HEAD h;	// C1:16
	char szId[10];	// 3
	char szName[10];	// D
	WORD Level;	// 18
	BYTE DbClass;	// 1A
};

// S22 IGC.GameServer_R_dump.exe sub_14063F880 (from gObjSecondProc): C1 0x16 of 0x1C bytes to the JoinServer (AccountID +3,
// BackName +0xD, Level +0x18, DbClass +0x1A). Kept as the dump: the IGC.DataServer JoinServer dispatcher (DS dump 140068FD0,
// jump table 00/01/02/04/05/06/30/31/7A/7B/7C/80/90/D3/EC/FC..FF) has no 0x16 case, the packet is dropped there
void GJUpdateMatchDBUserCharacters(LPOBJ lpObj)
{
	SDHP_REQ_UPDATE_MATCHDB_USERCHARACTERS pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x16, sizeof(SDHP_REQ_UPDATE_MATCHDB_USERCHARACTERS));
	pMsg.DbClass = lpObj->m_PlayerData->DbClass;
	pMsg.Level = lpObj->Level;
	memcpy(pMsg.szId, lpObj->AccountID, sizeof(pMsg.szId));
	memcpy(pMsg.szName, lpObj->BackName, sizeof(pMsg.szName));

	wsJServerCli.DataSend((PCHAR)&pMsg, pMsg.h.size);
}

// S22 IGC.GameServer_R_dump.exe sub_14063F920: C1:80 GS -> JoinServer, the state byte comes from the caller
// (COfflineLevelling::StartOffLevel passes 2; the CPersonalStore::DGAnsStoreState call site is virtualized, 1 kept)
void GJReqSetOffTrade(LPOBJ lpObj, BYTE btState)
{
	PMSG_SET_OFFTRADE pMsg;

	PHeadSetB((LPBYTE)&pMsg, 0x80, sizeof(PMSG_SET_OFFTRADE));
	pMsg.m_bState = btState;
	memcpy(pMsg.szAccountID, lpObj->AccountID, sizeof(pMsg.szAccountID));
	memcpy(pMsg.szName, lpObj->Name, sizeof(pMsg.szName));

	wsJServerCli.DataSend((PCHAR)&pMsg, pMsg.h.size);
}

// S22 IGC.GameServer_R_dump.exe sub_14063F9C0 (JoinServer 0x80): the answer of GJReqSetOffTrade for the character of that name.
// Accepted: a set state (1 off-trade, 2 off-level) goes to m_bOff and the client is closed without reconnection (gObjUserKill
// 140663A40); the state 0 closes an open personal store (7C:0A close with the off-trade flag) and takes an off-level character
// out with its disconnect. Refused (the IP / HWID off player limits of the JoinServer): Lang 829, the store closed and the
// off-level character taken out of the mode without a disconnect (COffLevel::DeleteUser 14053AC10 with 0)
void JGAnsSetOffPlayer(PMSG_ANS_SET_OFFTRADE * lpMsg)
{
	char szName[MAX_ACCOUNT_LEN + 1];

	memcpy(szName, lpMsg->szName, MAX_ACCOUNT_LEN);
	szName[MAX_ACCOUNT_LEN] = 0;

	LPOBJ lpObj = gObjFind(szName);

	if (lpObj == NULL)
	{
		return;
	}

	bool bAccepted = (lpMsg->iResult == 1);

	if (bAccepted == true)
	{
		g_Log.Add("[Off-Player][%s][%s][%s] Set Off State Success.", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);

		if (lpMsg->m_bState != 0)
		{
			lpObj->m_bOff = true;	// the dump keeps the state byte (1 / 2)
			gObjUserKill(lpObj->m_Index);
			return;
		}
	}

	else
	{
		g_Log.Add("[Off-Player][%s][%s][%s] Set Off State Fail.", lpObj->AccountID, lpObj->Name, lpObj->m_PlayerData->Ip_addr);
		MsgOutput(lpObj->m_Index, Lang.GetText(lpObj->m_iLangID, 829));
	}

	// dump 14063FA70..14063FAD4 / 14063FB1F..14063FB83: 7C:0A close (bytes +5..+8 0xFF, the name, the store title) with the off-trade flag
	if (lpObj->m_PlayerData->m_bPStoreOpen == true)
	{
		PMSG_REQ_PSTORE_STATE pStore;

		memset(&pStore, 0, sizeof(pStore));
		memset(&pStore.h[5], 0xFF, 4);
		pStore.btType = PSTORE_STATE_CLOSE;
		memcpy(pStore.unkA, lpObj->Name, sizeof(pStore.unkA));
		memcpy(pStore.szTitle, lpObj->m_PlayerData->m_szPStoreTitle, sizeof(pStore.szTitle));
		g_PersonalStore.CGReqState(&pStore, lpObj->m_Index, 1);
	}

	// dump 14063FADB / 14063FB8A: an off-level character leaves the mode (14053AC10), disconnected only when accepted
	if (lpObj->m_bOffLevel == true)
	{
		g_OffLevel.DeleteUser(lpObj->m_Index, "JGAnsSetOffPlayer", bAccepted);
	}
}

void GJVipBuy(char AccountID[11], BYTE Type, int Days)
{
	ISHOP_VIP_BUY pVip;

	memset(&pVip, 0, sizeof(pVip));
	PHeadSetB((LPBYTE)&pVip, 0xD3, sizeof(pVip));

	memcpy(pVip.AccountID, AccountID, 11);

	pVip.Type = Type;
	pVip.Days = Days;

	wsJServerCli.DataSend((PCHAR)&pVip, pVip.h.size);
}

// GJ 0xFD (dump 14063DE50): account ban / unban, the JoinServer runs IGC_AccountBanUpdate and disconnects the account.
// The anti-hack and GM account bans of the dump send (account, 1, 1, 0), the GM unban (account, 0, 1, 0).
void GJReqAccountBanUpdate(char * szAccountID, BYTE btBanType, BYTE btBanReason, int iBanSeconds)
{
	PMSG_REQ_ACCOUNT_BAN_UPDATE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0xFD, sizeof(pMsg));
	strncpy(pMsg.szAccountID, szAccountID, sizeof(pMsg.szAccountID));
	pMsg.btBanType = btBanType;
	pMsg.btBanReason = btBanReason;
	pMsg.iBanSeconds = iBanSeconds;

	wsJServerCli.DataSend((PCHAR)&pMsg, pMsg.h.size);
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

