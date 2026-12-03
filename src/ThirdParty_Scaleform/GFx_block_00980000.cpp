// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"

// From src/ThirdParty_Scaleform/0x00980FA0_FUN_00980FA0.cpp
// FUNCTION: 0x00980FA0 GASEnvironment::CallTop
extern GASValue (GASEnvironment::*const EmitEnvCallTop)(int) const = &GASEnvironment::CallTop;
