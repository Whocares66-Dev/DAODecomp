#include "../../include/MD5.h"

void __cdecl operator_delete(void* p);

// From src/Core/0x004E37B0_MD5_Init.cpp
// FUNCTION: 0x004E37B0
void MD5::Init()
{
    count[1] = 0;
    count[0] = 0;
    state[0] = 0x67452301;
    state[1] = 0xefcdab89;
    state[2] = 0x98badcfe;
    state[3] = 0x10325476;
    memset(buffer, 0, 0x80);
    memset(digest, 0, 16);
}

// From src/Core/0x004E3810_MD5_Transform.cpp
// FUNCTION: 0x004E3810
void MD5::Transform(unsigned int* state, unsigned int* x)
{
    unsigned int a = state[0], b = state[1], c = state[2], d = state[3];

    STEP(F, a, b, c, d, x[0], 7, 0xd76aa478);
    STEP(F, d, a, b, c, x[1], 12, 0xe8c7b756);
    STEP(F, c, d, a, b, x[2], 17, 0x242070db);
    STEP(F, b, c, d, a, x[3], 22, 0xc1bdceee);
    STEP(F, a, b, c, d, x[4], 7, 0xf57c0faf);
    STEP(F, d, a, b, c, x[5], 12, 0x4787c62a);
    STEP(F, c, d, a, b, x[6], 17, 0xa8304613);
    STEP(F, b, c, d, a, x[7], 22, 0xfd469501);
    STEP(F, a, b, c, d, x[8], 7, 0x698098d8);
    STEP(F, d, a, b, c, x[9], 12, 0x8b44f7af);
    STEP(F, c, d, a, b, x[10], 17, 0xffff5bb1);
    STEP(F, b, c, d, a, x[11], 22, 0x895cd7be);
    STEP(F, a, b, c, d, x[12], 7, 0x6b901122);
    STEP(F, d, a, b, c, x[13], 12, 0xfd987193);
    STEP(F, c, d, a, b, x[14], 17, 0xa679438e);
    STEP(F, b, c, d, a, x[15], 22, 0x49b40821);

    STEP(G, a, b, c, d, x[1], 5, 0xf61e2562);
    STEP(G, d, a, b, c, x[6], 9, 0xc040b340);
    STEP(G, c, d, a, b, x[11], 14, 0x265e5a51);
    STEP(G, b, c, d, a, x[0], 20, 0xe9b6c7aa);
    STEP(G, a, b, c, d, x[5], 5, 0xd62f105d);
    STEP(G, d, a, b, c, x[10], 9, 0x02441453);
    STEP(G, c, d, a, b, x[15], 14, 0xd8a1e681);
    STEP(G, b, c, d, a, x[4], 20, 0xe7d3fbc8);
    STEP(G, a, b, c, d, x[9], 5, 0x21e1cde6);
    STEP(G, d, a, b, c, x[14], 9, 0xc33707d6);
    STEP(G, c, d, a, b, x[3], 14, 0xf4d50d87);
    STEP(G, b, c, d, a, x[8], 20, 0x455a14ed);
    STEP(G, a, b, c, d, x[13], 5, 0xa9e3e905);
    STEP(G, d, a, b, c, x[2], 9, 0xfcefa3f8);
    STEP(G, c, d, a, b, x[7], 14, 0x676f02d9);
    STEP(G, b, c, d, a, x[12], 20, 0x8d2a4c8a);

    STEP(H, a, b, c, d, x[5], 4, 0xfffa3942);
    STEP(H, d, a, b, c, x[8], 11, 0x8771f681);
    STEP(H, c, d, a, b, x[11], 16, 0x6d9d6122);
    STEP(H, b, c, d, a, x[14], 23, 0xfde5380c);
    STEP(H, a, b, c, d, x[1], 4, 0xa4beea44);
    STEP(H, d, a, b, c, x[4], 11, 0x4bdecfa9);
    STEP(H, c, d, a, b, x[7], 16, 0xf6bb4b60);
    STEP(H, b, c, d, a, x[10], 23, 0xbebfbc70);
    STEP(H, a, b, c, d, x[13], 4, 0x289b7ec6);
    STEP(H, d, a, b, c, x[0], 11, 0xeaa127fa);
    STEP(H, c, d, a, b, x[3], 16, 0xd4ef3085);
    STEP(H, b, c, d, a, x[6], 23, 0x04881d05);
    STEP(H, a, b, c, d, x[9], 4, 0xd9d4d039);
    STEP(H, d, a, b, c, x[12], 11, 0xe6db99e5);
    STEP(H, c, d, a, b, x[15], 16, 0x1fa27cf8);
    STEP(H, b, c, d, a, x[2], 23, 0xc4ac5665);

    STEP(I, a, b, c, d, x[0], 6, 0xf4292244);
    STEP(I, d, a, b, c, x[7], 10, 0x432aff97);
    STEP(I, c, d, a, b, x[14], 15, 0xab9423a7);
    STEP(I, b, c, d, a, x[5], 21, 0xfc93a039);
    STEP(I, a, b, c, d, x[12], 6, 0x655b59c3);
    STEP(I, d, a, b, c, x[3], 10, 0x8f0ccc92);
    STEP(I, c, d, a, b, x[10], 15, 0xffeff47d);
    STEP(I, b, c, d, a, x[1], 21, 0x85845dd1);
    STEP(I, a, b, c, d, x[8], 6, 0x6fa87e4f);
    STEP(I, d, a, b, c, x[15], 10, 0xfe2ce6e0);
    STEP(I, c, d, a, b, x[6], 15, 0xa3014314);
    STEP(I, b, c, d, a, x[13], 21, 0x4e0811a1);
    STEP(I, a, b, c, d, x[4], 6, 0xf7537e82);
    STEP(I, d, a, b, c, x[11], 10, 0xbd3af235);
    STEP(I, c, d, a, b, x[2], 15, 0x2ad7d2bb);
    STEP(I, b, c, d, a, x[9], 21, 0xeb86d391);

    state[0] += a;
    state[1] += b;
    state[2] += c;
    state[3] += d;
}

