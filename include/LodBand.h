#pragma once

#include <stddef.h>
#include "Map.h"

struct LodEntry
{
    unsigned id;
    union {
        unsigned count;
        float dist;
    };
    union {
        float weight;
        unsigned weightBits;
    };
    union {
        float cost;
        unsigned costBits;
    };
    __declspec(noinline) LodEntry();
    __declspec(noinline) bool IsIdSet() const;
};

typedef std::map<unsigned int, LodEntry> LodMap;
typedef LodMap::_Mybase LodMapTree;

// Out-of-line Map<unsigned int, LodEntry> constructor in DAOrigins.exe
// (0x00618740).
template <> Map<unsigned int, LodEntry>::Map(LodEntry value);

class LodBand
{
  public:
    void RemoveObject(unsigned id, unsigned char notify); // 0x006182F0
    void Reset();                                         // 0x00616F80
    void EvictOverBudget();                               // 0x00618370
    LodBand();                                            // 0x006188F0
    void Add(const LodEntry *entry);                          // 0x00618950
    ~LodBand();                                           // 0x006189C0

    float f0;                            // +0x00
    float f4;                            // +0x04
    float f8;                            // +0x08
    float fC;                            // +0x0C
    float f10;                           // +0x10
    int objectCount;                     // +0x14
    int lodLevel;                        // +0x18
    Map<unsigned int, LodEntry> entries; // +0x1C (tree +0x1C, key +0x28, defaultValue +0x2C)
};
