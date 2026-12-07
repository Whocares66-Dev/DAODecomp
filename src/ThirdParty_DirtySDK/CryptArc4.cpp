// TOOLCHAIN: rtm
#include "DirtySDK/CryptState.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include <stddef.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK
{
unsigned int NetTick();
}

void *__cdecl memcpy(void *dst, const void *src, size_t count);

namespace DirtySDK
{
// RC4 key schedule: 256-byte state, key, key length, iteration count.
// FUNCTION: 0x0044F010
void CryptArc4Init(CryptArc4 *st, const unsigned char *key, int keyLen, int iter)
{
    unsigned int i;
    unsigned char k;
    if (iter < 1)
        iter = 1;
    st->walk = 0;
    st->swap = 0;
    for (i = 0; i < 256; i++)
        st->state[i] = (unsigned char)i;
    if (keyLen > 0)
    {
        for (k = 0; iter > 0; iter--)
        {
            for (i = 0; i < 256; i++)
            {
                unsigned char t = st->state[i];
                k += key[i % (unsigned int)keyLen] + t;
                st->state[i] = st->state[k];
                st->state[k] = t;
            }
        }
    }
}

// FUNCTION: 0x0044F0B0
void CryptArc4Apply(CryptArc4 *state, unsigned char *data, int length)
{
    unsigned int j = state->swap;
    unsigned int i = state->walk;

    while (length > 0)
    {
        unsigned int next = i + 1;
        i = next & 0xff;
        unsigned int a = state->state[i];
        unsigned int sum = j + a;
        j = sum & 0xff;
        unsigned int b = state->state[j];
        state->state[i] = b;
        state->state[j] = a;
        *data ^= state->state[(a + b) & 0xff];
        --length;
        ++data;
    }
    state->walk = (unsigned char)i;
    state->swap = (unsigned char)j;
}
} // namespace DirtySDK
