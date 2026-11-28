// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00442B40.h>
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/FeslUnknown_00442940.h"
#include <new>

namespace Fesl
{

template <class Node> static __forceinline Node *AllocateNodes(IntrusiveList &pool, unsigned count)
{
    unsigned size = count * sizeof(Node);
    Node *const first = static_cast<Node *>(pool.Append(size));
    unsigned remaining = count - 1;
    if (remaining > 0)
    {
        Node *node = first;
        do
        {
            if (node)
                new (node) Node;
            node->next = node + 1;
            ++node;
        } while (--remaining);
    }

    Node *last = &first[count - 1];
    if (last)
        new (last) Node;
    first[count - 1].next = 0;
    return first;
}

static __forceinline FeslUnknown_00422490 *TakeFreeNode(FeslUnknown_00442B40 *list)
{
    if (!list->freeCount)
    {
        if (list->growth <= 0)
            return 0;
        list->freeHead = list->FUN_00442B40(list->growth);
        list->freeCount += list->growth;
    }
    FeslUnknown_00422490 *node = list->freeHead;
    list->freeHead = node->next;
    return node;
}
} // namespace Fesl

// FUNCTION: 0x00442B40
Fesl::FeslUnknown_00422490 *Fesl::FeslUnknown_00442B40::FUN_00442B40(unsigned count)
{
    if (unk04)
        return AllocateNodes<FeslUnknown_00442930>(pool, count);
    return AllocateNodes<FeslUnknown_00442940>(pool, count);
}

// FUNCTION: 0x00442BF0 Fesl::FeslUnknown_00442B40::`scalar deleting destructor'
Fesl::FeslUnknown_00442B40::FeslUnknown_00442B40()
{
}

// FUNCTION: 0x00442CE0
void *Fesl::FeslUnknown_00442B40::FUN_00442CE0(int index, const void *value)
{
    FeslUnknown_00422490 *node = TakeFreeNode(this);
    if (!node)
        return 0;

    FeslUnknown_00422490 *previous;
    if (index < 0 || index >= count)
    {
        previous = tail;
    }
    else if (index == 0)
    {
        previous = 0;
    }
    else
    {
        previous = head;
        int i = 0;
        while (previous && i < index)
        {
            previous = previous->next;
            ++i;
        }
    }

    if (head && previous)
    {
        node->next = previous->next;
        previous->next = node;
    }
    else
    {
        node->next = head;
        head = node;
    }
    if (!tail || previous == tail)
        tail = node;
    node->SetValue(value);
    ++count;
    --freeCount;
    return node->GetValue();
}
