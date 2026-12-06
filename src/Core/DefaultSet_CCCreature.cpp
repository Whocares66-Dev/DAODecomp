#include "PCH/CorePCH.h"
#include "DefaultSet.h"

template <class T> DefaultSet<T>::DefaultSet(T defaultValue) : defaultValue(new T(defaultValue))
{
}

template <class T> DefaultSet<T>::~DefaultSet()
{
    delete defaultValue;
}

template <class T> void DefaultSet<T>::Insert(const T *value)
{
    set.insert(*value);
}

template <class T> DefaultSet<T> &DefaultSet<T>::operator=(const DefaultSet &other)
{
    if (this != &other)
    {
        set = other.set;
    }
    delete defaultValue;
    defaultValue = new T(*other.defaultValue);
    return *this;
}

template <class T> bool DefaultSet<T>::Contains(const T *key)
{
    return set.find(*key) != set.end();
}

template DefaultSet<unsigned long>::DefaultSet(unsigned long);

template DefaultSet<unsigned long>::~DefaultSet();

// FUNCTION: 0x006B10B0 DefaultSet<int>::operator=
template DefaultSet<int> &DefaultSet<int>::operator=(const DefaultSet<int> &);

// FUNCTION: 0x006B1120 DefaultSet<unsigned long>::Insert
template void DefaultSet<unsigned long>::Insert(const unsigned long *);

template DefaultSet<unsigned long> &DefaultSet<unsigned long>::operator=(const DefaultSet<unsigned long> &);

template bool DefaultSet<unsigned long>::Contains(const unsigned long *);
