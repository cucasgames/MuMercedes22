// Regras de negocio: conta online, senha, inventario, bau, serial, busca de itens, duplicados, GremoryCase.
#pragma once
#include "source.h"
#include "item.h"
#include "gamedata.h"
#include <bcrypt.h>
#pragma comment(lib, "bcrypt.lib")

namespace mu
{
struct AccountRef { wstring id; bool online = false; wstring info; };

struct FoundItem
{
	wstring account, character;		// character vazio = bau
	int slot = 0;
	Item item;
};

struct ItemQuery
{
	int type = -1;			// -1 = qualquer
	int minLevel = 0;
	bool excellentOnly = false, ancientOnly = false;
	unsigned long long serial = 0;
};

class Repo
{
public:
	Source * src = nullptr;
	const Config * cfg = nullptr;

	const wstring & error() const { return m_error.empty() ? src->error : m_error; }

	// ---------------------------------------------------------- contas
	bool IsOnline(const wstring & account)
	{
		Row r;
		return src->One(ACC, L"MEMB_STAT", { { L"memb___id", account } }, r) && GetInt(r, L"ConnectStat") != 0;
	}

	std::set<wstring> OnlineSet()
	{
		std::set<wstring> s;
		Table t;
		if (src->Select(ACC, L"MEMB_STAT", { { L"ConnectStat", L"1" } }, {}, L"", 0, t))
			for (size_t i = 0; i < t.size(); ++i) s.insert(Lower(Get(t.row(i), L"memb___id")));
		return s;
	}

	bool SearchAccounts(const wstring & text, std::vector<AccountRef> & out)
	{
		Clear();
		out.clear();
		const std::set<wstring> online = OnlineSet();
		std::set<wstring> seen;
		auto add = [&](const wstring & id, const wstring & info)
		{
			if (id.empty() || !seen.insert(Lower(id)).second) return;
			out.push_back({ id, online.count(Lower(id)) != 0, info });
		};

		std::vector<Filter> any;
		if (!text.empty()) any = { { L"memb___id", text }, { L"mail_addr", text }, { L"memb_name", text } };
		Table t;
		if (!src->Select(ACC, L"MEMB_INFO", {}, any, L"memb___id", 500, t)) return false;
		for (size_t i = 0; i < t.size(); ++i) add(Get(t.row(i), L"memb___id"), L"");

		if (!text.empty())
		{
			// por nome de personagem
			if (src->Select(CHR, L"Character", {}, { { L"Name", text } }, L"", 100, t))
				for (size_t i = 0; i < t.size(); ++i) add(Get(t.row(i), L"AccountID"), L"char " + Get(t.row(i), L"Name"));
			// por IP
			if (src->Select(ACC, L"MEMB_STAT", {}, { { L"IP", text } }, L"", 100, t))
				for (size_t i = 0; i < t.size(); ++i) add(Get(t.row(i), L"memb___id"), L"IP " + Get(t.row(i), L"IP"));
		}
		return true;
	}

	static Bytes Hash(const wchar_t * alg, const std::string & data)
	{
		Bytes out;
		BCRYPT_ALG_HANDLE h = nullptr;
		if (BCryptOpenAlgorithmProvider(&h, alg, nullptr, 0) != 0) return out;
		DWORD len = 0, got = 0;
		BCryptGetProperty(h, BCRYPT_HASH_LENGTH, (PUCHAR)&len, sizeof(len), &got, 0);
		out.resize(len);
		BCRYPT_HASH_HANDLE hh = nullptr;
		if (BCryptCreateHash(h, &hh, nullptr, 0, nullptr, 0, 0) == 0)
		{
			BCryptHashData(hh, (PUCHAR)data.data(), (ULONG)data.size(), 0);
			BCryptFinishHash(hh, out.data(), len, 0);
			BCryptDestroyHash(hh);
		}
		BCryptCloseAlgorithmProvider(h, 0);
		return out;
	}

