// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

// From src/ThirdParty_Scaleform/0x00938700_FUN_00938700.cpp
// FUNCTION: 0x00938700 GASStringHash<GASMember>::find_CaseInsensitive
template GASStringHash<GASMember>::iterator GASStringHash<GASMember>::find_CaseInsensitive(const GASString &);
