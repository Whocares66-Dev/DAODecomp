// PlaceableStateTableCache.cpp: the original translation unit 0x00A3BE40..0x00A3C030
// (separate from CutsceneShake_* in FreeFunctions.cpp: PlaceableStateTableCache waits on
// PlaceableStateTable's deleting destructor in Pass 2 while CutsceneShake_FillRandom is Pass 1).

#include "PCH/GamePCH.h"
#include "AIEventList.h"
#include "PlaceableStateTable.h"
#include "PooledList.h"

// The cache's list storage is torn down by the pooled list's destructor
// (0x00A2CDA0), as in AIMaster's destructor.
inline Container12::~Container12()
{
    reinterpret_cast<PooledList *>(this)->~PooledList();
}

static __forceinline PlaceableStateTable *FinishAcquire(PlaceableStateTable *table)
{
    if (table != 0)
        ++table->useCount;
    return table;
}

// FUNCTION: 0x00A3BF90
PlaceableStateTableCache::~PlaceableStateTableCache()
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    while (node != 0)
    {
        PlaceableStateTable *t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t != 0)
        {
            delete t;
        }
        list->StepForward(&node);
    }
}

// FUNCTION: 0x00A3BE40
PlaceableStateTable *PlaceableStateTableCache::Acquire(const ECBase::ECString *tableName)
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    PlaceableStateTable *t = 0;
    while (node != 0)
    {
        t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t != 0 && const_cast<ECBase::ECString *>(tableName)->operator==(t->name))
        {
            return FinishAcquire(t);
        }
        list->StepForward(&node);
    }
    t = new PlaceableStateTable(*tableName);
    if (t)
    {
        if (t->stateCount > 0)
        {
            list->PushBack(t);
        }
        else
        {
            delete t;
            t = 0;
        }
    }
    return FinishAcquire(t);
}

// FUNCTION: 0x00A3BF20
void PlaceableStateTableCache::PurgeUnused()
{
    AIEventList *list = reinterpret_cast<AIEventList *>(this);
    void *node = list->GetFrontNode();
    while (node != 0)
    {
        PlaceableStateTable *t = static_cast<PlaceableStateTable *>(list->GetNodeValue(node));
        if (t == 0 || t->useCount != 0)
        {
            list->StepForward(&node);
        }
        else
        {
            delete t;
            list->RemoveNode(node);
            node = list->GetFrontNode();
        }
    }
}
