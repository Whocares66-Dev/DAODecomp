// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"

// Removes a path from GFxMovieRoot::StickyVariables (called by 0x00958480, which reads the table at this+0xA14).
// FUNCTION: 0x00953720 std::ghash_set::remove_alt
template void GASStringHash<GFxMovieRoot::StickyVarNode*>::container::remove_alt<GASString>(const GASString&);
