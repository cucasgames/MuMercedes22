#include "stdafx.h"
#include "InstanceSystem.h"
#include "user.h"
#include "MonsterSetBase.h"
#include "GameMain.h"
#include "MapServerManager.h"
#include "TLog.h"
#include "LargeRand.h"
#include "configread.h"
#include "winutil.h"
// S22 IGC.GameServer_R_dump.exe sub_140549850: empty position owner and map lists.
CMonsterSetBase::CMonsterSetBase()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->m_Mp = NULL;
	this->m_Count = 0;

	for (int i = 0; i < MAX_NUMBER_MAP; i++)
	{
		this->m_MapMonsterList[i].m_sFirst = -1;
		memset(this->m_MapMonsterList[i].m_sIndex, 0xFF, sizeof(this->m_MapMonsterList[i].m_sIndex));
		this->m_MapMonsterList[i].m_sCount = 0;
	}
	#endif
}

CMonsterSetBase::~CMonsterSetBase()
{
	return;
}

// S22 IGC.GameServer_R_dump.exe sub_14054A600, previously recovered protected sender.
// Local integration retains the SDK connection/map checks and C2:FA:A0 contract.
void CMonsterSetBase::SendMapMonsterList(int aIndex)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (ObjectMaxRange(aIndex) == false || gObjIsConnected(aIndex) == false)
	{
		return;
	}

	LPOBJ lpObj = &gObj[aIndex];

	if (lpObj->Type != OBJ_USER || lpObj->MapNumber < 0 || lpObj->MapNumber >= MAX_NUMBER_MAP)
	{
		return;
	}

	MAP_MONSTER_LIST* lpList = &this->m_MapMonsterList[lpObj->MapNumber];
	int iCount = lpList->m_sCount;

	if (iCount < 0 || iCount > MAX_MAP_MONSTER_LIST)
	{
		iCount = 0;
	}

	PMSG_MAP_MONSTER_LIST pMsg{};
	int iSize = 8 + 2 * iCount;

	PHeadSubSetW((LPBYTE)&pMsg, 0xFA, 0xA0, iSize);
	pMsg.btPad = 0;
	pMsg.wCount = iCount;

	for (int i = 0; i < iCount; i++)
	{
		pMsg.wIndex[i] = lpList->m_sIndex[i];
	}

	IOCP.DataSend(aIndex, (LPBYTE)&pMsg, iSize);
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_140549920: release the previous position array.
// Local correction: zero new slots so non-elemental spawns never inherit heap data.
void CMonsterSetBase::Init()
{
	#if(GAMESERVER_UPDATE>=2201)
	this->Delete();
	this->m_Mp = new MONSTER_POSITION[g_ConfigRead.server.GetObjectMaxMonster()]();
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_140549960: release/reset the position owner.
void CMonsterSetBase::Delete()
{
	#if(GAMESERVER_UPDATE>=2201)
	delete[] this->m_Mp;
	this->m_Mp = NULL;
	this->m_Count = 0;
	#endif
}

// Local SDK integration of S22 IGC.GameServer_R_dump.exe sub_1403B19D0,
// called by gObjMonsterRegen sub_140425AB0: 100 attempts, terrain mask 0x0D.
// Degenerate rectangles use their start cell, avoiding the old uninitialized tx/ty.
BOOL CMonsterSetBase::GetBoxPosition(int mapnumber, int ax, int ay, int aw, int ah, short& mx, short& my)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (MAX_MAP_RANGE(mapnumber) == FALSE)
	{
		return FALSE;
	}

	int w = aw - ax;
	int h = ah - ay;

	if (w < 1)
	{
		w = 1;
	}

	if (h < 1)
	{
		h = 1;
	}

	for (int count = 0; count < 100; count++)
	{
		int tx = ax + rand() % w;
		int ty = ay + rand() % h;
		BYTE attr = MapC[mapnumber].GetAttr(tx, ty);

		if ((attr & 0x0D) == 0)
		{
			mx = tx;
			my = ty;
			return TRUE;
		}
	}
	#endif

	return FALSE;
}

