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

// From src/Physics/0x00837C00_Physics_PhysicsControllerHitReport_onShapeHit.cpp
// FUNCTION: 0x00837C00
NxControllerAction Physics::PhysicsControllerHitReport::onShapeHit(const NxControllerShapeHit &hit)
{
    int action;
    __declspec(align(16)) int out[20];
    if (unk4 == 0)
    {
        return NX_ACTION_NONE;
    }
    FromNxControllerShapeHit(out, (void *)&hit);
    action = unk4->onShapeHit(out);
    return (NxControllerAction)ToNxControllerAction(&action);
}

// From
// src/Physics/0x00837C60_Physics_PhysicsControllerHitReport_onControllerHit.cpp
// FUNCTION: 0x00837C60
NxControllerAction Physics::PhysicsControllerHitReport::onControllerHit(const NxControllersHit &param_1)
{
    if (unk4 == 0)
    {
        return NX_ACTION_NONE;
    }
    unsigned long long hit = FromNxControllersHit((void *)&param_1);
    int action = ((NxControllerHitTarget *)unk4)->vf08(&hit);
    return (NxControllerAction)ToNxControllerAction(&action);
}

// From
// src/Physics/0x00837D30_Physics_PhysicsControllerHitReport_PhysicsControllerHitReport.cpp
// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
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
