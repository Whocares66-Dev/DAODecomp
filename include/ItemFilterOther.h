#pragma once

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
    bool IsCraftingItem(void* item);
};

class ItemFilterOther : public ItemFilter {
public:
    virtual bool Accept(void* item);  // override slot 1, matched, 0x0080E0C0
};
