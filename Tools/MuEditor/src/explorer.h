// Contas e personagens: conta, personagem, inventario, bau e skills.
#pragma once
#include "app.h"
#include "itemui.h"

namespace mu
{
// ------------------------------------------------------------------ inventario / bau (grade + painel)
class ItemsView : public Panel
{
public:
	App * app = nullptr;
	ItemGrid grid;
	ItemPanel panel;
	std::vector<Item> items;
	bool dirty = false, warehouse = false;
	std::function<bool()> save;
	std::function<void()> reload;
	int classBase = -1;

	void Build(App * a, bool isWarehouse)
	{
		app = a;
		warehouse = isWarehouse;
		saveBtn = Button(isWarehouse ? L"Salvar bau" : L"Salvar inventario", [this]
		{
			// sem o ItemList o editor nao sabe o tamanho dos itens e poderia sobrepor um no outro
			if (app->data.items.empty()) { app->Notice(L"ItemList.xml nao carregado: gravar inventario e bau fica bloqueado. Confira a pasta IGCData."); return; }
			if (save && save()) { dirty = false; if (reload) reload(); }
			Status();
		}, 1);
		undo = Button(L"Descartar", [this] { if (reload) reload(); });
		add = Button(L"Adicionar item", [this] { AddItem(-1); });
		sort = Button(L"Reparar tudo", [this]
		{
			int n = 0;
			for (Item & it : items)
			{
				const ItemInfo * i = it.empty() ? nullptr : app->data.Find(it.type());
				if (i == nullptr || i->maxStack > 0) continue;
				const int d = app->data.MaxDurability(it.type(), it.level(), it.excellent() != 0, it.ancient() != 0);
				if (it.durability() < d) { it.setDurability(d); ++n; }
			}
			if (n) MarkDirty();
			Status(ToStr(n) + L" item(ns) reparado(s). Salve para gravar.");
		});
		wipe = Button(L"Esvaziar", [this]
		{
			if (!Confirm(app->main, warehouse ? L"Esvaziar o bau inteiro? (so grava quando clicar em Salvar)" :
				L"Esvaziar o inventario inteiro, inclusive o equipamento? (so grava quando clicar em Salvar)")) return;
			for (Item & it : items) it.clear();
			MarkDirty();
		}, 2);
		if (warehouse)
		{
			zenLabel = Label(L"Zen do bau");
			zen = Edit(ES_NUMBER | ES_AUTOHSCROLL);
			OnChange(zen, [this] { if (!m_loading) { dirty = true; Status(); } });
		}
		status = Label(L"");

		grid.back = theme::Bg;
		grid.data = &app->data;
		grid.Create(hwnd, WS_CHILD | WS_VISIBLE | WS_TABSTOP);
		panel.data = &app->data;
		panel.Create(hwnd, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN);
		panel.Build();

		grid.onSelect = [this] { panel.Set(Selected()); };
		grid.onChanged = [this] { MarkDirty(); };
		grid.onAdd = [this](int slot) { AddItem(slot); };
		grid.onMessage = [this](const wstring & m) { Status(m); };
		grid.onNewSerial = [this](Item & it) { return NewSerial(it); };
		panel.onChanged = [this] { MarkDirty(); };
		panel.onRemove = [this] { grid.Remove(); };
		panel.onSync = [this] { SyncSet(grid.selected); };
		panel.onReplace = [this] { AddItem(grid.selected); };
		panel.onSerial = [this]
		{
			Item * it = Selected();
			if (it && !it->empty() && NewSerial(*it)) { MarkDirty(); panel.Set(it); }
		};
	}

	void Load(const Bytes & blob, int slots, const wstring & money = L"")
	{
		m_loading = true;
		items = DecodeItems(blob, slots);
		dirty = false;
		grid.Set(&items, warehouse ? ItemGrid::WAREHOUSE : ItemGrid::INVENTORY);
		panel.Set(nullptr);
		if (zen) SetText(zen, money.empty() ? L"0" : money);
		m_loading = false;
		Status();
	}

	wstring Money() const { return zen ? GetText(zen) : L""; }

public:
	// coloca todas as pecas do set; 'chosen' e a peca que o usuario escolheu
	void AddKit(int slot, int chosen, bool equip, bool replace)
	{
		std::vector<int> pieces = app->data.SetPieces(chosen);
		std::stable_partition(pieces.begin(), pieces.end(), [chosen](int t) { return t == chosen; });

		int placed = 0, first = -1;
		wstring missing;
		for (int type : pieces)
		{
			Item it = app->data.NewItem(type);
			const ItemInfo * info = app->data.Find(type);
			int target = -1;
			if (equip && info->slot >= 0 && info->slot < (int)items.size() && (replace || items[info->slot].empty())) target = info->slot;
			else if (type == chosen && slot >= 12 && slot < (int)items.size() && items[slot].empty() && grid.Fits(slot, it, -1)) target = slot;
			if (target < 0) target = grid.FreeSlot(it);
			if (target < 0 || !NewSerial(it)) { missing += L" " + app->data.ItemName(type) + L";"; continue; }
			items[target] = it;
			if (first < 0) first = target;
			++placed;
		}
		if (first >= 0) { grid.Select(first); MarkDirty(); }
		if (!missing.empty()) app->Notice(L"Sem espaco para:" + missing);
		Status(L"Kit: " + ToStr(placed) + L" peca(s) colocada(s). Salve para gravar.");
	}

