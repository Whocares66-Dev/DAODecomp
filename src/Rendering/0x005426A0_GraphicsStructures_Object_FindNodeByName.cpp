#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x005426A0
GraphicsStructures::ObjectNode* GraphicsStructures::Object::FindNodeByName(const ECBase::ECString* name)
{
    if (rootNode != 0)
        return rootNode->FindNodeByName(name);
    return 0;
}
