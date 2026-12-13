#include "PCH/CorePCH.h"
#include "RandomGenerator.h"
#include <stddef.h>
#include <new>
#include <cstring>

static const int kEntropyBufferSize = 128;

// FUNCTION: 0x004E7030
RandomGenerator::~RandomGenerator()
{
    if (entropyBuffer != 0)
    {
        ::operator delete(entropyBuffer);
        entropyBuffer = 0;
    }
}

// FUNCTION: 0x004E7050
unsigned int RandomGenerator::Next()
{
    unsigned int prev0 = state[0];
    state[0] = (((prev0 << leftShiftXor[0]) ^ prev0) >> rightShift[0]) ^ ((mask[0] & prev0) << leftShiftMasked[0]);
    unsigned int prev1 = state[1];
    state[1] = (((prev1 << leftShiftXor[1]) ^ prev1) >> rightShift[1]) ^ ((mask[1] & prev1) << leftShiftMasked[1]);
    unsigned int prev2 = state[2];
    state[2] = (((prev2 << leftShiftXor[2]) ^ prev2) >> rightShift[2]) ^ ((mask[2] & prev2) << leftShiftMasked[2]);
    unsigned int prev3 = state[3];
    state[3] = (((prev3 << leftShiftXor[3]) ^ prev3) >> rightShift[3]) ^ ((mask[3] & prev3) << leftShiftMasked[3]);
    return state[3] ^ state[2] ^ state[1] ^ state[0];
}

// FUNCTION: 0x004E70F0
void RandomGenerator::Seed(unsigned int seed0, unsigned int seed1, unsigned int seed2, unsigned int seed3)
{
    static unsigned int s_allOnesMask = 0xffffffff;
    unsigned int shift0 = degree[0] - leftShiftMasked[0];
    unsigned int shift1 = degree[1] - leftShiftMasked[1];
    unsigned int shift2 = degree[2] - leftShiftMasked[2];
    unsigned int shift3 = degree[3] - leftShiftMasked[3];
    rightShift[3] = shift3;
    mask[0] = s_allOnesMask << (32 - degree[0]);
    mask[1] = s_allOnesMask << (32 - degree[1]);
    unsigned int mask3 = s_allOnesMask << (32 - degree[3]);
    unsigned int mask2 = s_allOnesMask << (32 - degree[2]);
    seeded = 1;
    rightShift[0] = shift0;
    rightShift[1] = shift1;
    rightShift[2] = shift2;
    mask[2] = mask2;
    mask[3] = mask3;
    if (seed0 > (1u << shift0))
        state[0] = seed0;
    if (seed1 > (1u << shift1))
        state[1] = seed1;
    if (seed2 > (1u << shift2))
        state[2] = seed2;
    if (seed3 > (1u << shift3))
        state[3] = seed3;
    Next();
}

// FUNCTION: 0x004E71D0
void RandomGenerator::AddEntropy(const void *input, size_t count)
{
    const char *data = static_cast<const char *>(input);
    if (static_cast<int>(entropyFill + count) < kEntropyBufferSize)
    {
        memcpy(entropyBuffer + entropyFill, data, count);
        entropyFill += count;
        return;
    }
    memcpy(entropyBuffer + entropyFill, data, kEntropyBufferSize - entropyFill);
    memcpy(entropyBuffer, data + (kEntropyBufferSize - entropyFill), entropyFill + count - kEntropyBufferSize);
    entropyFill = entropyFill + count - kEntropyBufferSize;
}

// FUNCTION: 0x004E7250
ECBase::ECString RandomGenerator::GenerateEntropyString(unsigned short count)
{
    unsigned short blocks = kEntropyBufferSize / count;
    unsigned short remainder = kEntropyBufferSize % count;
    char *text = static_cast<char *>(::operator new(count + 1));
    memcpy(text, entropyBuffer, count);
    for (unsigned short block = 1; block < blocks; ++block)
    {
        for (unsigned short i = 0; i < count; ++i)
        {
            text[i] ^= entropyBuffer[block * count + i];
        }
    }
    if (remainder > 0)
    {
        for (unsigned short i = 0; i < remainder; ++i)
        {
            text[i] ^= entropyBuffer[blocks * count + i];
        }
    }
    for (unsigned short i = 0; i < count; ++i)
    {
        if (text[i] == 0)
            text[i] = static_cast<char>(NextRange(250) + 1);
    }
    text[count] = 0;
    AddEntropy(text, count);
    ECBase::ECString result(text);
    ::operator delete(text);
    return result;
}

// FUNCTION: 0x004E7380
void RandomGenerator::AddTimingEntropy()
{
    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    switch (Next() & 3)
    {
    case 0: {
        unsigned int delta = counters[0].LowPart - counter.LowPart;
        AddEntropy(&delta, sizeof(delta));
        counters[0] = counter;
        return;
    }
    case 1: {
        unsigned int delta = counters[1].LowPart - counter.LowPart;
        AddEntropy(&delta, sizeof(delta));
        counters[1] = counter;
        return;
    }
    case 2: {
        unsigned short delta = counters[2].LowPart - counter.LowPart;
        AddEntropy(&delta, sizeof(delta));
        counters[2] = counter;
        return;
    }
    case 3: {
        unsigned char delta = counters[3].LowPart - counter.LowPart;
        AddEntropy(&delta, sizeof(delta));
        counters[3] = counter;
        return;
    }
    }
}

// FUNCTION: 0x004E7490
void RandomGenerator::AddSystemEntropy()
{
    LARGE_INTEGER counter;
    SYSTEM_INFO info;
    // The original copies the existing stack contents into the entropy pool.
    char stackBytes[kEntropyBufferSize];
    memcpy(entropyBuffer, stackBytes, sizeof(stackBytes));
    if (QueryPerformanceCounter(&counter) != 0)
    {
        AddEntropy(&counter, sizeof(counter));
    }
    GetSystemInfo(&info);
    AddEntropy(&info, sizeof(info));
}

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
    entropyBuffer = static_cast<char *>(::operator new(kEntropyBufferSize));
    AddSystemEntropy();

    entropy = GenerateEntropyString(16);
    // Each four-character substring contributes its first four bytes (two UTF-16 code units).
    unsigned int seed0, seed1, seed2, seed3;
    memcpy(&seed0, entropy.CheckedSubstring(0, 4).c_str(), sizeof(seed0));
    memcpy(&seed1, entropy.CheckedSubstring(4, 4).c_str(), sizeof(seed1));
    memcpy(&seed2, entropy.CheckedSubstring(8, 4).c_str(), sizeof(seed2));
    memcpy(&seed3, entropy.CheckedSubstring(12, 4).c_str(), sizeof(seed3));
    Seed(seed0, seed1, seed2, seed3);

    LARGE_INTEGER counter;
    QueryPerformanceCounter(&counter);
    for (int i = 0; i < 4; ++i)
        counters[i] = counter;
    tickCount = GetTickCount();
}
