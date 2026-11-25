#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00542A70
bool GraphicsStructures::Object::TakeNewOrSwappedFlag()
{
    if (GetFlags() & 0x80000) {
        flags = flags & 0xfff7ffff;
        return true;
    }
    return false;
}