#pragma once

#include "Fesl/Allocator.h"
#include <stdio.h>
#include <stdlib.h>

extern Fesl::Allocator *DAT_00C1D9E0;

namespace Fesl
{

class FeslUnknown_004311C0;

// 0x00421420 walks each bucket by following the link at +8.
struct FeslHandlerNode
{
    unsigned key;
    void *value;
    FeslHandlerNode *next;
};

// The dispatcher's table at +4 is passed to 0x0042A150 and 0x0042A1B0.
struct FeslUnknown_0042A150
{
    struct Iterator
    {
        FeslHandlerNode *entry;
        FeslHandlerNode **slot;

        __forceinline Iterator(FeslHandlerNode *entry, FeslHandlerNode **slot) : entry(entry), slot(slot)
        {
        }
        __forceinline Iterator(const Iterator &other) : entry(other.entry), slot(other.slot)
        {
        }
    };

    struct InsertValue
    {
        unsigned key;
        FeslUnknown_004311C0 *handler;
    };

    struct InsertHint
    {
        bool enabled;
    };

    struct InsertResult
    {
        FeslHandlerNode *node;
        FeslHandlerNode **slot;
        bool inserted;

        InsertResult()
        {
        }
        InsertResult(FeslHandlerNode *node, FeslHandlerNode **slot, bool inserted)
            : node(node), slot(slot), inserted(inserted)
        {
        }
    };

    struct GrowthPolicy
    {
        struct Result
        {
            bool changed;
            unsigned count;
        };

        void FUN_0042E400(Result *result, unsigned buckets, unsigned entries,
                          unsigned added); // 0x0042E400

        volatile float loadFactor;
        volatile float growthFactor;
        unsigned threshold;
    };

    __forceinline ~FeslUnknown_0042A150()
    {
        FUN_0042A150();
    }
    void FUN_00421420(FeslHandlerNode **table, unsigned count); // 0x00421420
    void FUN_0042A150();                                        // 0x0042A150
    Iterator FUN_0042A1B0(const unsigned &key);                 // 0x0042A1B0

    InsertResult FUN_0042E620(const InsertValue &value,
                              InsertHint insertHint); // 0x0042E620

  private:
    FeslHandlerNode *FUN_00425990(const InsertValue &value); // 0x00425990
    void FUN_004259F0(unsigned count);                       // 0x004259F0

  public:
    unsigned unk00;
    FeslHandlerNode **buckets;
    unsigned bucketCount;
    unsigned count;
    GrowthPolicy growth;
    char pad1C[4];
};

typedef char FeslUnknown_0042A150Size[sizeof(FeslUnknown_0042A150) == 0x20 ? 1 : -1];

} // namespace Fesl
