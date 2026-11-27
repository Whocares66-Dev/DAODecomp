// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxLoaderImpl.h"

// From src/ThirdParty_Scaleform/0x00913D00_FUN_00913D00.cpp
// FUNCTION: 0x00913D00
GFxSWFProcessInfo::GFxSWFProcessInfo() throw() : Stream(0, 0, 0)
{
}
