#pragma once

#include <xutility>
#include "SmartData/MemberIteratorImpl.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECList.h"

namespace SmartData
{
class IAttribute;
struct MapMemberPair
{
    unsigned int first;
    IAttribute *second;
};
struct MapMemberNode
{
    void *next;
    void *previous;
    MapMemberPair val;
};
struct MapMemberTable
{
    int unk0;
    MapMemberNode *head;
};
struct MapMemberCursor
{
    MapMemberTable *owner;
    MapMemberNode *node;
    __forceinline MapMemberPair &deref() const
    {
        if (owner == 0)
            _invalid_parameter_noinfo();
        if (node == owner->head)
            _invalid_parameter_noinfo();
        return node->val;
    }
    __forceinline MapMemberPair *arrow() const
    {
        return &deref();
    }
};
template <class T> class MapMemberIteratorImpl : public MemberIteratorImpl
{
  public:
    MapMemberIteratorImpl()
    {
    }
    virtual void MoveNext();
    virtual bool IsValid()
    {
        return valid;
    }
    virtual unsigned int GetKey();
    virtual IAttribute *GetValue();
    T *map;             // +0x04
    MapMemberCursor it; // +0x08
    bool valid;         // +0x10
};

// Out of line: each unit that constructs the iterator emits them with its vftable (the member table's
// CreateMemberIterator 0x00407290: MoveNext 0x004067F0, GetKey 0x00406800, GetValue 0x00406840).
template <class T> void MapMemberIteratorImpl<T>::MoveNext()
{
    ((ECBase::ECList<int> *)map)->Advance((int *)&it);
}

template <class T> unsigned int MapMemberIteratorImpl<T>::GetKey()
{
    T *m = map;
    if (valid)
    {
        MapMemberPair *p = it.arrow();
        unsigned int r = p->first;
        __assume(p != 0);
        return r;
    }
    return m->defaultKey;
}

template <class T> IAttribute *MapMemberIteratorImpl<T>::GetValue()
{
    T *m = map;
    if (valid != 0)
    {
        if (it.owner == 0)
        {
            _invalid_parameter_noinfo();
        }
        if (it.node == it.owner->head)
        {
            _invalid_parameter_noinfo();
        }
        IAttribute **p = &it.node->val.second;
        IAttribute *r = *p;
        __assume(p != 0);
        return r;
    }
    return m->defaultValue;
}
} // namespace SmartData
