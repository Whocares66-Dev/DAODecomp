// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include <Fesl/FeslUnknown_00442B40.h>
#include "Fesl/FeslUnknown_00422490.h"

namespace Fesl {
static __forceinline FeslUnknown_00422490* TakeFreeNode(FeslUnknown_00442B40* list)
{
    if (!list->freeCount) {
        if (list->growth <= 0)
            return 0;
        list->freeHead = list->FUN_00442B40(list->growth);
        list->freeCount += list->growth;
    }
    FeslUnknown_00422490* node = list->freeHead;
    list->freeHead = node->next;
    return node;
}
} // namespace Fesl

// FUNCTION: 0x00442BF0 Fesl::FeslUnknown_00442B40::`scalar deleting destructor'
Fesl::FeslUnknown_00442B40::FeslUnknown_00442B40()
{
}

// FUNCTION: 0x00442CE0
void* Fesl::FeslUnknown_00442B40::FUN_00442CE0(int index, const void* value)
{
    FeslUnknown_00422490* node = TakeFreeNode(this);
    if (!node)
        return 0;

    FeslUnknown_00422490* previous;
    if (index < 0 || index >= count) {
        previous = tail;
    } else if (index == 0) {
        previous = 0;
    } else {
        previous = head;
        int i = 0;
        while (previous && i < index) {
            previous = previous->next;
            ++i;
        }
    }

    if (head && previous) {
        node->next = previous->next;
        previous->next = node;
    } else {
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
