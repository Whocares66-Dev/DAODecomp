// The original translation unit of the object 0x00837C00..0x00837D40 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

void *__cdecl FromNxControllerShapeHit(void *out, const NxControllerShapeHit *hit);

} // namespace Physics

class NxControllerHitTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void *hit);
};

namespace Physics
{
unsigned long long __cdecl FromNxControllersHit(const NxControllersHit *hit);

}

#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"

namespace Physics
{
struct Vec3
{
    float x, y, z;
};

struct FilterData
{
    unsigned int a, b, c, d;
};

float *__cdecl ToNxVec3(float *dst, const float *src);

double *ToNxExtendedVec3(double *out, const float *in);

float *ToNxVec3FromDoubles(float *dst, const double *src);

} // namespace Physics

struct DebugPosBuf
{
    int d0, d1, d2, d3, d4, d5;
};

namespace Physics
{
class IActorHandle;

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
    FromNxControllerShapeHit(out, &hit);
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
    unsigned long long hit = FromNxControllersHit(&param_1);
    int action = ((NxControllerHitTarget *)unk4)->vf08(&hit);
    return (NxControllerAction)ToNxControllerAction(&action);
}

// From
// src/Physics/0x00837CC0_Physics_PhysicsControllerCapsule_GetMemoryFootprint.cpp
// FUNCTION: 0x00837CC0
void Physics::PhysicsControllerCapsule::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x14;
}

// From src/Physics/0x00837CE0_Physics_PhysicsControllerCapsule_QueueRelease.cpp
// FUNCTION: 0x00837CE0
void Physics::PhysicsControllerCapsule::QueueRelease()
{
    scene->QueueControllerRelease(this);
    collidingDown = 0;
    collidingSides = 0;
    collidingUp = 0;
}

// From src/Physics/0x00837D00_Physics_PhysicsControllerCapsule_SetCollision.cpp
// FUNCTION: 0x00837D00
void Physics::PhysicsControllerCapsule::SetCollision(unsigned char enabled)
{
    collisionEnabled = enabled;
    shape->SetCollision(enabled);
}

// From src/Physics/0x00837D20_Physics_PhysicsControllerCapsule_GetCollision.cpp
// FUNCTION: 0x00837D20
bool Physics::PhysicsControllerCapsule::GetCollision(int a0)
{
    return isCollisionEnabled;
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

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
void Physics::PhysicsControllerCapsule::vf08()
{
}

Physics::PhysicsControllerCapsule::~PhysicsControllerCapsule()
{
}
