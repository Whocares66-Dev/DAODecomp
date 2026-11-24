#include "GraphicsStructures/ObjectNode.h"

// FUNCTION: 0x00542FE0
void GraphicsStructures::Object::SetRootNodeScale(const void* scale)
{
    if (rootNode != 0) {
        placeChanged = true;
        transformsPending = true;
        *reinterpret_cast<__m128*>(&rootNode->localScale) = *static_cast<const __m128*>(scale);
    }
}
