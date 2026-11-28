#include "CItem.h"
#include "CRules.h" // verified class header (tools/adopt.py)

extern CRules *g_rules;

namespace Items
{
__declspec(noinline) unsigned int __cdecl SlotToMask(unsigned int slot)
{
    if (slot < 0x14)
    {
        return 1u << slot;
    }
    return 0xff;
}
} // namespace Items

namespace Items
{
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, std::wstring *modelName,
                               std::wstring *iconName);
}

struct wstring_s
{
    int pad[7];
    ~wstring_s()
    {
    }
};

namespace Items
{
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, void *modelName, void *iconName);
}

// From src/Game/0x00A66270_CItem_CItem.cpp
// FUNCTION: 0x00A66270
CItem::CItem()
    : flag4(0), ownerId(0xffffffff), location(ItemLocation::s_invalidLocation), baseItemRow(0), variation(0),
      tintOverride(0), heraldry(0)
{
}

// From src/Game/0x00A66320_CItem_CItem_constCItem.cpp
// FUNCTION: 0x00A66320
CItem::CItem(const CItem &other)
    : flag4(other.flag4), ownerId(other.ownerId), location(other.location), baseItemRow(other.baseItemRow),
      variation(other.variation), tintOverride(other.tintOverride), heraldry(other.heraldry),
      modelName(other.modelName), iconName(other.iconName)
{
}

// From src/Game/0x00A663E0_CItem_CItem.cpp
// FUNCTION: 0x00A663E0
CItem::~CItem()
{
}

// From src/Game/0x00A66440_CItem_GetEquippableSlots.cpp
// FUNCTION: 0x00A66440
unsigned int CItem::GetEquippableSlots()
{
    int out;
    unsigned char ok = g_rules->GetInt(6, baseItemRow, 0xd5b0ae22, &out);
    return ok == 1 ? (unsigned int)out : 0;
}

// From src/Game/0x00A664C0_CItem_IsTwoHanded.cpp
// FUNCTION: 0x00A664C0
bool CItem::IsTwoHanded()
{
    return GetEquippableSlots() == Items::SlotToMask(0);
}

// From src/Game/0x00A664E0_CItem_IsHeavyOneHanded.cpp
// FUNCTION: 0x00A664E0
bool CItem::IsHeavyOneHanded()
{
    bool result = false;
    unsigned int a = Items::SlotToMask(1);
    unsigned int b = Items::SlotToMask(0);
    if (GetEquippableSlots() == (a | b))
    {
        int local = 0;
        unsigned short row = baseItemRow;
        if (g_rules->GetInt(6, row, 0x89de51f1, &local))
        {
            result = local != 0;
        }
    }
    return result;
}

// From src/Game/0x00A66570_CItem_GetInventorySize.cpp
// FUNCTION: 0x00A66570
int *CItem::GetInventorySize(int *out)
{
    out[0] = -1;
    out[1] = -1;
    g_rules->GetInt(6, baseItemRow, 0xabc4b477, &out[0]);
    g_rules->GetInt(6, baseItemRow, 0xdc0f6a8a, &out[1]);
    return out;
}

// From src/Game/0x00A66770_CItem_SetBaseItem.cpp
// FUNCTION: 0x00A66770
void CItem::SetBaseItem(unsigned short baseItemId)
{
    Items::GetVariationNames(baseItemId, variation, &modelName, &iconName);
    baseItemRow = baseItemId;
}

// From src/Game/0x00A667A0_CItem_SetVariation.cpp
// FUNCTION: 0x00A667A0
void CItem::SetVariation(unsigned char variation)
{
    Items::GetVariationNames(baseItemRow, variation, &modelName, &iconName);
    this->variation = variation;
}
