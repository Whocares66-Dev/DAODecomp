#pragma once

#include "Fesl/AllocatorImpl.h"
#include <EASTL/internal/hashtable.h>
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

class StateHandler;

typedef eastl::pair<const unsigned, StateHandler *> HandlerEntry;
typedef eastl::hash_node<HandlerEntry, false> FeslHandlerNode;

// The dispatcher's table at +4 is passed to 0x0042A150 and 0x0042A1B0.
struct HandlerMap
{
    typedef eastl::hashtable_iterator<HandlerEntry, true, false> Iterator;

    struct InsertResult
    {
        Iterator position;
        bool inserted;

        InsertResult()
        {
        }
        InsertResult(FeslHandlerNode *node, FeslHandlerNode **slot, bool inserted)
            : position(node, slot), inserted(inserted)
        {
        }
    };

    Iterator begin() const
    {
        Iterator it(buckets);
        if (!it.mpNode)
            it.increment_bucket();
        return it;
    }

    Iterator end() const
    {
        return Iterator(buckets + bucketCount);
    }

    struct GrowthPolicy
    {
        GrowthPolicy() : loadFactor(1.0f), growthFactor(2.0f), threshold(0)
        {
        }
        struct Result
        {
            bool changed;
            unsigned count;
        };

        void CalculateBucketCount(Result *result, unsigned buckets, unsigned entries,
                                  unsigned added); // 0x0042E400

        float loadFactor;
        float growthFactor;
        unsigned threshold;
    };

    __forceinline ~HandlerMap();
    void FUN_00421420(FeslHandlerNode **table, unsigned count); // 0x00421420
    void FUN_0042A150();                                        // 0x0042A150
    Iterator Find(const unsigned &key);                         // 0x0042A1B0

    InsertResult Insert(const HandlerEntry &value,
                        eastl::true_type); // 0x0042E620

  private:
    FeslHandlerNode *FUN_00425990(const HandlerEntry &value); // 0x00425990
    void FUN_004259F0(unsigned count);                       // 0x004259F0

  public:
    unsigned tableHeader;
    FeslHandlerNode **buckets;
    unsigned bucketCount;
    unsigned count;
    GrowthPolicy growth;
    char reserved1C[4];
};

} // namespace Fesl
