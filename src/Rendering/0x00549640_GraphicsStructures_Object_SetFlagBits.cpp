#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00549640
void GraphicsStructures::Object::SetFlagBits(unsigned int mask)
{
    unsigned int oldFlags = flags;
    flags = oldFlags | mask;
    OnFlagsChanged(oldFlags);
}