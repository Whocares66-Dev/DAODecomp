// The original translation unit of the object 0x00837C00..0x008386F0 (tools/tu_map.py), functions in exe order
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
#include "Physics/PhysicsControllerBox.h"
#include "Physics/PhysicsControllerHitReport.h"
#include <NxBoxController.h>
#include <NxCapsuleController.h>
#include "Physics/NxConversions.h"

namespace Physics
{
class IActorHandle;

}

// FUNCTION: 0x00837C00
NxControllerAction Physics::PhysicsControllerHitReport::onShapeHit(const NxControllerShapeHit &hit)
{
    if (handler == 0)
        return NX_ACTION_NONE;
    ControllerShapeHit converted = FromNxControllerShapeHit(&hit);
    int action = handler->onShapeHit(&converted);
    return ToNxControllerAction(&action);
}

// FUNCTION: 0x00837C60
NxControllerAction Physics::PhysicsControllerHitReport::onControllerHit(const NxControllersHit &hit)
{
    if (handler == 0)
        return NX_ACTION_NONE;
    ControllersHit converted = FromNxControllersHit(&hit);
    int action = handler->onControllerHit(&converted);
    return ToNxControllerAction(&action);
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
void Physics::PhysicsControllerCapsule::SetCollision(bool enabled)
{
    collisionEnabled = enabled;
    shape->setCollision(enabled);
}

// FUNCTION: 0x00837D20
bool Physics::PhysicsControllerCapsule::GetCollision(int a0)
{
    return isCollisionEnabled;
}

// FUNCTION: 0x00837D30
Physics::PhysicsControllerHitReport::PhysicsControllerHitReport()
{
    handler = 0;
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
Physics::PhysicsControllerCapsule::PhysicsControllerCapsule(PhysicsScene *s, NxCapsuleController *sh)
    : scene(s), shape(sh), collidingDown(1), collisionEnabled(1)
{
    collidingSides = 0;
    collidingUp = 0;
    static_cast<ControllerHitReportBlock *>(sh->getUserData())->controller = this;
}

// From
// src/Physics/0x00837DD0_Physics_PhysicsControllerCapsule_SetStepOffset.cpp
// FUNCTION: 0x00837DD0
void Physics::PhysicsControllerCapsule::SetStepOffset(float offset)
{
    scene->mutex.Lock(-1);
    PhysicsManager *m = PhysicsManager::Get();
    m->Lock(1);
    shape->setStepOffset(offset);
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
    shape->reportSceneChanged();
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
    float r = shape->getRadius();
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
    bool result = shape->setRadius(r);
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
    float h = shape->getHeight();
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
    bool ok = shape->setHeight(h);
    PhysicsScene *s = scene;
    PhysicsManager *mgr2 = PhysicsManager::Get();
    mgr2->Unlock();
    s->mutex.Unlock();
    return ok;
}

// From
// src/Physics/0x00837FB0_Physics_PhysicsControllerCapsule_SetUserObject.cpp
// FUNCTION: 0x00837FB0
void Physics::PhysicsControllerCapsule::SetUserObject(IControllerHitHandler *userObject)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    static_cast<ControllerHitReportBlock *>(shape->getUserData())->report.SetUserObject(userObject);
    PhysicsScene *sc = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    sc->mutex.Unlock();
}

// From
// src/Physics/0x00838010_Physics_PhysicsControllerCapsule_GetUserObject.cpp
// FUNCTION: 0x00838010
Physics::IControllerHitHandler *Physics::PhysicsControllerCapsule::GetUserObject()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    ControllerHitReportBlock *h = static_cast<ControllerHitReportBlock *>(shape->getUserData());
    IControllerHitHandler *result = h->report.GetUserObject();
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
    shape->getActor()->userData = userData;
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
    NxActor *actor = shape->getActor();
    actor->setGroup(group);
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
    MaskSource *src = (MaskSource *)shape->getActor();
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
    static_cast<ControllerHitReportBlock *>(controller->getUserData())->controller = this;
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

static inline bool HasControllerFlag(unsigned int flags, NxControllerFlag flag)
{
    return (static_cast<unsigned char>(flags) & flag) != 0;
}

// From src/Physics/0x00838240_Physics_PhysicsControllerCapsule_Move.cpp
// FUNCTION: 0x00838240
void Physics::PhysicsControllerCapsule::Move(const Math::Vector4f &displacement, unsigned int activeGroups,
                                             float minDistance, unsigned int &collisionFlags, float sharpness,
                                             const unsigned int *groupsMask)
{
    if (collisionEnabled != 0)
    {
        NxGroupsMask f;
        if (groupsMask != 0)
        {
            f.bits0 = *groupsMask;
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
        shape->move(ToNxVec3(&displacement.x), activeGroups, minDistance, collisionFlags, sharpness, &f);
        collidingDown = HasControllerFlag(collisionFlags, NXCC_COLLISION_DOWN);
        collidingSides = HasControllerFlag(collisionFlags, NXCC_COLLISION_SIDES);
        collidingUp = HasControllerFlag(collisionFlags, NXCC_COLLISION_UP);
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
    NxExtendedVec3 buf;
    bool result = shape->setPosition(*Physics::ToNxExtendedVec3(&buf, pos));
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}

// From
// src/Physics/0x00838380_Physics_PhysicsControllerCapsule_GetDebugPosition.cpp
// FUNCTION: 0x00838380
Math::Vector4f *Physics::PhysicsControllerCapsule::GetDebugPosition(Math::Vector4f *dst)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    NxExtendedVec3 buf = shape->getDebugPosition();
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    Physics::ToNxVec3FromDoubles(dst, buf);
    return dst;
}

// From
// src/Physics/0x00838410_Physics_PhysicsControllerCapsule_SetCollisionEnabled.cpp
// FUNCTION: 0x00838410
void Physics::PhysicsControllerCapsule::SetCollisionEnabled(bool enabled)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    shape->setCollision(enabled);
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
    shape->setInteraction(static_cast<NxCCTInteractionFlag>(value));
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
    int result = shape->getInteraction();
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

// From src/Physics/0x008385F0_Physics_PhysicsControllerCapsule_SetTrigger.cpp
// FUNCTION: 0x008385F0
void Physics::PhysicsControllerCapsule::SetTrigger(int trigger)
{
    scene->mutex.Lock(-1);
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Lock(1);
    CapsuleNxObject *body = (CapsuleNxObject *)shape->getActor();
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
    NxActor *actor = shape->getActor();
    NxShape *const *shapes;
    unsigned int count = actor->getNbShapes();
    actor = shape->getActor();
    shapes = actor->getShapes();
    unsigned int i;
    i = count;
    while (i--)
    {
        shapes[i]->setGroup(arg);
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
NxCapsuleController *Physics::PhysicsControllerCapsule::GetNxCapsuleController()
{
    return shape;
}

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

void Physics::PhysicsControllerBox::SetCollision(bool enabled)
{
    collisionEnabled = enabled;
    shape->setCollision(enabled);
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
    shape->setStepOffset(offset);
    PhysicsScene *s = scene;
    m = PhysicsManager::Get();
    m->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::ReportSceneChanged()
{
    shape->reportSceneChanged();
    PhysicsScene *s = scene;
    PhysicsManager *mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetUserObject(IControllerHitHandler *userObject)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    static_cast<ControllerHitReportBlock *>(shape->getUserData())->report.SetUserObject(userObject);
    PhysicsScene *sc = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    sc->mutex.Unlock();
}

Physics::IControllerHitHandler *Physics::PhysicsControllerBox::GetUserObject()
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    ControllerHitReportBlock *h = static_cast<ControllerHitReportBlock *>(shape->getUserData());
    IControllerHitHandler *result = h->report.GetUserObject();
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
    shape->getActor()->userData = userData;
    PhysicsScene *s = scene;
    Physics::PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetActorGroup(int group)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    NxActor *actor = shape->getActor();
    actor->setGroup(group);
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
    MaskSource *src = (MaskSource *)shape->getActor();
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

void Physics::PhysicsControllerBox::Move(const Math::Vector4f &displacement, unsigned int activeGroups,
                                         float minDistance, unsigned int &collisionFlags, float sharpness,
                                         const unsigned int *groupsMask)
{
    if (collisionEnabled != 0)
    {
        NxGroupsMask f;
        if (groupsMask != 0)
        {
            f.bits0 = *groupsMask;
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
        shape->move(ToNxVec3(&displacement.x), activeGroups, minDistance, collisionFlags, sharpness, &f);
        collidingDown = HasControllerFlag(collisionFlags, NXCC_COLLISION_DOWN);
        collidingSides = HasControllerFlag(collisionFlags, NXCC_COLLISION_SIDES);
        collidingUp = HasControllerFlag(collisionFlags, NXCC_COLLISION_UP);
        scene->PopFilter();
        scene->PopFilterOps();
    }
}

bool Physics::PhysicsControllerBox::SetPosition(const float *pos)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    NxExtendedVec3 buf;
    bool result = shape->setPosition(*Physics::ToNxExtendedVec3(&buf, pos));
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    return result;
}

Math::Vector4f *Physics::PhysicsControllerBox::GetDebugPosition(Math::Vector4f *dst)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    NxExtendedVec3 buf = shape->getDebugPosition();
    PhysicsScene *s = scene;
    mgr = Physics::PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
    Physics::ToNxVec3FromDoubles(dst, buf);
    return dst;
}

void Physics::PhysicsControllerBox::SetCollisionEnabled(bool enabled)
{
    scene->mutex.Lock(-1);
    PhysicsManager::Get()->Lock(1);
    shape->setCollision(enabled);
    PhysicsScene *s = scene;
    PhysicsManager::Get()->Unlock();
    s->mutex.Unlock();
}

void Physics::PhysicsControllerBox::SetInteraction(int value)
{
    scene->mutex.Lock(-1);
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    mgr->Lock(1);
    shape->setInteraction(static_cast<NxCCTInteractionFlag>(value));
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
    int result = shape->getInteraction();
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
    CapsuleNxObject *body = (CapsuleNxObject *)shape->getActor();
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
    NxActor *actor = shape->getActor();
    NxShape *const *shapes;
    unsigned int count = actor->getNbShapes();
    actor = shape->getActor();
    shapes = actor->getShapes();
    unsigned int i;
    i = count;
    while (i--)
    {
        shapes[i]->setGroup(arg);
    }
    PhysicsScene *s = scene;
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    s->mutex.Unlock();
}

::NxBoxController *Physics::PhysicsControllerBox::GetNxBoxController()
{
    return shape;
}
