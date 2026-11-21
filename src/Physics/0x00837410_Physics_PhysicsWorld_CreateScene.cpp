namespace Physics {
class PhysicsScene;
class PhysicsWorld;
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    void push_back(const T& v);
};
}

#ifndef WIN32
#define WIN32
#endif
#include <NxPhysics.h>

namespace Physics {
class PhysicsManager {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void Lock(int timeout);
    virtual void Unlock();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    static PhysicsManager* Get();
};

class IPhysicsWorld {
public:
    virtual ~IPhysicsWorld();
    virtual void BeginUpdate() = 0;
    virtual void UpdateScene(void* scene) = 0;
    virtual PhysicsScene* CreateScene(int flag) = 0;
    virtual void vfunction5(void* a, void* obj) = 0;
    virtual void vfunction6(void* a, void* obj) = 0;
    virtual void ReleaseScene(IPhysicsWorld* scene) = 0;
    virtual void UpdateDebugLines(void* scene) = 0;
    virtual void AddImpulseToAllActors() = 0;
    virtual void AddRadialImpulse() = 0;
};

class PhysicsScene {
public:
    int pad[0x67];
    PhysicsScene(void* sdk, PhysicsWorld* world, int flag);
};

class PhysicsWorld : public IPhysicsWorld {
public:
    virtual ~PhysicsWorld();
    virtual void BeginUpdate();
    virtual void UpdateScene(void* scene);
    virtual PhysicsScene* CreateScene(int flag);
    virtual void vfunction5(void* a, void* obj);
    virtual void vfunction6(void* a, void* obj);
    virtual void ReleaseScene(IPhysicsWorld* scene);
    virtual void UpdateDebugLines(void* scene);
    virtual void AddImpulseToAllActors();
    virtual void AddRadialImpulse();
    std::vector<unsigned int> PhysicsWorld_data;
    int unk14;
    int unk18;
    bool unk1C;
    NxPhysicsSDK* unk20;
};
}

extern float g_physicsGravityZ;


__forceinline void AddScene(std::vector<unsigned int>& v, const unsigned int& value, NxScene* sdk, Physics::PhysicsScene* scene) {
    sdk->userData = scene;
    v.push_back(value);
}

// FUNCTION: 0x00837410
Physics::PhysicsScene* Physics::PhysicsWorld::CreateScene(int flag)
{
    static float s_maxTimestepSeconds = 1.0f / 30.0f;
    NxScene* sdkScene;
    {
    NxSceneDesc desc;
    desc.gravity.x = 0.0f;
    desc.gravity.y = 0.0f;
    desc.gravity.z = g_physicsGravityZ;
    desc.maxTimestep = s_maxTimestepSeconds;
    desc.maxIter = 1;
    desc.flags = 0x40;

    PhysicsManager* mgr = PhysicsManager::Get();
    mgr->Lock(1);
    sdkScene = unk20->createScene(desc);
    mgr = PhysicsManager::Get();
    mgr->Unlock();
    }
    NxMaterial* h = sdkScene->getMaterialFromIndex(0);
    h->setRestitution(0.5f);
    h->setStaticFriction(0.5f);
    h->setDynamicFriction(0.5f);

    PhysicsScene* scene = new PhysicsScene(sdkScene, this, flag);
    AddScene(PhysicsWorld_data, (unsigned int)scene, sdkScene, scene);
    return scene;
}
