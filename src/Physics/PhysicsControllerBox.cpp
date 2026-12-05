// The original translation unit of the object 0x00837C00..0x00838CF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#ifndef WIN32
#define WIN32
#endif
#pragma include_alias("NxMat34.h", "../../foundation/include/NxMat34.h")
#include <NxPhysics.h>
#include "ECBase/ECString.h"
#include "GraphicsStructures/Object.h"
#include "Physics/PhysicsActor.h"
#include "Physics/PhysicsNxActorVariableSet.h"
#include "Physics/PhysicsNxClothVariableSet.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxController.h>
#pragma pop_macro("max")
#pragma pop_macro("min")

namespace Physics
{
NxVec3 __cdecl ToNxVec3(const float *src);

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

#include "Physics/PhysicsControllerBox.h"
#include "Physics/PhysicsControllerHitReport.h"
#include <NxBoxController.h>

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

namespace Physics
{
int __cdecl ToNxControllerAction(int *action);

void *__cdecl FromNxControllerShapeHit(void *out, const NxControllerShapeHit *hit);

unsigned long long __cdecl FromNxControllersHit(const NxControllersHit *hit);
} // namespace Physics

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

// FUNCTION: 0x00837CC0
void Physics::PhysicsControllerCapsule::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x14;
}

// FUNCTION: 0x00837CE0
void Physics::PhysicsControllerCapsule::QueueRelease()
{
    scene->QueueControllerRelease(this);
    collidingDown = 0;
    collidingSides = 0;
    collidingUp = 0;
}

// FUNCTION: 0x00837D00
void Physics::PhysicsControllerCapsule::SetCollision(unsigned char enabled)
{
    collisionEnabled = enabled;
    shape->SetCollision(enabled);
}

// FUNCTION: 0x00837D20
bool Physics::PhysicsControllerCapsule::GetCollision(int a0)
{
    return isCollisionEnabled;
}

// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    unk4 = 0;
}

// the exe folds this trivial body with Stub::ReturnZero (0x004137B0)
int Physics::PhysicsControllerCapsule::vf08()
{
    return 0;
}

Physics::PhysicsControllerCapsule::~PhysicsControllerCapsule()
{
}

// From
// src/Physics/0x00837D60_Physics_PhysicsControllerCapsule_PhysicsControllerCapsule.cpp
// FUNCTION: 0x00837D60
Physics::PhysicsControllerCapsule::PhysicsControllerCapsule(PhysicsScene *s, IPhysicsControllerShape *sh)
    : scene(s), shape(sh), collidingDown(1), collisionEnabled(1)
{
    collidingSides = 0;
    collidingUp = 0;
    void **slot = (void **)sh->GetUserData();
    *slot = this;
}

// From
// src/Physics/0x00837DD0_Physics_PhysicsControllerCapsule_SetStepOffset.cpp
// FUNCTION: 0x00837DD0
void Physics::PhysicsControllerCapsule::SetStepOffset(float offset)
{
    scene->mutex.Lock(-1);
    PhysicsManager *m = PhysicsManager::Get();
    m->Lock(1);
    shape->SetStepOffset(offset);
    PhysicsScene *s = scene;
    m = PhysicsManager::Get();
    m->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x00837E20_Physics_PhysicsControllerCapsule_ReportSceneChanged.cpp
// FUNCTION: 0x00837E20
void Physics::PhysicsControllerCapsule::ReportSceneChanged()
{
    shape->ReportSceneChanged();
    PhysicsScene *s = scene;
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// From src/Physics/0x00837E50_Physics_PhysicsControllerCapsule_GetRadius.cpp
// FUNCTION: 0x00837E50
float Physics::PhysicsControllerCapsule::GetRadius()
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    float r = shape->GetRadius();
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return r;
}

// From src/Physics/0x00837EA0_Physics_PhysicsControllerCapsule_SetRadius.cpp
// FUNCTION: 0x00837EA0
bool Physics::PhysicsControllerCapsule::SetRadius(float r)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    bool result = shape->SetRadius(r);
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}

// From src/Physics/0x00837F00_Physics_PhysicsControllerCapsule_GetHeight.cpp
// FUNCTION: 0x00837F00
float Physics::PhysicsControllerCapsule::GetHeight()
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(true);
    float h = shape->GetHeight();
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return h;
}

