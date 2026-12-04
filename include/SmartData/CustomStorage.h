#pragma once
#include "SmartData/CustomPolicyHelpers/Functors.h"
namespace SmartData
{
// Storage that reads and writes the value through two functor objects instead
// of holding it (the float attributes of CClientExoApp-side settings:
// Attribute<float, NoMemberLookup, CustomStorage> 0x00735950 zeroes both
// pointers; Get 0x007359F0 calls the getter's slot 0, Set 0x00735A00 compares
// it with the new value and calls the setter's slot 0). The two pointers sit at
// +0xC and +0x10, after IAttribute and the observer.
template <class T> class CustomStorage
{
  public:
    CustomStorage() : getter(0), setter(0)
    {
    }
    explicit CustomStorage(const T &) : getter(0), setter(0)
    {
    }
    T *StoragePtr()
    {
        return 0;
    }
    const T *StoragePtr() const
    {
        return 0;
    }
    CustomPolicyHelpers::GetterFunctor<T> *getter;
    CustomPolicyHelpers::SetterFunctor<T> *setter;
};
} // namespace SmartData
