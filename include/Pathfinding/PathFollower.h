#pragma once
#include "ECBase/ECDynArray.h"
namespace Pathfinding
{
class PathFollower
{
  public:
    void Reset();
    ~PathFollower();
    PathFollower();
    int unk0;
    int unk4;
    float moverRadius;
    float unkC;
    int fineExpansions;
    ECBase::ECDynArray<float> list14;
    ECBase::ECDynArray<void *> list24;
};
} // namespace Pathfinding
