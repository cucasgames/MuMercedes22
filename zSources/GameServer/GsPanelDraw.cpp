//////////////////////////////////////////////////////////////////////
// GsPanelDraw.cpp - drawing only (no precompiled header, no server headers)
#define _CRT_SECURE_NO_WARNINGS
#include "GsPanel.h"
#include <stdio.h>
#include <string.h>
#include <wchar.h>

namespace
{
	struct Palette
	{
		COLORREF chrome, face, grid, alt, line, hair, ink, dim, head, headink, sel, ok, warn, bad;
	};

	const Palette DARK = { RGB(42,45,50), RGB(33,36,41), RGB(23,25,28), RGB(28,31,35), RGB(65,70,78), RGB(43,47,53),
		RGB(228,230,233), RGB(154,161,171), RGB(51,55,62), RGB(241,242,243), RGB(44,68,102), RGB(92,203,122), RGB(224,168,74), RGB(255,107,107) };
	const Palette LIGHT = { RGB(214,217,222), RGB(236,238,241), RGB(255,255,255), RGB(243,245,248), RGB(169,176,186), RGB(221,225,230),
		RGB(21,24,29), RGB(90,98,112), RGB(31,49,73), RGB(255,255,255), RGB(207,224,247), RGB(20,112,47), RGB(138,83,0), RGB(179,22,27) };

	const COLORREF BAND = RGB(23,25,29), GOLD = RGB(227,178,60), LOGBG = RGB(12,13,15), LOGINK = RGB(217,217,214), BRAND = RGB(226,240,99);

	Palette P = DARK;
	bool g_bDark = true;

	// ---------------------------------------------------------------- fonts (created once)
	HFONT F, FB, FMONO, FBIG, FTITLE, FSMALL;

	HFONT MakeFont(int h, int w, const wchar_t * face)
	{
		return CreateFontW(-h, 0, 0, 0, w, FALSE, FALSE, FALSE, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS, CLEARTYPE_QUALITY, DEFAULT_PITCH, face);
	}

	void Fonts()
	{
		if (F != NULL) return;
		F = MakeFont(12, FW_NORMAL, L"Segoe UI");
		FB = MakeFont(12, FW_SEMIBOLD, L"Segoe UI");
		FSMALL = MakeFont(11, FW_NORMAL, L"Segoe UI");
		FMONO = MakeFont(12, FW_NORMAL, L"Consolas");
		FBIG = MakeFont(21, FW_NORMAL, L"Consolas");
		FTITLE = MakeFont(21, FW_SEMIBOLD, L"Tahoma");
	}

	// ---------------------------------------------------------------- primitives
	HDC DC;

	void Fill(int x, int y, int w, int h, COLORREF c)
	{
		if (w <= 0 || h <= 0) return;
		RECT r = { x, y, x + w, y + h };
		SetDCBrushColor(DC, c);
		FillRect(DC, &r, (HBRUSH)GetStockObject(DC_BRUSH));
	}

	void Frame(int x, int y, int w, int h, COLORREF c)
	{
		Fill(x, y, w, 1, c); Fill(x, y + h - 1, w, 1, c); Fill(x, y, 1, h, c); Fill(x + w - 1, y, 1, h, c);
	}

	void Text(int x, int y, int w, int h, const wchar_t * s, COLORREF c, HFONT f, UINT align = DT_LEFT)
	{
		if (w <= 4 || s[0] == 0) return;
		RECT r = { x, y, x + w, y + h };
		SelectObject(DC, f);
		SetTextColor(DC, c);
		DrawTextW(DC, s, -1, &r, align | DT_SINGLELINE | DT_VCENTER | DT_NOPREFIX | DT_END_ELLIPSIS);
	}

	int Width(const wchar_t * s, HFONT f)
	{
		SIZE sz = { 0, 0 };
		SelectObject(DC, f);
		GetTextExtentPoint32W(DC, s, (int)wcslen(s), &sz);
		return sz.cx;
	}

	COLORREF KindColor(int kind)
	{
		switch (kind)
		{
		case GSP_OK: return P.ok;
		case GSP_WARN: return P.warn;
		case GSP_BAD: return P.bad;
		case GSP_DIM: return P.dim;
		}
		return P.ink;
	}

	void TimeLeft(long long s, wchar_t * out, int cap)
	{
		if (s < 0) { wcscpy_s(out, cap, L"—"); return; }
		long long d = s / 86400, h = (s % 86400) / 3600, m = (s % 3600) / 60;
		if (d > 0) swprintf_s(out, cap, L"%lldd %02lld:%02lld", d, h, m);
		else if (h > 0) swprintf_s(out, cap, L"%lld:%02lld:%02lld", h, m, s % 60);
		else swprintf_s(out, cap, L"%02lld:%02lld", m, s % 60);
	}

