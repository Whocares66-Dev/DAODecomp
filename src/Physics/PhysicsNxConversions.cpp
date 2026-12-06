// The original translation unit of the object 0x00837640..0x00837C00 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Physics' free functions: the PhysX conversions and the actor / shape
// user-record accessors, in ascending exe address order.
#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <new>
#include "Physics/BoxShapePrototype.h"
#include "Physics/RigidBodyPrototype.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/CapsuleShapePrototype.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/ShapeUserRecord.h"
#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatable.h"
#include "Physics/Contact.h"
#include "GraphicsStructures/Object.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include "Math/Matrix4x4f.h"
#include "Math/VectorUA4f.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"
#include "Physics/MaterialPrototype.h"
#include "SmartData/Attribute.h"
#include "GeodesicSphere.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/MeshFootprint.h"
#include "Console/Console.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/ShapePrototype.h"
#include "Physics/JointPrototype.h"

// The records are built in place without an unwind entry (no matching placement
// delete): the exe's setters call the constructor on operator new's result with
// no exception frame.
inline void *__cdecl operator new(size_t, Physics::ActorUserRecord *where) throw()
{
    return where;
}

inline void *__cdecl operator new(size_t, Physics::ShapeUserRecord *where) throw()
{
    return where;
}

namespace Physics
{
class PhysicsObject;

GeodesicSphere *GetGeodesicSphere();

void __stdcall CopyJointLimitSoftDesc(float *dest, float *src);

void __stdcall CopyJointSpringDesc(float *dest, float *src);

RigidBodyPrototype *__cdecl MakeBoxBodyPrototype(const Vector3f *shapeArg, const Vector3f *position,
                                                 const Math::VectorUA4f *rotation);

RigidBodyPrototype *MakeCapsuleBody(float radius, float height, float *pos, const Math::VectorUA4f &orientation);

void *__cdecl GetControllerUser(NxActor *actor);

PhysicsActor *__cdecl GetActorOwner(NxActor *actor);

int __cdecl GetActorSoundMaterial(NxActor *actor);

int __cdecl GetActorRoomId(NxActor *actor);

void __cdecl SetActorObjectId(NxActor *actor, int objectId);

void __cdecl SetActorOwner(NxActor *actor, void *owner);

void __cdecl SetActorSoundMaterial(NxActor *actor, int soundMaterial);

void __cdecl SetActorRoomId(NxActor *actor, int roomId);

float __cdecl GetShapeVolume(NxShape *shape);

unsigned char __cdecl GetShapeAllowEmitterSpawn(NxShape *shape);

void *__cdecl GetShapeOwner(NxShape *shape);

void __cdecl SetShapeVolume(NxShape *shape, float volume);

void __cdecl SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow);

void __cdecl SetShapeOwner(NxShape *shape, void *owner);

void __cdecl DestroyActorUserRecord(NxActor *actor);

void __cdecl DestroyShapeUserRecord(NxShape *shape);

unsigned int __cdecl GetActorObjectId(NxActor *actor);

// the table in ecx (a thiscall caller's this), edx unused, the key on the stack
void __fastcall EraseAndDeleteMaterialRecord(ECBase::ECHashMap<unsigned int, MaterialPrototype *> *table,
                                             const unsigned int *unused, const unsigned int &key);

// the shape slot in ecx (a thiscall caller's this), the margin on the stack
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);

int __cdecl ToNxJointProjectionMode(int *mode);

int __cdecl ToNxD6JointMotion(int *motion);

int ToNxEnum(int *p);

int __cdecl ToNxPlatform(int *platform);

NxHeightFieldAxis __cdecl ToNxControllerUpAxis(int *axis);

int __cdecl ToNxControllerAction(int *action);

unsigned int __cdecl FromNxTriggerFlags(unsigned int *flags);

unsigned long long __cdecl FromNxControllersHit(const NxControllersHit *hit);

NxJointLimitDesc __cdecl ToNxJointLimitDesc(const float *in);

NxJointDriveDesc __cdecl ToNxJointDriveDesc(const void *in);

NxJointLimitSoftDesc __cdecl ToNxJointLimitSoftDesc(const void *in);

