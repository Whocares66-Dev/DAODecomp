// The original translation unit of the object 0x008377B0..0x00837800 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#define MIN(a, b) ((a) < (b) ? (a) : (b))
#define MAX(a, b) ((a) > (b) ? (a) : (b))
// Physics' free functions: the PhysX conversions and the actor / shape
// user-record accessors, in ascending exe address order.
#ifndef WIN32
#define WIN32
#endif
#include "Math/Vector4f.h"
#include "Math/Float4.h"
#include <xmmintrin.h>
#include <math.h>
#include <NxPhysics.h>
#include <NxController.h>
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
#include "Console/Console.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsNxActorVariableSet.h"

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

void *__cdecl MakeBoxBodyPrototype(void *shapeArg, float *position, void *rotation);

Eclipse::IGraphicsInternal *MakeCapsuleBody(float radius, float height, float *pos, int flag);

void *__cdecl GetControllerUser(NxActor *actor);

PhysicsObject *__cdecl GetActorOwner(NxActor *actor);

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

int __cdecl ToNxControllerUpAxis(int *axis);

int __cdecl ToNxControllerAction(int *action);

unsigned int __cdecl FromNxTriggerFlags(unsigned int *flags);

unsigned long long __cdecl FromNxControllersHit(const NxControllersHit *hit);

float *ToNxJointLimitDesc(float *out, const float *in);

void *__cdecl ToNxJointDriveDesc(void *out, void *in);

void *__cdecl ToNxJointLimitSoftDesc(void *out, void *in);

void *__cdecl ToNxMotorDesc(void *out, void *in);

void *__cdecl CopyNamedDesc(void *__restrict dst, const void *src);

void *__cdecl ToNxQuat(void *out, void *in);

Vector3f ToNxVec3(const NxVec3 &v);

double *ToNxExtendedVec3(double *__restrict out, const float *__restrict in);

NxVec3 ToNxVec3FromDoubles(const double *src);

float *__cdecl ToNxVec3FromVector4(float *dst, const float *vector4);

NxMat34 __cdecl ToNxMat34(const float *src);

void *__cdecl FromNxMat34(void *outMatrix, void *nxMat34);

} // namespace Physics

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
