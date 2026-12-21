// MuEditor - editor de contas, personagens e itens do MU Season 22 (IGCN).
// Uso: MuEditor.exe            abre normal (conecta com MuEditor.ini / config.ini do DataServer)
//      MuEditor.exe --demo     abre com dados de mentira, sem banco
#include "common.h"
#include "castle.h"
#include "demo.h"
#include <objidl.h>
#include <gdiplus.h>
#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "ole32.lib")
#pragma comment(linker, "\"/manifestdependency:type='win32' name='Microsoft.Windows.Common-Controls' version='6.0.0.0' processorArchitecture='*' publicKeyToken='6595b64144ccf1df' language='*'\"")

namespace mu
{
// ------------------------------------------------------------------ conexao
class ConnectionPage : public Page
{
public:
	std::function<void()> connect, demo;

	const wchar_t * Title() const override { return L"Conexao"; }

	void Build() override
	{
		h = Label(L"BANCO DE DADOS", false, theme::res.bold);
		const wchar_t * names[8] = { L"Servidor SQL (ex.: (local) ou IP\\INSTANCIA)", L"Usuario (vazio = autenticacao do Windows)", L"Senha",
			L"Banco dos personagens", L"Banco das contas", L"Sal da senha (SHA256)", L"Pasta IGCData do servidor", L"Criptografia da senha das contas" };
		for (int i = 0; i < 8; ++i) label[i] = Label(names[i]);
		server = Edit();
		user = Edit();
		pass = Edit(ES_PASSWORD | ES_AUTOHSCROLL);
		chr = Edit();
		acc = Edit();
		salt = Edit();
		igc = Edit();
		type = Combo();
		FillCombo(type, { L"0 - sem criptografia", L"1 - WZ_MD5", L"2 - MD5", L"3 - SHA256" });
		readOnly = Check(L"Somente leitura (nada e gravado). Desmarque depois de conferir que os itens aparecem certos.");
		go = Button(L"Salvar e conectar", [this] { Apply(); if (connect) connect(); }, 1);
		demoBtn = Button(L"Modo demonstracao", [this] { if (demo) demo(); });
		note = Label(L"Os valores vem do config.ini do DataServer quando ele e encontrado. O que voce mudar aqui fica no MuEditor.ini (a senha fica em texto).");
		Fill();
	}

	void Activate() override { Fill(); }

	void Layout() override
	{
		if (!note) return;
		const RECT r = Client();
		const int w = std::min<int>(r.right, S(720)), half = (w - S(16)) / 2;
		int y = -m_scroll;
		Place(h, 0, y, w, S(18)); y += S(28);
		auto field = [&](int i, HWND c, int x, int cw)
		{
			Place(label[i], x, y, cw, S(17));
			Place(c, x + S(3), y + S(22), cw - S(6), S(19));
		};
		field(0, server, 0, w); y += S(52);
		field(1, user, 0, half); field(2, pass, half + S(16), half); y += S(52);
		field(3, chr, 0, half); field(4, acc, half + S(16), half); y += S(52);
		Place(label[7], 0, y, half, S(17)); Place(type, 0, y + S(19), half, S(200));
		field(5, salt, half + S(16), half); y += S(52);
		field(6, igc, 0, w); y += S(56);
		Place(readOnly, 0, y, w, S(22)); y += S(36);
		Place(go, 0, y, S(180), S(34));
		Place(demoBtn, S(190), y, S(180), S(34)); y += S(46);
		Place(note, 0, y, r.right, S(18));
		Scrollable(y + m_scroll + S(24));
	}

private:
	HWND h{}, label[8]{}, server{}, user{}, pass{}, chr{}, acc{}, salt{}, igc{}, type{}, readOnly{}, go{}, demoBtn{}, note{};

	void Fill()
	{
		const Config & c = app->cfg;
		SetText(server, c.server);
		SetText(user, c.user);
		SetText(pass, c.pass);
		SetText(chr, c.characterDb);
		SetText(acc, c.accountDb);
		SetText(salt, c.passwordSalt);
		SetText(igc, c.igcData);
		SendMessageW(type, CB_SETCURSEL, c.passwordType, 0);
		Button_SetCheck(readOnly, c.readOnly ? BST_CHECKED : BST_UNCHECKED);
	}

