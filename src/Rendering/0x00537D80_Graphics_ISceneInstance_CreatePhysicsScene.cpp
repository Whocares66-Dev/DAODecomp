namespace Physics {
class PhysicsWorld;
class PhysicsManager {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void unk3();
    virtual void unk4();
    virtual void unk5();
    virtual PhysicsWorld* CreateWorld();
    static PhysicsManager* Get();
};
class PhysicsWorld {
public:
    virtual void unk0();
    virtual void unk1();
    virtual void unk2();
    virtual void* CreateScene(int flags);
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x32];
    void* physicsManager;
    void* physicsScene;
    void CreatePhysicsScene();
};
}

// FUNCTION: 0x00537D80
void Graphics::ISceneInstance::CreatePhysicsScene()
{
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    Physics::PhysicsWorld* world = mgr->CreateWorld();
    this->physicsManager = world;
    this->physicsScene = world->CreateScene(0);
}