	void Thousands(int v, wchar_t * out, int cap)
	{
		if (v >= 1000000) swprintf_s(out, cap, L"%d.%03d.%03d", v / 1000000, (v / 1000) % 1000, v % 1000);
		else if (v >= 1000) swprintf_s(out, cap, L"%d.%03d", v / 1000, v % 1000);
		else swprintf_s(out, cap, L"%d", v);
	}

	// ---------------------------------------------------------------- clickable areas of the current frame
	struct Hot { RECT r; int action; int param; };
	Hot g_Hot[128];
	int g_nHot;

	void AddHot(int x, int y, int w, int h, int action, int param)
	{
		if (g_nHot >= 128) return;
		Hot & a = g_Hot[g_nHot++];
		SetRect(&a.r, x, y, x + w, y + h);
		a.action = action;
		a.param = param;
	}

	int Button(int x, int y, const wchar_t * label, int action, int param, COLORREF ink = CLR_INVALID)
	{
		int w = Width(label, F) + 18;
		Fill(x, y, w, 20, P.face);
		Frame(x, y, w, 20, P.line);
		Text(x, y, w, 20, label, ink == CLR_INVALID ? P.ink : ink, F, DT_CENTER);
		AddHot(x, y, w, 20, action, param);
		return w + 4;
	}

	// pane with header; returns the y of the content
	int Pane(int x, int y, int w, int h, const wchar_t * title, const wchar_t * note = L"")
	{
		Fill(x, y, w, h, P.grid);
		Fill(x, y, w, 21, P.head);
		Frame(x, y, w, h, P.line);
		Text(x + 8, y, w - 16, 21, title, P.headink, FB);
		int used = Width(title, FB) + 28;
		Text(x + used, y, w - used - 8, 21, note, RGB(185,193,205), FSMALL, DT_RIGHT);
		return y + 21;
	}

	// ---------------------------------------------------------------- log
	#define LOG_MAX 600
	#define LOG_LEN 220
	enum { CAT_OTHER = 0, CAT_EVENT, CAT_PLAYER, CAT_ERROR };

	struct LogLine { wchar_t time[10]; wchar_t text[LOG_LEN]; unsigned key; COLORREF color; int cat; int count; };
	struct ErrorGroup { unsigned key; wchar_t text[120]; wchar_t time[10]; int count; };

	SRWLOCK g_LogLock = SRWLOCK_INIT;	// static init: the log is used before any window exists
	LogLine g_Log[LOG_MAX];
	int g_nLog;
	ErrorGroup g_Err[20];
	int g_nErr;
	int g_nErrTotal;
	wchar_t g_Chat[60][160];
	int g_nChat;
	int g_iTab;
	wchar_t g_szSelEvent[48];
	wchar_t g_szSelInvasion[48];
	RECT g_rcNotice;
	bool g_bNotice;

	// lines that arrive again and again with other numbers: kept once, with a counter
	const char * const PERIODIC[] = { "[Crywolf Sync]", "[KUNDUN][Status Log]", "[LORDSILVESTER][Status Log]", "[EventMapPointIntegration]",
		"[EventMap_Intgrtn]", "RUN ProcState_", "LEFT : SEC", "[CastleSiege] LEFT-TIME", "[CastleDeep Event]", " [CastleDeep Event]", "[ArcaBattle] ArcaBattle Proc State" };

	unsigned Hash(const char * s, bool skipDigits)
	{
		unsigned h = 2166136261u;
		for (; *s; s++)
		{
			if (skipDigits && *s >= '0' && *s <= '9') continue;
			h = (h ^ (unsigned char)*s) * 16777619u;
		}
		return h;
	}

	bool Has(const char * s, const char * word) { return strstr(s, word) != NULL; }

	int Category(const char * s)
	{
		// by what the line says, not by its colour: the server prints "file is Loaded" in red
		if (!Has(s, "file is Loaded") && (Has(s, "ERROR") || Has(s, "rror]") || Has(s, "rror ") || Has(s, "rror:") || Has(s, "[MsgBox]") ||
			Has(s, "annot ") || Has(s, "nvalid") || Has(s, "Fail - ") || Has(s, "ailed to"))) return CAT_ERROR;
		if (Has(s, "[Blood") || Has(s, "[Devil") || Has(s, "Chaos Castle") || Has(s, "Kanturu") || Has(s, "rywolf") || Has(s, "Castle") ||
			Has(s, "[ArcaBattle]") || Has(s, "nvasion") || Has(s, "Raklion") || Has(s, "Illusion") || Has(s, "Event") || Has(s, "KUNDUN")) return CAT_EVENT;
		if (Has(s, "onnected") || Has(s, "Account") || Has(s, "Character") || Has(s, "[Guild") || Has(s, "[Quest") || Has(s, "Teleport") ||
			Has(s, "[Trade") || Has(s, "Chaos Mix") || Has(s, "Logout") || Has(s, "Login")) return CAT_PLAYER;
		return CAT_OTHER;
	}

