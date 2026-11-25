// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxString.h"
// The hash's owner is not identified; the instantiation is the one whose layout and calls the exe shows.
// A cached set of GFxString: resizes the table.
// The exe calls the one-argument add out of line here (0x0091B670).
template<> template<> void GTL::ghash_set<GFxString, GFxString::HashFunctor>::add<GFxString>(const GFxString&);
// FUNCTION: 0x00919680 std::ghash_set::set_raw_capacity
template void GTL::ghash_set<GFxString, GFxString::HashFunctor>::set_raw_capacity(size_t);
