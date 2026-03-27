#pragma once


//	//uintptr_t missile = Read<uintptr_t>(root + 0x14);
	//	//int team = Read<int>(missile + 0x34);


//DWORD missile = Memory.Read<DWORD>(root + 0x14);
	//int team = Memory.Read<int>(missile + 0x34);
	////if (team == 100) continue;
	//DWORD missileNameAddress = Memory.Read<DWORD>(missile + 0x54);
	//auto info = Memory.Read<StringInfo>(missileNameAddress);
	//auto buff = info.buff;
	//char* c_missileName = new char[30];
	//memcpy(c_missileName, buff, 30);
	//string missileName(c_missileName);
	////cout << missileName << endl;
	//string s1 = "Minion";
	//string s2 = "Turret";
	//if (missileName == "") continue;
	//if (missileName.find(s1) != string::npos) continue;
	//if (missileName.find(s2) != string::npos) continue;

	//Vector3 pos_start = Memory.Read<Vector3>(missile + 0xE4);
	//Vector3 pos_end = Memory.Read<Vector3>(missile + 0x2EC);
	//Vector2 coord0 = WorldToScreen(pos_start);
	//Vector2 coord1 = WorldToScreen(pos_end);
	//if (coord0.x >= 1 && coord0.y >= 1 && coord0.x < 1919 && coord0.y < 1919)
	//{
	//	draw_box(coord0);
	//}
	//if (coord1.x >= 1 && coord1.y >= 1 && coord1.x < 1919 && coord1.y < 1919)
	//{
	//	draw_box(coord1);
	//}






//if (listOfMissiles.empty()) return;

	/*while (listOfMissiles.size() > 0)
	{
		Vector4 v4 = listOfMissiles.back();
		listOfMissiles.pop_back();
		std::cout << v4.x << "  " << v4.y << std::endl;
		//draw_line(v4);
		//RenderOverlay(hWndOverlay, v4);
	}
	*/




	//float index1 = Read<float>(missileObj + 0X2E0);

	//uintptr_t local_player = Read<uintptr_t>(Offset::localPlayer);
	//std::cout << std::dec << "localplayer:  " << std::hex << local_player << std::endl;











//std::set<int> blacklistedObjects;
//void ReadObjects()
//{
//	static const int maxObjects = 500;
//	static int pointerArray[maxObjects];
//
//	uintptr_t objectManager = Read<uintptr_t>(Offset::objectManager);
//	static char buff[0x500];
//	ReadArbitrary(objectManager, buff, 0x100);
//
//	int numMissiles, rootNode;
//	memcpy(&numMissiles, buff + Offset::ObjectMapCount, sizeof(int));
//	memcpy(&rootNode, buff + Offset::ObjectMapRoot, sizeof(int));
//
//	std::queue<int> nodesToVisit;
//	std::set<int> visitedNodes;
//	nodesToVisit.push(rootNode);
//
//	// Read object pointers from tree
//	int nrObj = 0;
//	int reads = 0;
//	int childNode1, childNode2, childNode3, node;
//	while (reads < maxObjects && nodesToVisit.size() > 0)
//	{
//		node = nodesToVisit.front();
//		nodesToVisit.pop();
//		if (visitedNodes.find(node) != visitedNodes.end())
//			continue;
//
//		reads++;
//		visitedNodes.insert(node);
//		ReadArbitrary(node, buff, 0x30);
//
//		memcpy(&childNode1, buff, sizeof(int));
//		memcpy(&childNode2, buff + 4, sizeof(int));
//		memcpy(&childNode3, buff + 8, sizeof(int));
//
//		nodesToVisit.push(childNode1);
//		nodesToVisit.push(childNode2);
//		nodesToVisit.push(childNode3);
//
//		unsigned int netId = 0;
//		memcpy(&netId, buff + Offset::ObjectMapNodeNetId, sizeof(int));
//
//		// Network ids of the objects we are interested in start from 0x40000000. We do this check for performance reasons.
//		if (netId - (unsigned int)0x40000000 > 0x100000)
//			continue;
//
//		int addr;
//		memcpy(&addr, buff + Offset::ObjectMapNodeObject, sizeof(int));
//		if (addr == 0)
//			continue;
//
//		pointerArray[nrObj] = addr;
//		nrObj++;
//	}
//
//	// Read objects from the pointers we just read
//	for (int i = 0; i < nrObj; ++i)
//	{
//		int netId;
//		ReadArbitrary(pointerArray[i] + Offset::ObjNetworkID, &netId, sizeof(int));
//		if (blacklistedObjects.find(netId) != blacklistedObjects.end())
//			continue;
//
//		char nameBuff[50];
//		ReadArbitrary(Read<uintptr_t>(pointerArray[i] + Offset::ObjName), nameBuff, 50);
//
//			//std::shared_ptr<GameObject> obj;
//			//auto it = ms.objectMap.find(netId);
//			//if (it == ms.objectMap.end())
//			//{
//			//	obj = std::shared_ptr<GameObject>(new GameObject());
//			//	obj->LoadFromMem(pointerArray[i], hProcess, true);
//			//	ms.objectMap[obj->networkId] = obj;
//			//}
//			//else
//			//{
//			//	obj = it->second;
//			//	obj->LoadFromMem(pointerArray[i], hProcess, false);
//
//			//	// If the object changed its id for whatever the fuck reason then we update the map with the new index
//			//	if (netId != obj->networkId)
//			//	{
//			//		ms.objectMap[obj->networkId] = obj;
//			//	}
//			//}
//
//			//if (obj->isVisible)
//			//{
//			//	obj->lastVisibleAt = ms.gameTime;
//			//}
//
//			//if (obj->networkId != 0)
//			//{
//			//	ms.indexToNetId[obj->objectIndex] = obj->networkId;
//			//	ms.updatedThisFrame.insert(obj->networkId);
//
//			//	if (obj->name.size() <= 2 || blacklistedObjectNames.find(obj->name) != blacklistedObjectNames.end())
//			//		blacklistedObjects.insert(obj->networkId);
//			//	else if (obj->HasUnitTags(Unit_Champion))
//			//		ms.champions.push_back(obj);
//			//	else if (obj->HasUnitTags(Unit_Minion_Lane))
//			//		ms.minions.push_back(obj);
//			//	else if (obj->HasUnitTags(Unit_Monster))
//			//		ms.jungle.push_back(obj);
//			//	else if (obj->HasUnitTags(Unit_Structure_Turret))
//			//		ms.turrets.push_back(obj);
//			//	else if (obj->spellInfo != GameData::UnknownSpell)
//			//		ms.missiles.push_back(obj);
//			//	else
//			//		ms.others.push_back(obj);
//			//}
//	}
//
//	//Vector3 pos = Read<Vector3>(obj + 0x1DC);
//	//Vector2 coord0 = WorldToMinimap(pos);
//	///*if (coord0.x >= 10 && coord0.y >= 10 && coord0.x < 1910 && coord0.y < 1070)
//	//{
//
//	//	std::cout << "draw" << std::endl;
//	//}*/
//	//std::cout << coord0.y << std::endl;
//	////std::cout << coord0.y << std::endl;
//	//draw_box(coord0);
//}


