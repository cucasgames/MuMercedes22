// Base da interface: tema escuro, painel, botoes, campos, listas e formulario.
#pragma once
#include "common.h"
#include <commctrl.h>
#include <windowsx.h>
#include <uxtheme.h>
#include <dwmapi.h>
#include <commdlg.h>
#include <shellapi.h>
#pragma comment(lib, "comctl32.lib")
#pragma comment(lib, "uxtheme.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "comdlg32.lib")
#pragma comment(lib, "shell32.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

namespace mu
{
namespace theme
{
const COLORREF Bg = RGB(18, 20, 27), Side = RGB(13, 15, 20), Card = RGB(27, 30, 40), Field = RGB(36, 40, 53),
	Line = RGB(56, 62, 80), Text = RGB(228, 231, 238), Muted = RGB(138, 146, 166), Gold = RGB(226, 170, 62),
	GoldDark = RGB(120, 90, 34), Green = RGB(84, 214, 132), Red = RGB(232, 92, 92), Blue = RGB(96, 170, 255), Purple = RGB(184, 134, 255);

inline int g_dpi = 96;
inline int S(int v) { return MulDiv(v, g_dpi, 96); }

struct Resources
{
	HFONT font = nullptr, bold = nullptr, title = nullptr, tiny = nullptr, mono = nullptr;
	HBRUSH bg = nullptr, side = nullptr, card = nullptr, field = nullptr;

	void Create()
	{
		auto f = [](int pt, int weight, const wchar_t * face)
		{
			return CreateFontW(-MulDiv(pt, g_dpi, 72), 0, 0, 0, weight, 0, 0, 0, DEFAULT_CHARSET, 0, 0, CLEARTYPE_QUALITY, 0, face);
		};
		font = f(9, FW_NORMAL, L"Segoe UI");
		bold = f(9, FW_SEMIBOLD, L"Segoe UI");
		title = f(15, FW_SEMIBOLD, L"Segoe UI");
		tiny = f(7, FW_NORMAL, L"Segoe UI");
		mono = f(9, FW_NORMAL, L"Consolas");
		bg = CreateSolidBrush(Bg);
		side = CreateSolidBrush(Side);
		card = CreateSolidBrush(Card);
		field = CreateSolidBrush(Field);
	}
};
inline Resources res;
}

using theme::S;

inline void Fill(HDC dc, const RECT & r, COLORREF c)
{
	SetDCBrushColor(dc, c);
	FillRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}

inline void Frame(HDC dc, const RECT & r, COLORREF c)
{
	SetDCBrushColor(dc, c);
	FrameRect(dc, &r, (HBRUSH)GetStockObject(DC_BRUSH));
}

inline void Text(HDC dc, const wstring & s, RECT r, COLORREF c, HFONT font, UINT flags = DT_LEFT | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS)
{
	SelectObject(dc, font);
	SetBkMode(dc, TRANSPARENT);
	SetTextColor(dc, c);
	DrawTextW(dc, s.c_str(), (int)s.size(), &r, flags | DT_NOPREFIX);
}

inline wstring GetText(HWND h)
{
	const int n = GetWindowTextLengthW(h);
	wstring s(n, 0);
	if (n > 0) GetWindowTextW(h, &s[0], n + 1);
	return s;
}

inline void SetText(HWND h, const wstring & s) { SetWindowTextW(h, s.c_str()); }

inline void Info(HWND owner, const wstring & msg, const wchar_t * title = L"MuEditor", UINT icon = MB_ICONINFORMATION)
{
	MessageBoxW(owner, msg.c_str(), title, MB_OK | icon);
}

inline void Error(HWND owner, const wstring & msg) { Info(owner, msg, L"MuEditor - erro", MB_ICONERROR); }

// IDYES, IDNO ou IDCANCEL
inline int YesNoCancel(HWND owner, const wstring & msg)
{
	return MessageBoxW(owner, msg.c_str(), L"MuEditor", MB_YESNOCANCEL | MB_ICONQUESTION);
}

inline bool Confirm(HWND owner, const wstring & msg)
{
	return MessageBoxW(owner, msg.c_str(), L"MuEditor - confirmar", MB_YESNO | MB_ICONWARNING | MB_DEFBUTTON2) == IDYES;
}

// ------------------------------------------------------------------ painel
class Panel
{
public:
	HWND hwnd = nullptr;
	COLORREF back = theme::Bg;

