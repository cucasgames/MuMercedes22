// Item do banco (Season 22 / IGCN): 32 bytes por slot.
// Mesma regra do GameServer: ItemByteConvert32 (zzzitem.cpp) grava, gObjSetCharacter (user.cpp) le.
// A edicao e feita em cima dos bytes originais: so muda o campo alterado, o resto fica como o servidor gravou.
#pragma once
#include <array>
#include <cstdint>
#include <cstring>
#include <vector>

namespace mu
{
constexpr int ITEM_SIZE = 32;
constexpr int ITEMS_PER_GROUP = 512;
constexpr int MAX_GROUPS = 23;

constexpr int INVENTORY_SLOTS = 239;	// Character.Inventory = 7648 bytes
constexpr int WAREHOUSE_SLOTS = 240;	// warehouse.Items    = 7680 bytes

struct Item
{
	std::array<uint8_t, ITEM_SIZE> raw;

	Item() { raw.fill(0xFF); }

	bool empty() const { return raw[0] == 0xFF && (raw[7] & 0x80) == 0x80 && (raw[9] & 0xF0) == 0xF0; }
	void clear() { raw.fill(0xFF); }

	// item novo, no mesmo desenho dos itens iniciais que vem no banco original
	static Item make(int type)
	{
		Item it;
		std::memset(it.raw.data(), 0, 23);
		std::memset(it.raw.data() + 11, 0xFF, 5);	// sockets
		std::memset(it.raw.data() + 20, 0xFF, 3);	// ext options
		it.setType(type);
		return it;
	}

	// numero do item = grupo * 512 + indice (14 bits espalhados em 3 bytes)
	int type() const
	{
		int t = raw[0];
		t |= (raw[9] & 0xF0) * 32;		// bits 9..12
		t |= (raw[9] & 0x01) << 13;		// bit 13 (S22)
		t |= (raw[7] & 0x80) * 2;		// bit 8
		return t;
	}

	void setType(int t)
	{
		raw[0] = static_cast<uint8_t>(t & 0xFF);
		raw[7] = static_cast<uint8_t>((raw[7] & 0x7F) | ((t & 0x100) >> 1));
		raw[9] = static_cast<uint8_t>((raw[9] & 0x0E) | ((t & 0x1E00) >> 5) | ((t >> 13) & 0x01));
	}

	int group() const { return type() / ITEMS_PER_GROUP; }
	int index() const { return type() % ITEMS_PER_GROUP; }

	int level() const { return (raw[1] >> 3) & 0x0F; }
	void setLevel(int v) { raw[1] = static_cast<uint8_t>((raw[1] & ~0x78) | ((v & 0x0F) << 3)); }

	bool skill() const { return (raw[1] & 0x80) != 0; }
	void setSkill(bool v) { setBit(1, 0x80, v); }

	bool luck() const { return (raw[1] & 0x04) != 0; }
	void setLuck(bool v) { setBit(1, 0x04, v); }

	// opcao adicional 0..7 (+0 .. +28): 2 bits no byte 1 e o bit "+16" no byte 7
	int option() const { return (raw[1] & 0x03) | ((raw[7] & 0x40) >> 4); }
	void setOption(int v)
	{
		raw[1] = static_cast<uint8_t>((raw[1] & ~0x03) | (v & 0x03));
		setBit(7, 0x40, (v & 0x04) != 0);
	}

	int durability() const { return raw[2]; }
	void setDurability(int v) { raw[2] = static_cast<uint8_t>(v); }

	uint64_t serial() const
	{
		uint64_t hi = 0, lo = 0;
		for (int i = 0; i < 4; ++i)
		{
			hi = (hi << 8) | raw[3 + i];
			lo = (lo << 8) | raw[16 + i];
		}
		return (hi << 32) | lo;
	}

	void setSerial(uint64_t s)
	{
		for (int i = 0; i < 4; ++i)
		{
			raw[3 + i] = static_cast<uint8_t>(s >> (56 - 8 * i));
			raw[16 + i] = static_cast<uint8_t>(s >> (24 - 8 * i));
		}
	}

