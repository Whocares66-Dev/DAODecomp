#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00542700
void GraphicsStructures::Object::EnsureTransformsUpdated()
{
    UpdateTransforms(0);
    placeChanged = true;
    transformsPending = true;
}