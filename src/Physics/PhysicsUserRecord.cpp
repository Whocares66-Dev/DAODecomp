// The original translation unit of the object 0x0081C470..0x0081CCE0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#include "Quaternion.h"
#include "Math/Vector3f.h"
#include "ECBase/ECDynArrayOps.h"

#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include <new>
#include "Eclipse/IGraphicsInternal.h"
#include "Physics/ActorUserRecord.h"
#include "Physics/ShapeUserRecord.h"
#include "Physics/PhysicsActor.h"
#include "Physics/ISimulatable.h"
#include "Physics/Contact.h"
#include "GraphicsStructures/Object.h"
#include "Math/Vector3.h"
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
struct PhysicsCtrlUser;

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

PhysicsCtrlUser *__cdecl GetControllerUser(NxActor *actor);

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

// the shape slot in ecx (a thiscall caller's this), the margin on the stack
NxShapeDesc *__fastcall MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin);

} // namespace Physics

// From src/Physics/0x0081C470_Physics_ActorUserRecord_ActorUserRecord.cpp
// FUNCTION: 0x0081C470
Physics::ActorUserRecord::ActorUserRecord()
{
    objectId = -1;
    owner = 0;
    soundMaterial = 0;
    roomId = -1;
}

// FUNCTION: 0x0081C490
// A controller's actor (group 4) carries the controller's user object in its
// userData.
PhysicsCtrlUser *__cdecl Physics::GetControllerUser(NxActor *actor)
{
    if (actor != 0 && actor->userData != 0)
    {
        if (actor->getGroup() == 4)
        {
            return static_cast<PhysicsCtrlUser *>(actor->userData);
        }
    }
    return 0;
}

// FUNCTION: 0x0081C4C0
// The actor's user data is its ActorUserRecord; group 4 actors carry none of
// interest.
Physics::PhysicsActor *__cdecl Physics::GetActorOwner(NxActor *actor)
{
    if (actor != 0 && actor->userData != 0)
    {
        if (actor->getGroup() != 4)
        {
            return (PhysicsActor *)((ActorUserRecord *)actor->userData)->owner;
        }
    }
    return 0;
}

// FUNCTION: 0x0081C4F0
// With an owner, the owner's simulatable object's sound material; else the
// record's own.
int __cdecl Physics::GetActorSoundMaterial(NxActor *actor)
{
    if (actor && actor->userData)
    {
        if (actor->getGroup() != 4)
        {
            ActorUserRecord *record = (ActorUserRecord *)actor->userData;
            if (record->owner)
            {
                int result = 0;
                ISimulatable *simulatable = ((PhysicsActor *)record->owner)->GetOwnerSimulatable();
                if (simulatable)
                {
                    GraphicsStructures::Object *object =
                        static_cast<GraphicsStructures::Object *>(simulatable->GetAnimatable());
                    if (object)
                        object->GetSoundMaterial(&result);
                }
                return result;
            }
            return record->soundMaterial;
        }
    }
    return 0;
}

// FUNCTION: 0x0081C560
// With an owner, the room id of the owner's simulatable object's room; else the
// record's own.
int __cdecl Physics::GetActorRoomId(NxActor *actor)
{
    if (actor && actor->userData)
    {
        if (actor->getGroup() != 4)
        {
            ActorUserRecord *record = (ActorUserRecord *)actor->userData;
            if (record->owner)
            {
                int result = -1;
                ISimulatable *simulatable = ((PhysicsActor *)record->owner)->GetOwnerSimulatable();
                if (simulatable)
                {
                    GraphicsStructures::Object *object =
                        static_cast<GraphicsStructures::Object *>(simulatable->GetAnimatable());
                    if (object && object->room)
                    {
                        result = *(int *)((char *)object->room + 0x14);
                    }
                }
                return result;
            }
            return record->roomId;
        }
    }
    return -1;
}

// FUNCTION: 0x0081C5C0
void __cdecl Physics::SetActorObjectId(NxActor *actor, int objectId)
{
    if (actor != 0)
    {
        if (actor->getGroup() != 4 && objectId != -1)
        {
            ActorUserRecord *record = (ActorUserRecord *)actor->userData;
            if (record == 0)
            {
                ActorUserRecord *mem = (ActorUserRecord *)::operator new(sizeof(ActorUserRecord));
                record = (mem != 0) ? new (mem) ActorUserRecord() : 0;
                record->objectId = objectId;
                actor->userData = record;
                return;
            }
            record->objectId = objectId;
        }
    }
}

