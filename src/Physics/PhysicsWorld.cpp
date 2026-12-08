// The original translation unit of the object 0x00837090..0x00837640 (tools/tu_map.py), functions in exe order.

#include "PCH/PhysicsPCH.h"
#include "Physics/IPhysicsWorld.h"
#define NOMINMAX
#include <windows.h>
#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>
#include "Physics/PhysicsWorld.h"
#include "Physics/PhysicsScene.h"
#include "Physics/PhysicsManager.h"
#include "Physics/PhysicsObject.h"
#include "Physics/ISimulatable.h"
#include "Physics/DebugLineBatch.h"
#include "EC/ITimer.h"
#include "ECBase/ECDynArrayOps.h"
#include <limits>
namespace ECBase { class ECString; }
class NxPhysicsSDK;

void operator delete(void *) throw();

inline void AddScene(std::vector<unsigned int> &v, const unsigned int &value, NxScene *sdk,
                            Physics::PhysicsScene *scene)
{
    sdk->userData = scene;
    v.push_back(value);
}

// FUNCTION: 0x00837090 Physics::IPhysicsWorld::~IPhysicsWorld

// FUNCTION: 0x008370A0
Physics::IPhysicsWorld *Physics::IPhysicsWorld::DeletingDestructor(unsigned char flags)
{
    this->IPhysicsWorld::~IPhysicsWorld();
    if (flags & 1)
    {
        operator delete(this);
    }
    return this;
}

// FUNCTION: 0x008370C0
void Physics::PhysicsWorld::BeginUpdate()
{
    updatePending = true;
    unk14 = 0;
    unk18 = 0;
    PhysicsManager::Get()->GetTimer()->Update(0.0f);
}

// FUNCTION: 0x008370F0
void Physics::PhysicsWorld::StepScene(Physics::PhysicsScene *scene)
{
    if (scene != 0 && this->updatePending)
    {
        scene->mutex.Lock(-1);
        scene->Simulate();
        scene->FetchResults();
        scene->PostFetchResults();
        scene->mutex.Unlock();
    }
}

// FUNCTION: 0x00837130
void Physics::PhysicsWorld::UpdateScene(IPhysicsScene *scene)
{
    StepScene(static_cast<PhysicsScene *>(scene));
    UpdateDebugLines(scene);
    this->updatePending = false;
}

// FUNCTION: 0x00837160
void Physics::PhysicsWorld::vfunction5(IPhysicsScene *scene, ISimulatable *obj)
{
    obj->AttachToPhysicsScene(scene);
}

// FUNCTION: 0x00837180
void Physics::PhysicsWorld::vfunction6(IPhysicsScene *scene, ISimulatable *obj)
{
    obj->DetachFromPhysicsScene(scene);
}

// FUNCTION: 0x008371A0
void Physics::PhysicsWorld::UpdateDebugLines(IPhysicsScene *scene)
{
    unsigned int cnt;
    Vector3f *a;
    unsigned int *b;
    Physics::PhysicsManager *mgr = Physics::PhysicsManager::Get();
    if (scene != 0 && mgr->IsDebugVisualizationEnabled())
    {
        mgr->Lock(1);
        Physics::DebugLineBatch *batch = Physics::DebugLineBatch::Get();
        batch->Clear();
        int idx = mgr->GetSceneIndex(static_cast<PhysicsScene *>(scene));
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

// FUNCTION: 0x00837250
void Physics::PhysicsWorld::AddImpulseToAllActors(unsigned int index, float *a, float *b)
{
    scenes[index]->AddImpulseToAllActors(a, b);
}

// FUNCTION: 0x008372B0
void Physics::PhysicsWorld::AddRadialImpulse(unsigned int index, const float *position, float magnitude, float radius)
{
    scenes[index]->AddRadialImpulse(position, magnitude, radius);
}

// FUNCTION: 0x00837300
void Physics::PhysicsWorld::ReleaseScene(IPhysicsScene *scene)
{
    if (scene != 0)
    {
        delete scene;
    }
    scenes.RemoveValue(static_cast<PhysicsScene *>(scene));
}

// FUNCTION: 0x00837330
Physics::PhysicsWorld::PhysicsWorld(NxPhysicsSDK *arg) : scenes(0)
{
    physicsSdk = arg;
    unk14 = 0;
    unk18 = 0;
    updatePending = false;
}

// FUNCTION: 0x008373A0
Physics::PhysicsWorld::~PhysicsWorld()
{
    scenes.DeleteAll(false);
}

// FUNCTION: 0x00837410
Physics::PhysicsScene *Physics::PhysicsWorld::CreateScene(int flag)
{
    static const float s_maxTimestepSeconds = 1.0f / 30.0f;
    NxScene *sdkScene;
    {
        NxSceneDesc desc;
        desc.gravity.x = 0.0f;
        desc.gravity.y = 0.0f;
        desc.gravity.z = -9.8f;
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

// Folded with ECBase::ECDynArray<Physics::PhysicsActor *>::DeleteAll (0x0081EEB0).
template void ECBase::ECDynArray<Physics::PhysicsScene *>::DeleteAll(bool);

namespace
{
float DAT_00c39aec = std::numeric_limits<float>::infinity();
} // namespace

// FUNCTION: 0x00AD3840 `anonymous namespace'::`dynamic initializer for 'DAT_00c39aec''