	// opcoes da peca selecionada -> uma peca de cada parte do set (de preferencia do mesmo lugar: equipado ou guardado)
	void SyncSet(int slot)
	{
		if (slot < 0 || slot >= (int)items.size() || items[slot].empty()) return;
		auto equipped = [this](int s) { return !warehouse && (s < 12 || s >= 236); };
		int count = 0;
		for (int type : app->data.SetPieces(items[slot].type()))
		{
			if (type == items[slot].type()) continue;
			int best = -1, score = INT_MAX;
			for (int s = 0; s < (int)items.size(); ++s)
			{
				if (items[s].empty() || items[s].type() != type) continue;
				const int value = abs(s - slot) + (equipped(s) == equipped(slot) ? 0 : 10000);
				if (value < score) { score = value; best = s; }
			}
			if (best < 0) continue;
			app->data.CopyOptions(items[slot], items[best]);
			++count;
		}
		if (count == 0) return;
		MarkDirty();
		Status(L"Opcoes aplicadas em mais " + ToStr(count) + L" peca(s) do set. Salve para gravar.");
	}

	void Layout() override
	{
		if (!status) return;
		const RECT r = Client();
		int x = 0;
		const int room = std::min<int>(S(560), r.right);	// encolhe os botoes em tela estreita
		auto put = [&](HWND h, int w) { const int bw = MulDiv(S(w), room, S(560)); Place(h, x, 0, bw, S(30)); x += bw + MulDiv(S(8), room, S(560)); };
		put(saveBtn, 130); put(undo, 90); put(add, 115); put(sort, 105); put(wipe, 80);
		const bool narrow = r.right < S(820);
		int ty = S(7), top = S(40);
		if (narrow) { x = 0; ty = S(38); top = S(62); }
		if (zen)
		{
			Place(zenLabel, x + (narrow ? 0 : S(8)), ty, S(70), S(18));
			Place(zen, x + S(84), ty - S(1), S(110), S(18));
			x += S(204);
		}
		Place(status, x + (narrow ? 0 : S(10)), ty, r.right - x - S(10), S(18));
		const int pw = r.right < S(760) ? S(270) : S(330);
		grid.Move(0, top, r.right - pw - S(10), r.bottom - top);
		panel.Move(r.right - pw, top, pw, r.bottom - top);
	}

	void Status(const wstring & message = L"")
	{
		int used = 0;
		for (const Item & it : items)
			if (!it.empty()) ++used;
		SetText(status, !message.empty() ? message : ToStr(used) + L" item(ns)" + (dirty ? L"  -  ALTERACOES NAO SALVAS" : L""));
	}

private:
	HWND saveBtn{}, undo{}, add{}, sort{}, wipe{}, zenLabel{}, zen{}, status{};
	bool m_loading = false;

	Item * Selected() { return (grid.selected >= 0 && grid.selected < (int)items.size()) ? &items[grid.selected] : nullptr; }

	void MarkDirty()
	{
		dirty = true;
		grid.Refresh();
		Status();
	}

	// em somente leitura o banco nao e tocado: o serial fica 0 e nada pode ser salvo mesmo
	bool NewSerial(Item & it)
	{
		if (app->src->readOnly) { it.setSerial(0); return true; }
		return app->repo.NewSerial(it);
	}

	void AddItem(int slot)
	{
		if (items.empty()) return;
		const bool onEquip = !warehouse && slot >= 0 && (slot < 12 || slot >= 236);
		const int type = ItemPicker::Pick(app->main, app->data, classBase, onEquip ? slot : -1);
		if (type < 0) return;
		const int kit = AskKit(app->main, app->data, type, L"Colocar");
		if (kit == IDCANCEL) return;
		if (kit == IDYES)
		{
			// clicou num espaco de armadura equipada: o kit vai equipado
			bool equip = !warehouse && slot >= 2 && slot <= 6, replace = false;
			if (equip)
			{
				bool busy = false;
				for (int t : app->data.SetPieces(type)) busy = busy || !items[app->data.Find(t)->slot].empty();
				if (busy) replace = Confirm(app->main, L"Ja existem pecas equipadas. Substituir pelas do kit?\n\nNao = as novas vao para a bolsa.");
			}
			AddKit(slot, type, equip, replace);
			return;
		}
		Item it = app->data.NewItem(type);

		const bool replacing = slot >= 0 && !items[slot].empty();
		if (slot < 0) slot = grid.FreeSlot(it);
		wstring why;
		if (slot < 0 || !grid.Fits(slot, it, replacing ? slot : -1, &why))
		{
			const int other = grid.FreeSlot(it);
			if (replacing || other < 0) { app->Notice(why.empty() ? L"Sem espaco livre para o item." : why); return; }
			slot = other;
		}
		if (!NewSerial(it)) return;
		items[slot] = it;
		grid.Select(slot);
		MarkDirty();
	}
};

// ------------------------------------------------------------------ aba conta
class AccountView : public Panel
{
public:
	App * app = nullptr;
	wstring account;
	std::function<void()> saved;

