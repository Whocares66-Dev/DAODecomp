#pragma once
// RoomDoorMap: CCArea::doorsBetweenRooms (Map<pair<unsigned,unsigned>,
// ECDynArray<unsigned>>, sizeof 0x24).
#include <stddef.h>
#include <utility>
#include "Map.h"
#include "ECBase/ECDynArray.h"

class RoomDoorMap : public Map<std::pair<unsigned int, unsigned int>,
                               ECBase::ECDynArray<unsigned int> > {
public:
  typedef Map<std::pair<unsigned int, unsigned int>,
              ECBase::ECDynArray<unsigned int> >
      Base;
  __forceinline RoomDoorMap() {}
  __forceinline explicit RoomDoorMap(unsigned int n)
      : Base(ECBase::ECDynArray<unsigned int>(n)) {}
  RoomDoorMap(const RoomDoorMap &source); // 0x0068C120
};
typedef char RoomDoorMap_size[sizeof(RoomDoorMap) == 0x24 ? 1 : -1];
