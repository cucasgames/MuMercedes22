// Interface do ChatServer: janela propria desenhada com GDI+. A rede roda em outra thread.
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#define UNICODE
#include <windows.h>
#include <windowsx.h>
#include <objidl.h>
#include <shellapi.h>
#include <algorithm>
namespace Gdiplus { using std::min; using std::max; }
#include <gdiplus.h>
#include <deque>
#include <string>
#include <thread>
#include <vector>
#include "ChatCore.h"
#include "resource.h"

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "shell32.lib")

using namespace Gdiplus;

namespace
{
	const Color cBack(255, 13, 15, 22), cPanel(255, 22, 26, 37), cPanelHi(255, 31, 36, 51), cLine(255, 44, 51, 71);
	const Color cText(255, 232, 235, 242), cDim(255, 132, 141, 164), cGold(255, 240, 185, 70), cGreen(255, 62, 207, 130);
	const Color cRed(255, 236, 88, 96), cAmber(255, 245, 158, 66), cBlue(255, 78, 148, 255);

	enum ButtonId { BTN_FILTER, BTN_LOGDIR, BTN_CONFIG, BTN_CLEAR, BTN_COUNT };

	struct Hit { RectF rect; int id; int value; };

	ChatStatus g_status;
	std::deque<LogLine> g_lines;
	std::vector<Hit> g_hits;
	int g_logScroll = 0;		// linhas acima do fim
	int g_roomScroll = 0;
	RectF g_logRect, g_roomRect;
	POINT g_mouse = { -1, -1 };

	std::wstring Wide(const std::string& s)
	{
		if (s.empty()) return L"";
		int n = MultiByteToWideChar(CP_UTF8, MB_ERR_INVALID_CHARS, s.c_str(), (int)s.size(), NULL, 0);
		UINT cp = CP_UTF8;
		DWORD flags = MB_ERR_INVALID_CHARS;
		if (n <= 0)
		{
			cp = 1252;
			flags = 0;
			n = MultiByteToWideChar(cp, flags, s.c_str(), (int)s.size(), NULL, 0);
		}
		if (n <= 0) return L"";
		std::wstring w(n, L'\0');
		MultiByteToWideChar(cp, flags, s.c_str(), (int)s.size(), &w[0], n);
		return w;
	}

	void Text(Graphics& g, const std::wstring& text, const Font& font, const Color& color, RectF rect,
		StringAlignment align = StringAlignmentNear, bool middle = true)
	{
		StringFormat format(StringFormatFlagsNoWrap);
		format.SetAlignment(align);
		format.SetLineAlignment(middle ? StringAlignmentCenter : StringAlignmentNear);
		format.SetTrimming(StringTrimmingEllipsisCharacter);
		SolidBrush brush(color);
		g.DrawString(text.c_str(), -1, &font, rect, &format, &brush);
	}

	void RoundRect(Graphics& g, const RectF& r, float radius, const Color& fill, const Color& border)
	{
		GraphicsPath path;
		float d = radius * 2;
		path.AddArc(r.X, r.Y, d, d, 180, 90);
		path.AddArc(r.GetRight() - d, r.Y, d, d, 270, 90);
		path.AddArc(r.GetRight() - d, r.GetBottom() - d, d, d, 0, 90);
		path.AddArc(r.X, r.GetBottom() - d, d, d, 90, 90);
		path.CloseFigure();
		SolidBrush brush(fill);
		g.FillPath(&brush, &path);
		Pen pen(border, 1.0f);
		g.DrawPath(&pen, &path);
	}

	bool Over(const RectF& r) { return r.Contains((REAL)g_mouse.x, (REAL)g_mouse.y) != FALSE; }

	void Button(Graphics& g, const Font& font, const RectF& r, const wchar_t* label, const Color& color, int id, int value = 0)
	{
		Color fill = Over(r) ? Color(70, color.GetR(), color.GetG(), color.GetB()) : cPanelHi;
		RoundRect(g, r, 5, fill, color);
		Text(g, label, font, color, r, StringAlignmentCenter);
		g_hits.push_back({ r, id, value });
	}

