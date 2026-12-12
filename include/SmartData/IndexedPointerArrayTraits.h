#pragma once
// IndexedPointerObjectTraits (SmartData/IndexedPointerMemberLookup.h) for an
// array of attribute pointers, ECDynArray<E *>: the vector's count, and the
// pointer at the index (s_default's past the end) as its attribute, 0 for a
// null one. PointerArrayMemberIteratorImpl<ECDynArray<E *> >::GetValue/IsValid
// read the array through it (e.g. 0x0072C6D0, 0x0072D360, 0x0072BAA0).
#include "ECBase/ECDynArray.h"
#include "SmartData/IndexedPointerMemberLookup.h"

namespace SmartData
{
template <class E> struct IndexedPointerObjectTraits<ECBase::ECDynArray<E> >
{
    static int Count(ECBase::ECDynArray<E> *v)
    {
        return (int)v->size();
    }
    static SmartData::IAttribute *GetAt(ECBase::ECDynArray<E> *v, unsigned int i)
    {
        E *p = v->GetOrDefault(i);
        if (*p != 0)
            return static_cast<SmartData::IAttribute *>(*p);
        return 0;
    }
};

template <class T> bool PointerArrayMemberIteratorImpl<T>::IsValid()
{
    return index >= 0 && index < IndexedPointerObjectTraits<T>::Count(view);
}

template <class T> IAttribute *PointerArrayMemberIteratorImpl<T>::GetValue()
{
    return IndexedPointerObjectTraits<T>::GetAt(view, index);
}

template <class A> ECBase::ECString *IndexedPointerMemberLookup<A *>::GetMemberName(A *, unsigned int index)
{
    static ECBase::ECString s_name;
    s_name.IntToWide(index);
    return &s_name;
}
} // namespace SmartData