NxMotorDesc __cdecl ToNxMotorDesc(const float *in);

NxMeshData __cdecl CopyNamedDesc(const void *src);

void *__cdecl ToNxQuat(void *out, void *in);

NxVec3 __cdecl ToNxVec3(const float *v);

double *__cdecl ToNxExtendedVec3(double *out, const float *in);

float *__cdecl ToNxVec3FromDoubles(float *out, const double *src);

float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);

NxMat34 __cdecl ToNxMat34(const float *src);

void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);

} // namespace Physics

template __declspec(noinline) void std::vector<Physics::RigidBodyPrototype *>::resize(unsigned);

#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include "Physics/PhysicsControllerHitReport.h"

class NxControllerShapeHitAction
{
  public:
    virtual void vf0();
    virtual int onShapeHit(void *hit);
};

class NxControllerHitTarget
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual int vf08(void *hit);
};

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

static __forceinline const MyNxVec3 &AsMyVec(const NxVec3 &v)
{
    return *(const MyNxVec3 *)&v;
}

#include "EC/WDObject.h"
#include "ECBase/ECString.h"
#include "EC/GameObjectProxy.h"

namespace EC
{
void Reg(WDObject *);

class TypedObject
{
  public:
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0C();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1C();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2C();
    virtual void v30();
    virtual void v34();
    virtual void v38();
    virtual void v3C();
    virtual void v40();
    virtual void v44();
    virtual void v48();
    virtual void v4C();
    virtual void v50();
    virtual void v54();
    virtual void v58();
    virtual void v5C();
    virtual void GetTypeName(void *outString);
};

} // namespace EC

// FUNCTION: 0x00837640
int __cdecl Physics::ToNxJointProjectionMode(int *mode)
{
    int v = *mode;
    if (v == 0)
        return v;
    if (v == 1)
        return v;
    return ((v != 2) - 1) & 2;
}

// FUNCTION: 0x00837670
int __cdecl Physics::ToNxD6JointMotion(int *motion)
{
    if (*motion == 0)
        return 0;
    if (*motion == 1)
        return 1;
    if (*motion == 2)
        return 2;
    return 2;
}

// FUNCTION: 0x00837690
int Physics::ToNxEnum(int *p)
{
    return *p;
}

// FUNCTION: 0x008376A0
int __cdecl Physics::ToNxPlatform(int *platform)
{
    switch (*platform)
    {
    case 1:
        return 0;
    case 2:
        return 1;
    case 3:
        return 2;
    default:
        return 0xff;
    }
}

// FUNCTION: 0x008376D0
NxHeightFieldAxis __cdecl Physics::ToNxControllerUpAxis(int *axis)
{
    int v = *axis;
    switch (v)
    {
    case 0:
        return NX_Z;
    case 1:
        return NX_Y;
    case 2:
        return NX_Z;
    default:
        return NX_NOT_HEIGHTFIELD;
    }
}

// FUNCTION: 0x00837700
int __cdecl Physics::ToNxControllerAction(int *action)
{
    switch (*action)
    {
    case 0:
        return 0;
    case 1:
        return 1;
    }
    return 0;
}

// FUNCTION: 0x00837720
unsigned int __cdecl Physics::FromNxTriggerFlags(unsigned int *flags)
{
    unsigned int r = 0;
    unsigned int f = *flags;
    if (f & 1)
        r = 1;
    if (f & 4)
        r |= 2;
    if (f & 2)
        r |= 4;
    return r;
}

// NxEffectorDesc's inline virtuals and NxSpringAndDamperEffectorDesc's vftable sit here, between
// FromNxTriggerFlags and Vector4f::Copy, though their only users in the exe are NxuStream2's (the
// unwind funclet 0x00AC7105 of 0x008C2C78, the vftable reference at 0x008C5D97): this object built a
// spring-and-damper effector descriptor in a function the link removed (/OPT:REF), and its COMDATs came
// first in link order. That function's body is not in the exe; this one stands for it.
// FUNCTION: 0x00837750 NxEffectorDesc::setToDefault
// FUNCTION: 0x00837760 NxEffectorDesc::~NxEffectorDesc
bool Emit_NxSpringAndDamperEffectorDesc()
{
    NxSpringAndDamperEffectorDesc desc;
    return desc.isValid();
}

