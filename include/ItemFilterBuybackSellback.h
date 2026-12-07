#pragma once
#include "ItemFilter.h"
class CCObject;

class ItemFilterBuybackSellback : public ItemFilter
{
  public:
    ItemFilterBuybackSellback();
    virtual bool Accept(CCObject *item); // override slot 1, matched, 0x0080E120
};
