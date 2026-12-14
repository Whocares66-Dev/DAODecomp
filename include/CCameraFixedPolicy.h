#pragma once
#include <xmmintrin.h>

#include "Math/AABB.h"
#include "ECBase/ECDynArray.h"
#include "ILayoutPolicy.h"
class CCameraFixedPolicy : public ILayoutPolicy
{
  public:
    struct Threshold
    {
        int value;
        float distance;
    };

    CCameraFixedPolicy();
    virtual ~CCameraFixedPolicy()
    {
    }
    virtual void Decide(EC::ChunkManager *layout, EC::ChunkViewer *viewer, IRoomLayout *chunk, int *outState);
    void AddThreshold(int value, float distance);
    ECBase::ECDynArray<Threshold> thresholds;
};
