#include "Physics/PhysicsControllerHitReport.h"
#include <xmmintrin.h>
#include <NxPhysics.h>
#include <NxController.h>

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

class NxControllerHitTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void *hit);
};

// From src/Physics/0x00837970_Physics_FromNxControllerShapeHit.cpp
#ifndef WIN32
#define WIN32
#endif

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
float *__cdecl ToNxVec3FromDoubles(float *dst, const double *src);
NxVec3 __cdecl ToNxVec3(const float *src);
void *__cdecl FromNxControllerShapeHit(void *out, const NxControllerShapeHit *hit);
} // namespace Physics

// FUNCTION: 0x00837970
void *__cdecl Physics::FromNxControllerShapeHit(void *outRaw, const NxControllerShapeHit *hit)
{
    MyHitOut *out = static_cast<MyHitOut *>(outRaw);
    unsigned int *__restrict puVar5 = (unsigned int *)hit->controller->getUserData();
    out->worldPos.Zero();
    out->worldNormal.Zero();
    out->dir.Zero();
    out->id = *puVar5;
    MyNxVec3 tmp;
    out->worldPos = *reinterpret_cast<MyNxVec3 *(__cdecl *)(MyNxVec3 *, const double *)>(&ToNxVec3FromDoubles)(
        &tmp, (const double *)&hit->worldPos);
    out->worldNormal = *reinterpret_cast<MyNxVec3 *(__cdecl *)(MyNxVec3 *, const float *)>(&ToNxVec3)(
        &tmp, (const float *)&hit->worldNormal);
    out->dir =
        *reinterpret_cast<MyNxVec3 *(__cdecl *)(MyNxVec3 *, const float *)>(&ToNxVec3)(&tmp, (const float *)&hit->dir);
    out->length = hit->length;
    return out;
}