	void Build(App * a)
	{
		app = a;
		info.columns = 4;
		info.fields = { { L"memb___id", L"Conta", Field::READONLY }, { L"memb_name", L"Nome" }, { L"mail_addr", L"E-mail" },
			{ L"tel__numb", L"Telefone" },
			{ L"bloc_code", L"Situacao", Field::COMBO, { { 0, L"Liberada" }, { 1, L"BLOQUEADA" } } },
			{ L"ctl1_code", L"ctl1_code" }, { L"fpas_ques", L"Pergunta secreta" }, { L"fpas_answ", L"Resposta" } };
		extra.columns = 6;
		extra.fields = { { L"WarehouseExpansion", L"Bau expandido", Field::COMBO, { { 0, L"Nao" }, { 1, L"Sim" } } },
			{ L"MagicGladiator", L"Magic Gladiator", Field::CHECK }, { L"DarkLord", L"Dark Lord", Field::CHECK },
			{ L"Summoner", L"Summoner", Field::CHECK }, { L"RageFighter", L"Rage Fighter", Field::CHECK },
			{ L"GrowLancer", L"Grow Lancer", Field::CHECK }, { L"RuneWizard", L"Rune Wizard", Field::CHECK },
			{ L"Slayer", L"Slayer", Field::CHECK }, { L"GunCrusher", L"Gun Crusher", Field::CHECK },
			{ L"LightWizard", L"Light Wizard", Field::CHECK }, { L"LemuriaMage", L"Lemuria Mage", Field::CHECK },
			{ L"IllusionKnight", L"Illusion Knight", Field::CHECK }, { L"Alchemist", L"Alchemist", Field::CHECK },
			{ L"Crusader", L"Crusader", Field::CHECK },
			{ L"CharacterCreateCountUsed", L"Chars criados hoje", Field::INT, {}, 0, 255 } };
		money.columns = 4;
		money.fields = { { L"WCoin", L"WCoin" }, { L"GoblinPoint", L"Goblin Point" } };
		vip.columns = 4;
		vip.fields = { { L"Type", L"VIP tipo (0-4)", Field::INT, {}, 0, 100 }, { L"Date", L"VIP ate (AAAA-MM-DD HH:MM)" } };

		status = Label(L"", false, theme::res.bold);
		h1 = Label(L"DADOS DA CONTA", false, theme::res.bold);
		info.Build(*this);
		h2 = Label(L"PERSONAGENS / BAU", false, theme::res.bold);
		extra.Build(*this);
		h3 = Label(L"MOEDAS E VIP", false, theme::res.bold);
		money.Build(*this);
		vip.Build(*this);
		save = Button(L"Salvar conta", [this] { Save(); }, 1);
		h4 = Label(L"SENHA", false, theme::res.bold);
		password = Edit(ES_AUTOHSCROLL, L"Nova senha");
		setPassword = Button(L"Alterar senha", [this]
		{
			if (account.empty()) return;
			if (!Confirm(app->main, L"Trocar a senha da conta " + account + L"?")) return;
			if (app->repo.SetPassword(account, Trim(GetText(password)))) SetText(password, L"");
		});
	}

	void Load(const wstring & id)
	{
		account = id;
		memb.clear(); chars.clear(); coins.clear(); vips.clear();
		Row stat;
		if (!id.empty())
		{
			app->src->One(ACC, L"MEMB_INFO", { { L"memb___id", id } }, memb);
			app->src->One(CHR, L"AccountCharacter", { { L"Id", id } }, chars);
			app->src->One(ACC, L"T_InGameShop_Point", { { L"AccountID", id } }, coins);
			app->src->One(ACC, L"T_VIPList", { { L"AccountID", id } }, vips);
			app->src->One(ACC, L"MEMB_STAT", { { L"memb___id", id } }, stat);
		}
		// datas do SQL vem com segundos: mostra so ate os minutos
		if (vips.count(L"Date") && vips[L"Date"].size() > 16) vips[L"Date"].resize(16);
		info.Load(memb);
		extra.Load(chars);
		money.Load(coins);
		vip.Load(vips);
		const bool online = GetInt(stat, L"ConnectStat") != 0;
		SetText(status, id.empty() ? L"Selecione uma conta na lista." :
			id + L"   " + OnlineText(online) + (stat.empty() ? L"   (nunca conectou)" :
			L"   servidor " + Get(stat, L"ServerName") + L"   IP " + Get(stat, L"IP") + L"   ultima conexao " + Get(stat, L"ConnectTM").substr(0, 16)));
	}

	void Layout() override
	{
		if (!status) return;
		const RECT r = Client();
		const int w = r.right;
		int y = -m_scroll;
		Place(status, 0, y, w, S(20)); y += S(30);
		Place(h1, 0, y, w, S(18)); y += S(22);
		y += info.Layout(0, y, w) + S(6);
		Place(h2, 0, y, w, S(18)); y += S(22);
		y += extra.Layout(0, y, w) + S(6);
		Place(h3, 0, y, w, S(18)); y += S(22);
		money.Layout(0, y, w / 2 - S(10));
		vip.columns = 2;
		money.columns = 2;
		y += vip.Layout(w / 2 + S(10), y, w / 2 - S(10)) + S(6);
		Place(save, 0, y, S(160), S(32)); y += S(48);
		Place(h4, 0, y, w, S(18)); y += S(24);
		Place(password, S(3), y + S(3), S(220), S(18));
		Place(setPassword, S(240), y, S(130), S(26));
		Scrollable(y + m_scroll + S(36));
	}

private:
	Form info, extra, money, vip;
	HWND status{}, h1{}, h2{}, h3{}, h4{}, save{}, password{}, setPassword{};
	Row memb, chars, coins, vips;

