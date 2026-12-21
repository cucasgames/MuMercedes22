//////////////////////////////////////////////////////////////////////
// Fprotocol.cpp
// S22: friend / mail / chat room handlers of CExDBProtocol (dump 140032560..1400347FA).
// Heads 60, 62..65 and 70..73 come from the friend / mail queue threads (EDSprotocol.cpp).
// The 9.5 FRIEND_MASTER map of Fprotocol was replaced by CFriendClass (FriendClass.cpp) and CFriendDB (FriendDB.cpp).
#include "stdafx.h"
#include "EDSprotocol.h"
#include "ServerEngine.h"
#include "TLog.h"
#include "Config.h"
#include "winutil.h"
#include "giocp.h"
#include "FriendClass.h"
#include "FriendDB.h"
#include "GuildDB.h"
#include "PartyMatching.h"

// ---------------------------------------------------------------------------------------------------
// friend list / state

// 140032560
void CExDBProtocol::FriendListSend(int aIndex, FRIEND_MASTER * lpMaster)
{
	BYTE SendBuff[sizeof(FHP_FRIENDLIST_COUNT) + sizeof(FHP_FRIENDLIST) * MAX_FRIEND];
	FHP_FRIENDLIST_COUNT * lpMsg = (FHP_FRIENDLIST_COUNT *)SendBuff;
	int iSize = sizeof(FHP_FRIENDLIST_COUNT);
	int iCount = 0;

	memset(SendBuff, 0, sizeof(SendBuff));

	for ( int i = 1; i < lpMaster->m_btFriendCount && i < MAX_FRIEND; i++ )
	{
		FHP_FRIENDLIST * lpEntry = (FHP_FRIENDLIST *)&SendBuff[iSize];
		BYTE btState;
		FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(lpMaster->m_szFriendName[i]);

		if ( lpFriend != NULL )
		{
			BYTE btFriendServer = lpFriend->m_btFriendState[0];

			if ( lpMaster->m_sFriendNumber[i] == FRIEND_NUMBER_DELETED )
			{
				btState = 0xFF;
			}
			else
			{
				lpMaster->m_sFriendNumber[i] = lpFriend->m_wNumber;
				btState = btFriendServer;
			}

			if ( g_FriendClass.GetOption(lpFriend) == 0 )
			{
				btState = 0xFF;
			}

			if ( g_FriendClass.GetChatVeto(lpFriend) == -3 )
			{
				btState = 0xFD;
			}

			if ( g_FriendClass.IsFriend(lpFriend, lpMaster->m_szName) == FALSE )
			{
				btState = 0xFF;
			}

			lpMaster->m_btFriendState[i] = btFriendServer;
			lpMaster->m_sFriendServer[i] = lpFriend->m_sServer;

			g_FriendClass.SetFriendState(lpFriend, lpMaster->m_szName, lpMaster->m_wNumber, lpMaster->m_btFriendState[0], aIndex);
		}
		else
		{
			btState = 0xFF;
			lpMaster->m_btFriendState[i] = 0xFF;
		}

		memcpy(lpEntry->Name, lpMaster->m_szFriendName[i], 10);
		lpEntry->Server = btState;

		iSize += sizeof(FHP_FRIENDLIST);
		iCount++;
	}

	PHeadSetW((LPBYTE)lpMsg, 0x60, iSize);
	lpMsg->Number = lpMaster->m_wNumber;
	memcpy(lpMsg->Name, lpMaster->m_szName, 10);
	lpMsg->Count = iCount;
	lpMsg->MailCount = (BYTE)lpMaster->m_iMemoTotal;
	lpMsg->Server = GetServerChannel(aIndex);
	lpMsg->btUnk13 = 0;

	DataSend(aIndex, SendBuff, iSize);
}

// 140032820: first pending friend request of the user (61)
BOOL CExDBProtocol::WaitFriendListSend(int iGuid, char * szName, WORD wNumber, int aIndex)
{
	FHP_WAITFRIENDLIST_COUNT pMsg;
	char szFriendName[11];

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0x61, sizeof(pMsg));
	pMsg.Number = wNumber;
	memcpy(pMsg.Name, szName, 10);

	memset(szFriendName, 0, sizeof(szFriendName));

	if ( g_FriendDB.GetWaitFriend(iGuid, szFriendName) != TRUE )
	{
		return FALSE;
	}

	memcpy(pMsg.FriendName, szFriendName, 10);

	DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));

	return TRUE;
}

