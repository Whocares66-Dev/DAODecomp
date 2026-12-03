// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GTLTypes.h"

// From src/ThirdParty_Scaleform/0x009362A0_FUN_009362A0.cpp
// FUNCTION: 0x009362A0 std::garray_base<unsigned int,std::garray<unsigned int> >::garray_base
template GTL::garray_base<unsigned int, GTL::garray<unsigned int> >::garray_base(
    const GTL::garray_base<unsigned int, GTL::garray<unsigned int> > &);
