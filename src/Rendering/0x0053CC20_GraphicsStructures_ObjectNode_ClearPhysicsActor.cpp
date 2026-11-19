namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x158 / 4];
    void* physicsActor;  // at +0x158
    void ClearPhysicsActor();
};
}

// FUNCTION: 0x0053CC20
void GraphicsStructures::ObjectNode::ClearPhysicsActor()
{
    physicsActor = 0;
}
