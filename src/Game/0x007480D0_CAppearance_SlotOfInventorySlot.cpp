#include "CAppearance.h"


// FUNCTION: 0x007480D0
unsigned char CAppearance::SlotOfInventorySlot(unsigned int inventorySlot)
{
    switch (inventorySlot) {
    case 0:
        return 3;
    case 1:
    case 2:
        return 4;
    default:
        return 0xff;
    case 4:
        return 0;
    case 5:
        return 5;
    case 6:
        return 2;
    case 7:
        return 1;
    case 8:
        return 6;
    }
}
