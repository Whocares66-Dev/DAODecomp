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
    ObjectNodeLight(void* owner, void* blueprint);
    virtual ~ObjectNodeLight();
};

struct AmbientColor {
    float v[4];
    AmbientColor() { v[0] = 0.0; v[1] = 0.0; v[2] = 0.0; v[3] = 0.0; }
};

class ObjectNodeAmbientLight : public GraphicsStructures::ObjectNodeLight {
public:
    ObjectNodeAmbientLight(void* owner, void* blueprint);
    virtual ~ObjectNodeAmbientLight();
    int pad[(0x1A0 - 0x184) / 4];
    AmbientColor color;
};
}

// FUNCTION: 0x0053CF70
GraphicsStructures::ObjectNodeAmbientLight::ObjectNodeAmbientLight(void* owner, void* blueprint)
    : GraphicsStructures::ObjectNodeLight(owner, blueprint)
{
}
