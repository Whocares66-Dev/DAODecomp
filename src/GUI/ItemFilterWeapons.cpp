// The original translation unit of the object 0x0080E010..0x0080E280 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GUIPCH.h"
#include "ItemFilterWeapons.h"
#include "CItem.h"
#include "ItemFilterArmour.h"
#include "ItemFilterAccessories.h"
#include "ItemFilter.h"
#include "ECBase/ECString.h"
#include "ItemFilterOther.h"
#include "ItemFilterPlot.h"
#include "CCObject.h"
#include "ItemFilterCrafting.h"

#include "ItemFilterBuybackSellback.h"
#include "CCItem.h"

// FUNCTION: 0x0080E010
bool ItemFilterWeapons::Accept(CCItem *item)
{
    unsigned int slots = item->GetEquippableSlots();
    return (slots & 0x10005) != 0;
}

// FUNCTION: 0x0080E030
bool ItemFilterArmour::Accept(CCItem *item)
{
    return (item->GetEquippableSlots() & 0xc80f0) != 0 || item->GetEquippableSlots() == 2;
}

// FUNCTION: 0x0080E070
bool ItemFilterAccessories::Accept(CCItem *item)
{
    unsigned int slots = item->GetEquippableSlots();
    return (slots & 0x1e00) != 0;
}

// FUNCTION: 0x0080E090
bool ItemFilter::IsCraftingItem(CCItem *item)
{
    return item->tagText.Find(L"_im_cft", 0) == 3;
}

// FUNCTION: 0x0080E0C0
bool ItemFilterOther::Accept(CCItem *item)
{
    unsigned int slots = item->GetEquippableSlots();
    return (slots & 0xd9ef7) == 0 && !IsCraftingItem(item);
}

// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(CCItem *item)
{
    return item->plot;
}

// FUNCTION: 0x0080E110
bool ItemFilterCrafting::Accept(CCItem *item)
{
    return IsCraftingItem(item);
}

// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(CCItem *item)
{
    return item->storeFlag.Get() != 0;
}
