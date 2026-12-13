#pragma once

#include <string.h>
#include <windows.h>
#include <stddef.h>
#include "ECBase/ECString.h"

class RandomGenerator
{
  public:
    ~RandomGenerator();                                                                        // 0x004E7030
    unsigned int Next();                                                                       // 0x004E7050
    void Seed(unsigned int seed0, unsigned int seed1, unsigned int seed2, unsigned int seed3); // 0x004E70F0
    void AddEntropy(const void *input, size_t count);                                          // 0x004E71D0
    unsigned int NextRange(unsigned int range)
    {
        return Next() % range;
    }
    ECBase::ECString GenerateEntropyString(unsigned short count); // 0x004E7250
    void AddTimingEntropy();                                      // 0x004E7380
    void AddSystemEntropy();                                      // 0x004E7490
    RandomGenerator();                                            // 0x004E7510

    unsigned int state[4];           // +0x0
    unsigned int mask[4];            // +0x10
    unsigned int rightShift[4];      // +0x20
    unsigned int degree[4];          // +0x30
    unsigned int leftShiftXor[4];    // +0x40
    unsigned int leftShiftMasked[4]; // +0x50
    unsigned int seeded;             // +0x60
    char *entropyBuffer;             // +0x64
    unsigned short entropyFill;      // +0x68
    LARGE_INTEGER counters[4];       // +0x70
    unsigned int tickCount;          // +0x90
};
