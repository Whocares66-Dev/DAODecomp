// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxBitmapData.h"

GASBitmapData* FUN_009A5610(GASEnvironment* penv, const GFxString& linkageId);

// Forwards bitmap loading to FUN_009A5610.
// FUNCTION: 0x009A5C40
GASBitmapData* FUN_009A5C40(GASEnvironment* penv, const GFxString& linkageId)
{
    return FUN_009A5610(penv, linkageId);
}