// 1400328F0 (60, queued)
void CExDBProtocol::FriendLogin(int aIndex, FHP_FRIENDLIST_REQ * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	BYTE btServerCode = (BYTE)GetServerCode(aIndex);

	g_Log.Add(LOG_MAIN, "[ExDB] Friend Login request : %s %d server:%d", szName, aRecv->Number, btServerCode);

	FRIEND_MASTER * lpMaster = g_FriendClass.AddFriendMaster(aRecv->Number, szName, btServerCode, aIndex);

	if ( lpMaster == NULL )
	{
		return;
	}

	g_FriendDB.GetFriendList(szName, lpMaster);
	this->FriendListSend(aIndex, lpMaster);
	this->WaitFriendListSend(lpMaster->m_iGUID, lpMaster->m_szName, lpMaster->m_wNumber, aIndex);

	lpMaster->m_sServer = aIndex;
	lpMaster->m_iUnk3A8 = 0;

	this->FriendStateNotifyAll(lpMaster);

	// mail list (71) through the mail queue
	FHP_FRIENDLIST_REQ pMailList;

	memset(&pMailList, 0, sizeof(pMailList));
	PHeadSetB((LPBYTE)&pMailList, 0x71, sizeof(pMailList));
	pMailList.Number = lpMaster->m_wNumber;
	memcpy(pMailList.Name, lpMaster->m_szName, 10);

	this->m_MailQueue.AddToQueue((LPBYTE)&pMailList, sizeof(pMailList), 0x71, aIndex, 0);

	this->GuildMatchingSendAcceptAndRejectInfo(lpMaster->m_szName, lpMaster->m_wNumber, aIndex);

	if ( g_PartyMatching.ConnectMember(lpMaster->m_szName, btServerCode, aIndex, lpMaster->m_wNumber) != 1 )
	{
		return;
	}

	PARTYMATCHING_PARTYDATA * lpParty = g_PartyMatching.GetPartyDataByMember(lpMaster->m_szName);

	if ( lpParty == NULL )
	{
		return;
	}

	char * szLeader = lpParty->m_UserData[0].szUserName;

	if ( strcmp(szLeader, lpMaster->m_szName) != 0 )
	{
		if ( g_PartyMatching.IsMemberOnLeaderServer(lpMaster->m_szName, szLeader) != FALSE )
		{
			for ( int i = 0; i < MAX_PARTYMATCHING_MEMBER; i++ )
			{
				if ( lpParty->m_UserData[i].iUsedInfo == 1 && strcmp(lpParty->m_UserData[i].szUserName, lpMaster->m_szName) == 0 )
				{
					this->DGAnsAddRealPartyMember(lpParty->m_UserData[0].iUserIndex, lpMaster->m_wNumber, aIndex);
				}
			}
		}
	}
	else
	{
		this->DGAnsAddRealPartyMember(lpMaster->m_wNumber, lpParty->m_UserData[0].iUserIndex, aIndex);

		for ( int i = 1; i < MAX_PARTYMATCHING_MEMBER; i++ )
		{
			PARTYMATCHING_PARTYUSERDATA * lpUser = &lpParty->m_UserData[i];

			if ( lpUser->iUserConnected != 0 && lpUser->iUsedInfo != 0 && lpUser->iServerIndex == aIndex )
			{
				this->DGAnsAddRealPartyMember(lpMaster->m_wNumber, lpUser->iUserIndex, aIndex);
			}
		}
	}

	g_PartyMatchingDB.ConnectPartyMember(szLeader, lpMaster->m_szName, btServerCode);
	this->SendPartyMemberList(szLeader, FALSE);
}

