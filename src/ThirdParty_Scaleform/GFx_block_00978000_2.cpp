// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRectPacker.h"

// From src/ThirdParty_Scaleform/0x0097A0B0_FUN_0097A0B0.cpp
// FUNCTION: 0x0097A0B0 GRectPacker::AddRect
extern void (GRectPacker::*const EmitRectPackerAddRect)(unsigned, unsigned, unsigned) = &GRectPacker::AddRect;
