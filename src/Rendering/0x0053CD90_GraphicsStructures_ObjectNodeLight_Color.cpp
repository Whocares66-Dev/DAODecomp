#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatableNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace Physics {

}

namespace FacialAnimation {

}

namespace Graphics {

}

struct NodeOwner {
    int pad0[0x2d4 / 4];
    float tint0;
    float tint1;
    float tint2;
    float tint3;
};

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad[(0x154 - 0x10) / 4];
    NodeOwner* owner;
    int pad2[(0x180 - 0x158) / 4];
};

class ILight {
public:
    virtual ~ILight() {}
};

class ObjectNodeLight : public GraphicsStructures::ObjectNode, public GraphicsStructures::ILight {
public:
    virtual ~ObjectNodeLight();
    float score;
    void* room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
    int pad3[(0x1a0 - 0x198) / 4];
    float colorR;
    float colorG;
    float colorB;
    float colorA;
    void Color(float* out);
};
}

// FUNCTION: 0x0053CD90
void GraphicsStructures::ObjectNodeLight::Color(float* out)
{
    if (useVariationTint == 0) {
        *(int*)&out[0] = *(int*)&colorR;
        *(int*)&out[1] = *(int*)&colorG;
        *(int*)&out[2] = *(int*)&colorB;
        *(int*)&out[3] = *(int*)&colorA;
        return;
    }
    float* t = &owner->tint0;
    out[0] = colorR * t[0];
    out[1] = colorG * t[1];
    out[2] = colorB * t[2];
    out[3] = colorA * t[3];
}
