// The original translation unit of the object 0x00838E80..0x0083A0A0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/PhysicsObject.h"
#include "Physics/ISimulatable.h"
#include "Physics/ISimulatableNode.h"
#include "ECBase/ECString.h"
#include "Quaternion.h"
#include "Physics/ShapePrototype.h"
#include "Physics/PhysicsCloth.h"
#include "Physics/PhysicsScene.h"

extern "C" int __cdecl isdigit(int);

template __declspec(noinline) bool std::vector<Physics::PhysicsActor *>::empty() const;

template __declspec(noinline) void std::vector<Physics::PhysicsActor *>::push_back(Physics::PhysicsActor *const &);

template __declspec(noinline) void std::vector<Physics::PhysicsCloth *>::push_back(Physics::PhysicsCloth *const &);

#include "CClientExoApp.h"

extern CClientExoApp *g_clientExoApp;

__forceinline void Loop(register unsigned n, register Physics::PhysicsObject *self)
{
    for (unsigned i = 0; i < n; ++i)
        self->actors[i]->CreateJoints();
}

namespace Physics
{
__forceinline PhysicsActor *FinishCreateActor(unsigned int actorHandle, PhysicsObject *self,
                                              RigidBodyPrototype *prototype, int param2, bool flag)
{
    PhysicsActor *const actor = (PhysicsActor *)actorHandle;
    int type;
    if (flag)
    {
        type = 5;
    }
    else
    {
        type = prototype->collisionGroup;
        if (self->owner != 0)
        {
            if (g_clientExoApp != 0)
            {
                unsigned int id = self->owner->vf20();
                if (g_clientExoApp->GetCreatureById(id) != 0)
                    type = 3;
                else if (g_clientExoApp->GetPlaceableById(id) != 0)
                    type = 8;
            }
        }
    }

    void *ppu;
    if (self->owner != 0)
        ppu = self->owner->FindSimulatableNodeByName(reinterpret_cast<const ECBase::ECString *>(param2));
    else
        ppu = 0;

    actor->Create(prototype, ppu, type, 0);
    self->actors.push_back(reinterpret_cast<PhysicsActor *const &>(actorHandle));
    return actor;
}

} // namespace Physics

__forceinline Physics::PhysicsCloth *Finalize(Physics::PhysicsCloth *c, Physics::ClothDesc *desc,
                                              PhysicsObjectStorage::vector<Physics::PhysicsCloth *> *v)
{
    Physics::PhysicsCloth *result = c;
    c->Create(desc->meshRef);
    v->push_back(c);
    return result;
}

namespace Physics
{
template <class T> inline T *VecBegin(PhysicsObjectStorage::vector<T> &v)
{
    return v.size() != 0 ? &v.front() : 0;
}

template <class T> inline T *VecEnd(PhysicsObjectStorage::vector<T> &v)
{
    return v.size() != 0 ? &v.back() + 1 : 0;
}

} // namespace Physics

#include "Physics/PhysicsTrigger.h"
#include "Physics/TriggerEventObjImp.h"
#ifndef WIN32
#define WIN32
#endif
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxPhysics.h>
#pragma pop_macro("max")
#pragma pop_macro("min")
#include "Physics/PhysicsTriggerReport.h"

void __cdecl operator delete(void *) throw();

// From src/Physics/0x0082B8D0_Physics_PhysicsObject_PhysicsObject.cpp
// FUNCTION: 0x0082B8D0
Physics::PhysicsObject::PhysicsObject(PhysicsScene *scene, void *owner)
    : IPhysicsObject(), actors((this->scene = scene, 0)), cloths(0), owner(static_cast<ISimulatable *>(owner))
{
    unk2C = 0;
}

// From
// src/Physics/0x0082B950_Physics_PhysicsObject_FindActorBySimulatableNodeName.cpp
// FUNCTION: 0x0082B950
void *Physics::PhysicsObject::FindActorBySimulatableNodeName(void *arg)
{
    ISimulatableNode *found = owner->FindSimulatableNodeByName(static_cast<const ECBase::ECString *>(arg));
    return static_cast<void *>(found->GetPhysicsActor());
}

// From
// src/Physics/0x00838E90_Physics_PhysicsTrigger_scalardeletingdestructor.cpp
// FUNCTION: 0x00838E90
Physics::PhysicsTrigger *Physics::PhysicsTrigger::ScalarDelete(unsigned char flags)
{
    this->PhysicsTrigger::~PhysicsTrigger();
    if (flags & 1)
        operator delete(this);
    return this;
}

