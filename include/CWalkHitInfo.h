#pragma once
#include "Math/CollisionOutputParameter.h"

class CWalkHitInfo : public Math::CollisionOutputParameter
{
  public:
    CWalkHitInfo();
    int hitFlag;
    int surfaceFlag;
};