	virtual ~Panel() {}

	void Create(HWND parent, DWORD style = WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, const wchar_t * title = L"", DWORD ex = WS_EX_CONTROLPARENT)
	{
		static bool registered = false;
		if (!registered)
		{
			WNDCLASSW wc{};
			wc.lpfnWndProc = Proc;
			wc.hInstance = GetModuleHandleW(nullptr);
			wc.lpszClassName = L"MuPanel";
			wc.hCursor = LoadCursorW(nullptr, IDC_ARROW);
			wc.hIcon = LoadIconW(GetModuleHandleW(nullptr), MAKEINTRESOURCEW(1));
			wc.style = CS_DBLCLKS;
			RegisterClassW(&wc);
			registered = true;
		}
		CreateWindowExW(ex, L"MuPanel", title, style, 0, 0, 100, 100, parent, nullptr, GetModuleHandleW(nullptr), this);
	}

	void Move(int x, int y, int w, int h)
	{
		MoveWindow(hwnd, x, y, w, h, TRUE);
	}

	void Show(bool v) { ShowWindow(hwnd, v ? SW_SHOW : SW_HIDE); }

	RECT Client() const
	{
		RECT r;
		GetClientRect(hwnd, &r);
		return r;
	}

	// ---- controles
	HWND Label(const wstring & text, bool muted = true, HFONT font = nullptr)
	{
		HWND h = Child(L"STATIC", text, SS_LEFT | SS_NOPREFIX | SS_ENDELLIPSIS, font ? font : theme::res.font);
		SetWindowLongPtrW(h, GWLP_USERDATA, muted ? 1 : 0);
		return h;
	}

	HWND Edit(DWORD extra = ES_AUTOHSCROLL, const wchar_t * cue = nullptr)
	{
		HWND h = Child(L"EDIT", L"", WS_TABSTOP | extra, theme::res.font);
		SendMessageW(h, EM_SETMARGINS, EC_LEFTMARGIN | EC_RIGHTMARGIN, MAKELPARAM(S(4), S(4)));
		if (cue) SendMessageW(h, EM_SETCUEBANNER, TRUE, (LPARAM)cue);
		if (extra & ES_MULTILINE) SetWindowTheme(h, L"DarkMode_Explorer", nullptr);
		return h;
	}

	HWND Combo()
	{
		HWND h = Child(L"COMBOBOX", L"", WS_TABSTOP | WS_VSCROLL | CBS_DROPDOWNLIST | CBS_HASSTRINGS, theme::res.font);
		SetWindowTheme(h, L"DarkMode_CFD", nullptr);
		SendMessageW(h, CB_SETMINVISIBLE, 20, 0);
		SetWindowSubclass(h, ComboWheelProc, 1, 0);
		return h;
	}

	// com a lista fechada, a roda do mouse rola a pagina em vez de trocar o valor do campo
	static LRESULT CALLBACK ComboWheelProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR id, DWORD_PTR)
	{
		if (msg == WM_MOUSEWHEEL && !SendMessageW(h, CB_GETDROPPEDSTATE, 0, 0))
		{
			SendMessageW(GetParent(h), msg, wp, lp);
			return 0;
		}
		if (msg == WM_NCDESTROY) RemoveWindowSubclass(h, ComboWheelProc, id);
		return DefSubclassProc(h, msg, wp, lp);
	}

	HWND Check(const wstring & text)
	{
		HWND h = Child(L"BUTTON", text, WS_TABSTOP | BS_AUTOCHECKBOX, theme::res.font);
		return h;
	}

