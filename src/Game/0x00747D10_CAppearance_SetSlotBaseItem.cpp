// Candidate for 0x00747D10 CAppearance::SetSlotBaseItem.

#include "CAppearance.h"


// FUNCTION: 0x00747D10
void CAppearance::SetSlotBaseItem(unsigned char slot, unsigned short baseItem)
{
    if (slot < 7) {
        slotBaseItem[slot] = baseItem;
    }
}
