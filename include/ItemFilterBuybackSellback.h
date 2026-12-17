#pragma once
#include "ItemFilter.h"
class CCItem;

class ItemFilterBuybackSellback : public ItemFilter
{
  public:
    ItemFilterBuybackSellback();
    virtual bool Accept(CCItem *item); // override slot 1, matched, 0x0080E120
};
