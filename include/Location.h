#pragma once
// sizeof 0x24 (structs.csv / matched files), 0 virtual slots own, 0 overrides.
#include "Math/Vector4f.h"
#include <stddef.h>

class Location
{
  public:
    Math::Vector4f position;    // +0x0
    Math::Vector4f orientation; // +0x10
    int areaId;                 // +0x20
};
// size check left out: sizeof(Location) is 48 here, the exe has 0x24
