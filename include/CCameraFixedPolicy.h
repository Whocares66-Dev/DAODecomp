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
    virtual void Decide(EC::ChunkManager *param1, EC::ChunkViewer *param2, IRoomLayout *param3, int *out);
    // 0x005C8480: ignores this; CCameraFixedPolicy::Decide passes param1 (ChunkManager*) in ecx.
    float DistanceXY(const Math::Vector4f *pos, IRoomLayout *chunk);
    void AddThreshold(int value, float distance);
    ECBase::ECDynArray<Threshold> thresholds;
};
