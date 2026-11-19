// Candidate for 0x0055DB70 GraphicsStructures::ObjectNode::MarkPhysicsMoved.

class MaterialInstance {
public:
    int pad0[0xec / 4];
    bool unkEC;  // at +0xEC
    bool unkED;  // at +0xED
};

namespace GraphicsStructures {
class ObjectNode {
public:
    int pad0[0x150 / 4];
    MaterialInstance* materialInstance;  // at +0x150
    int pad1[(0x15C - 0x154) / 4];
    bool physicsMoved;  // at +0x15C
    void MarkPhysicsMoved();
};
}

// FUNCTION: 0x0055DB70
void GraphicsStructures::ObjectNode::MarkPhysicsMoved()
{
    materialInstance->unkEC = true;
    materialInstance->unkED = true;
    physicsMoved = true;
}