// From src/Physics/0x00838EB0_Physics_PhysicsTriggerReport_onTrigger.cpp

namespace Physics
{
inline TriggerEventObj::~TriggerEventObj()
{
}

unsigned int __cdecl FromNxTriggerFlags(unsigned int *);

class TriggerShape
{
  public:
    virtual void vf00();
    virtual void vf04(TriggerEventObjImp *, unsigned int, TriggerEventObjImp *, unsigned int, unsigned int);
};

} // namespace Physics

// FUNCTION: 0x00838EB0
void Physics::PhysicsTriggerReport::onTrigger(NxShape &a, NxShape &b, NxTriggerFlag flags)
{
    if (handler)
    {
        TriggerEventObjImp evA, evB;
        evA.shape = &a;
        evB.shape = &b;
        unsigned int f = FromNxTriggerFlags((unsigned int *)&flags);
        ((TriggerShape *)handler)->vf04(&evA, a.getGroupsMask().bits0, &evB, b.getGroupsMask().bits0, f);
    }
}

// From src/Physics/0x00838FF0_Physics_PhysicsObject_HasActorsOrCloths.cpp
// FUNCTION: 0x00838FF0
int Physics::PhysicsObject::HasActorsOrCloths()
{
    int n = actors.RawFirst() == 0 ? 0 : actors.RawLast() - actors.RawFirst();
    if (n != 0 || (cloths.RawFirst() == 0 ? 0 : cloths.RawLast() - cloths.RawFirst()) != 0)
        return 1;
    return 0;
}

// From src/Physics/0x00839020_Physics_PhysicsObject_CreateJoints.cpp
// FUNCTION: 0x00839020
void Physics::PhysicsObject::CreateJoints()
{
    unsigned n;
    if (!actors.RawFirst())
        n = 0;
    else
        n = actors.RawLast() - actors.RawFirst();
    Loop(n, this);
}

// From src/Physics/0x00839080_Physics_PhysicsObject_GetGroupsMask.cpp
// FUNCTION: 0x00839080
int Physics::PhysicsObject::GetGroupsMask()
{
    unsigned n = actors.size();
    int r = 0;
    unsigned i = 0;
    while (i < n)
    {
        r = actors[i]->GetGroupsMask();
        if (r != 0)
            break;
        ++i;
    }
    return r;
}

// From src/Physics/0x008390E0_Physics_PhysicsObject_GetCombinedGroupsMask.cpp
// FUNCTION: 0x008390E0
unsigned int Physics::PhysicsObject::GetCombinedGroupsMask()
{
    unsigned int mask;
    unsigned int n;
    if (actors.RawFirst() == 0)
        n = 0;
    else
        n = (unsigned int)(actors.RawLast() - actors.RawFirst());
    mask = 0;
    for (unsigned int i = 0; i < n; ++i)
    {
        mask |= actors[i]->GetGroupsMask();
    }
    return mask;
}

// From src/Physics/0x00839140_Physics_PhysicsObject_CreateTriggerShapes.cpp
// FUNCTION: 0x00839140
void Physics::PhysicsObject::CreateTriggerShapes(float radius)
{
    unsigned count = actors.size();
    for (unsigned i = 0; i < count; ++i)
        actors[i]->CreateTriggerShapes(radius);
}

// From src/Physics/0x008391A0_Physics_PhysicsObject_FindShapeByName.cpp
// FUNCTION: 0x008391A0
Physics::ShapeRef Physics::PhysicsObject::FindShapeByName(void *name)
{
    ShapeRef result;
    unsigned count = actors.size();
    for (unsigned i = 0; i < count; ++i)
    {
        PhysicsActor *&actor = actors[i];
        result.ptr = actor->FindShapeByName(name).Get();
        if (result.ptr)
            break;
    }
    return result;
}

// From src/Physics/0x00839220_Physics_PhysicsObject_GetMemoryFootprint.cpp
// FUNCTION: 0x00839220
void Physics::PhysicsObject::GetMemoryFootprint(int *bytes, int *other)
{
    int *out = bytes;
    *out = 0;
    *other = 0;
    *out += sizeof(*this);
    int n = actors.size();
    for (int i = 0; i < n; ++i)
    {
        int size, cur;
        actors[i]->GetMemoryFootprint(&size, &cur);
        *out = size + *out;
        *other = cur + *other;
    }
}