	// valor de memb__pwd conforme PasswordEncryptType do DataServer (texto, ou hexadecimal se a coluna for binaria)
	bool PasswordValue(const wstring & account, const wstring & password, wstring & out)
	{
		Clear();
		if (password.empty() || password.size() > 20) return Fail(L"A senha precisa ter de 1 a 20 caracteres.");
		std::vector<Column> cols;
		src->Schema(ACC, L"MEMB_INFO", cols);
		for (const Column & c : cols)
		{
			if (_wcsicmp(c.name.c_str(), L"memb__pwd") == 0 && c.isBinary() != (cfg->passwordType == PW_SHA256))
				return Fail(L"A coluna memb__pwd nao combina com PasswordEncryptType=" + ToStr(cfg->passwordType) + L". Confira o config.ini do DataServer.");
		}
		const std::string pw = Narrow(password, CP_ACP);
		switch (cfg->passwordType)
		{
		case PW_NONE:
			out = password;
			return true;
		case PW_MD5:
		{
			const Bytes d = Hash(BCRYPT_MD5_ALGORITHM, pw);
			out = Lower(Hex(d.data(), d.size()));
			return true;
		}
		case PW_SHA256:
		{
			const Bytes d = Hash(BCRYPT_SHA256_ALGORITHM, pw + Narrow(account, CP_ACP) + Narrow(cfg->passwordSalt, CP_ACP));
			out = Hex(d.data(), d.size());
			return true;
		}
		default:
			return Fail(L"PasswordEncryptType 1 (WZ_MD5) depende da DLL do SQL: troque a senha pelo site ou pelo SQL.");
		}
	}

	bool SetPassword(const wstring & account, const wstring & password)
	{
		wstring value;
		if (!PasswordValue(account, password, value)) return false;
		return src->Update(ACC, L"MEMB_INFO", { { L"memb___id", account } }, { { L"memb__pwd", value } }, {}, nullptr);
	}

	static bool ValidName(const wstring & s, size_t min, size_t max)
	{
		if (s.size() < min || s.size() > max) return false;
		return std::all_of(s.begin(), s.end(), [](wchar_t c) { return iswalnum(c) || c == L'_'; });
	}

	bool CreateAccount(const wstring & id, const wstring & password, const wstring & mail)
	{
		Clear();
		if (!ValidName(id, 4, 10)) return Fail(L"Conta: 4 a 10 letras ou numeros.");
		Row exists;
		if (src->One(ACC, L"MEMB_INFO", { { L"memb___id", id } }, exists)) return Fail(L"Essa conta ja existe.");
		wstring value;
		if (!PasswordValue(id, password, value)) return false;
		Row r = { { L"memb___id", id }, { L"memb__pwd", value }, { L"memb_name", id }, { L"sno__numb", L"1111111111111" },
			{ L"bloc_code", L"0" }, { L"ctl1_code", L"0" } };
		if (!mail.empty()) r[L"mail_addr"] = mail;
		return src->Insert(ACC, L"MEMB_INFO", r);
	}

	// grava (ou cria) a linha 1:1 de uma conta (AccountCharacter, T_InGameShop_Point, T_VIPList)
	bool Upsert(DbId db, const wstring & table, const wstring & keyCol, const wstring & key, const Row & set, const std::set<wstring> & nulls,
		const Row & old, const Row & defaults)
	{
		Clear();
		if (set.empty() && nulls.empty()) return true;
		Row current;
		if (src->One(db, table, { { keyCol, key } }, current))
			return src->Update(db, table, { { keyCol, key } }, set, nulls, &old);
		Row r = defaults;
		for (const auto & kv : set) r[kv.first] = kv.second;
		r[keyCol] = key;
		std::vector<Column> cols;	// descarta padroes de colunas que este banco nao tem
		src->Schema(db, table, cols);
		for (auto it = r.begin(); it != r.end();)
		{
			const bool known = cols.empty() || std::any_of(cols.begin(), cols.end(), [&](const Column & c) { return _wcsicmp(c.name.c_str(), it->first.c_str()) == 0; });
			it = known ? std::next(it) : r.erase(it);
		}
		return src->Insert(db, table, r);
	}

	// ---------------------------------------------------------- personagens
	bool Characters(const wstring & account, std::vector<Row> & out)
	{
		Table t;
		out.clear();
		if (!src->Select(CHR, L"Character", { { L"AccountID", account } }, {}, L"Name", 50, t)) return false;
		for (size_t i = 0; i < t.size(); ++i) out.push_back(t.row(i));
		return true;
	}

	bool GuardOffline(const wstring & account)
	{
		Clear();
		if (IsOnline(account))
			return Fail(L"A conta " + account + L" esta ONLINE. O servidor sobrescreveria a alteracao ao sair. Peca para deslogar e tente de novo.");
		return true;
	}

