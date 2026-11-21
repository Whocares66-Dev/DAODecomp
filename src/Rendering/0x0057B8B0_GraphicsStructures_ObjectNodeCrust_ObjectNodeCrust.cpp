#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
namespace Graphics {
class IAnimatableNode {
public:
    virtual ~IAnimatableNode() {}
};

}

namespace Physics {
class ISimulatableNode {
public:
    virtual ~ISimulatableNode() {}
};
}

namespace FacialAnimation {
class IFaceAnimatableNode {
public:
    virtual ~IFaceAnimatableNode() {}
};
}

class AttachDependency {
public:
    virtual ~AttachDependency() {}
};

namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    int pad0[(0x180 - 0x10) / 4 - 0];
};

class ObjectNodeCrust : public ObjectNode {
public:
    virtual ~ObjectNodeCrust();
    int unk180;
    AttachDependency* attachDependency;
};
}

// FUNCTION: 0x0057B8B0
GraphicsStructures::ObjectNodeCrust::~ObjectNodeCrust()
{
    if (attachDependency)
        delete attachDependency;
}
