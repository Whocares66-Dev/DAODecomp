// FLAGS: /O2 /Ob1 /Oy /GS /EHa /Gy /GF /MT /GR
#include "CEzLcd.h"

// Initializes an LCD page and clears its current and previous button states.
// FUNCTION: 0x00898220
CEzLcdPage::CEzLcdPage(CEzLcd *parent, int width, int height)
{
    unk70 = parent;
    unk74 = width;
    unk78 = height;
    for (int i = 0; i < 4; ++i)
    {
        buttonState[i] = 0;
        previousButtonState[i] = 0;
    }
}
