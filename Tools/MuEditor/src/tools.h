// Demais modulos: localizar/duplicados, entregar item, classes iniciais, tabelas, manutencao.
#pragma once
#include "explorer.h"

namespace mu
{
// ------------------------------------------------------------------ localizar itens e duplicados
class FinderPage : public Page
{
public:
	const wchar_t * Title() const override { return L"Localizar itens"; }

	void Build() override
	{
		pick = Button(L"Escolher item...", [this]
		{
			const int t = ItemPicker::Pick(app->main, app->data);
			if (t >= 0) { type = t; SetText(chosen, app->data.ItemName(t)); }
		});
		any = Button(L"Qualquer", [this] { type = -1; SetText(chosen, L"(qualquer item)"); });
		chosen = Label(L"(qualquer item)", false, theme::res.bold);
		lLevel = Label(L"Nivel minimo");
		level = Combo();
		std::vector<wstring> levels;
		for (int i = 0; i <= 15; ++i) levels.push_back(L"+" + ToStr(i));
		FillCombo(level, levels);
		exc = Check(L"So excelentes");
		anc = Check(L"So ancient");
		serial = Edit(ES_NUMBER | ES_AUTOHSCROLL, L"Serial (opcional)");
		find = Button(L"Procurar", [this] { Find(); }, 1);
		dup = Button(L"Procurar duplicados", [this] { Duplicates(); }, 1);
		status = Label(L"Varre o inventario de todos os personagens e todos os baus.");
		list.Create(hwnd, { { L"Conta", 100 }, { L"Onde", 110 }, { L"Slot", 50 }, { L"Item", 330 }, { L"Serial", 110 }, { L"Dur.", 50 } });
		open = Button(L"Abrir no editor", [this] { OpenSelected(); });
		remove = Button(L"Remover este item", [this] { RemoveSelected(); }, 2);
	}

	void Reset() override
	{
		if (!built) return;
		results.clear();
		list.Clear();
	}

	void Layout() override
	{
		if (!status) return;
		const RECT r = Client();
		const int less = r.right < S(900) ? S(110) : 0;
		Place(pick, 0, 0, S(130), S(28));
		Place(any, S(136), 0, S(80), S(28));
		Place(chosen, S(228), S(6), S(260) - less, S(18));
		Place(lLevel, S(500) - less, S(6), S(80), S(18));
		Place(level, S(584) - less, S(2), S(70), S(300));
		Place(exc, S(668) - less, S(3), S(110), S(22));
		Place(anc, S(784) - less, S(3), S(100), S(22));
		Place(serial, S(3), S(43), S(200), S(18));
		Place(find, S(216), S(38), S(110), S(28));
		Place(dup, S(332), S(38), S(170), S(28));
		Place(status, S(516), S(44), r.right - S(516), S(18));
		Place(list.hwnd, 0, S(76), r.right, r.bottom - S(116));
		Place(open, 0, r.bottom - S(32), S(140), S(30));
		Place(remove, S(148), r.bottom - S(32), S(160), S(30));
	}

	void OnNotify(NMHDR * n) override { list.Handle(n, nullptr, [this](int) { OpenSelected(); }); }

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		LRESULT res = 0;
		if (msg == WM_NOTIFY && List::CustomDraw((NMHDR *)lp, list, res)) return res;
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

private:
	HWND pick{}, any{}, chosen{}, lLevel{}, level{}, exc{}, anc{}, serial{}, find{}, dup{}, status{}, open{}, remove{};
	List list;
	std::vector<FoundItem> results;
	int type = -1;
	bool duplicates = false;

	void Show()
	{
		SendMessageW(list.hwnd, WM_SETREDRAW, FALSE, 0);
		list.Clear();
		unsigned long long last = 0;
		bool alt = false;
		for (const FoundItem & f : results)
		{
			if (duplicates && f.item.serial() != last) { last = f.item.serial(); alt = !alt; }
			list.Add({ f.account, f.character.empty() ? L"(bau)" : f.character, ToStr(f.slot), ItemSummary(f.item, app->data),
				std::to_wstring(f.item.serial()), ToStr(f.item.durability()) },
				duplicates ? (alt ? theme::Red : theme::Gold) : ItemColor(f.item, app->data));
		}
		SendMessageW(list.hwnd, WM_SETREDRAW, TRUE, 0);
	}

