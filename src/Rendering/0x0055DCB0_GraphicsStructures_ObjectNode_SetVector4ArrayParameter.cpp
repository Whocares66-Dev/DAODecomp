namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
    virtual void GetModelSpaceMatrix() = 0;
};

class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
};

class MaterialObjectInstance {
public:
    void SetVector4ArrayParameter(void* name, void* value, bool byReference);
    void* GetVector4ArrayParameter(void* name);
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
    virtual void GetWorldMatrix(void* outMatrix) = 0;
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    int pad0[(0x148 - 0x10) / 4];
    Graphics::MaterialObjectInstance* materialInstance;  // at +0x148
    void* SetVector4ArrayParameter(void* name, void* values);
};
}

// FUNCTION: 0x0055DCB0
void* GraphicsStructures::ObjectNode::SetVector4ArrayParameter(void* name, void* values)
{
    if (materialInstance == 0) {
        return 0;
    }
    materialInstance->SetVector4ArrayParameter(name, values, false);
    return materialInstance->GetVector4ArrayParameter(name);
}