	// readable on the black log
	COLORREF LogColor(COLORREF c, int cat)
	{
		int r = GetRValue(c), g = GetGValue(c), b = GetBValue(c);
		if (cat == CAT_ERROR) return RGB(255,122,122);
		if (b > 150 && r < 100 && g < 100) return RGB(142,147,255);		// blue
		if (g > 90 && r < 100 && b < 100) return RGB(111,224,143);		// green
		if (r > 200 && g < 80 && b < 80) return RGB(255,122,122);		// red
		if (r * 3 + g * 6 + b < 700) return RGB(196,150,230);			// dark colors (purple, brown, black)
		if (r > 225 && g > 225 && b > 225) return LOGINK;
		return c;
	}

	void DrawLog(int x, int y, int w, int h)
	{
		Fill(x, y, w, h, LOGBG);
		int rows = (h - 6) / 18;
		if (rows <= 0) return;

		AcquireSRWLockShared(&g_LogLock);
		int row = y + h - 3 - 18;
		int timeW = Width(L"00:00:00", FMONO) + 10;

		for (int i = g_nLog - 1; i >= 0 && rows > 0; i--)
		{
			const LogLine & l = g_Log[i];
			if ((g_iTab == 1 && l.cat != CAT_EVENT) || (g_iTab == 2 && l.cat != CAT_PLAYER) || (g_iTab == 3 && l.cat != CAT_ERROR)) continue;

			int tag = 0;
			wchar_t rep[24] = L"";
			if (l.count > 1)
			{
				swprintf_s(rep, L"repetiu %d×", l.count);
				tag = Width(rep, FMONO) + 12;
			}

			Text(x + 8, row, timeW, 18, l.time, RGB(125,130,138), FMONO);
			int room = w - 16 - timeW - tag - 8;
			Text(x + 8 + timeW, row, room, 18, l.text, LogColor(l.color, l.cat), FMONO);
			if (tag)
			{
				int tx = Width(l.text, FMONO);
				if (tx > room) tx = room;
				tx += x + 8 + timeW + 8;
				Fill(tx, row + 1, tag, 16, RGB(42,45,85));
				Text(tx, row, tag, 18, rep, RGB(207,210,255), FMONO, DT_CENTER);
			}
			row -= 18;
			rows--;
		}
		ReleaseSRWLockShared(&g_LogLock);
	}

	// ---------------------------------------------------------------- tables
	void HeadRow(int x, int y, int w, const wchar_t * a, int wa, const wchar_t * b, const wchar_t * c, int wc)
	{
		Fill(x + 1, y, w - 2, 19, P.face);
		Fill(x + 1, y + 19, w - 2, 1, P.line);
		Text(x + 8, y, wa, 19, a, P.dim, F);
		Text(x + 8 + wa, y, w - 16 - wa - wc, 19, b, P.dim, F);
		Text(x + w - 8 - wc, y, wc, 19, c, P.dim, F, DT_RIGHT);
	}

	// columns: name (wa) | text | right (wc). countdown = third column shows the time left
	int Rows(int x, int y, int w, int yMax, const GspTable & t, int wa, int wc, bool countdown, int selected = -1, int action = GSPA_NONE)
	{
		for (int i = 0; i < t.n && y + 20 <= yMax; i++, y += 20)
		{
			const GspRow & r = t.r[i];
			Fill(x + 1, y, w - 2, 20, i == selected ? P.sel : (i & 1) ? P.alt : P.grid);
			Fill(x + 1, y + 19, w - 2, 1, P.hair);
			Text(x + 8, y, wa - 6, 20, r.c1, r.kind == GSP_DIM ? P.dim : P.ink, F);

			wchar_t right[24];
			if (countdown) TimeLeft(r.sec, right, 24); else wcscpy_s(right, r.c3);

			if (r.value >= 0)
			{
				int bw = w - 16 - wa - wc - 6;
				if (bw > 10)
				{
					Fill(x + 8 + wa, y + 6, bw, 8, P.hair);
					Fill(x + 8 + wa, y + 6, bw * (r.value > 100 ? 100 : r.value) / 100, 8, P.bad);
					Frame(x + 8 + wa, y + 6, bw, 8, P.line);
				}
			}
			else Text(x + 8 + wa, y, w - 16 - wa - wc, 20, r.c2, KindColor(r.kind), F);

			Text(x + w - 8 - wc, y, wc, 20, right, (countdown && r.sec < 0) || r.kind == GSP_DIM ? P.dim : P.ink, F, DT_RIGHT);
			if (action != GSPA_NONE) AddHot(x, y, w, 20, action, i);
		}
		return y;
	}

