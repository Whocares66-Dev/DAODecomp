void operator delete(void*);

namespace Physics {
class IPhysicsWorld {
public:
    virtual ~IPhysicsWorld() {}
    virtual void BeginUpdate() = 0;
    virtual void UpdateScene(void* scene) = 0;
    virtual void CreateScene() = 0;
    virtual void vfunction5(void* a, void* obj) = 0;
    virtual void vfunction6(void* a, void* obj) = 0;
    virtual void ReleaseScene() = 0;
    virtual void UpdateDebugLines(void* scene) = 0;
    virtual void AddImpulseToAllActors() = 0;
    virtual void AddRadialImpulse() = 0;
    IPhysicsWorld* DeletingDestructor(unsigned char flags);
};
}

// FUNCTION: 0x008370A0
Physics::IPhysicsWorld* Physics::IPhysicsWorld::DeletingDestructor(unsigned char flags) {
    this->IPhysicsWorld::~IPhysicsWorld();
    if (flags & 1) {
        operator delete(this);
    }
    return this;
}