	std::wstring Uptime()
	{
		if (g_status.startTick == 0) return L"";
		ULONGLONG s = (GetTickCount64() - g_status.startTick) / 1000;
		wchar_t text[64];
		if (s >= 86400) swprintf_s(text, L"no ar ha %llud %02lluh%02llu", s / 86400, (s / 3600) % 24, (s / 60) % 60);
		else swprintf_s(text, L"no ar ha %02lluh %02llumin", s / 3600, (s / 60) % 60);
		return text;
	}

	void Card(Graphics& g, const RectF& r, const wchar_t* title, const std::wstring& value, const std::wstring& note, const Color& accent)
	{
		FontFamily family(L"Segoe UI");
		Font smallFont(&family, 12, FontStyleRegular, UnitPixel);
		Font bigFont(&family, 27, FontStyleBold, UnitPixel);
		RoundRect(g, r, 8, cPanel, cLine);
		SolidBrush bar(accent);
		g.FillRectangle(&bar, r.X + 1, r.Y + 12, 3.0f, r.Height - 24);
		Text(g, title, smallFont, cDim, RectF(r.X + 16, r.Y + 8, r.Width - 24, 18));
		Text(g, value, bigFont, accent, RectF(r.X + 13, r.Y + 26, r.Width - 22, 36));
		Text(g, note, smallFont, cDim, RectF(r.X + 16, r.Y + 64, r.Width - 24, 18));
	}

