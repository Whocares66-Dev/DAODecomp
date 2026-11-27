// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"

template <> void GTL::garray<GASValue>::resize_impl(UPInt);

// FUNCTION: 0x00924FF0 std::garray_base<GASValue>::operator=
template void GTL::garray_base<GASValue, GASValueArray>::operator=(
    const GTL::garray_base<GASValue, GASValueArray> &);
