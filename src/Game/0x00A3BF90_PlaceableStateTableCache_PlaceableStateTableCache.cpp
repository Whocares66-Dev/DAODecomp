#include "PooledList.h"  // verified class header (tools/adopt.py)


class PlaceableStateTable {
public:
    char pad0[0x1c];
    int useCount;
    ~PlaceableStateTable() throw();
};

namespace ECMemory {
    void operator_delete(void* p);
}

class AIEventList : public PooledList {
public:
    void* GetFrontNode();
    PlaceableStateTable* GetNodeValue(void* node);
    void* StepForward(void** iterator);
};

class PlaceableStateTableCache : public AIEventList {
public:
    ~PlaceableStateTableCache();
};

// FUNCTION: 0x00A3BF90
PlaceableStateTableCache::~PlaceableStateTableCache()
{
    void* node = GetFrontNode();
    while (node != 0) {
        PlaceableStateTable* t = GetNodeValue(node);
        if (t != 0) {
            t->~PlaceableStateTable();
            ECMemory::operator_delete(t);
        }
        StepForward(&node);
    }
}
