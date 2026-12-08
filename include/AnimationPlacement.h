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
