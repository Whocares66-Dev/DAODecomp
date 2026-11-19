#include <windows.h>

namespace ECBase {
template <class T>
class ECDynArray {
public:
    void DeleteAll(bool deleteElements);
};
}

namespace std {
template <class T>
struct vector {
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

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
    std::vector<void*> PhysicsWorld_data;
};
}

// FUNCTION: 0x008373A0
Physics::PhysicsWorld::~PhysicsWorld()
{
    ((ECBase::ECDynArray<void*>*)&PhysicsWorld_data)->DeleteAll(false);
}