// 140032D40 (62 to a GameServer)
void CExDBProtocol::FriendStateSend(char * szName, char * szFriendName, BYTE btState, WORD wNumber, int aIndex)
{
	FHP_FRIEND_STATE pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0x62, sizeof(pMsg));
	pMsg.Number = wNumber;
	memcpy(pMsg.Name, szName, 10);
	memcpy(pMsg.FriendName, szFriendName, 10);
	pMsg.State = btState;

	DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// S22 IGC.DataServer_dump.exe sub_140032DE0. Local correction: reject
// a queued logout from an old backend; notify the current peer binding by name
// and invalidate its reverse route instead of sending to a recycled cached slot.
void CExDBProtocol::FriendLogout(char * szName, int iServerIndex)
{
	FRIEND_MASTER* lpMaster = g_FriendClass.SearchUser(szName);

	if (lpMaster == NULL || lpMaster->m_sServer != iServerIndex)
	{
		return;
	}

	for (int i = 1; i < MAX_FRIEND; i++)
	{
		short sNumber = lpMaster->m_sFriendNumber[i];

		if (sNumber <= 1 || sNumber == FRIEND_NUMBER_DELETED)
		{
			continue;
		}

		FRIEND_MASTER* lpFriend = g_FriendClass.SearchUser(lpMaster->m_szFriendName[i]);

		if (lpFriend != NULL)
		{
			this->FriendStateSend(lpFriend->m_szName, lpMaster->m_szName, 0xFF, lpFriend->m_wNumber, lpFriend->m_sServer);
			g_FriendClass.SetFriendState(lpFriend, szName, 0xFFFF, 0xFF, 0xFFFF);
		}
	}

	g_FriendClass.DelFriendMaster(szName);
}

// 140032EB0: own state (server code) to the connected friends
void CExDBProtocol::FriendStateNotifyAll(FRIEND_MASTER * lpMaster)
{
	this->FriendStateNotifyAll(lpMaster, lpMaster->m_btFriendState[0]);
}

// 140032F70
void CExDBProtocol::FriendStateNotifyAll(FRIEND_MASTER * lpMaster, BYTE btState)
{
	for ( int i = 1; i < MAX_FRIEND; i++ )
	{
		short sNumber = lpMaster->m_sFriendNumber[i];

		if ( sNumber < 0 || sNumber == FRIEND_NUMBER_DELETED )
		{
			continue;
		}

		FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(lpMaster->m_szFriendName[i]);

		if ( lpFriend == NULL )
		{
			continue;
		}

		this->FriendStateSend(lpFriend->m_szName, lpMaster->m_szName, btState, lpFriend->m_wNumber, lpFriend->m_sServer);
	}
}

// 140033030 (62, queued)
void CExDBProtocol::FriendStateRecv(FHP_FRIEND_STATE_C * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return;
	}

	BYTE btState;

	if ( aRecv->State == 2 )
	{
		btState = 0xFD;
		g_FriendClass.SetChatVetoDefault(lpMaster);
	}
	else if ( aRecv->State == 1 )
	{
		btState = lpMaster->m_btFriendState[0];
		g_FriendClass.SetOption(lpMaster, 1);
	}
	else
	{
		btState = 0xFE;
		g_FriendClass.SetOption(lpMaster, 0);
	}

	this->FriendStateNotifyAll(lpMaster, btState);
}

