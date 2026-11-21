#include "../../include/GraphicsStructures/AgeMapKey.h"

// FUNCTION: 0x0053FF80
GraphicsStructures::AgeMapKey::AgeMapKey() : color()
{
    percentLifeElapsed = 0.0f;
    inverseGapFromPrevious = 0.0f;
    color = Math::Vector4f::GetOrigin();
    scaleX = 1.0f;
    scaleY = 1.0f;
}
