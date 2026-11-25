// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
// GFxMovieRoot::StickyVariables: inserts a key and value with their hash.
// FUNCTION: 0x00955C70 std::ghash_set::add
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::add<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&, size_t);
