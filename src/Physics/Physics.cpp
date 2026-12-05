// The original translation unit of the object 0x0081CE60..0x0081DAA0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias(                                                                                                 \
    "NxMat34.h",                                                                                                       \
    "C:/toolchains/physx281/PFiles/NVIDIA Corporation/NVIDIA PhysX SDK/v2.8.1/SDKs/Foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "Physics/ShapePrototype.h"
#include "Physics/MeshShapePrototype.h"
#include "Physics/JointPrototype.h"
#include "Physics/BoxShapePrototype.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/SphereShapePrototype.h"
#include "Physics/Joint.h"
#include "Physics/PhysicsCloth.h"
#include <string.h>
#include <math.h>
#include "Physics/PhysicsManager.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "GeodesicSphere.h"
#include "ECBase/ECDynArrayOps.h"

namespace Physics
{
void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);

NxVec3 ToNxVec3(const float *v);

int ToNxEnum(int *mode);

NxMat34 __cdecl ToNxMat34(const float *);

} // namespace Physics

template __declspec(noinline) void std::vector<NxShape *>::push_back(NxShape *const &value);

template __declspec(noinline) void std::vector<NxShape *>::resize(size_type count);

namespace Physics
{
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);

float __cdecl GetShapeVolume(NxShape *shape);

unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

void *__cdecl GetShapeOwner(NxShape *shape);

void __cdecl SetShapeVolume(NxShape *shape, float volume);

void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);

void __cdecl SetShapeOwner(NxShape *shape, void *owner);

void __cdecl SetActorRoomId(NxActor *actor, int roomId);

void __cdecl DestroyActorUserRecord(NxActor *actor);

void __cdecl DestroyShapeUserRecord(NxShape *shape);

void *__cdecl ToNxQuat(void *out, void *in); // 0x00837A00

extern unsigned int s_randomSeed; // 0x00C398A0

} // namespace Physics

float RandomUnitFloat();

template <class V> __forceinline Math::Vector4f Scale(const V &v, float k)
{
    Math::Vector4f r;
    r.x = v.x * k;
    r.y = v.y * k;
    r.z = v.z * k;
    return r;
}

template <class V> __forceinline void ScaleInto(Math::Vector4f &r, const V &v, float k)
{
    r.x = v.x * k;
    r.y = v.y * k;
    r.z = v.z * k;
}

namespace Physics
{
GeodesicSphere *GetGeodesicSphere();

}

struct __declspec(align(16)) AlignedNxVec3
{
    NxVec3 v;
};

static __forceinline NxVec3 FromNxV(const NxVec3 &v)
{
    return Physics::ToNxVec3(&v.x);
}

// FUNCTION: 0x0081CE60
float *Physics::PhysicsActor::GetRandomPointInShape(float *out, NxShape *shape)
{
    if (!shape)
    {
        const Vector3f &z = Vector3f::Zero();
        out[0] = z.x;
        out[1] = z.y;
        out[2] = z.z;
        return out;
    }
    if (shape->isBox())
    {
        NxBoxShape *p = shape->isBox();
        AlignedNxVec3 lo = {FromNxV(p->getGlobalPosition())};
        AlignedNxVec3 hi = {FromNxV(p->getDimensions())};
        unsigned int s1 = s_randomSeed * 0x343fd + 0x269ec3, s2 = s1 * 0x343fd + 0x269ec3, s3 = s2 * 0x343fd + 0x269ec3;
        s_randomSeed = s3;
        int x = (s3 >> 16) & 0x7fff, y = (s2 >> 16) & 0x7fff, z = (s1 >> 16) & 0x7fff;
        out[0] = (float)(x * 6.103701889514923e-05 - 1.0) * hi.v.x + lo.v.x;
        out[1] = (float)(y * 6.103701889514923e-05 - 1.0) * hi.v.y + lo.v.y;
        out[2] = (float)((float)z * 6.103701889514923e-05 - 1.0) * hi.v.z + lo.v.z;
        return out;
    }
    if (shape->isCapsule())
    {
        NxCapsule cap;
        shape->isCapsule()->getWorldCapsule(cap);
        AlignedNxVec3 lo = {FromNxV(cap.p0)};
        AlignedNxVec3 hi = {FromNxV(cap.p1)};
        float a = RandomUnitFloat();
        float b = RandomUnitFloat() * cap.radius;
        float c = 1.0f - a;
        Math::Vector4f v40;
        ScaleInto(v40, hi.v, c);
        Math::Vector4f v50 = Scale(lo.v, a);
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        Math::Vector4f v30 = Scale(*v, b);
        *(__m128 *)out = _mm_add_ps(_mm_add_ps(*(__m128 *)&v50, *(__m128 *)&v40), *(__m128 *)&v30);
        return out;
    }
    if (shape->isSphere())
    {
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        NxVec3 center = FromNxV(sphere.center);
        float radius = sphere.radius;
        float a = RandomUnitFloat();
        const Vector3 *v = (const Vector3 *)GetGeodesicSphere()->GetRandomVertex();
        float t = a * radius;
        Math::Vector4f vec;
        ScaleInto(vec, *v, t);
        *(__m128 *)out = _mm_add_ps(*(__m128 *)&center, *(__m128 *)&vec);
        return out;
    }
    const Vector3f &z = Vector3f::Zero();
    out[0] = z.x;
    out[1] = z.y;
    out[2] = z.z;
    return out;
}

