// Castle Siege explicado: situacao atual, data da guerra, horarios, dono, impostos, inscritas e modo de teste.
// Regras tiradas do GameServer (CastleSiege.cpp) e das procedures WZ_CS_* do banco.
#pragma once
#include "tools.h"
#include "castlexml.h"

namespace mu
{
class CastlePage : public Page
{
public:
	const wchar_t * Title() const override { return L"Castle Siege"; }

	void Build() override
	{
		intro = Wrap(L"Castle Siege: a cada ciclo as guilds se inscrevem, entregam Mark of Lord, o jogo escolhe 3 atacantes e no dia da "
			L"guerra quem registrar a Crown fica com o castelo. Depois o ciclo recomeca sozinho. Na guerra, dois membros ficam nos "
			L"Crown Switches enquanto o Guild Master usa a Crown.");
		warn = Wrap(L"IMPORTANTE: feche os GameServers antes de salvar e ligue de novo depois. O servidor so le estes dados quando liga "
			L"(e grava por cima deles enquanto esta rodando).");
		h0 = Header(L"SITUACAO AGORA");
		status = Wrap(L"");
		SetWindowLongPtrW(status, GWLP_USERDATA, 0);
		lGroup = Label(L"Grupo do servidor");
		group = Combo();
		OnChange(group, [this] { LoadRow(); });
		reload = Button(L"Recarregar", [this] { Load(); });

		h1 = Header(L"1. QUANDO E A PROXIMA GUERRA?");
		lDate = Label(L"Dia da guerra (DD/MM/AAAA)");
		date = Edit();
		OnChange(date, [this] { if (!loading) Preview(); });
		in7 = Button(L"Daqui a 7 dias", [this] { SetBattleIn(BattleDay()); });
		in14 = Button(L"Daqui a 14 dias", [this] { SetBattleIn(BattleDay() + 7); });
		clearReg = Check(L"Apagar as inscricoes antigas de guild (comecar do zero)");
		saveDate = Button(L"Salvar data", [this] { SaveDate(); }, 1);
		dateWarn = Wrap(L"");
		SetWindowLongPtrW(dateWarn, GWLP_USERDATA, 0);
		timeline.Create(hwnd, { { L"Fase", 210 }, { L"Quando", 150 }, { L"O que acontece", 420 } });

		h2 = Header(L"2. HORARIOS DE CADA FASE (vale para todos os ciclos)");
		schedHelp = Wrap(L"\"Dia\" e contado a partir do inicio do ciclo (dia 0). A guerra padrao e no dia 7, das 08:00 as 10:00, e o ciclo "
			L"dura 14 dias. Fica no arquivo IGCData\\Events\\CastleSiege.xml.");
		for (int i = 0; i < 9; ++i)
		{
			rowName[i] = Label(StageName(i + 1), false);
			rowDay[i] = Edit(ES_NUMBER | ES_AUTOHSCROLL);
			rowHour[i] = Edit(ES_NUMBER | ES_AUTOHSCROLL);
			rowMin[i] = Edit(ES_NUMBER | ES_AUTOHSCROLL);
			const Stage d = castle::Defaults()[i];
			rowHint[i] = Label(L"padrao: dia " + ToStr(d.day) + L", " + Clock(d.hour, d.minute));
			for (HWND h : { rowDay[i], rowHour[i], rowMin[i] })
				OnChange(h, [this] { if (!loading) Preview(); });
		}
		colDay = Label(L"Dia");
		colHour = Label(L"Hora");
		colMin = Label(L"Min.");
		saveSched = Button(L"Salvar horarios", [this] { SaveSchedule(); }, 1);
		defSched = Button(L"Voltar ao padrao", [this]
		{
			ShowSchedule(castle::Defaults());
			Preview();
			app->log.Add(true, L"Horarios padrao colocados na tela. Clique em \"Salvar horarios\" para gravar.", false);
		});

		h3 = Header(L"3. QUEM E O DONO DO CASTELO?");
		ownerHelp = Wrap(L"O dono defende o castelo na proxima guerra, cobra os impostos e usa o cofre. Padrao: sem dono.");
		owner = Combo();
		zeroTax = Check(L"Zerar cofre e impostos (o jogo faz isso quando o castelo troca de dono)");
		Button_SetCheck(zeroTax, BST_CHECKED);
		saveOwner = Button(L"Salvar dono", [this] { SaveOwner(); }, 1);

		h4 = Header(L"4. COFRE E IMPOSTOS");
		const wchar_t * names[4] = { L"Cofre do castelo (zen)", L"Imposto da Chaos Machine (0 a 3 %)", L"Imposto das lojas NPC (0 a 3 %)",
			L"Entrada da Land of Trials (0 a 300000 zen)" };
		for (int i = 0; i < 4; ++i)
		{
			lTax[i] = Label(names[i]);
			tax[i] = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		}
		saveTax = Button(L"Salvar impostos", [this] { SaveTax(); }, 1);

		h5 = Header(L"5. GUILDS INSCRITAS PARA ATACAR");
		regHelp = Wrap(L"Atacam as 3 com mais pontos. Pontos = Marks x 5 + numero de membros + nivel do Guild Master / 4. "
			L"O dono nao se inscreve: ele ja defende.");
		reg.Create(hwnd, { { L"Guild", 110 }, { L"Marks", 60 }, { L"Membros", 75 }, { L"Nivel do GM", 90 }, { L"Pontos", 65 }, { L"Vai atacar?", 120 } });
		regGuild = Combo();
		lMarks = Label(L"Marks:");
		marks = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		SetText(marks, L"0");
		addReg = Button(L"Inscrever guild", [this] { AddReg(); });
		delReg = Button(L"Remover selecionada", [this] { RemoveReg(); }, 2);

		h6 = Header(L"6. TESTE RAPIDO: COMECAR UMA FASE DAQUI A POUCOS MINUTOS");
		testHelp = Wrap(L"Grava um pedido no CastleSiege.xml. Ligue o GameServer Siege ANTES do horario; ele usa o pedido uma vez e apaga. "
			L"As atacantes sao escolhidas na fase de anuncio: forcando a guerra direto, pode nao haver atacante.");
		testStage = Combo();
		FillCombo(testStage, { StageName(1), StageName(3), StageName(5), StageName(6), StageName(7) }, 4);
		lMinutes = Label(L"daqui a (minutos)");
		minutes = Edit(ES_NUMBER | ES_AUTOHSCROLL);
		SetText(minutes, L"10");
		test = Button(L"Agendar teste", [this] { ScheduleTest(); });
	}

