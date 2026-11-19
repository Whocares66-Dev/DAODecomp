namespace Physics {
class DebugLineBatch {
public:
    void Clear();
    void AddLines(unsigned int lineCount, void* vertices, void* colours);
    static DebugLineBatch* Get();
};

class PhysicsManager {
public:
    virtual void vfunction0();
    virtual void vfunction1();
    virtual void vfunction2(int enable);
    virtual void vfunction3();
    virtual void vfunction4();
    virtual void vfunction5();
    virtual void vfunction6();
    virtual void* GetWorldHandle();
    virtual void vfunction8();
    virtual void vfunction9();
    virtual void vfunction10();
    virtual void vfunction11();
    virtual void vfunction12();
    virtual bool IsDebugVisualizationEnabled();
    virtual void GetDebugRenderable(int index, unsigned int* count, void** a, void** b);
    virtual void vfunction15();
    virtual int GetSceneIndex(void* scene);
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

// FUNCTION: 0x008371A0
void Physics::PhysicsWorld::UpdateDebugLines(void* scene)
{
    unsigned int cnt;
    void* a;
    void* b;
    Physics::PhysicsManager* mgr = Physics::PhysicsManager::Get();
    if (scene != 0 && mgr->IsDebugVisualizationEnabled()) {
        mgr->vfunction2(1);
        Physics::DebugLineBatch* batch = Physics::DebugLineBatch::Get();
        batch->Clear();
        int idx = mgr->GetSceneIndex(scene);
        if (idx >= 0) {
            cnt = 0;
            a = 0;
            b = 0;
            mgr->GetDebugRenderable(idx, &cnt, &a, &b);
            if (cnt > 0)
                batch->AddLines(cnt, a, b);
            mgr->vfunction3();
        }
    }
}
