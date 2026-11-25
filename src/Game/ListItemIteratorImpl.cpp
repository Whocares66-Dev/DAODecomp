#include "../../include/ListItemIteratorImpl.h"

#include "../../include/ItemLocationKey.h"

// From src/Game/0x007CA4D0_ListItemIteratorImpl_ListItemIteratorImpl.cpp
// FUNCTION: 0x007CA4D0
ListItemIteratorImpl::ListItemIteratorImpl(void* itemVector) : ArrayItemIteratorImpl(itemVector) {
}

// From src/Game/0x007CA590_ListItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007CA590
ItemLocationKey ListItemIteratorImpl::CurrentLocation()
{
    return ItemLocationKey(ItemLocationKeyHead(index, 0));
}
