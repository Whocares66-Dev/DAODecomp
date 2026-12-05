#include "PCH/CorePCH.h"
#include "AIEventList.h"
#include "PooledList.h"

// Container12 holds the pooled list's three-word storage.
static __forceinline PooledList *AsPooledList(Inner *storage)
{
    return reinterpret_cast<PooledList *>(storage);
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
