// Nomes e tamanhos lidos dos XML do NOSSO servidor (IGCData): itens, ancient, skills, mapas, buffs, sockets.
#pragma once
#include "common.h"
#include "item.h"
#include <array>
#include <set>
#include "pugixml.hpp"

namespace mu
{
struct ItemInfo
{
	int type = 0;
	wstring name;
	int width = 1, height = 1, slot = -1, durability = 1, maxStack = 0, kindA = 0, kindB = 0, skill = 0;
	bool excellent = false;
	uint32_t classMask = 0;			// bit N = classe base N pode usar
	int setId[4] = { 0, 0, 0, 0 };	// ancient: TierI..TierIV
};

struct Named { int id; wstring name; };

constexpr int CLASS_COUNT = 16;

inline const wchar_t * ClassName(int base)
{
	static const wchar_t * n[CLASS_COUNT] = { L"Dark Wizard", L"Dark Knight", L"Fairy Elf", L"Magic Gladiator", L"Dark Lord", L"Summoner",
		L"Rage Fighter", L"Grow Lancer", L"Rune Wizard", L"Slayer", L"Gun Crusher", L"Light Wizard", L"Lemuria Mage", L"Illusion Knight",
		L"Alchemist", L"Crusader" };
	return (base >= 0 && base < CLASS_COUNT) ? n[base] : L"?";
}

// DB: classe << 4 | bits de evolucao (0, 1, 3, 7, 15). MG, DL, RF e GL nao tem a 2a: 0, 2, 6, 14.
inline std::vector<Named> ClassChoices()
{
	std::vector<Named> out;
	for (int base = 0; base < CLASS_COUNT; ++base)
	{
		const bool skip2nd = base == 3 || base == 4 || base == 6 || base == 7;
		const int normal[5] = { 0, 1, 3, 7, 15 };
		const int skip[4] = { 0, 2, 6, 14 };
		const wchar_t * labelN[5] = { L"1ª", L"2ª", L"3ª", L"4ª", L"5ª" };
		const wchar_t * labelS[4] = { L"1ª", L"3ª", L"4ª", L"5ª" };
		for (int i = 0; i < (skip2nd ? 4 : 5); ++i)
		{
			const int code = (base << 4) | (skip2nd ? skip[i] : normal[i]);
			out.push_back({ code, wstring(ClassName(base)) + L" - " + (skip2nd ? labelS[i] : labelN[i]) + L" classe" });
		}
	}
	return out;
}

inline wstring ClassLabel(int code)
{
	for (const auto & c : ClassChoices())
		if (c.id == code) return c.name;
	return L"Classe " + ToStr(code);
}

class GameData
{
public:
	std::map<int, ItemInfo> items;
	std::map<int, wstring> groups, setNames, skills, maps, buffs;
	std::map<int, wstring> sockets;		// byte do socket (opcao + 50*(nivel-1)) -> nome
	std::vector<wstring> warnings;

	// limites de IGCData\Common.ini; o nivel mostrado no jogo e normal + master
	int maxNormal = 400, maxMaster = 1400, maxMaster3rd = 400;
	std::map<int, std::map<int, wstring>> wingOptions;	// KindB -> numero -> rotulo

	// pecas do mesmo set (elmo, armadura, calca, luvas, botas: grupos 7 a 11 com o mesmo indice)
	std::vector<int> SetPieces(int type) const
	{
		std::vector<int> out;
		const int group = type / 512, index = type % 512;
		if (group < 7 || group > 11 || !Find(type)) return out;
		for (int g = 7; g <= 11; ++g)
			if (Find(g * 512 + index)) out.push_back(g * 512 + index);
		if (out.size() < 2) out.clear();
		return out;
	}

	// so os itens de Items\Item380Option.xml aceitam a opcao 380: o servidor apaga nos outros
	std::set<int> items380;
	bool Can380(int type) const { return items380.count(type) != 0; }

