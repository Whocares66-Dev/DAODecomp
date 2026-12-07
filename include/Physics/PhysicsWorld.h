#pragma once
#include <Physics/IPhysicsWorld.h>
#define NOMINMAX
#include <windows.h>
class NxPhysicsSDK;
#include <Multithreading/Mutex.h>
#include <xutility>
#include "ECBase/ECDynArray.h"
#include "Physics/PhysicsScene.h"
namespace ECBase { class ECString; }
namespace Physics { class PhysicsObject; }
namespace Physics
{
class PhysicsWorld : public IPhysicsWorld
{
  public:
    PhysicsWorld(NxPhysicsSDK *);
    virtual ~PhysicsWorld();
    virtual void BeginUpdate();
    virtual void UpdateScene(void *);
    virtual PhysicsScene *CreateScene(int);
    virtual void vfunction5(ECBase::ECString *, void *);
    virtual void vfunction6(void *, Physics::PhysicsObject *);
    virtual void ReleaseScene(IPhysicsScene *);
    virtual void UpdateDebugLines(void *);
    virtual void AddImpulseToAllActors(unsigned int, float *, float *);
    virtual void AddRadialImpulse(unsigned int index, const float *position, float magnitude, float radius);
    void StepScene(PhysicsScene *);
    ECBase::ECDynArray<PhysicsScene *> scenes;
    int unk14;
    int unk18;
    bool updatePending;
    NxPhysicsSDK *physicsSdk;
};
} // namespace Physics
