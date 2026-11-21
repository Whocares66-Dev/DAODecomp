#pragma once

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterPlot : public ItemFilter {
public:
    virtual bool Accept(void* item);  // override slot 1, matched, 0x0080E100
    char pad0[0x2c0];
    bool flag2c4;
};