// 1400330C0 (63, queued)
void CExDBProtocol::FriendAddRequest(int aIndex, FHP_FRIEND_ADD_REQ * aRecv)
{
	FHP_FRIEND_ADD_RESULT pResult;
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x63, sizeof(pResult));
	pResult.Number = aRecv->Number;
	memcpy(pResult.Name, szName, 10);
	memcpy(pResult.FriendName, szFriendName, 10);
	pResult.Server = 0;

	g_Log.Add(LOG_MAIN, "[ExDB] Friend Add Request : %s %s", szName, szFriendName);

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		pResult.Result = 0;
	}
	else if ( (char)lpMaster->m_btFriendCount > this->m_iFriendMax )
	{
		pResult.Result = 3;
	}
	else if ( g_FriendClass.IsFriend(lpMaster, szFriendName) == TRUE || PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		pResult.Result = 4;
	}
	else
	{
		BYTE btResult = (BYTE)g_FriendDB.WaitFriendAdd(szName, szFriendName);

		if ( btResult == 5 )
		{
			if ( g_FriendDB.CreateUserGuid(szFriendName) == TRUE )
			{
				btResult = (BYTE)g_FriendDB.WaitFriendAdd(szName, szFriendName);
			}
			else
			{
				btResult = 0;
			}
		}

		pResult.Result = btResult;
		pResult.Server = 0xFF;

		if ( btResult == 1 )
		{
			FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(szFriendName);

			if ( lpFriend == NULL )
			{
				g_FriendClass.AddFriend(szName, szFriendName, 0xFF, 1, 0xFFFF);
			}
			else
			{
				if ( g_FriendClass.IsFriend(szName, szFriendName) != FALSE )
				{
					pResult.Server = lpFriend->m_btFriendState[0];
				}
				else
				{
					if ( lpFriend->m_iUnk3A8 == 0 && this->WaitFriendListSend(lpFriend->m_iGUID, lpFriend->m_szName, lpFriend->m_wNumber, lpFriend->m_sServer) == TRUE )
					{
						lpFriend->m_iUnk3A8++;
					}

					pResult.Server = 0xFF;
				}

				pResult.Result = 1;

				this->FriendStateSend(szName, szFriendName, (BYTE)GetServerCode(aIndex), lpFriend->m_wNumber, lpFriend->m_sServer);
				g_FriendClass.AddFriend(szName, szFriendName, lpFriend->m_btFriendState[0], lpFriend->m_wNumber, lpFriend->m_sServer);
			}
		}
	}

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
}

// 140033380
BYTE CExDBProtocol::FriendAddAccept(char * szName, char * szFriendName, BYTE btServerCode, BYTE * lpServer, int aIndex)
{
	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return 0;
	}

	if ( (char)lpMaster->m_btFriendCount >= this->m_iFriendMax )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] Error: [%s] Friend MAX :%d", szName, (char)lpMaster->m_btFriendCount);
		g_FriendDB.WaitFriendDel(szName, szFriendName);
		return 3;
	}

	*lpServer = 0xFF;

	int iResult = g_FriendDB.FriendAdd(szName, szFriendName);

	if ( iResult != 1 )
	{
		return (iResult == 2) ? 2 : 0;
	}

	FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(szFriendName);
	WORD wFriendNumber = (lpFriend != NULL) ? lpFriend->m_wNumber : 0;

	FRIEND_MASTER * lpResult = g_FriendClass.AddFriend(lpMaster, szFriendName, btServerCode, wFriendNumber, aIndex);

	if ( lpResult == NULL )
	{
		return 0;
	}

	if ( lpFriend != NULL )
	{
		*lpServer = lpFriend->m_btFriendState[0];
		this->FriendStateSend(szFriendName, szName, lpResult->m_btFriendState[0], lpFriend->m_wNumber, lpFriend->m_sServer);
	}

	return 1;
}

// 1400334E0 (64, queued)
void CExDBProtocol::WaitFriendAddRequest(int aIndex, FHP_WAITFRIEND_ADD_REQ * aRecv)
{
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	if ( PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FHP_FRIEND_ADD_RESULT pResult;
	BYTE btServer = 0;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x64, sizeof(pResult));
	pResult.Number = aRecv->Number;
	pResult.Result = 0;
	memcpy(pResult.Name, szName, 10);
	memcpy(pResult.FriendName, szFriendName, 10);

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster != NULL )
	{
		lpMaster->m_iUnk3A8--;
	}

	if ( aRecv->Result == 0 )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] WaitFriend Add Reject : %s %s", szName, szFriendName);
		g_FriendDB.WaitFriendDel(szName, szFriendName);
		return;
	}

	g_Log.Add(LOG_MAIN, "[ExDB] WaitFriend Add Accept : %s %s", szName, szFriendName);

	pResult.Result = this->FriendAddAccept(szName, szFriendName, (BYTE)GetServerCode(aIndex), &btServer, aIndex);
	pResult.Server = btServer;

	if ( pResult.Result == 2 )
	{
		g_FriendDB.WaitFriendDel(szName, szFriendName);
	}

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));

	if ( pResult.Result != 2 && lpMaster != NULL && lpMaster->m_iUnk3A8 < 0 )
	{
		if ( this->WaitFriendListSend(lpMaster->m_iGUID, lpMaster->m_szName, lpMaster->m_wNumber, aIndex) == TRUE )
		{
			lpMaster->m_iUnk3A8++;
		}
	}
}

