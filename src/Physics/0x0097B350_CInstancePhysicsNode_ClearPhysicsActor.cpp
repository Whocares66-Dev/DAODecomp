namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
    virtual void GetPhysicsActor() = 0;
    virtual void GetOwnerSimulatable() = 0;
    virtual void ClearPhysicsActor() = 0;
    virtual void MarkPhysicsMoved() = 0;
    virtual void Update() = 0;
};
}

class CInstancePhysicsNode : public Physics::ISimulatableNode {
public:
    virtual void GetWorldMatrix(void* outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    int unk4;
};

// FUNCTION: 0x0097B350
void CInstancePhysicsNode::ClearPhysicsActor()
{
    unk4 = 0;
}
