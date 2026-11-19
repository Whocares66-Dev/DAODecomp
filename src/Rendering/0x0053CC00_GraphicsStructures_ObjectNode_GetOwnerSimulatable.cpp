namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x150 / 4];
    char* owner;  // at +0x150
    void* GetOwnerSimulatable();
};
}

// FUNCTION: 0x0053CC00
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (owner != 0) {
        return owner + 0xc;
    }
    return 0;
}