// From src/Physics/0x008392B0_Physics_PhysicsObject_FindActorByName.cpp
// FUNCTION: 0x008392B0
void *Physics::PhysicsObject::FindActorByName(const ECBase::ECString &name)
{
    for (unsigned int i = 0; i < actors.size(); ++i)
    {
        if (actors.GetAt(i)[0]->GetName()->operator==(name))
            return *actors.GetAt(i);
    }
    return 0;
}

// From src/Physics/0x00839340_Physics_PhysicsObject_SetRoomId.cpp
// FUNCTION: 0x00839340
void Physics::PhysicsObject::SetRoomId(int roomId)
{
    unsigned i = 0;
    while (i < actors.size())
    {
        (*actors.GetAt(i))->SetRoomId(roomId);
        ++i;
    }
}

// From src/Physics/0x008393B0_Physics_PhysicsObject_SetPosition.cpp
// FUNCTION: 0x008393B0
void Physics::PhysicsObject::SetPosition(float *pos)
{
    if (!actors.empty())
    {
        PhysicsActor **it = actors.positionBegin();
        while (it != actors.positionEnd())
        {
            if (!((Physics::PhysicsActor *)*it)->IsKinematic())
                ((Physics::PhysicsActor *)*it)->SetGlobalPosition(pos);
            it = it + 1;
        }
    }
}

// From src/Physics/0x00839470_Physics_PhysicsObject_SetOrientation.cpp
// FUNCTION: 0x00839470
void Physics::PhysicsObject::SetOrientation(Quaternion *q, Quaternion *other)
{
    PhysicsObjectStorage::vector<PhysicsActor *> &v = actors;
    if (!v.empty())
    {
        struct Pair
        {
            Quaternion conj;
            Quaternion r;
            __forceinline Pair(Quaternion *q, Quaternion *other)
            {
                Quaternion::Multiply(&r, *q, *other->Conjugate(&conj));
            }
        };
        Pair local(q, other);

        local.r.Normalize();
        PhysicsActor **it = v.orientationBegin();
        while (it != v.orientationEnd(*(PhysicsActor * *volatile *)&local.conj.y))
        {
            if (!(*it)->IsKinematic())
                (*it)->SetGlobalOrientation(&local.r);
            ++it;
        }
    }
}

// From src/Physics/0x00839560_Physics_PhysicsObject_CreateLinkedObjects.cpp
// FUNCTION: 0x00839560
void Physics::PhysicsObject::CreateLinkedObjects()
{
    PhysicsActor **it = actors.firstPtr();
    while (it != actors.endPtr())
    {
        (*it)->CreateLinkedObjects();
        ++it;
    }
}

// From src/Physics/0x00839600_Physics_PhysicsObject_AttachCloths.cpp
// FUNCTION: 0x00839600
void Physics::PhysicsObject::AttachCloths()
{
    PhysicsCloth **it = cloths.firstPtr();
    while (it != cloths.endPtr())
    {
        (*it)->AttachToShapes();
        ++it;
    }
}

// From src/Physics/0x008396A0_Physics_PhysicsObject_SetKinematic.cpp
// FUNCTION: 0x008396A0
void Physics::PhysicsObject::SetKinematic()
{
    Physics::PhysicsActor **b;
    Physics::PhysicsActor **f = actors.RawFirst();
    Physics::PhysicsActorVec *v = &actors;
    if ((f == 0 ? 0 : v->RawLast() - f) != 0)
    {
        if (f > v->RawLast())
            _invalid_parameter_noinfo();
        if (!(f < v->RawLast()))
            _invalid_parameter_noinfo();
        b = f;
    }
    else
    {
        b = 0;
    }
    for (;;)
    {
        Physics::PhysicsActor **e;
        if ((v->RawFirst() == 0 ? 0 : v->RawLast() - v->RawFirst()) != 0)
        {
            Physics::PhysicsActor **end = v->RawLast();
            if (v->RawFirst() > end)
                _invalid_parameter_noinfo();
            Physics::PhysicsActorVec::Iter it(v, end);
            e = &*(it - 1) + 1;
        }
        else
        {
            e = 0;
        }
        if (b == e)
            break;
        (*b)->SetKinematic(true);
        ++b;
    }
}

