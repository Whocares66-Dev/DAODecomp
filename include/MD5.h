#pragma once

#include <string.h>
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define F(x, y, z) (((x) & (y)) | ((~x) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~z)))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~z)))
#define STEP(f, a, b, c, d, xk, s, ac)                                                                                 \
    {                                                                                                                  \
        (a) += f(b, c, d) + (xk) + (unsigned int)(ac);                                                                 \
        (a) = ROTL(a, s);                                                                                              \
        (a) += (b);                                                                                                    \
    }

struct StrTemp
{
    int unk0;
    unsigned char *ptr;
    int unk8;
    int unkC;
    int unk10;
    int unk14;
    unsigned int cap;
};

class WString
{
  public:
    int pad0[5];
    unsigned int length;
    StrTemp *FUN_004C3AE0(StrTemp *out);
};

class MD5
{
  public:
    void Init();
    void Transform(unsigned int *state, unsigned int *x);
    void Update(unsigned char *input, unsigned int inputLen);
    void Final();
    void HashString(WString *s, unsigned char *out);
    unsigned int count[2];  // +0x0 own, 5 files
    unsigned int state[4];  // +0x8 own, 5 files
    int buffer[32];         // +0x18 own, 5 files
    unsigned int digest[4]; // +0x98 own, 5 files
};