// S22 IGC.GameServer_R_dump.exe sub_140549990..140549C54: instance overrides,
// multi-spawn rectangles, fixed NPC cells and +/-3 single-spawn scatter.
BOOL CMonsterSetBase::GetPosition(int TableNum, short MapNumber, short& x, short& y)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (IsInstanceSystemServer() == TRUE && (IsLabyrinthInstanceMap(MapNumber) == true || Is4thQuestInstanceMap(MapNumber) == true))
	{
		BYTE cX = (IsLabyrinthInstanceMap(MapNumber) == true) ? 22 : 147;
		BYTE cY = (IsLabyrinthInstanceMap(MapNumber) == true) ? 13 : 27;

		if (gObjGetRandomFreeLocation(MapNumber, cX, cY, 5, 5, 30) == FALSE)
		{
			return FALSE;
		}

		x = cX;
		y = cY;
		return TRUE;
	}

	if (TableNum < 0 || TableNum >= this->m_Count || this->m_Mp == NULL || MAX_MAP_RANGE(MapNumber) == FALSE)
	{
		return FALSE;
	}

	LPMONSTER_POSITION lpPos = &this->m_Mp[TableNum];

	if (lpPos->m_ArrangeType == Arrange_NpcSpawn)
	{
		x = lpPos->m_X;
		y = lpPos->m_Y;
		return TRUE;
	}

	if (lpPos->m_ArrangeType != Arrange_MultiMonsterSpawn && lpPos->m_ArrangeType != Arrange_ElementalMonsterMultiSpawn && lpPos->m_ArrangeType != Arrange_SingleMonsterSpawn && lpPos->m_ArrangeType != Arrange_ElementalMonsterSingleSpawn)
	{
		return FALSE;
	}

	for (int count = 0; count < 100; count++)
	{
		int tx;
		int ty;

		if (lpPos->m_ArrangeType == Arrange_MultiMonsterSpawn || lpPos->m_ArrangeType == Arrange_ElementalMonsterMultiSpawn)
		{
			int w = lpPos->m_W - lpPos->m_X;
			int h = lpPos->m_H - lpPos->m_Y;

			if (w < 1)
			{
				w = 1;
			}

			if (h < 1)
			{
				h = 1;
			}

			tx = lpPos->m_X + GetLargeRand() % w;
			ty = lpPos->m_Y + GetLargeRand() % h;
		}
		else
		{
			tx = lpPos->m_X - 3 + rand() % 7;
			ty = lpPos->m_Y - 3 + rand() % 7;
		}

		BYTE attr = MapC[MapNumber].GetAttr(tx, ty);

		if ((attr & 0x0D) == 0)
		{
			x = tx;
			y = ty;
			return TRUE;
		}
	}

	// Some S22 spawns in MonsterSpawn.xml sit entirely inside walls (Maps 122, 136, etc.): every random try above
	// failed and the monster was never created. Only then: take a free cell of the closest ring around the position.
	for (int iRange = 4; iRange <= 24; iRange++)
	{
		int iFreeX[200], iFreeY[200], iFree = 0;

		for (int dy = -iRange; dy <= iRange; dy++)
		{
			for (int dx = -iRange; dx <= iRange; dx++)
			{
				if (abs(dx) != iRange && abs(dy) != iRange) continue;	// border of the ring only

				int tx = lpPos->m_X + dx;
				int ty = lpPos->m_Y + dy;

				if (tx < 0 || ty < 0 || tx > 255 || ty > 255 || (MapC[MapNumber].GetAttr(tx, ty) & 0x0D) != 0) continue;

				if (iFree < 200) { iFreeX[iFree] = tx; iFreeY[iFree] = ty; iFree++; }
			}
		}

		if (iFree > 0)
		{
			int n = rand() % iFree;
			x = iFreeX[n];
			y = iFreeY[n];
			return TRUE;
		}
	}
	#endif

	return FALSE;
}

