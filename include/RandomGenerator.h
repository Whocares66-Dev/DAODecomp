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
    unsigned int state[4];      // +0x0 own, 3 files [type?]; also: uint32_t[4] state
                                // (structs.csv, 1 files)
    unsigned int mask[4];       // +0x10 own, 4 files; also: uint32_t[4] mask
                                // (structs.csv, 1 files)
    unsigned int rightShift[4]; // +0x20 own, 3 files; also: uint32_t[4]
                                // rightShift (structs.csv, 1 files)
    union {
        unsigned int unk30[4];
        unsigned int degree[4];
    }; // +0x30 own, 2 files; also: unsigned int[4] degree (own, 1 files),
       // uint32_t[4] degree (structs.csv, 1 files)
    unsigned int leftShiftXor[4];    // +0x40 own, 3 files; also: uint32_t[4]
                                     // leftShiftXor (structs.csv, 1 files)
    unsigned int leftShiftMasked[4]; // +0x50 own, 3 files; also: uint32_t[4]
                                     // leftShiftMasked (structs.csv, 1 files)
    unsigned int seeded;             // +0x60 own, 2 files; also: uint32_t seeded
                                     // (structs.csv, 1 files)
    void *entropyBuffer;             // +0x64 own, 5 files
    unsigned short entropyFill;      // +0x68 own, 4 files; also: uint16_t entropyFill
                                     // (structs.csv, 1 files)
    char pad_006A[0x6];              // +0x6A unproven
    unsigned int counters[8];        // +0x70 own, 2 files; also: uint64_t[4]
                                     // performanceCounters (structs.csv, 1 files)
    unsigned int tickCount;          // +0x90 own, 1 files; also: uint32_t tickCount
                                     // (structs.csv, 1 files)
    char pad_0094[4];                // the allocation 0x004C0118 pushes 0x98 (constructor
                                     // 0x004E7510 writes nothing here); the +0x70 counters are
                                     // 64-bit values (structs.csv), so the tail is probably
                                     // alignment
};

typedef char RandomGenerator_size[sizeof(RandomGenerator) == 0x98 ? 1 : -1];
