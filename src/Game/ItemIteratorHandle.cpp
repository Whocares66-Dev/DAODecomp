#include "PCH/GamePCH.h"
#include "ItemIteratorHandle.h"
#include "ItemLocation.h"

// FUNCTION: 0x007641D0
ItemIteratorHandle::ItemIteratorHandle(ItemLocation *container)
{
    handle = container->CreateIterator();
}

// FUNCTION: 0x007641F0
ItemIteratorHandle::~ItemIteratorHandle()
{
    delete handle;
}
