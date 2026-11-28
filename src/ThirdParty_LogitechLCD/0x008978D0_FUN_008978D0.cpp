#include "CEzLcd.h"

// Selects a page by index and locks it on the LCD.
// FUNCTION: 0x008978D0
int CEzLcd::FUN_008978D0(int index)
{
    if (index >= unk2F8)
        return 0;
    page = *(pages.begin() + index);
    ((LogitechLCDState *)&lcdOutput)->Reset();
    lcdOutput.LockScreen(page);
    unk2FC = index;
    return 1;
}
