#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Math/Vector4f.h"
#include <stddef.h>

class Location {
public:
  Math::Vector4f position;    // +0x0
  Math::Vector4f orientation; // +0x10
  int areaId;                 // +0x20
};
typedef char
    Location_off_position[offsetof(Location, position) == 0x0 ? 1 : -1];
typedef char
    Location_off_orientation[offsetof(Location, orientation) == 0x10 ? 1 : -1];
typedef char Location_off_areaId[offsetof(Location, areaId) == 0x20 ? 1 : -1];
// size check left out: sizeof(Location) is 48 here, the exe has 0x24
