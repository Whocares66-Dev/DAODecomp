#pragma once

#include "ItemFilter.h"
class CCObject;

class ItemFilterCrafting : public ItemFilter
{
  public:
    ItemFilterCrafting();
    virtual bool Accept(CCObject *item);
};
