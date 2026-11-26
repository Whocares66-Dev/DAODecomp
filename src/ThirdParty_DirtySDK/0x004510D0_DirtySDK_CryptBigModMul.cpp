#include <string.h>
#include "DirtySDK/Crypt.h"

namespace DirtySDK {

struct CryptRSA {
    int modLen;                 // +0x000
    int expLen;                 // +0x004
    unsigned char data[0x400];  // +0x008
    unsigned char mod[0x101];   // +0x408
    unsigned char exp[0x100];   // +0x509
};

static unsigned int CryptBigAdd(int width, unsigned short* dst, const unsigned short* src1, const unsigned short* src2) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int carry = 0;
    for (; width > 0; --width) {
        carry += *--src1;
        carry += *--src2;
        *--dst = (unsigned short)carry;
        carry >>= 16;
    }
    return carry;
}

static unsigned int CryptBigSub(int width, unsigned short* dst, const unsigned short* src1, const unsigned short* src2) {
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int borrow = 0;
    for (; width > 0; --width) {
        borrow = *--src1 - *--src2 - borrow;
        *--dst = (unsigned short)borrow;
        borrow = (borrow >> 16) & 1;
    }
    return borrow;
}

// FUNCTION: 0x004510D0
static void CryptBigModMul(unsigned short* dst, const unsigned short* src1, const unsigned short* src2, const unsigned short* mod, int width) {
    unsigned int workBuf[128];
    unsigned int tempBuf[128];
    unsigned short* cur = (unsigned short*)workBuf;
    unsigned short* alt = (unsigned short*)tempBuf;
    memset(cur, 0, width * 2);
    int totalBits = width * 16;
    int bit = totalBits - 1;
    if (bit >= 0) {
        do {
            int idx = totalBits - 1 - bit;
            unsigned int carry = CryptBigAdd(width, cur, cur, cur);
            if (CryptBigSub(width, alt, cur, mod) == 0 || carry != 0) {
                unsigned short* t = cur;
                cur = alt;
                alt = t;
            }
            if ((src1[idx / 16] & (unsigned short)(1 << (bit % 16))) != 0) {
                carry = CryptBigAdd(width, cur, cur, src2);
                if (CryptBigSub(width, alt, cur, mod) == 0 || carry != 0) {
                    unsigned short* t = cur;
                    cur = alt;
                    alt = t;
                }
            }
            --bit;
        } while (bit >= 0);
    }
    memcpy(dst, cur, width * 2);
}

static int CryptBigFromBytes(unsigned short* dst, int width, const unsigned char* src, int len) {
    int words = (len + 1) / 2;
    int full = len / 2;
    if (width < 0) {
        width = words;
    } else if (width > words) {
        int pad = width - words;
        memset(dst, 0, pad * 2);
        dst += pad;
        width -= pad;
    }
    if (full != words) {
        *dst++ = *src++;
        --width;
    }
    while (width > 0) {
        unsigned short w = ((unsigned short)src[0] << 8) | src[1];
        *dst++ = w;
        src += 2;
        --width;
    }
    return words;
}

static void CryptBigModExp(unsigned char* out, const unsigned char* mod, const unsigned char* base, int len, const unsigned char* exp, int expLen) {
    unsigned int resRaw[128];
    unsigned int modRaw[128];
    unsigned int baseRaw[128];
    unsigned short* res = (unsigned short*)resRaw;
    unsigned short* modBuf = (unsigned short*)modRaw;
    unsigned short* baseBuf = (unsigned short*)baseRaw;

    int width = CryptBigFromBytes(modBuf, -1, mod, len);
    CryptBigFromBytes(baseBuf, -1, base, len);

    unsigned int e = 0;
    for (int i = 0; i < expLen; ++i) {
        e = (e << 8) | exp[i];
    }

    if (e == 3) {
        CryptBigModMul(res, baseBuf, baseBuf, modBuf, width);
        CryptBigModMul(res, res, baseBuf, modBuf, width);
    } else if (e == 17) {
        CryptBigModMul(res, baseBuf, baseBuf, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, baseBuf, modBuf, width);
    } else if (e == 65537) {
        CryptBigModMul(res, baseBuf, baseBuf, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, res, modBuf, width);
        CryptBigModMul(res, res, baseBuf, modBuf, width);
    } else {
        memset(res, 0, sizeof(resRaw));
        res[width - 1] = 1;
        while (e != 0) {
            if (e & 1) {
                CryptBigModMul(res, res, baseBuf, modBuf, width);
            }
            CryptBigModMul(baseBuf, baseBuf, baseBuf, modBuf, width);
            e >>= 1;
        }
    }

    int words = len / 2;
    unsigned short* p = res + width - words;
    unsigned char* dst = out;
    for (; words > 0; --words, ++p) {
        *dst++ = (unsigned char)(*p >> 8);
        *dst++ = (unsigned char)(*p);
    }
}

void CryptRSAEncrypt(CryptRSA* state) {
    CryptBigModExp(state->data, state->mod, state->data, state->modLen, state->exp, state->expLen);
}

}