	// ---------------------------------------------------------------- blocks
	void Band(int w, const GspData & d)
	{
		Fill(0, 0, w, 58, BAND);
		Fill(0, 58, w, 3, GOLD);
		int x = w < 1300 ? 290 : 330;
		Text(14, 7, x - 20, 26, d.brand[0] ? d.brand : L"IGC SERVER", BRAND, FTITLE);
		Text(14, 33, x - 20, 18, d.sub, RGB(170,176,185), F);
		Fill(x, 0, 1, 58, RGB(56,60,67));

		int right = w - 250;
		wchar_t a[24], b[24], v[64];

		struct Item { const wchar_t * label; wchar_t value[48]; } it[8];
		int n = 0;
		auto add = [&](const wchar_t * label, const wchar_t * value) { it[n].label = label; wcscpy_s(it[n].value, value); n++; };

		swprintf_s(v, L"%d / %d", d.players, d.maxPlayers); add(L"Players", v);
		Thousands(d.monsters, a, 24); Thousands(d.maxMonsters, b, 24); swprintf_s(v, L"%s / %s", a, b); add(L"Monsters", v);
		swprintf_s(v, L"%d", d.offLevel); add(L"Off-Level", v);
		swprintf_s(v, L"%d", d.offTrade); add(L"Off-Trade", v);
		swprintf_s(v, L"%d", d.queue); add(L"Fila de login", v);
		Thousands(d.items, a, 24); add(L"Itens no chão", a);
		long long s = d.upSec;
		swprintf_s(v, L"%lldd %02lld:%02lld:%02lld", s / 86400, (s % 86400) / 3600, (s % 3600) / 60, s % 60); add(L"Tempo ligado", v);
		swprintf_s(v, L"%d MB", d.memMB); add(L"Memória", v);

		for (int i = 0; i < n; i++)
		{
			int cw = Width(it[i].value, FBIG);
			int lw = Width(it[i].label, FSMALL);
			if (lw > cw) cw = lw;
			cw += 26;
			if (x + cw > right) break;
			Text(x + 13, 8, cw - 20, 16, it[i].label, RGB(154,161,171), FSMALL);
			Text(x + 13, 26, cw - 16, 24, it[i].value, RGB(255,255,255), FBIG);
			x += cw;
			Fill(x, 0, 1, 58, RGB(56,60,67));
		}

		struct Led { const wchar_t * name; int on; } led[4] = { { L"JoinServer", d.js }, { L"DataServer", d.ds }, { L"ExDataServer", d.exds }, { L"Gravando log", d.logging } };
		for (int i = 0; i < 4; i++)
		{
			int lx = w - 238 + (i % 2) * 116;
			int ly = 9 + (i / 2) * 20;
			Fill(lx, ly + 5, 9, 9, led[i].on ? RGB(67,209,106) : RGB(255,60,60));
			Text(lx + 15, ly, 100, 19, led[i].name, led[i].on ? RGB(255,255,255) : RGB(255,122,122), F);
		}
	}

	const wchar_t * const STEPS[6] = { L"Registro", L"Marcas", L"Aviso", L"Preparo", L"Cerco", L"Fim" };

	int SiegeStrip(int x, int y, int w, const GspData & d)
	{
		int h = d.siege ? 112 : 96;
		int c = Pane(x, y, w, h, L"Castle Siege", d.siege ? L"este servidor comanda o cerco" : L"resumo: o cerco roda no GameServer Siege");

		Text(x + 10, c + 4, 180, 16, L"Dono do castelo", P.dim, F);
		Text(x + 10, c + 20, 180, 28, d.owner[0] ? d.owner : L"ninguém", d.owner[0] ? P.ink : P.dim, FBIG);

		if (d.siege)
		{
			int mx = x + 200, mw = w - 200 - 160;
			Text(mx, c + 4, mw, 16, L"Fase atual", P.dim, F);
			Text(mx, c + 20, mw, 24, d.csPhase, P.ink, FBIG);
			int sw = mw / 6;
			for (int i = 0; i < 6 && sw > 20; i++)
			{
				Fill(mx + i * sw, c + 48, sw - 1, 20, i == d.csStep ? GOLD : P.face);
				Text(mx + i * sw, c + 48, sw - 1, 20, STEPS[i], i == d.csStep ? RGB(21,24,29) : (i < d.csStep ? P.dim : P.ink), i == d.csStep ? FB : F, DT_CENTER);
			}
			Text(mx, c + 70, mw, 18, d.csWhen, P.dim, F);

			wchar_t left[24];
			TimeLeft(d.csSec, left, 24);
			Text(x + w - 150, c + 4, 140, 16, L"Falta para a guerra", P.dim, F);
			Text(x + w - 150, c + 20, 140, 28, left, P.ink, FBIG);
			Button(x + w - 150, c + 60, L"Recarregar CS", GSPA_COMMAND, d.phases.n ? d.phases.r[0].cmd : 0);
		}
		else
		{
			Text(x + 200, c + 4, w - 210, 16, L"Situação recebida", P.dim, F);
			Text(x + 200, c + 20, w - 210, 24, d.csPhase, P.ink, FBIG);
			Text(x + 200, c + 46, w - 210, 18, L"Datas, portões e guilds aparecem na janela do Siege.", P.dim, F);
		}
		return y + h + 4;
	}

