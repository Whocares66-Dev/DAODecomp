// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
// GFxResourceWeakLib::Resources: resizes the table.
// FUNCTION: 0x0090BA30 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::set_raw_capacity(size_t);
