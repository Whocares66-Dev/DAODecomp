#pragma once

#include "Fesl/FeslUnknown_00442930.h"
#include "Fesl/IntrusiveList.h"
#include <new>
#include <stddef.h>

namespace Fesl
{

// List at +0x04 in 0x004430B0. Its vftable at 0x00AE59E0 has one slot.
// The derived list is at +0x100 with the one-slot vftable 0x00AE59E4.
class PoolNodeList
{
  public:
    __forceinline PoolNodeList()
    {
        growth = 0;
        count = 0;
        head = 0;
        tail = 0;
        freeHead = 0;
        freeCount = 0;
    }
    // Scalar deleting destructor 0x00442A50.
    virtual __forceinline ~PoolNodeList() throw()
    {
        Clear();
        pool.ReleaseAll();
    }

    void Append(void *value, bool release); // 0x004425C0
    void Clear();                           // 0x004428E0

    bool ownsValues;
    bool compareByValue;
    char reserved06[2];
    int count;
    int freeCount;
    int growth;
    PoolNode *head;
    PoolNode *tail;
    PoolNode *freeHead;
    IntrusiveList pool;
};

template <class ValueNode> class PoolList : public PoolNodeList
{
    typedef typename ValueNode::value_type T;

  public:
    T *GetNext(PoolNode *&node)
    {
        T *entry = 0;
        if (node)
        {
            entry = static_cast<T *>(node->GetValue());
            node = node->next;
        }
        return entry;
    }

    void Init(int initialGrowth, bool owns = false, bool byValue = false)
    {
        Clear();
        ownsValues = owns;
        compareByValue = byValue;
        growth = initialGrowth;
        freeHead = CreateNodes(initialGrowth);
        freeCount = initialGrowth;
    }

    T *Add(const T *value = 0)
    {
        return SetAt(-1, value);
    }

    PoolNode *CreateNodes(unsigned nodeCount)
    {
        if (ownsValues)
        {
            unsigned size = nodeCount * sizeof(PointerPoolNode);
            PointerPoolNode *const first = static_cast<PointerPoolNode *>(pool.Append(size));
            unsigned remaining = nodeCount - 1;
            if (remaining > 0)
            {
                PointerPoolNode *node = first;
                do
                {
                    if (node)
                        new (node) PointerPoolNode;
                    node->next = node + 1;
                    ++node;
                } while (--remaining);
            }
            PointerPoolNode *last = &first[nodeCount - 1];
            if (last)
                new (last) PointerPoolNode;
            first[nodeCount - 1].next = 0;
            return first;
        }
        unsigned size = nodeCount * sizeof(ValueNode);
        ValueNode *const first = static_cast<ValueNode *>(pool.Append(size));
        unsigned remaining = nodeCount - 1;
        if (remaining > 0)
        {
            ValueNode *node = first;
            do
            {
                if (node)
                    new (node) ValueNode;
                node->next = node + 1;
                ++node;
            } while (--remaining);
        }
        ValueNode *last = &first[nodeCount - 1];
        if (last)
            new (last) ValueNode;
        first[nodeCount - 1].next = 0;
        return first;
    }

    PoolNode *GetFreeNode()
    {
        if (!freeCount)
        {
            if (growth <= 0)
                return 0;
            freeHead = CreateNodes(growth);
            freeCount += growth;
        }
        PoolNode *node = freeHead;
        freeHead = node->next;
        return node;
    }

    T *SetAt(int index, const T *value)
    {
        PoolNode *node = GetFreeNode();
        if (!node)
            return 0;

        PoolNode *previous;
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
        return static_cast<T *>(node->GetValue());
    }
};

} // namespace Fesl
