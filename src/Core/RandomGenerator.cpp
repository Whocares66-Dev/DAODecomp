#include "PCH/CorePCH.h"

void __cdecl operator delete(void *) throw();

#include "RandomGenerator.h"

void *__cdecl memcpy(void *dst, const void *src, unsigned int count);

#include <stddef.h>

namespace
{
typedef RandomGenerator StdLayoutClass0;

typedef char StdOffset0_state[offsetof(StdLayoutClass0, state) == 0x0 ? 1 : -1];

typedef char StdOffset0_mask[offsetof(StdLayoutClass0, mask) == 0x10 ? 1 : -1];

typedef char StdOffset0_rightShift[offsetof(StdLayoutClass0, rightShift) == 0x20 ? 1 : -1];

typedef char StdOffset0_degree[offsetof(StdLayoutClass0, degree) == 0x30 ? 1 : -1];

typedef char StdOffset0_leftShiftXor[offsetof(StdLayoutClass0, leftShiftXor) == 0x40 ? 1 : -1];

typedef char StdOffset0_leftShiftMasked[offsetof(StdLayoutClass0, leftShiftMasked) == 0x50 ? 1 : -1];

typedef char StdOffset0_seeded[offsetof(StdLayoutClass0, seeded) == 0x60 ? 1 : -1];

typedef char StdOffset0_entropyBuffer[offsetof(StdLayoutClass0, entropyBuffer) == 0x64 ? 1 : -1];

typedef char StdOffset0_entropyFill[offsetof(StdLayoutClass0, entropyFill) == 0x68 ? 1 : -1];

typedef char StdOffset0_pad_006A[offsetof(StdLayoutClass0, pad_006A) == 0x6A ? 1 : -1];

typedef char StdOffset0_counters[offsetof(StdLayoutClass0, counters) == 0x70 ? 1 : -1];

typedef char StdOffset0_tickCount[offsetof(StdLayoutClass0, tickCount) == 0x90 ? 1 : -1];

} // namespace
// From src/Core/0x004E7030_RandomGenerator_RandomGenerator.cpp
// FUNCTION: 0x004E7030
RandomGenerator::~RandomGenerator()
{
    if (entropyBuffer != 0)
    {
        ::operator delete(entropyBuffer);
        entropyBuffer = 0;
    }
}

// From src/Core/0x004E7050_RandomGenerator_Next.cpp
// FUNCTION: 0x004E7050
unsigned int RandomGenerator::Next()
{
    unsigned int s0 = state[0];
    unsigned int n0 = (((s0 << leftShiftXor[0]) ^ s0) >> rightShift[0]) ^ ((mask[0] & s0) << leftShiftMasked[0]);
    state[0] = n0;
    unsigned int s1 = state[1];
    unsigned int n1 = (((s1 << leftShiftXor[1]) ^ s1) >> rightShift[1]) ^ ((mask[1] & s1) << leftShiftMasked[1]);
    state[1] = n1;
    unsigned int s2 = state[2];
    unsigned int n2 = (((s2 << leftShiftXor[2]) ^ s2) >> rightShift[2]) ^ ((mask[2] & s2) << leftShiftMasked[2]);
    state[2] = n2;
    unsigned int s3 = state[3];
    unsigned int n3 = (((s3 << leftShiftXor[3]) ^ s3) >> rightShift[3]) ^ ((mask[3] & s3) << leftShiftMasked[3]);
    state[3] = n3;
    return n3 ^ n2 ^ n1 ^ n0;
}

// From src/Core/0x004E70F0_RandomGenerator_Seed.cpp
// FUNCTION: 0x004E70F0
void RandomGenerator::Seed(unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4)
{
    static unsigned int s_allOnesMask = 0xffffffff;
    unsigned int r0 = degree[0] - leftShiftMasked[0];
    unsigned int r1 = degree[1] - leftShiftMasked[1];
    unsigned int r2 = degree[2] - leftShiftMasked[2];
    unsigned int r3 = degree[3] - leftShiftMasked[3];
    rightShift[3] = r3;
    mask[0] = s_allOnesMask << (32 - degree[0]);
    mask[1] = s_allOnesMask << (32 - degree[1]);
    unsigned int m3 = s_allOnesMask << (32 - degree[3]);
    unsigned int m2 = s_allOnesMask << (32 - degree[2]);
    seeded = 1;
    rightShift[0] = r0;
    rightShift[1] = r1;
    rightShift[2] = r2;
    mask[2] = m2;
    mask[3] = m3;
    if (p1 > (1u << r0))
        state[0] = p1;
    if (p2 > (1u << r1))
        state[1] = p2;
    if (p3 > (1u << r2))
        state[2] = p3;
    if (p4 > (1u << r3))
        state[3] = p4;
    Next();
}

// From src/Core/0x004E71D0_RandomGenerator_AddEntropy.cpp
// FUNCTION: 0x004E71D0
void RandomGenerator::AddEntropy(const void *input, size_t count)
{
    const char *data = static_cast<const char *>(input);
    if ((int)(entropyFill + count) < 0x80)
    {
        memcpy(entropyBuffer + entropyFill, data, count);
        entropyFill = (unsigned short)(entropyFill + count);
        return;
    }
    memcpy(entropyBuffer + entropyFill, data, 0x80 - entropyFill);
    memcpy(entropyBuffer, data + (0x80 - entropyFill), entropyFill + count - 0x80);
    entropyFill = (unsigned short)(entropyFill + count - 0x80);
}

