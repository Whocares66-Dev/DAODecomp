// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/FeslUnknown_00422490.h"
#include "Fesl/FeslUnknown_004425C0.h"
#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/FeslUnknown_00443A90.h"
#include <new>

// Placement construction emits the node interface's deleting destructor.
// FUNCTION: 0x00422490 Fesl::FeslUnknown_00422490::`scalar deleting destructor'
// FUNCTION: 0x00442950 Fesl::FeslUnknown_00442930::`scalar deleting destructor'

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

} // namespace Fesl

// FUNCTION: 0x00442A80
Fesl::FeslUnknown_00422490 *Fesl::FeslUnknown_004425C0::CreateNodes(unsigned count)
{
    if (ownsValues)
        return AllocateNodes<FeslUnknown_00442930>(pool, count);
    return AllocateNodes<FeslUnknown_00443A90>(pool, count);
}
