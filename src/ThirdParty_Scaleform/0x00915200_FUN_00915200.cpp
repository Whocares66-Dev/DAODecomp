// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoaderImpl.h"
// GFxSharedStateImpl::StateHash: resizes the table.
// FUNCTION: 0x00915200 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::set_raw_capacity(size_t);
