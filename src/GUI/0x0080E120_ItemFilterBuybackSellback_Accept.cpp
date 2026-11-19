// Candidate for 0x0080E120 ItemFilterBuybackSellback::Accept. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

class ItemFilter {
public:
    virtual ~ItemFilter();
    virtual bool Accept(void* item) = 0;
};

class ItemFilterBuybackSellback : public ItemFilter {
public:
    virtual bool Accept(void* item);
};

// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(void* item)
{
    SmartData::Attribute* attr = (SmartData::Attribute*)((char*)item + 0x5c0);
    return attr->Get() != 0;
}
