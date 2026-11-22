#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x00431840
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    if (reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14c)->owner != 0) {
        return reinterpret_cast<char*>(reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14c)->owner) + 0x84;
    }
    return 0;
}