	void Paint(Graphics& g, int width, int height)
	{
		g.SetSmoothingMode(SmoothingModeAntiAlias);
		g.SetTextRenderingHint(TextRenderingHintClearTypeGridFit);
		g.Clear(cBack);
		g_hits.clear();

		FontFamily family(L"Segoe UI"), mono(L"Consolas");
		Font title(&family, 28, FontStyleBold, UnitPixel);
		Font normal(&family, 13, FontStyleRegular, UnitPixel);
		Font bold(&family, 13, FontStyleBold, UnitPixel);
		Font code(&mono, 13, FontStyleRegular, UnitPixel);

		// cabecalho
		RectF header(0, 0, (REAL)width, 82);
		LinearGradientBrush gradient(header, Color(255, 46, 30, 62), cBack, 12.0f);
		g.FillRectangle(&gradient, header);
		Pen goldLine(cGold, 2);
		g.DrawLine(&goldLine, 0, 82, width, 82);
		Text(g, L"CHAT SERVER", title, cGold, RectF(82, 12, 420, 38));
		Text(g, L"Season 22  |  porta " + std::to_wstring(g_status.port) + L"  |  " + Uptime(), normal, cDim, RectF(85, 50, 520, 20));

		const wchar_t* state = L"INICIANDO";
		Color stateColor = cAmber;
		if (g_status.listenFailed) { state = L"PORTA OCUPADA"; stateColor = cRed; }
		else if (g_status.listening && g_status.exdb) { state = L"ONLINE"; stateColor = cGreen; }
		else if (g_status.listening) { state = L"SEM DATASERVER"; stateColor = cAmber; }

		RectF pill((REAL)width - 216, 24, 196, 36);
		RoundRect(g, pill, 17, Color(45, stateColor.GetR(), stateColor.GetG(), stateColor.GetB()), stateColor);
		SolidBrush dot(stateColor);
		g.FillEllipse(&dot, pill.X + 18, pill.Y + 13, 10.0f, 10.0f);
		Text(g, state, bold, stateColor, RectF(pill.X + 26, pill.Y, pill.Width - 34, pill.Height), StringAlignmentCenter);

		// cartoes
		float gap = 12, left = 20, cardW = ((float)width - left * 2 - gap * 3) / 4;
		Card(g, RectF(left, 98, cardW, 90), L"DATASERVER", g_status.exdb ? L"Ligado" : L"Desligado",
			L"porta ExDB " + std::to_wstring(g_status.exdbPort), g_status.exdb ? cGreen : cRed);
		Card(g, RectF(left + (cardW + gap), 98, cardW, 90), L"JOGADORES NO CHAT", std::to_wstring(g_status.clients), L"conexoes abertas", cBlue);
		Card(g, RectF(left + (cardW + gap) * 2, 98, cardW, 90), L"CONVERSAS", std::to_wstring(g_status.rooms.size()), L"salas ativas", cGold);
		Card(g, RectF(left + (cardW + gap) * 3, 98, cardW, 90), L"MENSAGENS", std::to_wstring(g_status.messages),
			L"filtro com " + std::to_wstring(g_status.words) + L" palavras", cAmber);

		float top = 202, bottom = (float)height - 62;
		float roomW = ((float)width - left * 2 - gap) * 0.38f;

		// conversas
		g_roomRect = RectF(left, top, roomW, bottom - top);
		RoundRect(g, g_roomRect, 8, cPanel, cLine);
		Text(g, L"CONVERSAS ATIVAS", bold, cText, RectF(left + 14, top + 6, roomW - 20, 28));
		int roomRows = std::max(0, (int)((g_roomRect.Height - 46) / 46));
		int maxRoomScroll = std::max(0, (int)g_status.rooms.size() - roomRows);
		g_roomScroll = std::min(std::max(g_roomScroll, 0), maxRoomScroll);

		if (g_status.rooms.empty())
			Text(g, L"Nenhuma conversa aberta agora.", normal, cDim, RectF(left, top + 40, roomW, g_roomRect.Height - 50), StringAlignmentCenter);

		for (int i = 0; i < roomRows && i + g_roomScroll < (int)g_status.rooms.size(); i++)
		{
			const ChatRoomInfo& room = g_status.rooms[i + g_roomScroll];
			RectF row(left + 8, top + 38 + i * 46.0f, roomW - 16, 40);
			RoundRect(g, row, 6, cPanelHi, cLine);
			SolidBrush lamp(room.online > 0 ? cGreen : cDim);
			g.FillEllipse(&lamp, row.X + 10, row.Y + 16, 8.0f, 8.0f);
			Text(g, Wide(room.members), bold, cText, RectF(row.X + 26, row.Y + 2, row.Width - 120, 20));
			Text(g, L"sala " + std::to_wstring(room.number) + L"  |  " + std::to_wstring(room.online) + L" de " + std::to_wstring(room.total) + L" online",
				normal, cDim, RectF(row.X + 26, row.Y + 20, row.Width - 120, 18));
			Button(g, normal, RectF(row.GetRight() - 82, row.Y + 7, 72, 26), L"Encerrar", cRed, BTN_COUNT, room.number);
		}

		// log
		g_logRect = RectF(left + roomW + gap, top, (float)width - left * 2 - roomW - gap, bottom - top);
		RoundRect(g, g_logRect, 8, cPanel, cLine);
		Text(g, L"ATIVIDADE", bold, cText, RectF(g_logRect.X + 14, top + 6, 160, 28));
		if (g_logScroll > 0)
			Text(g, L"rolagem parada (role para baixo)", normal, cAmber, RectF(g_logRect.X + 100, top + 6, g_logRect.Width - 114, 28), StringAlignmentFar);

		const float lineH = 18;
		int rows = std::max(0, (int)((g_logRect.Height - 46) / lineH));
		int total = (int)g_lines.size();
		g_logScroll = std::min(std::max(g_logScroll, 0), std::max(0, total - rows));
		int first = std::max(0, total - rows - g_logScroll);

		for (int i = 0; i < rows && first + i < total; i++)
		{
			const LogLine& line = g_lines[first + i];
			Color color = line.level == LOG_OK ? cGreen : line.level == LOG_WARN ? cAmber : line.level == LOG_ERROR ? cRed : cDim;
			Text(g, Wide(line.text), code, color, RectF(g_logRect.X + 12, top + 38 + i * lineH, g_logRect.Width - 20, lineH));
		}

		// rodape
		float y = (float)height - 48;
		Button(g, bold, RectF(left, y, 160, 34), L"Recarregar filtro", cGold, BTN_FILTER);
		Button(g, bold, RectF(left + 172, y, 140, 34), L"Abrir pasta LOG", cBlue, BTN_LOGDIR);
		Button(g, bold, RectF(left + 324, y, 140, 34), L"Editar config.ini", cBlue, BTN_CONFIG);
		Button(g, bold, RectF((float)width - left - 120, y, 120, 34), L"Limpar tela", cDim, BTN_CLEAR);
	}

