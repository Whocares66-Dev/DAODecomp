#include "../../include/GFxScale9GridInfo.h"

// From src/ThirdParty_Scaleform/0x009D56B0_GFxScale9GridInfo_GFxScale9GridInfo.cpp
// FUNCTION: 0x009D56B0
GFxScale9GridInfo::GFxScale9GridInfo(const GFxScale9Grid* gr, const GMatrix2D& s9gMtx, const GMatrix2D& shapeMtx, Float pixelScale, const GRectF& bounds) throw()
{
    Scale9Grid = *gr;
    S9gMatrix = s9gMtx;
    ShapeMatrix = shapeMtx;
    PixelScale = pixelScale;
    Bounds = bounds;
    CanUseTiling = false;
}
