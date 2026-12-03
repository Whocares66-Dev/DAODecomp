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
    int currentNode;
    int targetNode;
    float moverRadius;
    float elapsedTime;
    int fineExpansions;
    ECBase::ECDynArray<float> list14;
    ECBase::ECDynArray<void *> list24;
};
} // namespace Pathfinding
