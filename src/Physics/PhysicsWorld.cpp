#include "Physics/PhysicsWorld.h"
#include "Stub.h"

namespace Physics
{
class PhysicsWorldHandle
{
  public:
    virtual void vfunction0();
    virtual float SetStep(float);
};
class PhysicsManager
{
  public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void Lock(int);
    virtual void Unlock();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual PhysicsWorldHandle *GetWorldHandle();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual bool IsDebugVisualizationEnabled();
    virtual void GetDebugRenderable(int, unsigned int *, void **, void **);
    virtual void vfunction15();
    virtual int GetSceneIndex(void *);
    static PhysicsManager *Get();
};
class IPhysicsObject
{
  public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4(void *);
    virtual void slot5(void *);
};
class DebugLineBatch
{
  public:
    void Clear();
    void AddLines(unsigned int, void *, void *);
    static DebugLineBatch *Get();
};
} // namespace Physics
extern float g_physicsGravityZ;

__forceinline void AddScene(std::vector<unsigned int> &v, const unsigned int &value, NxScene *sdk,
                            Physics::PhysicsScene *scene)
{
    sdk->userData = scene;
    v.push_back(value);
}

// From src/Physics/0x008370C0_Physics_PhysicsWorld_BeginUpdate.cpp

// FUNCTION: 0x008370C0
void Physics::PhysicsWorld::BeginUpdate()
{
    updatePending = true;
    unk14 = 0;
    unk18 = 0;
    PhysicsManager::Get()->GetWorldHandle()->SetStep(0.0f);
}

// From src/Physics/0x008370F0_Physics_PhysicsWorld_StepScene.cpp
// FUNCTION: 0x008370F0
void Physics::PhysicsWorld::StepScene(Physics::PhysicsScene *scene)
{
    if (scene != 0 && this->updatePending)
    {
        scene->mutex.Lock(-1);
        scene->Simulate();
        scene->FetchResults();
        ((Stub *)scene)->NoOp();
        scene->mutex.Unlock();
    }
}

// From src/Physics/0x00837130_Physics_PhysicsWorld_UpdateScene.cpp
// FUNCTION: 0x00837130
void Physics::PhysicsWorld::UpdateScene(void *scene)
{
    StepScene((PhysicsScene *)scene);
    UpdateDebugLines(scene);
    this->updatePending = false;
}

// From src/Physics/0x00837160_Physics_PhysicsWorld_vfunction5.cpp
// FUNCTION: 0x00837160
void Physics::PhysicsWorld::vfunction5(void *a, void *obj)
{
    ((IPhysicsObject *)obj)->Slot4(a);
}

// From src/Physics/0x00837180_Physics_PhysicsWorld_vfunction6.cpp
// FUNCTION: 0x00837180
void Physics::PhysicsWorld::vfunction6(void *a, void *obj)
{
    ((Physics::IPhysicsObject *)obj)->slot5(a);
}

// From src/Physics/0x008371A0_Physics_PhysicsWorld_UpdateDebugLines.cpp
// FUNCTION: 0x008371A0
void Physics::PhysicsWorld::UpdateDebugLines(void *scene)
{
    unsigned int cnt;
    void *a;
    void *b;
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (scene != 0 && mgr->IsDebugVisualizationEnabled())
    {
        mgr->Lock(1);
        Physics::DebugLineBatch *batch = Physics::DebugLineBatch::Get();
        batch->Clear();
        int idx = mgr->GetSceneIndex(scene);
        if (idx >= 0)
        {
            cnt = 0;
            a = 0;
            b = 0;
            mgr->GetDebugRenderable(idx, &cnt, &a, &b);
            if (cnt > 0)
                batch->AddLines(cnt, a, b);
            mgr->Unlock();
        }
    }
}

// From src/Physics/0x00837250_Physics_PhysicsWorld_AddImpulseToAllActors.cpp
// FUNCTION: 0x00837250
void Physics::PhysicsWorld::AddImpulseToAllActors(unsigned int index, float *a, float *b)
{
    scenes[index]->AddImpulseToAllActors(a, b);
}

// From src/Physics/0x00837300_Physics_PhysicsWorld_ReleaseScene.cpp
// FUNCTION: 0x00837300
void Physics::PhysicsWorld::ReleaseScene(IPhysicsScene *scene)
{
    if (scene != 0)
    {
        delete scene;
    }
    void *p = scene;
    scenes.RemoveValue((PhysicsScene *)p);
}

// From src/Physics/0x00837330_Physics_PhysicsWorld_PhysicsWorld.cpp
// FUNCTION: 0x00837330
Physics::PhysicsWorld::PhysicsWorld(void *arg) : scenes(0)
{
    physicsSdk = (NxPhysicsSDK *)arg;
    unk14 = 0;
    unk18 = 0;
    updatePending = false;
}

// From src/Physics/0x008373A0_Physics_PhysicsWorld_PhysicsWorld.cpp
// FUNCTION: 0x008373A0
Physics::PhysicsWorld::~PhysicsWorld()
{
    ((ECBase::ECDynArray<void *> *)&scenes)->DeleteAll(false);
}

// From src/Physics/0x00837410_Physics_PhysicsWorld_CreateScene.cpp
// FUNCTION: 0x00837410
Physics::PhysicsScene *Physics::PhysicsWorld::CreateScene(int flag)
{
    static float s_maxTimestepSeconds = 1.0f / 30.0f;
    NxScene *sdkScene;
    {
        NxSceneDesc desc;
        desc.gravity.x = 0.0f;
        desc.gravity.y = 0.0f;
        desc.gravity.z = g_physicsGravityZ;
        desc.maxTimestep = s_maxTimestepSeconds;
        desc.maxIter = 1;
        desc.flags = 0x40;

        PhysicsManager *mgr = PhysicsManager::Get();
        mgr->Lock(1);
        sdkScene = physicsSdk->createScene(desc);
        mgr = PhysicsManager::Get();
        mgr->Unlock();
    }
    NxMaterial *h = sdkScene->getMaterialFromIndex(0);
    h->setRestitution(0.5f);
    h->setStaticFriction(0.5f);
    h->setDynamicFriction(0.5f);

    PhysicsScene *scene = new PhysicsScene(sdkScene, this, (bool &)flag);
    AddScene((std::vector<unsigned int> &)scenes, (unsigned int)scene, sdkScene, scene);
    return scene;
}

// From src/Physics/0x008372B0_Physics_PhysicsWorld_AddRadialImpulse.cpp
// FUNCTION: 0x008372B0
void Physics::PhysicsWorld::AddRadialImpulse(unsigned int index, const float *position, float magnitude, float radius)
{
    scenes[index]->AddRadialImpulse(position, magnitude, radius);
}
