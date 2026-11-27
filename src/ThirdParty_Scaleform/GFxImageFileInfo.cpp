// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxImageResource.h"

// FUNCTION: 0x0091DA80 GFxImageFileInfo::GFxImageFileInfo
#pragma inline_depth(0)
GFxImageFileInfo* EmitGFxImageFileInfoCopy(const GFxImageFileInfo& source)
{
    return new GFxImageFileInfo(source);
}
#pragma inline_depth()