// From src/Physics/0x00837F50_Physics_PhysicsControllerCapsule_SetHeight.cpp
// FUNCTION: 0x00837F50
bool Physics::PhysicsControllerCapsule::SetHeight(float h)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(true);
    bool ok = shape->SetHeight(h);
    PhysicsScene *s = scene;
    PhysicsManager *mgr2 = PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
    return ok;
}

// From
// src/Physics/0x00837FB0_Physics_PhysicsControllerCapsule_SetUserObject.cpp
// FUNCTION: 0x00837FB0
void Physics::PhysicsControllerCapsule::SetUserObject(void *userObject)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    shape->GetUserData()->sub.SetUserObject(userObject);
    PhysicsScene *sc = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    sc->mutex.Unlock();
}

// From
// src/Physics/0x00838010_Physics_PhysicsControllerCapsule_GetUserObject.cpp
// FUNCTION: 0x00838010
void *Physics::PhysicsControllerCapsule::GetUserObject()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    Holder *h = shape->GetUserData();
    void *result = h->sub.GetUserObject();
    PhysicsScene *s = scene;
    Physics::PhysicsManager *mgr2 = Physics::PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
    return result;
}

// From
// src/Physics/0x00838070_Physics_PhysicsControllerCapsule_SetActorUserData.cpp
// FUNCTION: 0x00838070
void Physics::PhysicsControllerCapsule::SetActorUserData(void *userData)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    ActorUserData *d = (ActorUserData *)shape->GetActor();
    d->userData = userData;
    PhysicsScene *s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x008380C0_Physics_PhysicsControllerCapsule_SetActorGroup.cpp
// FUNCTION: 0x008380C0
void Physics::PhysicsControllerCapsule::SetActorGroup(int group)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    Physics::CapsuleNxActor *actor = shape->GetActor();
    actor->SetActorGroup(group);
    Physics::PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x00838120_Physics_PhysicsControllerCapsule_SetGroupsMask.cpp
// FUNCTION: 0x00838120
void Physics::PhysicsControllerCapsule::SetGroupsMask(unsigned int mask)
{
    SetMaskArgs args;
    args.w0 = mask;
    args.w1 = 0;
    args.w2 = 0;
    args.w3 = 0;
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    MaskSource *src = (MaskSource *)shape->GetActor();
    MaskHolder *holder = src->GetMaskHolder();
    holder->target->SetGroupsMaskBits(&args);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x008381A0_Physics_PhysicsControllerBox_PhysicsControllerBox.cpp
// FUNCTION: 0x008381A0
Physics::PhysicsControllerBox::PhysicsControllerBox(PhysicsScene *scene, ::NxController *controller)
    : scene(scene), controller(controller), collidingDown(true), collidingSides(false), collidingUp(false),
      collisionEnabled(true)
{
    *(int *)controller->getUserData() = (int)this;
}

// From
// src/Physics/0x00838220_Physics_PhysicsControllerCapsule_IsCollidingSides.cpp
// FUNCTION: 0x00838220
bool Physics::PhysicsControllerCapsule::IsCollidingSides()
{
    return isCollidingSides;
}

// From
// src/Physics/0x00838230_Physics_PhysicsControllerCapsule_IsCollidingUp.cpp
// FUNCTION: 0x00838230
bool Physics::PhysicsControllerCapsule::IsCollidingUp()
{
    return isCollidingUp;
}

// From src/Physics/0x00838240_Physics_PhysicsControllerCapsule_Move.cpp
// FUNCTION: 0x00838240
void Physics::PhysicsControllerCapsule::Move(float *p, unsigned int a2, float a3, unsigned char *a4, float a5,
                                             unsigned int *a6)
{
    if (collisionEnabled != 0)
    {
        NxGroupsMask f;
        if (a6 != 0)
        {
            f.bits0 = *a6;
        }
        else
        {
            f.bits0 = 0;
        }
        f.bits1 = 0;
        f.bits2 = 0;
        f.bits3 = 0;
        scene->PushFilter(true, f, f);
        scene->PushFilterOps(0, 0, 0);
        ((::NxController *)shape)->move(ToNxVec3(p), a2, a3, *(NxU32 *)a4, a5, &f);
        collidingDown = (*a4 >> 2) & 1;
        collidingSides = *a4 & 1;
        collidingUp = (*a4 >> 1) & 1;
        scene->PopFilter();
        scene->PopFilterOps();
    }
}

// From src/Physics/0x00838310_Physics_PhysicsControllerCapsule_SetPosition.cpp
// FUNCTION: 0x00838310
bool Physics::PhysicsControllerCapsule::SetPosition(const float *pos)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    double buf[3];
    bool result = shape->SetPosition(Physics::ToNxExtendedVec3(buf, pos));
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}

