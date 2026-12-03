#include "Physics/PhysicsControllerBox.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"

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
} // namespace Physics

namespace Physics
{
float *ToNxVec3(float *dst, const float *src);
}

namespace Physics
{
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

// the exe folds this trivial body with Stub::ReturnOne (0x0079B310)
int Physics::PhysicsControllerBox::GetType()
{
    return 1;
}

Physics::PhysicsControllerBox::~PhysicsControllerBox()
{
}
