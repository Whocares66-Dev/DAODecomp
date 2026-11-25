#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00542980
bool GraphicsStructures::Object::MarkDirtyIfShown()
{
    if (GetFlags() & 1) {
        if ((GetFlags() & 2) == 0) {
            placeChanged = true;
            transformsPending = true;
            return true;
        }
    }
    return false;
}
