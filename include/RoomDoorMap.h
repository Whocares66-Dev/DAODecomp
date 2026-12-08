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

typedef Map<RoomDoorKey, ECBase::ECDynArray<unsigned int> > RoomDoorMap;
