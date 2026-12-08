#pragma once
// Drafted by tools/gen_headers.py for
// GraphicsStructures::EmitterSplatParameters: verify and fix; every line is
// from what matched files prove. sizeof 0x64 (structs.csv / matched files), 0
// virtual slots own, 0 overrides.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "GraphicsStructures/AgeMapKey.h"
#include "GraphicsStructures/EmitterFlipbook.h"
#include <stddef.h>
#include "Math/PointUA4f.h"

namespace GraphicsStructures
{
class EmitterSplatParameters
{
  public:
    EmitterSplatParameters(); // 0x00541AE0

    unsigned char spawnOnContact; // +0x0
    char pad01[3];
    float width;                        // +0x4
    float height;                       // +0x8
    int gridColumns;                    // +0xC
    int gridRows;                       // +0x10
    float rotationRange;                // +0x14
    float lifetime;                     // +0x18
    EmitterFlipbook flip;               // +0x1C
    ECBase::ECString name;              // +0x28
    ECBase::ECDynArray<AgeMapKey> list; // +0x44
    Math::PointUA4f colourMultiplier;   // +0x54, (1, 1, 1, 1) copied from the (1, 1, 1, 1) static
};
} // namespace GraphicsStructures
