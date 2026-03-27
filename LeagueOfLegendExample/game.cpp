#include "game.h"

#define PI 2 * acos(0.0)
#define smoothness 12.0f

float viewMatrix4x4[16];
float projMatrix4x4[16];
float viewprojMatrix4x4[16];
int render_height;
int render_width;

void MultiplyMatrices(float* out, float* a, int row1, int col1, float* b, int row2, int col2)
{
	int size = row1 * col2;
	for (int i = 0; i < row1; i++)
	{
		for (int j = 0; j < col2; j++)
		{
			float sum = 0.f;
			for (int k = 0; k < col1; k++)
				sum = sum + a[i * col1 + k] * b[k * col2 + j];
			out[i * col2 + j] = sum;
		}
	}
}

void MultiplyMatrices(int row1, int col1, int row2, int col2)
{
	int size = row1 * col2;
	for (int i = 0; i < row1; i++)
	{
		for (int j = 0; j < col2; j++)
		{
			float sum = 0.f;
			for (int k = 0; k < col1; k++)
				sum = sum + viewMatrix4x4[i * col1 + k] * projMatrix4x4[k * col2 + j];
			viewprojMatrix4x4[i * col2 + j] = sum;
		}
	}
}

//minimap
constexpr float fMinimapPos[2] = { 2165.f,1204.f };
constexpr float fMinimapSize[2] = { 380.f,379.f };

Vector2 WorldToMinimap(const Vector3& pos)
{
	const Vector2 minimapPos = Vector2(fMinimapPos[0], fMinimapPos[1]);
	const Vector2 minimapSize = Vector2(fMinimapSize[0], fMinimapSize[1]);
	Vector2 result = { pos.x / 15000.f, pos.z / 15000.f };
	result.x = minimapPos.x + result.x * minimapSize.x;
	result.y = minimapPos.y + minimapSize.y - (result.y * minimapSize.y);

	return result;
}

//Size of the world
constexpr float world_size = 14800.0f;

//Custom size of the minimap
constexpr float minimap_size = 342.0f;

//Custom offset of Minimap into x and y direction
constexpr float minimap_o_x = 2204.0f;
constexpr float minimap_o_y = 1083.0f;

Vector2 world_to_map(const Vector2 pos)
{
	constexpr float scale_factor = minimap_size / world_size;

	const float minimap_x = (pos.x * scale_factor) + minimap_o_x;
	const float minimap_y = minimap_o_y + minimap_size - (pos.y * scale_factor);

	return { minimap_x, minimap_y };
}

Vector2 WorldToScreen(const Vector3& pos)
{

	Vector2 out = { 0.f, 0.f };
	Vector2 screen = { (float)render_width, (float)render_height };
	Vector4 clipCoords;
	clipCoords.x = pos.x * viewprojMatrix4x4[0] + pos.y * viewprojMatrix4x4[4] + pos.z * viewprojMatrix4x4[8] + viewprojMatrix4x4[12];
	clipCoords.y = pos.x * viewprojMatrix4x4[1] + pos.y * viewprojMatrix4x4[5] + pos.z * viewprojMatrix4x4[9] + viewprojMatrix4x4[13];
	clipCoords.z = pos.x * viewprojMatrix4x4[2] + pos.y * viewprojMatrix4x4[6] + pos.z * viewprojMatrix4x4[10] + viewprojMatrix4x4[14];
	clipCoords.w = pos.x * viewprojMatrix4x4[3] + pos.y * viewprojMatrix4x4[7] + pos.z * viewprojMatrix4x4[11] + viewprojMatrix4x4[15];

	if (clipCoords.w < 0.1f)
	{
		return out;
	}

	Vector3 M;
	M.x = clipCoords.x / clipCoords.w;
	M.y = clipCoords.y / clipCoords.w;
	M.z = clipCoords.z / clipCoords.w;

	out.x = (screen.x / 2.f * M.x) + (M.x + screen.x / 2.f);
	out.y = -(screen.y / 2.f * M.y) + (M.y + screen.y / 2.f);

	return out;
}

Vector2 WorldToMinimap(Vector3& pos, Vector2& wPos, const Vector2& wSize)
{

	Vector2 result = { pos.x / 15000.f, pos.z / 15000.f };
	result.x = wPos.x + result.x * wSize.x;
	result.y = wPos.y + wSize.y - (result.y * wSize.y);

	return result;
}

void ReadRender()
{
	uintptr_t render = Read<uintptr_t>(Offset::Render);
	render_width = Read<int>(render + 0xC);
	render_height = Read<int>(render + 0x10);
}

void ReadMatrix()
{
	size_t data_size = 64;

	auto buffer = ReadBuffer(Offset::viewMatrix, data_size);

	if(buffer) std::memcpy(viewMatrix4x4, buffer.get(), data_size);

	buffer = ReadBuffer(Offset::viewMatrix + 0x40, data_size);

	if(buffer) std::memcpy(projMatrix4x4, buffer.get(), data_size);

	MultiplyMatrices(viewprojMatrix4x4, viewMatrix4x4, 4, 4, projMatrix4x4, 4, 4);
}

