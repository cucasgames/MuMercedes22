// Modo demonstracao: banco de mentira em memoria, para conhecer o editor sem SQL Server.
// Nada aqui toca em banco nenhum.
#pragma once
#include "source.h"
#include "item.h"

namespace mu
{
inline wstring DemoInventory(int slots, const std::vector<std::pair<int, Item>> & list)
{
	std::vector<Item> items(slots);
	for (const auto & p : list) items[p.first] = p.second;
	const Bytes b = EncodeItems(items, Bytes());
	return Hex(b.data(), b.size(), b.size());
}

inline Item DemoItem(int group, int index, int level, int dur, unsigned long long serial, bool luck = false, int option = 0, int exc = 0, int anc = 0)
{
	Item it = Item::make(group * 512 + index);
	it.setLevel(level);
	it.setDurability(dur);
	it.setSerial(serial);
	it.setLuck(luck);
	it.setOption(option);
	it.setExcellent(exc);
	it.setAncient(anc);
	if (group < 6) it.setSkill(true);
	return it;
}

inline std::unique_ptr<DemoSource> MakeDemo()
{
	auto db = std::make_unique<DemoSource>();
	db->demo = true;
	auto def = [&](const wstring & table, const wstring & spec, const wstring & primary)
	{
		std::vector<std::pair<wstring, wstring>> cols;
		size_t pos = 0;
		while (pos < spec.size())
		{
			size_t end = spec.find(L' ', pos);
			if (end == wstring::npos) end = spec.size();
			const wstring one = spec.substr(pos, end - pos);
			const size_t c = one.find(L':');
			cols.push_back({ one.substr(0, c), c == wstring::npos ? L"int" : one.substr(c + 1) });
			pos = end + 1;
		}
		db->Define(table, cols, primary);
	};

	def(L"MEMB_INFO", L"memb___id:varchar memb__pwd:varchar memb_name:varchar sno__numb:char mail_addr:varchar tel__numb:varchar bloc_code:char ctl1_code:char fpas_ques:varchar fpas_answ:varchar", L"memb___id");
	def(L"MEMB_STAT", L"memb___id:varchar ConnectStat:tinyint ServerName:varchar IP:varchar ConnectTM:smalldatetime", L"memb___id");
	def(L"AccountCharacter", L"Id:varchar WarehouseExpansion:tinyint MagicGladiator:tinyint DarkLord:tinyint Summoner:tinyint RageFighter:tinyint GrowLancer:tinyint RuneWizard:tinyint Slayer:tinyint GunCrusher:tinyint LightWizard:tinyint LemuriaMage:tinyint IllusionKnight:tinyint Alchemist:tinyint Crusader:tinyint CharacterCreateCountUsed:int", L"Id");
	def(L"T_InGameShop_Point", L"AccountID:varchar WCoin:float GoblinPoint:float", L"AccountID");
	def(L"T_VIPList", L"AccountID:varchar Date:smalldatetime Type:smallint", L"AccountID");
	def(L"T_GMSystem", L"Name:varchar AuthorityMask:int Expiry:smalldatetime", L"Name");
	def(L"Character", L"AccountID:varchar Name:varchar Class:tinyint cLevel:int mLevel:int LevelUpPoint:int mlPoint:int i4thSkillPoint:int Experience:bigint mlExperience:bigint mlNextExp:bigint Strength:int Dexterity:int Vitality:int Energy:int Leadership:int Money:int Ruud:int RESETS:int GrandResets:tinyint InventoryExpansion:tinyint MapNumber:smallint MapPosX:smallint MapPosY:smallint CtlCode:tinyint ChatLimitTime:smallint PkCount:int PkLevel:int PkTime:int Inventory:varbinary MagicList:varbinary", L"Name");
	def(L"warehouse", L"AccountID:varchar Items:varbinary Money:int Expanded:tinyint WHOpen:tinyint", L"AccountID");
	def(L"Guild", L"G_Name:varchar G_Master:varchar G_Score:int G_Count:int G_Notice:varchar", L"G_Name");
	def(L"GuildMember", L"Name:varchar G_Name:varchar G_Level:tinyint G_Status:tinyint", L"Name");
	def(L"MuCastle_DATA", L"MAP_SVR_GROUP:int SIEGE_START_DATE:datetime SIEGE_END_DATE:datetime SIEGE_GUILDLIST_SETTED:bit SIEGE_ENDED:bit CASTLE_OCCUPY:bit OWNER_GUILD:varchar MONEY:money TAX_RATE_CHAOS:int TAX_RATE_STORE:int TAX_HUNT_ZONE:int", L"MAP_SVR_GROUP");
	def(L"MuCastle_REG_SIEGE", L"MAP_SVR_GROUP:int REG_SIEGE_GUILD:varchar REG_MARKS:int IS_GIVEUP:tinyint SEQ_NUM:int", L"");
	def(L"MuCastle_SIEGE_GUILDLIST", L"MAP_SVR_GROUP:int GUILD_NAME:varchar GUILD_ID:int GUILD_INVOLVED:bit GUILD_SCORE:int", L"");
	def(L"IGC_AccountBan", L"id:bigint AccountID:varchar BanType:tinyint BanTimeConvert:bigint", L"id");
	def(L"IGC_MachineID_Banned", L"HWID:varchar Note:varchar", L"HWID");
	def(L"ConnectionHistory", L"ID:int AccountID:varchar ServerName:varchar IP:varchar Date:datetime State:varchar", L"ID");
	def(L"DefaultClassType", L"Class:tinyint Level:smallint LevelUpPoint:smallint Strength:smallint Dexterity:smallint Vitality:smallint Energy:smallint Leadership:smallint Life:real MaxLife:real Mana:real MaxMana:real MapNumber:smallint Inventory:varbinary", L"Class");
	def(L"IGC_GremoryCase", L"GremoryCaseIndex:int AccountID:varchar Name:varchar GCType:tinyint ItemType:tinyint ItemIndex:int Level:tinyint RecvDate:smalldatetime RecvExpireDate:smalldatetime ItemExpireDate:smalldatetime ItemExpireDateConvert:bigint", L"GremoryCaseIndex");

	db->Add(L"MEMB_INFO", { { L"memb___id", L"admin" }, { L"memb__pwd", L"demo" }, { L"memb_name", L"Administrador" }, { L"mail_addr", L"admin@demo.local" }, { L"bloc_code", L"0" }, { L"ctl1_code", L"0" } });
	db->Add(L"MEMB_INFO", { { L"memb___id", L"jogador1" }, { L"memb__pwd", L"demo" }, { L"memb_name", L"Jogador" }, { L"mail_addr", L"jogador@demo.local" }, { L"bloc_code", L"0" }, { L"ctl1_code", L"0" } });
	db->Add(L"MEMB_INFO", { { L"memb___id", L"banido" }, { L"memb__pwd", L"demo" }, { L"memb_name", L"Banido" }, { L"bloc_code", L"1" } });
	db->Add(L"MEMB_STAT", { { L"memb___id", L"admin" }, { L"ConnectStat", L"0" }, { L"ServerName", L"Regular" }, { L"IP", L"127.0.0.1" }, { L"ConnectTM", L"2026-12-15 20:10" } });
	db->Add(L"MEMB_STAT", { { L"memb___id", L"jogador1" }, { L"ConnectStat", L"1" }, { L"ServerName", L"Regular" }, { L"IP", L"127.0.0.1" }, { L"ConnectTM", L"2026-12-16 01:00" } });
	db->Add(L"AccountCharacter", { { L"Id", L"admin" }, { L"WarehouseExpansion", L"1" }, { L"MagicGladiator", L"1" }, { L"DarkLord", L"1" } });
	db->Add(L"T_InGameShop_Point", { { L"AccountID", L"admin" }, { L"WCoin", L"15000" }, { L"GoblinPoint", L"320" } });
	db->Add(L"T_VIPList", { { L"AccountID", L"admin" }, { L"Date", L"2027-01-15 00:00" }, { L"Type", L"2" } });

	const wstring inv = DemoInventory(INVENTORY_SLOTS, {
		{ 0, DemoItem(0, 0, 9, 45, 501, true, 3, 0x28) }, { 1, DemoItem(6, 0, 7, 40, 502, true, 2) },
		{ 2, DemoItem(7, 1, 11, 70, 503, true, 4, 0x3F) }, { 3, DemoItem(8, 1, 13, 80, 504, true, 4) },
		{ 4, DemoItem(9, 1, 9, 60, 505) }, { 5, DemoItem(10, 1, 9, 55, 506) }, { 6, DemoItem(11, 1, 9, 55, 507, false, 0, 0, 5) },
		{ 7, DemoItem(12, 0, 11, 200, 508, true, 3) }, { 8, DemoItem(13, 0, 0, 255, 509) },
		{ 12, DemoItem(14, 13, 0, 30, 510) }, { 13, DemoItem(14, 14, 0, 30, 511) }, { 14, DemoItem(14, 3, 0, 200, 512) },
		{ 16, DemoItem(4, 0, 6, 30, 513) }, { 28, DemoItem(14, 13, 0, 1, 510) }, { 76, DemoItem(12, 15, 0, 10, 514) } });

	std::vector<Magic> magic;
	for (int id : { 19, 20, 21, 22 }) { Magic m; m.skill = id; magic.push_back(m); }
	const Bytes mg = EncodeMagic(magic, 0);
	const wstring skills = Hex(mg.data(), mg.size(), mg.size());

	db->Add(L"Character", { { L"AccountID", L"admin" }, { L"Name", L"Heroi" }, { L"Class", L"19" }, { L"cLevel", L"400" }, { L"mLevel", L"120" },
		{ L"LevelUpPoint", L"350" }, { L"Strength", L"2500" }, { L"Dexterity", L"1500" }, { L"Vitality", L"900" }, { L"Energy", L"300" },
		{ L"Money", L"2000000" }, { L"Ruud", L"500" }, { L"RESETS", L"3" }, { L"MapNumber", L"0" }, { L"MapPosX", L"133" }, { L"MapPosY", L"125" },
		{ L"CtlCode", L"8" }, { L"PkLevel", L"3" }, { L"InventoryExpansion", L"4" }, { L"Inventory", inv }, { L"MagicList", skills } });
	db->Add(L"Character", { { L"AccountID", L"admin" }, { L"Name", L"Arqueira" }, { L"Class", L"32" }, { L"cLevel", L"3" }, { L"Inventory", DemoInventory(INVENTORY_SLOTS, {}) } });
	db->Add(L"Character", { { L"AccountID", L"jogador1" }, { L"Name", L"Delicia" }, { L"Class", L"0" }, { L"cLevel", L"80" }, { L"Inventory", DemoInventory(INVENTORY_SLOTS, { { 12, DemoItem(14, 13, 0, 1, 511) } }) } });
	db->Add(L"warehouse", { { L"AccountID", L"admin" }, { L"Money", L"5000000" }, { L"Expanded", L"1" }, { L"WHOpen", L"0" },
		{ L"Items", DemoInventory(WAREHOUSE_SLOTS, { { 0, DemoItem(0, 1, 0, 22, 601) }, { 2, DemoItem(5, 0, 15, 90, 602, true, 7, 0x3F) },
			{ 8, DemoItem(14, 13, 0, 30, 603) }, { 120, DemoItem(12, 0, 0, 100, 604) } }) } });
	db->Add(L"Guild", { { L"G_Name", L"Lendas" }, { L"G_Master", L"Heroi" }, { L"G_Score", L"10" }, { L"G_Count", L"2" }, { L"G_Notice", L"Bem-vindos" } });
	db->Add(L"GuildMember", { { L"Name", L"Heroi" }, { L"G_Name", L"Lendas" }, { L"G_Status", L"128" } });
	db->Add(L"Guild", { { L"G_Name", L"Dragoes" }, { L"G_Master", L"Delicia" }, { L"G_Score", L"0" }, { L"G_Count", L"1" } });
	db->Add(L"GuildMember", { { L"Name", L"Delicia" }, { L"G_Name", L"Dragoes" }, { L"G_Status", L"128" } });
	db->Add(L"MuCastle_REG_SIEGE", { { L"MAP_SVR_GROUP", L"0" }, { L"REG_SIEGE_GUILD", L"Dragoes" }, { L"REG_MARKS", L"15" }, { L"IS_GIVEUP", L"0" }, { L"SEQ_NUM", L"1" } });
	const time_t day = time(nullptr) - 86400;
	db->Add(L"MuCastle_DATA", { { L"MAP_SVR_GROUP", L"0" }, { L"SIEGE_START_DATE", TimeStamp(L"%Y-%m-%d 00:00:00", day) },
		{ L"SIEGE_END_DATE", TimeStamp(L"%Y-%m-%d 00:00:00", day + 14 * 86400) }, { L"SIEGE_GUILDLIST_SETTED", L"0" }, { L"SIEGE_ENDED", L"0" },
		{ L"TAX_RATE_STORE", L"2" }, { L"TAX_HUNT_ZONE", L"50000" }, { L"OWNER_GUILD", L"Lendas" }, { L"MONEY", L"100000" }, { L"TAX_RATE_CHAOS", L"3" }, { L"CASTLE_OCCUPY", L"1" } });
	db->Add(L"ConnectionHistory", { { L"ID", L"1" }, { L"AccountID", L"admin" }, { L"ServerName", L"Regular" }, { L"IP", L"127.0.0.1" }, { L"Date", L"2026-12-15 20:10" }, { L"State", L"Connect" } });
	for (int base : { 0, 1, 2, 3, 4 })
		db->Add(L"DefaultClassType", { { L"Class", ToStr(base << 4) }, { L"Level", L"1" }, { L"Strength", L"18" }, { L"Dexterity", L"18" }, { L"Vitality", L"15" },
			{ L"Energy", L"30" }, { L"Inventory", DemoInventory(INVENTORY_SLOTS, { { 0, DemoItem(base == 0 ? 5 : base == 2 ? 4 : 1, 0, 0, 20, 0) } }) } });
	return db;
}
}