	// style: 0 normal, 1 destaque, 2 perigo, 3 navegacao
	HWND Button(const wstring & text, std::function<void()> fn, int style = 0)
	{
		HWND h = Child(L"BUTTON", text, WS_TABSTOP | BS_OWNERDRAW, theme::res.bold);
		SetWindowLongPtrW(h, GWLP_USERDATA, style);
		m_click[h] = std::move(fn);
		return h;
	}

	void OnChange(HWND h, std::function<void()> fn) { m_change[h] = std::move(fn); }

	void SetActive(HWND button, bool active)
	{
		if (active) m_active.insert(button);
		else m_active.erase(button);
		InvalidateRect(button, nullptr, TRUE);
	}

	// rolagem vertical: o Layout desenha a partir de -m_scroll e chama Scrollable(altura do conteudo)
	int m_scroll = 0, m_content = 0;
	bool m_scrolling = false;

	void Scrollable(int height)
	{
		if (m_content == 0) SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
		m_content = height;
		if (m_scrolling) return;
		m_scrolling = true;		// SetScrollInfo gera outro WM_SIZE
		const RECT r = Client();
		const int max = std::max<int>(0, height - r.bottom);
		const bool clamp = m_scroll > max;
		if (clamp) m_scroll = max;
		SCROLLINFO si = { sizeof(si), SIF_RANGE | SIF_PAGE | SIF_POS };
		si.nMax = height - 1;
		si.nPage = r.bottom;
		si.nPos = m_scroll;
		SetScrollInfo(hwnd, SB_VERT, &si, TRUE);
		const bool resized = Client().right != r.right;
		m_scrolling = false;
		if (clamp || resized) Layout();
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	void ScrollTo(int to)
	{
		m_scroll = std::max<int>(0, std::min<int>(to, m_content - Client().bottom));
		Layout();
	}

	virtual void Layout() {}
	virtual void Paint(HDC, const RECT &) {}
	virtual void OnNotify(NMHDR *) {}
	virtual LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) { return DefWindowProcW(hwnd, msg, wp, lp); }

private:
	HWND Child(const wchar_t * cls, const wstring & text, DWORD style, HFONT font)
	{
		HWND h = CreateWindowExW(0, cls, text.c_str(), WS_CHILD | WS_VISIBLE | style, 0, 0, 10, 10, hwnd, nullptr,
			GetModuleHandleW(nullptr), nullptr);
		SendMessageW(h, WM_SETFONT, (WPARAM)font, TRUE);
		return h;
	}

	LRESULT DrawCheck(const NMCUSTOMDRAW * d)
	{
		if (d->dwDrawStage != CDDS_PREPAINT) return CDRF_DODEFAULT;
		HWND h = d->hdr.hwndFrom;
		RECT r;
		GetClientRect(h, &r);
		Fill(d->hdc, r, back);
		const bool on = SendMessageW(h, BM_GETCHECK, 0, 0) == BST_CHECKED, enabled = IsWindowEnabled(h) != 0;
		const int side = S(15);
		RECT box = { 0, (r.bottom - side) / 2, side, (r.bottom - side) / 2 + side };
		Fill(d->hdc, box, on && enabled ? theme::Gold : theme::Field);
		Frame(d->hdc, box, (d->uItemState & CDIS_FOCUS) || on ? theme::Gold : theme::Line);
		if (on)
		{
			HPEN pen = CreatePen(PS_SOLID, S(2), enabled ? RGB(24, 18, 6) : theme::Muted);
			HGDIOBJ old = SelectObject(d->hdc, pen);
			MoveToEx(d->hdc, box.left + S(3), box.top + S(7), nullptr);
			LineTo(d->hdc, box.left + S(6), box.top + S(10));
			LineTo(d->hdc, box.left + S(12), box.top + S(4));
			SelectObject(d->hdc, old);
			DeleteObject(pen);
		}
		RECT t = r;
		t.left = side + S(7);
		Text(d->hdc, GetText(h), t, enabled ? theme::Text : theme::Muted, theme::res.font);
		return CDRF_SKIPDEFAULT;
	}

