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
private:
    int unk4[9];
    PhysicsDebugSettings* debugSettings;
    int unk2C[21];
    bool debugEnabled;
    float debugValue;
};
}

// FUNCTION: 0x00818E40
void Physics::PhysicsManager::EnableDebugVisualization(float value) {
    Lock(true);
    debugSettings->SetDebugValue(9, 1.0f);
    debugSettings->SetDebugValue(0x27, 1.0f);
    Unlock();
    debugValue = value;
    debugEnabled = true;
}
