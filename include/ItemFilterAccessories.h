#pragma once

#include "ItemFilter.h"

class ItemFilterAccessories : public ItemFilter
{
  public:
    virtual bool Accept(void *item); // override slot 1, matched, 0x0080E070
};