// FUNCTION: 0x0081C620
void __cdecl Physics::SetActorOwner(NxActor *actor, void *owner)
{
    if (actor != 0 && actor->getGroup() != 4)
    {
        ActorUserRecord *record = (ActorUserRecord *)actor->userData;
        if (record == 0)
        {
            if (owner != 0)
            {
                ActorUserRecord *mem = (ActorUserRecord *)::operator new(sizeof(ActorUserRecord));
                record = mem != 0 ? new (mem) ActorUserRecord : 0;
                record->owner = (int)owner;
                actor->userData = record;
            }
        }
        else
        {
            record->owner = (int)owner;
        }
    }
}

// FUNCTION: 0x0081C680
void __cdecl Physics::SetActorSoundMaterial(NxActor *actor, int soundMaterial)
{
    if (actor != 0)
    {
        if (actor->getGroup() != 4)
        {
            ActorUserRecord *record = (ActorUserRecord *)actor->userData;
            if (record == 0)
            {
                if (soundMaterial != 0)
                {
                    ActorUserRecord *mem = (ActorUserRecord *)::operator new(sizeof(ActorUserRecord));
                    record = mem != 0 ? new (mem) ActorUserRecord() : 0;
                    record->soundMaterial = soundMaterial;
                    actor->userData = record;
                }
            }
            else
            {
                record->soundMaterial = soundMaterial;
            }
        }
    }
}

// FUNCTION: 0x0081C6E0
void __cdecl Physics::SetActorRoomId(NxActor *actor, int roomId)
{
    if (actor != 0)
    {
        if (actor->getGroup() != 4)
        {
            ActorUserRecord *record = (ActorUserRecord *)actor->userData;
            if (record == 0)
            {
                if (roomId != 0)
                {
                    ActorUserRecord *mem = (ActorUserRecord *)::operator new(sizeof(ActorUserRecord));
                    record = (mem != 0) ? new (mem) ActorUserRecord() : 0;
                    record->roomId = roomId;
                    actor->userData = record;
                }
            }
            else
            {
                record->roomId = roomId;
            }
        }
    }
}

// From src/Physics/0x0081C740_Physics_ActorUserRecord_ResetObjectAndOwner.cpp
// FUNCTION: 0x0081C740
void Physics::ActorUserRecord::ResetObjectAndOwner()
{
    owner = 0;
    objectId = -1;
}

Physics::ActorUserRecord::~ActorUserRecord()
{
}

// From src/Physics/0x0081C750_Physics_ShapeUserRecord_ShapeUserRecord.cpp
// FUNCTION: 0x0081C750
Physics::ShapeUserRecord::ShapeUserRecord()
{
    volume = 1e+01f;
    owner = 0;
    allowEmitterSpawn = true;
}

// FUNCTION: 0x0081C770
float __cdecl Physics::GetShapeVolume(NxShape *shape)
{
    if (shape && shape->userData)
    {
        return ((ShapeUserRecord *)shape->userData)->volume;
    }
    return 10.0f;
}

// FUNCTION: 0x0081C790
unsigned char __cdecl Physics::GetShapeAllowEmitterSpawn(NxShape *shape)
{
    if (shape != 0 && shape->userData != 0)
        return ((ShapeUserRecord *)shape->userData)->allowEmitterSpawn;
    return 1;
}

// FUNCTION: 0x0081C7B0
void *__cdecl Physics::GetShapeOwner(NxShape *shape)
{
    if (shape != 0)
    {
        ShapeUserRecord *record = (ShapeUserRecord *)shape->userData;
        if (record != 0)
        {
            return record->owner;
        }
    }
    return 0;
}

// FUNCTION: 0x0081C7D0
void __cdecl Physics::SetShapeVolume(NxShape *shape, float volume)
{
    if (shape)
    {
        if (shape->userData == 0)
        {
            if (volume != 10.0f)
            {
                ShapeUserRecord *mem = (ShapeUserRecord *)::operator new(sizeof(ShapeUserRecord));
                ShapeUserRecord *created = mem != 0 ? new (mem) ShapeUserRecord() : 0;
                created->volume = volume;
                shape->userData = created;
            }
        }
        else
        {
            ((ShapeUserRecord *)shape->userData)->volume = volume;
        }
    }
}

// FUNCTION: 0x0081C830
void __cdecl Physics::SetShapeAllowEmitterSpawn(NxShape *shape, unsigned char allow)
{
    if (shape)
    {
        ShapeUserRecord *record = (ShapeUserRecord *)shape->userData;
        if (record == 0)
        {
            if (allow != 1)
            {
                ShapeUserRecord *mem = (ShapeUserRecord *)::operator new(sizeof(ShapeUserRecord));
                record = mem != 0 ? new (mem) ShapeUserRecord() : 0;
                record->allowEmitterSpawn = allow;
                shape->userData = record;
            }
        }
        else
        {
            record->allowEmitterSpawn = allow;
        }
    }
}