// From src/Physics/0x00839740_Physics_PhysicsObject_SetDynamic.cpp
// FUNCTION: 0x00839740
void Physics::PhysicsObject::SetDynamic()
{
    Physics::PhysicsActor **b;
    Physics::PhysicsActor **f = actors.RawFirst();
    Physics::PhysicsActorVec *v = &actors;
    if ((f == 0 ? 0 : v->RawLast() - f) != 0)
    {
        if (f > v->RawLast())
            _invalid_parameter_noinfo();
        if (!(f < v->RawLast()))
            _invalid_parameter_noinfo();
        b = f;
    }
    else
    {
        b = 0;
    }
    for (;;)
    {
        Physics::PhysicsActor **e;
        if ((v->RawFirst() == 0 ? 0 : v->RawLast() - v->RawFirst()) != 0)
        {
            Physics::PhysicsActor **end = v->RawLast();
            if (v->RawFirst() > end)
                _invalid_parameter_noinfo();
            Physics::PhysicsActorVec::Iter it(v, end);
            e = &*(it - 1) + 1;
        }
        else
        {
            e = 0;
        }
        if (b == e)
            break;
        if ((*b)->Slot32() != 1)
            (*b)->SetKinematic(false);
        ++b;
    }
}

// From src/Physics/0x008397F0_Physics_PhysicsObject_AddGroupsMaskBits.cpp
// FUNCTION: 0x008397F0
void Physics::PhysicsObject::AddGroupsMaskBits(unsigned int bits)
{
    Physics::PhysicsActor **b;
    Physics::PhysicsActor **f = actors.RawFirst();
    Physics::PhysicsActorVec *v = &actors;
    if ((f == 0 ? 0 : v->RawLast() - f) != 0)
    {
        if (f > v->RawLast())
            _invalid_parameter_noinfo();
        if (!(f < v->RawLast()))
            _invalid_parameter_noinfo();
        b = f;
    }
    else
    {
        b = 0;
    }
    for (;;)
    {
        Physics::PhysicsActor **e;
        if ((v->RawFirst() == 0 ? 0 : v->RawLast() - v->RawFirst()) != 0)
        {
            Physics::PhysicsActor **end = v->RawLast();
            if (v->RawFirst() > end)
                _invalid_parameter_noinfo();
            Physics::PhysicsActorVec::Iter it(v, end);
            e = &*(it - 1) + 1;
        }
        else
        {
            e = 0;
        }
        if (b == e)
            break;
        (*b)->SetGroupsMaskBits(bits, true);
        ++b;
    }
}

// From src/Physics/0x008398A0_Physics_PhysicsObject_SetGroupsMask.cpp
// FUNCTION: 0x008398A0
void Physics::PhysicsObject::SetGroupsMask(unsigned int mask)
{
    Physics::PhysicsActor **begin;
    Physics::PhysicsActor **end;
    actors.GetRange(&begin, &end);
    Physics::PhysicsActor **it = begin;
    Physics::PhysicsActor **last = end;
    for (; it != last; ++it)
        (*it)->SetGroupsMask(mask);
}

// a character, or 0 past the end (the inline read the exe has: index against
// the length, then the buffer)
static __forceinline wchar_t CharAt(const ECBase::ECString &s, unsigned i)
{
    if (i <= s.size())
        return s.c_str()[i];
    return 0;
}

// From src/Physics/0x008398F0_Physics_PhysicsObject_FindActorByLooseName.cpp
// FUNCTION: 0x008398F0
Physics::PhysicsActor *Physics::PhysicsObject::FindActorByLooseName(const ECBase::ECString &name)
{
    for (PhysicsObjectStorage::vector<PhysicsActor *>::iterator it = actors.begin(); it != actors.end(); ++it)
    {
        const ECBase::ECString &a = *(*it)->GetName();
        unsigned len = name.size();
        if (len == a.size() && len != 0)
        {
            bool matched = true;
            for (unsigned i = 0; i < len; ++i)
            {
                if (CharAt(a, i) != CharAt(name, i))
                {
                    if (i + 1 == len || CharAt(a, i + 1) != L'.' || CharAt(name, i + 1) != L'.' ||
                        !isdigit(CharAt(a, i)) || !isdigit(CharAt(name, i)))
                    {
                        matched = false;
                        break;
                    }
                }
            }
            if (matched)
                return *it;
        }
    }
    return 0;
}

// From
// src/Physics/0x00839AE0_Physics_PhysicsObject_DisableCollisionsBetweenActors.cpp
// FUNCTION: 0x00839AE0
void Physics::PhysicsObject::DisableCollisionsBetweenActors()
{
    if (!scene)
        return;
    NxScene *nx = scene->nxScene;
    if (!nx)
        return;
    for (PhysicsObjectStorage::vector<PhysicsActor *>::iterator i = actors.begin(); i != actors.end(); ++i)
    {
        for (PhysicsObjectStorage::vector<PhysicsActor *>::iterator j = actors.begin(); j != actors.end(); ++j)
        {
            if (i != j)
            {
                NxActor *a = (*i)->GetNxActor(0);
                NxActor *b = (*j)->GetNxActor(0);
                nx->setActorPairFlags(*a, *b, 1);
            }
        }
    }
}

