#pragma once

namespace Offset {
	//uintptr_t playerList = 0x1C8E28B0;
	// 8B 15 ? ? ? ? 0F 44 C1

	constexpr uintptr_t objectManager = 0x142189220;
	//89 ? ? ? ? ? 57 C7 06 ? ? ? ? 66 C7 46 04 ? ?

	constexpr uintptr_t ObjectMapCount = 0x10;
	constexpr uintptr_t ObjectMapRoot = 0x8;
	constexpr uintptr_t ObjectMapNodeNetId = 0xC4;
	constexpr uintptr_t ObjectMapNodeObject = 0x28;

	constexpr uintptr_t oObjName = 0x4350;
	//40 88 AB ? ? 00 00 48 8B 93

	// -------- Update ---------

	constexpr uintptr_t localPlayer = 0x141D012B0;
	// blue hero  // 48 8B 3D ? ? ? ? 48 3B CF

	constexpr uintptr_t Render = 0x141D71648;
	// 83 79 ? ? 75 ? 48 83 C1 ? E8

	constexpr uintptr_t viewMatrix = 0x141D6AB90;
	// 48 8D 0D ? ? ? ? 0F 10 00
	/*XREF Signature #1 : 48 8D 0D ? ? ? ? 0F 10 00
		XREF Signature #2 : 48 8D 0D ? ? ? ? 66 0F 7F 45
		XREF Signature #3 : 4C 8D 05 ? ? ? ? 48 8D 55 ? 48 8B 48
		XREF Signature #4 : 4C 8D 05 ? ? ? ? 48 8D 95 ? ? ? ? 48 8B 49
		XREF Signature #5 : 0F 10 05 ? ? ? ? 48 8D 55 ? 0F 10 0D ? ? ? ? 48 8D 0D*/


	constexpr uintptr_t ObjNetworkID = 0xCC;
	constexpr uintptr_t ObjName = 0x2BBC;

	constexpr uintptr_t MissileManager = 0x141CCF380;         //48 8B 0D ? ? ? ? F3 0F 10 5C 24

	constexpr uintptr_t MissileNodeLeft = 0x0;     // Pointer to left child
	constexpr uintptr_t MissileNodeRight = 0x8;     // Pointer to right child
	constexpr uintptr_t MissileNodeMid = 0x10;    // Pointer to mid child
	constexpr uintptr_t MissileNodeEmpty = 0x19;   // a Mark
	constexpr uintptr_t MissileNodeMissileAddr = 0x28; // Pointer to missile object

	// --- Missile Object Offsets ---
	constexpr uintptr_t MissileNamePtr = 0x60;    // Pointer to missile name string
	constexpr uintptr_t MissileSpellInfo = 0x260;   // Pointer to spell info struct
	constexpr uintptr_t MissileSrcIdx = 0x35C;   // NetID of caster (sometimes unreliable)
	//constexpr uintptr_t MissileDstIdx = 0x3CC;   // NetID of target
	constexpr uintptr_t MissileDstIdx = 0x3CC;   //  =1 lock target, =0 not lock int/byte
	constexpr uintptr_t MissileEndPos = 0x380;   // End position (X: 0x380, Y: 0x384, Z: 0x388)
	constexpr uintptr_t MissileStartPos = 0x38C;   // Start position (X: 0x38C, Y: 0x390, Z: 0x394)
	constexpr uintptr_t MissileType = 0x2c0;        // qwer 0,1,2,3
	constexpr uintptr_t MissileTeam = 0x251;        // byte 1 = blue 2 = red
	constexpr uintptr_t MissileCurPos = 0x254;        // byte 1 = blue 2 = red
	constexpr uintptr_t MissileUnknownCheckMissileType = 0x418;        // 像是netid,有值0x4000...是要draw, =0不 draw
	// x10 count
	// 0x254 - 25c curpos  1f8- 200
	// MissileClient
	// 0x1BE  byte   true or false
	// 0x150  int    return (unsigned int)(a1 - 64) <= 0x11;
	// 0x3B80 pointer
	// 0x168  int    if(int > 0)
	// 0x250  int
	// 0x248 pointer

	// ！！！ x60 Ezral Skill Name
	// 0x2c0  qwer 0,1,2,3



	constexpr uintptr_t MinionManager = 0x141CAAC60;
	// 48 8B 05 ? ? ? ? F3 0F 10 40 28 33
	constexpr std::uintptr_t MinionList = 0x8;  //  a simple list rax + 4 * i
	constexpr std::uintptr_t MinionCount = 0x10;

	constexpr uintptr_t oObjHealth = 0x1088;
	// 49 8D 8F ?? ?? ?? ?? F3 41 0F 11 87 ?? ?? ?? ?? 33

	constexpr uintptr_t oObjMaxHealth = 0x10B0;

	constexpr uintptr_t oObjMaxMana = 0x368;
	constexpr uintptr_t oObjMana = 0x340;
	constexpr uintptr_t oObjTeamID = 0x251;                // 0F B6 88 ? ? ? ? EB 07 0F B6 8E  = 1 or 2 = 3 jungle
	constexpr uintptr_t oObjPosition = 0x254;              // F3 0F 10 B6 ? ? ? ? 0F 29 7C 24
	constexpr uintptr_t oObjIsVisible = 0x300;
	// name 0xC8

//#define oMiniMapPbj  0x141CB8638	            //48 8B 35 ? ? ? ? 48 85 F6 74 18   直接复制
//
//#define oMinimap          0x2A8             //小地图二级偏移  48 8B 83 ? ? 00 00 44 8b c7 8b d6 直接复制
//#define oMinimapposx      0x88              //显示881  f3 0f 10 61 ? f3 0f 10 59 ? 0f ? ? ? f3 0f 10 32  直接复制 找到这个下边的就找到了
//#define oMinimapposy      0x8C              //显示625  f3 0f 10 59 ? 0f ? ? ? f3 0f 10 32  直接复制
//#define oMapposX          0x90				//显示137  f3 0f ? ? ? ? ? ? 66 0f ? ? f3 0f ? ? ? ? 0f 5b 上数一个
//#define oMapposY          0x94   


	// valuePos1 = *(*(oMiniMapPbj) + oMinimap) + oMinimapposx
	// valuePos2 = *(*(oMiniMapPbj) + oMinimap) + oMinimapposy
	// valueSize1 = *(*(oMiniMapPbj) + oMinimap) + oMapposX
	// valueSize2 = *(*(oMiniMapPbj) + oMinimap) + oMapposY
}