#pragma once

#include "ItemFilter.h"
class CCItem;

class ItemFilterArmour : public ItemFilter
{
  public:
    virtual bool Accept(CCItem *item); // override slot 1, matched, 0x0080E030
};
