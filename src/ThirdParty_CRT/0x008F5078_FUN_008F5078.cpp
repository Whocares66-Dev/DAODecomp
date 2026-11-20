#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)
// Returns the exponent bits, or the full word for a special exponent.
// FUNCTION: 0x008F5078
unsigned int FUN_008F5078(unsigned int ignored, volatile unsigned int value)
{
    unsigned int exponent = value & 0x7ff00000;
    if (exponent != 0x7ff00000) {
        _ReadWriteBarrier();
        return exponent;
    }
    return value;
}
