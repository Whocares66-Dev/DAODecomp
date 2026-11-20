namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x4 / 4];
    char* owner;  // at +0x4
    void* GetOwnerSimulatable();
};
}

// FUNCTION: 0x00431870
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (owner != 0) {
        return owner + 0x134;
    }
    return 0;
}
