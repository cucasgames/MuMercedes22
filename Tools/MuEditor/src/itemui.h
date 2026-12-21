// Grade visual de inventario / bau (arrastar e soltar), painel do item e seletor de itens.
#pragma once
#include "ui.h"
#include "gamedata.h"
#include "item.h"

namespace mu
{
// ------------------------------------------------------------------ cor e resumo do item
inline COLORREF ItemColor(const Item & it, const GameData & data)
{
	const ItemInfo * i = data.Find(it.type());
	if (i == nullptr) return theme::Red;
	if (it.ancient() != 0) return theme::Blue;
	if (data.ExcellentBits(it) != 0) return theme::Green;
	if (i->type / 512 == 12 || i->kindA == 6) return theme::Purple;
	if (it.level() >= 7) return theme::Gold;
	return theme::Text;
}

inline wstring ItemSummary(const Item & it, const GameData & data)
{
	if (it.empty()) return L"";
	wstring s = data.ItemName(it.type());
	if (it.level() > 0) s += L" +" + ToStr(it.level());
	if (it.skill()) s += L" +Skill";
	if (it.luck()) s += L" +Luck";
	if (it.option() > 0) s += L" +Op" + ToStr(it.option() * 4);
	if (data.ExcellentBits(it)) s = L"Exc. " + s;
	if (it.ancient()) s = L"Ancient " + s;
	return s;
}

// a peca faz parte de um set: IDYES = kit inteiro, IDNO = so a peca, IDCANCEL = desistir
inline int AskKit(HWND owner, const GameData & data, int type, const wstring & action)
{
	const std::vector<int> pieces = data.SetPieces(type);
	if (pieces.empty()) return IDNO;
	wstring msg = data.ItemName(type) + L" faz parte de um set de " + ToStr(pieces.size()) + L" pecas:\n";
	for (int t : pieces) msg += L"\n    " + data.ItemName(t);
	return YesNoCancel(owner, msg + L"\n\n" + action + L" o kit inteiro?\n\nSim = kit inteiro     Nao = so a peca escolhida");
}

// ------------------------------------------------------------------ grade
class ItemGrid : public Panel
{
public:
	enum Mode { INVENTORY, WAREHOUSE };

	const GameData * data = nullptr;
	std::vector<Item> * items = nullptr;
	Mode mode = INVENTORY;
	int selected = -1;
	std::function<void()> onSelect, onChanged;
	std::function<void(int)> onAdd;
	std::function<void(const wstring &)> onMessage;
	static inline Item clipboard;

