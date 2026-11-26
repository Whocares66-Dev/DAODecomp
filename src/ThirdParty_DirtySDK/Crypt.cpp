#include <intrin.h>
#include <string.h>
#include <stddef.h>
#include "DirtySDK/Crypt.h"

// From src/ThirdParty_DirtySDK/0x0044F010_DirtySDK_CryptArc4Init.cpp
namespace DirtySDK
{
struct CryptArc4T {
    unsigned char state[256];
    unsigned char walk;
    unsigned char swap;
};

// RC4 key schedule: 256-byte state, key, key length, iteration count.
// FUNCTION: 0x0044F010
void CryptArc4Init(CryptArc4T* st, const unsigned char* key, int keyLen, int iter)
{
    unsigned int i;
    unsigned char k;
    if (iter < 1)
        iter = 1;
    st->walk = 0;
    st->swap = 0;
    for (i = 0; i < 256; i++)
        st->state[i] = (unsigned char)i;
    if (keyLen > 0) {
        for (k = 0; iter > 0; iter--) {
            for (i = 0; i < 256; i++) {
                unsigned char t = st->state[i];
                k += key[i % (unsigned int)keyLen] + t;
                st->state[i] = st->state[k];
                st->state[k] = t;
            }
        }
    }
}
}

// From src/ThirdParty_DirtySDK/0x0044F0B0_DirtySDK_CryptArc4Apply.cpp
namespace DirtySDK
{
class CryptArc4State
{
public:
    unsigned char table[256];
    unsigned char i;
    unsigned char j;
};
// FUNCTION: 0x0044F0B0
void CryptArc4Apply(CryptArc4State* state, unsigned char* data, int length)
{
    unsigned int j = state->j;
    unsigned int i = state->i;

    while (length > 0) {
        unsigned int next = i + 1;
        i = next & 0xff;
        unsigned int a = state->table[i];
        unsigned int sum = j + a;
        j = sum & 0xff;
        unsigned int b = state->table[j];
        state->table[i] = b;
        state->table[j] = a;
        *data ^= state->table[(a + b) & 0xff];
        --length;
        ++data;
    }
    state->i = (unsigned char)i;
    state->j = (unsigned char)j;
}
}

// From src/ThirdParty_DirtySDK/0x004505A0_DirtySDK_CryptSha1Init.cpp
namespace DirtySDK
{
struct CryptSha1T {
    unsigned count;
    unsigned count2;
    unsigned state0;
    unsigned state1;
    unsigned state2;
    unsigned state3;
    unsigned state4;
};

// FUNCTION: 0x004505A0
void CryptSha1Init(CryptSha1T* ctx)
{
    ctx->count = 0;
    ctx->count2 = 0;
    ctx->state0 = 0x67452301;
    ctx->state1 = 0xefcdab89;
    ctx->state2 = 0x98badcfe;
    ctx->state3 = 0x10325476;
    ctx->state4 = 0xc3d2e1f0;
}
}

// From src/ThirdParty_DirtySDK/0x00450E40_DirtySDK_CryptMD5Init.cpp
namespace DirtySDK
{
struct CryptMD5T {
    int pad[0x48 / 4];
    unsigned count;
    unsigned state[4];
};

// FUNCTION: 0x00450E40
void CryptMD5Init(CryptMD5T* context)
{
    context->count = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}
}

// From src/ThirdParty_DirtySDK/0x00451640_DirtySDK_CryptRSAInit.cpp
namespace DirtySDK
{
// FUNCTION: 0x00451640
void CryptRSAInit(void* state, const void* modulus, int modulusLength, const void* exponent, int exponentLength)
{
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

// From src/ThirdParty_DirtySDK/0x004516A0_DirtySDK_CryptRSAInitMaster.cpp
namespace DirtySDK
{
unsigned int NetTick();
struct CryptRSAState {
    int size;
    int unk4;
    unsigned char data[1];
};
// FUNCTION: 0x004516A0
void CryptRSAInitMaster(CryptRSAState* state, const void* secret, int length)
{
    unsigned int seed = NetTick();
    int i;
    for (i = 0; i < state->size; ++i)
        state->data[i] = (seed & (1 << (i & 31))) != 0;
    for (i = 0; i < state->size; ++i) {
        unsigned char value = state->data[i];
        do {
            seed = (seed + 1) * 0x10dcd;
            value ^= (unsigned char)seed;
        } while (!value);
        state->data[i] = value;
    }
    int offset = state->size - length;
    state->data[0] = 0;
    state->data[1] = 2;
    state->data[offset - 1] = 0;
    memcpy(state->data + offset, secret, length);
}
}

// From src/ThirdParty_DirtySDK/0x00451730_DirtySDK_CryptRSAInitSignature.cpp
void* __cdecl memcpy(void* dst, const void* src, size_t count);
namespace DirtySDK
{
// FUNCTION: 0x00451730
void CryptRSAInitSignature(void* state, const void* data, size_t length)
{
    memcpy((char*)state + 8, data, length);
}
}

// From src/ThirdParty_DirtySDK/0x00450390_DirtySDK_CryptSha1ToBytes.cpp
namespace DirtySDK {

struct CryptSha1 {
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
};

// FUNCTION: 0x00450390
static void CryptSha1ToBytes(CryptSha1* ctx, unsigned char* out, unsigned int length) {
    if (length > 20) {
        length = 20;
    }
    for (unsigned int i = 0; i != length; ++i) {
        out[i] = (unsigned char)(ctx->state[i >> 2] >> ((3 - (i & 3)) * 8));
    }
}

void CryptSha1Final(CryptSha1* ctx, unsigned char* out, int length) {
    CryptSha1ToBytes(ctx, out, (unsigned int)length);
}

}