	// copia as opcoes de uma peca para outra do mesmo set (tipo e serial ficam como estao)
	void CopyOptions(const Item & from, Item & to) const
	{
		to.setLevel(from.level());
		to.setOption(from.option());
		to.setLuck(from.luck());
		to.setExcellent(from.excellent());
		to.setOption380(from.option380() && Can380(to.type()));
		to.setHarmony(from.harmony());
		for (int i = 0; i < 5; ++i) to.setSocket(i, from.socket(i));

		// ancient: o mesmo set pode ser Tier I numa peca e Tier II em outra; sem o set, a peca fica normal
		int ancient = 0;
		const ItemInfo * a = Find(from.type());
		const ItemInfo * b = Find(to.type());
		const int tier = from.ancient() & 3;
		if (a && b && tier >= 1 && a->setId[tier - 1] > 0)
			for (int t = 0; t < 2; ++t)
				if (b->setId[t] == a->setId[tier - 1]) ancient = (t + 1) | (from.ancient() & ~3);
		to.setAncient(ancient);
		to.setDurability(MaxDurability(to.type(), to.level(), to.excellent() != 0, to.ancient() != 0));
	}

	// ---- asas e capas (KindA 6): opcoes excelentes e tipo do adicional proprios
	bool IsWing(int type) const
	{
		const ItemInfo * i = Find(type);
		return i && i->kindA == 6;
	}

	// rotulo de cada bit 0x01 << n do byte excelente; vazio = a asa nao usa. No servidor o numero N e o bit 5 - N.
	std::array<wstring, 6> WingExcellent(int type) const
	{
		std::array<wstring, 6> out;
		const ItemInfo * i = Find(type);
		if (!i || i->kindA != 6) return out;
		auto it = wingOptions.find(i->kindB);
		if (it == wingOptions.end()) return out;
		for (const auto & kv : it->second)
			if (kv.first >= 0 && kv.first < 6) out[5 - kv.first] = kv.second;
		return out;
	}

	// o que o "adicional" (+4..+28) da asa faz: escolhido pelos bits 0x20 / 0x10. Tabela de CItem::ConvertAdditionalOption
	// do GameServer, na ordem de prioridade: a primeira entrada com bit 0 ou bit ligado vale.
	static std::vector<std::pair<int, wstring>> WingAdditional(int type)
	{
		struct Rule { int on20, on10, off; bool first10; std::vector<int> types; };
		auto w = [](int index) { return 12 * 512 + index; };
		static const std::vector<Rule> rules = {
			{ 0, 0, 85, false, { w(0), w(132), w(266) } },
			{ 0, 0, 81, false, { w(1), w(133), w(41), w(131), w(155) } },
			{ 0, 0, 80, false, { w(2), w(134), w(173), 21 * 512, 13 * 512 + 30, w(130), w(426), w(480) } },
			{ 85, 0, 80, false, { w(3), w(424) } },
			{ 81, 0, 85, false, { w(4), w(422), w(156), w(157) } },
			{ 80, 0, 85, false, { w(5), w(423), w(49), w(428), w(269), w(429), w(174), w(175) } },
			{ 80, 0, 81, false, { w(6), w(425) } },
			{ 81, 0, 113, false, { w(42), w(427) } },
			{ 0, 81, 85, false, { w(264), w(281) } },
			{ 113, 80, 85, false, { w(268) } },
			{ 83, 81, 85, false, { w(27), w(28), w(37), w(430), w(152), w(158), w(159), w(160), w(180), w(191), w(192), w(194), w(195),
				w(196), w(198), w(414), w(348), w(467), w(468), w(469), w(489), w(490), w(496), w(188), w(190) } },
			{ 83, 80, 85, false, { w(36), w(431), w(415), w(181), w(38), w(432), w(416), w(182), w(40), w(434), w(418), w(184), w(50), w(436),
				w(420), w(186), w(270), w(437), w(421), w(187), w(472), w(473), w(474), w(189), 21 * 512 + 1, 21 * 512 + 2, 21 * 512 + 3,
				21 * 512 + 5, w(176), w(177), w(178), w(193) } },
			{ 81, 80, 85, false, { w(39), w(433), w(417), w(183) } },
			{ 113, 81, 85, true, { w(43), w(435), w(419), w(185) } },
			{ 0, 80, 85, false, { w(262), w(279), w(263), w(280), w(265), w(282) } } };

		auto name = [](int code) -> wstring
		{
			return code == 80 ? L"Damage" : code == 81 ? L"Wizardry Damage" : code == 83 ? L"Defense" : code == 85 ? L"HP Recovery" : L"Curse Damage";
		};
		std::vector<std::pair<int, wstring>> out;
		for (const Rule & r : rules)
		{
			if (std::find(r.types.begin(), r.types.end(), type) == r.types.end()) continue;
			if (r.first10 && r.on10) out.push_back({ 0x10, name(r.on10) });
			if (r.on20) out.push_back({ 0x20, name(r.on20) });
			if (!r.first10 && r.on10) out.push_back({ 0x10, name(r.on10) });
			out.push_back({ 0, name(r.off) });
			break;
		}
		return out;
	}

