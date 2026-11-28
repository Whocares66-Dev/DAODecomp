#include "CRules.h"
#include "ECBase/ECString.h"

extern CRules *g_rules;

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
} // namespace Items

namespace Items
{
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
