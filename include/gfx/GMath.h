#ifndef INC_GMATH_H
#define INC_GMATH_H

#include "GTypes.h"

#ifdef GFC_MATH_H
#include GFC_MATH_H
#elif defined(GFC_OS_WINCE)
#include <cmath>
#elif defined(GFC_CC_RENESAS)
#include <math.h>
#include <mathf.h>
#else
#include <math.h>
#endif

#define GFC_MATH_EPSILON ((Double)1.0e-12)
#define GFC_MATH_E ((Double)2.7182818284590452354)
#define GFC_MATH_LOG2E ((Double)1.4426950408889634074)
#define GFC_MATH_LOG10E ((Double)0.43429448190325182765)
#define GFC_MATH_LN2 ((Double)0.69314718055994530942)
#define GFC_MATH_LN10 ((Double)2.30258509299404568402)
#define GFC_MATH_PI ((Double)3.14159265358979323846)
#define GFC_MATH_PI_2 ((Double)1.57079632679489661923)
#define GFC_MATH_PI_3 ((Double)1.04719755119659774615)
#define GFC_MATH_PI_4 ((Double)0.78539816339744830962)
#define GFC_MATH_1_PI ((Double)0.31830988618379067154)
#define GFC_MATH_2_PI ((Double)0.63661977236758134308)
#define GFC_MATH_2_SQRTPI ((Double)1.12837916709551257390)
#define GFC_MATH_SQRT2 ((Double)1.41421356237309504880)
#define GFC_MATH_SQRT1_2 ((Double)0.70710678118654752440)
#define GFC_MATH_DEGTORAD ((Double)0.01745329251994329577)

#define GFC_DEGTORAD(d) ((d) * (GFC_MATH_PI) / ((Double)180.0))
#define GFC_RADTODEG(r) ((r) * ((Double)180.0) / (GFC_MATH_PI))

GINLINE SInt gfchop(Float f)
{
    return (SInt)f;
}
GINLINE SInt gfrnd(Float f)
{
    return gfchop(f + 0.5f);
}
GINLINE Float gflerp(Float a, Float b, Float f)
{
    return (b - a) * f + a;
}
GINLINE Float glog2f(Float f)
{
    return logf(f) / (Float)GFC_MATH_LN2;
}

#endif
