namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x4 / 4];
    char* owner;  // at +0x4
    void* GetOwnerSimulatable();
};
}

// FUNCTION: 0x009185E0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (owner != 0) {
        return owner + 0x10;
    }
    return 0;
}
