#pragma once

#include <xutility>
#include "SmartData/MemberIteratorImpl.h"
#include "ECBase/ECHashMap.h"
#include "ECBase/ECList.h"

namespace SmartData
{
class IAttribute;
// Iterates the members of an ECHashMap-backed attribute through the map's own cursor (the hash map's list iterator
// and a valid flag). The constructor starts at the first member: CreateMemberIterator 0x00407290 zeroes the
// cursor, then reads the list's size and, when there are members, its head's next node.
template <class T> class MapMemberIteratorImpl : public MemberIteratorImpl
{
  public:
    explicit MapMemberIteratorImpl(T *members) : map(members)
    {
        if (map->empty())
        {
            cursor.second = false;
            return;
        }
        cursor.first = map->begin();
        cursor.second = true;
    }
    virtual void MoveNext();
    virtual bool IsValid()
    {
        return cursor.second;
    }
    virtual unsigned int GetKey();
    virtual IAttribute *GetValue();
    T *map;                    // +0x04
    typename T::Cursor cursor; // +0x08: the list iterator (+0x08 list, +0x0C node), +0x10 valid
};

// Out of line: each unit that constructs the iterator emits them with its vftable (the member table's
// CreateMemberIterator 0x00407290: MoveNext 0x004067F0, GetKey 0x00406800, GetValue 0x00406840).
template <class T> void MapMemberIteratorImpl<T>::MoveNext()
{
    ((ECBase::ECList<int> *)map)->Advance((int *)&cursor);
}

template <class T> unsigned int MapMemberIteratorImpl<T>::GetKey()
{
    return map->GetKey(cursor);
}

template <class T> IAttribute *MapMemberIteratorImpl<T>::GetValue()
{
    return map->GetValue(cursor);
}
} // namespace SmartData
