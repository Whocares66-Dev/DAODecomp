#include "ItemIteratorHandle.h"
#include "ItemLocation.h"

// From src/Game/0x007641D0_ItemIteratorHandle_ItemIteratorHandle.cpp
// FUNCTION: 0x007641D0
ItemIteratorHandle::ItemIteratorHandle(ItemLocation *container)
{
    handle = static_cast<ItemIteratorImpl *>(container->CreateIterator());
}

// From src/Game/0x007641F0_ItemIteratorHandle_ItemIteratorHandle.cpp
// FUNCTION: 0x007641F0
ItemIteratorHandle::~ItemIteratorHandle()
{
    delete handle;
}

// FUNCTION: 0x0062EE50
ItemLocationKey ItemIteratorHandle::GetLocation()
{
    ItemIteratorImpl *iter = *this;
    return iter ? iter->CurrentLocation() : ItemLocation::s_invalidLocation;
}

ItemLocationKey *ItemIteratorHandle::CurrentLocation(ItemLocationKey *out) const
{
    ItemLocationKey *__restrict dst = out;
    ItemIteratorImpl *iter = *const_cast<ItemIteratorHandle *>(this);
    *dst = iter ? iter->CurrentLocation() : ItemLocation::s_invalidLocation;
    return dst;
}
