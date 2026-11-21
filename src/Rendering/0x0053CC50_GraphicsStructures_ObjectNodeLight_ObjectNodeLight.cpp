// Candidate for 0x0053CC50 GraphicsStructures::ObjectNodeLight::~ObjectNodeLight.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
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

}

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad[(0x180 - 0x10) / 4];
};

class ILight {
public:
    virtual ~ILight() {}
};

class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
};

// FUNCTION: 0x0053CC50
ObjectNodeLight::~ObjectNodeLight() {
}
}
