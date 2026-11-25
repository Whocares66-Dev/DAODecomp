// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
// GFxResourceLib::PinSet: resizes the table.
// FUNCTION: 0x0090B900 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc, GTL::ghashset_entry<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc> >::set_raw_capacity(size_t);
