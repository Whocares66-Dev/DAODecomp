#pragma once

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual int Accept(int) = 0;
    int IsCraftingItem(int);
};

class ItemFilterCrafting : public ItemFilter {
public:
    ItemFilterCrafting();
    virtual int Accept(int a0);
};
