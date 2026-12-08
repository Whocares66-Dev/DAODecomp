#include "PCH/WorldPCH.h"
#include "ILayoutPolicy.h"
#include "CFixedPolicy.h"
#include "CCameraFixedPolicy.h"
#include "EC/ChunkViewer.h"
#include "EC/IndoorStreamPolicy.h"
#include <math.h>

// File-scope math constants in .rdata (0x00AFFE44..0x00AFFE4F) immediately preceding ILayoutPolicy's vftable.
// External linkage keeps the non-COMDAT .rdata block intact as in DAOrigins.exe.
extern const float kLayoutPolicyEpsilon = 0.000001f; // 0x00AFFE44
extern const float kLayoutPolicyZero = 0.0f;         // 0x00AFFE48
extern const float kLayoutPolicyPi = 3.1415927f;     // 0x00AFFE4C

static __forceinline CFixedPolicy *CreateFixedPolicy(int value)
{
    CFixedPolicy *policy = new CFixedPolicy;
    if (policy)
        policy->fixedState = value;
    return policy;
}

// From src/World/0x005CB850_CFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB850
void CFixedPolicy::Decide(EC::ChunkManager *layout, EC::ChunkViewer *viewer, IRoomLayout *chunk, int *outState)
{
    *outState = fixedState;
}

// From src/Camera/0x005CB860_CCameraFixedPolicy_Decide.cpp
// FUNCTION: 0x005CB860
void CCameraFixedPolicy::Decide(EC::ChunkManager *param1, EC::ChunkViewer *param2, IRoomLayout *param3, int *out)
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
    float dist = reinterpret_cast<CCameraFixedPolicy *>(param1)->DistanceXY(&q, param3);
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

// FUNCTION: 0x005CB950 ECBase::ECDynArray<CCameraFixedPolicy::Threshold>::ECDynArray
template ECBase::ECDynArray<CCameraFixedPolicy::Threshold>::ECDynArray(unsigned int);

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

// From src/World/0x005CBA70_ILayoutPolicy_Create.cpp
// FUNCTION: 0x005CBA70
ILayoutPolicy *__cdecl ILayoutPolicy::Create(int kind, ...)
{
    CCameraFixedPolicy *camera = NULL;
    ILayoutPolicy *result = NULL;
    va_list ap;
    va_start(ap, kind);
    switch (kind)
    {
    case 5:
        result = CreateFixedPolicy(7);
        break;
    case 0:
        result = CreateFixedPolicy(va_arg(ap, int));
        break;
    case 2: {
        int count = va_arg(ap, int);
        if (count)
        {
            camera = new CCameraFixedPolicy;
            do
            {
                int value = va_arg(ap, int);
                --count;
                float distance = (float)va_arg(ap, double);
                camera->AddThreshold(value, distance);
            } while (count);
            result = camera;
        }
        break;
    }
    case 4: {
        float nearD = (float)va_arg(ap, double);
        float farD = (float)va_arg(ap, double);
        result = new EC::IndoorStreamPolicy(nearD, farD);
        break;
    }
    }
    va_end(ap);
    return result;
}