	void Activate() override
	{
		if (app->connected()) Load();
	}

	void Reset() override
	{
		if (!built) return;
		row.clear();
		rows.clear();
		timeline.Clear();
		reg.Clear();
	}

	void Layout() override
	{
		if (!test) return;
		const RECT r = Client();
		const int w = std::min<int>(r.right - S(8), S(1000));
		int y = -m_scroll;
		auto text = [&](HWND h, int gap = 8) { const int th = Height(h, w); Place(h, 0, y, w, th); y += th + S(gap); };
		auto head = [&](HWND h) { y += S(10); Place(h, 0, y, w, S(20)); y += S(26); };
		auto edit = [&](HWND h, int x, int ew) { Place(h, x + S(3), y + S(4), ew - S(6), S(18)); };

		text(intro);
		text(warn);
		head(h0);
		text(status);
		const bool many = rows.size() > 1;
		ShowWindow(lGroup, many ? SW_SHOW : SW_HIDE);
		ShowWindow(group, many ? SW_SHOW : SW_HIDE);
		Place(reload, 0, y, S(120), S(28));
		Place(lGroup, S(140), y + S(6), S(120), S(18));
		Place(group, S(264), y + S(2), S(90), S(200));
		y += S(36);

		head(h1);
		Place(lDate, 0, y + S(5), S(190), S(18));
		edit(date, S(196), S(120));
		Place(in7, S(328), y, S(120), S(28));
		Place(in14, S(456), y, S(120), S(28));
		y += S(36);
		Place(clearReg, 0, y, w, S(22)); y += S(28);
		text(dateWarn);
		Place(timeline.hwnd, 0, y, w, S(204)); y += S(212);
		Place(saveDate, 0, y, S(160), S(32)); y += S(40);

		head(h2);
		text(schedHelp);
		Place(colDay, S(236), y, S(50), S(18));
		Place(colHour, S(296), y, S(50), S(18));
		Place(colMin, S(356), y, S(50), S(18));
		y += S(20);
		for (int i = 0; i < 9; ++i)
		{
			Place(rowName[i], 0, y + S(5), S(228), S(18));
			edit(rowDay[i], S(236), S(52));
			edit(rowHour[i], S(296), S(52));
			edit(rowMin[i], S(356), S(52));
			Place(rowHint[i], S(420), y + S(5), w - S(420), S(18));
			y += S(28);
		}
		y += S(4);
		Place(saveSched, 0, y, S(160), S(32));
		Place(defSched, S(170), y, S(160), S(32));
		y += S(40);

		head(h3);
		text(ownerHelp);
		Place(owner, 0, y + S(2), S(220), S(400));
		Place(saveOwner, S(232), y, S(130), S(28));
		y += S(34);
		Place(zeroTax, 0, y, w, S(22)); y += S(28);

		head(h4);
		for (int i = 0; i < 4; ++i)
		{
			Place(lTax[i], 0, y + S(5), S(270), S(18));
			edit(tax[i], S(280), S(140));
			y += S(30);
		}
		Place(saveTax, 0, y, S(160), S(32)); y += S(40);

		head(h5);
		text(regHelp);
		Place(reg.hwnd, 0, y, w, S(150)); y += S(158);
		Place(regGuild, 0, y + S(2), S(180), S(300));
		Place(lMarks, S(192), y + S(6), S(50), S(18));
		edit(marks, S(246), S(70));
		Place(addReg, S(328), y, S(140), S(28));
		Place(delReg, S(478), y, S(180), S(28));
		y += S(40);

		head(h6);
		text(testHelp);
		Place(testStage, 0, y + S(2), S(260), S(300));
		Place(lMinutes, S(272), y + S(6), S(110), S(18));
		edit(minutes, S(386), S(60));
		Place(test, S(458), y, S(130), S(28));
		y += S(44);
		Scrollable(y + m_scroll);
	}

