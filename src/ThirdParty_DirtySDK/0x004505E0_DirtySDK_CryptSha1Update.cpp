#include <string.h>
#include <stdlib.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptSha1 {
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
    unsigned char buffer[64];
};

static void CryptSha1ProcessBlock(CryptSha1* ctx, const unsigned char* data) {
    unsigned int w[80];
    int i;
    for (i = 0; i < 16; ++i) {
        w[i] = ((unsigned int)data[0] << 24) | ((unsigned int)data[1] << 16) |
               ((unsigned int)data[2] << 8) | (unsigned int)data[3];
        data += 4;
    }
    for (i = 16; i < 80; ++i) {
        w[i] = _lrotl(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    }
    unsigned int a = ctx->state[0];
    unsigned int b = ctx->state[1];
    unsigned int c = ctx->state[2];
    unsigned int d = ctx->state[3];
    unsigned int e = ctx->state[4];
    for (i = 0; i < 20; ++i) {
        unsigned int t = _lrotl(a, 5) + ((b & c) | ((~b) & d)) + e + w[i] + 0x5a827999;
        e = d; d = c; c = _lrotl(b, 30); b = a; a = t;
    }
    for (; i < 40; ++i) {
        unsigned int t = _lrotl(a, 5) + (b ^ c ^ d) + e + w[i] + 0x6ed9eba1;
        e = d; d = c; c = _lrotl(b, 30); b = a; a = t;
    }
    for (; i < 60; ++i) {
        unsigned int t = _lrotl(a, 5) + ((b & c) | (b & d) | (c & d)) + e + w[i] + 0x8f1bbcdc;
        e = d; d = c; c = _lrotl(b, 30); b = a; a = t;
    }
    for (; i < 80; ++i) {
        unsigned int t = _lrotl(a, 5) + (b ^ c ^ d) + e + w[i] + 0xca62c1d6;
        e = d; d = c; c = _lrotl(b, 30); b = a; a = t;
    }
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
}

// FUNCTION: 0x004505E0
void CryptSha1Update(CryptSha1* ctx, const void* input, unsigned int length) {
    if (ctx->partial != 0) {
        unsigned int space = 64 - ctx->partial;
        unsigned int take = (space > length) ? length : space;
        memcpy(ctx->buffer + ctx->partial, input, take);
        input = (const unsigned char*)input + take;
        length -= take;
        if (take == space) {
            CryptSha1ProcessBlock(ctx, ctx->buffer);
            ctx->count += 64;
            ctx->partial = 0;
        } else {
            ctx->partial += take;
        }
    }
    while (length >= 64) {
        CryptSha1ProcessBlock(ctx, (const unsigned char*)input);
        ctx->count += 64;
        length -= 64;
        input = (const unsigned char*)input + 64;
    }
    if (length != 0) {
        memcpy(ctx->buffer + ctx->partial, input, length);
        ctx->partial += length;
    }
}

}
