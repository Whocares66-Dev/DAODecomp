// Candidate for 0x00568C30 GraphicsStructures::Dependency::Forget.

namespace GraphicsStructures {
class Object;
class ObjectNode;

class Dependency {
public:
    int unk0;
    Object* target;          // +0x4
    ObjectNode* targetNode;  // +0x8
    void Forget();
};
}

// FUNCTION: 0x00568C30
void GraphicsStructures::Dependency::Forget()
{
    this->targetNode = 0;
    this->target = 0;
}
