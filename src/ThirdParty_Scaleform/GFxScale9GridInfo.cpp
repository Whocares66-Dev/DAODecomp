#include "../../include/GFxScale9GridInfo.h"

// From src/ThirdParty_Scaleform/0x009D56B0_GFxScale9GridInfo_GFxScale9GridInfo.cpp
// FUNCTION: 0x009D56B0
GFxScale9GridInfo::GFxScale9GridInfo(const GRect& r, const GMatrix2D& a, const GMatrix2D& b, float f, const GRectF& bounds) {
    unk168 = 0; unk16C = 0; unk170 = 0;
    unk10 = r;
    unk20.Copy(a);
    unk38.Copy(b);
    unk50 = f;
    unk54.Set(bounds.x1, bounds.y1, bounds.x2, bounds.y2);
    unk64 = false;
}
