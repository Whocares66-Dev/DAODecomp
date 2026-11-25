// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxASString.h"
// GASStringManager::StringSet (GASStringNodeHash): inserts a node with its hash.
// The one-argument add is a function of its own.
template<> template<> void GASStringNodeHash::base_class::add<GASStringNode*>(GASStringNode* const&);
// FUNCTION: 0x00980080 std::ghash_set::add
template void GASStringNodeHash::base_class::add<GASStringNode*>(GASStringNode* const&, size_t);