	bool SaveCharacter(const wstring & account, const wstring & name, const Row & set, const std::set<wstring> & nulls, const Row & old)
	{
		if (!GuardOffline(account)) return false;
		return src->Update(CHR, L"Character", { { L"Name", name }, { L"AccountID", account } }, set, nulls, &old);
	}

	bool SaveInventory(const wstring & account, const wstring & name, const Row & old, const std::vector<Item> & items)
	{
		const Bytes blob = EncodeItems(items, FromHex(Get(old, L"Inventory")));
		return SaveCharacter(account, name, { { L"Inventory", Hex(blob.data(), blob.size(), blob.size()) } }, {}, old);
	}

	bool SaveMagic(const wstring & account, const wstring & name, const Row & old, const std::vector<Magic> & list)
	{
		const Bytes blob = EncodeMagic(list, FromHex(Get(old, L"MagicList")).size());
		return SaveCharacter(account, name, { { L"MagicList", Hex(blob.data(), blob.size(), blob.size()) } }, {}, old);
	}

	// ---------------------------------------------------------- bau
	bool LoadWarehouse(const wstring & account, Row & row)
	{
		Clear();
		row.clear();
		return src->One(CHR, L"warehouse", { { L"AccountID", account } }, row);
	}

	bool SaveWarehouse(const wstring & account, const Row & old, bool exists, const std::vector<Item> & items, const wstring & money)
	{
		if (!GuardOffline(account)) return false;
		if (GetInt(old, L"WHOpen") != 0) return Fail(L"O bau esta marcado como aberto (WHOpen=1). Entre e saia do personagem, ou use a manutencao.");
		const Bytes blob = EncodeItems(items, FromHex(Get(old, L"Items")));
		Row set = { { L"Items", Hex(blob.data(), blob.size(), blob.size()) }, { L"Money", money } };
		if (exists) return src->Update(CHR, L"warehouse", { { L"AccountID", account } }, set, {}, &old);
		set[L"AccountID"] = account;
		set[L"Expanded"] = L"0";
		set[L"WHOpen"] = L"0";
		return src->Insert(CHR, L"warehouse", set);
	}

	bool NewSerial(Item & item)
	{
		Clear();
		const long long s = src->NextSerial();
		if (s <= 0) { src->Emit(false, L"Serial de item: " + src->error); return false; }
		item.setSerial((unsigned long long)s);
		return true;
	}

	// ---------------------------------------------------------- varredura de itens
	bool ScanItems(const std::function<void(const FoundItem &)> & fn)
	{
		Clear();
		Table t;
		if (!src->Select(CHR, L"Character", {}, {}, L"", 0, t)) return false;
		for (size_t i = 0; i < t.size(); ++i)
		{
			const Row r = t.row(i);
			Visit(Get(r, L"AccountID"), Get(r, L"Name"), Get(r, L"Inventory"), INVENTORY_SLOTS, fn);
		}
		if (!src->Select(CHR, L"warehouse", {}, {}, L"", 0, t)) return false;
		for (size_t i = 0; i < t.size(); ++i)
		{
			const Row r = t.row(i);
			Visit(Get(r, L"AccountID"), L"", Get(r, L"Items"), WAREHOUSE_SLOTS, fn);
		}
		return true;
	}

	bool FindItems(const ItemQuery & q, std::vector<FoundItem> & out, size_t max = 2000)
	{
		out.clear();
		return ScanItems([&](const FoundItem & f)
		{
			const Item & it = f.item;
			if (out.size() >= max) return;
			if (q.type >= 0 && it.type() != q.type) return;
			if (it.level() < q.minLevel) return;
			if (q.excellentOnly && it.excellent() == 0) return;
			if (q.ancientOnly && it.ancient() == 0) return;
			if (q.serial != 0 && it.serial() != q.serial) return;
			out.push_back(f);
		});
	}

