#pragma once
#include <xmmintrin.h>

#include "Math/AABB.h"
#include <vector>
struct unk_8byte
{
    int value;
    float distance;
};
class CCameraFixedPolicy;
#include "ILayoutPolicy.h"
class CCameraFixedPolicy : public ILayoutPolicy
{
  public:
    CCameraFixedPolicy();
    virtual ~CCameraFixedPolicy()
    {
    }
    virtual void Decide(Layout *param1, int param2, Chunk *param3, int *out);
    static float __stdcall DistanceXY(const float *pos, CCameraFixedPolicy *self);
    void AddThreshold(int value, float distance);
    std::vector<unk_8byte> thresholds;
};