	void Apply()
	{
		Config & c = app->cfg;
		const bool wasReadOnly = c.readOnly;
		c.server = Trim(GetText(server));
		c.user = Trim(GetText(user));
		c.pass = GetText(pass);
		c.characterDb = Trim(GetText(chr));
		c.accountDb = Trim(GetText(acc));
		c.passwordSalt = GetText(salt);
		c.igcData = Trim(GetText(igc));
		c.passwordType = ComboSel(type);
		c.readOnly = Button_GetCheck(readOnly) == BST_CHECKED;
		if (wasReadOnly && !c.readOnly && !Confirm(app->main, L"Liberar GRAVACAO no banco? Faca um backup do SQL Server antes da primeira alteracao."))
		{
			c.readOnly = true;
			Button_SetCheck(readOnly, BST_CHECKED);
		}
		c.SaveConnection();
	}
};

// ------------------------------------------------------------------ janela principal
class MainWindow : public Panel
{
public:
	App app;

	void Start(bool demoMode, bool quiet)
	{
		back = theme::Side;
		app.cfg.Load();
		Create(nullptr, WS_OVERLAPPEDWINDOW | WS_CLIPCHILDREN, L"MuEditor - Season 22", WS_EX_CONTROLPARENT);
		app.main = hwnd;
		BOOL dark = TRUE;
		DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));

		pages.emplace_back(explorer = new ExplorerPage());
		pages.emplace_back(new FinderPage());
		pages.emplace_back(new GremoryPage());
		pages.emplace_back(new ClassPage());
		pages.emplace_back(new CastlePage());
		pages.emplace_back(new TablePage(L"Guilds e Gens", { { CHR, L"Guild", L"Guilds" }, { CHR, L"GuildMember", L"Membros de guild" },
			{ CHR, L"IGC_Gens", L"Gens" }, { CHR, L"MuCrywolf_DATA", L"Crywolf" }, { CHR, L"MuCastle_NPC", L"Portoes e estatuas do castelo" } }));
		pages.emplace_back(new TablePage(L"Banimentos, VIP e GM", { { ACC, L"IGC_AccountBan", L"Contas banidas" },
			{ ACC, L"IGC_MachineID_Banned", L"Computadores (HWID) banidos" }, { CHR, L"IGC_BlockChat", L"Bloqueio de chat" },
			{ ACC, L"T_VIPList", L"Lista VIP" }, { CHR, L"T_GMSystem", L"Game Masters" } }));
		pages.emplace_back(new TablePage(L"Online, buffs e loja", { { ACC, L"MEMB_STAT", L"Status online" }, { ACC, L"ConnectionHistory", L"Historico de conexao" },
			{ CHR, L"IGC_PeriodBuffInfo", L"Buffs com tempo" }, { CHR, L"IGC_PeriodItemInfo", L"Itens com tempo" },
			{ ACC, L"T_InGameShop_Point", L"Moedas (WCoin / Goblin)" }, { CHR, L"T_InGameShop_Items", L"Itens da loja (cash shop)" },
			{ CHR, L"IGC_SeasonPass", L"Season Pass" }, { CHR, L"IGC_ResetInfo", L"Resets" } }));
		pages.emplace_back(new TablePage(L"Todas as tabelas", {}));
		pages.emplace_back(new MaintenancePage());
		pages.emplace_back(connection = new ConnectionPage());

		for (size_t i = 0; i < pages.size(); ++i)
		{
			pages[i]->app = &app;
			nav.push_back(Button(pages[i]->Title(), [this, i] { Go((int)i); }, 3));
		}
		logButton = Button(L"Mostrar / esconder log", [this] { app.log.Toggle(); });
		status = Label(L"", true);

		app.log.Open(hwnd);
		app.openItem = [this](const wstring & account, const wstring & character, int slot)
		{
			Go(0);
			explorer->Open(account, character, slot);
		};
		connection->connect = [this] { Connect(); };
		connection->demo = [this] { Demo(); };

