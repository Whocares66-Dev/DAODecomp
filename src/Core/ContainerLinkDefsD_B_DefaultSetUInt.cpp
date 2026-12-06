#include "PCH/CorePCH.h"
#include "DefaultSet.h"

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <class T> bool DefaultSet<T>::Contains(const T *key)
{
    return set.find(*key) != set.end();
}

// FUNCTION: 0x008704D0 DefaultSet<unsigned int>::Contains
template bool DefaultSet<unsigned int>::Contains(const unsigned int *);

// FUNCTION: 0x00870780 DefaultSet<unsigned int>::Insert
template void DefaultSet<unsigned int>::Insert(const unsigned int *);