	void Find()
	{
		if (!Ready()) return;
		ItemQuery q;
		q.type = type;
		q.minLevel = ComboSel(level);
		q.excellentOnly = Button_GetCheck(exc) == BST_CHECKED;
		q.ancientOnly = Button_GetCheck(anc) == BST_CHECKED;
		q.serial = _wcstoui64(GetText(serial).c_str(), nullptr, 10);
		SetCursor(LoadCursorW(nullptr, IDC_WAIT));
		duplicates = false;
		if (!app->repo.FindItems(q, results)) app->Failed(L"Falha ao varrer os itens.");
		Show();
		SetText(status, ToStr(results.size()) + L" item(ns) encontrado(s)" + (results.size() >= 2000 ? L" (limite de 2000; filtre mais)" : L"") + L".");
	}

	void Duplicates()
	{
		if (!Ready()) return;
		SetCursor(LoadCursorW(nullptr, IDC_WAIT));
		std::vector<std::vector<FoundItem>> groups;
		if (!app->repo.FindDuplicates(groups)) app->Failed(L"Falha ao varrer os itens.");
		results.clear();
		for (const auto & g : groups) results.insert(results.end(), g.begin(), g.end());
		duplicates = true;
		Show();
		SetText(status, groups.empty() ? L"Nenhum serial duplicado." : ToStr(groups.size()) + L" serial(is) duplicado(s) - cada cor e um grupo.");
	}

	void OpenSelected()
	{
		const int sel = list.Selected();
		if (sel >= 0 && sel < (int)results.size())
			app->openItem(results[sel].account, results[sel].character, results[sel].slot);
	}

	void RemoveSelected()
	{
		const int sel = list.Selected();
		if (sel < 0 || sel >= (int)results.size()) return;
		const FoundItem f = results[sel];
		if (!Confirm(app->main, L"Remover " + ItemSummary(f.item, app->data) + L" da conta " + f.account + L" (" +
			(f.character.empty() ? L"bau" : f.character) + L", slot " + ToStr(f.slot) + L")?")) return;

		bool ok = false;
		if (f.character.empty())
		{
			Row row;
			if (app->repo.LoadWarehouse(f.account, row))
			{
				std::vector<Item> items = DecodeItems(FromHex(Get(row, L"Items")), WAREHOUSE_SLOTS);
				if (items[f.slot].raw != f.item.raw) app->Notice(L"O item mudou desde a busca. Procure de novo.");
				else
				{
					items[f.slot].clear();
					ok = app->repo.SaveWarehouse(f.account, row, true, items, Get(row, L"Money", L"0"));
				}
			}
		}
		else
		{
			Row row;
			if (app->src->One(CHR, L"Character", { { L"Name", f.character } }, row))
			{
				std::vector<Item> items = DecodeItems(FromHex(Get(row, L"Inventory")), INVENTORY_SLOTS);
				if (items[f.slot].raw != f.item.raw) app->Notice(L"O item mudou desde a busca. Procure de novo.");
				else
				{
					items[f.slot].clear();
					ok = app->repo.SaveInventory(f.account, f.character, row, items);
				}
			}
		}
		if (ok) { results.erase(results.begin() + sel); Show(); }
	}
};

// ------------------------------------------------------------------ entregar item pelo GremoryCase
class GremoryPage : public Page
{
public:
	const wchar_t * Title() const override { return L"Entregar item"; }

	void Build() override
	{
		info = Label(L"Entrega pelo GremoryCase. Pode ser feita com o jogador online; o item aparece quando ele voltar a selecao de personagem ou relogar.");
		lAcc = Label(L"Conta");
		account = Edit();
		load = Button(L"Carregar personagens", [this] { LoadCharacters(); });
		lChar = Label(L"Personagem");
		character = Combo();
		lStore = Label(L"Guardar em");
		storage = Combo();
		FillCombo(storage, { L"Gremory da conta", L"Gremory do personagem" }, 1);
		lRecv = Label(L"Prazo para pegar (dias)");
		recv = Edit(ES_NUMBER);
		SetText(recv, L"7");
		lLife = Label(L"Item temporario (dias, 0 = permanente)");
		life = Edit(ES_NUMBER);
		SetText(life, L"0");
		give = Button(L"ENTREGAR ITEM", [this] { Give(); }, 1);
		lList = Label(L"ENTREGAS PENDENTES DA CONTA", false, theme::res.bold);
		list.Create(hwnd, { { L"Indice", 60 }, { L"Personagem", 100 }, { L"Item", 280 }, { L"Recebido", 130 }, { L"Expira", 130 } });
		del = Button(L"Apagar entrega", [this] { DeletePending(); }, 2);

		panel.data = &app->data;
		panel.Create(hwnd, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);
		panel.Build();
		panel.onReplace = [this]
		{
			const int t = ItemPicker::Pick(app->main, app->data);
			if (t < 0) return;
			item = app->data.NewItem(t);
			panel.Set(&item);
		};
		panel.onRemove = [this] { item.clear(); panel.Set(&item); };
		panel.Set(&item);
	}