	void OnNotify(NMHDR *) override {}

	LRESULT Message(UINT msg, WPARAM wp, LPARAM lp) override
	{
		LRESULT res = 0;
		if (msg == WM_NOTIFY && List::CustomDraw((NMHDR *)lp, timeline, res)) return res;
		return DefWindowProcW(hwnd, msg, wp, lp);
	}

private:
	using Stage = castle::Stage;
	struct Day { int year = 0, month = 0, day = 0; };

	HWND intro{}, warn{}, h0{}, status{}, lGroup{}, group{}, reload{}, h1{}, lDate{}, date{}, in7{}, in14{}, clearReg{}, saveDate{}, dateWarn{},
		h2{}, schedHelp{}, rowName[9]{}, rowDay[9]{}, rowHour[9]{}, rowMin[9]{}, rowHint[9]{}, colDay{}, colHour{}, colMin{}, saveSched{},
		defSched{}, h3{}, ownerHelp{}, owner{}, zeroTax{}, saveOwner{}, h4{}, lTax[4]{}, tax[4]{}, saveTax{}, h5{}, regHelp{}, regGuild{},
		lMarks{}, marks{}, addReg{}, delReg{}, h6{}, testHelp{}, testStage{}, lMinutes{}, minutes{}, test{};
	List timeline, reg;
	std::vector<Row> rows;
	Row row;
	std::vector<wstring> guilds, registered;
	bool loading = false;

	// ------------------------------------------------------------ textos e datas
	static const wchar_t * StageName(int s)
	{
		static const wchar_t * n[] = { L"?", L"Inscricao das guilds", L"Pausa (fim da inscricao)", L"Entrega de Mark of Lord",
			L"Pausa (fim das marks)", L"Anuncio das atacantes", L"Preparacao", L"GUERRA COMECA", L"Guerra termina", L"Fim do ciclo" };
		return n[(s >= 1 && s <= 9) ? s : 0];
	}

	static const wchar_t * StageHelp(int s)
	{
		static const wchar_t * n[] = { L"", L"Guild Master inscreve a guild no NPC do castelo", L"Ninguem faz nada",
			L"Inscritas entregam Mark of Lord para somar pontos", L"Ninguem faz nada", L"O jogo escolhe as 3 com mais pontos",
			L"Aviso no jogo, todos se preparam", L"Atacar portoes e estatuas e registrar a Crown", L"Quem registrou a Crown e o novo dono",
			L"Datas avancam e inscricoes zeram sozinhas" };
		return n[(s >= 1 && s <= 9) ? s : 0];
	}

