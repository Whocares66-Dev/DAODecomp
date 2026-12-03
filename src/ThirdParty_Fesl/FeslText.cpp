// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR-
#include "FeslText.h"
#include <string.h>

// FUNCTION: 0x0041E120
FeslText::FeslText()
{
    buf[0] = 0;
}

// FUNCTION: 0x0041E130
FeslText *FeslText::FUN_0041E130(const char *src)
{
    if (buf != src)
    {
        if (src == 0)
        {
            buf[0] = 0;
        }
        else
        {
            strncpy(buf, src, 0x40);
        }
    }
    return this;
}
