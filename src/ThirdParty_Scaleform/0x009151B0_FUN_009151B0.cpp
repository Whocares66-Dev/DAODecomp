// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxLoaderImpl.h"
// GFxSharedStateImpl::StateHash: empties and frees the table (the same code serves other GPtr sets).
// FUNCTION: 0x009151B0 std::ghash_set::clear
template void GTL::ghash_set<GFxSharedStateImpl::StatePtr, GFxSharedStateImpl::StatePtrHashOp>::clear();
