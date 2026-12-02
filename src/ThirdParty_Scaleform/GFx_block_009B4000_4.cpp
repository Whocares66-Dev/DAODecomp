// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"

// Copying a GASArraySortOnFunctor (sortOn) copies its per-field comparators.
// FUNCTION: 0x009B6780 std::garray_base<GASArraySortFunctor,std::garray<GASArraySortFunctor> >::operator=
template void GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> >::operator=(
    const GTL::garray_base<GASArraySortFunctor, GTL::garray<GASArraySortFunctor> > &);