		const int w = std::min(S(1500), GetSystemMetrics(SM_CXSCREEN) - S(40));
		const int h = std::min(S(900), GetSystemMetrics(SM_CYSCREEN) - S(80));
		SetWindowPos(hwnd, nullptr, quiet ? -20000 : (GetSystemMetrics(SM_CXSCREEN) - w) / 2,
			quiet ? 0 : std::max(0, (GetSystemMetrics(SM_CYSCREEN) - h) / 2 - S(20)), w, h, SWP_NOZORDER);
		ShowWindow(hwnd, quiet ? SW_SHOWNOACTIVATE : SW_SHOW);

		LoadData();
		if (demoMode) Demo();
		else if (!app.cfg.server.empty()) Connect();
		else Go((int)pages.size() - 1);
		UpdateWindow(hwnd);
	}

	void Go(int index)
	{
		if (index == current) return;
		if (current >= 0 && !pages[current]->CanLeave()) return;
		current = index;
		app.log.module = pages[index]->Title();
		Page * p = pages[index].get();
		if (!p->built)
		{
			p->Create(hwnd, WS_CHILD | WS_CLIPCHILDREN | WS_CLIPSIBLINGS);
			p->Build();
			p->built = true;
		}
		for (size_t i = 0; i < pages.size(); ++i)
		{
			if (pages[i]->built) pages[i]->Show((int)i == index);
			SetActive(nav[i], (int)i == index);
		}
		Layout();
		p->Activate();
		InvalidateRect(hwnd, nullptr, TRUE);
	}

	void Layout() override
	{
		if (!status) return;
		const RECT r = Client();
		const int side = Side(), top = S(58), bottom = S(26);
		for (size_t i = 0; i < nav.size(); ++i) Place(nav[i], 0, top + (int)i * S(40), side, S(40));
		Place(logButton, S(12), r.bottom - S(42), side - S(24), S(28));
		Place(status, side + S(16), r.bottom - S(21), r.right - side - S(24), S(18));
		if (current >= 0 && pages[current]->built)
			pages[current]->Move(side + S(16), top + S(8), r.right - side - S(32), r.bottom - top - bottom - S(12));
	}

	void Paint(HDC dc, const RECT & r) override
	{
		const int side = Side(), top = S(58);
		RECT content = { side, 0, r.right, r.bottom };
		Fill(dc, content, theme::Bg);
		RECT logo = { S(16), S(8), side, S(34) };
		Text(dc, L"MuEditor", logo, theme::Gold, theme::res.title);
		RECT sub = { S(17), S(32), side, S(50) };
		Text(dc, L"Season 22  |  IGCN", sub, theme::Muted, theme::res.font);
		if (current >= 0)
		{
			RECT title = { side + S(16), S(10), r.right - S(420), S(48) };
			Text(dc, pages[current]->Title(), title, theme::Text, theme::res.title);
		}
		// selo do modo
		wstring badge = L"SEM CONEXAO";
		COLORREF color = theme::Red;
		if (app.src)
		{
			if (app.src->demo) { badge = L"DEMONSTRACAO - dados de mentira"; color = theme::Purple; }
			else if (app.src->readOnly) { badge = L"SOMENTE LEITURA - " + app.cfg.server; color = theme::Blue; }
			else { badge = L"GRAVANDO EM " + app.cfg.server + L" / " + app.cfg.characterDb; color = theme::Green; }
		}
		RECT b = { r.right - S(416), S(14), r.right - S(16), S(44) };
		Fill(dc, b, theme::Card);
		Frame(dc, b, color);
		Text(dc, badge, b, color, theme::res.bold, DT_CENTER | DT_VCENTER | DT_SINGLELINE | DT_END_ELLIPSIS);
		RECT line = { side, top, r.right, top + 1 };
		Fill(dc, line, theme::Line);
	}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		switch (msg)
		{
		case WM_CLOSE:
			if (current >= 0 && !pages[current]->CanLeave()) return 0;
			DestroyWindow(hwnd);
			return 0;
		case WM_GETMINMAXINFO:
		{
			MINMAXINFO * m = (MINMAXINFO *)lp;
			m->ptMinTrackSize = { std::min(S(1024), GetSystemMetrics(SM_CXSCREEN)), std::min(S(660), GetSystemMetrics(SM_CYSCREEN) - S(60)) };
			return 0;
		}
		case WM_DESTROY:
			PostQuitMessage(0);
			return 0;
		}
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

	HWND Current() const { return current >= 0 ? pages[current]->hwnd : nullptr; }

	ExplorerPage * explorer = nullptr;
	ConnectionPage * connection = nullptr;