// The scale taken by value (Vector3f::operator* takes a reference; the two order their loads differently).
static __forceinline Vector3f Scaled(const Vector3f &v, float s)
{
    return Vector3f(v.x * s, v.y * s, v.z * s);
}

static __forceinline float Length(const Vector3f &v)
{
    return sqrt(v.y * v.y + v.x * v.x + v.z * v.z);
}

static __forceinline int Random15()
{
    Physics::s_randomSeed = Physics::s_randomSeed * 0x343fd + 0x269ec3;
    return (Physics::s_randomSeed >> 16) & 0x7fff;
}

static __forceinline float RandomUnit()
{
    return (float)Random15() * 3.0518509447574615e-05;
}

// A box face's outward normal along one of its axes.
static __forceinline Vector3f Normal(const Vector3f &axis)
{
    return Vector3f(Vector3::Normalized(axis).simd);
}

static __forceinline Vector3f NegatedNormal(const Vector3f &axis)
{
    return -Vector3::Normalized(axis);
}

// FUNCTION: 0x0081D190
void Physics::PhysicsActor::GetRandomPointAndNormalInShape(NxShape *shape, Vector3f *outPoint, Vector3f *outNormal)
{
    if (!shape)
    {
        outPoint->simd = Vector3f::Zero().simd;
        outNormal->simd = Vector3f::UnitZ().simd;
    }
    if (shape->isBox())
    {
        NxBoxShape *box = shape->isBox();
        AlignedNxVec3 center = {ToNxVec3(box->getGlobalPosition().get())};
        AlignedNxVec3 extent = {ToNxVec3(box->getDimensions().get())};
        AlignedNxVec3 axisX = {FromNxV(box->getGlobalOrientation().getColumn(0))};
        AlignedNxVec3 axisY = {FromNxV(box->getGlobalOrientation().getColumn(1))};
        AlignedNxVec3 axisZ = {FromNxV(box->getGlobalOrientation().getColumn(2))};
        unsigned int side = Random15();
        float u = (float)(Random15() * 6.103701889514923e-05 - 1.0);
        float v = (float)((float)Random15() * 6.103701889514923e-05 - 1.0);
        switch (side % 6)
        {
        case 0:
            outPoint->x = center.v.x - extent.v.x;
            outPoint->y = extent.v.y * u + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisX);
            return;
        case 1:
            outPoint->x = extent.v.x + center.v.x;
            outPoint->y = extent.v.y * u + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisX);
            return;
        case 2:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = center.v.y - extent.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisY);
            return;
        case 3:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y + center.v.y;
            outPoint->z = extent.v.z * v + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisY);
            return;
        case 4:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y * v + center.v.y;
            outPoint->z = center.v.z - extent.v.z;
            *outNormal = NegatedNormal(*(const Vector3f *)&axisZ);
            return;
        case 5:
            outPoint->x = extent.v.x * u + center.v.x;
            outPoint->y = extent.v.y * v + center.v.y;
            outPoint->z = extent.v.z + center.v.z;
            *outNormal = Normal(*(const Vector3f *)&axisZ);
            return;
        }
    }
    else if (shape->isCapsule())
    {
        NxCapsule capsule;
        shape->isCapsule()->getWorldCapsule(capsule);
        AlignedNxVec3 p0 = {FromNxV(capsule.p0)};
        AlignedNxVec3 p1 = {FromNxV(capsule.p1)};
        float capsuleRadius = capsule.radius;
        float segmentLength = Length(*(const Vector3f *)&p1 - *(const Vector3f *)&p0);
        float t = RandomUnit();
        float radius = RandomUnit() * capsule.radius;
        Vector3f point = Scaled(*static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()), radius) +
                         (*(const Vector3f *)&p0 * t + Scaled(*(const Vector3f *)&p1, 1.0f - t));
        Vector3f normal;
        if (segmentLength > 0.0f)
        {
            float projection = ((point.x - p0.v.x) * (p1.v.x - p0.v.x) + (point.y - p0.v.y) * (p1.v.y - p0.v.y) +
                                (point.z - p0.v.z) * (p1.v.z - p0.v.z)) /
                               (segmentLength * segmentLength);
            // min(1.0f, max(projection, 0.0f)) as the macros expand: the max is evaluated twice
            projection =
                1.0f < (projection > 0.0f ? projection : 0.0f) ? 1.0f : (projection > 0.0f ? projection : 0.0f);
            Vector3f nearest(p0.v.x + (p1.v.x - p0.v.x) * projection, p0.v.y + (p1.v.y - p0.v.y) * projection,
                             p0.v.z + (p1.v.z - p0.v.z) * projection);
            Vector3f offset = point - nearest;
            normal = Vector3::Normalized(point - nearest);
            if (Length(offset) < capsuleRadius)
                point = normal * capsuleRadius + nearest;
        }
        else
        {
            normal = Vector3::Normalized(point - *(const Vector3f *)&p0);
        }
        *outPoint = point;
        *outNormal = normal;
    }
    else if (shape->isSphere())
    {
        NxSphere sphere;
        shape->isSphere()->getWorldSphere(sphere);
        AlignedNxVec3 center = {FromNxV(sphere.center)};
        float radius = sphere.radius;
        Vector3f point = *(const Vector3f *)&center +
                         (*static_cast<const Vector3f *>(GetGeodesicSphere()->GetRandomVertex()) * radius);
        *outPoint = point;
        *outNormal = Vector3::Normalized(point - *(const Vector3f *)&center);
    }
    else
    {
        outPoint->simd = Vector3f::Zero().simd;
        outNormal->simd = Vector3f::UnitZ().simd;
    }
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
