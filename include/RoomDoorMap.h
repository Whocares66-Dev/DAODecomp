#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include <map>
#include "ECBase/ECString.h"
#include <vector>
#include <stddef.h>

class RoomDoorMap {
public:
    RoomDoorMap(const RoomDoorMap& source);  // 0x0068C120

    std::map<unsigned long long, std::vector<unsigned int> > rooms;  // +0x0
    int unk0C;  // +0xC
    int unk10;  // +0x10
    ECBase::ECDynArray<ECBase::ECString> doors;  // +0x14
};
typedef char RoomDoorMap_off_rooms[offsetof(RoomDoorMap, rooms) == 0x0 ? 1 : -1];
typedef char RoomDoorMap_off_unk0C[offsetof(RoomDoorMap, unk0C) == 0xC ? 1 : -1];
typedef char RoomDoorMap_off_unk10[offsetof(RoomDoorMap, unk10) == 0x10 ? 1 : -1];
typedef char RoomDoorMap_off_doors[offsetof(RoomDoorMap, doors) == 0x14 ? 1 : -1];
typedef char RoomDoorMap_size[sizeof(RoomDoorMap) == 0x24 ? 1 : -1];
