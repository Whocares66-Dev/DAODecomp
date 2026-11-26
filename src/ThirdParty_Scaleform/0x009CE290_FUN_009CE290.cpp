// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStyles.h"

extern int DAT_00C1B7AC;

// Returns a GFxResourceData wrapping this gradient data with its data interface.
// FUNCTION: 0x009CE290
GFxResourceData GFxGradientData::CreateGradientResourceData()
{
    return GFxResourceData(reinterpret_cast<GFxResourceData::DataInterface*>(&DAT_00C1B7AC), this);
}
