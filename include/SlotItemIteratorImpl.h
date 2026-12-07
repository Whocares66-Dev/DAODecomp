#pragma once

#include "MapItemIteratorImpl.h"
#include "ItemLocationKey.h"

class SlotItemIteratorImpl : public MapItemIteratorImpl
{
  public:
    SlotItemIteratorImpl(ItemMap *map);
    virtual ItemLocationKey CurrentLocation();
};
