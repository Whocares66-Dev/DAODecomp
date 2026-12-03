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
    typedef eastl::fixed_map<T *, int, 50> Map;

    // Returns the error recorded for the key, or zero (0x004385C0).
    virtual int GetError(T *key)
    {
        T *wanted = key;
        typename Map::node_type *node = errors.find(wanted).mpNode;
        if (node == errors.end().mpNode)
            return 0;
        return node->mValue.second;
    }
    virtual unsigned Count() const // folded to 0x0096BDF0
    {
        return errors.size();
    }
    __forceinline FeslUnknown_004385C0()
    {
    }
    Map errors;
};
} // namespace Fesl