	void Save()
	{
		if (account.empty()) return;
		Row set;
		std::set<wstring> nulls;
		wstring err;
		bool any = false, ok = true;
		auto part = [&](Form & f, const Row & old, const std::function<bool()> & write)
		{
			if (!ok) return;
			if (!f.Changes(old, set, nulls, err)) { ok = false; Error(app->main, err); return; }
			if (set.empty() && nulls.empty()) return;
			any = true;
			ok = write();
		};
		part(info, memb, [&] { return app->src->Update(ACC, L"MEMB_INFO", { { L"memb___id", account } }, set, nulls, &memb); });
		part(extra, chars, [&]
		{
			if (!app->repo.GuardOffline(account)) return false;
			return app->repo.Upsert(CHR, L"AccountCharacter", L"Id", account, set, nulls, chars,
				{ { L"SecCode", L"0" }, { L"ILC", L"0" }, { L"Summoner", L"0" }, { L"RageFighter", L"0" }, { L"GrowLancer", L"0" },
				{ L"MagicGladiator", L"0" }, { L"DarkLord", L"0" }, { L"RuneWizard", L"0" }, { L"Slayer", L"0" },
				{ L"WarehouseExpansion", L"0" }, { L"CharacterCreateCountUsed", L"0" } });
		});
		part(money, coins, [&]
		{
			return app->repo.Upsert(ACC, L"T_InGameShop_Point", L"AccountID", account, set, nulls, coins,
				{ { L"WCoin", L"0" }, { L"GoblinPoint", L"0" } });
		});
		part(vip, vips, [&]
		{
			if (set.count(L"Date")) set[L"Date"] = IsoDate(set[L"Date"]);
			return app->repo.Upsert(ACC, L"T_VIPList", L"AccountID", account, set, nulls, vips, { { L"Type", L"0" } });
		});
		if (!any) app->Notice(L"Nada foi alterado.");
		if (ok && any) { Load(account); if (saved) saved(); }
	}
};

// ------------------------------------------------------------------ aba personagem
class CharacterView : public Panel
{
public:
	App * app = nullptr;
	wstring account, name;
	Row row;
	std::function<void()> saved;

	void Build(App * a)
	{
		app = a;
		status = Label(L"", false, theme::res.bold);
		form.columns = 5;
		save = Button(L"Salvar personagem", [this] { Save(); }, 1);
		unstuck = Button(L"Mover p/ Lorencia", [this] { Set(L"MapNumber", L"0"); Set(L"MapPosX", L"133"); Set(L"MapPosY", L"125"); form.Load(shown); });
		clearPk = Button(L"Limpar PK", [this] { Set(L"PkCount", L"0"); Set(L"PkLevel", L"3"); Set(L"PkTime", L"0"); form.Load(shown); });
		h = Label(L"GAME MASTER (tabela T_GMSystem)", false, theme::res.bold);
		gm.columns = 5;
		gm.fields = { { L"AuthorityMask", L"AuthorityMask", Field::INT }, { L"Expiry", L"Validade (AAAA-MM-DD)" } };
		gm.Build(*this);
		saveGm = Button(L"Salvar GM", [this]
		{
			if (name.empty()) return;
			Row set;
			std::set<wstring> nulls;
			wstring err;
			if (!gm.Changes(gmRow, set, nulls, err)) { Error(app->main, err); return; }
			if (app->repo.Upsert(CHR, L"T_GMSystem", L"Name", name, set, nulls, gmRow, { { L"AuthorityMask", L"0" } })) Load(account, name);
		});
		removeGm = Button(L"Remover GM", [this]
		{
			if (name.empty() || gmRow.empty()) return;
			if (app->src->Delete(CHR, L"T_GMSystem", { { L"Name", name } })) Load(account, name);
		}, 2);
		hint = Label(L"Para virar GM no jogo: Tipo do personagem = Administrador e uma linha aqui com validade futura.");
	}

	void Load(const wstring & acc, const wstring & charName)
	{
		account = acc;
		name = charName;
		row.clear();
		gmRow.clear();
		if (!name.empty())
		{
			app->src->One(CHR, L"Character", { { L"Name", name } }, row);
			app->src->One(CHR, L"T_GMSystem", { { L"Name", name } }, gmRow);
		}
		if (gmRow.count(L"Expiry") && gmRow[L"Expiry"].size() > 10) gmRow[L"Expiry"].resize(10);
		Fields();
		shown = row;
		form.Load(row);
		gm.Load(gmRow);
		SetText(status, name.empty() ? L"Selecione um personagem." : name + L"   " + ClassLabel((int)GetInt(row, L"Class")) +
			L"   nivel no jogo " + ToStr(GetInt(row, L"cLevel") + GetInt(row, L"mLevel")) + L"   conta " + account + (app->repo.IsOnline(account) ? L"   ONLINE (so leitura ate deslogar)" : L""));
		Layout();
	}

	void Layout() override
	{
		if (!status || form.fields.empty()) return;
		const RECT r = Client();
		int y = -m_scroll;
		Place(status, 0, y, r.right, S(20)); y += S(28);
		y += form.Layout(0, y, r.right) + S(8);
		Place(save, 0, y, S(160), S(32));
		Place(unstuck, S(170), y, S(140), S(32));
		Place(clearPk, S(320), y, S(100), S(32));
		y += S(46);
		Place(h, 0, y, r.right, S(18)); y += S(22);
		y += gm.Layout(0, y, r.right);
		Place(saveGm, 0, y, S(120), S(28));
		Place(removeGm, S(130), y, S(120), S(28));
		Place(hint, S(266), y + S(6), r.right - S(266), S(18));
		Scrollable(y + m_scroll + S(40));
	}

private:
	Form form, gm;
	HWND status{}, save{}, unstuck{}, clearPk{}, h{}, saveGm{}, removeGm{}, hint{};
	Row gmRow, shown;

