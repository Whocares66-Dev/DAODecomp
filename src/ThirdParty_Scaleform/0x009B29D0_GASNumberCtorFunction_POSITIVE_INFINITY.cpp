// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009B29D0
GASNumber GASNumberUtil::POSITIVE_INFINITY()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0x7FF0000000000000) };
    return u.D;
}