	int excellent() const { return raw[7] & 0x3F; }
	void setExcellent(int mask) { raw[7] = static_cast<uint8_t>((raw[7] & 0xC0) | (mask & 0x3F)); }

	int ancient() const { return raw[8]; }
	void setAncient(int v) { raw[8] = static_cast<uint8_t>(v); }

	bool option380() const { return (raw[9] & 0x08) != 0; }
	void setOption380(bool v) { setBit(9, 0x08, v); }

	// byte 10: Jewel of Harmony, ou o bonus de socket / pentagrama
	int harmony() const { return raw[10]; }
	void setHarmony(int v) { raw[10] = static_cast<uint8_t>(v); }

	int socket(int i) const { return raw[11 + i]; }
	void setSocket(int i, int v) { raw[11 + i] = static_cast<uint8_t>(v); }

private:
	void setBit(int byte, uint8_t mask, bool v)
	{
		raw[byte] = static_cast<uint8_t>(v ? (raw[byte] | mask) : (raw[byte] & ~mask));
	}
};

// blob do banco -> slots. Blob menor ou NULL = slots vazios.
inline std::vector<Item> DecodeItems(const std::vector<uint8_t> & blob, int slots)
{
	std::vector<Item> items(slots);

	for (int i = 0; i < slots; ++i)
	{
		if (blob.size() >= static_cast<size_t>(i + 1) * ITEM_SIZE)
			std::memcpy(items[i].raw.data(), blob.data() + i * ITEM_SIZE, ITEM_SIZE);
	}

	return items;
}

// slots -> blob. Preserva o que existir depois do ultimo slot conhecido.
inline std::vector<uint8_t> EncodeItems(const std::vector<Item> & items, const std::vector<uint8_t> & original)
{
	std::vector<uint8_t> blob = original;
	const size_t need = items.size() * ITEM_SIZE;

	if (blob.size() < need)
		blob.resize(need, 0xFF);

	for (size_t i = 0; i < items.size(); ++i)
		std::memcpy(blob.data() + i * ITEM_SIZE, items[i].raw.data(), ITEM_SIZE);

	return blob;
}

// Character.MagicList: 450 skills de 5 bytes [skill hi, skill lo, level, grupo 4th, link 4th]; 0xFFFF = vazio.
constexpr int MAGIC_SIZE = 5;
constexpr int MAGIC_SLOTS = 450;

struct Magic
{
	int skill = 0xFFFF;
	int level = 0;
	int group4th = 0xFF;
	int link4th = 0xFF;

	bool empty() const { return skill == 0xFFFF || skill == 0; }
};

inline std::vector<Magic> DecodeMagic(const std::vector<uint8_t> & blob)
{
	std::vector<Magic> list;

	for (size_t i = 0; i + MAGIC_SIZE <= blob.size() && list.size() < MAGIC_SLOTS; i += MAGIC_SIZE)
	{
		Magic m;
		m.skill = (blob[i] << 8) | blob[i + 1];
		m.level = blob[i + 2];
		m.group4th = blob[i + 3];
		m.link4th = blob[i + 4];

		if (!m.empty())
			list.push_back(m);
	}

	return list;
}

inline std::vector<uint8_t> EncodeMagic(const std::vector<Magic> & list, size_t originalSize)
{
	std::vector<uint8_t> blob(originalSize >= MAGIC_SLOTS * MAGIC_SIZE ? originalSize : MAGIC_SLOTS * MAGIC_SIZE, 0xFF);

	for (size_t i = 0; i < MAGIC_SLOTS; ++i)
	{
		Magic m;
		if (i < list.size())
			m = list[i];
		else
			m.level = 0;

		uint8_t * p = blob.data() + i * MAGIC_SIZE;
		p[0] = static_cast<uint8_t>(m.skill >> 8);
		p[1] = static_cast<uint8_t>(m.skill & 0xFF);
		p[2] = static_cast<uint8_t>(m.level);
		p[3] = static_cast<uint8_t>(m.group4th);
		p[4] = static_cast<uint8_t>(m.link4th);
	}

	return blob;
}
}
