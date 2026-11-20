#include <string.h>

namespace DirtySDK {
// FUNCTION: 0x00451640
void CryptRSAInit(void* state, const void* modulus, int modulusLength,
                  const void* exponent, int exponentLength) {
    if (modulusLength > 0x100)
        modulusLength = 0x100;
    if (exponentLength > 0x100)
        exponentLength = 0x100;

    int* lengths = (int*)state;
    lengths[0] = modulusLength;
    lengths[1] = exponentLength;
    memcpy((char*)state + 0x408, modulus, modulusLength);
    memcpy((char*)state + 0x509, exponent, exponentLength);
}
}