	void DrawButton(const DRAWITEMSTRUCT * d)
	{
		const int style = (int)GetWindowLongPtrW(d->hwndItem, GWLP_USERDATA);
		const bool down = (d->itemState & ODS_SELECTED) != 0, active = m_active.count(d->hwndItem) != 0;
		const bool disabled = (d->itemState & ODS_DISABLED) != 0;
		POINT pt;
		GetCursorPos(&pt);
		const bool hover = WindowFromPoint(pt) == d->hwndItem;
		RECT r = d->rcItem;
		COLORREF bg = theme::Field, fg = theme::Text;

		if (style == 1) { bg = down ? theme::GoldDark : theme::Gold; fg = RGB(24, 18, 6); }
		else if (style == 2) { bg = down ? RGB(120, 40, 40) : RGB(92, 36, 40); fg = RGB(255, 214, 214); }
		else if (style == 3) { bg = active ? theme::Card : theme::Side; fg = active ? theme::Gold : theme::Muted; }
		else if (active) { bg = theme::GoldDark; fg = RGB(255, 236, 190); }
		else if (down) bg = theme::Line;
		if (disabled) { fg = theme::Muted; if (style == 1 || style == 2) bg = theme::Field; }

		Fill(d->hDC, r, bg);
		if (style == 0) Frame(d->hDC, r, hover || (d->itemState & ODS_FOCUS) ? theme::Gold : theme::Line);
		if (style == 3 && active) { RECT bar = r; bar.right = bar.left + S(3); Fill(d->hDC, bar, theme::Gold); }

		RECT t = r;
		if (style == 3) t.left += S(16);
		Text(d->hDC, GetText(d->hwndItem), t, fg, theme::res.bold,
			(style == 3 ? DT_LEFT : DT_CENTER) | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
	}

	static LRESULT CALLBACK Proc(HWND h, UINT msg, WPARAM wp, LPARAM lp)
	{
		Panel * self = (Panel *)GetWindowLongPtrW(h, GWLP_USERDATA);
		if (msg == WM_NCCREATE)
		{
			self = (Panel *)((CREATESTRUCTW *)lp)->lpCreateParams;
			SetWindowLongPtrW(h, GWLP_USERDATA, (LONG_PTR)self);
			self->hwnd = h;
		}
		if (self == nullptr) return DefWindowProcW(h, msg, wp, lp);

		if (self->m_content > 0 && msg == WM_MOUSEWHEEL)
		{
			self->ScrollTo(self->m_scroll - GET_WHEEL_DELTA_WPARAM(wp) * S(48) / WHEEL_DELTA);
			return 0;
		}
		if (self->m_content > 0 && msg == WM_VSCROLL && lp == 0)
		{
			SCROLLINFO si = { sizeof(si), SIF_ALL };
			GetScrollInfo(h, SB_VERT, &si);
			const int code = LOWORD(wp), now = self->m_scroll, page = (int)si.nPage;
			self->ScrollTo(code == SB_LINEUP ? now - S(24) : code == SB_LINEDOWN ? now + S(24) : code == SB_PAGEUP ? now - page :
				code == SB_PAGEDOWN ? now + page : code == SB_THUMBTRACK || code == SB_THUMBPOSITION ? si.nTrackPos : now);
			return 0;
		}

		switch (msg)
		{
		case WM_SIZE:
			self->Layout();
			InvalidateRect(h, nullptr, TRUE);
			return 0;
		case WM_ERASEBKGND:
			return 1;
		case WM_PRINTCLIENT:
		case WM_PAINT:
		{
			PAINTSTRUCT ps{};
			HDC dc = msg == WM_PAINT ? BeginPaint(h, &ps) : (HDC)wp;
			RECT r = self->Client();
			Fill(dc, r, self->back);
			self->Paint(dc, r);
			// moldura em volta dos campos de texto
			for (HWND c = GetWindow(h, GW_CHILD); c; c = GetWindow(c, GW_HWNDNEXT))
			{
				wchar_t cls[16]{};
				GetClassNameW(c, cls, 16);
				if (_wcsicmp(cls, L"Edit") != 0 || !(GetWindowLongW(c, GWL_STYLE) & WS_VISIBLE)) continue;
				RECT e;
				GetWindowRect(c, &e);
				MapWindowPoints(nullptr, h, (POINT *)&e, 2);
				InflateRect(&e, S(3), S(3));
				Fill(dc, e, theme::Field);
				Frame(dc, e, GetFocus() == c ? theme::Gold : theme::Line);
			}
			if (msg == WM_PAINT) EndPaint(h, &ps);
			return 0;
		}
		case WM_DRAWITEM:
			self->DrawButton((const DRAWITEMSTRUCT *)lp);
			return TRUE;
		case WM_CTLCOLOREDIT:
		case WM_CTLCOLORLISTBOX:
		case WM_CTLCOLORSTATIC:
		case WM_CTLCOLORBTN:
		{
			HDC dc = (HDC)wp;
			HWND c = (HWND)lp;
			wchar_t cls[16]{};
			GetClassNameW(c, cls, 16);
			const bool isEdit = _wcsicmp(cls, L"Edit") == 0, isList = msg == WM_CTLCOLORLISTBOX;
			if (isEdit || isList)	// campo somente leitura chega como STATIC
			{
				SetTextColor(dc, theme::Text);
				SetBkColor(dc, theme::Field);
				return (LRESULT)theme::res.field;
			}
			const bool check = _wcsicmp(cls, L"Button") == 0;
			SetTextColor(dc, check || GetWindowLongPtrW(c, GWLP_USERDATA) == 0 ? theme::Text : theme::Muted);
			SetBkColor(dc, self->back);
			SetDCBrushColor(dc, self->back);
			return (LRESULT)GetStockObject(DC_BRUSH);
		}
		case WM_COMMAND:
		{
			HWND c = (HWND)lp;
			const int code = HIWORD(wp);
			if (c == nullptr) break;
			auto click = self->m_click.find(c);
			if (click != self->m_click.end() && code == BN_CLICKED) { auto fn = click->second; fn(); return 0; }
			auto change = self->m_change.find(c);
			if (change != self->m_change.end() && (code == EN_CHANGE || code == CBN_SELCHANGE || code == BN_CLICKED))
			{
				auto fn = change->second;
				fn();
				return 0;
			}
			if (code == EN_SETFOCUS || code == EN_KILLFOCUS) InvalidateRect(h, nullptr, FALSE);
			return 0;
		}
		case WM_NOTIFY:
			if (((NMHDR *)lp)->code == (UINT)NM_CUSTOMDRAW)
			{
				wchar_t cls[16]{};
				GetClassNameW(((NMHDR *)lp)->hwndFrom, cls, 16);
				if (_wcsicmp(cls, L"Button") == 0 && (GetWindowLongW(((NMHDR *)lp)->hwndFrom, GWL_STYLE) & BS_TYPEMASK) == BS_AUTOCHECKBOX)
					return self->DrawCheck((const NMCUSTOMDRAW *)lp);
				return self->Message(msg, wp, lp);	// cores das listas
			}
			self->OnNotify((NMHDR *)lp);
			return 0;
		}
		return self->Message(msg, wp, lp);
	}

	std::map<HWND, std::function<void()>> m_click, m_change;
	std::set<HWND> m_active;
};

// ------------------------------------------------------------------ lista (ListView)
class List
{
public:
	HWND hwnd = nullptr;
	std::vector<COLORREF> colors;	// cor do texto por linha

