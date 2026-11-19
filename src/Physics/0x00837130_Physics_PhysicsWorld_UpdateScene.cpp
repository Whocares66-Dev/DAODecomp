namespace Physics {
class PhysicsScene;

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
    void StepScene(PhysicsScene* scene);
};
}

// FUNCTION: 0x00837130
void Physics::PhysicsWorld::UpdateScene(void* scene)
{
    StepScene((PhysicsScene*)scene);
    UpdateDebugLines(scene);
    this->unk1C = false;
}
