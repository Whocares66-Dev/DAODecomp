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
#include <cstring>

static inline CCItem *FilterItem(CCObject *item)
{
    return static_cast<CCItem *>(item);
}

// From src/GUI/0x0080E010_ItemFilterWeapons_Accept.cpp
// FUNCTION: 0x0080E010
bool ItemFilterWeapons::Accept(CCObject *item)
{
    unsigned int slots = FilterItem(item)->GetEquippableSlots();
    return (slots & 0x10005) != 0;
}

// From src/GUI/0x0080E030_ItemFilterArmour_Accept.cpp
// FUNCTION: 0x0080E030
bool ItemFilterArmour::Accept(CCObject *item)
{
    CCItem *candidate = FilterItem(item);
    return (candidate->GetEquippableSlots() & 0xc80f0) != 0 || candidate->GetEquippableSlots() == 2;
}

// From src/GUI/0x0080E070_ItemFilterAccessories_Accept.cpp
// FUNCTION: 0x0080E070
bool ItemFilterAccessories::Accept(CCObject *item)
{
    unsigned int slots = FilterItem(item)->GetEquippableSlots();
    return (slots & 0x1e00) != 0;
}

// From src/GUI/0x0080E090_ItemFilter_IsCraftingItem.cpp
// FUNCTION: 0x0080E090
bool ItemFilter::IsCraftingItem(CCObject *item)
{
    return item->tagText.Find(L"_im_cft", 0) == 3;
}

// From src/GUI/0x0080E0C0_ItemFilterOther_Accept.cpp
// FUNCTION: 0x0080E0C0
bool ItemFilterOther::Accept(CCObject *item)
{
    unsigned int slots = FilterItem(item)->GetEquippableSlots();
    return (slots & 0xd9ef7) == 0 && !IsCraftingItem(item);
}

// From src/GUI/0x0080E100_ItemFilterPlot_Accept.cpp
// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(CCObject *item)
{
    bool plot;
    std::memcpy(&plot, &item->plot, sizeof(plot));
    return plot;
}

// FUNCTION: 0x0080E110
bool ItemFilterCrafting::Accept(CCObject *item)
{
    return IsCraftingItem(item);
}

// From src/GUI/0x0080E120_ItemFilterBuybackSellback_Accept.cpp
// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(CCObject *item)
{
    return FilterItem(item)->storeFlag.Get() != 0;
}
