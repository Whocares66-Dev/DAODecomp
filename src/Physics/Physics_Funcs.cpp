// The original translation unit of the object 0x0081C130..0x0081CCE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// Physics' free functions: the PhysX conversions and the actor / shape
// user-record accessors, in ascending exe address order.
#ifndef WIN32
#define WIN32
#endif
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

// FUNCTION: 0x008230E0 ECBase::ECDynArray<NxSweepQueryHit>::GetRange
template void ECBase::ECDynArray<NxSweepQueryHit>::GetRange(NxSweepQueryHit **first, NxSweepQueryHit **last);

// FUNCTION: 0x008232A0
// The prototype under the key, if any, erased from the table and deleted.
void __fastcall Physics::EraseAndDeleteMaterialRecord(ECBase::ECHashMap<unsigned int, MaterialPrototype *> *table,
                                                      const unsigned int *unused, const unsigned int &key)
{
    if (!table->empty())
    {
        ECBase::ECHashMap<unsigned int, MaterialPrototype *>::iterator it = table->lower_bound(key);
        if (it != table->end())
        {
            MaterialPrototype *prototype = it->second;
            table->erase(it);
            delete prototype;
        }
    }
}

// From src/Physics/0x00823DE0_Physics_PhysicsScene_ReleaseVariableSet.cpp
// FUNCTION: 0x00823DE0
void Physics::PhysicsScene::ReleaseVariableSet(IPhysicsVariableSet *variableSet)
{
    IPhysicsVariableSet *set = *(IPhysicsVariableSet *volatile *)&variableSet;
    if (set->IsActorPoseSet())
    {
        variableSet = set;
        s_nxMat34VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxMat34> **>(&variableSet));
        return;
    }
    if (set->IsActorOrientationSet())
    {
        variableSet = set;
        s_nxQuatVariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxQuat> **>(&variableSet));
        return;
    }
    if (set->IsActorPositionSet())
    {
        variableSet = set;
        s_nxVec3VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet<NxVec3> **>(&variableSet));
        return;
    }
    if (set->vf24())
    {
        variableSet = set;
        s_nxUnknown16VariableSetPool.Release(reinterpret_cast<PhysicsNxActorVariableSet_Unknown16 **>(&variableSet));
        return;
    }
    if (set->IsClothFloatSet())
    {
        variableSet = set;
        s_nxClothFloatVariableSetPool.Release(reinterpret_cast<PhysicsNxClothVariableSet<float> **>(&variableSet));
    }
}

// FUNCTION: 0x00825E90 ECBase::ECDynArray<Physics::Contact>::ReserveContactVector
// Grows the contact vector's storage to n when n is above its size.
template void ECBase::ECDynArray<Physics::Contact>::ReserveContactVector(unsigned int n);

// FUNCTION: 0x008277D0 ECBase::ECDynArray<NxSweepQueryHit>::Clear
template void ECBase::ECDynArray<NxSweepQueryHit>::Clear(bool release);

// The library's hash_map::operator[] for the material table, out of line:
// PhysicsScene::CreateMaterial only declares this specialization.
// FUNCTION: 0x0082BC80 stdext::hash_map<unsigned int,Physics::MaterialPrototype *>::operator[]
template __declspec(noinline) Physics::MaterialPrototype *&stdext::hash_map<
    unsigned int, Physics::MaterialPrototype *, ECBase::ECHashParams<unsigned int> >::operator[](const unsigned int
                                                                                                     &key);

// From src/Physics/0x00844970_Console_Print.cpp
// FUNCTION: 0x00844970
void Console::Print(const ECBase::ECString &text, int channel, float seconds)
{
    static_cast<Console *>(Console::Get())->PrintAt(const_cast<ECBase::ECString *>(&text), channel, 0, seconds);
}
