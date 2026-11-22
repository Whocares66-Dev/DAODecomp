#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x0095B0C0
void* GraphicsStructures::ObjectNode::GetOwnerSimulatable()
{
    // This entry point accesses the owner through its original ABI offset relative to ISimulatableNode.
    char* owner = *reinterpret_cast<char**>(reinterpret_cast<char*>(this) + 0xb4);
    if (owner != 0) {
        return owner + 0x10;
    }
    return 0;
}


