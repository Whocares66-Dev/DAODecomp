// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
// GFxMovieRoot::StickyVariables: replaces a key's value or inserts the pair.
// FUNCTION: 0x00956380 std::ghash_set::set
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::set<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&);
