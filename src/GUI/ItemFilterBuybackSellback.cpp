#include "ItemFilterBuybackSellback.h"

inline ItemFilterBuybackSellback::ItemFilterBuybackSellback()
{
}

namespace SmartData
{
class Attribute
{
  public:
    int Get();
};
} // namespace SmartData

// From src/GUI/0x0080E120_ItemFilterBuybackSellback_Accept.cpp
// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(void *item)
{
    SmartData::Attribute *attr = (SmartData::Attribute *)((char *)item + 0x5c0);
    return attr->Get() != 0;
}
