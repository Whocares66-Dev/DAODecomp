#include "DirtySDK/Crypt.h"

namespace DirtySDK {

// FUNCTION: 0x004511F0
static int CryptBigFromBytes(const unsigned char* src, unsigned short* dst, int wanted, int count) {
    int fullWords = count / 2;
    int words = (count + 1) / 2;
    if (wanted < 0) {
        wanted = words;
    } else if (wanted > words) {
        while (wanted > words) {
            *dst++ = 0;
            --wanted;
        }
    }
    if (fullWords != words) {
        *dst++ = *src++;
        --wanted;
    }
    while (wanted > 0) {
        *dst++ = (unsigned short)((src[0] << 8) | src[1]);
        src += 2;
        --wanted;
    }
    return words;
}

void CryptBigModExp(void* result, void* base, int exponentSize, int modulusSize) {
    CryptBigFromBytes((const unsigned char*)base, (unsigned short*)result, modulusSize, exponentSize);
}

}