// From src/Core/0x004E3F50_MD5_Update.cpp
// FUNCTION: 0x004E3F50
void MD5::Update(unsigned char* input, unsigned int inputLen)
{
    unsigned int index = (count[0] >> 3) & 0x3f;
    unsigned int newCount = count[0] + (inputLen << 3);
    if (newCount < count[0]) {
        count[1]++;
    }
    count[1] += inputLen >> 29;
    count[0] = newCount;
    if (inputLen == 0) {
        return;
    }
    unsigned char* buf = (unsigned char*)buffer;
    while (inputLen != 0) {
        buf[index] = *input;
        index++;
        inputLen--;
        input++;
        if (index == 64) {
            unsigned int x[16];
            unsigned int j = 0;
            for (unsigned int i = 0; i < 16; i++) {
                x[i] = (unsigned int)buf[j] | ((unsigned int)buf[j + 1] << 8) |
                       ((unsigned int)buf[j + 2] << 16) | ((unsigned int)buf[j + 3] << 24);
                j += 4;
            }
            Transform(state, x);
            index = 0;
        }
    }
}

// From src/Core/0x004E4060_MD5_Final.cpp
// FUNCTION: 0x004E4060
void MD5::Final()
{
    static const unsigned char s_padding[0x40] = { 0x80 };
    unsigned int x[16];
    x[14] = count[0];
    x[15] = count[1];
    int index = (int)((count[0] >> 3) & 0x3f);
    Update((unsigned char*)s_padding, index < 0x38 ? 0x38 - index : 0x78 - index);
    unsigned int i = 0;
    unsigned char* q = (unsigned char*)buffer + 2;
    do {
        x[i] = (unsigned int)q[-2] | ((unsigned int)q[-1] << 8) |
               ((unsigned int)q[0] << 16) | ((unsigned int)q[1] << 24);
        x[i + 1] = (unsigned int)q[2] | ((unsigned int)q[3] << 8) |
                   ((unsigned int)q[4] << 16) | ((unsigned int)q[5] << 24);
        q += 8;
        i += 2;
    } while (i < 14);
    Transform(state, x);
    unsigned char* d = (unsigned char*)digest;
    unsigned char* s2 = (unsigned char*)state;
    d[0] = s2[0];
    unsigned char* self = (unsigned char*)this;
    d[1] = self[9];
    d[2] = self[10];
    d[3] = self[11];
    d[4] = self[12];
    d[5] = self[13];
    d[6] = self[14];
    d[7] = self[15];
    d[8] = self[16];
    d[9] = self[17];
    d[10] = self[18];
    d[11] = self[19];
    d[12] = self[20];
    d[13] = self[21];
    d[14] = self[22];
    d[15] = self[23];
}

// From src/Core/0x004E41A0_MD5_HashString.cpp
// FUNCTION: 0x004E41A0
void MD5::HashString(WString* s, unsigned char* out)
{
    Init();
    StrTemp tmp;
    unsigned int len;
    StrTemp* r = s->FUN_004C3AE0(&tmp);
    len = s->length;
    unsigned char* data;
    if (r->cap >= 0x10) {
        data = r->ptr;
    } else {
        data = (unsigned char*)&r->ptr;
    }
    Update(data, len);
    if (tmp.cap >= 0x10) {
        unsigned char* p = tmp.ptr;
        operator_delete(p);
    }
    Final();
    for (unsigned int i = 0; i < 16; i++) {
        out[i] = ((unsigned char*)digest)[i];
    }
}