// 1400336F0 (65, queued)
void CExDBProtocol::FriendDelRequest(int aIndex, FHP_FRIEND_ADD_REQ * aRecv)
{
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	if ( PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FHP_FRIEND_ADD_RESULT pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x65, sizeof(pResult));
	pResult.Number = aRecv->Number;
	pResult.Result = 0;
	memcpy(pResult.Name, szName, 10);
	memcpy(pResult.FriendName, szFriendName, 10);

	g_Log.Add(LOG_MAIN, "[ExDB] Friend Delete Request : %s %s", szName, szFriendName);

	if ( g_FriendClass.DelFriend(szName, szFriendName) != NULL )
	{
		pResult.Result = (BYTE)g_FriendDB.FriendDel(szName, szFriendName);
	}

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));

	FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(szFriendName);

	if ( lpFriend != NULL )
	{
		this->FriendStateSend(szFriendName, szName, 0xFF, lpFriend->m_wNumber, lpFriend->m_sServer);
	}
}

// ---------------------------------------------------------------------------------------------------
// mail

// 140033880 (70, queued)
void CExDBProtocol::FriendMemoSend(int aIndex, FHP_FRIEND_MEMO_SEND * aRecv)
{
	char szName[11];
	char szToName[11];
	char szSubject[33];
	char szMemo[1001];

	memset(szName, 0, sizeof(szName));
	memset(szToName, 0, sizeof(szToName));
	memset(szSubject, 0, sizeof(szSubject));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szToName, aRecv->ToName, 10);
	memcpy(szSubject, aRecv->Subject, 32);

	if ( PercentSyntaxCheck(szToName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	memset(szMemo, 0, sizeof(szMemo));

	int iMemoIndex = -1;

	if ( aRecv->MemoSize <= 1000 )
	{
		if ( aRecv->MemoSize > 0 )
		{
			memcpy(szMemo, aRecv->Memo, aRecv->MemoSize);
		}

		iMemoIndex = 1;
	}

	FHP_FRIEND_MEMO_SEND_RESULT pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x70, sizeof(pResult));
	pResult.Number = aRecv->Number;
	pResult.WindowGuid = aRecv->WindowGuid;
	memcpy(pResult.Name, szName, 10);

	if ( iMemoIndex == 1 )
	{
		iMemoIndex = g_FriendDB.WriteMail(szName, szToName, szSubject, szMemo, aRecv->Photo, aRecv->Dir, aRecv->Action);
	}

	int iResult;

	if ( iMemoIndex >= 0 )
	{
		iResult = 1;
	}
	else if ( iMemoIndex == -6 )
	{
		iResult = 6;
	}
	else if ( iMemoIndex == -3 )
	{
		iResult = 3;
	}
	else if ( iMemoIndex == -2 )
	{
		iResult = 2;
	}
	else
	{
		iResult = 0;
	}

	pResult.Result = iResult;

	g_Log.Add(LOG_MAIN, "[ExDB] Sender[%s] -> Receiver[%s] Mail Save Result: %d MemoIndex:%d", szName, szToName, iResult, iMemoIndex);

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));

	if ( pResult.Result != 1 )
	{
		return;
	}

	FRIEND_MASTER * lpTarget = g_FriendClass.SearchUser(szToName);

	if ( lpTarget == NULL )
	{
		return;
	}

	char szDate[30];
	time_t tNow = time(NULL);
	tm tmNow;

	localtime_s(&tmNow, &tNow);
	memset(szDate, 0, sizeof(szDate));
	sprintf_s(szDate, sizeof(szDate), "%04d-%02d-%02d %02d:%02d:%02d", tmNow.tm_year + 1900, tmNow.tm_mon + 1, tmNow.tm_mday, tmNow.tm_hour, tmNow.tm_min, tmNow.tm_sec);

	this->FriendMemoListSend(lpTarget->m_sServer, lpTarget->m_wNumber, iMemoIndex, szName, szToName, szDate, szSubject, 2);
}

