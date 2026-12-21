#pragma once
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <ctime>
#include <filesystem>
#include <functional>
#include <map>
#include <memory>
#include <set>
#include <string>
#include <vector>

namespace mu
{
namespace fs = std::filesystem;
using std::wstring;
using Bytes = std::vector<uint8_t>;
using Row = std::map<wstring, wstring>;	// coluna -> valor em texto; ausente = NULL

inline wstring Widen(const std::string & s, UINT cp = CP_UTF8)
{
	if (s.empty()) return L"";
	int n = MultiByteToWideChar(cp, 0, s.data(), (int)s.size(), nullptr, 0);
	wstring w(n, 0);
	MultiByteToWideChar(cp, 0, s.data(), (int)s.size(), &w[0], n);
	return w;
}

inline std::string Narrow(const wstring & w, UINT cp = CP_UTF8)
{
	if (w.empty()) return "";
	int n = WideCharToMultiByte(cp, 0, w.data(), (int)w.size(), nullptr, 0, nullptr, nullptr);
	std::string s(n, 0);
	WideCharToMultiByte(cp, 0, w.data(), (int)w.size(), &s[0], n, nullptr, nullptr);
	return s;
}

inline wstring Lower(wstring s)
{
	if (!s.empty()) CharLowerBuffW(&s[0], (DWORD)s.size());
	return s;
}

inline wstring Trim(const wstring & s)
{
	size_t a = s.find_first_not_of(L" \t\r\n"), b = s.find_last_not_of(L" \t\r\n");
	return a == wstring::npos ? L"" : s.substr(a, b - a + 1);
}

inline long long ToInt(const wstring & s, long long def = 0)
{
	if (s.empty()) return def;
	wchar_t * end = nullptr;
	long long v = wcstoll(s.c_str(), &end, 10);
	return end == s.c_str() ? def : v;
}

inline wstring ToStr(long long v) { return std::to_wstring(v); }

inline wstring Get(const Row & r, const wstring & k, const wstring & def = L"")
{
	auto it = r.find(k);
	return it == r.end() ? def : it->second;
}

inline long long GetInt(const Row & r, const wstring & k, long long def = 0) { return ToInt(Get(r, k), def); }

inline wstring Hex(const uint8_t * p, size_t n, size_t max = 4096)
{
	static const wchar_t * d = L"0123456789ABCDEF";
	wstring s;
	s.reserve(std::min(n, max) * 2);
	for (size_t i = 0; i < n && i < max; ++i)
	{
		s += d[p[i] >> 4];
		s += d[p[i] & 15];
	}
	return s;
}

inline Bytes FromHex(const wstring & h)
{
	Bytes b;
	auto nib = [](wchar_t c) { return c <= L'9' ? c - L'0' : (c | 32) - L'a' + 10; };
	size_t i = (h.size() > 1 && h[0] == L'0' && (h[1] | 32) == L'x') ? 2 : 0;
	for (; i + 1 < h.size(); i += 2)
		b.push_back((uint8_t)((nib(h[i]) << 4) | nib(h[i + 1])));
	return b;
}

inline fs::path ExeDir()
{
	wchar_t buf[MAX_PATH]{};
	GetModuleFileNameW(nullptr, buf, MAX_PATH);
	return fs::path(buf).parent_path();
}

inline wstring TimeStamp(const wchar_t * fmt = L"%Y-%m-%d %H:%M:%S", time_t t = 0)
{
	if (t == 0) t = time(nullptr);
	tm local{};
	if (localtime_s(&local, &t) != 0) return L"";
	wchar_t buf[64]{};
	wcsftime(buf, 64, fmt, &local);
	return buf;
}

inline bool WriteUtf8(const fs::path & path, const wstring & text, bool append)
{
	FILE * f = nullptr;
	if (_wfopen_s(&f, path.c_str(), append ? L"ab" : L"wb") != 0 || f == nullptr) return false;
	std::string s = Narrow(text);
	bool ok = fwrite(s.data(), 1, s.size(), f) == s.size();
	return (fclose(f) == 0) && ok;
}

inline bool ReadUtf8(const fs::path & path, wstring & text)
{
	FILE * f = nullptr;
	if (_wfopen_s(&f, path.c_str(), L"rb") != 0 || f == nullptr) return false;
	std::string s;
	char buf[8192];
	size_t n;
	while ((n = fread(buf, 1, sizeof(buf), f)) > 0) s.append(buf, n);
	fclose(f);
	text = Widen(s);
	return true;
}

// registro de tudo que o editor grava (auditoria)
inline void AuditLog(const wstring & line)
{
	WriteUtf8(ExeDir() / L"MuEditor.log", L"[" + TimeStamp() + L"] " + line + L"\r\n", true);
}
}
