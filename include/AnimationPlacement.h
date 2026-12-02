#pragma once
// Drafted by tools/gen_headers.py for AnimationPlacement: verify and fix; every
// line is from what matched files prove. sizeof 0x2C (structs.csv / matched
// files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include "Math/Vector3.h"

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
    Vector3 pos;                      // +0x10
    float positionW;                  // +0x1C fourth lane of pos
    float targetYaw;                  // +0x20
    float rootMotionDurationFraction; // +0x24
    bool unk28;                       // +0x28
    unsigned char pad_0029;           // +0x29 to the end, nothing proves a field
    unsigned char pad_002A;
    unsigned char pad_002B;
};
typedef char AnimationPlacement_off_hasTargetYaw[offsetof(AnimationPlacement, hasTargetYaw) == 0x0 ? 1 : -1];
typedef char AnimationPlacement_off_hasTargetPosition[offsetof(AnimationPlacement, hasTargetPosition) == 0x1 ? 1 : -1];
typedef char AnimationPlacement_off_pos[offsetof(AnimationPlacement, pos) == 0x10 ? 1 : -1];
typedef char AnimationPlacement_off_positionW[offsetof(AnimationPlacement, positionW) == 0x1C ? 1 : -1];
typedef char AnimationPlacement_off_targetYaw[offsetof(AnimationPlacement, targetYaw) == 0x20 ? 1 : -1];
typedef char AnimationPlacement_off_rootMotionDurationFraction
    [offsetof(AnimationPlacement, rootMotionDurationFraction) == 0x24 ? 1 : -1];
typedef char AnimationPlacement_off_unk28[offsetof(AnimationPlacement, unk28) == 0x28 ? 1 : -1];
typedef char AnimationPlacement_size[sizeof(AnimationPlacement) == 0x2C ? 1 : -1];