	void Layout() override
	{
		if (!info) return;
		const RECT r = Client();
		const int pw = S(330), w = r.right - pw - S(20);
		Place(info, 0, 0, r.right, S(20));
		int y = S(30);
		Place(lAcc, 0, y, S(200), S(17)); y += S(19);
		Place(account, S(3), y + S(3), S(200), S(18));
		Place(load, S(216), y, S(170), S(26)); y += S(36);
		Place(lChar, 0, y, S(200), S(17)); Place(lStore, S(216), y, S(170), S(17)); y += S(19);
		Place(character, 0, y, S(206), S(300)); Place(storage, S(216), y, S(200), S(200)); y += S(36);
		Place(lRecv, 0, y, S(200), S(17)); Place(lLife, S(216), y, S(260), S(17)); y += S(19);
		Place(recv, S(3), y + S(3), S(200), S(18)); Place(life, S(219), y + S(3), S(194), S(18)); y += S(36);
		Place(give, 0, y, S(206), S(36)); y += S(52);
		Place(lList, 0, y, w, S(18)); y += S(22);
		Place(list.hwnd, 0, y, w, r.bottom - y - S(40));
		Place(del, 0, r.bottom - S(32), S(140), S(30));
		panel.Move(r.right - pw, S(30), pw, r.bottom - S(30));
	}

	void OnNotify(NMHDR * n) override { list.Handle(n, nullptr); }

private:
	HWND info{}, lAcc{}, account{}, load{}, lChar{}, character{}, lStore{}, storage{}, lRecv{}, recv{}, lLife{}, life{}, give{}, lList{}, del{};
	List list;
	ItemPanel panel;
	Item item;
	std::vector<wstring> names, indexes;

	void LoadCharacters()
	{
		if (!Ready()) return;
		std::vector<Row> rows;
		app->repo.Characters(Trim(GetText(account)), rows);
		names.clear();
		for (const Row & c : rows) names.push_back(Get(c, L"Name"));
		FillCombo(character, names);
		if (names.empty()) app->Notice(L"Conta sem personagens (ou inexistente).");
		Pending();
	}

	void Pending()
	{
		list.Clear();
		indexes.clear();
		if (!app->src->Exists(CHR, L"IGC_GremoryCase")) return;
		Table t;
		app->src->Select(CHR, L"IGC_GremoryCase", { { L"AccountID", Trim(GetText(account)) } }, {}, L"", 200, t);
		for (size_t i = 0; i < t.size(); ++i)
		{
			const Row r = t.row(i);
			const int type = (int)(GetInt(r, L"ItemType") * 512 + GetInt(r, L"ItemIndex"));
			list.Add({ Get(r, L"GremoryCaseIndex", ToStr(i + 1)), Get(r, L"Name"), app->data.ItemName(type) + L" +" + Get(r, L"Level", L"0"),
				Get(r, L"RecvDate").substr(0, 16), Get(r, L"RecvExpireDate").substr(0, 16) });
			indexes.push_back(Get(r, L"GremoryCaseIndex"));
		}
	}

	void Give()
	{
		if (!Ready()) return;
		const int c = ComboSel(character);
		if (c < 0 || c >= (int)names.size()) { app->Notice(L"Carregue a conta e escolha o personagem."); return; }
		if (item.empty()) { app->Notice(L"Escolha o item no painel da direita."); return; }
		int kit = AskKit(app->main, app->data, item.type(), L"Entregar para " + names[c]);
		if (kit == IDCANCEL) return;
		if (kit == IDNO && !Confirm(app->main, L"Entregar " + ItemSummary(item, app->data) + L" para " + names[c] + L"?")) return;
		std::vector<Item> list = { item };
		if (kit == IDYES)
			for (int t : app->data.SetPieces(item.type()))
			{
				if (t == item.type()) continue;
				Item piece = app->data.NewItem(t);
				app->data.CopyOptions(item, piece);
				list.push_back(piece);
			}
		for (const Item & it : list)
			if (!app->repo.GiveGremory(Trim(GetText(account)), names[c], ComboSel(storage) == 0 ? 1 : 2, it,
				std::max(1, (int)ToInt(GetText(recv), 7)), (int)ToInt(GetText(life))))
				break;
		Pending();
	}

