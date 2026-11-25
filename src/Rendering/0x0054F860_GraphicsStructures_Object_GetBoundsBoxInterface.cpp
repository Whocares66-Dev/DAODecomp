#include "GraphicsStructures/Object.h"

// FUNCTION: 0x0054F860
void* GraphicsStructures::Object::GetBoundsBoxInterface()
{
    return static_cast<Graphics::IBaseObject*>(boundsBox);
}
