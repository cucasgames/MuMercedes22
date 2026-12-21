//------------------------------------------
// GameServer.cpp
// Webzen Mu Game Server
// Date: 02-02-2007
// Decompilation by: Deathway
// Description : Main entry of the Program, 
//				 Start all servers
//------------------------------------------
//	GS-N	1.00.18	JPN	0x0052D520	-	Completed
#include "stdafx.h"
#include "TNotice.h"
#include "SocketItemMix.h"
#include "ItemDropControl.h"
#include "user.h"
#include "StatMng.h"
#include "Lang.h"
#include "resource.h"
#include "GameServer.h"
#include "GameMain.h"
#include "Giocp.h"
#include "TLog.h"
#include "RingAttackEvent.h"
#include "DSProtocol.h"
#include "SProtocol.h"
#include "ChaosCastle.h"
#include "Protocol.h"
#include "MapServerManager.h"
#include "Shop.h"
#include "EledoradoEvent.h"
#include "EventManagement.h"
#include "CashShop.h"
#include "configread.h"
#include "TServerInfoDisplayer.h"
#include "DevilSquare.h"
//Added by HermeX
#include "mdump.h"
#include "NewsSystem.h"
#include "ItemSocketOptionSystem.h"
#include "ItemAddOption.h"
#include "MasteryItem.h"
#include "LegendaryItem.h"
#include "SetItemOption.h"
#include "MoveCommand.h"
#include "QuestInfo.h"
#include "AntiSwear.h"
#include "PentagramSystem.h"
#include "PentagramMixSystem.h"
#include "VipSys.h"
#include "LuaPlugin.h"
#include "MapAttribute.h"
#include "BagManager.h"
#include "MathAuthenticator.h"
#include "ProhibitedSymbols.h"
#include "ExpManager.h"
#include "IllusionTempleEvent_Renewal.h"
#include "OfflineLevelling.h"
#include "MuTimer.h"
#include "BonusEvent.h"
#include "LastManStanding.h"
#include "EDSProtocol.h"
#include "GsPanel.h"

int gCloseMsg;
int gCloseMsgTime;
int gCurPaintType;
int gCurPaintMapNumber;

CRingAttackEvent g_RingAttackEvent;
CXMasAttackEvent g_XMasAttackEvent;

HINSTANCE hInst; // Current Instance
HWND ghWnd, ghStatusBar;
HANDLE ghConnServThread;

char szTitle[100];
char szWindowClass[64];

BOOL GameServerStart(void);
int InitInstance(HINSTANCE, int);	// Init GameServer
ATOM MyRegisterClass(HINSTANCE);	// Register Window Class
LRESULT CALLBACK WndProc(HWND, UINT, WPARAM, LPARAM);// Brain of the GameServer
LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK GSDisconnect(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam);
void UpdateInfoBar(HWND hWnd);

int APIENTRY WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
	MSG msg;
	HACCEL hAccelTable;
	CMiniDump::Begin();
	hInst=hInstance;

	

	//Load Title and WindowClass Name
	LoadString(hInstance,IDS_APP_TITLE, szTitle, 100);
	LoadString(hInstance,IDS_GAMESERVER, szWindowClass, 100);

	MyRegisterClass(hInstance);

	InitCommonControls();

	
	
	// Check if error ocurs
	if (!InitInstance(hInstance, nCmdShow))
	{
		return 0;
	}

	

	ShowWindow(ghWnd, SW_NORMAL);// Showm GameServer Window

	hAccelTable=LoadAccelerators(hInstance,(LPCSTR)IDA_GAMESERVER);// Load Accelerators
	IOCP.GiocpInit();
	GameMainInit(ghWnd);


	AllServerStart();

		
	// Main Message Loop
	while(GetMessage(&msg, NULL, 0, 0))
	{
		if (!TranslateAccelerator(msg.hwnd,hAccelTable,&msg))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
	}

	CMiniDump::End();
	return msg.wParam;
}

