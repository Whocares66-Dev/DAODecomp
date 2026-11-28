// Physics' free functions: the PhysX conversions and the actor / shape
// user-record accessors, in ascending exe address order.
#ifndef WIN32
#define WIN32
#endif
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

// FUNCTION: 0x005AFE40
void __stdcall Physics::CopyJointLimitSoftDesc(float *dest, float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
    dest[3] = src[3];
}

// FUNCTION: 0x005AFE70
void __stdcall Physics::CopyJointSpringDesc(float *dest, float *src)
{
    dest[0] = src[0];
    dest[1] = src[1];
    dest[2] = src[2];
}

// FUNCTION: 0x008187E0
GeodesicSphere *Physics::GetGeodesicSphere()
{
    static GeodesicSphere s_sphere(2);
    return &s_sphere;
}

// FUNCTION: 0x0081C130
void *__cdecl Physics::MakeBoxBodyPrototype(void *shapeArg, float *position, void *rotation)
{
    RigidBodyPrototype *body = 0;
    BoxShapePrototype *shape = new BoxShapePrototype((float *)shapeArg);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = position[0];
    pose.y = position[1];
    pose.z = position[2];
    pose.w = 1.0f;
    shape->SetPose(*(const IntVec4 *)&pose, *(const Math::Vec4a *)rotation);
    body = new RigidBodyPrototype();
    ((Eclipse::IGraphicsInternal *)body)->Eclipse::IGraphicsInternal::RegisterObject((Graphics::IBaseObject *)shape);
    return body;
}

// FUNCTION: 0x0081C210
Eclipse::IGraphicsInternal *Physics::MakeCapsuleBody(float radius, float height, float *pos, int flag)
{
    Eclipse::IGraphicsInternal *result = 0;
    CapsuleShapePrototype *shape = new CapsuleShapePrototype(radius, height);
    __declspec(align(16)) Math::Vec4a pose;
    pose.x = pos[0];
    pose.y = pos[1];
    pose.z = pos[2];
    pose.w = 1.0f;
    shape->SetPose(reinterpret_cast<const IntVec4 &>(pose), *reinterpret_cast<const Math::Vec4a *>(flag));
    RigidBodyPrototype *body = new RigidBodyPrototype();
    reinterpret_cast<Eclipse::IGraphicsInternal *>(body)->Eclipse::IGraphicsInternal::RegisterObject(
        (Graphics::IBaseObject *)shape);
    return reinterpret_cast<Eclipse::IGraphicsInternal *>(body);
}

// FUNCTION: 0x0081C490
// A controller's actor (group 4) carries the controller's user object in its
// userData.
void *__cdecl Physics::GetControllerUser(NxActor *actor)
{
    if (actor != 0 && actor->userData != 0)
    {
        if (actor->getGroup() == 4)
        {
            return actor->userData;
        }
    }
    return 0;
}