	void DeletePending()
	{
		const int sel = list.Selected();
		if (sel < 0 || sel >= (int)indexes.size() || indexes[sel].empty()) return;
		if (!Confirm(app->main, L"Apagar essa entrega pendente?")) return;
		if (app->src->Delete(CHR, L"IGC_GremoryCase", { { L"GremoryCaseIndex", indexes[sel] } })) Pending();
	}
};

// ------------------------------------------------------------------ DefaultClassType (itens e atributos iniciais)
class ClassPage : public Page
{
public:
	const wchar_t * Title() const override { return L"Classes iniciais"; }

	void Build() override
	{
		classes.Create(hwnd, { { L"Classe", 130 } });
		form.columns = 6;
		form.fields = { { L"Level", L"Level", Field::INT, {}, 1, app->data.maxNormal }, { L"LevelUpPoint", L"Pontos", Field::INT, {}, 0, 32767 },
			{ L"Strength", L"Strength", Field::INT, {}, 0, 32767 }, { L"Dexterity", L"Agility", Field::INT, {}, 0, 32767 },
			{ L"Vitality", L"Vitality", Field::INT, {}, 0, 32767 }, { L"Energy", L"Energy", Field::INT, {}, 0, 32767 },
			{ L"Leadership", L"Command", Field::INT, {}, 0, 32767 }, { L"Life", L"Vida" }, { L"MaxLife", L"Vida max" },
			{ L"Mana", L"Mana" }, { L"MaxMana", L"Mana max" }, { L"MapNumber", L"Mapa", Field::INT, {}, 0, 255 } };
		form.Build(*this);
		saveForm = Button(L"Salvar atributos", [this] { SaveForm(); }, 1);
		hint = Label(L"Vale somente para personagens NOVOS.");
		items.Create(hwnd, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);
		items.Build(app, false);
		tabAttr = Button(L"Atributos", [this] { Tab(false); });
		tabItems = Button(L"Inventario inicial", [this] { Tab(true); });
		items.save = [this]
		{
			if (current.empty()) return false;
			const Bytes blob = EncodeItems(items.items, FromHex(Get(row, L"Inventory")));
			return app->src->Update(CHR, L"DefaultClassType", { { L"Class", current } },
				{ { L"Inventory", Hex(blob.data(), blob.size(), blob.size()) } }, {}, &row);
		};
		items.reload = [this] { Load(current); };
		Tab(true);
	}