	// bits excelentes que sao opcoes de verdade (nas asas, os bits do tipo de adicional nao contam)
	int ExcellentBits(const Item & it) const
	{
		int bits = it.excellent();
		if (IsWing(it.type()))
			for (const auto & c : WingAdditional(it.type())) bits &= ~c.first;
		return bits;
	}

	Item NewItem(int type) const
	{
		Item it = Item::make(type);
		const ItemInfo * i = Find(type);
		it.setDurability(i && i->maxStack > 0 ? 1 : MaxDurability(type, 0, false, false));
		return it;
	}

	const ItemInfo * Find(int type) const
	{
		auto it = items.find(type);
		return it == items.end() ? nullptr : &it->second;
	}

	wstring ItemName(int type) const
	{
		if (const ItemInfo * i = Find(type)) return i->name;
		return L"Item " + ToStr(type / 512) + L"-" + ToStr(type % 512);
	}

	wstring SkillName(int id) const
	{
		auto it = skills.find(id);
		return it == skills.end() ? L"Skill " + ToStr(id) : it->second;
	}

	wstring MapName(int id) const
	{
		auto it = maps.find(id);
		return it == maps.end() ? L"Mapa " + ToStr(id) : it->second;
	}

	// mesma conta do ItemGetDurability do servidor (sem os casos especiais de socket)
	int MaxDurability(int type, int level, bool excellent, bool ancient) const
	{
		const ItemInfo * i = Find(type);
		if (i == nullptr) return 255;
		if (i->maxStack > 0) return i->maxStack;
		if (i->kindB == 51 || i->kindB == 71 || i->kindB == 72) return 1;

		int d = i->durability;
		if (level < 5) d += level;
		else if (level == 10) d += level * 2 - 3;
		else if (level == 11) d += level * 2 - 1;
		else if (level == 12) d += level * 2 + 2;
		else if (level == 13) d += level * 2 + 6;
		else if (level == 14) d += 39;
		else if (level == 15) d += 47;
		else d += level * 2 - 4;

		if (i->kindA != 6)	// asas nao ganham o bonus
		{
			if (ancient) d += 20;
			else if (excellent) d += 15;
		}
		return std::min(d, 255);
	}

