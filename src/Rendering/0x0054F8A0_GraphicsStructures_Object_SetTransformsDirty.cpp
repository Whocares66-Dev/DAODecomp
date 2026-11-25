#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054F8A0
void GraphicsStructures::Object::SetTransformsDirty(bool dirty)
{
    placeChanged = dirty;
    transformsPending = dirty;
}
