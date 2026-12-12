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
    int CurrentId() const
    {
        return handle ? handle->CurrentId() : -1;
    }
    ItemLocationKey *CurrentLocation(ItemLocationKey *out) const;
    ItemLocationKey GetLocation();
};

// The iterator's current item and its step (no item / no step without an iterator).
__forceinline CCItem *IteratorCurrent(const ItemIteratorHandle &it)
{
    return it.handle ? it.handle->Current() : 0;
}

__forceinline void IteratorNext(const ItemIteratorHandle &it)
{
    if (it.handle)
        it.handle->Next();
}
