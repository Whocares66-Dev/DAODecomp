// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASGlobalContext::RegisteredClasses (GASStringHash<GASFunctionRef>): inserts a key and value with their hash.
// FUNCTION: 0x009372E0 std::ghash_set::add
template void GASStringHash<GASFunctionRef>::container::add<GTL::ghash_node<GASString, GASFunctionRef,
GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>::node_ref&,
size_t);
