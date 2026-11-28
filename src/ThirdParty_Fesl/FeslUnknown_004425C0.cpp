// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_004425C0.h>
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/FeslUnknown_00443A90.h"
#include <new>
#include <string.h>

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

static __forceinline FeslUnknown_00422490 *TakeFreeNode(FeslUnknown_004425C0 *list)
{
    if (!list->freeCount)
    {
        if (list->growth <= 0)
            return 0;
        list->freeHead = list->FUN_00442A80(list->growth);
        list->freeCount += list->growth;
    }
    FeslUnknown_00422490 *node = list->freeHead;
    list->freeHead = node->next;
    return node;
}
} // namespace Fesl

Fesl::FeslUnknown_004425C0::FeslUnknown_004425C0()
    : count(0), freeCount(0), growth(0), head(0), tail(0), freeHead(0), pool()
{
}

// FUNCTION: 0x004425C0
void Fesl::FeslUnknown_004425C0::FUN_004425C0(void *value, bool release)
{
    FeslUnknown_00422490 *previous = 0;
    FeslUnknown_00422490 *node = head;
    while (node)
    {
        if (!unk05 && node->GetValue() != value)
        {
            // Continue past a different pointer when pointer comparison is selected.
        }
        else if (!unk05 || memcmp(node->GetValue(), value, 4) == 0)
        {
            break;
        }
        previous = node;
        node = node->next;
    }
    if (node)
    {
        if (release)
            node->ReleaseValue();
        if (previous)
            previous->next = node->next;
        else
            head = node->next;
        if (tail == node)
            tail = previous;
        node->next = freeHead;
        --count;
        ++freeCount;
        freeHead = node;
    }
}

// FUNCTION: 0x004428E0
void Fesl::FeslUnknown_004425C0::FUN_004428E0()
{
    while (count > 0)
        FUN_004425C0(head->GetValue(), true);
    growth = 0;
    count = 0;
    head = 0;
    tail = 0;
    freeHead = 0;
    freeCount = 0;
    pool.Clear();
}

// FUNCTION: 0x00442A50 Fesl::FeslUnknown_004425C0::`scalar deleting destructor'

// FUNCTION: 0x00442A80
Fesl::FeslUnknown_00422490 *Fesl::FeslUnknown_004425C0::FUN_00442A80(unsigned count)
{
    if (unk04)
        return AllocateNodes<FeslUnknown_00442930>(pool, count);
    return AllocateNodes<FeslUnknown_00443A90>(pool, count);
}

// FUNCTION: 0x00442C20
void *Fesl::FeslUnknown_004425C0::FUN_00442C20(int index, const void *value)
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
