#pragma once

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
} // namespace Core
