// The original translation unit of the object 0x00A66270..0x00A66880 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "CItem.h"
#include "CRules.h" // verified class header (tools/adopt.py)

extern CRules *g_rules;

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

#include "ECBase/ECString.h"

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

namespace Items
{
// FUNCTION: 0x00A66470
unsigned int __cdecl SlotToMask(unsigned int slot)
{
    if (slot < 0x14)
    {
        return 1u << slot;
    }
    return 0xff;
}

// FUNCTION: 0x00A66490
unsigned int __cdecl MaskToSlot(unsigned int mask)
{
    unsigned int i = 0;
    do
    {
        if (mask & (1u << i))
        {
            return i;
        }
        ++i;
    } while (i < 0x14);
    return 0xff;
}

} // namespace Items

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

namespace Items
{
// FUNCTION: 0x00A665C0
bool __cdecl GetVariationNames(unsigned short baseItem, unsigned char variation, ECBase::ECString *modelName,
                               ECBase::ECString *iconName)
{
    bool result = false;
    if (variation > 0 && baseItem != 0)
    {
        int tableId;
        bool ok = g_rules->GetInt(6, baseItem, 0x43b54707, &tableId);
        result = ok;
        if (result)
        {
            result = false;
            GdaStore *store = g_rules->gdaStore;
            C2DASource *src = store->FindTable(tableId);
            if (src != 0)
            {
                ECBase::ECString text;
                if (src->GetStringByRowId(variation, 0x5d092182, &text))
                {
                    *modelName = text;
                }
                if (src->GetStringByRowId(variation, 0xab6204fb, &text))
                {
                    modelName->append(1, L'_');
                    modelName->append(text);
                }
                if (src->GetStringByRowId(variation, 0x1cc6f842, &text))
                {
                    modelName->append(text);
                }
                if (src->GetStringByRowId(variation, 0xbada7b0e, &text))
                {
                    *iconName = text;
                }
                result = true;
            }
        }
    }
    if (iconName->size() == 0)
    {
        g_rules->GetString(6, baseItem, 0xa980657e, iconName);
    }
    return result;
}

} // namespace Items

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

namespace Items
{
// FUNCTION: 0x00A667D0
ECBase::ECString __cdecl GetVariationModelName(int baseItem, int variation)
{
    ECBase::ECString modelName;
    ECBase::ECString iconName;
    GetVariationNames(static_cast<unsigned short>(baseItem), static_cast<unsigned char>(variation), &modelName,
                      &iconName);
    return modelName;
}
} // namespace Items

void CItem::SetOwnerId(unsigned int id)
{
    ownerId = id;
}
