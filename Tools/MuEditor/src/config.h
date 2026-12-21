// MuEditor.ini. A conexao e o tipo de senha podem vir direto do config.ini do DataServer.
#pragma once
#include "common.h"

namespace mu
{
enum PasswordType { PW_NONE = 0, PW_WZMD5 = 1, PW_MD5 = 2, PW_SHA256 = 3 };

struct Config
{
	wstring server, user, pass;
	wstring characterDb = L"MuOnline", accountDb = L"MuOnline";
	int passwordType = PW_NONE;
	wstring passwordSalt = L"1234567890";
	wstring dataServerIni;			// caminho do config.ini do DataServer (opcional)
	wstring igcData;				// pasta IGCData (nomes de itens, skills, mapas)
	wstring backupDir = L"backups";
	bool readOnly = true;

	static fs::path IniPath() { return ExeDir() / L"MuEditor.ini"; }

	static fs::path Resolve(const wstring & p)
	{
		fs::path x(p);
		return x.is_absolute() ? x : ExeDir() / x;
	}

	static wstring Read(const fs::path & ini, const wchar_t * sec, const wchar_t * key, const wstring & def)
	{
		wchar_t buf[1024]{};
		GetPrivateProfileStringW(sec, key, def.c_str(), buf, 1024, ini.c_str());
		return Trim(buf);
	}

	// procura a pasta IGCData / o config.ini do DataServer perto do executavel
	static wstring Discover(const std::vector<wstring> & candidates)
	{
		std::error_code ec;
		for (const auto & c : candidates)
		{
			if (fs::exists(Resolve(c), ec)) return c;
		}
		return L"";
	}

	void Load()
	{
		const fs::path ini = IniPath();
		dataServerIni = Read(ini, L"Editor", L"DataServerConfig", L"");
		igcData = Read(ini, L"Editor", L"IGCData", L"");
		backupDir = Read(ini, L"Editor", L"BackupDir", L"backups");
		readOnly = Read(ini, L"Editor", L"ReadOnly", L"1") != L"0";

		if (dataServerIni.empty())
			dataServerIni = Discover({ L"..\\1. DataServer\\config.ini", L"1. DataServer\\config.ini", L"Files\\1. DataServer\\config.ini",
				L"..\\..\\VPS_SERVER\\Files\\1. DataServer\\config.ini",
				L"..\\..\\..\\VPS_SERVER\\Files\\1. DataServer\\config.ini",
				L"C:\\MuServer\\1. DataServer\\config.ini" });

		if (igcData.empty())
			igcData = Discover({ L"Data", L"..\\Data", L"..\\..\\MuServer\\Data", L"C:\\MuServer\\Data",
				L"IGCData", L"..\\IGCData", L"Files\\IGCData", L"..\\..\\VPS_SERVER\\Files\\IGCData",
				L"..\\..\\..\\VPS_SERVER\\Files\\IGCData" });

		if (!dataServerIni.empty())
		{
			const fs::path ds = Resolve(dataServerIni);
			server = Read(ds, L"SQL", L"SQLServerName", L"");
			user = Read(ds, L"SQL", L"User", L"");
			pass = Read(ds, L"SQL", L"Pass", L"");
			characterDb = Read(ds, L"SQL", L"CharacterDB", characterDb);
			accountDb = Read(ds, L"SQL", L"AccountDB", accountDb);
			passwordType = (int)ToInt(Read(ds, L"JoinServer", L"PasswordEncryptType", L"0"));
			passwordSalt = Read(ds, L"JoinServer", L"PasswordEncryptSalt", passwordSalt);
		}

		// o que estiver preenchido em [SQL] do MuEditor.ini vale por cima
		server = Read(ini, L"SQL", L"Server", server);
		user = Read(ini, L"SQL", L"User", user);
		pass = Read(ini, L"SQL", L"Pass", pass);
		characterDb = Read(ini, L"SQL", L"CharacterDB", characterDb);
		accountDb = Read(ini, L"SQL", L"AccountDB", accountDb);
		passwordType = (int)ToInt(Read(ini, L"SQL", L"PasswordEncryptType", ToStr(passwordType)));
		passwordSalt = Read(ini, L"SQL", L"PasswordEncryptSalt", passwordSalt);
	}

	void SaveConnection() const
	{
		const fs::path ini = IniPath();
		auto w = [&](const wchar_t * s, const wchar_t * k, const wstring & v) { WritePrivateProfileStringW(s, k, v.c_str(), ini.c_str()); };
		w(L"SQL", L"Server", server);
		w(L"SQL", L"User", user);
		w(L"SQL", L"Pass", pass);
		w(L"SQL", L"CharacterDB", characterDb);
		w(L"SQL", L"AccountDB", accountDb);
		w(L"SQL", L"PasswordEncryptType", ToStr(passwordType));
		w(L"SQL", L"PasswordEncryptSalt", passwordSalt);
		w(L"Editor", L"IGCData", igcData);
		w(L"Editor", L"ReadOnly", readOnly ? L"1" : L"0");
	}
};
}
