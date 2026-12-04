// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "Fesl/IntrusiveList.h"
#include "Fesl/AllocatorImpl.h"
#include <stdio.h>

namespace Fesl
{

// FUNCTION: 0x0041CAF0
inline __declspec(noinline) IntrusiveList::IntrusiveList() : count(0), head(0), tail(0)
{
}

// FUNCTION: 0x00420D60
void IntrusiveList::Clear()
{
    Node *node = head;
    while (node)
    {
        Node *next = node->next;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(node, 0);
        node = next;
    }
    count = 0;
    head = 0;
    tail = 0;
}

// FUNCTION: 0x00420DC0
inline __declspec(noinline) void *IntrusiveList::Append(unsigned payloadSize)
{
    if (!DAT_00C1D9E0)
        printf("no FESL allocator defined\n");
    Node *node = static_cast<Node *>(DAT_00C1D9E0->vf07_Allocate(payloadSize + sizeof(Node), 0));
    node->next = 0;
    if (!tail)
    {
        ++count;
        head = node;
        tail = node;
        return node + 1;
    }
    tail->next = node;
    ++count;
    tail = node;
    return node + 1;
}

// FUNCTION: 0x00420E20
void IntrusiveList::PopFront()
{
    if (head)
    {
        Node *next = head->next;
        if (!DAT_00C1D9E0)
            printf("no FESL allocator defined\n");
        DAT_00C1D9E0->vf08_Free(head, 0);
        head = next;
        if (!next)
            tail = 0;
        --count;
    }
}

// FUNCTION: 0x00425620
void IntrusiveList::ReleaseAll()
{
    Clear();
}

void *EmitIntrusiveListComdats(unsigned payloadSize)
{
    IntrusiveList list;
    return list.Append(payloadSize);
}

} // namespace Fesl
