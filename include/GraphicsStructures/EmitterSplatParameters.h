#pragma once
// The GFF reader loads the sample counts as DWORDs (0x005902D0). SpawnSplat
// converts each count minus one to floating point as unsigned (0x005406E7, 0x0054070E).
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
    unsigned int gridColumns;           // +0xC
    unsigned int gridRows;              // +0x10
    float rotationRange;                // +0x14
    float lifetime;                     // +0x18
    EmitterFlipbook flip;               // +0x1C
    ECBase::ECString name;              // +0x28
    ECBase::ECDynArray<AgeMapKey> list; // +0x44
    Math::PointUA4f colourMultiplier;   // +0x54, (1, 1, 1, 1) copied from the (1, 1, 1, 1) static
};
} // namespace GraphicsStructures
