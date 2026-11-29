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
    virtual void Decide(Layout *param1, int param2, Chunk *param3, int *out);
    static float __stdcall DistanceXY(const float *pos, CCameraFixedPolicy *self);
    void AddThreshold(int value, float distance);
    ECBase::ECDynArray<Threshold> thresholds;
};
