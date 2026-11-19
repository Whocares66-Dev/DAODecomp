// Candidate for 0x0080E100 ItemFilterPlot::Accept. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterPlot : public ItemFilter {
public:
    virtual bool Accept(void* item);
    char pad0[0x2c0];
    bool flag2c4;
};

// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(void* item)
{
    return ((ItemFilterPlot*)item)->flag2c4;
}