// From src/Core/0x008377B0_Math_Vector4f_Copy.cpp
// FUNCTION: 0x008377B0
Math::Vector4f *Math::Vector4f::Copy(Math::Vector4f *__restrict dst, const Math::Vector4f *__restrict src)
{
    unsigned int *d = (unsigned int *)dst;
    const unsigned int *s = (const unsigned int *)src;
    unsigned int a = s[0];
    unsigned int b = s[1];
    d[0] = a;
    d[1] = b;
    unsigned int c = s[2];
    unsigned int w = s[3];
    d[2] = c;
    d[3] = w;
    return dst;
}

// FUNCTION: 0x008377D0
// The two controllers' user ids (the first word of each controller's user
// data), low word first.
unsigned long long __cdecl Physics::FromNxControllersHit(const NxControllersHit *hit)
{
    int *a = (int *)hit->controller->getUserData();
    int *b = (int *)hit->other->getUserData();
    union {
        unsigned long long v;
        struct
        {
            int lo;
            int hi;
        } s;
    } u;
    u.s.lo = *a;
    u.s.hi = *b;
    return u.v;
}

// FUNCTION: 0x00837820
NxJointLimitDesc __cdecl Physics::ToNxJointLimitDesc(const float *in)
{
    NxJointLimitDesc out;
    out.hardness = in[2];
    out.restitution = in[1];
    out.value = in[0];
    return out;
}

// FUNCTION: 0x00837840
NxJointDriveDesc __cdecl Physics::ToNxJointDriveDesc(const void *in)
{
    NxJointDriveDesc out;
    const NxJointDriveDesc *s = (const NxJointDriveDesc *)in;
    out.spring = s->spring;
    out.driveType = s->driveType;
    out.damping = s->damping;
    out.forceLimit = s->forceLimit;
    return out;
}

// FUNCTION: 0x00837860
NxJointLimitSoftDesc __cdecl Physics::ToNxJointLimitSoftDesc(const void *in)
{
    NxJointLimitSoftDesc out;
    const float *s = (const float *)in;
    out.value = s[0];
    out.restitution = s[1];
    out.damping = s[3];
    out.spring = s[2];
    return out;
}

// FUNCTION: 0x00837880
// The engine's motor (velTarget, maxForce, a byte flag) as an NxMotorDesc.
NxMotorDesc __cdecl Physics::ToNxMotorDesc(const float *in)
{
    NxMotorDesc out;
    out.maxForce = in[1];
    out.velTarget = in[0];
    out.freeSpin = ((const unsigned char *)in)[8];
    return out;
}

// FUNCTION: 0x008378A0
NxMeshData __cdecl Physics::CopyNamedDesc(const void *src)
{
    NxMeshData dst;
    const MeshFootprint *s = (const MeshFootprint *)src;
    dst.verticesPosBegin = s->verticesPosBegin;
    dst.verticesNormalBegin = s->verticesNormalBegin;
    dst.verticesPosByteStride = s->verticesPosByteStride;
    dst.verticesNormalByteStride = s->verticesNormalByteStride;
    dst.maxVertices = s->maxVertices;
    dst.numVerticesPtr = s->numVerticesPtr;
    dst.indicesBegin = s->indicesBegin;
    dst.indicesByteStride = s->indicesByteStride;
    dst.maxIndices = s->maxIndices;
    dst.numIndicesPtr = s->numIndicesPtr;
    dst.parentIndicesBegin = s->parentIndicesBegin;
    dst.parentIndicesByteStride = s->parentIndicesByteStride;
    dst.maxParentIndices = s->maxParentIndices;
    dst.numParentIndicesPtr = s->numParentIndicesPtr;
    dst.flags = s->flags;
    if (s->name != 0)
    {
        char *buf = (char *)::operator new(strlen(s->name) + 1);
        dst.name = buf;
        if (buf != 0)
            strcpy(buf, s->name);
    }
    else
    {
        dst.name = 0;
    }
    return dst;
}

