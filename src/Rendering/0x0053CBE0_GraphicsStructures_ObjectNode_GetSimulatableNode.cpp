#include "Graphics/IAnimatableNode.h"  // verified class header (tools/adopt.py)
#include "Physics/ISimulatableNode.h"  // verified class header (tools/adopt.py)
namespace Graphics {

}

namespace Physics {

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
