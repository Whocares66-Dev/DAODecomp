#pragma once

#include "ItemIteratorImpl.h"
#include "ItemLocation.h"

class ItemIteratorHandle
{
  public:
    ItemIteratorHandle(ItemLocation *container);
    ~ItemIteratorHandle();
    ItemIteratorImpl *handle;
    operator ItemIteratorImpl *() const
    {
        return handle;
    }
    unsigned char IsValid() const
    {
        if (handle != 0)
            return (unsigned char)handle->IsValid();
        return 0;
    }
    ItemLocationKey *CurrentLocation(ItemLocationKey *out) const;
    ItemLocationKey GetLocation();
};
