// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
// GFxResourceLib::PinSet: inserts a resource with its hash.
// FUNCTION: 0x0090B620 std::ghash_set::add
template void GTL::ghash_set<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc, GFxResourceLib::GFxResourcePtrHashFunc, GTL::ghashset_entry<GFxResource*, GFxResourceLib::GFxResourcePtrHashFunc> >::add<GFxResource*>(GFxResource* const&, size_t);
