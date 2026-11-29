#include "gfx/GFxDisplayContext.h"

// FUNCTION: 0x009D6A40
void GFxDisplayContext::PopMask()
{
    if (--MaskStackIndex == 0)
    {
        GetRenderer()->DisableMask();
        MaskStackIndexMax = 0;
    }
}
