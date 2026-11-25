// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// A cached set of GFxString: finds a string in its chain.
// FUNCTION: 0x00918090 std::ghash_set::find_index_core
template ptrdiff_t GTL::ghash_set<GFxString, GFxString::HashFunctor>::find_index_core<GFxString>(const GFxString&, size_t) const;
