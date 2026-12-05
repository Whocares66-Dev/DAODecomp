#pragma once
// RoomDoorMap: CCArea::doorsBetweenRooms (Map<RoomDoorKey,
// ECDynArray<unsigned>>, sizeof 0x24).
#include <stddef.h>
#include "Map.h"
#include "ECBase/ECDynArray.h"

// An ordered pair of room IDs. The default key in the room-door map is
// left uninitialized by the Map constructor at 0x006889D0.
struct RoomDoorKey
{
    unsigned int lowerRoomId;
    unsigned int higherRoomId;

    __forceinline bool operator<(const RoomDoorKey &other) const
    {
        return higherRoomId < other.higherRoomId ||
               (higherRoomId == other.higherRoomId && lowerRoomId < other.lowerRoomId);
    }
};
typedef char RoomDoorKey_size[sizeof(RoomDoorKey) == 0x8 ? 1 : -1];

typedef Map<RoomDoorKey, ECBase::ECDynArray<unsigned int> > RoomDoorMap;
typedef char RoomDoorMap_size[sizeof(RoomDoorMap) == 0x24 ? 1 : -1];
