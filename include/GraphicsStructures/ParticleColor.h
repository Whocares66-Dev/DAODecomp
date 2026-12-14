#pragma once
#include "Math/PointUA4f.h"
#include "dao_x87.h"
#include <d3d9.h>

namespace GraphicsStructures
{
__forceinline unsigned PackScaledColor(const Math::PointUA4f &color)
{
    unsigned alpha = DAO_FloatToInt(color.w);
    unsigned red = DAO_FloatToInt(color.x);
    unsigned green = DAO_FloatToInt(color.y);
    unsigned blue = DAO_FloatToInt(color.z);
    return D3DCOLOR_ARGB(alpha, red, green, blue);
}
} // namespace GraphicsStructures