	void LogPane(int x, int y, int w, int h)
	{
		static const wchar_t * TABS[4] = { L"Tudo", L"Eventos", L"Jogadores", L"Erros" };
		Fill(x, y, w, h, P.face);
		int tx = x + 4;

		for (int i = 0; i < 4; i++)
		{
			wchar_t label[32];
			if (i == 3 && g_nErrTotal > 0) swprintf_s(label, L"Erros (%d)", g_nErrTotal);
			else wcscpy_s(label, TABS[i]);
			int tw = Width(label, F) + 28;
			Fill(tx, y + 3, tw, 22, i == g_iTab ? LOGBG : P.chrome);
			Frame(tx, y + 3, tw, 22, i == g_iTab ? LOGBG : P.line);
			Text(tx, y + 3, tw, 22, label, i == g_iTab ? RGB(255,255,255) : P.ink, F, DT_CENTER);
			AddHot(tx, y + 3, tw, 22, GSPA_TAB, i);
			tx += tw + 2;
		}

		DrawLog(x, y + 25, w, h - 25);
		Frame(x, y, w, h, P.line);
	}

	void ChatPane(int x, int y, int w, int h)
	{
		int c = Pane(x, y, w, h, L"Chat do jogo", L"o que os jogadores escrevem");
		int logH = h - 21 - 28;
		Fill(x + 1, c, w - 2, logH, LOGBG);

		AcquireSRWLockShared(&g_LogLock);
		int rows = (logH - 4) / 18;
		int row = c + logH - 2 - 18;
		for (int i = g_nChat - 1; i >= 0 && rows > 0; i--, rows--, row -= 18)
		{
			Text(x + 8, row, w - 16, 18, g_Chat[i], LOGINK, FMONO);
		}
		ReleaseSRWLockShared(&g_LogLock);

		int by = y + h - 27;
		Fill(x + 1, by - 1, w - 2, 27, P.face);
		int bw = Width(L"Enviar aviso", F) + 18;
		SetRect(&g_rcNotice, x + 5, by + 3, x + w - bw - 10, by + 22);
		g_bNotice = true;
		Fill(g_rcNotice.left - 1, g_rcNotice.top - 1, g_rcNotice.right - g_rcNotice.left + 2, g_rcNotice.bottom - g_rcNotice.top + 2, P.line);
		Button(x + w - bw - 5, by + 2, L"Enviar aviso", GSPA_SEND_NOTICE, 0);
	}

	void ErrorPane(int x, int y, int w, int h)
	{
		int c = Pane(x, y, w, h, L"Erros", L"clique para ler inteiro");
		HeadRow(x, c, w, L"Hora", 62, L"Mensagem", L"Vezes", 44);
		int row = c + 20;

		AcquireSRWLockShared(&g_LogLock);
		if (g_nErr == 0) Text(x + 8, row + 2, w - 16, 20, L"Nenhum erro desde que ligou.", P.ok, F);

		for (int i = g_nErr - 1; i >= 0 && row + 20 <= y + h - 2; i--, row += 20)
		{
			wchar_t n[16];
			swprintf_s(n, L"%d", g_Err[i].count);
			Fill(x + 1, row, w - 2, 20, ((g_nErr - 1 - i) & 1) ? P.alt : P.grid);
			Fill(x + 1, row + 19, w - 2, 1, P.hair);
			Text(x + 8, row, 58, 20, g_Err[i].time, P.dim, F);
			const wchar_t * msg = g_Err[i].text;
			wchar_t shortText[120];
			const wchar_t * cut = wcsstr(msg, L"..\\IGCData\\");
			size_t cutLen = 11;
			if (cut == NULL) { cut = wcsstr(msg, L"..\\Data\\"); cutLen = 8; }
			if (cut != NULL)
			{
				const wchar_t * rest = cut + cutLen;
				while (*rest == L'\\') rest++;
				swprintf_s(shortText, L"%.*s%.60s", (int)(cut - msg < 50 ? cut - msg : 50), msg, rest);
				msg = shortText;
			}
			Text(x + 70, row, w - 122, 20, msg, P.bad, F);
			AddHot(x, row, w, 20, GSPA_SHOW_ERROR, i);
			Text(x + w - 52, row, 44, 20, n, P.ink, F, DT_RIGHT);
		}
		ReleaseSRWLockShared(&g_LogLock);
	}

