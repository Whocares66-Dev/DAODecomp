// Candidate for 0x00568C20 GraphicsStructures::Dependency::IsBoundToNode. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace GraphicsStructures {
class Object;
class ObjectNode;

class Dependency {
public:
    int unk0;
    Object* target;          // +0x4
    ObjectNode* targetNode;  // +0x8
    bool IsBoundToNode(void* node);
};
}

// FUNCTION: 0x00568C20
bool GraphicsStructures::Dependency::IsBoundToNode(void* node)
{
    return (void*)this->targetNode == node;
}
