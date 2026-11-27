// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"

// Returns the C-string error message stored in this resource slot.
// FUNCTION: 0x0090B240
const char* GFxResourceLib::ResourceSlot::GetError() const
{
    return ErrorMessage.ToCStr();
}