	static wstring Two(int v) { return (v < 10 ? L"0" : L"") + ToStr(v); }
	static wstring Clock(int h, int m) { return Two(h) + L":" + Two(m); }
	static wstring Br(const Day & d) { return Two(d.day) + L"/" + Two(d.month) + L"/" + ToStr(d.year); }

	static time_t Time(const Day & d, int addDays = 0, int hour = 0, int minute = 0)
	{
		tm t{};
		t.tm_year = d.year - 1900;
		t.tm_mon = d.month - 1;
		t.tm_mday = d.day + addDays;
		t.tm_hour = hour;
		t.tm_min = minute;
		t.tm_isdst = -1;
		return mktime(&t);
	}

	static Day Of(time_t v)
	{
		tm t{};
		localtime_s(&t, &v);
		return { t.tm_year + 1900, t.tm_mon + 1, t.tm_mday };
	}

	static Day Add(const Day & d, int days) { return Of(Time(d, days, 12)); }
	static Day Today() { return Of(time(nullptr)); }
	static wstring When(time_t v)
	{
		tm t{};
		localtime_s(&t, &v);
		return Br(Of(v)) + L" " + Clock(t.tm_hour, t.tm_min);
	}

	static bool FromSql(const wstring & s, Day & d) { return swscanf_s(s.c_str(), L"%d-%d-%d", &d.year, &d.month, &d.day) == 3; }
	static wstring ToSql(const Day & d) { return ToStr(d.year) + L"-" + Two(d.month) + L"-" + Two(d.day) + L" 00:00:00"; }

	static bool FromBr(const wstring & s, Day & d)
	{
		if (swscanf_s(s.c_str(), L"%d/%d/%d", &d.day, &d.month, &d.year) != 3 || d.year < 2000 || d.year > 2090) return false;
		const Day back = Add(d, 0);
		return back.day == d.day && back.month == d.month;
	}

	// ------------------------------------------------------------ controles
	HWND Wrap(const wstring & t)
	{
		HWND h = Label(t);
		SetWindowLongW(h, GWL_STYLE, GetWindowLongW(h, GWL_STYLE) & ~SS_ELLIPSISMASK);
		return h;
	}

	HWND Header(const wstring & t) { return Label(t, false, theme::res.bold); }

	static int Height(HWND h, int width)
	{
		const wstring s = GetText(h);
		if (s.empty()) return 0;
		HDC dc = GetDC(h);
		HGDIOBJ old = SelectObject(dc, theme::res.font);
		RECT r = { 0, 0, width, 0 };
		DrawTextW(dc, s.c_str(), (int)s.size(), &r, DT_CALCRECT | DT_WORDBREAK | DT_NOPREFIX);
		SelectObject(dc, old);
		ReleaseDC(h, dc);
		return r.bottom + S(2);
	}

	// ------------------------------------------------------------ horarios (XML)
	fs::path XmlPath() const { return Config::Resolve(app->cfg.igcData.empty() ? L"IGCData" : app->cfg.igcData) / L"Events" / L"CastleSiege.xml"; }

	std::vector<Stage> ReadSchedule()
	{
		wstring text;
		return ReadUtf8(XmlPath(), text) ? castle::ReadSchedule(text) : castle::Defaults();
	}

	// altera so os numeros dentro das marcacoes, mantendo comentarios e formato
	bool EditXml(const std::function<bool(wstring &)> & change, const wstring & done)
	{
		if (app->src->demo) { app->log.Add(true, L"(demonstracao: o arquivo nao e alterado) " + done); return true; }
		if (app->src->readOnly) { app->log.Add(false, L"Editor em modo SOMENTE LEITURA. Desmarque em Conexao para gravar."); return false; }
		wstring text;
		if (!ReadUtf8(XmlPath(), text)) { app->log.Add(false, L"Nao consegui ler " + XmlPath().wstring()); return false; }
		wstring original = text;
		if (!change(text)) { app->log.Add(false, L"O CastleSiege.xml nao tem o formato esperado; nada foi gravado."); return false; }

		std::error_code ec;
		fs::create_directories(app->src->backupDir, ec);
		const fs::path backup = app->src->backupDir / (L"CastleSiege_" + TimeStamp(L"%Y%m%d_%H%M%S") + L".xml");
		if (!WriteUtf8(backup, original, false)) { app->log.Add(false, L"Nao consegui salvar o backup; nada foi gravado."); return false; }
		if (!WriteUtf8(XmlPath(), text, false)) { app->log.Add(false, L"Nao consegui gravar " + XmlPath().wstring()); return false; }
		app->log.Add(true, done + L" (backup: " + backup.filename().wstring() + L")");
		return true;
	}

