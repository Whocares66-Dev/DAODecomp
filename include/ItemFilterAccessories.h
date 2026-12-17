#pragma once

#include "ItemFilter.h"
class CCItem;

class ItemFilterAccessories : public ItemFilter
{
  public:
    virtual bool Accept(CCItem *item); // override slot 1, matched, 0x0080E070
};