// From
// src/Physics/0x00838380_Physics_PhysicsControllerCapsule_GetDebugPosition.cpp
// FUNCTION: 0x00838380
float *Physics::PhysicsControllerCapsule::GetDebugPosition(float *dst)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int *src = shape->GetDebugPosition();
    DebugPosBuf buf;
    buf.d0 = src[0];
    buf.d1 = src[1];
    buf.d2 = src[2];
    buf.d3 = src[3];
    buf.d4 = src[4];
    buf.d5 = src[5];
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    Physics::ToNxVec3FromDoubles(dst, (const double *)&buf);
    return dst;
}

// From
// src/Physics/0x00838410_Physics_PhysicsControllerCapsule_SetCollisionEnabled.cpp
// FUNCTION: 0x00838410
void Physics::PhysicsControllerCapsule::SetCollisionEnabled(int enabled)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    shape->SetCollision(enabled);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x00838460_Physics_PhysicsControllerCapsule_SetInteraction.cpp
// FUNCTION: 0x00838460
void Physics::PhysicsControllerCapsule::SetInteraction(int value)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    shape->SetInteraction(value);
    PhysicsScene *s = scene;
    Physics::PhysicsManager *mgr2 = Physics::PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x008384B0_Physics_PhysicsControllerCapsule_GetInteraction.cpp
// FUNCTION: 0x008384B0
int Physics::PhysicsControllerCapsule::GetInteraction()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int result = shape->GetInteraction();
    Physics::PhysicsScene *s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
    return result;
}

// From src/Physics/0x00838500_Physics_PhysicsControllerBox_GetExtents.cpp
// FUNCTION: 0x00838500
NxVec3 Physics::PhysicsControllerBox::GetExtents()
{
    this->scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    const NxVec3 &e = this->shape->getExtents();
    float src[3];
    src[0] = e.x;
    PhysicsScene *d = this->scene;
    src[1] = e.y;
    src[2] = e.z;
    Physics::PhysicsManager::Get()->Unlock();
    d->mutex.Unlock();
    return Physics::ToNxVec3(src);
}

// From src/Physics/0x00838580_Physics_PhysicsControllerBox_SetExtents.cpp

namespace Physics
{
// FUNCTION: 0x00838580
bool PhysicsControllerBox::SetExtents(float *extents)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    bool r = shape->setExtents(ToNxVec3(extents));
    PhysicsScene *h = scene;
    PhysicsManager::Get()->Unlock();
    h->mutex.Unlock();
    return r;
}

} // namespace Physics

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int Physics::PhysicsControllerBox::GetType()
{
    return 1;
}

Physics::PhysicsControllerBox::~PhysicsControllerBox()
{
}

// The remaining virtuals are identical to PhysicsControllerCapsule and folded by /OPT:ICF.
void Physics::PhysicsControllerBox::GetMemoryFootprint(int *size, int *extra)
{
    *size = 0;
    *extra = 0;
    *size += 0x14;
}

void Physics::PhysicsControllerBox::QueueRelease()
{
    scene->QueueControllerRelease(this);
    collidingDown = 0;
    collidingSides = 0;
    collidingUp = 0;
}

void Physics::PhysicsControllerBox::SetCollision(unsigned char enabled)
{
    collisionEnabled = enabled;
    ((IPhysicsControllerShape *)shape)->SetCollision(enabled);
}

bool Physics::PhysicsControllerBox::GetCollision(int a0)
{
    return isCollisionEnabled;
}

