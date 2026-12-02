#include "Physics/PhysicsControllerHitReport.h"

class NxControllerShapeHitAction
{
  public:
    virtual void vf0();
    virtual int onShapeHit(void *hit);
};

namespace Physics
{
int __cdecl ToNxControllerAction(int *action);
}

namespace Physics
{
void *__cdecl FromNxControllerShapeHit(void *out, void *hit);
}

class NxControllerHitTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void *hit);
};

namespace Physics
{
unsigned long long __cdecl FromNxControllersHit(void *hit);
}

// From src/Physics/0x00837970_Physics_FromNxControllerShapeHit.cpp
#include <xmmintrin.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <NxController.h>

struct __declspec(align(16)) MyNxVec3
{
    float x, y, z, w;
    void Zero()
    {
        x = 0.0f;
        y = 0.0f;
        z = 0.0f;
    }
    MyNxVec3 &operator=(const MyNxVec3 &o)
    {
        *(__m128 *)this = *(__m128 *)&o;
        return *this;
    }
};

struct MyHitOut
{
    unsigned int id;
    int pad4[3];
    MyNxVec3 worldPos;
    MyNxVec3 worldNormal;
    MyNxVec3 dir;
    float length;
};

namespace Physics
{
MyNxVec3 __cdecl ToNxVec3FromDoubles(const double *src);
MyNxVec3 __cdecl ToNxVec3(const float *src);
MyHitOut *__cdecl FromNxControllerShapeHit(MyHitOut *out, const NxControllerShapeHit *hit);
} // namespace Physics

// FUNCTION: 0x00837970
MyHitOut *__cdecl Physics::FromNxControllerShapeHit(MyHitOut *out, const NxControllerShapeHit *hit)
{
    unsigned int *__restrict puVar5 = (unsigned int *)hit->controller->getUserData();
    out->worldPos.Zero();
    out->worldNormal.Zero();
    out->dir.Zero();
    out->id = *puVar5;
    out->worldPos = ToNxVec3FromDoubles((const double *)&hit->worldPos);
    out->worldNormal = ToNxVec3((const float *)&hit->worldNormal);
    out->dir = ToNxVec3((const float *)&hit->dir);
    out->length = hit->length;
    return out;
}
