#include "PCH/GamePCH.h"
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
