namespace GraphicsStructures {
class ObjectNode {
public:
    char pad0[0x158];
    int unk158;
    int GetPhysicsActor();
};
}
// FUNCTION: 0x0053CBF0
int GraphicsStructures::ObjectNode::GetPhysicsActor()
{
    return unk158;
}
