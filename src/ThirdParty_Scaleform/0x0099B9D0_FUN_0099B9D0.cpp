// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxObject.h"
// GASObject::WatchpointHash (GASStringHash<GASObject::Watchpoint>): finds a key in its chain.
// FUNCTION: 0x0099B9D0 std::ghash_set::find_index_core
template ptrdiff_t GASObject::WatchpointHash::container::find_index_core<GASString>(const GASString&, size_t) const;
