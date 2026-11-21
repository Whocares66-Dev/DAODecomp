#pragma once

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterBuybackSellback : public ItemFilter {
public:
    ItemFilterBuybackSellback();
    virtual bool Accept(void* item);  // override slot 1, matched, 0x0080E120
};


