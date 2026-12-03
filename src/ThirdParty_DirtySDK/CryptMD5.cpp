// TOOLCHAIN: rtm
#include "DirtySDK/CryptState.h"
#include <string.h>
#include <stdlib.h>

namespace DirtySDK
{

const char *g_cryptMd5HexDigits = "0123456789abcdef";

// FUNCTION: 0x00450760
static void CryptMD5ProcessBlock(CryptMD5 *ctx, const unsigned char *data)
{
    unsigned int a, b, c, d;
    unsigned int words[16];
    data += sizeof(words);
    volatile unsigned int *x = words + 16;
    do
    {
        b = *--data;
        b = (b << 8) + *--data;
        b = (b << 8) + *--data;
        b = (b << 8) + *--data;
        *--x = b;
    } while (x != words);

    a = ctx->state[0];
    b = ctx->state[1];
    c = ctx->state[2];
    d = ctx->state[3];

#define F(x, y, z) ((z) ^ ((x) & ((y) ^ (z))))
#define G(x, y, z) ((y) ^ ((z) & ((x) ^ (y))))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~(z))))
#define STEP(f, a, b, c, d, k, shift, constant)                                                                        \
    do                                                                                                                 \
    {                                                                                                                  \
        (a) += f((b), (c), (d));                                                                                       \
        (a) += x[(k)];                                                                                                 \
        (a) += (constant);                                                                                             \
        (a) = ((a) << (shift)) | ((a) >> (32 - (shift)));                                                              \
        (a) += (b);                                                                                                    \
    } while (0)

    STEP(F, a, b, c, d, 0, 7, 0xd76aa478);
    STEP(F, d, a, b, c, 1, 12, 0xe8c7b756);
    STEP(F, c, d, a, b, 2, 17, 0x242070db);
    STEP(F, b, c, d, a, 3, 22, 0xc1bdceee);
    STEP(F, a, b, c, d, 4, 7, 0xf57c0faf);
    STEP(F, d, a, b, c, 5, 12, 0x4787c62a);
    STEP(F, c, d, a, b, 6, 17, 0xa8304613);
    STEP(F, b, c, d, a, 7, 22, 0xfd469501);
    STEP(F, a, b, c, d, 8, 7, 0x698098d8);
    STEP(F, d, a, b, c, 9, 12, 0x8b44f7af);
    STEP(F, c, d, a, b, 10, 17, 0xffff5bb1);
    STEP(F, b, c, d, a, 11, 22, 0x895cd7be);
    STEP(F, a, b, c, d, 12, 7, 0x6b901122);
    STEP(F, d, a, b, c, 13, 12, 0xfd987193);
    STEP(F, c, d, a, b, 14, 17, 0xa679438e);
    STEP(F, b, c, d, a, 15, 22, 0x49b40821);

    STEP(G, a, b, c, d, 1, 5, 0xf61e2562);
    STEP(G, d, a, b, c, 6, 9, 0xc040b340);
    STEP(G, c, d, a, b, 11, 14, 0x265e5a51);
    STEP(G, b, c, d, a, 0, 20, 0xe9b6c7aa);
    STEP(G, a, b, c, d, 5, 5, 0xd62f105d);
    STEP(G, d, a, b, c, 10, 9, 0x02441453);
    STEP(G, c, d, a, b, 15, 14, 0xd8a1e681);
    STEP(G, b, c, d, a, 4, 20, 0xe7d3fbc8);
    STEP(G, a, b, c, d, 9, 5, 0x21e1cde6);
    STEP(G, d, a, b, c, 14, 9, 0xc33707d6);
    STEP(G, c, d, a, b, 3, 14, 0xf4d50d87);
    STEP(G, b, c, d, a, 8, 20, 0x455a14ed);
    STEP(G, a, b, c, d, 13, 5, 0xa9e3e905);
    STEP(G, d, a, b, c, 2, 9, 0xfcefa3f8);
    STEP(G, c, d, a, b, 7, 14, 0x676f02d9);
    STEP(G, b, c, d, a, 12, 20, 0x8d2a4c8a);

    STEP(H, a, b, c, d, 5, 4, 0xfffa3942);
    STEP(H, d, a, b, c, 8, 11, 0x8771f681);
    STEP(H, c, d, a, b, 11, 16, 0x6d9d6122);
    STEP(H, b, c, d, a, 14, 23, 0xfde5380c);
    STEP(H, a, b, c, d, 1, 4, 0xa4beea44);
    STEP(H, d, a, b, c, 4, 11, 0x4bdecfa9);
    STEP(H, c, d, a, b, 7, 16, 0xf6bb4b60);
    STEP(H, b, c, d, a, 10, 23, 0xbebfbc70);
    STEP(H, a, b, c, d, 13, 4, 0x289b7ec6);
    STEP(H, d, a, b, c, 0, 11, 0xeaa127fa);
    STEP(H, c, d, a, b, 3, 16, 0xd4ef3085);
    STEP(H, b, c, d, a, 6, 23, 0x04881d05);
    STEP(H, a, b, c, d, 9, 4, 0xd9d4d039);
    STEP(H, d, a, b, c, 12, 11, 0xe6db99e5);
    STEP(H, c, d, a, b, 15, 16, 0x1fa27cf8);
    STEP(H, b, c, d, a, 2, 23, 0xc4ac5665);

    STEP(I, a, b, c, d, 0, 6, 0xf4292244);
    STEP(I, d, a, b, c, 7, 10, 0x432aff97);
    STEP(I, c, d, a, b, 14, 15, 0xab9423a7);
    STEP(I, b, c, d, a, 5, 21, 0xfc93a039);
    STEP(I, a, b, c, d, 12, 6, 0x655b59c3);
    STEP(I, d, a, b, c, 3, 10, 0x8f0ccc92);
    STEP(I, c, d, a, b, 10, 15, 0xffeff47d);
    STEP(I, b, c, d, a, 1, 21, 0x85845dd1);
    STEP(I, a, b, c, d, 8, 6, 0x6fa87e4f);
    STEP(I, d, a, b, c, 15, 10, 0xfe2ce6e0);
    STEP(I, c, d, a, b, 6, 15, 0xa3014314);
    STEP(I, b, c, d, a, 13, 21, 0x4e0811a1);
    STEP(I, a, b, c, d, 4, 6, 0xf7537e82);
    STEP(I, d, a, b, c, 11, 10, 0xbd3af235);
    STEP(I, c, d, a, b, 2, 15, 0x2ad7d2bb);
    STEP(I, b, c, d, a, 9, 21, 0xeb86d391);

#undef F
#undef G
#undef H
#undef I
#undef STEP

    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
}

// FUNCTION: 0x00450E40
void CryptMD5Init(CryptMD5 *context)
{
    context->count = 0;
    context->state[0] = 0x67452301;
    context->state[1] = 0xefcdab89;
    context->state[2] = 0x98badcfe;
    context->state[3] = 0x10325476;
}

// FUNCTION: 0x00450E70
void CryptMD5Update(CryptMD5 *ctx, const void *input, int length)
{
    const unsigned char *data = (const unsigned char *)input;
    if (length < 0)
    {
        for (length = 0; data[length] != 0; ++length)
        {
        }
    }
    unsigned int offset = ctx->count & 0x3f;
    ctx->count += length;
    if (offset > 0)
    {
        int needed = 0x40 - offset;
        if (length < needed)
        {
            memcpy(((unsigned char *)ctx->buffer) + offset, data, length);
            return;
        }
        memcpy(((unsigned char *)ctx->buffer) + offset, data, needed);
        data += needed;
        length -= needed;
        CryptMD5ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
    }
    while (length >= 0x40)
    {
        CryptMD5ProcessBlock(ctx, data);
        data += 0x40;
        length -= 0x40;
    }
    if (length > 0)
    {
        memcpy(((unsigned char *)ctx->buffer), data, length);
    }
}

// FUNCTION: 0x00450F20
void CryptMD5Final(CryptMD5 *ctx, void *output, int length)
{
    unsigned int val = 0;
    unsigned char *__restrict out = (unsigned char *)output;
    int n = ctx->count & 63;
    ((unsigned char *)ctx->buffer)[n++] = 0x80;
    if (n > 56)
    {
        ((unsigned char *)ctx->buffer)[n] = 0;
        ((unsigned char *)ctx->buffer)[n + 1] = 0;
        ((unsigned char *)ctx->buffer)[n + 2] = 0;
        ((unsigned char *)ctx->buffer)[n + 3] = 0;
        ((unsigned char *)ctx->buffer)[n + 4] = 0;
        ((unsigned char *)ctx->buffer)[n + 5] = 0;
        ((unsigned char *)ctx->buffer)[n + 6] = 0;
        ((unsigned char *)ctx->buffer)[n + 7] = 0;
        CryptMD5ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
        n = 0;
    }
    ((unsigned char *)ctx->buffer)[n] = 0;
    ((unsigned char *)ctx->buffer)[n + 1] = 0;
    ((unsigned char *)ctx->buffer)[n + 2] = 0;
    unsigned int i = (n + 3) >> 2;
    unsigned int *p = (unsigned int *)((unsigned char *)ctx->buffer) + i;
    do
    {
        *p++ = 0;
        ++i;
    } while (i < 16);
    ((unsigned char *)ctx->buffer)[56] = (unsigned char)(ctx->count << 3);
    ((unsigned char *)ctx->buffer)[57] = (unsigned char)(ctx->count >> 5);
    ((unsigned char *)ctx->buffer)[58] = (unsigned char)(ctx->count >> 13);
    ((unsigned char *)ctx->buffer)[59] = (unsigned char)(ctx->count >> 21);
    ((unsigned char *)ctx->buffer)[60] = (unsigned char)(ctx->count >> 29);
    CryptMD5ProcessBlock(ctx, ((unsigned char *)ctx->buffer));
    for (int j = 0; j < 16; ++j)
    {
        if ((j & 3) == 0)
        {
            val = ctx->state[j >> 2];
        }
        if (length >= 33)
        {
            *out++ = g_cryptMd5HexDigits[(val >> 4) & 15];
            *out++ = g_cryptMd5HexDigits[val & 15];
        }
        else if (j < length)
        {
            *out++ = (unsigned char)val;
        }
        val >>= 8;
    }
    if (length >= 33)
    {
        *out = 0;
    }
}

} // namespace DirtySDK
