#pragma once
#include <Physics/IPhysicsWorld.h>
#define NOMINMAX
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include <Multithreading/Mutex.h>
#include <xutility>
#include "ECBase/ECDynArray.h"
#include "Physics/PhysicsScene.h"
namespace Physics
{
class PhysicsWorld : public IPhysicsWorld
{
  public:
    PhysicsWorld(void *);
    virtual ~PhysicsWorld();
    virtual void BeginUpdate();
    virtual void UpdateScene(void *);
    virtual PhysicsScene *CreateScene(int);
    virtual void vfunction5(void *, void *);
    virtual void vfunction6(void *, void *);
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
