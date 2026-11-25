#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00549660
void GraphicsStructures::Object::ClearFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = ~mask & oldFlags;
    if ((~mask & oldFlags) != oldFlags) {
        OnFlagsChanged(oldFlags);
        return;
    }
}