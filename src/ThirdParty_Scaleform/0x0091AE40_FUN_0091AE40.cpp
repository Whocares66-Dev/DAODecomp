// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// A cached set of GFxString: inserts a string with its hash.
// FUNCTION: 0x0091AE40 std::ghash_set::add
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&, size_t);
