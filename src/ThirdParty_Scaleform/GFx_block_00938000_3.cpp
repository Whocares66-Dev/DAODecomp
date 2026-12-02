// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"

// From src/ThirdParty_Scaleform/0x00938E40_FUN_00938E40.cpp
// FUNCTION: 0x00938E40 GASStringHash<GASMember>::find_CaseCheck
template GASStringHash<GASMember>::iterator GASStringHash<GASMember>::find_CaseCheck(const GASString &, bool);
