// Candidate for 0x00747CF0 CAppearance::GetSlotBaseItem.

#include "CAppearance.h"


// FUNCTION: 0x00747CF0
unsigned short CAppearance::GetSlotBaseItem(unsigned char slot)
{
    if (slot < 7) {
        return slotBaseItem[slot];
    }
    return 0xffff;
}
