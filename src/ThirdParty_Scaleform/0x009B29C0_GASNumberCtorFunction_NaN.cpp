// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"

// FUNCTION: 0x009B29C0
GASNumber GASNumberUtil::NaN()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0xFFF8000000000000) };
    return u.D;
}