	void Tab(bool inventory)
	{
		showItems = inventory;
		items.Show(inventory);
		for (const Field & f : form.fields)
		{
			ShowWindow(f.caption, inventory ? SW_HIDE : SW_SHOW);
			ShowWindow(f.control, inventory ? SW_HIDE : SW_SHOW);
		}
		ShowWindow(saveForm, inventory ? SW_HIDE : SW_SHOW);
		SetActive(tabAttr, !inventory);
		SetActive(tabItems, inventory);
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	void Activate() override
	{
		if (!app->connected() || ListView_GetItemCount(classes.hwnd) > 0) return;
		Table t;
		app->src->Select(CHR, L"DefaultClassType", {}, {}, L"[Class]", 0, t);
		ids.clear();
		for (size_t i = 0; i < t.size(); ++i)
		{
			const Row r = t.row(i);
			ids.push_back(Get(r, L"Class"));
			classes.Add({ ClassName((int)GetInt(r, L"Class") >> 4) });
		}
		if (!ids.empty()) classes.Select(0);
	}

	void Reset() override
	{
		if (!built) return;
		classes.Clear();
		current.clear();
		items.dirty = false;
		items.Load({}, 0);
	}

	bool CanLeave() override
	{
		if (!items.dirty) return true;
		if (!Confirm(app->main, L"Descartar alteracoes do inventario inicial?")) return false;
		items.dirty = false;
		return true;
	}

	void Layout() override
	{
		if (!saveForm) return;
		const RECT r = Client();
		const int left = S(150), x = left + S(14), w = r.right - x;
		Place(classes.hwnd, 0, 0, left, r.bottom);
		Place(tabItems, x, 0, S(150), S(30));
		Place(tabAttr, x + S(156), 0, S(110), S(30));
		Place(hint, x + S(280), S(7), w - S(280), S(18));
		form.columns = w < S(700) ? 4 : 6;
		const int y = form.Layout(x, S(42), w) + S(42);
		Place(saveForm, x, y, S(150), S(30));
		items.Move(x, S(42), w, r.bottom - S(42));
	}

	void OnNotify(NMHDR * n) override
	{
		classes.Handle(n, [this](int i)
		{
			if (i >= (int)ids.size() || ids[i] == current) return;
			if (!CanLeave()) return;
			Load(ids[i]);
		});
	}

private:
	List classes;
	Form form;
	HWND saveForm{}, hint{}, tabAttr{}, tabItems{};
	bool showItems = true;
	ItemsView items;
	std::vector<wstring> ids;
	wstring current;
	Row row;

	void Load(const wstring & cls)
	{
		current = cls;
		row.clear();
		if (!cls.empty()) app->src->One(CHR, L"DefaultClassType", { { L"Class", cls } }, row);
		form.Load(row);
		items.classBase = (int)ToInt(cls) >> 4;
		items.Load(FromHex(Get(row, L"Inventory")), cls.empty() ? 0 : INVENTORY_SLOTS);
	}

	void SaveForm()
	{
		if (current.empty()) return;
		Row set;
		std::set<wstring> nulls;
		wstring err;
		if (!form.Changes(row, set, nulls, err)) { Error(app->main, err); return; }
		if (set.empty() && nulls.empty()) { app->Notice(L"Nada foi alterado."); return; }
		if (app->src->Update(CHR, L"DefaultClassType", { { L"Class", current } }, set, nulls, &row)) Load(current);
	}
};

// formulario com rolagem (tabelas com dezenas de colunas)
class FormPanel : public Panel
{
public:
	Form form;

	void Layout() override
	{
		if (form.fields.empty()) { Scrollable(1); return; }
		const RECT r = Client();
		form.columns = r.right >= S(500) ? 3 : 2;
		const int h = form.Layout(0, -m_scroll, r.right - S(4));
		Scrollable(h);
	}

	void Clear()
	{
		form.Destroy();
		m_scroll = 0;
		Layout();
	}
};

// ------------------------------------------------------------------ editor generico de tabelas
struct TableRef { DbId db; wstring table, label; };

class TablePage : public Page
{
public:
	wstring title;
	std::vector<TableRef> presets;	// vazio = todas as tabelas dos dois bancos

	TablePage(const wstring & t, std::vector<TableRef> p) : title(t), presets(std::move(p)) {}

	const wchar_t * Title() const override { return title.c_str(); }

	void Build() override
	{
		combo = Combo();
		search = Edit(ES_AUTOHSCROLL, L"Buscar");
		go = Button(L"Buscar", [this] { Reload(); }, 1);
		count = Label(L"");
		list.Create(hwnd, {});
		add = Button(L"Novo registro", [this] { NewRow(); });
		save = Button(L"Salvar", [this] { Save(); }, 1);
		del = Button(L"Excluir", [this] { DeleteRow(); }, 2);
		OnChange(combo, [this] { SelectTable(); });
		editor.Create(hwnd, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);
		formArea = Label(L"Selecione um registro para editar. Colunas binarias aparecem em hexadecimal.");
	}

	void Activate() override
	{
		if (!app->connected() || !tables.empty()) return;
		if (presets.empty())
		{
			for (DbId db : { ACC, CHR })
			{
				if (db == CHR && app->cfg.accountDb == app->cfg.characterDb && !app->src->demo && !tables.empty()) break;
				std::vector<wstring> names;
				app->src->TableList(db, names);
				for (const auto & n : names) tables.push_back({ db, n, n });
				if (app->src->demo) break;
			}
		}
		else
		{
			for (const auto & t : presets)
				if (app->src->Exists(t.db, t.table)) tables.push_back(t);
		}
		std::vector<wstring> names;
		for (const auto & t : tables) names.push_back(t.label);
		FillCombo(combo, names);
		SelectTable();
	}

