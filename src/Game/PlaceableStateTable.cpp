// The original translation unit of the object 0x00A3B9F0..0x00A3C030 (tools/tu_map.py), functions in exe order.

#include "PCH/GamePCH.h"
#include "AIEventList.h"
#include "PlaceableStateTable.h"
#include "PlaceableStateTable/Row.h"
#include "PooledList.h"
#include <stddef.h>
#include "G2DA.h"

// Container12 holds the pooled list's three-word storage.
static __forceinline PooledList *AsPooledList(Inner *storage)
{
    return reinterpret_cast<PooledList *>(storage);
}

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

namespace
{
typedef PlaceableStateTable StdLayoutClass0;
typedef char StdOffset0_name[offsetof(StdLayoutClass0, name) == 0x0 ? 1 : -1];
typedef char StdOffset0_useCount[offsetof(StdLayoutClass0, useCount) == 0x1C ? 1 : -1];
typedef char StdOffset0_stateCount[offsetof(StdLayoutClass0, stateCount) == 0x20 ? 1 : -1];
typedef char StdOffset0_rows[offsetof(StdLayoutClass0, rows) == 0x24 ? 1 : -1];
} // namespace

// From src/Game/0x00A3B9F0_PlaceableStateTable_Row_Row.cpp
// FUNCTION: 0x00A3B9F0
PlaceableStateTable::Row::Row()
{
    animations = 0;
    blockVis = 0;
    unsigned short *q = &result0;
    int n = 2;
    do
    {
        q[-1] = 0;
        q[0] = 0xffff;
        q[1] = 0xffff;
        q += 3;
    } while (--n != 0);
}

// From src/Game/0x00A3BA20_PlaceableStateTable_PlaceableStateTable.cpp
// FUNCTION: 0x00A3BA20
PlaceableStateTable::~PlaceableStateTable() throw()
{
    int i = 0;
    if (stateCount > 0)
    {
        do
        {
            if (rows[i].animations != 0)
            {
                delete rows[i].animations;
                rows[i].animations = 0;
            }
            ++i;
        } while (i < stateCount);
    }
    if (rows != 0)
    {
        delete rows;
        rows = 0;
    }
}

// From src/Game/0x00A3BA80_PlaceableStateTable_GetTransitionAnimation.cpp
// FUNCTION: 0x00A3BA80
unsigned int PlaceableStateTable::GetTransitionAnimation(unsigned short fromState, unsigned short toState)
{
    if (toState == 0xffff)
    {
        toState = fromState;
    }
    if ((int)(unsigned int)fromState < stateCount && (int)(unsigned int)toState < stateCount)
    {
        return rows[fromState].animations[toState];
    }
    return 0;
}

// From src/Game/0x00A3BAC0_PlaceableStateTable_GetBlockVis.cpp
// FUNCTION: 0x00A3BAC0
unsigned int PlaceableStateTable::GetBlockVis(int state)
{
    if (state < stateCount && state >= 0)
    {
        return rows[state].blockVis;
    }
    return 0;
}

// From src/Game/0x00A3BAE0_PlaceableStateTable_GetAction.cpp
// FUNCTION: 0x00A3BAE0
unsigned short PlaceableStateTable::GetAction(int state, int index)
{
    unsigned short result = 0;
    if (state >= 0 && state < stateCount && index >= 0 && index < 2)
    {
        result = (&rows[state].action0)[index * 3];
    }
    return result;
}

// From src/Game/0x00A3BB10_PlaceableStateTable_GetActionResult.cpp
// FUNCTION: 0x00A3BB10
unsigned short PlaceableStateTable::GetActionResult(int state, unsigned int action, bool variation)
{
    unsigned short result = 0xffff;
    if (state >= 0 && state < stateCount && action != 0)
    {
        Row *row = &rows[state];
        int i = 0;
        unsigned short *p = &row->action0;
        for (; i < 2; ++i)
        {
            if (*p == action)
            {
                if ((unsigned char)variation == 0)
                {
                    result = (&row->result0)[i * 3];
                }
                else
                {
                    result = (&row->result0Variation)[i * 3];
                }
                break;
            }
            p += 3;
        }
    }
    return result;
}

// FUNCTION: 0x00A3BB80
void *AIEventList::GetFrontNode()
{
    return AsPooledList(data)->head;
}

// FUNCTION: 0x00A3BB90
void *AIEventList::StepForward(void **iterator)
{
    return AsPooledList(data)->StepForward(iterator);
}

// FUNCTION: 0x00A3BBA0
void *AIEventList::RemoveNode(void *node)
{
    return AsPooledList(data)->RemoveNode(node);
}

// FUNCTION: 0x00A3BBB0
PlaceableStateTable::PlaceableStateTable(const ECBase::ECString &tableName) : name(tableName)
{
    useCount = 0;
    stateCount = 0;
    rows = 0;
    G2DA *g = new G2DA(tableName + L".GDA");
    if (g != 0 && g->Load())
    {
        stateCount = g->GetRowCount();
        rows = new Row[stateCount];
        int col = g->FindColumn(0x86a27132);
        int base = stateCount + 2;
        int n3 = 0;
        if (col != -1)
        {
            n3 = (col - base) / 3;
            if (n3 >= 2)
            {
                n3 = 2;
            }
        }
        int val;
        for (int s = 0; s < stateCount; ++s)
        {
            Row *row = &rows[s];
            row->animations = new unsigned int[stateCount];
            row->animations[0] = 0;
            for (int j = 0; j < stateCount; ++j)
            {
                if (g->GetIntByIndices(s, j + 2, &val))
                {
                    row->animations[j] = val;
                }
            }
            for (int a = 0; a < n3; ++a)
            {
                for (int b = 0; b < 3; ++b)
                {
                    if (g->GetIntByIndices(s, base + a * 3 + b, &val))
                    {
                        (&row->action0)[a * 3 + b] = (unsigned short)val;
                    }
                }
            }
            if (g->GetIntByIndices(s, col, &val))
            {
                row->blockVis = (val != 0);
            }
        }
        delete g;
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
