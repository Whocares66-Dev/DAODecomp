namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode();
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
};
}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad0[(0x180 - 0x10) / 4];
};
}

namespace GraphicsStructures {
class ILight {
public:
    virtual ~ILight();
};
}

namespace GraphicsStructures {
class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
};
}

namespace GraphicsStructures {
class ObjectNodeLightProbe : public GraphicsStructures::ObjectNodeLight {
public:
    virtual ~ObjectNodeLightProbe();
};
}

// FUNCTION: 0x0053CF40
GraphicsStructures::ObjectNodeLightProbe::~ObjectNodeLightProbe()
{
}