// Local SDK bootstrap integration for existing WndProc140402A93..140402AC7 and GameServerStart sub_1404026F0.
// Config/client objects are ready before the sole WinMain caller. Existing timers are installed before TCP early returns; no new IDs, intervals or retry loop.
// The startup timer keeps its JoinServerConnected condition, so this path cannot rearm it after a completed start.
BOOL AllServerStart(void)
{
	SetTimer(ghWnd, WM_CONNECT_DATASERVER, 10000, NULL);

	if (JoinServerConnected == FALSE)
	{
		SetTimer(ghWnd, WM_GAMESERVER_START, 1000, NULL);

		if (GMJoinServerConnect(g_ConfigRead.server.GetJoinServerIP(), WM_GM_JOIN_CLIENT_MSG_PROC) == FALSE)
		{
			g_Log.MsgBox("JoinServer Connect fail");
			return FALSE;
		}
	}

	if (DataServerConnected == FALSE)
	{
		if (GMDataServerConnect(g_ConfigRead.server.GetDataServerIP(), WM_GM_DATA_CLIENT_MSG_PROC) == FALSE)
		{
			g_Log.MsgBox("DataServer connect fail");
			return FALSE;
		}

		if (ExDataServerConnect(g_ConfigRead.server.GetExDBIP(), WM_GM_EXDATA_CLIENT_MSG_PROC) == FALSE)
		{
			g_Log.MsgBox("ExDataServer connect fail");
			return FALSE;
		}
	}

	return TRUE;
}

time_t g_tServerStartTime;	// dump 1410F0FD8, base of "UpTime" in the status bar

// S22 IGC.GameServer_R_dump.exe sub_1404026F0: existing single start, after all three login flags.
// Local integration moves the existing reconnect timer to AllServerStart, before first-login failures; map/listen/MuTimer creation remains here and is not duplicated.
BOOL GameServerStart(void)
{
	g_tServerStartTime = time(NULL);

	if (GameMainServerCreate(WM_GM_SERVER_MSG_PROC, WM_GM_CLIENT_MSG_PROC) == FALSE )
	{
		g_Log.MsgBox("GameServer failed to run");
		return FALSE;
	}

	IOCP.CreateGIocp(g_ConfigRead.server.GetGameServerPort());

	g_Log.Add("Server version: %s Compiled at: %s %s", GAMESERVER_VERSION, __DATE__, __TIME__);
	g_Log.Add("Created and developed by IGC-Network: Wizzy, drakelv, Dudas, Supron");

	GspServerStarted();
	SetTimer(ghWnd, WM_LOG_PAINT, 1000, NULL);
	
	g_MuTimer.SetMuTimer();

	GSInfoSendFlag = TRUE;

	LuaPlugin_OnGameServerStart();	// Plugins\LuaAPI onGameServerStart (dump sub_1404028D0)


	return TRUE;
}



//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
//  COMMENTS:
//
//    This function and its usage is only necessary if you want this code
//    to be compatible with Win32 systems prior to the 'RegisterClassEx'
//    function that was added to Windows 95. It is important to call this function
//    so that the application will get 'well formed' small icons associated
//    with it.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
	WNDCLASSEX wcex;

	wcex.cbSize = sizeof(WNDCLASSEX); 

	wcex.style			= CS_HREDRAW | CS_VREDRAW;
	wcex.lpfnWndProc	= (WNDPROC)WndProc;
	wcex.cbClsExtra		= 0;
	wcex.cbWndExtra		= 0;
	wcex.hInstance		= hInstance;
	wcex.hIcon			= LoadIcon(hInstance, (LPCTSTR)IDI_NORMAL_V1);
	wcex.hCursor		= LoadCursor(NULL, IDC_ARROW);
	wcex.hbrBackground	= (HBRUSH)(COLOR_WINDOW+1);
	wcex.lpszMenuName	= (LPCSTR)IDR_MENU;
	wcex.lpszClassName	= szWindowClass;
	wcex.hIconSm		= LoadIcon(wcex.hInstance, (LPCTSTR)IDI_NORMAL_V1);

	return RegisterClassEx(&wcex);
}

