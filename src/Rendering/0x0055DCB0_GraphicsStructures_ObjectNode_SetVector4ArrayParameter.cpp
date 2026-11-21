#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
#include "FacialAnimation/IFaceAnimatableNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {




class MaterialObjectInstance {
public:
    void SetVector4ArrayParameter(void* name, void* value, bool byReference);
    void* GetVector4ArrayParameter(void* name);
};
}

namespace Physics {

}

namespace FacialAnimation {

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
