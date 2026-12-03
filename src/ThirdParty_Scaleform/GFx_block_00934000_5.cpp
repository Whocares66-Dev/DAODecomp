// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"
#include "gfx/GFxActionTypes.h"

// From src/ThirdParty_Scaleform/0x00934BF0_FUN_00934BF0.cpp
// FUNCTION: 0x00934BF0 std::garray<GASWithStackEntry>::resize_impl
template void GTL::garray<GASWithStackEntry>::resize_impl(UPInt);
