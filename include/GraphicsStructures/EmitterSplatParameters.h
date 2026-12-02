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
    Math::PointUA4f colourMultiplier; // +0x54, (1, 1, 1, 1) copied from Stub::Vector4One::s_vector
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__EmitterSplatParameters_off_spawnOnContact
    [offsetof(GraphicsStructures::EmitterSplatParameters, spawnOnContact) == 0x0 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_width
    [offsetof(GraphicsStructures::EmitterSplatParameters, width) == 0x4 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_height
    [offsetof(GraphicsStructures::EmitterSplatParameters, height) == 0x8 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_gridColumns
    [offsetof(GraphicsStructures::EmitterSplatParameters, gridColumns) == 0xC ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_gridRows
    [offsetof(GraphicsStructures::EmitterSplatParameters, gridRows) == 0x10 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_rotationRange
    [offsetof(GraphicsStructures::EmitterSplatParameters, rotationRange) == 0x14 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_lifetime
    [offsetof(GraphicsStructures::EmitterSplatParameters, lifetime) == 0x18 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_flip
    [offsetof(GraphicsStructures::EmitterSplatParameters, flip) == 0x1C ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_name
    [offsetof(GraphicsStructures::EmitterSplatParameters, name) == 0x28 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_list
    [offsetof(GraphicsStructures::EmitterSplatParameters, list) == 0x44 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_off_colourMultiplier
    [offsetof(GraphicsStructures::EmitterSplatParameters, colourMultiplier) == 0x54 ? 1 : -1];
typedef char GraphicsStructures__EmitterSplatParameters_size[sizeof(GraphicsStructures::EmitterSplatParameters) == 0x64
                                                                 ? 1
                                                                 : -1];
