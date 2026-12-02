#include "ItemFilterBuybackSellback.h"
#include "CCItem.h"

inline ItemFilterBuybackSellback::ItemFilterBuybackSellback()
{
}

// From src/GUI/0x0080E120_ItemFilterBuybackSellback_Accept.cpp
// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(void *item)
{
    return ((CCItem *)item)->storeFlag.Get() != 0;
}
