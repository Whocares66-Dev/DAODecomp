// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"

// From src/ThirdParty_Scaleform/0x00934DA0_GArrayDataBase_Resize.cpp
// FUNCTION: 0x00934DA0 std::garray<int>::resize_impl
template void GTL::garray<int>::resize_impl(UPInt);
