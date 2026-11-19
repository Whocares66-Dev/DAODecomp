namespace GraphicsStructures {

class PhysicsScene {
public:
    virtual ~PhysicsScene();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void ReleaseActor(void* actor);
};

class SimulatableNode {
public:
    virtual ~SimulatableNode();
};

class SpeedTreeInstance {
public:
    char pad0[0xE0];
    PhysicsScene* physicsScene;
    void* physicsActor;
    SimulatableNode* simulatableNode;
    void ReleasePhysics();
};

}

// FUNCTION: 0x0052CF60
void GraphicsStructures::SpeedTreeInstance::ReleasePhysics()
{
    if (physicsScene != 0) {
        if (physicsActor != 0) {
            physicsScene->ReleaseActor(physicsActor);
            physicsActor = 0;
        }
        if (physicsScene != 0) {
            delete physicsScene;
        }
        physicsScene = 0;
    }
    if (simulatableNode != 0) {
        delete simulatableNode;
        simulatableNode = 0;
    }
}
