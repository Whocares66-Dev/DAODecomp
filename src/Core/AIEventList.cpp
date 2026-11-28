#include "AIEventList.h"
#include "PooledList.h"

// Container12 holds the pooled list's three-word storage.
static __forceinline PooledList *AsPooledList(Inner *storage)
{
    return reinterpret_cast<PooledList *>(storage);
}

// FUNCTION: 0x0064A580
void AIEventList::PushFront(void *value)
{
    AsPooledList(data)->PushFront(value);
}

// FUNCTION: 0x0064A590
void AIEventList::PushBack(void *value)
{
    AsPooledList(data)->PushBack(value);
}

// FUNCTION: 0x0064A5A0
void *AIEventList::InsertAfter(void *value, void *afterNode)
{
    return AsPooledList(data)->InsertAfter(value, afterNode);
}

// FUNCTION: 0x0064A5B0
void *AIEventList::InsertBefore(void *value, void *beforeNode)
{
    return AsPooledList(data)->InsertBefore(value, beforeNode);
}

// FUNCTION: 0x0064A5C0
int AIEventList::GetCount()
{
    return AsPooledList(data)->count;
}

// FUNCTION: 0x0064A5D0
void *AIEventList::GetNodeValue(void *node)
{
    return AsPooledList(data)->GetNodeValue(node);
}

// FUNCTION: 0x0064A5E0
void *AIEventList::GetFrontValue()
{
    PooledList *list = AsPooledList(data);
    if (list->head == 0)
    {
        return 0;
    }
    return static_cast<void **>(list->head)[2];
}

// FUNCTION: 0x0064A5F0
void *AIEventList::StepBack(void **iterator)
{
    return AsPooledList(data)->StepBack(iterator);
}

// FUNCTION: 0x0064A600
void *AIEventList::GetBackNode()
{
    return AsPooledList(data)->tail;
}

// FUNCTION: 0x0064A610
int AIEventList::IsEmpty()
{
    return AsPooledList(data)->head == 0;
}

// FUNCTION: 0x0064A620
void *AIEventList::PopFront()
{
    return AsPooledList(data)->PopFront();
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
