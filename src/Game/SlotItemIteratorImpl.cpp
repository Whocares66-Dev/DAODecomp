#include "SlotItemIteratorImpl.h"

// From src/Game/0x007F4DA0_SlotItemIteratorImpl_SlotItemIteratorImpl.cpp
// FUNCTION: 0x007F4DA0
SlotItemIteratorImpl::SlotItemIteratorImpl(void* map)
    : MapItemIteratorImpl(map)
{
}

// From src/Game/0x007F4E70_SlotItemIteratorImpl_CurrentLocation.cpp
// FUNCTION: 0x007F4E70
ItemLocationKey SlotItemIteratorImpl::CurrentLocation() {
    ItemLocationKeySlotSet ss(MapItemIteratorImpl::Key(), -1);
    return ItemLocationKey(0, 0, ss);
}

SlotItemIteratorImpl::~SlotItemIteratorImpl()
{
}