	void Create(HWND parent, const std::vector<std::pair<wstring, int>> & columns, bool multi = false)
	{
		hwnd = CreateWindowExW(0, WC_LISTVIEWW, L"", WS_CHILD | WS_VISIBLE | WS_TABSTOP | LVS_REPORT | LVS_SHOWSELALWAYS | (multi ? 0 : LVS_SINGLESEL),
			0, 0, 10, 10, parent, nullptr, GetModuleHandleW(nullptr), nullptr);
		SendMessageW(hwnd, WM_SETFONT, (WPARAM)theme::res.font, TRUE);
		ListView_SetExtendedListViewStyle(hwnd, LVS_EX_FULLROWSELECT | LVS_EX_DOUBLEBUFFER | LVS_EX_LABELTIP);
		ListView_SetBkColor(hwnd, theme::Card);
		ListView_SetTextBkColor(hwnd, theme::Card);
		ListView_SetTextColor(hwnd, theme::Text);
		SetWindowTheme(hwnd, L"DarkMode_Explorer", nullptr);
		SetWindowSubclass(hwnd, HeaderProc, 1, 0);
		SetColumns(columns);
	}

	void SetColumns(const std::vector<std::pair<wstring, int>> & columns)
	{
		Clear();
		while (ListView_DeleteColumn(hwnd, 0)) {}
		for (size_t i = 0; i < columns.size(); ++i)
		{
			LVCOLUMNW c{};
			c.mask = LVCF_TEXT | LVCF_WIDTH;
			c.pszText = (LPWSTR)columns[i].first.c_str();
			c.cx = S(columns[i].second);
			ListView_InsertColumn(hwnd, (int)i, &c);
		}
		SetWindowSubclass(hwnd, HeaderProc, 1, columns.empty() ? 0 : (DWORD_PTR)S(columns.back().second));
		Stretch(hwnd, columns.empty() ? 0 : S(columns.back().second));
	}