// 140033B80 (71, queued)
void CExDBProtocol::FriendMemoListReq(int aIndex, FHP_FRIENDLIST_REQ * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	if ( PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return;
	}

	g_FriendDB.MemoListSend(aIndex, szName, aRecv->Number, lpMaster->m_iGUID);
}

// 140033C10 (71 to a GameServer)
void CExDBProtocol::FriendMemoListSend(int aIndex, WORD wNumber, WORD wMemoIndex, char * szSendName, char * szRecvName, char * szDate, char * szSubject, BYTE btRead)
{
	FHP_FRIEND_MEMO_LIST pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetW((LPBYTE)&pMsg, 0x71, sizeof(pMsg));
	pMsg.Number = wNumber;
	pMsg.MemoIndex = wMemoIndex;
	memcpy(pMsg.SendName, szSendName, 10);
	memcpy(pMsg.RecvName, szRecvName, 10);
	memcpy(pMsg.Date, szDate, 30);
	memcpy(pMsg.Subject, szSubject, 32);
	pMsg.read = btRead;

	DataSend(aIndex, (LPBYTE)&pMsg, sizeof(pMsg));
}

// 140033D00 (72, queued)
void CExDBProtocol::FriendMemoReadReq(int aIndex, FHP_FRIEND_MEMO_RECV_REQ * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	if ( PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return;
	}

	FHP_FRIEND_MEMO_RECV pMsg;
	int iMemoSize = 0;

	memset(&pMsg, 0, sizeof(pMsg));

	if ( g_FriendDB.ReadMail(aRecv->MemoIndex, lpMaster->m_iGUID, pMsg.Memo, pMsg.Photo, &pMsg.Dir, &pMsg.Action, &iMemoSize) == FALSE )
	{
		return;
	}

	if ( iMemoSize > 1000 )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] Error: Mail size > %d", 1000);
		iMemoSize = 1000;
	}

	int iSize = iMemoSize + 0x2A;

	PHeadSetW((LPBYTE)&pMsg, 0x72, iSize);
	pMsg.Number = aRecv->Number;
	memcpy(pMsg.Name, szName, 10);
	pMsg.MemoIndex = aRecv->MemoIndex;
	pMsg.MemoSize = iMemoSize;

	DataSend(aIndex, (LPBYTE)&pMsg, iSize);
}

// 140033E70 (73, queued)
void CExDBProtocol::FriendMemoDelReq(int aIndex, FHP_FRIEND_MEMO_RECV_REQ * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	if ( PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FHP_FRIEND_MEMO_DEL_RESULT pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x73, sizeof(pResult));
	pResult.MemoIndex = aRecv->MemoIndex;
	pResult.Number = aRecv->Number;
	memcpy(pResult.Name, szName, 10);

	if ( g_FriendClass.SearchUser(szName) == NULL )
	{
		return;
	}

	pResult.Result = (BYTE)g_FriendDB.DelMail(szName, aRecv->MemoIndex);

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
}

// ---------------------------------------------------------------------------------------------------
// chat room

