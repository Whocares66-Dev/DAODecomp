// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxTagLoaders.h"

// The same empty loader handles End, Protect and ExporterInfo.
// Shared ICF stub folded to 0x00738C90.
// FUNCTION: 0x00738C90
void GSTDCALL GFx_NullLoader(GFxLoadProcess *, const GFxTagInfo &)
{
}
