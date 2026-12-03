#pragma once
// The out-of-line members of ECBase::ECDynArray<T> whose bodies are the same for every T (the linker folds the
// instances by element size). Included by the units that call them; the explicit specializations for the element types
// whose bodies the exe has in another shape stay with their units (src/Core/ECDynArray*.cpp and others).
#include <algorithm>
#include "ECBase/ECDynArray.h"

template <class T> unsigned int ECBase::ECDynArray<T>::GetCount()
{
    return this->size();
}

template <class T> int ECBase::ECDynArray<T>::IndexOf(const T &value)
{
    typename std::vector<T>::iterator it = std::find(this->begin(), this->end(), value);
    if (it == this->end())
    {
        return -1;
    }
    return it - this->begin();
}

template <class T> void ECBase::ECDynArray<T>::ReserveIfAboveSize(unsigned int n)
{
    if (n > this->size())
    {
        this->reserve(n);
    }
}

template <class T> void ECBase::ECDynArray<T>::Resize(unsigned int count)
{
    this->resize(count);
}

// CCParty and the exploration camera share this pointer-deleting loop at 0x006352C0.
template <class T> void ECBase::ECDynArray<T>::DeleteAll(bool release)
{
    const size_t count = this->InlineSize();
    for (size_t i = 0; i < count; ++i)
    {
        T member = this->CheckedAt(i);
        delete member;
    }
    if (release)
    {
        this->clear();
        std::vector<T>().swap(*this);
    }
    else
    {
        this->resize(0, 0);
    }
}
