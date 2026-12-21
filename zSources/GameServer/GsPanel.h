//////////////////////////////////////////////////////////////////////
// GsPanel.h - GameServer main window (one EXE, the screen follows the server type of GameServer.ini)
//
// GsPanelDraw.cpp  only Win32 / GDI: layout, drawing, log view, mouse. No server headers.
// GsPanelData.cpp  reads the server state (read only) once per second and runs the buttons.
#ifndef GSPANEL_H
#define GSPANEL_H

#include <windows.h>

enum GspKind { GSP_NORMAL = 0, GSP_OK, GSP_WARN, GSP_BAD, GSP_DIM, GSP_NOW };

enum GspAction
{
	GSPA_NONE = 0,
	GSPA_COMMAND,		// param: menu command id (WM_COMMAND)
	GSPA_TAB,			// param: log filter
	GSPA_SELECT_EVENT,	// param: event row
	GSPA_RELOAD_EVENT,	// reload the selected event
	GSPA_OPEN_FILE,		// param: config row
	GSPA_OPEN_EVENT,	// start the selected event now
	GSPA_SELECT_INVASION,	// param: invasion row
	GSPA_OPEN_INVASION,	// start the selected invasion now
	GSPA_SEND_NOTICE,
	GSPA_THEME,
	GSPA_SHOW_ERROR,	// param: error row
	GSPA_CLASSIC
};

#define GSP_ROWS 32

struct GspRow
{
	wchar_t c1[48];
	wchar_t c2[48];
	wchar_t c3[24];
	int kind;		// GspKind
	int cmd;		// menu command id used by the row, 0 = none
	int value;		// percent for HP bars, -1 = no bar
	long long sec;	// countdown in seconds, -1 = none
};

struct GspTable
{
	int n;
	GspRow r[GSP_ROWS];
};

struct GspData
{
	int ready;			// 0 while the server is still loading
	int siege;			// 1 = Castle Siege server

	wchar_t brand[64];
	wchar_t sub[96];

	int players, maxPlayers, queue, offLevel, offTrade, monsters, maxMonsters, items, memMB;
	long long upSec;
	int js, ds, exds, logging;

	wchar_t owner[32];
	wchar_t csPhase[48];
	wchar_t csWhen[96];
	int csStep;			// 0..5 of the phase strip, -1 unknown
	long long csSec;	// to the war, -1 unknown

	GspTable events;	// c1 name, c2 state, sec next opening
	GspTable invasions;	// c1 name, sec next
	GspTable bosses;	// c1 name, c2 where, value HP %, c3 state
	GspTable exp;		// c1 name, c3 value
	GspTable config;	// c1 label, c2 file (relative to IGCData), cmd reload
	GspTable phases;	// siege: c1 phase, c2 start, c3 state
	GspTable npc;		// siege: gates and statues, value HP %
	GspTable guilds;	// siege: c1 guild, c2 side
	GspTable info;		// siege: c1 name, c2 value
};

// ---- GsPanelDraw.cpp ----
void GspDraw(HDC hDC, int iWidth, int iHeight, const GspData & d);
int  GspHitTest(int x, int y, int & iParam);			// GspAction of the last drawn frame
bool GspGetNoticeRect(RECT & rc);						// where the notice edit box goes, false = hidden
bool GspErrorText(int iRow, wchar_t * out, int cap);
void GspSetTab(int iTab);
void GspSelectEvent(const wchar_t * szName);
const wchar_t * GspSelectedEvent();
void GspSelectInvasion(const wchar_t * szName);
const wchar_t * GspSelectedInvasion();
void GspToggleTheme();
COLORREF GspEditBack();
COLORREF GspEditText();
void GspLogAdd(COLORREF color, const char * szLine);	// any thread; szLine starts with "[hh:mm:ss] "
void GspChatAdd(const char * szLine);					// any thread

// ---- GsPanelData.cpp ----
void GspServerStarted();
void GspPaint(HWND hWnd, HWND hStatusBar);				// collect, draw, blit (timer, once per second)
void GspRepaint(HWND hWnd, HWND hStatusBar);			// draw again with the data of the last tick
void GspOnPaint(HWND hWnd);								// WM_PAINT: blit the cached frame
void GspOnClick(HWND hWnd, HWND hStatusBar, int x, int y);
bool GspClassic();										// true = old screen
void GspToggleClassic(HWND hWnd);
HBRUSH GspOnEditColor(HDC hDC);
void GspShutdown();

#endif