	// nivel acima do maximo normal vira master; avisa quando a classe ainda nao usa esse master
	bool Levels(Row & set)
	{
		const GameData & d = app->data;
		if (set.count(L"cLevel") && ToInt(set[L"cLevel"]) > d.maxNormal)
		{
			set[L"mLevel"] = ToStr(ToInt(set[L"cLevel"]) - d.maxNormal);
			set[L"cLevel"] = ToStr(d.maxNormal);
		}
		if (!set.count(L"mLevel") && !set.count(L"Class")) return true;

		const int code = (int)ToInt(set.count(L"Class") ? set[L"Class"] : Get(row, L"Class"));
		const long long master = ToInt(set.count(L"mLevel") ? set[L"mLevel"] : Get(row, L"mLevel"));
		const int base = code >> 4;
		const bool skip2nd = base == 3 || base == 4 || base == 6 || base == 7;
		int changes = 0;	// igual ao ChangeUP do servidor
		for (int bit = 1; bit <= 8; bit <<= 1) changes += (code & bit) != 0;

		if (master > 0 && changes < (skip2nd ? 1 : 2))
			return Confirm(app->main, L"Essa classe ainda nao chegou na 3a, que e quem usa master level. Gravar mesmo assim?");
		if (master > d.maxMaster3rd && changes < 3)
			return Confirm(app->main, L"Acima de " + ToStr(d.maxMaster3rd) + L" de master o servidor so evolui quem ja fez a classe seguinte (" +
				ClassLabel((base << 4) | (skip2nd ? 14 : 7)) + L"). Gravar mesmo assim?");
		return true;
	}

	// os botoes rapidos so mexem na tela; grava com "Salvar personagem"
	void Set(const wstring & col, const wstring & value)
	{
		if (name.empty()) return;
		for (const Field & f : form.fields)
		{
			const wstring v = form.Value(f, row);
			if (!v.empty()) shown[f.column] = v;
		}
		shown[col] = value;
	}

	// monta so os campos que existem na tabela
	void Fields()
	{
		if (!form.fields.empty()) return;
		std::vector<std::pair<long long, wstring>> classes, maps;
		for (const auto & c : ClassChoices()) classes.push_back({ c.id, c.name });
		for (const auto & m : app->data.maps) maps.push_back({ m.first, ToStr(m.first) + L" - " + m.second });
		const long long i32 = INT32_MAX, i64 = INT64_MAX;
		std::vector<Field> all = {
			{ L"Name", L"Nome", Field::READONLY }, { L"Class", L"Classe", Field::COMBO, classes }, { L"cLevel", L"Level (pode digitar ate " + ToStr(app->data.maxNormal + app->data.maxMaster) + L")", Field::INT, {}, 1, app->data.maxNormal + app->data.maxMaster },
			{ L"mLevel", L"Master level (max. " + ToStr(app->data.maxMaster) + L")", Field::INT, {}, 0, app->data.maxMaster }, { L"Experience", L"Experiencia", Field::INT, {}, 0, i64 },
			{ L"LevelUpPoint", L"Pontos livres", Field::INT, {}, 0, i32 }, { L"mlPoint", L"Pontos master", Field::INT, {}, 0, i32 },
			{ L"i4thSkillPoint", L"Pontos 4a classe", Field::INT, {}, 0, i32 }, { L"mlExperience", L"Exp. master", Field::INT, {}, 0, i64 },
			{ L"mlNextExp", L"Prox. exp. master", Field::INT, {}, 0, i64 },
			{ L"Strength", L"Strength", Field::INT, {}, 0, 65535 }, { L"Dexterity", L"Agility", Field::INT, {}, 0, 65535 },
			{ L"Vitality", L"Vitality", Field::INT, {}, 0, 65535 }, { L"Energy", L"Energy", Field::INT, {}, 0, 65535 },
			{ L"Leadership", L"Command", Field::INT, {}, 0, 65535 },
			{ L"Money", L"Zen", Field::INT, {}, 0, 2000000000 }, { L"Ruud", L"Ruud", Field::INT, {}, 0, i32 },
			{ L"RESETS", L"Resets", Field::INT, {}, 0, i32 }, { L"GrandResets", L"Grand resets", Field::INT, {}, 0, 255 },
			{ L"InventoryExpansion", L"Expansoes de inventario", Field::INT, {}, 0, 4 },
			{ L"MapNumber", L"Mapa", maps.empty() ? Field::INT : Field::COMBO, maps }, { L"MapPosX", L"Posicao X", Field::INT, {}, 0, 255 },
			{ L"MapPosY", L"Posicao Y", Field::INT, {}, 0, 255 },
			{ L"CtlCode", L"Tipo do personagem", Field::COMBO, { { 0, L"Normal" }, { 1, L"BLOQUEADO" }, { 2, L"Itens travados" }, { 8, L"Administrador" }, { 32, L"Event GM" } } },
			{ L"ChatLimitTime", L"Mudo (minutos)", Field::INT, {}, 0, 32767 },
			{ L"PkCount", L"PK mortes", Field::INT, {}, 0, i32 },
			{ L"PkLevel", L"PK situacao", Field::COMBO, { { 1, L"Heroi 2" }, { 2, L"Heroi 1" }, { 3, L"Normal" }, { 4, L"Aviso" }, { 5, L"Assassino 1" }, { 6, L"Assassino 2" } } },
			{ L"PkTime", L"PK tempo", Field::INT, {}, 0, i32 }, { L"FruitAddPoint", L"Frutas (+)", Field::INT, {}, 0, i32 },
			{ L"FruitDecPoint", L"Frutas (-)", Field::INT, {}, 0, i32 },
			{ L"AddStrength", L"Bonus Strength", Field::INT, {}, 0, i32 }, { L"AddDexterity", L"Bonus Agility", Field::INT, {}, 0, i32 },
			{ L"AddVitality", L"Bonus Vitality", Field::INT, {}, 0, i32 }, { L"AddEnergy", L"Bonus Energy", Field::INT, {}, 0, i32 },
			{ L"AddLeadership", L"Bonus Command", Field::INT, {}, 0, i32 } };
		std::vector<Column> cols;
		app->src->Schema(CHR, L"Character", cols);
		for (const Field & f : all)
			for (const Column & c : cols)
				if (c.name == f.column) { form.fields.push_back(f); break; }
		form.Build(*this);
	}

