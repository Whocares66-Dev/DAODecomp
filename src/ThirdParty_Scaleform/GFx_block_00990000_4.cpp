// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/Text/GFxTextDocView.h"

// From src/ThirdParty_Scaleform/0x00992460_FUN_00992460.cpp
// FUNCTION: 0x00992460 std::garray_base<GFxTextDocView::ImageSubstitutor::Element,std::garray<GFxTextDocView::ImageSubstitutor::Element> >::insert
template void GTL::garray_base<
    GFxTextDocView::ImageSubstitutor::Element,
    GTL::garray<GFxTextDocView::ImageSubstitutor::Element> >::insert(UPInt,
                                                                     const GFxTextDocView::ImageSubstitutor::Element &);