	void Clear()
	{
		ListView_DeleteAllItems(hwnd);
		colors.clear();
	}

	int Add(const std::vector<wstring> & cells, COLORREF color = theme::Text)
	{
		const int row = ListView_GetItemCount(hwnd);
		colors.push_back(color);
		LVITEMW it{};
		it.mask = LVIF_TEXT;
		it.iItem = row;
		it.pszText = (LPWSTR)(cells.empty() ? L"" : cells[0].c_str());
		ListView_InsertItem(hwnd, &it);
		for (size_t i = 1; i < cells.size(); ++i)
			ListView_SetItemText(hwnd, row, (int)i, (LPWSTR)cells[i].c_str());
		return row;
	}

	int Selected() const { return ListView_GetNextItem(hwnd, -1, LVNI_SELECTED); }

	void Select(int row)
	{
		ListView_SetItemState(hwnd, row, LVIS_SELECTED | LVIS_FOCUSED, LVIS_SELECTED | LVIS_FOCUSED);
		ListView_EnsureVisible(hwnd, row, FALSE);
	}

	// trata as notificacoes; retorna true se era desta lista
	bool Handle(NMHDR * n, std::function<void(int)> onSelect, std::function<void(int)> onDouble = nullptr) const
	{
		if (n->hwndFrom != hwnd) return false;
		if (n->code == LVN_ITEMCHANGED)
		{
			const NMLISTVIEW * v = (NMLISTVIEW *)n;
			if ((v->uNewState & LVIS_SELECTED) && !(v->uOldState & LVIS_SELECTED) && onSelect) onSelect(v->iItem);
		}
		else if (n->code == NM_DBLCLK && onDouble)
		{
			const int row = ((NMITEMACTIVATE *)n)->iItem;
			if (row >= 0) onDouble(row);
		}
		return true;
	}

