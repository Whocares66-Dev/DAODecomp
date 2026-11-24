#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x005426C0
Physics::ISimulatableNode* GraphicsStructures::Object::FindSimulatableNodeByName(const ECBase::ECString* name)
{
    if (rootNode != 0) {
        return static_cast<Physics::ISimulatableNode*>(rootNode->FindSimulatableNodeByName(name));
    }
    return 0;
}
