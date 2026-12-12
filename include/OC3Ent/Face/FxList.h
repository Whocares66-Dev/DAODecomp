#pragma once
// OC3Ent::Face::FxList<T>: FaceFX's circular doubly linked list with a lazily
// allocated sentinel node; 8 bytes (head, count), no virtuals. Nodes are 12
// bytes for pointer elements: +0 the element, +4 next, +8 prev
// (FxList<FxActor*>::Remove 0x00A0A8A0 unlinks through +4/+8 and frees 0xC;
// PushBack 0x00A0A320 allocates 0xC). The sentinel is allocated on first use
// (FxAlloc 0xC; next and prev zeroed, then both pointed at the sentinel),
// inlined at every Begin/End (FxActor::~FxActor 0x00A0B010, FxActor::FindActor
// 0x00A0A6B0).
#include "OC3Ent/Face/FxObject.h"

namespace OC3Ent
{
namespace Face
{

template <class T> struct FxListNode
{
    T element;        // +0x0
    FxListNode *next; // +0x4
    FxListNode *prev; // +0x8
};

template <class T> class FxList
{
  public:
    struct Iterator
    {
        FxListNode<T> *node;
        __forceinline Iterator(FxListNode<T> *n) : node(n)
        {
        }
        __forceinline T &operator*()
        {
            return node->element;
        }
        __forceinline Iterator &operator++()
        {
            node = node->next;
            return *this;
        }
        __forceinline bool operator!=(const Iterator &other) const
        {
            return node != other.node;
        }
        __forceinline bool operator==(const Iterator &other) const
        {
            return node == other.node;
        }
    };

    FxListNode<T> *head; // +0x0 the sentinel
    unsigned int count;  // +0x4

    // Inlined: FxActor::FxActor 0x00A0AF20 zeroes +0x6080 and +0x6084.
    FxList() : head(0), count(0)
    {
    }

    __forceinline void AllocHead()
    {
        FxListNode<T> *n = static_cast<FxListNode<T> *>(FxAlloc(sizeof(FxListNode<T>)));
        head = n;
        if (n)
        {
            n->next = 0;
            n->prev = 0;
        }
        head->next = head;
        head->prev = head;
    }
    __forceinline Iterator Begin()
    {
        if (!head)
            AllocHead();
        return Iterator(head->next);
    }
    __forceinline Iterator End()
    {
        if (!head)
            AllocHead();
        return Iterator(head);
    }

    inline void RemoveAll() // FxList<FxActor*> 0x00A0A5A0
    {
        if (head)
        {
            FxListNode<T> *cur = head->next;
            while (cur != head)
            {
                FxListNode<T> *n = cur;
                cur = cur->next;
                FxFree(n, sizeof(FxListNode<T>));
            }
            FxFree(head, sizeof(FxListNode<T>));
            head = 0;
            count = 0;
        }
    }

    inline ~FxList() // FxList<FxActorInstance*> 0x00A0A870
    {
        RemoveAll();
        if (head)
        {
            FxFree(head, sizeof(FxListNode<T>));
            head = 0;
        }
    }

    Iterator Find(const T &value) // FxList<FxActor*> 0x00A0A2A0
    {
        Iterator it = Begin();
        Iterator end = End();
        for (; it != end; ++it)
            if (*it == value)
                return it;
        return it;
    }

    void PushBack(const T &element); // FxList<FxActor*> 0x00A0A320
    void RemoveAll(const T &value);  // FxList<FxRefString*> 0x00A08C30
    void Remove(Iterator pos);       // FxList<FxActor*> 0x00A0A8A0
};

template <class T> void FxList<T>::RemoveAll(const T &value)
{
    if (head)
    {
        FxListNode<T> *cur = head->next;
        while (cur != head)
        {
            if (cur->element == value)
            {
                FxListNode<T> *node = cur;
                cur = cur->next;
                node->prev->next = node->next;
                node->next->prev = node->prev;
                node->~FxListNode<T>();
                FxFree(node, sizeof(*node));
                --count;
            }
            else
            {
                cur = cur->next;
            }
        }
    }
}

} // namespace Face
} // namespace OC3Ent