	void Set(std::vector<Item> * list, Mode m)
	{
		items = list;
		mode = m;
		selected = -1;
		m_drag = false;
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	void Refresh() { InvalidateRect(hwnd, nullptr, FALSE); }

	// tamanho (em celulas) que o item ocupa
	void SizeOf(const Item & it, int & w, int & h) const
	{
		const ItemInfo * i = data ? data->Find(it.type()) : nullptr;
		w = i ? i->width : 1;
		h = i ? i->height : 1;
	}

	// slot equivalente ao item cabe? (ignore = slot de origem durante o arraste)
	bool Fits(int slot, const Item & it, int ignore, wstring * why = nullptr) const
	{
		if (items == nullptr || slot < 0 || slot >= (int)items->size()) return false;
		const Block * b = BlockOf(slot);
		if (b == nullptr) return false;
		int w, h;
		SizeOf(it, w, h);

		if (b->equip)
		{
			const ItemInfo * i = data->Find(it.type());
			const int want = i ? i->slot : -1;
			const bool hands = (slot == 0 || slot == 1) && (want == 0 || want == 1);
			const bool rings = (slot == 10 || slot == 11) && (want == 10 || want == 11);
			const bool ears = (slot == 237 || slot == 238) && (want == 237 || want == 238);
			if (i == nullptr || !(want == slot || hands || rings || ears))
			{
				if (why) *why = data->ItemName(it.type()) + L" nao pode ser equipado nesse espaco.";
				return false;
			}
			if (slot != ignore && !(*items)[slot].empty()) { if (why) *why = L"Esse espaco de equipamento ja tem item."; return false; }
			return true;
		}

		const int col = (slot - b->first) % b->cols, row = (slot - b->first) / b->cols;
		if (col + w > b->cols || row + h > b->rows) { if (why) *why = L"O item nao cabe nessa posicao."; return false; }

		for (int s = b->first; s < b->first + b->cols * b->rows && s < (int)items->size(); ++s)
		{
			if (s == ignore || (*items)[s].empty()) continue;
			int ow, oh;
			SizeOf((*items)[s], ow, oh);
			const int oc = (s - b->first) % b->cols, orow = (s - b->first) / b->cols;
			if (col < oc + ow && oc < col + w && row < orow + oh && orow < row + h)
			{
				if (why) *why = L"Ja existe item nessa area: " + data->ItemName((*items)[s].type());
				return false;
			}
		}
		return true;
	}

	// primeiro espaco livre da bolsa/bau para o item (-1 = lotado)
	int FreeSlot(const Item & it) const
	{
		Build();
		for (const Block & b : m_blocks)
		{
			if (b.equip || b.shop) continue;
			for (int s = b.first; s < b.first + b.cols * b.rows; ++s)
				if (s < (int)items->size() && (*items)[s].empty() && Fits(s, it, -1)) return s;
		}
		return -1;
	}

	void Paint(HDC dc, const RECT & rc) override
	{
		HDC mem = CreateCompatibleDC(dc);
		HBITMAP bmp = CreateCompatibleBitmap(dc, rc.right, rc.bottom);
		HGDIOBJ old = SelectObject(mem, bmp);
		Fill(mem, rc, back);
		if (items != nullptr) Draw(mem);
		BitBlt(dc, 0, 0, rc.right, rc.bottom, mem, 0, 0, SRCCOPY);
		SelectObject(mem, old);
		DeleteObject(bmp);
		DeleteDC(mem);
	}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		if (items == nullptr) return DefWindowProcW(hwnd, msg, wp, lp);
		const POINT p = { GET_X_LPARAM(lp), GET_Y_LPARAM(lp) };

		switch (msg)
		{
		case WM_GETDLGCODE: return DLGC_WANTARROWS | DLGC_WANTCHARS;
		case WM_LBUTTONDOWN:
		{
			SetFocus(hwnd);
			if (PageClick(p)) return 0;
			const int slot = ItemAt(p);
			Select(slot);
			if (slot >= 0 && !(*items)[slot].empty())
			{
				const RECT r = ItemRect(slot);
				m_grab = { p.x - r.left, p.y - r.top };
				m_down = p;
				m_mouse = p;
				m_press = true;
				SetCapture(hwnd);
			}
			return 0;
		}
		case WM_MOUSEMOVE:
		{
			m_mouse = p;
			if (m_press && !m_drag && (abs(p.x - m_down.x) > S(4) || abs(p.y - m_down.y) > S(4))) m_drag = true;
			if (m_drag && PageAt(p) >= 0) m_page = PageAt(p);
			const int hover = m_drag ? -1 : ItemAt(p);
			if (m_drag || hover != m_hover) { m_hover = hover; Refresh(); }
			TRACKMOUSEEVENT tm = { sizeof(tm), TME_LEAVE, hwnd, 0 };
			TrackMouseEvent(&tm);
			return 0;
		}
		case WM_MOUSELEAVE:
			m_hover = -1;
			Refresh();
			return 0;
		case WM_LBUTTONUP:
		{
			const bool drag = m_drag;
			m_press = m_drag = false;
			ReleaseCapture();
			if (drag) Drop(p);
			Refresh();
			return 0;
		}
		case WM_CAPTURECHANGED:
			m_press = m_drag = false;
			return 0;
		case WM_LBUTTONDBLCLK:
		{
			const int slot = ItemAt(p);
			if (slot >= 0 && (*items)[slot].empty() && onAdd) onAdd(slot);
			return 0;
		}
		case WM_RBUTTONUP:
			SetFocus(hwnd);
			Menu(p);
			return 0;
		case WM_KEYDOWN:
			if (wp == VK_DELETE) Remove();
			else if (wp == 'C' && GetKeyState(VK_CONTROL) < 0) Copy();
			else if (wp == 'V' && GetKeyState(VK_CONTROL) < 0) Paste(selected);
			return 0;
		}
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

	void Remove()
	{
		if (selected < 0 || (*items)[selected].empty()) return;
		(*items)[selected].clear();
		Changed();
	}

	void Copy()
	{
		if (selected < 0 || (*items)[selected].empty()) return;
		clipboard = (*items)[selected];
		Say(L"Copiado: " + data->ItemName(clipboard.type()) + L" (a copia recebe serial novo ao colar).");
	}

	// quem cola gera um serial novo (onPaste), para nao clonar item
	std::function<bool(Item &)> onNewSerial;

	void Paste(int slot)
	{
		if (clipboard.empty()) return;
		Item it = clipboard;
		if (slot < 0 || !(*items)[slot].empty() || !Fits(slot, it, -1)) slot = FreeSlot(it);
		if (slot < 0) { Say(L"Sem espaco livre para colar."); return; }
		if (onNewSerial && !onNewSerial(it)) return;
		(*items)[slot] = it;
		selected = slot;
		Changed();
	}

	void Select(int slot)
	{
		Build();
		if (EquipOf(slot)) { if (Compact()) m_page = 0; }
		else
			for (const Block & b : m_blocks)
				if (!b.equip && b.page >= 0 && slot >= b.first && slot < b.first + b.cols * b.rows) m_page = b.page;
		selected = slot;
		Refresh();
		if (onSelect) onSelect();
	}

private:
	struct Block
	{
		int first, cols, rows;
		double x, y;
		const wchar_t * title;
		int page = -1;		// -1 = sempre visivel
		bool equip = false, shop = false;
	};
	struct Equip { int slot; double x, y, w, h; const wchar_t * label; };

	mutable std::vector<Block> m_blocks;
	mutable std::vector<Equip> m_equip;
	mutable int m_page = 0;
	int m_hover = -1;
	bool m_press = false, m_drag = false;
	POINT m_down{}, m_mouse{}, m_grab{};

	void Say(const wstring & s) { if (onMessage) onMessage(s); }

	void Changed()
	{
		Refresh();
		if (onChanged) onChanged();
		if (onSelect) onSelect();
	}

	void Build() const
	{
		m_blocks.clear();
		m_equip.clear();
		const bool compact = Compact();
		if (m_page >= Pages()) m_page = 0;
		if (mode == WAREHOUSE)
		{
			m_blocks.push_back({ 0, 8, 15, 0, 0.7, L"Warehouse", compact ? 0 : -1 });
			m_blocks.push_back({ 120, 8, 15, compact ? 0.0 : 8.6, 0.7, L"Warehouse (expanded)", compact ? 1 : -1 });
			return;
		}
		m_equip = {
			{ 8, 0, 0, 2, 2, L"Pet" }, { 237, 2, 0, 1, 1, L"Earring" }, { 2, 3, 0, 2, 2, L"Helm" }, { 238, 5, 0, 1, 1, L"Earring" },
			{ 7, 6, 0, 2, 2, L"Wings" }, { 9, 2, 1, 1, 1, L"Pendant" }, { 236, 5, 1, 1, 1, L"Penta" }, { 0, 0, 2, 2, 3, L"Weapon" },
			{ 3, 3, 2, 2, 3, L"Armor" }, { 1, 6, 2, 2, 3, L"Shield" }, { 10, 2, 5, 1, 1, L"Ring" }, { 11, 5, 5, 1, 1, L"Ring" },
			{ 5, 0, 5, 2, 2, L"Gloves" }, { 4, 3, 5, 2, 2, L"Pants" }, { 6, 6, 5, 2, 2, L"Boots" } };
		const int main = compact ? 0 : -1, first = compact ? 1 : 0;
		const double right = compact ? 0.0 : 8.6;
		m_blocks.push_back({ 0, 12, 1, 0, 0.7, L"Equipment", main, true });
		m_blocks.push_back({ 236, 3, 1, 0, 0.7, L"", main, true });
		m_blocks.push_back({ 12, 8, 8, 0, 8.4, L"Inventory", main });
		m_blocks.push_back({ 76, 8, 4, right, 0.7, L"Extension 1", first });
		m_blocks.push_back({ 108, 8, 4, right, 5.4, L"Extension 2", first });
		m_blocks.push_back({ 140, 8, 4, right, 10.1, L"Extension 3", first });
		m_blocks.push_back({ 172, 8, 4, right, 0.7, L"Extension 4", first + 1 });
		m_blocks.push_back({ 204, 8, 4, right, 5.4, L"Personal Shop", first + 1, false, true });
	}

	// tela estreita: em vez de duas colunas, uma pagina por vez (celulas bem maiores)
	bool Compact() const { return Client().right < S(440); }
	int Pages() const { return mode == WAREHOUSE ? (Compact() ? 2 : 1) : (Compact() ? 3 : 2); }
	bool Visible(const Block & b) const { return b.page < 0 || b.page == m_page; }
	bool EquipVisible() const { return !Compact() || m_page == 0; }

	const wchar_t * PageName(int page) const
	{
		if (mode == WAREHOUSE) return page == 0 ? L"Warehouse" : L"Expanded";
		if (Compact()) return page == 0 ? L"Main" : page == 1 ? L"Ext. 1-3" : L"Ext.4 / Shop";
		return page == 0 ? L"Extensions 1-3" : L"Ext. 4 / Shop";
	}

	double Unit() const
	{
		const RECT r = Client();
		const bool compact = Compact();
		const double wu = compact ? 8.1 : 16.6;
		const double hu = mode == WAREHOUSE ? (compact ? 17.0 : 15.8) : (compact ? 17.6 : 16.5);
		return std::max(8.0, std::min((r.right - 4) / wu, (r.bottom - 4) / hu));
	}

	RECT Cells(double x, double y, double w, double h) const
	{
		const double u = Unit();
		return { (LONG)(2 + x * u), (LONG)(2 + y * u), (LONG)(2 + (x + w) * u), (LONG)(2 + (y + h) * u) };
	}

	const Equip * EquipOf(int slot) const
	{
		for (const Equip & e : m_equip)
			if (e.slot == slot) return &e;
		return nullptr;
	}

	const Block * BlockOf(int slot) const
	{
		Build();
		if (mode == INVENTORY && (slot < 12 || slot >= 236)) return &m_blocks[0];
		for (const Block & b : m_blocks)
			if (!b.equip && slot >= b.first && slot < b.first + b.cols * b.rows) return &b;
		return nullptr;
	}

	// retangulo do item (ou da celula, se vazio). Vazio = fora da pagina visivel.
	RECT ItemRect(int slot) const
	{
		Build();
		if (const Equip * e = EquipOf(slot)) return EquipVisible() ? Cells(e->x, e->y + 0.7, e->w, e->h) : RECT{ 0, 0, 0, 0 };
		for (const Block & b : m_blocks)
		{
			if (b.equip || !Visible(b) || slot < b.first || slot >= b.first + b.cols * b.rows) continue;
			int w = 1, h = 1;
			if (!(*items)[slot].empty()) SizeOf((*items)[slot], w, h);
			return Cells(b.x + (slot - b.first) % b.cols, b.y + (slot - b.first) / b.cols, w, h);
		}
		return { 0, 0, 0, 0 };
	}

	int CellAt(POINT p) const
	{
		Build();
		for (const Equip & e : m_equip)
		{
			if (!EquipVisible()) break;
			const RECT r = Cells(e.x, e.y + 0.7, e.w, e.h);
			if (PtInRect(&r, p)) return e.slot < (int)items->size() ? e.slot : -1;
		}
		for (const Block & b : m_blocks)
		{
			if (b.equip || !Visible(b)) continue;
			const RECT r = Cells(b.x, b.y, b.cols, b.rows);
			if (!PtInRect(&r, p)) continue;
			const int c = (int)((p.x - r.left) / Unit()), row = (int)((p.y - r.top) / Unit());
			const int s = b.first + std::min(row, b.rows - 1) * b.cols + std::min(c, b.cols - 1);
			return s < (int)items->size() ? s : -1;
		}
		return -1;
	}

	// slot do item que cobre o ponto (ou a celula vazia)
	int ItemAt(POINT p) const
	{
		const int cell = CellAt(p);
		if (cell >= 0 && !(*items)[cell].empty()) return cell;
		for (int s = 0; s < (int)items->size(); ++s)
		{
			if ((*items)[s].empty()) continue;
			const RECT r = ItemRect(s);
			if (PtInRect(&r, p)) return s;
		}
		return cell;
	}

	RECT PageButton(int page) const
	{
		if (!Compact()) return Cells(8.6 + page * 4.0, 15.1, 3.8, 0.9);
		const double w = 8.0 / Pages();
		return Cells(page * w, mode == WAREHOUSE ? 15.9 : 16.6, w - 0.1, 0.9);
	}

	int PageAt(POINT p) const
	{
		Build();
		for (int i = 0; Pages() > 1 && i < Pages(); ++i)
		{
			const RECT r = PageButton(i);
			if (PtInRect(&r, p)) return i;
		}
		return -1;
	}

	bool PageClick(POINT p)
	{
		const int page = PageAt(p);
		if (page < 0) return false;
		m_page = page;
		selected = -1;
		Refresh();
		if (onSelect) onSelect();
		return true;
	}

	void DrawItem(HDC dc, const Item & it, RECT r, bool sel) const
	{
		InflateRect(&r, -1, -1);
		const COLORREF c = ItemColor(it, *data);
		Fill(dc, r, RGB(GetRValue(c) / 7 + 24, GetGValue(c) / 7 + 26, GetBValue(c) / 7 + 34));
		Frame(dc, r, sel ? theme::Gold : RGB(GetRValue(c) / 2, GetGValue(c) / 2, GetBValue(c) / 2));
		if (sel) { RECT in = r; InflateRect(&in, -1, -1); Frame(dc, in, theme::Gold); }
		RECT t = r;
		InflateRect(&t, -S(2), -S(1));
		const bool tiny = (t.right - t.left) < S(46);
		Text(dc, data->ItemName(it.type()), t, c, theme::res.tiny, DT_CENTER | DT_WORDBREAK | DT_END_ELLIPSIS | DT_EDITCONTROL);
		wstring mark;
		if (it.level() > 0) mark = L"+" + ToStr(it.level());
		const ItemInfo * info = data->Find(it.type());
		if (info && info->maxStack > 0) mark = L"x" + ToStr(it.durability());
		if (!tiny && it.option() > 0) mark += L" o" + ToStr(it.option() * 4);
		if (!tiny && it.luck()) mark += L" L";
		if (!mark.empty()) Text(dc, mark, t, theme::Text, theme::res.tiny, DT_RIGHT | DT_BOTTOM | DT_SINGLELINE);
	}

	void Draw(HDC dc)
	{
		Build();
		for (const Block & b : m_blocks)
		{
			if (b.title[0] == 0 || !Visible(b)) continue;
			RECT t = Cells(b.x, b.y - 0.65, 8, 0.6);
			Text(dc, b.title, t, theme::Gold, theme::res.bold);
			if (b.equip) continue;
			for (int y = 0; y < b.rows; ++y)
				for (int x = 0; x < b.cols; ++x)
				{
					RECT cell = Cells(b.x + x, b.y + y, 1, 1);
					InflateRect(&cell, -1, -1);
					Fill(dc, cell, theme::Card);
				}
		}
		for (const Equip & e : m_equip)
		{
			if (!EquipVisible()) break;
			RECT r = Cells(e.x, e.y + 0.7, e.w, e.h);
			InflateRect(&r, -2, -2);
			Fill(dc, r, theme::Card);
			Frame(dc, r, e.slot == selected ? theme::Gold : theme::Line);
			Text(dc, e.label, r, theme::Muted, theme::res.tiny, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}
		for (int s = 0; s < (int)items->size(); ++s)
		{
			if ((*items)[s].empty()) continue;
			const RECT r = ItemRect(s);
			if (r.right > r.left) DrawItem(dc, (*items)[s], r, s == selected);
		}
		if (selected >= 0 && selected < (int)items->size() && (*items)[selected].empty() && !EquipOf(selected))
		{
			const RECT r = ItemRect(selected);
			if (r.right > r.left) Frame(dc, r, theme::Gold);
		}
		for (int i = 0; Pages() > 1 && i < Pages(); ++i)
		{
			const RECT r = PageButton(i);
			Fill(dc, r, m_page == i ? theme::GoldDark : theme::Field);
			Text(dc, PageName(i), r, theme::Text, theme::res.tiny, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
		}

		if (m_drag && selected >= 0)
		{
			const Item & it = (*items)[selected];
			int w, h;
			SizeOf(it, w, h);
			const int target = Target(m_mouse);
			if (target >= 0)
			{
				const Equip * e = EquipOf(target);
				const Block * b = BlockOf(target);
				RECT r = e ? Cells(e->x, e->y + 0.7, e->w, e->h)
					: Cells(b->x + (target - b->first) % b->cols, b->y + (target - b->first) / b->cols, w, h);
				const COLORREF c = Fits(target, it, selected) ? theme::Green : theme::Red;
				Frame(dc, r, c);
				InflateRect(&r, -1, -1);
				Frame(dc, r, c);
			}
			const double u = Unit();
			const RECT g = { m_mouse.x - m_grab.x, m_mouse.y - m_grab.y, (LONG)(m_mouse.x - m_grab.x + w * u), (LONG)(m_mouse.y - m_grab.y + h * u) };
			DrawItem(dc, it, g, true);
		}
		else if (m_hover >= 0 && m_hover < (int)items->size() && !(*items)[m_hover].empty())
		{
			Tooltip(dc, (*items)[m_hover], m_hover);
		}
	}

	void Tooltip(HDC dc, const Item & it, int slot) const
	{
		std::vector<std::pair<wstring, COLORREF>> lines = { { ItemSummary(it, *data), ItemColor(it, *data) },
			{ L"Item " + ToStr(it.group()) + L"-" + ToStr(it.index()) + L"   slot " + ToStr(slot), theme::Muted },
			{ L"Durability " + ToStr(it.durability()) + L"   serial " + std::to_wstring(it.serial()), theme::Muted } };
		int exc = 0;
		for (int b = 0; b < 6; ++b)
			if (data->ExcellentBits(it) & (1 << b)) ++exc;
		if (exc) lines.push_back({ ToStr(exc) + L" Excellent option(s)", theme::Green });
		if (it.option380()) lines.push_back({ L"380 Option", theme::Purple });

		const int w = S(270), h = (int)lines.size() * S(18) + S(12);
		const RECT c = Client();
		int x = m_mouse.x + S(16), y = m_mouse.y + S(16);
		if (x + w > c.right) x = std::max<int>(0, m_mouse.x - w - S(8));
		if (y + h > c.bottom) y = std::max<int>(0, m_mouse.y - h - S(8));
		RECT box = { x, y, x + w, y + h };
		Fill(dc, box, RGB(8, 9, 13));
		Frame(dc, box, theme::Gold);
		for (size_t i = 0; i < lines.size(); ++i)
		{
			const RECT r = { x + S(8), y + S(6) + (int)i * S(18), x + w - S(8), y + S(24) + (int)i * S(18) };
			Text(dc, lines[i].first, r, lines[i].second, i == 0 ? theme::res.bold : theme::res.font);
		}
	}

	// celula de destino do arraste (canto superior esquerdo do item)
	int Target(POINT p) const
	{
		const int cell = CellAt(p);
		if (cell >= 0 && EquipOf(cell)) return cell;
		const double u = Unit();
		const POINT corner = { (LONG)(p.x - m_grab.x + u / 2), (LONG)(p.y - m_grab.y + u / 2) };
		const int t = CellAt(corner);
		return (t >= 0 && !EquipOf(t)) ? t : -1;
	}

	void Drop(POINT p)
	{
		const int target = Target(p);
		if (target < 0 || selected < 0 || target == selected) return;
		wstring why;
		if (!Fits(target, (*items)[selected], selected, &why)) { Say(why); return; }
		const Item it = (*items)[selected];
		(*items)[selected].clear();
		(*items)[target] = it;
		selected = target;
		Changed();
	}

	void Menu(POINT p)
	{
		const int slot = ItemAt(p);
		if (slot < 0) return;
		Select(slot);
		const bool empty = (*items)[slot].empty();
		HMENU m = CreatePopupMenu();
		if (empty)
		{
			AppendMenuW(m, MF_STRING, 1, L"Adicionar item...");
			AppendMenuW(m, clipboard.empty() ? MF_GRAYED : MF_STRING, 3, L"Colar\tCtrl+V");
		}
		else
		{
			AppendMenuW(m, MF_STRING, 2, L"Copiar\tCtrl+C");
			AppendMenuW(m, MF_STRING, 5, L"Duplicar (serial novo)");
			AppendMenuW(m, MF_SEPARATOR, 0, nullptr);
			AppendMenuW(m, MF_STRING, 4, L"Excluir\tDel");
		}
		POINT screen = p;
		ClientToScreen(hwnd, &screen);
		const int cmd = TrackPopupMenu(m, TPM_RETURNCMD | TPM_RIGHTBUTTON, screen.x, screen.y, 0, hwnd, nullptr);
		DestroyMenu(m);
		if (cmd == 1 && onAdd) onAdd(slot);
		else if (cmd == 2) Copy();
		else if (cmd == 3) Paste(slot);
		else if (cmd == 4) Remove();
		else if (cmd == 5) { Copy(); Paste(-1); }
	}
};

// ------------------------------------------------------------------ painel de propriedades do item
class ItemPanel : public Panel
{
public:
	const GameData * data = nullptr;
	Item * item = nullptr;
	std::function<void()> onChanged, onReplace, onRemove, onSerial;
	std::function<void()> onSync;	// replica as opcoes nas outras pecas do set (so no inventario / bau)

	bool SyncSet() const { return Button_GetCheck(setAll) == BST_CHECKED; }

	void Build()
	{
		back = theme::Card;
		title = Label(L"Nenhum item selecionado", false, theme::res.bold);
		subtitle = Label(L"");
		setAll = Check(L"Aplicar opcoes no set inteiro");
		OnChange(setAll, [this] { if (SyncSet() && Editable() && onSync) onSync(); });
		lLevel = Label(L"Level");
		level = Combo();
		std::vector<wstring> levels;
		for (int i = 0; i <= 15; ++i) levels.push_back(L"+" + ToStr(i));
		FillCombo(level, levels);
		lOption = Label(L"Option");
		option = Combo();
		std::vector<wstring> opts;
		for (int i = 0; i <= 7; ++i) opts.push_back(L"+" + ToStr(i * 4));
		FillCombo(option, opts);
		lType = Label(L"Wing option type");
		type = Combo();
		OnChange(type, [this]
		{
			const int sel = ComboSel(type);
			if (!Editable() || sel < 0 || sel >= (int)m_types.size()) return;
			int mask = 0;
			for (int bits : m_types) mask |= bits;
			item->setExcellent((item->excellent() & ~mask) | m_types[sel]);
			Changed();
		});
		luck = Check(L"Luck");
		skill = Check(L"Skill");
		o380 = Check(L"380 Option");
		lDur = Label(L"Durability / amount");
		dur = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		durMax = Button(L"Max", [this]
		{
			if (!item || item->empty()) return;
			item->setDurability(data->MaxDurability(item->type(), item->level(), item->excellent() != 0, item->ancient() != 0));
			Changed();
		});
		lExc = Label(L"Excellent options");
		for (int i = 0; i < 6; ++i) exc[i] = Check(L"");
		lAnc = Label(L"Ancient (set)");
		ancient = Combo();
		lHarm = Label(L"Harmony / bonus socket (byte 10)");
		harmony = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		lSock = Label(L"Sockets");
		for (int i = 0; i < 5; ++i) sock[i] = Combo();
		lSerial = Label(L"Serial");
		serial = Edit(ES_AUTOHSCROLL | ES_READONLY);
		newSerial = Button(L"Novo", [this] { if (onSerial) onSerial(); });
		lRaw = Label(L"32 bytes (hex) - edicao avancada: cole e clique Aplicar");
		raw = Edit(ES_AUTOHSCROLL);
		SendMessageW(raw, WM_SETFONT, (WPARAM)theme::res.mono, TRUE);
		applyRaw = Button(L"Aplicar", [this]
		{
			const Bytes b = FromHex(Trim(GetText(raw)));
			if (!item || b.size() != ITEM_SIZE) { Info(hwnd, L"Sao 64 caracteres hexadecimais."); return; }
			std::memcpy(item->raw.data(), b.data(), ITEM_SIZE);
			Changed();
		});
		replace = Button(L"Trocar / adicionar item...", [this] { if (onReplace) onReplace(); }, 1);
		remove = Button(L"Remover", [this] { if (onRemove) onRemove(); }, 2);

		OnChange(level, [this] { if (Editable()) { KeepFull([this] { item->setLevel(ComboSel(level)); }); Changed(); } });
		OnChange(option, [this] { if (Editable()) { item->setOption(ComboSel(option)); Changed(); } });
		OnChange(luck, [this] { if (Editable()) { item->setLuck(Button_GetCheck(luck) == BST_CHECKED); Changed(); } });
		OnChange(skill, [this] { if (Editable()) { item->setSkill(Button_GetCheck(skill) == BST_CHECKED); Changed(); } });
		OnChange(o380, [this] { if (Editable()) { item->setOption380(Button_GetCheck(o380) == BST_CHECKED); Changed(); } });
		OnChange(dur, [this]
		{
			if (!Editable()) return;
			item->setDurability(std::min<int>(255, (int)ToInt(GetText(dur))));
			if (onChanged) onChanged();
		});
		OnChange(harmony, [this]
		{
			if (!Editable()) return;
			item->setHarmony(std::min<int>(255, (int)ToInt(GetText(harmony))));
			if (onChanged) onChanged();
			if (SyncSet() && onSync) onSync();
		});
		for (int i = 0; i < 6; ++i)
			OnChange(exc[i], [this, i]
			{
				if (!Editable()) return;
				const int bit = 1 << i;
				KeepFull([this, i, bit] { item->setExcellent(Button_GetCheck(exc[i]) == BST_CHECKED ? item->excellent() | bit : item->excellent() & ~bit); });
				Changed();
			});
		OnChange(ancient, [this]
		{
			const int sel = ComboSel(ancient);
			if (Editable() && sel >= 0 && sel < (int)m_ancient.size()) { KeepFull([this, sel] { item->setAncient(m_ancient[sel]); }); Changed(); }
		});
		for (int i = 0; i < 5; ++i)
			OnChange(sock[i], [this, i]
			{
				const int sel = ComboSel(sock[i]);
				if (Editable() && sel >= 0 && sel < (int)m_sockets.size())
				{
					item->setSocket(i, m_sockets[sel]);
					if (m_sockets[sel] != 0xFF && item->harmony() == 0) item->setHarmony(0xFF);
					Changed();
				}
			});
		Set(nullptr);
	}

	void Set(Item * it)
	{
		item = it;
		m_loading = true;
		const bool has = item && !item->empty();
		const ItemInfo * info = has ? data->Find(item->type()) : nullptr;

		SetText(title, has ? ItemSummary(*item, *data) : item ? L"Espaco vazio" : L"Nenhum item selecionado");
		SetText(subtitle, !has ? L"Duplo clique num espaco vazio para adicionar." :
			L"Item " + ToStr(item->group()) + L"-" + ToStr(item->index()) +
			(info ? L"  |  " + ToStr(info->width) + L"x" + ToStr(info->height) + L"  |  dur. maxima " +
				ToStr(data->MaxDurability(item->type(), item->level(), item->excellent() != 0, item->ancient() != 0)) : L"  |  fora do ItemList.xml"));

		for (HWND h : { level, option, luck, skill, o380, dur, durMax, ancient, harmony, serial, newSerial }) EnableWindow(h, has);
		for (HWND h : exc) EnableWindow(h, has);
		for (HWND h : sock) EnableWindow(h, has);
		EnableWindow(remove, has);
		// 380: so onde o servidor aceita (marcado fica liberado, para poder desmarcar)
		EnableWindow(o380, has && (data->Can380(item->type()) || item->option380()));
		ShowWindow(setAll, onSync ? SW_SHOW : SW_HIDE);
		EnableWindow(setAll, has && !data->SetPieces(item->type()).empty());
		EnableWindow(replace, item != nullptr);
		EnableWindow(raw, item != nullptr);
		EnableWindow(applyRaw, item != nullptr);

		SendMessageW(level, CB_SETCURSEL, has ? item->level() : -1, 0);
		SendMessageW(option, CB_SETCURSEL, has ? item->option() : -1, 0);
		Button_SetCheck(luck, has && item->luck());
		Button_SetCheck(skill, has && item->skill());
		Button_SetCheck(o380, has && item->option380());
		if (GetFocus() != dur) SetText(dur, has ? ToStr(item->durability()) : L"");
		if (GetFocus() != harmony) SetText(harmony, has ? ToStr(item->harmony()) : L"");

		static const wchar_t * weapon[6] = { L"Mana/8 per kill", L"Life/8 per kill", L"Attack Speed +7", L"Damage +2%", L"Damage +lvl/20", L"Exc. Damage +10%" };
		static const wchar_t * armor[6] = { L"Zen +30%", L"Def. Rate +10%", L"Reflect +5%", L"Dmg Decrease +4%", L"Max Mana +4%", L"Max HP +4%" };
		const int g = has ? item->group() : -1;
		m_wing = has && data->IsWing(item->type());
		const std::array<wstring, 6> wing = m_wing ? data->WingExcellent(item->type()) : std::array<wstring, 6>();
		m_excCount = 0;
		for (int i = 0; i < 6; ++i)
		{
			const wstring label = m_wing ? wing[i] : g >= 0 && g <= 5 ? wstring(weapon[i]) : g >= 6 && g <= 11 ? wstring(armor[i]) :
				L"Excellent " + ToStr(i + 1);
			m_excShown[i] = !label.empty();
			if (m_excShown[i]) ++m_excCount;
			SetText(exc[i], label);
			ShowWindow(exc[i], m_excShown[i] ? SW_SHOW : SW_HIDE);
			Button_SetCheck(exc[i], has && (item->excellent() & (1 << i)) != 0);
			InvalidateRect(exc[i], nullptr, TRUE);
		}
		ShowWindow(lExc, m_excCount ? SW_SHOW : SW_HIDE);

		// asa: o que o adicional faz
		std::vector<wstring> typeNames;
		m_types.clear();
		int typeSel = -1;
		if (m_wing)
			for (const auto & c : GameData::WingAdditional(item->type()))
			{
				if (typeSel < 0 && (c.first == 0 || (item->excellent() & c.first))) typeSel = (int)m_types.size();
				m_types.push_back(c.first);
				typeNames.push_back(c.second);
			}
		FillCombo(type, typeNames, typeSel);
		EnableWindow(type, m_types.size() > 1);
		ShowWindow(lType, m_types.empty() ? SW_HIDE : SW_SHOW);
		ShowWindow(type, m_types.empty() ? SW_HIDE : SW_SHOW);

		FillAncient(info, has ? item->ancient() : 0);
		for (int i = 0; i < 5; ++i) FillSocket(sock[i], has ? item->socket(i) : 0xFF, i == 0);
		SetText(serial, has ? std::to_wstring(item->serial()) : L"");
		SetText(raw, item ? Hex(item->raw.data(), ITEM_SIZE) : L"");
		m_loading = false;
		Layout();	// asas mudam quais campos aparecem
	}

	void Layout() override
	{
		if (!title) return;
		const RECT r = Client();
		const int x = S(12), w = r.right - S(24), half = (w - S(10)) / 2;
		int y = S(10) - m_scroll;
		auto line = [&](HWND h, int height) { Place(h, x, y, w, height); y += height + S(2); };
		line(title, S(19));
		line(subtitle, S(17));
		y += S(4);
		const bool withSet = (bool)onSync;
		if (withSet) { Place(setAll, x, y, w, S(20)); y += S(24); }
		Place(lLevel, x, y, half, S(16)); Place(lOption, x + half + S(10), y, half, S(16)); y += S(17);
		Place(level, x, y, half, S(300)); Place(option, x + half + S(10), y, half, S(300)); y += S(28);
		const int third = w / 3;
		Place(luck, x, y, third, S(20)); Place(skill, x + third, y, third, S(20)); Place(o380, x + third * 2, y, third, S(20)); y += S(24);
		line(lDur, S(16));
		Place(dur, x + S(3), y + S(3), half - S(6), S(18)); Place(durMax, x + half + S(10), y, S(56), S(24)); y += S(30);
		if (!m_types.empty())
		{
			line(lType, S(16));
			Place(type, x, y, w, S(200)); y += S(28);
		}
		if (m_excCount) line(lExc, S(16));
		if (m_wing)		// textos das asas sao longos: uma coluna
		{
			for (int i = 5; i >= 0; --i)
				if (m_excShown[i]) { Place(exc[i], x, y, w, S(19)); y += S(20); }
			y += S(4);
		}
		else
		{
			for (int i = 0; i < 6; ++i) Place(exc[i], x + (i % 2) * (half + S(10)), y + (i / 2) * S(20), half, S(19));
			y += S(64);
		}
		line(lAnc, S(16));
		Place(ancient, x, y, w, S(300)); y += S(28);
		line(lHarm, S(16));
		Place(harmony, x + S(3), y + S(3), half - S(6), S(18)); y += S(28);
		line(lSock, S(16));
		for (int i = 0; i < 5; ++i) { Place(sock[i], x, y, w, S(300)); y += S(25); }
		line(lSerial, S(16));
		Place(serial, x + S(3), y + S(3), w - S(70), S(18)); Place(newSerial, x + w - S(56), y, S(56), S(24)); y += S(30);
		line(lRaw, S(16));
		Place(raw, x + S(3), y + S(3), w - S(70), S(18)); Place(applyRaw, x + w - S(56), y, S(56), S(24)); y += S(34);
		Place(replace, x, y, w - S(96), S(30)); Place(remove, x + w - S(86), y, S(86), S(30));
		Scrollable(y + m_scroll + S(40));
	}

private:
	HWND setAll{}, title{}, subtitle{}, lLevel{}, level{}, lOption{}, option{}, luck{}, skill{}, o380{}, lDur{}, dur{}, durMax{}, lExc{}, exc[6]{},
		lAnc{}, ancient{}, lHarm{}, harmony{}, lSock{}, sock[5]{}, lSerial{}, serial{}, newSerial{}, lRaw{}, raw{}, applyRaw{}, replace{}, remove{};
	HWND lType{}, type{};
	std::vector<int> m_ancient, m_sockets, m_types;
	bool m_excShown[6] = {};
	bool m_loading = false, m_wing = false;
	int m_excCount = 6;

	bool Editable() const { return !m_loading && item && !item->empty(); }

	void Changed()
	{
		Set(item);
		if (onChanged) onChanged();
		if (SyncSet() && onSync) onSync();
	}

	// item inteiro continua inteiro quando nivel / excelente / ancient mudam a durabilidade maxima
	void KeepFull(const std::function<void()> & change)
	{
		auto max = [this] { return data->MaxDurability(item->type(), item->level(), item->excellent() != 0, item->ancient() != 0); };
		const bool full = item->durability() >= max();
		change();
		if (full) item->setDurability(max());
	}

	void FillAncient(const ItemInfo * info, int current)
	{
		std::vector<wstring> names = { L"Nenhum" };
		m_ancient = { 0 };
		if (info)
		{
			for (int tier = 0; tier < 2; ++tier)
			{
				if (info->setId[tier] <= 0) continue;
				auto it = data->setNames.find(info->setId[tier]);
				const wstring set = it == data->setNames.end() ? L"Set " + ToStr(info->setId[tier]) : it->second;
				for (int stamina = 1; stamina <= 2; ++stamina)
				{
					m_ancient.push_back((tier + 1) | (stamina << 2));
					names.push_back(set + L"  (+" + ToStr(stamina * 5) + L" stamina)");
				}
			}
		}
		if (std::find(m_ancient.begin(), m_ancient.end(), current) == m_ancient.end())
		{
			m_ancient.push_back(current);
			names.push_back(L"valor " + ToStr(current));
		}
		FillCombo(ancient, names, (int)(std::find(m_ancient.begin(), m_ancient.end(), current) - m_ancient.begin()));
	}

	void FillSocket(HWND h, int current, bool rebuild)
	{
		std::vector<int> values = { 0xFF, 0xFE };
		std::vector<wstring> names = { L"No socket", L"Empty socket" };
		for (const auto & kv : data->sockets) { values.push_back(kv.first); names.push_back(kv.second); }
		if (std::find(values.begin(), values.end(), current) == values.end())
		{
			values.push_back(current);
			names.push_back(L"valor " + ToStr(current));
		}
		const int sel = (int)(std::find(values.begin(), values.end(), current) - values.begin());
		FillCombo(h, names, sel);
		if (rebuild) m_sockets = values;
		else if (values.size() > m_sockets.size()) m_sockets = values;
	}
};

// ------------------------------------------------------------------ seletor de itens (modal)
class ItemPicker : public Panel
{
public:
	// devolve o tipo escolhido ou -1
	// slot = espaco de equipamento clicado (o seletor ja abre na categoria dele)
	static int Pick(HWND owner, const GameData & data, int classBase = -1, int slot = -1)
	{
		if (data.items.empty()) { Error(owner, L"ItemList.xml nao carregado. Configure a pasta IGCData em Conexao."); return -1; }
		ItemPicker p;
		p.Open(owner, data, classBase, slot);
		EnableWindow(owner, FALSE);
		SetFocus(p.search);

		MSG msg;
		while (!p.done && GetMessageW(&msg, nullptr, 0, 0) > 0)
		{
			if (msg.message == WM_KEYDOWN && (msg.hwnd == p.hwnd || IsChild(p.hwnd, msg.hwnd)))
			{
				if (msg.wParam == VK_ESCAPE) { p.done = true; continue; }
				if (msg.wParam == VK_RETURN) { p.Accept(); continue; }
			}
			if (!IsDialogMessageW(p.hwnd, &msg)) { TranslateMessage(&msg); DispatchMessageW(&msg); }
		}
		EnableWindow(owner, TRUE);
		SetForegroundWindow(owner);
		DestroyWindow(p.hwnd);
		return p.result;
	}

	void Open(HWND owner, const GameData & source, int classBase, int slot)
	{
		data = &source;
		back = theme::Card;
		RECT o;
		GetWindowRect(owner, &o);
		Create(nullptr, WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_CLIPCHILDREN, L"Escolher item", WS_EX_CONTROLPARENT | WS_EX_DLGMODALFRAME);
		SetWindowLongPtrW(hwnd, GWLP_HWNDPARENT, (LONG_PTR)owner);
		BOOL dark = TRUE;
		DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
		SetWindowPos(hwnd, nullptr, (o.left + o.right) / 2 - S(290), (o.top + o.bottom) / 2 - S(280), S(580), S(560), SWP_NOZORDER);
		Build(classBase, slot);
		Show(true);
	}

	void Layout() override
	{
		if (!search) return;
		const RECT r = Client();
		const int x = S(12), w = r.right - S(24);
		Place(section, x, S(12), w / 2 - S(5), S(400));
		Place(cls, x + w / 2 + S(5), S(12), w / 2 - S(5), S(400));
		Place(search, x + S(3), S(47), w - S(6), S(20));
		Place(list.hwnd, x, S(78), w, r.bottom - S(78) - S(52));
		Place(ok, r.right - S(222), r.bottom - S(40), S(100), S(30));
		Place(cancel, r.right - S(112), r.bottom - S(40), S(100), S(30));
	}

	void OnNotify(NMHDR * n) override
	{
		list.Handle(n, nullptr, [this](int) { Accept(); });
	}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		if (msg == WM_CLOSE) { done = true; return 0; }
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

private:
	const GameData * data = nullptr;
	HWND section{}, cls{}, search{}, ok{}, cancel{};
	List list;
	struct Category { wstring name; int group; std::vector<int> slots; };
	std::vector<Category> m_categories;
	std::vector<int> m_types;
	bool done = false;
	int result = -1;

	// os nomes de Section do ItemList.xml estao trocados (a secao "Wings and Orbs" tem pocoes e joias),
	// por isso as categorias sao montadas pelo espaco de equipamento e com nomes proprios
	void Build(int classBase, int slot)
	{
		static const wchar_t * groupName[] = { L"Swords", L"Axes", L"Maces & Scepters", L"Spears", L"Bows & Crossbows", L"Staffs",
			L"Shields", L"Helms", L"Armors", L"Pants", L"Gloves", L"Boots", L"Group 12 (Wings, Pentagrams, Earrings...)",
			L"Group 13 (Pets, Rings, Pendants...)", L"Group 14 (Jewels, Potions, Boxes, Orbs...)", L"Scrolls", L"Muuns" };

		m_categories = { { L"All items", -1, {} }, { L"Wings & Capes", -1, { 7 } }, { L"Weapons & Shields", -1, { 0, 1 } },
			{ L"Pets", -1, { 8 } }, { L"Rings", -1, { 10, 11 } }, { L"Pendants", -1, { 9 } },
			{ L"Earrings", -1, { 237, 238 } }, { L"Pentagrams", -1, { 236 } } };
		for (const auto & g : data->groups)
			m_categories.push_back({ g.first < (int)_countof(groupName) ? wstring(groupName[g.first]) : L"Group " + ToStr(g.first), g.first, {} });

		// espaco clicado -> categoria
		int wantSlot = -1, wantGroup = -1;
		if (slot >= 2 && slot <= 6) wantGroup = slot + 5;	// elmo 7 ... botas 11
		else if (slot >= 0) wantSlot = slot;
		int select = 0;
		std::vector<wstring> names;
		for (size_t i = 0; i < m_categories.size(); ++i)
		{
			const Category & c = m_categories[i];
			names.push_back(c.name);
			if (select == 0 && ((wantGroup >= 0 && c.group == wantGroup) ||
				(wantSlot >= 0 && std::find(c.slots.begin(), c.slots.end(), wantSlot) != c.slots.end()))) select = (int)i;
		}
		section = Combo();
		FillCombo(section, names, select);
		cls = Combo();
		std::vector<wstring> classes = { L"All classes" };
		for (int i = 0; i < CLASS_COUNT; ++i) classes.push_back(ClassName(i));
		FillCombo(cls, classes, classBase + 1);
		search = Edit(ES_AUTOHSCROLL, L"Buscar pelo nome ou grupo-indice (ex.: 12-15)");
		list.Create(hwnd, { { L"Nome", 310 }, { L"Item", 70 }, { L"Tamanho", 70 }, { L"Dur.", 50 } });
		ok = Button(L"Escolher", [this] { Accept(); }, 1);
		cancel = Button(L"Cancelar", [this] { done = true; });
		OnChange(section, [this] { Fill(); });
		OnChange(cls, [this] { Fill(); });
		OnChange(search, [this] { Fill(); });
		Layout();	// a lista precisa ter tamanho antes de selecionar, senao fica rolada para fora da tela
		Fill();
	}

	void Fill()
	{
		SendMessageW(list.hwnd, WM_SETREDRAW, FALSE, 0);
		list.Clear();
		m_types.clear();
		const Category & category = m_categories[std::max(0, ComboSel(section))];
		const int base = ComboSel(cls) - 1;
		const wstring text = Lower(Trim(GetText(search)));

		for (const auto & kv : data->items)
		{
			const ItemInfo & i = kv.second;
			if (category.group >= 0 && i.type / 512 != category.group) continue;
			if (!category.slots.empty() && std::find(category.slots.begin(), category.slots.end(), i.slot) == category.slots.end()) continue;
			if (base >= 0 && i.classMask != 0 && !(i.classMask & (1u << base))) continue;
			const wstring code = ToStr(i.type / 512) + L"-" + ToStr(i.type % 512);
			if (!text.empty() && Lower(i.name).find(text) == wstring::npos && code != text) continue;
			list.Add({ i.name, code, ToStr(i.width) + L"x" + ToStr(i.height), ToStr(i.durability) });
			m_types.push_back(i.type);
		}
		SendMessageW(list.hwnd, WM_SETREDRAW, TRUE, 0);
		if (!m_types.empty()) list.Select(0);
	}

	void Accept()
	{
		const int sel = list.Selected();
		if (sel < 0 || sel >= (int)m_types.size()) return;
		result = m_types[sel];
		done = true;
	}
};
}
