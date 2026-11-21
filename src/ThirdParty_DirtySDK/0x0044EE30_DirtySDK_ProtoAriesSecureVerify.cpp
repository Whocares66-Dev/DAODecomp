#include <string.h>
struct CryptMD5T { int data[23]; };
namespace DirtySDK {
void CryptMD5Init(CryptMD5T*);
void CryptMD5Update(CryptMD5T*, const void*, int);
void CryptMD5Final(CryptMD5T*, void*, int);
// FUNCTION: 0x0044EE30
int ProtoAriesSecureVerify(int* state, unsigned char* data, int size) {
    CryptMD5T context;
    int digest[4];
    if (!state[0] || !state[1]) return 0;
    if (size < 8) return -1;
    CryptMD5Init(&context);
    CryptMD5Update(&context, data, size - 8);
    CryptMD5Final(&context, digest, 16);
    return memcmp(data + size - 8, digest, 8) ? -2 : 0;
}
}