//
//   FUNCTION: InitInstance(HANDLE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//
BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{

	HWND hWnd;

	

    hWnd = CreateWindowExA(
        0,
        szWindowClass,
        szTitle,
        WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN,
        CW_USEDEFAULT, 0, 1600, 900,
        NULL, NULL, hInstance, NULL);

	if(hWnd == NULL) return FALSE;
	
	INITCOMMONCONTROLSEX icc;
	icc.dwSize = sizeof(INITCOMMONCONTROLSEX);
	icc.dwICC = ICC_BAR_CLASSES;
	InitCommonControlsEx(&icc);
	
	ghWnd=hWnd;

	HWND StatusBar = CreateWindowExA(0,STATUSCLASSNAME,NULL, WS_CHILD | WS_VISIBLE, 0, 0, 0, 0,ghWnd,(HMENU)130,hInstance,NULL);
	ghStatusBar = StatusBar;

	// dump 1404023A0: 9 parts, widths from 140A75220 + 1785
	int iQueueBarWidths[] = {160, 260, 505, 615, 795, 965, 1135, 1485, 1785};
	SendMessage(StatusBar, SB_SETPARTS, 9, (LPARAM)iQueueBarWidths);

	// never bigger than the screen of the machine it runs on
	RECT rcWork;
	if (SystemParametersInfo(SPI_GETWORKAREA, 0, &rcWork, 0))
	{
		int iWide = min(1600, (int)(rcWork.right - rcWork.left));
		int iHigh = min(900, (int)(rcWork.bottom - rcWork.top));
		SetWindowPos(hWnd, NULL, rcWork.left, rcWork.top, iWide, iHigh, SWP_NOZORDER);
	}

	ShowWindow(hWnd, nCmdShow);
	UpdateWindow(hWnd);

	

	return TRUE;
}

// S22 IGC.GameServer_R_dump.exe sub_140402930 (WndProc, the 5 / 3 / 1 minute close commands): before the close message every user
// slot with Connected > 0 gets FA:A7 (GCSendDisableReconnectSystem 140615C60), so the client does not reconnect
static void CloseMsgDisableReconnect()
{
	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (gObj[n].Connected > PLAYER_EMPTY && gObj[n].Type == OBJ_USER)
		{
			GSProtocol.GCSendDisableReconnectSystem(n);
		}
	}
}

