#include "PCH/FaceFXPCH.h"
#include "OC3Ent/Face/FxActor.h"
#include "OC3Ent/Face/FxList.h"

namespace OC3Ent
{
namespace Face
{

// FUNCTION: 0x00A08C30
template <> void FxList<FxRefString *>::RemoveAll(FxRefString *const &value)
{
    if (head)
    {
        Iterator it(head->next);
        while (it.node != head)
        {
            if (*it == value)
            {
                FxListNode<FxRefString *> *node = it.node;
                ++it;
                node->prev->next = node->next;
                node->next->prev = node->prev;
                FxFree(node, sizeof(*node));
                --count;
            }
            else
            {
                ++it;
            }
        }
    }
}

// FUNCTION: 0x00A0A2A0
template <> FxList<FxActor *>::Iterator FxList<FxActor *>::Find(FxActor *const &value)
{
    Iterator it = Begin();
    Iterator end = End();
    for (; it != end; ++it)
        if (*it == value)
            return it;
    return it;
}

// Folded with FxList<FxActor *>::Find at 0x00A0A2A0.
template <> FxList<FxRefString *>::Iterator FxList<FxRefString *>::Find(FxRefString *const &value)
{
    Iterator it = Begin();
    Iterator end = End();
    for (; it != end; ++it)
        if (*it == value)
            return it;
    return it;
}

// FUNCTION: 0x00A0A320
template <> void FxList<FxActor *>::PushBack(FxActor *const &value)
{
    if (!head)
        AllocHead();
    FxListNode<FxActor *> *sentinel = head;
    FxListNode<FxActor *> *node = static_cast<FxListNode<FxActor *> *>(FxAlloc(sizeof(*node)));
    FxActor *item = (FxActor *const volatile &)value;
    FxListNode<FxActor *> *prev = sentinel->prev;
    if (node)
    {
        node->element = item;
        node->next = sentinel;
        node->prev = prev;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++count;
}

// Folded with FxList<FxActor *>::PushBack at 0x00A0A320.
template <> void FxList<FxActorInstance *>::PushBack(FxActorInstance *const &value)
{
    if (!head)
        AllocHead();
    FxListNode<FxActorInstance *> *sentinel = head;
    FxListNode<FxActorInstance *> *node = static_cast<FxListNode<FxActorInstance *> *>(FxAlloc(sizeof(*node)));
    FxActorInstance *item = (FxActorInstance *const volatile &)value;
    FxListNode<FxActorInstance *> *prev = sentinel->prev;
    if (node)
    {
        node->element = item;
        node->next = sentinel;
        node->prev = prev;
    }
    node->prev->next = node;
    node->next->prev = node;
    ++count;
}

// FUNCTION: 0x00A0A5A0
template <> void FxList<FxActor *>::RemoveAll()
{
    if (head)
    {
        FxListNode<FxActor *> *node = head->next;
        while (node != head)
        {
            FxListNode<FxActor *> *old = node;
            node = node->next;
            FxFree(old, sizeof(*old));
        }
        FxFree(head, sizeof(*head));
        head = 0;
        count = 0;
    }
}

// FUNCTION: 0x00A0A870
template <> void FxList<FxActor *>::Destroy()
{
    RemoveAll();
    if (head)
    {
        FxFree(head, sizeof(*head));
        head = 0;
    }
}

// FUNCTION: 0x00A0A8A0
template <> void FxList<FxActor *>::Remove(Iterator pos)
{
    FxListNode<FxActor *> *node = pos.node;
    if (node != head)
    {
        node->prev->next = node->next;
        node->next->prev = node->prev;
        FxFree(node, sizeof(*node));
        --count;
    }
}

} // namespace Face
} // namespace OC3Ent