	bool Load(const fs::path & igc)
	{
		warnings.clear();
		std::error_code ec;
		if (!fs::is_directory(igc, ec))
		{
			warnings.push_back(L"Pasta IGCData nao encontrada: os itens aparecem so com o numero.");
			return false;
		}
		const wstring ini = (igc / L"Common.ini").wstring();
		maxNormal = GetPrivateProfileIntW(L"General", L"MaxNormalLevel", 400, ini.c_str());
		maxMaster = GetPrivateProfileIntW(L"General", L"MaxMasterLevel", 1400, ini.c_str());
		maxMaster3rd = GetPrivateProfileIntW(L"General", L"MaxMasterLevelFor3rdClass", 400, ini.c_str());
		LoadItems(igc / L"Items" / L"ItemList.xml");
		LoadWings(igc / L"Items" / L"ExcellentOptions.xml");
		Load380(igc / L"Items" / L"Item380Option.xml");
		LoadAncient(igc / L"Items");
		LoadSimple(igc / L"Skills" / L"SkillList.xml", "Skill", "Index", "Name", skills);
		LoadSimple(igc / L"BuffEffectManager.xml", "Buff", "Index", "Name", buffs);
		LoadMaps(igc / L"Map" / L"MapList.xml");
		LoadSockets(igc / L"Items" / L"Sockets" / L"SocketOption.xml");
		return !items.empty();
	}

private:
	bool Parse(const fs::path & p, pugi::xml_document & doc)
	{
		const pugi::xml_parse_result r = doc.load_file(p.c_str());
		if (!r)
			warnings.push_back(L"Nao foi possivel ler " + p.filename().wstring());
		return (bool)r;
	}

	void Load380(const fs::path & p)
	{
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		items380.clear();
		for (const pugi::xml_node & n : doc.child("Item380Option").child("ItemOption").children("Item"))
			items380.insert(n.attribute("Cat").as_int() * 512 + n.attribute("Index").as_int());
	}

	static void Walk(const pugi::xml_node & n, const char * tag, const std::function<void(const pugi::xml_node &)> & fn)
	{
		for (const pugi::xml_node & c : n.children())
		{
			if (strcmp(c.name(), tag) == 0) fn(c);
			else Walk(c, tag, fn);
		}
	}

	void LoadSimple(const fs::path & p, const char * tag, const char * idAttr, const char * nameAttr, std::map<int, wstring> & out)
	{
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		Walk(doc, tag, [&](const pugi::xml_node & n)
		{
			const auto a = n.attribute(idAttr);
			const wstring name = Widen(n.attribute(nameAttr).as_string());
			if (a && !name.empty()) out[a.as_int()] = name;
		});
	}

	static wstring WingLabel(const wstring & name, int value, bool perLevel)
	{
		const wstring v = ToStr(value);
		const wstring plus = perLevel ? L" (+level)" : L"";
		auto has = [&](const wchar_t * t) { return name.find(t) != wstring::npos; };
		if (has(L"Life Recovery Rate")) return L"HP Recovery " + v + L"%";
		if (has(L"Fully Recovering Mana")) return L"Full Mana Recovery " + v + L"%";
		if (has(L"Fully Recovering Life")) return L"Full HP Recovery " + v + L"%";
		if (has(L"return incoming")) return L"Reflect Damage " + v + L"%";
		if (has(L"Deflect Enemy Defense")) return L"Ignore Defense " + v + L"%";
		if (has(L"Double")) return L"Double Damage " + v + L"%";
		if (has(L"True Damage")) return L"True Damage +" + v + L"%";
		if (has(L"Attack (Wizardry) speed")) return L"Attack Speed +" + v;
		if (has(L"Maximum AG")) return L"Max AG +" + v;
		if (has(L"Command")) return L"Command +" + v + plus;
		if (has(L"Mana")) return L"Mana +" + v + plus;
		if (has(L"Life")) return L"HP +" + v + plus;
		return name + L" (" + v + L")";
	}

	void LoadWings(const fs::path & p)
	{
		wingOptions.clear();
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		Walk(doc, "Wings", [&](const pugi::xml_node & section)
		{
			for (const pugi::xml_node & n : section.children("Option"))
				wingOptions[n.attribute("ItemKindB").as_int()][n.attribute("Number").as_int(-1)] =
					WingLabel(Widen(n.attribute("Name").as_string()), n.attribute("Value").as_int(), n.attribute("Operator").as_int() == 6);
		});
	}

