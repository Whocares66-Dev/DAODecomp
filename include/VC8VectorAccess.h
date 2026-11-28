#pragma once
#include <vector>

// VC8 predates vector::data(). These members expose its storage without
// constructing a checked iterator, including for an empty vector.
template <class T> struct VC8VectorAccess : std::vector<T>
{
    using std::vector<T>::_Myfirst;
    using std::vector<T>::_Mylast;
};

template <class T> __forceinline T *VC8VectorFirst(const std::vector<T> &values)
{
    T *std::vector<T>::*field = static_cast<T * std::vector<T>::*>(&VC8VectorAccess<T>::_Myfirst);
    return values.*field;
}

template <class T> __forceinline T *VC8VectorLast(const std::vector<T> &values)
{
    T *std::vector<T>::*field = static_cast<T * std::vector<T>::*>(&VC8VectorAccess<T>::_Mylast);
    return values.*field;
}