	std::vector<Stage> ScreenSchedule() const
	{
		std::vector<Stage> out;
		for (int i = 0; i < 9; ++i)
			out.push_back({ i + 1, (int)ToInt(GetText(rowDay[i])), (int)ToInt(GetText(rowHour[i])), (int)ToInt(GetText(rowMin[i])) });
		return out;
	}

	void ShowSchedule(const std::vector<Stage> & s)
	{
		loading = true;
		for (int i = 0; i < 9; ++i)
		{
			SetText(rowDay[i], ToStr(s[i].day));
			SetText(rowHour[i], ToStr(s[i].hour));
			SetText(rowMin[i], ToStr(s[i].minute));
		}
		loading = false;
	}

	int BattleDay() const { return (int)ToInt(GetText(rowDay[6]), 7); }
	int CycleDays() const { return (int)ToInt(GetText(rowDay[8]), 14); }

	// ------------------------------------------------------------ leitura
	wstring Group() const { return Get(row, L"MAP_SVR_GROUP"); }

	void Load()
	{
		rows.clear();
		std::vector<wstring> names;
		Table t;
		if (app->src->Exists(CHR, L"MuCastle_DATA") && app->src->Select(CHR, L"MuCastle_DATA", {}, {}, L"MAP_SVR_GROUP", 20, t))
			for (size_t i = 0; i < t.size(); ++i)
			{
				rows.push_back(t.row(i));
				names.push_back(Get(rows.back(), L"MAP_SVR_GROUP"));
			}
		FillCombo(group, names);

		guilds.clear();
		if (app->src->Select(CHR, L"Guild", {}, {}, L"", 2000, t))
			for (size_t i = 0; i < t.size(); ++i) guilds.push_back(Get(t.row(i), L"G_Name"));

		ShowSchedule(ReadSchedule());
		LoadRow();
	}

	void LoadRow()
	{
		const int sel = ComboSel(group);
		row = (sel >= 0 && sel < (int)rows.size()) ? rows[sel] : Row();
		const bool has = !row.empty();
		for (HWND h : { saveDate, saveOwner, saveTax, addReg, delReg }) EnableWindow(h, has);

		std::vector<wstring> ownerList = { L"(sem dono)" };
		int ownerSel = 0;
		for (size_t i = 0; i < guilds.size(); ++i)
		{
			ownerList.push_back(guilds[i]);
			if (GetInt(row, L"CASTLE_OCCUPY") != 0 && _wcsicmp(guilds[i].c_str(), Get(row, L"OWNER_GUILD").c_str()) == 0) ownerSel = (int)i + 1;
		}
		FillCombo(owner, ownerList, ownerSel);
		FillCombo(regGuild, guilds);

		const wchar_t * cols[4] = { L"MONEY", L"TAX_RATE_CHAOS", L"TAX_RATE_STORE", L"TAX_HUNT_ZONE" };
		for (int i = 0; i < 4; ++i) SetText(tax[i], has ? ToStr(ToInt(Get(row, cols[i]))) : L"");

		loading = true;
		Day start;
		SetText(date, FromSql(Get(row, L"SIEGE_START_DATE"), start) ? Br(Add(start, BattleDay())) : L"");
		loading = false;

		LoadRegistrations();
		Status();
		Preview();
	}