void Physics::PhysicsControllerBox::SetStepOffset(float offset)
{
    scene->mutex.Lock(-1);
    PhysicsManager *m = PhysicsManager::Get();
    m->Lock(1);
    ((IPhysicsControllerShape *)shape)->SetStepOffset(offset);
    PhysicsScene *s = scene;
    m = PhysicsManager::Get();
    m->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::ReportSceneChanged()
{
    ((IPhysicsControllerShape *)shape)->ReportSceneChanged();
    PhysicsScene *s = scene;
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetUserObject(void *userObject)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    ((IPhysicsControllerShape *)shape)->GetUserData()->sub.SetUserObject(userObject);
    PhysicsScene *sc = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    sc->mutex.Unlock();
}

void *Physics::PhysicsControllerBox::GetUserObject()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    Holder *h = ((IPhysicsControllerShape *)shape)->GetUserData();
    void *result = h->sub.GetUserObject();
    PhysicsScene *s = scene;
    Physics::PhysicsManager *mgr2 = Physics::PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
    return result;
}

void Physics::PhysicsControllerBox::SetActorUserData(void *userData)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    ActorUserData *d = (ActorUserData *)((IPhysicsControllerShape *)shape)->GetActor();
    d->userData = userData;
    PhysicsScene *s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetActorGroup(int group)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    Physics::CapsuleNxActor *actor = ((IPhysicsControllerShape *)shape)->GetActor();
    actor->SetActorGroup(group);
    Physics::PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetGroupsMask(unsigned int mask)
{
    SetMaskArgs args;
    args.w0 = mask;
    args.w1 = 0;
    args.w2 = 0;
    args.w3 = 0;
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    MaskSource *src = (MaskSource *)((IPhysicsControllerShape *)shape)->GetActor();
    MaskHolder *holder = src->GetMaskHolder();
    holder->target->SetGroupsMaskBits(&args);
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

bool Physics::PhysicsControllerBox::IsCollidingDown()
{
    return collidingDown;
}

bool Physics::PhysicsControllerBox::IsCollidingSides()
{
    return collidingSides;
}

bool Physics::PhysicsControllerBox::IsCollidingUp()
{
    return collidingUp;
}

void Physics::PhysicsControllerBox::Move(float *p, unsigned int a2, float a3, unsigned char *a4, float a5,
                                         unsigned int *a6)
{
    if (collisionEnabled != 0)
    {
        NxGroupsMask f;
        if (a6 != 0)
        {
            f.bits0 = *a6;
        }
        else
        {
            f.bits0 = 0;
        }
        f.bits1 = 0;
        f.bits2 = 0;
        f.bits3 = 0;
        scene->PushFilter(true, f, f);
        scene->PushFilterOps(0, 0, 0);
        shape->move(ToNxVec3(p), a2, a3, *(NxU32 *)a4, a5, &f);
        collidingDown = ((*a4 >> 2) & 1) != 0;
        collidingSides = (*a4 & 1) != 0;
        collidingUp = ((*a4 >> 1) & 1) != 0;
        scene->PopFilter();
        scene->PopFilterOps();
    }
}

bool Physics::PhysicsControllerBox::SetPosition(const float *pos)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    double buf[3];
    bool result = ((IPhysicsControllerShape *)shape)->SetPosition(Physics::ToNxExtendedVec3(buf, pos));
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}

float *Physics::PhysicsControllerBox::GetDebugPosition(float *dst)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int *src = ((IPhysicsControllerShape *)shape)->GetDebugPosition();
    DebugPosBuf buf;
    buf.d0 = src[0];
    buf.d1 = src[1];
    buf.d2 = src[2];
    buf.d3 = src[3];
    buf.d4 = src[4];
    buf.d5 = src[5];
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    Physics::ToNxVec3FromDoubles(dst, (const double *)&buf);
    return dst;
}

void Physics::PhysicsControllerBox::SetCollisionEnabled(int enabled)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    ((IPhysicsControllerShape *)shape)->SetCollision(enabled);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetInteraction(int value)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    ((IPhysicsControllerShape *)shape)->SetInteraction(value);
    PhysicsScene *s = scene;
    Physics::PhysicsManager *mgr2 = Physics::PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
}

int Physics::PhysicsControllerBox::GetInteraction()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    int result = ((IPhysicsControllerShape *)shape)->GetInteraction();
    Physics::PhysicsScene *s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
    return result;
}

