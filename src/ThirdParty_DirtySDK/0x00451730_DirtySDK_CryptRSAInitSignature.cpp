#include <stddef.h>
void* __cdecl memcpy(void* dst, const void* src, size_t count);
namespace DirtySDK {
// FUNCTION: 0x00451730
void CryptRSAInitSignature(void* state, const void* data, size_t length) {
    memcpy((char*)state + 8, data, length);
}
}