	// mesmo serial em dois lugares = item clonado (serial 0 e -1 nao contam)
	bool FindDuplicates(std::vector<std::vector<FoundItem>> & out)
	{
		std::map<unsigned long long, std::vector<FoundItem>> bySerial;
		const bool ok = ScanItems([&](const FoundItem & f)
		{
			const unsigned long long s = f.item.serial();
			if (s != 0 && s != ~0ULL && (s & 0xFFFFFFFFULL) != 0xFFFFFFFFULL) bySerial[s].push_back(f);
		});
		out.clear();
		for (const auto & kv : bySerial)
			if (kv.second.size() > 1) out.push_back(kv.second);
		return ok;
	}

	// ---------------------------------------------------------- GremoryCase (entrega item mesmo com a conta online)
	bool GiveGremory(const wstring & account, const wstring & name, int storage, const Item & it, int receiveDays, int itemDays)
	{
		Clear();
		if (it.empty()) return Fail(L"Escolha um item.");
		const long long serial = src->NextGremorySerial();
		if (serial <= 0) { src->Emit(false, L"Serial do GremoryCase: " + src->error); return false; }
		const long long now = (long long)time(nullptr);
		const long long recvEnd = now + (long long)receiveDays * 86400;
		const long long itemEnd = itemDays > 0 ? now + (long long)itemDays * 86400 : 0;
		const wstring fmt = L"%Y-%m-%dT%H:%M:00";

		// byte 10: bonus em item com socket, harmony nos outros
		bool socketItem = false;
		for (int i = 0; i < 5; ++i) socketItem = socketItem || it.socket(i) != 0xFF;
		const int bonus = socketItem ? (it.harmony() == 0 ? 255 : it.harmony()) : 255;
		const int harmony = socketItem ? 0 : it.harmony();

		Row r = {
			{ L"AccountID", account }, { L"Name", name }, { L"GCType", ToStr(storage) }, { L"GiveType", L"100" },
			{ L"ItemType", ToStr(it.group()) }, { L"ItemIndex", ToStr(it.index()) }, { L"Level", ToStr(it.level()) },
			{ L"ItemDur", ToStr(it.durability()) }, { L"Skill", ToStr(it.skill()) }, { L"Luck", ToStr(it.luck()) }, { L"Opt", ToStr(it.option()) },
			{ L"SetOpt", ToStr(it.ancient()) }, { L"NewOpt", ToStr(it.excellent()) }, { L"BonusSocketOpt", ToStr(bonus) },
			{ L"SocketOpt1", ToStr(it.socket(0)) }, { L"SocketOpt2", ToStr(it.socket(1)) }, { L"SocketOpt3", ToStr(it.socket(2)) },
			{ L"SocketOpt4", ToStr(it.socket(3)) }, { L"SocketOpt5", ToStr(it.socket(4)) }, { L"ItemOptionEx", it.option380() ? L"128" : L"0" },
			{ L"ItemJOHOption", ToStr(harmony) }, { L"OptSlot1", L"255" }, { L"OptSlot2", L"255" }, { L"OptSlot3", L"255" },
			{ L"UsedInfo", L"0" }, { L"Serial", ToStr(serial) }, { L"ItemSerial", L"0" },
			{ L"RecvDate", TimeStamp(fmt.c_str(), (time_t)now) }, { L"RecvExpireDate", TimeStamp(fmt.c_str(), (time_t)recvEnd) },
			// como a IGC_GremoryCaseInsert: a data e obrigatoria; permanente = ItemExpireDateConvert 0
			{ L"ItemExpireDate", TimeStamp(fmt.c_str(), (time_t)(itemEnd > 0 ? itemEnd : now)) },
			{ L"RecvDateConvert", ToStr(now) }, { L"RecvExpireDateConvert", ToStr(recvEnd) }, { L"ItemExpireDateConvert", ToStr(itemEnd) } };
		return src->Insert(CHR, L"IGC_GremoryCase", r);
	}

private:
	static void Visit(const wstring & account, const wstring & name, const wstring & hex, int slots, const std::function<void(const FoundItem &)> & fn)
	{
		if (hex.empty()) return;
		const std::vector<Item> items = DecodeItems(FromHex(hex), slots);
		for (int i = 0; i < slots; ++i)
		{
			if (items[i].empty()) continue;
			FoundItem f;
			f.account = account;
			f.character = name;
			f.slot = i;
			f.item = items[i];
			fn(f);
		}
	}

	void Clear() { m_error.clear(); src->error.clear(); }
	bool Fail(const wstring & msg) { m_error = msg; src->Emit(false, msg); return false; }
	wstring m_error;
};
}