// From src/Core/0x004E7250_RandomGenerator_GenerateEntropyString.cpp
// FUNCTION: 0x004E7250
ECBase::ECString RandomGenerator::GenerateEntropyString(unsigned short count)
{
    unsigned short count16 = count;
    unsigned short blocks = (unsigned short)(0x80 / (int)count);
    unsigned short rem = (unsigned short)(0x80 % (int)count);
    char *text = (char *)::operator new(count + 1);
    memcpy(text, entropyBuffer, count);
    for (unsigned short b = 1; b < blocks; ++b)
    {
        for (unsigned short i = 0; i < count16; ++i)
        {
            text[i] ^= entropyBuffer[b * count + i];
        }
    }
    if (rem > 0)
    {
        for (unsigned short i = 0; i < rem; ++i)
        {
            text[i] ^= entropyBuffer[blocks * count + i];
        }
    }
    for (unsigned short i = 0; i < count16; ++i)
    {
        if (text[i] == 0)
            text[i] = (char)(NextRange(250) + 1);
    }
    text[count] = 0;
    AddEntropy(text, count);
    ECBase::ECString r(text);
    ::operator delete(text);
    return r;
}

// From src/Core/0x004E7380_RandomGenerator_AddTimingEntropy.cpp
// FUNCTION: 0x004E7380
void RandomGenerator::AddTimingEntropy()
{
    LARGE_INTEGER local_8;
    QueryPerformanceCounter(&local_8);
    unsigned int r = Next();
    switch (r & 3)
    {
    case 0: {
        unsigned int c = counters[0] - local_8.LowPart;
        AddEntropy(&c, 4);
        counters[0] = local_8.LowPart;
        counters[1] = local_8.HighPart;
        return;
    }
    case 1: {
        unsigned int c = counters[2] - local_8.LowPart;
        AddEntropy(&c, 4);
        counters[2] = local_8.LowPart;
        counters[3] = local_8.HighPart;
        return;
    }
    case 2: {
        unsigned int c = (unsigned short)((unsigned short)counters[4] - (unsigned short)local_8.LowPart);
        AddEntropy(&c, 2);
        counters[4] = local_8.LowPart;
        counters[5] = local_8.HighPart;
        return;
    }
    case 3: {
        unsigned char c = (unsigned char)((unsigned char)counters[6] - (unsigned char)local_8.LowPart);
        AddEntropy(&c, 1);
        counters[6] = local_8.LowPart;
        counters[7] = local_8.HighPart;
        return;
    }
    }
}

// From src/Core/0x004E7490_RandomGenerator_AddSystemEntropy.cpp
// FUNCTION: 0x004E7490
void RandomGenerator::AddSystemEntropy()
{
    LARGE_INTEGER counter;
    SYSTEM_INFO info;
    char buf[0x80];
    memcpy(entropyBuffer, buf, 0x80);
    if (QueryPerformanceCounter(&counter) != 0)
    {
        AddEntropy(&counter, 8);
    }
    GetSystemInfo(&info);
    AddEntropy(&info, 0x24);
}

// From src/Core/0x004E7510_RandomGenerator_RandomGenerator.cpp
// FUNCTION: 0x004E7510
RandomGenerator::RandomGenerator()
{
    ECBase::ECString entropy;
    seeded = 0;
    state[0] = 0x1745d12d;
    state[1] = 0x249248ed;
    state[2] = 0x333332f9;
    state[3] = 0x383ef9fa;
    degree[0] = 0x1f;
    degree[1] = 0x1d;
    degree[2] = 0x1c;
    degree[3] = 0x19;
    leftShiftXor[0] = 6;
    leftShiftXor[1] = 2;
    leftShiftXor[2] = 0xd;
    leftShiftXor[3] = 3;
    leftShiftMasked[0] = 0x14;
    leftShiftMasked[1] = 0xc;
    leftShiftMasked[2] = 7;
    leftShiftMasked[3] = 0xf;
    entropyFill = 0;
    entropyBuffer = static_cast<char *>(::operator new(0x80));
    AddSystemEntropy();
    entropy = GenerateEntropyString(0x10);
    unsigned int w0, w1, w2, w3;
    w0 = *(const unsigned int *)entropy.CheckedSubstring(0, 4).c_str();
    w1 = *(const unsigned int *)entropy.CheckedSubstring(4, 4).c_str();
    w2 = *(const unsigned int *)entropy.CheckedSubstring(8, 4).c_str();
    w3 = *(const unsigned int *)entropy.CheckedSubstring(0xc, 4).c_str();
    Seed(w0, w1, w2, w3);
    unsigned int t[2];
    QueryPerformanceCounter((LARGE_INTEGER *)t);
    unsigned int lo = t[0];
    unsigned int hi = t[1];
    counters[0] = lo;
    counters[1] = hi;
    counters[2] = lo;
    counters[3] = hi;
    counters[4] = lo;
    counters[5] = hi;
    counters[6] = lo;
    counters[7] = hi;
    tickCount = GetTickCount();
}