	// cor por linha (precisa ser chamado do WM_NOTIFY do pai)
	static bool CustomDraw(NMHDR * n, const List & l, LRESULT & result)
	{
		if (n->hwndFrom != l.hwnd || n->code != NM_CUSTOMDRAW) return false;
		NMLVCUSTOMDRAW * cd = (NMLVCUSTOMDRAW *)n;
		if (cd->nmcd.dwDrawStage == CDDS_PREPAINT) { result = CDRF_NOTIFYITEMDRAW; return true; }
		if (cd->nmcd.dwDrawStage == CDDS_ITEMPREPAINT)
		{
			const size_t row = (size_t)cd->nmcd.dwItemSpec;
			if (row < l.colors.size()) cd->clrText = l.colors[row];
		}
		result = CDRF_DODEFAULT;
		return true;
	}

private:
	static void Stretch(HWND h, int minimum)
	{
		const int n = Header_GetItemCount(ListView_GetHeader(h));
		if (n <= 0) return;
		RECT r;
		GetClientRect(h, &r);
		int used = 0;
		for (int i = 0; i < n - 1; ++i) used += ListView_GetColumnWidth(h, i);
		const int want = std::max<int>(minimum, r.right - used);
		if (want != ListView_GetColumnWidth(h, n - 1)) ListView_SetColumnWidth(h, n - 1, want);
	}

	static LRESULT CALLBACK HeaderProc(HWND h, UINT msg, WPARAM wp, LPARAM lp, UINT_PTR, DWORD_PTR minimum)
	{
		if (msg == WM_SIZE)
		{
			const LRESULT res = DefSubclassProc(h, msg, wp, lp);
			Stretch(h, (int)minimum);
			return res;
		}
		if (msg == WM_NOTIFY)
		{
			NMHDR * n = (NMHDR *)lp;
			if (n->code == NM_CUSTOMDRAW && n->hwndFrom == ListView_GetHeader(h))
			{
				NMCUSTOMDRAW * cd = (NMCUSTOMDRAW *)lp;
				if (cd->dwDrawStage == CDDS_PREPAINT) { Fill(cd->hdc, cd->rc, theme::Field); return CDRF_NOTIFYITEMDRAW; }
				if (cd->dwDrawStage == CDDS_ITEMPREPAINT)
				{
					wchar_t text[128]{};
					HDITEMW hi{};
					hi.mask = HDI_TEXT;
					hi.pszText = text;
					hi.cchTextMax = 128;
					Header_GetItem(n->hwndFrom, (int)cd->dwItemSpec, &hi);
					RECT r = cd->rc;
					Fill(cd->hdc, r, theme::Field);
					RECT line = r;
					line.left = line.right - 1;
					Fill(cd->hdc, line, theme::Line);
					r.left += S(7);
					Text(cd->hdc, text, r, theme::Muted, theme::res.bold);
					return CDRF_SKIPDEFAULT;
				}
			}
		}
		return DefSubclassProc(h, msg, wp, lp);
	}
};

// ------------------------------------------------------------------ formulario
struct Field
{
	enum Kind { TEXT, INT, COMBO, CHECK, READONLY };
	wstring column, label;
	Kind kind = TEXT;
	std::vector<std::pair<long long, wstring>> choices;
	long long min = INT32_MIN, max = INT64_MAX;
	HWND caption = nullptr, control = nullptr;
};

class Form
{
public:
	std::vector<Field> fields;
	int columns = 3;

	void Build(Panel & p)
	{
		for (Field & f : fields)
		{
			f.caption = p.Label(f.label);
			if (f.kind == Field::COMBO)
			{
				f.control = p.Combo();
				for (const auto & c : f.choices) SendMessageW(f.control, CB_ADDSTRING, 0, (LPARAM)c.second.c_str());
			}
			else if (f.kind == Field::CHECK) f.control = p.Check(L"Sim");
			else f.control = p.Edit(ES_AUTOHSCROLL | (f.kind == Field::READONLY ? ES_READONLY : 0));
		}
	}

	void Destroy()
	{
		for (Field & f : fields)
		{
			DestroyWindow(f.caption);
			DestroyWindow(f.control);
		}
		fields.clear();
	}

