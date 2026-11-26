#include "CAppearance.h"
#include "CRules.h"

extern CRules* g_rules;

unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7) {
        return slotBaseItem[slot];
    }
    return 0xffff;
}

unsigned char CAppearance::GetSlotVariation(unsigned char slot)
{
    if (slot < 7) {
        return slotVariation[slot];
    }
    return 0xff;
}

// FUNCTION: 0x00748550
C2DASource* CAppearance::EquipmentVariationTable(unsigned int slot)
{
    C2DASource* result = 0;
    unsigned short baseItem = GetSlotBaseItem((unsigned char)slot);
    unsigned char variation = GetSlotVariation((unsigned char)slot);
    if (variation != 0xff && baseItem != 0xffff) {
        int table;
        if (g_rules->GetInt(6, baseItem, 0x43b54707, &table) == true) {
            GdaStore* store = g_rules->gdaStore;
            result = store->FindTable(table);
        }
    } else {
        GdaStore* store = g_rules->gdaStore;
        result = store->FindTable(0x50);
    }
    return result;
}
