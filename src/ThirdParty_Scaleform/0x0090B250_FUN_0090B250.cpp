// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxResource.h"
// GFxResourceWeakLib::Resources: finds a key in its chain.
// FUNCTION: 0x0090B250 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxResourceWeakLib::ResourceNode, GFxResourceWeakLib::ResourceNode::HashOp>::find_index_core<GFxResourceKey>(const GFxResourceKey&, size_t) const;
