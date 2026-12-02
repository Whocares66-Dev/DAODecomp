// The original translation unit of the object 0x00837D60..0x00838CF0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

float *__cdecl ToNxVec3(float *dst, const float *src);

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

namespace Physics
{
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

float *ToNxVec3(float *dst, const float *src);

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

#include "Physics/IPhysicsTrigger.h"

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
    shape->GetUserData()->sub.SetDword_0x4(userObject);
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
    void *result = h->sub.GetDword_0x4();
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
Physics::PhysicsControllerBox::PhysicsControllerBox(PhysicsScene *scene, NxController *controller)
    : scene(scene), controller(controller), collidingDown(true), collidingSides(false), collidingUp(false),
      collisionEnabled(true)
{
    *(int *)controller->GetUserData() = (int)this;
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
        shape->Move(ToNxVec3((float *)&tmp, p), a2, a3, a4, a5, &f.a);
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
    Physics::ToNxVec3(dst, src);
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
    bool r = controller->vf3C(ToNxVec3(v, extents));
    PhysicsScene *h = scene;
    PhysicsManager::Get()->Unlock();
    h->mutex.Unlock();
    return r;
}

} // namespace Physics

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

// From src/Physics/0x00838CC0_Physics_IPhysicsTrigger_IPhysicsTrigger.cpp
// FUNCTION: 0x00838CC0
Physics::IPhysicsTrigger::~IPhysicsTrigger()
{
}