// FUNCTION: 0x0081C4C0
// The actor's user data is its ActorUserRecord; group 4 actors carry none of
// interest.
Physics::PhysicsObject *__cdecl Physics::GetActorOwner(NxActor *actor)
{
    if (actor != 0 && actor->userData != 0)
    {
        if (actor->getGroup() != 4)
        {
            return (PhysicsObject *)((ActorUserRecord *)actor->userData)->owner;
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
                ISimulatable *simulatable =
                    reinterpret_cast<ISimulatable *>(((PhysicsActor *)record->owner)->GetOwnerSimulatable());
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
                ISimulatable *simulatable =
                    reinterpret_cast<ISimulatable *>(((PhysicsActor *)record->owner)->GetOwnerSimulatable());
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

// FUNCTION: 0x00825E90
// Grows the contact vector's storage to n when n is above its size.
template <> void ECBase::ECDynArray<Physics::Contact>::ReserveContactVector(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

// FUNCTION: 0x008277D0 ECBase::ECDynArray<NxSweepQueryHit>::Clear
template void ECBase::ECDynArray<NxSweepQueryHit>::Clear(bool release);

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
int __cdecl Physics::ToNxControllerUpAxis(int *axis)
{
    int v = *axis;
    switch (v)
    {
    case 0:
        return 2;
    case 1:
        return 1;
    case 2:
        return 2;
    default:
        return 0xff;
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
float *Physics::ToNxJointLimitDesc(float *out, const float *in)
{
    for (int i = 2; i >= 0; --i)
        out[i] = in[i];
    return out;
}

// FUNCTION: 0x00837840
void *__cdecl Physics::ToNxJointDriveDesc(void *out, void *in)
{
    NxJointDriveDesc *__restrict o = (NxJointDriveDesc *)out;
    NxJointDriveDesc *s = (NxJointDriveDesc *)in;
    o->spring = s->spring;
    o->driveType = s->driveType;
    o->damping = s->damping;
    o->forceLimit = s->forceLimit;
    return o;
}

// FUNCTION: 0x00837860
void *__cdecl Physics::ToNxJointLimitSoftDesc(void *out, void *in)
{
    float *__restrict d = (float *)out;
    const float *__restrict s = (const float *)in;
    d[0] = s[0];
    d[1] = s[1];
    d[3] = s[3];
    d[2] = s[2];
    return out;
}

// FUNCTION: 0x00837880
// The engine's motor (velTarget, maxForce, a byte flag) as an NxMotorDesc.
void *__cdecl Physics::ToNxMotorDesc(void *__restrict out, void *__restrict in)
{
    NxMotorDesc *o = (NxMotorDesc *)out;
    const float *i = (const float *)in;
    o->maxForce = i[1];
    o->velTarget = i[0];
    o->freeSpin = ((const unsigned char *)in)[8];
    return out;
}

// FUNCTION: 0x008378A0
void *__cdecl Physics::CopyNamedDesc(void *__restrict dst, const void *src)
{
    int *d = (int *)dst;
    const int *s = (const int *)src;
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
    d[3] = s[3];
    d[4] = s[4];
    d[5] = s[5];
    d[6] = s[6];
    d[7] = s[7];
    d[8] = s[8];
    d[9] = s[9];
    d[10] = s[10];
    d[11] = s[11];
    d[12] = s[12];
    const char *str = (const char *)s[15];
    int t13 = s[13];
    int t14 = s[14];
    d[14] = 0;
    d[16] = 0;
    d[13] = t13;
    d[15] = t14;
    if (str != 0)
    {
        const char *p = str + 1;
        char c2;
        do
        {
            c2 = *str;
            ++str;
        } while (c2 != 0);
        char *buf = (char *)::operator new((unsigned int)(str - p + 1));
        d[16] = (int)buf;
        if (buf != 0)
        {
            const char *q = (const char *)s[15];
            char *o = buf;
            do
            {
                c2 = *q;
                *o = c2;
                ++q;
                ++o;
            } while (c2 != 0);
        }
    }
    else
    {
        *(volatile int *)&d[16] = 0;
    }
    return d;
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
Vector3f Physics::ToNxVec3(const NxVec3 &v)
{
    return reinterpret_cast<const Vector3 &>(v);
}

// FUNCTION: 0x00837A60
double *Physics::ToNxExtendedVec3(double *__restrict out, const float *__restrict in)
{
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    return out;
}

// FUNCTION: 0x00837A80
NxVec3 Physics::ToNxVec3FromDoubles(const double *src)
{
    return NxVec3((float)src[0], (float)src[1], (float)src[2]);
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

// From src/Physics/0x00823DE0_Physics_PhysicsScene_ReleaseVariableSet.cpp
class NxMat34;
class NxQuat;
class NxVec3;

namespace Physics
{

template <class T> class PhysicsNxActorVariableSet;
template <class T> class PhysicsNxClothVariableSet;
class PhysicsNxActorVariableSet_Unknown16;

template <class T> class VariableSetPool
{
  public:
    void Release(void **slot);
};

class VariableSet
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual bool vf18();
    virtual bool vf1C();
    virtual bool vf20();
    virtual bool vf24();
    virtual bool vf28();
};

class PhysicsScene
{
  public:
    static VariableSetPool<PhysicsNxActorVariableSet<NxMat34> > s_nxMat34VariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxQuat> > s_nxQuatVariableSetPool;
    static VariableSetPool<PhysicsNxActorVariableSet<NxVec3> > s_nxVec3VariableSetPool;
    static VariableSetPool<PhysicsNxClothVariableSet<float> > s_nxClothFloatVariableSetPool;
    static void __stdcall ReleaseVariableSet(void *variableSet);
};

// FUNCTION: 0x00823DE0
void __stdcall PhysicsScene::ReleaseVariableSet(void *variableSet)
{
    static VariableSetPool<PhysicsNxActorVariableSet_Unknown16> s_nxUnknown16VariableSetPool;
    VariableSet *vs = *(VariableSet *volatile *)&variableSet;
    if (vs->vf20())
    {
        variableSet = vs;
        s_nxMat34VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf1C())
    {
        variableSet = vs;
        s_nxQuatVariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf18())
    {
        variableSet = vs;
        s_nxVec3VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf24())
    {
        variableSet = vs;
        s_nxUnknown16VariableSetPool.Release(&variableSet);
        return;
    }
    if (vs->vf28())
    {
        variableSet = vs;
        s_nxClothFloatVariableSetPool.Release(&variableSet);
    }
}
} // namespace Physics

// From src/Physics/0x00844970_Console_Print.cpp
// Candidate for 0x00844970 Console::Print.

namespace Console
{
class Console
{
  public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void vfunction7();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12(void *text, int channel, int flag, float seconds);
    static void *Get();
};

void Print(void *text, int channel, float seconds);
} // namespace Console

// FUNCTION: 0x00844970
void Console::Print(void *text, int channel, float seconds)
{
    ::Console::Console *console = (::Console::Console *)::Console::Console::Get();
    console->vfunction12(text, channel, 0, seconds);
}