	void LoadItems(const fs::path & p)
	{
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		static const char * cls[CLASS_COUNT] = { "DarkWizard", "DarkKnight", "FairyElf", "MagicGladiator", "DarkLord", "Summoner",
			"RageFighter", "GrowLancer", "RuneWizard", "Slayer", "GunCrusher", "LightWizard", "LemuriaMage", "IllusionKnight",
			"Alchemist", "Crusader" };

		Walk(doc, "Section", [&](const pugi::xml_node & s)
		{
			const int group = s.attribute("Index").as_int();
			groups[group] = Widen(s.attribute("Name").as_string());

			for (const pugi::xml_node & n : s.children("Item"))
			{
				ItemInfo i;
				i.type = group * 512 + n.attribute("Index").as_int();
				i.name = Widen(n.attribute("Name").as_string());
				i.width = std::max(1, n.attribute("Width").as_int(1));
				i.height = std::max(1, n.attribute("Height").as_int(1));
				i.slot = n.attribute("Slot").as_int(-1);
				i.durability = n.attribute("Durability").as_int(1);
				i.maxStack = n.attribute("Overlap").as_int(0);
				i.kindA = n.attribute("KindA").as_int();
				i.kindB = n.attribute("KindB").as_int();
				i.skill = n.attribute("SkillIndex").as_int();
				i.excellent = n.attribute("Option").as_int() != 0;
				for (int c = 0; c < CLASS_COUNT; ++c)
					if (n.attribute(cls[c]).as_int() != 0) i.classMask |= 1u << c;
				items[i.type] = i;
			}
		});
	}

	void LoadAncient(const fs::path & dir)
	{
		std::error_code ec;
		const fs::path base = fs::exists(dir / L"Ancient" / L"ItemSetType.xml", ec) ? dir / L"Ancient" : dir;
		LoadSimple(base / L"ItemSetOption.xml", "SetItem", "Index", "Name", setNames);

		pugi::xml_document doc;
		if (!Parse(base / L"ItemSetType.xml", doc)) return;
		Walk(doc, "Section", [&](const pugi::xml_node & s)
		{
			const int group = s.attribute("Index").as_int();
			for (const pugi::xml_node & n : s.children("Item"))
			{
				auto it = items.find(group * 512 + n.attribute("Index").as_int());
				if (it == items.end()) continue;
				it->second.setId[0] = n.attribute("TierI").as_int();
				it->second.setId[1] = n.attribute("TierII").as_int();
				it->second.setId[2] = n.attribute("TierIII").as_int();
				it->second.setId[3] = n.attribute("TierIV").as_int();
			}
		});
	}

	void LoadMaps(const fs::path & p)
	{
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		Walk(doc, "Map", [&](const pugi::xml_node & n)
		{
			wstring file = Widen(n.attribute("File").as_string());	// "00_Lorencia.att"
			size_t dot = file.rfind(L'.');
			if (dot != wstring::npos) file.resize(dot);
			size_t us = file.find(L'_');
			if (us != wstring::npos && us < 4) file = file.substr(us + 1);
			maps[n.attribute("Number").as_int()] = file;
		});
	}

	void LoadSockets(const fs::path & p)
	{
		pugi::xml_document doc;
		if (!Parse(p, doc)) return;
		static const wchar_t * element[] = { L"?", L"Fire", L"Water", L"Ice", L"Wind", L"Lightning", L"Earth" };
		Walk(doc, "Option", [&](const pugi::xml_node & n)
		{
			const int index = n.attribute("Index").as_int(-1);
			const int type = n.attribute("ElementType").as_int();
			if (index < 0 || index >= 50 || type < 1 || type > 6) return;
			wstring label = Widen(n.attribute("Name").as_string());
			if (label.empty()) label = L"option " + ToStr(n.attribute("Level").as_int() + 1);
			for (int lv = 1; lv <= 5; ++lv)
			{
				char attr[24];
				sprintf_s(attr, "BonusValue%d", lv);
				sockets[index + 50 * (lv - 1)] = wstring(element[type]) + L" " + label + L" lv" + ToStr(lv) + L" (" +
					Widen(n.attribute(attr).as_string("?")) + L")";
			}
		});
	}
};
}