void ReadMissile()
{
	uintptr_t missleManager = Read<uintptr_t>(Offset::MissileManager);
	uintptr_t missleRoot = Read<uintptr_t>(missleManager + 0x8);
	int missleCount = Read<uintptr_t>(missleManager + 0x10);
	std::cout << "missleCount : " << missleCount << std::endl;
	listOfMissiles.clear();
	visitedMissileAddress.clear();

	visitedMissileAddress.push_back(missleRoot);

	int counter = 0;
	ReadNode(missleRoot, &counter, missleCount);
}

int MyTeam;
void ReadMyTeam()
{
	uintptr_t localPlayer = Read<uintptr_t>(Offset::localPlayer);
	MyTeam = (int)Read<uint8_t>(localPlayer + Offset::oObjTeamID);
}

std::vector<Vector6> listOfMissiles;
std::vector<uintptr_t> visitedMissileAddress;
std::mutex objArrayMutex;

void ReadNode(uintptr_t parentNode, int* counter, const int count)
{
	if ((*counter) > count * 2)
	{
		std::cout << "end by counter" << std::endl;
		return;
	}
		
	/*ReadChildNode(parentNode, 0x0, counter, count);
	ReadChildNode(parentNode, 0x8, counter, count);
	ReadChildNode(parentNode, 0x10, counter, count);*/

	ReadChildNode_Change(parentNode, 0x0, counter, count);
	ReadChildNode_Change(parentNode, 0x8, counter, count);
	ReadChildNode_Change(parentNode, 0x10, counter, count);
}

void ReadChildNode(uintptr_t parentNode, uintptr_t offset, int* counter, const int count)
{
	uintptr_t childNode = Read<uintptr_t>(parentNode + offset);

	if ((std::find(visitedMissileAddress.begin(), visitedMissileAddress.end(), childNode) == visitedMissileAddress.end()))
	{
		//std::cout << "new node:" << std::hex << childNode<< std::endl;
		visitedMissileAddress.push_back(childNode);
		(*counter)++;

		uintptr_t missileObj = Read<uintptr_t>(childNode + Offset::MissileNodeMissileAddr);
		//std::cout << "object:" << std::hex << missileObj << std::endl;
		if (!missileObj) return;

		int team = (int)Read<uint8_t>(missileObj + Offset::MissileTeam);
		//std::cout << "object team:" << (int)team << std::endl;
		if (team == MyTeam) return;

		int missileType = Read<int>(missileObj + Offset::MissileType);
		//std::cout << "object type:" << missileType << std::endl;
		if (!(missileType >= 0 && missileType <= 4)) return;

		int missileTargetType = Read<int>(missileObj + Offset::MissileDstIdx); // =1 lock target, =0 not lock。有时=1，但应该是not lock。也就是当 =1，missileUnknownTargetType有值的时候
		int missileUnknownTargetType = Read<int>(missileObj + Offset::MissileUnknownCheckMissileType);
		//std::cout << "missileTargetType: " << std::hex << missileTargetType << std::endl;
		if (!missileUnknownTargetType) return;  // missileUnknownTargetType！= null -> no lock
		if (missileTargetType == 1) return;

		Vector3 startPos{ 0,0,0 };
		startPos.x = Read<float>(missileObj + Offset::MissileStartPos);
		startPos.y = Read<float>(missileObj + Offset::MissileStartPos + 0x4);
		startPos.z = Read<float>(missileObj + Offset::MissileStartPos + 0x8);

		Vector3 endPos{ 0,0,0 };
		endPos.x = Read<float>(missileObj + Offset::MissileEndPos);
		endPos.y = Read<float>(missileObj + Offset::MissileEndPos + 0x4);
		endPos.z = Read<float>(missileObj + Offset::MissileEndPos + 0x8);

		Vector3 curPos{ 0,0,0 };
		curPos.x = Read<float>(missileObj + Offset::MissileCurPos);
		curPos.y = Read<float>(missileObj + Offset::MissileCurPos + 0x4);
		curPos.z = Read<float>(missileObj + Offset::MissileCurPos + 0x8);

		Vector2 tempStart = WorldToScreen(startPos);
		Vector2 tempEnd = WorldToScreen(endPos);
		Vector2 tempCur = WorldToScreen(curPos);

		if (CheckInScreen(tempStart) && CheckInScreen(tempCur))
		{
			Vector6 v6{ startPos.x, startPos.y, startPos.z, endPos.x, endPos.y, endPos.z };

			auto it = std::find(listOfMissiles.begin(), listOfMissiles.end(), v6);
			if (it == listOfMissiles.end())
			{
				listOfMissiles.push_back(v6);
			}
		}

		ReadNode(childNode, counter, count);
	}
	else
	{
		//std::cout << "Node exsit" << std::endl;
		return;
	}
}

