#include "DirtySDK/Crypt.h"

namespace DirtySDK {

// FUNCTION: 0x00451080
static unsigned int CryptBigSub(unsigned short* dst, const unsigned short* src1, const unsigned short* src2, int width) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int borrow = 0;
    for (; width > 0; --width) {
        unsigned int diff = (unsigned int)*--src1 - (unsigned int)*--src2 - borrow;
        *--dst = (unsigned short)diff;
        borrow = (diff >> 16) & 1;
    }
    return borrow;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigSub((unsigned short*)result, (const unsigned short*)base, (const unsigned short*)result, modulusSize);
}

}