//
//  FUNCTION: WndProc(HWND, unsigned, WORD, LONG)
//
//  PURPOSE:  Processes messages for the main window.
//
//  WM_COMMAND	- process the application menu
//  WM_PAINT	- Paint the main window
//  WM_DESTROY	- post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	INT wmId, wmEvent;
	
	switch (message) 
	{
		case WM_CREATE:
			return 0;
		case WM_SIZE:
			SendMessage(ghStatusBar, WM_SIZE, 0, 0);
			GspRepaint(hWnd, ghStatusBar);
			break;
		case WM_GETMINMAXINFO:
			((MINMAXINFO *)lParam)->ptMinTrackSize.x = 960;
			((MINMAXINFO *)lParam)->ptMinTrackSize.y = 620;
			break;
		case WM_ERASEBKGND:
			if (GspClassic()) return DefWindowProc(hWnd, message, wParam, lParam);
			return 1;	// the whole client area is drawn from the frame buffer
		case WM_PAINT:
			GspOnPaint(hWnd);
			break;
		case WM_LBUTTONDOWN:
			SetFocus(hWnd);
			GspOnClick(hWnd, ghStatusBar, (short)LOWORD(lParam), (short)HIWORD(lParam));
			break;
		case WM_KEYDOWN:
			if (wParam == VK_F2) GspToggleClassic(hWnd);
			break;
		case WM_CTLCOLOREDIT:
			return (LRESULT)GspOnEditColor((HDC)wParam);
		case WM_COMMAND:
			wmId    = wParam & 0xFFFF & 0xFFFF; 
			wmEvent = (wParam >> 16) & 0xFFFF; 
					
			// Parse the menu selections:
			switch (wmId)
			{
				//About
				case IDM_ABOUT:
				   DialogBox(hInst, (LPCTSTR)IDD_ABOUT_BOX, hWnd, (DLGPROC)About);
				   break;
				  // Players
				case ID_DISCONNECT_WITHCLOSE:
					gObjAllLogOut();
					break;
				case ID_DISCONNECT_WITHOUTCLOSE:
					gObjAllDisconnect();
					break;
				case ID_PLAYERS_DISCONNECTOFFTRADER:
					gObjDisconnectOffTraders();
					break;
				case ID_PLAYERS_DISCONNECTOFFLEVEL:
					gObjDisconnectOffLevelers();
					break;
				case ID_PLAYERS_DISCONNECTWITHRECONNECT:	// dump WndProc 140402930 -> 140402BD4: disconnect all players with reconnect
					gObjDisconnectWithReconnect();
					break;
				case ID_PLAYERS_DISCONNECTSELECTEDPLAYER:
					DialogBox(hInst, (LPCTSTR)IDD_DCMENU, hWnd, (DLGPROC)GSDisconnect);
					break;
				case ID_DISCONNECTWITHMESSAGE_5MINUTES:
					if ( gCloseMsg == 0 )
					{
						CloseMsgDisableReconnect();	// dump 140402C57
						gCloseMsgTime = 300;
						gCloseMsg=1;
						TNotice::AllSendServerMsgLang(38);	// dump 140402CB8
					}
					break;
				case ID_DISCONNECTWITHMESSAGE_3MINUTES:
					if ( gCloseMsg == 0 )
					{
						CloseMsgDisableReconnect();	// dump 140402D07
						gCloseMsgTime = 180;
						gCloseMsg=2;
						TNotice::AllSendServerMsgLang(39);	// dump 140402D68
					}
					break;
				case ID_DISCONNECTWITHMESSAGE_1MINUTE:
					if ( gCloseMsg == 0 )
					{
						CloseMsgDisableReconnect();	// dump 140402DB7
						gCloseMsgTime = 60;
						gCloseMsg=3;
						TNotice::AllSendServerMsgLang(40);	// dump 140402E18
					}
					break;
				case ID_EVENTS_RELOADBC:
					ReloadEvent(EVENT_BC);
					break;
				case ID_EVENTS_RELOADDS:
					ReloadEvent(EVENT_DS);
					break;
				case ID_EVENTS_RELOADCC:
					ReloadEvent(EVENT_CC);
					break;
				case ID_EVENTS_RELOADIT:
					ReloadEvent(EVENT_IT);
					break;
				case ID_CASTLESIEGE_RELOAD:
					ReloadEvent(EVENT_CS);
					break;
				case ID_EVENTS_RELOADDEEPEVENT:
					ReloadEvent(EVENT_DEEP);
					break;
				case ID_EVENTS_RELOADCRYWOLF:
					ReloadEvent(EVENT_CW);
					break;
				case ID_KANTURU_RELOAD:
					ReloadEvent(EVENT_KANTURU);
					break;
				case ID_EVENTS_RELOADRAKLION:
					ReloadEvent(EVENT_RAKLION);
					break;
				case ID_EVENTS_RELOADDG:
					ReloadEvent(EVENT_DG);
					break;
				case ID_EVENTS_RELOADIF:
					ReloadEvent(EVENT_IF);
					break;
				case ID_EVENTS_RELOADARCA:
					ReloadEvent(EVENT_ARCA);
					break;
				case ID_EVENTS_RELOADACHERONGUARDIAN:
					ReloadEvent(EVENT_ACHERON);
					break;
				case ID_EVENTS_RELOADLASTMANSTANDING:
					g_LastManStanding.LoadConfig(g_ConfigRead.GetPath("\\Events\\LastManStanding.xml"));
					g_LastManStanding.SpawnRegNPC();
					break;
				case ID_RELOADMAINDATA_ITEMS:
					OpenItemScript(g_ConfigRead.GetPath("\\Items\\ItemList.xml"));
					g_PentagramMixSystem.LoadMixNeedSourceScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\PentagramMixNeedSource.xml"));
					g_PentagramMixSystem.LoadJewelOptionScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\PentagramJewelOptionValue.xml"));
					g_PentagramMixSystem.LoadWingAttributeScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\PentagramWingAttribute.xml"));
					g_PentagramMixSystem.LoadElementalUpgradeScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\ElementalUpgrade.xml"));
					g_PentagramSystem.LoadDropScript(g_ConfigRead.GetPath("\\Items\\Drop\\PentagramItemDropRate.xml"));
					g_PentagramSystem.LoadJewelOutRate(g_ConfigRead.GetPath("\\Items\\Pentagrams\\PentagramJewelOutRate.xml"));
					//g_PentagramSystem.LoadPentagramSetOptionScript(gDirPath.GetNewPath("\\Items\\PentagramSetOption.ini"));
					g_PentagramSystem.LoadPentagramOptionScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\PentagramOption.xml"));
					g_PentagramSystem.LoadErrtelSetOptionScript(g_ConfigRead.GetPath("\\Items\\Pentagrams\\ErrtelSetOption.xml"));
					LoadResetItemList(g_ConfigRead.GetPath("\\Items\\ResetItem.xml"));
					gSetItemOption.LoadOptionInfo(g_ConfigRead.GetPath("\\Items\\Ancient\\ItemSetOption.xml"));
					gSetItemOption.LoadTypeInfo(g_ConfigRead.GetPath("\\Items\\Ancient\\ItemSetType.xml"));
					g_LegendaryItem.Load();
					g_MasteryItem.Load();
					g_SocketOptionSystem.LoadOptionScript(g_ConfigRead.GetPath("\\Items\\Sockets\\SocketOption.xml"));
					g_SocketItemMix.LoadSocketItemUpgrade(g_ConfigRead.GetPath("\\Items\\Sockets\\SocketItem_Upgrade.xml"));
					g_SocketItemMix.LoadSeedSphereUpgrade(g_ConfigRead.GetPath("\\Items\\Sockets\\SeedSphere_Upgrade.xml"));
					g_kJewelOfHarmonySystem.LoadScript(g_ConfigRead.GetPath("\\Items\\Harmony\\HarmonyItem_Option.xml"));
					g_kJewelOfHarmonySystem.LoadScriptOfSmelt(g_ConfigRead.GetPath("\\Items\\Harmony\\HarmonyItem_Smelt.xml"));
					g_kItemSystemFor380.Load380ItemOptionInfo(g_ConfigRead.GetPath("\\Items\\Item380Option.xml"));
					g_ItemAddOption.Load(g_ConfigRead.GetPath("\\Items\\ItemOptionManager.xml"));
					break;
				case ID_RELOADMAINDATA_VIPSETTINGS:
					g_VipSystem.ReadFile((char *)g_ConfigRead.server.GetVipSystemPath());
					break;
				case ID_RELOADMAINDATA_SKILLS:
					MagicDamageC.LogSkillList(g_ConfigRead.GetPath("\\Skills\\SkillList.xml"));
					break;
				case ID_RELOADMAINDATA_WARPS:
					gMoveCommand.Load(g_ConfigRead.GetPath("\\Warps\\MoveReq.xml"));
					gMoveCommand.LoadMoveLevel(g_ConfigRead.GetPath("\\Warps\\MoveLevel.xml"));
					break;
				case ID_RELOADMAINDATA_EVENTBAGS:
					g_BagManager.InitBagManager();
					break;
				case ID_RELOADMAINDATA_EVENTMANAGER:
					g_EventManager.Load(g_ConfigRead.GetPath("\\Events\\InvasionManager.xml"));
					g_EventManager.RegEvent(0, DragonEvent);
					g_EventManager.RegEvent(1, AttackEvent);
					g_EventManager.RegEvent(2, &gEledoradoEvent);
					g_EventManager.RegEvent(3, &g_RingAttackEvent);
					g_EventManager.RegEvent(4, &g_XMasAttackEvent);
					g_EventManager.Init();
					break;
				case ID_RELOADMAINDATA_QUESTS:
					g_QuestInfo.LoadQuestInfo(g_ConfigRead.GetPath("ClassQuest.xml"));
					break;
				case ID_RELOADMAINDATA_MONSTERS:
					GameMonsterAllCloseAndReLoad();
					break;
				case ID_RELOADMAINDATA_ITEMSHOP:
					g_CashShop.CashShopOptioNReload();
					break;
				case ID_RELOADMAINDATA_SHOPS:
					g_ShopMng.LoadShopList(g_ConfigRead.GetPath("ShopList.xml"));
					break;
				case ID_RELOADMISCDATA_LANGUAGE:
					Lang.Init();
					break;
				case ID_RELOADMISCDATA_MAPSERVER:
					g_MapServerManager.LoadData((char *)g_ConfigRead.server.GetMapServerInfoPath());
					break;
				case ID_RELOADMISCDATA_CHECKSUM:
					CheckSumFileLoad(gDirPath.GetNewPath("CheckSum.dat"));
					break;
				case ID_RELOADMISCDATA_ANTISWEAR:
					g_prohibitedSymbols.LoadSymbolFile(g_ConfigRead.GetPath("ProhibitedSymbols.xml"));
					SwearFilter.LoadFile(g_ConfigRead.GetPath("ProhibitedWords.xml"));
					break;
				case ID_RELOADMAINDATA_ITEMDROP:
					g_ItemDropControl.LoadAll();
					break;
				case ID_RELOADMISCDATA_EXPMANAGER:
					g_ExpManager.LoadScript(g_ConfigRead.GetPath("ExpSystem.xml"));
					gStatMng.Init();
					break;
				case ID_RELOADMISCDATA_MAPATTRIBUTE:
					g_MapAttr.LoadFile(g_ConfigRead.GetPath("\\Map\\MapAttribute.xml"));
					break;
				case ID_RELOADMISCDATA_COMMANDS:
					cManager.Init();
					break;
				case ID_RELOADMISCDATA_NEWSSYSTEM:
					g_NewsSystem.LoadFile(g_ConfigRead.GetPath("NewsSystem.xml"));
					break;
				case ID_RELOADMISCDATA_BOTS:
					GameMonsterAllCloseAndReLoad();
					//g_BotSystem.Init();
					//g_Log.AddC(TColor::Blue,  "[GameServer] Please reload Monsters");
					break;
				case ID_DATA_ALLDATARELOAD:
					ReadCommonServerInfo();
					break;
				case ID_RELOADMAINDATA_OFFLEVELLING:
					if(g_ConfigRead.OffLevel == true)
					{
						g_OffLevel.LoadFile(g_ConfigRead.GetPath("\\Plugins\\OffLevelling.xml"));
					}
					else {
						g_Log.AddC(TColor::Red, "Your license does not have Offlevel plugin purchased, please disable Off-Level system");
					}
					break;
				case ID_LICENSE_SHOWINFO:
					break;
				case ID_LICENSE_DELETELICENSE:
					{

					}
					break;
				default:
					return DefWindowProc(hWnd, message, wParam, lParam);
					break;
			}
			break;
		case WM_GM_SERVER_MSG_PROC:
			GMServerMsgProc(wParam, lParam);
			break;
		case WM_GM_CLIENT_MSG_PROC:
			GMClientMsgProc(wParam, lParam);
			break;
		case WM_GM_JOIN_CLIENT_MSG_PROC:
			GMJoinClientMsgProc(wParam, lParam);
			break;
		case WM_GM_DATA_CLIENT_MSG_PROC:
			GMDataClientMsgProc(wParam, lParam);
			break;
		case WM_GM_EXDATA_CLIENT_MSG_PROC:
			ExDataClientMsgProc(wParam, lParam);
			break;
		case WM_TIMER:
			switch ( wParam )
			{
				case WM_LOG_PAINT:
					{
						// double buffer: the background, the log, the viewport and the server info are drawn into a memory DC
						// and copied once; the port filled the whole window white and then drew each part on the window, so
						// it flickered every second (also over the status bar, which is left out of the buffer now)
						RECT rect;
						RECT rectStatus;
						GetClientRect(hWnd, &rect);
						GetWindowRect(ghStatusBar, &rectStatus);

						int iWidth = rect.right - rect.left;
						int iHeight = (rect.bottom - rect.top) - (rectStatus.bottom - rectStatus.top);

						gObjCountTotals();	// server data, needed with any screen (and with the window minimized)

						if ( GspClassic() == false )
						{
							GspPaint(hWnd, ghStatusBar);
						}
						else if ( iWidth > 0 && iHeight > 0 )
						{
							HDC hdc = GetDC(hWnd);
							HDC hMemDC = CreateCompatibleDC(hdc);
							HBITMAP hBitmap = CreateCompatibleBitmap(hdc, iWidth, iHeight);
							HGDIOBJ hOldBitmap = SelectObject(hMemDC, hBitmap);

							FillRect(hMemDC, &rect, (HBRUSH)GetStockObject(WHITE_BRUSH));

							if ( gCurPaintType == 0)
							{
								g_Log.LogTextPaint(hWnd, hMemDC);
							}

							gObjViewportPaint(hWnd, hMemDC);
							g_ServerInfoDisplayer.Run(hWnd, hMemDC);

							BitBlt(hdc, 0, 0, iWidth, iHeight, hMemDC, 0, 0, SRCCOPY);

							SelectObject(hMemDC, hOldBitmap);
							DeleteObject(hBitmap);
							DeleteDC(hMemDC);
							ReleaseDC(hWnd, hdc);
						}

						GJNotifyMaxUserCount();
						UpdateInfoBar(ghStatusBar);
					}
					break;
				case WM_CONNECT_DATASERVER:
					GMJoinServerConnect(g_ConfigRead.server.GetJoinServerIP(), WM_GM_JOIN_CLIENT_MSG_PROC);
					GMDataServerConnect(g_ConfigRead.server.GetDataServerIP(), WM_GM_DATA_CLIENT_MSG_PROC);
					ExDataServerConnect(g_ConfigRead.server.GetExDBIP(), WM_GM_EXDATA_CLIENT_MSG_PROC);
					break;
				case WM_GAMESERVER_START:
					// dump 140402A93..140402AC7: the JoinServer (140D6D7EF), DataServer (140D6D7F9) and ExDataServer (140D6D7FA) logins
					// answered: the server starts (1404026F0) and the timer is killed. The flags are never cleared (a server
					// disconnection only closes its socket), so a reconnection does not start the server again
					// Local correction of S22 WndProc140402A93..140402AC7: login flags may outlive a disconnected peer.
					// Startup requires those authenticated flags and the current sockets; BattleCore has no ExDB socket.
					if (JoinServerConnected == TRUE && DataServerConnected == TRUE && ExDataServerConnected == TRUE &&
						wsJServerCli.GetConnect() == TRUE && wsDataCli.GetConnect() == TRUE &&
						(g_ConfigRead.server.GetServerType() == SERVER_BATTLECORE || wsExDbCli.GetConnect() == TRUE))
					{
						GameServerStart();
						KillTimer(hWnd, WM_GAMESERVER_START);
					}
					break;
			}
			break;
		case WM_CLOSE:
			if ( gObjTotalUser > 0 )
			{
				MessageBox(ghWnd, "Players are already connected to GameServer \nPlease disconnect all players first", "Close", MB_OK|MB_ICONERROR);
			}
			else
			if (MessageBox(ghWnd, "Do you want to close eGameServer?", "Close", MB_YESNO|MB_APPLMODAL) == IDYES)
			{

				DestroyWindow(hWnd);
			}
			break;
		case WM_DESTROY:
			g_MuTimer.SetTimerEnd();

			// Local integration (GS shutdown): the threads that walk gObj end before GameMainFree frees it (C0000005 on close)
			g_MuTimer.DeleteMuTimer();
			g_OffLevel.StopThread();
			g_BonusEvent.StopThread();
			#if(GAMESERVER_UPDATE>=2201)
			g_LuaPlugin.Shutdown();	// Join Lua work/sender before IOCP/gObj teardown.
			#endif
			IOCP.DestroyGIocp();

			GspShutdown();
			GameMainFree();
			IOCP.GiocpDelete();
			PostQuitMessage(0);
			break;
		default:
			return DefWindowProc(hWnd, message, wParam, lParam);
   }
   return 0;
}

