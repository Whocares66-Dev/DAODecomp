#include "Angle.h"
#include <xmmintrin.h>
#include <math.h>

// From src/Core/0x004CB490_Math_ReciprocalNR.cpp
namespace Math
{
float __cdecl ReciprocalNR(float x);
}

// From src/Core/0x004EAD30_Math_HomogeneousLength.cpp
namespace Math
{
// FUNCTION: 0x004EAD30
float __cdecl HomogeneousLength(float *v)
{
    __declspec(align(16)) float t[3];
    float zero = 0.0f;
    float scale = (v[3] != zero) ? 1.0f / v[3] : 1.0f;
    t[0] = v[0] * scale;
    t[1] = v[1] * scale;
    t[2] = v[2] * scale;
    float y = t[1];
    float x = t[0];
    float s = (x * x + y * y) + t[2] * t[2];
    return sqrtf(s);
}
} // namespace Math

// From src/Core/0x004EDDE0_Math_IsWithinTolerance.cpp
// Candidate for 0x004EDDE0 Math::IsWithinTolerance.

namespace Math
{
int __cdecl IsWithinTolerance(float a, float b, float tol);
}

// FUNCTION: 0x004EDD70
float Angle::Wrap(float angle, float lo, float hi)
{
    float a = angle;
    while (a < lo)
    {
        a = (float)(a + 360.0);
    }
    while (hi < a)
    {
        a = (float)(a - 360.0);
    }
    return a;
}

// FUNCTION: 0x004EDDE0
int __cdecl Math::IsWithinTolerance(float a, float b, float tol)
{
    if (!(tol + a < b) && a - tol <= b)
    {
        return 1;
    }
    return 0;
}

#include "dao_x87.h"

// From src/Core/0x004EDF40_Math_SineEaseLookup.cpp

namespace Math
{
float __cdecl SineEaseLookup(float t);
}

// From src/Core/0x0052CFF0_Math_FastSqrt.cpp
namespace Math
{
float __cdecl FastSqrt(float x);
}

static __forceinline float Rsqrt(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    r = r * ((3.0 - r * r * x) * 0.5);
    return r;
}

// FUNCTION: 0x0052CFF0
float __cdecl Math::FastSqrt(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * Rsqrt(x);
    return result;
}

namespace Math
{
float __cdecl FastSqrtNoRefine(float x);
}

static __forceinline float RsqrtEstimate(float x)
{
    float r;
    _mm_store_ss(&r, _mm_rsqrt_ss(_mm_load_ss(&x)));
    return r;
}

// FUNCTION: 0x0053CA20
float __cdecl Math::FastSqrtNoRefine(float x)
{
    float zero = 0.0f;
    float result = (x <= zero) ? 0.0f : x * RsqrtEstimate(x);
    return result;
}

#include "Math/SineFade.h"

// From src/Core/0x005CBC90_Math_SineEase.cpp
// FUNCTION: 0x005CBC90
float Math::SineEase::operator()(const float &from, const float &to, float t)
{
    float x = (float)(t * 3.1415927410125732 - 1.5707963705062866);
    float s = (float)sin(x);
    float h = (float)((s + 1.0) * 0.5);
    return (to - from) * h + from;
}

// From src/Core/0x0063BF60_Math_Lerp.cpp
namespace Math
{
float __stdcall Lerp(float a, float b, float t);
}

// FUNCTION: 0x005CC4D0
void Math::SineFade::Advance(float dt)
{
    float zero = 0.0f;
    float one = 1.0f;
    if (duration > zero && elapsed < duration)
    {
        elapsed += dt;
        if (duration < elapsed)
        {
            elapsed = duration;
        }
        fraction = elapsed / duration;
        if (fraction >= one)
        {
            fraction = one;
            active = false;
        }
        current = ease(from, to, fraction);
    }
}

// FUNCTION: 0x0063BF60
float __stdcall Math::Lerp(float a, float b, float t)
{
    return b + a * (t - b);
}

// From src/Core/0x0063BF80_Math_InverseLerp.cpp
// Candidate for 0x0063BF80 Math::InverseLerp. Check: python tools/daocheck.py
// <this file>

namespace Math
{
float __stdcall InverseLerp(float a, float b, float c);
}

// FUNCTION: 0x0063BF80
float __stdcall Math::InverseLerp(float a, float b, float c)
{
    return (a - b) / (c - b);
}

// From src/Core/0x0079C2D0_Math_Clamp.cpp
namespace Math
{
float __cdecl Clamp(float value, float maximum, float minimum);
}

#define MAXM(a, b) (((a) > (b)) ? (a) : (b))
#define MINM(a, b) (((a) < (b)) ? (a) : (b))

// FUNCTION: 0x0079C2D0
float __cdecl Math::Clamp(float value, float maximum, float minimum)
{
    return MINM(MAXM(value, minimum), maximum);
}

// From src/Core/0x00A28440_Math_FloatsToHalfFloats.cpp
namespace Math
{
unsigned short *__cdecl FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count);
}

// FUNCTION: 0x00A28440
unsigned short *__cdecl Math::FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count)
{
    unsigned int i = 0;
    if (i < count)
    {
        do
        {
            unsigned short &half = dest[i];
            half = 0;
            half |= (*reinterpret_cast<const unsigned int *>(&source[i]) >> 16) & 0x8000;

            int exponent = static_cast<int>((*reinterpret_cast<const unsigned int *>(&source[i]) >> 23) & 0xff) - 112;
            if (exponent < 0)
            {
                exponent = 0;
            }
            int exponentBits = (exponent & 0x1f) << 10;

            int mantissa = *reinterpret_cast<const unsigned int *>(&source[i]) & 0x7fffff;
            int roundBit = (mantissa >> 12) & 1;
            mantissa = (mantissa >> 13) & 0x3ff;
            if (roundBit != 0)
            {
                if (mantissa < 0x3ff)
                {
                    ++mantissa;
                }
                else if (exponentBits < 0x1f)
                {
                    mantissa = 0;
                    ++exponentBits;
                }
            }
            half |= static_cast<unsigned short>(exponentBits);
            half |= static_cast<unsigned short>(mantissa);
            ++i;
        } while (i < count);
    }
    return dest;
}

// From src/Core/0x00A2C4F0_Math_SphereVolume.cpp
namespace Math
{
float SphereVolume(float radius);
}

// FUNCTION: 0x00A2C4F0
float Math::SphereVolume(float radius)
{
    return (float)(radius * 4.188790446185777 * radius * radius);
}

// From src/Core/0x00A2C510_Math_BoxVolume.cpp
// Candidate for 0x00A2C510 Math::BoxVolume. Check: python tools/daocheck.py
// <this file> Put the declarations it needs above (classes, callees, globals),
// then the function.

namespace Math
{
float __cdecl BoxVolume(float *extents);
}

// FUNCTION: 0x00A2C510
float __cdecl Math::BoxVolume(float *extents)
{
    return extents[1] * extents[0] * extents[2];
}

// From src/Core/0x00A2C530_Math_CapsuleVolume.cpp
// Candidate for 0x00A2C530 Math::CapsuleVolume. Check: python tools/daocheck.py
// <this file>

namespace Math
{
float __cdecl SphereVolume(float radius);
float __cdecl CapsuleVolume(float length, float radius);
} // namespace Math

// FUNCTION: 0x00A2C530
float __cdecl Math::CapsuleVolume(float length, float radius)
{
    float fVar1;

    fVar1 = SphereVolume(radius);
    return radius * 3.1415927410125732 * radius * length + fVar1;
}
