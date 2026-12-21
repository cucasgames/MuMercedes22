// Estado compartilhado, janela de log e base das paginas.
#pragma once
#include "ui.h"
#include "repo.h"

namespace mu
{
// ------------------------------------------------------------------ janela de log (abre sozinha a cada gravacao)
class Logger : public Panel
{
public:
	wstring module = L"Editor";

	void Open(HWND owner)
	{
		back = theme::Card;
		Create(nullptr, WS_POPUP | WS_CAPTION | WS_SYSMENU | WS_THICKFRAME | WS_CLIPCHILDREN, L"Log do MuEditor", WS_EX_TOOLWINDOW | WS_EX_CONTROLPARENT);
		SetWindowLongPtrW(hwnd, GWLP_HWNDPARENT, (LONG_PTR)owner);
		BOOL dark = TRUE;
		DwmSetWindowAttribute(hwnd, 20, &dark, sizeof(dark));
		list.Create(hwnd, { { L"Hora", 66 }, { L"Modulo", 110 }, { L"Resultado", 70 }, { L"Mensagem", 900 } });
		criticalOnly = Check(L"Abrir somente quando der erro");
		writeSql = Check(L"Registrar comandos SQL");
		clear = Button(L"Limpar", [this] { list.Clear(); });
		file = Button(L"Abrir arquivo", [] { ShellExecuteW(nullptr, L"open", (ExeDir() / L"MuEditor.log").c_str(), nullptr, nullptr, SW_SHOWNORMAL); });

		RECT o;
		GetWindowRect(owner, &o);
		SetWindowPos(hwnd, nullptr, o.right - S(640), o.bottom - S(270), S(624), S(250), SWP_NOZORDER | SWP_NOACTIVATE);
		Layout();
	}

	void Add(bool ok, const wstring & message, bool pop = true)
	{
		if (!ok) AuditLog(L"ERRO [" + module + L"] " + message);
		const int row = list.Add({ TimeStamp(L"%H:%M:%S"), module, ok ? L"OK" : L"ERRO", message }, ok ? theme::Green : theme::Red);
		ListView_EnsureVisible(list.hwnd, row, FALSE);
		if (pop && (!ok || Button_GetCheck(criticalOnly) != BST_CHECKED) && !IsWindowVisible(hwnd))
			ShowWindow(hwnd, SW_SHOWNOACTIVATE);
	}

	void Sql(const wstring & sql)
	{
		if (Button_GetCheck(writeSql) != BST_CHECKED) return;
		list.Add({ TimeStamp(L"%H:%M:%S"), module, L"SQL", sql }, theme::Muted);
		AuditLog(L"SQL " + sql);
	}

	void Toggle() { ShowWindow(hwnd, IsWindowVisible(hwnd) ? SW_HIDE : SW_SHOW); }

	void Layout() override
	{
		if (!list.hwnd) return;
		const RECT r = Client();
		Place(list.hwnd, 0, 0, r.right, r.bottom - S(40));
		Place(criticalOnly, S(10), r.bottom - S(30), S(200), S(22));
		Place(writeSql, S(215), r.bottom - S(30), S(180), S(22));
		Place(file, r.right - S(190), r.bottom - S(32), S(100), S(26));
		Place(clear, r.right - S(84), r.bottom - S(32), S(74), S(26));
	}

	void OnNotify(NMHDR * n) override
	{
		list.Handle(n, nullptr, [this](int row)
		{
			wchar_t text[2048]{};
			ListView_GetItemText(list.hwnd, row, 3, text, 2048);
			Info(hwnd, text, L"Detalhe do log");
		});
	}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		if (msg == WM_CLOSE) { Show(false); return 0; }
		LRESULT res = 0;
		if (msg == WM_NOTIFY && List::CustomDraw((NMHDR *)lp, list, res)) return res;
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

	List list;

private:
	HWND criticalOnly{}, writeSql{}, clear{}, file{};
};

// ------------------------------------------------------------------ estado
struct App
{
	Config cfg;
	GameData data;
	std::unique_ptr<Source> src;
	Repo repo;
	Logger log;
	HWND main = nullptr;
	std::function<void(const wstring & account, const wstring & character, int slot)> openItem;
	std::function<void()> refreshHeader;

	bool connected() const { return src != nullptr; }

	void Attach(std::unique_ptr<Source> source)
	{
		src = std::move(source);
		repo.src = src.get();
		repo.cfg = &cfg;
		src->readOnly = cfg.readOnly && !src->demo;
		src->backupDir = Config::Resolve(cfg.backupDir);
		if (src->demo) src->backupDir /= L"demo";
		src->onEvent = [this](bool ok, const wstring & m) { log.Add(ok, m); };
		src->onSql = [this](const wstring & sql) { log.Sql(sql); };
	}

	// aviso que nao veio de uma gravacao (ex.: item nao cabe)
	void Notice(const wstring & m) { log.Add(false, m); }

	void Failed(const wstring & what) { Error(main, what + L"\n\n" + (src ? repo.error() : L"")); }
};

// ------------------------------------------------------------------ pagina
class Page : public Panel
{
public:
	App * app = nullptr;
	bool built = false;

	virtual const wchar_t * Title() const = 0;
	virtual void Build() = 0;
	virtual void Activate() {}
	virtual bool CanLeave() { return true; }
	virtual void Reset() {}		// apos reconectar

	HWND Parent() const { return app->main; }

	bool Ready()
	{
		if (app->connected()) return true;
		Error(app->main, L"Conecte no banco primeiro (menu Conexao).");
		return false;
	}
};

inline wstring OnlineText(bool online) { return online ? L"ONLINE" : L"offline"; }
}
