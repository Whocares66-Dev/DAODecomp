#pragma once
// Drafted by tools/gen_headers.py for AnimationPlacement: verify and fix; every
// line is from what matched files prove. sizeof 0x2C (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include "Math/Vector4f.h"

class AnimationPlacement
{
  public:
    AnimationPlacement(); // 0x007A23F0

    bool hasTargetYaw;                // +0x0
    bool hasTargetPosition;           // +0x1
    short pad_0002;                   // +0x2 nothing proves a field here
    int pad_0004;                     // +0x4
    int pad_0008;                     // +0x8
    int pad_000C;                     // +0xC
    Math::Vector4f pos;               // +0x10 (16-aligned: copied with movaps)
    float targetYaw;                  // +0x20
    float rootMotionDurationFraction; // +0x24
    unsigned char resetSyncRate;      // +0x28 PlayClipTimed passes it as Play's flag: CCCreature::Play then resets syncAlign's rate
    unsigned char pad_0029;           // +0x29 to the end, nothing proves a field
    unsigned char pad_002A;
    unsigned char pad_002B;
};
typedef char AnimationPlacement_off_hasTargetYaw[offsetof(AnimationPlacement, hasTargetYaw) == 0x0 ? 1 : -1];
typedef char AnimationPlacement_off_hasTargetPosition[offsetof(AnimationPlacement, hasTargetPosition) == 0x1 ? 1 : -1];
typedef char AnimationPlacement_off_pos[offsetof(AnimationPlacement, pos) == 0x10 ? 1 : -1];
typedef char AnimationPlacement_off_targetYaw[offsetof(AnimationPlacement, targetYaw) == 0x20 ? 1 : -1];
typedef char AnimationPlacement_off_rootMotionDurationFraction
    [offsetof(AnimationPlacement, rootMotionDurationFraction) == 0x24 ? 1 : -1];
typedef char AnimationPlacement_off_resetSyncRate[offsetof(AnimationPlacement, resetSyncRate) == 0x28 ? 1 : -1];
typedef char AnimationPlacement_size[sizeof(AnimationPlacement) == 0x30 ? 1 : -1];
