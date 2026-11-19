namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode();
};
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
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

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    int pad[(0x180 - 0x10) / 4];
};

class ILight {
public:
    virtual ~ILight();
};

class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
};

class ObjectNodeAmbientLight : public GraphicsStructures::ObjectNodeLight {
public:
    virtual ~ObjectNodeAmbientLight();
    int pad[(0x1B0 - 0x188) / 4];
};
}

// FUNCTION: 0x0053D010
GraphicsStructures::ObjectNodeAmbientLight::~ObjectNodeAmbientLight()
{
}
