#include <string.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptSha1 {
    unsigned int count;
    unsigned int partial;
    unsigned int state[5];
    unsigned char buf[64];
};

static void CryptSha1ToBytes(CryptSha1* ctx, unsigned char* out, unsigned int length) {
    if (length > 20) {
        length = 20;
    }
    for (unsigned int i = 0; i != length; ++i) {
        out[i] = (unsigned char)(ctx->state[i >> 2] >> ((3 - (i & 3)) * 8));
    }
}

// FUNCTION: 0x004503E0
static void CryptSha1ProcessBlock(CryptSha1* ctx, const unsigned char* data) {
    unsigned int w[80];
    int i;
    for (i = 0; i != 16; ++i) {
        w[i] = ((unsigned int)data[i * 4 + 0] << 24) | ((unsigned int)data[i * 4 + 1] << 16) |
               ((unsigned int)data[i * 4 + 2] << 8) | (unsigned int)data[i * 4 + 3];
    }
    for (i = 16; i != 80; ++i) {
        unsigned int t = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
        w[i] = (t << 1) | (t >> 31);
    }
    unsigned int a = ctx->state[0];
    unsigned int b = ctx->state[1];
    unsigned int c = ctx->state[2];
    unsigned int d = ctx->state[3];
    unsigned int e = ctx->state[4];
    for (i = 0; i != 20; ++i) {
        unsigned int t = ((a << 5) | (a >> 27)) + ((b & c) | ((~b) & d)) + e + w[i] + 0x5A827999u;
        e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = t;
    }
    for (; i != 40; ++i) {
        unsigned int t = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0x6ED9EBA1u;
        e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = t;
    }
    for (; i != 60; ++i) {
        unsigned int t = ((a << 5) | (a >> 27)) + ((b & c) | (b & d) | (c & d)) + e + w[i] + 0x8F1BBCDCu;
        e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = t;
    }
    for (i = 60; i != 80; ++i) {
        unsigned int t = ((a << 5) | (a >> 27)) + (b ^ c ^ d) + e + w[i] + 0xCA62C1D6u;
        e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = t;
    }
    ctx->state[0] += a;
    ctx->state[1] += b;
    ctx->state[2] += c;
    ctx->state[3] += d;
    ctx->state[4] += e;
}

void CryptSha1Final(CryptSha1* ctx, unsigned char* out, int length) {
    ctx->count += ctx->partial;
    unsigned char pad = 0x80;
    if (sizeof(ctx->buf) - ctx->partial < 9) {
        ctx->buf[ctx->partial] = pad;
        for (unsigned int pos = ctx->partial + 1; pos < sizeof(ctx->buf); ++pos) {
            ctx->buf[pos] = 0;
        }
        CryptSha1ProcessBlock(ctx, ctx->buf);
        pad = 0;
        ctx->partial = 0;
    }
    ctx->buf[ctx->partial] = pad;
    for (unsigned int pos = ctx->partial + 1; pos < 56; ++pos) {
        ctx->buf[pos] = 0;
    }
    ctx->buf[56] = 0;
    ctx->buf[57] = 0;
    ctx->buf[58] = 0;
    ctx->buf[59] = (unsigned char)(ctx->count >> 29);
    ctx->buf[60] = (unsigned char)(ctx->count >> 21);
    ctx->buf[61] = (unsigned char)(ctx->count >> 13);
    ctx->buf[62] = (unsigned char)(ctx->count >> 5);
    ctx->buf[63] = (unsigned char)(ctx->count << 3);
    CryptSha1ProcessBlock(ctx, ctx->buf);
    CryptSha1ToBytes(ctx, out, (unsigned int)length);
}

}
