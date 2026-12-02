// TOOLCHAIN: rtm
#include "DirtySDK/CryptState.h"
#include "DirtySDK/Net.h"
#include <windows.h>
#include "DirtySDK/Crypt.h"
#include <string.h>
#include <stddef.h>

namespace DirtySDK
{
void ProtoUpnpControl(void *upnp, unsigned int a, unsigned int b, int c, int d);

struct CryptRSA;

// FUNCTION: 0x00451030
static unsigned int CryptBigAdd(int width, unsigned short *dst, const unsigned short *src1, const unsigned short *src2)
{
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int carry = 0;
    for (; width > 0; --width)
    {
        carry += *--src1;
        carry += *--src2;
        *--dst = (unsigned short)carry;
        carry >>= 16;
    }
    return carry;
}

// FUNCTION: 0x00451080
static unsigned int CryptBigSub(int width, unsigned short *dst, const unsigned short *src1, const unsigned short *src2)
{
    src1 += width;
    src2 += width;
    dst += width;
    unsigned int borrow = 0;
    for (; width > 0; --width)
    {
        unsigned int diff = (unsigned int)*--src1 - (unsigned int)*--src2 - borrow;
        *--dst = (unsigned short)diff;
        borrow = (diff >> 16) & 1;
    }
    return borrow;
}

// FUNCTION: 0x004510D0
static void CryptBigModMul(unsigned short *dst, const unsigned short *src1, const unsigned short *src2,
                           const unsigned short *mod, int width)
{
    unsigned int workBuf[128];
    unsigned int tempBuf[128];
    unsigned short *cur = (unsigned short *)workBuf;
    unsigned short *alt = (unsigned short *)tempBuf;
    memset(cur, 0, width * 2);
    int totalBits = width * 16;
    int bit = totalBits - 1;
    if (bit >= 0)
    {
        do
        {
            int idx = totalBits - 1 - bit;
            unsigned int carry = CryptBigAdd(width, cur, cur, cur);
            if (CryptBigSub(width, alt, cur, mod) == 0 || carry != 0)
            {
                unsigned short *t = cur;
                cur = alt;
                alt = t;
            }
            if ((src1[idx / 16] & (unsigned short)(1 << (bit % 16))) != 0)
            {
                carry = CryptBigAdd(width, cur, cur, src2);
                if (CryptBigSub(width, alt, cur, mod) == 0 || carry != 0)
                {
                    unsigned short *t = cur;
                    cur = alt;
                    alt = t;
                }
            }
            --bit;
        } while (bit >= 0);
    }
    memcpy(dst, cur, width * 2);
}

// FUNCTION: 0x004511F0
static int CryptBigFromBytes(const unsigned char *src, unsigned short *dst, int wanted, int count)
{
    int fullWords = count / 2;
    int words = (count + 1) / 2;
    if (wanted < 0)
    {
        wanted = words;
    }
    else if (wanted > words)
    {
        while (wanted > words)
        {
            *dst++ = 0;
            --wanted;
        }
    }
    if (fullWords != words)
    {
        *dst++ = *src++;
        --wanted;
    }
    while (wanted > 0)
    {
        *dst++ = (unsigned short)((src[0] << 8) | src[1]);
        src += 2;
        --wanted;
    }
    return words;
}

// Modular exponentiation on byte strings: out = base ^ exponent mod modulus.
// FUNCTION: 0x00451290
static void CryptBigModExp(unsigned char *out, const unsigned char *modulus, const unsigned char *base, int len,
                           const unsigned char *exponent, int exponentLength)
{
    int resultWords[128];
    int modWords[128];
    int xWords[128];
    unsigned short *result = (unsigned short *)resultWords;
    unsigned short *mod = (unsigned short *)modWords;
    unsigned short *x = (unsigned short *)xWords;
    int n = CryptBigFromBytes(modulus, mod, -1, len);
    CryptBigFromBytes(base, x, -1, len);

    unsigned int e = 0;
    for (int i = 0; i < exponentLength; ++i)
        e = (e << 8) | exponent[i];

    if (e == 3)
    {
        CryptBigModMul(result, x, x, mod, n);
        CryptBigModMul(result, result, x, mod, n);
    }
    else if (e == 0x11)
    {
        CryptBigModMul(result, x, x, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, result, mod, n);
        CryptBigModMul(result, result, x, mod, n);
    }
    else if (e == 0x10001)
    {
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
    }
    else
    {
        memset(result, 0, sizeof(resultWords));
        result[n - 1] = 1;
        for (; e != 0; e >>= 1)
        {
            if (e & 1)
                CryptBigModMul(result, result, x, mod, n);
            CryptBigModMul(x, x, x, mod, n);
        }
    }

    int half = len / 2;
    const unsigned char *p = (const unsigned char *)(result + (n - half));
    unsigned char *q = out;
    for (; half > 0; --half)
    {
        *q++ = p[1];
        *q++ = p[0];
        p += 2;
    }
}

// FUNCTION: 0x00451640
void CryptRSAInit(CryptRSA *state, const void *modulus, int modulusLength, const void *exponent, int exponentLength)
{
    if (modulusLength > 0x100)
        modulusLength = 0x100;
    if (exponentLength > 0x100)
        exponentLength = 0x100;

    state->modLen = modulusLength;
    state->expLen = exponentLength;
    memcpy(state->mod, modulus, modulusLength);
    memcpy(state->exp, exponent, exponentLength);
}

// FUNCTION: 0x004516A0
void CryptRSAInitMaster(CryptRSA *state, const void *secret, int length)
{
    unsigned int seed = NetTick();
    int i;
    for (i = 0; i < state->modLen; ++i)
        state->data[i] = (seed & (1 << (i & 31))) != 0;
    for (i = 0; i < state->modLen; ++i)
    {
        unsigned char value = state->data[i];
        do
        {
            seed = (seed + 1) * 0x10dcd;
            value ^= (unsigned char)seed;
        } while (!value);
        state->data[i] = value;
    }
    int offset = state->modLen - length;
    state->data[0] = 0;
    state->data[1] = 2;
    state->data[offset - 1] = 0;
    memcpy(state->data + offset, secret, length);
}

// FUNCTION: 0x00451730
void CryptRSAInitSignature(CryptRSA *state, const void *data, size_t length)
{
    memcpy(state->data, data, length);
}

// FUNCTION: 0x00451740
void CryptRSAEncrypt(CryptRSA *state)
{
    CryptBigModExp(state->data, state->mod, state->data, state->modLen, state->exp, state->expLen);
}
} // namespace DirtySDK
