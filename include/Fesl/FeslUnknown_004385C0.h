#pragma once

#include "Fesl/FeslUnknown_00436EF0.h"
#include <EASTL/fixed_map.h>

namespace Fesl
{
template <class T> class FeslUnknown_004385C0 : public FeslUnknown_00436EF0<T>
{
  public:
    virtual ~FeslUnknown_004385C0()
    {
    }
    virtual int GetError(T *key);   // 0x004385C0
    virtual unsigned Count() const; // 0x0096BDF0
    typedef eastl::fixed_map<T *, int, 50> Map;
    __forceinline FeslUnknown_004385C0()
    {
    }
    Map errors;
};
} // namespace Fesl
