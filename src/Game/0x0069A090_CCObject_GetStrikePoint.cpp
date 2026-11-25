#include "CCObject.h"

// FUNCTION: 0x0069A090
Math::Vector4f* CCObject::GetStrikePoint(Math::Vector4f* __restrict out, int unused)
{
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    return out;
}
