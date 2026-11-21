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

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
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
    float score;
    void* room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
};
}

// FUNCTION: 0x0053CAF0
GraphicsStructures::ObjectNodeLight::ObjectNodeLight(void* owner, void* blueprint)
    : ObjectNode(owner, blueprint)
{
    score = 0.0f;
    room = 0;
    affectDomain = 0;
    priority = false;
    canBeOccluded = false;
    version = 0;
    mmhId = -1;
}
