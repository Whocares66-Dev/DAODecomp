#pragma once

#include <string.h>
#include <windows.h>
#include <stddef.h>
#include "ECBase/ECString.h"

class RandomGenerator
{
  public:
    ~RandomGenerator();
    unsigned int Next();
    void Seed(unsigned int p1, unsigned int p2, unsigned int p3, unsigned int p4);
    void AddEntropy(void *data, size_t count);
    unsigned int NextRange(unsigned int range)
    {
        return Next() % range;
    }
    ECBase::ECString GenerateEntropyString(unsigned short count16);
    void AddTimingEntropy();
    void AddSystemEntropy();
    RandomGenerator();
    unsigned int state[4];      // +0x0
    unsigned int mask[4];       // +0x10
    unsigned int rightShift[4]; // +0x20
    union {
        unsigned int unk30[4];
        unsigned int degree[4];
    }; // +0x30
    unsigned int leftShiftXor[4];    // +0x40
    unsigned int leftShiftMasked[4]; // +0x50
    unsigned int seeded;             // +0x60
    char *entropyBuffer;             // +0x64
    unsigned short entropyFill;      // +0x68
    char pad_006A[0x6];              // +0x6A unproven
    unsigned int counters[8];        // +0x70
    unsigned int tickCount;          // +0x90
    char pad_0094[4];                // the allocation 0x004C0118 pushes 0x98 (constructor
                                     // 0x004E7510 writes nothing here); the +0x70 counters are
                                     // 64-bit values (structs.csv), so the tail is probably
                                     // alignment
};

typedef char RandomGenerator_size[sizeof(RandomGenerator) == 0x98 ? 1 : -1];