	void OnClick(HWND hWnd)
	{
		for (const Hit& hit : g_hits)
		{
			if (!Over(hit.rect)) continue;

			switch (hit.id)
			{
			case BTN_FILTER: ChatCommandReloadWords(); break;
			case BTN_LOGDIR: CreateDirectoryW(L"LOG", NULL); ShellExecuteW(hWnd, L"open", L"LOG", NULL, NULL, SW_SHOWNORMAL); break;
			case BTN_CONFIG: ShellExecuteW(hWnd, L"open", L"notepad.exe", L"config.ini", NULL, SW_SHOWNORMAL); break;
			case BTN_CLEAR: g_lines.clear(); g_logScroll = 0; break;
			default:
				{
					std::wstring question = L"Encerrar a sala " + std::to_wstring(hit.value) + L"? Os jogadores saem da conversa.";
					int room = hit.value;
					if (MessageBoxW(hWnd, question.c_str(), L"ChatServer", MB_YESNO | MB_ICONQUESTION) == IDYES)
						ChatCommandCloseRoom(room);
				}
				break;
			}
			InvalidateRect(hWnd, NULL, FALSE);
			return;
		}
	}

	void Refresh()
	{
		g_status = ChatGetStatus();
		std::vector<LogLine> fresh;
		ChatTakeLog(fresh);
		for (LogLine& line : fresh)
		{
			g_lines.push_back(line);
			if (g_logScroll > 0) g_logScroll++;
		}
		while (g_lines.size() > 1000) g_lines.pop_front();
	}

