#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x00431870
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    Object* simulatableOwner = reinterpret_cast<ObjectNode*>(reinterpret_cast<char*>(this) - 0x14C)->owner;
    if (simulatableOwner != 0) {
        return reinterpret_cast<char*>(simulatableOwner) + 0x134;
    }
    return 0;
}

