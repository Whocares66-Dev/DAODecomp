// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
// GFxMovieRoot::StickyVariables: finds a key and value pair's key in its chain.
// FUNCTION: 0x00952020 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GFxMovieRoot::StickyVarNode*>::container::find_index_core<GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref>(const GTL::ghash_node<GASString,
GFxMovieRoot::StickyVarNode*, GASStringHashFunctor>::node_ref&, size_t) const;