	void ConfigPane(int x, int y, int w, int h, const GspData & d)
	{
		int c = Pane(x, y, w, h, L"Configurações", L"abrir o arquivo e recarregar");
		int openW = Width(L"Abrir", F) + 22;
		int reW = Width(L"Recarregar", F) + 22;

		for (int i = 0; i < d.config.n && c + 24 <= y + h - 1; i++, c += 24)
		{
			Fill(x + 1, c, w - 2, 24, (i & 1) ? P.alt : P.grid);
			Fill(x + 1, c + 23, w - 2, 1, P.hair);
			Text(x + 8, c, w - openW - reW - 16, 24, d.config.r[i].c1, P.ink, F);
			Button(x + w - openW - reW - 4, c + 2, L"Abrir", GSPA_OPEN_FILE, i);
			Button(x + w - reW - 2, c + 2, L"Recarregar", GSPA_COMMAND, d.config.r[i].cmd);
		}
	}

	void SimplePane(int x, int y, int w, int h, const wchar_t * title, const wchar_t * note, const GspTable & t, int wa, int wc, const wchar_t * empty)
	{
		int c = Pane(x, y, w, h, title, note);
		if (t.n == 0) Text(x + 8, c + 2, w - 16, 20, empty, P.dim, F);
		else Rows(x, c, w, y + h - 1, t, wa, wc, false);
	}

	void Toolbar(int w, int y)
	{
		Fill(0, y, w, 24, P.face);
		Fill(0, y + 23, w, 1, P.line);
		int x = w - 8 - (Width(L"Tela antiga (F2)", F) + 18);
		Button(x, y + 2, L"Tela antiga (F2)", GSPA_CLASSIC, 0);
		x -= Width(g_bDark ? L"Tema claro" : L"Tema escuro", F) + 22;
		Button(x, y + 2, g_bDark ? L"Tema claro" : L"Tema escuro", GSPA_THEME, 0);
	}
}

// ---------------------------------------------------------------------------- public