// S22 IGC.GameServer_R_dump.exe sub_140549C60..14054A3AD: MonsterSpawn.xml.
// sub_140508AA0 is a protected map filter, not reconstructed here; the SDK keeps
// its existing map ownership policy. Corrections: clear reused rows and stop
// before a write past capacity, including expansion of Count within one spot.
void CMonsterSetBase::LoadSetBase(char* filename)
{
	#if(GAMESERVER_UPDATE>=2201)
	pugi::xml_document file;
	pugi::xml_parse_result res = file.load_file(filename);

	if (res.status != pugi::status_ok)
	{
		g_Log.MsgBox("file open error %s (%s)", filename, res.description());
		return;
	}

	this->m_Count = 0;
	int iCapacity = g_ConfigRead.server.GetObjectMaxMonster();
	memset(this->m_Mp, 0, sizeof(MONSTER_POSITION) * iCapacity);

	for (int i = 0; i < MAX_NUMBER_MAP; i++)
	{
		this->m_MapMonsterList[i].m_sFirst = -1;
		memset(this->m_MapMonsterList[i].m_sIndex, 0xFF, sizeof(this->m_MapMonsterList[i].m_sIndex));
		this->m_MapMonsterList[i].m_sCount = 0;
	}

	pugi::xml_node main = file.child("MonsterSpawn");

	for (pugi::xml_node map = main.child("Map"); map; map = map.next_sibling())
	{
		int iMapNumber = map.attribute("Number").as_int(0);

		if (iMapNumber < 0 || iMapNumber >= MAX_NUMBER_MAP)
		{
			continue;
		}

		for (pugi::xml_node spot = map.child("Spot"); spot; spot = spot.next_sibling())
		{
			int iSpotType = spot.attribute("Type").as_int(0);

			if (iSpotType < Arrange_NpcSpawn || iSpotType > Arrange_ElementalMonsterSingleSpawn)
			{
				g_Log.MsgBox("Error in %s file: Wrong Spot Type: %d", filename, iSpotType);
				continue;
			}

			for (pugi::xml_node spawn = spot.child("Spawn"); spawn; spawn = spawn.next_sibling())
			{
				WORD wClass = spawn.attribute("Index").as_int(0);

				if (wClass == (WORD)-1)
				{
					continue;
				}

				if (this->m_Count >= iCapacity)
				{
					g_Log.MsgBox("Monster attribute max over %d (%s %d)", this->m_Count, __FILE__, __LINE__);
					this->BuildMapMonsterList();
					return;
				}

				LPMONSTER_POSITION lpPos = &this->m_Mp[this->m_Count];
				*lpPos = MONSTER_POSITION{};
				lpPos->m_Type = wClass;
				lpPos->m_MapNumber = iMapNumber;
				lpPos->m_Dis = spawn.attribute("Distance").as_int(0);
				lpPos->m_X = spawn.attribute("StartX").as_int(0);
				lpPos->m_Y = spawn.attribute("StartY").as_int(0);
				lpPos->m_ArrangeType = iSpotType;

				if (iSpotType == Arrange_MultiMonsterSpawn || iSpotType == Arrange_ElementalMonsterMultiSpawn)
				{
					lpPos->m_W = spawn.attribute("EndX").as_int(0);
					lpPos->m_H = spawn.attribute("EndY").as_int(0);
				}
				else if (iSpotType == Arrange_SingleMonsterSpawn || iSpotType == Arrange_ElementalMonsterSingleSpawn)
				{
					// 140549F79/7F consumes two draws, without changing StartX/StartY.
					rand();
					rand();
				}

				if (iSpotType == Arrange_ElementalMonsterMultiSpawn || iSpotType == Arrange_ElementalMonsterSingleSpawn)
				{
					lpPos->m_PentagramMainAttribute = spawn.attribute("Element").as_int(0);
				}

				BYTE btDir = spawn.attribute("Dir").as_int(0);
				lpPos->m_Dir = (btDir == (BYTE)-1) ? rand() % 8 : btDir;
				int iCopies = 1;

				if (iSpotType == Arrange_MultiMonsterSpawn || iSpotType == Arrange_ElementalMonsterMultiSpawn)
				{
					iCopies = spawn.attribute("Count").as_int(0);
				}

				if (g_MapServerManager.CheckMapCanMove(lpPos->m_MapNumber) == FALSE)
				{
					*lpPos = MONSTER_POSITION{};
					continue;
				}

				this->m_Count++;

				for (int i = 1; i < iCopies; i++)
				{
					if (this->m_Count >= iCapacity)
					{
						g_Log.MsgBox("Monster attribute max over %d (%s %d)", this->m_Count, __FILE__, __LINE__);
						this->BuildMapMonsterList();
						return;
					}

					LPMONSTER_POSITION lpCopy = &this->m_Mp[this->m_Count];
					*lpCopy = *lpPos;
					lpCopy->m_Dir = (btDir == (BYTE)-1) ? rand() % 8 : lpPos->m_Dir;
					this->m_Count++;
				}
			}
		}
	}

	this->BuildMapMonsterList();
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_14054A3B0, previously recovered protected
// builder: map number and first 200 distinct classes in position order, NPCs too.
void CMonsterSetBase::BuildMapMonsterList()
{
	#if(GAMESERVER_UPDATE>=2201)
	for (int iMap = 0; iMap < MAX_NUMBER_MAP; iMap++)
	{
		MAP_MONSTER_LIST* lpList = &this->m_MapMonsterList[iMap];
		lpList->m_sFirst = iMap;
		lpList->m_sCount = 0;

		for (int n = 0; n < this->m_Count && lpList->m_sCount < MAX_MAP_MONSTER_LIST; n++)
		{
			LPMONSTER_POSITION lpPos = &this->m_Mp[n];

			if (lpPos->m_MapNumber != iMap)
			{
				continue;
			}

			short sIndex = lpPos->m_Type;
			bool bFound = false;

			for (int k = 0; k < lpList->m_sCount; k++)
			{
				if (lpList->m_sIndex[k] == sIndex)
				{
					bFound = true;
					break;
				}
			}

			if (bFound == false)
			{
				lpList->m_sIndex[lpList->m_sCount++] = sIndex;
			}
		}
	}
	#endif
}

// S22 IGC.GameServer_R_dump.exe sub_14054A5B0: leave the output unchanged for
// element 0. Local correction rejects unloaded slots as well as negative indexes.
void CMonsterSetBase::GetPentagramMainAttribute(int TableNum, int* iPentagramMainAtrribute)
{
	#if(GAMESERVER_UPDATE>=2201)
	if (TableNum < 0 || TableNum >= this->m_Count || this->m_Mp == NULL)
	{
		g_Log.Add("ERROR : %s %d", ".\\MonsterSetBase.cpp", __LINE__);
		return;
	}

	LPMONSTER_POSITION lpPos = &this->m_Mp[TableNum];

	if (lpPos->m_PentagramMainAttribute != 0)
	{
		*iPentagramMainAtrribute = lpPos->m_PentagramMainAttribute;
	}
	#endif
}

//////////////////////////////////////////////////////////////////////
// iDev.Games - MuOnline S9EP2 IGC9.5 - TRONG.WIN - DAO VAN TRONG     
//////////////////////////////////////////////////////////////////////

