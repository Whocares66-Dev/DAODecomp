// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
// GASStringHash<GASFunctionRef> (GASGlobalContext::RegisteredClasses's type): finds a key in its chain.
// FUNCTION: 0x009350E0 std::ghash_set::find_index_core
template ptrdiff_t GASStringHash<GASFunctionRef>::container::find_index_core<GASString>(const GASString&, size_t) const;