	void Status()
	{
		Day start, end;
		if (row.empty() || !FromSql(Get(row, L"SIEGE_START_DATE"), start) || !FromSql(Get(row, L"SIEGE_END_DATE"), end))
		{
			SetText(status, L"Ainda nao existe registro do castelo no banco. Ligue o GameServer Siege uma vez: ele cria sozinho. Depois clique em Recarregar.");
			return;
		}
		const std::vector<Stage> s = ScreenSchedule();
		const time_t now = time(nullptr);
		const wstring boss = GetInt(row, L"CASTLE_OCCUPY") != 0 && !Get(row, L"OWNER_GUILD").empty() ? Get(row, L"OWNER_GUILD") : L"ninguem";
		wstring msg = L"Dono do castelo: " + boss + L".\r\nCiclo atual: de " + Br(start) + L" ate " + Br(end) + L". Guerra em " +
			When(Time(start, s[6].day, s[6].hour, s[6].minute)) + L".\r\n";

		if (Time(end) <= Time(Today()))
			msg += L"ATENCAO: O CASTLE SIEGE ESTA DESLIGADO, porque esse ciclo ja venceu. Escolha uma data nova no passo 1.";
		else if (GetInt(row, L"SIEGE_ENDED") != 0)
			msg += L"A guerra deste ciclo ja terminou. O proximo ciclo comeca sozinho em " + Br(end) + L".";
		else if (Time(start) > now)
			msg += L"Aguardando: a inscricao abre em " + Br(start) + L".";
		else
		{
			int current = 0;
			for (int i = 0; i < 9; ++i)
				if (Time(start, s[i].day, s[i].hour, s[i].minute) <= now) current = i;
			msg += L"Fase agora: " + wstring(StageName(current + 1)) + L".";
			if (current < 8)
				msg += L" Depois: " + wstring(StageName(current + 2)) + L" em " + When(Time(start, s[current + 1].day, s[current + 1].hour, s[current + 1].minute)) + L".";
		}
		SetText(status, msg);
	}

	// linha do tempo com a data que esta digitada na tela
	void Preview()
	{
		timeline.Clear();
		Day battle;
		if (!FromBr(Trim(GetText(date)), battle))
		{
			SetText(dateWarn, L"Digite o dia da guerra no formato DD/MM/AAAA.");
			Layout();
			return;
		}
		const std::vector<Stage> s = ScreenSchedule();
		const Day start = Add(battle, -BattleDay());
		const time_t now = time(nullptr);
		for (int i = 0; i < 9; ++i)
		{
			const time_t at = Time(start, s[i].day, s[i].hour, s[i].minute);
			const time_t next = i < 8 ? Time(start, s[i + 1].day, s[i + 1].hour, s[i + 1].minute) : at + 1;
			timeline.Add({ StageName(i + 1), When(at), StageHelp(i + 1) },
				next <= now ? theme::Muted : at <= now ? theme::Gold : theme::Text);
		}

		wstring msg;
		const Day earliest = Add(Today(), BattleDay());
		if (Time(battle, 0, s[6].hour, s[6].minute) <= now)
			msg = L"Essa data ja passou. Escolha um dia no futuro.";
		else if (Time(start, s[3].day, s[3].hour, s[3].minute) <= now)
			msg = L"CUIDADO: com essa data a inscricao e a entrega de marks ja passaram, entao nenhuma guild nova consegue atacar. "
				L"Para ter todas as fases, escolha " + Br(earliest) + L" ou depois.";
		else if (Time(start, s[1].day, s[1].hour, s[1].minute) <= now)
			msg = L"Atencao: a inscricao ja teria passado. Para ter todas as fases, escolha " + Br(earliest) + L" ou depois.";
		else
			msg = L"Data boa: da tempo de todas as fases (linhas cinzas ja passaram, a dourada e a fase de agora).";
		SetText(dateWarn, msg);
		Layout();
	}

	void SetBattleIn(int days)
	{
		SetText(date, Br(Add(Today(), days)));
		Preview();
	}

	void LoadRegistrations()
	{
		reg.Clear();
		registered.clear();
		if (row.empty() || !app->src->Exists(CHR, L"MuCastle_REG_SIEGE")) return;
		Table t;
		if (!app->src->Select(CHR, L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() } }, {}, L"", 100, t)) return;

