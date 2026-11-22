#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x009185E0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14C)->owner != 0) {
        return reinterpret_cast<char*>(reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14C)->owner) + 0x10;
    }
    return 0;
}

