#pragma once

#include "ItemFilter.h"

class ItemFilterArmour : public ItemFilter
{
  public:
    virtual bool Accept(void *item); // override slot 1, matched, 0x0080E030
};