void GspDraw(HDC hDC, int width, int height, const GspData & d)
{
	Fonts();
	DC = hDC;
	g_nHot = 0;
	g_bNotice = false;
	SetBkMode(DC, TRANSPARENT);
	HGDIOBJ oldFont = SelectObject(DC, F);

	Fill(0, 0, width, height, P.chrome);
	Band(width, d);
	Toolbar(width, 61);

	const int top = 89, gap = 4;
	int h = height - top - gap;
	if (h < 120) h = 120;

	int wl = width * 24 / 100; if (wl > 390) wl = 390; if (wl < 270) wl = 270;
	int wr = width * 26 / 100; if (wr > 410) wr = 410; if (wr < 290) wr = 290;
	if (width < 1100) wr = 0;
	int xc = gap + wl + gap;
	int wc = width - xc - gap - (wr ? wr + gap : 0);
	int xr = width - gap - wr;

	// ---- left column
	int y = top;
	if (!d.siege)
	{
		int eh = 21 + 20 + d.events.n * 20 + 28;
		if (eh > h * 70 / 100) eh = h * 70 / 100;
		int c = Pane(gap, y, wl, eh, L"Eventos", L"clique na linha");
		HeadRow(gap, c, wl, L"Evento", 128, L"Situação", L"Começa em", 76);
		int sel = -1;
		for (int i = 0; i < d.events.n; i++) if (wcscmp(d.events.r[i].c1, g_szSelEvent) == 0) sel = i;
		Rows(gap, c + 20, wl, y + eh - 28, d.events, 128, 76, true, sel, GSPA_SELECT_EVENT);
		Fill(gap + 1, y + eh - 27, wl - 2, 26, P.face);
		int bx = gap + 5;
		bx += Button(bx, y + eh - 24, L"Abrir agora", GSPA_OPEN_EVENT, 0, P.ok);
		Button(bx, y + eh - 24, L"Recarregar este evento", GSPA_RELOAD_EVENT, 0);
		y += eh + gap;

		int rest = top + h - y;
		int ih = 21 + 20 + d.invasions.n * 20 + 28;
		if (ih > rest) ih = rest;
		if (ih > 45)
		{
			c = Pane(gap, y, wl, ih, L"Invasões", L"Events\\InvasionManager.xml");
			HeadRow(gap, c, wl, L"Invasão", 190, L"", L"Próxima", 76);
			int isel = -1;
			for (int i = 0; i < d.invasions.n; i++) if (wcscmp(d.invasions.r[i].c1, g_szSelInvasion) == 0) isel = i;
			Rows(gap, c + 20, wl, y + ih - 28, d.invasions, 190, 76, false, isel, GSPA_SELECT_INVASION);
			Fill(gap + 1, y + ih - 27, wl - 2, 26, P.face);
			Button(gap + 5, y + ih - 24, L"Soltar agora", GSPA_OPEN_INVASION, 0, P.ok);
			y += ih + gap;
		}

		int bossH = 21 + (d.bosses.n ? d.bosses.n : 1) * 20 + 2;
		if (top + h - y >= bossH)
		{
			SimplePane(gap, y, wl, bossH, L"Chefes no mapa", L"", d.bosses, 108, 74, L"Nenhum chefe neste servidor.");
			y += bossH + gap;
		}
	}
	else
	{
		int ph = 21 + 20 + d.phases.n * 20 + 2;
		if (ph > h * 60 / 100) ph = h * 60 / 100;
		int c = Pane(gap, y, wl, ph, L"Calendário do cerco", L"Events\\CastleSiege.xml");
		HeadRow(gap, c, wl, L"Fase", 162, L"Começa", L"", 46);
		Rows(gap, c + 20, wl, y + ph - 1, d.phases, 162, 46, false);
		y += ph + gap;

		int rest = top + h - y;
		int ih = 21 + d.info.n * 20 + 2;
		if (ih > rest) ih = rest;
		SimplePane(gap, y, wl, ih, L"Crywolf, Castle Deep e impostos", L"", d.info, 150, 10, L"");
		y += ih + gap;
		if (top + h - y > 60)
		{
			c = Pane(gap, y, wl, top + h - y, L"Eventos deste servidor");
			Rows(gap, c, wl, top + h - 1, d.events, 128, 76, true);
		}
	}

	// ---- center
	y = SiegeStrip(xc, top, wc, d);
	if (d.siege && h > 460)
	{
		int gh = 21 + 20 + 5 * 20 + 2;
		int c = Pane(xc, y, wc, gh, L"Guilds na guerra", L"aparecem quando o servidor escolhe as atacantes");
		HeadRow(xc, c, wc, L"Guild", 220, L"Lado", L"", 40);
		if (d.guilds.n == 0) Text(xc + 8, c + 22, wc - 16, 20, L"Ainda não definidas neste ciclo.", P.dim, F);
		else Rows(xc, c + 20, wc, y + gh - 1, d.guilds, 220, 40, false);
		y += gh + gap;
	}

	int chatH = h > 560 ? 170 : 118;
	int logH = top + h - y - chatH - gap;
	if (logH < 80) logH = 80;
	LogPane(xc, y, wc, logH);
	ChatPane(xc, y + logH + gap, wc, chatH);

	// ---- right column
	if (wr)
	{
		y = top;
		if (!d.siege)
		{
			int cfgH = 21 + d.config.n * 24 + 2;
			int expH = 21 + d.exp.n * 20 + 2;
			int errH = h - cfgH - expH - gap * 2;
			if (errH < 90) errH = 90;
			ErrorPane(xr, y, wr, errH); y += errH + gap;
			if (top + h - y >= expH) { SimplePane(xr, y, wr, expH, L"Experiência", L"ExpSystem.xml", d.exp, 190, 80, L""); y += expH + gap; }
			if (top + h - y > 45) ConfigPane(xr, y, wr, top + h - y, d);
		}
		else
		{
			int npcH = 21 + (d.npc.n ? d.npc.n : 1) * 20 + 2;
			if (npcH > h * 55 / 100) npcH = h * 55 / 100;
			SimplePane(xr, y, wr, npcH, L"Portões e estátuas", L"vida ao vivo", d.npc, 108, 74, L"Ainda não carregados."); y += npcH + gap;
			int cfgH = 21 + d.config.n * 24 + 2;
			int errH = top + h - y - cfgH - gap;
			if (errH < 90) errH = 90;
			ErrorPane(xr, y, wr, errH); y += errH + gap;
			if (top + h - y > 45) ConfigPane(xr, y, wr, top + h - y, d);
		}
	}

	if (!d.ready)
	{
		Text(width - 700, 63, 420, 20, L"Carregando dados do servidor...", P.warn, FB, DT_RIGHT);
	}

	SelectObject(DC, oldFont);
}

int GspHitTest(int x, int y, int & param)
{
	POINT pt = { x, y };
	for (int i = g_nHot - 1; i >= 0; i--)
	{
		if (PtInRect(&g_Hot[i].r, pt))
		{
			param = g_Hot[i].param;
			return g_Hot[i].action;
		}
	}
	return GSPA_NONE;
}

