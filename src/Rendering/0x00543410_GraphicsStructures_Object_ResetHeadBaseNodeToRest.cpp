#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x00543410
void GraphicsStructures::Object::ResetHeadBaseNodeToRest()
{
    const void* name = GetHeadBaseNodeName();
    ObjectNode* node = FindRootNodeByName(static_cast<const ECBase::ECString*>(name));
    if (node != 0) {
        node->ResetToRestPose();
    }
}