void ReadChildNode_Change(uintptr_t parentNode, uintptr_t offset, int* counter, const int count)
{
	uintptr_t childNode = Read<uintptr_t>(parentNode + offset);

	if ((std::find(visitedMissileAddress.begin(), visitedMissileAddress.end(), childNode) == visitedMissileAddress.end()))
	{
		//std::cout << "new node:" << std::hex << childNode<< std::endl;
		visitedMissileAddress.push_back(childNode);
		(*counter)++;

		uintptr_t missileObj = Read<uintptr_t>(childNode + Offset::MissileNodeMissileAddr);
		//std::cout << "object:" << std::hex << missileObj << std::endl;
		if (!missileObj) return ReadNode(childNode, counter, count);

		int team = (int)Read<uint8_t>(missileObj + Offset::MissileTeam);
		//std::cout << "object team:" << (int)team << std::endl;
		if (team == MyTeam) return;

		int missileType = Read<int>(missileObj + Offset::MissileType);
		//std::cout << "object type:" << missileType << std::endl;
		if (!(missileType >= 0 && missileType <= 4)) return ReadNode(childNode, counter, count);

		int missileTargetType = Read<int>(missileObj + Offset::MissileDstIdx); // =1 lock target, =0 not lock。有时=1，但应该是not lock。也就是当 =1，missileUnknownTargetType有值的时候
		int missileUnknownTargetType = Read<int>(missileObj + Offset::MissileUnknownCheckMissileType);
		//std::cout << "missileTargetType: " << std::hex << missileTargetType << std::endl;
		if (!missileUnknownTargetType) return ReadNode(childNode, counter, count);  // missileUnknownTargetType！= null -> no lock
		if (missileTargetType == 1) return ReadNode(childNode, counter, count);;

		Vector3 startPos{ 0,0,0 };
		startPos.x = Read<float>(missileObj + Offset::MissileStartPos);
		startPos.y = Read<float>(missileObj + Offset::MissileStartPos + 0x4);
		startPos.z = Read<float>(missileObj + Offset::MissileStartPos + 0x8);

		Vector3 endPos{ 0,0,0 };
		endPos.x = Read<float>(missileObj + Offset::MissileEndPos);
		endPos.y = Read<float>(missileObj + Offset::MissileEndPos + 0x4);
		endPos.z = Read<float>(missileObj + Offset::MissileEndPos + 0x8);

		Vector3 curPos{ 0,0,0 };
		curPos.x = Read<float>(missileObj + Offset::MissileCurPos);
		curPos.y = Read<float>(missileObj + Offset::MissileCurPos + 0x4);
		curPos.z = Read<float>(missileObj + Offset::MissileCurPos + 0x8);

		Vector2 tempStart = WorldToScreen(startPos);
		Vector2 tempEnd = WorldToScreen(endPos);
		Vector2 tempCur = WorldToScreen(curPos);

		if (CheckInScreen(tempStart) && CheckInScreen(tempCur))
		{
			Vector6 v6{ startPos.x, startPos.y, startPos.z, endPos.x, endPos.y, endPos.z };

			auto it = std::find(listOfMissiles.begin(), listOfMissiles.end(), v6);
			if (it == listOfMissiles.end())
			{
				listOfMissiles.push_back(v6);
			}
		}

		ReadNode(childNode, counter, count);
	}
	else
	{
		//std::cout << "Node exsit" << std::endl;
		return;
	}
}

std::vector<Vector3> listOfMinions;
void ReadMinions()
{
	listOfMinions.clear();
	ReadMinionList();

	std::cout << "number of minions assualted: " << listOfMinions.size() << std::endl;
}

void ReadMinionList()
{
	uintptr_t minionManager = Read<uintptr_t>(Offset::MinionManager);
	uintptr_t minionList = Read<uintptr_t>(minionManager + Offset::MinionList);
	int count = Read<int>(minionManager + Offset::MinionCount);
	//std::cout << "minion list: " << std::hex << minionList << std::endl;
	for (int i = 0; i < count; i++)
	{
		uintptr_t minionObj = Read<uintptr_t>(minionList + i * 0x4);
		//std::cout << "minion obj: " << std::hex << minionObj << std::endl;
		int objTeamID = (int)Read<uint8_t>(minionObj + Offset::oObjTeamID);
		//std::cout << "Team id: " << objTeamID << std::endl;
		if (objTeamID != 3) continue;

		bool isVisible = Read<bool>(minionObj + Offset::oObjIsVisible);
		//if (isVisible) continue;

		float curHp = Read<float>(minionObj + Offset::oObjHealth);
		float maxHp = Read<float>(minionObj + Offset::oObjMaxHealth);
		if (curHp > maxHp - 0.1f) continue;

		float curMp = Read<float>(minionObj + Offset::oObjMana);
		float maxMp = Read<float>(minionObj + Offset::oObjMaxMana);
		if (curMp > maxMp - 0.1f) continue;

		Vector3 curPos{ 0,0,0 };
		curPos.x = Read<float>(minionObj + Offset::oObjPosition);
		curPos.y = Read<float>(minionObj + Offset::oObjPosition + 0x4);
		curPos.z = Read<float>(minionObj + Offset::oObjPosition + 0x8);

		listOfMinions.push_back(curPos);
	}
}

bool CheckInScreen(Vector2 v2)
{
	if (v2.x > 0 && v2.x < 2560 && v2.y > 0 && v2.y < 1600)
		return true;

	return false;
}