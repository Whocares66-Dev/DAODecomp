// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASGlobalContext::RegisteredClasses (GASStringHash<GASFunctionRef>): inserts a node with its hash.
// The exe calls check_expand out of line here (0x00936610).
template<> void GASStringHash<GASFunctionRef>::container::check_expand();
// FUNCTION: 0x00934F30 std::ghash_set::add
template void GASStringHash<GASFunctionRef>::container::add<GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor> >(const GTL::ghash_node<GASString, GASFunctionRef, GASStringHashFunctor>&, size_t);
