#include "SmartData/MapMemberIteratorImpl.h"

// FUNCTION: 0x004067F0
template <class T> void SmartData::MapMemberIteratorImpl<T>::MoveNext()
{
    ((ECBase::ECList<int> *)map)->Advance((int *)&it);
}

// FUNCTION: 0x00406800
template <class T> unsigned int SmartData::MapMemberIteratorImpl<T>::GetKey()
{
    T *m = map;
    if (valid)
    {
        MapMemberPair *p = it.arrow();
        unsigned int r = p->first;
        __assume(p != 0);
        return r;
    }
    return *(unsigned int *)((char *)m + 0x28);
}

// FUNCTION: 0x00406840
template <class T> void *SmartData::MapMemberIteratorImpl<T>::GetValue()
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
    return *(IAttribute **)((char *)m + 0x2c);
}

template class SmartData::MapMemberIteratorImpl<
    ECBase::ECHashMap<unsigned int, SmartData::IAttribute *, ECBase::ECHashParams<unsigned int> > >;
