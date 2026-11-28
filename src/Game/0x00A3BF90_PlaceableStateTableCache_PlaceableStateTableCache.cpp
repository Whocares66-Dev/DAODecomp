#include "PooledList.h"          // verified class header (tools/adopt.py)
#include "PlaceableStateTable.h" // verified class header (tools/adopt.py)

namespace ECMemory
{
}

class AIEventList : public PooledList
{
  public:
    void *GetFrontNode();
    PlaceableStateTable *GetNodeValue(void *node);
    void *StepForward(void **iterator);
};

class PlaceableStateTableCache : public AIEventList
{
  public:
    ~PlaceableStateTableCache();
};

// FUNCTION: 0x00A3BF90
PlaceableStateTableCache::~PlaceableStateTableCache()
{
    void *node = GetFrontNode();
    while (node != 0)
    {
        PlaceableStateTable *t = GetNodeValue(node);
        if (t != 0)
        {
            t->~PlaceableStateTable();
            ::operator delete(t);
        }
        StepForward(&node);
    }
}
