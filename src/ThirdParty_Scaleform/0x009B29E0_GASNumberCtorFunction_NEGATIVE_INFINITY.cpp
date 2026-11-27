// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009B29E0
GASNumber GASNumberUtil::NEGATIVE_INFINITY()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0xFFF0000000000000) };
    return u.D;
}