bool GspGetNoticeRect(RECT & rc)
{
	rc = g_rcNotice;
	return g_bNotice;
}

bool GspErrorText(int row, wchar_t * out, int cap)
{
	bool ok = false;
	out[0] = 0;
	AcquireSRWLockShared(&g_LogLock);
	if (row >= 0 && row < g_nErr)
	{
		_snwprintf_s(out, cap, _TRUNCATE, L"%s  (%d vez(es), a última às %s)", g_Err[row].text, g_Err[row].count, g_Err[row].time);
		ok = true;
	}
	ReleaseSRWLockShared(&g_LogLock);
	return ok;
}

void GspSetTab(int tab) { g_iTab = tab; }
void GspSelectEvent(const wchar_t * name) { wcsncpy_s(g_szSelEvent, name, _TRUNCATE); }
const wchar_t * GspSelectedEvent() { return g_szSelEvent; }
void GspSelectInvasion(const wchar_t * name) { wcsncpy_s(g_szSelInvasion, name, _TRUNCATE); }
const wchar_t * GspSelectedInvasion() { return g_szSelInvasion; }
void GspToggleTheme() { g_bDark = !g_bDark; P = g_bDark ? DARK : LIGHT; }
COLORREF GspEditBack() { return P.grid; }
COLORREF GspEditText() { return P.ink; }

void GspLogAdd(COLORREF color, const char * line)
{
	if (line == NULL || line[0] == 0) return;

	const char * text = line;
	char time[10] = "";
	if (line[0] == '[' && strlen(line) > 11 && line[9] == ']')
	{
		memcpy(time, line + 1, 8);
		text = line + 11;
	}

	bool periodic = false;
	for (int i = 0; i < _countof(PERIODIC); i++)
	{
		if (strncmp(text, PERIODIC[i], strlen(PERIODIC[i])) == 0) { periodic = true; break; }
	}

	unsigned key = Hash(text, periodic);
	int cat = Category(text);

	LogLine l;
	memset(&l, 0, sizeof(l));
	MultiByteToWideChar(CP_ACP, 0, time, -1, l.time, 10);
	if (MultiByteToWideChar(CP_ACP, 0, text, -1, l.text, LOG_LEN) == 0) l.text[LOG_LEN - 1] = 0;
	l.key = key;
	l.color = color;
	l.cat = cat;
	l.count = 1;

	AcquireSRWLockExclusive(&g_LogLock);

	// periodic lines are looked for further back; any other line only counts up when it repeats right away
	int back = periodic ? 40 : 1;
	for (int i = g_nLog - 1; i >= 0 && i >= g_nLog - back; i--)
	{
		if (g_Log[i].key == key)
		{
			l.count = g_Log[i].count + 1;
			memmove(&g_Log[i], &g_Log[i + 1], (g_nLog - i - 1) * sizeof(LogLine));
			g_nLog--;
			break;
		}
	}

	if (g_nLog == LOG_MAX)
	{
		memmove(&g_Log[0], &g_Log[50], (LOG_MAX - 50) * sizeof(LogLine));
		g_nLog -= 50;
	}
	g_Log[g_nLog++] = l;

	if (cat == CAT_ERROR)
	{
		unsigned ek = Hash(text, true);
		ErrorGroup g;
		memset(&g, 0, sizeof(g));
		int found = -1;
		for (int i = 0; i < g_nErr; i++) if (g_Err[i].key == ek) { found = i; break; }
		if (found >= 0) g = g_Err[found];
		else if (g_nErr == _countof(g_Err)) found = 0;	// drop the oldest

		g.key = ek;
		g.count++;
		wcsncpy_s(g.text, l.text, _TRUNCATE);
		wcsncpy_s(g.time, l.time, _TRUNCATE);
		if (found >= 0)
		{
			memmove(&g_Err[found], &g_Err[found + 1], (g_nErr - found - 1) * sizeof(ErrorGroup));
			g_nErr--;
		}
		g_Err[g_nErr++] = g;
		g_nErrTotal++;
	}

	ReleaseSRWLockExclusive(&g_LogLock);
}

void GspChatAdd(const char * line)
{
	wchar_t w[160];
	memset(w, 0, sizeof(w));
	if (MultiByteToWideChar(CP_ACP, 0, line, -1, w, 160) == 0) w[159] = 0;

	AcquireSRWLockExclusive(&g_LogLock);
	if (g_nChat == _countof(g_Chat))
	{
		memmove(&g_Chat[0], &g_Chat[1], (g_nChat - 1) * sizeof(g_Chat[0]));
		g_nChat--;
	}
	memcpy(g_Chat[g_nChat++], w, sizeof(w));
	ReleaseSRWLockExclusive(&g_LogLock);
}
