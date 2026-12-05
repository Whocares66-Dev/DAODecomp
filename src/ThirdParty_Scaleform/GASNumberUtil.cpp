// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxNumber.h"
#include <float.h>

unsigned int __cdecl gfc_sprintf(char *, unsigned int, const char *, ...);

// FUNCTION: 0x0091FDE0
// Tests for infinities and NaNs by checking the binary64 exponent.
int FUN_0091FDE0(double number)
{
    union {
        double value;
        unsigned __int64 bits;
    } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64;
}

// FUNCTION: 0x0092A970
// Tests for a NaN using the binary64 exponent and fraction.
int FUN_0092A970(double number)
{
    union {
        double value;
        unsigned __int64 bits;
    } representation;
    representation.value = number;
    return (representation.bits & 0x7ff0000000000000ui64) == 0x7ff0000000000000ui64 &&
           (representation.bits & 0x000fffffffffffffui64) != 0;
}

// FUNCTION: 0x0092FD70 GASNumberUtil::IsPOSITIVE_INFINITY
bool (*EmitIsPositiveInfinity())(GASNumber)
{
    return &GASNumberUtil::IsPOSITIVE_INFINITY;
}

// FUNCTION: 0x0092FDA0 GASNumberUtil::IsNEGATIVE_INFINITY
bool (*EmitIsNegativeInfinity())(GASNumber)
{
    return &GASNumberUtil::IsNEGATIVE_INFINITY;
}

// FUNCTION: 0x009B29C0
GASNumber GASNumberUtil::NaN()
{
    static const union {
        UInt64 I;
        Double D;
    } u = {GUINT64(0xFFF8000000000000)};
    return u.D;
}

// FUNCTION: 0x009B29D0
GASNumber GASNumberUtil::POSITIVE_INFINITY()
{
    static const union {
        UInt64 I;
        Double D;
    } u = {GUINT64(0x7FF0000000000000)};
    return u.D;
}

// FUNCTION: 0x009B29E0
GASNumber GASNumberUtil::NEGATIVE_INFINITY()
{
    static const union {
        UInt64 I;
        Double D;
    } u = {GUINT64(0xFFF0000000000000)};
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

// FUNCTION: 0x009B2A10
bool GASNumberUtil::IsPOSITIVE_ZERO(GASNumber value)
{
    extern const UInt64 g_gasNumberNegZeroBits;
    return memcmp(&value, &g_gasNumberNegZeroBits, sizeof(value)) == 0;
}

// FUNCTION: 0x009B2AB0
bool GASNumberUtil::IsNEGATIVE_ZERO(GASNumber value)
{
    extern const UInt64 g_gasNumberPosInfBits;
    return memcmp(&value, &g_gasNumberPosInfBits, sizeof(value)) == 0;
}

// FUNCTION: 0x009B2B50
const char *GASNumberUtil::IntToString(SInt32 value, GFxString &destStr, int radix)
{
    char buffer[129];
    char *text = buffer;
    switch (radix)
    {
    case 2: {
        unsigned mask = 1;
        char *p = buffer + 128;
        *p = 0;
        text = 0;
        for (int i = 32; i; --i)
        {
            --p;
            if (value & mask)
            {
                *p = '1';
                text = p;
            }
            else
                *p = '0';
            if (!(mask <<= 1))
                mask = 1;
        }
        if (!text)
            text = buffer + 127;
        break;
    }
    case 8:
        gfc_sprintf(buffer, 129, "%o", value);
        break;
    case 16:
        gfc_sprintf(buffer, 129, "%x", value);
        break;
    default:
        gfc_sprintf(text, 129, "%d", value);
        break;
    }
    destStr = text;
    return destStr.ToCStr();
}

// FUNCTION: 0x009B2E20
const char *GASNumberUtil::ToString(GASNumber value, GFxString &destStr, int radix)
{
    char fmt[20];
    char buf[129];
    const char *format;
    if (radix > 0)
        format = "%.14g";
    else
    {
        gfc_sprintf(fmt, 20, "%%.%dg", radix >= -14 ? -radix : 14);
        format = fmt;
        radix = 10;
    }
    if (IsNaN(value))
        destStr = "NaN";
    else if (IsPOSITIVE_INFINITY(value))
        destStr = "Infinity";
    else if (IsNEGATIVE_INFINITY(value))
        destStr = "-Infinity";
    else
    {
        switch (radix)
        {
        case 10:
            gfc_sprintf(buf, 129, format, value);
            break;
        case 2:
        case 8:
        case 16:
            return IntToString((SInt32)value, destStr, radix);
        }
        destStr = buf;
    }
    return destStr.ToCStr();
}
