#pragma once
#include "memory.h"
#include "Offset.h"
#include "overlay.h"
#include <vector>
#include <mutex>
#include "Vector.h"

void MultiplyMatrices(float* out, float* a, int row1, int col1, float* b, int row2, int col2);

void MultiplyMatrices(int row1, int col1, int row2, int col2);

Vector2 WorldToMinimap(const Vector3& pos);

Vector2 world_to_map(const Vector2 pos);

Vector2 WorldToScreen(const Vector3& pos);

Vector2 WorldToMinimap(Vector3& pos, Vector2& wPos, const Vector2& wSize);

void ReadObjects();

void ReadMyTeam();

void ReadRender();

void ReadMatrix();

void ReadMissile();

void ReadMinions();

void ReadGame();

bool GameInit();

void GameMain();

void ReadNode(uintptr_t parentNode, int* counter, const int count);

void ReadChildNode(uintptr_t parentNode, uintptr_t offset, int* counter, const int count);
void ReadChildNode_Change(uintptr_t parentNode, uintptr_t offset, int* counter, const int count);

void ReadMinionList();

bool CheckInScreen(Vector2 v2);

void ClampInScreen(Vector2* v2);

extern std::vector<Vector6> listOfMissiles;

extern std::vector<uintptr_t> visitedMissileAddress;

extern std::vector<Vector3> listOfMinions;

extern std::mutex objArrayMutex;