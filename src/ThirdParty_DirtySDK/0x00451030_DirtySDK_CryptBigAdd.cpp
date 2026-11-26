#include "DirtySDK/Crypt.h"

namespace DirtySDK {

// FUNCTION: 0x00451030
static unsigned int CryptBigAdd(unsigned short* dst, const unsigned short* src1, const unsigned short* src2, int width) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int carry = 0;
    for (; width > 0; --width) {
        carry += *--src1;
        carry += *--src2;
        *--dst = (unsigned short)carry;
        carry >>= 16;
    }
    return carry;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigAdd((unsigned short*)result, (const unsigned short*)base, (const unsigned short*)result, modulusSize);
}

}
