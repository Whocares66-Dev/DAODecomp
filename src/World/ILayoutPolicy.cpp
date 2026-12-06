#include "PCH/WorldPCH.h"
#include "ILayoutPolicy.h"
#include "CFixedPolicy.h"
#include "CCameraFixedPolicy.h"
#include "EC/IndoorStreamPolicy.h"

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

// From src/World/0x005CBA70_ILayoutPolicy_Create.cpp
// FUNCTION: 0x005CBA70
void *__cdecl ILayoutPolicy::Create(int kind, ...)
{
    CCameraFixedPolicy *camera = NULL;
    void *result = NULL;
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
