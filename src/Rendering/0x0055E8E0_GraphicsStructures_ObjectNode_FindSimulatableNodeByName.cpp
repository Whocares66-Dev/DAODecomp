namespace GraphicsStructures {
class ObjectNode {
public:
    void* FindNodeByName(const void* name);
    void* FindSimulatableNodeByName(const void* name);
};
}

// FUNCTION: 0x0055E8E0
void* GraphicsStructures::ObjectNode::FindSimulatableNodeByName(const void* name)
{
    void* node = FindNodeByName(name);
    if (node != 0) {
        return (char*)node + 4;
    }
    return 0;
}