	void Save()
	{
		if (name.empty()) return;
		Row set;
		std::set<wstring> nulls;
		wstring err;
		if (!form.Changes(row, set, nulls, err)) { Error(app->main, err); return; }
		if (set.empty() && nulls.empty()) { app->Notice(L"Nada foi alterado."); return; }
		if (set.count(L"Class") && !Confirm(app->main, L"Trocar a CLASSE de " + name + L"?\n\nDe:  " +
			ClassLabel((int)ToInt(Get(row, L"Class"))) + L"\nPara:  " + ClassLabel((int)ToInt(set[L"Class"]))))
			return;
		if (!Levels(set)) return;
		if (app->repo.SaveCharacter(account, name, set, nulls, row))
		{
			Load(account, name);
			if (saved) saved();
		}
	}
};

// ------------------------------------------------------------------ aba skills (Character.MagicList)
class SkillsView : public Panel
{
public:
	App * app = nullptr;
	wstring account, name;
	Row row;
	std::vector<Magic> magic;
	bool dirty = false;

	void Build(App * a)
	{
		app = a;
		h1 = Label(L"SKILLS DO PERSONAGEM", false, theme::res.bold);
		h2 = Label(L"TODAS AS SKILLS (duplo clique adiciona)", false, theme::res.bold);
		have.Create(hwnd, { { L"ID", 60 }, { L"Skill", 220 }, { L"Nivel", 50 }, { L"Grupo 4th", 70 }, { L"Link", 50 } }, true);
		all.Create(hwnd, { { L"ID", 60 }, { L"Skill", 260 } }, true);
		search = Edit(ES_AUTOHSCROLL, L"Buscar skill por nome ou numero");
		OnChange(search, [this] { FillAll(); });
		levelLabel = Label(L"Nivel:");
		level = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		SetText(level, L"0");
		addBtn = Button(L"<< Adicionar", [this] { Add(); });
		removeBtn = Button(L"Remover selecionadas", [this]
		{
			std::vector<int> rows;
			for (int i = -1; (i = ListView_GetNextItem(have.hwnd, i, LVNI_SELECTED)) >= 0;) rows.push_back(i);
			for (auto it = rows.rbegin(); it != rows.rend(); ++it) magic.erase(magic.begin() + *it);
			if (!rows.empty()) { dirty = true; Fill(); }
		}, 2);
		setLevel = Button(L"Aplicar nivel", [this]
		{
			const int lv = std::min<int>(255, (int)ToInt(GetText(level)));
			for (int i = -1; (i = ListView_GetNextItem(have.hwnd, i, LVNI_SELECTED)) >= 0;) { magic[i].level = lv; dirty = true; }
			Fill();
		});
		saveBtn = Button(L"Salvar skills", [this]
		{
			if (name.empty()) return;
			if (app->repo.SaveMagic(account, name, row, magic)) Load(account, name);
		}, 1);
		undo = Button(L"Descartar", [this] { Load(account, name); });
		status = Label(L"");
	}

	void Load(const wstring & acc, const wstring & charName)
	{
		account = acc;
		name = charName;
		row.clear();
		if (!name.empty()) app->src->One(CHR, L"Character", { { L"Name", name } }, row);
		magic = DecodeMagic(FromHex(Get(row, L"MagicList")));
		dirty = false;
		Fill();
		FillAll();
	}

	void Layout() override
	{
		if (!status) return;
		const RECT r = Client();
		const int half = (r.right - S(12)) / 2;
		Place(h1, 0, 0, half, S(18));
		Place(h2, half + S(12), 0, half, S(18));
		Place(search, half + S(15), S(25), half - S(6), S(18));
		Place(have.hwnd, 0, S(22), half, r.bottom - S(100));
		Place(all.hwnd, half + S(12), S(50), half, r.bottom - S(128));
		const int y = r.bottom - S(70);
		Place(removeBtn, 0, y, S(160), S(28));
		Place(levelLabel, S(172), y + S(6), S(40), S(18));
		Place(level, S(216), y + S(5), S(40), S(18));
		Place(setLevel, S(266), y, S(100), S(28));
		Place(addBtn, half + S(12), y, S(120), S(28));
		Place(saveBtn, 0, y + S(36), S(140), S(30));
		Place(undo, S(150), y + S(36), S(90), S(30));
		Place(status, S(252), y + S(43), r.right - S(252), S(18));
	}

