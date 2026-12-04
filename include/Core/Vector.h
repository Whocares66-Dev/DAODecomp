#pragma once
#include <algorithm>
#include <vector>

namespace Core
{
class Vector
{
  public:
    template <class T> bool VectorContains(const T &);
    template <class T> bool VectorContains(T *);
    template <class T> void VectorReserveIfLarger(unsigned);
    template <class T> void VectorRemoveValue(T);
    template <class T> void VectorRemoveValueUnordered(const T &value); // 0x0046DCB0
    template <class T> void VectorRemoveValue(T *);
    template <class T> void ListRemoveValue(T *);
    template <class T> int VectorIndexOf(T *);
};

template <class T> void Vector::VectorRemoveValueUnordered(const T &value)
{
    std::vector<T> &items = *reinterpret_cast<std::vector<T> *>(this);
    typename std::vector<T>::iterator it = std::find(items.begin(), items.end(), value);
    if (it != items.end())
    {
        *it = items.back();
        items.resize(items.size() - 1, T());
    }
}

template <class T> int Vector::VectorIndexOf(T *value)
{
    std::vector<T> &items = *reinterpret_cast<std::vector<T> *>(this);
    typename std::vector<T>::iterator it = std::find(items.begin(), items.end(), *value);
    if (it == items.end())
    {
        return -1;
    }
    return static_cast<int>(it - items.begin());
}
} // namespace Core
