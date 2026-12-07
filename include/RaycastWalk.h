#pragma once
#include <xmmintrin.h>
#include "Math/Vector3Decl.h"
#include "EventListener.h"

namespace Physics
{
class ISimulatable;
}

// Helper types of the area raycast and line-of-sight walks (CCArea, ScriptCommand).
class __declspec(align(16)) SegPoint : public Vector3
{
  public:
    float w;
    __forceinline SegPoint()
    {
    }
    __forceinline SegPoint(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

struct Pos3
{
    float x, y, z;
};

struct HitInfo
{
    int pad0;
    unsigned flags; // +4
    Pos3 pos;       // +8
    Pos3 normal;    // +0x14
    int collisionMask;
    Physics::ISimulatable *ownerSimulatable; // +0x24
    int pad28[6];
    int hitFlag;
    int surfaceFlag;
};

__declspec(align(16)) struct LosVec4
{
    float x, y, z, w;
    __forceinline LosVec4 operator-(const LosVec4 &o) const
    {
        LosVec4 r;
        *(__m128 *)&r.x = _mm_sub_ps(*(__m128 *)&x, *(__m128 *)&o.x);
        return r;
    }
};

class EventListenerEntry : public EventListener
{
};