void Physics::PhysicsControllerBox::SetTrigger(int trigger)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    CapsuleNxObject *body = (CapsuleNxObject *)((IPhysicsControllerShape *)shape)->GetActor();
    CapsuleNxObject *obj = *body->GetHandle();
    obj->SetFlag(7, trigger);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetShapesGroup(int arg)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    CapsuleNxActor *actor = ((IPhysicsControllerShape *)shape)->GetActor();
    IPhysicsShape **shapes;
    unsigned int count = actor->GetNbShapes();
    actor = ((IPhysicsControllerShape *)shape)->GetActor();
    shapes = actor->GetShapes();
    unsigned int i;
    i = count;
    while (i--)
    {
        shapes[i]->SetGroup(arg);
    }
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

::NxBoxController *Physics::PhysicsControllerBox::GetNxBoxController()
{
    return (::NxBoxController *)controller;
}

// From src/Physics/0x008385F0_Physics_PhysicsControllerCapsule_SetTrigger.cpp
// FUNCTION: 0x008385F0
void Physics::PhysicsControllerCapsule::SetTrigger(int trigger)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    CapsuleNxObject *body = (CapsuleNxObject *)shape->GetActor();
    CapsuleNxObject *obj = *body->GetHandle();
    obj->SetFlag(7, trigger);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

// From
// src/Physics/0x00838650_Physics_PhysicsControllerCapsule_SetShapesGroup.cpp
// FUNCTION: 0x00838650
void Physics::PhysicsControllerCapsule::SetShapesGroup(int arg)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    CapsuleNxActor *actor = shape->GetActor();
    IPhysicsShape **shapes;
    unsigned int count = actor->GetNbShapes();
    actor = shape->GetActor();
    shapes = actor->GetShapes();
    unsigned int i;
    i = count;
    while (i--)
    {
        shapes[i]->SetGroup(arg);
    }
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

// Folded with Physics::PhysicsControllerBox::IsCollidingDown (0x00838210).
bool Physics::PhysicsControllerCapsule::IsCollidingDown()
{
    return isCollidingDown;
}

// Folded with Physics::PhysicsControllerBox::GetNxBoxController.
Physics::IPhysicsControllerShape *Physics::PhysicsControllerCapsule::GetNxCapsuleController()
{
    return shape;
}

// From src/Physics/0x00838700_Physics_PhysicsNxClothVariableSet_Apply.cpp
// FUNCTION: 0x00838700
template <> void Physics::PhysicsNxClothVariableSet<float>::Apply()
{
    switch (parameter)
    {
    case 0:
        nxCloth->setThickness(value);
        return;
    case 1:
        nxCloth->setBendingStiffness(value);
        return;
    case 2:
        nxCloth->setStretchingStiffness(value);
        return;
    case 3:
        nxCloth->setDampingCoefficient(value);
        return;
    case 4:
        nxCloth->setFriction(value);
        return;
    case 5:
        nxCloth->setPressure(value);
        return;
    case 6:
        nxCloth->setTearFactor(value);
        return;
    case 7:
        nxCloth->setCollisionResponseCoefficient(value);
        return;
    case 8:
    case 9:
        nxCloth->setAttachmentResponseCoefficient(value);
        return;
    case 11:
        nxCloth->setSleepLinearVelocity(value);
        return;
    case 12:
    case 13:
    case 14: {
        NxVec3 v = nxCloth->getExternalAcceleration();

        switch (parameter)
        {
        case 12:
            v.x = value;
            break;
        case 13:
            v.y = value;
            break;
        case 14:
            v.z = value;
            break;
        }

        nxCloth->setExternalAcceleration(v);
    }
        return;
    }
}
template class Physics::PhysicsNxClothVariableSet<float>;

extern bool g_physicsReportErrors;