	// devolve a altura usada
	int Layout(int x, int y, int width)
	{
		const int gap = S(14), h = S(20), row = S(48);
		const int w = (width - gap * (columns - 1)) / columns;
		for (size_t i = 0; i < fields.size(); ++i)
		{
			const int cx = x + (int)(i % columns) * (w + gap), cy = y + (int)(i / columns) * row;
			MoveWindow(fields[i].caption, cx, cy, w, S(17), TRUE);
			const int fh = fields[i].kind == Field::COMBO ? S(300) : h;
			const int inset = fields[i].kind == Field::COMBO ? 0 : S(3);
			MoveWindow(fields[i].control, cx + inset, cy + S(19) + inset, w - inset * 2, fh, TRUE);
		}
		return (int)((fields.size() + columns - 1) / columns) * row;
	}

	void Load(const Row & r)
	{
		for (Field & f : fields)
		{
			const wstring v = Get(r, f.column);
			if (f.kind == Field::CHECK) Button_SetCheck(f.control, ToInt(v) != 0 ? BST_CHECKED : BST_UNCHECKED);
			else if (f.kind == Field::COMBO)
			{
				const long long iv = ToInt(v);
				int sel = -1;
				for (size_t i = 0; i < f.choices.size(); ++i)
					if (f.choices[i].first == iv) sel = (int)i;
				SendMessageW(f.control, CB_RESETCONTENT, 0, 0);
				for (const auto & c : f.choices) SendMessageW(f.control, CB_ADDSTRING, 0, (LPARAM)c.second.c_str());
				if (sel < 0 && !v.empty())	// valor fora da lista: mantem como esta
					sel = (int)SendMessageW(f.control, CB_ADDSTRING, 0, (LPARAM)(L"valor " + v).c_str());
				SendMessageW(f.control, CB_SETCURSEL, sel, 0);
			}
			else SetText(f.control, v);
		}
	}

	wstring Value(const Field & f, const Row & old) const
	{
		if (f.kind == Field::CHECK) return Button_GetCheck(f.control) == BST_CHECKED ? L"1" : L"0";
		if (f.kind == Field::COMBO)
		{
			const int sel = (int)SendMessageW(f.control, CB_GETCURSEL, 0, 0);
			if (sel >= 0 && sel < (int)f.choices.size()) return ToStr(f.choices[sel].first);
			return Get(old, f.column);
		}
		return GetText(f.control);
	}

	// somente o que mudou; devolve false (com mensagem) se algum numero estiver invalido
	bool Changes(const Row & old, Row & set, std::set<wstring> & nulls, wstring & error) const
	{
		set.clear();
		nulls.clear();
		for (const Field & f : fields)
		{
			if (f.kind == Field::READONLY) continue;
			const bool had = old.count(f.column) != 0;
			const wstring before = Get(old, f.column);
			const wstring now = Value(f, old);

			if (f.kind == Field::CHECK) { if ((ToInt(before) != 0) != (now == L"1")) set[f.column] = now; continue; }
			if (now == before) continue;
			if (now.empty())
			{
				if (f.kind == Field::TEXT && had) set[f.column] = L"";
				else if (had) nulls.insert(f.column);
				continue;
			}
			if (f.kind == Field::INT || f.kind == Field::COMBO)
			{
				wchar_t * end = nullptr;
				const long long n = wcstoll(now.c_str(), &end, 10);
				if (*end != 0 || n < f.min || n > f.max)
				{
					error = f.label + L": valor invalido (" + ToStr(f.min) + L" a " + ToStr(f.max) + L").";
					return false;
				}
			}
			set[f.column] = now;
		}
		return true;
	}
};

inline void FillCombo(HWND h, const std::vector<wstring> & items, int sel = 0)
{
	SendMessageW(h, CB_RESETCONTENT, 0, 0);
	for (const auto & s : items) SendMessageW(h, CB_ADDSTRING, 0, (LPARAM)s.c_str());
	SendMessageW(h, CB_SETCURSEL, sel, 0);
}

inline int ComboSel(HWND h) { return (int)SendMessageW(h, CB_GETCURSEL, 0, 0); }

inline void Place(HWND h, int x, int y, int w, int ht) { MoveWindow(h, x, y, w, ht, TRUE); }
}
