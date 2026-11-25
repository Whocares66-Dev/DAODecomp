#include "CAppearance.h"


void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}

void CAppearance::SetSlotVariation(unsigned char slot, unsigned char variation)
{
    if (slot < 7) {
        slotVariation[slot] = variation;
    }
}

// FUNCTION: 0x00748240
void CAppearance::ClearSlots()
{
    for (unsigned char slot = 0; slot < 7; ++slot) {
        SetSlotBaseItem(slot, 0xffff);
        SetSlotVariation(slot, 0xff);
    }
}
