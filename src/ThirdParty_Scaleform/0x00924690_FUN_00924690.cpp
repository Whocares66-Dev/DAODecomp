// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GRefCount.h"
#include "gfx/GFxStringHash.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// GFxStringHash of a GPtr: finds a key and value pair's key in its chain.
// FUNCTION: 0x00924690 std::ghash_set::find_index_core
template ptrdiff_t GFxStringHash<GPtr<GRefCountBaseImpl> >::container::find_index_core<GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref>(const GTL::ghash_node<GFxString, GPtr<GRefCountBaseImpl>, GFxString::NoCaseHashFunctor>::node_ref&, size_t) const;
