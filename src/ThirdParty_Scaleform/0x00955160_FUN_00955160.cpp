// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
// GFxMovieRoot::StickyVariables: inserts a node with its hash.
// FUNCTION: 0x00955160 std::ghash_set::add
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::add<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor> >(const GTL::ghash_node<GASString, GFxMovieRoot::StickyVarNode*,
GASStringHashFunctor>&, size_t);