	LRESULT CALLBACK WndProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam)
	{
		switch (msg)
		{
		case WM_TIMER:
			Refresh();
			InvalidateRect(hWnd, NULL, FALSE);
			return 0;

		case WM_ERASEBKGND:
			return 1;

		case WM_PAINT:
			{
				PAINTSTRUCT ps;
				HDC dc = BeginPaint(hWnd, &ps);
				RECT rc;
				GetClientRect(hWnd, &rc);
				if (rc.right > 0 && rc.bottom > 0)
				{
					// desenha tudo num bitmap em memoria e copia de uma vez (sem piscar)
					HDC memory = CreateCompatibleDC(dc);
					HBITMAP bitmap = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
					HGDIOBJ old = SelectObject(memory, bitmap);
					{
						Graphics g(memory);
						Paint(g, rc.right, rc.bottom);
					}
					HICON icon = (HICON)GetClassLongPtrW(hWnd, GCLP_HICON);
					if (icon) DrawIconEx(memory, 22, 17, icon, 48, 48, 0, NULL, DI_NORMAL);
					BitBlt(dc, 0, 0, rc.right, rc.bottom, memory, 0, 0, SRCCOPY);
					SelectObject(memory, old);
					DeleteObject(bitmap);
					DeleteDC(memory);
				}
				EndPaint(hWnd, &ps);
			}
			return 0;

		case WM_MOUSEMOVE:
			g_mouse.x = GET_X_LPARAM(lParam);
			g_mouse.y = GET_Y_LPARAM(lParam);
			{
				static int lastHover = -1;
				int hover = -1;
				for (size_t i = 0; i < g_hits.size(); i++)
					if (Over(g_hits[i].rect)) { hover = (int)i; break; }
				SetCursor(LoadCursorW(NULL, hover >= 0 ? IDC_HAND : IDC_ARROW));
				if (hover != lastHover)
				{
					lastHover = hover;
					InvalidateRect(hWnd, NULL, FALSE);
				}
			}
			return 0;

		case WM_SETCURSOR:
			if (LOWORD(lParam) == HTCLIENT) return TRUE;
			break;

		case WM_LBUTTONUP:
			g_mouse.x = GET_X_LPARAM(lParam);
			g_mouse.y = GET_Y_LPARAM(lParam);
			OnClick(hWnd);
			return 0;

		case WM_MOUSEWHEEL:
			{
				POINT p = { GET_X_LPARAM(lParam), GET_Y_LPARAM(lParam) };
				ScreenToClient(hWnd, &p);
				int steps = GET_WHEEL_DELTA_WPARAM(wParam) / WHEEL_DELTA;
				if (g_roomRect.Contains((REAL)p.x, (REAL)p.y)) g_roomScroll -= steps;
				else g_logScroll = std::max(0, g_logScroll + steps * 3);
				InvalidateRect(hWnd, NULL, FALSE);
			}
			return 0;

		case WM_GETMINMAXINFO:
			((MINMAXINFO*)lParam)->ptMinTrackSize.x = 860;
			((MINMAXINFO*)lParam)->ptMinTrackSize.y = 560;
			return 0;

		case WM_CLOSE:
			if (ChatGetStatus().clients > 0 &&
				MessageBoxW(hWnd, L"Ha jogadores conversando. Fechar o ChatServer mesmo assim?", L"ChatServer",
					MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) != IDYES)
				return 0;
			DestroyWindow(hWnd);
			return 0;

		case WM_DESTROY:
			KillTimer(hWnd, 1);
			PostQuitMessage(0);
			return 0;
		}

		return DefWindowProcW(hWnd, msg, wParam, lParam);
	}
}

int WINAPI wWinMain(_In_ HINSTANCE instance, _In_opt_ HINSTANCE, _In_ PWSTR, _In_ int show)
{
	// trabalha sempre na pasta do proprio exe (config.ini, Data, LOG)
	wchar_t path[MAX_PATH];
	GetModuleFileNameW(NULL, path, MAX_PATH);
	wchar_t* slash = wcsrchr(path, L'\\');
	if (slash) { *slash = 0; SetCurrentDirectoryW(path); }

	ULONG_PTR token = 0;
	GdiplusStartupInput input;
	GdiplusStartup(&token, &input, NULL);

	WNDCLASSEXW wc = { sizeof(wc) };
	wc.lpfnWndProc = WndProc;
	wc.hInstance = instance;
	wc.hIcon = (HICON)LoadImageW(instance, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON, 48, 48, 0);
	wc.hIconSm = (HICON)LoadImageW(instance, MAKEINTRESOURCEW(IDI_APP), IMAGE_ICON, 16, 16, 0);
	wc.hCursor = LoadCursorW(NULL, IDC_ARROW);
	wc.lpszClassName = L"IGCChatServerWindow";
	RegisterClassExW(&wc);

	HWND hWnd = CreateWindowExW(0, wc.lpszClassName, L"IGC ChatServer", WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT, CW_USEDEFAULT, 1040, 660, NULL, NULL, instance, NULL);
	if (!hWnd)
	{
		GdiplusShutdown(token);
		return 1;
	}
	ShowWindow(hWnd, show);

	std::thread server(ChatServerRun);
	SetTimer(hWnd, 1, 500, NULL);

	MSG msg;
	while (GetMessageW(&msg, NULL, 0, 0) > 0)
	{
		TranslateMessage(&msg);
		DispatchMessageW(&msg);
	}

	ChatServerStop();
	server.join();
	GdiplusShutdown(token);
	return 0;
}
