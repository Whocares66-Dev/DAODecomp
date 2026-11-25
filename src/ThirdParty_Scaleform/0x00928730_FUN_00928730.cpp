// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: replaces a key's value or inserts the pair.
// FUNCTION: 0x00928730 std::ghash_set::set
template void GFxStringHash<GPtr<GRefCountBaseImpl> >::container::set<GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref&);