// FUNCTION: 0x00837970
void *__cdecl Physics::FromNxControllerShapeHit(void *outRaw, const NxControllerShapeHit *hit)
{
    MyHitOut *out = static_cast<MyHitOut *>(outRaw);
    unsigned int *__restrict puVar5 = (unsigned int *)hit->controller->getUserData();
    out->worldPos.Zero();
    out->worldNormal.Zero();
    out->dir.Zero();
    out->id = *puVar5;
    {
        MyNxVec3 tmp;
        out->worldPos = *(const MyNxVec3 *)ToNxVec3FromDoubles(&tmp.x, &hit->worldPos.x);
    }
    out->worldNormal = AsMyVec(ToNxVec3(&hit->worldNormal.x));
    out->dir = AsMyVec(ToNxVec3(&hit->dir.x));
    out->length = hit->length;
    return out;
}

// FUNCTION: 0x00837A00
void *__cdecl Physics::ToNxQuat(void *out, void *in)
{
    const float *src = (const float *)in;
    NxQuat *q = (NxQuat *)out;
    NxVec3 v;
    v.x = src[0];
    v.y = src[1];
    v.z = src[2];
    q->x = v.x;
    q->y = v.y;
    q->z = v.z;
    q->w = src[3];
    return out;
}

// FUNCTION: 0x00837A40
inline __declspec(noinline) NxVec3 __cdecl Physics::ToNxVec3(const float *v)
{
    return NxVec3(v[0], v[1], v[2]);
}

// FUNCTION: 0x00837A60
double *__cdecl Physics::ToNxExtendedVec3(double *out, const float *in)
{
    double *__restrict d = out;
    const float *__restrict s = in;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    return out;
}

// FUNCTION: 0x00837A80
inline __declspec(noinline) float *__cdecl Physics::ToNxVec3FromDoubles(float *out, const double *src)
{
    float *__restrict d = out;
    const double *__restrict s = src;
    d[0] = (float)s[0];
    d[1] = (float)s[1];
    d[2] = (float)s[2];
    return out;
}

// FUNCTION: 0x00837AA0
float *__cdecl Physics::ToNxVec3FromVector4(float *dst, const float *vector4)
{
    Math::VectorUA4f local(vector4);
    local.DivideByW();
    dst[0] = local.x;
    dst[1] = local.y;
    dst[2] = local.z;
    return dst;
}

// FUNCTION: 0x00837AE0
NxMat34 __cdecl Physics::ToNxMat34(const float *src)
{
    NxMat34 dest;
    dest.M.setRowMajorStride4(src);
    dest.t = NxVec3(src[3], src[7], src[11]);
    return dest;
}

// FUNCTION: 0x00837B70
void *__cdecl Physics::FromNxMat34(void *outMatrix, void *nxMat34)
{
    Math::Matrix4x4f *id = (Math::Matrix4x4f *)(Math::Matrix4x4f::GetIdentity());
    Math::Matrix4x4f *__restrict out = (Math::Matrix4x4f *)outMatrix;
    float *__restrict src = (float *)nxMat34;
    float *dst = (float *)outMatrix;
    out->row[0] = id->row[0];
    out->row[1] = id->row[1];
    out->row[2] = id->row[2];
    out->row[3] = id->row[3];
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[4] = src[3];
    dst[5] = src[4];
    dst[6] = src[5];
    dst[8] = src[6];
    dst[9] = src[7];
    dst[10] = src[8];
    dst[3] = src[9];
    dst[7] = src[10];
    dst[11] = src[11];
    return outMatrix;
}

// FUNCTION: 0x00837BF0
void EC::WDObject::SetId(unsigned int id)
{
    objectId = id;
}

// the exe folds this trivial body with Stub::NoOp (0x005BDCF0)
void EC::WDObject::vf00()
{
}

namespace Physics
{
// Overload returning Vector3f (FromNxVec3): identical 25-byte body to Physics::ToNxVec3(const float *) (0x00837A40)
// so /OPT:ICF folds them together.
Vector3f __cdecl ToNxVec3(const NxVec3 &v)
{
    return Vector3f(v.x, v.y, v.z);
}
} // namespace Physics
