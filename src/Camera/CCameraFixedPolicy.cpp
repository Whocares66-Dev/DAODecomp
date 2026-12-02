#include "CCameraFixedPolicy.h"

#include <math.h>

__declspec(align(16)) struct AlignedPoint
{
    float v[4];
};

// From src/Camera/0x005C8480_CCameraFixedPolicy_DistanceXY.cpp
// FUNCTION: 0x005C8480
float __stdcall CCameraFixedPolicy::DistanceXY(const float *pos, CCameraFixedPolicy *self)
{
    AlignedPoint p;
    p.v[0] = pos[0];
    p.v[1] = pos[1];
    p.v[2] = 0.0f;
    float squared = reinterpret_cast<Math::AABB *>(reinterpret_cast<char *>(self) + 0x120)
                        ->DistanceSquared((const Math::Vector4f *)p.v);
    double d = sqrt(squared);
    float r = (float)d;
    return r;
}

// From src/Camera/0x005CB860_CCameraFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB860
void CCameraFixedPolicy::Decide(Layout *param1, int param2, Chunk *param3, int *out)
{
    unsigned count = thresholds.size();
    const Threshold *p = thresholds.GetData();
    if (count == 0)
    {
        *out = count;
        return;
    }
    AlignedPoint q;
    q.v[0] = 0.0f;
    q.v[1] = 0.0f;
    q.v[2] = 0.0f;
    if (param2 != 0)
    {
        *(__m128 *)&q = *(const __m128 *)((const char *)param2 + 0x10);
    }
    float dist = (reinterpret_cast<float(__thiscall *)(CCameraFixedPolicy *, const float *, CCameraFixedPolicy *)>(
        &CCameraFixedPolicy::DistanceXY))((CCameraFixedPolicy *)param1, q.v, (CCameraFixedPolicy *)param3);
    unsigned idx = 0;
    while (idx < count)
    {
        if (dist <= p[idx].distance)
        {
            if (idx > 0)
            {
                *out = p[idx - 1].value;
            }
            else
            {
                *out = p[idx].value;
            }
            return;
        }
        ++idx;
    }
    *out = p[count - 1].value;
}

// From src/Camera/0x005CB9B0_CCameraFixedPolicy_CCameraFixedPolicy.cpp
#pragma inline_depth(0)
// FUNCTION: 0x005CB9B0
CCameraFixedPolicy::CCameraFixedPolicy() : ILayoutPolicy(2), thresholds(0)
{
}

#pragma inline_depth()
// From src/Camera/0x005CBA40_CCameraFixedPolicy_AddThreshold.cpp
// FUNCTION: 0x005CBA40
void CCameraFixedPolicy::AddThreshold(int value, float distance)
{
    Threshold t;
    t.distance = distance;
    t.value = value;
    thresholds.push_back(t);
}

// FUNCTION: 0x005CB950 ECBase::ECDynArray<CCameraFixedPolicy::Threshold>::ECDynArray
template ECBase::ECDynArray<CCameraFixedPolicy::Threshold>::ECDynArray(unsigned int);
