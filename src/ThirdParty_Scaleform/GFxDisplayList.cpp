// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxDlist.h"

// FUNCTION: 0x0096A4B0 std::garray<GFxDisplayList::DisplayEntry>::resize_impl
template void GTL::garray<GFxDisplayList::DisplayEntry>::resize_impl(size_t);
