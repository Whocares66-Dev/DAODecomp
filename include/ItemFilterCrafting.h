#pragma once

#include "ItemFilter.h"
class CCItem;

class ItemFilterCrafting : public ItemFilter
{
  public:
    ItemFilterCrafting();
    virtual bool Accept(CCItem *item);
};
