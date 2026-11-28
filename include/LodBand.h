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

// Out-of-line VC8 STL tree members called by LodBand (0x006182F0, 0x00618950,
// 0x006189C0).
template <> LodMapTree::size_type LodMapTree::erase(const unsigned int &key);
template <> LodMapTree::iterator LodMapTree::erase(iterator first, iterator last);
template <> LodMapTree::_Pairib LodMapTree::insert(const value_type &val);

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
    void Add(const void *entry);                          // 0x00618950
    ~LodBand();                                           // 0x006189C0

    float f0;                            // +0x00
    float f4;                            // +0x04
    float f8;                            // +0x08
    float fC;                            // +0x0C
    float f10;                           // +0x10
    int unk14;                           // +0x14
    int unk18;                           // +0x18
    Map<unsigned int, LodEntry> entries; // +0x1C (tree +0x1C, key +0x28, defaultValue +0x2C)
};

typedef char LodBand_off_f0[offsetof(LodBand, f0) == 0x00 ? 1 : -1];
typedef char LodBand_off_f4[offsetof(LodBand, f4) == 0x04 ? 1 : -1];
typedef char LodBand_off_f8[offsetof(LodBand, f8) == 0x08 ? 1 : -1];
typedef char LodBand_off_fC[offsetof(LodBand, fC) == 0x0C ? 1 : -1];
typedef char LodBand_off_f10[offsetof(LodBand, f10) == 0x10 ? 1 : -1];
typedef char LodBand_off_unk14[offsetof(LodBand, unk14) == 0x14 ? 1 : -1];
typedef char LodBand_off_unk18[offsetof(LodBand, unk18) == 0x18 ? 1 : -1];
typedef char LodBand_off_entries[offsetof(LodBand, entries) == 0x1C ? 1 : -1];
typedef char LodBand_size[sizeof(LodBand) == 0x3C ? 1 : -1];