	void OnNotify(NMHDR * n) override
	{
		if (have.Handle(n, nullptr)) return;
		all.Handle(n, nullptr, [this](int) { Add(); });
	}

private:
	List have, all;
	HWND h1{}, h2{}, search{}, levelLabel{}, level{}, addBtn{}, removeBtn{}, setLevel{}, saveBtn{}, undo{}, status{};
	std::vector<int> ids;

	void Fill()
	{
		have.Clear();
		for (const Magic & m : magic)
			have.Add({ ToStr(m.skill), app->data.SkillName(m.skill), ToStr(m.level),
				m.group4th == 0xFF ? L"-" : ToStr(m.group4th), m.link4th == 0xFF ? L"-" : ToStr(m.link4th) });
		SetText(status, ToStr(magic.size()) + L" skills" + (dirty ? L"  -  ALTERACOES NAO SALVAS" : L"") +
			L"   (o servidor ainda soma as skills padrao da classe no login)");
	}

	void FillAll()
	{
		const wstring text = Lower(Trim(GetText(search)));
		SendMessageW(all.hwnd, WM_SETREDRAW, FALSE, 0);
		all.Clear();
		ids.clear();
		for (const auto & s : app->data.skills)
		{
			if (!text.empty() && Lower(s.second).find(text) == wstring::npos && ToStr(s.first) != text) continue;
			all.Add({ ToStr(s.first), s.second });
			ids.push_back(s.first);
		}
		SendMessageW(all.hwnd, WM_SETREDRAW, TRUE, 0);
	}

	void Add()
	{
		if (name.empty()) return;
		const int lv = std::min<int>(255, (int)ToInt(GetText(level)));
		for (int i = -1; (i = ListView_GetNextItem(all.hwnd, i, LVNI_SELECTED)) >= 0;)
		{
			const int id = ids[i];
			const bool has = std::any_of(magic.begin(), magic.end(), [id](const Magic & m) { return m.skill == id; });
			if (has || magic.size() >= MAGIC_SLOTS) continue;
			Magic m;
			m.skill = id;
			m.level = lv;
			magic.push_back(m);
			dirty = true;
		}
		Fill();
	}
};

// ------------------------------------------------------------------ pagina principal
class ExplorerPage : public Page
{
public:
	const wchar_t * Title() const override { return L"Contas e personagens"; }

	void Build() override
	{
		search = Edit(ES_AUTOHSCROLL, L"Conta, personagem, e-mail ou IP");
		find = Button(L"Buscar", [this] { Search(); }, 1);
		accounts.Create(hwnd, { { L"Conta", 110 }, { L"Status", 60 }, { L"Achou por", 60 } });
		newAccount = Button(L"+ Nova conta", [this] { NewAccount(); });
		charsLabel = Label(L"PERSONAGENS", false, theme::res.bold);
		chars.Create(hwnd, { { L"Nome", 72 }, { L"Classe", 132 }, { L"Nivel", 40 } });
		newId = Edit(ES_AUTOHSCROLL, L"Conta nova");
		newPass = Edit(ES_AUTOHSCROLL, L"Senha");
		create = Button(L"Criar", [this] { Create(); });

		const wchar_t * names[5] = { L"Conta", L"Personagem", L"Inventario", L"Bau", L"Skills" };
		for (int i = 0; i < 5; ++i) tabs[i] = Button(names[i], [this, i] { Tab(i); });

		const DWORD style = WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS;
		account.Create(hwnd, style);
		account.Build(app);
		character.Create(hwnd, style);
		character.Build(app);
		inventory.Create(hwnd, style);
		inventory.Build(app, false);
		warehouse.Create(hwnd, style);
		warehouse.Build(app, true);
		skills.Create(hwnd, style);
		skills.Build(app);

		account.saved = [this] { Search(); };
		character.saved = [this] { LoadCharacters(); };
		inventory.reload = [this] { LoadInventory(); };
		inventory.save = [this]
		{
			if (charName.empty()) return false;
			return app->repo.SaveInventory(accountId, charName, invRow, inventory.items);
		};
		warehouse.reload = [this] { LoadWarehouse(); };
		warehouse.save = [this]
		{
			if (accountId.empty()) return false;
			return app->repo.SaveWarehouse(accountId, whRow, whExists, warehouse.items, warehouse.Money());
		};
		for (HWND h : { newId, newPass, create }) ShowWindow(h, SW_HIDE);
		Tab(0);
	}

	void Activate() override
	{
		if (!app->connected()) return;
		if (ListView_GetItemCount(accounts.hwnd) == 0) Search();
	}

	void Reset() override
	{
		if (!built) return;
		accountId.clear();
		charName.clear();
		accounts.Clear();
		chars.Clear();
		SetText(search, L"");
		inventory.dirty = warehouse.dirty = skills.dirty = false;
	}

	bool CanLeave() override
	{
		if (!inventory.dirty && !warehouse.dirty && !skills.dirty) return true;
		if (!Confirm(app->main, L"Existem alteracoes NAO salvas em inventario, bau ou skills. Descartar?")) return false;
		inventory.dirty = warehouse.dirty = skills.dirty = false;
		return true;
	}

	// abre direto em uma conta / personagem / slot (usado pela busca de itens)
	void Open(const wstring & acc, const wstring & character_, int slot)
	{
		SetText(search, acc);
		Search();
		SelectAccount(acc);
		if (!character_.empty())
		{
			charName = character_;
			LoadCharacter();
			for (size_t i = 0; i < charRows.size(); ++i)
				if (Get(charRows[i], L"Name") == character_) chars.Select((int)i);
			Tab(2);
			inventory.grid.Select(slot);
		}
		else
		{
			Tab(3);
			warehouse.grid.Select(slot);
		}
	}

