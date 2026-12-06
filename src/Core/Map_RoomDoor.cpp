#include "PCH/CorePCH.h"
#include "Map.h"
#include "EC/RoomBounds.h"
#include "ECBase/ECDynArray.h"
#include "RoomDoorMap.h"

typedef ECBase::ECDynArray<unsigned int> RoomDoorIds;

template <> inline RoomDoorIds::~ECDynArray()
{
}

typedef RoomDoorMap RoomDoorMapStorage;

// The room-door map leaves the default key untouched.
// FUNCTION: 0x006889D0 Map<RoomDoorKey,ECBase::ECDynArray<unsigned int>>::Map
template RoomDoorMapStorage::Map(RoomDoorIds);

template __declspec(noinline) std::vector<unsigned int>::~vector();
