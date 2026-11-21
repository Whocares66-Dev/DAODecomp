#pragma once

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual int Accept(void* item) = 0;
};

class ItemFilterArmour : public ItemFilter {
public:
    virtual int Accept(void* item);  // override slot 1, matched, 0x0080E030
};