	void Reset() override
	{
		if (!built) return;
		tables.clear();
		list.Clear();
		ClearForm();
	}

	void Layout() override
	{
		if (!formArea) return;
		const RECT r = Client();
		const int fw = std::max<int>(S(420), r.right * 2 / 5), lw = r.right - fw - S(14);
		Place(combo, 0, 0, S(280), S(400));
		Place(search, S(297), S(4), S(200), S(18));
		Place(go, S(508), 0, S(80), S(27));
		Place(count, S(600), S(5), r.right - S(600), S(18));
		Place(list.hwnd, 0, S(38), lw, r.bottom - S(38));
		const int x = lw + S(14);
		Place(add, x, S(38), S(130), S(28));
		Place(save, x + S(138), S(38), S(110), S(28));
		Place(del, x + S(256), S(38), S(100), S(28));
		Place(formArea, x, S(74), fw, S(18));
		editor.Move(x, S(98), fw, r.bottom - S(98));
		editor.Layout();
	}

	void OnNotify(NMHDR * n) override
	{
		list.Handle(n, [this](int row)
		{
			if (row >= (int)data.size()) return;
			selected = data.row(row);
			isNew = false;
			editor.form.Load(selected);
			Lock();
			SetText(formArea, L"Editando " + Current().table + L" (linha " + ToStr(row + 1) + L")");
		});
	}

private:
	HWND combo{}, search{}, go{}, count{}, add{}, save{}, del{}, formArea{};
	List list;
	FormPanel editor;
	std::vector<TableRef> tables;
	std::vector<Column> cols;
	Table data;
	Row selected;
	bool isNew = false;

	TableRef Current() const
	{
		const int i = ComboSel(combo);
		return (i >= 0 && i < (int)tables.size()) ? tables[i] : TableRef{ CHR, L"", L"" };
	}

	void ClearForm()
	{
		editor.Clear();
		selected.clear();
		isNew = false;
		SetText(formArea, L"Selecione um registro para editar. Colunas binarias aparecem em hexadecimal.");
	}

