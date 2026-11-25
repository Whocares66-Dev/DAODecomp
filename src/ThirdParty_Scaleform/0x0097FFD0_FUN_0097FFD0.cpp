// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxASString.h"
// GASStringManager::StringSet (GASStringNodeHash): removes a node (GASStringNode::ReleaseNode's call).
// FUNCTION: 0x0097FFD0 std::ghash_set::remove_alt
template void GASStringNodeHash::base_class::remove_alt<GASStringNode*>(GASStringNode* const&);
