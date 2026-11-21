#include "../../include/ItemIteratorHandle.h"

// From src/Game/0x007641D0_ItemIteratorHandle_ItemIteratorHandle.cpp
// FUNCTION: 0x007641D0
ItemIteratorHandle::ItemIteratorHandle(ItemContainer* container)
{
    handle = container->CreateIterator();
}

// From src/Game/0x007641F0_ItemIteratorHandle_ItemIteratorHandle.cpp
// FUNCTION: 0x007641F0
ItemIteratorHandle::~ItemIteratorHandle()
{
    delete handle;
}
