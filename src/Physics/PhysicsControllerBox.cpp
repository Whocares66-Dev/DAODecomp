#include "Physics/PhysicsControllerBox.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"
#pragma push_macro("min")
#pragma push_macro("max")
#undef min
#undef max
#include <NxController.h>
#include <NxBoxController.h>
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

// From
// src/Physics/0x008381A0_Physics_PhysicsControllerBox_PhysicsControllerBox.cpp
// FUNCTION: 0x008381A0
Physics::PhysicsControllerBox::PhysicsControllerBox(PhysicsScene *scene, ::NxController *controller)
    : scene(scene), controller(controller), collidingDown(true), collidingSides(false), collidingUp(false),
      collisionEnabled(true)
{
    *(int *)controller->getUserData() = (int)this;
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
