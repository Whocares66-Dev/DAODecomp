// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"
#include <float.h>

// FUNCTION: 0x0091FDE0
// Tests for infinities and NaNs by checking the binary64 exponent.
int FUN_0091FDE0(double number)
{
    union { double value; unsigned __int64 bits; } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64;
}

// FUNCTION: 0x0092A970
// Tests for a NaN using the binary64 exponent and fraction.
int FUN_0092A970(double number)
{
    union { double value; unsigned __int64 bits; } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64 &&
           (representation.bits & 0x000fffffffffffffui64) != 0;
}

// FUNCTION: 0x009B29C0
GASNumber GASNumberUtil::NaN()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0xFFF8000000000000) };
    return u.D;
}

// FUNCTION: 0x009B29D0
GASNumber GASNumberUtil::POSITIVE_INFINITY()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0x7FF0000000000000) };
    return u.D;
}

// FUNCTION: 0x009B29E0
GASNumber GASNumberUtil::NEGATIVE_INFINITY()
{
    static const union { UInt64 I; Double D; } u = { GUINT64(0xFFF0000000000000) };
    return u.D;
}

// FUNCTION: 0x009B29F0
GASNumber GASNumberUtil::MIN_VALUE()
{
    return DBL_MIN;
}

// FUNCTION: 0x009B2A00
GASNumber GASNumberUtil::MAX_VALUE()
{
    return DBL_MAX;
}
