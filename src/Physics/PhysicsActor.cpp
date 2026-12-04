// The original translation unit of the object 0x0081CCE0..0x0081CDE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#ifndef WIN32
#define WIN32
#endif
#include "Physics/MaterialPrototype.h"
#include <stddef.h>

namespace
{
typedef Physics::MaterialPrototype StdLayoutClass0;

typedef char StdOffset0_dynamicFriction[offsetof(StdLayoutClass0, dynamicFriction) == 0x0 ? 1 : -1];

typedef char StdOffset0_staticFriction[offsetof(StdLayoutClass0, staticFriction) == 0x4 ? 1 : -1];

typedef char StdOffset0_restitution[offsetof(StdLayoutClass0, restitution) == 0x8 ? 1 : -1];

typedef char StdOffset0_dynamicFrictionV[offsetof(StdLayoutClass0, dynamicFrictionV) == 0xC ? 1 : -1];

typedef char StdOffset0_staticFrictionV[offsetof(StdLayoutClass0, staticFrictionV) == 0x10 ? 1 : -1];

typedef char StdOffset0_pad_0014[offsetof(StdLayoutClass0, pad_0014) == 0x14 ? 1 : -1];

typedef char StdOffset0_anisotropyDirection[offsetof(StdLayoutClass0, anisotropyDirection) == 0x20 ? 1 : -1];

typedef char StdOffset0_unk2C[offsetof(StdLayoutClass0, unk2C) == 0x2C ? 1 : -1];

typedef char StdOffset0_materialFlags[offsetof(StdLayoutClass0, materialFlags) == 0x30 ? 1 : -1];

typedef char StdOffset0_frictionCombineMode[offsetof(StdLayoutClass0, frictionCombineMode) == 0x34 ? 1 : -1];

typedef char StdOffset0_restitutionCombineMode[offsetof(StdLayoutClass0, restitutionCombineMode) == 0x38 ? 1 : -1];

typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x3C ? 1 : -1];

} // namespace

#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatableNode.h"
#include "Physics/PhysicsObject.h"
#include "Physics/PhysicsScene.h"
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

unsigned int s_randomSeed; // 0x00C398A0

} // namespace Physics

// From src/Physics/0x0081CCE0_Physics_MaterialPrototype_IsAnisotropic.cpp
// FUNCTION: 0x0081CCE0
int Physics::MaterialPrototype::IsAnisotropic()
{
    return materialFlags & 1;
}

// From src/Physics/0x0081CCF0_Physics_MaterialPrototype_MaterialPrototype.cpp
// FUNCTION: 0x0081CCF0
Physics::MaterialPrototype::MaterialPrototype()
    : dynamicFriction(0.0f), staticFriction(0.0f), restitution(0.0f), dynamicFrictionV(0.0f), staticFrictionV(0.0f),
      anisotropyDirection(1.0f, 0.0f, 0.0f), restitutionCombineMode(InitInts())
{
    name.Assign(L"BADNAME");
}

// FUNCTION: 0x0081CD70
void Physics::PhysicsActor::ReleaseOwner()
{
    if (node != 0)
    {
        node->ClearPhysicsActor();
        node = 0;
    }
}

// FUNCTION: 0x0081CD90
void Physics::PhysicsActor::RemoveFromScene()
{
    if (object != 0)
    {
        object->RemoveActor(this);
        object = 0;
    }
}

// FUNCTION: 0x0081CDB0
Physics::ISimulatable *Physics::PhysicsActor::GetOwnerSimulatable()
{
    if (!unk20 && node != 0)
    {
        return node->GetOwnerSimulatable();
    }
    return 0;
}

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

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
bool Physics::PhysicsActor::ReturnsFalse()
{
    return false;
}

void *Physics::PhysicsActor::GetUnk1C()
{
    return node;
}

void Physics::PhysicsActor::SetUnk1C(void *value)
{
    node = static_cast<ISimulatableNode *>(value);
}

int Physics::PhysicsActor::GetUnk48()
{
    return unk48;
}

int Physics::PhysicsActor::Slot32()
{
    return unk44;
}

ECBase::ECString *Physics::PhysicsActor::GetName()
{
    return &name;
}

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
