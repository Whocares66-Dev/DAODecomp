#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxActor.h"
#include <intrin.h>

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A0A4F0
FxAnimGroupList::Iterator FxAnimGroupList::Insert(const FxAnimGroup &group, Iterator position)
{
    FxAnimGroupNode *node = static_cast<FxAnimGroupNode *>(FxAlloc(sizeof(FxAnimGroupNode)));
    FxAnimGroupNode *previous = position.node->prev;
    {
        FxAnimGroupNode copy(group, position.node, previous);
        FxAnimGroupNode::CopyConstruct(node, copy);
    }
    node->prev->next = node;
    node->next->prev = node;
    _ReadWriteBarrier();
    ++count;
    return Iterator(node);
}

// FUNCTION: 0x00A0A8D0
void FxAnimGroupList::Clear()
{
    if (head)
    {
        FxAnimGroupNode *node = head->next;
        while (node != head)
        {
            FxAnimGroupNode *old = node;
            node = node->next;
            old->~FxAnimGroupNode();
            FxFree(old, sizeof(*old));
        }
        if (head)
            head->~FxAnimGroupNode();
        FxFree(head, sizeof(*head));
        head = 0;
        count = 0;
    }
}

// FUNCTION: 0x00A0AEF0
void __fastcall DestroyAnimGroupList(FxAnimGroupList *list)
{
    list->~FxAnimGroupList();
}

} // namespace Face
} // namespace OC3Ent
