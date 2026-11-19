namespace Physics {
class PhysicsManager {
public:
    virtual void vfunc0();
    virtual void vfunc1();
    virtual void vfunc2(void* scene);
};
}

namespace Graphics {
class ISceneInstance {
public:
    int pad0[0x32];
    Physics::PhysicsManager* physicsManager;
    void* physicsScene;
    void UpdatePhysics();
};
}

// FUNCTION: 0x005387F0
void Graphics::ISceneInstance::UpdatePhysics()
{
    if (physicsManager != 0) {
        physicsManager->vfunc1();
        physicsManager->vfunc2(physicsScene);
    }
}