namespace Physics
{

PhysicsActor *__cdecl GetActorOwner(NxActor *actor);

template <class T> bool PhysicsNxActorVariableSet<T>::IsActorVariableSet()
{
    return true;
}
template <class T> NxActor *PhysicsNxActorVariableSet<T>::GetNxActor()
{
    return nxActor;
}

template <class T> bool PhysicsNxActorVariableSet<T>::IsActorPositionSet()
{
    return false;
}
template <class T> bool PhysicsNxActorVariableSet<T>::IsActorOrientationSet()
{
    return false;
}
template <class T> bool PhysicsNxActorVariableSet<T>::IsActorPoseSet()
{
    return false;
}
template <> bool PhysicsNxActorVariableSet<NxVec3>::IsActorPositionSet()
{
    return true;
}
template <> bool PhysicsNxActorVariableSet<NxQuat>::IsActorOrientationSet()
{
    return true;
}
template <> bool PhysicsNxActorVariableSet<NxMat34>::IsActorPoseSet()
{
    return true;
}

// Emit all three vftables and their RTTI.
template PhysicsNxActorVariableSet<NxVec3>::PhysicsNxActorVariableSet();
template PhysicsNxActorVariableSet<NxQuat>::PhysicsNxActorVariableSet();
template PhysicsNxActorVariableSet<NxMat34>::PhysicsNxActorVariableSet();

template <class T> bool PhysicsNxActorVariableSet<T>::ShouldSkipApply()
{
    if (nxActor->isDynamic())
    {
        return false;
    }
    ECBase::ECString description;
    PhysicsActor *owner = static_cast<PhysicsActor *>(GetActorOwner(nxActor));
    if (owner != 0)
    {
        if (owner->GetOwnerSimulatable() != 0)
        {
            if (owner->GetOwnerSimulatable()->GetAnimatable() != 0)
            {
                Graphics::IAnimatable *animatable = owner->GetOwnerSimulatable()->GetAnimatable();
                GraphicsStructures::Object *object = static_cast<GraphicsStructures::Object *>(animatable);
                // IBaseObject slot 2 returns the model name at Object +0x14.
                description = *static_cast<ECBase::ECString *>(object->slot02());
            }
        }
    }
    return true;
}

// FUNCTION: 0x008388B0 Physics::PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply
template bool PhysicsNxActorVariableSet<NxVec3>::ShouldSkipApply();

template <class T> void PhysicsNxActorVariableSet<T>::MuteErrors()
{
    if (!nxActor->isDynamic() && muteErrors)
    {
        g_physicsReportErrors = false;
    }
}

template <class T> void PhysicsNxActorVariableSet<T>::UnmuteErrors()
{
    if (!nxActor->isDynamic() && muteErrors)
    {
        g_physicsReportErrors = true;
    }
}

// FUNCTION: 0x008389A0 Physics::PhysicsNxActorVariableSet<NxVec3>::MuteErrors
template void PhysicsNxActorVariableSet<NxVec3>::MuteErrors();

// FUNCTION: 0x008389C0 Physics::PhysicsNxActorVariableSet<NxVec3>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxVec3>::UnmuteErrors();

// FUNCTION: 0x008389E0 Physics::PhysicsNxActorVariableSet<NxQuat>::MuteErrors
template void PhysicsNxActorVariableSet<NxQuat>::MuteErrors();

// FUNCTION: 0x00838A00 Physics::PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxQuat>::UnmuteErrors();

// FUNCTION: 0x00838A20 Physics::PhysicsNxActorVariableSet<NxMat34>::MuteErrors
template void PhysicsNxActorVariableSet<NxMat34>::MuteErrors();

// FUNCTION: 0x00838A40 Physics::PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors
template void PhysicsNxActorVariableSet<NxMat34>::UnmuteErrors();

// FUNCTION: 0x00838A60
template <> void PhysicsNxActorVariableSet<NxVec3>::Apply()
{
    if (!ShouldSkipApply())
    {
        MuteErrors();
        NxVec3 position = nxActor->getGlobalPosition();
        position.x = value.x + position.x;
        position.y = value.y + position.y;
        position.z = value.z + position.z;
        nxActor->setGlobalPosition(position);
        UnmuteErrors();
    }
}

// FUNCTION: 0x00838AD0
template <> void PhysicsNxActorVariableSet<NxQuat>::Apply()
{
    if (!ShouldSkipApply())
    {
        MuteErrors();
        NxQuat orientation = nxActor->getGlobalOrientationQuat();
        orientation = value * orientation;
        orientation.normalize();
        nxActor->setGlobalOrientationQuat(orientation);
        UnmuteErrors();
    }
}

// FUNCTION: 0x00838C50
template <> void PhysicsNxActorVariableSet<NxMat34>::Apply()
{
    if (ShouldSkipApply())
    {
        return;
    }
    MuteErrors();
    NxActor *actor = nxActor;
    if (moveGlobalPose)
    {
        actor->moveGlobalPose(value);
    }
    else
    {
        actor->setGlobalPose(value);
    }
    UnmuteErrors();
}

} // namespace Physics
