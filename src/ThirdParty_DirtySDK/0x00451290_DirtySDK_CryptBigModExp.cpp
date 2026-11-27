#include <string.h>

namespace DirtySDK {

// 0x00451030: adds two n-word numbers; the output may alias an input; returns the carry out.
static int CryptBigAdd(unsigned short* out, const unsigned short* a, const unsigned short* b, int n)
{
    unsigned int carry = 0;
    b += n;
    a += n;
    out += n;
    for (; n > 0; --n) {
        --a;
        --b;
        carry = *b + (*a + carry);
        --out;
        *out = (unsigned short)carry;
        carry >>= 16;
    }
    return carry;
}

// 0x00451080: subtracts b from a over n words; returns the borrow out.
static int CryptBigSub(unsigned short* out, const unsigned short* a, const unsigned short* b, int n)
{
    unsigned int borrow = 0;
    a += n;
    b += n;
    out += n;
    for (; n > 0; --n) {
        --a;
        --b;
        unsigned int d = *a - *b - borrow;
        --out;
        *out = (unsigned short)d;
        borrow = (d >> 16) & 1;
    }
    return borrow;
}

// 0x004510D0: out = a * b mod m on n-word numbers, by bitwise double-and-add.
static void CryptBigModMul(unsigned short* out, const unsigned short* a, const unsigned short* b,
                           const unsigned short* m, int n)
{
    int buf0[128];
    int buf1[128];
    unsigned short* cur = (unsigned short*)buf0;
    unsigned short* alt = (unsigned short*)buf1;
    memset(cur, 0, n * 2);
    for (int i = n * 16 - 1; i >= 0; --i) {
        int carry = CryptBigAdd(cur, cur, cur, n);
        int borrow = CryptBigSub(alt, cur, m, n);
        if (borrow == 0 || carry != 0) {
            unsigned short* t = cur;
            cur = alt;
            alt = t;
        }
        int bit = i % 16;
        unsigned short mask = (unsigned short)(1 << bit);
        if (a[(n * 16 - i - 1) / 16] & mask) {
            carry = CryptBigAdd(cur, b, cur, n);
            borrow = CryptBigSub(alt, cur, m, n);
            if (borrow == 0 || carry != 0) {
                unsigned short* t = cur;
                cur = alt;
                alt = t;
            }
        }
    }
    memcpy(out, cur, n * 2);
}

// 0x004511F0: converts len big-endian bytes to words.
static int CryptBigFromBytes(unsigned short* dst, int words, int len, const unsigned char* src)
{
    int whole = len / 2;
    int half = (len + 1) / 2;
    if (words < 0) {
        words = half;
    } else if (words > half) {
        int pad = words - half;
        for (int i = half; words > i; ++i)
            dst[i - half] = 0;
        words -= pad;
        dst += pad;
    }
    if (whole != half) {
        *dst++ = *src++;
        --words;
    }
    for (; words > 0; --words) {
        *dst++ = (unsigned short)((src[0] << 8) | src[1]);
        src += 2;
    }
    return half;
}

// Modular exponentiation on byte strings: out = base ^ exponent mod modulus.
// FUNCTION: 0x00451290
static void CryptBigModExp(unsigned char* out, const unsigned char* modulus, const unsigned char* base,
                           int len, const unsigned char* exponent, int exponentLength)
{
    int resultWords[128];
    int modWords[128];
    int xWords[128];
    unsigned short* result = (unsigned short*)resultWords;
    unsigned short* mod = (unsigned short*)modWords;
    unsigned short* x = (unsigned short*)xWords;
    int n = CryptBigFromBytes(mod, -1, len, modulus);
    CryptBigFromBytes(x, -1, len, base);

    unsigned int e = 0;
    for (int i = 0; i < exponentLength; ++i)
        e = (e << 8) | exponent[i];

    if (e == 3) {
        CryptBigModMul(result, x, x, mod, n);
        CryptBigModMul(result, result, x, mod, n);
    } else if (e == 0x11) {
        CryptBigModMul(result, x, x, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, x, mod, n);
    } else if (e == 0x10001) {
        CryptBigModMul(result, x, x, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, x, mod, n);
    } else {
        memset(result, 0, sizeof(resultWords));
        result[n - 1] = 1;
        for (; e != 0; e >>= 1) {
            if (e & 1)
                CryptBigModMul(result, result, x, mod, n);
            CryptBigModMul(x, x, x, mod, n);
        }
    }

    int half = len / 2;
    const unsigned char* p = (const unsigned char*)(result + (n - half));
    unsigned char* q = out;
    for (; half > 0; --half) {
        *q++ = p[1];
        *q++ = p[0];
        p += 2;
    }
}

struct CryptRSA;

// The unit's caller 0x00451740 (its own annotated file is src/ThirdParty_DirtySDK/0x00451740_*). It is here only
// so that CryptBigModExp is called from this translation unit, which gives the original's register convention.
void CryptRSAEncrypt(CryptRSA* state)
{
    unsigned char* s = (unsigned char*)state;
    int* lengths = (int*)state;
    CryptBigModExp(s + 8, s + 0x408, s + 8, lengths[0], s + 0x509, lengths[1]);
}

}