// 140033F60 (66)
void CExDBProtocol::FriendChatRoomCreateReq(int aIndex, FHP_FRIEND_ADD_REQ * aRecv)
{
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	if ( PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	if ( this->GetChatServer() == -1 )
	{
		FHP_FRIEND_CHATROOM_CREATE_RESULT pResult;

		memset(&pResult, 0, sizeof(pResult));
		PHeadSetB((LPBYTE)&pResult, 0x66, sizeof(pResult));
		pResult.Result = 2;
		pResult.Number = aRecv->Number;
		memcpy(pResult.Name, szName, 10);
		memcpy(pResult.FriendName, szFriendName, 10);

		DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
		g_Log.Add(LOG_MAIN, "[ExDB] Error: ChatServer not found");
		return;
	}

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return;
	}

	int iSlot = 0;
	short sState = 0;
	int iUnk = 0;
	FRIEND_MASTER * lpFriend = NULL;

	if ( g_FriendClass.GetFriendNumber(lpMaster, szFriendName, &iSlot, &sState, &iUnk) != 0 )
	{
		if ( g_FriendClass.GetOption(lpMaster) == 0 )
		{
			return;
		}

		lpFriend = g_FriendClass.SearchUser(szFriendName);

		if ( lpFriend != NULL )
		{
			if ( g_FriendClass.GetOption(lpFriend) == 0 )
			{
				return;
			}

			this->FCHChatRoomCreateReq(szName, aRecv->Number, szFriendName, lpFriend->m_wNumber, aIndex, lpFriend->m_sServer);
			return;
		}
	}

	// not a friend or friend offline: failed create result (Result 0) through the A0 handler
	FCHP_CHATROOM_CREATE_RESULT pFake;

	memset(&pFake, 0, sizeof(pFake));
	pFake.Result = 0;
	pFake.Number = aRecv->Number;
	pFake.ServerId = aIndex;
	memcpy(pFake.Name, szName, 10);
	memcpy(pFake.FriendName, szFriendName, 10);

	this->FCHChatRoomCreateResult(&pFake);
}

// 140034160 (74)
void CExDBProtocol::FriendChatRoomInvitationReq(int aIndex, FHP_FRIEND_INVITATION_REQ * aRecv)
{
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	if ( PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FHP_FRIEND_INVITATION_RET pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x74, sizeof(pResult));
	pResult.Number = aRecv->Number;
	memcpy(pResult.Name, szName, 10);
	pResult.WindowGuid = aRecv->WindowGuid;

	if ( this->GetChatServer() == -1 )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] Error: Friend Invitation Request Fail: ChatServer not found");
		pResult.Result = 0;
		DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
		return;
	}

	FRIEND_MASTER * lpFriend = g_FriendClass.SearchUser(szFriendName);

	if ( lpFriend == NULL )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] Error: Friend Invitation Request Fail: User not connected %s", szFriendName);
		pResult.Result = 0;
	}
	else if ( g_FriendClass.GetOption(lpFriend) == 0 )
	{
		g_Log.Add(LOG_MAIN, "[ExDB] Error: Friend Invitation Request Reject: %s ROOM:%d Server:%d User:%d ", szFriendName, aRecv->RoomNumber, lpFriend->m_sServer, lpFriend->m_wNumber);
		pResult.Result = 0;
	}
	else
	{
		this->FCHChatRoomInvitationReq(szFriendName, aRecv->RoomNumber, lpFriend->m_sServer, lpFriend->m_wNumber);
		g_Log.Add(LOG_MAIN, "[ExDB] Friend Invitation Request : %s->%s ROOM:%d Server:%d User:%d ", szName, szFriendName, aRecv->RoomNumber, lpFriend->m_sServer, lpFriend->m_wNumber);
		pResult.Result = 1;
	}

	DataSend(aIndex, (LPBYTE)&pResult, sizeof(pResult));
}

// 140034330 (A0 to the ChatServer)
void CExDBProtocol::FCHChatRoomCreateReq(char * szName, short sNumber, char * szFriendName, WORD wFriendNumber, int aIndex, WORD wFriendServer)
{
	FCHP_CHATROOM_CREATE_REQ pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0xA0, sizeof(pMsg));
	memcpy(pMsg.Name, szName, 10);
	memcpy(pMsg.FriendName, szFriendName, 10);
	pMsg.Number = sNumber;
	pMsg.ServerId = aIndex;
	pMsg.FriendNumber = wFriendNumber;
	pMsg.FriendServerId = wFriendServer;

	g_Log.Add(LOG_MAIN, "[ExDB][ChatServer] Chat Room Create Request: %s %d %d", szName, sNumber, wFriendNumber);

	this->SendToChatServer((LPBYTE)&pMsg, sizeof(pMsg));
}

