// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"

typedef GASObject::WatchpointHash::container WatchpointHashContainer;
typedef GTL::ghash_node<GASString, GASObject::Watchpoint, GASStringHashFunctor> WatchpointHashNode;

// FUNCTION: 0x0099C470 std::ghash_set::add
template void WatchpointHashContainer::add<WatchpointHashNode>(const WatchpointHashNode&, size_t);
