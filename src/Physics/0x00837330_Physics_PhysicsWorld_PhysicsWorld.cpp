namespace std {
template<class T> struct vector {
    int pad[4];
    vector(int alloc);
    ~vector();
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
    PhysicsWorld(void* arg);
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
    std::vector<unsigned int> PhysicsWorld_data;
    int unk14;
    int unk18;
    bool unk1C;
    void* unk20;
};
}

// FUNCTION: 0x00837330
Physics::PhysicsWorld::PhysicsWorld(void* arg)
    : PhysicsWorld_data(0)
{
    unk20 = arg;
    unk14 = 0;
    unk18 = 0;
    unk1C = false;
}
