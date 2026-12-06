#include "PCH/CorePCH.h"
#include "DefaultSet.h"

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

// FUNCTION: 0x006CF410 DefaultSet<int>::DefaultSet
template DefaultSet<int>::DefaultSet(int);

// FUNCTION: 0x006CF4A0 DefaultSet<int>::~DefaultSet
template DefaultSet<int>::~DefaultSet();
