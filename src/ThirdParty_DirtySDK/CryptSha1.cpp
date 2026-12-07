// TOOLCHAIN: rtm
#include "DirtySDK/CryptState.h"
#include "dao_vc8_intrin.h"
#include <string.h>
#include <stddef.h>
#include "DirtySDK/Crypt.h"
#include <stdlib.h>

namespace DirtySDK
{
unsigned int NetTick();

// FUNCTION: 0x00450390
static void CryptSha1ToBytes(CryptSha1 *ctx, unsigned char *out, unsigned int length)
{
    if (length > 20)
    {
        length = 20;
    }
    for (unsigned int i = 0; i != length; ++i)
    {
        out[i] = (unsigned char)(ctx->state[i >> 2] >> ((3 - (i & 3)) * 8));
    }
}

// FUNCTION: 0x004503E0
static void CryptSha1ProcessBlock(CryptSha1 *ctx, const unsigned char *data)
{
    unsigned int w[80];
    int i;
    for (i = 0; i != 16; ++i)
    {
        w[i] = ((unsigned int)data[i * 4 + 0] << 24) | ((unsigned int)data[i * 4 + 1] << 16) |
               ((unsigned int)data[i * 4 + 2] << 8) | (unsigned int)data[i * 4 + 3];
    }
    for (i = 16; i != 80; ++i)
    {
        unsigned int t = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
        w[i] = (t << 1) | (t >> 31);
    }
    unsigned int a = ctx->state[0];
    unsigned int b = ctx->state[1];
    unsigned int c = ctx->state[2];
    unsigned int d = ctx->state[3];
    unsigned int e = ctx->state[4];
    for (i = 0; i != 20; ++i)
    {
        unsigned int t = ((a << 5) | (a >> 27)) + ((b & c) | ((~b) & d)) + e + w[i] + 0x5A827999u;
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = t;
    }
    for (; i != 40; ++i)
    {
        unsigned int t = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0x6ED9EBA1u;
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = t;
    }
    for (; i != 60; ++i)
    {
        unsigned int t = ((a << 5) | (a >> 27)) + ((b & c) | (b & d) | (c & d)) + e + w[i] + 0x8F1BBCDCu;
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = t;
    }
    for (i = 60; i != 80; ++i)
    {
        unsigned int t = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0xCA62C1D6u;
        e = d;
        d = c;
        c = (b << 30) | (b >> 2);
        b = a;
        a = t;
    }
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
}

// FUNCTION: 0x004505A0
void CryptSha1Init(CryptSha1 *ctx)
{
    ctx->count = 0;
    ctx->partial = 0;
    ctx->state[0] = 0x67452301;
    ctx->state[1] = 0xefcdab89;
    ctx->state[2] = 0x98badcfe;
    ctx->state[3] = 0x10325476;
    ctx->state[4] = 0xc3d2e1f0;
}

// FUNCTION: 0x004505E0
void CryptSha1Update(CryptSha1 *ctx, const void *input, unsigned int length)
{
    if (ctx->partial != 0)
    {
        unsigned int space = 64 - ctx->partial;
        unsigned int take = (space > length) ? length : space;
        memcpy(((unsigned char *)ctx->buffer) + ctx->partial, input, take);
        input = (const unsigned char *)input + take;
        length -= take;
        if (take == space)
        {
            CryptSha1ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
            ctx->count += 64;
            ctx->partial = 0;
        }
        else
        {
            ctx->partial += take;
        }
    }
    while (length >= 64)
    {
        CryptSha1ProcessBlock(ctx, (const unsigned char *)input);
        ctx->count += 64;
        length -= 64;
        input = (const unsigned char *)input + 64;
    }
    if (length != 0)
    {
        memcpy(((unsigned char *)ctx->buffer) + ctx->partial, input, length);
        ctx->partial += length;
    }
}

// FUNCTION: 0x00450690
void CryptSha1Final(CryptSha1 *ctx, unsigned char *out, int length)
{
    ctx->count += ctx->partial;
    unsigned char pad = 0x80;
    if (sizeof(ctx->buffer) - ctx->partial < 9)
    {
        ((unsigned char *)ctx->buffer)[ctx->partial] = pad;
        const unsigned int bufferSize = sizeof(ctx->buffer);
        for (unsigned int pos = ctx->partial + 1; pos < bufferSize; ++pos)
        {
            ((unsigned char *)ctx->buffer)[pos] = 0;
        }
        CryptSha1ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
        pad = 0;
        ctx->partial = 0;
    }
    ((unsigned char *)ctx->buffer)[ctx->partial] = pad;
    for (unsigned int pos = ctx->partial + 1; pos < 56; ++pos)
    {
        ((unsigned char *)ctx->buffer)[pos] = 0;
    }
    ((unsigned char *)ctx->buffer)[56] = 0;
    ((unsigned char *)ctx->buffer)[57] = 0;
    ((unsigned char *)ctx->buffer)[58] = 0;
    ((unsigned char *)ctx->buffer)[59] = (unsigned char)(ctx->count >> 29);
    ((unsigned char *)ctx->buffer)[60] = (unsigned char)(ctx->count >> 21);
    ((unsigned char *)ctx->buffer)[61] = (unsigned char)(ctx->count >> 13);
    ((unsigned char *)ctx->buffer)[62] = (unsigned char)(ctx->count >> 5);
    ((unsigned char *)ctx->buffer)[63] = (unsigned char)(ctx->count << 3);
    CryptSha1ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
    CryptSha1ToBytes(ctx, out, (unsigned int)length);
}
} // namespace DirtySDK
