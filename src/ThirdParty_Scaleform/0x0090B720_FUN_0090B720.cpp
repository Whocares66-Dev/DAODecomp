// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"

// FUNCTION: 0x0090B720 remove_alt
void GFxResourceWeakLib::UnpinResource(GFxResource* pres)
{
    pStrongLib->PinSet.remove(pres);
}
