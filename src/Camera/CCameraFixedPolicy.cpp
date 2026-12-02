#include "CCameraFixedPolicy.h"
#include "EC/ChunkViewer.h"
#include "EC/IndoorStreamPolicy.h"

#include <math.h>

// From src/Camera/0x005C8480_CCameraFixedPolicy_DistanceXY.cpp
// FUNCTION: 0x005C8480
float Layout::DistanceXY(const Math::Vector4f *pos, Chunk *chunk)
{
    Math::Vector4f p;
    p.x = pos->x;
    p.y = pos->y;
    p.z = 0.0f;
    float squared = chunk->box120.DistanceSquared(&p);
    double d = sqrt(squared);
    float r = (float)d;
    return r;
}

// From src/Camera/0x005CB860_CCameraFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB860
void CCameraFixedPolicy::Decide(Layout *param1, EC::ChunkViewer *param2, Chunk *param3, int *out)
{
    unsigned count = thresholds.size();
    const Threshold *p = thresholds.GetData();
    if (count == 0)
    {
        *out = count;
        return;
    }
    Math::Vector4f q;
    q.x = 0.0f;
    q.y = 0.0f;
    q.z = 0.0f;
    if (param2 != 0)
    {
        q.v = param2->position.v;
    }
    float dist = param1->DistanceXY(&q, param3);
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
