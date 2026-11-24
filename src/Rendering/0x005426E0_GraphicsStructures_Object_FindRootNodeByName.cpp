#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x005426E0
GraphicsStructures::ObjectNode* GraphicsStructures::Object::FindRootNodeByName(const ECBase::ECString* name)
{
    if (rootNode != 0) {
        return rootNode->FindNodeByName(name);
    }
    return 0;
}
