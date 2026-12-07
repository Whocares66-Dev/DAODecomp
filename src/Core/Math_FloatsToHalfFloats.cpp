// The original translation unit of the object 0x00A28440..0x00A28550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Vector3.h"
#include "Math/Vector3f.h"
#include <math.h>
#include <ostream>
#include "Math/Vector4f.h"
#include "Math/VectorUA4f.h"
#include <dao_x87.h>
#include <xmmintrin.h>
#include "Angle.h"
#include "Quaternion.h"
#include "Math/SineFade.h"
#include "Math/Math.h"

__forceinline void Multiply(volatile float &out, const volatile float &a, float b)
{
    out = a * b;
}

__forceinline void *operator new(unsigned int, Math::Vector4f *storage)
{
    return storage;
}

struct __declspec(align(16)) QuatCrossVec
{
    float x, y, z, w;
};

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

namespace GraphicsStructures
{

// FUNCTION: 0x00A284E0
float *__cdecl ConvertFloat16ToFloat32(float *destination, unsigned short *source, unsigned int count)
{
    unsigned int *d = reinterpret_cast<unsigned int *>(destination);
    unsigned int i;
    for (i = 0; i < count; ++i)
    {
        d[i] = 0;
        unsigned int sign = (source[i] & 0xffff8000u) << 16;
        d[i] = sign;
        unsigned int exponent = (((source[i] >> 10) & 0x1fu) + 112u) << 23;
        unsigned int mantissa = (source[i] & 0x3ffu) << 13;
        d[i] |= exponent;
        d[i] |= mantissa;
    }
    return destination;
}

} // namespace GraphicsStructures