// 1400345B0 (A0 from the ChatServer)
void CExDBProtocol::FCHChatRoomCreateResult(FCHP_CHATROOM_CREATE_RESULT * aRecv)
{
	char szName[11];
	char szFriendName[11];

	memset(szName, 0, sizeof(szName));
	memset(szFriendName, 0, sizeof(szFriendName));
	memcpy(szName, aRecv->Name, 10);
	memcpy(szFriendName, aRecv->FriendName, 10);

	if ( PercentSyntaxCheck(szFriendName) == FALSE || PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FHP_FRIEND_CHATROOM_CREATE_RESULT pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x66, sizeof(pResult));
	pResult.Result = aRecv->Result;
	pResult.Number = aRecv->Number;
	memcpy(pResult.Name, szName, 10);
	memcpy(pResult.FriendName, szFriendName, 10);
	pResult.Type = aRecv->Type;

	if ( aRecv->Result == 1 )
	{
		strncpy(pResult.ServerIp, g_Config.ChatServerIP.c_str(), 15);
		// the dump reads the port as a WORD at g_Config+0x38 (ChatServerPort, right after the ChatServerIP string)
		pResult.Port = g_Config.ChatServerPort;
		pResult.RoomNumber = aRecv->RoomNumber;
		pResult.Ticket = aRecv->Ticket;
	}

	DataSend(aRecv->ServerId, (LPBYTE)&pResult, sizeof(pResult));

	g_Log.Add(LOG_MAIN, "[ExDB][ChatServer] Chat Room Create Result (%s / %s/%d) ", szName, g_Config.ChatServerIP.c_str(), g_Config.ChatServerPort);
}

// 140034400 (A2 from the ChatServer)
void CExDBProtocol::FCHChatRoomInvitationResult(FCHP_CHATROOM_INVITATION_RESULT * aRecv)
{
	char szName[11];

	memset(szName, 0, sizeof(szName));
	memcpy(szName, aRecv->Name, 10);

	if ( PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FRIEND_MASTER * lpMaster = g_FriendClass.SearchUser(szName);

	if ( lpMaster == NULL )
	{
		return;
	}

	if ( g_FriendClass.GetOption(lpMaster) == 0 )
	{
		g_Log.Add(LOG_MAIN, "[ExDB][Error]: [%s] ChatVeto State.", lpMaster->m_szName);
		return;
	}

	FHP_FRIEND_CHATROOM_CREATE_RESULT pResult;

	memset(&pResult, 0, sizeof(pResult));
	PHeadSetB((LPBYTE)&pResult, 0x66, sizeof(pResult));
	pResult.Result = 1;
	pResult.Number = lpMaster->m_wNumber;
	memcpy(pResult.Name, lpMaster->m_szName, 10);
	memcpy(pResult.FriendName, szName, 10);
	strncpy(pResult.ServerIp, g_Config.ChatServerIP.c_str(), 15);
	pResult.Port = g_Config.ChatServerPort;	// g_Config+0x38
	pResult.RoomNumber = aRecv->RoomNumber;
	pResult.Ticket = aRecv->Ticket;
	pResult.Type = 2;

	DataSend(lpMaster->m_sServer, (LPBYTE)&pResult, sizeof(pResult));

	g_Log.Add(LOG_MAIN, "[ExDB][ChatServer] Chat Room Create Result (%s / %s/%d) ", szName, g_Config.ChatServerIP.c_str(), g_Config.ChatServerPort);
}

// 140034750 (A1 to the ChatServer)
void CExDBProtocol::FCHChatRoomInvitationReq(char * szName, WORD wRoomNumber, WORD wServer, WORD wNumber)
{
	if ( PercentSyntaxCheck(szName) == FALSE )
	{
		return;
	}

	FCHP_CHATROOM_INVITATION_REQ pMsg;

	memset(&pMsg, 0, sizeof(pMsg));
	PHeadSetB((LPBYTE)&pMsg, 0xA1, sizeof(pMsg));
	pMsg.RoomNumber = wRoomNumber;
	memcpy(pMsg.Name, szName, 10);
	pMsg.Number = wNumber;
	pMsg.ServerId = wServer;
	pMsg.Type = 1;

	this->SendToChatServer((LPBYTE)&pMsg, sizeof(pMsg));

	g_Log.Add(LOG_MAIN, "[ExDB][ChatServer] Friend Invitation Request (%d / %d) %d", (short)wRoomNumber, (short)wServer, (short)wNumber);
}
