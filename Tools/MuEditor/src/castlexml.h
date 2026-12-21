// Leitura e gravacao dos horarios do IGCData\Events\CastleSiege.xml.
// Troca so os numeros dentro das marcacoes: comentarios e formato do arquivo ficam como estao.
#pragma once
#include "common.h"
#include <regex>

namespace mu
{
namespace castle
{
struct Stage { int stage, day, hour, minute; };

// horarios originais do pacote
inline std::vector<Stage> Defaults()
{
	return { { 1, 0, 0, 0 }, { 2, 1, 23, 59 }, { 3, 2, 0, 0 }, { 4, 4, 0, 0 }, { 5, 4, 12, 0 }, { 6, 4, 19, 0 }, { 7, 7, 8, 0 },
		{ 8, 7, 10, 0 }, { 9, 14, 0, 0 } };
}

inline int Attribute(const wstring & tag, const wchar_t * name, int def)
{
	std::wsmatch m;
	const std::wregex re(wstring(L"\\b") + name + L"\\s*=\\s*\"(\\d+)\"");
	return std::regex_search(tag, m, re) ? (int)ToInt(m[1].str(), def) : def;
}

inline bool SetAttribute(wstring & tag, const wchar_t * name, int value)
{
	const std::wregex re(wstring(L"(\\b") + name + L"\\s*=\\s*\")(\\d+)(\")");
	if (!std::regex_search(tag, re)) return false;
	tag = std::regex_replace(tag, re, L"$01" + ToStr(value) + L"$3");
	return true;
}

// so vale o que esta fora de comentario
inline std::vector<std::pair<size_t, size_t>> Tags(const wstring & text, const wchar_t * name)
{
	std::vector<std::pair<size_t, size_t>> out;
	const wstring open = wstring(L"<") + name;
	for (size_t pos = 0; pos < text.size();)
	{
		if (text.compare(pos, 4, L"<!--") == 0)
		{
			const size_t end = text.find(L"-->", pos + 4);
			pos = end == wstring::npos ? text.size() : end + 3;
			continue;
		}
		if (text.compare(pos, open.size(), open) == 0 && pos + open.size() < text.size() && iswspace(text[pos + open.size()]))
		{
			const size_t end = text.find(L'>', pos);
			if (end == wstring::npos) break;
			out.push_back({ pos, end + 1 - pos });
			pos = end + 1;
			continue;
		}
		++pos;
	}
	return out;
}

inline std::vector<Stage> ReadSchedule(const wstring & text)
{
	std::vector<Stage> out = Defaults();
	for (const auto & t : Tags(text, L"Cycle"))
	{
		const wstring tag = text.substr(t.first, t.second);
		const int s = Attribute(tag, L"Stage", 0);
		if (s >= 1 && s <= 9) out[s - 1] = { s, Attribute(tag, L"Day", 0), Attribute(tag, L"Hour", 0), Attribute(tag, L"Minute", 0) };
	}
	return out;
}

// mesma regra do servidor: cada fase depois da anterior
inline bool Valid(const std::vector<Stage> & s, int & badStage)
{
	int last = -1;
	for (const Stage & x : s)
	{
		badStage = x.stage;
		const int at = x.day * 1440 + x.hour * 60 + x.minute;
		if (x.day < 0 || x.day > 60 || x.hour < 0 || x.hour > 23 || x.minute < 0 || x.minute > 59 || at <= last) return false;
		if (x.stage == 1 && x.day != 0) return false;
		last = at;
	}
	return s.size() == 9;
}

inline bool WriteSchedule(wstring & text, const std::vector<Stage> & s)
{
	const auto tags = Tags(text, L"Cycle");
	wstring result = text;
	int found = 0;
	for (auto it = tags.rbegin(); it != tags.rend(); ++it)	// de tras para frente, as posicoes continuam validas
	{
		wstring tag = result.substr(it->first, it->second);
		const int stage = Attribute(tag, L"Stage", 0);
		if (stage < 1 || stage > 9) continue;
		const Stage & v = s[stage - 1];
		if (!SetAttribute(tag, L"Day", v.day) || !SetAttribute(tag, L"Hour", v.hour) || !SetAttribute(tag, L"Minute", v.minute)) return false;
		result.replace(it->first, it->second, tag);
		++found;
	}
	const auto settings = Tags(result, L"CycleSettings");
	if (found != 9 || settings.size() != 1) return false;
	wstring tag = result.substr(settings[0].first, settings[0].second);
	if (!SetAttribute(tag, L"Days", s[8].day)) return false;
	result.replace(settings[0].first, settings[0].second, tag);
	text = result;
	return true;
}

// forca uma fase num horario (o GameServer usa uma vez ao ligar e zera)
inline bool WriteCorrection(wstring & text, int state, int year, int month, int day, int hour, int minute)
{
	const auto tags = Tags(text, L"CycleCorrection");
	if (tags.size() != 1) return false;
	wstring tag = text.substr(tags[0].first, tags[0].second);
	if (!SetAttribute(tag, L"State", state) || !SetAttribute(tag, L"Year", year) || !SetAttribute(tag, L"Month", month) ||
		!SetAttribute(tag, L"Day", day) || !SetAttribute(tag, L"Hour", hour) || !SetAttribute(tag, L"Minute", minute)) return false;
	text.replace(tags[0].first, tags[0].second, tag);
	return true;
}
}
}
