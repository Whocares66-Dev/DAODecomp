#pragma once

#include "MapItemIteratorImpl.h"
#include "ItemLocationKey.h"

class SlotItemIteratorImpl : public MapItemIteratorImpl
{
  public:
    SlotItemIteratorImpl(void *map);
    virtual ItemLocationKey CurrentLocation();
};