// FUNCTION: 0x0081C880
void __cdecl Physics::SetShapeOwner(NxShape *shape, void *owner)
{
    if (shape == 0)
    {
        return;
    }
    ShapeUserRecord *record = (ShapeUserRecord *)shape->userData;
    if (record == 0)
    {
        if (owner == 0)
        {
            return;
        }
        ShapeUserRecord *mem = (ShapeUserRecord *)::operator new(sizeof(ShapeUserRecord));
        record = mem != 0 ? new (mem) ShapeUserRecord() : 0;
        record->owner = static_cast<PhysicsActor *>(owner);
        shape->userData = record;
    }
    else
    {
        record->owner = static_cast<PhysicsActor *>(owner);
    }
}

// From src/Physics/0x0081C8D0_Physics_ShapeUserRecord_ResetOwner.cpp
// FUNCTION: 0x0081C8D0
void Physics::ShapeUserRecord::ResetOwner()
{
    owner = 0;
}

Physics::ShapeUserRecord::~ShapeUserRecord()
{
}

// FUNCTION: 0x0081C8E0
void __cdecl Physics::DestroyActorUserRecord(NxActor *actor)
{
    if (actor == 0)
        return;
    if (actor->userData == 0)
        return;
    ActorUserRecord *record = (ActorUserRecord *)actor->userData;
    if (actor->getGroup() == 4 || actor->getGroup() == 3)
    {
        if (record != 0)
            ::operator delete(record);
        actor->userData = 0;
    }
    else if (record->owner != 0)
    {
        ::operator delete(record);
        actor->userData = 0;
    }
}

// FUNCTION: 0x0081C940
void __cdecl Physics::DestroyShapeUserRecord(NxShape *shape)
{
    if (shape != 0 && shape->userData != 0 && ((ShapeUserRecord *)shape->userData)->owner != 0)
    {
        ::operator delete(shape->userData);
        shape->userData = 0;
    }
}

// FUNCTION: 0x0081C970
unsigned int __cdecl Physics::GetActorObjectId(NxActor *actor)
{
    if (actor != 0 && actor->userData != 0)
    {
        if (actor->getGroup() == 4)
        {
            return ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage,
                                          SmartData::ObserverNotification> *)((char *)actor->userData + 4))
                ->Get();
        }
        return (unsigned int)((ActorUserRecord *)actor->userData)->objectId;
    }
    return 0xffffffff;
}

// FUNCTION: 0x0081C9B0
// A box shape's descriptor grown by the margin on each axis; 0 for any other
// shape.
NxShapeDesc *__fastcall Physics::MakeTriggerBoxShapeDesc(NxShape *const &shape, float margin)
{
    NxBoxShapeDesc *desc = 0;
    NxBoxShapeDesc *result = 0;

    if (shape == 0)
        return result;
    if (shape->isBox() != 0)
    {
        NxBoxShape *box = (NxBoxShape *)shape;
        desc = new NxBoxShapeDesc;
        desc->dimensions = box->getDimensions();
        float x = desc->dimensions.x;
        desc->dimensions.x = x + margin;
        result = desc;
        float y = desc->dimensions.y;
        desc->dimensions.y = y + margin;
        desc->dimensions.z += margin;
        desc->localPose = shape->getLocalPose();
        desc->shapeFlags = 0;
        for (unsigned int i = 0; i < 0x20; ++i)
        {
            if (shape->getFlag((NxShapeFlag)(1u << i)) != 0)
            {
                desc->shapeFlags |= 1u << i;
            }
        }
        desc->group = shape->getGroup();
        desc->materialIndex = shape->getMaterial();
        desc->ccdSkeleton = shape->getCCDSkeleton();
        desc->density = 0.0f;
        desc->mass = 0.0f;
        desc->skinWidth = shape->getSkinWidth();
        desc->userData = 0;
        desc->name = 0;
        if (shape->getName() != 0)
        {
            const char *a = shape->getName();
            const char *e = a + 1;
            char c;
            do
            {
                c = *a;
                ++a;
            } while (c != 0);
            desc->name = (char *)::operator new((unsigned int)(a - e) + 1);
            if (desc->name != 0)
            {
                const char *src = shape->getName();
                char *d = (char *)desc->name;
                do
                {
                    c = *src;
                    *d = c;
                    ++src;
                    ++d;
                } while (c != 0);
            }
        }
        desc->groupsMask = shape->getGroupsMask();
    }
    return result;
}

// The shape's PhysX name; an unnamed slot clears the result in place.
// FUNCTION: 0x0081CC30
ECBase::ECString &Physics::ShapeRef::GetShapeName(ECBase::ECString *out)
{
    if (ptr != 0)
    {
        *out = ptr->getName();
        return *out;
    }
    *const_cast<wchar_t *>(out->c_str()) = 0;
    return *out;
}
