// The original translation unit of the object 0x0080E010..0x0080E280 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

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

inline ItemFilterCrafting::ItemFilterCrafting()
{
}

#include "ItemFilterBuybackSellback.h"
#include "CCItem.h"

inline ItemFilterBuybackSellback::ItemFilterBuybackSellback()
{
}

// From src/GUI/0x0080E010_ItemFilterWeapons_Accept.cpp
// FUNCTION: 0x0080E010
bool ItemFilterWeapons::Accept(void *item)
{
    unsigned int slots = ((CItem *)((char *)item + 0x440))->GetEquippableSlots();
    return (slots & 0x10005) != 0;
}

ItemFilterWeapons *MakeItemFilterWeapons()
{
    return new ItemFilterWeapons;
}

// From src/GUI/0x0080E030_ItemFilterArmour_Accept.cpp
// FUNCTION: 0x0080E030
bool ItemFilterArmour::Accept(void *item)
{
    CItem *p = (CItem *)((char *)item + 0x440);
    return (p->GetEquippableSlots() & 0xc80f0) != 0 || p->GetEquippableSlots() == 2;
}

ItemFilterArmour *MakeItemFilterArmour()
{
    return new ItemFilterArmour;
}

// From src/GUI/0x0080E070_ItemFilterAccessories_Accept.cpp
// FUNCTION: 0x0080E070
bool ItemFilterAccessories::Accept(void *item)
{
    unsigned int slots = ((CItem *)((char *)item + 0x440))->GetEquippableSlots();
    return (slots & 0x1e00) != 0;
}

ItemFilterAccessories *CreateItemFilterAccessories()
{
    return new ItemFilterAccessories;
}

// From src/GUI/0x0080E090_ItemFilter_IsCraftingItem.cpp
// FUNCTION: 0x0080E090
bool ItemFilter::IsCraftingItem(void *item)
{
    ECBase::ECString *tag = reinterpret_cast<ECBase::ECString *>(reinterpret_cast<char *>(item) + 0xb8);
    return tag->Find(L"_im_cft", 0) == 3;
}

// From src/GUI/0x0080E0C0_ItemFilterOther_Accept.cpp
// FUNCTION: 0x0080E0C0
bool ItemFilterOther::Accept(void *item)
{
    unsigned int slots = ((CItem *)((char *)item + 0x440))->GetEquippableSlots();
    return (slots & 0xd9ef7) == 0 && !IsCraftingItem(item);
}

ItemFilterOther *CreateItemFilterOther()
{
    return new ItemFilterOther;
}

// From src/GUI/0x0080E100_ItemFilterPlot_Accept.cpp
// FUNCTION: 0x0080E100
bool ItemFilterPlot::Accept(void *item)
{
    return *(bool *)&((CCObject *)item)->plot; // the item's flag, not a member of this
}

ItemFilterPlot *CreateItemFilterPlot()
{
    return new ItemFilterPlot;
}

// FUNCTION: 0x0080E110
bool ItemFilterCrafting::Accept(void *item)
{
    return IsCraftingItem(item);
}

// From src/GUI/0x0080E120_ItemFilterBuybackSellback_Accept.cpp
// FUNCTION: 0x0080E120
bool ItemFilterBuybackSellback::Accept(void *item)
{
    return ((CCItem *)item)->storeFlag.Get() != 0;
}
