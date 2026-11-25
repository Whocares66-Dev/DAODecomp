// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxObject.h"
// GASGlobalContext::Prototypes: resizes the table.
// FUNCTION: 0x00926410 std::ghash_set::set_raw_capacity
template void GTL::ghash_uncached<GASBuiltinType, GPtr<GASObject> >::container::set_raw_capacity(size_t);
