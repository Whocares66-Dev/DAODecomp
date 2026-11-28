#pragma once

#include "ItemFilter.h"

class ItemFilterCrafting : public ItemFilter
{
  public:
    ItemFilterCrafting();
    virtual bool Accept(void *item);
};
