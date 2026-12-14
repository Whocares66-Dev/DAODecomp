#pragma once

#include <string.h>
#include "ECBase/ECString.h"
#define ROTL(x, n) (((x) << (n)) | ((x) >> (32 - (n))))
#define F(x, y, z) (((x) & (y)) | ((~(x)) & (z)))
#define G(x, y, z) (((x) & (z)) | ((y) & (~(z))))
#define H(x, y, z) ((x) ^ (y) ^ (z))
#define I(x, y, z) ((y) ^ ((x) | (~(z))))
#define STEP(f, a, b, c, d, xk, s, ac)                                                                                 \
    {                                                                                                                  \
        (a) += f(b, c, d) + (xk) + (unsigned int)(ac);                                                                 \
        (a) = ROTL(a, s);                                                                                              \
        (a) += (b);                                                                                                    \
    }

class MD5
{
  public:
    void Init();
    void Transform(unsigned int *state, const unsigned int *x);
    void Update(const char *input, unsigned int inputLen);
    void Final();
    void HashString(const ECBase::ECString *s, unsigned char *out);
    unsigned int count[2]; // +0x0
    union {
        unsigned int state[4];        // +0x8
        unsigned char stateBytes[16]; // +0x8, the little-endian digest
    };
    unsigned char buffer[0x80]; // +0x18
    unsigned char digest[16];   // +0x98
};
