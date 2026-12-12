#pragma once

#include "Fesl/AllocatorImpl.h"
#include <EASTL/hash_map.h>
#include <stdio.h>
#include <stdlib.h>

namespace Fesl
{

class StateHandler;

typedef eastl::hash_map<unsigned, StateHandler *> HandlerTable;
typedef HandlerTable::value_type HandlerEntry;
typedef HandlerTable::node_type FeslHandlerNode;

// The dispatcher's table at +4 is passed to 0x0042A150 and 0x0042A1B0.
struct HandlerMap
{
    typedef HandlerTable::iterator Iterator;
    typedef HandlerTable::const_iterator ConstIterator;
    typedef HandlerTable::insert_return_type InsertResult;

    ConstIterator begin() const
    {
        ConstIterator it(buckets);
        if (!it.mpNode)
            it.increment_bucket();
        return it;
    }

    ConstIterator end() const
    {
        return ConstIterator(buckets + bucketCount);
    }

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
    HandlerTable::rehash_policy_type growth;
    HandlerTable::allocator_type allocator;
};

} // namespace Fesl