// Message handler for about box.
LRESULT CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch (message)
	{
		case WM_INITDIALOG:
				return TRUE;

		case WM_COMMAND:
			if ( ( wParam & 0xFFFF & 0xFFFF ) == IDOK || (wParam & 0xFFFF & 0xFFFF ) == IDCANCEL) 
			{
				EndDialog(hDlg, (wParam& 0xFFFF & 0xFFFF ));
				return TRUE;
			}
			break;
	}
    return FALSE;
}

LRESULT CALLBACK GSDisconnect(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
	switch(message)
	{
		case WM_COMMAND:
		{
			switch (LOWORD(wParam)) 
			{
			case IDC_DCACCOUNT:
				{
					char szAccount[11];
					int sLen = GetDlgItemText(hDlg,IDC_DCTEXT,szAccount,sizeof(szAccount));
					szAccount[10] = 0;

					if(sLen <= 0 || sLen > sizeof(szAccount))
					{
						g_Log.AddC(TColor::Red,  "[GameServer] could not read account name");
					}
					else
					{
						for(int i=g_ConfigRead.server.GetObjectStartUserIndex();i<g_ConfigRead.server.GetObjectMax();i++)
						{
							if(gObjIsAccontConnect(i, szAccount) == TRUE)
							{
								if (gObj[i].m_bOff == true)
								{
									GJSetCharacterInfo(&gObj[i], i, FALSE);
									gObj[i].m_bOff = false;
									gObjDel(i);
								}

								g_Log.AddC(TColor::Blue,  "[GameServer] Account(%s) disconnected",szAccount);

								if(IsDlgButtonChecked(hDlg, IDC_DCBAN) == TRUE)
								{
									GDReqBanUser(i, 1, 1);
								}

								GSProtocol.GCSendDisableReconnect(i);
								//IOCP.CloseClient(i);
								break;
							}
						}
					}
				}
				EndDialog(hDlg, 0);
				break;
			case IDC_DCCHARACTER:
				{
					char szAccount[11];
					int sLen = GetDlgItemText(hDlg,IDC_DCTEXT,szAccount,sizeof(szAccount));
					szAccount[10] = 0;

					if(sLen <= 0 || sLen > sizeof(szAccount))
					{
						g_Log.AddC(TColor::Red,  "[GameServer] could not read character name");
					}
					else
					{
						for(int i=g_ConfigRead.server.GetObjectStartUserIndex();i<g_ConfigRead.server.GetObjectMax();i++)
						{
							if(gObjIsConnectedGP(i, szAccount) == TRUE)
							{
								if (gObj[i].m_bOff == true)
								{
									GJSetCharacterInfo(&gObj[i], i, FALSE);
									gObj[i].m_bOff = false;
									gObjDel(i);
								}

								g_Log.AddC(TColor::Blue,  "[GameServer] Character(%s) disconnected",szAccount);

								if(IsDlgButtonChecked(hDlg, IDC_DCBAN) == TRUE)
								{
									GDReqBanUser(i, 0, 1);
								}

								GSProtocol.GCSendDisableReconnect(i);
								//IOCP.CloseClient(i);
								break;
							}
						}
					}
				}
				EndDialog(hDlg, 0);
				break;
			}
		}
		return true;
		case WM_CLOSE:
		{
			EndDialog(hDlg, 0);
			return true;
		}
	}
	return false;
}