private:
	std::vector<std::unique_ptr<Page>> pages;

	int Side() const { return Client().right < S(1150) ? S(170) : S(200); }
	std::vector<HWND> nav;
	HWND logButton{}, status{};
	int current = -1;

	void LoadData()
	{
		app.data.items.clear();
		app.data.Load(Config::Resolve(app.cfg.igcData.empty() ? L"IGCData" : app.cfg.igcData));
		SetText(status, ToStr(app.data.items.size()) + L" itens, " + ToStr(app.data.skills.size()) + L" skills e " +
			ToStr(app.data.maps.size()) + L" mapas lidos de " + app.cfg.igcData);
		for (const auto & w : app.data.warnings) app.log.Add(false, w);
	}

	void Reset()
	{
		for (auto & p : pages) p->Reset();
		const int keep = current;
		current = -1;
		InvalidateRect(hwnd, nullptr, TRUE);
		Go(keep < 0 || keep == (int)pages.size() - 1 ? 0 : keep);
	}

	void Connect()
	{
		SetCursor(LoadCursorW(nullptr, IDC_WAIT));
		LoadData();
		auto source = std::make_unique<OdbcSource>();
		if (!source->Open(app.cfg))
		{
			const wstring why = source->error;
			app.log.Add(false, L"Conexao falhou: " + why);
			Go((int)pages.size() - 1);
			return;
		}
		app.Attach(std::move(source));
		app.log.Add(true, L"Conectado em " + app.cfg.server + (app.src->readOnly ? L" (somente leitura)" : L" (gravacao liberada)"), false);
		Reset();
	}

	void Demo()
	{
		app.Attach(MakeDemo());
		app.log.Add(true, L"Modo demonstracao ativo: nada e gravado em banco.", false);
		Reset();
	}
};

// ------------------------------------------------------------------ captura de tela (usada nos testes)
static bool SavePng(HWND hwnd, const fs::path & file)
{
	RECT r;
	GetWindowRect(hwnd, &r);
	HDC screen = GetDC(nullptr), mem = CreateCompatibleDC(screen);
	HBITMAP bmp = CreateCompatibleBitmap(screen, r.right - r.left, r.bottom - r.top);
	HGDIOBJ old = SelectObject(mem, bmp);
	PrintWindow(hwnd, mem, 2 /*PW_RENDERFULLCONTENT*/);
	SelectObject(mem, old);
	CLSID png;
	CLSIDFromString(L"{557CF406-1A04-11D3-9A73-0000F81EF32E}", &png);
	bool ok;
	{
		Gdiplus::Bitmap image(bmp, nullptr);
		ok = image.Save(file.c_str(), &png) == Gdiplus::Ok;
	}
	DeleteObject(bmp);
	DeleteDC(mem);
	ReleaseDC(nullptr, screen);
	return ok;
}

