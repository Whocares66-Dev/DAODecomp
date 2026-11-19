// Candidate for 0x00531870 GraphicsStructures::SpeedTreeInstance::SetScale

class PhysicsScene {
public:
    virtual void u00(); virtual void u04(); virtual void u08(); virtual void u0C();
    virtual void u10();
    virtual void RemoveActor(void* actor);
};

class SimulatableNode {
public:
    virtual void Destroy(int flags);
};

namespace GraphicsStructures {
class SpeedTreeInstance {
public:
    char pad0[0x64];
    float scale;
    char pad1[0xE0 - 0x68];
    PhysicsScene* physicsScene;
    void* physicsActor;
    SimulatableNode* simulatableNode;
    void CreatePhysicsActor();
    void UpdateBoundingSphere();
    void SetLodDistances();
    void UpdateYawVector();
    void SetScale(float scale);
};
}

__declspec(noinline) void GraphicsStructures::SpeedTreeInstance::SetLodDistances()
{
    *(volatile int*)&pad1[0] = 0;
}

// FUNCTION: 0x00531870
void GraphicsStructures::SpeedTreeInstance::SetScale(float s)
{
    scale = s;
    if (physicsActor != 0) {
        physicsScene->RemoveActor(physicsActor);
        SimulatableNode* node = simulatableNode;
        if (node != 0) {
            node->Destroy(1);
        }
        physicsActor = 0;
        simulatableNode = 0;
        CreatePhysicsActor();
    }
    UpdateBoundingSphere();
    SetLodDistances();
    UpdateYawVector();
}
