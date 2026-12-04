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
        return lowerRoomId < other.lowerRoomId ||
               (!(other.lowerRoomId < lowerRoomId) && higherRoomId < other.higherRoomId);
    }
};
typedef char RoomDoorKey_size[sizeof(RoomDoorKey) == 0x8 ? 1 : -1];

class RoomDoorMap : public Map<RoomDoorKey, ECBase::ECDynArray<unsigned int> >
{
  public:
    typedef Map<RoomDoorKey, ECBase::ECDynArray<unsigned int> > Base;
    __forceinline RoomDoorMap()
    {
    }
    explicit RoomDoorMap(ECBase::ECDynArray<unsigned int> ids); // 0x006889D0 (folded Map constructor)
    RoomDoorMap(const RoomDoorMap &source);                     // 0x0068C120
};
typedef char RoomDoorMap_size[sizeof(RoomDoorMap) == 0x24 ? 1 : -1];