static void Pump(int ms)
{
	const DWORD until = GetTickCount() + ms;
	MSG m;
	while (GetTickCount() < until)
	{
		while (PeekMessageW(&m, nullptr, 0, 0, PM_REMOVE)) { TranslateMessage(&m); DispatchMessageW(&m); }
		Sleep(10);
	}
}
}

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR cmd, int)
{
	using namespace mu;
	SetProcessDPIAware();
	HDC dc = GetDC(nullptr);
	theme::g_dpi = GetDeviceCaps(dc, LOGPIXELSX);
	ReleaseDC(nullptr, dc);
	INITCOMMONCONTROLSEX ic = { sizeof(ic), ICC_LISTVIEW_CLASSES | ICC_STANDARD_CLASSES };
	InitCommonControlsEx(&ic);
	theme::res.Create();
	Gdiplus::GdiplusStartupInput gin;
	ULONG_PTR gtoken = 0;
	Gdiplus::GdiplusStartup(&gtoken, &gin, nullptr);

	const std::wstring args = cmd ? cmd : L"";
	const size_t shotPos = args.find(L"--shots ");
	const bool shots = shotPos != std::wstring::npos;

	{
		MainWindow w;
		w.Start(shots || args.find(L"--demo") != std::wstring::npos, shots);

		if (shots)	// --shots <pasta>: percorre as telas em modo demonstracao e salva PNGs
		{
			const fs::path dir = Trim(args.substr(shotPos + 8));
			std::error_code ec;
			fs::create_directories(dir, ec);
			auto shot = [&](const wchar_t * name) { Pump(250); SavePng(w.hwnd, dir / name); };
			w.explorer->Open(L"admin", L"Heroi", 3);
			shot(L"inventario.png");
			w.explorer->Tab(1);
			shot(L"personagem.png");
			w.explorer->Tab(0);
			shot(L"conta.png");
			w.explorer->Tab(3);
			shot(L"bau.png");
			w.explorer->Tab(4);
			shot(L"skills.png");
			const wchar_t * names[] = { L"localizar.png", L"entregar.png", L"classes.png", L"castle.png", L"guilds.png", L"banimentos.png",
				L"online.png", L"tabelas.png", L"manutencao.png", L"conexao.png" };
			for (int i = 0; i < 10; ++i) { w.Go(i + 1); shot(names[i]); if (i == 3) { SendMessageW(w.Current(), WM_VSCROLL, SB_PAGEDOWN, 0); shot(L"castle2.png"); SendMessageW(w.Current(), WM_VSCROLL, SB_PAGEDOWN, 0); shot(L"castle3.png"); } }
			// kit de set: equipado e na bolsa, com as opcoes replicadas
			w.Go(0);
			w.explorer->Open(L"admin", L"Arqueira", 0);
			w.explorer->inventory.AddKit(2, 7 * 512 + 1, true, false);
			w.explorer->inventory.AddKit(-1, 7 * 512 + 1, false, false);
			w.explorer->inventory.items[2].setLevel(13);
			w.explorer->inventory.items[2].setLuck(true);
			w.explorer->inventory.items[2].setExcellent(0x3F);
			w.explorer->inventory.SyncSet(2);
			w.explorer->inventory.grid.Select(2);
			shot(L"kit.png");
			w.explorer->inventory.dirty = false;
			// asas: seletor aberto pelo espaco "Asa" e painel da asa
			{
				ItemPicker picker;
				picker.Open(w.hwnd, w.app.data, 1, 7);
				Pump(300);
				SavePng(picker.hwnd, dir / L"seletor_asas.png");
				DestroyWindow(picker.hwnd);
				ItemPicker all;
				all.Open(w.hwnd, w.app.data, -1, -1);
				Pump(300);
				SavePng(all.hwnd, dir / L"seletor_todos.png");
				DestroyWindow(all.hwnd);
			}
			{
				Item wing = w.app.data.NewItem(12 * 512 + 36);	// Wings of Storm (DK)
				wing.setLevel(15);
				wing.setOption(7);
				wing.setExcellent(0x20 | 0x0A);
				w.explorer->inventory.items[7] = wing;
				w.explorer->inventory.grid.Select(7);
				shot(L"asa.png");
				w.explorer->inventory.dirty = false;
			}
			SetWindowPos(w.hwnd, nullptr, 0, 0, S(1024), S(700), SWP_NOMOVE | SWP_NOZORDER);
			w.Go(0);
			w.explorer->Open(L"admin", L"Heroi", 3);
			shot(L"pequeno.png");
			w.explorer->Tab(3);
			shot(L"pequeno_bau.png");
			w.Go(4);
			shot(L"pequeno_castle.png");
			w.app.log.module = L"Personagem";
			w.app.repo.SaveCharacter(L"admin", L"Heroi", { { L"Money", L"2000001" } }, {}, Row{ { L"Money", L"2000000" } });
			w.app.repo.SaveCharacter(L"jogador1", L"Delicia", { { L"Money", L"1" } }, {}, Row());
			Pump(400);
			SavePng(w.app.log.hwnd, dir / L"log.png");
			DestroyWindow(w.hwnd);
		}

		MSG msg;
		while (GetMessageW(&msg, nullptr, 0, 0) > 0)
		{
			HWND root = GetAncestor(msg.hwnd, GA_ROOT);
			if (root && IsDialogMessageW(root, &msg)) continue;
			TranslateMessage(&msg);
			DispatchMessageW(&msg);
		}
	}
	Gdiplus::GdiplusShutdown(gtoken);
	return 0;
}
