namespace Physics {
class PhysicsDebugSettings {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void SetDebugValue(int id, float value);
};

class IPhysicsManager {
public:
};

class PhysicsManager : public IPhysicsManager {
public:
    virtual ~PhysicsManager();
    virtual void GetMemoryFootprint(unsigned int* amount, unsigned int* second);
    virtual bool Lock(bool wait);
    virtual void Unlock();
    virtual void Initialize();
    virtual void Shutdown();
    virtual void CreateWorld();
    virtual void vf1C();
    virtual void CookConvexMesh();
    virtual void CookTriangleMesh();
    virtual void CookClothMesh();
    virtual void EnableDebugVisualization(float value);
    virtual void DisableDebugVisualization();
private:
    int unk4[9];
    PhysicsDebugSettings* debugSettings;
    int unk2C[21];
    bool debugEnabled;
    int unk84;
    int unk88;
    void* unk8C;
    void* unk90;
};
}

// FUNCTION: 0x00818E90
void Physics::PhysicsManager::DisableDebugVisualization() {
    Lock(true);
    debugSettings->SetDebugValue(9, 0.0f);
    debugSettings->SetDebugValue(0x27, 0.0f);
    Unlock();
    debugEnabled = false;
    operator delete(unk8C);
    operator delete(unk90);
    unk8C = 0;
    unk90 = 0;
    unk88 = 0;
}
