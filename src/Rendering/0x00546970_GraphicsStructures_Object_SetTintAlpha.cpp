#include "GraphicsStructures/Object.h"

// FUNCTION: 0x00546970
void GraphicsStructures::Object::SetTintAlpha(const float* alpha)
{
    ApplyTintColor(&Math::VectorUA4f(tintColor.x, tintColor.y, tintColor.z, *alpha));
}