void UpdateInfoBar(HWND hWnd)
{
	HDC hDC;
	hDC = GetDC(hWnd);

	// dump 1404040C0: 9 parts (Players, Login Queue, Monsters, Items, Off-Traders, Off-Levelers, UpTime, 2 license texts)
	char szTempText[85];

	// dump 1406826D0: C = connected users, L = logged users out of the login queue, M = OnlinePlayerCount; the queued ones apart
	int iConnectedUser = 0;
	int iLoggedUser = 0;
	int iLoginQueueUser = 0;

	for (int n = g_ConfigRead.server.GetObjectStartUserIndex(); n < g_ConfigRead.server.GetObjectMax(); n++)
	{
		if (gObj[n].Type != OBJ_USER || gObj[n].Connected == PLAYER_EMPTY)
		{
			continue;
		}

		iConnectedUser++;

		if (gObj[n].Connected >= PLAYER_LOGGED)
		{
			if (gObj[n].m_bInLoginQueue == true)
			{
				iLoginQueueUser++;
			}
			else
			{
				iLoggedUser++;
			}
		}
	}

	wsprintf(szTempText, "Players: (C/L/M) %d/%d/%d", iConnectedUser, iLoggedUser, g_ConfigRead.server.GetObjectMaxOnlineUser());
	SendMessage(ghStatusBar, SB_SETTEXT, 0, (LPARAM)szTempText);

	wsprintf(szTempText, "Login Queue: %d", iLoginQueueUser);
	SendMessage(ghStatusBar, SB_SETTEXT, 1, (LPARAM)szTempText);

	wsprintf(szTempText, "Monsters: (A/L/M) %d/%d/%d", gObjTotalMonster, gMSetBase.m_Count, g_ConfigRead.server.GetObjectMaxMonster());
	SendMessage(ghStatusBar, SB_SETTEXT, 2, (LPARAM)szTempText);

	wsprintf(szTempText, "Items: %d", gItemLoop);
	SendMessage(ghStatusBar, SB_SETTEXT, 3, (LPARAM)szTempText);

	sprintf(szTempText, "Off-Traders %d", gObjGetOffTradeUsercount());
	SendMessage(ghStatusBar, SB_SETTEXT, 4, (LPARAM)szTempText);

	sprintf(szTempText, "Off-Levelers: %d", g_OffLevel.GetOffLevelerCount());
	SendMessage(ghStatusBar, SB_SETTEXT, 5, (LPARAM)szTempText);

	// dump 140404251..1404042B8 + 1404045E0: CTimeSpan(time(0) - start).Format("%D:%H:%M:%S")
	time_t tUpTime = time(NULL) - g_tServerStartTime;

	sprintf(szTempText, "UpTime: %I64d:%02d:%02d:%02d", (__int64)(tUpTime / 86400), (int)((tUpTime / 3600) % 24), (int)((tUpTime / 60) % 60), (int)(tUpTime % 60));
	SendMessage(ghStatusBar, SB_SETTEXT, 6, (LPARAM)szTempText);

	// dump 1402B25B0 / 1402B2740: license texts built by virtualized code
	// the port shows the license type and expiry texts present in the dump image (1409F3638, 1409F3730)
	SendMessage(ghStatusBar, SB_SETTEXT, 7, (LPARAM)"IGC Premium Plus");
	SendMessage(ghStatusBar, SB_SETTEXT, 8, (LPARAM)"Permanent License");

	ReleaseDC(hWnd, hDC);

}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