	void SelectTable()
	{
		ClearForm();
		cols.clear();
		const TableRef t = Current();
		if (t.table.empty()) { list.Clear(); return; }
		app->src->Schema(t.db, t.table, cols);

		std::vector<std::pair<wstring, int>> head;
		for (size_t i = 0; i < cols.size() && i < 10; ++i) head.push_back({ cols[i].name, 110 });
		list.SetColumns(head);

		for (const Column & c : cols)
		{
			Field f;
			f.column = c.name;
			f.label = c.name + (c.primary ? L"  (chave)" : L"") + L"  :" + c.type;
			f.kind = c.identity ? Field::READONLY : Field::TEXT;
			editor.form.fields.push_back(f);
		}
		editor.form.Build(editor);
		for (Field & f : editor.form.fields) SendMessageW(f.control, EM_SETLIMITTEXT, 1 << 20, 0);
		SetText(search, L"");
		Reload();
		Layout();
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	// chave primaria nao muda em registro existente
	void Lock()
	{
		for (size_t i = 0; i < editor.form.fields.size() && i < cols.size(); ++i)
			if (!cols[i].identity) SendMessageW(editor.form.fields[i].control, EM_SETREADONLY, !isNew && cols[i].primary, 0);
	}

	void Reload()
	{
		const TableRef t = Current();
		if (t.table.empty()) return;
		std::vector<Filter> any;
		const wstring text = Trim(GetText(search));
		if (!text.empty())
			for (const Column & c : cols)
				if (!c.isBinary()) any.push_back({ c.name, text });
		data = Table();
		if (!app->src->Select(t.db, t.table, {}, any, L"", 500, data)) { app->Failed(L"Falha ao ler " + t.table); return; }
		SendMessageW(list.hwnd, WM_SETREDRAW, FALSE, 0);
		list.Clear();
		for (size_t r = 0; r < data.size(); ++r)
		{
			std::vector<wstring> cells;
			for (size_t c = 0; c < data.cols.size() && c < 10; ++c)
				cells.push_back(data.nulls[r][c] ? L"(null)" : data.rows[r][c].substr(0, 80));
			list.Add(cells);
		}
		SendMessageW(list.hwnd, WM_SETREDRAW, TRUE, 0);
		SetText(count, ToStr(data.size()) + L" registro(s)" + (data.size() >= 500 ? L" (primeiros 500; use a busca)" : L""));
	}

	void NewRow()
	{
		if (cols.empty()) return;
		selected.clear();
		isNew = true;
		editor.form.Load(selected);
		Lock();
		SetText(formArea, L"NOVO registro: preencha e clique em Salvar (vazio = padrao do banco).");
	}

	// filtro que identifica a linha: chave primaria; sem chave, todas as colunas comparaveis
	std::vector<Filter> Key() const
	{
		std::vector<Filter> where;
		for (const Column & c : cols)
			if (c.primary && selected.count(c.name)) where.push_back({ c.name, Get(selected, c.name), Filter::EQ });
		if (where.empty())
			for (const Column & c : cols)
			{
				if (!c.comparable()) continue;
				if (selected.count(c.name)) where.push_back({ c.name, Get(selected, c.name), Filter::EQ });
				else where.push_back({ c.name, L"", Filter::ISNULL });
			}
		return where;
	}

	// tabela sem chave: nao altera/exclui se o filtro pegar mais de uma linha
	bool Unique(const std::vector<Filter> & where)
	{
		Table t;
		if (!app->src->Select(Current().db, Current().table, where, {}, L"", 2, t)) return false;
		if (t.size() == 1) return true;
		app->Notice(t.size() == 0 ? L"O registro nao foi encontrado; recarregue." :
			L"Essa tabela nao tem chave e ha linhas identicas: edite pelo SQL para nao alterar mais de uma.");
		return false;
	}

	void Save()
	{
		const TableRef t = Current();
		if (t.table.empty() || (!isNew && selected.empty())) return;
		Row set;
		std::set<wstring> nulls;
		wstring err;
		if (!editor.form.Changes(selected, set, nulls, err)) { Error(app->main, err); return; }
		if (isNew)
		{
			for (auto it = set.begin(); it != set.end();) it = it->second.empty() ? set.erase(it) : std::next(it);
			if (set.empty()) return;
			if (app->src->Insert(t.db, t.table, set)) { ClearSelection(); Reload(); }
			return;
		}
		if (set.empty() && nulls.empty()) { app->Notice(L"Nada foi alterado."); return; }
		const std::vector<Filter> where = Key();
		if (!Unique(where)) return;
		if (app->src->Update(t.db, t.table, where, set, nulls, &selected)) { ClearSelection(); Reload(); }
	}

	void DeleteRow()
	{
		const TableRef t = Current();
		if (t.table.empty() || selected.empty() || isNew) return;
		if (!Confirm(app->main, L"Excluir o registro selecionado de " + t.table + L"? (um backup e salvo antes)")) return;
		const std::vector<Filter> where = Key();
		if (!Unique(where)) return;
		if (app->src->Delete(t.db, t.table, where)) { ClearSelection(); Reload(); }
	}

	void ClearSelection()
	{
		selected.clear();
		isNew = false;
		editor.form.Load(selected);
		SetText(formArea, L"Selecione um registro para editar. Colunas binarias aparecem em hexadecimal.");
	}
};

// ------------------------------------------------------------------ manutencao
class MaintenancePage : public Page
{
public:
	const wchar_t * Title() const override { return L"Manutencao"; }

	void Build() override
	{
		h1 = Label(L"FERRAMENTAS", false, theme::res.bold);
		t1 = Label(L"Use apenas com os servidores DESLIGADOS: marca todas as contas como offline.");
		b1 = Button(L"Liberar contas presas", [this] { Release(L"MEMB_STAT", ACC, L"ConnectStat", L"Marcar TODAS as contas como offline?"); });
		t2 = Label(L"Destrava baus que ficaram marcados como abertos (WHOpen = 1).");
		b2 = Button(L"Destravar baus", [this] { Release(L"warehouse", CHR, L"WHOpen", L"Destravar TODOS os baus?"); });
		t3 = Label(L"Toda alteracao salva um backup antes. Restaurar devolve as linhas como estavam.");
		b3 = Button(L"Restaurar backup...", [this] { Restore(); }, 1);
		b4 = Button(L"Abrir pasta de backups", [this]
		{
			std::error_code ec;
			const fs::path dir = Config::Resolve(app->cfg.backupDir);
			fs::create_directories(dir, ec);
			ShellExecuteW(nullptr, L"open", dir.c_str(), nullptr, nullptr, SW_SHOWNORMAL);
		});
		t4 = Label(L"Registro de tudo que foi gravado ou recusado.");
		b5 = Button(L"Abrir MuEditor.log", [] { ShellExecuteW(nullptr, L"open", (ExeDir() / L"MuEditor.log").c_str(), nullptr, nullptr, SW_SHOWNORMAL); });
		h2 = Label(L"RESUMO DO BANCO", false, theme::res.bold);
		stats.Create(hwnd, { { L"Informacao", 260 }, { L"Valor", 160 } });
		refresh = Button(L"Atualizar resumo", [this] { Stats(); });
	}

