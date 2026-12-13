// The original translation unit of the object 0x00A28440..0x00A28550 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/CorePCH.h"
#include "Math/Math.h"
#include "Math_FloatsToHalfFloats.h"
#include <string.h>

// Binary32 uses a bias of 127 and binary16 uses 15.
static const int kExponentBiasDifference = 127 - 15;

// FUNCTION: 0x00A28440
unsigned short *__cdecl Math::FloatsToHalfFloats(unsigned short *dest, const float *source, unsigned int count)
{
    // The sign is read separately. VC8 reloads the source word for the exponent and mantissa.
    const unsigned int *words = reinterpret_cast<const unsigned int *>(source);
    for (unsigned int i = 0; i < count; ++i)
    {
        unsigned short &half = dest[i];
        half = 0;
        half |= (words[i] >> 16) & 0x8000;

        int exponent = static_cast<int>((words[i] >> 23) & 0xff) - kExponentBiasDifference;
        if (exponent < 0)
            exponent = 0;
        int exponentBits = (exponent & 0x1f) << 10;

        int mantissa = words[i] & 0x7fffff;
        const int roundBit = (mantissa >> 12) & 1;
        mantissa = (mantissa >> 13) & 0x3ff;
        if (roundBit != 0)
        {
            if (mantissa < 0x3ff)
            {
                ++mantissa;
            }
            else if (exponentBits < 0x1f)
            {
                // The game compares and increments the already shifted exponent.
                mantissa = 0;
                ++exponentBits;
            }
        }
        half |= static_cast<unsigned short>(exponentBits);
        half |= static_cast<unsigned short>(mantissa);
    }
    return dest;
}

namespace GraphicsStructures
{

// FUNCTION: 0x00A284E0
float *__cdecl ConvertFloat16ToFloat32(float *destination, const unsigned short *source, unsigned int count)
{
    for (unsigned int i = 0; i < count; ++i)
    {
        // The original writes zero and the sign before reading the exponent and mantissa.
        float &output = destination[i];
        const unsigned int zero = 0;
        memcpy(&output, &zero, sizeof(output));
        const unsigned int sign = (source[i] & 0x8000u) << 16;
        memcpy(&output, &sign, sizeof(output));

        // The game applies the bias to all exponents, including zero and 31.
        const unsigned int exponent = (((source[i] >> 10) & 0x1fu) + kExponentBiasDifference) << 23;
        const unsigned int mantissa = (source[i] & 0x3ffu) << 13;
        const unsigned int signAndExponent = sign | exponent;
        memcpy(&output, &signAndExponent, sizeof(output));
        const unsigned int bits = signAndExponent | mantissa;
        memcpy(&output, &bits, sizeof(output));
    }
    return destination;
}

} // namespace GraphicsStructures
