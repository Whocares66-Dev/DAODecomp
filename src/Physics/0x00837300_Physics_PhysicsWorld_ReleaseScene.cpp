namespace Core {
template <class T> class VectorBase {
public:
    void VectorRemoveValue(T* value);
    T* first;
    T* last;
    T* end;
};
}

namespace Physics {
class IPhysicsWorld {
public:
    virtual ~IPhysicsWorld();
    virtual void BeginUpdate() = 0;
    virtual void UpdateScene(void* scene) = 0;
    virtual void CreateScene() = 0;
    virtual void vfunction5(void* a, void* obj) = 0;
    virtual void vfunction6(void* a, void* obj) = 0;
    virtual void ReleaseScene() = 0;
    virtual void UpdateDebugLines(void* scene) = 0;
    virtual void AddImpulseToAllActors() = 0;
    virtual void AddRadialImpulse() = 0;
};

class PhysicsWorld : public IPhysicsWorld {
public:
    virtual ~PhysicsWorld();
    virtual void BeginUpdate();
    virtual void UpdateScene(void* scene);
    virtual void CreateScene();
    virtual void vfunction5(void* a, void* obj);
    virtual void vfunction6(void* a, void* obj);
    virtual void ReleaseScene();
    virtual void UpdateDebugLines(void* scene);
    virtual void AddImpulseToAllActors();
    virtual void AddRadialImpulse();
    Core::VectorBase<void*> PhysicsWorld_data;
    void ReleaseScene(IPhysicsWorld* scene);
};
}

// FUNCTION: 0x00837300
void Physics::PhysicsWorld::ReleaseScene(IPhysicsWorld* scene)
{
    if (scene != 0) {
        delete scene;
    }
    void* p = scene;
    this->PhysicsWorld_data.VectorRemoveValue(&p);
}
