namespace Physics {
class PhysicsWorldHandle {
public:
    virtual void vfunction0();
    virtual float SetStep(float value);
};

class PhysicsManager {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2();
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual PhysicsWorldHandle* GetWorldHandle();
    static PhysicsManager* Get();
};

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
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    bool unk1C;
};
}

// FUNCTION: 0x008370C0
void Physics::PhysicsWorld::BeginUpdate()
{
    unk1C = true;
    unk10 = 0;
    unk14 = 0;
    PhysicsManager::Get()->GetWorldHandle()->SetStep(0.0f);
}