	void Activate() override
	{
		if (app->connected()) Stats();
	}

	void Layout() override
	{
		if (!refresh) return;
		const RECT r = Client();
		int y = 0;
		Place(h1, 0, y, r.right, S(18)); y += S(28);
		auto block = [&](HWND text, HWND button, HWND second = nullptr)
		{
			Place(button, 0, y, S(200), S(30));
			if (second) Place(second, S(208), y, S(200), S(30));
			Place(text, S(second ? 420 : 212), y + S(7), r.right - S(second ? 420 : 212), S(18));
			y += S(40);
		};
		block(t1, b1);
		block(t2, b2);
		block(t3, b3, b4);
		block(t4, b5);
		y += S(12);
		Place(h2, 0, y, S(200), S(18));
		Place(refresh, S(212), y - S(5), S(140), S(26)); y += S(30);
		Place(stats.hwnd, 0, y, S(460), r.bottom - y);
	}

private:
	HWND h1{}, h2{}, t1{}, t2{}, t3{}, t4{}, b1{}, b2{}, b3{}, b4{}, b5{}, refresh{};
	List stats;

	void Release(const wchar_t * table, DbId db, const wchar_t * column, const wchar_t * question)
	{
		if (!Ready()) return;
		Table t;
		app->src->Select(db, table, { { column, L"1" } }, {}, L"", 0, t);
		if (t.size() == 0) { app->log.Add(true, wstring(L"Nada preso em ") + table + L"."); return; }
		if (!Confirm(app->main, question + wstring(L"  (") + ToStr(t.size()) + L" registro(s))")) return;
		if (app->src->Update(db, table, { { column, L"1" } }, { { column, L"0" } }, {}, nullptr)) Stats();
	}

	void Restore()
	{
		if (!Ready()) return;
		wchar_t file[MAX_PATH]{};
		const fs::path dir = Config::Resolve(app->cfg.backupDir);
		OPENFILENAMEW ofn{};
		ofn.lStructSize = sizeof(ofn);
		ofn.hwndOwner = app->main;
		ofn.lpstrFilter = L"Backups do MuEditor\0*.bak.txt\0";
		ofn.lpstrFile = file;
		ofn.nMaxFile = MAX_PATH;
		ofn.lpstrInitialDir = dir.c_str();
		ofn.Flags = OFN_FILEMUSTEXIST | OFN_NOCHANGEDIR;
		if (!GetOpenFileNameW(&ofn)) return;
		if (!Confirm(app->main, L"Restaurar o backup? Os valores atuais dessas linhas serao substituidos.\nA conta precisa estar offline.")) return;
		wstring summary;
		if (app->src->Restore(file, summary)) app->log.Add(true, summary);
		else app->log.Add(false, L"Restauracao: " + app->src->error);
	}

	void Stats()
	{
		stats.Clear();
		auto count = [this](DbId db, const wchar_t * table, const std::vector<Filter> & where, const wchar_t * label)
		{
			if (!app->src->Exists(db, table)) return;
			Table t;
			if (app->src->Select(db, table, where, {}, L"", 0, t)) stats.Add({ label, ToStr(t.size()) });
		};
		count(ACC, L"MEMB_INFO", {}, L"Contas");
		count(ACC, L"MEMB_STAT", { { L"ConnectStat", L"1" } }, L"Contas online");
		count(ACC, L"MEMB_INFO", { { L"bloc_code", L"1" } }, L"Contas bloqueadas");
		count(CHR, L"Character", {}, L"Personagens");
		count(CHR, L"Guild", {}, L"Guilds");
		count(CHR, L"IGC_GremoryCase", {}, L"Entregas pendentes no Gremory");
	}
};
}
