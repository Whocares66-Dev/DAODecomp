#pragma once
#include "Math/CollisionOutputParameter.h"

class CWalkHitInfo : public Math::CollisionOutputParameter
{
  public:
    CWalkHitInfo();

    // The constructor clears both words. RaycastAllSegmentWalk sets both to 1 on a hit.
    // The callers at 0x006A5F11 and 0x0073EEFF use the return value only.
    int unk40; // +0x40, stores at 0x006A442E and 0x006853CB
    int unk44; // +0x44, stores at 0x006A4431 and 0x006853CE
};
