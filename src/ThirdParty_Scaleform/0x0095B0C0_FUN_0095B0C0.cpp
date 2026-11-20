namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0xb0 / 4];
    char* owner;  // at +0xb0
    void* GetOwnerSimulatable();
};
}

// FUNCTION: 0x0095B0C0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (owner != 0) {
        return owner + 0x10;
    }
    return 0;
}