// From src/Physics/0x00839BD0_Physics_PhysicsObject_ReleaseActor.cpp
// FUNCTION: 0x00839BD0
void Physics::PhysicsObject::ReleaseActor(void *actor)
{
    PhysicsActor *v = (PhysicsActor *)actor;
    actors.RemoveValue(v);
    scene->QueueObjectRelease(actor);
}

// From src/Physics/0x00839C00_Physics_PhysicsObject_RemoveActor.cpp
// FUNCTION: 0x00839C00
void Physics::PhysicsObject::RemoveActor(void *actor)
{
    PhysicsActor *value = (PhysicsActor *)actor;
    actors.RemoveValue(value);
}

// FUNCTION: 0x00839C20
void Physics::PhysicsObject::ReleaseCloth(PhysicsCloth *cloth)
{
    PhysicsCloth *value = cloth;
    cloths.RemoveValue(value);
    if (cloth)
        delete cloth;
}

// From src/Physics/0x00839C50_Physics_PhysicsObject_PhysicsObject.cpp
// FUNCTION: 0x00839C50
Physics::PhysicsObject::~PhysicsObject()
{
    while (actors.size())
        scene->QueueObjectRelease((void *)actors.front());
    for (PhysicsCloth **it = cloths.GetData(); it != cloths.GetEnd(); ++it)
        scene->QueueClothRelease(*it);
    cloths.Clear(false);
}

// From src/Physics/0x00839DA0_Physics_PhysicsObject_CreateActor.cpp
// FUNCTION: 0x00839DA0
Physics::PhysicsActor *Physics::PhysicsObject::CreateActor(Physics::RigidBodyPrototype *desc,
                                                           const ECBase::ECString &name, bool flag)
{
    PhysicsObject *self = this;
    RigidBodyPrototype *prototype = desc;
    bool skip = false;
    if (prototype->bodyType == 2 && self->scene->GetPromoteStaticToKinematic())
    {
        unsigned int n = prototype->shapes.size();
        unsigned int i = 0;
        if (n > 0)
        {
            do
            {
                ShapePrototype **p = &prototype->shapes[i];
                if ((*p)->kind == 6)
                {
                    skip = true;
                    break;
                }
                i = i + 1;
            } while (i < n);
        }
        if (!skip)
            prototype->bodyType = 1;
    }

    PhysicsActor *const actor = new PhysicsActor((int)self, (int)self->scene);

    return FinishCreateActor((unsigned int)actor, self, prototype, (int)&name, flag);
}

// From src/Physics/0x00839F10_Physics_PhysicsObject_CreateCloth.cpp
// FUNCTION: 0x00839F10
Physics::PhysicsCloth *Physics::PhysicsObject::CreateCloth(ClothDesc *desc, Physics::PhysicsCloth *arg2, void *meshData)
{
    void *node = owner->FindSimulatableNodeByName(reinterpret_cast<const ECBase::ECString *>(arg2));
    PhysicsCloth *c = new PhysicsCloth(desc, meshData, this, node);
    meshData = c;
    return Finalize((PhysicsCloth *)meshData, desc, &cloths);
}

// From src/Physics/0x00839FC0_Physics_PhysicsObject_GetActorNames.cpp
// FUNCTION: 0x00839FC0
unsigned int Physics::PhysicsObject::GetActorNames(ECBase::ECDynArray<ECBase::ECString> *names)
{
    for (PhysicsActor **it = VecBegin(actors); it != VecEnd(actors); ++it)
        names->push_back(*(*it)->GetName());
    return names->size();
}

// Folded with Stub::SetDword_0x28 (0x0054F750).
void Physics::PhysicsObject::SetOwner(void *o)
{
    owner = static_cast<ISimulatable *>(o);
}

// Folded with G2DA::GetColumnCount (0x004ECF70).
int Physics::PhysicsObject::GetColumnCount()
{
    return unk2C;
}

// Folded with Stub::SetDword_0x2c (0x005552B0).
void Physics::PhysicsObject::SetUnk2C(int value)
{
    unk2C = value;
}
