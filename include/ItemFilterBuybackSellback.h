#pragma once
#include "ItemFilter.h"

inline ItemFilter::~ItemFilter() {}

class ItemFilterBuybackSellback : public ItemFilter {
public:
    ItemFilterBuybackSellback();
    virtual bool Accept(void* item);  // override slot 1, matched, 0x0080E120
};