	void Tab(int index)
	{
		tab = index;
		Panel * views[5] = { &account, &character, &inventory, &warehouse, &skills };
		for (int i = 0; i < 5; ++i)
		{
			views[i]->Show(i == index);
			SetActive(tabs[i], i == index);
		}
		Refresh();
	}

	void Layout() override
	{
		if (!search) return;
		const RECT r = Client();
		const int left = r.right < S(900) ? S(250) : S(310), h = r.bottom;
		Place(search, S(3), S(3), left - S(92), S(20));
		Place(find, left - S(80), 0, S(80), S(26));
		const int listH = (h - S(130)) * 55 / 100;
		Place(accounts.hwnd, 0, S(34), left, listH);
		int y = S(34) + listH + S(6);
		Place(newAccount, 0, y, S(120), S(26));
		Place(newId, S(3), y + S(36), S(120), S(18));
		Place(newPass, S(136), y + S(36), S(100), S(18));
		Place(create, S(246), y + S(32), S(64), S(26));
		y += showNew ? S(66) : S(34);
		Place(charsLabel, 0, y, left, S(18));
		Place(chars.hwnd, 0, y + S(22), left, h - y - S(22));

		const int x = left + S(16), w = r.right - x;
		const int tw = std::min<int>(S(118), w / 5);
		for (int i = 0; i < 5; ++i) Place(tabs[i], x + i * tw, 0, tw - S(4), S(30));
		account.Move(x, S(42), w, h - S(42));
		character.Move(x, S(42), w, h - S(42));
		inventory.Move(x, S(42), w, h - S(42));
		warehouse.Move(x, S(42), w, h - S(42));
		skills.Move(x, S(42), w, h - S(42));
	}

	void OnNotify(NMHDR * n) override
	{
		if (accounts.Handle(n, [this](int row) { if (row < (int)found.size()) SelectAccount(found[row].id); })) return;
		chars.Handle(n, [this](int row)
		{
			if (row >= (int)charRows.size()) return;
			const wstring name = Get(charRows[row], L"Name");
			if (name == charName) return;
			if ((inventory.dirty || skills.dirty) && !Confirm(app->main, L"Descartar alteracoes nao salvas de " + charName + L"?")) return;
			charName = name;
			LoadCharacter();
			if (tab == 0) Tab(1);
		});
	}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		if (msg == WM_NOTIFY)
		{
			LRESULT res = 0;
			if (List::CustomDraw((NMHDR *)lp, accounts, res)) return res;
		}
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

	ItemsView inventory, warehouse;

private:
	HWND search{}, find{}, newAccount{}, charsLabel{}, newId{}, newPass{}, create{}, tabs[5]{};
	List accounts, chars;
	std::vector<AccountRef> found;
	std::vector<Row> charRows;
	wstring accountId, charName;
	Row invRow, whRow;
	bool whExists = false, showNew = false;
	int tab = 0;
	AccountView account;
	CharacterView character;
	SkillsView skills;

	void Refresh() { Layout(); }

	void Search()
	{
		if (!Ready()) return;
		if (!app->repo.SearchAccounts(Trim(GetText(search)), found)) { app->Failed(L"Falha na busca."); return; }
		accounts.Clear();
		for (const AccountRef & a : found)
			accounts.Add({ a.id, OnlineText(a.online), a.info }, a.online ? theme::Green : theme::Text);
	}

	void SelectAccount(const wstring & id)
	{
		if (id == accountId) return;
		if (!CanLeave()) return;
		accountId = id;
		charName.clear();
		account.Load(id);
		LoadCharacters();
		LoadCharacter();
		LoadWarehouse();
	}

	void LoadCharacters()
	{
		app->repo.Characters(accountId, charRows);
		chars.Clear();
		for (const Row & c : charRows)
			chars.Add({ Get(c, L"Name"), ClassLabel((int)GetInt(c, L"Class")), Get(c, L"cLevel") + (GetInt(c, L"mLevel") ? L"+" + Get(c, L"mLevel") : L"") });
	}

	void LoadCharacter()
	{
		character.Load(accountId, charName);
		skills.Load(accountId, charName);
		LoadInventory();
	}

	void LoadInventory()
	{
		invRow.clear();
		if (!charName.empty()) app->src->One(CHR, L"Character", { { L"Name", charName } }, invRow);
		inventory.classBase = invRow.count(L"Class") ? (int)GetInt(invRow, L"Class") >> 4 : -1;
		inventory.Load(FromHex(Get(invRow, L"Inventory")), charName.empty() ? 0 : INVENTORY_SLOTS);
	}

	void LoadWarehouse()
	{
		whRow.clear();
		whExists = !accountId.empty() && app->repo.LoadWarehouse(accountId, whRow);
		warehouse.Load(FromHex(Get(whRow, L"Items")), accountId.empty() ? 0 : WAREHOUSE_SLOTS, Get(whRow, L"Money"));
	}

	void NewAccount()
	{
		showNew = !showNew;
		for (HWND h : { newId, newPass, create }) ShowWindow(h, showNew ? SW_SHOW : SW_HIDE);
		Layout();
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	void Create()
	{
		if (!Ready()) return;
		const wstring id = Trim(GetText(newId));
		if (!app->repo.CreateAccount(id, Trim(GetText(newPass)), L"")) return;
		SetText(newId, L"");
		SetText(newPass, L"");
		NewAccount();
		SetText(search, id);
		Search();
	}
};
}
