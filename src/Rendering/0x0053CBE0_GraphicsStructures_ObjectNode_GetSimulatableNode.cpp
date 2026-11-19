namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode {
public:
    void* GetSimulatableNode();
};
}

// FUNCTION: 0x0053CBE0
void* GraphicsStructures::ObjectNode::GetSimulatableNode()
{
    if (this != 0) {
        return static_cast<Physics::ISimulatableNode*>(this);
    }
    return 0;
}
