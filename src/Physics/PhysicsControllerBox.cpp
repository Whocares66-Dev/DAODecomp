#include "Physics/PhysicsControllerBox.h"
#include "Physics/PhysicsControllerCapsule.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"

namespace Physics
{
struct Vec3
{
    float x, y, z;
};

struct FilterData
{
    unsigned int a, b, c, d;
};

NxVec3 __cdecl ToNxVec3(const float *src);
double *ToNxExtendedVec3(double *out, const float *in);
float *ToNxVec3FromDoubles(float *dst, const double *src);

class ShapeBase
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual float *vf38();
};

class NxController
{
  public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void *GetUserData(); // slot 12, NxController::getUserData
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C(float *extents);
};
} // namespace Physics

struct DebugPosBuf
{
    int d0, d1, d2, d3, d4, d5;
};

// From
// src/Physics/0x008381A0_Physics_PhysicsControllerBox_PhysicsControllerBox.cpp
// FUNCTION: 0x008381A0
Physics::PhysicsControllerBox::PhysicsControllerBox(PhysicsScene *scene, NxController *controller)
    : scene(scene), controller(controller), collidingDown(true), collidingSides(false), collidingUp(false),
      collisionEnabled(true)
{
    *(int *)controller->GetUserData() = (int)this;
}

// From src/Physics/0x00838500_Physics_PhysicsControllerBox_GetExtents.cpp
// FUNCTION: 0x00838500
float *Physics::PhysicsControllerBox::GetExtents(float *dst)
{
    float src[3];
    this->scene->mutex.Lock(-1);
    Physics::PhysicsManager::Get()->Lock(1);
    float *e = this->shape->vf38();
    src[0] = e[0];
    PhysicsScene *d = this->scene;
    src[1] = e[1];
    src[2] = e[2];
    Physics::PhysicsManager::Get()->Unlock();
    d->mutex.Unlock();
    reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&Physics::ToNxVec3)(dst, src);
    return dst;
}

// From src/Physics/0x00838580_Physics_PhysicsControllerBox_SetExtents.cpp
namespace Physics
{
// FUNCTION: 0x00838580
bool PhysicsControllerBox::SetExtents(float *extents)
{
    float v[3];
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(true);
    bool r = controller->vf3C(reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&ToNxVec3)(v, extents));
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
        Vec3 tmp;
        FilterData f;
        if (a6 != 0)
        {
            f.a = *a6;
        }
        else
        {
            f.a = 0;
        }
        f.b = 0;
        f.c = 0;
        f.d = 0;
        scene->PushFilter(true, *reinterpret_cast<const NxGroupsMask *>(&f),
                          *reinterpret_cast<const NxGroupsMask *>(&f));
        scene->PushFilterOps(0, 0, 0);
        ((IPhysicsControllerShape *)shape)
            ->Move(reinterpret_cast<float *(__cdecl *)(float *, const float *)>(&ToNxVec3)((float *)&tmp, p), a2, a3,
                   a4, a5, &f.a);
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