		struct Entry { wstring name; int marks, members, level, score, seq; bool gaveUp; };
		std::vector<Entry> list;
		for (size_t i = 0; i < t.size(); ++i)
		{
			const Row r = t.row(i);
			Entry e{ Get(r, L"REG_SIEGE_GUILD"), (int)GetInt(r, L"REG_MARKS"), 0, 0, 0, (int)GetInt(r, L"SEQ_NUM"), GetInt(r, L"IS_GIVEUP") != 0 };
			Table members;
			if (app->src->Select(CHR, L"GuildMember", { { L"G_Name", e.name } }, {}, L"", 200, members)) e.members = (int)members.size();
			Row g, c;
			if (app->src->One(CHR, L"Guild", { { L"G_Name", e.name } }, g) && app->src->One(CHR, L"Character", { { L"Name", Get(g, L"G_Master") } }, c))
				e.level = (int)GetInt(c, L"cLevel");
			e.score = e.marks * 5 + e.members + e.level / 4;
			list.push_back(e);
		}
		std::sort(list.begin(), list.end(), [](const Entry & a, const Entry & b) { return a.score != b.score ? a.score > b.score : a.seq < b.seq; });
		int chosen = 0;
		for (const Entry & e : list)
		{
			const bool attacks = !e.gaveUp && chosen < 3;
			if (attacks) ++chosen;
			reg.Add({ e.name, ToStr(e.marks), ToStr(e.members), ToStr(e.level), ToStr(e.score), e.gaveUp ? L"desistiu" : attacks ? L"SIM" : L"nao" });
			registered.push_back(e.name);
		}
	}

	// ------------------------------------------------------------ gravacao
	bool Reloaded(bool ok)
	{
		const int sel = ComboSel(group);
		Load();
		SendMessageW(group, CB_SETCURSEL, sel, 0);
		LoadRow();
		return ok;
	}

	bool DeleteWhere(const wchar_t * table, const std::vector<Filter> & where)
	{
		Table t;
		if (!app->src->Exists(CHR, table) || !app->src->Select(CHR, table, where, {}, L"", 1, t) || t.size() == 0) return true;
		return app->src->Delete(CHR, table, where);
	}

	void SaveDate()
	{
		Day battle;
		if (row.empty() || !FromBr(Trim(GetText(date)), battle)) { app->log.Add(false, L"Data invalida. Use DD/MM/AAAA."); return; }
		const std::vector<Stage> s = ScreenSchedule();
		const Day start = Add(battle, -BattleDay()), end = Add(start, CycleDays());
		if (Time(battle, 0, s[6].hour, s[6].minute) <= time(nullptr) || Time(end) <= Time(Today()))
		{
			app->log.Add(false, L"Essa data ja passou: o servidor desligaria o Castle Siege. Escolha um dia no futuro.");
			return;
		}
		const bool clear = Button_GetCheck(clearReg) == BST_CHECKED;
		if (!Confirm(app->main, L"Marcar a guerra para " + When(Time(battle, 0, s[6].hour, s[6].minute)) + L"?\n\nCiclo: " + Br(start) + L" ate " + Br(end) +
			(clear ? L"\nAs inscricoes de guild serao APAGADAS." : L"\nAs inscricoes de guild sao mantidas.") + L"\n\nOs GameServers estao desligados?")) return;

		bool ok = app->src->Update(CHR, L"MuCastle_DATA", { { L"MAP_SVR_GROUP", Group() } },
			{ { L"SIEGE_START_DATE", ToSql(start) }, { L"SIEGE_END_DATE", ToSql(end) }, { L"SIEGE_ENDED", L"0" }, { L"SIEGE_GUILDLIST_SETTED", L"0" } }, {}, nullptr);
		ok = ok && DeleteWhere(L"MuCastle_SIEGE_GUILDLIST", { { L"MAP_SVR_GROUP", Group() } });
		if (ok && clear) DeleteWhere(L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() } });
		Reloaded(ok);
	}

	void SaveSchedule()
	{
		const std::vector<Stage> s = ScreenSchedule();
		int bad = 0;
		if (!castle::Valid(s, bad))
		{
			app->log.Add(false, wstring(StageName(bad)) + L": cada fase precisa ser depois da anterior (hora 0-23, minuto 0-59, dia ate 60; a inscricao comeca no dia 0).");
			return;
		}
		if (!Confirm(app->main, L"Gravar os novos horarios no CastleSiege.xml?")) return;
		EditXml([&](wstring & text) { return castle::WriteSchedule(text, s); }, L"Horarios do Castle Siege gravados.");
	}

	void SaveOwner()
	{
		if (row.empty()) return;
		const int sel = ComboSel(owner);
		const wstring name = sel > 0 && sel <= (int)guilds.size() ? guilds[sel - 1] : L"";
		const bool zero = Button_GetCheck(zeroTax) == BST_CHECKED;
		if (!Confirm(app->main, (name.empty() ? wstring(L"Deixar o castelo SEM DONO?") : L"Dar o castelo para a guild " + name + L"?") +
			(zero ? L"\nCofre e impostos serao zerados." : L"") + L"\n\nOs GameServers estao desligados?")) return;

		Row set = { { L"CASTLE_OCCUPY", name.empty() ? L"0" : L"1" }, { L"OWNER_GUILD", name } };
		if (zero)
			for (const wchar_t * c : { L"MONEY", L"TAX_RATE_CHAOS", L"TAX_RATE_STORE", L"TAX_HUNT_ZONE" }) set[c] = L"0";
		bool ok = app->src->Update(CHR, L"MuCastle_DATA", { { L"MAP_SVR_GROUP", Group() } }, set, {}, nullptr);
		if (ok && !name.empty()) DeleteWhere(L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() }, { L"REG_SIEGE_GUILD", name } });
		Reloaded(ok);
	}

	void SaveTax()
	{
		if (row.empty()) return;
		const long long money = ToInt(GetText(tax[0]), -1), chaos = ToInt(GetText(tax[1]), -1), store = ToInt(GetText(tax[2]), -1),
			hunt = ToInt(GetText(tax[3]), -1);
		if (money < 0 || chaos < 0 || chaos > 3 || store < 0 || store > 3 || hunt < 0 || hunt > 300000)
		{
			app->log.Add(false, L"Valores fora do limite: impostos de 0 a 3, entrada de 0 a 300000, cofre nao negativo.");
			return;
		}
		Reloaded(app->src->Update(CHR, L"MuCastle_DATA", { { L"MAP_SVR_GROUP", Group() } },
			{ { L"MONEY", ToStr(money) }, { L"TAX_RATE_CHAOS", ToStr(chaos) }, { L"TAX_RATE_STORE", ToStr(store) }, { L"TAX_HUNT_ZONE", ToStr(hunt) } }, {}, nullptr));
	}

	void AddReg()
	{
		if (row.empty()) return;
		const int sel = ComboSel(regGuild);
		if (sel < 0 || sel >= (int)guilds.size()) { app->log.Add(false, L"Escolha a guild. (Se a lista esta vazia, crie a guild no jogo.)"); return; }
		const wstring name = guilds[sel];
		if (GetInt(row, L"CASTLE_OCCUPY") != 0 && _wcsicmp(name.c_str(), Get(row, L"OWNER_GUILD").c_str()) == 0)
		{
			app->log.Add(false, name + L" e a dona do castelo: ela ja defende.");
			return;
		}
		for (const wstring & r : registered)
			if (_wcsicmp(r.c_str(), name.c_str()) == 0) { app->log.Add(false, name + L" ja esta inscrita."); return; }

		Table t;
		long long seq = 0;
		if (app->src->Select(CHR, L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() } }, {}, L"", 200, t))
			for (size_t i = 0; i < t.size(); ++i) seq = std::max(seq, GetInt(t.row(i), L"SEQ_NUM"));
		Reloaded(app->src->Insert(CHR, L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() }, { L"REG_SIEGE_GUILD", name },
			{ L"REG_MARKS", ToStr(ToInt(GetText(marks))) }, { L"IS_GIVEUP", L"0" }, { L"SEQ_NUM", ToStr(seq + 1) } }));
	}

	void RemoveReg()
	{
		const int sel = reg.Selected();
		if (row.empty() || sel < 0 || sel >= (int)registered.size()) { app->log.Add(false, L"Clique numa guild da lista primeiro."); return; }
		if (!Confirm(app->main, L"Remover a inscricao de " + registered[sel] + L"?")) return;
		Reloaded(app->src->Delete(CHR, L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", Group() }, { L"REG_SIEGE_GUILD", registered[sel] } }));
	}

	void ScheduleTest()
	{
		static const int stages[] = { 1, 3, 5, 6, 7 };
		const int sel = ComboSel(testStage);
		const int wait = (int)ToInt(GetText(minutes), 0);
		if (sel < 0 || sel > 4 || wait < 2 || wait > 1440) { app->log.Add(false, L"Escolha a fase e um tempo de 2 a 1440 minutos."); return; }
		const time_t at = time(nullptr) + wait * 60;
		tm t{};
		localtime_s(&t, &at);
		if (!Confirm(app->main, L"Fazer \"" + wstring(StageName(stages[sel])) + L"\" comecar em " + When(at) +
			L"?\n\nLigue (ou reinicie) o GameServer Siege ANTES desse horario.")) return;

		EditXml([&](wstring & text) { return castle::WriteCorrection(text, stages[sel], t.tm_year + 1900, t.tm_mon + 1, t.tm_mday, t.tm_hour, t.tm_min); },
			L"Teste agendado: " + wstring(StageName(stages[sel])) + L" em " + When(at) + L".");
	}
};
}
